/* WebAssembly SIMD128 and Relaxed-SIMD shared kernels (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 4.3,
 * 5.3, 5.4, 5.5, 7.9 and 8.1). Each tier unit defines AMPK_WASM_TIER (wasm or wasm_relaxed) and, for
 * relaxed SIMD, AMPK_WASM_RELAXED, then includes this header once. Baseline SIMD128-only kernels
 * (A8_32, A8_256, Q8_0 L1/L2/L2_rg, f32) are emitted once in ampk_tier_wasm.c (built with -msimd128
 * only) and shared by ampk_tier_wasm_relaxed.c (which emits Q4_0, Q4_K, and Q6_K kernels using
 * i32x4.relaxed_dot_i8x16_i7x16_add_s strictly on unsigned 4-bit [0, 15] and 6-bit [0, 63] weights
 * <= 127; compiled with -ffp-contract=off so no relaxed floating-point opcodes are emitted). */
#ifndef AMPK_WASM_IMPL_H
#define AMPK_WASM_IMPL_H

#include <wasm_simd128.h>

#include "ampk_kernels.h"
#include "ampk_wasm_f16.h"

#define AMPK_WCAT2(a, b) a##b
#define AMPK_WCAT(a, b) AMPK_WCAT2(a, b)
#define AMPK_WTIER_FN(name) AMPK_WCAT(name, AMPK_WASM_TIER)

#if defined(__clang__)
#define AMPK_WASM_MINSIZE __attribute__((minsize))
#define AMPK_WASM_NOUNROLL _Pragma("clang loop unroll(disable)")
#else
#define AMPK_WASM_MINSIZE
#define AMPK_WASM_NOUNROLL
#endif

/* Unpack all 8 Q4_K 6-bit (scale, min) pairs branchlessly from 12-byte scales array. */
static inline void ampk_wasm_q4k_unpack_sc_m(const uint8_t *sc12, int32_t sc[8], int32_t mn[8]) {
    uint32_t w0 = ampk_load_u32(sc12), w1 = ampk_load_u32(sc12 + 4u), w2 = ampk_load_u32(sc12 + 8u);
    AMPK_WASM_NOUNROLL
    for (unsigned i = 0; i < 4u; i++) {
        unsigned sh = i * 8u;
        sc[i] = (int32_t)((w0 >> sh) & 0x3Fu);
        mn[i] = (int32_t)((w1 >> sh) & 0x3Fu);
        sc[i + 4u] = (int32_t)(((w2 >> sh) & 0x0Fu) | (((w0 >> (sh + 6u)) & 0x03u) << 4));
        mn[i + 4u] = (int32_t)(((w2 >> (sh + 4u)) & 0x0Fu) | (((w1 >> (sh + 6u)) & 0x03u) << 4));
    }
}

/* Horizontal sum of four signed 32-bit lanes. */
static inline int32_t ampk_wasm_hsum_i32(v128_t v) {
    v128_t s1 = wasm_i32x4_add(v, wasm_i32x4_shuffle(v, v, 2, 3, 0, 1));
    return wasm_i32x4_extract_lane(s1, 0) + wasm_i32x4_extract_lane(s1, 1);
}

/* First half of hsum4_i32: fold two int32x4 vectors into [s0[0]+s0[2], s0[1]+s0[3], s1[0]+s1[2], s1[1]+s1[3]]. */
static inline v128_t ampk_wasm_hsum2_i32(v128_t s0, v128_t s1) {
    return wasm_i32x4_add(wasm_i32x4_shuffle(s0, s1, 0, 1, 4, 5),
                          wasm_i32x4_shuffle(s0, s1, 2, 3, 6, 7));
}

/* Second half of hsum4_i32: combine two folded pairs into [sum(s0), sum(s1), sum(s2), sum(s3)]. */
static inline v128_t ampk_wasm_hsum2_finish(v128_t p01, v128_t p23) {
    return wasm_i32x4_add(wasm_i32x4_shuffle(p01, p23, 0, 2, 4, 6),
                          wasm_i32x4_shuffle(p01, p23, 1, 3, 5, 7));
}

/* Horizontal sum of four int32x4 vectors into one int32x4 [sum(s0), sum(s1), sum(s2), sum(s3)]. */
static inline v128_t ampk_wasm_hsum4_i32(v128_t s0, v128_t s1, v128_t s2, v128_t s3) {
    return ampk_wasm_hsum2_finish(ampk_wasm_hsum2_i32(s0, s1), ampk_wasm_hsum2_i32(s2, s3));
}

/* Exact int32 sum of 16 signed int8 products via extmul + extadd_pairwise (used by 1-row Q8_0). */
static inline v128_t ampk_wasm_dot16_s8(v128_t acc, v128_t a, v128_t b) {
    v128_t lo = wasm_i16x8_extmul_low_i8x16(a, b);
    v128_t hi = wasm_i16x8_extmul_high_i8x16(a, b);
    v128_t p = wasm_i32x4_add(wasm_i32x4_extadd_pairwise_i16x8(lo),
                              wasm_i32x4_extadd_pairwise_i16x8(hi));
    return wasm_i32x4_add(acc, p);
}

/* Exact int32x4 pairwise dot of 16 int8 products from pre-extended int16x8 halves (no overflow for [-128,127]). */
static inline v128_t ampk_wasm_dot16_i16(v128_t al, v128_t ah, v128_t wl, v128_t wh) {
    return wasm_i32x4_add(wasm_i32x4_dot_i16x8(al, wl), wasm_i32x4_dot_i16x8(ah, wh));
}

/* Exact int32 sum of 16 signed int8 products against pre-extended a halves. */
static inline v128_t ampk_wasm_dot16_s8_pre(v128_t acc, v128_t al, v128_t ah, v128_t w_s8) {
    return wasm_i32x4_add(acc, ampk_wasm_dot16_i16(al, ah, wasm_i16x8_extend_low_i8x16(w_s8),
                                                   wasm_i16x8_extend_high_i8x16(w_s8)));
}

/* Exact int32 sum of 16 products: signed int8 a with unsigned 7-bit b in [0, 127]. */
static inline v128_t ampk_wasm_dot16_s8_u7(v128_t acc, v128_t a_s8, v128_t b_u7) {
#if defined(AMPK_WASM_RELAXED)
    return wasm_i32x4_relaxed_dot_i8x16_i7x16_add(a_s8, b_u7, acc);
#else
    return wasm_i32x4_add(acc, ampk_wasm_dot16_i16(wasm_i16x8_extend_low_i8x16(a_s8),
                                                   wasm_i16x8_extend_high_i8x16(a_s8),
                                                   wasm_u16x8_extend_low_u8x16(b_u7),
                                                   wasm_u16x8_extend_high_u8x16(b_u7)));
#endif
}

/* Exact int32 sum of 16 signed int8 lanes in one vector ([-2048, 2032]). */
static inline int32_t ampk_wasm_bsum16(v128_t a_s8) {
    return ampk_wasm_hsum_i32(wasm_i32x4_extadd_pairwise_i16x8(wasm_i16x8_extadd_pairwise_i8x16(a_s8)));
}

/* Scalar block accumulation step: p = f32(isum) * (dw * da), folded into acc[b & 1]. */
static inline void ampk_wasm_block_step(float acc[2], size_t b, int32_t isum,
                                        const uint8_t *wb, const uint8_t *ab) {
    float dw = ampk_f16_to_f32(ampk_load_u16(wb));
    float da = ampk_f16_to_f32(ampk_load_u16(ab));
    float p = (float)isum * (dw * da);
    acc[b & 1u] += p;
}

/* Load two adjacent Layout-2 rows (each 2x8 bytes across chunks c0, c1) with two 128-bit loads. */
static inline void ampk_wasm_load_pair_2x8(const uint8_t *c0, const uint8_t *c1, v128_t *r0, v128_t *r1) {
    v128_t p0 = wasm_v128_load(c0), p1 = wasm_v128_load(c1);
    *r0 = wasm_i64x2_shuffle(p0, p1, 0, 2);
    *r1 = wasm_i64x2_shuffle(p0, p1, 1, 3);
}

/* Load four f16 scales from four strided header pointers into one f32x4 vector (out-of-line: once/superblock). */
__attribute__((noinline, unused))
static v128_t ampk_wasm_f16x4_ptrs(const uint8_t *p0, const uint8_t *p1,
                                   const uint8_t *p2, const uint8_t *p3) {
    uint16_t h[4] = {ampk_load_u16(p0), ampk_load_u16(p1), ampk_load_u16(p2), ampk_load_u16(p3)};
    return ampk_wasm_f16x4_to_f32x4((const uint8_t *)h);
}

#if !defined(AMPK_WASM_RELAXED)

/* Scan n_vec4 * 4 floats for non-finite bits and max magnitude bits; returns 0 on non-finite. */
static inline int ampk_wasm_scan_amax(const float *x, int n_vec4, uint32_t *out_amax_bits) {
    v128_t bad = wasm_i32x4_splat(0);
    v128_t mag = wasm_i32x4_splat(0);
    const v128_t expo = wasm_i32x4_splat(0x7F800000);
    const v128_t abs_mask = wasm_i32x4_splat(0x7FFFFFFF);
    for (int i = 0; i < n_vec4; i++) {
        v128_t u = wasm_v128_load(x + 4 * i);
        bad = wasm_v128_or(bad, wasm_i32x4_eq(wasm_v128_and(u, expo), expo));
        mag = wasm_u32x4_max(mag, wasm_v128_and(u, abs_mask));
    }
    if (wasm_v128_any_true(bad)) return 0;
    v128_t m1 = wasm_u32x4_max(mag, wasm_i32x4_shuffle(mag, mag, 2, 3, 0, 1));
    v128_t m2 = wasm_u32x4_max(m1, wasm_i32x4_shuffle(m1, m1, 1, 0, 3, 2));
    *out_amax_bits = (uint32_t)wasm_u32x4_extract_lane(m2, 0);
    return 1;
}

/* Quantize 32 finite floats with multiplier id using IEEE-754 RNE (f32x4.nearest), returning exact sum. */
static inline int32_t ampk_wasm_quant32(const float *x, float id, uint8_t *dst) {
    const v128_t vid = wasm_f32x4_splat(id);
    const v128_t lo = wasm_i32x4_splat(-127);
    const v128_t hi = wasm_i32x4_splat(127);
    v128_t sum = wasm_i32x4_splat(0);
    for (int i = 0; i < 8; i += 4) {
        v128_t q0 = wasm_i32x4_min(wasm_i32x4_max(wasm_i32x4_trunc_sat_f32x4(
                        wasm_f32x4_nearest(wasm_f32x4_mul(wasm_v128_load(x + 4 * i), vid))), lo), hi);
        v128_t q1 = wasm_i32x4_min(wasm_i32x4_max(wasm_i32x4_trunc_sat_f32x4(
                        wasm_f32x4_nearest(wasm_f32x4_mul(wasm_v128_load(x + 4 * i + 4), vid))), lo), hi);
        v128_t q2 = wasm_i32x4_min(wasm_i32x4_max(wasm_i32x4_trunc_sat_f32x4(
                        wasm_f32x4_nearest(wasm_f32x4_mul(wasm_v128_load(x + 4 * i + 8), vid))), lo), hi);
        v128_t q3 = wasm_i32x4_min(wasm_i32x4_max(wasm_i32x4_trunc_sat_f32x4(
                        wasm_f32x4_nearest(wasm_f32x4_mul(wasm_v128_load(x + 4 * i + 12), vid))), lo), hi);
        sum = wasm_i32x4_add(sum, wasm_i32x4_add(wasm_i32x4_add(q0, q1), wasm_i32x4_add(q2, q3)));
        v128_t p01 = wasm_i16x8_narrow_i32x4(q0, q1);
        v128_t p23 = wasm_i16x8_narrow_i32x4(q2, q3);
        wasm_v128_store(dst + 4 * i, wasm_i8x16_narrow_i16x8(p01, p23));
    }
    return ampk_wasm_hsum_i32(sum);
}

AMPK_WASM_MINSIZE
int ampk_quant_a8_32_wasm(const float *x, size_t k, uint8_t *out) {
    if (k % 32 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 32; b++) {
        uint32_t amax_bits = 0u;
        uint8_t *blk = out + b * AMPK_A8_32_BYTES;
        if (!ampk_wasm_scan_amax(x + b * 32, 8, &amax_bits)) return AMPK_ERR_NONFINITE;
        float amax = ampk_bits_f32(amax_bits);
        uint16_t h = ampk_f32_to_f16(amax / 127.0f);
        if (h == 0x7C00u) return AMPK_ERR_RANGE;
        if (h == 0) {
            AMPK_MEMSET(blk, 0, AMPK_A8_32_BYTES);
        } else {
            int32_t s = ampk_wasm_quant32(x + b * 32, 127.0f / amax, blk + 4);
            ampk_store_u16(blk, h);
            ampk_store_u16(blk + 2, (uint16_t)(int16_t)s);
        }
    }
    return AMPK_OK;
}

AMPK_WASM_MINSIZE
int ampk_quant_a8_256_wasm(const float *x, size_t k, uint8_t *out) {
    if (k % 256 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 256; b++) {
        uint32_t amax_bits = 0u;
        uint8_t *blk = out + b * AMPK_A8_256_BYTES;
        if (!ampk_wasm_scan_amax(x + b * 256, 64, &amax_bits)) return AMPK_ERR_NONFINITE;
        if (amax_bits > AMPK_A8_256_MAX_BITS) return AMPK_ERR_RANGE;
        if (amax_bits < AMPK_A8_256_MIN_BITS) {
            AMPK_MEMSET(blk, 0, AMPK_A8_256_BYTES);
        } else {
            float amax = ampk_bits_f32(amax_bits);
            float d = amax / 127.0f;
            float id = 127.0f / amax;
            ampk_store_u32(blk, ampk_f32_bits(d));
            for (int g = 0; g < 8; g++) {
                int32_t bs = ampk_wasm_quant32(x + b * 256 + g * 32, id, blk + 20 + g * 32);
                ampk_store_u16(blk + 4 + g * 2, (uint16_t)(int16_t)bs);
            }
        }
    }
    return AMPK_OK;
}

float ampk_dot_f32_wasm(const float *x, const float *y, size_t n) {
    v128_t p03 = wasm_f32x4_splat(0.0f), p47 = wasm_f32x4_splat(0.0f);
    size_t e = 0;
    for (; e + 8 <= n; e += 8) {
        p03 = wasm_f32x4_add(p03, wasm_f32x4_mul(wasm_v128_load(x + e), wasm_v128_load(y + e)));
        p47 = wasm_f32x4_add(p47, wasm_f32x4_mul(wasm_v128_load(x + e + 4), wasm_v128_load(y + e + 4)));
    }
    float p[8];
    wasm_v128_store(p, p03);
    wasm_v128_store(p + 4, p47);
    for (size_t j = 0; e < n; e++, j++) {
        float prod = x[e] * y[e];
        p[j] += prod;
    }
    return ((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]));
}

AMPK_WASM_MINSIZE
float ampk_dot_q8_0_a8_32_wasm(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q8_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        v128_t s = wasm_i32x4_splat(0);
        s = ampk_wasm_dot16_s8(s, wasm_v128_load(wb + 2), wasm_v128_load(ab + 4));
        s = ampk_wasm_dot16_s8(s, wasm_v128_load(wb + 18), wasm_v128_load(ab + 20));
        ampk_wasm_block_step(acc, b, ampk_wasm_hsum_i32(s), wb, ab);
    }
    return acc[0] + acc[1];
}

AMPK_WASM_MINSIZE
void ampk_dot_q8_0_l1_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]) {
    v128_t acc0 = wasm_f32x4_splat(0.0f), acc1 = wasm_f32x4_splat(0.0f);
    v128_t z = wasm_i32x4_splat(0);
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = wq + b * 128u, *ab = a + b * AMPK_A8_32_BYTES;
        v128_t a0 = wasm_v128_load(ab + 4), a1 = wasm_v128_load(ab + 20);
        v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
        v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
        v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
        v128_t s0 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_v128_load(wb + 0u)), a1l, a1h, wasm_v128_load(wb + 16u));
        v128_t s1 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_v128_load(wb + 32u)), a1l, a1h, wasm_v128_load(wb + 48u));
        v128_t s2 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_v128_load(wb + 64u)), a1l, a1h, wasm_v128_load(wb + 80u));
        v128_t s3 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_v128_load(wb + 96u)), a1l, a1h, wasm_v128_load(wb + 112u));
        v128_t term = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(ampk_wasm_hsum4_i32(s0, s1, s2, s3)),
                                     wasm_f32x4_mul(ampk_wasm_f16x4_to_f32x4(ws + b * 8u), vda));
        if (b & 1u) acc1 = wasm_f32x4_add(acc1, term);
        else acc0 = wasm_f32x4_add(acc0, term);
    }
    wasm_v128_store(out, wasm_f32x4_add(acc0, acc1));
}

AMPK_WASM_MINSIZE
void ampk_dot_q8_0_l1_mt_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                    size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
    if (m == 1u) {
        ampk_dot_q8_0_l1_a8_32_wasm(wq, ws, a_ptrs[0], nb, out);
        return;
    }
    for (size_t t0 = 0; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        v128_t acc[2][4];
        for (size_t tk = 0; tk < 4u; tk++) {
            acc[0][tk] = wasm_f32x4_splat(0.0f);
            acc[1][tk] = wasm_f32x4_splat(0.0f);
        }
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *wb = wq + b * 128u;
            v128_t w0l[4], w0h[4], w1l[4], w1h[4];
            for (unsigned r = 0; r < 4u; r++) {
                v128_t w0 = wasm_v128_load(wb + r * 32u), w1 = wasm_v128_load(wb + r * 32u + 16u);
                w0l[r] = wasm_i16x8_extend_low_i8x16(w0); w0h[r] = wasm_i16x8_extend_high_i8x16(w0);
                w1l[r] = wasm_i16x8_extend_low_i8x16(w1); w1h[r] = wasm_i16x8_extend_high_i8x16(w1);
            }
            v128_t dw = ampk_wasm_f16x4_to_f32x4(ws + b * 8u);
            v128_t *ac = acc[b & 1u];
            for (size_t tk = 0; tk < mt; tk++) {
                const uint8_t *ab = a_ptrs[t0 + tk] + b * AMPK_A8_32_BYTES;
                v128_t a0 = wasm_v128_load(ab + 4), a1 = wasm_v128_load(ab + 20);
                v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
                v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
                v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
                v128_t s0 = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l, a0h, w0l[0], w0h[0]), ampk_wasm_dot16_i16(a1l, a1h, w1l[0], w1h[0]));
                v128_t s1 = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l, a0h, w0l[1], w0h[1]), ampk_wasm_dot16_i16(a1l, a1h, w1l[1], w1h[1]));
                v128_t s2 = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l, a0h, w0l[2], w0h[2]), ampk_wasm_dot16_i16(a1l, a1h, w1l[2], w1h[2]));
                v128_t s3 = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l, a0h, w0l[3], w0h[3]), ampk_wasm_dot16_i16(a1l, a1h, w1l[3], w1h[3]));
                ac[tk] = wasm_f32x4_add(ac[tk], wasm_f32x4_mul(wasm_f32x4_convert_i32x4(ampk_wasm_hsum4_i32(s0, s1, s2, s3)),
                                                               wasm_f32x4_mul(dw, vda)));
            }
        }
        for (size_t tk = 0; tk < mt; tk++) wasm_v128_store(out + (t0 + tk) * 4u, wasm_f32x4_add(acc[0][tk], acc[1][tk]));
    }
}

/* Single-token 8-row Q8_0 Layout-2 fast path: zero-shuffle 16 128-bit chunk loads/block. */
static inline void ampk_wasm_q8_l2_tok1(const uint8_t *wq, const uint8_t *ws, const uint8_t *a,
                                        size_t nb, float out[8]) {
    v128_t a00 = wasm_f32x4_splat(0.0f), a01 = wasm_f32x4_splat(0.0f);
    v128_t a10 = wasm_f32x4_splat(0.0f), a11 = wasm_f32x4_splat(0.0f);
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = wq + b * 256u, *ab = a + b * AMPK_A8_32_BYTES;
        v128_t av0 = wasm_v128_load(ab + 4), av1 = wasm_v128_load(ab + 20);
        v128_t a0l = wasm_i16x8_extend_low_i8x16(av0), a0h = wasm_i16x8_extend_high_i8x16(av0);
        v128_t a1l = wasm_i16x8_extend_low_i8x16(av1), a1h = wasm_i16x8_extend_high_i8x16(av1);
        v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
        v128_t sr[8];
        AMPK_WASM_NOUNROLL
        for (unsigned pr = 0; pr < 4u; pr++) {
            unsigned o = pr * 16u;
            v128_t c0 = wasm_v128_load(wb + o), c1 = wasm_v128_load(wb + 64u + o);
            v128_t c2 = wasm_v128_load(wb + 128u + o), c3 = wasm_v128_load(wb + 192u + o);
            sr[2u * pr] = wasm_i32x4_add(
                ampk_wasm_dot16_i16(a0l, a0h, wasm_i16x8_extend_low_i8x16(c0), wasm_i16x8_extend_low_i8x16(c1)),
                ampk_wasm_dot16_i16(a1l, a1h, wasm_i16x8_extend_low_i8x16(c2), wasm_i16x8_extend_low_i8x16(c3)));
            sr[2u * pr + 1u] = wasm_i32x4_add(
                ampk_wasm_dot16_i16(a0l, a0h, wasm_i16x8_extend_high_i8x16(c0), wasm_i16x8_extend_high_i8x16(c1)),
                ampk_wasm_dot16_i16(a1l, a1h, wasm_i16x8_extend_high_i8x16(c2), wasm_i16x8_extend_high_i8x16(c3)));
        }
        v128_t t0 = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(ampk_wasm_hsum4_i32(sr[0], sr[1], sr[2], sr[3])),
                                   wasm_f32x4_mul(ampk_wasm_f16x4_to_f32x4(ws + b * 16u), vda));
        v128_t t1 = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(ampk_wasm_hsum4_i32(sr[4], sr[5], sr[6], sr[7])),
                                   wasm_f32x4_mul(ampk_wasm_f16x4_to_f32x4(ws + b * 16u + 8u), vda));
        if (b & 1u) { a01 = wasm_f32x4_add(a01, t0); a11 = wasm_f32x4_add(a11, t1); }
        else { a00 = wasm_f32x4_add(a00, t0); a10 = wasm_f32x4_add(a10, t1); }
    }
    wasm_v128_store(out + 0u, wasm_f32x4_add(a00, a01));
    wasm_v128_store(out + 4u, wasm_f32x4_add(a10, a11));
}

/* Multi-row-group x multi-token Q8_0 Layout-2 kernel: extends A once per block across up to 8 row-groups (64 rows)
 * with zero-shuffle 16 128-bit chunk loads/block. */
void ampk_dot_q8_0_l2_rg_a8_32_wasm(const uint8_t *wq, const uint8_t *ws,
                                    size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) {
        for (size_t i = 0; i < n_rg * m * 8u; i++) out[i] = 0.0f;
        return;
    }
    if (m == 1u) {
        for (size_t rg = 0; rg < n_rg; rg++) {
            ampk_wasm_q8_l2_tok1(wq + rg * q_rg_bytes, ws + rg * s_rg_bytes, a_ptrs[0], nb, out + rg * 8u);
        }
        return;
    }
    for (size_t rg0 = 0; rg0 < n_rg; rg0 += 8u) {
        size_t ng = (n_rg - rg0 < 8u) ? (n_rg - rg0) : 8u;
        for (size_t t0 = 0; t0 < m; t0 += 4u) {
            size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
            v128_t acc[8][2][4][2];
            for (size_t rg = 0; rg < ng; rg++) {
                for (size_t tk = 0; tk < mt; tk++) {
                    acc[rg][0][tk][0] = wasm_f32x4_splat(0.0f); acc[rg][0][tk][1] = wasm_f32x4_splat(0.0f);
                    acc[rg][1][tk][0] = wasm_f32x4_splat(0.0f); acc[rg][1][tk][1] = wasm_f32x4_splat(0.0f);
                }
            }
            for (size_t b = 0; b < nb; b++) {
                v128_t a0l[4], a0h[4], a1l[4], a1h[4], vda[4];
                for (size_t tk = 0; tk < mt; tk++) {
                    const uint8_t *ab = a_ptrs[t0 + tk] + b * AMPK_A8_32_BYTES;
                    v128_t av0 = wasm_v128_load(ab + 4), av1 = wasm_v128_load(ab + 20);
                    a0l[tk] = wasm_i16x8_extend_low_i8x16(av0); a0h[tk] = wasm_i16x8_extend_high_i8x16(av0);
                    a1l[tk] = wasm_i16x8_extend_low_i8x16(av1); a1h[tk] = wasm_i16x8_extend_high_i8x16(av1);
                    vda[tk] = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
                }
                for (size_t tk = mt; tk < 4u; tk++) {
                    a0l[tk] = a0l[0]; a0h[tk] = a0h[0]; a1l[tk] = a1l[0]; a1h[tk] = a1h[0]; vda[tk] = vda[0];
                }
                size_t par = b & 1u;
                for (size_t rg = 0; rg < ng; rg++) {
                    const uint8_t *wb = wq + (rg0 + rg) * q_rg_bytes + b * 256u;
                    const uint8_t *wsb = ws + (rg0 + rg) * s_rg_bytes + b * 16u;
                    AMPK_WASM_NOUNROLL
                    for (unsigned h = 0; h < 2u; h++) {
                        unsigned r0 = h * 4u;
                        v128_t s_r[4][4]; /* [tk][ri] */
                        AMPK_WASM_NOUNROLL
                        for (unsigned ri = 0; ri < 4u; ri += 2u) {
                            unsigned o = (r0 + ri) * 8u;
                            v128_t c0 = wasm_v128_load(wb + o), c1 = wasm_v128_load(wb + 64u + o);
                            v128_t c2 = wasm_v128_load(wb + 128u + o), c3 = wasm_v128_load(wb + 192u + o);
                            v128_t w0l = wasm_i16x8_extend_low_i8x16(c0), w0h = wasm_i16x8_extend_low_i8x16(c1);
                            v128_t w1l = wasm_i16x8_extend_low_i8x16(c2), w1h = wasm_i16x8_extend_low_i8x16(c3);
                            s_r[0][ri] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[0], a0h[0], w0l, w0h), ampk_wasm_dot16_i16(a1l[0], a1h[0], w1l, w1h));
                            s_r[1][ri] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[1], a0h[1], w0l, w0h), ampk_wasm_dot16_i16(a1l[1], a1h[1], w1l, w1h));
                            s_r[2][ri] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[2], a0h[2], w0l, w0h), ampk_wasm_dot16_i16(a1l[2], a1h[2], w1l, w1h));
                            s_r[3][ri] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[3], a0h[3], w0l, w0h), ampk_wasm_dot16_i16(a1l[3], a1h[3], w1l, w1h));
                            w0l = wasm_i16x8_extend_high_i8x16(c0); w0h = wasm_i16x8_extend_high_i8x16(c1);
                            w1l = wasm_i16x8_extend_high_i8x16(c2); w1h = wasm_i16x8_extend_high_i8x16(c3);
                            s_r[0][ri + 1u] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[0], a0h[0], w0l, w0h), ampk_wasm_dot16_i16(a1l[0], a1h[0], w1l, w1h));
                            s_r[1][ri + 1u] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[1], a0h[1], w0l, w0h), ampk_wasm_dot16_i16(a1l[1], a1h[1], w1l, w1h));
                            s_r[2][ri + 1u] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[2], a0h[2], w0l, w0h), ampk_wasm_dot16_i16(a1l[2], a1h[2], w1l, w1h));
                            s_r[3][ri + 1u] = wasm_i32x4_add(ampk_wasm_dot16_i16(a0l[3], a0h[3], w0l, w0h), ampk_wasm_dot16_i16(a1l[3], a1h[3], w1l, w1h));
                        }
                        v128_t dw = ampk_wasm_f16x4_to_f32x4(wsb + h * 8u);
                        for (size_t tk = 0; tk < mt; tk++) {
                            v128_t sums = ampk_wasm_hsum4_i32(s_r[tk][0], s_r[tk][1], s_r[tk][2], s_r[tk][3]);
                            acc[rg][par][tk][h] = wasm_f32x4_add(
                                acc[rg][par][tk][h],
                                wasm_f32x4_mul(wasm_f32x4_convert_i32x4(sums), wasm_f32x4_mul(dw, vda[tk])));
                        }
                    }
                }
            }
            for (size_t rg = 0; rg < ng; rg++) {
                float *dst = out + (rg0 + rg) * m * 8u + t0 * 8u;
                for (size_t tk = 0; tk < mt; tk++) {
                    wasm_v128_store(dst + tk * 8u + 0u, wasm_f32x4_add(acc[rg][0][tk][0], acc[rg][1][tk][0]));
                    wasm_v128_store(dst + tk * 8u + 4u, wasm_f32x4_add(acc[rg][0][tk][1], acc[rg][1][tk][1]));
                }
            }
        }
    }
}

void ampk_dot_q8_0_l2_a8_32_wasm(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                 size_t m, size_t nb, float *out) {
    ampk_dot_q8_0_l2_rg_a8_32_wasm(wq, ws, 0u, 0u, 1u, a_ptrs, m, nb, out);
}

#endif /* !AMPK_WASM_RELAXED */

/* ---- Q6_K, Q4_0 and Q4_K kernels (SIMD128 dot_i16x8 vs Relaxed-SIMD i32x4.relaxed_dot_i8x16_i7x16_add_s) ---- */

/* Single-token 4-row Q6_K fast path (contiguous 4-row streaming, zero-c32 q_u6 in [0, 63], one hsum4_i32/superblock). */
static inline void ampk_wasm_q6k_4r_tok1(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                         const uint8_t *qs, size_t q_stride, size_t q_row_stride,
                                         const uint8_t *a, size_t nb, float out[4]) {
    const v128_t m0f = wasm_u8x16_splat(0x0Fu), m30 = wasm_u8x16_splat(0x30u), z = wasm_i32x4_splat(0);
    v128_t acc0 = wasm_f32x4_splat(0.0f), acc1 = wasm_f32x4_splat(0.0f);
    for (size_t s = 0; s < nb; s++) {
        const uint8_t *ab = a + s * AMPK_A8_256_BYTES;
        v128_t vda = wasm_f32x4_splat(ampk_bits_f32(ampk_load_u32(ab)));
        const uint8_t *hp[4] = {
            hdr + s * h_stride, hdr + h_row_stride + s * h_stride,
            hdr + 2u * h_row_stride + s * h_stride, hdr + 3u * h_row_stride + s * h_stride,
        };
        const uint8_t *qp[4] = {
            qs + s * q_stride, qs + q_row_stride + s * q_stride,
            qs + 2u * q_row_stride + s * q_stride, qs + 3u * q_row_stride + s * q_stride,
        };
        v128_t vss[4] = {z, z, z, z};
        int32_t sb[4] = {0, 0, 0, 0};
        AMPK_WASM_NOUNROLL
        for (unsigned half = 0; half < 2u; half++) {
            AMPK_WASM_NOUNROLL
            for (unsigned is = 0; is < 2u; is++) {
                unsigned o = is * 16u;
                const uint8_t *aq = ab + 20u + half * 128u + o;
                v128_t a0 = wasm_v128_load(aq), a2 = wasm_v128_load(aq + 32u);
                v128_t a4 = wasm_v128_load(aq + 64u), a6 = wasm_v128_load(aq + 96u);
                int32_t b0 = 32 * ampk_wasm_bsum16(a0), b2 = 32 * ampk_wasm_bsum16(a2);
                int32_t b4 = 32 * ampk_wasm_bsum16(a4), b6 = 32 * ampk_wasm_bsum16(a6);
#if !defined(AMPK_WASM_RELAXED)
                v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
                v128_t a2l = wasm_i16x8_extend_low_i8x16(a2), a2h = wasm_i16x8_extend_high_i8x16(a2);
                v128_t a4l = wasm_i16x8_extend_low_i8x16(a4), a4h = wasm_i16x8_extend_high_i8x16(a4);
                v128_t a6l = wasm_i16x8_extend_low_i8x16(a6), a6h = wasm_i16x8_extend_high_i8x16(a6);
#endif
                AMPK_WASM_NOUNROLL
                for (unsigned r = 0; r < 4u; r++) {
                    const uint8_t *ql = qp[r] + half * 64u, *qh = qp[r] + 128u + half * 32u, *sc = hp[r] + half * 8u;
                    v128_t ql0 = wasm_v128_load(ql + o), ql1 = wasm_v128_load(ql + o + 32u), qh0 = wasm_v128_load(qh + o);
                    v128_t q1 = wasm_v128_or(wasm_v128_and(ql0, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 4), m30));
                    v128_t q2 = wasm_v128_or(wasm_v128_and(ql1, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 2), m30));
                    v128_t q3 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql0, 4), m0f), wasm_v128_and(qh0, m30));
                    v128_t q4 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql1, 4), m0f), wasm_v128_and(wasm_u16x8_shr(qh0, 2), m30));
                    int32_t s0 = (int8_t)sc[is], s2 = (int8_t)sc[is + 2u], s4 = (int8_t)sc[is + 4u], s6 = (int8_t)sc[is + 6u];
#if defined(AMPK_WASM_RELAXED)
                    v128_t d0 = ampk_wasm_dot16_s8_u7(z, a0, q1);
                    v128_t d2 = ampk_wasm_dot16_s8_u7(z, a2, q2);
                    v128_t d4 = ampk_wasm_dot16_s8_u7(z, a4, q3);
                    v128_t d6 = ampk_wasm_dot16_s8_u7(z, a6, q4);
#else
                    v128_t d0 = ampk_wasm_dot16_i16(a0l, a0h, wasm_u16x8_extend_low_u8x16(q1), wasm_u16x8_extend_high_u8x16(q1));
                    v128_t d2 = ampk_wasm_dot16_i16(a2l, a2h, wasm_u16x8_extend_low_u8x16(q2), wasm_u16x8_extend_high_u8x16(q2));
                    v128_t d4 = ampk_wasm_dot16_i16(a4l, a4h, wasm_u16x8_extend_low_u8x16(q3), wasm_u16x8_extend_high_u8x16(q3));
                    v128_t d6 = ampk_wasm_dot16_i16(a6l, a6h, wasm_u16x8_extend_low_u8x16(q4), wasm_u16x8_extend_high_u8x16(q4));
#endif
                    vss[r] = wasm_i32x4_add(vss[r], wasm_i32x4_add(
                        wasm_i32x4_add(wasm_i32x4_mul(d0, wasm_i32x4_splat(s0)), wasm_i32x4_mul(d2, wasm_i32x4_splat(s2))),
                        wasm_i32x4_add(wasm_i32x4_mul(d4, wasm_i32x4_splat(s4)), wasm_i32x4_mul(d6, wasm_i32x4_splat(s6)))));
                    sb[r] += s0 * b0 + s2 * b2 + s4 * b4 + s6 * b6;
                }
            }
        }
        v128_t vdw = ampk_wasm_f16x4_ptrs(hp[0] + 16u, hp[1] + 16u, hp[2] + 16u, hp[3] + 16u);
        v128_t vss4 = wasm_i32x4_sub(ampk_wasm_hsum4_i32(vss[0], vss[1], vss[2], vss[3]), wasm_v128_load(sb));
        v128_t vt = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(vss4), wasm_f32x4_mul(vdw, vda));
        if (s & 1u) acc1 = wasm_f32x4_add(acc1, vt);
        else acc0 = wasm_f32x4_add(acc0, vt);
    }
    wasm_v128_store(out, wasm_f32x4_add(acc0, acc1));
}

/* Shared 4-row-group batched Q6_K kernel: transposed [j][tk] hoisted A, vectorized 4-token bias, register-resident accumulators. */
void AMPK_WTIER_FN(ampk_dot_q6_k_4r_a8_256_)(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                             const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                             const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) { for (size_t i = 0; i < n_rg * m * 4u; i++) out[i] = 0.0f; return; }
    if (m == 1u) {
        for (size_t rg = 0; rg < n_rg; rg++) {
            ampk_wasm_q6k_4r_tok1(hdr + rg * 4u * h_row_stride, h_stride, h_row_stride,
                                  qs + rg * 4u * q_row_stride, q_stride, q_row_stride, a_ptrs[0], nb, out + rg * 4u);
        }
        return;
    }
    const v128_t m0f = wasm_u8x16_splat(0x0Fu), m30 = wasm_u8x16_splat(0x30u), z = wasm_i32x4_splat(0);
    for (size_t rg0 = 0; rg0 < n_rg; rg0 += 8u) {
        size_t ng = (n_rg - rg0 < 8u) ? (n_rg - rg0) : 8u;
        for (size_t t0 = 0; t0 < m; t0 += 4u) {
            size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
            v128_t acc[8][2][4];
            AMPK_WASM_NOUNROLL
            for (size_t rg = 0; rg < ng; rg++) {
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < mt; tk++) { acc[rg][0][tk] = wasm_f32x4_splat(0.0f); acc[rg][1][tk] = wasm_f32x4_splat(0.0f); }
            }
            for (size_t s = 0; s < nb; s++) {
                v128_t vda[4];
                int32_t b32[16][4];
#if defined(AMPK_WASM_RELAXED)
                v128_t av[16][4];
#else
                v128_t al[16][4], ah[16][4];
#endif
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < 4u; tk++) {
                    const uint8_t *ab = a_ptrs[t0 + (tk < mt ? tk : 0u)] + s * AMPK_A8_256_BYTES;
                    vda[tk] = wasm_f32x4_splat(ampk_bits_f32(ampk_load_u32(ab)));
                    AMPK_WASM_NOUNROLL
                    for (unsigned j = 0; j < 16u; j++) {
                        v128_t a = wasm_v128_load(ab + 20u + j * 16u);
                        b32[j][tk] = 32 * ampk_wasm_bsum16(a);
#if defined(AMPK_WASM_RELAXED)
                        av[j][tk] = a;
#else
                        al[j][tk] = wasm_i16x8_extend_low_i8x16(a);
                        ah[j][tk] = wasm_i16x8_extend_high_i8x16(a);
#endif
                    }
                }
                size_t par = s & 1u;
                for (size_t rg = 0; rg < ng; rg++) {
                    size_t rb = (rg0 + rg) * 4u;
                    const uint8_t *hp[4] = {
                        hdr + (rb + 0u) * h_row_stride + s * h_stride, hdr + (rb + 1u) * h_row_stride + s * h_stride,
                        hdr + (rb + 2u) * h_row_stride + s * h_stride, hdr + (rb + 3u) * h_row_stride + s * h_stride,
                    };
                    const uint8_t *qp[4] = {
                        qs + (rb + 0u) * q_row_stride + s * q_stride, qs + (rb + 1u) * q_row_stride + s * q_stride,
                        qs + (rb + 2u) * q_row_stride + s * q_stride, qs + (rb + 3u) * q_row_stride + s * q_stride,
                    };
                    v128_t vss_r[4][4], vsb_row[4];
                    AMPK_WASM_NOUNROLL
                    for (unsigned r = 0; r < 4u; r++) {
                        v128_t sv0 = z, sv1 = z, sv2 = z, sv3 = z, vsb = z;
                        AMPK_WASM_NOUNROLL
                        for (unsigned half = 0; half < 2u; half++) {
                            const uint8_t *ql = qp[r] + half * 64u, *qh = qp[r] + 128u + half * 32u, *sc = hp[r] + half * 8u;
                            AMPK_WASM_NOUNROLL
                            for (unsigned is = 0; is < 2u; is++) {
                                unsigned o = is * 16u, jb = half * 8u + is;
                                v128_t ql0 = wasm_v128_load(ql + o), ql1 = wasm_v128_load(ql + o + 32u), qh0 = wasm_v128_load(qh + o);
                                v128_t q1 = wasm_v128_or(wasm_v128_and(ql0, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 4), m30));
                                v128_t q2 = wasm_v128_or(wasm_v128_and(ql1, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 2), m30));
                                v128_t q3 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql0, 4), m0f), wasm_v128_and(qh0, m30));
                                v128_t q4 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql1, 4), m0f), wasm_v128_and(wasm_u16x8_shr(qh0, 2), m30));
                                AMPK_WASM_NOUNROLL
                                for (unsigned sub = 0; sub < 4u; sub++) {
                                    v128_t qv = (sub == 0u) ? q1 : ((sub == 1u) ? q2 : ((sub == 2u) ? q3 : q4));
                                    unsigned jj = jb + sub * 2u;
                                    v128_t vsk = wasm_i32x4_splat((int8_t)sc[is + sub * 2u]);
#if defined(AMPK_WASM_RELAXED)
                                    sv0 = wasm_i32x4_add(sv0, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, av[jj][0], qv), vsk));
                                    sv1 = wasm_i32x4_add(sv1, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, av[jj][1], qv), vsk));
                                    sv2 = wasm_i32x4_add(sv2, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, av[jj][2], qv), vsk));
                                    sv3 = wasm_i32x4_add(sv3, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, av[jj][3], qv), vsk));
#else
                                    v128_t qvl = wasm_u16x8_extend_low_u8x16(qv), qvh = wasm_u16x8_extend_high_u8x16(qv);
                                    sv0 = wasm_i32x4_add(sv0, wasm_i32x4_mul(ampk_wasm_dot16_i16(al[jj][0], ah[jj][0], qvl, qvh), vsk));
                                    sv1 = wasm_i32x4_add(sv1, wasm_i32x4_mul(ampk_wasm_dot16_i16(al[jj][1], ah[jj][1], qvl, qvh), vsk));
                                    sv2 = wasm_i32x4_add(sv2, wasm_i32x4_mul(ampk_wasm_dot16_i16(al[jj][2], ah[jj][2], qvl, qvh), vsk));
                                    sv3 = wasm_i32x4_add(sv3, wasm_i32x4_mul(ampk_wasm_dot16_i16(al[jj][3], ah[jj][3], qvl, qvh), vsk));
#endif
                                    vsb = wasm_i32x4_add(vsb, wasm_i32x4_mul(wasm_v128_load(b32[jj]), vsk));
                                }
                            }
                        }
                        vss_r[0][r] = sv0; vss_r[1][r] = sv1; vss_r[2][r] = sv2; vss_r[3][r] = sv3;
                        vsb_row[r] = vsb;
                    }
                    /* Transpose vsb_row[r][tk] -> vsb_tok[tk][r]. */
                    v128_t bt0 = wasm_i32x4_shuffle(vsb_row[0], vsb_row[1], 0, 4, 1, 5);
                    v128_t bt1 = wasm_i32x4_shuffle(vsb_row[2], vsb_row[3], 0, 4, 1, 5);
                    v128_t bt2 = wasm_i32x4_shuffle(vsb_row[0], vsb_row[1], 2, 6, 3, 7);
                    v128_t bt3 = wasm_i32x4_shuffle(vsb_row[2], vsb_row[3], 2, 6, 3, 7);
                    v128_t vsb_t[4] = {
                        wasm_i64x2_shuffle(bt0, bt1, 0, 2), wasm_i64x2_shuffle(bt0, bt1, 1, 3),
                        wasm_i64x2_shuffle(bt2, bt3, 0, 2), wasm_i64x2_shuffle(bt2, bt3, 1, 3),
                    };
                    v128_t vdw = ampk_wasm_f16x4_ptrs(hp[0] + 16u, hp[1] + 16u, hp[2] + 16u, hp[3] + 16u);
                    AMPK_WASM_NOUNROLL
                    for (size_t tk = 0; tk < mt; tk++) {
                        v128_t vss = wasm_i32x4_sub(ampk_wasm_hsum4_i32(vss_r[tk][0], vss_r[tk][1], vss_r[tk][2], vss_r[tk][3]),
                                                    vsb_t[tk]);
                        acc[rg][par][tk] = wasm_f32x4_add(acc[rg][par][tk], wasm_f32x4_mul(wasm_f32x4_convert_i32x4(vss), wasm_f32x4_mul(vdw, vda[tk])));
                    }
                }
            }
            AMPK_WASM_NOUNROLL
            for (size_t rg = 0; rg < ng; rg++) {
                float *dst = out + (rg0 + rg) * m * 4u + t0 * 4u;
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < mt; tk++) wasm_v128_store(dst + tk * 4u, wasm_f32x4_add(acc[rg][0][tk], acc[rg][1][tk]));
            }
        }
    }
}

AMPK_WASM_MINSIZE
void AMPK_WTIER_FN(ampk_dot_q6_k_mt_a8_256_)(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                            const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (nb == 0u) { for (size_t i = 0; i < m; i++) out[i] = 0.0f; return; }
    const v128_t m0f = wasm_u8x16_splat(0x0Fu), m30 = wasm_u8x16_splat(0x30u), z = wasm_i32x4_splat(0);
    for (size_t tk = 0; tk < m; tk++) {
        float acc[2] = {0.0f, 0.0f};
        for (size_t s = 0; s < nb; s++) {
            const uint8_t *hb = hdr + s * h_stride, *qb = qs + s * q_stride, *ab = a_ptrs[tk] + s * AMPK_A8_256_BYTES;
            v128_t vss = z;
            int32_t sb = 0;
            AMPK_WASM_NOUNROLL
            for (unsigned half = 0; half < 2u; half++) {
                const uint8_t *ql = qb + half * 64u, *qh = qb + 128u + half * 32u, *sc = hb + half * 8u;
                AMPK_WASM_NOUNROLL
                for (unsigned is = 0; is < 2u; is++) {
                    unsigned o = is * 16u;
                    const uint8_t *aq = ab + 20u + half * 128u + o;
                    v128_t ql0 = wasm_v128_load(ql + o), ql1 = wasm_v128_load(ql + o + 32u), qh0 = wasm_v128_load(qh + o);
                    v128_t q1 = wasm_v128_or(wasm_v128_and(ql0, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 4), m30));
                    v128_t q2 = wasm_v128_or(wasm_v128_and(ql1, m0f), wasm_v128_and(wasm_i16x8_shl(qh0, 2), m30));
                    v128_t q3 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql0, 4), m0f), wasm_v128_and(qh0, m30));
                    v128_t q4 = wasm_v128_or(wasm_v128_and(wasm_u16x8_shr(ql1, 4), m0f), wasm_v128_and(wasm_u16x8_shr(qh0, 2), m30));
                    v128_t a0 = wasm_v128_load(aq), a2 = wasm_v128_load(aq + 32u);
                    v128_t a4 = wasm_v128_load(aq + 64u), a6 = wasm_v128_load(aq + 96u);
                    int32_t s0 = (int8_t)sc[is], s2 = (int8_t)sc[is + 2u], s4 = (int8_t)sc[is + 4u], s6 = (int8_t)sc[is + 6u];
                    vss = wasm_i32x4_add(vss, wasm_i32x4_add(
                        wasm_i32x4_add(wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, a0, q1), wasm_i32x4_splat(s0)),
                                       wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, a2, q2), wasm_i32x4_splat(s2))),
                        wasm_i32x4_add(wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, a4, q3), wasm_i32x4_splat(s4)),
                                       wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(z, a6, q4), wasm_i32x4_splat(s6)))));
                    sb += 32 * (s0 * ampk_wasm_bsum16(a0) + s2 * ampk_wasm_bsum16(a2) +
                                s4 * ampk_wasm_bsum16(a4) + s6 * ampk_wasm_bsum16(a6));
                }
            }
            acc[s & 1u] += (float)(ampk_wasm_hsum_i32(vss) - sb) *
                           (ampk_f16_to_f32(ampk_load_u16(hb + 16u)) * ampk_bits_f32(ampk_load_u32(ab)));
        }
        out[tk] = acc[0] + acc[1];
    }
}

float AMPK_WTIER_FN(ampk_dot_q6_k_a8_256_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    float r = 0.0f;
    if (nb != 0u) AMPK_WTIER_FN(ampk_dot_q6_k_mt_a8_256_)(w + 192u, AMPK_Q6_K_BYTES, w, AMPK_Q6_K_BYTES, &a, 1u, nb, &r);
    return r;
}

float AMPK_WTIER_FN(ampk_dot_q6_k_l3_a8_256_)(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    float r = 0.0f;
    AMPK_WTIER_FN(ampk_dot_q6_k_mt_a8_256_)(wh, AMPK_Q6_K_HDR_BYTES, wq, AMPK_Q6_K_Q_BYTES, &a, 1u, nb, &r);
    return r;
}

AMPK_WASM_MINSIZE
float AMPK_WTIER_FN(ampk_dot_q4_0_a8_32_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    const v128_t low_mask = wasm_u8x16_splat(0x0Fu);
#if !defined(AMPK_WASM_RELAXED)
    const v128_t eight = wasm_i8x16_splat(8);
#endif
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q4_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        v128_t packed = wasm_v128_load(wb + 2);
        v128_t a0 = wasm_v128_load(ab + 4);
        v128_t a1 = wasm_v128_load(ab + 20);
#if defined(AMPK_WASM_RELAXED)
        v128_t n_lo = wasm_v128_and(packed, low_mask);
        v128_t n_hi = wasm_u8x16_shr(packed, 4);
        v128_t s = ampk_wasm_dot16_s8_u7(wasm_i32x4_splat(0), a0, n_lo);
        s = ampk_wasm_dot16_s8_u7(s, a1, n_hi);
        int32_t as = (int32_t)(int16_t)ampk_load_u16(ab + 2);
        int32_t isum = ampk_wasm_hsum_i32(s) - 8 * as;
#else
        v128_t w_lo = wasm_i8x16_sub(wasm_v128_and(packed, low_mask), eight);
        v128_t w_hi = wasm_i8x16_sub(wasm_u8x16_shr(packed, 4), eight);
        v128_t s = ampk_wasm_dot16_s8_pre(wasm_i32x4_splat(0), wasm_i16x8_extend_low_i8x16(a0),
                                          wasm_i16x8_extend_high_i8x16(a0), w_lo);
        s = ampk_wasm_dot16_s8_pre(s, wasm_i16x8_extend_low_i8x16(a1),
                                   wasm_i16x8_extend_high_i8x16(a1), w_hi);
        int32_t isum = ampk_wasm_hsum_i32(s);
#endif
        ampk_wasm_block_step(acc, b, isum, wb, ab);
    }
    return acc[0] + acc[1];
}

/* One 4-row Layout-1 XOR-0x88 Q4_0 block term (SIMD128 exact >> 4; Relaxed-SIMD bias subtract). */
static inline v128_t ampk_wasm_q4_l1_block(const uint8_t *wq_b, const uint8_t *ws_b, const uint8_t *ab) {
    v128_t a0 = wasm_v128_load(ab + 4);
    v128_t a1 = wasm_v128_load(ab + 20);
    v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
    v128_t z = wasm_i32x4_splat(0);
    v128_t p0 = wasm_v128_load(wq_b + 0u), p1 = wasm_v128_load(wq_b + 16u);
    v128_t p2 = wasm_v128_load(wq_b + 32u), p3 = wasm_v128_load(wq_b + 48u);
#if defined(AMPK_WASM_RELAXED)
    const v128_t x88 = wasm_u8x16_splat(0x88u);
    const v128_t m0f = wasm_u8x16_splat(0x0Fu);
    v128_t r0 = wasm_v128_xor(p0, x88), r1 = wasm_v128_xor(p1, x88);
    v128_t r2 = wasm_v128_xor(p2, x88), r3 = wasm_v128_xor(p3, x88);
    v128_t s0 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wasm_v128_and(r0, m0f)), a1, wasm_u8x16_shr(r0, 4));
    v128_t s1 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wasm_v128_and(r1, m0f)), a1, wasm_u8x16_shr(r1, 4));
    v128_t s2 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wasm_v128_and(r2, m0f)), a1, wasm_u8x16_shr(r2, 4));
    v128_t s3 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wasm_v128_and(r3, m0f)), a1, wasm_u8x16_shr(r3, 4));
    v128_t bias = wasm_i32x4_splat(8 * (int32_t)(int16_t)ampk_load_u16(ab + 2));
    v128_t sums = wasm_i32x4_sub(ampk_wasm_hsum4_i32(s0, s1, s2, s3), bias);
#else
    const v128_t hi_mask = wasm_u8x16_splat(0xF0u);
    v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
    v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
    v128_t s0 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_i8x16_shl(p0, 4)), a1l, a1h, wasm_v128_and(p0, hi_mask));
    v128_t s1 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_i8x16_shl(p1, 4)), a1l, a1h, wasm_v128_and(p1, hi_mask));
    v128_t s2 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_i8x16_shl(p2, 4)), a1l, a1h, wasm_v128_and(p2, hi_mask));
    v128_t s3 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wasm_i8x16_shl(p3, 4)), a1l, a1h, wasm_v128_and(p3, hi_mask));
    v128_t sums = wasm_i32x4_shr(ampk_wasm_hsum4_i32(s0, s1, s2, s3), 4);
#endif
    v128_t dw = ampk_wasm_f16x4_to_f32x4(ws_b);
    return wasm_f32x4_mul(wasm_f32x4_convert_i32x4(sums), wasm_f32x4_mul(dw, vda));
}

AMPK_WASM_MINSIZE
void AMPK_WTIER_FN(ampk_dot_q4_0_l1_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *a,
                                           size_t nb, float out[4]) {
    v128_t acc0 = wasm_f32x4_splat(0.0f), acc1 = wasm_f32x4_splat(0.0f);
    for (size_t b = 0; b < nb; b++) {
        v128_t term = ampk_wasm_q4_l1_block(wq + b * 64u, ws + b * 8u, a + b * AMPK_A8_32_BYTES);
        if (b & 1u) acc1 = wasm_f32x4_add(acc1, term);
        else acc0 = wasm_f32x4_add(acc0, term);
    }
    wasm_v128_store(out, wasm_f32x4_add(acc0, acc1));
}

AMPK_WASM_MINSIZE
void AMPK_WTIER_FN(ampk_dot_q4_0_l1_mt_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                              size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
    v128_t z = wasm_i32x4_splat(0);
    for (size_t t0 = 0; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        v128_t acc[2][4];
        for (size_t tk = 0; tk < 4u; tk++) {
            acc[0][tk] = wasm_f32x4_splat(0.0f);
            acc[1][tk] = wasm_f32x4_splat(0.0f);
        }
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *wb = wq + b * 64u;
            v128_t p0 = wasm_v128_load(wb + 0u), p1 = wasm_v128_load(wb + 16u);
            v128_t p2 = wasm_v128_load(wb + 32u), p3 = wasm_v128_load(wb + 48u);
#if defined(AMPK_WASM_RELAXED)
            const v128_t x88 = wasm_u8x16_splat(0x88u), m0f = wasm_u8x16_splat(0x0Fu);
            v128_t r0 = wasm_v128_xor(p0, x88), r1 = wasm_v128_xor(p1, x88);
            v128_t r2 = wasm_v128_xor(p2, x88), r3 = wasm_v128_xor(p3, x88);
            v128_t wlo0 = wasm_v128_and(r0, m0f), whi0 = wasm_u8x16_shr(r0, 4);
            v128_t wlo1 = wasm_v128_and(r1, m0f), whi1 = wasm_u8x16_shr(r1, 4);
            v128_t wlo2 = wasm_v128_and(r2, m0f), whi2 = wasm_u8x16_shr(r2, 4);
            v128_t wlo3 = wasm_v128_and(r3, m0f), whi3 = wasm_u8x16_shr(r3, 4);
#else
            const v128_t hi_mask = wasm_u8x16_splat(0xF0u);
            v128_t wlo0 = wasm_i8x16_shl(p0, 4), whi0 = wasm_v128_and(p0, hi_mask);
            v128_t wlo1 = wasm_i8x16_shl(p1, 4), whi1 = wasm_v128_and(p1, hi_mask);
            v128_t wlo2 = wasm_i8x16_shl(p2, 4), whi2 = wasm_v128_and(p2, hi_mask);
            v128_t wlo3 = wasm_i8x16_shl(p3, 4), whi3 = wasm_v128_and(p3, hi_mask);
#endif
            v128_t dw = ampk_wasm_f16x4_to_f32x4(ws + b * 8u);
            v128_t *ac = acc[b & 1u];
            for (size_t tk = 0; tk < mt; tk++) {
                const uint8_t *ab = a_ptrs[t0 + tk] + b * AMPK_A8_32_BYTES;
                v128_t a0 = wasm_v128_load(ab + 4), a1 = wasm_v128_load(ab + 20);
                v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
#if defined(AMPK_WASM_RELAXED)
                v128_t s0 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo0), a1, whi0);
                v128_t s1 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo1), a1, whi1);
                v128_t s2 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo2), a1, whi2);
                v128_t s3 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo3), a1, whi3);
                v128_t bias = wasm_i32x4_splat(8 * (int32_t)(int16_t)ampk_load_u16(ab + 2));
                v128_t sums = wasm_i32x4_sub(ampk_wasm_hsum4_i32(s0, s1, s2, s3), bias);
#else
                v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
                v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
                v128_t s0 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo0), a1l, a1h, whi0);
                v128_t s1 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo1), a1l, a1h, whi1);
                v128_t s2 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo2), a1l, a1h, whi2);
                v128_t s3 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo3), a1l, a1h, whi3);
                v128_t sums = wasm_i32x4_shr(ampk_wasm_hsum4_i32(s0, s1, s2, s3), 4);
#endif
                ac[tk] = wasm_f32x4_add(ac[tk], wasm_f32x4_mul(wasm_f32x4_convert_i32x4(sums), wasm_f32x4_mul(dw, vda)));
            }
        }
        for (size_t tk = 0; tk < mt; tk++) wasm_v128_store(out + (t0 + tk) * 4u, wasm_f32x4_add(acc[0][tk], acc[1][tk]));
    }
}

/* One 4-row x mt-token Layout-2 XOR-0x88 Q4_0 block step into parity accumulator acc[0..mt-1]. */
static inline void ampk_wasm_q4_l2_step(v128_t acc[8], const uint8_t *wb, const uint8_t *ws_r0,
                                        const uint8_t *const *a_tile, size_t mt, size_t b, size_t r0) {
    v128_t p0, p1, p2, p3;
    ampk_wasm_load_pair_2x8(wb + r0 * 8u, wb + 64u + r0 * 8u, &p0, &p1);
    ampk_wasm_load_pair_2x8(wb + (r0 + 2u) * 8u, wb + 64u + (r0 + 2u) * 8u, &p2, &p3);
#if defined(AMPK_WASM_RELAXED)
    const v128_t x88 = wasm_u8x16_splat(0x88u), m0f = wasm_u8x16_splat(0x0Fu);
    v128_t r0v = wasm_v128_xor(p0, x88), r1v = wasm_v128_xor(p1, x88);
    v128_t r2v = wasm_v128_xor(p2, x88), r3v = wasm_v128_xor(p3, x88);
    v128_t wlo0 = wasm_v128_and(r0v, m0f), whi0 = wasm_u8x16_shr(r0v, 4);
    v128_t wlo1 = wasm_v128_and(r1v, m0f), whi1 = wasm_u8x16_shr(r1v, 4);
    v128_t wlo2 = wasm_v128_and(r2v, m0f), whi2 = wasm_u8x16_shr(r2v, 4);
    v128_t wlo3 = wasm_v128_and(r3v, m0f), whi3 = wasm_u8x16_shr(r3v, 4);
#else
    const v128_t hi_mask = wasm_u8x16_splat(0xF0u);
    v128_t wlo0 = wasm_i8x16_shl(p0, 4), whi0 = wasm_v128_and(p0, hi_mask);
    v128_t wlo1 = wasm_i8x16_shl(p1, 4), whi1 = wasm_v128_and(p1, hi_mask);
    v128_t wlo2 = wasm_i8x16_shl(p2, 4), whi2 = wasm_v128_and(p2, hi_mask);
    v128_t wlo3 = wasm_i8x16_shl(p3, 4), whi3 = wasm_v128_and(p3, hi_mask);
#endif
    v128_t dw = ampk_wasm_f16x4_to_f32x4(ws_r0);
    v128_t z = wasm_i32x4_splat(0);
    for (size_t tk = 0; tk < mt; tk++) {
        const uint8_t *ab = a_tile[tk] + b * AMPK_A8_32_BYTES;
        v128_t a0 = wasm_v128_load(ab + 4), a1 = wasm_v128_load(ab + 20);
        v128_t vda = wasm_f32x4_splat(ampk_f16_to_f32(ampk_load_u16(ab)));
#if defined(AMPK_WASM_RELAXED)
        v128_t s0 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo0), a1, whi0);
        v128_t s1 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo1), a1, whi1);
        v128_t s2 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo2), a1, whi2);
        v128_t s3 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, wlo3), a1, whi3);
        v128_t bias = wasm_i32x4_splat(8 * (int32_t)(int16_t)ampk_load_u16(ab + 2));
        v128_t sums = wasm_i32x4_sub(ampk_wasm_hsum4_i32(s0, s1, s2, s3), bias);
#else
        v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
        v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
        v128_t s0 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo0), a1l, a1h, whi0);
        v128_t s1 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo1), a1l, a1h, whi1);
        v128_t s2 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo2), a1l, a1h, whi2);
        v128_t s3 = ampk_wasm_dot16_s8_pre(ampk_wasm_dot16_s8_pre(z, a0l, a0h, wlo3), a1l, a1h, whi3);
        v128_t sums = wasm_i32x4_shr(ampk_wasm_hsum4_i32(s0, s1, s2, s3), 4);
#endif
        acc[tk] = wasm_f32x4_add(acc[tk], wasm_f32x4_mul(wasm_f32x4_convert_i32x4(sums), wasm_f32x4_mul(dw, vda)));
    }
}

AMPK_WASM_MINSIZE
void AMPK_WTIER_FN(ampk_dot_q4_0_l2_a8_32_)(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                           size_t m, size_t nb, float *out) {
    for (size_t t0 = 0; t0 < m; t0 += 8u) {
        size_t mt = (m - t0 < 8u) ? (m - t0) : 8u;
        for (size_t r0 = 0; r0 < 8u; r0 += 4u) {
            v128_t acc[2][8];
            for (size_t tk = 0; tk < 8u; tk++) {
                acc[0][tk] = wasm_f32x4_splat(0.0f);
                acc[1][tk] = wasm_f32x4_splat(0.0f);
            }
            for (size_t b = 0; b < nb; b++) {
                ampk_wasm_q4_l2_step(acc[b & 1u], wq + b * 128u, ws + (b * 8u + r0) * 2u, a_ptrs + t0, mt, b, r0);
            }
            for (size_t tk = 0; tk < mt; tk++) {
                wasm_v128_store(out + (t0 + tk) * 8u + r0, wasm_f32x4_add(acc[0][tk], acc[1][tk]));
            }
        }
    }
}

/* Single-token 4-row Q4_K fast path (contiguous 4-row streaming, branchless scales, one hsum4_i32/superblock). */
static inline void ampk_wasm_q4k_4r_tok1(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                         const uint8_t *qs, size_t q_stride, size_t q_row_stride,
                                         const uint8_t *a, size_t nb, float out[4]) {
    const v128_t m0f = wasm_u8x16_splat(0x0Fu), z = wasm_i32x4_splat(0);
    v128_t acc0 = wasm_f32x4_splat(0.0f), acc1 = wasm_f32x4_splat(0.0f);
    for (size_t s = 0; s < nb; s++) {
        const uint8_t *ab = a + s * AMPK_A8_256_BYTES;
        v128_t vda = wasm_f32x4_splat(ampk_bits_f32(ampk_load_u32(ab)));
        const uint8_t *hp[4] = {
            hdr + s * h_stride, hdr + h_row_stride + s * h_stride,
            hdr + 2u * h_row_stride + s * h_stride, hdr + 3u * h_row_stride + s * h_stride,
        };
        const uint8_t *qp[4] = {
            qs + s * q_stride, qs + q_row_stride + s * q_stride,
            qs + 2u * q_row_stride + s * q_stride, qs + 3u * q_row_stride + s * q_stride,
        };
        int32_t sc[4][8], mn[4][8];
        AMPK_WASM_NOUNROLL
        for (unsigned r = 0; r < 4u; r++) ampk_wasm_q4k_unpack_sc_m(hp[r] + 4u, sc[r], mn[r]);
        v128_t vss[4] = {z, z, z, z};
        int32_t sm[4] = {0, 0, 0, 0};
        AMPK_WASM_NOUNROLL
        for (unsigned p = 0; p < 4u; p++) {
            const uint8_t *ap = ab + 20u + p * 64u;
            int32_t bs0 = (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p) * 2u);
            int32_t bs1 = (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p + 1u) * 2u);
            v128_t a0 = wasm_v128_load(ap), a1 = wasm_v128_load(ap + 16u);
            v128_t a2 = wasm_v128_load(ap + 32u), a3 = wasm_v128_load(ap + 48u);
#if !defined(AMPK_WASM_RELAXED)
            v128_t a0l = wasm_i16x8_extend_low_i8x16(a0), a0h = wasm_i16x8_extend_high_i8x16(a0);
            v128_t a1l = wasm_i16x8_extend_low_i8x16(a1), a1h = wasm_i16x8_extend_high_i8x16(a1);
            v128_t a2l = wasm_i16x8_extend_low_i8x16(a2), a2h = wasm_i16x8_extend_high_i8x16(a2);
            v128_t a3l = wasm_i16x8_extend_low_i8x16(a3), a3h = wasm_i16x8_extend_high_i8x16(a3);
#endif
            AMPK_WASM_NOUNROLL
            for (unsigned r = 0; r < 4u; r++) {
                v128_t w0 = wasm_v128_load(qp[r] + p * 32u), w1 = wasm_v128_load(qp[r] + p * 32u + 16u);
                v128_t lo0 = wasm_v128_and(w0, m0f), lo1 = wasm_v128_and(w1, m0f);
                v128_t hi0 = wasm_v128_and(wasm_u16x8_shr(w0, 4), m0f), hi1 = wasm_v128_and(wasm_u16x8_shr(w1, 4), m0f);
#if defined(AMPK_WASM_RELAXED)
                v128_t d0 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a0, lo0), a1, lo1);
                v128_t d1 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, a2, hi0), a3, hi1);
#else
                v128_t d0 = wasm_i32x4_add(
                    ampk_wasm_dot16_i16(a0l, a0h, wasm_u16x8_extend_low_u8x16(lo0), wasm_u16x8_extend_high_u8x16(lo0)),
                    ampk_wasm_dot16_i16(a1l, a1h, wasm_u16x8_extend_low_u8x16(lo1), wasm_u16x8_extend_high_u8x16(lo1)));
                v128_t d1 = wasm_i32x4_add(
                    ampk_wasm_dot16_i16(a2l, a2h, wasm_u16x8_extend_low_u8x16(hi0), wasm_u16x8_extend_high_u8x16(hi0)),
                    ampk_wasm_dot16_i16(a3l, a3h, wasm_u16x8_extend_low_u8x16(hi1), wasm_u16x8_extend_high_u8x16(hi1)));
#endif
                vss[r] = wasm_i32x4_add(vss[r], wasm_i32x4_add(wasm_i32x4_mul(d0, wasm_i32x4_splat(sc[r][2u * p])),
                                                               wasm_i32x4_mul(d1, wasm_i32x4_splat(sc[r][2u * p + 1u]))));
                sm[r] += mn[r][2u * p] * bs0 + mn[r][2u * p + 1u] * bs1;
            }
        }
        v128_t vdw = ampk_wasm_f16x4_ptrs(hp[0], hp[1], hp[2], hp[3]);
        v128_t vdm = ampk_wasm_f16x4_ptrs(hp[0] + 2u, hp[1] + 2u, hp[2] + 2u, hp[3] + 2u);
        v128_t vss4 = ampk_wasm_hsum4_i32(vss[0], vss[1], vss[2], vss[3]);
        v128_t vt = wasm_f32x4_sub(wasm_f32x4_mul(wasm_f32x4_convert_i32x4(vss4), wasm_f32x4_mul(vdw, vda)),
                                   wasm_f32x4_mul(wasm_f32x4_convert_i32x4(wasm_v128_load(sm)), wasm_f32x4_mul(vdm, vda)));
        if (s & 1u) acc1 = wasm_f32x4_add(acc1, vt);
        else acc0 = wasm_f32x4_add(acc0, vt);
    }
    wasm_v128_store(out, wasm_f32x4_add(acc0, acc1));
}

/* Shared 4-row-group batched Q4_K kernel: register-resident tok1 for decode, transposed [j][tk] hoisted A + vectorized bias for prefill. */
void AMPK_WTIER_FN(ampk_dot_q4_k_4r_a8_256_)(const uint8_t *hdr, size_t h_stride, size_t h_row_stride,
                                             const uint8_t *qs, size_t q_stride, size_t q_row_stride, size_t n_rg,
                                             const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (n_rg == 0u || m == 0u) return;
    if (nb == 0u) { for (size_t i = 0; i < n_rg * m * 4u; i++) out[i] = 0.0f; return; }
    if (m == 1u) {
        for (size_t rg = 0; rg < n_rg; rg++) {
            ampk_wasm_q4k_4r_tok1(hdr + rg * 4u * h_row_stride, h_stride, h_row_stride,
                                  qs + rg * 4u * q_row_stride, q_stride, q_row_stride, a_ptrs[0], nb, out + rg * 4u);
        }
        return;
    }
    const v128_t m0f = wasm_u8x16_splat(0x0Fu);
    const v128_t z = wasm_i32x4_splat(0);
    for (size_t rg0 = 0; rg0 < n_rg; rg0 += 8u) {
        size_t ng = (n_rg - rg0 < 8u) ? (n_rg - rg0) : 8u;
        for (size_t t0 = 0; t0 < m; t0 += 4u) {
            size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
            v128_t acc[8][2][4];
            AMPK_WASM_NOUNROLL
            for (size_t rg = 0; rg < ng; rg++) {
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < mt; tk++) { acc[rg][0][tk] = wasm_f32x4_splat(0.0f); acc[rg][1][tk] = wasm_f32x4_splat(0.0f); }
            }
            for (size_t s = 0; s < nb; s++) {
                v128_t vda[4];
                int32_t bsum[8][4];
#if defined(AMPK_WASM_RELAXED)
                v128_t av[16][4];
#else
                v128_t al[16][4], ah[16][4];
#endif
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < 4u; tk++) {
                    const uint8_t *ab = a_ptrs[t0 + (tk < mt ? tk : 0u)] + s * AMPK_A8_256_BYTES;
                    vda[tk] = wasm_f32x4_splat(ampk_bits_f32(ampk_load_u32(ab)));
                    AMPK_WASM_NOUNROLL
                    for (unsigned j = 0; j < 8u; j++) bsum[j][tk] = (int32_t)(int16_t)ampk_load_u16(ab + 4u + j * 2u);
                    AMPK_WASM_NOUNROLL
                    for (unsigned j = 0; j < 16u; j++) {
                        v128_t a = wasm_v128_load(ab + 20u + j * 16u);
#if defined(AMPK_WASM_RELAXED)
                        av[j][tk] = a;
#else
                        al[j][tk] = wasm_i16x8_extend_low_i8x16(a);
                        ah[j][tk] = wasm_i16x8_extend_high_i8x16(a);
#endif
                    }
                }
                size_t par = s & 1u;
                for (size_t rg = 0; rg < ng; rg++) {
                    size_t rb = (rg0 + rg) * 4u;
                    const uint8_t *hp[4] = {
                        hdr + (rb + 0u) * h_row_stride + s * h_stride, hdr + (rb + 1u) * h_row_stride + s * h_stride,
                        hdr + (rb + 2u) * h_row_stride + s * h_stride, hdr + (rb + 3u) * h_row_stride + s * h_stride,
                    };
                    const uint8_t *qp[4] = {
                        qs + (rb + 0u) * q_row_stride + s * q_stride, qs + (rb + 1u) * q_row_stride + s * q_stride,
                        qs + (rb + 2u) * q_row_stride + s * q_stride, qs + (rb + 3u) * q_row_stride + s * q_stride,
                    };
                    v128_t vss_r[4][4], vsm_row[4];
                    AMPK_WASM_NOUNROLL
                    for (unsigned r = 0; r < 4u; r++) {
                        int32_t sc[8], mn[8];
                        ampk_wasm_q4k_unpack_sc_m(hp[r] + 4u, sc, mn);
                        v128_t sr0 = z, sr1 = z, sr2 = z, sr3 = z, vmr = z;
                        AMPK_WASM_NOUNROLL
                        for (unsigned p = 0; p < 4u; p++) {
                            v128_t w0 = wasm_v128_load(qp[r] + p * 32u), w1 = wasm_v128_load(qp[r] + p * 32u + 16u);
                            unsigned j0 = p * 4u;
#if defined(AMPK_WASM_RELAXED)
                            {
                                v128_t lo0 = wasm_v128_and(w0, m0f), lo1 = wasm_v128_and(w1, m0f);
                                v128_t vsc0 = wasm_i32x4_splat(sc[2u * p]);
                                sr0 = wasm_i32x4_add(sr0, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0][0], lo0), av[j0 + 1u][0], lo1), vsc0));
                                sr1 = wasm_i32x4_add(sr1, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0][1], lo0), av[j0 + 1u][1], lo1), vsc0));
                                sr2 = wasm_i32x4_add(sr2, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0][2], lo0), av[j0 + 1u][2], lo1), vsc0));
                                sr3 = wasm_i32x4_add(sr3, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0][3], lo0), av[j0 + 1u][3], lo1), vsc0));
                            }
                            {
                                v128_t hi0 = wasm_v128_and(wasm_u16x8_shr(w0, 4), m0f), hi1 = wasm_v128_and(wasm_u16x8_shr(w1, 4), m0f);
                                v128_t vsc1 = wasm_i32x4_splat(sc[2u * p + 1u]);
                                sr0 = wasm_i32x4_add(sr0, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0 + 2u][0], hi0), av[j0 + 3u][0], hi1), vsc1));
                                sr1 = wasm_i32x4_add(sr1, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0 + 2u][1], hi0), av[j0 + 3u][1], hi1), vsc1));
                                sr2 = wasm_i32x4_add(sr2, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0 + 2u][2], hi0), av[j0 + 3u][2], hi1), vsc1));
                                sr3 = wasm_i32x4_add(sr3, wasm_i32x4_mul(ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, av[j0 + 2u][3], hi0), av[j0 + 3u][3], hi1), vsc1));
                            }
                            vmr = wasm_i32x4_add(vmr, wasm_i32x4_add(
                                wasm_i32x4_mul(wasm_v128_load(bsum[2u * p]), wasm_i32x4_splat(mn[2u * p])),
                                wasm_i32x4_mul(wasm_v128_load(bsum[2u * p + 1u]), wasm_i32x4_splat(mn[2u * p + 1u]))));
#else
                            v128_t lo0 = wasm_v128_and(w0, m0f), lo1 = wasm_v128_and(w1, m0f);
                            v128_t hi0 = wasm_v128_and(wasm_u16x8_shr(w0, 4), m0f), hi1 = wasm_v128_and(wasm_u16x8_shr(w1, 4), m0f);
                            AMPK_WASM_NOUNROLL
                            for (unsigned sub = 0; sub < 2u; sub++) {
                                v128_t u0 = (sub == 0u) ? lo0 : hi0, u1 = (sub == 0u) ? lo1 : hi1;
                                unsigned jj = j0 + sub * 2u, ksc = 2u * p + sub;
                                v128_t vsc = wasm_i32x4_splat(sc[ksc]);
                                v128_t u0l = wasm_u16x8_extend_low_u8x16(u0), u0h = wasm_u16x8_extend_high_u8x16(u0);
                                v128_t u1l = wasm_u16x8_extend_low_u8x16(u1), u1h = wasm_u16x8_extend_high_u8x16(u1);
                                sr0 = wasm_i32x4_add(sr0, wasm_i32x4_mul(wasm_i32x4_add(ampk_wasm_dot16_i16(al[jj][0], ah[jj][0], u0l, u0h), ampk_wasm_dot16_i16(al[jj + 1u][0], ah[jj + 1u][0], u1l, u1h)), vsc));
                                sr1 = wasm_i32x4_add(sr1, wasm_i32x4_mul(wasm_i32x4_add(ampk_wasm_dot16_i16(al[jj][1], ah[jj][1], u0l, u0h), ampk_wasm_dot16_i16(al[jj + 1u][1], ah[jj + 1u][1], u1l, u1h)), vsc));
                                sr2 = wasm_i32x4_add(sr2, wasm_i32x4_mul(wasm_i32x4_add(ampk_wasm_dot16_i16(al[jj][2], ah[jj][2], u0l, u0h), ampk_wasm_dot16_i16(al[jj + 1u][2], ah[jj + 1u][2], u1l, u1h)), vsc));
                                sr3 = wasm_i32x4_add(sr3, wasm_i32x4_mul(wasm_i32x4_add(ampk_wasm_dot16_i16(al[jj][3], ah[jj][3], u0l, u0h), ampk_wasm_dot16_i16(al[jj + 1u][3], ah[jj + 1u][3], u1l, u1h)), vsc));
                                vmr = wasm_i32x4_add(vmr, wasm_i32x4_mul(wasm_v128_load(bsum[ksc]), wasm_i32x4_splat(mn[ksc])));
                            }
#endif
                        }
                        vss_r[0][r] = sr0; vss_r[1][r] = sr1; vss_r[2][r] = sr2; vss_r[3][r] = sr3;
                        vsm_row[r] = vmr;
                    }
                    v128_t mt0 = wasm_i32x4_shuffle(vsm_row[0], vsm_row[1], 0, 4, 1, 5);
                    v128_t mt1 = wasm_i32x4_shuffle(vsm_row[2], vsm_row[3], 0, 4, 1, 5);
                    v128_t mt2 = wasm_i32x4_shuffle(vsm_row[0], vsm_row[1], 2, 6, 3, 7);
                    v128_t mt3 = wasm_i32x4_shuffle(vsm_row[2], vsm_row[3], 2, 6, 3, 7);
                    v128_t vsm_t[4] = {
                        wasm_i64x2_shuffle(mt0, mt1, 0, 2), wasm_i64x2_shuffle(mt0, mt1, 1, 3),
                        wasm_i64x2_shuffle(mt2, mt3, 0, 2), wasm_i64x2_shuffle(mt2, mt3, 1, 3),
                    };
                    v128_t vdw = ampk_wasm_f16x4_ptrs(hp[0], hp[1], hp[2], hp[3]);
                    v128_t vdm = ampk_wasm_f16x4_ptrs(hp[0] + 2u, hp[1] + 2u, hp[2] + 2u, hp[3] + 2u);
                    AMPK_WASM_NOUNROLL
                    for (size_t tk = 0; tk < mt; tk++) {
                        v128_t vss = ampk_wasm_hsum4_i32(vss_r[tk][0], vss_r[tk][1], vss_r[tk][2], vss_r[tk][3]);
                        v128_t t1 = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(vss), wasm_f32x4_mul(vdw, vda[tk]));
                        v128_t t2 = wasm_f32x4_mul(wasm_f32x4_convert_i32x4(vsm_t[tk]), wasm_f32x4_mul(vdm, vda[tk]));
                        acc[rg][par][tk] = wasm_f32x4_add(acc[rg][par][tk], wasm_f32x4_sub(t1, t2));
                    }
                }
            }
            AMPK_WASM_NOUNROLL
            for (size_t rg = 0; rg < ng; rg++) {
                float *dst = out + (rg0 + rg) * m * 4u + t0 * 4u;
                AMPK_WASM_NOUNROLL
                for (size_t tk = 0; tk < mt; tk++) wasm_v128_store(dst + tk * 4u, wasm_f32x4_add(acc[rg][0][tk], acc[rg][1][tk]));
            }
        }
    }
}

AMPK_WASM_MINSIZE
void AMPK_WTIER_FN(ampk_dot_q4_k_mt_a8_256_)(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                            const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (nb == 0u) { for (size_t i = 0; i < m; i++) out[i] = 0.0f; return; }
    const v128_t m0f = wasm_u8x16_splat(0x0Fu), z = wasm_i32x4_splat(0);
    for (size_t tk = 0; tk < m; tk++) {
        float acc[2] = {0.0f, 0.0f};
        for (size_t s = 0; s < nb; s++) {
            const uint8_t *hb = hdr + s * h_stride, *qb = qs + s * q_stride, *ab = a_ptrs[tk] + s * AMPK_A8_256_BYTES;
            int32_t sc[8], mn[8], sm = 0;
            v128_t vss = z;
            ampk_wasm_q4k_unpack_sc_m(hb + 4u, sc, mn);
            AMPK_WASM_NOUNROLL
            for (unsigned p = 0; p < 4u; p++) {
                v128_t q0 = wasm_v128_load(qb + p * 32u), q1 = wasm_v128_load(qb + p * 32u + 16u);
                const uint8_t *ap = ab + 20u + p * 64u;
                v128_t d0 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, wasm_v128_load(ap), wasm_v128_and(q0, m0f)),
                                                  wasm_v128_load(ap + 16u), wasm_v128_and(q1, m0f));
                v128_t d1 = ampk_wasm_dot16_s8_u7(ampk_wasm_dot16_s8_u7(z, wasm_v128_load(ap + 32u), wasm_u8x16_shr(q0, 4)),
                                                  wasm_v128_load(ap + 48u), wasm_u8x16_shr(q1, 4));
                vss = wasm_i32x4_add(vss, wasm_i32x4_add(wasm_i32x4_mul(d0, wasm_i32x4_splat(sc[2u * p])),
                                                         wasm_i32x4_mul(d1, wasm_i32x4_splat(sc[2u * p + 1u]))));
                sm += mn[2u * p] * (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p) * 2u) +
                      mn[2u * p + 1u] * (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p + 1u) * 2u);
            }
            float da = ampk_bits_f32(ampk_load_u32(ab));
            acc[s & 1u] += (float)ampk_wasm_hsum_i32(vss) * (ampk_f16_to_f32(ampk_load_u16(hb)) * da) -
                           (float)sm * (ampk_f16_to_f32(ampk_load_u16(hb + 2u)) * da);
        }
        out[tk] = acc[0] + acc[1];
    }
}

float AMPK_WTIER_FN(ampk_dot_q4_k_a8_256_)(const uint8_t *w, const uint8_t *a, size_t nb) {
    float r = 0.0f;
    if (nb != 0u) AMPK_WTIER_FN(ampk_dot_q4_k_mt_a8_256_)(w, AMPK_Q4_K_BYTES, w + 16, AMPK_Q4_K_BYTES, &a, 1u, nb, &r);
    return r;
}

float AMPK_WTIER_FN(ampk_dot_q4_k_l3_a8_256_)(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    float r = 0.0f;
    AMPK_WTIER_FN(ampk_dot_q4_k_mt_a8_256_)(wh, AMPK_Q4_K_HDR_BYTES, wq, AMPK_Q4_K_Q_BYTES, &a, 1u, nb, &r);
    return r;
}

#endif /* AMPK_WASM_IMPL_H */
