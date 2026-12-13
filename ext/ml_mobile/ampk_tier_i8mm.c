/* AMPK I8MM tier: ARMv8.2-A register-resident packed-A smmla GEMM (8x4 Q8_0 across up to 16 row-groups,
 * 4x8 Q4_K & Q6_K across up to 16 row-groups) + zero-waste sdot 8x1 Q8_0 decode (docs/ALIEN-ML-MOBILE-DESIGN.md,
 * Sections 4.3, 7.1, 8.1 and 8.2). Built with -march=armv8.2-a+dotprod+i8mm; dispatch selects it only
 * when the CPU reports BOTH DotProd and I8MM. */
#include "ampk_kernels.h"

#if defined(__aarch64__)
#if !defined(__ARM_FEATURE_DOTPROD) || !defined(__ARM_FEATURE_MATMUL_INT8)
#error "ampk_tier_i8mm.c needs -march=armv8.2-a+dotprod+i8mm"
#endif

#include <arm_neon.h>

#include "ampk_neon_f16.h"

/* Zip two 16-byte signed vectors into two 2x8 I8MM matrices: lo=[a[0..7],b[0..7]], hi=[a[8..15],b[8..15]]. */
static inline __attribute__((always_inline))
void i8mm_zip_2x8(int8x16_t a, int8x16_t b, int8x16_t *lo, int8x16_t *hi) {
    int64x2_t a64 = vreinterpretq_s64_s8(a), b64 = vreinterpretq_s64_s8(b);
    *lo = vreinterpretq_s8_s64(vzip1q_s64(a64, b64));
    *hi = vreinterpretq_s8_s64(vzip2q_s64(a64, b64));
}

/* Pack 4 binary16 values from 4 unaligned byte pointers into float32x4_t via ld1 {v.h}[i] + fcvtl. */
static inline __attribute__((always_inline))
float32x4_t i8mm_f16x4_ptrs(const uint8_t *p0, const uint8_t *p1, const uint8_t *p2, const uint8_t *p3) {
    uint16x4_t v = vdup_n_u16(0);
    v = vset_lane_u16(ampk_load_u16(p0), v, 0);
    v = vset_lane_u16(ampk_load_u16(p1), v, 1);
    v = vset_lane_u16(ampk_load_u16(p2), v, 2);
    v = vset_lane_u16(ampk_load_u16(p3), v, 3);
    return vcvt_f32_f16(vreinterpret_f16_u16(v));
}

/* Load 4 rows' Q4_K (d, dmin) f16 pairs via 4 x 32-bit loads + uzp + fcvtl (zero byte-splitting). */
static inline __attribute__((always_inline))
void i8mm_q4k_load_dm(const uint8_t *h0, const uint8_t *h1, const uint8_t *h2, const uint8_t *h3,
                      float32x4_t *vdw, float32x4_t *vdm) {
    uint32x4_t dh = vdupq_n_u32(0);
    dh = vsetq_lane_u32(ampk_load_u32(h0), dh, 0);
    dh = vsetq_lane_u32(ampk_load_u32(h1), dh, 1);
    dh = vsetq_lane_u32(ampk_load_u32(h2), dh, 2);
    dh = vsetq_lane_u32(ampk_load_u32(h3), dh, 3);
    uint16x8_t u16 = vreinterpretq_u16_u32(dh);
    *vdw = vcvt_f32_f16(vreinterpret_f16_u16(vuzp1_u16(vget_low_u16(u16), vget_high_u16(u16))));
    *vdm = vcvt_f32_f16(vreinterpret_f16_u16(vuzp2_u16(vget_low_u16(u16), vget_high_u16(u16))));
}

/* Pack 4 int32 lanes into int32x4_t purely in registers (zero stack store-to-load stall). */
static inline __attribute__((always_inline))
int32x4_t i8mm_s32x4_regs(int32_t a, int32_t b, int32_t c, int32_t d) {
    uint64_t lo = (uint64_t)(uint32_t)a | ((uint64_t)(uint32_t)b << 32);
    uint64_t hi = (uint64_t)(uint32_t)c | ((uint64_t)(uint32_t)d << 32);
    return vreinterpretq_s32_u64(vcombine_u64(vcreate_u64(lo), vcreate_u64(hi)));
}

/* One 4-row half (lo: off=0, hi: off=32) of a Layout-2 Q8_0 block (16 smmla, 4 accs -> 0 spills with 16 float accs). */
static inline __attribute__((always_inline))
void i8mm_q8_rg_half(const uint8_t *wb, unsigned woff, const uint8_t *ws_h, const int8_t *ap_b, float32x4_t vda,
                     float32x4_t *r0, float32x4_t *r1, float32x4_t *r2, float32x4_t *r3) {
    int32x4_t z = vdupq_n_s32(0), a00 = z, a10 = z, a01 = z, a11 = z;
#define I8MM_Q8_HCHUNK(BO_, AO_) do { \
    int8x16_t av0_ = vld1q_s8(ap_b + (AO_)), av1_ = vld1q_s8(ap_b + (AO_) + 16u); \
    int8x16_t w0_ = vld1q_s8((const int8_t *)(wb + (BO_) + woff)); \
    int8x16_t w1_ = vld1q_s8((const int8_t *)(wb + (BO_) + woff + 16u)); \
    a00 = vmmlaq_s32(a00, w0_, av0_); a10 = vmmlaq_s32(a10, w1_, av0_); \
    a01 = vmmlaq_s32(a01, w0_, av1_); a11 = vmmlaq_s32(a11, w1_, av1_); \
} while (0)
    I8MM_Q8_HCHUNK(0u, 0u);
    I8MM_Q8_HCHUNK(64u, 32u);
    I8MM_Q8_HCHUNK(128u, 64u);
    I8MM_Q8_HCHUNK(192u, 96u);
#undef I8MM_Q8_HCHUNK
    float32x4_t dw = ampk_neon_f16x4_to_f32x4(ws_h);
    *r0 = vaddq_f32(*r0, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a00, a10)), vmulq_laneq_f32(dw, vda, 0)));
    *r1 = vaddq_f32(*r1, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a00, a10)), vmulq_laneq_f32(dw, vda, 1)));
    *r2 = vaddq_f32(*r2, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a01, a11)), vmulq_laneq_f32(dw, vda, 2)));
    *r3 = vaddq_f32(*r3, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a01, a11)), vmulq_laneq_f32(dw, vda, 3)));
}

/* Pack 4 tokens' K_TILE <= 32 blocks into contiguous 2x8 I8MM slices ap[kb][128] + da[kb][4]. */
__attribute__((noinline))
static void i8mm_q8_rg_pack_a(const uint8_t *const a_ptrs[4], size_t b0, size_t kb,
                              int8_t ap[32][128], float da[32][4]) {
    size_t ao = b0 * AMPK_A8_32_BYTES;
    const uint8_t *x0 = a_ptrs[0] + ao, *x1 = a_ptrs[1] + ao;
    const uint8_t *x2 = a_ptrs[2] + ao, *x3 = a_ptrs[3] + ao;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t b = 0u; b < kb; b++) {
        vst1q_f32(da[b], i8mm_f16x4_ptrs(x0, x1, x2, x3));
        int8x16_t l0, h0, l1, h1;
        i8mm_zip_2x8(vld1q_s8((const int8_t *)(x0 + 4u)),  vld1q_s8((const int8_t *)(x1 + 4u)),  &l0, &h0);
        i8mm_zip_2x8(vld1q_s8((const int8_t *)(x2 + 4u)),  vld1q_s8((const int8_t *)(x3 + 4u)),  &l1, &h1);
        vst1q_s8(ap[b] + 0u,  l0); vst1q_s8(ap[b] + 16u, l1);
        vst1q_s8(ap[b] + 32u, h0); vst1q_s8(ap[b] + 48u, h1);
        i8mm_zip_2x8(vld1q_s8((const int8_t *)(x0 + 20u)), vld1q_s8((const int8_t *)(x1 + 20u)), &l0, &h0);
        i8mm_zip_2x8(vld1q_s8((const int8_t *)(x2 + 20u)), vld1q_s8((const int8_t *)(x3 + 20u)), &l1, &h1);
        vst1q_s8(ap[b] + 64u, l0); vst1q_s8(ap[b] + 80u, l1);
        vst1q_s8(ap[b] + 96u, h0); vst1q_s8(ap[b] + 112u, h1);
        x0 += AMPK_A8_32_BYTES; x1 += AMPK_A8_32_BYTES;
        x2 += AMPK_A8_32_BYTES; x3 += AMPK_A8_32_BYTES;
    }
}

/* Static register-resident single-sweep Layout-2 Q8_0 core (requires m == 4, 1 <= n_rg <= max_rg, nb > 0;
 * splits 8 rows into lo4/hi4 half-groups so BOTH even+odd float accs (8 regs) stay in v0..v7 with 0 spills,
 * streaming all 64B cache lines of wq sequentially in half=0 (L1D hit in half=1) and unrolling b+=2). */
__attribute__((noinline))
static void i8mm_dot_q8_0_l2_rg_core(const uint8_t *wq, const uint8_t *ws,
                                     size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t nb, float *out) {
    int8_t ap[32][128];
    float da[32][4];
    float acc[8][2][2][4][4];
    for (size_t b0 = 0u; b0 < nb; b0 += 32u) {
        size_t kb = (nb - b0 < 32u) ? (nb - b0) : 32u;
        int is_first = (b0 == 0u), is_last = (b0 + kb == nb);
        i8mm_q8_rg_pack_a(a_ptrs, b0, kb, ap, da);
        const uint8_t *wqb = wq + b0 * 256u;
        const uint8_t *wsb = ws + b0 * 16u;
        for (size_t rg = 0u; rg < n_rg; rg++) {
            float32x4_t zf = vdupq_n_f32(0.0f);
            float *dst = out + rg * 32u;
            if (rg + 1u < n_rg) {
                __builtin_prefetch(wqb + q_rg_bytes, 0, 0);
                __builtin_prefetch(wsb + s_rg_bytes, 0, 0);
            }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned half = 0u; half < 2u; half++) {
                float32x4_t e0, e1, e2, e3, o0, o1, o2, o3;
                if (is_first) {
                    e0 = zf; e1 = zf; e2 = zf; e3 = zf;
                    o0 = zf; o1 = zf; o2 = zf; o3 = zf;
                } else {
                    e0 = vld1q_f32(acc[rg][half][0][0]); e1 = vld1q_f32(acc[rg][half][0][1]);
                    e2 = vld1q_f32(acc[rg][half][0][2]); e3 = vld1q_f32(acc[rg][half][0][3]);
                    o0 = vld1q_f32(acc[rg][half][1][0]); o1 = vld1q_f32(acc[rg][half][1][1]);
                    o2 = vld1q_f32(acc[rg][half][1][2]); o3 = vld1q_f32(acc[rg][half][1][3]);
                }
                const uint8_t *wh = wqb + half * 32u;
                const uint8_t *sh = wsb + half * 8u;
                size_t b = 0u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (; b + 1u < kb; b += 2u) {
                    if (half == 0u && b + 3u < kb) {
                        const uint8_t *pf = wqb + (b + 2u) * 256u;
                        __builtin_prefetch(pf + 0u,   0, 0);
                        __builtin_prefetch(pf + 128u, 0, 0);
                        __builtin_prefetch(pf + 256u, 0, 0);
                        __builtin_prefetch(pf + 384u, 0, 0);
                        __builtin_prefetch(wsb + (b + 2u) * 16u, 0, 0);
                    }
                    i8mm_q8_rg_half(wh + b * 256u, 0u, sh + b * 16u, ap[b], vld1q_f32(da[b]),
                                    &e0, &e1, &e2, &e3);
                    i8mm_q8_rg_half(wh + (b + 1u) * 256u, 0u, sh + (b + 1u) * 16u,
                                    ap[b + 1u], vld1q_f32(da[b + 1u]), &o0, &o1, &o2, &o3);
                }
                if (b < kb) {
                    i8mm_q8_rg_half(wh + b * 256u, 0u, sh + b * 16u, ap[b], vld1q_f32(da[b]),
                                    &e0, &e1, &e2, &e3);
                }
                if (is_last) {
                    float *dh = dst + half * 4u;
                    vst1q_f32(dh + 0u,  vaddq_f32(e0, o0));
                    vst1q_f32(dh + 8u,  vaddq_f32(e1, o1));
                    vst1q_f32(dh + 16u, vaddq_f32(e2, o2));
                    vst1q_f32(dh + 24u, vaddq_f32(e3, o3));
                } else {
                    vst1q_f32(acc[rg][half][0][0], e0); vst1q_f32(acc[rg][half][0][1], e1);
                    vst1q_f32(acc[rg][half][0][2], e2); vst1q_f32(acc[rg][half][0][3], e3);
                    vst1q_f32(acc[rg][half][1][0], o0); vst1q_f32(acc[rg][half][1][1], o1);
                    vst1q_f32(acc[rg][half][1][2], o2); vst1q_f32(acc[rg][half][1][3], o3);
                }
            }
            if (rg + 1u < n_rg) {
                wqb += q_rg_bytes;
                wsb += s_rg_bytes;
            }
        }
    }
}

#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void i8mm_dot_q8_0_l2_single(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out) {
    if (m == 0u) return;
    if (nb == 0u) {
        for (size_t i = 0u; i < m * 8u; i++) out[i] = 0.0f;
        return;
    }
    size_t t0 = 0u;
    for (; t0 + 4u <= m; t0 += 4u) {
        i8mm_dot_q8_0_l2_rg_core(wq, ws, 0u, 0u, 1u, a_ptrs + t0, nb, out + t0 * 8u);
    }
    if (t0 < m) ampk_dot_q8_0_l2_a8_32_dotprod(wq, ws, a_ptrs + t0, m - t0, nb, out + t0 * 8u);
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q8_0_l2_rg_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws,
                                    size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) {
        for (size_t i = 0u; i < n_rg * m * 8u; i++) out[i] = 0.0f;
        return;
    }
    size_t max_rg = (nb <= 32u) ? 16u : 8u;
    if (m == 4u && n_rg <= max_rg) {
        i8mm_dot_q8_0_l2_rg_core(wq, ws, q_rg_bytes, s_rg_bytes, n_rg, a_ptrs, nb, out);
        return;
    }
    for (size_t rg = 0u; rg < n_rg; rg++) {
        i8mm_dot_q8_0_l2_single(wq + rg * q_rg_bytes, ws + rg * s_rg_bytes, a_ptrs, m, nb, out + rg * m * 8u);
    }
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q8_0_l2_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out) {
    i8mm_dot_q8_0_l2_single(wq, ws, a_ptrs, m, nb, out);
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q4_0_l2_a8_32_i8mm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out) {
    if (m == 0u) return;
    if (nb == 0u) {
        ampk_dot_q4_0_l2_a8_32_dotprod(wq, ws, a_ptrs, m, 0u, out);
        return;
    }
    size_t t0 = 0u;
    const uint8x16_t hi_mask = vdupq_n_u8(0xF0u);
    for (; t0 + 2u <= m; t0 += 2u) {
            const uint8_t *a0 = a_ptrs[t0], *a1 = a_ptrs[t0 + 1u];
            float *dst = out + t0 * 8u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned h = 0u; h < 2u; h++) {
                float32x4_t zf = vdupq_n_f32(0.0f);
                float32x4_t e0 = zf, e1 = zf, o0 = zf, o1 = zf;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (size_t b = 0u; b < nb; b++) {
                    const uint8_t *wb = wq + b * 128u + h * 32u;
                    size_t ao = b * AMPK_A8_32_BYTES;
                    int8x16_t al0, al1, ah0, ah1;
                    i8mm_zip_2x8(vld1q_s8((const int8_t *)(a0 + ao + 4u)),
                                 vld1q_s8((const int8_t *)(a1 + ao + 4u)), &al0, &al1);
                    i8mm_zip_2x8(vld1q_s8((const int8_t *)(a0 + ao + 20u)),
                                 vld1q_s8((const int8_t *)(a1 + ao + 20u)), &ah0, &ah1);
                    int32x4_t z = vdupq_n_s32(0), s0 = z, s1 = z;
                    uint8x16_t p0 = vld1q_u8(wb + 0u),  p1 = vld1q_u8(wb + 16u);
                    s0 = vmmlaq_s32(vmmlaq_s32(s0, vreinterpretq_s8_u8(vshlq_n_u8(p0, 4)), al0),
                                    vreinterpretq_s8_u8(vandq_u8(p0, hi_mask)), ah0);
                    s1 = vmmlaq_s32(vmmlaq_s32(s1, vreinterpretq_s8_u8(vshlq_n_u8(p1, 4)), al0),
                                    vreinterpretq_s8_u8(vandq_u8(p1, hi_mask)), ah0);
                    uint8x16_t p2 = vld1q_u8(wb + 64u), p3 = vld1q_u8(wb + 80u);
                    s0 = vmmlaq_s32(vmmlaq_s32(s0, vreinterpretq_s8_u8(vshlq_n_u8(p2, 4)), al1),
                                    vreinterpretq_s8_u8(vandq_u8(p2, hi_mask)), ah1);
                    s1 = vmmlaq_s32(vmmlaq_s32(s1, vreinterpretq_s8_u8(vshlq_n_u8(p3, 4)), al1),
                                    vreinterpretq_s8_u8(vandq_u8(p3, hi_mask)), ah1);
                    float32x4_t dw = ampk_neon_f16x4_to_f32x4(ws + b * 16u + h * 8u);
                    float da0 = ampk_neon_f16_to_f32(ampk_load_u16(a0 + ao));
                    float da1 = ampk_neon_f16_to_f32(ampk_load_u16(a1 + ao));
                    float32x4_t t0v = vmulq_f32(vcvtq_f32_s32(vshrq_n_s32(vuzp1q_s32(s0, s1), 4)), vmulq_n_f32(dw, da0));
                    float32x4_t t1v = vmulq_f32(vcvtq_f32_s32(vshrq_n_s32(vuzp2q_s32(s0, s1), 4)), vmulq_n_f32(dw, da1));
                    if (b & 1u) { o0 = vaddq_f32(o0, t0v); o1 = vaddq_f32(o1, t1v); }
                    else        { e0 = vaddq_f32(e0, t0v); e1 = vaddq_f32(e1, t1v); }
                }
                vst1q_f32(dst + h * 4u,      vaddq_f32(e0, o0));
                vst1q_f32(dst + h * 4u + 8u, vaddq_f32(e1, o1));
            }
        }
    if (t0 < m) ampk_dot_q4_0_l2_a8_32_dotprod(wq, ws, a_ptrs + t0, m - t0, nb, out + t0 * 8u);
}

/* Register-only 64-bit unpack of Q4_K 8 scales or 8 mins (split to avoid spilling mins across smmla loop). */
static inline __attribute__((always_inline)) uint64_t i8mm_q4k_unpack_sc(const uint8_t *sc12) {
    uint32_t u0 = ampk_load_u32(sc12), u2 = ampk_load_u32(sc12 + 8u);
    return (uint64_t)(u0 & 0x3F3F3F3Fu) | ((uint64_t)((u2 & 0x0F0F0F0Fu) | ((u0 >> 2) & 0x30303030u)) << 32);
}

static inline __attribute__((always_inline)) uint64_t i8mm_q4k_unpack_mn(const uint8_t *sc12) {
    uint32_t u1 = ampk_load_u32(sc12 + 4u), u2 = ampk_load_u32(sc12 + 8u);
    return (uint64_t)(u1 & 0x3F3F3F3Fu) | ((uint64_t)(((u2 >> 4) & 0x0F0F0F0Fu) | ((u1 >> 2) & 0x30303030u)) << 32);
}

static inline int32x4_t i8mm_hsum4(int32x4_t s0, int32x4_t s1, int32x4_t s2, int32x4_t s3) {
    return vpaddq_s32(vpaddq_s32(s0, s1), vpaddq_s32(s2, s3));
}

/* Vectorized horizontal sum of 4 tokens' 16 int8 lanes * 32 -> int32x4_t (zero NEON->GPR fmov stalls). */
static inline __attribute__((always_inline))
int32x4_t i8mm_sum4_s8x16_mul32(int8x16_t x0, int8x16_t x1, int8x16_t x2, int8x16_t x3) {
    int16x8_t p01 = vpaddq_s16(vpaddlq_s8(x0), vpaddlq_s8(x1));
    int16x8_t p23 = vpaddq_s16(vpaddlq_s8(x2), vpaddlq_s8(x3));
    int32x4_t s4 = vpaddq_s32(vpaddlq_s16(p01), vpaddlq_s16(p23));
    return vshlq_n_s32(s4, 5);
}

/* Pack 8 tokens' one A8_256 superblock at byte offset ao into ap[16][128] + da[8] + optional bs[8][8] / b32[16][8]. */
__attribute__((noinline))
static void i8mm_pack_a8_256_8t(const uint8_t *const a_ptrs[8], size_t ao, int16_t bs_out[8][8],
                                int8_t ap[16][128], float da[8], int32_t b32[16][8]) {
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (unsigned tk = 0u; tk < 8u; tk++) {
        const uint8_t *ab = a_ptrs[tk] + ao;
        da[tk] = ampk_bits_f32(ampk_load_u32(ab));
        if (bs_out) vst1q_s16(bs_out[tk], vreinterpretq_s16_u8(vld1q_u8(ab + 4u)));
    }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (unsigned h = 0u; h < 2u; h++) {
        const uint8_t *p0 = a_ptrs[h * 4u + 0u] + ao + 20u;
        const uint8_t *p1 = a_ptrs[h * 4u + 1u] + ao + 20u;
        const uint8_t *p2 = a_ptrs[h * 4u + 2u] + ao + 20u;
        const uint8_t *p3 = a_ptrs[h * 4u + 3u] + ao + 20u;
        unsigned ap_o = h * 64u, b_o = h * 4u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned sl = 0u; sl < 16u; sl++) {
            unsigned qo = sl * 16u;
            int8x16_t x0 = vld1q_s8((const int8_t *)(p0 + qo)), x1 = vld1q_s8((const int8_t *)(p1 + qo));
            int8x16_t x2 = vld1q_s8((const int8_t *)(p2 + qo)), x3 = vld1q_s8((const int8_t *)(p3 + qo));
            if (b32) vst1q_s32(b32[sl] + b_o, i8mm_sum4_s8x16_mul32(x0, x1, x2, x3));
            int8x16_t lo, hi;
            i8mm_zip_2x8(x0, x1, &lo, &hi); vst1q_s8(ap[sl] + ap_o + 0u,  lo); vst1q_s8(ap[sl] + ap_o + 16u, hi);
            i8mm_zip_2x8(x2, x3, &lo, &hi); vst1q_s8(ap[sl] + ap_o + 32u, lo); vst1q_s8(ap[sl] + ap_o + 48u, hi);
        }
    }
}

/* Inline register-resident 16-byte 4-row x 8-token packed-A smmla (16 smmla, 0 spills, 0 vzip on A). */
#define I8MM_4X8_PK_ACC(W0_, W1_, W2_, W3_, AP_) do { \
    int8x16_t w01a_, w01b_, w23a_, w23b_, a0_, a1_; \
    const int8_t *p_ = (AP_); \
    i8mm_zip_2x8((W0_), (W1_), &w01a_, &w01b_); \
    i8mm_zip_2x8((W2_), (W3_), &w23a_, &w23b_); \
    a0_ = vld1q_s8(p_ + 0u);  a1_ = vld1q_s8(p_ + 16u); \
    m01_0 = vmmlaq_s32(vmmlaq_s32(m01_0, w01a_, a0_), w01b_, a1_); \
    m23_0 = vmmlaq_s32(vmmlaq_s32(m23_0, w23a_, a0_), w23b_, a1_); \
    a0_ = vld1q_s8(p_ + 32u); a1_ = vld1q_s8(p_ + 48u); \
    m01_1 = vmmlaq_s32(vmmlaq_s32(m01_1, w01a_, a0_), w01b_, a1_); \
    m23_1 = vmmlaq_s32(vmmlaq_s32(m23_1, w23a_, a0_), w23b_, a1_); \
    a0_ = vld1q_s8(p_ + 64u); a1_ = vld1q_s8(p_ + 80u); \
    m01_2 = vmmlaq_s32(vmmlaq_s32(m01_2, w01a_, a0_), w01b_, a1_); \
    m23_2 = vmmlaq_s32(vmmlaq_s32(m23_2, w23a_, a0_), w23b_, a1_); \
    a0_ = vld1q_s8(p_ + 96u); a1_ = vld1q_s8(p_ + 112u); \
    m01_3 = vmmlaq_s32(vmmlaq_s32(m01_3, w01a_, a0_), w01b_, a1_); \
    m23_3 = vmmlaq_s32(vmmlaq_s32(m23_3, w23a_, a0_), w23b_, a1_); \
} while (0)

#define I8MM_4X8_MLA(VSC_) do { \
    vss0 = vmlaq_s32(vss0, vuzp1q_s32(m01_0, m23_0), (VSC_)); \
    vss1 = vmlaq_s32(vss1, vuzp2q_s32(m01_0, m23_0), (VSC_)); \
    vss2 = vmlaq_s32(vss2, vuzp1q_s32(m01_1, m23_1), (VSC_)); \
    vss3 = vmlaq_s32(vss3, vuzp2q_s32(m01_1, m23_1), (VSC_)); \
    vss4 = vmlaq_s32(vss4, vuzp1q_s32(m01_2, m23_2), (VSC_)); \
    vss5 = vmlaq_s32(vss5, vuzp2q_s32(m01_2, m23_2), (VSC_)); \
    vss6 = vmlaq_s32(vss6, vuzp1q_s32(m01_3, m23_3), (VSC_)); \
    vss7 = vmlaq_s32(vss7, vuzp2q_s32(m01_3, m23_3), (VSC_)); \
} while (0)

#define I8MM_4X8_MLA_SUB(VSC_, B32_) do { \
    int32x4_t b03_ = vld1q_s32((B32_) + 0u), b47_ = vld1q_s32((B32_) + 4u); \
    vss0 = vmlaq_s32(vss0, vsubq_s32(vuzp1q_s32(m01_0, m23_0), vdupq_laneq_s32(b03_, 0)), (VSC_)); \
    vss1 = vmlaq_s32(vss1, vsubq_s32(vuzp2q_s32(m01_0, m23_0), vdupq_laneq_s32(b03_, 1)), (VSC_)); \
    vss2 = vmlaq_s32(vss2, vsubq_s32(vuzp1q_s32(m01_1, m23_1), vdupq_laneq_s32(b03_, 2)), (VSC_)); \
    vss3 = vmlaq_s32(vss3, vsubq_s32(vuzp2q_s32(m01_1, m23_1), vdupq_laneq_s32(b03_, 3)), (VSC_)); \
    vss4 = vmlaq_s32(vss4, vsubq_s32(vuzp1q_s32(m01_2, m23_2), vdupq_laneq_s32(b47_, 0)), (VSC_)); \
    vss5 = vmlaq_s32(vss5, vsubq_s32(vuzp2q_s32(m01_2, m23_2), vdupq_laneq_s32(b47_, 1)), (VSC_)); \
    vss6 = vmlaq_s32(vss6, vsubq_s32(vuzp1q_s32(m01_3, m23_3), vdupq_laneq_s32(b47_, 2)), (VSC_)); \
    vss7 = vmlaq_s32(vss7, vsubq_s32(vuzp2q_s32(m01_3, m23_3), vdupq_laneq_s32(b47_, 3)), (VSC_)); \
} while (0)

/* Compute all 8 tokens' 4-row Q4_K float32x4 terms into eo[rg][s&1] (1 call per rg, 0 memset at -Os). */
__attribute__((noinline))
static void i8mm_q4k_term(int16x8_t vm0, int16x8_t vm1, int16x8_t vm2, int16x8_t vm3,
                          float32x4_t vdw, float32x4_t vdm, const int32x4_t vss[8],
                          const int16_t bs[8][8], const float da[8], float eo_rg[2][8][4], size_t s) {
    float32x4_t zf = vdupq_n_f32(0.0f);
    float (*dst_b)[4] = eo_rg[s & 1u];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (unsigned tk = 0u; tk < 8u; tk++) {
        int16x8_t b = vld1q_s16(bs[tk]);
        int32x4_t vsm = i8mm_hsum4(
            vmlal_s16(vmull_s16(vget_low_s16(vm0), vget_low_s16(b)), vget_high_s16(vm0), vget_high_s16(b)),
            vmlal_s16(vmull_s16(vget_low_s16(vm1), vget_low_s16(b)), vget_high_s16(vm1), vget_high_s16(b)),
            vmlal_s16(vmull_s16(vget_low_s16(vm2), vget_low_s16(b)), vget_high_s16(vm2), vget_high_s16(b)),
            vmlal_s16(vmull_s16(vget_low_s16(vm3), vget_low_s16(b)), vget_high_s16(vm3), vget_high_s16(b)));
        float32x4_t vt = vsubq_f32(vmulq_f32(vcvtq_f32_s32(vss[tk]), vmulq_n_f32(vdw, da[tk])),
                                   vmulq_f32(vcvtq_f32_s32(vsm), vmulq_n_f32(vdm, da[tk])));
        if (s == 0u) {
            vst1q_f32(dst_b[tk], vaddq_f32(zf, vt));
            vst1q_f32(eo_rg[1][tk], zf);
        } else {
            vst1q_f32(dst_b[tk], vaddq_f32(vld1q_f32(dst_b[tk]), vt));
        }
    }
}

/* Shared compact even+odd epilogue for batched Q4_K / Q6_K I8MM kernels (0-ULP, strict C11 qualifiers). */
#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void i8mm_qk_eo_store(float eo[][2][8][4], size_t n_rg, float *out) {
    for (size_t rg = 0u; rg < n_rg; rg++) {
        float *dst = out + rg * 32u;
        for (unsigned tk = 0u; tk < 8u; tk++) {
            vst1q_f32(dst + tk * 4u, vaddq_f32(vld1q_f32(eo[rg][0][tk]), vld1q_f32(eo[rg][1][tk])));
        }
    }
}

/* Register-resident batched 4-row x 8-token Q4_K I8MM core (requires m == 8, 1 <= n_rg <= 16, nb > 0). */
__attribute__((noinline))
static void i8mm_dot_q4_k_4r_core(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t nb, float *out) {
    const uint8x16_t low_mask = vdupq_n_u8(0x0Fu);
    const int32x4_t z = vdupq_n_s32(0);
    int8_t ap[16][128];
    int16_t bs[8][8];
    float da[8];
    float eo[16][2][8][4];
    for (size_t s = 0u; s < nb; s++) {
        i8mm_pack_a8_256_8t(a_ptrs, s * AMPK_A8_256_BYTES, bs, ap, da, NULL);
        const uint8_t *h0 = hdr + s * h_stride;
        const uint8_t *q0 = qs + s * q_stride;
        for (size_t rg = 0u; rg < n_rg; rg++) {
            const uint8_t *h1 = h0 + h_row_stride, *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
            const uint8_t *q1 = q0 + q_row_stride, *q2 = q1 + q_row_stride, *q3 = q2 + q_row_stride;
            if (rg + 1u < n_rg) {
                const uint8_t *nq0 = q3 + q_row_stride, *nq1 = nq0 + q_row_stride;
                const uint8_t *nq2 = nq1 + q_row_stride, *nq3 = nq2 + q_row_stride;
                const uint8_t *nh0 = h3 + h_row_stride, *nh1 = nh0 + h_row_stride;
                const uint8_t *nh2 = nh1 + h_row_stride, *nh3 = nh2 + h_row_stride;
                __builtin_prefetch(nq0, 0, 0); __builtin_prefetch(nq0 + 64u, 0, 0);
                __builtin_prefetch(nq1, 0, 0); __builtin_prefetch(nq1 + 64u, 0, 0);
                __builtin_prefetch(nq2, 0, 0); __builtin_prefetch(nq2 + 64u, 0, 0);
                __builtin_prefetch(nq3, 0, 0); __builtin_prefetch(nq3 + 64u, 0, 0);
                __builtin_prefetch(nh0, 0, 0); __builtin_prefetch(nh1, 0, 0);
                __builtin_prefetch(nh2, 0, 0); __builtin_prefetch(nh3, 0, 0);
            }
            uint8x8_t u0 = vcreate_u8(i8mm_q4k_unpack_sc(h0 + 4u));
            uint8x8_t u1 = vcreate_u8(i8mm_q4k_unpack_sc(h1 + 4u));
            uint8x8_t u2 = vcreate_u8(i8mm_q4k_unpack_sc(h2 + 4u));
            uint8x8_t u3 = vcreate_u8(i8mm_q4k_unpack_sc(h3 + 4u));
            uint8x8_t z01a = vzip1_u8(u0, u1), z01b = vzip2_u8(u0, u1);
            uint8x8_t z23a = vzip1_u8(u2, u3), z23b = vzip2_u8(u2, u3);
            uint8x16_t sc_01 = vreinterpretq_u8_u16(vcombine_u16(
                vzip1_u16(vreinterpret_u16_u8(z01a), vreinterpret_u16_u8(z23a)),
                vzip2_u16(vreinterpret_u16_u8(z01a), vreinterpret_u16_u8(z23a))));
            uint8x16_t sc_23 = vreinterpretq_u8_u16(vcombine_u16(
                vzip1_u16(vreinterpret_u16_u8(z01b), vreinterpret_u16_u8(z23b)),
                vzip2_u16(vreinterpret_u16_u8(z01b), vreinterpret_u16_u8(z23b))));
            int32x4_t vss0 = z, vss1 = z, vss2 = z, vss3 = z, vss4 = z, vss5 = z, vss6 = z, vss7 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned sb = 0u; sb < 8u; sb++) {
                unsigned qo = (sb >> 1) * 32u, sl = sb * 2u;
                int8x16_t vsh = vdupq_n_s8((int8_t)(-((int)(sb & 1u) << 2)));
                int32x4_t m01_0 = z, m01_1 = z, m01_2 = z, m01_3 = z;
                int32x4_t m23_0 = z, m23_1 = z, m23_2 = z, m23_3 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (unsigned h16 = 0u; h16 < 2u; h16++) {
                    unsigned qoff = qo + h16 * 16u;
                    I8MM_4X8_PK_ACC(vreinterpretq_s8_u8(vandq_u8(vshlq_u8(vld1q_u8(q0 + qoff), vsh), low_mask)),
                                    vreinterpretq_s8_u8(vandq_u8(vshlq_u8(vld1q_u8(q1 + qoff), vsh), low_mask)),
                                    vreinterpretq_s8_u8(vandq_u8(vshlq_u8(vld1q_u8(q2 + qoff), vsh), low_mask)),
                                    vreinterpretq_s8_u8(vandq_u8(vshlq_u8(vld1q_u8(q3 + qoff), vsh), low_mask)),
                                    ap[sl + h16]);
                }
                int32x4_t vsc = vreinterpretq_s32_u32(vmovl_u16(vget_low_u16(vmovl_u8(vget_low_u8(sc_01)))));
                sc_01 = vextq_u8(sc_01, sc_23, 4);
                sc_23 = vextq_u8(sc_23, sc_23, 4);
                I8MM_4X8_MLA(vsc);
            }
            float32x4_t vdw, vdm;
            i8mm_q4k_load_dm(h0, h1, h2, h3, &vdw, &vdm);
            int16x8_t vm0 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(i8mm_q4k_unpack_mn(h0 + 4u))));
            int16x8_t vm1 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(i8mm_q4k_unpack_mn(h1 + 4u))));
            int16x8_t vm2 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(i8mm_q4k_unpack_mn(h2 + 4u))));
            int16x8_t vm3 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(i8mm_q4k_unpack_mn(h3 + 4u))));
            int32x4_t vss_a[8] = {vss0, vss1, vss2, vss3, vss4, vss5, vss6, vss7};
            i8mm_q4k_term(vm0, vm1, vm2, vm3, vdw, vdm, vss_a, bs, da, eo[rg], s);
            if (rg + 1u < n_rg) {
                h0 = h3 + h_row_stride;
                q0 = q3 + q_row_stride;
            }
        }
    }
    i8mm_qk_eo_store(eo, n_rg, out);
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q4_k_4r_a8_256_i8mm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) { for (size_t i = 0u; i < n_rg * m * 4u; i++) out[i] = 0.0f; return; }
    if (m == 8u && n_rg <= 16u) {
        i8mm_dot_q4_k_4r_core(hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, nb, out);
        return;
    }
    ampk_dot_q4_k_4r_a8_256_dotprod(hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, m, nb, out);
}

/* Register-resident batched 4-row x 8-token Q6_K I8MM core (requires m == 8, 1 <= n_rg <= 16, nb > 0). */
__attribute__((noinline))
static void i8mm_dot_q6_k_4r_core(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t nb, float *out) {
    const uint8x16_t m0f = vdupq_n_u8(0x0Fu), m30 = vdupq_n_u8(0x30u);
    const int32x4_t z = vdupq_n_s32(0);
    int8_t ap[16][128];
    int32_t b32[16][8];
    float da[8];
    float eo[16][2][8][4];
    float32x4_t zf = vdupq_n_f32(0.0f);
    for (size_t s = 0u; s < nb; s++) {
        i8mm_pack_a8_256_8t(a_ptrs, s * AMPK_A8_256_BYTES, NULL, ap, da, b32);
        const uint8_t *h0 = hdr + s * h_stride;
        const uint8_t *q0 = qs + s * q_stride;
        for (size_t rg = 0u; rg < n_rg; rg++) {
            const uint8_t *h1 = h0 + h_row_stride, *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
            const uint8_t *q1 = q0 + q_row_stride, *q2 = q1 + q_row_stride, *q3 = q2 + q_row_stride;
            if (rg + 1u < n_rg) {
                const uint8_t *nq0 = q3 + q_row_stride, *nq1 = nq0 + q_row_stride;
                const uint8_t *nq2 = nq1 + q_row_stride, *nq3 = nq2 + q_row_stride;
                const uint8_t *nh0 = h3 + h_row_stride, *nh1 = nh0 + h_row_stride;
                const uint8_t *nh2 = nh1 + h_row_stride, *nh3 = nh2 + h_row_stride;
                __builtin_prefetch(nq0, 0, 0); __builtin_prefetch(nq0 + 128u, 0, 0);
                __builtin_prefetch(nq1, 0, 0); __builtin_prefetch(nq1 + 128u, 0, 0);
                __builtin_prefetch(nq2, 0, 0); __builtin_prefetch(nq2 + 128u, 0, 0);
                __builtin_prefetch(nq3, 0, 0); __builtin_prefetch(nq3 + 128u, 0, 0);
                __builtin_prefetch(nh0, 0, 0); __builtin_prefetch(nh1, 0, 0);
                __builtin_prefetch(nh2, 0, 0); __builtin_prefetch(nh3, 0, 0);
            }
            int32x4_t vss0 = z, vss1 = z, vss2 = z, vss3 = z, vss4 = z, vss5 = z, vss6 = z, vss7 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned sl = 0u; sl < 16u; sl++) {
                unsigned ql_off = ((sl & 8u) << 3) | ((sl & 3u) << 4);
                unsigned qh_off = 128u + ((sl & 8u) << 2) + ((sl & 1u) << 4);
                int8x16_t vslo = vdupq_n_s8((int8_t)(-(int)(sl & 4u)));
                int8x16_t vshi = vdupq_n_s8((int8_t)(4 - (int)(sl & 6u)));
                int8x16_t w0 = vreinterpretq_s8_u8(vbslq_u8(m30, vshlq_u8(vld1q_u8(q0 + qh_off), vshi),
                                                            vandq_u8(vshlq_u8(vld1q_u8(q0 + ql_off), vslo), m0f)));
                int8x16_t w1 = vreinterpretq_s8_u8(vbslq_u8(m30, vshlq_u8(vld1q_u8(q1 + qh_off), vshi),
                                                            vandq_u8(vshlq_u8(vld1q_u8(q1 + ql_off), vslo), m0f)));
                int8x16_t w2 = vreinterpretq_s8_u8(vbslq_u8(m30, vshlq_u8(vld1q_u8(q2 + qh_off), vshi),
                                                            vandq_u8(vshlq_u8(vld1q_u8(q2 + ql_off), vslo), m0f)));
                int8x16_t w3 = vreinterpretq_s8_u8(vbslq_u8(m30, vshlq_u8(vld1q_u8(q3 + qh_off), vshi),
                                                            vandq_u8(vshlq_u8(vld1q_u8(q3 + ql_off), vslo), m0f)));
                int32x4_t m01_0 = z, m01_1 = z, m01_2 = z, m01_3 = z;
                int32x4_t m23_0 = z, m23_1 = z, m23_2 = z, m23_3 = z;
                I8MM_4X8_PK_ACC(w0, w1, w2, w3, ap[sl]);
                int32x4_t vsc_ = i8mm_s32x4_regs((int8_t)h0[sl], (int8_t)h1[sl], (int8_t)h2[sl], (int8_t)h3[sl]);
                I8MM_4X8_MLA_SUB(vsc_, b32[sl]);
            }
            float32x4_t vdw = i8mm_f16x4_ptrs(h0 + 16u, h1 + 16u, h2 + 16u, h3 + 16u);
            int32x4_t vs_a[8] = {vss0, vss1, vss2, vss3, vss4, vss5, vss6, vss7};
            float (*dst_b)[4] = eo[rg][s & 1u];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned tk = 0u; tk < 8u; tk++) {
                float32x4_t vt = vmulq_f32(vcvtq_f32_s32(vs_a[tk]), vmulq_n_f32(vdw, da[tk]));
                if (s == 0u) {
                    vst1q_f32(dst_b[tk], vaddq_f32(zf, vt));
                    vst1q_f32(eo[rg][1][tk], zf);
                } else {
                    vst1q_f32(dst_b[tk], vaddq_f32(vld1q_f32(dst_b[tk]), vt));
                }
            }
            if (rg + 1u < n_rg) {
                h0 = h3 + h_row_stride;
                q0 = q3 + q_row_stride;
            }
        }
    }
    i8mm_qk_eo_store(eo, n_rg, out);
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q6_k_4r_a8_256_i8mm(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                  const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                  const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) { for (size_t i = 0u; i < n_rg * m * 4u; i++) out[i] = 0.0f; return; }
    if (m == 8u && n_rg <= 16u) {
        i8mm_dot_q6_k_4r_core(hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, nb, out);
        return;
    }
    ampk_dot_q6_k_4r_a8_256_dotprod(hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, m, nb, out);
}

const ampk_tier ampk_tier_i8mm = {
    "i8mm",
    ampk_quant_a8_32_neon,
    ampk_quant_a8_256_neon,
    ampk_dot_q8_0_a8_32_dotprod,
    ampk_dot_q8_0_4r_a8_32_dotprod,
    ampk_dot_q4_0_a8_32_dotprod,
    ampk_dot_q8_0_l1_a8_32_dotprod,
    ampk_dot_q8_0_l1_mt_a8_32_dotprod,
    ampk_dot_q4_0_l1_a8_32_dotprod,
    ampk_dot_q4_0_l1_mt_a8_32_dotprod,
    ampk_dot_q8_0_l2_a8_32_i8mm,
    ampk_dot_q8_0_l2_rg_a8_32_i8mm,
    ampk_dot_q4_0_l2_a8_32_i8mm,
    ampk_dot_q4_k_a8_256_dotprod,
    ampk_dot_q4_k_l3_a8_256_dotprod,
    ampk_dot_q4_k_mt_a8_256_dotprod,
    ampk_dot_q6_k_a8_256_dotprod,
    ampk_dot_q6_k_l3_a8_256_dotprod,
    ampk_dot_q6_k_mt_a8_256_dotprod,
    ampk_dot_q4_k_4r_a8_256_i8mm,
    ampk_dot_q6_k_4r_a8_256_i8mm,
    ampk_dot_f32_neon,
};
#else
/* Other targets compile this unit to nothing. */
typedef int ampk_tier_i8mm_absent;
#endif
