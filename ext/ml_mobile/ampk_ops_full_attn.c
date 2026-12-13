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

/* Shared noinline exp(a - b) wrapper so the online-softmax rescale emits once. */
AMPK_FA_COLD static float fa_expdiff(float a, float b) { return ampk_expdiff_f32(a, b); }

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
/* 4-wide 0-ULP bit-exact ampk_fmax for finite lanes (+0.0f on any pair of zeros, exact -0.0f otherwise). */
static inline float32x4_t fa_fmax4_neon(float32x4_t a, float32x4_t b) {
    uint32x4_t zmask = vceqq_u32(vorrq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b)),
                                 vdupq_n_u32(0x80000000u));
    return vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmaxq_f32(a, b)), zmask));
}

/* Register-resident 4-query x 16-dim outer-d P*V accumulation for FULL_ATTN (16 accs, 0-ULP, zero FMA).
 * Packs sc4[4][64] into sc4_t[64][4] once so each jv does 1 vector load + vmulq_laneq_f32 (4x fewer score loads). */
__attribute__((noinline))
static void full_attn_pv4_neon(const uint8_t *v_t0, size_t v_stride, const float sc4[4][64],
                               uint32_t tlen, uint32_t hd, float ot4[4][256]) {
    float sc4_t[64][4];
    uint32_t jt = 0u;
    for (; jt + 4u <= tlen; jt += 4u) {
        float32x4_t r0 = vld1q_f32(sc4[0] + jt), r1 = vld1q_f32(sc4[1] + jt);
        float32x4_t r2 = vld1q_f32(sc4[2] + jt), r3 = vld1q_f32(sc4[3] + jt);
        float32x4_t t0 = vtrn1q_f32(r0, r1), t1 = vtrn2q_f32(r0, r1);
        float32x4_t t2 = vtrn1q_f32(r2, r3), t3 = vtrn2q_f32(r2, r3);
        vst1q_f32(sc4_t[jt + 0u], vcombine_f32(vget_low_f32(t0), vget_low_f32(t2)));
        vst1q_f32(sc4_t[jt + 1u], vcombine_f32(vget_low_f32(t1), vget_low_f32(t3)));
        vst1q_f32(sc4_t[jt + 2u], vcombine_f32(vget_high_f32(t0), vget_high_f32(t2)));
        vst1q_f32(sc4_t[jt + 3u], vcombine_f32(vget_high_f32(t1), vget_high_f32(t3)));
    }
    for (; jt < tlen; jt++) {
        sc4_t[jt][0] = sc4[0][jt]; sc4_t[jt][1] = sc4[1][jt];
        sc4_t[jt][2] = sc4[2][jt]; sc4_t[jt][3] = sc4[3][jt];
    }
    uint32_t d = 0u;
    for (; d + 16u <= hd; d += 16u) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t o00 = zf, o01 = zf, o02 = zf, o03 = zf;
        float32x4_t o10 = zf, o11 = zf, o12 = zf, o13 = zf;
        float32x4_t o20 = zf, o21 = zf, o22 = zf, o23 = zf;
        float32x4_t o30 = zf, o31 = zf, o32 = zf, o33 = zf;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t jv = 0u; jv < tlen; jv++) {
            if (jv + 4u < tlen) __builtin_prefetch(vd + (size_t)(jv + 4u) * v_stride, 0, 0);
            const float *vp = (const float *)(const void *)(vd + (size_t)jv * v_stride);
            float32x4_t v0 = vld1q_f32(vp), v1 = vld1q_f32(vp + 4u), v2 = vld1q_f32(vp + 8u), v3 = vld1q_f32(vp + 12u);
            float32x4_t e = vld1q_f32(sc4_t[jv]);
            o00 = vaddq_f32(o00, vmulq_laneq_f32(v0, e, 0)); o01 = vaddq_f32(o01, vmulq_laneq_f32(v1, e, 0));
            o02 = vaddq_f32(o02, vmulq_laneq_f32(v2, e, 0)); o03 = vaddq_f32(o03, vmulq_laneq_f32(v3, e, 0));
            o10 = vaddq_f32(o10, vmulq_laneq_f32(v0, e, 1)); o11 = vaddq_f32(o11, vmulq_laneq_f32(v1, e, 1));
            o12 = vaddq_f32(o12, vmulq_laneq_f32(v2, e, 1)); o13 = vaddq_f32(o13, vmulq_laneq_f32(v3, e, 1));
            o20 = vaddq_f32(o20, vmulq_laneq_f32(v0, e, 2)); o21 = vaddq_f32(o21, vmulq_laneq_f32(v1, e, 2));
            o22 = vaddq_f32(o22, vmulq_laneq_f32(v2, e, 2)); o23 = vaddq_f32(o23, vmulq_laneq_f32(v3, e, 2));
            o30 = vaddq_f32(o30, vmulq_laneq_f32(v0, e, 3)); o31 = vaddq_f32(o31, vmulq_laneq_f32(v1, e, 3));
            o32 = vaddq_f32(o32, vmulq_laneq_f32(v2, e, 3)); o33 = vaddq_f32(o33, vmulq_laneq_f32(v3, e, 3));
        }
        vst1q_f32(ot4[0] + d, o00); vst1q_f32(ot4[0] + d + 4u, o01); vst1q_f32(ot4[0] + d + 8u, o02); vst1q_f32(ot4[0] + d + 12u, o03);
        vst1q_f32(ot4[1] + d, o10); vst1q_f32(ot4[1] + d + 4u, o11); vst1q_f32(ot4[1] + d + 8u, o12); vst1q_f32(ot4[1] + d + 12u, o13);
        vst1q_f32(ot4[2] + d, o20); vst1q_f32(ot4[2] + d + 4u, o21); vst1q_f32(ot4[2] + d + 8u, o22); vst1q_f32(ot4[2] + d + 12u, o23);
        vst1q_f32(ot4[3] + d, o30); vst1q_f32(ot4[3] + d + 4u, o31); vst1q_f32(ot4[3] + d + 8u, o32); vst1q_f32(ot4[3] + d + 12u, o33);
    }
    for (; d < hd; d++) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
        float a0 = 0.0f, a1 = 0.0f, a2 = 0.0f, a3 = 0.0f;
        for (uint32_t jv = 0u; jv < tlen; jv++) {
            float vx = *(const float *)(const void *)(vd + (size_t)jv * v_stride);
            a0 = a0 + sc4_t[jv][0] * vx; a1 = a1 + sc4_t[jv][1] * vx;
            a2 = a2 + sc4_t[jv][2] * vx; a3 = a3 + sc4_t[jv][3] * vx;
        }
        ot4[0][d] = a0; ot4[1][d] = a1; ot4[2][d] = a2; ot4[3][d] = a3;
    }
}
#elif defined(__wasm_simd128__)
/* 4-wide 0-ULP bit-exact ampk_fmax for finite lanes (+0.0f on any pair of zeros, exact -0.0f otherwise). */
static inline v128_t fa_fmax4_wasm(v128_t a, v128_t b) {
    v128_t zmask = wasm_i32x4_eq(wasm_v128_or(a, b), wasm_i32x4_splat((int32_t)0x80000000u));
    return wasm_v128_andnot(wasm_f32x4_max(a, b), zmask);
}
/* Register-resident 4-query x 8-dim outer-d P*V accumulation for FULL_ATTN on Wasm32 SIMD128
 * (8 accs + 2 V loads + 1 splat = 11 live v128s, zero spills, 0-ULP, zero FMA). */
AMPK_FA_COLD
static void full_attn_pv4_wasm(const uint8_t *v_t0, size_t v_stride, const float sc4[4][64],
                               uint32_t tlen, uint32_t hd, float ot4[4][256]) {
    uint32_t d = 0u;
    for (; d + 8u <= hd; d += 8u) {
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
            v128_t e = wasm_f32x4_splat(sc4[0][jv]);
            o00 = wasm_f32x4_add(o00, wasm_f32x4_mul(v0, e));
            o01 = wasm_f32x4_add(o01, wasm_f32x4_mul(v1, e));
            e = wasm_f32x4_splat(sc4[1][jv]);
            o10 = wasm_f32x4_add(o10, wasm_f32x4_mul(v0, e));
            o11 = wasm_f32x4_add(o11, wasm_f32x4_mul(v1, e));
            e = wasm_f32x4_splat(sc4[2][jv]);
            o20 = wasm_f32x4_add(o20, wasm_f32x4_mul(v0, e));
            o21 = wasm_f32x4_add(o21, wasm_f32x4_mul(v1, e));
            e = wasm_f32x4_splat(sc4[3][jv]);
            o30 = wasm_f32x4_add(o30, wasm_f32x4_mul(v0, e));
            o31 = wasm_f32x4_add(o31, wasm_f32x4_mul(v1, e));
        }
        wasm_v128_store(ot4[0] + d, o00); wasm_v128_store(ot4[0] + d + 4u, o01);
        wasm_v128_store(ot4[1] + d, o10); wasm_v128_store(ot4[1] + d + 4u, o11);
        wasm_v128_store(ot4[2] + d, o20); wasm_v128_store(ot4[2] + d + 4u, o21);
        wasm_v128_store(ot4[3] + d, o30); wasm_v128_store(ot4[3] + d + 4u, o31);
    }
    for (; d < hd; d++) {
        const uint8_t *vd = v_t0 + (size_t)d * sizeof(float);
        for (uint32_t rk = 0u; rk < 4u; rk++) {
            float a = 0.0f;
            for (uint32_t jv = 0u; jv < tlen; jv++) {
                a = a + sc4[rk][jv] * (*(const float *)(const void *)(vd + (size_t)jv * v_stride));
            }
            ot4[rk][d] = a;
        }
    }
}
#endif

/* Score 4-query x tlen KV tile into sc4[0..mc-1][0..tlen-1] and row maxima m_t[0..mc-1] (0-ULP). */
#if defined(__wasm__)
AMPK_FA_COLD
#else
__attribute__((noinline))
#endif
static int full_attn_qk_tile(const full_attn_ctx *c, const uint8_t *k_head, const float *const q_ptrs[4],
                             uint32_t mc, uint32_t hd, uint32_t t0, uint32_t tlen,
                             float sc4[4][64], float m_t[4]) {
#if defined(__aarch64__)
    float32x4_t vm_t = vdupq_n_f32(0.0f);
    float32x4_t vscale = vdupq_n_f32(c->scale);
    uint32x4_t exp_m = vdupq_n_u32(0x7F800000u);
#elif defined(__wasm_simd128__)
    v128_t vm_t = wasm_f32x4_splat(0.0f);
    v128_t vscale = wasm_f32x4_splat(c->scale);
    v128_t exp_m = wasm_i32x4_splat(0x7F800000);
#endif
    for (uint32_t j = 0u; j < tlen; ) {
        uint32_t nj = (mc >= 2u && j + 4u <= tlen) ? 4u : 1u;
        float dots16[16];
        const uint8_t *k0 = k_head + (uint64_t)(t0 + j) * c->k_stride;
        if (nj == 4u) {
            const float *k_ptrs[4];
            for (uint32_t kj = 0u; kj < 4u; kj++) {
                k_ptrs[kj] = (const float *)(const void *)(k0 + (uint64_t)kj * c->k_stride);
            }
#if defined(__aarch64__)
            if (t0 + j + 7u < c->t_src) {
                const uint8_t *nk = k0 + 4u * (uint64_t)c->k_stride;
                __builtin_prefetch(nk, 0, 0);
                __builtin_prefetch(nk + c->k_stride, 0, 0);
                __builtin_prefetch(nk + 2u * (uint64_t)c->k_stride, 0, 0);
                __builtin_prefetch(nk + 3u * (uint64_t)c->k_stride, 0, 0);
            }
#endif
            ampk_dot_f32_4x4(k_ptrs, q_ptrs, hd, dots16);
        } else {
#if defined(__aarch64__)
            if (t0 + j + 1u < c->t_src) __builtin_prefetch(k0 + c->k_stride, 0, 0);
#endif
            const float *kp = (const float *)(const void *)k0;
            if (mc == 1u) dots16[0] = c->m->tier->dot_f32(kp, q_ptrs[0], hd);
            else ampk_dot_f32_mt(kp, q_ptrs, mc, hd, dots16);
        }
#if defined(__aarch64__)
        if (mc == 4u && nj == 4u) {
            float32x4_t s0 = vmulq_f32(vld1q_f32(dots16 + 0u), vscale);
            float32x4_t s1 = vmulq_f32(vld1q_f32(dots16 + 4u), vscale);
            float32x4_t s2 = vmulq_f32(vld1q_f32(dots16 + 8u), vscale);
            float32x4_t s3 = vmulq_f32(vld1q_f32(dots16 + 12u), vscale);
            uint32x4_t bad = vorrq_u32(
                vorrq_u32(vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s0), exp_m), exp_m),
                          vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s1), exp_m), exp_m)),
                vorrq_u32(vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s2), exp_m), exp_m),
                          vceqq_u32(vandq_u32(vreinterpretq_u32_f32(s3), exp_m), exp_m)));
            if (__builtin_expect(vmaxvq_u32(bad) != 0u, 0)) return AMPK_ERR_NONFINITE;
            float32x4_t bm = fa_fmax4_neon(fa_fmax4_neon(s0, s1), fa_fmax4_neon(s2, s3));
            vm_t = (j == 0u) ? bm : fa_fmax4_neon(vm_t, bm);
            float32x4_t t0v = vtrn1q_f32(s0, s1), t1v = vtrn2q_f32(s0, s1);
            float32x4_t t2v = vtrn1q_f32(s2, s3), t3v = vtrn2q_f32(s2, s3);
            vst1q_f32(sc4[0] + j, vcombine_f32(vget_low_f32(t0v), vget_low_f32(t2v)));
            vst1q_f32(sc4[1] + j, vcombine_f32(vget_low_f32(t1v), vget_low_f32(t3v)));
            vst1q_f32(sc4[2] + j, vcombine_f32(vget_high_f32(t0v), vget_high_f32(t2v)));
            vst1q_f32(sc4[3] + j, vcombine_f32(vget_high_f32(t1v), vget_high_f32(t3v)));
            if (j + 8u > tlen) vst1q_f32(m_t, vm_t);
            j += 4u;
            continue;
        }
#elif defined(__wasm_simd128__)
        if (mc == 4u && nj == 4u) {
            v128_t sv[4];
            v128_t bad = wasm_i32x4_splat(0);
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (uint32_t kj = 0u; kj < 4u; kj++) {
                v128_t s = wasm_f32x4_mul(wasm_v128_load(dots16 + kj * 4u), vscale);
                bad = wasm_v128_or(bad, wasm_i32x4_eq(wasm_v128_and(s, exp_m), exp_m));
                sv[kj] = s;
                vm_t = (j == 0u && kj == 0u) ? s : fa_fmax4_wasm(vm_t, s);
            }
            if (__builtin_expect(wasm_v128_any_true(bad), 0)) return AMPK_ERR_NONFINITE;
            v128_t t0v = wasm_i32x4_shuffle(sv[0], sv[1], 0, 4, 1, 5);
            v128_t t1v = wasm_i32x4_shuffle(sv[0], sv[1], 2, 6, 3, 7);
            v128_t t2v = wasm_i32x4_shuffle(sv[2], sv[3], 0, 4, 1, 5);
            v128_t t3v = wasm_i32x4_shuffle(sv[2], sv[3], 2, 6, 3, 7);
            wasm_v128_store(sc4[0] + j, wasm_i64x2_shuffle(t0v, t2v, 0, 2));
            wasm_v128_store(sc4[1] + j, wasm_i64x2_shuffle(t0v, t2v, 1, 3));
            wasm_v128_store(sc4[2] + j, wasm_i64x2_shuffle(t1v, t3v, 0, 2));
            wasm_v128_store(sc4[3] + j, wasm_i64x2_shuffle(t1v, t3v, 1, 3));
            if (j + 8u > tlen) wasm_v128_store(m_t, vm_t);
            j += 4u;
            continue;
        }
#endif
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
                sc4[rk][j + kj] = sj;
                m_t[rk] = (j + kj == 0u) ? sj : ampk_fmax(m_t[rk], sj);
            }
        }
        j += nj;
    }
    return AMPK_OK;
}

/* Full-mode F32 self-attention worker (Section 5.6, 64-pos KV tiles, 4-query-row K/V sharing):
 * stores running O directly in the non-overlapping v_out view and evaluates expdiff in-place in sc4
 * so stack usage stays ~6.5 KiB incl. pv4 callee (well below 16 KiB AMPK_STACK_TOUCH_BYTES). */
AMPK_FA_COLD
static int full_attn_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    const full_attn_ctx *c = (const full_attn_ctx *)p;
    const ampk_model *m = c->m;
    uint32_t heads = ampk_meta32(&m->pi, AMPK_M_HEADS);
    uint32_t kvh = ampk_meta32(&m->pi, AMPK_M_KV_HEADS);
    uint32_t hd = ampk_meta32(&m->pi, AMPK_M_HEAD_DIM);
    uint32_t qpk = heads / kvh;
    float sc4[4][64], ot4[4][256];
    if (m->record_sp && m->pool && tid > 0u) m->record_sp(m->pool, tid, (uintptr_t)&ot4[0][0]);

    for (uint32_t item = begin; item < end; item++) {
        uint32_t r0 = (item / kvh) * 4u;
        uint32_t mc = (c->rows - r0 < 4u) ? (c->rows - r0) : 4u;
        uint32_t kh = item % kvh;
        size_t koff_b = (size_t)kh * hd * sizeof(float);
        const uint8_t *k_head = c->k_base + koff_b;
        const uint8_t *v_head = c->v_base + koff_b;
        for (uint32_t qi = 0u; qi < qpk; qi++) {
            uint32_t qh = kh * qpk + qi;
            size_t qoff_b = (size_t)qh * hd * sizeof(float);
            const float *q_ptrs[4];
            float *o_ptrs[4];
            for (uint32_t rk = 0u; rk < mc; rk++) {
                const uint8_t *qr = c->q_fixed ? (const uint8_t *)c->q_fixed
                                               : (c->q_base + (uint64_t)(r0 + rk) * c->q_stride);
                q_ptrs[rk] = (const float *)(const void *)(qr + qoff_b);
                o_ptrs[rk] = (float *)(void *)(c->o_base + (uint64_t)(r0 + rk) * c->o_stride + qoff_b);
            }
            for (uint32_t rk = mc; rk < 4u; rk++) q_ptrs[rk] = q_ptrs[0];
            float M[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            float L[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            for (uint32_t t0 = 0u; t0 < c->t_src; t0 += 64u) {
                uint32_t tlen = (c->t_src - t0 < 64u) ? (c->t_src - t0) : 64u;
                float m_t[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                int rc = full_attn_qk_tile(c, k_head, q_ptrs, mc, hd, t0, tlen, sc4, m_t);
                if (rc != AMPK_OK) return rc;
                float l_t[4];
                for (uint32_t rk = 0u; rk < mc; rk++) {
                    ampk_expdiff_row_f32(sc4[rk], m_t[rk], tlen);
                    l_t[rk] = ampk_sum_f32(sc4[rk], tlen);
                }
                const uint8_t *v_t0 = v_head + (uint64_t)t0 * c->v_stride;
#if defined(__aarch64__) || defined(__wasm_simd128__)
                if (mc == 4u) {
#if defined(__aarch64__)
                    full_attn_pv4_neon(v_t0, c->v_stride, sc4, tlen, hd, ot4);
#else
                    full_attn_pv4_wasm(v_t0, c->v_stride, sc4, tlen, hd, ot4);
#endif
                } else
#endif
                {
                    for (uint32_t rk = 0u; rk < mc; rk++) {
                        AMPK_MEMSET(ot4[rk], 0, (size_t)hd * sizeof(float));
                    }
                    for (uint32_t jv = 0u; jv < tlen; jv++) {
                        const float *vp = (const float *)(const void *)(v_t0 + (uint64_t)jv * c->v_stride);
                        for (uint32_t rk = 0u; rk < mc; rk++) attn_acc_v_f32(ot4[rk], vp, sc4[rk][jv], hd);
                    }
                }
                for (uint32_t rk = 0u; rk < mc; rk++) {
                    if (t0 == 0u) {
                        M[rk] = m_t[rk];
                        L[rk] = l_t[rk];
                        AMPK_MEMCPY(o_ptrs[rk], ot4[rk], (size_t)hd * sizeof(float));
                    } else {
                        float m_new = ampk_fmax(M[rk], m_t[rk]);
                        float a = fa_expdiff(M[rk], m_new);
                        float b = fa_expdiff(m_t[rk], m_new);
                        L[rk] = L[rk] * a + l_t[rk] * b;
                        ampk_attn_rescale_f32(o_ptrs[rk], ot4[rk], a, b, hd);
                        M[rk] = m_new;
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
    uint32_t rgrps = (rows + 3u) / 4u;
    return ampk_run_par(m, rgrps * kvh, full_attn_worker, &c);
}
