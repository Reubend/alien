/* AMPK scalar tier: the portable C11 kernels every other tier must match bit for bit
 * (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 4.3, 5.3, 5.4 and 5.5).
 * On AArch64 (where NEON is mandatory), scalar is strictly a reference/test fallback so compiling it
 * minsize saves ~5 KB of shipped code without affecting production tiers or x86-64 scalar performance. */
#include "ampk_kernels.h"

#if defined(__aarch64__) && defined(__clang__)
#pragma clang attribute push(__attribute__((minsize)), apply_to = function)
#endif

/* Quantize one block of 32 inputs to one A8_32 block (Section 5.4). */
static int quant_block_a8_32(const float *x, uint8_t *blk) {
    float amax = 0.0f;
    for (int j = 0; j < 32; j++) {
        if (!ampk_is_finite(x[j])) return AMPK_ERR_NONFINITE;
    }
    for (int j = 0; j < 32; j++) {
        amax = ampk_fmax(amax, ampk_bits_f32(ampk_f32_bits(x[j]) & 0x7FFFFFFFu));
    }
    uint16_t h = ampk_f32_to_f16(amax / 127.0f);
    if (h == 0x7C00u) return AMPK_ERR_RANGE;
    if (h == 0) {
        AMPK_MEMSET(blk, 0, AMPK_A8_32_BYTES);
        return AMPK_OK;
    }
    float id = 127.0f / amax;
    int32_t s = 0;
    for (int j = 0; j < 32; j++) {
        int32_t q = (int32_t)ampk_rne_small(x[j] * id);
        if (q > 127) q = 127;
        if (q < -127) q = -127;
        blk[4 + j] = (uint8_t)(int8_t)q;
        s += q;
    }
    ampk_store_u16(blk, h);
    ampk_store_u16(blk + 2, (uint16_t)(int16_t)s);
    return AMPK_OK;
}

int ampk_quant_a8_32_scalar(const float *x, size_t k, uint8_t *out) {
    if (k % 32 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 32; b++) {
        int rc = quant_block_a8_32(x + b * 32, out + b * AMPK_A8_32_BYTES);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* Quantize one block of 256 inputs to one A8_256 block (Section 5.4, Appendix A.9). */
static int quant_block_a8_256(const float *x, uint8_t *blk) {
    uint32_t amax_bits = 0u;
    for (int j = 0; j < 256; j++) {
        uint32_t u = ampk_f32_bits(x[j]);
        if ((u & 0x7F800000u) == 0x7F800000u) return AMPK_ERR_NONFINITE;
        uint32_t au = u & 0x7FFFFFFFu;
        if (au > amax_bits) amax_bits = au;
    }
    if (amax_bits > AMPK_A8_256_MAX_BITS) return AMPK_ERR_RANGE;
    if (amax_bits < AMPK_A8_256_MIN_BITS) {
        AMPK_MEMSET(blk, 0, AMPK_A8_256_BYTES);
        return AMPK_OK;
    }
    float amax = ampk_bits_f32(amax_bits);
    float d = amax / 127.0f;
    float id = 127.0f / amax;
    ampk_store_u32(blk, ampk_f32_bits(d));
    for (int g = 0; g < 8; g++) {
        int32_t bs = 0;
        for (int j = 0; j < 32; j++) {
            int32_t q = (int32_t)ampk_rne_small(x[g * 32 + j] * id);
            if (q > 127) q = 127;
            if (q < -127) q = -127;
            blk[20 + g * 32 + j] = (uint8_t)(int8_t)q;
            bs += q;
        }
        ampk_store_u16(blk + 4 + g * 2, (uint16_t)(int16_t)bs);
    }
    return AMPK_OK;
}

int ampk_quant_a8_256_scalar(const float *x, size_t k, uint8_t *out) {
    if (k % 256 != 0) return AMPK_ERR_ARG;
    for (size_t b = 0; b < k / 256; b++) {
        int rc = quant_block_a8_256(x + b * 256, out + b * AMPK_A8_256_BYTES);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* Block b contributes f32(isum) * (dw * da); two accumulators by block parity (Section 5.5). */
float ampk_dot_q8_0_a8_32_scalar(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q8_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        int32_t isum = 0;
        for (int j = 0; j < 32; j++) {
            isum += (int32_t)(int8_t)wb[2 + j] * (int32_t)(int8_t)ab[4 + j];
        }
        float scale = ampk_f16_to_f32(ampk_load_u16(wb)) * ampk_f16_to_f32(ampk_load_u16(ab));
        acc[b & 1u] += (float)isum * scale;
    }
    return acc[0] + acc[1];
}

/* Q4_0 weights are (n - 8) for the nibble n: low nibbles hold elements 0..15, high ones 16..31. */
float ampk_dot_q4_0_a8_32_scalar(const uint8_t *w, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *wb = w + b * AMPK_Q4_0_BYTES;
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        int32_t isum = 0;
        for (int j = 0; j < 16; j++) {
            int32_t lo = (int32_t)(wb[2 + j] & 15u) - 8;
            int32_t hi = (int32_t)(wb[2 + j] >> 4) - 8;
            isum += lo * (int32_t)(int8_t)ab[4 + j] + hi * (int32_t)(int8_t)ab[4 + 16 + j];
        }
        float scale = ampk_f16_to_f32(ampk_load_u16(wb)) * ampk_f16_to_f32(ampk_load_u16(ab));
        acc[b & 1u] += (float)isum * scale;
    }
    return acc[0] + acc[1];
}

/* Layout-1 (R=4, C=32) Q8_0 4-row group dot product with A8_32 activations (Sections 4.3, 5.5). */
void ampk_dot_q8_0_l1_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]) {
    float acc[4][2] = {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        float da = ampk_f16_to_f32(ampk_load_u16(ab));
        for (size_t l = 0; l < 4u; l++) {
            const uint8_t *ql = wq + (b * 4u + l) * 32u;
            int32_t isum = 0;
            for (int j = 0; j < 32; j++) {
                isum += (int32_t)(int8_t)ql[j] * (int32_t)(int8_t)ab[4 + j];
            }
            float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 4u + l) * 2u));
            acc[l][b & 1u] += (float)isum * (dw * da);
        }
    }
    for (size_t l = 0; l < 4u; l++) out[l] = acc[l][0] + acc[l][1];
}

/* Layout-1 (R=4, C=16) XOR-0x88 Q4_0 4-row group dot product with A8_32 activations (Theorems B3, B4). */
void ampk_dot_q4_0_l1_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *a, size_t nb, float out[4]) {
    float acc[4][2] = {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}};
    for (size_t b = 0; b < nb; b++) {
        const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
        float da = ampk_f16_to_f32(ampk_load_u16(ab));
        for (size_t l = 0; l < 4u; l++) {
            const uint8_t *ql = wq + (b * 4u + l) * 16u;
            int32_t sum16 = 0;
            for (int j = 0; j < 16; j++) {
                int8_t wlo = (int8_t)(uint8_t)(ql[j] << 4);
                int8_t whi = (int8_t)(uint8_t)(ql[j] & 0xF0u);
                sum16 += (int32_t)wlo * (int32_t)(int8_t)ab[4 + j] + (int32_t)whi * (int32_t)(int8_t)ab[4 + 16 + j];
            }
            int32_t isum = sum16 / 16;
            float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 4u + l) * 2u));
            acc[l][b & 1u] += (float)isum * (dw * da);
        }
    }
    for (size_t l = 0; l < 4u; l++) out[l] = acc[l][0] + acc[l][1];
}

/* Layout-2 (R=8, C=8) Q8_0 8-row group x m-token dot product (Sections 4.3, 8.2). */
void ampk_dot_q8_0_l2_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                   size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t t = 0; t < m; t++) {
            for (size_t l = 0; l < 8u; l++) out[t * 8u + l] = 0.0f;
        }
        return;
    }
    for (size_t t = 0; t < m; t++) {
        float acc[8][2] = {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f},
                           {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}};
        const uint8_t *a = a_ptrs[t];
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
            const uint8_t *wb = wq + b * 256u;
            float da = ampk_f16_to_f32(ampk_load_u16(ab));
            for (size_t l = 0; l < 8u; l++) {
                int32_t isum = 0;
                for (size_t c = 0; c < 4u; c++) {
                    const uint8_t *qc = wb + (c * 8u + l) * 8u;
                    for (size_t j = 0; j < 8u; j++) {
                        isum += (int32_t)(int8_t)qc[j] * (int32_t)(int8_t)ab[4u + c * 8u + j];
                    }
                }
                float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 8u + l) * 2u));
                acc[l][b & 1u] += (float)isum * (dw * da);
            }
        }
        for (size_t l = 0; l < 8u; l++) out[t * 8u + l] = acc[l][0] + acc[l][1];
    }
}

/* Layout-2 (R=8, C=8) XOR-0x88 Q4_0 8-row group x m-token dot product (Sections 4.3, 8.2). */
void ampk_dot_q4_0_l2_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                   size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t t = 0; t < m; t++) {
            for (size_t l = 0; l < 8u; l++) out[t * 8u + l] = 0.0f;
        }
        return;
    }
    for (size_t t = 0; t < m; t++) {
        float acc[8][2] = {{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f},
                           {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}};
        const uint8_t *a = a_ptrs[t];
        for (size_t b = 0; b < nb; b++) {
            const uint8_t *ab = a + b * AMPK_A8_32_BYTES;
            const uint8_t *wb = wq + b * 128u;
            float da = ampk_f16_to_f32(ampk_load_u16(ab));
            for (size_t l = 0; l < 8u; l++) {
                int32_t sum16 = 0;
                for (size_t c = 0; c < 2u; c++) {
                    const uint8_t *qc = wb + (c * 8u + l) * 8u;
                    for (size_t j = 0; j < 8u; j++) {
                        int8_t wlo = (int8_t)(uint8_t)(qc[j] << 4);
                        int8_t whi = (int8_t)(uint8_t)(qc[j] & 0xF0u);
                        sum16 += (int32_t)wlo * (int32_t)(int8_t)ab[4u + c * 8u + j] +
                                 (int32_t)whi * (int32_t)(int8_t)ab[20u + c * 8u + j];
                    }
                }
                int32_t isum = sum16 / 16;
                float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 8u + l) * 2u));
                acc[l][b & 1u] += (float)isum * (dw * da);
            }
        }
        for (size_t l = 0; l < 8u; l++) out[t * 8u + l] = acc[l][0] + acc[l][1];
    }
}

/* Shared strided Q4_K dot core for Layout 0 (h_stride=144, q_stride=144) and Layout 3 (16, 128). */
static float dot_q4_k_strided_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs,
                                     size_t q_stride, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t s = 0; s < nb; s++) {
        const uint8_t *hb = hdr + s * h_stride;
        const uint8_t *qb = qs + s * q_stride;
        const uint8_t *ab = a + s * AMPK_A8_256_BYTES;
        int32_t sum_s = 0, sum_m = 0;
        for (unsigned p = 0; p < 4u; p++) {
            int32_t sc0, m0, sc1, m1;
            ampk_q4_k_decode_sc_m(hb + 4, 2u * p, &sc0, &m0);
            ampk_q4_k_decode_sc_m(hb + 4, 2u * p + 1u, &sc1, &m1);
            int32_t is0 = 0, is1 = 0;
            const uint8_t *qp = qb + p * 32u;
            const uint8_t *ap0 = ab + 20u + p * 64u;
            const uint8_t *ap1 = ap0 + 32u;
            for (int j = 0; j < 32; j++) {
                is0 += (int32_t)(qp[j] & 15u) * (int32_t)(int8_t)ap0[j];
                is1 += (int32_t)(qp[j] >> 4) * (int32_t)(int8_t)ap1[j];
            }
            int32_t bs0 = (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p) * 2u);
            int32_t bs1 = (int32_t)(int16_t)ampk_load_u16(ab + 4u + (2u * p + 1u) * 2u);
            sum_s += sc0 * is0 + sc1 * is1;
            sum_m += m0 * bs0 + m1 * bs1;
        }
        float dw = ampk_f16_to_f32(ampk_load_u16(hb));
        float dmin = ampk_f16_to_f32(ampk_load_u16(hb + 2));
        float da = ampk_bits_f32(ampk_load_u32(ab));
        float t1 = (float)sum_s * (dw * da);
        float t2 = (float)sum_m * (dmin * da);
        acc[s & 1u] += (t1 - t2);
    }
    return acc[0] + acc[1];
}

float ampk_dot_q4_k_a8_256_scalar(const uint8_t *w, const uint8_t *a, size_t nb) {
    if (nb == 0u) return 0.0f;
    return dot_q4_k_strided_scalar(w, AMPK_Q4_K_BYTES, w + 16, AMPK_Q4_K_BYTES, a, nb);
}

float ampk_dot_q4_k_l3_a8_256_scalar(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    return dot_q4_k_strided_scalar(wh, AMPK_Q4_K_HDR_BYTES, wq, AMPK_Q4_K_Q_BYTES, a, nb);
}

/* Shared strided Q6_K dot core for Layout 0 (h_stride=210, q_stride=210) and Layout 3 (18, 192). */
static float dot_q6_k_strided_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs,
                                     size_t q_stride, const uint8_t *a, size_t nb) {
    float acc[2] = {0.0f, 0.0f};
    for (size_t s = 0; s < nb; s++) {
        const uint8_t *hb = hdr + s * h_stride;
        const uint8_t *qb = qs + s * q_stride;
        const uint8_t *ab = a + s * AMPK_A8_256_BYTES;
        int32_t sum_s = 0;
        for (unsigned half = 0; half < 2u; half++) {
            const uint8_t *ql = qb + half * 64u;
            const uint8_t *qh = qb + 128u + half * 32u;
            const uint8_t *sc = hb + half * 8u;
            const uint8_t *aq = ab + 20u + half * 128u;
            for (unsigned is = 0; is < 2u; is++) {
                int32_t d0 = 0, d2 = 0, d4 = 0, d6 = 0;
                for (unsigned j = 0; j < 16u; j++) {
                    unsigned l = is * 16u + j;
                    int32_t q1 = (int32_t)((ql[l] & 0x0Fu) | (((qh[l] >> 0) & 3u) << 4)) - 32;
                    int32_t q2 = (int32_t)((ql[l + 32u] & 0x0Fu) | (((qh[l] >> 2) & 3u) << 4)) - 32;
                    int32_t q3 = (int32_t)((ql[l] >> 4) | (((qh[l] >> 4) & 3u) << 4)) - 32;
                    int32_t q4 = (int32_t)((ql[l + 32u] >> 4) | (((qh[l] >> 6) & 3u) << 4)) - 32;
                    d0 += q1 * (int32_t)(int8_t)aq[l];
                    d2 += q2 * (int32_t)(int8_t)aq[l + 32u];
                    d4 += q3 * (int32_t)(int8_t)aq[l + 64u];
                    d6 += q4 * (int32_t)(int8_t)aq[l + 96u];
                }
                sum_s += (int32_t)(int8_t)sc[is] * d0 + (int32_t)(int8_t)sc[is + 2u] * d2 +
                         (int32_t)(int8_t)sc[is + 4u] * d4 + (int32_t)(int8_t)sc[is + 6u] * d6;
            }
        }
        float dw = ampk_f16_to_f32(ampk_load_u16(hb + 16));
        float da = ampk_bits_f32(ampk_load_u32(ab));
        acc[s & 1u] += (float)sum_s * (dw * da);
    }
    return acc[0] + acc[1];
}

#if defined(__clang__) && (defined(__aarch64__) || defined(__wasm__))
#define AMPK_SCALAR_MT_COLD __attribute__((minsize))
#else
#define AMPK_SCALAR_MT_COLD
#endif

AMPK_SCALAR_MT_COLD
void ampk_dot_q8_0_l1_mt_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                      size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
#if !defined(__aarch64__) && !defined(__wasm__)
    for (size_t t0 = 0u; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        float acc[4][4][2];
        for (size_t tk = 0u; tk < mt; tk++) {
            for (size_t l = 0u; l < 4u; l++) { acc[tk][l][0] = 0.0f; acc[tk][l][1] = 0.0f; }
        }
        for (size_t b = 0u; b < nb; b++) {
            size_t aoff = b * AMPK_A8_32_BYTES;
            float da[4];
            for (size_t tk = 0u; tk < mt; tk++) da[tk] = ampk_f16_to_f32(ampk_load_u16(a_ptrs[t0 + tk] + aoff));
            for (size_t l = 0u; l < 4u; l++) {
                const uint8_t *ql = wq + (b * 4u + l) * 32u;
                float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 4u + l) * 2u));
                for (size_t tk = 0u; tk < mt; tk++) {
                    const uint8_t *ab = a_ptrs[t0 + tk] + aoff + 4u;
                    int32_t isum = 0;
                    for (int j = 0; j < 32; j++) isum += (int32_t)(int8_t)ql[j] * (int32_t)(int8_t)ab[j];
                    acc[tk][l][b & 1u] += (float)isum * (dw * da[tk]);
                }
            }
        }
        for (size_t tk = 0u; tk < mt; tk++) {
            for (size_t l = 0u; l < 4u; l++) out[(t0 + tk) * 4u + l] = acc[tk][l][0] + acc[tk][l][1];
        }
    }
#else
    for (size_t t = 0; t < m; t++) ampk_dot_q8_0_l1_a8_32_scalar(wq, ws, a_ptrs[t], nb, out + t * 4u);
#endif
}

AMPK_SCALAR_MT_COLD
void ampk_dot_q4_0_l1_mt_a8_32_scalar(const uint8_t *wq, const uint8_t *ws, const uint8_t *const *a_ptrs,
                                      size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m * 4u; i++) out[i] = 0.0f;
        return;
    }
#if !defined(__aarch64__) && !defined(__wasm__)
    for (size_t t0 = 0u; t0 < m; t0 += 4u) {
        size_t mt = (m - t0 < 4u) ? (m - t0) : 4u;
        float acc[4][4][2];
        for (size_t tk = 0u; tk < mt; tk++) {
            for (size_t l = 0u; l < 4u; l++) { acc[tk][l][0] = 0.0f; acc[tk][l][1] = 0.0f; }
        }
        for (size_t b = 0u; b < nb; b++) {
            size_t aoff = b * AMPK_A8_32_BYTES;
            float da[4];
            for (size_t tk = 0u; tk < mt; tk++) da[tk] = ampk_f16_to_f32(ampk_load_u16(a_ptrs[t0 + tk] + aoff));
            for (size_t l = 0u; l < 4u; l++) {
                const uint8_t *ql = wq + (b * 4u + l) * 16u;
                int8_t wlo[16], whi[16];
                for (int j = 0; j < 16; j++) {
                    wlo[j] = (int8_t)(uint8_t)(ql[j] << 4);
                    whi[j] = (int8_t)(uint8_t)(ql[j] & 0xF0u);
                }
                float dw = ampk_f16_to_f32(ampk_load_u16(ws + (b * 4u + l) * 2u));
                for (size_t tk = 0u; tk < mt; tk++) {
                    const uint8_t *ab = a_ptrs[t0 + tk] + aoff + 4u;
                    int32_t sum16 = 0;
                    for (int j = 0; j < 16; j++) {
                        sum16 += (int32_t)wlo[j] * (int32_t)(int8_t)ab[j] +
                                 (int32_t)whi[j] * (int32_t)(int8_t)ab[16 + j];
                    }
                    acc[tk][l][b & 1u] += (float)(sum16 / 16) * (dw * da[tk]);
                }
            }
        }
        for (size_t tk = 0u; tk < mt; tk++) {
            for (size_t l = 0u; l < 4u; l++) out[(t0 + tk) * 4u + l] = acc[tk][l][0] + acc[tk][l][1];
        }
    }
#else
    for (size_t t = 0; t < m; t++) ampk_dot_q4_0_l1_a8_32_scalar(wq, ws, a_ptrs[t], nb, out + t * 4u);
#endif
}

AMPK_SCALAR_MT_COLD
void ampk_dot_q4_k_mt_a8_256_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m; i++) out[i] = 0.0f;
        return;
    }
    for (size_t t = 0; t < m; t++) out[t] = dot_q4_k_strided_scalar(hdr, h_stride, qs, q_stride, a_ptrs[t], nb);
}

float ampk_dot_q6_k_a8_256_scalar(const uint8_t *w, const uint8_t *a, size_t nb) {
    if (nb == 0u) return 0.0f;
    return dot_q6_k_strided_scalar(w + 192, AMPK_Q6_K_BYTES, w, AMPK_Q6_K_BYTES, a, nb);
}

float ampk_dot_q6_k_l3_a8_256_scalar(const uint8_t *wq, const uint8_t *wh, const uint8_t *a, size_t nb) {
    return dot_q6_k_strided_scalar(wh, AMPK_Q6_K_HDR_BYTES, wq, AMPK_Q6_K_Q_BYTES, a, nb);
}

AMPK_SCALAR_MT_COLD
void ampk_dot_q6_k_mt_a8_256_scalar(const uint8_t *hdr, size_t h_stride, const uint8_t *qs, size_t q_stride,
                                    const uint8_t *const *a_ptrs, size_t m, size_t nb, float *out) {
    if (nb == 0u) {
        for (size_t i = 0; i < m; i++) out[i] = 0.0f;
        return;
    }
    for (size_t t = 0; t < m; t++) out[t] = dot_q6_k_strided_scalar(hdr, h_stride, qs, q_stride, a_ptrs[t], nb);
}

/* Eight interleaved partial sums, element e into p[e mod 8], combined pairwise (Section 5.5). */
float ampk_dot_f32_scalar(const float *x, const float *y, size_t n) {
    float p[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    for (size_t e = 0; e < n; e++) {
        float t = x[e] * y[e];
        p[e & 7u] += t;
    }
    return ((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]));
}

const ampk_tier ampk_tier_scalar = {
    "scalar",
    ampk_quant_a8_32_scalar,
    ampk_quant_a8_256_scalar,
    ampk_dot_q8_0_a8_32_scalar,
    NULL,
    ampk_dot_q4_0_a8_32_scalar,
    ampk_dot_q8_0_l1_a8_32_scalar,
    ampk_dot_q8_0_l1_mt_a8_32_scalar,
    ampk_dot_q4_0_l1_a8_32_scalar,
    ampk_dot_q4_0_l1_mt_a8_32_scalar,
    ampk_dot_q8_0_l2_a8_32_scalar,
    NULL,
    ampk_dot_q4_0_l2_a8_32_scalar,
    ampk_dot_q4_k_a8_256_scalar,
    ampk_dot_q4_k_l3_a8_256_scalar,
    ampk_dot_q4_k_mt_a8_256_scalar,
    ampk_dot_q6_k_a8_256_scalar,
    ampk_dot_q6_k_l3_a8_256_scalar,
    ampk_dot_q6_k_mt_a8_256_scalar,
    NULL,
    NULL,
    ampk_dot_f32_scalar,
};

#if defined(__aarch64__) && defined(__clang__)
#pragma clang attribute pop
#endif
