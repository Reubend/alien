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
/* Pairwise adjacent f32x4 add: [a0+a1, a2+a3, b0+b1, b2+b3]. */
static inline __attribute__((always_inline)) v128_t wasm_padd_f32x4(v128_t a, v128_t b) {
    return wasm_f32x4_add(wasm_i32x4_shuffle(a, b, 0, 2, 4, 6),
                          wasm_i32x4_shuffle(a, b, 1, 3, 5, 7));
}

/* Exact 8-partial pairwise reduction: ((p0+p1)+(p2+p3)) + ((p4+p5)+(p6+p7)) (Section 5.5).
 * Outlined for post-loop callers (f16_1x6_body_wasm) so they stay compact. */
AMPK_COLD_OP
static float wasm_reduce8(v128_t p03, v128_t p47) {
    v128_t s0 = wasm_padd_f32x4(p03, p47);
    v128_t s1 = wasm_f32x4_add(s0, wasm_i32x4_shuffle(s0, s0, 1, 0, 3, 2));
    return wasm_f32x4_extract_lane(s1, 0) + wasm_f32x4_extract_lane(s1, 2);
}

/* Exact 4-way 8-partial pairwise reduction returning [red(a0,b0), red(a1,b1), red(a2,b2), red(a3,b3)]. */
AMPK_COLD_OP
static v128_t wasm_reduce8_x4(
    v128_t a0, v128_t b0, v128_t a1, v128_t b1, v128_t a2, v128_t b2, v128_t a3, v128_t b3) {
    v128_t lo = wasm_padd_f32x4(wasm_padd_f32x4(a0, a1), wasm_padd_f32x4(a2, a3));
    v128_t hi = wasm_padd_f32x4(wasm_padd_f32x4(b0, b1), wasm_padd_f32x4(b2, b3));
    return wasm_f32x4_add(lo, hi);
}

/* Zero-shadow-stack 100% leaf inline F16x8 -> F32x4x2 widen for hot f16_1x6_body_wasm (zero calls even at -Oz). */
static inline __attribute__((always_inline)) void f16x8_widen_wasm(const uint8_t *p, v128_t *wa, v128_t *wb) {
    ampk_wasm_f16x8_from_v128(wasm_v128_load(p), wa, wb);
}

/* Shared 0-ULP multi-token SIMD128 dot product for F16 (is_f16=1) and F32 (is_f16=0) weights. */
AMPK_COLD_OP
static void dot_mt_wasm(const void *w, int is_f16, const float *const *x_ptrs, size_t m, size_t n, float *out) {
    const uint8_t *w16 = (const uint8_t *)w;
    const float *w32 = is_f16 ? NULL : (const float *)w;
    size_t t0 = 0;
    for (; t0 + 2u <= m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        float p[4][8];
        v128_t z = wasm_f32x4_splat(0.0f);
        for (size_t tk = 0u; tk < mt; tk++) { wasm_v128_store(p[tk], z); wasm_v128_store(p[tk] + 4, z); }
        size_t e = 0;
        for (; e + 8u <= n; e += 8u) {
            v128_t w0, w1;
            if (is_f16) ampk_wasm_f16x8_to_f32x4x2_compact(w16 + 2u * e, &w0, &w1);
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

/* Shared outlined multi-token 0-ULP F16xF32 dot product (4-token SIMD reuse across AArch64, Wasm32, x64). */
__attribute__((noinline))
void ampk_dot_f16_f32_mt(const uint8_t *w_f16, const float *const *x_ptrs, size_t m, size_t n, float *out) {
#if defined(__wasm_simd128__)
    dot_mt_wasm(w_f16, 1, x_ptrs, m, n, out);
#else
    if (n == 0u) { for (size_t i = 0; i < m; i++) out[i] = 0.0f; return; }
    size_t t0 = 0;
#if defined(__aarch64__)
    if (__builtin_expect((n & 7u) == 0u, 1)) {
        for (; t0 + 2u <= m; t0 += 4u) {
            size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
            const float *x0 = x_ptrs[t0], *x1 = x_ptrs[t0 + 1u];
            const float *x2 = (mt > 2u) ? x_ptrs[t0 + 2u] : x0;
            const float *x3 = (mt > 3u) ? x_ptrs[t0 + 3u] : x0;
            float32x4_t z = vdupq_n_f32(0.0f);
            float32x4_t a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z, a3 = z, b3 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
            for (size_t e = 0u; e < n; e += 8u) {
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
            out[t0] = neon_reduce8(a0, b0);
            out[t0 + 1u] = neon_reduce8(a1, b1);
            if (mt > 2u) out[t0 + 2u] = neon_reduce8(a2, b2);
            if (mt > 3u) out[t0 + 3u] = neon_reduce8(a3, b3);
        }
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

/* Cold fallback for dot_f16_f32_4x4_neon when n == 0 or n % 8 != 0 (still full 8-wide NEON via ampk_dot_f16_f32_mt). */
AMPK_COLD_OP
static void dot_f16_f32_4x4_odd_neon(const uint8_t *w_base, size_t w_stride, const float *const x_ptrs[4],
                                     size_t n, float out[16]) {
    for (int r = 0; r < 4; r++) ampk_dot_f16_f32_mt(w_base + (size_t)r * w_stride, x_ptrs, 4u, n, out + r * 4);
}

/* Zero-spill leaf 0-ULP 4-row x 4-token F16xF32 GEMM tile (single-pass 128-bit 2x4: 16 accs +
 * 4 weight vecs + 2 streaming act vecs = 22 <= 32 NEON regs, strictly zero inner-loop spills,
 * single memory pass with 128-bit vld1q_u8 + paired ldp q, 4x fcvtl/fcvtl2 weight reuse,
 * Section 5.5 neon_reduce8, zero FMA; writes out[r*4+t]). */
__attribute__((noinline))
static void dot_f16_f32_4x4_neon(const uint8_t *w_base, size_t w_stride, const float *const x_ptrs[4],
                                 size_t n, float out[16]) {
    if (__builtin_expect(n == 0u || (n & 7u) != 0u, 0)) {
        dot_f16_f32_4x4_odd_neon(w_base, w_stride, x_ptrs, n, out);
        return;
    }
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2], *x3 = x_ptrs[3];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int r0 = 0; r0 < 4; r0 += 2) {
        const uint8_t *w0 = w_base + (size_t)r0 * w_stride;
        const uint8_t *w1 = w0 + w_stride;
        float32x4_t z = vdupq_n_f32(0.0f);
        float32x4_t a00 = z, b00 = z, a01 = z, b01 = z, a02 = z, b02 = z, a03 = z, b03 = z;
        float32x4_t a10 = z, b10 = z, a11 = z, b11 = z, a12 = z, b12 = z, a13 = z, b13 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (size_t e = 0u; e < n; e += 8u) {
            float16x8_t h0 = vreinterpretq_f16_u8(vld1q_u8(w0 + 2u * e));
            float16x8_t h1 = vreinterpretq_f16_u8(vld1q_u8(w1 + 2u * e));
            float32x4_t w0a = vcvt_f32_f16(vget_low_f16(h0)), w0b = vcvt_high_f32_f16(h0);
            float32x4_t w1a = vcvt_f32_f16(vget_low_f16(h1)), w1b = vcvt_high_f32_f16(h1);
            float32x4_t xa = vld1q_f32(x0 + e), xb = vld1q_f32(x0 + e + 4u);
            a00 = vaddq_f32(a00, vmulq_f32(w0a, xa)); b00 = vaddq_f32(b00, vmulq_f32(w0b, xb));
            a10 = vaddq_f32(a10, vmulq_f32(w1a, xa)); b10 = vaddq_f32(b10, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x1 + e); xb = vld1q_f32(x1 + e + 4u);
            a01 = vaddq_f32(a01, vmulq_f32(w0a, xa)); b01 = vaddq_f32(b01, vmulq_f32(w0b, xb));
            a11 = vaddq_f32(a11, vmulq_f32(w1a, xa)); b11 = vaddq_f32(b11, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x2 + e); xb = vld1q_f32(x2 + e + 4u);
            a02 = vaddq_f32(a02, vmulq_f32(w0a, xa)); b02 = vaddq_f32(b02, vmulq_f32(w0b, xb));
            a12 = vaddq_f32(a12, vmulq_f32(w1a, xa)); b12 = vaddq_f32(b12, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x3 + e); xb = vld1q_f32(x3 + e + 4u);
            a03 = vaddq_f32(a03, vmulq_f32(w0a, xa)); b03 = vaddq_f32(b03, vmulq_f32(w0b, xb));
            a13 = vaddq_f32(a13, vmulq_f32(w1a, xa)); b13 = vaddq_f32(b13, vmulq_f32(w1b, xb));
        }
        out[r0 * 4 + 0] = neon_reduce8(a00, b00); out[r0 * 4 + 1] = neon_reduce8(a01, b01);
        out[r0 * 4 + 2] = neon_reduce8(a02, b02); out[r0 * 4 + 3] = neon_reduce8(a03, b03);
        out[(r0 + 1) * 4 + 0] = neon_reduce8(a10, b10); out[(r0 + 1) * 4 + 1] = neon_reduce8(a11, b11);
        out[(r0 + 1) * 4 + 2] = neon_reduce8(a12, b12); out[(r0 + 1) * 4 + 3] = neon_reduce8(a13, b13);
    }
}

/* Zero-spill leaf 0-ULP 4-row x 1-token F16xF32 decode kernel (8 accs + 2 act + 4 weight = 14 <= 32 NEON regs,
 * 4x activation reuse, 128-bit vld1q_u8 + fcvtl/fcvtl2, Section 5.5 neon_reduce8, zero FMA). */
__attribute__((noinline))
static void dot_f16_f32_4x1_neon(const uint8_t *w_base, size_t w_stride, const float *x,
                                 size_t n, float out[4]) {
    if (__builtin_expect((n & 7u) != 0u, 0)) {
        for (int r = 0; r < 4; r++) out[r] = text_dot_f16_f32(w_base + (size_t)r * w_stride, x, n);
        return;
    }
    const uint8_t *w0 = w_base, *w1 = w0 + w_stride, *w2 = w1 + w_stride, *w3 = w2 + w_stride;
    float32x4_t z = vdupq_n_f32(0.0f);
    float32x4_t a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z, a3 = z, b3 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (size_t e = 0u; e < n; e += 8u) {
        float32x4_t xa = vld1q_f32(x + e), xb = vld1q_f32(x + e + 4u);
        float16x8_t h0 = vreinterpretq_f16_u8(vld1q_u8(w0 + 2u * e));
        a0 = vaddq_f32(a0, vmulq_f32(vcvt_f32_f16(vget_low_f16(h0)), xa));
        b0 = vaddq_f32(b0, vmulq_f32(vcvt_high_f32_f16(h0), xb));
        float16x8_t h1 = vreinterpretq_f16_u8(vld1q_u8(w1 + 2u * e));
        a1 = vaddq_f32(a1, vmulq_f32(vcvt_f32_f16(vget_low_f16(h1)), xa));
        b1 = vaddq_f32(b1, vmulq_f32(vcvt_high_f32_f16(h1), xb));
        float16x8_t h2 = vreinterpretq_f16_u8(vld1q_u8(w2 + 2u * e));
        a2 = vaddq_f32(a2, vmulq_f32(vcvt_f32_f16(vget_low_f16(h2)), xa));
        b2 = vaddq_f32(b2, vmulq_f32(vcvt_high_f32_f16(h2), xb));
        float16x8_t h3 = vreinterpretq_f16_u8(vld1q_u8(w3 + 2u * e));
        a3 = vaddq_f32(a3, vmulq_f32(vcvt_f32_f16(vget_low_f16(h3)), xa));
        b3 = vaddq_f32(b3, vmulq_f32(vcvt_high_f32_f16(h3), xb));
    }
    out[0] = neon_reduce8(a0, b0); out[1] = neon_reduce8(a1, b1);
    out[2] = neon_reduce8(a2, b2); out[3] = neon_reduce8(a3, b3);
}

/* Cold fallback for ampk_dot_f32_4x4 when n % 8 != 0 (still full 8-wide NEON via ampk_dot_f32_neon). */
AMPK_COLD_OP
static void dot_f32_4x4_odd_neon(const float *const w_ptrs[4], const float *const x_ptrs[4], size_t n, float out[16]) {
    for (int r = 0; r < 4; r++) {
        for (int t = 0; t < 4; t++) out[r * 4 + t] = ampk_dot_f32_neon(w_ptrs[r], x_ptrs[t], n);
    }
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
/* Zero-spill 1-row x 6-token Wasm32 SIMD128 F16xF32 dot product (12 accs + 2 weight vecs + 2 streaming
 * act vecs = 16 XMM regs, 6x F16 decode reuse, inline F16x8 widen, Section 5.5 order). */
__attribute__((noinline))
static void f16_1x6_body_wasm(const uint8_t *w, const float *const x_ptrs[6], size_t n, float out[6]) {
    if (__builtin_expect((n & 7u) != 0u, 0)) {
        ampk_dot_f16_f32_mt(w, x_ptrs, 6u, n, out);
        return;
    }
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2];
    const float *x3 = x_ptrs[3], *x4 = x_ptrs[4], *x5 = x_ptrs[5];
    v128_t z = wasm_f32x4_splat(0.0f);
    v128_t a0 = z, b0 = z, a1 = z, b1 = z, a2 = z, b2 = z;
    v128_t a3 = z, b3 = z, a4 = z, b4 = z, a5 = z, b5 = z;
    for (size_t e = n; e != 0u; e -= 8u) {
        v128_t wa, wb;
        f16x8_widen_wasm(w, &wa, &wb);
        w += 16u;
        a0 = wasm_f32x4_add(a0, wasm_f32x4_mul(wa, wasm_v128_load(x0)));
        b0 = wasm_f32x4_add(b0, wasm_f32x4_mul(wb, wasm_v128_load(x0 + 4u))); x0 += 8u;
        a1 = wasm_f32x4_add(a1, wasm_f32x4_mul(wa, wasm_v128_load(x1)));
        b1 = wasm_f32x4_add(b1, wasm_f32x4_mul(wb, wasm_v128_load(x1 + 4u))); x1 += 8u;
        a2 = wasm_f32x4_add(a2, wasm_f32x4_mul(wa, wasm_v128_load(x2)));
        b2 = wasm_f32x4_add(b2, wasm_f32x4_mul(wb, wasm_v128_load(x2 + 4u))); x2 += 8u;
        a3 = wasm_f32x4_add(a3, wasm_f32x4_mul(wa, wasm_v128_load(x3)));
        b3 = wasm_f32x4_add(b3, wasm_f32x4_mul(wb, wasm_v128_load(x3 + 4u))); x3 += 8u;
        a4 = wasm_f32x4_add(a4, wasm_f32x4_mul(wa, wasm_v128_load(x4)));
        b4 = wasm_f32x4_add(b4, wasm_f32x4_mul(wb, wasm_v128_load(x4 + 4u))); x4 += 8u;
        a5 = wasm_f32x4_add(a5, wasm_f32x4_mul(wa, wasm_v128_load(x5)));
        b5 = wasm_f32x4_add(b5, wasm_f32x4_mul(wb, wasm_v128_load(x5 + 4u))); x5 += 8u;
    }
    out[0] = wasm_reduce8(a0, b0); out[1] = wasm_reduce8(a1, b1); out[2] = wasm_reduce8(a2, b2);
    out[3] = wasm_reduce8(a3, b3); out[4] = wasm_reduce8(a4, b4); out[5] = wasm_reduce8(a5, b5);
}
#endif

/* 0-ULP bit-exact 4-row x 3-token F16xF32 GEMM tile (Section 5.5 8-partial order, zero FMA). */
AMPK_COLD_OP
void ampk_dot_f16_f32_4x3(const uint8_t *w_base, size_t w_stride, const float *const x_ptrs[3], size_t n, float out[12]) {
    if (n == 0u) { for (int i = 0; i < 12; i++) out[i] = 0.0f; return; }
#if defined(__aarch64__)
    const float *x4[4] = {x_ptrs[0], x_ptrs[1], x_ptrs[2], x_ptrs[0]};
    float y16[16];
    dot_f16_f32_4x4_neon(w_base, w_stride, x4, n, y16);
    for (int r = 0; r < 4; r++) { out[r * 3] = y16[r * 4]; out[r * 3 + 1] = y16[r * 4 + 1]; out[r * 3 + 2] = y16[r * 4 + 2]; }
#elif defined(AMPK_X64_SIMD)
    const uint8_t *w0 = w_base, *w1 = w_base + w_stride, *w2 = w1 + w_stride, *w3 = w2 + w_stride;
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2];
    float p[12][8];
    size_t n_vec = n & ~(size_t)7u;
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
#elif defined(__wasm_simd128__)
    for (int r = 0; r < 4; r++) ampk_dot_f16_f32_mt(w_base + (size_t)r * w_stride, x_ptrs, 3u, n, out + r * 3);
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
 * Writes out[r * 4 + t] for r in 0..3, t in 0..3; shared by FULL_ATTN Q*K^T, CONV1D, MEL_LOG, PATCH_EMBED. */
__attribute__((noinline))
void ampk_dot_f32_4x4(const float *const w_ptrs[4], const float *const x_ptrs[4], size_t n, float out[16]) {
#if defined(__aarch64__)
    if (__builtin_expect(n == 0u || (n & 7u) != 0u, 0)) {
        dot_f32_4x4_odd_neon(w_ptrs, x_ptrs, n, out);
        return;
    }
    const float *x0 = x_ptrs[0], *x1 = x_ptrs[1], *x2 = x_ptrs[2], *x3 = x_ptrs[3];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int r0 = 0; r0 < 4; r0 += 2) {
        const float *w0 = w_ptrs[r0], *w1 = w_ptrs[r0 + 1];
        float32x4_t z = vdupq_n_f32(0.0f);
        float32x4_t a00 = z, b00 = z, a01 = z, b01 = z, a02 = z, b02 = z, a03 = z, b03 = z;
        float32x4_t a10 = z, b10 = z, a11 = z, b11 = z, a12 = z, b12 = z, a13 = z, b13 = z;
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (size_t e = 0u; e < n; e += 8u) {
            float32x4_t w0a = vld1q_f32(w0 + e), w0b = vld1q_f32(w0 + e + 4u);
            float32x4_t w1a = vld1q_f32(w1 + e), w1b = vld1q_f32(w1 + e + 4u);
            float32x4_t xa = vld1q_f32(x0 + e), xb = vld1q_f32(x0 + e + 4u);
            a00 = vaddq_f32(a00, vmulq_f32(w0a, xa)); b00 = vaddq_f32(b00, vmulq_f32(w0b, xb));
            a10 = vaddq_f32(a10, vmulq_f32(w1a, xa)); b10 = vaddq_f32(b10, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x1 + e); xb = vld1q_f32(x1 + e + 4u);
            a01 = vaddq_f32(a01, vmulq_f32(w0a, xa)); b01 = vaddq_f32(b01, vmulq_f32(w0b, xb));
            a11 = vaddq_f32(a11, vmulq_f32(w1a, xa)); b11 = vaddq_f32(b11, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x2 + e); xb = vld1q_f32(x2 + e + 4u);
            a02 = vaddq_f32(a02, vmulq_f32(w0a, xa)); b02 = vaddq_f32(b02, vmulq_f32(w0b, xb));
            a12 = vaddq_f32(a12, vmulq_f32(w1a, xa)); b12 = vaddq_f32(b12, vmulq_f32(w1b, xb));
            xa = vld1q_f32(x3 + e); xb = vld1q_f32(x3 + e + 4u);
            a03 = vaddq_f32(a03, vmulq_f32(w0a, xa)); b03 = vaddq_f32(b03, vmulq_f32(w0b, xb));
            a13 = vaddq_f32(a13, vmulq_f32(w1a, xa)); b13 = vaddq_f32(b13, vmulq_f32(w1b, xb));
        }
        out[r0 * 4 + 0] = neon_reduce8(a00, b00); out[r0 * 4 + 1] = neon_reduce8(a01, b01);
        out[r0 * 4 + 2] = neon_reduce8(a02, b02); out[r0 * 4 + 3] = neon_reduce8(a03, b03);
        out[(r0 + 1) * 4 + 0] = neon_reduce8(a10, b10); out[(r0 + 1) * 4 + 1] = neon_reduce8(a11, b11);
        out[(r0 + 1) * 4 + 2] = neon_reduce8(a12, b12); out[(r0 + 1) * 4 + 3] = neon_reduce8(a13, b13);
    }
#elif defined(__wasm_simd128__)
    if (__builtin_expect((n & 7u) != 0u, 0)) {
        for (int r = 0; r < 4; r++) ampk_dot_f32_mt(w_ptrs[r], x_ptrs, 4u, n, out + r * 4);
        return;
    }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (int r0 = 0; r0 < 4; r0 += 2) {
        const float *w0 = w_ptrs[r0], *w1 = w_ptrs[r0 + 1];
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (int t0 = 0; t0 < 4; t0 += 2) {
            const float *x0 = x_ptrs[t0], *x1 = x_ptrs[t0 + 1];
            v128_t z = wasm_f32x4_splat(0.0f);
            v128_t a00 = z, b00 = z, a01 = z, b01 = z;
            v128_t a10 = z, b10 = z, a11 = z, b11 = z;
            for (size_t e = 0u; e < n; e += 8u) {
                v128_t w0a = wasm_v128_load(w0 + e), w1a = wasm_v128_load(w1 + e);
                v128_t xa = wasm_v128_load(x0 + e);
                a00 = wasm_f32x4_add(a00, wasm_f32x4_mul(w0a, xa));
                a10 = wasm_f32x4_add(a10, wasm_f32x4_mul(w1a, xa));
                xa = wasm_v128_load(x1 + e);
                a01 = wasm_f32x4_add(a01, wasm_f32x4_mul(w0a, xa));
                a11 = wasm_f32x4_add(a11, wasm_f32x4_mul(w1a, xa));
                v128_t w0b = wasm_v128_load(w0 + e + 4u), w1b = wasm_v128_load(w1 + e + 4u);
                v128_t xb = wasm_v128_load(x0 + e + 4u);
                b00 = wasm_f32x4_add(b00, wasm_f32x4_mul(w0b, xb));
                b10 = wasm_f32x4_add(b10, wasm_f32x4_mul(w1b, xb));
                xb = wasm_v128_load(x1 + e + 4u);
                b01 = wasm_f32x4_add(b01, wasm_f32x4_mul(w0b, xb));
                b11 = wasm_f32x4_add(b11, wasm_f32x4_mul(w1b, xb));
            }
            v128_t res = wasm_reduce8_x4(a00, b00, a01, b01, a10, b10, a11, b11);
            wasm_v128_store64_lane(out + r0 * 4 + t0, res, 0);
            wasm_v128_store64_lane(out + (r0 + 1) * 4 + t0, res, 1);
        }
    }
#else
    for (int r = 0; r < 4; r++) ampk_dot_f32_mt(w_ptrs[r], x_ptrs, 4u, n, out + r * 4);
#endif
}

#endif /* AMPK_TEXT_GEMM_H */
