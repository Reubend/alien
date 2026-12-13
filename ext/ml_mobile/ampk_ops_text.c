/* AMPK text STEP op executor (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 5, 6.1, 6.2, 8 and 9.1).
 * 100% freestanding C11 (zero OS headers, zero libm, zero heap allocations): compiles across x86-64,
 * AArch64 (-nostdlibinc) and wasm32 (-ffreestanding), bit-identical across all tiers and thread counts. */
#include "ampk_math.h"
#include "ampk_rt_internal.h"

#if defined(__clang__)
#define AMPK_COLD_OP __attribute__((noinline, minsize))
#elif defined(__GNUC__)
#define AMPK_COLD_OP __attribute__((noinline, optimize("Os", "fp-contract=off")))
#else
#define AMPK_COLD_OP
#endif

#if defined(AMPK_X64_SIMD) || defined(__wasm_simd128__)
/* Shared pairwise 8-partial reduction for multi-token dot products. */
AMPK_COLD_OP
static void dot_mt_reduce(float p[][8], size_t mt, float *out) {
    for (size_t tk = 0; tk < mt; tk++) {
        out[tk] = ((p[tk][0] + p[tk][1]) + (p[tk][2] + p[tk][3])) +
                  ((p[tk][4] + p[tk][5]) + (p[tk][6] + p[tk][7]));
    }
}
#endif

/* Cold scalar exp, expdiff, sigmoid, sqrt, and f16->f32 helpers so cold scalar paths share one copy. */
AMPK_COLD_OP
static float text_exp_scalar(float x) { return ampk_exp_f32(x); }

AMPK_COLD_OP
static float text_f16_to_f32(uint16_t h) { return ampk_f16_to_f32(h); }

AMPK_COLD_OP
static float text_sqrt_f32(float x) { return ampk_sqrt_f32(x); }

AMPK_COLD_OP
static float text_sigmoid_scalar(float x) {
    float e = text_exp_scalar(ampk_bits_f32(ampk_f32_bits(x) | 0x80000000u));
    return (x >= 0.0f ? 1.0f : e) / (1.0f + e);
}

AMPK_COLD_OP
static float text_expdiff_scalar(float a, float b) {
    if (a == b) return 1.0f;
    float d = a - b;
    if (!ampk_is_finite(d) || d <= -103.972076f) return 0.0f;
    return text_exp_scalar(d);
}

AMPK_COLD_OP
static void text_expdiff_scalar_n(float *sc, float m_t, uint32_t count) {
    for (uint32_t k = 0u; k < count; k++) sc[k] = text_expdiff_scalar(sc[k], m_t);
}

/* Single shared hot F16xF32 dot so attn_worker, matmul_rows_worker, and mt tail share one copy. */
__attribute__((noinline))
static float text_dot_f16_f32(const uint8_t *w_f16, const float *x, size_t n) {
    return ampk_dot_f16_f32(w_f16, x, n);
}

#if defined(__aarch64__)
__attribute__((noinline))
static float32x4_t text_exp_f32x4_fast(float32x4_t x) { return ampk_exp_f32x4_fast(x); }
static inline float32x4_t text_sigmoid_f32x4_fast(float32x4_t x) {
    float32x4_t neg_ax = vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(x), vdupq_n_u32(0x80000000u)));
    float32x4_t e = text_exp_f32x4_fast(neg_ax);
    float32x4_t one = vdupq_n_f32(1.0f);
    return vdivq_f32(vbslq_f32(vcltq_f32(x, vdupq_n_f32(0.0f)), e, one), vaddq_f32(one, e));
}
#elif defined(__wasm_simd128__)
__attribute__((noinline))
static v128_t text_exp_f32x4_fast(v128_t x) { return ampk_exp_f32x4_fast(x); }
static inline v128_t text_sigmoid_f32x4_fast(v128_t x) {
    v128_t neg_ax = wasm_v128_or(x, wasm_i32x4_splat((int32_t)0x80000000u));
    v128_t e = text_exp_f32x4_fast(neg_ax);
    v128_t one = wasm_f32x4_splat(1.0f);
    return wasm_f32x4_div(wasm_v128_bitselect(e, one, wasm_f32x4_lt(x, wasm_f32x4_splat(0.0f))), wasm_f32x4_add(one, e));
}
#elif defined(AMPK_X64_SIMD)
__attribute__((noinline))
static ampk_vf32x4 text_exp_f32x4_fast(ampk_vf32x4 x) { return ampk_exp_f32x4_fast(x); }
static inline ampk_vf32x4 text_sigmoid_f32x4_fast(ampk_vf32x4 x) {
    ampk_vf32x4 neg_ax = ampk_x64_u2f(ampk_x64_f2u(x) | ampk_x64_splat_u32(0x80000000u));
    ampk_vf32x4 e = text_exp_f32x4_fast(neg_ax);
    ampk_vf32x4 one = ampk_x64_splat(1.0f);
    return ampk_x64_bsl((ampk_vu32x4)(x < ampk_x64_splat(0.0f)), e, one) / (one + e);
}
#endif

/* Shared noinline 2x4-wide (8 floats/iter) 0-ULP in-place expdiff(sc[j], m_t) across tlen scores
 * (inlined ampk_exp_f32x4_fast, zero FMA, two independent chains to hide polynomial latency). */
__attribute__((noinline))
void ampk_expdiff_row_f32(float *sc, float m_t, uint32_t tlen) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    float32x4_t vm = vdupq_n_f32(m_t);
    uint32x4_t abs_m = vdupq_n_u32(0x7FFFFFFFu), lim = vdupq_n_u32(0x42AE0000u);
    for (; j + 8u <= tlen; j += 8u) {
        float32x4_t d0 = vsubq_f32(vld1q_f32(sc + j), vm);
        float32x4_t d1 = vsubq_f32(vld1q_f32(sc + j + 4u), vm);
        uint32x4_t bad0 = vcgeq_u32(vandq_u32(vreinterpretq_u32_f32(d0), abs_m), lim);
        uint32x4_t bad1 = vcgeq_u32(vandq_u32(vreinterpretq_u32_f32(d1), abs_m), lim);
        if (__builtin_expect(vmaxvq_u32(vorrq_u32(bad0, bad1)) != 0u, 0)) {
            text_expdiff_scalar_n(sc + j, m_t, 8u);
            continue;
        }
        float32x4_t e0 = ampk_exp_f32x4_fast(d0);
        float32x4_t e1 = ampk_exp_f32x4_fast(d1);
        vst1q_f32(sc + j, e0);
        vst1q_f32(sc + j + 4u, e1);
    }
#elif defined(__wasm_simd128__)
    v128_t vm = wasm_f32x4_splat(m_t);
    v128_t abs_m = wasm_i32x4_splat(0x7FFFFFFF), lim = wasm_i32x4_splat(0x42AE0000);
    for (; j + 4u <= tlen; j += 4u) {
        v128_t d = wasm_f32x4_sub(wasm_v128_load(sc + j), vm);
        if (__builtin_expect(wasm_v128_any_true(wasm_u32x4_ge(wasm_v128_and(d, abs_m), lim)), 0)) {
            text_expdiff_scalar_n(sc + j, m_t, 4u);
            continue;
        }
        wasm_v128_store(sc + j, ampk_exp_f32x4_fast(d));
    }
#elif defined(AMPK_X64_SIMD)
    ampk_vf32x4 vm = ampk_x64_splat(m_t);
    ampk_vu32x4 abs_m = ampk_x64_splat_u32(0x7FFFFFFFu), lim = ampk_x64_splat_u32(0x42AE0000u);
    for (; j + 8u <= tlen; j += 8u) {
        ampk_vf32x4 d0 = ampk_x64_ld4(sc + j) - vm;
        ampk_vf32x4 d1 = ampk_x64_ld4(sc + j + 4u) - vm;
        ampk_vu32x4 bad0 = (ampk_vu32x4)((ampk_x64_f2u(d0) & abs_m) >= lim);
        ampk_vu32x4 bad1 = (ampk_vu32x4)((ampk_x64_f2u(d1) & abs_m) >= lim);
        if (__builtin_expect(ampk_x64_any_u4(bad0 | bad1) != 0u, 0)) {
            text_expdiff_scalar_n(sc + j, m_t, 8u);
            continue;
        }
        ampk_vf32x4 e0 = ampk_exp_f32x4_fast(d0);
        ampk_vf32x4 e1 = ampk_exp_f32x4_fast(d1);
        ampk_x64_st4(sc + j, e0);
        ampk_x64_st4(sc + j + 4u, e1);
    }
#endif
    if (j < tlen) text_expdiff_scalar_n(sc + j, m_t, tlen - j);
}

/* Outlined 4-wide row helpers so norm/elem/head_norm/pos_embed/attn share one compact copy. */
AMPK_COLD_OP
static void text_add_row(const float *a, const float *b, float *d, uint32_t n) { ampk_add_row_f32(a, b, d, n); }

AMPK_COLD_OP
static void text_mul_row(const float *a, const float *b, float *d, uint32_t n) { ampk_mul_row_f32(a, b, d, n); }

AMPK_COLD_OP
static void text_norm_scale_row(const float *x, const float *w, const float *b, float *dst,
                                uint32_t n, float mean, float denom, int sub_mean) {
    ampk_norm_scale_row_f32(x, w, b, dst, n, mean, denom, sub_mean);
}

AMPK_COLD_OP
static float text_sum_f32(const float *x, uint32_t n) { return ampk_sum_f32(x, n); }

AMPK_COLD_OP
static float text_sum_sq_f32(const float *x, uint32_t n) { return ampk_sum_sq_f32(x, n); }

AMPK_COLD_OP
static void text_div_scalar_row(const float *src, float denom, float *dst, uint32_t n) {
    ampk_div_scalar_row_f32(src, denom, dst, n);
}

AMPK_COLD_OP
static void text_attn_rescale_row(float *o, const float *ot, float a, float b, uint32_t hd) {
    ampk_attn_rescale_f32(o, ot, a, b, hd);
}

AMPK_COLD_OP
static int text_quant_a8(const ampk_model *m, const float *src, uint32_t n, uint8_t *dst, int q32) {
    return q32 ? m->tier->quant_a8_32(src, n, dst) : m->tier->quant_a8_256(src, n, dst);
}

#include "ampk_text_gemm.h"

/* Resolve a validated tensor view `vid` (including layout-0 row slices). */
AMPK_COLD_OP
void ampk_view_ten(const ampk_model *m, uint32_t vid, ampk_ten_ref *out) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS);
    const uint8_t *v = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * vid;
    uint32_t tid = ampk_le32(v + AMPK_V_TARGET) & ~AMPK_VIEW_TENSOR;
    const uint8_t *e = m->tensors_sec + AMPK_TENSORS_HEADER + 64ull * tid;
    out->dt = ampk_le16(e + 4);
    out->layout = ampk_le16(e + 6);
    out->d0 = ampk_le32(e + 16);
    out->rows = ampk_le32(v + AMPK_V_ROWS);
    uint64_t qoff = ampk_le64(e + 32);
    uint64_t soff = ampk_le64(e + 48);
    uint64_t voff = (out->layout == AMPK_LAYOUT_GGUF) ? ampk_le64(v + AMPK_V_OFFSET) : 0u;
    out->q = m->weights_base + qoff + voff;
    out->s = m->weights_base + soff;
}

#define view_buf_row ampk_view_buf_row
#define view_ten ampk_view_ten
#define ten_ref ampk_ten_ref

/* Dequantize one Q4_K or Q6_K row (Layout 0 or Layout 3) into dst[0..k-1] (Section 5.3). */
AMPK_COLD_OP
static void dequant_row_k(const ten_ref *t, uint32_t r, float *dst) {
    uint32_t nb = t->d0 / 256u;
    int l3 = (t->layout == AMPK_LAYOUT_SPLIT), is_q4 = (t->dt == AMPK_DT_Q4_K);
    for (uint32_t s = 0; s < nb; s++) {
        uint64_t sb = (uint64_t)r * nb + s;
        float *out = dst + 256u * s;
        if (is_q4) {
            const uint8_t *hb = l3 ? (t->s + sb * AMPK_Q4_K_HDR_BYTES) : (t->q + sb * AMPK_Q4_K_BYTES);
            const uint8_t *qb = l3 ? (t->q + sb * AMPK_Q4_K_Q_BYTES) : (hb + 16u);
            float d = text_f16_to_f32(ampk_load_u16(hb));
            float dmin = text_f16_to_f32(ampk_load_u16(hb + 2u));
            for (uint32_t sub = 0u; sub < 8u; sub++) {
                const uint8_t *qp = qb + (sub >> 1) * 32u;
                int32_t sc, mn;
                ampk_q4_k_decode_sc_m(hb + 4u, sub, &sc, &mn);
                float ds = d * (float)sc, dm = dmin * (float)mn;
                uint32_t sh = (sub & 1u) * 4u;
                float *os = out + sub * 32u;
                for (uint32_t j = 0u; j < 32u; j++) os[j] = ds * (float)((qp[j] >> sh) & 15u) - dm;
            }
        } else {
            const uint8_t *qb = l3 ? (t->q + sb * AMPK_Q6_K_Q_BYTES) : (t->q + sb * AMPK_Q6_K_BYTES);
            const uint8_t *hb = l3 ? (t->s + sb * AMPK_Q6_K_HDR_BYTES) : (qb + 192u);
            float d = text_f16_to_f32(ampk_load_u16(hb + 16u));
            for (uint32_t half = 0u; half < 2u; half++) {
                const uint8_t *ql = qb + half * 64u, *qh = qb + 128u + half * 32u, *sc = hb + half * 8u;
                float *oh = out + half * 128u;
                for (uint32_t l = 0u; l < 32u; l++) {
                    uint32_t is = l >> 4;
                    for (uint32_t g = 0u; g < 4u; g++) {
                        uint8_t lb = ql[l + ((g & 1u) << 5)];
                        uint32_t lo = (g >= 2u) ? (lb >> 4) : (lb & 0x0Fu);
                        int32_t qv = (int32_t)(lo | (((qh[l] >> (g * 2u)) & 3u) << 4)) - 32;
                        oh[l + g * 32u] = (d * (float)(int8_t)sc[is + g * 2u]) * (float)qv;
                    }
                }
            }
        }
    }
}

/* Dequantize a single row `r` of an embedding/weight tensor (F32, F16, Q8_0, Q4_0, Q4_K, Q6_K; layouts 0..3). */
AMPK_COLD_OP
static int dequant_row(const ten_ref *t, uint32_t r, float *dst) {
    uint32_t k = t->d0, dt = t->dt, lay = t->layout;
    if (dt == AMPK_DT_F32 || dt == AMPK_DT_F16) {
        if (lay != AMPK_LAYOUT_GGUF) return AMPK_ERR_UNSUPPORTED;
        if (dt == AMPK_DT_F32) {
            AMPK_MEMCPY(dst, t->q + (uint64_t)r * 4u * k, (size_t)k * 4u);
        } else {
            const uint8_t *p = t->q + (uint64_t)r * 2u * k;
            for (uint32_t j = 0u; j < k; j++) dst[j] = text_f16_to_f32(ampk_load_u16(p + 2u * j));
        }
        return AMPK_OK;
    }
    if (dt == AMPK_DT_Q4_K || dt == AMPK_DT_Q6_K) {
        if (lay != AMPK_LAYOUT_GGUF && lay != AMPK_LAYOUT_SPLIT) return AMPK_ERR_UNSUPPORTED;
        dequant_row_k(t, r, dst);
        return AMPK_OK;
    }
    if (dt != AMPK_DT_Q8_0 && dt != AMPK_DT_Q4_0) return AMPK_ERR_UNSUPPORTED;
    if (lay != AMPK_LAYOUT_GGUF && lay != AMPK_LAYOUT_I4 && lay != AMPK_LAYOUT_I8) return AMPK_ERR_UNSUPPORTED;
    int is_q4 = (dt == AMPK_DT_Q4_0), l0 = (lay == AMPK_LAYOUT_GGUF);
    uint32_t nb = k / 32u, qb = is_q4 ? 16u : 32u;
    uint32_t rf = l0 ? 1u : ((lay == AMPK_LAYOUT_I4) ? 4u : 8u);
    uint32_t cw = (lay == AMPK_LAYOUT_I8) ? 8u : qb;
    uint32_t rg = r / rf, lane = r % rf;
    for (uint32_t b = 0u; b < nb; b++) {
        uint64_t gblk = (uint64_t)rg * nb + b;
        const uint8_t *blk0 = t->q + gblk * (qb + 2u);
        float d = text_f16_to_f32(ampk_load_u16(l0 ? blk0 : (t->s + (gblk * rf + lane) * 2u)));
        const uint8_t *qbase = l0 ? (blk0 + 2u) : (t->q + gblk * rf * qb);
        float *ob = dst + 32u * b;
        for (uint32_t ch = 0u; ch < qb / cw; ch++) {
            const uint8_t *ql = qbase + ((uint64_t)ch * rf + lane) * cw;
            float *oc = ob + ch * cw;
            for (uint32_t j = 0u; j < cw; j++) {
                if (is_q4) {
                    uint8_t raw = l0 ? ql[j] : (uint8_t)(ql[j] ^ 0x88u);
                    oc[j] = d * (float)((int32_t)(raw & 15u) - 8);
                    oc[16u + j] = d * (float)((int32_t)(raw >> 4) - 8);
                } else {
                    oc[j] = d * (float)(int8_t)ql[j];
                }
            }
        }
    }
    return AMPK_OK;
}

/* Op 1: EMBED. Checks every token id against vocab before gathering. */
AMPK_COLD_OP
static int exec_embed(const ampk_model *m, const uint32_t *v, uint32_t n) {
    ten_ref wt;
    view_ten(m, v[0], &wt);
    for (uint32_t r = 0; r < n; r++) {
        int32_t tok;
        AMPK_MEMCPY(&tok, view_buf_row(m, v[1], r), 4);
        if (tok < 0 || (uint32_t)tok >= wt.rows) return AMPK_ERR_ARG;
        int rc = dequant_row(&wt, (uint32_t)tok, (float *)(void *)view_buf_row(m, v[2], r));
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

typedef struct { const ampk_model *m; uint32_t op, v_in, v_out; const float *w, *b; uint32_t dim; float eps; int quant32, quant256; } norm_ctx;

/* Parallel row worker for RMSNORM and LAYERNORM (4-wide SIMD, 0-ULP bit-exact across 1..N threads). */
AMPK_COLD_OP
static int norm_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const norm_ctx *c = (const norm_ctx *)p;
    const ampk_model *m = c->m;
    float inv_d = 1.0f / (float)c->dim;
    int is_ln = (c->op == AMPK_OP_LAYERNORM);
    for (uint32_t r = begin; r < end; r++) {
        const float *x = (const float *)(const void *)view_buf_row(m, c->v_in, r);
        uint8_t *dst_u8 = view_buf_row(m, c->v_out, r);
        float mean = 0.0f;
        float var = 0.0f;
        if (is_ln) {
            mean = text_sum_f32(x, c->dim) * inv_d;
            var = ampk_sum_sq_diff_f32(x, mean, c->dim) * inv_d;
        } else {
            var = text_sum_sq_f32(x, c->dim) * inv_d;
        }
        float ve = var + c->eps;
        if (!ampk_is_finite(ve)) return AMPK_ERR_NONFINITE;
        float denom = text_sqrt_f32(ve);
        if (!c->quant32 && !c->quant256) {
            text_norm_scale_row(x, c->w, c->b, (float *)(void *)dst_u8, c->dim, mean, denom, is_ln);
        } else {
            uint32_t bsz = c->quant32 ? 32u : 256u;
            uint32_t obytes = c->quant32 ? AMPK_A8_32_BYTES : AMPK_A8_256_BYTES;
            uint32_t nb = c->dim / bsz;
            for (uint32_t blk = 0; blk < nb; blk++) {
                float tmp[256];
                uint32_t off = bsz * blk;
                text_norm_scale_row(x + off, c->w + off, c->b ? (c->b + off) : NULL, tmp, bsz, mean, denom, is_ln);
                int rc = text_quant_a8(m, tmp, bsz, dst_u8 + (uint64_t)blk * obytes, c->quant32);
                if (rc != AMPK_OK) return rc;
            }
        }
    }
    return AMPK_OK;
}

/* Ops 2 & 3: RMSNORM and LAYERNORM (with optional bias and optional fused A8_32 / A8_256 quantization). */
AMPK_COLD_OP
int ampk_op_norm(const ampk_model *m, uint32_t op, uint32_t fl, const uint32_t *v,
                 uint32_t dim, float eps, uint32_t n) {
    ten_ref wt, bt;
    view_ten(m, v[1], &wt);
    const float *b = NULL;
    if (op == AMPK_OP_LAYERNORM && (fl & AMPK_OPF_BIAS)) {
        view_ten(m, v[3], &bt);
        b = (const float *)(const void *)bt.q;
    }
    norm_ctx c = {m, op, v[0], v[2], (const float *)(const void *)wt.q, b, dim, eps,
                  (fl & AMPK_OPF_QUANT_A8_32) != 0u, (fl & AMPK_OPF_QUANT_A8_256) != 0u};
    return (n >= 2u) ? ampk_run_par(m, n, norm_worker, &c) : norm_worker(&c, 0u, 0u, n);
}

typedef struct { const ampk_model *m; uint32_t v0; const float *w; uint32_t n_heads, hd; float eps; } head_norm_ctx;

AMPK_COLD_OP
static int head_rmsnorm_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const head_norm_ctx *c = (const head_norm_ctx *)p;
    float inv_hd = 1.0f / (float)c->hd;
    for (uint32_t r = begin; r < end; r++) {
        float *row = (float *)(void *)view_buf_row(c->m, c->v0, r);
        for (uint32_t h = 0; h < c->n_heads; h++) {
            float *x = row + (uint64_t)h * c->hd;
            float ve = text_sum_sq_f32(x, c->hd) * inv_hd + c->eps;
            if (!ampk_is_finite(ve)) return AMPK_ERR_NONFINITE;
            text_norm_scale_row(x, c->w, NULL, x, c->hd, 0.0f, text_sqrt_f32(ve), 0);
        }
    }
    return AMPK_OK;
}

/* Op 4: HEAD_RMSNORM (in-place per-head RMSNorm over n_heads heads of head_dim, parallel when n >= 2). */
AMPK_COLD_OP
static int exec_head_rmsnorm(const ampk_model *m, const uint32_t *v, uint32_t n_heads, float eps, uint32_t n) {
    uint32_t hd = ampk_meta32(&m->pi, AMPK_M_HEAD_DIM);
    ten_ref wt;
    view_ten(m, v[1], &wt);
    head_norm_ctx c = {m, v[0], (const float *)(const void *)wt.q, n_heads, hd, eps};
    return (n >= 2u) ? ampk_run_par(m, n, head_rmsnorm_worker, &c) : head_rmsnorm_worker(&c, 0u, 0u, n);
}

typedef struct { const ampk_model *m; uint32_t v_in, v_out, dim; int q32; } quant_a8_ctx;

AMPK_COLD_OP
static int quant_a8_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const quant_a8_ctx *c = (const quant_a8_ctx *)p;
    for (uint32_t r = begin; r < end; r++) {
        int rc = text_quant_a8(c->m, (const float *)(const void *)view_buf_row(c->m, c->v_in, r),
                               c->dim, view_buf_row(c->m, c->v_out, r), c->q32);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* Op 5: QUANT_A8 (A8_32 or A8_256), parallelized across rows when n >= 2. */
AMPK_COLD_OP
int ampk_op_quant_a8(const ampk_model *m, uint32_t fl, const uint32_t *v, uint32_t dim, uint32_t n) {
    int q32 = (fl & AMPK_OPF_QUANT_A8_32) != 0u;
    int q256 = (fl & AMPK_OPF_QUANT_A8_256) != 0u;
    if (!q32 && !q256) return AMPK_ERR_UNSUPPORTED;
    quant_a8_ctx c = {m, v[0], v[1], dim, q32};
    return (n >= 2u) ? ampk_run_par(m, n, quant_a8_worker, &c) : quant_a8_worker(&c, 0u, 0u, n);
}

typedef struct { const ampk_model *m; ten_ref wt; const float *bias; uint32_t v_in, v_out, n_rows; const uint8_t *single_in; float *single_out; int check_finite; } matmul_ctx;

/* Conservative upper bound on batched I8MM kernel leaf + pack-helper stack frames, enforced across
 * Linux/Android/macOS/iOS in test_kernel_builds.aln via -fstack-usage (.su call-chain sum <= 8192 B,
 * all-static frames, zero "and sp," stack realignment) plus -Wframe-larger-than=3072 on ampk_ops_text.c. */
#define AMPK_BATCH_KERNEL_STACK_BOUND 8192u

/* Record worker stack depth once per batched matmul call on non-zero worker threads, adding
 * AMPK_BATCH_KERNEL_STACK_BOUND so the reported peak covers the batched I8MM leaf kernel frame. */
static inline void matmul_probe_sp(const matmul_ctx *c, uint32_t tid, const void *addr) {
#if defined(__wasm__)
    (void)c; (void)tid; (void)addr;
#else
    if (c->m->record_sp && c->m->pool && tid > 0u) {
        uintptr_t p = (uintptr_t)addr;
        c->m->record_sp(c->m->pool, tid, (p > AMPK_BATCH_KERNEL_STACK_BOUND) ? (p - AMPK_BATCH_KERNEL_STACK_BOUND) : 0u);
    }
#endif
}

/* Shared row-pointer gather helper for matmul workers (compact cold helper). */
#if defined(__clang__)
__attribute__((noinline, minsize))
#else
__attribute__((noinline))
#endif
static void matmul_fill_ptrs(const matmul_ctx *c, uint32_t t0, uint32_t mt,
                             const uint8_t **a_ptrs, float **out_ptrs) {
    for (uint32_t t = 0u; t < mt; t++) {
        a_ptrs[t] = c->single_in ? c->single_in : view_buf_row(c->m, c->v_in, t0 + t);
        if (out_ptrs) out_ptrs[t] = c->single_out ? c->single_out : (float *)(void *)view_buf_row(c->m, c->v_out, t0 + t);
    }
}

/* Shared bias + check_finite output store for matmul workers (compact cold helper). */
AMPK_COLD_OP
static int matmul_store_rows(const matmul_ctx *c, float *out_p, uint32_t r0, const float *y, uint32_t cnt) {
    for (uint32_t i = 0u; i < cnt; i++) {
        float v = c->bias ? (y[i] + c->bias[r0 + i]) : y[i];
        if (c->check_finite && !ampk_is_finite(v)) return AMPK_ERR_NONFINITE;
        out_p[r0 + i] = v;
    }
    return AMPK_OK;
}

/* Store a tile of `mt` token outputs of `cnt` rows starting at `r0` (stride `y_stride` floats per token). */
AMPK_COLD_OP
static int matmul_store_tile(const matmul_ctx *c, float *const *out_ptrs, uint32_t mt,
                             uint32_t r0, uint32_t cnt, const float *y, uint32_t y_stride) {
    for (uint32_t tk = 0u; tk < mt; tk++) {
        int rc = matmul_store_rows(c, out_ptrs[tk], r0, y + (size_t)tk * y_stride, cnt);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* Cache-tiled F16 MATMUL fast path (0-ULP bit-exact, [begin, end4) multiple of 4):
 * AArch64 uses 4-row x 4-token tiles with 96-token outer blocking; Wasm32 uses 1-row x 6-token tiles. */
AMPK_COLD_OP
static int matmul_f16_4x3_worker(const matmul_ctx *c, uint32_t begin, uint32_t end4) {
    uint32_t k = c->wt.d0;
    size_t w_stride = (size_t)2u * k;
#if defined(__aarch64__)
    for (uint32_t tb = 0u; tb < c->n_rows; tb += 96u) {
        uint32_t tb_len = (c->n_rows - tb < 96u) ? (c->n_rows - tb) : 96u;
        const uint8_t *a_blk[96];
        float *out_blk[96];
        matmul_fill_ptrs(c, tb, tb_len, a_blk, out_blk);
        for (uint32_t r = begin; r < end4; r += 4u) {
            const uint8_t *w4 = c->wt.q + (uint64_t)r * w_stride;
#if defined(__GNUC__) || defined(__clang__)
            if (r + 4u < end4) {
                const uint8_t *wn = w4 + 4u * w_stride;
                for (uint32_t p = 0u; p < 4u; p++) __builtin_prefetch(wn + p * w_stride, 0, 0);
            }
#endif
            for (uint32_t t0 = 0u; t0 < tb_len; t0 += 4u) {
                uint32_t mt = (tb_len - t0 < 4u) ? (tb_len - t0) : 4u;
                const float *f_ptrs[4];
                float y16[16];
                for (uint32_t tk = 0u; tk < 4u; tk++) {
                    f_ptrs[tk] = (const float *)(const void *)a_blk[t0 + ((tk < mt) ? tk : 0u)];
                }
                dot_f16_f32_4x4_neon(w4, w_stride, f_ptrs, k, y16);
                for (uint32_t tk = 0u; tk < mt; tk++) {
                    float y4[4] = {y16[0u + tk], y16[4u + tk], y16[8u + tk], y16[12u + tk]};
                    int rc = matmul_store_rows(c, out_blk[t0 + tk], r, y4, 4u);
                    if (rc != AMPK_OK) return rc;
                }
            }
        }
    }
#elif defined(__wasm_simd128__)
    for (uint32_t t0 = 0u; t0 < c->n_rows; t0 += 6u) {
        uint32_t mt = (c->n_rows - t0 < 6u) ? (c->n_rows - t0) : 6u;
        const uint8_t *a_raw[6];
        float *out_ptrs[6];
        const float *f_ptrs[6];
        matmul_fill_ptrs(c, t0, mt, a_raw, out_ptrs);
        for (uint32_t tk = 0u; tk < 6u; tk++) {
            f_ptrs[tk] = (const float *)(const void *)a_raw[(tk < mt) ? tk : 0u];
        }
        for (uint32_t r = begin; r < end4; r++) {
            const uint8_t *wr = c->wt.q + (uint64_t)r * w_stride;
            float y6[6];
            if (mt >= 3u) f16_1x6_body_wasm(wr, f_ptrs, k, y6);
            else if (mt == 1u) y6[0] = text_dot_f16_f32(wr, f_ptrs[0], k);
            else ampk_dot_f16_f32_mt(wr, f_ptrs, mt, k, y6);
            float br = c->bias ? c->bias[r] : 0.0f;
            for (uint32_t tk = 0u; tk < mt; tk++) {
                float v = c->bias ? (y6[tk] + br) : y6[tk];
                if (c->check_finite && !ampk_is_finite(v)) return AMPK_ERR_NONFINITE;
                out_ptrs[tk][r] = v;
            }
        }
    }
#else
    for (uint32_t r = begin; r < end4; r += 4u) {
        const uint8_t *w4 = c->wt.q + (uint64_t)r * w_stride;
        uint32_t t0 = 0u;
        for (; t0 + 3u <= c->n_rows; t0 += 3u) {
            const uint8_t *a_raw[3];
            float *out_ptrs[3];
            const float *f_ptrs[3];
            float y12[12];
            matmul_fill_ptrs(c, t0, 3u, a_raw, out_ptrs);
            for (uint32_t tk = 0u; tk < 3u; tk++) f_ptrs[tk] = (const float *)(const void *)a_raw[tk];
            ampk_dot_f16_f32_4x3(w4, w_stride, f_ptrs, k, y12);
            for (uint32_t tk = 0u; tk < 3u; tk++) {
                float y4[4] = {y12[0u + tk], y12[3u + tk], y12[6u + tk], y12[9u + tk]};
                int rc = matmul_store_rows(c, out_ptrs[tk], r, y4, 4u);
                if (rc != AMPK_OK) return rc;
            }
        }
        for (; t0 < c->n_rows; t0++) {
            const uint8_t *a_raw[1];
            float *out_ptrs[1];
            matmul_fill_ptrs(c, t0, 1u, a_raw, out_ptrs);
            const float *xp = (const float *)(const void *)a_raw[0];
            float y4[4];
            for (uint32_t ri = 0u; ri < 4u; ri++) y4[ri] = text_dot_f16_f32(w4 + (uint64_t)ri * w_stride, xp, k);
            int rc = matmul_store_rows(c, out_ptrs[0], r, y4, 4u);
            if (rc != AMPK_OK) return rc;
        }
    }
#endif
    return AMPK_OK;
}

typedef struct { const uint8_t *hb, *qb; size_t hs, qs, h_rs, q_rs; uint32_t nb256; } qk_params;

/* Resolve Q4_K / Q6_K header & quant strides and base pointers for Layout 0 or Layout 3. */
AMPK_COLD_OP
static void matmul_qk_params(const ten_ref *wt, qk_params *p) {
    uint32_t nb256 = wt->d0 / 256u;
    int l3 = (wt->layout == AMPK_LAYOUT_SPLIT), is_q4 = (wt->dt == AMPK_DT_Q4_K);
    size_t hs = l3 ? (is_q4 ? AMPK_Q4_K_HDR_BYTES : AMPK_Q6_K_HDR_BYTES) : (is_q4 ? AMPK_Q4_K_BYTES : AMPK_Q6_K_BYTES);
    size_t qs = l3 ? (is_q4 ? AMPK_Q4_K_Q_BYTES : AMPK_Q6_K_Q_BYTES) : (is_q4 ? AMPK_Q4_K_BYTES : AMPK_Q6_K_BYTES);
    p->hb = l3 ? wt->s : (is_q4 ? wt->q : (wt->q + 192u));
    p->qb = l3 ? wt->q : (is_q4 ? (wt->q + 16u) : wt->q);
    p->hs = hs; p->qs = qs; p->h_rs = (size_t)nb256 * hs; p->q_rs = (size_t)nb256 * qs; p->nb256 = nb256;
}

/* 4-row strided Q4_K / Q6_K MATMUL fast path (0-ULP bit-exact, [begin, end4) multiple of 4).
 * When n_rows >= 8, processes up to 16 row-groups (64 rows) x 8 tokens over shared pre-packed A8_256. */
AMPK_COLD_OP
static int matmul_qk_4r_worker(const matmul_ctx *c, uint32_t tid, uint32_t begin, uint32_t end4, ampk_dot_qk_4r_fn fn) {
    qk_params qp;
    matmul_qk_params(&c->wt, &qp);
    uint32_t t0_start = 0u;
    if (c->n_rows >= 8u) {
        for (; t0_start + 8u <= c->n_rows; t0_start += 8u) {
            const uint8_t *a_ptrs[8];
            float *out_ptrs[8];
            matmul_fill_ptrs(c, t0_start, 8u, a_ptrs, out_ptrs);
            for (uint32_t r = begin; r < end4; r += 64u) {
                uint32_t n_rg = ((end4 - r) < 64u) ? ((end4 - r) / 4u) : 16u;
                float y512[512];
                if (t0_start == 0u && r == begin) matmul_probe_sp(c, tid, &y512[0]);
                fn(qp.hb + (uint64_t)r * qp.h_rs, qp.hs, qp.h_rs, qp.qb + (uint64_t)r * qp.q_rs, qp.qs, qp.q_rs,
                   n_rg, a_ptrs, 8u, qp.nb256, y512);
                for (uint32_t gi = 0u; gi < n_rg; gi++) {
                    int rc = matmul_store_tile(c, out_ptrs, 8u, r + gi * 4u, 4u, y512 + (size_t)gi * 32u, 4u);
                    if (rc != AMPK_OK) return rc;
                }
            }
        }
        if (t0_start == c->n_rows) return AMPK_OK;
    }
    for (uint32_t r = begin; r < end4; r += 4u) {
        const uint8_t *hr = qp.hb + (uint64_t)r * qp.h_rs;
        const uint8_t *qr = qp.qb + (uint64_t)r * qp.q_rs;
#if defined(__GNUC__) || defined(__clang__)
        if (r + 4u < end4) {
            __builtin_prefetch(qr + 4u * qp.q_rs, 0, 0); __builtin_prefetch(qr + 5u * qp.q_rs, 0, 0);
            __builtin_prefetch(qr + 6u * qp.q_rs, 0, 0); __builtin_prefetch(qr + 7u * qp.q_rs, 0, 0);
            __builtin_prefetch(hr + 4u * qp.h_rs, 0, 0); __builtin_prefetch(hr + 6u * qp.h_rs, 0, 0);
        }
#endif
        for (uint32_t t0 = t0_start; t0 < c->n_rows; t0 += 16u) {
            uint32_t mt = (c->n_rows - t0 < 16u) ? (c->n_rows - t0) : 16u;
            const uint8_t *a_ptrs[16];
            float *out_ptrs[16];
            float y64[64];
            matmul_fill_ptrs(c, t0, mt, a_ptrs, out_ptrs);
            fn(hr, qp.hs, qp.h_rs, qr, qp.qs, qp.q_rs, 1u, a_ptrs, mt, qp.nb256, y64);
            int rc = matmul_store_tile(c, out_ptrs, mt, r, 4u, y64, 4u);
            if (rc != AMPK_OK) return rc;
        }
    }
    return AMPK_OK;
}

/* Row-outer helper for Layout 0/3 (F32, F16, Q8_0, Q4_0, Q4_K, Q6_K) keeping weight rows L1-hot. */
AMPK_COLD_OP
static int matmul_rows_worker(const matmul_ctx *c, uint32_t tid, uint32_t begin, uint32_t end) {
    const ampk_tier *tier = c->m->tier;
    uint32_t k = c->wt.d0, nb32 = k / 32u, dt = c->wt.dt;
    uint32_t r = begin;
    if (end - begin >= 4u) {
        uint32_t end4 = begin + ((end - begin) & ~3u);
        ampk_dot_qk_4r_fn qk_fn = (dt == AMPK_DT_Q4_K) ? tier->dot_q4_k_4r :
                                  ((dt == AMPK_DT_Q6_K) ? tier->dot_q6_k_4r : NULL);
        int rc = AMPK_OK;
        if (dt == AMPK_DT_F16 && c->n_rows >= 3u) { rc = matmul_f16_4x3_worker(c, begin, end4); r = end4; }
#if defined(__aarch64__)
        else if (dt == AMPK_DT_F16 && c->n_rows == 1u) {
            const uint8_t *a0[1];
            float *o0[1];
            matmul_fill_ptrs(c, 0u, 1u, a0, o0);
            const float *xp = (const float *)(const void *)a0[0];
            size_t ws = (size_t)2u * k;
            for (uint32_t ri = begin; ri < end4; ri += 4u) {
                float y4[4];
                dot_f16_f32_4x1_neon(c->wt.q + (uint64_t)ri * ws, ws, xp, k, y4);
                rc = matmul_store_rows(c, o0[0], ri, y4, 4u);
                if (rc != AMPK_OK) return rc;
            }
            r = end4;
        }
#endif
        else if (qk_fn) { rc = matmul_qk_4r_worker(c, tid, begin, end4, qk_fn); r = end4; }
        else if (dt == AMPK_DT_Q8_0 && tier->dot_q8_0_4r) {
            size_t w_rs = (size_t)nb32 * AMPK_Q8_0_BYTES;
            for (uint32_t ri = begin; ri < end4; ri += 4u) {
                const uint8_t *wr = c->wt.q + (uint64_t)ri * w_rs;
                for (uint32_t tk = 0u; tk < c->n_rows; tk++) {
                    const uint8_t *a_in = c->single_in ? c->single_in : view_buf_row(c->m, c->v_in, tk);
                    float *o_p = c->single_out ? c->single_out : (float *)(void *)view_buf_row(c->m, c->v_out, tk);
                    float y4[4];
                    tier->dot_q8_0_4r(wr, w_rs, a_in, nb32, y4);
                    rc = matmul_store_rows(c, o_p, ri, y4, 4u);
                    if (rc != AMPK_OK) return rc;
                }
            }
            r = end4;
        }
        if (rc != AMPK_OK) return rc;
    }
    for (; r < end; r++) {
        for (uint32_t t0 = 0u; t0 < c->n_rows; t0 += 4u) {
            uint32_t mt = (c->n_rows - t0 < 4u) ? (c->n_rows - t0) : 4u;
            const uint8_t *a_ptrs[4];
            float *out_ptrs[4];
            const float *f_ptrs[4];
            float y4[4];
            matmul_fill_ptrs(c, t0, mt, a_ptrs, out_ptrs);
            for (uint32_t tk = 0u; tk < mt; tk++) f_ptrs[tk] = (const float *)(const void *)a_ptrs[tk];
            if (dt == AMPK_DT_F32) {
                const float *wr = (const float *)(const void *)(c->wt.q + (uint64_t)r * 4u * k);
                if (mt == 1u) y4[0] = tier->dot_f32(wr, f_ptrs[0], k);
                else ampk_dot_f32_mt(wr, f_ptrs, mt, k, y4);
            } else if (dt == AMPK_DT_F16) {
                const uint8_t *wr = c->wt.q + (uint64_t)r * 2u * k;
                if (mt == 1u) y4[0] = text_dot_f16_f32(wr, f_ptrs[0], k);
                else ampk_dot_f16_f32_mt(wr, f_ptrs, mt, k, y4);
            } else if (dt == AMPK_DT_Q4_K || dt == AMPK_DT_Q6_K) {
                qk_params qp;
                matmul_qk_params(&c->wt, &qp);
                ((dt == AMPK_DT_Q4_K) ? tier->dot_q4_k_mt : tier->dot_q6_k_mt)(
                    qp.hb + (uint64_t)r * qp.h_rs, qp.hs, qp.qb + (uint64_t)r * qp.q_rs, qp.qs, a_ptrs, mt, qp.nb256, y4);
            } else if (dt == AMPK_DT_Q8_0 || dt == AMPK_DT_Q4_0) {
                int is_q8 = (dt == AMPK_DT_Q8_0);
                const uint8_t *wb = c->wt.q + (uint64_t)r * nb32 * (is_q8 ? AMPK_Q8_0_BYTES : AMPK_Q4_0_BYTES);
                for (uint32_t tk = 0u; tk < mt; tk++) {
                    y4[tk] = (is_q8 ? tier->dot_q8_0 : tier->dot_q4_0)(wb, a_ptrs[tk], nb32);
                }
            } else {
                return AMPK_ERR_UNSUPPORTED;
            }
            int rc = matmul_store_tile(c, out_ptrs, mt, r, 1u, y4, 1u);
            if (rc != AMPK_OK) return rc;
        }
    }
    return AMPK_OK;
}

/* Compute one row-group item (1 row for layout 0/3, 4 rows for layout 1, 8 rows for layout 2). */
AMPK_COLD_OP
static int matmul_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    const matmul_ctx *c = (const matmul_ctx *)p;
    const ampk_tier *tier = c->m->tier;
    uint32_t k = c->wt.d0, nr = c->wt.rows, nb32 = k / 32u;
    if (c->wt.layout == AMPK_LAYOUT_I8) {
        uint64_t q_rg_bytes = (uint64_t)nb32 * 8u * (c->wt.dt == AMPK_DT_Q4_0 ? 16u : 32u);
        uint64_t s_rg_bytes = (uint64_t)nb32 * 8u * 2u;
        uint32_t t0 = 0u;
        if (c->wt.dt == AMPK_DT_Q8_0 && tier->dot_q8_0_l2_rg && c->n_rows >= 4u) {
            float y512[512];
            const uint8_t *a_ptrs[8];
            float *out_ptrs[8];
            uint32_t tm_start = 8u;
#if defined(__wasm__)
            tm_start = 4u;
#endif
            for (uint32_t tm = tm_start; tm >= 4u; tm >>= 1) {
                uint32_t t_end = c->n_rows & ~(tm - 1u);
                if (t0 >= t_end) continue;
                uint32_t rg_step = (tm == 4u && nb32 <= 32u) ? 16u : 8u;
                for (uint32_t rg = begin; rg < end; rg += rg_step) {
                    uint32_t n_rg = (end - rg < rg_step) ? (end - rg) : rg_step;
                    const uint8_t *wqb = c->wt.q + (uint64_t)rg * q_rg_bytes;
                    const uint8_t *wsb = c->wt.s + (uint64_t)rg * s_rg_bytes;
                    for (uint32_t tk0 = t0; tk0 < t_end; tk0 += tm) {
                        matmul_fill_ptrs(c, tk0, tm, a_ptrs, out_ptrs);
                        if (rg == begin && tk0 == 0u) matmul_probe_sp(c, tid, &y512[0]);
                        tier->dot_q8_0_l2_rg(wqb, wsb, (size_t)q_rg_bytes, (size_t)s_rg_bytes, n_rg, a_ptrs, tm, nb32, y512);
                        for (uint32_t ri = 0u; ri < n_rg; ri++) {
                            uint32_t r0 = (rg + ri) * 8u, cnt = (nr - r0 < 8u) ? (nr - r0) : 8u;
                            int rc = matmul_store_tile(c, out_ptrs, tm, r0, cnt, y512 + (size_t)ri * tm * 8u, 8u);
                            if (rc != AMPK_OK) return rc;
                        }
                    }
                }
                t0 = t_end;
            }
        }
        for (; t0 < c->n_rows; t0 += 16u) {
            uint32_t mt = (c->n_rows - t0 < 16u) ? (c->n_rows - t0) : 16u;
            const uint8_t *a_ptrs[16];
            float *out_ptrs[16];
            matmul_fill_ptrs(c, t0, mt, a_ptrs, out_ptrs);
            for (uint32_t rg = begin; rg < end; rg++) {
                const uint8_t *wq = c->wt.q + (uint64_t)rg * q_rg_bytes;
                const uint8_t *ws = c->wt.s + (uint64_t)rg * s_rg_bytes;
                uint32_t r0 = rg * 8u, cnt = (nr - r0 < 8u) ? (nr - r0) : 8u;
                float y128[128];
                if (c->wt.dt == AMPK_DT_Q4_0) tier->dot_q4_0_l2(wq, ws, a_ptrs, mt, nb32, y128);
                else tier->dot_q8_0_l2(wq, ws, a_ptrs, mt, nb32, y128);
                int rc = matmul_store_tile(c, out_ptrs, mt, r0, cnt, y128, 8u);
                if (rc != AMPK_OK) return rc;
            }
        }
        return AMPK_OK;
    }
    if (c->wt.layout == AMPK_LAYOUT_I4) {
        uint64_t q_rg_bytes = (uint64_t)nb32 * 4u * (c->wt.dt == AMPK_DT_Q4_0 ? 16u : 32u);
        uint64_t s_rg_bytes = (uint64_t)nb32 * 4u * 2u;
        int is_q8 = (c->wt.dt == AMPK_DT_Q8_0);
        for (uint32_t rg = begin; rg < end; rg++) {
            const uint8_t *wq = c->wt.q + (uint64_t)rg * q_rg_bytes;
            const uint8_t *ws = c->wt.s + (uint64_t)rg * s_rg_bytes;
            uint32_t r0 = rg * 4u, cnt = (nr - r0 < 4u) ? (nr - r0) : 4u;
            for (uint32_t t0 = 0u; t0 < c->n_rows; t0 += 4u) {
                uint32_t mt = (c->n_rows - t0 < 4u) ? (c->n_rows - t0) : 4u;
                const uint8_t *a_ptrs[4];
                float *out_ptrs[4];
                float y16[16];
                matmul_fill_ptrs(c, t0, mt, a_ptrs, out_ptrs);
                if (mt == 1u) (is_q8 ? tier->dot_q8_0_l1 : tier->dot_q4_0_l1)(wq, ws, a_ptrs[0], nb32, y16);
                else (is_q8 ? tier->dot_q8_0_l1_mt : tier->dot_q4_0_l1_mt)(wq, ws, a_ptrs, mt, nb32, y16);
                int rc = matmul_store_tile(c, out_ptrs, mt, r0, cnt, y16, 4u);
                if (rc != AMPK_OK) return rc;
            }
        }
        return AMPK_OK;
    }
    if (c->wt.dt == AMPK_DT_F16 ||
        (c->wt.dt == AMPK_DT_Q8_0 && tier->dot_q8_0_4r) ||
        (c->wt.dt == AMPK_DT_Q4_K && tier->dot_q4_k_4r) ||
        (c->wt.dt == AMPK_DT_Q6_K && tier->dot_q6_k_4r)) {
        uint32_t r0 = begin * 4u, r1 = end * 4u;
        if (r1 > nr) r1 = nr;
        return matmul_rows_worker(c, tid, r0, r1);
    }
    return matmul_rows_worker(c, tid, begin, end);
}

/* Dispatch parallel work through pool if multi-threaded, or directly inline on thread 0. */
AMPK_COLD_OP
int ampk_run_par(const ampk_model *m, uint32_t total, ampk_par_task_fn fn, void *ctx) {
    if (total == 0u) return AMPK_OK;
#if !defined(__wasm__)
    if (m->par_run && m->pool && m->eff_threads > 1u && total > 1u) return m->par_run(m->pool, total, fn, ctx);
#else
    (void)m;
#endif
    return fn(ctx, 0u, 0u, total);
}

/* Dynamic-tail parallel dispatch for skewed workloads (multi-row causal attention). */
AMPK_COLD_OP
int ampk_run_par_dyn(const ampk_model *m, uint32_t total, ampk_par_task_fn fn, void *ctx) {
    if (total == 0u) return AMPK_OK;
#if !defined(__wasm__)
    if (m->par_run_dyn && m->pool && m->eff_threads > 1u && total > 1u) return m->par_run_dyn(m->pool, total, fn, ctx);
#endif
    return ampk_run_par(m, total, fn, ctx);
}

#define run_par ampk_run_par

/* Work-item count for a matrix of rows and layout (row groups of 4 for L1/F16/4r-QK, 8 for L2, else rows). */
AMPK_COLD_OP
static uint32_t matmul_items(const ampk_tier *tier, uint32_t rows, uint32_t layout, uint32_t dt) {
    if (layout == AMPK_LAYOUT_I4 || dt == AMPK_DT_F16 ||
        (layout == AMPK_LAYOUT_GGUF && dt == AMPK_DT_Q8_0 && tier->dot_q8_0_4r) ||
        (dt == AMPK_DT_Q4_K && tier->dot_q4_k_4r) || (dt == AMPK_DT_Q6_K && tier->dot_q6_k_4r)) {
        return (rows + 3u) / 4u;
    }
    if (layout == AMPK_LAYOUT_I8) return (rows + 7u) / 8u;
    return rows;
}

#if !defined(__wasm__)
/* Initialize matmul_ctx from validated op operands. */
AMPK_COLD_OP
static void matmul_init_ctx(const ampk_model *m, uint32_t fl, const uint32_t *v, uint32_t n, matmul_ctx *c) {
    c->m = m;
    view_ten(m, v[0], &c->wt);
    c->bias = NULL;
    if ((fl & AMPK_OPF_BIAS) != 0u) {
        ten_ref bt;
        view_ten(m, v[3], &bt);
        c->bias = (const float *)(const void *)bt.q;
    }
    c->v_in = v[1];
    c->v_out = v[2];
    c->n_rows = n;
    c->single_in = NULL;
    c->single_out = NULL;
    c->check_finite = 0;
}
#endif

/* Op 6: MATMUL (supports F32, F16, Q8_0, Q4_0, Q4_K, Q6_K across layouts 0..3, optional bias). */
AMPK_COLD_OP
int ampk_op_matmul(const ampk_model *m, uint32_t fl, const uint32_t *v, uint32_t n) {
    matmul_ctx c;
#if !defined(__wasm__)
    matmul_init_ctx(m, fl, v, n, &c);
#else
    c.m = m;
    view_ten(m, v[0], &c.wt);
    c.bias = NULL;
    if ((fl & AMPK_OPF_BIAS) != 0u) {
        ten_ref bt;
        view_ten(m, v[3], &bt);
        c.bias = (const float *)(const void *)bt.q;
    }
    c.v_in = v[1];
    c.v_out = v[2];
    c.n_rows = n;
    c.single_in = NULL;
    c.single_out = NULL;
    c.check_finite = 0;
#endif
    return run_par(m, matmul_items(m->tier, c.wt.rows, c.wt.layout, c.wt.dt), matmul_worker, &c);
}

#if !defined(__wasm__)
typedef struct {
    uint64_t base;
    uint64_t end;
    uint64_t voff;
    uint32_t bid;
    uint32_t stride;
    uint32_t row_bytes;
} buf_view_span;

/* Resolve exact static-region byte span of a validated buffer view over `n` rows; returns 0 on ambiguity. */
AMPK_COLD_OP
static int resolve_buf_view_span(const ampk_model *m, uint32_t vid, uint32_t n, buf_view_span *out) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS), nv = ampk_le32(m->plan_sec + AMPK_P_VIEWS);
    if (vid >= nv || n == 0u) return 0;
    const uint8_t *v = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * vid;
    uint32_t target = ampk_le32(v + AMPK_V_TARGET), mode = ampk_le32(v + AMPK_V_MODE);
    if ((target & AMPK_VIEW_TENSOR) != 0u || target >= ampk_le16(m->memplan_sec + AMPK_MP_BUFFERS)) return 0;
    uint32_t rows = (mode == AMPK_ROWS_N) ? n : ((mode == AMPK_ROWS_ONE && n == 1u) ? 1u :
                    ((mode == AMPK_ROWS_CONST && ampk_le32(v + AMPK_V_ROWS) >= n) ? ampk_le32(v + AMPK_V_ROWS) : 0u));
    uint64_t voff = ampk_le64(v + AMPK_V_OFFSET);
    uint32_t stride = ampk_le32(v + AMPK_V_STRIDE), rb = ampk_le32(v + AMPK_V_ROW_BYTES);
    if (rows == 0u || rb == 0u || (rows > 1u && stride == 0u)) return 0;
    const uint8_t *b = m->memplan_sec + AMPK_MEMPLAN_HEADER + 32ull * target;
    uint64_t boff = ampk_le64(b + AMPK_B_OFFSET), bsz = ampk_le64(b + AMPK_B_SIZE);
    uint64_t span = 0u, vend = 0u, base = 0u, end = 0u;
    if (!ampk_add48((uint64_t)(rows - 1u) * (uint64_t)stride, rb, &span) || !ampk_add48(voff, span, &vend) || vend > bsz ||
        !ampk_add48(boff, voff, &base) || !ampk_add48(base, span, &end)) return 0;
    out->base = base; out->end = end; out->voff = voff; out->bid = target; out->stride = stride; out->row_bytes = rb;
    return 1;
}

/* Conservative byte-disjointness predicate for two buffer views in Region 2. */
AMPK_COLD_OP
static int views_disjoint(const buf_view_span *a, const buf_view_span *b) {
    if (a->end <= b->base || b->end <= a->base) return 1;
    if (a->bid == b->bid && a->stride == b->stride && a->stride != 0u) {
        uint64_t ae = a->voff + a->row_bytes, be = b->voff + b->row_bytes;
        if (ae <= (uint64_t)a->stride && be <= (uint64_t)b->stride &&
            (ae <= b->voff || be <= a->voff)) {
            return 1;
        }
    }
    return 0;
}

typedef struct {
    matmul_ctx ops[3];
    uint32_t items[3];
    uint32_t count;
} matmul_fused_ctx;

/* Parallel worker spanning up to 3 independent consecutive MATMUL ops sharing one read-only input. */
AMPK_COLD_OP
static int matmul_fused_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    const matmul_fused_ctx *fc = (const matmul_fused_ctx *)p;
    uint32_t off = 0u;
    for (uint32_t k = 0u; k < fc->count; k++) {
        uint32_t it = fc->items[k];
        if (end > off && begin < off + it) {
            uint32_t lo = (begin > off) ? (begin - off) : 0u;
            uint32_t hi = (end < off + it) ? (end - off) : it;
            int rc = matmul_worker((void *)&fc->ops[k], tid, lo, hi);
            if (rc != AMPK_OK) return rc;
        }
        off += it;
    }
    return AMPK_OK;
}

/* Validate output buffer span for a candidate fused MATMUL op against input and prior outputs. */
AMPK_COLD_OP
static int matmul_check_out_span(const ampk_model *m, uint32_t vid, uint32_t n, uint32_t rows,
                                 const buf_view_span *in_sp, const buf_view_span *prev, uint32_t n_prev,
                                 buf_view_span *out_sp) {
    if (!resolve_buf_view_span(m, vid, n, out_sp) ||
        (uint64_t)out_sp->row_bytes < (uint64_t)rows * 4u ||
        !views_disjoint(in_sp, out_sp)) {
        return 0;
    }
    for (uint32_t p = 0u; p < n_prev; p++) {
        if (!views_disjoint(&prev[p], out_sp)) return 0;
    }
    return 1;
}

/* Peephole-fuse up to 3 consecutive independent MATMUL ops sharing exact input view v[1] (e.g. Q+K+V,
 * Gate+Up) into a single thread-pool dispatch when multi-threaded, failing closed on any overlap ambiguity. */
AMPK_COLD_OP
static int exec_matmul_step_fused(const ampk_model *m, const uint8_t *ops_base, uint32_t *idx_io,
                                  uint32_t fl0, const uint32_t *v0, uint32_t n) {
    matmul_fused_ctx fc;
    matmul_init_ctx(m, fl0, v0, n, &fc.ops[0]);
    fc.items[0] = matmul_items(m->tier, fc.ops[0].wt.rows, fc.ops[0].wt.layout, fc.ops[0].wt.dt);
    fc.count = 1u;
    uint32_t total = fc.items[0], idx = *idx_io;
    buf_view_span in_sp, out_sp[3];
    if (m->eff_threads > 1u && m->par_run && m->pool &&
        resolve_buf_view_span(m, v0[1], n, &in_sp) &&
        matmul_check_out_span(m, v0[2], n, fc.ops[0].wt.rows, &in_sp, NULL, 0u, &out_sp[0])) {
        for (uint32_t k = 1u; k < 3u && idx + k < m->step_op_count; k++) {
            const uint8_t *ok = ops_base + 64ull * (m->step_first_op + idx + k);
            if (ampk_le16(ok + AMPK_O_OPCODE) != AMPK_OP_MATMUL) break;
            uint32_t vk[4];
            for (uint32_t j = 0u; j < 4u; j++) vk[j] = ampk_le32(ok + AMPK_O_VIEWS + 4u * j);
            if (vk[1] != v0[1]) break;
            matmul_ctx *ck = &fc.ops[fc.count];
            matmul_init_ctx(m, ampk_le16(ok + AMPK_O_FLAGS), vk, n, ck);
            if (!matmul_check_out_span(m, vk[2], n, ck->wt.rows, &in_sp, out_sp, fc.count, &out_sp[fc.count])) break;
            uint32_t itk = matmul_items(m->tier, ck->wt.rows, ck->wt.layout, ck->wt.dt);
            if (itk > UINT32_MAX - total) break;
            fc.items[fc.count++] = itk;
            total += itk;
        }
    }
    if (fc.count > 1u) {
        *idx_io = idx + fc.count - 1u;
        return run_par(m, total, matmul_fused_worker, &fc);
    }
    return run_par(m, fc.items[0], matmul_worker, &fc.ops[0]);
}
#endif

/* Cold scalar SiLU/SwiGLU fallback sharing text_sigmoid_scalar. */
AMPK_COLD_OP
static int text_silu_swiglu_scalar_n(const float *gate, const float *up, float *dst, uint32_t count) {
    for (uint32_t k = 0u; k < count; k++) {
        float gv = gate[k];
        if (!ampk_is_finite(gv)) return AMPK_ERR_NONFINITE;
        float ys = gv * text_sigmoid_scalar(gv);
        if (up) {
            float uv = up[k];
            if (!ampk_is_finite(uv)) return AMPK_ERR_NONFINITE;
            ys = ys * uv;
        }
        dst[k] = ys;
    }
    return AMPK_OK;
}

/* Compact hot helper for 4-wide 0-ULP SiLU (up == NULL) and SwiGLU (up != NULL) rows. */
__attribute__((noinline))
static int exec_silu_swiglu_row(const float *gate, const float *up, float *dst, uint32_t n) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    const uint32x4_t abs_m = vdupq_n_u32(0x7FFFFFFFu);
    const uint32x4_t lim_g = vdupq_n_u32(0x42AE0000u), lim_u = vdupq_n_u32(0x7F800000u);
    for (; j + 4u <= n; j += 4u) {
        float32x4_t vg = vld1q_f32(gate + j);
        float32x4_t vu = up ? vld1q_f32(up + j) : vdupq_n_f32(1.0f);
        uint32x4_t bad = vcgeq_u32(vandq_u32(vreinterpretq_u32_f32(vg), abs_m), lim_g);
        if (up) bad = vorrq_u32(bad, vcgeq_u32(vandq_u32(vreinterpretq_u32_f32(vu), abs_m), lim_u));
        if (__builtin_expect(vmaxvq_u32(bad) != 0u, 0)) {
            int rc = text_silu_swiglu_scalar_n(gate + j, up ? (up + j) : NULL, dst + j, 4u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        float32x4_t ys = vmulq_f32(vg, ampk_sigmoid_f32x4_fast(vg));
        if (up) ys = vmulq_f32(ys, vu);
        vst1q_f32(dst + j, ys);
    }
#elif defined(__wasm_simd128__)
    const v128_t abs_m = wasm_i32x4_splat(0x7FFFFFFF);
    const v128_t lim_g = wasm_i32x4_splat(0x42AE0000), lim_u = wasm_i32x4_splat(0x7F800000);
    for (; j + 4u <= n; j += 4u) {
        v128_t vg = wasm_v128_load(gate + j);
        v128_t vu = up ? wasm_v128_load(up + j) : wasm_f32x4_splat(1.0f);
        v128_t bad = wasm_u32x4_ge(wasm_v128_and(vg, abs_m), lim_g);
        if (up) bad = wasm_v128_or(bad, wasm_u32x4_ge(wasm_v128_and(vu, abs_m), lim_u));
        if (__builtin_expect(wasm_v128_any_true(bad), 0)) {
            int rc = text_silu_swiglu_scalar_n(gate + j, up ? (up + j) : NULL, dst + j, 4u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        v128_t ys = wasm_f32x4_mul(vg, text_sigmoid_f32x4_fast(vg));
        if (up) ys = wasm_f32x4_mul(ys, vu);
        wasm_v128_store(dst + j, ys);
    }
#elif defined(AMPK_X64_SIMD)
    const ampk_vu32x4 abs_m = ampk_x64_splat_u32(0x7FFFFFFFu);
    const ampk_vu32x4 lim_g = ampk_x64_splat_u32(0x42AE0000u), lim_u = ampk_x64_splat_u32(0x7F800000u);
    for (; j + 4u <= n; j += 4u) {
        ampk_vf32x4 vg = ampk_x64_ld4(gate + j);
        ampk_vf32x4 vu = up ? ampk_x64_ld4(up + j) : ampk_x64_splat(1.0f);
        ampk_vu32x4 bad = (ampk_vu32x4)((ampk_x64_f2u(vg) & abs_m) >= lim_g);
        if (up) bad = bad | (ampk_vu32x4)((ampk_x64_f2u(vu) & abs_m) >= lim_u);
        if (__builtin_expect(ampk_x64_any_u4(bad) != 0u, 0)) {
            int rc = text_silu_swiglu_scalar_n(gate + j, up ? (up + j) : NULL, dst + j, 4u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        ampk_vf32x4 ys = vg * ampk_sigmoid_f32x4_fast(vg);
        if (up) ys = ys * vu;
        ampk_x64_st4(dst + j, ys);
    }
#endif
    if (j < n) return text_silu_swiglu_scalar_n(gate + j, up ? (up + j) : NULL, dst + j, n - j);
    return AMPK_OK;
}

/* Cold scalar GELU helper (variants 0=erf, 1=tanh, 2=quick) sharing text_exp_scalar & text_sigmoid_scalar. */
AMPK_COLD_OP
static int gelu_scalar_n(const float *x, float *dst, uint32_t count, uint32_t variant) {
    for (uint32_t k = 0u; k < count; k++) {
        float xv = x[k];
        if (!ampk_is_finite(xv)) return AMPK_ERR_NONFINITE;
        if (variant == 2u) {
            float arg = 1.702f * xv;
            if (!ampk_is_finite(arg)) return AMPK_ERR_NONFINITE;
            dst[k] = xv * text_sigmoid_scalar(arg);
            continue;
        }
        float tv;
        if (variant == 1u) {
            float inner = 0.7978845608f * (xv + 0.044715f * ((xv * xv) * xv));
            if (!ampk_is_finite(inner)) return AMPK_ERR_NONFINITE;
            uint32_t ui = ampk_f32_bits(inner);
            float ax = ampk_bits_f32(ui & 0x7FFFFFFFu);
            if (ax >= 9.0109138f) tv = (ui & 0x80000000u) ? -1.0f : 1.0f;
            else if (ax == 0.0f) tv = inner;
            else {
                float e2 = text_exp_scalar(-2.0f * ax);
                float r = (1.0f - e2) / (1.0f + e2);
                tv = (ui & 0x80000000u) ? -r : r;
            }
        } else {
            float arg = xv * 0.7071067811865475f;
            if (!ampk_is_finite(arg)) return AMPK_ERR_NONFINITE;
            uint32_t ua = ampk_f32_bits(arg);
            float ax = ampk_bits_f32(ua & 0x7FFFFFFFu);
            if (ax >= 4.0f) {
                tv = (ua & 0x80000000u) ? -1.0f : 1.0f;
            } else {
                float t = 1.0f / (1.0f + 0.3275911f * ax);
                float p = 1.061405429f;
                p = p * t - 1.453152027f; p = p * t + 1.421413741f;
                p = p * t - 0.284496736f; p = p * t + 0.254829592f;
                float y = 1.0f - (p * t) * text_exp_scalar(-(ax * ax));
                tv = (ua & 0x80000000u) ? -y : y;
            }
        }
        dst[k] = 0.5f * xv * (1.0f + tv);
    }
    return AMPK_OK;
}

/* 4-wide 0-ULP GELU variant 0 (erf, Whisper): handles saturated |arg| >= 4.0f inline, hot at -O2. */
__attribute__((noinline))
static int exec_gelu_erf_row(const float *x, float *dst, uint32_t n) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    const uint32x4_t abs_m = vdupq_n_u32(0x7FFFFFFFu), sgn_m = vdupq_n_u32(0x80000000u);
    const uint32x4_t inf_u = vdupq_n_u32(0x7F800000u), sat_u = vdupq_n_u32(0x40800000u);
    const float32x4_t one = vdupq_n_f32(1.0f), half = vdupq_n_f32(0.5f), zero = vdupq_n_f32(0.0f);
    for (; j + 4u <= n; j += 4u) {
        float32x4_t vx = vld1q_f32(x + j);
        float32x4_t arg = vmulq_n_f32(vx, 0.7071067811865475f);
        uint32x4_t ux = vandq_u32(vreinterpretq_u32_f32(vx), abs_m);
        uint32x4_t ua = vreinterpretq_u32_f32(arg), ax_u = vandq_u32(ua, abs_m);
        if (__builtin_expect(vmaxvq_u32(vorrq_u32(vcgeq_u32(ux, inf_u), vcgeq_u32(ax_u, inf_u))) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 0u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        uint32x4_t sat = vcgeq_u32(ax_u, sat_u);
        float32x4_t ax = vbslq_f32(sat, zero, vreinterpretq_f32_u32(ax_u));
        float32x4_t t = vdivq_f32(one, vaddq_f32(one, vmulq_n_f32(ax, 0.3275911f)));
        float32x4_t p = vsubq_f32(vmulq_f32(vdupq_n_f32(1.061405429f), t), vdupq_n_f32(1.453152027f));
        p = vaddq_f32(vmulq_f32(p, t), vdupq_n_f32(1.421413741f));
        p = vsubq_f32(vmulq_f32(p, t), vdupq_n_f32(0.284496736f));
        p = vaddq_f32(vmulq_f32(p, t), vdupq_n_f32(0.254829592f));
        float32x4_t e = text_exp_f32x4_fast(vnegq_f32(vmulq_f32(ax, ax)));
        float32x4_t y = vbslq_f32(sat, one, vsubq_f32(one, vmulq_f32(vmulq_f32(p, t), e)));
        float32x4_t erf_v = vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(y), vandq_u32(ua, sgn_m)));
        vst1q_f32(dst + j, vmulq_f32(vmulq_f32(half, vx), vaddq_f32(one, erf_v)));
    }
#elif defined(__wasm_simd128__)
    const v128_t abs_m = wasm_i32x4_splat(0x7FFFFFFF), sgn_m = wasm_i32x4_splat((int32_t)0x80000000u);
    const v128_t inf_u = wasm_i32x4_splat(0x7F800000), sat_u = wasm_i32x4_splat(0x40800000);
    const v128_t one = wasm_f32x4_splat(1.0f), half = wasm_f32x4_splat(0.5f), zero = wasm_f32x4_splat(0.0f);
    for (; j + 4u <= n; j += 4u) {
        v128_t vx = wasm_v128_load(x + j);
        v128_t arg = wasm_f32x4_mul(vx, wasm_f32x4_splat(0.7071067811865475f));
        v128_t ux = wasm_v128_and(vx, abs_m), ax_u = wasm_v128_and(arg, abs_m);
        if (__builtin_expect(wasm_v128_any_true(wasm_v128_or(wasm_u32x4_ge(ux, inf_u), wasm_u32x4_ge(ax_u, inf_u))), 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 0u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        v128_t sat = wasm_u32x4_ge(ax_u, sat_u);
        v128_t ax = wasm_v128_bitselect(zero, ax_u, sat);
        v128_t t = wasm_f32x4_div(one, wasm_f32x4_add(one, wasm_f32x4_mul(ax, wasm_f32x4_splat(0.3275911f))));
        v128_t p = wasm_f32x4_sub(wasm_f32x4_mul(wasm_f32x4_splat(1.061405429f), t), wasm_f32x4_splat(1.453152027f));
        p = wasm_f32x4_add(wasm_f32x4_mul(p, t), wasm_f32x4_splat(1.421413741f));
        p = wasm_f32x4_sub(wasm_f32x4_mul(p, t), wasm_f32x4_splat(0.284496736f));
        p = wasm_f32x4_add(wasm_f32x4_mul(p, t), wasm_f32x4_splat(0.254829592f));
        v128_t e = text_exp_f32x4_fast(wasm_f32x4_neg(wasm_f32x4_mul(ax, ax)));
        v128_t y = wasm_v128_bitselect(one, wasm_f32x4_sub(one, wasm_f32x4_mul(wasm_f32x4_mul(p, t), e)), sat);
        v128_t erf_v = wasm_v128_xor(y, wasm_v128_and(arg, sgn_m));
        wasm_v128_store(dst + j, wasm_f32x4_mul(wasm_f32x4_mul(half, vx), wasm_f32x4_add(one, erf_v)));
    }
#elif defined(AMPK_X64_SIMD)
    const ampk_vu32x4 abs_m = ampk_x64_splat_u32(0x7FFFFFFFu), sgn_m = ampk_x64_splat_u32(0x80000000u);
    const ampk_vu32x4 inf_u = ampk_x64_splat_u32(0x7F800000u), sat_u = ampk_x64_splat_u32(0x40800000u);
    const ampk_vf32x4 one = ampk_x64_splat(1.0f), half = ampk_x64_splat(0.5f), zero = ampk_x64_splat(0.0f);
    for (; j + 4u <= n; j += 4u) {
        ampk_vf32x4 vx = ampk_x64_ld4(x + j);
        ampk_vf32x4 arg = vx * ampk_x64_splat(0.7071067811865475f);
        ampk_vu32x4 ux = ampk_x64_f2u(vx) & abs_m;
        ampk_vu32x4 ua = ampk_x64_f2u(arg), ax_u = ua & abs_m;
        if (__builtin_expect(ampk_x64_any_u4((ampk_vu32x4)(ux >= inf_u) | (ampk_vu32x4)(ax_u >= inf_u)) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 0u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        ampk_vu32x4 sat = (ampk_vu32x4)(ax_u >= sat_u);
        ampk_vf32x4 ax = ampk_x64_bsl(sat, zero, ampk_x64_u2f(ax_u));
        ampk_vf32x4 t = one / (one + ax * ampk_x64_splat(0.3275911f));
        ampk_vf32x4 p = ampk_x64_splat(1.061405429f) * t - ampk_x64_splat(1.453152027f);
        p = p * t + ampk_x64_splat(1.421413741f);
        p = p * t - ampk_x64_splat(0.284496736f);
        p = p * t + ampk_x64_splat(0.254829592f);
        ampk_vf32x4 e = ampk_exp_f32x4_fast(-(ax * ax));
        ampk_vf32x4 y = ampk_x64_bsl(sat, one, one - (p * t) * e);
        ampk_vf32x4 erf_v = ampk_x64_u2f(ampk_x64_f2u(y) ^ (ua & sgn_m));
        ampk_x64_st4(dst + j, (half * vx) * (one + erf_v));
    }
#endif
    if (j < n) return gelu_scalar_n(x + j, dst + j, n - j, 0u);
    return AMPK_OK;
}

/* 4-wide 0-ULP GELU variant 1 (tanh, SigLIP): handles saturated |inner| >= 9.0109138f inline. */
AMPK_COLD_OP
static int exec_gelu_tanh_row(const float *x, float *dst, uint32_t n) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    const uint32x4_t abs_m = vdupq_n_u32(0x7FFFFFFFu), sgn_m = vdupq_n_u32(0x80000000u);
    const uint32x4_t inf_u = vdupq_n_u32(0x7F800000u);
    const float32x4_t one = vdupq_n_f32(1.0f), half = vdupq_n_f32(0.5f), zero = vdupq_n_f32(0.0f);
    const float32x4_t sat_lim = vdupq_n_f32(9.0109138f);
    for (; j + 4u <= n; j += 4u) {
        float32x4_t vx = vld1q_f32(x + j);
        float32x4_t x3 = vmulq_f32(vmulq_f32(vx, vx), vx);
        float32x4_t inner = vmulq_n_f32(vaddq_f32(vx, vmulq_n_f32(x3, 0.044715f)), 0.7978845608f);
        uint32x4_t ux = vandq_u32(vreinterpretq_u32_f32(vx), abs_m);
        uint32x4_t ui = vreinterpretq_u32_f32(inner), ax_u = vandq_u32(ui, abs_m);
        if (__builtin_expect(vmaxvq_u32(vorrq_u32(vcgeq_u32(ux, inf_u), vcgeq_u32(ax_u, inf_u))) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 1u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        float32x4_t ax = vreinterpretq_f32_u32(ax_u);
        uint32x4_t sat = vcgeq_f32(ax, sat_lim);
        float32x4_t e2 = text_exp_f32x4_fast(vmulq_n_f32(vbslq_f32(sat, zero, ax), -2.0f));
        float32x4_t r = vbslq_f32(sat, one, vdivq_f32(vsubq_f32(one, e2), vaddq_f32(one, e2)));
        float32x4_t tv = vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(r), vandq_u32(ui, sgn_m)));
        vst1q_f32(dst + j, vmulq_f32(vmulq_f32(half, vx), vaddq_f32(one, tv)));
    }
#elif defined(__wasm_simd128__)
    const v128_t abs_m = wasm_i32x4_splat(0x7FFFFFFF), sgn_m = wasm_i32x4_splat((int32_t)0x80000000u);
    const v128_t inf_u = wasm_i32x4_splat(0x7F800000);
    const v128_t one = wasm_f32x4_splat(1.0f), half = wasm_f32x4_splat(0.5f), zero = wasm_f32x4_splat(0.0f);
    const v128_t sat_lim = wasm_f32x4_splat(9.0109138f);
    for (; j + 4u <= n; j += 4u) {
        v128_t vx = wasm_v128_load(x + j);
        v128_t x3 = wasm_f32x4_mul(wasm_f32x4_mul(vx, vx), vx);
        v128_t inner = wasm_f32x4_mul(wasm_f32x4_add(vx, wasm_f32x4_mul(x3, wasm_f32x4_splat(0.044715f))),
                                      wasm_f32x4_splat(0.7978845608f));
        v128_t ux = wasm_v128_and(vx, abs_m), ax = wasm_v128_and(inner, abs_m);
        if (__builtin_expect(wasm_v128_any_true(wasm_v128_or(wasm_u32x4_ge(ux, inf_u), wasm_u32x4_ge(ax, inf_u))), 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 1u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        v128_t sat = wasm_f32x4_ge(ax, sat_lim);
        v128_t e2 = text_exp_f32x4_fast(wasm_f32x4_mul(wasm_v128_bitselect(zero, ax, sat), wasm_f32x4_splat(-2.0f)));
        v128_t r = wasm_v128_bitselect(one, wasm_f32x4_div(wasm_f32x4_sub(one, e2), wasm_f32x4_add(one, e2)), sat);
        v128_t tv = wasm_v128_xor(r, wasm_v128_and(inner, sgn_m));
        wasm_v128_store(dst + j, wasm_f32x4_mul(wasm_f32x4_mul(half, vx), wasm_f32x4_add(one, tv)));
    }
#elif defined(AMPK_X64_SIMD)
    const ampk_vu32x4 abs_m = ampk_x64_splat_u32(0x7FFFFFFFu), sgn_m = ampk_x64_splat_u32(0x80000000u);
    const ampk_vu32x4 inf_u = ampk_x64_splat_u32(0x7F800000u);
    const ampk_vf32x4 one = ampk_x64_splat(1.0f), half = ampk_x64_splat(0.5f), zero = ampk_x64_splat(0.0f);
    const ampk_vf32x4 sat_lim = ampk_x64_splat(9.0109138f);
    for (; j + 4u <= n; j += 4u) {
        ampk_vf32x4 vx = ampk_x64_ld4(x + j);
        ampk_vf32x4 x3 = (vx * vx) * vx;
        ampk_vf32x4 inner = ampk_x64_splat(0.7978845608f) * (vx + ampk_x64_splat(0.044715f) * x3);
        ampk_vu32x4 ux = ampk_x64_f2u(vx) & abs_m;
        ampk_vu32x4 ui = ampk_x64_f2u(inner), ax_u = ui & abs_m;
        if (__builtin_expect(ampk_x64_any_u4((ampk_vu32x4)(ux >= inf_u) | (ampk_vu32x4)(ax_u >= inf_u)) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 1u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        ampk_vf32x4 ax = ampk_x64_u2f(ax_u);
        ampk_vu32x4 sat = (ampk_vu32x4)(ax >= sat_lim);
        ampk_vf32x4 e2 = text_exp_f32x4_fast(ampk_x64_bsl(sat, zero, ax) * ampk_x64_splat(-2.0f));
        ampk_vf32x4 r = ampk_x64_bsl(sat, one, (one - e2) / (one + e2));
        ampk_vf32x4 tv = ampk_x64_u2f(ampk_x64_f2u(r) ^ (ui & sgn_m));
        ampk_x64_st4(dst + j, (half * vx) * (one + tv));
    }
#endif
    if (j < n) return gelu_scalar_n(x + j, dst + j, n - j, 1u);
    return AMPK_OK;
}

/* 4-wide 0-ULP GELU variant 2 (quick, CLIP). */
AMPK_COLD_OP
static int exec_gelu_quick_row(const float *x, float *dst, uint32_t n) {
    uint32_t j = 0u;
#if defined(__aarch64__)
    const uint32x4_t abs_m = vdupq_n_u32(0x7FFFFFFFu), lim = vdupq_n_u32(0x42AE0000u);
    for (; j + 4u <= n; j += 4u) {
        float32x4_t vx = vld1q_f32(x + j);
        float32x4_t arg = vmulq_n_f32(vx, 1.702f);
        if (__builtin_expect(vmaxvq_u32(vcgeq_u32(vandq_u32(vreinterpretq_u32_f32(arg), abs_m), lim)) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 2u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        vst1q_f32(dst + j, vmulq_f32(vx, text_sigmoid_f32x4_fast(arg)));
    }
#elif defined(__wasm_simd128__)
    const v128_t abs_m = wasm_i32x4_splat(0x7FFFFFFF), lim = wasm_i32x4_splat(0x42AE0000);
    for (; j + 4u <= n; j += 4u) {
        v128_t vx = wasm_v128_load(x + j);
        v128_t arg = wasm_f32x4_mul(vx, wasm_f32x4_splat(1.702f));
        if (__builtin_expect(wasm_v128_any_true(wasm_u32x4_ge(wasm_v128_and(arg, abs_m), lim)), 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 2u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        wasm_v128_store(dst + j, wasm_f32x4_mul(vx, text_sigmoid_f32x4_fast(arg)));
    }
#elif defined(AMPK_X64_SIMD)
    const ampk_vu32x4 abs_m = ampk_x64_splat_u32(0x7FFFFFFFu), lim = ampk_x64_splat_u32(0x42AE0000u);
    for (; j + 4u <= n; j += 4u) {
        ampk_vf32x4 vx = ampk_x64_ld4(x + j);
        ampk_vf32x4 arg = vx * ampk_x64_splat(1.702f);
        if (__builtin_expect(ampk_x64_any_u4((ampk_vu32x4)((ampk_x64_f2u(arg) & abs_m) >= lim)) != 0u, 0)) {
            int rc = gelu_scalar_n(x + j, dst + j, 4u, 2u);
            if (rc != AMPK_OK) return rc;
            continue;
        }
        ampk_x64_st4(dst + j, vx * text_sigmoid_f32x4_fast(arg));
    }
#endif
    if (j < n) return gelu_scalar_n(x + j, dst + j, n - j, 2u);
    return AMPK_OK;
}

/* Dispatch 4-wide 0-ULP GELU row evaluator across all three variants (0=erf, 1=tanh, 2=quick). */
static int exec_gelu_row(const float *x, float *dst, uint32_t n, uint32_t variant) {
    if (variant == 1u) return exec_gelu_tanh_row(x, dst, n);
    if (variant == 2u) return exec_gelu_quick_row(x, dst, n);
    return exec_gelu_erf_row(x, dst, n);
}

typedef struct { const ampk_model *m; const float *in; uint8_t *dst; uint32_t dim; int quant32; } swiglu_blk_ctx;

AMPK_COLD_OP
static int swiglu_blk_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const swiglu_blk_ctx *c = (const swiglu_blk_ctx *)p;
    uint32_t bsz = c->quant32 ? 32u : 256u;
    uint32_t obytes = c->quant32 ? AMPK_A8_32_BYTES : AMPK_A8_256_BYTES;
    for (uint32_t blk = begin; blk < end; blk++) {
        float tmp[256];
        int rc = exec_silu_swiglu_row(c->in + (uint64_t)bsz * blk, c->in + c->dim + (uint64_t)bsz * blk, tmp, bsz);
        if (rc != AMPK_OK) return rc;
        rc = text_quant_a8(c->m, tmp, bsz, c->dst + (uint64_t)blk * obytes, c->quant32);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

typedef struct { const ampk_model *m; uint32_t op, fl, v0, v1, v2, i0, i1, pos; const uint8_t *pe_q; uint32_t emb; } elem_ctx;

/* Parallel row worker for ADD, MUL, SILU, SWIGLU, GELU, and POS_EMBED (4-wide SIMD, 0-ULP bit-exact). */
AMPK_COLD_OP
static int elem_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const elem_ctx *c = (const elem_ctx *)p;
    const ampk_model *m = c->m;
    if (c->op == AMPK_OP_ADD || c->op == AMPK_OP_MUL) {
        for (uint32_t r = begin; r < end; r++) {
            const float *a = (const float *)(const void *)view_buf_row(m, c->v0, r);
            const float *b = (const float *)(const void *)view_buf_row(m, c->v1, r);
            float *d = (float *)(void *)view_buf_row(m, c->v2, r);
            if (c->op == AMPK_OP_ADD) text_add_row(a, b, d, c->i0);
            else text_mul_row(a, b, d, c->i0);
        }
        return AMPK_OK;
    }
    if (c->op == AMPK_OP_SILU || c->op == AMPK_OP_GELU) {
        for (uint32_t r = begin; r < end; r++) {
            const float *x = (const float *)(const void *)view_buf_row(m, c->v0, r);
            float *d = (float *)(void *)view_buf_row(m, c->v1, r);
            int rc = (c->op == AMPK_OP_SILU) ? exec_silu_swiglu_row(x, NULL, d, c->i0) : exec_gelu_row(x, d, c->i0, c->i1);
            if (rc != AMPK_OK) return rc;
        }
        return AMPK_OK;
    }
    if (c->op == AMPK_OP_SWIGLU) {
        int quant32 = (c->fl & AMPK_OPF_QUANT_A8_32) != 0u;
        int quant256 = (c->fl & AMPK_OPF_QUANT_A8_256) != 0u;
        for (uint32_t r = begin; r < end; r++) {
            const float *in = (const float *)(const void *)view_buf_row(m, c->v0, r);
            uint8_t *dst = view_buf_row(m, c->v1, r);
            int rc;
            if (!quant32 && !quant256) {
                rc = exec_silu_swiglu_row(in, in + c->i0, (float *)(void *)dst, c->i0);
            } else {
                swiglu_blk_ctx sc = {m, in, dst, c->i0, quant32};
                rc = swiglu_blk_worker(&sc, 0u, 0u, c->i0 / (quant32 ? 32u : 256u));
            }
            if (rc != AMPK_OK) return rc;
        }
        return AMPK_OK;
    }
    if (c->op == AMPK_OP_POS_EMBED) {
        for (uint32_t r = begin; r < end; r++) {
            const float *x = (const float *)(const void *)view_buf_row(m, c->v0, r);
            const float *pe = (const float *)(const void *)(c->pe_q + (uint64_t)(c->pos + r) * 4u * c->emb);
            float *d = (float *)(void *)view_buf_row(m, c->v2, r);
            text_add_row(x, pe, d, c->emb);
        }
        return AMPK_OK;
    }
    return AMPK_ERR_UNSUPPORTED;
}

/* Ops 7, 8, 9, 10, 11, 17: ADD, MUL, SILU, SWIGLU, GELU, POS_EMBED (parallelized across rows or
 * fused single-row SWIGLU quantization blocks when n == 1 and multi-threaded). */
AMPK_COLD_OP
int ampk_op_elem(const ampk_model *m, uint32_t op, uint32_t fl, const uint32_t *v,
                 uint32_t i0, uint32_t i1, uint32_t pos, uint32_t n) {
#if !defined(__wasm__)
    if (op == AMPK_OP_SWIGLU && n == 1u && m->eff_threads > 1u &&
        ((fl & (AMPK_OPF_QUANT_A8_32 | AMPK_OPF_QUANT_A8_256)) != 0u)) {
        int quant32 = (fl & AMPK_OPF_QUANT_A8_32) != 0u;
        uint32_t nb = i0 / (quant32 ? 32u : 256u);
        if (nb >= 2u * m->eff_threads) {
            swiglu_blk_ctx sc = {m, (const float *)(const void *)view_buf_row(m, v[0], 0u),
                                 view_buf_row(m, v[1], 0u), i0, quant32};
            return ampk_run_par(m, nb, swiglu_blk_worker, &sc);
        }
    }
#endif
    const uint8_t *pe_q = NULL;
    uint32_t emb = 0u;
    if (op == AMPK_OP_POS_EMBED) {
        ten_ref pt;
        view_ten(m, v[1], &pt);
        pe_q = pt.q;
        emb = ampk_meta32(&m->pi, AMPK_M_EMBED);
    }
    elem_ctx c = {m, op, fl, v[0], v[1], v[2], i0, i1, pos, pe_q, emb};
    return (n >= 2u) ? ampk_run_par(m, n, elem_worker, &c) : elem_worker(&c, 0u, 0u, n);
}

/* Rotate one head vector `src` of length `hd` into `dst` (may alias `src`) using RoPE mode
 * AMPK_ROPE_NORMAL (1: interleaved pairs) or AMPK_ROPE_NEOX (2: half-split). */
AMPK_COLD_OP
static void rope_head(const float *src, float *dst, const float *cos_r, const float *sin_r,
                      uint32_t hd, uint32_t mode) {
    ampk_rope_head_f32(src, dst, cos_r, sin_r, hd, mode);
}

typedef struct { const ampk_model *m; uint32_t v0; const uint8_t *ct_q, *st_q; uint32_t n_heads, hd, mode, pos; } rope_ctx;

AMPK_COLD_OP
static int rope_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const rope_ctx *c = (const rope_ctx *)p;
    uint32_t half = c->hd / 2u;
    for (uint32_t r = begin; r < end; r++) {
        float *row = (float *)(void *)view_buf_row(c->m, c->v0, r);
        const float *cr = (const float *)(const void *)(c->ct_q + (uint64_t)(c->pos + r) * 4u * half);
        const float *sr = (const float *)(const void *)(c->st_q + (uint64_t)(c->pos + r) * 4u * half);
        for (uint32_t h = 0; h < c->n_heads; h++) {
            rope_head(row + (uint64_t)h * c->hd, row + (uint64_t)h * c->hd, cr, sr, c->hd, c->mode);
        }
    }
    return AMPK_OK;
}

/* Op 18: ROPE (in-place over n_heads heads of head_dim, parallelized when n >= 4). */
AMPK_COLD_OP
static int exec_rope(const ampk_model *m, const uint32_t *v, uint32_t n_heads, uint32_t mode,
                     uint32_t pos, uint32_t n) {
    ten_ref ct, st;
    view_ten(m, v[1], &ct);
    view_ten(m, v[2], &st);
    rope_ctx c = {m, v[0], ct.q, st.q, n_heads, ampk_meta32(&m->pi, AMPK_M_HEAD_DIM), mode, pos};
    return (n >= 4u) ? ampk_run_par(m, n, rope_worker, &c) : rope_worker(&c, 0u, 0u, n);
}

/* Write one KV head row `src` (length hd) into Region 3 or ENCODER_KV at `dst` in F16 or Q8_0
 * (Section 5.7 check point 4). Note on error-path partial writes: when kv_fmt == AMPK_DT_F16
 * encounters a non-finite or overflow element, ampk_store_f16_row may have written valid prefix
 * elements/4-lane blocks to the uncommitted row at `dst` before returning AMPK_ERR_NONFINITE;
 * this is unobservable because STEP poisons the model with committed_pos unchanged (Section 7.2)
 * and Whisper audio_encode invalidates encoder_kv via fail_audio_encode_reset. */
AMPK_COLD_OP
int ampk_store_kv_row(const ampk_model *m, const float *src, uint8_t *dst, uint32_t hd, uint32_t kv_fmt) {
    if (kv_fmt == AMPK_DT_F16) {
        return ampk_store_f16_row(src, dst, hd);
    }
    for (uint32_t j = 0; j < hd; j++) {
        if (!ampk_is_finite(src[j])) return AMPK_ERR_NONFINITE;
    }
    uint8_t a8[8u * AMPK_A8_32_BYTES]; /* hd <= 256 => at most 8 blocks */
    int rc = m->tier->quant_a8_32(src, hd, a8);
    if (rc != AMPK_OK) return rc;
    uint32_t nb = hd / 32u;
    for (uint32_t b = 0; b < nb; b++) {
        const uint8_t *ab = a8 + (uint64_t)b * AMPK_A8_32_BYTES;
        uint8_t *qb = dst + (uint64_t)b * AMPK_Q8_0_BYTES;
        qb[0] = ab[0];
        qb[1] = ab[1];
        AMPK_MEMCPY(qb + 2u, ab + 4u, 32u);
    }
    return AMPK_OK;
}

typedef struct { const ampk_model *m; uint32_t v0, v1; const uint8_t *ct_q, *st_q; uint8_t *k_layer, *v_layer; uint32_t kvh, hd, kv_fmt; int fused; uint32_t rope_mode, pos; } kv_write_ctx;

AMPK_COLD_OP
static int kv_write_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const kv_write_ctx *c = (const kv_write_ctx *)p;
    const ampk_model *m = c->m;
    for (uint32_t r = begin; r < end; r++) {
        const float *krow = (const float *)(const void *)view_buf_row(m, c->v0, r);
        const float *vrow = (const float *)(const void *)view_buf_row(m, c->v1, r);
        const float *cr = c->fused ? (const float *)(const void *)(c->ct_q + (uint64_t)(c->pos + r) * 4u * (c->hd / 2u)) : NULL;
        const float *sr = c->fused ? (const float *)(const void *)(c->st_q + (uint64_t)(c->pos + r) * 4u * (c->hd / 2u)) : NULL;
        for (uint32_t h = 0; h < c->kvh; h++) {
            const float *kp = krow + (uint64_t)h * c->hd;
            float krot[256];
            if (c->fused) {
                rope_head(kp, krot, cr, sr, c->hd, c->rope_mode);
                kp = krot;
            }
            uint64_t off = (uint64_t)h * m->lay.kv_head_stride + (uint64_t)(c->pos + r) * m->lay.kv_row_bytes;
            int rc = ampk_store_kv_row(m, kp, c->k_layer + off, c->hd, c->kv_fmt);
            if (rc != AMPK_OK) return rc;
            rc = ampk_store_kv_row(m, vrow + (uint64_t)h * c->hd, c->v_layer + off, c->hd, c->kv_fmt);
            if (rc != AMPK_OK) return rc;
        }
    }
    return AMPK_OK;
}

/* Op 19: KV_WRITE into Region 3 at (layer, K/V, kv_head, pos + r), with optional fused RoPE on K. */
AMPK_COLD_OP
static int exec_kv_write(const ampk_model *m, uint32_t fl, const uint32_t *v, uint32_t layer,
                         uint32_t pos, uint32_t n) {
    int fused = (fl & AMPK_OPF_FUSED_ROPE) != 0u;
    ten_ref ct = {0, 0, 0, 0, NULL, NULL}, st = {0, 0, 0, 0, NULL, NULL};
    if (fused) {
        view_ten(m, v[2], &ct);
        view_ten(m, v[3], &st);
    }
    uint8_t *k_layer = m->r3_kv + (uint64_t)layer * m->lay.kv_layer_stride;
    kv_write_ctx c = {m, v[0], v[1], ct.q, st.q, k_layer, k_layer + m->lay.kv_side_stride,
                      ampk_meta32(&m->pi, AMPK_M_KV_HEADS), ampk_meta32(&m->pi, AMPK_M_HEAD_DIM),
                      ampk_meta32(&m->pi, AMPK_M_KV_FORMAT), fused, ampk_meta32(&m->pi, AMPK_M_ROPE_MODE), pos};
    return (n >= 4u) ? ampk_run_par(m, n, kv_write_worker, &c) : kv_write_worker(&c, 0u, 0u, n);
}

typedef struct { const ampk_model *m; const uint8_t *kv_base; uint64_t layer_stride, side_stride, head_stride, row_bytes; uint32_t v_q, v_out, layer, pos, n; int is_causal, by_qhead; uint32_t vis_fixed; float scale; } attn_ctx;

/* Vectorized 0-ULP multi-head P*V accumulation for F16 KV row: ot[ci*64 + d] += ej[ci] * f32(vp[d])
 * (loads & converts vp ONCE across up to 4 GQA query heads, zero FMA). */
__attribute__((noinline))
static void attn_acc_v_f16_qc(float *ot, const uint8_t *vp, const float *ej, uint32_t qc, uint32_t dlen) {
#if defined(__aarch64__)
    uint32_t d = 0u;
    for (; d + 8u <= dlen; d += 8u) {
        uint16_t tmp[8];
        AMPK_MEMCPY(tmp, vp + 2u * d, 16);
        uint16x8_t h8 = vld1q_u16(tmp);
        float32x4_t v0 = vcvt_f32_f16(vreinterpret_f16_u16(vget_low_u16(h8)));
        float32x4_t v1 = vcvt_high_f32_f16(vreinterpretq_f16_u16(h8));
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t ci = 0u; ci < qc; ci++) {
            float *oc = ot + (size_t)ci * 64u + d;
            float e = ej[ci];
            vst1q_f32(oc,      vaddq_f32(vld1q_f32(oc),      vmulq_n_f32(v0, e)));
            vst1q_f32(oc + 4u, vaddq_f32(vld1q_f32(oc + 4u), vmulq_n_f32(v1, e)));
        }
    }
    for (; d < dlen; d++) {
        float vd = ampk_neon_f16_to_f32(ampk_load_u16(vp + 2u * d));
        for (uint32_t ci = 0u; ci < qc; ci++) ot[(size_t)ci * 64u + d] = ot[(size_t)ci * 64u + d] + ej[ci] * vd;
    }
#elif defined(__wasm_simd128__)
    uint32_t d = 0u;
    for (; d + 8u <= dlen; d += 8u) {
        v128_t v0, v1;
        f16x8_widen_wasm(vp + 2u * d, &v0, &v1);
        for (uint32_t ci = 0u; ci < qc; ci++) {
            float *oc = ot + (size_t)ci * 64u + d;
            v128_t vej = wasm_f32x4_splat(ej[ci]);
            wasm_v128_store(oc,      wasm_f32x4_add(wasm_v128_load(oc),      wasm_f32x4_mul(vej, v0)));
            wasm_v128_store(oc + 4u, wasm_f32x4_add(wasm_v128_load(oc + 4u), wasm_f32x4_mul(vej, v1)));
        }
    }
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (; d < dlen; d++) {
        float vd = text_f16_to_f32(ampk_load_u16(vp + 2u * d));
        for (uint32_t ci = 0u; ci < qc; ci++) ot[(size_t)ci * 64u + d] = ot[(size_t)ci * 64u + d] + ej[ci] * vd;
    }
#elif defined(AMPK_X64_SIMD)
    uint32_t d = 0u;
    for (; d + 8u <= dlen; d += 8u) {
        ampk_vf32x4 v0 = ampk_x64_f16x4_to_f32x4(vp + 2u * d);
        ampk_vf32x4 v1 = ampk_x64_f16x4_to_f32x4(vp + 2u * (d + 4u));
        for (uint32_t ci = 0u; ci < qc; ci++) {
            float *oc = ot + (size_t)ci * 64u + d;
            ampk_vf32x4 vej = ampk_x64_splat(ej[ci]);
            ampk_x64_st4(oc,      ampk_x64_ld4(oc)      + vej * v0);
            ampk_x64_st4(oc + 4u, ampk_x64_ld4(oc + 4u) + vej * v1);
        }
    }
    for (; d < dlen; d++) {
        float vd = text_f16_to_f32(ampk_load_u16(vp + 2u * d));
        for (uint32_t ci = 0u; ci < qc; ci++) ot[(size_t)ci * 64u + d] = ot[(size_t)ci * 64u + d] + ej[ci] * vd;
    }
#else
    for (uint32_t d = 0u; d < dlen; d++) {
        float vd = text_f16_to_f32(ampk_load_u16(vp + 2u * d));
        for (uint32_t ci = 0u; ci < qc; ci++) ot[(size_t)ci * 64u + d] = ot[(size_t)ci * 64u + d] + ej[ci] * vd;
    }
#endif
}

#if defined(__aarch64__)
/* Accumulate 16 signed int8 values scaled by dv then ej[ci] across qc GQA heads (0-ULP, zero FMA). */
static inline void attn_acc_v_q8_16_qc_neon(float *ot, uint32_t off, const uint8_t *qp,
                                            float dv, const float *ej, uint32_t qc) {
    int8x16_t q16 = vld1q_s8((const int8_t *)qp);
    int16x8_t lo16 = vmovl_s8(vget_low_s8(q16));
    int16x8_t hi16 = vmovl_s8(vget_high_s8(q16));
    float32x4_t vd0 = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(lo16))), dv);
    float32x4_t vd1 = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_high_s16(lo16))), dv);
    float32x4_t vd2 = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_low_s16(hi16))), dv);
    float32x4_t vd3 = vmulq_n_f32(vcvtq_f32_s32(vmovl_s16(vget_high_s16(hi16))), dv);
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
    for (uint32_t ci = 0u; ci < qc; ci++) {
        float *oh = ot + (size_t)ci * 64u + off;
        float e = ej[ci];
        vst1q_f32(oh + 0u,  vaddq_f32(vld1q_f32(oh + 0u),  vmulq_n_f32(vd0, e)));
        vst1q_f32(oh + 4u,  vaddq_f32(vld1q_f32(oh + 4u),  vmulq_n_f32(vd1, e)));
        vst1q_f32(oh + 8u,  vaddq_f32(vld1q_f32(oh + 8u),  vmulq_n_f32(vd2, e)));
        vst1q_f32(oh + 12u, vaddq_f32(vld1q_f32(oh + 12u), vmulq_n_f32(vd3, e)));
    }
}
#elif defined(__wasm_simd128__)
/* Accumulate 16 signed int8 values scaled by vdv then ej[ci] across qc GQA heads (0-ULP, zero FMA). */
static inline void attn_acc_v_q8_16_qc_wasm(float *ot, uint32_t off, const uint8_t *qp,
                                            v128_t vdv, const float *ej, uint32_t qc) {
    v128_t q16 = wasm_v128_load(qp);
    v128_t lo16 = wasm_i16x8_extend_low_i8x16(q16);
    v128_t hi16 = wasm_i16x8_extend_high_i8x16(q16);
    v128_t vd0 = wasm_f32x4_mul(vdv, wasm_f32x4_convert_i32x4(wasm_i32x4_extend_low_i16x8(lo16)));
    v128_t vd1 = wasm_f32x4_mul(vdv, wasm_f32x4_convert_i32x4(wasm_i32x4_extend_high_i16x8(lo16)));
    v128_t vd2 = wasm_f32x4_mul(vdv, wasm_f32x4_convert_i32x4(wasm_i32x4_extend_low_i16x8(hi16)));
    v128_t vd3 = wasm_f32x4_mul(vdv, wasm_f32x4_convert_i32x4(wasm_i32x4_extend_high_i16x8(hi16)));
    for (uint32_t ci = 0u; ci < qc; ci++) {
        float *oh = ot + (size_t)ci * 64u + off;
        v128_t vej = wasm_f32x4_splat(ej[ci]);
        wasm_v128_store(oh + 0u,  wasm_f32x4_add(wasm_v128_load(oh + 0u),  wasm_f32x4_mul(vej, vd0)));
        wasm_v128_store(oh + 4u,  wasm_f32x4_add(wasm_v128_load(oh + 4u),  wasm_f32x4_mul(vej, vd1)));
        wasm_v128_store(oh + 8u,  wasm_f32x4_add(wasm_v128_load(oh + 8u),  wasm_f32x4_mul(vej, vd2)));
        wasm_v128_store(oh + 12u, wasm_f32x4_add(wasm_v128_load(oh + 12u), wasm_f32x4_mul(vej, vd3)));
    }
}
#endif

/* Vectorized 0-ULP multi-head P*V accumulation for Q8_0 KV row: vd = dv * (float)q ONCE per block,
 * then ot[ci*64 + d] += ej[ci] * vd (zero FMA, zero reassociation of ej * dv). */
__attribute__((noinline))
static void attn_acc_v_q8_0_qc(float *ot, const uint8_t *vp, const float *ej, uint32_t qc, uint32_t nb) {
#if defined(__aarch64__)
    for (uint32_t b = 0u; b < nb; b++) {
        const uint8_t *vb = vp + (uint64_t)b * AMPK_Q8_0_BYTES;
        float dv = ampk_neon_f16_to_f32(ampk_load_u16(vb));
#if defined(__clang__)
#pragma clang loop unroll(disable)
#endif
        for (uint32_t h = 0u; h < 2u; h++) {
            attn_acc_v_q8_16_qc_neon(ot, 32u * b + h * 16u, vb + 2u + h * 16u, dv, ej, qc);
        }
    }
#elif defined(__wasm_simd128__)
    for (uint32_t b = 0u; b < nb; b++) {
        const uint8_t *vb = vp + (uint64_t)b * AMPK_Q8_0_BYTES;
        v128_t vdv = wasm_f32x4_splat(text_f16_to_f32(ampk_load_u16(vb)));
        attn_acc_v_q8_16_qc_wasm(ot, 32u * b,       vb + 2u,  vdv, ej, qc);
        attn_acc_v_q8_16_qc_wasm(ot, 32u * b + 16u, vb + 18u, vdv, ej, qc);
    }
#else
    for (uint32_t b = 0u; b < nb; b++) {
        const uint8_t *vb = vp + (uint64_t)b * AMPK_Q8_0_BYTES;
        float dv = text_f16_to_f32(ampk_load_u16(vb));
        for (uint32_t k = 0u; k < 32u; k++) {
            float vd = dv * (float)(int8_t)vb[2u + k];
            for (uint32_t ci = 0u; ci < qc; ci++) {
                float *dst = ot + (size_t)ci * 64u + 32u * b + k;
                *dst = *dst + ej[ci] * vd;
            }
        }
    }
#endif
}

/* Causal or cross-attention work items over packed F16/Q8_0 KV storage (Section 5.6):
 * item = row * kv_heads + kvh (or row * heads + qh when n * kvh < eff_threads). Hot inner kernels
 * (text_dot_f16_f32, ampk_dot_f16_f32_mt, ampk_expdiff_row_f32, attn_acc_v_f16_qc, attn_acc_v_q8_0_qc)
 * run full -O2 and load each K/V row ONCE across up to 4 GQA query heads sharing a KV head. */
AMPK_COLD_OP
static int attn_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    const attn_ctx *c = (const attn_ctx *)p;
    const ampk_model *m = c->m;
    const ampk_tier *tier = m->tier;
    uint32_t heads = ampk_meta32(&m->pi, AMPK_M_HEADS);
    uint32_t kvh = ampk_meta32(&m->pi, AMPK_M_KV_HEADS);
    uint32_t hd = ampk_meta32(&m->pi, AMPK_M_HEAD_DIM);
    uint32_t kv_fmt = ampk_meta32(&m->pi, AMPK_M_KV_FORMAT);
    uint32_t qpk = heads / kvh;
    uint32_t nb = hd / 32u;
    uint8_t *scr = m->r4_scratch + (uint64_t)tid * m->lay.per_thread_scratch;
    float *scores = (float *)(void *)scr;                           /* up to 4 * 64 floats used per chunk */
    float *O_arr = scores + (uint64_t)qpk * 64u + 2u * qpk;         /* up to 4 * hd floats used per chunk */
    const uint8_t *k_layer = c->kv_base + (uint64_t)c->layer * c->layer_stride;
    const uint8_t *v_layer = k_layer + c->side_stride;

    for (uint32_t item = begin; item < end; item++) {
#if defined(__wasm__)
        uint32_t row = item / kvh;
        uint32_t kh = item % kvh;
        uint32_t qi_start = 0u, qi_end = qpk;
#else
        uint32_t row = c->by_qhead ? (item / heads) : (item / kvh);
        uint32_t kh = c->by_qhead ? ((item % heads) / qpk) : (item % kvh);
        uint32_t qi_start = c->by_qhead ? (item % qpk) : 0u;
        uint32_t qi_end = c->by_qhead ? (qi_start + 1u) : qpk;
#endif
        uint32_t vis = c->is_causal ? (c->pos + row + 1u) : c->vis_fixed;
        const float *q_row = (const float *)(const void *)view_buf_row(m, c->v_q, row);
        float *out_row = (float *)(void *)view_buf_row(m, c->v_out, row);
        const uint8_t *k_head = k_layer + (uint64_t)kh * c->head_stride;
        const uint8_t *v_head = v_layer + (uint64_t)kh * c->head_stride;

        for (uint32_t qi0 = qi_start; qi0 < qi_end; qi0 += 4u) {
            uint32_t qc = (qi_end - qi0 < 4u) ? (qi_end - qi0) : 4u;
            uint32_t d_step = (qc == 1u) ? hd : 64u;
            uint8_t q_a8[4u][8u * AMPK_A8_32_BYTES]; /* 1,152 B bounded stack for up to 4 GQA heads */
            const float *q_ptrs[4];
            float M[4] = {0.0f, 0.0f, 0.0f, 0.0f}, L[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            /* Within a <=4-head GQA chunk, Q8_0 query quantization (AMPK_ERR_RANGE / AMPK_ERR_NONFINITE)
             * runs for all qc heads before per-tile K/V scoring; both failure codes are permitted by
             * Section 5.7 (bit identity is a property of successful calls). */
            for (uint32_t ci = 0u; ci < qc; ci++) {
                q_ptrs[ci] = q_row + (uint64_t)(kh * qpk + qi0 + ci) * hd;
                if (kv_fmt == AMPK_DT_Q8_0) {
                    int rc = tier->quant_a8_32(q_ptrs[ci], hd, q_a8[ci]);
                    if (rc != AMPK_OK) return rc;
                }
            }
            for (uint32_t t0 = 0u; t0 < vis; t0 += 64u) {
                uint32_t tlen = (vis - t0 < 64u) ? (vis - t0) : 64u;
                float m_t[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                for (uint32_t j = 0u; j < tlen; j++) {
                    const uint8_t *kp = k_head + (uint64_t)(t0 + j) * c->row_bytes;
                    float dots[4];
                    if (kv_fmt == AMPK_DT_F16) {
                        if (qc == 1u) dots[0] = text_dot_f16_f32(kp, q_ptrs[0], hd);
                        else ampk_dot_f16_f32_mt(kp, q_ptrs, qc, hd, dots);
                    } else {
                        for (uint32_t ci = 0u; ci < qc; ci++) dots[ci] = tier->dot_q8_0(kp, q_a8[ci], nb);
                    }
                    for (uint32_t ci = 0u; ci < qc; ci++) {
                        float sj = dots[ci] * c->scale;
                        if (!ampk_is_finite(sj)) return AMPK_ERR_NONFINITE;
                        scores[(size_t)ci * 64u + j] = sj;
                        m_t[ci] = (j == 0u) ? sj : ampk_fmax(m_t[ci], sj);
                    }
                }
                float a_sc[4], b_sc[4];
                for (uint32_t ci = 0u; ci < qc; ci++) {
                    float *sc = scores + (size_t)ci * 64u;
                    ampk_expdiff_row_f32(sc, m_t[ci], tlen);
                    float l_t = text_sum_f32(sc, tlen);
                    if (t0 == 0u) {
                        M[ci] = m_t[ci];
                        L[ci] = l_t;
                    } else {
                        float m_new = ampk_fmax(M[ci], m_t[ci]);
                        a_sc[ci] = text_expdiff_scalar(M[ci], m_new);
                        b_sc[ci] = text_expdiff_scalar(m_t[ci], m_new);
                        L[ci] = L[ci] * a_sc[ci] + l_t * b_sc[ci];
                        M[ci] = m_new;
                    }
                }
                float ot[256]; /* 1,024 B bounded stack: [1][hd] when qc==1, [qc][64] chunks when qc>1 */
#if !defined(__wasm__)
                if (m->record_sp && m->pool && tid > 0u && item == begin && qi0 == qi_start && t0 == 0u) {
                    m->record_sp(m->pool, tid, (uintptr_t)&ot[0]);
                }
#endif
                for (uint32_t d0 = 0u; d0 < hd; d0 += d_step) {
                    uint32_t dlen = (hd - d0 < d_step) ? (hd - d0) : d_step;
                    uint32_t zlen = (qc == 1u) ? dlen : (qc * 64u);
                    AMPK_MEMSET(ot, 0, (size_t)zlen * sizeof(float));
                    for (uint32_t j = 0u; j < tlen; j++) {
                        float ej4[4];
                        for (uint32_t ci = 0u; ci < qc; ci++) ej4[ci] = scores[(size_t)ci * 64u + j];
                        const uint8_t *vp = v_head + (uint64_t)(t0 + j) * c->row_bytes;
                        if (kv_fmt == AMPK_DT_F16) attn_acc_v_f16_qc(ot, vp + 2u * d0, ej4, qc, dlen);
                        else attn_acc_v_q8_0_qc(ot, vp + (uint64_t)(d0 / 32u) * AMPK_Q8_0_BYTES, ej4, qc, dlen / 32u);
                    }
                    for (uint32_t ci = 0u; ci < qc; ci++) {
                        float *O = O_arr + (size_t)ci * hd + d0;
                        const float *oc = ot + (size_t)ci * 64u;
                        if (t0 == 0u) AMPK_MEMCPY(O, oc, (size_t)dlen * sizeof(float));
                        else text_attn_rescale_row(O, oc, a_sc[ci], b_sc[ci], dlen);
                    }
                }
            }
            for (uint32_t ci = 0u; ci < qc; ci++) {
                uint32_t qh = kh * qpk + qi0 + ci;
                text_div_scalar_row(O_arr + (size_t)ci * hd, L[ci], out_row + (uint64_t)qh * hd, hd);
            }
        }
    }
    return AMPK_OK;
}

/* Shared KV-backed attention dispatcher for causal ATTN (Region 3) and CROSS_ATTN (ENCODER_KV). */
AMPK_COLD_OP
int ampk_op_kv_attn(const ampk_model *m, const uint32_t *v, const uint8_t *kv_base,
                    uint64_t layer_stride, uint64_t side_stride, uint64_t head_stride, uint64_t row_bytes,
                    uint32_t layer, float scale, uint32_t pos, uint32_t n, int is_causal, uint32_t vis_fixed) {
    attn_ctx c;
    c.m = m;
    c.kv_base = kv_base;
    c.layer_stride = layer_stride;
    c.side_stride = side_stride;
    c.head_stride = head_stride;
    c.row_bytes = row_bytes;
    c.v_q = v[0];
    c.v_out = v[1];
    c.layer = layer;
    c.pos = pos;
    c.n = n;
    c.is_causal = is_causal;
    c.vis_fixed = vis_fixed;
    c.scale = scale;
    uint32_t kvh = ampk_meta32(&m->pi, AMPK_M_KV_HEADS);
#if defined(__wasm__)
    c.by_qhead = 0;
    return attn_worker(&c, 0u, 0u, n * kvh);
#else
    uint32_t heads = ampk_meta32(&m->pi, AMPK_M_HEADS);
    int by_qh = (m->eff_threads > 1u && n * kvh < m->eff_threads && heads > kvh);
    c.by_qhead = by_qh;
    uint32_t total = by_qh ? (n * heads) : (n * kvh);
    return (is_causal && n >= 4u) ? ampk_run_par_dyn(m, total, attn_worker, &c)
                                  : run_par(m, total, attn_worker, &c);
#endif
}

/* Op 20: causal ATTN over Region 3. */
static int exec_attn(const ampk_model *m, const uint32_t *v, uint32_t layer, float scale, uint32_t pos, uint32_t n) {
    return ampk_op_kv_attn(m, v, m->r3_kv, m->lay.kv_layer_stride, m->lay.kv_side_stride,
                           m->lay.kv_head_stride, m->lay.kv_row_bytes, layer, scale, pos, n, 1, 0u);
}

/* Op 21: LOGITS (projects ONLY row n - 1 into LOGITS_OUT and checks every logit finite). */
AMPK_COLD_OP
static int exec_logits(const ampk_model *m, const uint32_t *v, uint32_t n) {
    matmul_ctx c;
    c.m = m;
    view_ten(m, v[1], &c.wt);
    const uint8_t *last_row = view_buf_row(m, v[0], n - 1u);
    const uint8_t *in_p = last_row;
    if (c.wt.dt == AMPK_DT_Q4_0 || c.wt.dt == AMPK_DT_Q8_0 ||
        c.wt.dt == AMPK_DT_Q4_K || c.wt.dt == AMPK_DT_Q6_K) {
        int q32 = (c.wt.dt == AMPK_DT_Q4_0 || c.wt.dt == AMPK_DT_Q8_0);
        int rc = text_quant_a8(m, (const float *)(const void *)last_row, c.wt.d0, m->r4_scratch, q32);
        if (rc != AMPK_OK) return rc;
        in_p = m->r4_scratch;
    }
    c.bias = NULL;
    c.v_in = 0u;
    c.v_out = 0u;
    c.n_rows = 1u;
    c.single_in = in_p;
    c.single_out = (float *)(void *)m->role_ptr[AMPK_ROLE_LOGITS_OUT];
    c.check_finite = 1;
    return run_par(m, matmul_items(m->tier, c.wt.rows, c.wt.layout, c.wt.dt), matmul_worker, &c);
}

/* Execute the STEP program for `n` tokens at `pos`. When `run_terminal == 0` (non-final prefill
 * chunk, Section 7.2), terminal LOGITS / LOGIT_RULES ops are skipped. */
AMPK_COLD_OP
int ampk_exec_step(ampk_model *m, uint32_t pos, uint32_t n, int run_terminal) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS);
    uint32_t nv = ampk_le32(m->plan_sec + AMPK_P_VIEWS);
    const uint8_t *ops_base = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * nv;
    for (uint32_t idx = 0; idx < m->step_op_count; idx++) {
        const uint8_t *o = ops_base + 64ull * (m->step_first_op + idx);
        uint32_t op = ampk_le16(o + AMPK_O_OPCODE);
        uint32_t fl = ampk_le16(o + AMPK_O_FLAGS);
        uint32_t v[6];
        for (uint32_t k = 0; k < 6u; k++) v[k] = ampk_le32(o + AMPK_O_VIEWS + 4u * k);
        uint32_t i0 = ampk_le32(o + AMPK_O_INTS);
        uint32_t i1 = ampk_le32(o + AMPK_O_INTS + 4u);
        float f0 = ampk_bits_f32(ampk_le32(o + AMPK_O_F32));
        int rc = AMPK_OK;
        switch (op) {
            case AMPK_OP_EMBED: rc = exec_embed(m, v, n); break;
            case AMPK_OP_RMSNORM:
            case AMPK_OP_LAYERNORM: rc = ampk_op_norm(m, op, fl, v, i0, f0, n); break;
            case AMPK_OP_HEAD_RMSNORM: rc = exec_head_rmsnorm(m, v, i0, f0, n); break;
            case AMPK_OP_QUANT_A8: rc = ampk_op_quant_a8(m, fl, v, i0, n); break;
#if !defined(__wasm__)
            case AMPK_OP_MATMUL: rc = exec_matmul_step_fused(m, ops_base, &idx, fl, v, n); break;
#else
            case AMPK_OP_MATMUL: rc = ampk_op_matmul(m, fl, v, n); break;
#endif
            case AMPK_OP_ADD:
            case AMPK_OP_MUL:
            case AMPK_OP_SILU:
            case AMPK_OP_SWIGLU:
            case AMPK_OP_GELU:
            case AMPK_OP_POS_EMBED: rc = ampk_op_elem(m, op, fl, v, i0, i1, pos, n); break;
            case AMPK_OP_ROPE: rc = exec_rope(m, v, i0, i1, pos, n); break;
            case AMPK_OP_KV_WRITE: rc = exec_kv_write(m, fl, v, i0, pos, n); break;
            case AMPK_OP_ATTN: rc = exec_attn(m, v, i0, f0, pos, n); break;
            case AMPK_OP_CROSS_ATTN: rc = ampk_exec_cross_attn(m, v, i0, f0, n); break;
            case AMPK_OP_LOGITS: rc = run_terminal ? exec_logits(m, v, n) : AMPK_OK; break;
            case AMPK_OP_LOGIT_RULES: rc = run_terminal ? ampk_exec_logit_rules(m, pos + n) : AMPK_OK; break;
            default: rc = AMPK_ERR_UNSUPPORTED; break;
        }
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}
