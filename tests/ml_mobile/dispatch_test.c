/* CPU dispatch test (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 7.1 and 10.2). Checks the tier that
 * detection plus selection picks for the running CPU against the expected name (under qemu-aarch64:
 * cortex-a53 -> neon, cortex-a76 -> dotprod, max -> i8mm), checks forced hwcap masks including I8MM
 * without DotProd (-> neon), checks every compiled-in tier table slot, and runs every active entry
 * point of the detected tier bit-for-bit against scalar (including batched n_rg={9,16}, m={1,4,5,8},
 * Layout-0/Layout-3 strides, -128*-128, -0.0 scales, and Q6_K extremes). Usage: dispatch_test EXPECTED_TIER [DOTPROD I8MM] */
#include "harness_io.h"

#include "ampk_kernels.h"

static int names_equal(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

static int expect_tier(const char *what, const ampk_tier *got, const char *want) {
    if (got != 0 && names_equal(got->name, want)) return 0;
    hx_puts(2, "[FAIL] dispatch ");
    hx_puts(2, what);
    hx_puts(2, ": got ");
    hx_puts(2, got == 0 ? "(none)" : got->name);
    hx_puts(2, " want ");
    hx_puts(2, want);
    hx_puts(2, "\n");
    return 1;
}

/* Every entry of every compiled-in tier table points at its exact contract function. */
static int check_tables(void) {
    int bad = 0;
    const ampk_tier *s = &ampk_tier_scalar;
    bad += s->quant_a8_32 != ampk_quant_a8_32_scalar || s->quant_a8_256 != ampk_quant_a8_256_scalar ||
           s->dot_q8_0 != ampk_dot_q8_0_a8_32_scalar || s->dot_q8_0_4r != NULL || s->dot_q4_0 != ampk_dot_q4_0_a8_32_scalar ||
           s->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_scalar || s->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_scalar ||
           s->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_scalar || s->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_scalar ||
           s->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_scalar || s->dot_q8_0_l2_rg != NULL || s->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_scalar ||
           s->dot_q4_k != ampk_dot_q4_k_a8_256_scalar || s->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_scalar ||
           s->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_scalar ||
           s->dot_q6_k != ampk_dot_q6_k_a8_256_scalar || s->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_scalar ||
           s->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_scalar ||
           s->dot_q4_k_4r != NULL || s->dot_q6_k_4r != NULL ||
           s->dot_f32 != ampk_dot_f32_scalar;
#if defined(__aarch64__)
    const ampk_tier *n = &ampk_tier_neon, *d = &ampk_tier_dotprod, *i = &ampk_tier_i8mm;
    bad += n->quant_a8_32 != ampk_quant_a8_32_neon || n->quant_a8_256 != ampk_quant_a8_256_neon ||
           n->dot_q8_0 != ampk_dot_q8_0_a8_32_neon || n->dot_q8_0_4r != NULL || n->dot_q4_0 != ampk_dot_q4_0_a8_32_neon ||
           n->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_neon || n->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_neon ||
           n->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_neon || n->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_neon ||
           n->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_neon || n->dot_q8_0_l2_rg != NULL || n->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_neon ||
           n->dot_q4_k != ampk_dot_q4_k_a8_256_neon || n->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_neon ||
           n->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_neon ||
           n->dot_q6_k != ampk_dot_q6_k_a8_256_neon || n->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_neon ||
           n->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_neon ||
           n->dot_q4_k_4r != NULL || n->dot_q6_k_4r != NULL ||
           n->dot_f32 != ampk_dot_f32_neon;
    bad += d->quant_a8_32 != ampk_quant_a8_32_neon || d->quant_a8_256 != ampk_quant_a8_256_neon ||
           d->dot_q8_0 != ampk_dot_q8_0_a8_32_dotprod || d->dot_q8_0_4r != ampk_dot_q8_0_4r_a8_32_dotprod || d->dot_q4_0 != ampk_dot_q4_0_a8_32_dotprod ||
           d->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_dotprod || d->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_dotprod ||
           d->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_dotprod || d->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_dotprod ||
           d->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_dotprod || d->dot_q8_0_l2_rg != NULL || d->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_dotprod ||
           d->dot_q4_k != ampk_dot_q4_k_a8_256_dotprod || d->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_dotprod ||
           d->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_dotprod ||
           d->dot_q6_k != ampk_dot_q6_k_a8_256_dotprod || d->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_dotprod ||
           d->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_dotprod ||
           d->dot_q4_k_4r != ampk_dot_q4_k_4r_a8_256_dotprod || d->dot_q6_k_4r != ampk_dot_q6_k_4r_a8_256_dotprod ||
           d->dot_f32 != ampk_dot_f32_neon;
    bad += i->quant_a8_32 != ampk_quant_a8_32_neon || i->quant_a8_256 != ampk_quant_a8_256_neon ||
           i->dot_q8_0 != ampk_dot_q8_0_a8_32_dotprod || i->dot_q8_0_4r != ampk_dot_q8_0_4r_a8_32_dotprod || i->dot_q4_0 != ampk_dot_q4_0_a8_32_dotprod ||
           i->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_dotprod || i->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_dotprod ||
           i->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_dotprod || i->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_dotprod ||
           i->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_i8mm || i->dot_q8_0_l2_rg != ampk_dot_q8_0_l2_rg_a8_32_i8mm ||
           i->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_i8mm ||
           i->dot_q4_k != ampk_dot_q4_k_a8_256_dotprod || i->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_dotprod ||
           i->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_dotprod ||
           i->dot_q6_k != ampk_dot_q6_k_a8_256_dotprod || i->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_dotprod ||
           i->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_dotprod ||
           i->dot_q4_k_4r != ampk_dot_q4_k_4r_a8_256_i8mm || i->dot_q6_k_4r != ampk_dot_q6_k_4r_a8_256_i8mm ||
           i->dot_f32 != ampk_dot_f32_neon;
#elif defined(__wasm_simd128__)
    const ampk_tier *w = &ampk_tier_wasm;
    bad += w->quant_a8_32 != ampk_quant_a8_32_wasm || w->quant_a8_256 != ampk_quant_a8_256_wasm ||
           w->dot_q8_0 != ampk_dot_q8_0_a8_32_wasm || w->dot_q8_0_4r != ampk_dot_q8_0_4r_a8_32_wasm || w->dot_q4_0 != ampk_dot_q4_0_a8_32_wasm ||
           w->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_wasm || w->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_wasm ||
           w->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_wasm || w->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_wasm ||
           w->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_wasm || w->dot_q8_0_l2_rg != ampk_dot_q8_0_l2_rg_a8_32_wasm ||
           w->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_wasm ||
           w->dot_q4_k != ampk_dot_q4_k_a8_256_wasm || w->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_wasm ||
           w->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_wasm ||
           w->dot_q6_k != ampk_dot_q6_k_a8_256_wasm || w->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_wasm ||
           w->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_wasm ||
           w->dot_q4_k_4r != ampk_dot_q4_k_4r_a8_256_wasm || w->dot_q6_k_4r != ampk_dot_q6_k_4r_a8_256_wasm ||
           w->dot_f32 != ampk_dot_f32_wasm;
#if defined(__wasm_relaxed_simd__) || defined(AMPK_WASM_RELAXED_BUILD)
    const ampk_tier *r = &ampk_tier_wasm_relaxed;
    bad += r->quant_a8_32 != ampk_quant_a8_32_wasm || r->quant_a8_256 != ampk_quant_a8_256_wasm ||
           r->dot_q8_0 != ampk_dot_q8_0_a8_32_wasm || r->dot_q8_0_4r != ampk_dot_q8_0_4r_a8_32_wasm || r->dot_q4_0 != ampk_dot_q4_0_a8_32_wasm_relaxed ||
           r->dot_q8_0_l1 != ampk_dot_q8_0_l1_a8_32_wasm || r->dot_q8_0_l1_mt != ampk_dot_q8_0_l1_mt_a8_32_wasm ||
           r->dot_q4_0_l1 != ampk_dot_q4_0_l1_a8_32_wasm_relaxed || r->dot_q4_0_l1_mt != ampk_dot_q4_0_l1_mt_a8_32_wasm_relaxed ||
           r->dot_q8_0_l2 != ampk_dot_q8_0_l2_a8_32_wasm || r->dot_q8_0_l2_rg != ampk_dot_q8_0_l2_rg_a8_32_wasm ||
           r->dot_q4_0_l2 != ampk_dot_q4_0_l2_a8_32_wasm_relaxed ||
           r->dot_q4_k != ampk_dot_q4_k_a8_256_wasm_relaxed || r->dot_q4_k_l3 != ampk_dot_q4_k_l3_a8_256_wasm_relaxed ||
           r->dot_q4_k_mt != ampk_dot_q4_k_mt_a8_256_wasm_relaxed ||
           r->dot_q6_k != ampk_dot_q6_k_a8_256_wasm_relaxed || r->dot_q6_k_l3 != ampk_dot_q6_k_l3_a8_256_wasm_relaxed ||
           r->dot_q6_k_mt != ampk_dot_q6_k_mt_a8_256_wasm_relaxed ||
           r->dot_q4_k_4r != ampk_dot_q4_k_4r_a8_256_wasm_relaxed || r->dot_q6_k_4r != ampk_dot_q6_k_4r_a8_256_wasm_relaxed ||
           r->dot_f32 != ampk_dot_f32_wasm;
#endif
#endif
    if (bad != 0) hx_puts(2, "[FAIL] dispatch: a tier table entry points at the wrong function\n");
    return bad;
}

/* Batched Q8_0 Layout-2 row-group & Layout-0 4-row parity (n_rg={9,16}, m={1,4,5,8}, -128*-128, -0.0 scales, zero-size). */
static int run_tier_batch_q8(const ampk_tier *t, const ampk_tier *ref) {
    if (!t->dot_q8_0_l2_rg && !t->dot_q8_0_4r) return 0;
    int bad = 0;
    static uint8_t l2q8_16[16 * 3 * 256], l2s_16[16 * 3 * 16];
    static uint8_t qa_ext[8][3 * AMPK_A8_32_BYTES];
    const uint8_t *ap8[8];
    static float rg_got[16 * 8 * 8], rg_ref[8 * 8];
    for (size_t tk = 0; tk < 8; tk++) {
        ap8[tk] = qa_ext[tk];
        for (size_t b = 0; b < 3; b++) {
            uint8_t *ab = qa_ext[tk] + b * AMPK_A8_32_BYTES;
            ab[0] = (tk == 7u && b == 0u) ? 0x00u : (uint8_t)(tk * 13u + b * 7u);
            ab[1] = (tk == 7u && b == 0u) ? 0x80u : 0x38u; /* -0.0 f16 on tk=7, b=0 */
            int16_t s32 = 0;
            for (int i = 0; i < 32; i++) {
                int8_t v = (tk == 6u) ? (int8_t)-128 : (int8_t)(((int)(tk * 19u + b * 11u + (size_t)i * 23u) % 255) - 127);
                ab[4 + i] = (uint8_t)v;
                s32 = (int16_t)(s32 + v);
            }
            ab[2] = (uint8_t)((uint16_t)s32 & 0xFFu); ab[3] = (uint8_t)(((uint16_t)s32 >> 8) & 0xFFu);
        }
    }
    if (t->dot_q8_0_l2_rg) {
        for (size_t i = 0; i < sizeof(l2q8_16); i++) {
            l2q8_16[i] = (i < 3 * 256) ? (uint8_t)0x80u : (uint8_t)((i * 19u + 7u) ^ (i >> 5));
        }
        for (size_t i = 0; i < sizeof(l2s_16); i += 2) {
            l2s_16[i] = (i == 0u) ? 0x00u : (uint8_t)(i & 0x7Fu);
            l2s_16[i + 1] = (i == 0u) ? 0x80u : (0x34u | (uint8_t)((i >> 3) & 3u));
        }
        size_t ms[4] = {1u, 4u, 5u, 8u}, rgs[2] = {9u, 16u};
        for (size_t ri = 0; ri < 2u; ri++) {
            size_t nrg = rgs[ri];
            for (size_t mi = 0; mi < 4u; mi++) {
                size_t mc = ms[mi];
                t->dot_q8_0_l2_rg(l2q8_16, l2s_16, 3 * 256, 3 * 16, nrg, ap8, mc, 3, rg_got);
                for (size_t rg = 0; rg < nrg; rg++) {
                    ref->dot_q8_0_l2(l2q8_16 + rg * 3 * 256, l2s_16 + rg * 3 * 16, ap8, mc, 3, rg_ref);
                    for (size_t i = 0; i < mc * 8; i++) if (ampk_f32_bits(rg_got[rg * mc * 8 + i]) != ampk_f32_bits(rg_ref[i])) bad++;
                }
            }
        }
        float c8[8]; for (int i = 0; i < 8; i++) c8[i] = ampk_bits_f32(0x5A5A5A5Au);
        t->dot_q8_0_l2_rg(0, 0, 0, 0, 0, ap8, 1, 2, c8);
        t->dot_q8_0_l2_rg(0, 0, 0, 0, 1, 0, 0, 2, c8);
        for (int i = 0; i < 8; i++) if (ampk_f32_bits(c8[i]) != 0x5A5A5A5Au) bad++;
        t->dot_q8_0_l2_rg(0, 0, 0, 0, 1, ap8, 1, 0, c8);
        for (int i = 0; i < 8; i++) if (ampk_f32_bits(c8[i]) != 0u) bad++;
    }
    if (t->dot_q8_0_4r) {
        static uint8_t l0_q8[4 * 3 * AMPK_Q8_0_BYTES];
        for (size_t r = 0; r < 4; r++) {
            for (size_t b = 0; b < 3; b++) {
                uint8_t *wb = l0_q8 + (r * 3 + b) * AMPK_Q8_0_BYTES;
                wb[0] = (r == 0u && b == 0u) ? 0x00u : (uint8_t)(r * 13u + b * 5u);
                wb[1] = (r == 0u && b == 0u) ? 0x80u : 0x36u;
                for (int j = 0; j < 32; j++) wb[2 + j] = (r == 1u) ? 0x80u : (uint8_t)(r * 29u + b * 17u + (size_t)j * 11u);
            }
        }
        float o4q8[4];
        for (size_t tk = 0; tk < 8; tk++) {
            t->dot_q8_0_4r(l0_q8, 3 * AMPK_Q8_0_BYTES, ap8[tk], 3, o4q8);
            for (size_t r = 0; r < 4; r++) {
                if (ampk_f32_bits(o4q8[r]) != ampk_f32_bits(ref->dot_q8_0(l0_q8 + r * 3 * AMPK_Q8_0_BYTES, ap8[tk], 3))) bad++;
            }
        }
        for (int i = 0; i < 4; i++) o4q8[i] = ampk_bits_f32(0x5A5A5A5Au);
        t->dot_q8_0_4r(0, 0, 0, 0, o4q8);
        for (int i = 0; i < 4; i++) if (ampk_f32_bits(o4q8[i]) != 0u) bad++;
    }
    return bad;
}

/* Batched 4-row & multi-token Q4_K/Q6_K parity (n_rg={9,16}, m={1,4,5,8}, Layout-0 & Layout-3, -128/-0.0/Q6_K extremes). */
static int run_tier_batch_qk(const ampk_tier *t, const ampk_tier *ref) {
    int bad = 0;
    static uint8_t qa256_8[8][3 * AMPK_A8_256_BYTES];
    const uint8_t *ap8[8];
    for (size_t tk = 0; tk < 8; tk++) {
        ap8[tk] = qa256_8[tk];
        float xv[768];
        for (int i = 0; i < 768; i++) xv[i] = (float)(((i * (int)(13 + tk * 4) + (int)tk * 9) % 29) - 14) * 0.19f;
        ref->quant_a8_256(xv, 768, qa256_8[tk]);
    }
    for (int i = 0; i < 256; i++) qa256_8[6][20 + i] = (uint8_t)0x80u;
    for (int g = 0; g < 8; g++) {
        int16_t bs = (int16_t)(-128 * 32);
        qa256_8[6][4 + g * 2] = (uint8_t)((uint16_t)bs & 0xFFu);
        qa256_8[6][5 + g * 2] = (uint8_t)(((uint16_t)bs >> 8) & 0xFFu);
    }
    qa256_8[7][0] = 0u; qa256_8[7][1] = 0u; qa256_8[7][2] = 0u; qa256_8[7][3] = 0x80u;
    static uint8_t h4[64 * 3 * AMPK_Q4_K_HDR_BYTES], q4[64 * 3 * AMPK_Q4_K_Q_BYTES];
    static uint8_t h6[64 * 3 * AMPK_Q6_K_HDR_BYTES], q6[64 * 3 * AMPK_Q6_K_Q_BYTES];
    static uint8_t l0_q4[8 * 3 * AMPK_Q4_K_BYTES], l0_q6[8 * 3 * AMPK_Q6_K_BYTES];
    for (size_t r = 0; r < 64; r++) {
        for (size_t b = 0; b < 3; b++) {
            uint8_t *hb4 = h4 + (r * 3 + b) * AMPK_Q4_K_HDR_BYTES;
            hb4[0] = (r == 0u && b == 0u) ? 0x00u : (uint8_t)(r * 7u);
            hb4[1] = (r == 0u && b == 0u) ? 0x80u : 0x34u;
            hb4[2] = (uint8_t)(b * 11u); hb4[3] = 0x30u;
            for (int i = 4; i < 16; i++) hb4[i] = (uint8_t)(r * 23u + b * 17u + (size_t)i * 41u);
            uint8_t *qb4 = q4 + (r * 3 + b) * AMPK_Q4_K_Q_BYTES;
            for (int i = 0; i < 128; i++) qb4[i] = (r == 1u) ? 0xFFu : (uint8_t)(r * 31u + b * 13u + (size_t)i * 19u);
            uint8_t *hb6 = h6 + (r * 3 + b) * AMPK_Q6_K_HDR_BYTES;
            for (int i = 0; i < 16; i++) hb6[i] = (r == 0u) ? 0x80u : ((r == 1u) ? 0x7Fu : (uint8_t)(r * 17u + b * 29u + (size_t)i * 37u));
            hb6[16] = (r == 2u && b == 0u) ? 0x00u : (uint8_t)(r * 5u);
            hb6[17] = (r == 2u && b == 0u) ? 0x80u : 0x34u;
            uint8_t *qb6 = q6 + (r * 3 + b) * AMPK_Q6_K_Q_BYTES;
            for (int i = 0; i < 192; i++) {
                if (r == 0u) qb6[i] = 0x00u;
                else if (r == 1u) qb6[i] = 0xFFu;
                else if (r == 3u) qb6[i] = (i < 128) ? (uint8_t)(((i & 15) << 4) | (i & 15)) : (uint8_t)((i * 85u) ^ (b * 0x55u));
                else qb6[i] = (uint8_t)(r * 43u + b * 7u + (size_t)i * 23u);
            }
            if (r < 8u) {
                uint8_t *p4 = l0_q4 + (r * 3 + b) * AMPK_Q4_K_BYTES, *p6 = l0_q6 + (r * 3 + b) * AMPK_Q6_K_BYTES;
                AMPK_MEMCPY(p4, hb4, AMPK_Q4_K_HDR_BYTES); AMPK_MEMCPY(p4 + AMPK_Q4_K_HDR_BYTES, qb4, AMPK_Q4_K_Q_BYTES);
                AMPK_MEMCPY(p6, qb6, AMPK_Q6_K_Q_BYTES); AMPK_MEMCPY(p6 + AMPK_Q6_K_Q_BYTES, hb6, AMPK_Q6_K_HDR_BYTES);
            }
        }
    }
    float mt_got[5], mt_ref[5], c4[4];
    t->dot_q4_k_mt(h4, AMPK_Q4_K_HDR_BYTES, q4, AMPK_Q4_K_Q_BYTES, ap8, 5, 3, mt_got);
    ref->dot_q4_k_mt(h4, AMPK_Q4_K_HDR_BYTES, q4, AMPK_Q4_K_Q_BYTES, ap8, 5, 3, mt_ref);
    for (size_t tk = 0; tk < 5; tk++) if (ampk_f32_bits(mt_got[tk]) != ampk_f32_bits(mt_ref[tk])) bad++;
    t->dot_q6_k_mt(h6, AMPK_Q6_K_HDR_BYTES, q6, AMPK_Q6_K_Q_BYTES, ap8, 5, 3, mt_got);
    ref->dot_q6_k_mt(h6, AMPK_Q6_K_HDR_BYTES, q6, AMPK_Q6_K_Q_BYTES, ap8, 5, 3, mt_ref);
    for (size_t tk = 0; tk < 5; tk++) if (ampk_f32_bits(mt_got[tk]) != ampk_f32_bits(mt_ref[tk])) bad++;
    for (size_t r = 0; r < 4u; r++) {
        for (size_t tk = 6u; tk < 8u; tk++) {
            if (ampk_f32_bits(t->dot_q6_k(l0_q6 + r * 3 * AMPK_Q6_K_BYTES, ap8[tk], 3)) !=
                ampk_f32_bits(ref->dot_q6_k(l0_q6 + r * 3 * AMPK_Q6_K_BYTES, ap8[tk], 3))) bad++;
            if (ampk_f32_bits(t->dot_q6_k_l3(q6 + r * 3 * AMPK_Q6_K_Q_BYTES, h6 + r * 3 * AMPK_Q6_K_HDR_BYTES, ap8[tk], 3)) !=
                ampk_f32_bits(ref->dot_q6_k_l3(q6 + r * 3 * AMPK_Q6_K_Q_BYTES, h6 + r * 3 * AMPK_Q6_K_HDR_BYTES, ap8[tk], 3))) bad++;
        }
    }
    if (!t->dot_q4_k_4r && !t->dot_q6_k_4r) return bad;
    static float out4[16 * 8 * 4];
    size_t ms[4] = {1u, 4u, 5u, 8u}, rgs[2] = {9u, 16u};
    for (size_t ri = 0; ri < 2u; ri++) {
        size_t nrg = rgs[ri];
        for (size_t mi = 0; mi < 4u; mi++) {
            size_t mc = ms[mi];
            if (t->dot_q4_k_4r) {
                t->dot_q4_k_4r(h4, AMPK_Q4_K_HDR_BYTES, 3 * AMPK_Q4_K_HDR_BYTES, q4, AMPK_Q4_K_Q_BYTES, 3 * AMPK_Q4_K_Q_BYTES, nrg, ap8, mc, 3, out4);
                for (size_t rg = 0; rg < nrg; rg++) for (size_t tk = 0; tk < mc; tk++) for (size_t k = 0; k < 4; k++) {
                    size_t row = rg * 4 + k;
                    if (ampk_f32_bits(out4[(rg * mc + tk) * 4 + k]) != ampk_f32_bits(ref->dot_q4_k_l3(q4 + row * 3 * AMPK_Q4_K_Q_BYTES, h4 + row * 3 * AMPK_Q4_K_HDR_BYTES, ap8[tk], 3))) bad++;
                }
            }
            if (t->dot_q6_k_4r) {
                t->dot_q6_k_4r(h6, AMPK_Q6_K_HDR_BYTES, 3 * AMPK_Q6_K_HDR_BYTES, q6, AMPK_Q6_K_Q_BYTES, 3 * AMPK_Q6_K_Q_BYTES, nrg, ap8, mc, 3, out4);
                for (size_t rg = 0; rg < nrg; rg++) for (size_t tk = 0; tk < mc; tk++) for (size_t k = 0; k < 4; k++) {
                    size_t row = rg * 4 + k;
                    if (ampk_f32_bits(out4[(rg * mc + tk) * 4 + k]) != ampk_f32_bits(ref->dot_q6_k_l3(q6 + row * 3 * AMPK_Q6_K_Q_BYTES, h6 + row * 3 * AMPK_Q6_K_HDR_BYTES, ap8[tk], 3))) bad++;
                }
            }
        }
    }
    if (t->dot_q4_k_4r) {
        t->dot_q4_k_4r(l0_q4, AMPK_Q4_K_BYTES, 3 * AMPK_Q4_K_BYTES, l0_q4 + 16, AMPK_Q4_K_BYTES, 3 * AMPK_Q4_K_BYTES, 2, ap8, 8, 3, out4);
        for (size_t rg = 0; rg < 2; rg++) for (size_t tk = 0; tk < 8; tk++) for (size_t k = 0; k < 4; k++) {
            if (ampk_f32_bits(out4[(rg * 8 + tk) * 4 + k]) != ampk_f32_bits(ref->dot_q4_k(l0_q4 + (rg * 4 + k) * 3 * AMPK_Q4_K_BYTES, ap8[tk], 3))) bad++;
        }
    }
    if (t->dot_q6_k_4r) {
        t->dot_q6_k_4r(l0_q6 + 192, AMPK_Q6_K_BYTES, 3 * AMPK_Q6_K_BYTES, l0_q6, AMPK_Q6_K_BYTES, 3 * AMPK_Q6_K_BYTES, 2, ap8, 8, 3, out4);
        for (size_t rg = 0; rg < 2; rg++) for (size_t tk = 0; tk < 8; tk++) for (size_t k = 0; k < 4; k++) {
            if (ampk_f32_bits(out4[(rg * 8 + tk) * 4 + k]) != ampk_f32_bits(ref->dot_q6_k(l0_q6 + (rg * 4 + k) * 3 * AMPK_Q6_K_BYTES, ap8[tk], 3))) bad++;
        }
    }
    for (int i = 0; i < 4; i++) c4[i] = ampk_bits_f32(0x5A5A5A5Au);
    if (t->dot_q4_k_4r) {
        t->dot_q4_k_4r(0, 0, 0, 0, 0, 0, 0, ap8, 1, 2, c4); t->dot_q4_k_4r(0, 0, 0, 0, 0, 0, 1, 0, 0, 2, c4);
        for (int i = 0; i < 4; i++) if (ampk_f32_bits(c4[i]) != 0x5A5A5A5Au) bad++;
        t->dot_q4_k_4r(0, 0, 0, 0, 0, 0, 1, ap8, 1, 0, c4);
        for (int i = 0; i < 4; i++) { if (ampk_f32_bits(c4[i]) != 0u) bad++; c4[i] = ampk_bits_f32(0x5A5A5A5Au); }
    }
    if (t->dot_q6_k_4r) {
        t->dot_q6_k_4r(0, 0, 0, 0, 0, 0, 0, ap8, 1, 2, c4); t->dot_q6_k_4r(0, 0, 0, 0, 0, 0, 1, 0, 0, 2, c4);
        for (int i = 0; i < 4; i++) if (ampk_f32_bits(c4[i]) != 0x5A5A5A5Au) bad++;
        t->dot_q6_k_4r(0, 0, 0, 0, 0, 0, 1, ap8, 1, 0, c4);
        for (int i = 0; i < 4; i++) if (ampk_f32_bits(c4[i]) != 0u) bad++;
    }
    return bad;
}

/* Run all active entry points of tier t on fixed, batched, Layout-0/3, and boundary inputs; compare bit-for-bit with scalar. */
static int run_tier(const ampk_tier *t) {
    static float x[512], y[512];
    static uint8_t qa[3][2 * AMPK_A8_32_BYTES], qs[2 * AMPK_A8_32_BYTES];
    static uint8_t qa256[2 * AMPK_A8_256_BYTES], qs256[2 * AMPK_A8_256_BYTES];
    static uint8_t w8[2 * AMPK_Q8_0_BYTES], w4[2 * AMPK_Q4_0_BYTES];
    static uint8_t l1q8[8 * 32], l1q4[8 * 16], l1s[8 * 2];
    static uint8_t l2q8[2 * 256], l2q4[2 * 128], l2s[2 * 16];
    static uint8_t w4k[2 * AMPK_Q4_K_BYTES], w4kq[2 * AMPK_Q4_K_Q_BYTES], w4kh[2 * AMPK_Q4_K_HDR_BYTES];
    static uint8_t w6k[2 * AMPK_Q6_K_BYTES], w6kq[2 * AMPK_Q6_K_Q_BYTES], w6kh[2 * AMPK_Q6_K_HDR_BYTES];
    const ampk_tier *ref = &ampk_tier_scalar;
    for (int i = 0; i < 512; i++) {
        x[i] = (float)((i * 37) % 23 - 11) * 0.37f;
        y[i] = (float)((i * 11) % 17 - 8) * 0.21f;
    }
    for (int b = 0; b < 2; b++) {
        w8[b * AMPK_Q8_0_BYTES] = 0x00; w8[b * AMPK_Q8_0_BYTES + 1] = 0x3C;
        w4[b * AMPK_Q4_0_BYTES] = 0x00; w4[b * AMPK_Q4_0_BYTES + 1] = 0x38;
        for (int i = 0; i < 32; i++) w8[b * AMPK_Q8_0_BYTES + 2 + i] = (uint8_t)(i * 29 + b * 7);
        for (int i = 0; i < 16; i++) w4[b * AMPK_Q4_0_BYTES + 2 + i] = (uint8_t)(i * 53 + b * 3);
        uint8_t *p4 = w4k + b * AMPK_Q4_K_BYTES;
        p4[0] = 0x00; p4[1] = 0x38; p4[2] = 0x00; p4[3] = 0x34;
        for (int i = 4; i < 144; i++) p4[i] = (uint8_t)(i * 41 + b * 17);
        AMPK_MEMCPY(w4kh + b * 16, p4, 16);
        AMPK_MEMCPY(w4kq + b * 128, p4 + 16, 128);
        uint8_t *p6 = w6k + b * AMPK_Q6_K_BYTES;
        for (int i = 0; i < 208; i++) p6[i] = (uint8_t)(i * 23 + b * 13);
        p6[208] = 0x00; p6[209] = 0x38;
        AMPK_MEMCPY(w6kq + b * 192, p6, 192);
        AMPK_MEMCPY(w6kh + b * 18, p6 + 192, 18);
    }
    int bad = 0;
    if (t->quant_a8_32(x, 64, qa[0]) != ref->quant_a8_32(x, 64, qs)) bad++;
    for (size_t i = 0; i < 2 * AMPK_A8_32_BYTES; i++) if (qa[0][i] != qs[i]) bad++;
    ref->quant_a8_32(y, 64, qa[1]);
    ref->quant_a8_32(x + 64, 64, qa[2]);
    if (t->quant_a8_256(x, 512, qa256) != ref->quant_a8_256(x, 512, qs256)) bad++;
    for (size_t i = 0; i < 2 * AMPK_A8_256_BYTES; i++) if (qa256[i] != qs256[i]) bad++;
    if (ampk_f32_bits(t->dot_q8_0(w8, qs, 2)) != ampk_f32_bits(ref->dot_q8_0(w8, qs, 2))) bad++;
    if (ampk_f32_bits(t->dot_q4_0(w4, qs, 2)) != ampk_f32_bits(ref->dot_q4_0(w4, qs, 2))) bad++;
    if (ampk_f32_bits(t->dot_q4_k(w4k, qs256, 2)) != ampk_f32_bits(ref->dot_q4_k(w4k, qs256, 2))) bad++;
    if (ampk_f32_bits(t->dot_q4_k_l3(w4kq, w4kh, qs256, 2)) != ampk_f32_bits(ref->dot_q4_k(w4k, qs256, 2))) bad++;
    if (ampk_f32_bits(t->dot_q6_k(w6k, qs256, 2)) != ampk_f32_bits(ref->dot_q6_k(w6k, qs256, 2))) bad++;
    if (ampk_f32_bits(t->dot_q6_k_l3(w6kq, w6kh, qs256, 2)) != ampk_f32_bits(ref->dot_q6_k(w6k, qs256, 2))) bad++;
    for (int i = 0; i < 8 * 32; i++) l1q8[i] = (uint8_t)(i * 19 + 5);
    for (int i = 0; i < 8 * 16; i++) l1q4[i] = (uint8_t)(i * 31 + 11);
    for (int i = 0; i < 8; i++) { l1s[2 * i] = 0x00; l1s[2 * i + 1] = 0x38; }
    float o8t[4], o8r[4], o4t[4], o4r[4];
    t->dot_q8_0_l1(l1q8, l1s, qs, 2, o8t); ref->dot_q8_0_l1(l1q8, l1s, qs, 2, o8r);
    t->dot_q4_0_l1(l1q4, l1s, qs, 2, o4t); ref->dot_q4_0_l1(l1q4, l1s, qs, 2, o4r);
    for (int i = 0; i < 4; i++) {
        if (ampk_f32_bits(o8t[i]) != ampk_f32_bits(o8r[i])) bad++;
        if (ampk_f32_bits(o4t[i]) != ampk_f32_bits(o4r[i])) bad++;
    }
    for (int i = 0; i < 2 * 256; i++) l2q8[i] = (uint8_t)(i * 17 + 9);
    for (int i = 0; i < 2 * 128; i++) l2q4[i] = (uint8_t)(i * 27 + 3);
    for (int i = 0; i < 16; i++) { l2s[2 * i] = 0x00; l2s[2 * i + 1] = 0x38; }
    const uint8_t *ap[3] = {qa[0], qa[1], qa[2]};
    float p8t[24], p8r[24], p4t[24], p4r[24];
    for (size_t m = 1; m <= 3; m += 2) {
        t->dot_q8_0_l1_mt(l1q8, l1s, ap, m, 2, p8t); ref->dot_q8_0_l1_mt(l1q8, l1s, ap, m, 2, p8r);
        t->dot_q4_0_l1_mt(l1q4, l1s, ap, m, 2, p4t); ref->dot_q4_0_l1_mt(l1q4, l1s, ap, m, 2, p4r);
        for (size_t i = 0; i < m * 4; i++) {
            if (ampk_f32_bits(p8t[i]) != ampk_f32_bits(p8r[i])) bad++;
            if (ampk_f32_bits(p4t[i]) != ampk_f32_bits(p4r[i])) bad++;
        }
        t->dot_q8_0_l2(l2q8, l2s, ap, m, 2, p8t); ref->dot_q8_0_l2(l2q8, l2s, ap, m, 2, p8r);
        t->dot_q4_0_l2(l2q4, l2s, ap, m, 2, p4t); ref->dot_q4_0_l2(l2q4, l2s, ap, m, 2, p4r);
        for (size_t i = 0; i < m * 8; i++) {
            if (ampk_f32_bits(p8t[i]) != ampk_f32_bits(p8r[i])) bad++;
            if (ampk_f32_bits(p4t[i]) != ampk_f32_bits(p4r[i])) bad++;
        }
    }
    bad += run_tier_batch_q8(t, ref);
    bad += run_tier_batch_qk(t, ref);
    if (ampk_f32_bits(t->dot_f32(x, y, 64)) != ampk_f32_bits(ref->dot_f32(x, y, 64))) bad++;
    if (ampk_f32_bits(t->dot_f32(x, y, 61)) != ampk_f32_bits(ref->dot_f32(x, y, 61))) bad++;
    /* Zero-size contracts (nb == 0, n == 0, m == 0): +0.0f outputs and untouched canary on m == 0. */
    if (ampk_f32_bits(t->dot_q8_0(0, 0, 0)) != 0u || ampk_f32_bits(t->dot_q4_0(0, 0, 0)) != 0u ||
        ampk_f32_bits(t->dot_q4_k(0, 0, 0)) != 0u || ampk_f32_bits(t->dot_q4_k_l3(0, 0, 0, 0)) != 0u ||
        ampk_f32_bits(t->dot_q6_k(0, 0, 0)) != 0u || ampk_f32_bits(t->dot_q6_k_l3(0, 0, 0, 0)) != 0u ||
        ampk_f32_bits(t->dot_f32(0, 0, 0)) != 0u) bad++;
    float z4[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    t->dot_q8_0_l1(0, 0, 0, 0, z4);
    for (int i = 0; i < 4; i++) { if (ampk_f32_bits(z4[i]) != 0u) bad++; z4[i] = 1.0f; }
    t->dot_q4_0_l1(0, 0, 0, 0, z4);
    for (int i = 0; i < 4; i++) if (ampk_f32_bits(z4[i]) != 0u) bad++;
    float z8[8];
    for (int i = 0; i < 8; i++) z8[i] = ampk_bits_f32(0x5A5A5A5Au);
    t->dot_q8_0_l2(0, 0, 0, 0, 2, z8);
    t->dot_q4_0_l2(0, 0, 0, 0, 2, z8);
    for (int i = 0; i < 8; i++) if (ampk_f32_bits(z8[i]) != 0x5A5A5A5Au) bad++;
    t->dot_q8_0_l2(0, 0, ap, 1, 0, z8);
    for (int i = 0; i < 8; i++) { if (ampk_f32_bits(z8[i]) != 0u) bad++; z8[i] = 1.0f; }
    t->dot_q4_0_l2(0, 0, ap, 1, 0, z8);
    for (int i = 0; i < 8; i++) if (ampk_f32_bits(z8[i]) != 0u) bad++;
    if (bad != 0) hx_puts(2, "[FAIL] dispatch: the detected tier's kernels differ from the scalar tier\n");
    return bad;
}

int hx_main(int argc, char **argv) {
    if (argc != 2 && argc != 4) {
        hx_puts(2, "usage: dispatch_test EXPECTED_TIER [DOTPROD I8MM]\n");
        return 2;
    }
#if defined(__aarch64__)
    const char *none = "neon", *dp = "dotprod", *i8 = "neon", *both = "i8mm";
#elif defined(__wasm_simd128__) && (defined(__wasm_relaxed_simd__) || defined(AMPK_WASM_RELAXED_BUILD))
    const char *none = "wasm_relaxed", *dp = "wasm_relaxed", *i8 = "wasm_relaxed", *both = "wasm_relaxed";
#elif defined(__wasm_simd128__)
    const char *none = "wasm_simd128", *dp = "wasm_simd128", *i8 = "wasm_simd128", *both = "wasm_simd128";
#else
    const char *none = "scalar", *dp = "scalar", *i8 = "scalar", *both = "scalar";
#endif
    int bad = expect_tier("on this CPU", ampk_select_tier(ampk_cpu_detect()), argv[1]);
    if (argc == 4) {
        ampk_cpu_features f = ampk_cpu_detect();
        unsigned want_dp = argv[2][0] == '1', want_i8 = argv[3][0] == '1';
        if ((f.dotprod != 0) != want_dp || (f.i8mm != 0) != want_i8) {
            hx_puts(2, "[FAIL] dispatch: detected features differ from the CPU model's (DotProd, I8MM)\n");
            bad++;
        }
    }
    bad += expect_tier("forced mask: no features", ampk_select_tier(ampk_cpu_from_hwcap(0, 0)), none);
    bad += expect_tier("forced mask: DotProd", ampk_select_tier(ampk_cpu_from_hwcap(AMPK_HWCAP_ASIMDDP, 0)), dp);
    bad += expect_tier("forced mask: I8MM without DotProd", ampk_select_tier(ampk_cpu_from_hwcap(0, AMPK_HWCAP2_I8MM)), i8);
    bad += expect_tier("forced mask: DotProd and I8MM",
                       ampk_select_tier(ampk_cpu_from_hwcap(AMPK_HWCAP_ASIMDDP, AMPK_HWCAP2_I8MM)), both);
    bad += expect_tier("registry lookup", ampk_find_tier(argv[1]), argv[1]);
    /* Shared ampk_tier_supported predicate must agree with ampk_select_tier across all 4 feature pairs. */
    ampk_cpu_features f00 = ampk_cpu_from_hwcap(0, 0);
    ampk_cpu_features f10 = ampk_cpu_from_hwcap(AMPK_HWCAP_ASIMDDP, 0);
    ampk_cpu_features f01 = ampk_cpu_from_hwcap(0, AMPK_HWCAP2_I8MM);
    ampk_cpu_features f11 = ampk_cpu_from_hwcap(AMPK_HWCAP_ASIMDDP, AMPK_HWCAP2_I8MM);
    if (!ampk_tier_supported(&ampk_tier_scalar, f00) || ampk_tier_supported(0, f11)) bad++;
#if defined(__aarch64__)
    if (!ampk_tier_supported(&ampk_tier_neon, f00) || ampk_tier_supported(&ampk_tier_dotprod, f00) ||
        ampk_tier_supported(&ampk_tier_i8mm, f00) || !ampk_tier_supported(&ampk_tier_dotprod, f10) ||
        ampk_tier_supported(&ampk_tier_i8mm, f10) || ampk_tier_supported(&ampk_tier_dotprod, f01) ||
        ampk_tier_supported(&ampk_tier_i8mm, f01) || !ampk_tier_supported(&ampk_tier_i8mm, f11)) {
        hx_puts(2, "[FAIL] dispatch: ampk_tier_supported feature matrix mismatch\n");
        bad++;
    }
#elif defined(__wasm_simd128__)
    (void)f10; (void)f01;
    if (!ampk_tier_supported(&ampk_tier_wasm, f00)) bad++;
#if defined(__wasm_relaxed_simd__) || defined(AMPK_WASM_RELAXED_BUILD)
    if (!ampk_tier_supported(&ampk_tier_wasm_relaxed, f00)) bad++;
#endif
#else
    (void)f10; (void)f01;
#endif
    bad += check_tables();
    if (bad == 0) bad += run_tier(ampk_select_tier(ampk_cpu_detect()));
    if (bad != 0) return 1;
    hx_puts(1, "[PASS] dispatch selects ");
    hx_puts(1, argv[1]);
    hx_puts(1, " on this CPU and its kernels run and match the scalar tier; every table entry is its tier's own function; the forced masks select their tiers\n");
    return 0;
}
