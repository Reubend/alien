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

/* Add 4 rows of one token's int32 sums into float32x4 accumulator (zero FMA, exact >> 4 for Q4_0). */
static inline __attribute__((always_inline))
float32x4_t i8mm_add_vec4(float32x4_t acc, int32x4_t sums, float32x4_t dw, float da, int shift4) {
    if (shift4) sums = vshrq_n_s32(sums, 4);
    return vaddq_f32(acc, vmulq_f32(vcvtq_f32_s32(sums), vmulq_n_f32(dw, da)));
}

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

/* One 64-byte Layout-2 Q8_0 chunk over pre-packed 4-token A (8 smmla, 0 vzip, 4 temp regs). */
static inline __attribute__((always_inline))
void i8mm_q8_pk_chunk4(const uint8_t *wc, const int8_t *ac,
                       int32x4_t *a00, int32x4_t *a10, int32x4_t *a20, int32x4_t *a30,
                       int32x4_t *a01, int32x4_t *a11, int32x4_t *a21, int32x4_t *a31) {
    int8x16_t av0 = vld1q_s8(ac + 0u), av1 = vld1q_s8(ac + 16u);
    int8x16_t w0 = vld1q_s8((const int8_t *)(wc + 0u));
    int8x16_t w1 = vld1q_s8((const int8_t *)(wc + 16u));
    *a00 = vmmlaq_s32(*a00, w0, av0); *a10 = vmmlaq_s32(*a10, w1, av0);
    *a01 = vmmlaq_s32(*a01, w0, av1); *a11 = vmmlaq_s32(*a11, w1, av1);
    int8x16_t w2 = vld1q_s8((const int8_t *)(wc + 32u));
    int8x16_t w3 = vld1q_s8((const int8_t *)(wc + 48u));
    *a20 = vmmlaq_s32(*a20, w2, av0); *a30 = vmmlaq_s32(*a30, w3, av0);
    *a21 = vmmlaq_s32(*a21, w2, av1); *a31 = vmmlaq_s32(*a31, w3, av1);
}

/* One Layout-2 Q8_0 block (8 rows x 4 tokens) accumulating directly into target even/odd regs (0 spills). */
static inline __attribute__((always_inline))
void i8mm_q8_rg_blk(const uint8_t *wb, const uint8_t *ws_b, const int8_t *ap_b, const float *dab,
                    float32x4_t *lo0, float32x4_t *hi0, float32x4_t *lo1, float32x4_t *hi1,
                    float32x4_t *lo2, float32x4_t *hi2, float32x4_t *lo3, float32x4_t *hi3) {
    int32x4_t z = vdupq_n_s32(0);
    int32x4_t a00 = z, a10 = z, a20 = z, a30 = z;
    int32x4_t a01 = z, a11 = z, a21 = z, a31 = z;
    i8mm_q8_pk_chunk4(wb + 0u,   ap_b + 0u,  &a00, &a10, &a20, &a30, &a01, &a11, &a21, &a31);
    i8mm_q8_pk_chunk4(wb + 64u,  ap_b + 32u, &a00, &a10, &a20, &a30, &a01, &a11, &a21, &a31);
    i8mm_q8_pk_chunk4(wb + 128u, ap_b + 64u, &a00, &a10, &a20, &a30, &a01, &a11, &a21, &a31);
    i8mm_q8_pk_chunk4(wb + 192u, ap_b + 96u, &a00, &a10, &a20, &a30, &a01, &a11, &a21, &a31);
    float32x4_t dw_lo = ampk_neon_f16x4_to_f32x4(ws_b);
    float32x4_t dw_hi = ampk_neon_f16x4_to_f32x4(ws_b + 8u);
    float32x4_t vda = vld1q_f32(dab);
    *lo0 = vaddq_f32(*lo0, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a00, a10)), vmulq_laneq_f32(dw_lo, vda, 0)));
    *lo1 = vaddq_f32(*lo1, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a00, a10)), vmulq_laneq_f32(dw_lo, vda, 1)));
    *hi0 = vaddq_f32(*hi0, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a20, a30)), vmulq_laneq_f32(dw_hi, vda, 0)));
    *hi1 = vaddq_f32(*hi1, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a20, a30)), vmulq_laneq_f32(dw_hi, vda, 1)));
    *lo2 = vaddq_f32(*lo2, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a01, a11)), vmulq_laneq_f32(dw_lo, vda, 2)));
    *lo3 = vaddq_f32(*lo3, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a01, a11)), vmulq_laneq_f32(dw_lo, vda, 3)));
    *hi2 = vaddq_f32(*hi2, vmulq_f32(vcvtq_f32_s32(vuzp1q_s32(a21, a31)), vmulq_laneq_f32(dw_hi, vda, 2)));
    *hi3 = vaddq_f32(*hi3, vmulq_f32(vcvtq_f32_s32(vuzp2q_s32(a21, a31)), vmulq_laneq_f32(dw_hi, vda, 3)));
}

/* Pack 4 tokens' K_TILE <= 32 blocks into contiguous 2x8 I8MM slices ap[kb][128] + da[kb][4]. */
#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void i8mm_q8_rg_pack_a(const uint8_t *const a_ptrs[4], size_t b0, size_t kb,
                              int8_t ap[32][128], float da[32][4]) {
    const uint8_t *a0 = a_ptrs[0], *a1 = a_ptrs[1], *a2 = a_ptrs[2], *a3 = a_ptrs[3];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t b = 0u; b < kb; b++) {
        size_t ao = (b0 + b) * AMPK_A8_32_BYTES;
        const uint8_t *x0 = a0 + ao, *x1 = a1 + ao, *x2 = a2 + ao, *x3 = a3 + ao;
        vst1q_f32(da[b], i8mm_f16x4_ptrs(x0, x1, x2, x3));
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned h = 0u; h < 2u; h++) {
            unsigned off = 4u + h * 16u, dst_o = h * 64u;
            int8x16_t l0, h0, l1, h1;
            i8mm_zip_2x8(vld1q_s8((const int8_t *)(x0 + off)), vld1q_s8((const int8_t *)(x1 + off)), &l0, &h0);
            i8mm_zip_2x8(vld1q_s8((const int8_t *)(x2 + off)), vld1q_s8((const int8_t *)(x3 + off)), &l1, &h1);
            vst1q_s8(ap[b] + dst_o + 0u,  l0); vst1q_s8(ap[b] + dst_o + 16u, l1);
            vst1q_s8(ap[b] + dst_o + 32u, h0); vst1q_s8(ap[b] + dst_o + 48u, h1);
        }
    }
}

/* Static register-resident batched Layout-2 Q8_0 core (requires m == 4, 1 <= n_rg <= max_rg, nb > 0;
 * split even/odd passes keep only 8 float accs + 8 smmla accs live -> 0 spills, 0 b&1 branch; stack <= 7600 B). */
__attribute__((noinline))
static void i8mm_dot_q8_0_l2_rg_core(const uint8_t *wq, const uint8_t *ws,
                                     size_t q_rg_bytes, size_t s_rg_bytes, size_t n_rg,
                                     const uint8_t *const *a_ptrs, size_t nb, float *out) {
    int8_t ap[32][128];
    float da[32][4];
    float acc[8][2][4][8];
    for (size_t b0 = 0u; b0 < nb; b0 += 32u) {
        size_t kb = (nb - b0 < 32u) ? (nb - b0) : 32u;
        int is_first = (b0 == 0u), is_last = (b0 + kb == nb);
        i8mm_q8_rg_pack_a(a_ptrs, b0, kb, ap, da);
        for (size_t rg = 0u; rg < n_rg; rg++) {
            float32x4_t zf = vdupq_n_f32(0.0f);
            const uint8_t *wqb = wq + rg * q_rg_bytes + b0 * 256u;
            const uint8_t *wsb = ws + rg * s_rg_bytes + b0 * 16u;
            float *dst = out + rg * 32u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned eo = 0u; eo < 2u; eo++) {
                float32x4_t lo0, hi0, lo1, hi1, lo2, hi2, lo3, hi3;
                if (is_first) {
                    lo0 = zf; hi0 = zf; lo1 = zf; hi1 = zf;
                    lo2 = zf; hi2 = zf; lo3 = zf; hi3 = zf;
                } else {
                    lo0 = vld1q_f32(acc[rg][eo][0] + 0u); hi0 = vld1q_f32(acc[rg][eo][0] + 4u);
                    lo1 = vld1q_f32(acc[rg][eo][1] + 0u); hi1 = vld1q_f32(acc[rg][eo][1] + 4u);
                    lo2 = vld1q_f32(acc[rg][eo][2] + 0u); hi2 = vld1q_f32(acc[rg][eo][2] + 4u);
                    lo3 = vld1q_f32(acc[rg][eo][3] + 0u); hi3 = vld1q_f32(acc[rg][eo][3] + 4u);
                }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (size_t b = eo; b < kb; b += 2u) {
                    if (b + 2u < kb) __builtin_prefetch(wqb + (b + 2u) * 256u, 0, 0);
                    i8mm_q8_rg_blk(wqb + b * 256u, wsb + b * 16u, ap[b], da[b],
                                   &lo0, &hi0, &lo1, &hi1, &lo2, &hi2, &lo3, &hi3);
                }
                if (is_last) {
                    if (eo == 0u) {
                        vst1q_f32(dst + 0u,  lo0); vst1q_f32(dst + 4u,  hi0);
                        vst1q_f32(dst + 8u,  lo1); vst1q_f32(dst + 12u, hi1);
                        vst1q_f32(dst + 16u, lo2); vst1q_f32(dst + 20u, hi2);
                        vst1q_f32(dst + 24u, lo3); vst1q_f32(dst + 28u, hi3);
                    } else {
                        vst1q_f32(dst + 0u,  vaddq_f32(vld1q_f32(dst + 0u),  lo0));
                        vst1q_f32(dst + 4u,  vaddq_f32(vld1q_f32(dst + 4u),  hi0));
                        vst1q_f32(dst + 8u,  vaddq_f32(vld1q_f32(dst + 8u),  lo1));
                        vst1q_f32(dst + 12u, vaddq_f32(vld1q_f32(dst + 12u), hi1));
                        vst1q_f32(dst + 16u, vaddq_f32(vld1q_f32(dst + 16u), lo2));
                        vst1q_f32(dst + 20u, vaddq_f32(vld1q_f32(dst + 20u), hi2));
                        vst1q_f32(dst + 24u, vaddq_f32(vld1q_f32(dst + 24u), lo3));
                        vst1q_f32(dst + 28u, vaddq_f32(vld1q_f32(dst + 28u), hi3));
                    }
                } else {
                    vst1q_f32(acc[rg][eo][0] + 0u, lo0); vst1q_f32(acc[rg][eo][0] + 4u, hi0);
                    vst1q_f32(acc[rg][eo][1] + 0u, lo1); vst1q_f32(acc[rg][eo][1] + 4u, hi1);
                    vst1q_f32(acc[rg][eo][2] + 0u, lo2); vst1q_f32(acc[rg][eo][2] + 4u, hi2);
                    vst1q_f32(acc[rg][eo][3] + 0u, lo3); vst1q_f32(acc[rg][eo][3] + 4u, hi3);
                }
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
    if (nb == 0u) { for (size_t i = 0; i < m * 8u; i++) out[i] = 0.0f; return; }
    const uint8x16_t hi_mask = vdupq_n_u8(0xF0u);
    for (size_t t0 = 0u; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        const uint8_t *aps[4] = {a_ptrs[t0], (mt > 1u) ? a_ptrs[t0 + 1u] : a_ptrs[t0],
                                 (mt > 2u) ? a_ptrs[t0 + 2u] : a_ptrs[t0], (mt > 3u) ? a_ptrs[t0 + 3u] : a_ptrs[t0]};
        float32x4_t zf = vdupq_n_f32(0.0f);
        float32x4_t elo[4] = {zf, zf, zf, zf}, ehi[4] = {zf, zf, zf, zf};
        float32x4_t olo[4] = {zf, zf, zf, zf}, ohi[4] = {zf, zf, zf, zf};
        for (size_t b = 0u; b < nb; b++) {
            const uint8_t *wb = wq + b * 128u, *ws_b = ws + b * 16u;
            size_t ao = b * AMPK_A8_32_BYTES;
            int32x4_t z = vdupq_n_s32(0), a[2][4] = {{z, z, z, z}, {z, z, z, z}};
            int8x16_t al[2][2], ah[2][2];
            for (size_t p = 0u; p < (mt > 2u ? 2u : 1u); p++) {
                i8mm_zip_2x8(vld1q_s8((const int8_t *)(aps[2u * p] + ao + 4u)),
                             vld1q_s8((const int8_t *)(aps[2u * p + 1u] + ao + 4u)), &al[p][0], &al[p][1]);
                i8mm_zip_2x8(vld1q_s8((const int8_t *)(aps[2u * p] + ao + 20u)),
                             vld1q_s8((const int8_t *)(aps[2u * p + 1u] + ao + 20u)), &ah[p][0], &ah[p][1]);
            }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (size_t c = 0u; c < 2u; c++) {
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (size_t r = 0u; r < 4u; r++) {
                    uint8x16_t pv = vld1q_u8(wb + c * 64u + r * 16u);
                    int8x16_t wl = vreinterpretq_s8_u8(vshlq_n_u8(pv, 4)), wh = vreinterpretq_s8_u8(vandq_u8(pv, hi_mask));
                    a[0][r] = vmmlaq_s32(vmmlaq_s32(a[0][r], wl, al[0][c]), wh, ah[0][c]);
                    if (mt > 2u) a[1][r] = vmmlaq_s32(vmmlaq_s32(a[1][r], wl, al[1][c]), wh, ah[1][c]);
                }
            }
            float32x4_t dw_lo = ampk_neon_f16x4_to_f32x4(ws_b), dw_hi = ampk_neon_f16x4_to_f32x4(ws_b + 8u);
            float32x4_t *dlo = (b & 1u) ? olo : elo, *dhi = (b & 1u) ? ohi : ehi;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (size_t tk = 0u; tk < mt; tk++) {
                size_t p = tk >> 1;
                float da = ampk_neon_f16_to_f32(ampk_load_u16(aps[tk] + ao));
                int32x4_t slo = (tk & 1u) ? vuzp2q_s32(a[p][0], a[p][1]) : vuzp1q_s32(a[p][0], a[p][1]);
                int32x4_t shi = (tk & 1u) ? vuzp2q_s32(a[p][2], a[p][3]) : vuzp1q_s32(a[p][2], a[p][3]);
                dlo[tk] = i8mm_add_vec4(dlo[tk], slo, dw_lo, da, 1);
                dhi[tk] = i8mm_add_vec4(dhi[tk], shi, dw_hi, da, 1);
            }
        }
        for (size_t tk = 0u; tk < mt; tk++) {
            vst1q_f32(out + (t0 + tk) * 8u, vaddq_f32(elo[tk], olo[tk]));
            vst1q_f32(out + (t0 + tk) * 8u + 4u, vaddq_f32(ehi[tk], ohi[tk]));
        }
    }
}

/* Register-only 64-bit unpack of Q4_K 8 scales and 8 mins (zero stack arrays). */
static inline void i8mm_q4k_unpack_u64(const uint8_t *sc12, uint64_t *osc, uint64_t *omn) {
    uint32_t u0 = ampk_load_u32(sc12), u1 = ampk_load_u32(sc12 + 4u), u2 = ampk_load_u32(sc12 + 8u);
    *osc = (uint64_t)(u0 & 0x3F3F3F3Fu) | ((uint64_t)((u2 & 0x0F0F0F0Fu) | ((u0 >> 2) & 0x30303030u)) << 32);
    *omn = (uint64_t)(u1 & 0x3F3F3F3Fu) | ((uint64_t)(((u2 >> 4) & 0x0F0F0F0Fu) | ((u1 >> 2) & 0x30303030u)) << 32);
}

static inline int32x4_t i8mm_hsum4(int32x4_t s0, int32x4_t s1, int32x4_t s2, int32x4_t s3) {
    return vpaddq_s32(vpaddq_s32(s0, s1), vpaddq_s32(s2, s3));
}

/* Pack 8 tokens' one A8_256 superblock at byte offset ao into ap[16][128] + da[8] + optional bs[8][8] / b32[16][8]. */
#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void i8mm_pack_a8_256_8t(const uint8_t *const a_ptrs[8], size_t ao, int16_t bs_out[8][8],
                                int8_t ap[16][128], float da[8], int32_t b32[16][8]) {
    for (unsigned tk = 0u; tk < 8u; tk++) {
        const uint8_t *ab = a_ptrs[tk] + ao;
        da[tk] = ampk_bits_f32(ampk_load_u32(ab));
        if (bs_out) vst1q_s16(bs_out[tk], vreinterpretq_s16_u8(vld1q_u8(ab + 4u)));
    }
    for (unsigned sl = 0u; sl < 16u; sl++) {
        unsigned qo = 20u + sl * 16u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (unsigned p = 0u; p < 4u; p++) {
            int8x16_t x0 = vld1q_s8((const int8_t *)(a_ptrs[2u * p] + ao + qo));
            int8x16_t x1 = vld1q_s8((const int8_t *)(a_ptrs[2u * p + 1u] + ao + qo));
            if (b32) {
                b32[sl][2u * p] = (int32_t)vaddlvq_s8(x0) * 32;
                b32[sl][2u * p + 1u] = (int32_t)vaddlvq_s8(x1) * 32;
            }
            int8x16_t lo, hi;
            i8mm_zip_2x8(x0, x1, &lo, &hi);
            vst1q_s8(ap[sl] + p * 32u, lo);
            vst1q_s8(ap[sl] + p * 32u + 16u, hi);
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
        for (size_t rg = 0u; rg < n_rg; rg++) {
            const uint8_t *h0 = hdr + rg * 4u * h_row_stride + s * h_stride;
            const uint8_t *h1 = h0 + h_row_stride, *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
            const uint8_t *q0 = qs + rg * 4u * q_row_stride + s * q_stride;
            const uint8_t *q1 = q0 + q_row_stride, *q2 = q1 + q_row_stride, *q3 = q2 + q_row_stride;
            if (rg + 1u < n_rg) {
                const uint8_t *nq = q3 + q_row_stride;
                __builtin_prefetch(nq, 0, 0);
                __builtin_prefetch(nq + q_row_stride, 0, 0);
                __builtin_prefetch(nq + 2u * q_row_stride, 0, 0);
                __builtin_prefetch(nq + 3u * q_row_stride, 0, 0);
            }
            uint64_t sc0, sc1, sc2, sc3, mn0, mn1, mn2, mn3;
            i8mm_q4k_unpack_u64(h0 + 4u, &sc0, &mn0); i8mm_q4k_unpack_u64(h1 + 4u, &sc1, &mn1);
            i8mm_q4k_unpack_u64(h2 + 4u, &sc2, &mn2); i8mm_q4k_unpack_u64(h3 + 4u, &sc3, &mn3);
            uint8x8_t u0 = vcreate_u8(sc0), u1 = vcreate_u8(sc1), u2 = vcreate_u8(sc2), u3 = vcreate_u8(sc3);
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
                unsigned qo = (sb >> 1) * 32u, sl = sb * 2u, hi = sb & 1u;
                int32x4_t vsc = vreinterpretq_s32_u32(vmovl_u16(vget_low_u16(vmovl_u8(vget_low_u8(sc_01)))));
                sc_01 = vextq_u8(sc_01, sc_23, 4);
                sc_23 = vextq_u8(sc_23, sc_23, 4);
                int32x4_t m01_0 = z, m01_1 = z, m01_2 = z, m01_3 = z;
                int32x4_t m23_0 = z, m23_1 = z, m23_2 = z, m23_3 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (unsigned h16 = 0u; h16 < 2u; h16++) {
                    unsigned qoff = qo + h16 * 16u;
                    uint8x16_t r0 = vld1q_u8(q0 + qoff), r1 = vld1q_u8(q1 + qoff);
                    uint8x16_t r2 = vld1q_u8(q2 + qoff), r3 = vld1q_u8(q3 + qoff);
                    I8MM_4X8_PK_ACC(vreinterpretq_s8_u8(hi ? vshrq_n_u8(r0, 4) : vandq_u8(r0, low_mask)),
                                    vreinterpretq_s8_u8(hi ? vshrq_n_u8(r1, 4) : vandq_u8(r1, low_mask)),
                                    vreinterpretq_s8_u8(hi ? vshrq_n_u8(r2, 4) : vandq_u8(r2, low_mask)),
                                    vreinterpretq_s8_u8(hi ? vshrq_n_u8(r3, 4) : vandq_u8(r3, low_mask)),
                                    ap[sl + h16]);
                }
                I8MM_4X8_MLA(vsc);
            }
            float32x4_t vdw, vdm;
            i8mm_q4k_load_dm(h0, h1, h2, h3, &vdw, &vdm);
            int16x8_t vm0 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(mn0))), vm1 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(mn1)));
            int16x8_t vm2 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(mn2))), vm3 = vreinterpretq_s16_u16(vmovl_u8(vcreate_u8(mn3)));
            int32x4_t vss_a[8] = {vss0, vss1, vss2, vss3, vss4, vss5, vss6, vss7};
            i8mm_q4k_term(vm0, vm1, vm2, vm3, vdw, vdm, vss_a, bs, da, eo[rg], s);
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
    const uint8x16_t m0f = vdupq_n_u8(0x0Fu), m03 = vdupq_n_u8(0x03u);
    const uint8x16_t m0c = vdupq_n_u8(0x0Cu), m30 = vdupq_n_u8(0x30u);
    const int32x4_t z = vdupq_n_s32(0);
    int8_t ap[16][128];
    int32_t b32[16][8];
    float da[8];
    float eo[16][2][8][4];
    float32x4_t zf = vdupq_n_f32(0.0f);
    for (size_t s = 0u; s < nb; s++) {
        i8mm_pack_a8_256_8t(a_ptrs, s * AMPK_A8_256_BYTES, NULL, ap, da, b32);
        for (size_t rg = 0u; rg < n_rg; rg++) {
            const uint8_t *h0 = hdr + rg * 4u * h_row_stride + s * h_stride;
            const uint8_t *h1 = h0 + h_row_stride, *h2 = h1 + h_row_stride, *h3 = h2 + h_row_stride;
            const uint8_t *q0 = qs + rg * 4u * q_row_stride + s * q_stride;
            const uint8_t *q1 = q0 + q_row_stride, *q2 = q1 + q_row_stride, *q3 = q2 + q_row_stride;
            if (rg + 1u < n_rg) {
                const uint8_t *nq = q3 + q_row_stride;
                __builtin_prefetch(nq, 0, 0);
                __builtin_prefetch(nq + q_row_stride, 0, 0);
                __builtin_prefetch(nq + 2u * q_row_stride, 0, 0);
                __builtin_prefetch(nq + 3u * q_row_stride, 0, 0);
            }
            int32x4_t vss0 = z, vss1 = z, vss2 = z, vss3 = z, vss4 = z, vss5 = z, vss6 = z, vss7 = z;
            const uint8_t *qps[4] = {q0, q1, q2, q3};
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (unsigned half = 0u; half < 2u; half++) {
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                for (unsigned is = 0u; is < 2u; is++) {
                    unsigned o = is * 16u, so = half * 8u + is, sl0 = half * 8u + is;
                    unsigned qlo = half * 64u + o, qho = 128u + half * 32u + o;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                    for (unsigned g = 0u; g < 4u; g++) {
                        unsigned ql_off = qlo + ((g & 1u) << 5);
                        int8x16_t w[4];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
                        for (unsigned r = 0u; r < 4u; r++) {
                            uint8x16_t qlv = vld1q_u8(qps[r] + ql_off), qhv = vld1q_u8(qps[r] + qho);
                            uint8x16_t lo = (g >= 2u) ? vshrq_n_u8(qlv, 4) : vandq_u8(qlv, m0f);
                            uint8x16_t hi;
                            if (g == 0u) hi = vshlq_n_u8(vandq_u8(qhv, m03), 4);
                            else if (g == 1u) hi = vshlq_n_u8(vandq_u8(qhv, m0c), 2);
                            else if (g == 2u) hi = vandq_u8(qhv, m30);
                            else hi = vshlq_n_u8(vshrq_n_u8(qhv, 6), 4);
                            w[r] = vreinterpretq_s8_u8(vorrq_u8(lo, hi));
                        }
                        int32x4_t m01_0 = z, m01_1 = z, m01_2 = z, m01_3 = z;
                        int32x4_t m23_0 = z, m23_1 = z, m23_2 = z, m23_3 = z;
                        I8MM_4X8_PK_ACC(w[0], w[1], w[2], w[3], ap[sl0 + g * 2u]);
                        int32x4_t vsc_ = i8mm_s32x4_regs((int8_t)h0[so + g * 2u], (int8_t)h1[so + g * 2u],
                                                         (int8_t)h2[so + g * 2u], (int8_t)h3[so + g * 2u]);
                        I8MM_4X8_MLA_SUB(vsc_, b32[sl0 + g * 2u]);
                    }
                }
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
