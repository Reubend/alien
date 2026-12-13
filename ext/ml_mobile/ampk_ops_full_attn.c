/* AMPK full-mode F32 attention (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 5.6, 9.3 and 9.4): op 20 mode 1 of the
 * Whisper and vision encoders and the single-query POOL attention probe of SigLIP. One small unit shared by the
 * speech, vision and full profiles, so the text profile links 0 bytes of it and a vision-only build needs none of
 * the speech front end (STFT, MEL_LOG, CONV1D, LSTM). ampk_run.c carries no weak fallback: a build linking
 * ampk_ops_speech.c or ampk_ops_vision.c without this unit fails at link time instead of reporting
 * AMPK_ERR_UNSUPPORTED at run time.
 * 100% freestanding C11: zero OS headers, zero libm, zero heap allocations, bit-exact across all CPU tiers and
 * thread counts. */
#include "ampk_math.h"
#include "ampk_rt_internal.h"

#if defined(__clang__)
#define AMPK_FA_COLD __attribute__((noinline, minsize))
#elif defined(__GNUC__)
#define AMPK_FA_COLD __attribute__((noinline, optimize("Os", "fp-contract=off")))
#else
#define AMPK_FA_COLD
#endif

/* Shared noinline exp(a - b) wrapper so the online-softmax rescale emits once.
 * On Wasm32, delegate to the shared ampk_expdiff_row_f32 (0-ULP identical) to avoid duplicating expf. */
#if defined(__wasm__)
static inline float fa_expdiff(float a, float b) {
    ampk_expdiff_row_f32(&a, b, 1u);
    return a;
}
#else
AMPK_FA_COLD static float fa_expdiff(float a, float b) { return ampk_expdiff_f32(a, b); }
#endif

/* Resolve a validated buffer view once into its base pointer and row stride. */
AMPK_FA_COLD
static uint8_t *fa_view_base(const ampk_model *m, uint32_t vid, uint32_t *out_stride) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS);
    const uint8_t *v = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * vid;
    uint32_t bid = ampk_le32(v + AMPK_V_TARGET);
    uint64_t voff = ampk_le64(v + AMPK_V_OFFSET);
    *out_stride = ampk_le32(v + AMPK_V_STRIDE);
    const uint8_t *b = m->memplan_sec + AMPK_MEMPLAN_HEADER + 32ull * bid;
    return m->r2_static + ampk_le64(b + AMPK_B_OFFSET) + voff;
}

typedef struct {
    const ampk_model *m;
    const float *q_fixed; /* non-NULL: the single query row of a POOL attention probe (vision) */
    const uint8_t *q_base;
    const uint8_t *k_base;
    const uint8_t *v_base;
    uint8_t *o_base;
    uint32_t q_stride;
    uint32_t k_stride;
    uint32_t v_stride;
    uint32_t o_stride;
    uint32_t rows;
    uint32_t t_src;
    float scale;
} full_attn_ctx;

/* Vectorized 0-ULP P*V accumulation for F32 value row: ot[d] += ej * vp[d] (zero FMA). */
static inline void attn_acc_v_f32(float *ot, const float *vp, float ej, uint32_t hd) {
#if defined(__aarch64__)
    uint32_t d = 0u;
    for (; d + 4u <= hd; d += 4u) {
        vst1q_f32(ot + d, vaddq_f32(vld1q_f32(ot + d), vmulq_n_f32(vld1q_f32(vp + d), ej)));
    }
    for (; d < hd; d++) ot[d] = ot[d] + ej * vp[d];
#elif defined(__wasm_simd128__)
    v128_t vej = wasm_f32x4_splat(ej);
    uint32_t d = 0u;
    for (; d + 4u <= hd; d += 4u) {
        wasm_v128_store(ot + d, wasm_f32x4_add(wasm_v128_load(ot + d), wasm_f32x4_mul(vej, wasm_v128_load(vp + d))));
    }
    for (; d < hd; d++) ot[d] = ot[d] + ej * vp[d];
#elif defined(AMPK_X64_SIMD)
    ampk_vf32x4 vej = ampk_x64_splat(ej);
    uint32_t d = 0u;
    for (; d + 4u <= hd; d += 4u) ampk_x64_st4(ot + d, ampk_x64_ld4(ot + d) + vej * ampk_x64_ld4(vp + d));
    for (; d < hd; d++) ot[d] = ot[d] + ej * vp[d];
#else
    for (uint32_t d = 0u; d < hd; d++) ot[d] = ot[d] + ej * vp[d];
#endif
}

/* Vectorized 0-ULP final attention normalization dst[d] /= lval with exact scalar fallback on non-finite. */
AMPK_FA_COLD
static int full_attn_norm_row(float *dst, float lval, uint32_t hd) {
    uint32_t d = 0u;
#if defined(__aarch64__)
    float32x4_t vl = vdupq_n_f32(lval);
    uint32x4_t exp_m = vdupq_n_u32(0x7F800000u);
    for (; d + 4u <= hd; d += 4u) {
        float32x4_t ov = vdivq_f32(vld1q_f32(dst + d), vl);
        uint32x4_t bad = vceqq_u32(vandq_u32(vreinterpretq_u32_f32(ov), exp_m), exp_m);
        if (__builtin_expect(vmaxvq_u32(bad) != 0u, 0)) break;
        vst1q_f32(dst + d, ov);
    }
#elif defined(__wasm_simd128__)
    v128_t vl = wasm_f32x4_splat(lval);
    v128_t exp_m = wasm_i32x4_splat(0x7F800000);
    for (; d + 4u <= hd; d += 4u) {
        v128_t ov = wasm_f32x4_div(wasm_v128_load(dst + d), vl);
        if (__builtin_expect(wasm_v128_any_true(wasm_i32x4_eq(wasm_v128_and(ov, exp_m), exp_m)), 0)) break;
        wasm_v128_store(dst + d, ov);
    }
#endif
    for (; d < hd; d++) {
        float ov = dst[d] / lval;
        if (!ampk_is_finite(ov)) return AMPK_ERR_NONFINITE;
        dst[d] = ov;
    }
    return AMPK_OK;
}

#if defined(__aarch64__)
#define FA_MC 6u
#else
#define FA_MC 4u
#endif

#if defined(__aarch64__)
/* 4-wide 0-ULP bit-exact ampk_fmax for finite lanes (+0.0f on any pair of zeros, exact -0.0f otherwise). */
static inline float32x4_t fa_fmax4_neon(float32x4_t a, float32x4_t b) {
    uint32x4_t zmask = vceqq_u32(vorrq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b)),
                                 vdupq_n_u32(0x80000000u));
    return vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmaxq_f32(a, b)), zmask));
}

/* Exact 4-partial pairwise reduction of 4 dots into one float32x4_t (half of Section 5.5 tree). */
static inline float32x4_t fa_reduce4x4_neon(float32x4_t c0, float32x4_t c1,
                                            float32x4_t c2, float32x4_t c3) {
    return vpaddq_f32(vpaddq_f32(c0, c1), vpaddq_f32(c2, c3));
}

/* Two-half 8-wide 2-key x 6-query F32 Q*K^T tile (12 accs + 3 saved + 2 K + 1 Q = 18/32 NEON regs,
 * zero inner-loop spills, 0-ULP Section 5.5 order, zero FMA). Scores j = 0 .. (tlen & ~1u) - 1. */
__attribute__((noinline))
static int full_attn_qk_2x6_neon(const full_attn_ctx *c, const uint8_t *k_head,
                                 const float *const q_ptrs[6], uint32_t hd,
                                 uint32_t t0, uint32_t tlen, float sc6[6][64], float m_t[6]) {
    const float *q0 = q_ptrs[0], *q1 = q_ptrs[1], *q2 = q_ptrs[2];
    const float *q3 = q_ptrs[3], *q4 = q_ptrs[4], *q5 = q_ptrs[5];
    size_t k_stride = c->k_stride;
    uint32_t t_src = c->t_src;
    float32x4_t vscale = vdupq_n_f32(c->scale);
    uint32x4_t exp_m = vdupq_n_u32(0x7F800000u);
    for (uint32_t j = 0u; j + 2u <= tlen; j += 2u) {
        const uint8_t *kb = k_head + (size_t)(t0 + j) * k_stride;
        if (t0 + j + 5u < t_src) {
            const uint8_t *nk = kb + 4u * k_stride;
            __builtin_prefetch(nk, 0, 0);
            __builtin_prefetch(nk + k_stride, 0, 0);
        }
        const float *k0 = (const float *)(const void *)kb;
        const float *k1 = (const float *)(const void *)(kb + k_stride);
        float32x4_t s0_lo = vdupq_n_f32(0.0f), s1_lo = s0_lo, s01_hi = s0_lo;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t half = 0u; half < 2u; half++) {
            float32x4_t z = vdupq_n_f32(0.0f);
            float32x4_t c00 = z, c01 = z, c02 = z, c03 = z, c04 = z, c05 = z;
            float32x4_t c10 = z, c11 = z, c12 = z, c13 = z, c14 = z, c15 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (uint32_t e = half * 4u; e < hd; e += 8u) {
                float32x4_t vk0 = vld1q_f32(k0 + e), vk1 = vld1q_f32(k1 + e);
                float32x4_t qv = vld1q_f32(q0 + e);
                c00 = vaddq_f32(c00, vmulq_f32(vk0, qv)); c10 = vaddq_f32(c10, vmulq_f32(vk1, qv));
                qv = vld1q_f32(q1 + e);
                c01 = vaddq_f32(c01, vmulq_f32(vk0, qv)); c11 = vaddq_f32(c11, vmulq_f32(vk1, qv));
                qv = vld1q_f32(q2 + e);
                c02 = vaddq_f32(c02, vmulq_f32(vk0, qv)); c12 = vaddq_f32(c12, vmulq_f32(vk1, qv));
                qv = vld1q_f32(q3 + e);
                c03 = vaddq_f32(c03, vmulq_f32(vk0, qv)); c13 = vaddq_f32(c13, vmulq_f32(vk1, qv));
                qv = vld1q_f32(q4 + e);
                c04 = vaddq_f32(c04, vmulq_f32(vk0, qv)); c14 = vaddq_f32(c14, vmulq_f32(vk1, qv));
                qv = vld1q_f32(q5 + e);
                c05 = vaddq_f32(c05, vmulq_f32(vk0, qv)); c15 = vaddq_f32(c15, vmulq_f32(vk1, qv));
            }
            float32x4_t r0 = fa_reduce4x4_neon(c00, c01, c02, c03);
            float32x4_t r1 = fa_reduce4x4_neon(c10, c11, c12, c13);
            float32x4_t r2 = fa_reduce4x4_neon(c04, c05, c14, c15);
            if (half == 0u) {
                s0_lo = r0; s1_lo = r1; s01_hi = r2;
            } else {
                s0_lo = vaddq_f32(s0_lo, r0);
                s1_lo = vaddq_f32(s1_lo, r1);
                s01_hi = vaddq_f32(s01_hi, r2);
            }
        }
        s0_lo = vmulq_f32(s0_lo, vscale);
        s1_lo = vmulq_f32(s1_lo, vscale);
        s01_hi = vmulq_f32(s01_hi, vscale);
        uint32x4_t bad = vorrq_u32(
            vorrq_u32(vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s0_lo), exp_m), exp_m),
                      vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s1_lo), exp_m), exp_m)),
            vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s01_hi), exp_m), exp_m));
        if (__builtin_expect(vmaxvq_u32(bad) != 0u, 0)) return AMPK_ERR_NONFINITE;
        float32x4_t bm_lo = fa_fmax4_neon(s0_lo, s1_lo);
        float32x4_t bm_hi = fa_fmax4_neon(s01_hi, vextq_f32(s01_hi, s01_hi, 2));
        if (j == 0u) {
            vst1q_f32(m_t, bm_lo);
            vst1_f32(m_t + 4u, vget_low_f32(bm_hi));
        } else {
            vst1q_f32(m_t, fa_fmax4_neon(vld1q_f32(m_t), bm_lo));
            float32x2_t mh = vld1_f32(m_t + 4u);
            vst1_f32(m_t + 4u, vget_low_f32(fa_fmax4_neon(vcombine_f32(mh, mh), bm_hi)));
        }
        float32x4_t t0v = vtrn1q_f32(s0_lo, s1_lo), t1v = vtrn2q_f32(s0_lo, s1_lo);
        vst1_f32(sc6[0] + j, vget_low_f32(t0v)); vst1_f32(sc6[2] + j, vget_high_f32(t0v));
        vst1_f32(sc6[1] + j, vget_low_f32(t1v)); vst1_f32(sc6[3] + j, vget_high_f32(t1v));
        vst1_f32(sc6[4] + j, vuzp1_f32(vget_low_f32(s01_hi), vget_high_f32(s01_hi)));
        vst1_f32(sc6[5] + j, vuzp2_f32(vget_low_f32(s01_hi), vget_high_f32(s01_hi)));
    }
    return AMPK_OK;
}

static inline void fa_rescale8_neon(float *dst, float32x4_t c0, float32x4_t c1, float a, float b) {
    vst1q_f32(dst,      vaddq_f32(vmulq_n_f32(vld1q_f32(dst),      a), vmulq_n_f32(c0, b)));
    vst1q_f32(dst + 4u, vaddq_f32(vmulq_n_f32(vld1q_f32(dst + 4u), a), vmulq_n_f32(c1, b)));
}

/* Register-resident 6-query x 8-dim outer-d P*V accumulation + fused online-softmax rescale directly
 * into o_ptrs[0..5] (12 accs + 2 V + 2 e = 16/32 NEON regs, zero inner-loop spills, zero ot stack,
 * 0-ULP, zero FMA). Covers hd = 64/72/128 with zero scalar tail. */
__attribute__((noinline))
static void full_attn_pv6_neon(const uint8_t *v_t0, size_t v_stride, const float sc6[6][64],
                               uint32_t tlen, uint32_t hd, float *const o_ptrs[6],
                               const float a_sc[6], const float b_sc[6], int is_first) {
    float sc6_t[64][6];
    uint32_t jt = 0u;
    for (; jt + 4u <= tlen; jt += 4u) {
        float32x4_t r0 = vld1q_f32(sc6[0] + jt), r1 = vld1q_f32(sc6[1] + jt);
        float32x4_t r2 = vld1q_f32(sc6[2] + jt), r3 = vld1q_f32(sc6[3] + jt);
        float32x4_t r4 = vld1q_f32(sc6[4] + jt), r5 = vld1q_f32(sc6[5] + jt);
        float32x4_t t0 = vtrn1q_f32(r0, r1), t1 = vtrn2q_f32(r0, r1);
        float32x4_t t2 = vtrn1q_f32(r2, r3), t3 = vtrn2q_f32(r2, r3);
        float32x4_t t4 = vtrn1q_f32(r4, r5), t5 = vtrn2q_f32(r4, r5);
        vst1q_f32(sc6_t[jt + 0u], vcombine_f32(vget_low_f32(t0), vget_low_f32(t2)));
        vst1_f32(sc6_t[jt + 0u] + 4u, vget_low_f32(t4));
        vst1q_f32(sc6_t[jt + 1u], vcombine_f32(vget_low_f32(t1), vget_low_f32(t3)));
        vst1_f32(sc6_t[jt + 1u] + 4u, vget_low_f32(t5));
        vst1q_f32(sc6_t[jt + 2u], vcombine_f32(vget_high_f32(t0), vget_high_f32(t2)));
        vst1_f32(sc6_t[jt + 2u] + 4u, vget_high_f32(t4));
        vst1q_f32(sc6_t[jt + 3u], vcombine_f32(vget_high_f32(t1), vget_high_f32(t3)));
        vst1_f32(sc6_t[jt + 3u] + 4u, vget_high_f32(t5));
    }
#if defined(__clang__)
#pragma clang loop unroll(disable) vectorize(disable)
#endif
    for (; jt < tlen; jt++) {
#if defined(__clang__)
#pragma clang loop unroll(disable) vectorize(disable)
#endif
        for (uint32_t rk = 0u; rk < 6u; rk++) sc6_t[jt][rk] = sc6[rk][jt];
    }
    uint32_t d = 0u;
    for (; d + 8u <= hd; d += 8u) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t o00 = zf, o01 = zf, o10 = zf, o11 = zf;
        float32x4_t o20 = zf, o21 = zf, o30 = zf, o31 = zf;
        float32x4_t o40 = zf, o41 = zf, o50 = zf, o51 = zf;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t jv = 0u; jv < tlen; jv++) {
            if (jv + 4u < tlen) __builtin_prefetch(vd + (size_t)(jv + 4u) * v_stride, 0, 0);
            const float *vp = (const float *)(const void *)(vd + (size_t)jv * v_stride);
            float32x4_t v0 = vld1q_f32(vp), v1 = vld1q_f32(vp + 4u);
            float32x4_t e03 = vld1q_f32(sc6_t[jv]);
            float32x2_t e45 = vld1_f32(sc6_t[jv] + 4u);
            o00 = vaddq_f32(o00, vmulq_laneq_f32(v0, e03, 0)); o01 = vaddq_f32(o01, vmulq_laneq_f32(v1, e03, 0));
            o10 = vaddq_f32(o10, vmulq_laneq_f32(v0, e03, 1)); o11 = vaddq_f32(o11, vmulq_laneq_f32(v1, e03, 1));
            o20 = vaddq_f32(o20, vmulq_laneq_f32(v0, e03, 2)); o21 = vaddq_f32(o21, vmulq_laneq_f32(v1, e03, 2));
            o30 = vaddq_f32(o30, vmulq_laneq_f32(v0, e03, 3)); o31 = vaddq_f32(o31, vmulq_laneq_f32(v1, e03, 3));
            o40 = vaddq_f32(o40, vmulq_lane_f32(v0, e45, 0));  o41 = vaddq_f32(o41, vmulq_lane_f32(v1, e45, 0));
            o50 = vaddq_f32(o50, vmulq_lane_f32(v0, e45, 1));  o51 = vaddq_f32(o51, vmulq_lane_f32(v1, e45, 1));
        }
        if (is_first) {
            float *p0 = o_ptrs[0] + d, *p1 = o_ptrs[1] + d, *p2 = o_ptrs[2] + d;
            float *p3 = o_ptrs[3] + d, *p4 = o_ptrs[4] + d, *p5 = o_ptrs[5] + d;
            vst1q_f32(p0, o00); vst1q_f32(p0 + 4u, o01);
            vst1q_f32(p1, o10); vst1q_f32(p1 + 4u, o11);
            vst1q_f32(p2, o20); vst1q_f32(p2 + 4u, o21);
            vst1q_f32(p3, o30); vst1q_f32(p3 + 4u, o31);
            vst1q_f32(p4, o40); vst1q_f32(p4 + 4u, o41);
            vst1q_f32(p5, o50); vst1q_f32(p5 + 4u, o51);
        } else {
            fa_rescale8_neon(o_ptrs[0] + d, o00, o01, a_sc[0], b_sc[0]);
            fa_rescale8_neon(o_ptrs[1] + d, o10, o11, a_sc[1], b_sc[1]);
            fa_rescale8_neon(o_ptrs[2] + d, o20, o21, a_sc[2], b_sc[2]);
            fa_rescale8_neon(o_ptrs[3] + d, o30, o31, a_sc[3], b_sc[3]);
            fa_rescale8_neon(o_ptrs[4] + d, o40, o41, a_sc[4], b_sc[4]);
            fa_rescale8_neon(o_ptrs[5] + d, o50, o51, a_sc[5], b_sc[5]);
        }
    }
#if defined(__clang__)
#pragma clang loop unroll(disable) vectorize(disable)
#endif
    for (; d < hd; d++) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
#if defined(__clang__)
#pragma clang loop unroll(disable) vectorize(disable)
#endif
        for (uint32_t rk = 0u; rk < 6u; rk++) {
            float acc = 0.0f;
            for (uint32_t jv = 0u; jv < tlen; jv++) {
                acc = acc + sc6_t[jv][rk] * (*(const float *)(const void *)(vd + (size_t)jv * v_stride));
            }
            o_ptrs[rk][d] = is_first ? acc : (o_ptrs[rk][d] * a_sc[rk] + acc * b_sc[rk]);
        }
    }
}
#elif defined(__wasm_simd128__)
/* 4-wide 0-ULP bit-exact ampk_fmax for finite lanes (+0.0f on any pair of zeros, exact -0.0f otherwise). */
static inline v128_t fa_fmax4_wasm(v128_t a, v128_t b, v128_t sgn) {
    v128_t zmask = wasm_i32x4_eq(wasm_v128_or(a, b), sgn);
    return wasm_v128_andnot(wasm_f32x4_max(a, b), zmask);
}
/* Exact 4-partial pairwise reduction of 4 dots into one v128_t (half of Section 5.5 tree). */
static inline v128_t fa_reduce4x4_wasm(v128_t c0, v128_t c1, v128_t c2, v128_t c3) {
    v128_t s01 = wasm_f32x4_add(wasm_i32x4_shuffle(c0, c1, 0, 2, 4, 6),
                                wasm_i32x4_shuffle(c0, c1, 1, 3, 5, 7));
    v128_t s23 = wasm_f32x4_add(wasm_i32x4_shuffle(c2, c3, 0, 2, 4, 6),
                                wasm_i32x4_shuffle(c2, c3, 1, 3, 5, 7));
    return wasm_f32x4_add(wasm_i32x4_shuffle(s01, s23, 0, 2, 4, 6),
                          wasm_i32x4_shuffle(s01, s23, 1, 3, 5, 7));
}
/* Two-half 8-wide 2-key x 4-query F32 Q*K^T tile for Wasm32 SIMD128 (8 accs + 2 K + 1 Q + 2 saved
 * = 13/16 XMM regs, zero spills, 0-ULP Section 5.5 order, zero FMA). Caller guarantees hd >= 8 && (hd & 7) == 0. */
__attribute__((noinline))
static int full_attn_qk_2x4_wasm(const full_attn_ctx *c, const uint8_t *k_head,
                                 const float *const q_ptrs[4], uint32_t hd,
                                 uint32_t t0, uint32_t tlen, float sc4[4][64], float m_t[4]) {
    const float *q0 = q_ptrs[0], *q1 = q_ptrs[1], *q2 = q_ptrs[2], *q3 = q_ptrs[3];
    size_t k_stride = c->k_stride;
    for (uint32_t j = 0u; j + 2u <= tlen; j += 2u) {
        const uint8_t *kb = k_head + (size_t)(t0 + j) * k_stride;
        const float *k0 = (const float *)(const void *)kb;
        const float *k1 = (const float *)(const void *)(kb + k_stride);
        v128_t s0 = wasm_f32x4_splat(0.0f), s1 = s0;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t half = 0u; half < 2u; half++) {
            v128_t z = wasm_f32x4_splat(0.0f);
            v128_t c00 = z, c01 = z, c02 = z, c03 = z;
            v128_t c10 = z, c11 = z, c12 = z, c13 = z;
            uint32_t e = half * 4u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            do {
                v128_t vk0 = wasm_v128_load(k0 + e), vk1 = wasm_v128_load(k1 + e);
                v128_t qv = wasm_v128_load(q0 + e);
                c00 = wasm_f32x4_add(c00, wasm_f32x4_mul(vk0, qv));
                c10 = wasm_f32x4_add(c10, wasm_f32x4_mul(vk1, qv));
                qv = wasm_v128_load(q1 + e);
                c01 = wasm_f32x4_add(c01, wasm_f32x4_mul(vk0, qv));
                c11 = wasm_f32x4_add(c11, wasm_f32x4_mul(vk1, qv));
                qv = wasm_v128_load(q2 + e);
                c02 = wasm_f32x4_add(c02, wasm_f32x4_mul(vk0, qv));
                c12 = wasm_f32x4_add(c12, wasm_f32x4_mul(vk1, qv));
                qv = wasm_v128_load(q3 + e);
                c03 = wasm_f32x4_add(c03, wasm_f32x4_mul(vk0, qv));
                c13 = wasm_f32x4_add(c13, wasm_f32x4_mul(vk1, qv));
                e += 8u;
            } while (e < hd);
            v128_t r0 = fa_reduce4x4_wasm(c00, c01, c02, c03);
            v128_t r1 = fa_reduce4x4_wasm(c10, c11, c12, c13);
            if (half == 0u) {
                s0 = r0;
                s1 = r1;
            } else {
                s0 = wasm_f32x4_add(s0, r0);
                s1 = wasm_f32x4_add(s1, r1);
            }
        }
        v128_t vscale = wasm_f32x4_splat(c->scale);
        v128_t exp_m = wasm_i32x4_splat(0x7F800000);
        v128_t sgn = wasm_i32x4_splat((int32_t)0x80000000u);
        s0 = wasm_f32x4_mul(s0, vscale);
        s1 = wasm_f32x4_mul(s1, vscale);
        v128_t bad = wasm_v128_or(wasm_i32x4_eq(wasm_v128_and(s0, exp_m), exp_m),
                                  wasm_i32x4_eq(wasm_v128_and(s1, exp_m), exp_m));
        if (__builtin_expect(wasm_v128_any_true(bad), 0)) return AMPK_ERR_NONFINITE;
        v128_t bm = fa_fmax4_wasm(s0, s1, sgn);
        wasm_v128_store(m_t, (j == 0u) ? bm : fa_fmax4_wasm(wasm_v128_load(m_t), bm, sgn));
        v128_t t0v = wasm_i32x4_shuffle(s0, s1, 0, 4, 1, 5);
        v128_t t1v = wasm_i32x4_shuffle(s0, s1, 2, 6, 3, 7);
        wasm_v128_store64_lane(sc4[0] + j, t0v, 0);
        wasm_v128_store64_lane(sc4[1] + j, t0v, 1);
        wasm_v128_store64_lane(sc4[2] + j, t1v, 0);
        wasm_v128_store64_lane(sc4[3] + j, t1v, 1);
    }
    return AMPK_OK;
}
AMPK_FA_COLD
static void fa_store8_wasm(float *dst, v128_t c0, v128_t c1, float a, float b, int is_first) {
    if (is_first) {
        wasm_v128_store(dst, c0);
        wasm_v128_store(dst + 4u, c1);
    } else {
        v128_t va = wasm_f32x4_splat(a), vb = wasm_f32x4_splat(b);
        wasm_v128_store(dst,      wasm_f32x4_add(wasm_f32x4_mul(wasm_v128_load(dst),      va), wasm_f32x4_mul(c0, vb)));
        wasm_v128_store(dst + 4u, wasm_f32x4_add(wasm_f32x4_mul(wasm_v128_load(dst + 4u), va), wasm_f32x4_mul(c1, vb)));
    }
}
/* Register-resident 4-query x 8-dim outer-d P*V accumulation + fused rescale for FULL_ATTN on Wasm32 SIMD128
 * (8 accs + 2 V loads + 1 packed ev + 1 splat = 12 live v128s, zero spills, zero ot stack, 0-ULP, zero FMA).
 * Caller guarantees (hd & 7u) == 0u. */
__attribute__((noinline))
static void full_attn_pv4_wasm(const uint8_t *v_t0, size_t v_stride, const float sc4[4][64],
                               uint32_t tlen, uint32_t hd, float *const o_ptrs[4],
                               const float a_sc[4], const float b_sc[4], int is_first) {
    float sc4_t[64][4];
#if defined(__clang__)
#pragma clang loop unroll(disable) vectorize(disable)
#endif
    for (uint32_t jt = 0u; jt < tlen; jt++) {
        sc4_t[jt][0] = sc4[0][jt]; sc4_t[jt][1] = sc4[1][jt];
        sc4_t[jt][2] = sc4[2][jt]; sc4_t[jt][3] = sc4[3][jt];
    }
    for (uint32_t d = 0u; d < hd; d += 8u) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
        v128_t zf = wasm_f32x4_splat(0.0f);
        v128_t o00 = zf, o01 = zf, o10 = zf, o11 = zf;
        v128_t o20 = zf, o21 = zf, o30 = zf, o31 = zf;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t jv = 0u; jv < tlen; jv++) {
            const float *vp = (const float *)(const void *)(vd + (size_t)jv * v_stride);
            v128_t v0 = wasm_v128_load(vp), v1 = wasm_v128_load(vp + 4u);
            v128_t ev = wasm_v128_load(sc4_t[jv]);
            v128_t e = wasm_i32x4_shuffle(ev, ev, 0, 0, 0, 0);
            o00 = wasm_f32x4_add(o00, wasm_f32x4_mul(v0, e));
            o01 = wasm_f32x4_add(o01, wasm_f32x4_mul(v1, e));
            e = wasm_i32x4_shuffle(ev, ev, 1, 1, 1, 1);
            o10 = wasm_f32x4_add(o10, wasm_f32x4_mul(v0, e));
            o11 = wasm_f32x4_add(o11, wasm_f32x4_mul(v1, e));
            e = wasm_i32x4_shuffle(ev, ev, 2, 2, 2, 2);
            o20 = wasm_f32x4_add(o20, wasm_f32x4_mul(v0, e));
            o21 = wasm_f32x4_add(o21, wasm_f32x4_mul(v1, e));
            e = wasm_i32x4_shuffle(ev, ev, 3, 3, 3, 3);
            o30 = wasm_f32x4_add(o30, wasm_f32x4_mul(v0, e));
            o31 = wasm_f32x4_add(o31, wasm_f32x4_mul(v1, e));
        }
        fa_store8_wasm(o_ptrs[0] + d, o00, o01, a_sc[0], b_sc[0], is_first);
        fa_store8_wasm(o_ptrs[1] + d, o10, o11, a_sc[1], b_sc[1], is_first);
        fa_store8_wasm(o_ptrs[2] + d, o20, o21, a_sc[2], b_sc[2], is_first);
        fa_store8_wasm(o_ptrs[3] + d, o30, o31, a_sc[3], b_sc[3], is_first);
    }
}
#endif

/* Score mc-query x tlen KV tile into sc[0..mc-1][0..tlen-1] and row maxima m_t[0..mc-1] (0-ULP). */
#if defined(__wasm__) || defined(__aarch64__)
AMPK_FA_COLD
#else
__attribute__((noinline))
#endif
static int full_attn_qk_tile(const full_attn_ctx *c, const uint8_t *k_head, const float *const q_ptrs[FA_MC],
                             uint32_t mc, uint32_t hd, uint32_t t0, uint32_t tlen,
                             float sc[FA_MC][64], float m_t[FA_MC]) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    if (mc == 6u && (hd & 7u) == 0u && tlen >= 2u) {
        int rc = full_attn_qk_2x6_neon(c, k_head, q_ptrs, hd, t0, tlen, sc, m_t);
        if (rc != AMPK_OK) return rc;
        j = tlen & ~1u;
    }
#elif defined(__wasm_simd128__)
    if (mc == 4u && hd >= 8u && (hd & 7u) == 0u && tlen >= 2u) {
        int rc = full_attn_qk_2x4_wasm(c, k_head, q_ptrs, hd, t0, tlen, sc, m_t);
        if (rc != AMPK_OK) return rc;
        j = tlen & ~1u;
    }
#endif
    for (; j < tlen; ) {
        uint32_t nj = (mc >= 2u && mc <= 4u && j + 4u <= tlen) ? 4u : 1u;
        float dots16[16];
        const uint8_t *k0 = k_head + (uint64_t)(t0 + j) * c->k_stride;
        if (nj == 4u) {
            const float *k_ptrs[4];
            for (uint32_t kj = 0u; kj < 4u; kj++) {
                k_ptrs[kj] = (const float *)(const void *)(k0 + (uint64_t)kj * c->k_stride);
            }
            ampk_dot_f32_4x4(k_ptrs, q_ptrs, hd, dots16);
        } else {
#if defined(__aarch64__)
            if (t0 + j + 1u < c->t_src) __builtin_prefetch(k0 + c->k_stride, 0, 0);
#endif
            const float *kp = (const float *)(const void *)k0;
            if (mc == 1u) dots16[0] = c->m->tier->dot_f32(kp, q_ptrs[0], hd);
            else ampk_dot_f32_mt(kp, q_ptrs, mc, hd, dots16);
        }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t kj = 0u; kj < nj; kj++) {
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (uint32_t rk = 0u; rk < mc; rk++) {
                float sj = dots16[kj * 4u + rk] * c->scale;
                if (!ampk_is_finite(sj)) return AMPK_ERR_NONFINITE;
                sc[rk][j + kj] = sj;
                m_t[rk] = (j + kj == 0u) ? sj : ampk_fmax(m_t[rk], sj);
            }
        }
        j += nj;
    }
    return AMPK_OK;
}

/* Full-mode F32 self-attention worker (Section 5.6, 64-pos KV tiles, 6-query K/V sharing on AArch64,
 * 4-query on Wasm32/x64): fuses online-softmax rescale directly into o_ptrs so no ot[FA_MC][256] array
 * is needed and stack stays ~4.5 KiB incl. pv6 callee (well below 16 KiB AMPK_STACK_TOUCH_BYTES). */
AMPK_FA_COLD
static int full_attn_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    const full_attn_ctx *c = (const full_attn_ctx *)p;
    const ampk_model *m = c->m;
    uint32_t heads = ampk_meta32(&m->pi, AMPK_M_HEADS);
    uint32_t kvh = ampk_meta32(&m->pi, AMPK_M_KV_HEADS);
    uint32_t hd = ampk_meta32(&m->pi, AMPK_M_HEAD_DIM);
    uint32_t qpk = heads / kvh;
    float sc[FA_MC][64], ot1[256];
    if (m->record_sp && m->pool && tid > 0u) m->record_sp(m->pool, tid, (uintptr_t)&ot1[0]);

    for (uint32_t item = begin; item < end; item++) {
        uint32_t r0 = (item / kvh) * FA_MC;
        uint32_t mc = (c->rows - r0 < FA_MC) ? (c->rows - r0) : FA_MC;
        uint32_t kh = item % kvh;
        size_t koff_b = (size_t)kh * hd * sizeof(float);
        const uint8_t *k_head = c->k_base + koff_b;
        const uint8_t *v_head = c->v_base + koff_b;
        for (uint32_t qi = 0u; qi < qpk; qi++) {
            uint32_t qh = kh * qpk + qi;
            size_t qoff_b = (size_t)qh * hd * sizeof(float);
            const float *q_ptrs[FA_MC];
            float *o_ptrs[FA_MC];
            for (uint32_t rk = 0u; rk < mc; rk++) {
                const uint8_t *qr = c->q_fixed ? (const uint8_t *)c->q_fixed
                                               : (c->q_base + (uint64_t)(r0 + rk) * c->q_stride);
                q_ptrs[rk] = (const float *)(const void *)(qr + qoff_b);
                o_ptrs[rk] = (float *)(void *)(c->o_base + (uint64_t)(r0 + rk) * c->o_stride + qoff_b);
            }
            for (uint32_t rk = mc; rk < FA_MC; rk++) q_ptrs[rk] = q_ptrs[0];
            float M[FA_MC], L[FA_MC];
            for (uint32_t rk = 0u; rk < FA_MC; rk++) { M[rk] = 0.0f; L[rk] = 0.0f; }
            for (uint32_t t0 = 0u; t0 < c->t_src; t0 += 64u) {
                uint32_t tlen = (c->t_src - t0 < 64u) ? (c->t_src - t0) : 64u;
                float m_t[FA_MC], a_sc[FA_MC], b_sc[FA_MC];
                for (uint32_t rk = 0u; rk < FA_MC; rk++) m_t[rk] = 0.0f;
                int rc = full_attn_qk_tile(c, k_head, q_ptrs, mc, hd, t0, tlen, sc, m_t);
                if (rc != AMPK_OK) return rc;
                int is_first = (t0 == 0u);
                for (uint32_t rk = 0u; rk < mc; rk++) {
                    ampk_expdiff_row_f32(sc[rk], m_t[rk], tlen);
                    float lt = ampk_sum_f32(sc[rk], tlen);
                    if (is_first) {
                        M[rk] = m_t[rk];
                        L[rk] = lt;
                        a_sc[rk] = 0.0f;
                        b_sc[rk] = 1.0f;
                    } else {
                        float m_new = ampk_fmax(M[rk], m_t[rk]);
                        a_sc[rk] = fa_expdiff(M[rk], m_new);
                        b_sc[rk] = fa_expdiff(m_t[rk], m_new);
                        L[rk] = L[rk] * a_sc[rk] + lt * b_sc[rk];
                        M[rk] = m_new;
                    }
                }
                const uint8_t *v_t0 = v_head + (uint64_t)t0 * c->v_stride;
#if defined(__aarch64__)
                if (mc == FA_MC) {
                    full_attn_pv6_neon(v_t0, c->v_stride, sc, tlen, hd, o_ptrs, a_sc, b_sc, is_first);
                } else
#elif defined(__wasm_simd128__)
                if (mc == FA_MC && (hd & 7u) == 0u) {
                    full_attn_pv4_wasm(v_t0, c->v_stride, sc, tlen, hd, o_ptrs, a_sc, b_sc, is_first);
                } else
#endif
                {
                    for (uint32_t rk = 0u; rk < mc; rk++) {
                        float *dst = is_first ? o_ptrs[rk] : ot1;
                        AMPK_MEMSET(dst, 0, (size_t)hd * sizeof(float));
                        for (uint32_t jv = 0u; jv < tlen; jv++) {
                            const float *vp = (const float *)(const void *)(v_t0 + (uint64_t)jv * c->v_stride);
                            attn_acc_v_f32(dst, vp, sc[rk][jv], hd);
                        }
                        if (!is_first) ampk_attn_rescale_f32(o_ptrs[rk], ot1, a_sc[rk], b_sc[rk], hd);
                    }
                }
            }
            for (uint32_t rk = 0u; rk < mc; rk++) {
                int rc = full_attn_norm_row(o_ptrs[rk], L[rk], hd);
                if (rc != AMPK_OK) return rc;
            }
        }
    }
    return AMPK_OK;
}

/* Full-mode F32 attention of `rows` query rows (or one fixed query row, q_fixed) over the T_src key and value
 * rows of buffer views: op 20 mode 1 (Whisper and vision encoders) and the vision POOL attention probe. */
AMPK_FA_COLD
int ampk_full_attn(const ampk_model *m, uint32_t v_q, const float *q_fixed, uint32_t v_k, uint32_t v_v,
                   uint32_t v_out, uint32_t rows, float scale) {
    uint32_t t_src = ampk_meta32(&m->pi, AMPK_M_T_SRC);
    uint32_t kvh = ampk_meta32(&m->pi, AMPK_M_KV_HEADS);
    full_attn_ctx c;
    c.m = m;
    c.q_fixed = q_fixed;
    c.q_stride = 0u;
    c.q_base = q_fixed ? NULL : fa_view_base(m, v_q, &c.q_stride);
    c.k_base = fa_view_base(m, v_k, &c.k_stride);
    c.v_base = fa_view_base(m, v_v, &c.v_stride);
    c.o_base = fa_view_base(m, v_out, &c.o_stride);
    c.rows = rows;
    c.t_src = t_src;
    c.scale = scale;
    uint32_t rgrps = (rows + FA_MC - 1u) / FA_MC;
    return ampk_run_par(m, rgrps * kvh, full_attn_worker, &c);
}
