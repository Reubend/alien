/* The AArch64 Advanced SIMD kernels shared by the NEON and DotProd tiers (docs/ALIEN-ML-MOBILE-DESIGN.md,
 * Sections 4.3, 5.3, 5.4, 5.5 and 7.1). Each tier unit defines AMPK_NEON_TIER (its name suffix) and, for
 * DotProd, AMPK_NEON_DOTPROD, then includes this header once. Baseline-only kernels (A8_32, A8_256, f32)
 * are emitted once in the NEON unit and shared by DotProd and I8MM to minimize binary size. */
#ifndef AMPK_NEON_IMPL_H
#define AMPK_NEON_IMPL_H

#include <arm_neon.h>

#include "ampk_kernels.h"
#include "ampk_neon_f16.h"

#define AMPK_CAT2(a, b) a##b
#define AMPK_CAT(a, b) AMPK_CAT2(a, b)
#define AMPK_TIER_FN(name) AMPK_CAT(name, AMPK_NEON_TIER)

/* Mark cold/fallback dot paths and thin wrappers minsize to keep the shipped multi-tier binary
 * well under the 78 KB kernel budget without touching hot DotProd decode paths or the shared
 * quant_a8_32 / quant_a8_256 / dot_f32 kernels. */
#if defined(__clang__)
#define AMPK_NEON_COLD __attribute__((minsize))
#else
#define AMPK_NEON_COLD
#endif

/* Force-inline Layout-2 step4 on DotProd (full -O2 speed on DotProd-only phones), outline on baseline NEON. */
#if defined(AMPK_NEON_DOTPROD)
#define AMPK_NEON_L2_INLINE static inline __attribute__((always_inline))
#elif defined(__clang__)
#define AMPK_NEON_L2_INLINE __attribute__((noinline, minsize)) static
#else
#define AMPK_NEON_L2_INLINE __attribute__((noinline)) static
#endif

/* Exact int32 sum of 16 products of int8 lanes (the dot of a and b). */
static inline int32x4_t ampk_neon_dot16(int32x4_t acc, int8x16_t a, int8x16_t b) {
#if defined(AMPK_NEON_DOTPROD)
    return vdotq_s32(acc, a, b);
#else
    int16x8_t lo = vmull_s8(vget_low_s8(a), vget_low_s8(b));
    int16x8_t hi = vmull_s8(vget_high_s8(a), vget_high_s8(b));
    return vpadalq_s16(vpadalq_s16(acc, lo), hi);
#endif
}

/* Pairwise horizontal sum of 4 int32x4 dot vectors into one int32x4 [sum(s0), sum(s1), sum(s2), sum(s3)]. */
static inline int32x4_t ampk_neon_hsum4_s32(int32x4_t s0, int32x4_t s1, int32x4_t s2, int32x4_t s3) {
    return vpaddq_s32(vpaddq_s32(s0, s1), vpaddq_s32(s2, s3));
}

#if !defined(AMPK_NEON_DOTPROD)
/* Quantize 32 finite floats with multiplier id into 32 int8 quants, returning their exact sum.
 * Shared noinline between quant_a8_32 and quant_a8_256 to avoid duplicate NEON code. */
__attribute__((noinline))
static int32_t ampk_neon_quant32(const float *x, float id, uint8_t *dst) {
    const int32x4_t lo = vdupq_n_s32(-127), hi = vdupq_n_s32(127);
    int32x4_t sum = vdupq_n_s32(0);
    int8_t q[32];
    for (int i = 0; i < 8; i += 2) {
        int32x4_t q0 = vminq_s32(vmaxq_s32(vcvtnq_s32_f32(vmulq_n_f32(vld1q_f32(x + 4 * i), id)), lo), hi);
        int32x4_t q1 = vminq_s32(vmaxq_s32(vcvtnq_s32_f32(vmulq_n_f32(vld1q_f32(x + 4 * i + 4), id)), lo), hi);
        sum = vaddq_s32(sum, vaddq_s32(q0, q1));
        int16x8_t q16 = vcombine_s16(vmovn_s32(q0), vmovn_s32(q1));
        vst1_s8(q + 4 * i, vmovn_s16(q16));
    }
    AMPK_MEMCPY(dst, q, 32);
    return vaddvq_s32(sum);
}

/* Scan n_vec4 * 4 floats for non-finite bits and max magnitude bits; returns 0 on non-finite. */
__attribute__((noinline))
static int ampk_neon_scan_amax(const float *x, int n_vec4, uint32_t *out_amax_bits) {
    uint32x4_t bad = vdupq_n_u32(0);
    uint32x4_t mag = vdupq_n_u32(0);
    const uint32x4_t expo = vdupq_n_u32(0x7F800000u);
    const uint32x4_t abs_mask = vdupq_n_u32(0x7FFFFFFFu);
    for (int i = 0; i < n_vec4; i++) {
        uint32x4_t u = vreinterpretq_u32_f32(vld1q_f32(x + 4 * i));
        bad = vorrq_u32(bad, vceqq_u32(vandq_u32(u, expo), expo));
        mag = vmaxq_u32(mag, vandq_u32(u, abs_mask));
    }
    if (vmaxvq_u32(bad) != 0) return 0;
    *out_amax_bits = vmaxvq_u32(mag);
    return 1;
}

int ampk_quant_a8_32_neon(const float *x, size_t k, uint8_t *out) {
    if (k % 32 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 32; b++) {
        uint32_t amax_bits = 0u;
        uint8_t *blk = out + b * AMPK_A8_32_BYTES;
        if (!ampk_neon_scan_amax(x + b * 32, 8, &amax_bits)) return AMPK_ERR_NONFINITE;
        float amax = ampk_bits_f32(amax_bits);
        uint16_t h = vget_lane_u16(vreinterpret_u16_f16(vcvt_f16_f32(vdupq_n_f32(amax / 127.0f))), 0);
        if (h == 0x7C00u) return AMPK_ERR_RANGE;
        if (h == 0) {
            AMPK_MEMSET(blk, 0, AMPK_A8_32_BYTES);
        } else {
            int32_t s = ampk_neon_quant32(x + b * 32, 127.0f / amax, blk + 4);
            ampk_store_u16(blk, h);
            ampk_store_u16(blk + 2, (uint16_t)(int16_t)s);
        }
    }
    return AMPK_OK;
}

int ampk_quant_a8_256_neon(const float *x, size_t k, uint8_t *out) {
    if (k % 256 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 256; b++) {
        uint32_t amax_bits = 0u;
        uint8_t *blk = out + b * AMPK_A8_256_BYTES;
        if (!ampk_neon_scan_amax(x + b * 256, 64, &amax_bits)) return AMPK_ERR_NONFINITE;
        if (amax_bits > AMPK_A8_256_MAX_BITS) return AMPK_ERR_RANGE;
        if (amax_bits < AMPK_A8_256_MIN_BITS) {
            AMPK_MEMSET(blk, 0, AMPK_A8_256_BYTES);
        } else {
            float amax = ampk_bits_f32(amax_bits);
            float d = amax / 127.0f;
            float id = 127.0f / amax;
            ampk_store_u32(blk, ampk_f32_bits(d));
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (int g = 0; g < 8; g++) {
                int32_t bs = ampk_neon_quant32(x + b * 256 + g * 32, id, blk + 20 + g * 32);
                ampk_store_u16(blk + 4 + g * 2, (uint16_t)(int16_t)bs);
            }
        }
    }
    return AMPK_OK;
}

float ampk_dot_f32_neon(const float *x, const float *y, size_t n) {
    float32x4_t p03 = vdupq_n_f32(0.0f), p47 = vdupq_n_f32(0.0f);
    size_t e = 0;
    for (; e + 8 <= n; e += 8) {
        p03 = vaddq_f32(p03, vmulq_f32(vld1q_f32(x + e), vld1q_f32(y + e)));
        p47 = vaddq_f32(p47, vmulq_f32(vld1q_f32(x + e + 4), vld1q_f32(y + e + 4)));
    }
    float p[8];
    vst1q_f32(p, p03);
    vst1q_f32(p + 4, p47);
    for (size_t j = 0; e < n; e++, j++) {
        float prod = x[e] * y[e];
        p[j] += prod;
    }
    return ((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]));
}
#endif /* !AMPK_NEON_DOTPROD */

/* The scalar block step: p = f32(isum) * (dw * da), added to acc[b & 1]. */
static inline void ampk_neon_block_step(float acc[2], size_t b, int32_t isum, const uint8_t *wb, const uint8_t *ab) {
    float dw = ampk_neon_f16_to_f32(ampk_load_u16(wb));
    float da = ampk_neon_f16_to_f32(ampk_load_u16(ab));
    float p = (float)isum * (dw * da);
    acc[b & 1] += p;
}

#if defined(__clang__)
__attribute__((minsize))
#endif
float AMPK_TIER_FN(ampk_dot_q8_0_a8_32_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q8_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        int32x4_t s = vdupq_n_s32(0);
        s = ampk_neon_dot16(s, vld1q_s8((const int8_t *)(wb + 2)), vld1q_s8((const int8_t *)(ab + 4)));
        s = ampk_neon_dot16(s, vld1q_s8((const int8_t *)(wb + 18)), vld1q_s8((const int8_t *)(ab + 20)));
        ampk_neon_block_step(acc, b, vaddvq_s32(s), wb, ab);
    }
    return acc[0] + acc[1];
}

#if defined(__clang__)
__attribute__((minsize))
#endif
float AMPK_TIER_FN(ampk_dot_q4_0_a8_32_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    const uint8x16_t low_mask = vdupq_n_u8(0x0F);
    const int8x16_t eight = vdupq_n_s8(8);
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q4_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        uint8x16_t packed = vld1q_u8(wb + 2);
        int8x16_t w_lo = vsubq_s8(vreinterpretq_s8_u8(vandq_u8(packed, low_mask)), eight);
        int8x16_t w_hi = vsubq_s8(vreinterpretq_s8_u8(vshrq_n_u8(packed, 4)), eight);
        int32x4_t s = vdupq_n_s32(0);
        s = ampk_neon_dot16(s, w_lo, vld1q_s8((const int8_t *)(ab + 4)));
        s = ampk_neon_dot16(s, w_hi, vld1q_s8((const int8_t *)(ab + 20)));
        ampk_neon_block_step(acc, b, vaddvq_s32(s), wb, ab);
    }
    return acc[0] + acc[1];
}

/* Single-token Layout-1 Q8_0 (delegates to shared L1_MT on NEON and DotProd to avoid duplicate code). */
#if defined(__clang__)
__attribute__((minsize))
#endif
void AMPK_TIER_FN(ampk_dot_q8_0_l1_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]) {
    AMPK_TIER_FN(ampk_dot_q8_0_l1_mt_a8_32_)(wq, ws, &a, 1u, nb, out);
}

/* One token's 4-row block term for Q8_0 (shift4==0) or XOR-0x88 Q4_0 (shift4==1), zero FMA.
 * Always-inlined on DotProd; outlined (minsize) on baseline NEON to share across L1/L2 Q8_0 and Q4_0. */
AMPK_NEON_L2_INLINE
float32x4_t ampk_neon_q_tok_term(const uint8_t *ab, const uint8_t *ws, int shift4,
                                 int8x16_t w00, int8x16_t w10, int8x16_t w01, int8x16_t w11,
                                 int8x16_t w02, int8x16_t w12, int8x16_t w03, int8x16_t w13) {
    int8x16_t a0 = vld1q_s8((const int8_t *)(ab + 4));
    int8x16_t a1 = vld1q_s8((const int8_t *)(ab + 20));
    float da = ampk_neon_f16_to_f32(ampk_load_u16(ab));
    float32x4_t dw = ampk_neon_f16x4_to_f32x4(ws);
    int32x4_t z = vdupq_n_s32(0);
    int32x4_t s0 = ampk_neon_dot16(ampk_neon_dot16(z, w00, a0), w10, a1);
    int32x4_t s1 = ampk_neon_dot16(ampk_neon_dot16(z, w01, a0), w11, a1);
    int32x4_t s2 = ampk_neon_dot16(ampk_neon_dot16(z, w02, a0), w12, a1);
    int32x4_t s3 = ampk_neon_dot16(ampk_neon_dot16(z, w03, a0), w13, a1);
    int32x4_t sums = ampk_neon_hsum4_s32(s0, s1, s2, s3);
    if (shift4) sums = vshrq_n_s32(sums, 4);
    return vmulq_f32(vcvtq_f32_s32(sums), vmulq_n_f32(dw, da));
}

AMPK_NEON_COLD
void AMPK_TIER_FN(ampk_dot_q8_0_l1_mt_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                             size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
#if defined(AMPK_NEON_DOTPROD)
    for (size_t t0 = 0; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t e[4] = {zf, zf, zf, zf}, o[4] = {zf, zf, zf, zf};
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *wq_b = wq + b * 128u;
            const uint8_t *ws_b = ws + b * 8u;
            size_t ao = b * AMPK_A8_32_BYTES;
            int8x16_t w00 = vld1q_s8((const int8_t *)(wq_b + 0u)), w10 = vld1q_s8((const int8_t *)(wq_b + 16u));
            int8x16_t w01 = vld1q_s8((const int8_t *)(wq_b + 32u)), w11 = vld1q_s8((const int8_t *)(wq_b + 48u));
            int8x16_t w02 = vld1q_s8((const int8_t *)(wq_b + 64u)), w12 = vld1q_s8((const int8_t *)(wq_b + 80u));
            int8x16_t w03 = vld1q_s8((const int8_t *)(wq_b + 96u)), w13 = vld1q_s8((const int8_t *)(wq_b + 112u));
            float32x4_t *dst = (b & 1u) ? o : e;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (size_t tk = 0u; tk < mt; tk++) {
                dst[tk] = vaddq_f32(dst[tk], ampk_neon_q_tok_term(a_ptrs[t0 + tk] + ao, ws_b, 0,
                                                                  w00, w10, w01, w11, w02, w12, w03, w13));
            }
        }
        for (size_t tk = 0u; tk < mt; tk++) vst1q_f32(out + (t0 + tk) * 4u, vaddq_f32(e[tk], o[tk]));
    }
#else
    for (size_t t0 = 0; t0 < m; t0++) {
        float32x4_t e0 = vdupq_n_f32(0.0f), o0 = vdupq_n_f32(0.0f);
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *wq_b = wq + b * 128u;
            float32x4_t term = ampk_neon_q_tok_term(a_ptrs[t0] + b * AMPK_A8_32_BYTES, ws + b * 8u, 0,
                vld1q_s8((const int8_t *)(wq_b + 0u)), vld1q_s8((const int8_t *)(wq_b + 16u)),
                vld1q_s8((const int8_t *)(wq_b + 32u)), vld1q_s8((const int8_t *)(wq_b + 48u)),
                vld1q_s8((const int8_t *)(wq_b + 64u)), vld1q_s8((const int8_t *)(wq_b + 80u)),
                vld1q_s8((const int8_t *)(wq_b + 96u)), vld1q_s8((const int8_t *)(wq_b + 112u)));
            if (b & 1u) o0 = vaddq_f32(o0, term); else e0 = vaddq_f32(e0, term);
        }
        vst1q_f32(out + t0 * 4u, vaddq_f32(e0, o0));
    }
#endif
}

AMPK_NEON_COLD
void AMPK_TIER_FN(ampk_dot_q4_0_l1_mt_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                             size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
    const uint8x16_t hi_mask = vdupq_n_u8(0xF0u);
    for (size_t t0 = 0; t0 < m; t0++) {
        float32x4_t e0 = vdupq_n_f32(0.0f), o0 = vdupq_n_f32(0.0f);
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *wq_b = wq + b * 64u;
            uint8x16_t p0 = vld1q_u8(wq_b + 0u), p1 = vld1q_u8(wq_b + 16u);
            uint8x16_t p2 = vld1q_u8(wq_b + 32u), p3 = vld1q_u8(wq_b + 48u);
            float32x4_t term = ampk_neon_q_tok_term(a_ptrs[t0] + b * AMPK_A8_32_BYTES, ws + b * 8u, 1,
                vreinterpretq_s8_u8(vshlq_n_u8(p0, 4)), vreinterpretq_s8_u8(vandq_u8(p0, hi_mask)),
                vreinterpretq_s8_u8(vshlq_n_u8(p1, 4)), vreinterpretq_s8_u8(vandq_u8(p1, hi_mask)),
                vreinterpretq_s8_u8(vshlq_n_u8(p2, 4)), vreinterpretq_s8_u8(vandq_u8(p2, hi_mask)),
                vreinterpretq_s8_u8(vshlq_n_u8(p3, 4)), vreinterpretq_s8_u8(vandq_u8(p3, hi_mask)));
            if (b & 1u) o0 = vaddq_f32(o0, term); else e0 = vaddq_f32(e0, term);
        }
        vst1q_f32(out + t0 * 4u, vaddq_f32(e0, o0));
    }
}

/* Single-token Layout-1 XOR-0x88 Q4_0 (delegates to shared L1_MT on NEON and DotProd). */
#if defined(__clang__)
__attribute__((minsize))
#endif
void AMPK_TIER_FN(ampk_dot_q4_0_l1_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]) {
    AMPK_TIER_FN(ampk_dot_q4_0_l1_mt_a8_32_)(wq, ws, &a, 1u, nb, out);
}

#if defined(AMPK_NEON_DOTPROD)
/* One 8-row x 1-token Layout-2 Q8_0 block: zero weight transpose via 2-row-paired sdot + vpaddq_s32. */
static inline __attribute__((always_inline))
void ampk_dp_q8_l2_blk(const uint8_t *wb, const uint8_t *ws_b, const uint8_t *ab,
                       float32x4_t *acc0, float32x4_t *acc1) {
    int64x2_t a01 = vreinterpretq_s64_s8(vld1q_s8((const int8_t *)(ab + 4u)));
    int64x2_t a23 = vreinterpretq_s64_s8(vld1q_s8((const int8_t *)(ab + 20u)));
    int8x16_t ac0 = vreinterpretq_s8_s64(vdupq_laneq_s64(a01, 0));
    int8x16_t ac1 = vreinterpretq_s8_s64(vdupq_laneq_s64(a01, 1));
    int8x16_t ac2 = vreinterpretq_s8_s64(vdupq_laneq_s64(a23, 0));
    int8x16_t ac3 = vreinterpretq_s8_s64(vdupq_laneq_s64(a23, 1));
    int32x4_t z = vdupq_n_s32(0);
    int32x4_t s01 = vdotq_s32(z, vld1q_s8((const int8_t *)(wb + 0u)), ac0);
    int32x4_t s23 = vdotq_s32(z, vld1q_s8((const int8_t *)(wb + 16u)), ac0);
    int32x4_t s45 = vdotq_s32(z, vld1q_s8((const int8_t *)(wb + 32u)), ac0);
    int32x4_t s67 = vdotq_s32(z, vld1q_s8((const int8_t *)(wb + 48u)), ac0);
    s01 = vdotq_s32(s01, vld1q_s8((const int8_t *)(wb + 64u)), ac1);
    s23 = vdotq_s32(s23, vld1q_s8((const int8_t *)(wb + 80u)), ac1);
    s45 = vdotq_s32(s45, vld1q_s8((const int8_t *)(wb + 96u)), ac1);
    s67 = vdotq_s32(s67, vld1q_s8((const int8_t *)(wb + 112u)), ac1);
    s01 = vdotq_s32(s01, vld1q_s8((const int8_t *)(wb + 128u)), ac2);
    s23 = vdotq_s32(s23, vld1q_s8((const int8_t *)(wb + 144u)), ac2);
    s45 = vdotq_s32(s45, vld1q_s8((const int8_t *)(wb + 160u)), ac2);
    s67 = vdotq_s32(s67, vld1q_s8((const int8_t *)(wb + 176u)), ac2);
    s01 = vdotq_s32(s01, vld1q_s8((const int8_t *)(wb + 192u)), ac3);
    s23 = vdotq_s32(s23, vld1q_s8((const int8_t *)(wb + 208u)), ac3);
    s45 = vdotq_s32(s45, vld1q_s8((const int8_t *)(wb + 224u)), ac3);
    s67 = vdotq_s32(s67, vld1q_s8((const int8_t *)(wb + 240u)), ac3);
    float da = ampk_neon_f16_to_f32(ampk_load_u16(ab));
    float32x4_t dw0 = ampk_neon_f16x4_to_f32x4(ws_b);
    float32x4_t dw1 = ampk_neon_f16x4_to_f32x4(ws_b + 8u);
    *acc0 = vaddq_f32(*acc0, vmulq_f32(vcvtq_f32_s32(vpaddq_s32(s01, s23)), vmulq_n_f32(dw0, da)));
    *acc1 = vaddq_f32(*acc1, vmulq_f32(vcvtq_f32_s32(vpaddq_s32(s45, s67)), vmulq_n_f32(dw1, da)));
}

/* Dedicated m==1 8-row Q8_0 Layout-2 sdot decode fast path (unroll-by-2, leaf, zero spills, prefetch). */
__attribute__((noinline))
static void ampk_dp_q8_l2_tok1(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[8]) {
    float32x4_t zf = vdupq_n_f32(0.0f);
    float32x4_t e0 = zf, e1 = zf, o0 = zf, o1 = zf;
    size_t b = 0u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (; b + 2u <= nb; b += 2u) {
        if (b + 3u < nb) {
            __builtin_prefetch(wq + (b + 2u) * 256u, 0, 0);
            __builtin_prefetch(wq + (b + 3u) * 256u, 0, 0);
        }
        ampk_dp_q8_l2_blk(wq + b * 256u, ws + b * 16u, a + b * AMPK_A8_32_BYTES, &e0, &e1);
        ampk_dp_q8_l2_blk(wq + (b + 1u) * 256u, ws + (b + 1u) * 16u, a + (b + 1u) * AMPK_A8_32_BYTES, &o0, &o1);
    }
    if (b < nb) {
        ampk_dp_q8_l2_blk(wq + b * 256u, ws + b * 16u, a + b * AMPK_A8_32_BYTES, &e0, &e1);
    }
    vst1q_f32(out, vaddq_f32(e0, o0));
    vst1q_f32(out + 4u, vaddq_f32(e1, o1));
}
#endif /* AMPK_NEON_DOTPROD */

/* Layout-2 (R=8, C=8) single-pass 8-row x mt-token tiles for NEON / DotProd (Section 8.2). */
#if defined(__clang__)
__attribute__((minsize))
#endif
void AMPK_TIER_FN(ampk_dot_q8_0_l2_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                          size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 8u; i++) out[i] = 0.0f;
        return;
    }
#if defined(AMPK_NEON_DOTPROD)
    for (size_t tk = 0u; tk < m; tk++) {
        ampk_dp_q8_l2_tok1(wq, ws, a_ptrs[tk], nb, out + tk * 8u);
    }
#else
    for (size_t tk = 0u; tk < m; tk++) {
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t e[2] = {zf, zf}, o[2] = {zf, zf};
        for (size_t b = 0u; b < nb; b++) {
            const uint8_t *wb = wq + b * 256u, *ab = a_ptrs[tk] + b * AMPK_A8_32_BYTES;
            for (size_t h = 0u; h < 2u; h++) {
                size_t r0 = h * 4u;
                float32x4_t term = ampk_neon_q_tok_term(ab, ws + (b * 8u + r0) * 2u, 0,
                    vcombine_s8(vld1_s8((const int8_t *)(wb + (r0 + 0u) * 8u)), vld1_s8((const int8_t *)(wb + 64u + (r0 + 0u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + 128u + (r0 + 0u) * 8u)), vld1_s8((const int8_t *)(wb + 192u + (r0 + 0u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + (r0 + 1u) * 8u)), vld1_s8((const int8_t *)(wb + 64u + (r0 + 1u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + 128u + (r0 + 1u) * 8u)), vld1_s8((const int8_t *)(wb + 192u + (r0 + 1u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + (r0 + 2u) * 8u)), vld1_s8((const int8_t *)(wb + 64u + (r0 + 2u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + 128u + (r0 + 2u) * 8u)), vld1_s8((const int8_t *)(wb + 192u + (r0 + 2u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + (r0 + 3u) * 8u)), vld1_s8((const int8_t *)(wb + 64u + (r0 + 3u) * 8u))),
                    vcombine_s8(vld1_s8((const int8_t *)(wb + 128u + (r0 + 3u) * 8u)), vld1_s8((const int8_t *)(wb + 192u + (r0 + 3u) * 8u))));
                if (b & 1u) o[h] = vaddq_f32(o[h], term); else e[h] = vaddq_f32(e[h], term);
            }
        }
        vst1q_f32(out + tk * 8u, vaddq_f32(e[0], o[0]));
        vst1q_f32(out + tk * 8u + 4u, vaddq_f32(e[1], o[1]));
    }
#endif
}

AMPK_NEON_COLD
void AMPK_TIER_FN(ampk_dot_q4_0_l2_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                          size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 8u; i++) out[i] = 0.0f;
        return;
    }
    const uint8x16_t hi_mask = vdupq_n_u8(0xF0u);
    for (size_t tk = 0u; tk < m; tk++) {
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t e[2] = {zf, zf}, o[2] = {zf, zf};
        for (size_t b = 0u; b < nb; b++) {
            const uint8_t *wb = wq + b * 128u, *ab = a_ptrs[tk] + b * AMPK_A8_32_BYTES;
            for (size_t h = 0u; h < 2u; h++) {
                size_t r0 = h * 4u;
                uint8x16_t p0 = vcombine_u8(vld1_u8(wb + (r0 + 0u) * 8u), vld1_u8(wb + 64u + (r0 + 0u) * 8u));
                uint8x16_t p1 = vcombine_u8(vld1_u8(wb + (r0 + 1u) * 8u), vld1_u8(wb + 64u + (r0 + 1u) * 8u));
                uint8x16_t p2 = vcombine_u8(vld1_u8(wb + (r0 + 2u) * 8u), vld1_u8(wb + 64u + (r0 + 2u) * 8u));
                uint8x16_t p3 = vcombine_u8(vld1_u8(wb + (r0 + 3u) * 8u), vld1_u8(wb + 64u + (r0 + 3u) * 8u));
                float32x4_t term = ampk_neon_q_tok_term(ab, ws + (b * 8u + r0) * 2u, 1,
                    vreinterpretq_s8_u8(vshlq_n_u8(p0, 4)), vreinterpretq_s8_u8(vandq_u8(p0, hi_mask)),
                    vreinterpretq_s8_u8(vshlq_n_u8(p1, 4)), vreinterpretq_s8_u8(vandq_u8(p1, hi_mask)),
                    vreinterpretq_s8_u8(vshlq_n_u8(p2, 4)), vreinterpretq_s8_u8(vandq_u8(p2, hi_mask)),
                    vreinterpretq_s8_u8(vshlq_n_u8(p3, 4)), vreinterpretq_s8_u8(vandq_u8(p3, hi_mask)));
                if (b & 1u) o[h] = vaddq_f32(o[h], term); else e[h] = vaddq_f32(e[h], term);
            }
        }
        vst1q_f32(out + tk * 8u, vaddq_f32(e[0], o[0]));
        vst1q_f32(out + tk * 8u + 4u, vaddq_f32(e[1], o[1]));
    }
}

/* Compact 1-token Q4_K tail helper (hot 4-row path runs via dot_q4_k_4r on DotProd/I8MM). */
static inline void ampk_neon_q4k_tok1(const uint8_t *hb, const uint8_t *qb, const uint8_t *ab,
                                      uint8x16_t low_mask, int32x4_t z, float *acc) {
    int32_t sum_s = 0, sum_m = 0;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (unsigned p = 0; p < 4u; p++) {
        const uint8_t *qp = qb + p * 32u;
        uint8x16_t q0 = vld1q_u8(qp), q1 = vld1q_u8(qp + 16);
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned hi = 0u; hi < 2u; hi++) {
            int32_t sc, mn;
            ampk_q4_k_decode_sc_m(hb + 4, 2u * p + hi, &sc, &mn);
            const uint8_t *ap = ab + 20u + p * 64u + hi * 32u;
            int8x16_t w0 = vreinterpretq_s8_u8(hi ? vshrq_n_u8(q0, 4) : vandq_u8(q0, low_mask));
            int8x16_t w1 = vreinterpretq_s8_u8(hi ? vshrq_n_u8(q1, 4) : vandq_u8(q1, low_mask));
            int32x4_t dv = ampk_neon_dot16(ampk_neon_dot16(z, w0, vld1q_s8((const int8_t *)ap)),
                                           w1, vld1q_s8((const int8_t *)(ap + 16u)));
            sum_s += sc * vaddvq_s32(dv);
            sum_m += mn * (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p + hi) * 2u);
        }
    }
    float dw = ampk_neon_f16_to_f32(ampk_load_u16(hb)), dmin = ampk_neon_f16_to_f32(ampk_load_u16(hb + 2));
    float da = ampk_bits_f32(ampk_load_u32(ab));
    *acc += ((float)sum_s * (dw * da) - (float)sum_m * (dmin * da));
}

/* Compact 1-token Q6_K tail helper (hot 4-row path runs via dot_q6_k_4r on DotProd/I8MM). */
static inline void ampk_neon_q6k_tok1(const uint8_t *hb, const uint8_t *qb, const uint8_t *ab,
                                      uint8x16_t m0f, uint8x16_t m03, int8x16_t c32, int32x4_t z, float *acc) {
    int32x4_t v_sum = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (unsigned idx = 0u; idx < 16u; idx++) {
        unsigned half = idx >> 3, is = (idx >> 2) & 1u, g = idx & 3u, o = is * 16u;
        uint8x16_t qh0 = vld1q_u8(qb + 128u + half * 32u + o);
        uint8x16_t lv = vld1q_u8(qb + half * 64u + o + ((g & 1u) << 5));
        uint8x16_t lo = (g >= 2u) ? vshrq_n_u8(lv, 4) : vandq_u8(lv, m0f);
        uint8x16_t hi = vandq_u8(vshlq_u8(qh0, vdupq_n_s8(-(int8_t)(g * 2u))), m03);
        int8x16_t qv = vsubq_s8(vreinterpretq_s8_u8(vorrq_u8(lo, vshlq_n_u8(hi, 4))), c32);
        int32x4_t dv = ampk_neon_dot16(z, qv, vld1q_s8((const int8_t *)(ab + 20u + half * 128u + o + g * 32u)));
        v_sum = vmlaq_n_s32(v_sum, dv, (int32_t)(int8_t)hb[half * 8u + is + g * 2u]);
    }
    float dw = ampk_neon_f16_to_f32(ampk_load_u16(hb + 16));
    float da = ampk_bits_f32(ampk_load_u32(ab));
    *acc += (float)vaddvq_s32(v_sum) * (dw * da);
}

/* Internal static strided 0-ULP Q4_K/Q6_K 1-row tail core (4-row hot path runs via dot_q{4,6}_k_4r). */
#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void ampk_neon_qk_mt_core(int is_q6, const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                 const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m; i++) out[i] = 0.0f;
        return;
    }
    const uint8x16_t m0f = vdupq_n_u8(0x0Fu), m03 = vdupq_n_u8(0x03u);
    const int8x16_t c32 = vdupq_n_s8(32);
    const int32x4_t z = vdupq_n_s32(0);
    for (size_t t0 = 0; t0 < m; t0++) {
        float acc[2] = {0.0f, 0.0f};
        for (size_t s = 0; s < nb; s++) {
            const uint8_t *hb = hdr + s * h_stride, *qb = qs + s * q_stride;
            const uint8_t *ab = a_ptrs[t0] + s * AMPK_A8_256_BYTES;
            if (is_q6) ampk_neon_q6k_tok1(hb, qb, ab, m0f, m03, c32, z, &acc[s & 1u]);
            else ampk_neon_q4k_tok1(hb, qb, ab, m0f, z, &acc[s & 1u]);
        }
        out[t0] = acc[0] + acc[1];
    }
}

#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static float ampk_neon_qk_1tok(int is_q6, const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                               const uint8_t *a, size_t nb) {
    float r = 0.0f;
    ampk_neon_qk_mt_core(is_q6, hdr, h_stride, qs, q_stride, &a, 1u, nb, &r);
    return r;
}

AMPK_NEON_COLD
void AMPK_TIER_FN(ampk_dot_q4_k_mt_a8_256_)(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                           const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    ampk_neon_qk_mt_core(0, hdr, h_stride, qs, q_stride, a_ptrs, m, nb, out);
}

AMPK_NEON_COLD
float AMPK_TIER_FN(ampk_dot_q4_k_a8_256_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    return nb ? ampk_neon_qk_1tok(0, w, AMPK_Q4_K_BYTES, w + 16, AMPK_Q4_K_BYTES, a, nb) : 0.0f;
}

AMPK_NEON_COLD
float AMPK_TIER_FN(ampk_dot_q4_k_l3_a8_256_)(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    return ampk_neon_qk_1tok(0, wh, AMPK_Q4_K_HDR_BYTES, wq, AMPK_Q4_K_Q_BYTES, a, nb);
}

AMPK_NEON_COLD
void AMPK_TIER_FN(ampk_dot_q6_k_mt_a8_256_)(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                           const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    ampk_neon_qk_mt_core(1, hdr, h_stride, qs, q_stride, a_ptrs, m, nb, out);
}

AMPK_NEON_COLD
float AMPK_TIER_FN(ampk_dot_q6_k_a8_256_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    return nb ? ampk_neon_qk_1tok(1, w + 192, AMPK_Q6_K_BYTES, w, AMPK_Q6_K_BYTES, a, nb) : 0.0f;
}

AMPK_NEON_COLD
float AMPK_TIER_FN(ampk_dot_q6_k_l3_a8_256_)(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    return ampk_neon_qk_1tok(1, wh, AMPK_Q6_K_HDR_BYTES, wq, AMPK_Q6_K_Q_BYTES, a, nb);
}

#if defined(AMPK_NEON_DOTPROD)
static inline __attribute__((always_inline))
uint16_t ampk_dp_load_u16(const uint8_t *p) {
    uint16_t v;
    AMPK_MEMCPY(&v, p, 2);
    return v;
}

static inline __attribute__((always_inline))
float32x4_t ampk_dp_f16x4_ptrs(const uint8_t *p0, const uint8_t *p1, const uint8_t *p2, const uint8_t *p3) {
    uint16x4_t v = vdup_n_u16(0);
    v = vset_lane_u16(ampk_dp_load_u16(p0), v, 0);
    v = vset_lane_u16(ampk_dp_load_u16(p1), v, 1);
    v = vset_lane_u16(ampk_dp_load_u16(p2), v, 2);
    v = vset_lane_u16(ampk_dp_load_u16(p3), v, 3);
    return vcvt_f32_f16(vreinterpret_f16_u16(v));
}

/* 4-row Layout-0 GGUF Q8_0 x 1-token A8_32 DotProd decode kernel (loads a0, a1 once per block). */
void ampk_dot_q8_0_4r_a8_32_dotprod(const uint8_t *w, size_t w_row_stride,
                                    const uint8_t *a, size_t nb, float out[4]) {
    if (nb == 0u) {
        vst1q_f32(out, vdupq_n_f32(0.0f));
        return;
    }
    const int32x4_t z = vdupq_n_s32(0);
    float32x4_t ve = vdupq_n_f32(0.0f), vo = vdupq_n_f32(0.0f);
    const uint8_t *w0 = w;
    const uint8_t *w1 = w0 + w_row_stride;
    const uint8_t *w2 = w1 + w_row_stride;
    const uint8_t *w3 = w2 + w_row_stride;
    const uint8_t *ab = a;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t b = 0u; b < nb; b++) {
        if (b + 2u < nb) {
            __builtin_prefetch(w0 + 2u * AMPK_Q8_0_BYTES, 0, 0);
            __builtin_prefetch(w1 + 2u * AMPK_Q8_0_BYTES, 0, 0);
            __builtin_prefetch(w2 + 2u * AMPK_Q8_0_BYTES, 0, 0);
            __builtin_prefetch(w3 + 2u * AMPK_Q8_0_BYTES, 0, 0);
        }
        int8x16_t a0 = vld1q_s8((const int8_t *)(ab + 4u));
        int8x16_t a1 = vld1q_s8((const int8_t *)(ab + 20u));
        int32x4_t s0 = vdotq_s32(vdotq_s32(z, vld1q_s8((const int8_t *)(w0 + 2u)), a0),
                                 vld1q_s8((const int8_t *)(w0 + 18u)), a1);
        int32x4_t s1 = vdotq_s32(vdotq_s32(z, vld1q_s8((const int8_t *)(w1 + 2u)), a0),
                                 vld1q_s8((const int8_t *)(w1 + 18u)), a1);
        int32x4_t s2 = vdotq_s32(vdotq_s32(z, vld1q_s8((const int8_t *)(w2 + 2u)), a0),
                                 vld1q_s8((const int8_t *)(w2 + 18u)), a1);
        int32x4_t s3 = vdotq_s32(vdotq_s32(z, vld1q_s8((const int8_t *)(w3 + 2u)), a0),
                                 vld1q_s8((const int8_t *)(w3 + 18u)), a1);
        float32x4_t dw = ampk_dp_f16x4_ptrs(w0, w1, w2, w3);
        float da = ampk_neon_f16_to_f32(ampk_load_u16(ab));
        float32x4_t vt = vmulq_f32(vcvtq_f32_s32(ampk_neon_hsum4_s32(s0, s1, s2, s3)),
                                   vmulq_n_f32(dw, da));
        if (b & 1u) vo = vaddq_f32(vo, vt);
        else ve = vaddq_f32(ve, vt);
        if (b + 1u < nb) {
            w0 += AMPK_Q8_0_BYTES; w1 += AMPK_Q8_0_BYTES;
            w2 += AMPK_Q8_0_BYTES; w3 += AMPK_Q8_0_BYTES;
            ab += AMPK_A8_32_BYTES;
        }
    }
    vst1q_f32(out, vaddq_f32(ve, vo));
}

static inline __attribute__((always_inline))
uint32_t ampk_dp_load_u32(const uint8_t *p) {
    uint32_t v;
    AMPK_MEMCPY(&v, p, 4);
    return v;
}

static inline __attribute__((always_inline))
uint32x4_t ampk_dp_u32x4_ptrs(const uint8_t *p0, const uint8_t *p1, const uint8_t *p2, const uint8_t *p3) {
    uint32x4_t v = vdupq_n_u32(0);
    v = vsetq_lane_u32(ampk_dp_load_u32(p0), v, 0);
    v = vsetq_lane_u32(ampk_dp_load_u32(p1), v, 1);
    v = vsetq_lane_u32(ampk_dp_load_u32(p2), v, 2);
    v = vsetq_lane_u32(ampk_dp_load_u32(p3), v, 3);
    return v;
}

/* Zero-loop-spill 4-row x 1-token Q4_K DotProd decode kernel (ABI callee-save frame only, pure-NEON header unpack). */
__attribute__((noinline))
static void ampk_dp_q4k_4r_tok1(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                const uint8_t *qs, size_t q_stride, size_t q_row_stride,
                                const uint8_t *a, size_t nb, float out[4]) {
    const uint8x16_t low_mask = vdupq_n_u8(0x0Fu);
    const uint8x16_t m3f = vdupq_n_u8(0x3Fu);
    const uint32x4_t mff = vdupq_n_u32(0xFFu);
    const int32x4_t z = vdupq_n_s32(0);
    float32x4_t ve = vdupq_n_f32(0.0f), vo = vdupq_n_f32(0.0f);
    const uint8_t *hb = hdr, *qb = qs, *ab = a;
    for (size_t s = 0; s < nb; s++) {
        if (s + 2u < nb) {
            const uint8_t *pf = qb + 2u * q_stride;
            __builtin_prefetch(pf, 0, 0);
            __builtin_prefetch(pf + q_row_stride, 0, 0);
            __builtin_prefetch(pf + 2u * q_row_stride, 0, 0);
            __builtin_prefetch(pf + 3u * q_row_stride, 0, 0);
            __builtin_prefetch(hb + 2u * h_stride, 0, 0);
            __builtin_prefetch(hb + 2u * h_row_stride + 2u * h_stride, 0, 0);
        }
        uint32x4_t sc_a, sc_b;
        uint8x16_t u2;
        {
            const uint8_t *h0 = hb, *h1 = h0 + h_row_stride;
            const uint8_t *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
            uint8x16_t u0 = vreinterpretq_u8_u32(ampk_dp_u32x4_ptrs(h0 + 4u, h1 + 4u, h2 + 4u, h3 + 4u));
            u2 = vreinterpretq_u8_u32(ampk_dp_u32x4_ptrs(h0 + 12u, h1 + 12u, h2 + 12u, h3 + 12u));
            sc_a = vreinterpretq_u32_u8(vandq_u8(u0, m3f));
            sc_b = vreinterpretq_u32_u8(vsliq_n_u8(u2, vshrq_n_u8(u0, 6), 4));
        }
        int32x4_t vss0 = z, vss1 = z, vss2 = z, vss3 = z;
        const uint8_t *q0 = qb, *q1 = q0 + q_row_stride;
        const uint8_t *q2 = q1 + q_row_stride, *q3 = q2 + q_row_stride;
        const uint8_t *ap = ab + 20u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned p = 0u; p < 4u; p++) {
            int32x4_t vsc0 = vreinterpretq_s32_u32(vandq_u32(sc_a, mff));
            int32x4_t vsc1 = vreinterpretq_s32_u32(vandq_u32(vshrq_n_u32(sc_a, 8), mff));
            sc_a = vsriq_n_u32(vshlq_n_u32(sc_b, 16), sc_a, 16);
            sc_b = vshrq_n_u32(sc_b, 16);
            int8x16_t al0 = vld1q_s8((const int8_t *)(ap));
            int8x16_t al1 = vld1q_s8((const int8_t *)(ap + 16u));
            int8x16_t ah0 = vld1q_s8((const int8_t *)(ap + 32u));
            int8x16_t ah1 = vld1q_s8((const int8_t *)(ap + 48u));
            uint8x16_t b00 = vld1q_u8(q0), b01 = vld1q_u8(q0 + 16u);
            uint8x16_t b10 = vld1q_u8(q1), b11 = vld1q_u8(q1 + 16u);
            int32x4_t d0 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vandq_u8(b00, low_mask)), al0),
                                     vreinterpretq_s8_u8(vandq_u8(b01, low_mask)), al1);
            int32x4_t d1 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vandq_u8(b10, low_mask)), al0),
                                     vreinterpretq_s8_u8(vandq_u8(b11, low_mask)), al1);
            vss0 = vmlaq_laneq_s32(vss0, d0, vsc0, 0);
            vss1 = vmlaq_laneq_s32(vss1, d1, vsc0, 1);
            d0 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vshrq_n_u8(b00, 4)), ah0),
                           vreinterpretq_s8_u8(vshrq_n_u8(b01, 4)), ah1);
            d1 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vshrq_n_u8(b10, 4)), ah0),
                           vreinterpretq_s8_u8(vshrq_n_u8(b11, 4)), ah1);
            vss0 = vmlaq_laneq_s32(vss0, d0, vsc1, 0);
            vss1 = vmlaq_laneq_s32(vss1, d1, vsc1, 1);
            uint8x16_t b20 = vld1q_u8(q2), b21 = vld1q_u8(q2 + 16u);
            uint8x16_t b30 = vld1q_u8(q3), b31 = vld1q_u8(q3 + 16u);
            int32x4_t d2 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vandq_u8(b20, low_mask)), al0),
                                     vreinterpretq_s8_u8(vandq_u8(b21, low_mask)), al1);
            int32x4_t d3 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vandq_u8(b30, low_mask)), al0),
                                     vreinterpretq_s8_u8(vandq_u8(b31, low_mask)), al1);
            vss2 = vmlaq_laneq_s32(vss2, d2, vsc0, 2);
            vss3 = vmlaq_laneq_s32(vss3, d3, vsc0, 3);
            d2 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vshrq_n_u8(b20, 4)), ah0),
                           vreinterpretq_s8_u8(vshrq_n_u8(b21, 4)), ah1);
            d3 = vdotq_s32(vdotq_s32(z, vreinterpretq_s8_u8(vshrq_n_u8(b30, 4)), ah0),
                           vreinterpretq_s8_u8(vshrq_n_u8(b31, 4)), ah1);
            vss2 = vmlaq_laneq_s32(vss2, d2, vsc1, 2);
            vss3 = vmlaq_laneq_s32(vss3, d3, vsc1, 3);
            if (p + 1u < 4u) { q0 += 32u; q1 += 32u; q2 += 32u; q3 += 32u; ap += 64u; }
        }
        int32x4_t vss = ampk_neon_hsum4_s32(vss0, vss1, vss2, vss3);
        const uint8_t *h0 = hb, *h1 = h0 + h_row_stride;
        const uint8_t *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
        uint8x16_t u1 = vreinterpretq_u8_u32(ampk_dp_u32x4_ptrs(h0 + 8u, h1 + 8u, h2 + 8u, h3 + 8u));
        uint8x16_t mn_lo = vandq_u8(u1, m3f);
        uint8x16_t mn_hi = vsliq_n_u8(vshrq_n_u8(u2, 4), vshrq_n_u8(u1, 6), 4);
        int16x8_t vbs = vreinterpretq_s16_u8(vld1q_u8(ab + 4u));
        int16x8_t bsl = vreinterpretq_s16_s64(vdupq_laneq_s64(vreinterpretq_s64_s16(vbs), 0));
        int16x8_t bsh = vreinterpretq_s16_s64(vdupq_laneq_s64(vreinterpretq_s64_s16(vbs), 1));
        int16x8_t m01l = vreinterpretq_s16_u16(vmovl_u8(vget_low_u8(mn_lo)));
        int16x8_t m23l = vreinterpretq_s16_u16(vmovl_u8(vget_high_u8(mn_lo)));
        int16x8_t m01h = vreinterpretq_s16_u16(vmovl_u8(vget_low_u8(mn_hi)));
        int16x8_t m23h = vreinterpretq_s16_u16(vmovl_u8(vget_high_u8(mn_hi)));
        int32x4_t vsm = ampk_neon_hsum4_s32(
            vmlal_s16(vmull_s16(vget_low_s16(m01l), vget_low_s16(bsl)), vget_low_s16(m01h), vget_low_s16(bsh)),
            vmlal_high_s16(vmull_high_s16(m01l, bsl), m01h, bsh),
            vmlal_s16(vmull_s16(vget_low_s16(m23l), vget_low_s16(bsl)), vget_low_s16(m23h), vget_low_s16(bsh)),
            vmlal_high_s16(vmull_high_s16(m23l, bsl), m23h, bsh));
        uint32x4_t dwdm = ampk_dp_u32x4_ptrs(h0, h1, h2, h3);
        float32x4_t vdw = vcvt_f32_f16(vreinterpret_f16_u16(vmovn_u32(dwdm)));
        float32x4_t vdm = vcvt_f32_f16(vreinterpret_f16_u16(vshrn_n_u32(dwdm, 16)));
        float da = ampk_bits_f32(ampk_dp_load_u32(ab));
        float32x4_t vt = vsubq_f32(vmulq_f32(vcvtq_f32_s32(vss), vmulq_n_f32(vdw, da)),
                                   vmulq_f32(vcvtq_f32_s32(vsm), vmulq_n_f32(vdm, da)));
        if (s & 1u) vo = vaddq_f32(vo, vt);
        else ve = vaddq_f32(ve, vt);
        if (s + 1u < nb) { hb += h_stride; qb += q_stride; ab += AMPK_A8_256_BYTES; }
    }
    vst1q_f32(out, vaddq_f32(ve, vo));
}

#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void ampk_dp_qk_4r_loop(int is_q6, const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                               const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                               const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out);

AMPK_NEON_COLD
void ampk_dot_q4_k_4r_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                     const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    ampk_dp_qk_4r_loop(0, hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, m, nb, out);
}

/* Two Q6_K quarter-row steps in parallel (rows A & B) using preloaded aq0..aq3 and vb32.
 * Uses 9-insn zero-mov sli/usra bit-unpack and interleaves sdot/mla across va & vb to hide mla latency. */
static inline __attribute__((always_inline))
void ampk_dp_q6k_qtr_2rows(int32x4_t *vs_a, int32x4_t *vs_b,
                           const uint8_t *ql_a, const uint8_t *qh_a, const uint8_t *hr_a,
                           size_t q_row_stride, size_t h_row_stride,
                           int8x16_t aq0, int8x16_t aq1, int8x16_t aq2, int8x16_t aq3,
                           int32x4_t vb32, uint8x16_t m30, uint8x16_t m3f, int32x4_t z) {
    const uint8_t *ql_b = ql_a + q_row_stride;
    const uint8_t *qh_b = qh_a + q_row_stride;
    const uint8_t *hr_b = hr_a + h_row_stride;
    /* sc_off <= 9 so 8-byte load reads hb[sc_off..sc_off+7] <= hb[16] < AMPK_Q6_K_HDR_BYTES (18). */
    int32x4_t sc_a = vshrq_n_s32(vshlq_n_s32(vreinterpretq_s32_u32(
        vmovl_u16(vreinterpret_u16_s8(vld1_s8((const int8_t *)hr_a)))), 24), 24);
    int32x4_t sc_b = vshrq_n_s32(vshlq_n_s32(vreinterpretq_s32_u32(
        vmovl_u16(vreinterpret_u16_s8(vld1_s8((const int8_t *)hr_b)))), 24), 24);
    int32x4_t va = vmlsq_s32(*vs_a, sc_a, vb32);
    int32x4_t vb = vmlsq_s32(*vs_b, sc_b, vb32);
    /* Phase 1 (Groups 2 & 0): load only ql0, qh0; ql1 waits until ql0 is dead to halve register pressure. */
    uint8x16_t ql0_a = vld1q_u8(ql_a), qh0_a = vld1q_u8(qh_a);
    uint8x16_t ql0_b = vld1q_u8(ql_b), qh0_b = vld1q_u8(qh_b);
    int8x16_t r3_a = vreinterpretq_s8_u8(vsraq_n_u8(vandq_u8(qh0_a, m30), ql0_a, 4));
    int8x16_t r3_b = vreinterpretq_s8_u8(vsraq_n_u8(vandq_u8(qh0_b, m30), ql0_b, 4));
    int32x4_t d2_a = vdotq_s32(z, r3_a, aq2);
    int32x4_t d2_b = vdotq_s32(z, r3_b, aq2);
    va = vmlaq_laneq_s32(va, d2_a, sc_a, 2);
    vb = vmlaq_laneq_s32(vb, d2_b, sc_b, 2);
    int8x16_t r1_a = vreinterpretq_s8_u8(vandq_u8(vsliq_n_u8(ql0_a, qh0_a, 4), m3f));
    int8x16_t r1_b = vreinterpretq_s8_u8(vandq_u8(vsliq_n_u8(ql0_b, qh0_b, 4), m3f));
    int32x4_t d0_a = vdotq_s32(z, r1_a, aq0);
    int32x4_t d0_b = vdotq_s32(z, r1_b, aq0);
    va = vmlaq_laneq_s32(va, d0_a, sc_a, 0);
    vb = vmlaq_laneq_s32(vb, d0_b, sc_b, 0);
    /* Phase 2 (Groups 3 & 1): shift qh0 -> qh2 and load ql1 now that ql0/qh0 are dead. */
    uint8x16_t qh2_a = vshrq_n_u8(qh0_a, 2), ql1_a = vld1q_u8(ql_a + 32u);
    uint8x16_t qh2_b = vshrq_n_u8(qh0_b, 2), ql1_b = vld1q_u8(ql_b + 32u);
    int8x16_t r4_a = vreinterpretq_s8_u8(vsraq_n_u8(vandq_u8(qh2_a, m30), ql1_a, 4));
    int8x16_t r4_b = vreinterpretq_s8_u8(vsraq_n_u8(vandq_u8(qh2_b, m30), ql1_b, 4));
    int32x4_t d3_a = vdotq_s32(z, r4_a, aq3);
    int32x4_t d3_b = vdotq_s32(z, r4_b, aq3);
    va = vmlaq_laneq_s32(va, d3_a, sc_a, 3);
    vb = vmlaq_laneq_s32(vb, d3_b, sc_b, 3);
    int8x16_t r2_a = vreinterpretq_s8_u8(vandq_u8(vsliq_n_u8(ql1_a, qh2_a, 4), m3f));
    int8x16_t r2_b = vreinterpretq_s8_u8(vandq_u8(vsliq_n_u8(ql1_b, qh2_b, 4), m3f));
    int32x4_t d1_a = vdotq_s32(z, r2_a, aq1);
    int32x4_t d1_b = vdotq_s32(z, r2_b, aq1);
    *vs_a = vmlaq_laneq_s32(va, d1_a, sc_a, 1);
    *vs_b = vmlaq_laneq_s32(vb, d1_b, sc_b, 1);
}

/* Inverted zero-loop-spill 4-row x 1-token Q6_K DotProd decode kernel (ABI callee-save frame only):
 * outer k=0..3 loads aq0..aq3 and computes vb32 ONCE per quarter; 2-row parallel pairs (0,1) and (2,3)
 * eliminate all register-rotation movs and hide mla latency. */
__attribute__((noinline))
static void ampk_dp_q6k_4r_tok1(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                const uint8_t *qs, size_t q_stride, size_t q_row_stride,
                                const uint8_t *a, size_t nb, float out[4]) {
    const uint8x16_t m30 = vdupq_n_u8(0x30u), m3f = vdupq_n_u8(0x3Fu);
    const int32x4_t z = vdupq_n_s32(0);
    float32x4_t ve = vdupq_n_f32(0.0f), vo = vdupq_n_f32(0.0f);
    const uint8_t *hb = hdr, *qb = qs, *ab = a;
    for (size_t s = 0; s < nb; s++) {
        if (s + 2u < nb) {
            const uint8_t *pf = qb + 2u * q_stride;
            __builtin_prefetch(pf, 0, 0);
            __builtin_prefetch(pf + q_row_stride, 0, 0);
            __builtin_prefetch(pf + 2u * q_row_stride, 0, 0);
            __builtin_prefetch(pf + 3u * q_row_stride, 0, 0);
        }
        int32x4_t vs0 = z, vs1 = z, vs2 = z, vs3 = z;
        const uint8_t *qb2 = qb + 2u * q_row_stride;
        const uint8_t *hb2 = hb + 2u * h_row_stride;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned k = 0u; k < 4u; k++) {
            unsigned half = k >> 1, is = k & 1u;
            const uint8_t *aq = ab + 20u + (half << 7) + (is << 4);
            unsigned ql_off = (half << 6) + (is << 4);
            unsigned qh_off = 128u + (k << 4);
            unsigned sc_off = (half << 3) + is;
            int8x16_t aq0 = vld1q_s8((const int8_t *)(aq));
            int8x16_t aq1 = vld1q_s8((const int8_t *)(aq + 32u));
            int8x16_t aq2 = vld1q_s8((const int8_t *)(aq + 64u));
            int8x16_t aq3 = vld1q_s8((const int8_t *)(aq + 96u));
            int16x8_t b01 = vpaddq_s16(vpaddlq_s8(aq0), vpaddlq_s8(aq1));
            int16x8_t b23 = vpaddq_s16(vpaddlq_s8(aq2), vpaddlq_s8(aq3));
            int32x4_t vb32 = vshlq_n_s32(vpaddq_s32(vpaddlq_s16(b01), vpaddlq_s16(b23)), 5);
            ampk_dp_q6k_qtr_2rows(&vs0, &vs1, qb + ql_off, qb + qh_off, hb + sc_off,
                                  q_row_stride, h_row_stride, aq0, aq1, aq2, aq3, vb32, m30, m3f, z);
            ampk_dp_q6k_qtr_2rows(&vs2, &vs3, qb2 + ql_off, qb2 + qh_off, hb2 + sc_off,
                                  q_row_stride, h_row_stride, aq0, aq1, aq2, aq3, vb32, m30, m3f, z);
        }
        const uint8_t *h1 = hb + h_row_stride, *h3 = hb2 + h_row_stride;
        float32x4_t vdw = ampk_dp_f16x4_ptrs(hb + 16u, h1 + 16u, hb2 + 16u, h3 + 16u);
        float da = ampk_bits_f32(ampk_load_u32(ab));
        float32x4_t vt = vmulq_f32(vcvtq_f32_s32(ampk_neon_hsum4_s32(vs0, vs1, vs2, vs3)),
                                   vmulq_n_f32(vdw, da));
        if (s & 1u) vo = vaddq_f32(vo, vt);
        else ve = vaddq_f32(ve, vt);
        if (s + 1u < nb) { hb += h_stride; qb += q_stride; ab += AMPK_A8_256_BYTES; }
    }
    vst1q_f32(out, vaddq_f32(ve, vo));
}

#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void ampk_dp_qk_4r_loop(int is_q6, const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                               const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                               const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) {
        for (size_t i = 0; i < n_rg * m * 4u; i++) out[i] = 0.0f;
        return;
    }
    for (size_t rg = 0u; rg < n_rg; rg++) {
        const uint8_t *hr = hdr + rg * 4u * h_row_stride;
        const uint8_t *qr = qs + rg * 4u * q_row_stride;
        float *dst = out + rg * m * 4u;
        for (size_t t0 = 0u; t0 < m; t0++) {
            if (is_q6) ampk_dp_q6k_4r_tok1(hr, h_stride, h_row_stride, qr, q_stride, q_row_stride, a_ptrs[t0], nb, dst + t0 * 4u);
            else ampk_dp_q4k_4r_tok1(hr, h_stride, h_row_stride, qr, q_stride, q_row_stride, a_ptrs[t0], nb, dst + t0 * 4u);
        }
    }
}

#if defined(__clang__)
__attribute__((minsize))
#endif
void ampk_dot_q6_k_4r_a8_256_dotprod(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                     const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    ampk_dp_qk_4r_loop(1, hdr, h_stride, h_row_stride, qs, q_stride, q_row_stride, n_rg, a_ptrs, m, nb, out);
}
#endif /* AMPK_NEON_DOTPROD */

#endif /* AMPK_NEON_IMPL_H */
