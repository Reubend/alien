/* AMPK vision executors: the AMPK-RS1 fixed-point resize and centre crop into RGB_IN, IMAGE_NORM, PATCH_EMBED,
 * CLS_PREPEND, POOL (class token, mean, attention probe), L2_NORM, the IMAGE_ENCODE program and
 * ampk_image_embed (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 5, 6.1, 7.2 and 9.4; ext/ml_mobile/ampk_vision_abi.h).
 * 100% freestanding C11: zero OS headers, zero libm, zero heap allocations (the resize works in the Region 4 vision
 * workspace), bit-exact with lib/ml_mobile/ref_vision.aln across every CPU tier and thread count. */
#include "ampk_math.h"
#include "ampk_rt_internal.h"

#if defined(__clang__)
#define AMPK_VI_COLD __attribute__((noinline, minsize))
#elif defined(__GNUC__)
#define AMPK_VI_COLD __attribute__((noinline, optimize("Os", "fp-contract=off")))
#else
#define AMPK_VI_COLD
#endif

/* Static row count of a validated non-STEP buffer view (mode ONE -> 1, mode CONST -> rows). */
static inline uint32_t vi_rows(const ampk_model *m, uint32_t vid) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS);
    const uint8_t *v = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * vid;
    return ampk_le32(v + AMPK_V_MODE) == AMPK_ROWS_ONE ? 1u : ampk_le32(v + AMPK_V_ROWS);
}

/* ---- AMPK-RS1 fixed-point bicubic resize (ampk_vision_abi.h) ---- */

/* Bicubic (a = -0.5) weight of a Q16 tap distance T, in Q16, rounded half away from zero. */
AMPK_VI_COLD
static int64_t vi_cubic_q16(int64_t t) {
    if (t >= (2ll << 16)) return 0;
    int64_t t2 = t * t, t3 = t2 * t, num;
    if (t < (1ll << 16)) num = 3 * t3 - 5 * (t2 << 16) + (1ll << 49);
    else num = -t3 + 5 * (t2 << 16) - 8 * (t << 32) + (1ll << 50);
    return num >= 0 ? (num + (1ll << 32)) >> 33 : -((-num + (1ll << 32)) >> 33);
}

/* Q22 coefficients of absolute output index o of an n -> big_n axis into k[]; returns the tap count (<= kmax,
 * 0 when the bound is violated) and the first tap in *out_min. */
AMPK_VI_COLD
static uint32_t vi_axis_coefs(uint32_t n, uint64_t big_n, uint64_t o, uint32_t kmax, uint32_t *out_min, int32_t *k) {
    int64_t sn = (int64_t)(n > big_n ? (uint64_t)n : big_n), bn = (int64_t)big_n;
    int64_t c2 = (int64_t)(2u * o + 1u) * (int64_t)n;
    int64_t lo = c2 - 4 * sn + bn, hi = c2 + 4 * sn + bn;
    int64_t xmin = lo <= 0 ? 0 : lo / (2 * bn), xmax = hi / (2 * bn);
    if (xmax > (int64_t)n) xmax = (int64_t)n;
    if (xmax <= xmin || xmax - xmin > (int64_t)kmax) return 0u;
    uint32_t cnt = (uint32_t)(xmax - xmin);
    int64_t ww = 0;
    for (uint32_t i = 0u; i < cnt; i++) {
        int64_t d = (2 * (xmin + (int64_t)i) + 1) * bn - c2;
        int64_t a = d < 0 ? -d : d;
        int64_t w = vi_cubic_q16((a * 131072 + 2 * sn) / (4 * sn));
        k[i] = (int32_t)w;
        ww += w;
    }
    for (uint32_t i = 0u; i < cnt; i++) {
        int64_t w = k[i], aw = w < 0 ? -w : w;
        int64_t q = ww > 0 ? ((aw << 23) + ww) / (2 * ww) : 0;
        k[i] = (int32_t)(w < 0 ? -q : q);
    }
    *out_min = (uint32_t)xmin;
    return cnt;
}

/* PIL clip8 of a Q22 accumulator. */
static inline uint8_t vi_clip8(int64_t v) {
    if (v <= 0) return 0u;
    v >>= AMPK_VIS_COEF_BITS;
    return (uint8_t)(v > 255 ? 255 : v);
}

typedef struct {
    const uint32_t *xmin;
    const uint32_t *xlen;
    const int32_t *xk;
    uint32_t s;
    uint32_t km;
} vi_hpass;

/* Horizontal pass of one source row into s output pixels (3 bytes each). */
static void vi_hrow(const vi_hpass *hp, const uint8_t *src, uint8_t *dst) {
    for (uint32_t j = 0u; j < hp->s; j++) {
        const int32_t *k = hp->xk + (size_t)j * hp->km;
        const uint8_t *p = src + 3u * (size_t)hp->xmin[j];
        uint32_t xl = hp->xlen[j];
        int64_t a0 = 1ll << 21, a1 = 1ll << 21, a2 = 1ll << 21;
        for (uint32_t i = 0u; i < xl; i++) {
            int64_t ki = k[i];
            a0 += (int64_t)p[0] * ki;
            a1 += (int64_t)p[1] * ki;
            a2 += (int64_t)p[2] * ki;
            p += 3u;
        }
        dst[3u * j] = vi_clip8(a0);
        dst[3u * j + 1u] = vi_clip8(a1);
        dst[3u * j + 2u] = vi_clip8(a2);
    }
}

/* Resize and crop a w x h source (rows from `row`) into out (s x s x 3, HWC) with AMPK-RS1 for architecture arch,
 * working in ws (at least ampk_vis_ws(s).size bytes). */
AMPK_VI_COLD
int ampk_vis_resize(uint32_t arch, uint32_t s, uint8_t *ws, uint64_t ws_size, ampk_img_row_fn row, void *ctx,
                    uint32_t w, uint32_t h, uint8_t *out) {
    uint32_t km = ampk_vis_kmax(s);
    ampk_vis_ws_layout wl;
    ampk_vis_ws(s, &wl);
    if (ws_size < wl.size) return AMPK_ERR_BACKEND;
    uint32_t *xmin = (uint32_t *)(void *)(ws + wl.xmin_off), *xlen = (uint32_t *)(void *)(ws + wl.xlen_off);
    int32_t *xk = (int32_t *)(void *)(ws + wl.xk_off), *yk = (int32_t *)(void *)(ws + wl.yk_off);
    uint8_t *ring = ws + wl.ring_off, *rowbuf = ws + wl.row_off;
    uint64_t fw, fh, x0, y0;
    ampk_vis_geometry(arch, s, w, h, &fw, &fh, &x0, &y0);
    for (uint32_t j = 0u; j < s; j++) {
        xlen[j] = vi_axis_coefs(w, fw, x0 + j, km, &xmin[j], xk + (size_t)j * km);
        if (xlen[j] == 0u) return AMPK_ERR_BACKEND;
    }
    vi_hpass hp = {xmin, xlen, xk, s, km};
    size_t rb = 3u * (size_t)s;
    uint32_t next_y = 0u;
    for (uint32_t r = 0u; r < s; r++) {
        uint32_t ymin = 0u;
        uint32_t ylen = vi_axis_coefs(h, fh, y0 + r, km, &ymin, yk);
        if (ylen == 0u) return AMPK_ERR_BACKEND;
        if (next_y < ymin) next_y = ymin;
        while (next_y < ymin + ylen) {
            const uint8_t *src = row(ctx, next_y, rowbuf);
            if (!src) return AMPK_ERR_ARG;
            vi_hrow(&hp, src, ring + (size_t)(next_y % km) * rb);
            next_y++;
        }
        uint8_t *dst = out + (size_t)r * rb;
        uint32_t sl0 = ymin % km;
        size_t b = 0u;
#if defined(__aarch64__)
        for (; b + 4u <= rb; b += 4u) {
            int64x2_t a0 = vdupq_n_s64(1ll << 21), a1 = vdupq_n_s64(1ll << 21);
            uint32_t sl = sl0;
            for (uint32_t i = 0u; i < ylen; i++) {
                uint32_t w4;
                AMPK_MEMCPY(&w4, ring + (size_t)sl * rb + b, 4);
                uint16x8_t u16 = vmovl_u8(vreinterpret_u8_u32(vdup_n_u32(w4)));
                int32x4_t s32 = vreinterpretq_s32_u32(vmovl_u16(vget_low_u16(u16)));
                int32x2_t vk = vdup_n_s32(yk[i]);
                a0 = vmlal_s32(a0, vget_low_s32(s32), vk);
                a1 = vmlal_s32(a1, vget_high_s32(s32), vk);
                sl = (sl + 1u == km) ? 0u : sl + 1u;
            }
            int32x4_t v32 = vcombine_s32(vqshrn_n_s64(a0, AMPK_VIS_COEF_BITS), vqshrn_n_s64(a1, AMPK_VIS_COEF_BITS));
            uint8x8_t v8 = vqmovun_s16(vcombine_s16(vqmovn_s32(v32), vqmovn_s32(v32)));
            uint32_t out4 = vget_lane_u32(vreinterpret_u32_u8(v8), 0);
            AMPK_MEMCPY(dst + b, &out4, 4);
        }
#elif defined(__wasm_simd128__)
        for (; b + 4u <= rb; b += 4u) {
            v128_t a0 = wasm_i64x2_splat(1ll << 21), a1 = wasm_i64x2_splat(1ll << 21);
            uint32_t sl = sl0;
            for (uint32_t i = 0u; i < ylen; i++) {
                v128_t u16 = wasm_u16x8_extend_low_u8x16(wasm_v128_load32_zero(ring + (size_t)sl * rb + b));
                v128_t s32 = wasm_u32x4_extend_low_u16x8(u16);
                v128_t vk = wasm_i32x4_splat(yk[i]);
                a0 = wasm_i64x2_add(a0, wasm_i64x2_extmul_low_i32x4(s32, vk));
                a1 = wasm_i64x2_add(a1, wasm_i64x2_extmul_high_i32x4(s32, vk));
                sl = (sl + 1u == km) ? 0u : sl + 1u;
            }
            v128_t s0 = wasm_i64x2_shr(a0, AMPK_VIS_COEF_BITS);
            v128_t s1 = wasm_i64x2_shr(a1, AMPK_VIS_COEF_BITS);
            v128_t v32 = wasm_i32x4_shuffle(s0, s1, 0, 2, 4, 6);
            v128_t v16 = wasm_i16x8_narrow_i32x4(v32, v32);
            v128_t v8 = wasm_u8x16_narrow_i16x8(v16, v16);
            wasm_v128_store32_lane(dst + b, v8, 0);
        }
#endif
        for (; b < rb; b++) {
            int64_t acc = 1ll << 21;
            uint32_t sl = sl0;
            for (uint32_t i = 0u; i < ylen; i++) {
                acc += (int64_t)ring[(size_t)sl * rb + b] * yk[i];
                sl = (sl + 1u == km) ? 0u : sl + 1u;
            }
            dst[b] = vi_clip8(acc);
        }
    }
    return AMPK_OK;
}

/* ---- Vision ops (Sections 6.1 and 9.4) ---- */

/* Op 30: IMAGE_NORM of RGB_IN (HWC u8) into CHW planar F32 with the architecture's pinned mean and std. */
AMPK_VI_COLD
static int exec_image_norm(const ampk_model *m, const uint32_t *v) {
    static const uint32_t clip_ms[6] = {AMPK_CLIP_MEAN0_BITS, AMPK_CLIP_MEAN1_BITS, AMPK_CLIP_MEAN2_BITS,
                                        AMPK_CLIP_STD0_BITS, AMPK_CLIP_STD1_BITS, AMPK_CLIP_STD2_BITS};
    uint32_t s = ampk_meta32(&m->pi, AMPK_M_IMAGE_SIZE);
    int clip = ampk_meta32(&m->pi, AMPK_M_ARCH) == AMPK_ARCH_CLIP;
    const uint8_t *in = ampk_view_buf_row(m, v[0], 0u);
    float *out = (float *)(void *)ampk_view_buf_row(m, v[1], 0u);
    float k255 = ampk_bits_f32(AMPK_VIS_255_BITS);
    size_t plane = (size_t)s * s;
    float lut[256];
    for (uint32_t c = 0u; c < 3u; c++) {
        if (clip || c == 0u) {
            float mean = ampk_bits_f32(clip ? clip_ms[c] : AMPK_SIGLIP_MEAN_BITS);
            float sd = ampk_bits_f32(clip ? clip_ms[3u + c] : AMPK_SIGLIP_STD_BITS);
            for (uint32_t k = 0u; k < 256u; k++) lut[k] = ((float)k / k255 - mean) / sd;
        }
        float *dst = out + c * plane;
        const uint8_t *src = in + c;
        for (size_t i = 0u; i < plane; i++) dst[i] = lut[src[3u * i]];
    }
    return AMPK_OK;
}

typedef struct {
    const ampk_model *m;
    const float *img;
    const float *w;
    const float *bias;
    const float *const *pptrs;
    float *const *outs;
    uint32_t mt;
    uint32_t kdim;
    uint32_t s;
    uint32_t ps;
    uint32_t emb;
} patch_ctx;

/* Gather one CHW patch `p0` into contiguous `dst[0..3*ps*ps-1]`. */
AMPK_VI_COLD
static void patch_gather(const patch_ctx *c, uint32_t p0, float *dst) {
    uint32_t side = c->s / c->ps;
    size_t plane = (size_t)c->s * c->s;
    size_t ps2 = (size_t)c->ps * c->ps;
    uint32_t py = p0 / side, px = p0 % side;
    for (uint32_t ch = 0u; ch < 3u; ch++) {
        for (uint32_t ky = 0u; ky < c->ps; ky++) {
            const float *src = c->img + ch * plane + (size_t)(py * c->ps + ky) * c->s + (size_t)px * c->ps;
            AMPK_MEMCPY(dst + ch * ps2 + (size_t)ky * c->ps, src, (size_t)c->ps * sizeof(float));
        }
    }
}

/* PATCH_EMBED output-channel worker: each item covers 4 output channels across all `mt` (up to 32)
 * gathered patches in shared L2-hot Region-4 scratch, using ampk_dot_f32_4x4 so each 4 weight rows
 * stay L1D-hot across the whole patch batch (0-ULP bit-exact). */
AMPK_VI_COLD
static int patch_o_worker(void *p, uint32_t tid, uint32_t begin, uint32_t end) {
    (void)tid;
    const patch_ctx *c = (const patch_ctx *)p;
    for (uint32_t g = begin; g < end; g++) {
        uint32_t o = g * 4u;
        uint32_t nr = (c->emb - o < 4u) ? (c->emb - o) : 4u;
        const float *wptrs[4];
        for (uint32_t ri = 0u; ri < nr; ri++) wptrs[ri] = c->w + (size_t)(o + ri) * c->kdim;
        for (uint32_t tk = 0u; tk < c->mt; ) {
            uint32_t nt = (c->mt - tk >= 4u) ? 4u : (c->mt - tk);
            float y16[16];
            if (nr == 4u && nt == 4u) {
                ampk_dot_f32_4x4(wptrs, c->pptrs + tk, c->kdim, y16);
            } else {
                for (uint32_t ri = 0u; ri < nr; ri++) {
                    if (nt == 1u) y16[ri * nt] = c->m->tier->dot_f32(wptrs[ri], c->pptrs[tk], c->kdim);
                    else ampk_dot_f32_mt(wptrs[ri], c->pptrs + tk, nt, c->kdim, y16 + ri * nt);
                }
            }
            for (uint32_t ri = 0u; ri < nr; ri++) {
                float bv = c->bias ? c->bias[o + ri] : 0.0f;
                for (uint32_t j = 0u; j < nt; j++) {
                    float y = y16[ri * nt + j];
                    if (c->bias) y = y + bv;
                    if (!ampk_is_finite(y)) return AMPK_ERR_NONFINITE;
                    c->outs[tk + j][o + ri] = y;
                }
            }
            tk += nt;
        }
    }
    return AMPK_OK;
}

/* Op 31: PATCH_EMBED (weight [3 * ps * ps, emb] F32, optional bias). Gathers up to 32 patches into
 * Region 4's dead vision resize workspace (or per-thread scratch when vis_ws_size == 0) and projects
 * in parallel across 4-channel weight tiles so weight traffic drops up to 10x-28x (0-ULP bit-exact). */
AMPK_VI_COLD
static int exec_patch_embed(const ampk_model *m, uint32_t fl, const uint32_t *v, uint32_t n_patches) {
    ampk_ten_ref wt;
    ampk_view_ten(m, v[1], &wt);
    uint32_t ps = ampk_meta32(&m->pi, AMPK_M_PATCH_SIZE);
    uint32_t emb = ampk_meta32(&m->pi, AMPK_M_EMBED);
    uint32_t kdim = 3u * ps * ps;
    patch_ctx c = {m, (const float *)(const void *)ampk_view_buf_row(m, v[0], 0u), (const float *)(const void *)wt.q,
                   NULL, NULL, NULL, 0u, kdim, ampk_meta32(&m->pi, AMPK_M_IMAGE_SIZE), ps, emb};
    if ((fl & AMPK_OPF_BIAS) != 0u) {
        ampk_ten_ref bt;
        ampk_view_ten(m, v[3], &bt);
        c.bias = (const float *)(const void *)bt.q;
    }
    uint64_t patch_bytes = (uint64_t)kdim * sizeof(float);
    int use_ws = m->lay.vis_ws_size > m->lay.per_thread_scratch;
    float *pbuf = (float *)(void *)(use_ws ? (m->r4_scratch + m->lay.vis_ws_off) : m->r4_scratch);
    uint64_t pcap = use_ws ? m->lay.vis_ws_size : m->lay.per_thread_scratch;
    uint32_t max_b = (patch_bytes > 0u) ? (uint32_t)(pcap / patch_bytes) : 1u;
    if (max_b < 1u) max_b = 1u;
    if (max_b > 32u) max_b = 32u;
    uint32_t n_ogrp = (emb + 3u) / 4u;
    const float *pptrs[32];
    float *outs[32];
    c.pptrs = pptrs;
    c.outs = outs;
    for (uint32_t p0 = 0u; p0 < n_patches; p0 += max_b) {
        uint32_t mt = (n_patches - p0 < max_b) ? (n_patches - p0) : max_b;
        for (uint32_t pk = 0u; pk < mt; pk++) {
            float *pt = pbuf + (size_t)pk * kdim;
            patch_gather(&c, p0 + pk, pt);
            pptrs[pk] = pt;
            outs[pk] = (float *)(void *)ampk_view_buf_row(m, v[2], p0 + pk);
        }
        c.mt = mt;
        int rc = ampk_run_par(m, n_ogrp, patch_o_worker, &c);
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* Op 32: CLS_PREPEND (class token as row 0, then input rows 0 .. n - 1). */
AMPK_VI_COLD
static int exec_cls_prepend(const ampk_model *m, const uint32_t *v, uint32_t n) {
    uint32_t emb = ampk_meta32(&m->pi, AMPK_M_EMBED);
    ampk_ten_ref ct;
    ampk_view_ten(m, v[1], &ct);
    AMPK_MEMCPY(ampk_view_buf_row(m, v[2], 0u), ct.q, (size_t)emb * sizeof(float));
    for (uint32_t r = 0u; r < n; r++) {
        AMPK_MEMCPY(ampk_view_buf_row(m, v[2], r + 1u), ampk_view_buf_row(m, v[0], r), (size_t)emb * sizeof(float));
    }
    return AMPK_OK;
}

/* Op 33: POOL (mode 0 class token, mode 1 8-partial mean, mode 2 attention probe over K and V views). */
AMPK_VI_COLD
static int exec_pool(const ampk_model *m, const uint32_t *v, uint32_t mode, float scale) {
    uint32_t emb = ampk_meta32(&m->pi, AMPK_M_EMBED), tsrc = ampk_meta32(&m->pi, AMPK_M_T_SRC);
    if (mode == AMPK_POOL_PROBE) {
        ampk_ten_ref qt;
        ampk_view_ten(m, v[0], &qt);
        return ampk_full_attn(m, 0u, (const float *)(const void *)qt.q, v[1], v[2], v[3], 1u, scale);
    }
    float *out = (float *)(void *)ampk_view_buf_row(m, v[1], 0u);
    if (mode == AMPK_POOL_CLS) {
        AMPK_MEMCPY(out, ampk_view_buf_row(m, v[0], 0u), (size_t)emb * sizeof(float));
        return AMPK_OK;
    }
    float nf = (float)tsrc;
    for (uint32_t d = 0u; d < emb; d++) {
        float p[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        for (uint32_t j = 0u; j < tsrc; j++) p[j & 7u] += ((const float *)(const void *)ampk_view_buf_row(m, v[0], j))[d];
        float y = (((p[0] + p[1]) + (p[2] + p[3])) + ((p[4] + p[5]) + (p[6] + p[7]))) / nf;
        if (!ampk_is_finite(y)) return AMPK_ERR_NONFINITE;
        out[d] = y;
    }
    return AMPK_OK;
}

/* Op 34: L2_NORM (scale by max |x|, 8-partial sum of squares, divide by its square root; in place allowed). */
AMPK_VI_COLD
static int exec_l2_norm(const ampk_model *m, const uint32_t *v, uint32_t dim) {
    const float *x = (const float *)(const void *)ampk_view_buf_row(m, v[0], 0u);
    float *y = (float *)(void *)ampk_view_buf_row(m, v[1], 0u);
    float a = 0.0f;
    for (uint32_t j = 0u; j < dim; j++) {
        if (!ampk_is_finite(x[j])) return AMPK_ERR_NONFINITE;
        a = ampk_fmax(a, ampk_bits_f32(ampk_f32_bits(x[j]) & 0x7FFFFFFFu));
    }
    if (a == 0.0f) {
        for (uint32_t j = 0u; j < dim; j++) y[j] = 0.0f;
        return AMPK_OK;
    }
    for (uint32_t j = 0u; j < dim; j++) y[j] = x[j] / a;
    float nrm = ampk_sqrt_f32(ampk_sum_sq_f32(y, dim));
    for (uint32_t j = 0u; j < dim; j++) y[j] = y[j] / nrm;
    return AMPK_OK;
}

/* Execute the IMAGE_ENCODE program over the RGB_IN the resize just wrote. */
AMPK_VI_COLD
int ampk_exec_image_encode(ampk_model *m) {
    uint32_t np = ampk_le32(m->plan_sec + AMPK_P_PROGRAMS), nv = ampk_le32(m->plan_sec + AMPK_P_VIEWS);
    const uint8_t *ops_base = m->plan_sec + AMPK_PLAN_HEADER + 16ull * np + 32ull * nv;
    for (uint32_t idx = 0u; idx < m->image_op_count; idx++) {
        const uint8_t *o = ops_base + 64ull * (m->image_first_op + idx);
        uint32_t op = ampk_le16(o + AMPK_O_OPCODE), fl = ampk_le16(o + AMPK_O_FLAGS);
        uint32_t v[6];
        for (uint32_t k = 0u; k < 6u; k++) v[k] = ampk_le32(o + AMPK_O_VIEWS + 4u * k);
        uint32_t i0 = ampk_le32(o + AMPK_O_INTS), i1 = ampk_le32(o + AMPK_O_INTS + 4u);
        float f0 = ampk_bits_f32(ampk_le32(o + AMPK_O_F32));
        int rc;
        switch (op) {
            case AMPK_OP_IMAGE_NORM: rc = exec_image_norm(m, v); break;
            case AMPK_OP_PATCH_EMBED: rc = exec_patch_embed(m, fl, v, i0); break;
            case AMPK_OP_CLS_PREPEND: rc = exec_cls_prepend(m, v, i0); break;
            case AMPK_OP_LAYERNORM: rc = ampk_op_norm(m, op, fl, v, i0, f0, vi_rows(m, v[0])); break;
            case AMPK_OP_QUANT_A8: rc = ampk_op_quant_a8(m, fl, v, i0, vi_rows(m, v[0])); break;
            case AMPK_OP_MATMUL: rc = ampk_op_matmul(m, fl, v, vi_rows(m, v[1])); break;
            case AMPK_OP_ADD:
            case AMPK_OP_GELU:
            case AMPK_OP_POS_EMBED: rc = ampk_op_elem(m, op, fl, v, i0, i1, 0u, vi_rows(m, v[0])); break;
            case AMPK_OP_ATTN:
                rc = (i1 == 1u) ? ampk_full_attn(m, v[0], NULL, v[1], v[2], v[3], ampk_meta32(&m->pi, AMPK_M_T_SRC), f0)
                                : AMPK_ERR_UNSUPPORTED;
                break;
            case AMPK_OP_POOL: rc = exec_pool(m, v, i0, f0); break;
            case AMPK_OP_L2_NORM: rc = exec_l2_norm(m, v, i0); break;
            default: rc = AMPK_ERR_UNSUPPORTED; break;
        }
        if (rc != AMPK_OK) return rc;
    }
    return AMPK_OK;
}

/* ---- ampk_image_embed (Section 7.2) ---- */

typedef struct {
    ampk_model *m;
    ampk_img_row_fn row;
    void *ctx;
    uint32_t w;
    uint32_t h;
} embed_fenv_ctx;

/* Resize into RGB_IN, run IMAGE_ENCODE and check every published embedding value finite (Section 5.7). */
AMPK_VI_COLD
static int embed_fenv_body(void *p) {
    embed_fenv_ctx *c = (embed_fenv_ctx *)p;
    ampk_model *m = c->m;
    int rc = ampk_vis_resize(ampk_meta32(&m->pi, AMPK_M_ARCH), ampk_meta32(&m->pi, AMPK_M_IMAGE_SIZE),
                             m->r4_scratch + m->lay.vis_ws_off, m->lay.vis_ws_size, c->row, c->ctx, c->w, c->h,
                             m->role_ptr[AMPK_ROLE_RGB_IN]);
    if (rc == AMPK_OK) rc = ampk_exec_image_encode(m);
    if (rc != AMPK_OK) return rc;
    const float *emb = (const float *)(const void *)m->role_ptr[AMPK_ROLE_EMBEDDING_OUT];
    uint32_t dim = ampk_meta32(&m->pi, AMPK_M_EMBEDDING_OUT);
    for (uint32_t j = 0u; j < dim; j++) {
        if (!ampk_is_finite(emb[j])) return AMPK_ERR_NONFINITE;
    }
    return AMPK_OK;
}

/* Run the embedding on a validated source; on failure EMBEDDING_OUT is zeroed and nothing is published. */
AMPK_VI_COLD
static int embed_run(ampk_model *m, ampk_img_row_fn row, void *ctx, uint32_t w, uint32_t h,
                     const float **out_embedding, int32_t *out_dim, ampk_err *e) {
    embed_fenv_ctx c = {m, row, ctx, w, h};
    int rc = ampk_fenv_call(embed_fenv_body, &c);
    if (rc != AMPK_OK) {
        AMPK_MEMSET(m->role_ptr[AMPK_ROLE_EMBEDDING_OUT], 0, (size_t)m->role_size[AMPK_ROLE_EMBEDDING_OUT]);
        return ampk_set_err(e, rc, "IMAGE_ENCODE execution failed");
    }
    *out_embedding = (const float *)(const void *)m->role_ptr[AMPK_ROLE_EMBEDDING_OUT];
    *out_dim = (int32_t)ampk_meta32(&m->pi, AMPK_M_EMBEDDING_OUT);
    return AMPK_OK;
}

/* Common model, output and dimension checks of both entry points. */
AMPK_VI_COLD
static int embed_precheck(const ampk_model *m, int32_t w, int32_t h, const float **out_embedding,
                          const int32_t *out_dim, ampk_err *e) {
    if (ampk_meta32(&m->pi, AMPK_M_MODEL_KIND) != AMPK_KIND_VISION || m->image_op_count == 0u ||
        !m->role_ptr[AMPK_ROLE_RGB_IN] || !m->role_ptr[AMPK_ROLE_EMBEDDING_OUT] || m->lay.vis_ws_size == 0u) {
        return ampk_set_err(e, AMPK_ERR_UNSUPPORTED, "model lacks vision IMAGE_ENCODE program");
    }
    if (!out_embedding || !out_dim || w < 1 || h < 1 || (uint32_t)w > AMPK_VIS_MAX_EDGE || (uint32_t)h > AMPK_VIS_MAX_EDGE) {
        return ampk_set_err(e, AMPK_ERR_ARG, "invalid image size or null output");
    }
#if defined(__wasm__)
    uint32_t mi = m->wasm_max_input > 0u ? m->wasm_max_input : 2048u;
    if ((uint32_t)w > mi || (uint32_t)h > mi) return ampk_set_err(e, AMPK_ERR_ARG, "image exceeds max_input");
#endif
    return AMPK_OK;
}

/* Direct-pointer row provider over a borrowed rgb8 image with the caller's row stride. */
typedef struct {
    const uint8_t *base;
    uint64_t stride;
} ptr_rows;

static const uint8_t *ptr_row(void *ctx, uint32_t y, uint8_t *scratch) {
    (void)scratch;
    const ptr_rows *p = (const ptr_rows *)ctx;
    return p->base + (uint64_t)y * p->stride;
}

AMPK_VI_COLD
int ampk_exec_image_embed(ampk_model *m, const uint8_t *rgb8, size_t len, int32_t w, int32_t h, int32_t stride,
                          const float **out_embedding, int32_t *out_dim, ampk_err *e) {
    int rc = embed_precheck(m, w, h, out_embedding, out_dim, e);
    if (rc != AMPK_OK) return rc;
    if (!rgb8 || stride < 3 * w || (uint32_t)stride > AMPK_VIS_MAX_STRIDE) {
        return ampk_set_err(e, AMPK_ERR_ARG, "null image or invalid row stride");
    }
    uint64_t extent = (uint64_t)(uint32_t)(h - 1) * (uint32_t)stride + 3ull * (uint32_t)w;
    if ((uint64_t)len < extent) return ampk_set_err(e, AMPK_ERR_ARG, "image buffer shorter than its extent");
#if defined(__wasm__)
    /* Compare addresses as integers: relational comparison or subtraction of pointers into distinct objects
     * (a caller buffer outside the slab) is undefined in C11 (6.5.8p5, 6.5.6p9). */
    uintptr_t pa = (uintptr_t)rgb8, pb = (uintptr_t)m->wasm_ingress_ptr;
    uint64_t cap = m->wasm_ingress_cap;
    if (pb == 0u || pa < pb || (uint64_t)(pa - pb) > cap || extent > cap - (uint64_t)(pa - pb)) {
        return ampk_set_err(e, AMPK_ERR_ARG, "image span outside the WebAssembly ingress buffer");
    }
#endif
    ptr_rows pr = {rgb8, (uint32_t)stride};
    return embed_run(m, ptr_row, &pr, (uint32_t)w, (uint32_t)h, out_embedding, out_dim, e);
}

AMPK_VI_COLD
int ampk_image_embed_rows(ampk_model *m, ampk_img_row_fn row, void *ctx, int32_t w, int32_t h,
                          const float **out_embedding, int32_t *out_dim, ampk_err *e) {
    if (!m || !row) return ampk_set_err(e, AMPK_ERR_ARG, "null model or row provider");
    int rc = embed_precheck(m, w, h, out_embedding, out_dim, e);
    if (rc != AMPK_OK) return rc;
    return embed_run(m, row, ctx, (uint32_t)w, (uint32_t)h, out_embedding, out_dim, e);
}
