/* AMPK 0-ULP bit-exact F16xF32 and F32xF32 multi-token & GEMM tile helpers, included solely by
 * ext/ml_mobile/ampk_ops_text.c (Section 5.5 8-partial reduction order, zero FMA). */
#ifndef AMPK_TEXT_GEMM_H
#define AMPK_TEXT_GEMM_H

#if defined(__aarch64__)
/* Exact 8-partial pairwise reduction: ((p0+p1)+(p2+p3)) + ((p4+p5)+(p6+p7)) (Section 5.5). */
static inline float neon_reduce8(float32x4_t p03, float32x4_t p47) {
    float32x4_t a = vpaddq_f32(p03, p47), b = vpaddq_f32(a, a);
    return vgetq_lane_f32(b, 0) + vgetq_lane_f32(b, 1);
}
#endif

#if defined(__wasm_simd128__)
/* Shared 0-ULP multi-token SIMD128 dot product for F16 (is_f16=1) and F32 (is_f16=0) weights. */
__attribute__((noinline))
static void dot_mt_wasm(const void *w, int is_f16, const float *const *x_ptrs, size_t m, size_t n, float *out) {
    const uint8_t *w16 = (const uint8_t *)w;
    const float *w32 = (const float *)w;
    size_t t0 = 0;
    for (; t0 + 2u <= m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        float p[4][8];
        v128_t z = wasm_f32x4_splat(0.0f);
        for (size_t tk = 0u; tk < mt; tk++) { wasm_v128_store(p[tk], z); wasm_v128_store(p[tk] + 4, z); }
        size_t e = 0;
        for (; e + 8u <= n; e += 8u) {
            v128_t w0, w1;
            if (is_f16) ampk_wasm_f16x8_to_f32x4x2(w16 + 2u * e, &w0, &w1);
            else { w0 = wasm_v128_load(w32 + e); w1 = wasm_v128_load(w32 + e + 4u); }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (size_t tk = 0u; tk < mt; tk++) {
                const float *xt = x_ptrs[t0 + tk] + e;
                wasm_v128_store(p[tk],     wasm_f32x4_add(wasm_v128_load(p[tk]),     wasm_f32x4_mul(w0, wasm_v128_load(xt))));
                wasm_v128_store(p[tk] + 4, wasm_f32x4_add(wasm_v128_load(p[tk] + 4), wasm_f32x4_mul(w1, wasm_v128_load(xt + 4u))));
            }
        }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (; e < n; e++) {
            float wv = is_f16 ? text_f16_to_f32(ampk_load_u16(w16 + 2u * e)) : w32[e];
            size_t lane = e & 7u;
            for (size_t tk = 0u; tk < mt; tk++) p[tk][lane] += wv * x_ptrs[t0 + tk][e];
        }
        dot_mt_reduce(p, mt, out + t0);
    }
    for (; t0 < m; t0++) out[t0] = is_f16 ? text_dot_f16_f32(w16, x_ptrs[t0], n) : ampk_dot_f32_wasm(w32, x_ptrs[t0], n);
}
#endif

#if defined(__aarch64__)
/* Cold scalar tail for ampk_dot_f16_f32_mt (only hit when n % 8 != 0; head_dim is always % 8 == 0). */
AMPK_COLD_OP
static void f16_mt_tail_neon(const uint8_t *w_f16, const float *const x[4], size_t mt, size_t e, size_t n,
                             float p[4][8]) {
    for (; e < n; e++) {
        float wv = ampk_neon_f16_to_f32(ampk_load_u16(w_f16 + 2u * e));
        size_t lane = e & 7u;
        for (size_t tk = 0u; tk < mt; tk++) p[tk][lane] += wv * x[tk][e];
    }
}
#endif

/* Shared outlined multi-token 0-ULP F16xF32 dot product (4-token SIMD reuse across AArch64, Wasm32, x64). */
__attribute__((noinline))
void ampk_dot_f16_f32_mt(const uint8_t *w_f16, const float *const *x_ptrs, size_t m, size_t n, float *out) {
#if defined(__wasm_simd128__)
    dot_mt_wasm(w_f16, 1, x_ptrs, m, n, out);
#else
    if (n == 0u) { for (size_t i = 0; i < m; i++) out[i] = 0.0f; return; }
    size_t t0 = 0;
#if defined(__aarch64__)
    for (; t0 + 2u <= m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        const float *x0 = x_ptrs[t0], *x1 = x_ptrs[t0 + 1u];
        const float *x2 = (mt > 2u) ? x_ptrs[t0 + 2u] : x0;
        const float *x3 = (mt > 3u) ? x_ptrs[t0 + 3u] : x0;
        float32x4_t z = vdupq_n_f32(0.0f);
        float32x4_t a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z, a3 = z, b3 = z;
        size_t e = 0;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (; e + 8u <= n; e += 8u) {
            uint16_t tmp[8];
            AMPK_MEMCPY(tmp, w_f16 + 2u * e, 16);
            uint16x8_t h8 = vld1q_u16(tmp);
            float32x4_t w0 = vcvt_f32_f16(vreinterpret_f16_u16(vget_low_u16(h8)));
            float32x4_t w1 = vcvt_high_f32_f16(vreinterpretq_f16_u16(h8));
            a0 = vaddq_f32(a0, vmulq_f32(w0, vld1q_f32(x0 + e)));
            b0 = vaddq_f32(b0, vmulq_f32(w1, vld1q_f32(x0 + e + 4u)));
            a1 = vaddq_f32(a1, vmulq_f32(w0, vld1q_f32(x1 + e)));
            b1 = vaddq_f32(b1, vmulq_f32(w1, vld1q_f32(x1 + e + 4u)));
            a2 = vaddq_f32(a2, vmulq_f32(w0, vld1q_f32(x2 + e)));
            b2 = vaddq_f32(b2, vmulq_f32(w1, vld1q_f32(x2 + e + 4u)));
            a3 = vaddq_f32(a3, vmulq_f32(w0, vld1q_f32(x3 + e)));
            b3 = vaddq_f32(b3, vmulq_f32(w1, vld1q_f32(x3 + e + 4u)));
        }
        float p[4][8];
        vst1q_f32(p[0], a0); vst1q_f32(p[0] + 4, b0); vst1q_f32(p[1], a1); vst1q_f32(p[1] + 4, b1);
        vst1q_f32(p[2], a2); vst1q_f32(p[2] + 4, b2); vst1q_f32(p[3], a3); vst1q_f32(p[3] + 4, b3);
        if (__builtin_expect(e < n, 0)) {
            const float *xs[4] = {x0, x1, x2, x3};
            f16_mt_tail_neon(w_f16, xs, mt, e, n, p);
        }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (size_t tk = 0u; tk < mt; tk++) out[t0 + tk] = neon_reduce8(vld1q_f32(p[tk]), vld1q_f32(p[tk] + 4));
    }
#elif defined(AMPK_X64_SIMD)
    for (; t0 + 2u <= m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        const float *x0 = x_ptrs[t0], *x1 = x_ptrs[t0 + 1u];
        const float *x2 = (mt > 2u) ? x_ptrs[t0 + 2u] : x0;
        const float *x3 = (mt > 3u) ? x_ptrs[t0 + 3u] : x0;
        ampk_vf32x4 z = ampk_x64_splat(0.0f);
        ampk_vf32x4 a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z, a3 = z, b3 = z;
        size_t e = 0;
        for (; e + 8u <= n; e += 8u) {
            ampk_vf32x4 w0 = ampk_x64_f16x4_to_f32x4(w_f16 + 2u * e);
            ampk_vf32x4 w1 = ampk_x64_f16x4_to_f32x4(w_f16 + 2u * (e + 4u));
            a0 = a0 + w0 * ampk_x64_ld4(x0 + e); b0 = b0 + w1 * ampk_x64_ld4(x0 + e + 4u);
            a1 = a1 + w0 * ampk_x64_ld4(x1 + e); b1 = b1 + w1 * ampk_x64_ld4(x1 + e + 4u);
            a2 = a2 + w0 * ampk_x64_ld4(x2 + e); b2 = b2 + w1 * ampk_x64_ld4(x2 + e + 4u);
            a3 = a3 + w0 * ampk_x64_ld4(x3 + e); b3 = b3 + w1 * ampk_x64_ld4(x3 + e + 4u);
        }
        float p[4][8];
        ampk_x64_st4(p[0], a0); ampk_x64_st4(p[0] + 4, b0); ampk_x64_st4(p[1], a1); ampk_x64_st4(p[1] + 4, b1);
        ampk_x64_st4(p[2], a2); ampk_x64_st4(p[2] + 4, b2); ampk_x64_st4(p[3], a3); ampk_x64_st4(p[3] + 4, b3);
        for (; e < n; e++) {
            float wv = text_f16_to_f32(ampk_load_u16(w_f16 + 2u * e));
            p[0][e & 7u] += wv * x0[e]; p[1][e & 7u] += wv * x1[e];
            p[2][e & 7u] += wv * x2[e]; p[3][e & 7u] += wv * x3[e];
        }
        dot_mt_reduce(p, mt, out + t0);
    }
#endif
    for (; t0 < m; t0++) out[t0] = text_dot_f16_f32(w_f16, x_ptrs[t0], n);
#endif
}

#if defined(__aarch64__)

/* Zero-spill 4x6 NEON F16xF32 half-slice accumulator (24 register accumulators, zero FMA;
 * init_zero skips initial loads on kb==0). */
__attribute__((noinline))
static void f16_4x6_half_neon(const uint8_t *w0, const uint8_t *w1, const uint8_t *w2, const uint8_t *w3,
                              const float *const x[6], size_t e0, size_t e_end, float acc[24][4], int init_zero) {
    float32x4_t zf = vdupq_n_f32(0.0f);
    float32x4_t c00 = init_zero ? zf : vld1q_f32(acc[0]),  c01 = init_zero ? zf : vld1q_f32(acc[1]),  c02 = init_zero ? zf : vld1q_f32(acc[2]);
    float32x4_t c03 = init_zero ? zf : vld1q_f32(acc[3]),  c04 = init_zero ? zf : vld1q_f32(acc[4]),  c05 = init_zero ? zf : vld1q_f32(acc[5]);
    float32x4_t c10 = init_zero ? zf : vld1q_f32(acc[6]),  c11 = init_zero ? zf : vld1q_f32(acc[7]),  c12 = init_zero ? zf : vld1q_f32(acc[8]);
    float32x4_t c13 = init_zero ? zf : vld1q_f32(acc[9]),  c14 = init_zero ? zf : vld1q_f32(acc[10]), c15 = init_zero ? zf : vld1q_f32(acc[11]);
    float32x4_t c20 = init_zero ? zf : vld1q_f32(acc[12]), c21 = init_zero ? zf : vld1q_f32(acc[13]), c22 = init_zero ? zf : vld1q_f32(acc[14]);
    float32x4_t c23 = init_zero ? zf : vld1q_f32(acc[15]), c24 = init_zero ? zf : vld1q_f32(acc[16]), c25 = init_zero ? zf : vld1q_f32(acc[17]);
    float32x4_t c30 = init_zero ? zf : vld1q_f32(acc[18]), c31 = init_zero ? zf : vld1q_f32(acc[19]), c32 = init_zero ? zf : vld1q_f32(acc[20]);
    float32x4_t c33 = init_zero ? zf : vld1q_f32(acc[21]), c34 = init_zero ? zf : vld1q_f32(acc[22]), c35 = init_zero ? zf : vld1q_f32(acc[23]);
    const float *x0 = x[0], *x1 = x[1], *x2 = x[2], *x3 = x[3], *x4 = x[4], *x5 = x[5];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t e = e0; e < e_end; e += 8u) {
        float32x4_t vw0 = ampk_neon_f16x4_to_f32x4(w0 + 2u * e), vw1 = ampk_neon_f16x4_to_f32x4(w1 + 2u * e);
        float32x4_t vw2 = ampk_neon_f16x4_to_f32x4(w2 + 2u * e), vw3 = ampk_neon_f16x4_to_f32x4(w3 + 2u * e);
        float32x4_t vx = vld1q_f32(x0 + e);
        c00 = vaddq_f32(c00, vmulq_f32(vw0, vx)); c10 = vaddq_f32(c10, vmulq_f32(vw1, vx)); c20 = vaddq_f32(c20, vmulq_f32(vw2, vx)); c30 = vaddq_f32(c30, vmulq_f32(vw3, vx));
        vx = vld1q_f32(x1 + e);
        c01 = vaddq_f32(c01, vmulq_f32(vw0, vx)); c11 = vaddq_f32(c11, vmulq_f32(vw1, vx)); c21 = vaddq_f32(c21, vmulq_f32(vw2, vx)); c31 = vaddq_f32(c31, vmulq_f32(vw3, vx));
        vx = vld1q_f32(x2 + e);
        c02 = vaddq_f32(c02, vmulq_f32(vw0, vx)); c12 = vaddq_f32(c12, vmulq_f32(vw1, vx)); c22 = vaddq_f32(c22, vmulq_f32(vw2, vx)); c32 = vaddq_f32(c32, vmulq_f32(vw3, vx));
        vx = vld1q_f32(x3 + e);
        c03 = vaddq_f32(c03, vmulq_f32(vw0, vx)); c13 = vaddq_f32(c13, vmulq_f32(vw1, vx)); c23 = vaddq_f32(c23, vmulq_f32(vw2, vx)); c33 = vaddq_f32(c33, vmulq_f32(vw3, vx));
        vx = vld1q_f32(x4 + e);
        c04 = vaddq_f32(c04, vmulq_f32(vw0, vx)); c14 = vaddq_f32(c14, vmulq_f32(vw1, vx)); c24 = vaddq_f32(c24, vmulq_f32(vw2, vx)); c34 = vaddq_f32(c34, vmulq_f32(vw3, vx));
        vx = vld1q_f32(x5 + e);
        c05 = vaddq_f32(c05, vmulq_f32(vw0, vx)); c15 = vaddq_f32(c15, vmulq_f32(vw1, vx)); c25 = vaddq_f32(c25, vmulq_f32(vw2, vx)); c35 = vaddq_f32(c35, vmulq_f32(vw3, vx));
    }
    vst1q_f32(acc[0],  c00); vst1q_f32(acc[1],  c01); vst1q_f32(acc[2],  c02); vst1q_f32(acc[3],  c03); vst1q_f32(acc[4],  c04); vst1q_f32(acc[5],  c05);
    vst1q_f32(acc[6],  c10); vst1q_f32(acc[7],  c11); vst1q_f32(acc[8],  c12); vst1q_f32(acc[9],  c13); vst1q_f32(acc[10], c14); vst1q_f32(acc[11], c15);
    vst1q_f32(acc[12], c20); vst1q_f32(acc[13], c21); vst1q_f32(acc[14], c22); vst1q_f32(acc[15], c23); vst1q_f32(acc[16], c24); vst1q_f32(acc[17], c25);
    vst1q_f32(acc[18], c30); vst1q_f32(acc[19], c31); vst1q_f32(acc[20], c32); vst1q_f32(acc[21], c33); vst1q_f32(acc[22], c34); vst1q_f32(acc[23], c35);
}

/* 0-ULP bit-exact 4-row x 6-token F16xF32 GEMM tile (writes out[r * 6 + t], K-tiled at 256). */
AMPK_COLD_OP
static void dot_f16_f32_4x6_neon(const uint8_t *w_base, size_t w_stride, const float *const x_ptrs[6],
                                 size_t n, float out[24]) {
    if (n == 0u) { for (int i = 0; i < 24; i++) out[i] = 0.0f; return; }
    const uint8_t *w0 = w_base, *w1 = w_base + w_stride, *w2 = w1 + w_stride, *w3 = w2 + w_stride;
    float pa[24][4], pb[24][4];
    size_t n_vec = n & ~(size_t)7u;
    if (n_vec == 0u) { AMPK_MEMSET(pa, 0, sizeof(pa)); AMPK_MEMSET(pb, 0, sizeof(pb)); }
    for (size_t kb = 0u; kb < n_vec; kb += 256u) {
        size_t ke = (n_vec - kb < 256u) ? n_vec : (kb + 256u);
        f16_4x6_half_neon(w0, w1, w2, w3, x_ptrs, kb, ke, pa, kb == 0u);
        f16_4x6_half_neon(w0, w1, w2, w3, x_ptrs, kb + 4u, ke, pb, kb == 0u);
    }
    if (__builtin_expect(n_vec < n, 0)) {
        const uint8_t *ws[4] = {w0, w1, w2, w3};
        for (size_t e = n_vec; e < n; e++) {
            size_t lane = e & 7u;
            for (int r = 0; r < 4; r++) {
                float wv = ampk_neon_f16_to_f32(ampk_load_u16(ws[r] + 2u * e));
                for (int tk = 0; tk < 6; tk++) {
                    if (lane < 4u) pa[r * 6 + tk][lane] += wv * x_ptrs[tk][e];
                    else pb[r * 6 + tk][lane - 4u] += wv * x_ptrs[tk][e];
                }
            }
        }
    }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int i = 0; i < 24; i++) out[i] = neon_reduce8(vld1q_f32(pa[i]), vld1q_f32(pb[i]));
}

/* Zero-spill 4x4 NEON F32 half-slice accumulator (16 register accumulators, zero FMA;
 * init_zero skips initial loads on kb==0). */
__attribute__((noinline))
static void f32_4x4_half_neon(const float *w0, const float *w1, const float *w2, const float *w3,
                              const float *x0, const float *x1, const float *x2, const float *x3,
                              size_t e0, size_t e_end, float acc[16][4], int init_zero) {
    float32x4_t zf = vdupq_n_f32(0.0f);
    float32x4_t c00 = init_zero ? zf : vld1q_f32(acc[0]),  c01 = init_zero ? zf : vld1q_f32(acc[1]),  c02 = init_zero ? zf : vld1q_f32(acc[2]),  c03 = init_zero ? zf : vld1q_f32(acc[3]);
    float32x4_t c10 = init_zero ? zf : vld1q_f32(acc[4]),  c11 = init_zero ? zf : vld1q_f32(acc[5]),  c12 = init_zero ? zf : vld1q_f32(acc[6]),  c13 = init_zero ? zf : vld1q_f32(acc[7]);
    float32x4_t c20 = init_zero ? zf : vld1q_f32(acc[8]),  c21 = init_zero ? zf : vld1q_f32(acc[9]),  c22 = init_zero ? zf : vld1q_f32(acc[10]), c23 = init_zero ? zf : vld1q_f32(acc[11]);
    float32x4_t c30 = init_zero ? zf : vld1q_f32(acc[12]), c31 = init_zero ? zf : vld1q_f32(acc[13]), c32 = init_zero ? zf : vld1q_f32(acc[14]), c33 = init_zero ? zf : vld1q_f32(acc[15]);
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t e = e0; e < e_end; e += 8u) {
        float32x4_t vx0 = vld1q_f32(x0 + e), vx1 = vld1q_f32(x1 + e), vx2 = vld1q_f32(x2 + e), vx3 = vld1q_f32(x3 + e);
        float32x4_t vw0 = vld1q_f32(w0 + e), vw1 = vld1q_f32(w1 + e), vw2 = vld1q_f32(w2 + e), vw3 = vld1q_f32(w3 + e);
        c00 = vaddq_f32(c00, vmulq_f32(vw0, vx0)); c01 = vaddq_f32(c01, vmulq_f32(vw0, vx1)); c02 = vaddq_f32(c02, vmulq_f32(vw0, vx2)); c03 = vaddq_f32(c03, vmulq_f32(vw0, vx3));
        c10 = vaddq_f32(c10, vmulq_f32(vw1, vx0)); c11 = vaddq_f32(c11, vmulq_f32(vw1, vx1)); c12 = vaddq_f32(c12, vmulq_f32(vw1, vx2)); c13 = vaddq_f32(c13, vmulq_f32(vw1, vx3));
        c20 = vaddq_f32(c20, vmulq_f32(vw2, vx0)); c21 = vaddq_f32(c21, vmulq_f32(vw2, vx1)); c22 = vaddq_f32(c22, vmulq_f32(vw2, vx2)); c23 = vaddq_f32(c23, vmulq_f32(vw2, vx3));
        c30 = vaddq_f32(c30, vmulq_f32(vw3, vx0)); c31 = vaddq_f32(c31, vmulq_f32(vw3, vx1)); c32 = vaddq_f32(c32, vmulq_f32(vw3, vx2)); c33 = vaddq_f32(c33, vmulq_f32(vw3, vx3));
    }
    vst1q_f32(acc[0],  c00); vst1q_f32(acc[1],  c01); vst1q_f32(acc[2],  c02); vst1q_f32(acc[3],  c03);
    vst1q_f32(acc[4],  c10); vst1q_f32(acc[5],  c11); vst1q_f32(acc[6],  c12); vst1q_f32(acc[7],  c13);
    vst1q_f32(acc[8],  c20); vst1q_f32(acc[9],  c21); vst1q_f32(acc[10], c22); vst1q_f32(acc[11], c23);
    vst1q_f32(acc[12], c30); vst1q_f32(acc[13], c31); vst1q_f32(acc[14], c32); vst1q_f32(acc[15], c33);
}
#elif defined(AMPK_X64_SIMD)
/* Zero-spill 2x3 x86-64 half-slice accumulator (6 XMM accumulators + 3 acts + 2 weights <= 16 XMM). */
__attribute__((noinline))
static void f16_2x3_half_x64(const uint8_t *w0, const uint8_t *w1,
                             const float *x0, const float *x1, const float *x2,
                             size_t e0, size_t e_end, float acc[6][4]) {
    ampk_vf32x4 c00 = ampk_x64_ld4(acc[0]), c01 = ampk_x64_ld4(acc[1]), c02 = ampk_x64_ld4(acc[2]);
    ampk_vf32x4 c10 = ampk_x64_ld4(acc[3]), c11 = ampk_x64_ld4(acc[4]), c12 = ampk_x64_ld4(acc[5]);
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t e = e0; e < e_end; e += 8u) {
        ampk_vf32x4 vx0 = ampk_x64_ld4(x0 + e), vx1 = ampk_x64_ld4(x1 + e), vx2 = ampk_x64_ld4(x2 + e);
        ampk_vf32x4 vw0 = ampk_x64_f16x4_to_f32x4(w0 + 2u * e);
        c00 = c00 + vw0 * vx0; c01 = c01 + vw0 * vx1; c02 = c02 + vw0 * vx2;
        ampk_vf32x4 vw1 = ampk_x64_f16x4_to_f32x4(w1 + 2u * e);
        c10 = c10 + vw1 * vx0; c11 = c11 + vw1 * vx1; c12 = c12 + vw1 * vx2;
    }
    ampk_x64_st4(acc[0], c00); ampk_x64_st4(acc[1], c01); ampk_x64_st4(acc[2], c02);
    ampk_x64_st4(acc[3], c10); ampk_x64_st4(acc[4], c11); ampk_x64_st4(acc[5], c12);
}
#elif defined(__wasm_simd128__)
/* 2x3-tiled 4x3 Wasm32 SIMD128 F16xF32 accumulator (1 f16x8 check per 8 weights, 3x weight & 2x act
 * reuse, 12 v128 accumulators so x86-64 Wasm JITs never spill XMM registers). */
__attribute__((noinline))
static void f16_4x3_body_wasm(const uint8_t *w_base, size_t w_stride,
                              const float *x0, const float *x1, const float *x2,
                              size_t n_vec, float p[12][8]) {
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t r0 = 0u; r0 < 4u; r0 += 2u) {
        const uint8_t *w0 = w_base + r0 * w_stride, *w1 = w0 + w_stride;
        v128_t z = wasm_f32x4_splat(0.0f);
        v128_t a00 = z, b00 = z, a01 = z, b01 = z, a02 = z, b02 = z;
        v128_t a10 = z, b10 = z, a11 = z, b11 = z, a12 = z, b12 = z;
        for (size_t e = 0u; e < n_vec; e += 8u) {
            v128_t x0a = wasm_v128_load(x0 + e), x0b = wasm_v128_load(x0 + e + 4u);
            v128_t x1a = wasm_v128_load(x1 + e), x1b = wasm_v128_load(x1 + e + 4u);
            v128_t x2a = wasm_v128_load(x2 + e), x2b = wasm_v128_load(x2 + e + 4u);
            v128_t wa, wb;
            ampk_wasm_f16x8_to_f32x4x2(w0 + 2u * e, &wa, &wb);
            a00 = wasm_f32x4_add(a00, wasm_f32x4_mul(wa, x0a)); b00 = wasm_f32x4_add(b00, wasm_f32x4_mul(wb, x0b));
            a01 = wasm_f32x4_add(a01, wasm_f32x4_mul(wa, x1a)); b01 = wasm_f32x4_add(b01, wasm_f32x4_mul(wb, x1b));
            a02 = wasm_f32x4_add(a02, wasm_f32x4_mul(wa, x2a)); b02 = wasm_f32x4_add(b02, wasm_f32x4_mul(wb, x2b));
            ampk_wasm_f16x8_to_f32x4x2(w1 + 2u * e, &wa, &wb);
            a10 = wasm_f32x4_add(a10, wasm_f32x4_mul(wa, x0a)); b10 = wasm_f32x4_add(b10, wasm_f32x4_mul(wb, x0b));
            a11 = wasm_f32x4_add(a11, wasm_f32x4_mul(wa, x1a)); b11 = wasm_f32x4_add(b11, wasm_f32x4_mul(wb, x1b));
            a12 = wasm_f32x4_add(a12, wasm_f32x4_mul(wa, x2a)); b12 = wasm_f32x4_add(b12, wasm_f32x4_mul(wb, x2b));
        }
        wasm_v128_store(p[r0 * 3u + 0u],      a00); wasm_v128_store(p[r0 * 3u + 0u] + 4u, b00);
        wasm_v128_store(p[r0 * 3u + 1u],      a01); wasm_v128_store(p[r0 * 3u + 1u] + 4u, b01);
        wasm_v128_store(p[r0 * 3u + 2u],      a02); wasm_v128_store(p[r0 * 3u + 2u] + 4u, b02);
        wasm_v128_store(p[r0 * 3u + 3u],      a10); wasm_v128_store(p[r0 * 3u + 3u] + 4u, b10);
        wasm_v128_store(p[r0 * 3u + 4u],      a11); wasm_v128_store(p[r0 * 3u + 4u] + 4u, b11);
        wasm_v128_store(p[r0 * 3u + 5u],      a12); wasm_v128_store(p[r0 * 3u + 5u] + 4u, b12);
    }
}
#endif

/* 0-ULP bit-exact 4-row x 3-token F16xF32 GEMM tile (Section 5.5 8-partial order, zero FMA). */
AMPK_COLD_OP
void ampk_dot_f16_f32_4x3(const uint8_t *w_base, size_t w_stride, const float *const x_ptrs[3], size_t n, float out[12]) {
    if (n == 0u) { for (int i = 0; i < 12; i++) out[i] = 0.0f; return; }
#if defined(__aarch64__)
    const float *x6[6] = {x_ptrs[0], x_ptrs[1], x_ptrs[2], x_ptrs[0], x_ptrs[1], x_ptrs[2]};
    float y24[24];
    dot_f16_f32_4x6_neon(w_base, w_stride, x6, n, y24);
    for (int r = 0; r < 4; r++) { out[r * 3] = y24[r * 6]; out[r * 3 + 1] = y24[r * 6 + 1]; out[r * 3 + 2] = y24[r * 6 + 2]; }
#elif defined(AMPK_X64_SIMD) || defined(__wasm_simd128__)
    const uint8_t *w0 = w_base, *w1 = w_base + w_stride, *w2 = w1 + w_stride, *w3 = w2 + w_stride;
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2];
    float p[12][8];
    size_t n_vec = n & ~(size_t)7u;
#if defined(AMPK_X64_SIMD)
    float pa[12][4], pb[12][4];
    AMPK_MEMSET(pa, 0, sizeof(pa)); AMPK_MEMSET(pb, 0, sizeof(pb));
    for (size_t kb = 0u; kb < n_vec; kb += 256u) {
        size_t ke = (n_vec - kb < 256u) ? n_vec : (kb + 256u);
        f16_2x3_half_x64(w0, w1, x0, x1, x2, kb, ke, pa);
        f16_2x3_half_x64(w0, w1, x0, x1, x2, kb + 4u, ke, pb);
        f16_2x3_half_x64(w2, w3, x0, x1, x2, kb, ke, pa + 6);
        f16_2x3_half_x64(w2, w3, x0, x1, x2, kb + 4u, ke, pb + 6);
    }
    for (int i = 0; i < 12; i++) { AMPK_MEMCPY(p[i], pa[i], 16); AMPK_MEMCPY(p[i] + 4, pb[i], 16); }
#else
    f16_4x3_body_wasm(w_base, w_stride, x0, x1, x2, n_vec, p);
#endif
    if (n_vec < n) {
        const uint8_t *ws[4] = {w0, w1, w2, w3};
        for (size_t e = n_vec; e < n; e++) {
            size_t lane = e & 7u;
            for (int r = 0; r < 4; r++) {
                float wv = text_f16_to_f32(ampk_load_u16(ws[r] + 2u * e));
                p[r * 3 + 0][lane] += wv * x0[e]; p[r * 3 + 1][lane] += wv * x1[e]; p[r * 3 + 2][lane] += wv * x2[e];
            }
        }
    }
    dot_mt_reduce(p, 12u, out);
#else
    for (int r = 0; r < 4; r++) {
        for (int t = 0; t < 3; t++) out[r * 3 + t] = ampk_dot_f16_f32(w_base + (size_t)r * w_stride, x_ptrs[t], n);
    }
#endif
}

/* Shared outlined 4-token 0-ULP F32xF32 dot product: tail path (hot 4x4 runs via ampk_dot_f32_4x4). */
AMPK_COLD_OP
void ampk_dot_f32_mt(const float *w, const float *const *x_ptrs, size_t m, size_t n, float *out) {
#if defined(__wasm_simd128__)
    dot_mt_wasm(w, 0, x_ptrs, m, n, out);
#else
    if (n == 0u) { for (size_t i = 0; i < m; i++) out[i] = 0.0f; return; }
    size_t t0 = 0;
#if defined(AMPK_X64_SIMD)
    for (; t0 + 2u <= m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        const float *x0 = x_ptrs[t0], *x1 = x_ptrs[t0 + 1u];
        const float *x2 = (mt > 2u) ? x_ptrs[t0 + 2u] : x0;
        const float *x3 = (mt > 3u) ? x_ptrs[t0 + 3u] : x0;
        ampk_vf32x4 z = ampk_x64_splat(0.0f);
        ampk_vf32x4 a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z, a3 = z, b3 = z;
        size_t e = 0;
        for (; e + 8u <= n; e += 8u) {
            ampk_vf32x4 w0 = ampk_x64_ld4(w + e), w1 = ampk_x64_ld4(w + e + 4u);
            a0 = a0 + w0 * ampk_x64_ld4(x0 + e); b0 = b0 + w1 * ampk_x64_ld4(x0 + e + 4u);
            a1 = a1 + w0 * ampk_x64_ld4(x1 + e); b1 = b1 + w1 * ampk_x64_ld4(x1 + e + 4u);
            a2 = a2 + w0 * ampk_x64_ld4(x2 + e); b2 = b2 + w1 * ampk_x64_ld4(x2 + e + 4u);
            a3 = a3 + w0 * ampk_x64_ld4(x3 + e); b3 = b3 + w1 * ampk_x64_ld4(x3 + e + 4u);
        }
        float p[4][8];
        ampk_x64_st4(p[0], a0); ampk_x64_st4(p[0] + 4, b0); ampk_x64_st4(p[1], a1); ampk_x64_st4(p[1] + 4, b1);
        ampk_x64_st4(p[2], a2); ampk_x64_st4(p[2] + 4, b2); ampk_x64_st4(p[3], a3); ampk_x64_st4(p[3] + 4, b3);
        for (; e < n; e++) {
            float wv = w[e];
            p[0][e & 7u] += wv * x0[e]; p[1][e & 7u] += wv * x1[e];
            p[2][e & 7u] += wv * x2[e]; p[3][e & 7u] += wv * x3[e];
        }
        dot_mt_reduce(p, mt, out + t0);
    }
#endif
    for (; t0 < m; t0++) {
#if defined(__aarch64__)
        out[t0] = ampk_dot_f32_neon(w, x_ptrs[t0], n);
#else
        float p[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        const float *xt = x_ptrs[t0];
        for (size_t e = 0; e < n; e++) p[e & 7u] += w[e] * xt[e];
        out[t0] = ((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]));
#endif
    }
#endif
}

/* 0-ULP bit-exact 4-row x 4-token F32xF32 GEMM tile (Section 5.5 8-partial order, zero FMA).
 * Writes out[r * 4 + t] for r in 0..3, t in 0..3; shared by FULL_ATTN Q*K^T and CONV1D. */
AMPK_COLD_OP
void ampk_dot_f32_4x4(const float *const w_ptrs[4], const float *const x_ptrs[4], size_t n, float out[16]) {
#if defined(__aarch64__)
    if (n == 0u) { for (int i = 0; i < 16; i++) out[i] = 0.0f; return; }
    const float *w0 = w_ptrs[0], *w1 = w_ptrs[1], *w2 = w_ptrs[2], *w3 = w_ptrs[3];
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2], *x3 = x_ptrs[3];
    float pa[16][4], pb[16][4];
    size_t n_vec = n & ~(size_t)7u;
    if (n_vec == 0u) { AMPK_MEMSET(pa, 0, sizeof(pa)); AMPK_MEMSET(pb, 0, sizeof(pb)); }
    for (size_t kb = 0u; kb < n_vec; kb += 256u) {
        size_t ke = (n_vec - kb < 256u) ? n_vec : (kb + 256u);
        f32_4x4_half_neon(w0, w1, w2, w3, x0, x1, x2, x3, kb, ke, pa, kb == 0u);
        f32_4x4_half_neon(w0, w1, w2, w3, x0, x1, x2, x3, kb + 4u, ke, pb, kb == 0u);
    }
    if (__builtin_expect(n_vec < n, 0)) {
        for (size_t e = n_vec; e < n; e++) {
            size_t lane = e & 7u;
            for (int r = 0; r < 4; r++) {
                float wv = w_ptrs[r][e];
                for (int tk = 0; tk < 4; tk++) {
                    if (lane < 4u) pa[r * 4 + tk][lane] += wv * x_ptrs[tk][e];
                    else pb[r * 4 + tk][lane - 4u] += wv * x_ptrs[tk][e];
                }
            }
        }
    }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int i = 0; i < 16; i++) out[i] = neon_reduce8(vld1q_f32(pa[i]), vld1q_f32(pb[i]));
#elif defined(__wasm_simd128__)
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2], *x3 = x_ptrs[3];
    float p[16][8];
    size_t n_vec = n & ~(size_t)7u;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int r0 = 0; r0 < 4; r0 += 2) {
        const float *w0 = w_ptrs[r0], *w1 = w_ptrs[r0 + 1];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (size_t half = 0u; half < 2u; half++) {
            v128_t z = wasm_f32x4_splat(0.0f);
            v128_t c00 = z, c01 = z, c02 = z, c03 = z;
            v128_t c10 = z, c11 = z, c12 = z, c13 = z;
            for (size_t e = half * 4u; e < n_vec; e += 8u) {
                v128_t vx0 = wasm_v128_load(x0 + e), vx1 = wasm_v128_load(x1 + e);
                v128_t vx2 = wasm_v128_load(x2 + e), vx3 = wasm_v128_load(x3 + e);
                v128_t vw = wasm_v128_load(w0 + e);
                c00 = wasm_f32x4_add(c00, wasm_f32x4_mul(vw, vx0)); c01 = wasm_f32x4_add(c01, wasm_f32x4_mul(vw, vx1));
                c02 = wasm_f32x4_add(c02, wasm_f32x4_mul(vw, vx2)); c03 = wasm_f32x4_add(c03, wasm_f32x4_mul(vw, vx3));
                vw = wasm_v128_load(w1 + e);
                c10 = wasm_f32x4_add(c10, wasm_f32x4_mul(vw, vx0)); c11 = wasm_f32x4_add(c11, wasm_f32x4_mul(vw, vx1));
                c12 = wasm_f32x4_add(c12, wasm_f32x4_mul(vw, vx2)); c13 = wasm_f32x4_add(c13, wasm_f32x4_mul(vw, vx3));
            }
            size_t ho = half * 4u;
            wasm_v128_store(p[r0 * 4 + 0] + ho, c00); wasm_v128_store(p[r0 * 4 + 1] + ho, c01);
            wasm_v128_store(p[r0 * 4 + 2] + ho, c02); wasm_v128_store(p[r0 * 4 + 3] + ho, c03);
            wasm_v128_store(p[r0 * 4 + 4] + ho, c10); wasm_v128_store(p[r0 * 4 + 5] + ho, c11);
            wasm_v128_store(p[r0 * 4 + 6] + ho, c12); wasm_v128_store(p[r0 * 4 + 7] + ho, c13);
        }
    }
    if (n_vec < n) {
        for (size_t e = n_vec; e < n; e++) {
            size_t lane = e & 7u;
            for (int i = 0; i < 16; i++) p[i][lane] += w_ptrs[i >> 2][e] * x_ptrs[i & 3][e];
        }
    }
    dot_mt_reduce(p, 16u, out);
#else
    for (int r = 0; r < 4; r++) ampk_dot_f32_mt(w_ptrs[r], x_ptrs, 4u, n, out + r * 4);
#endif
}

#endif /* AMPK_TEXT_GEMM_H */
