/* Guard-page test (docs/ALIEN-ML-MOBILE-DESIGN.md, Sections 4.3 and 10.2): every kernel input, the
 * activation pointer array for Layout 2, and every quantized/matmul output ends right where an
 * inaccessible page begins, so any vector tail over-read or over-write faults immediately. Every
 * result must also match the scalar tier. Usage: guard_test [TIER | --canary] */
#include "harness_io.h"

#include "ampk_kernels.h"

static int g_bad;

static void fail(const char *what, size_t n) {
    g_bad++;
    hx_puts(2, "[FAIL] guard ");
    hx_puts(2, what);
    hx_puts(2, " n=");
    hx_put_dec(2, n);
    hx_puts(2, "\n");
}

static float val(size_t i, size_t salt) {
    return (float)((int)((i * 37 + salt * 11) % 29) - 14) * 0.25f;
}

/* f32 dots of every length 1..40, both inputs at a guard page. */
static void check_dots(const ampk_tier *t) {
    for (size_t n = 1; n <= 40; n++) {
        float *x = hx_guarded(4 * n), *y = hx_guarded(4 * n);
        if (x == 0 || y == 0) { fail("allocation", n); return; }
        for (size_t i = 0; i < n; i++) { x[i] = val(i, n); y[i] = val(i, n + 1); }
        if (ampk_f32_bits(t->dot_f32(x, y, n)) != ampk_f32_bits(ampk_tier_scalar.dot_f32(x, y, n))) fail("dot_f32", n);
    }
}

/* A8_32 + Q8_0/Q4_0 L0, L1 and L2 (distinct tokens m=1,2,3,5,8,9 with guarded a_ptrs) at guard pages. */
static void check_blocks(const ampk_tier *t) {
    static uint8_t ref[3 * AMPK_A8_32_BYTES];
    for (size_t nb = 1; nb <= 3; nb++) {
        size_t k = 32 * nb;
        float *x = hx_guarded(4 * k);
        uint8_t *out = hx_guarded(AMPK_A8_32_BYTES * nb);
        uint8_t *w8 = hx_guarded(AMPK_Q8_0_BYTES * nb), *w4 = hx_guarded(AMPK_Q4_0_BYTES * nb);
        uint8_t *l1q8 = hx_guarded(nb * 128u), *l1q4 = hx_guarded(nb * 64u), *l1s = hx_guarded(nb * 8u);
        uint8_t *l2q8 = hx_guarded(nb * 256u), *l2q4 = hx_guarded(nb * 128u), *l2s = hx_guarded(nb * 16u);
        if (!x || !out || !w8 || !w4 || !l1q8 || !l1q4 || !l1s || !l2q8 || !l2q4 || !l2s) {
            fail("allocation", nb); return;
        }
        for (size_t i = 0; i < k; i++) x[i] = val(i, nb);
        for (size_t i = 0; i < AMPK_Q8_0_BYTES * nb; i++) w8[i] = (uint8_t)(i * 29 + 3);
        for (size_t i = 0; i < AMPK_Q4_0_BYTES * nb; i++) w4[i] = (uint8_t)(i * 53 + 5);
        for (size_t b = 0; b < nb; b++) {
            w8[b * AMPK_Q8_0_BYTES] = 0x00; w8[b * AMPK_Q8_0_BYTES + 1] = 0x3C;
            w4[b * AMPK_Q4_0_BYTES] = 0x00; w4[b * AMPK_Q4_0_BYTES + 1] = 0x38;
        }
        for (size_t i = 0; i < nb * 128u; i++) l1q8[i] = (uint8_t)(i * 13 + 1);
        for (size_t i = 0; i < nb * 64u; i++) l1q4[i] = (uint8_t)(i * 23 + 3);
        for (size_t i = 0; i < nb * 4u; i++) ampk_store_u16(l1s + 2 * i, ampk_f32_to_f16((float)((int)(i % 7) - 3) * 0.125f));
        for (size_t i = 0; i < nb * 256u; i++) l2q8[i] = (uint8_t)(i * 19 + 7);
        for (size_t i = 0; i < nb * 128u; i++) l2q4[i] = (uint8_t)(i * 31 + 11);
        for (size_t i = 0; i < nb * 8u; i++) ampk_store_u16(l2s + 2 * i, ampk_f32_to_f16((float)((int)(i % 9) - 4) * 0.125f));
        int rc = t->quant_a8_32(x, k, out), rr = ampk_tier_scalar.quant_a8_32(x, k, ref);
        if (rc != rr) fail("quant status", nb);
        for (size_t i = 0; i < AMPK_A8_32_BYTES * nb; i++) if (out[i] != ref[i]) { fail("quant bytes", nb); break; }
        if (ampk_f32_bits(t->dot_q8_0(w8, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q8_0(w8, ref, nb))) fail("dot_q8_0", nb);
        if (ampk_f32_bits(t->dot_q4_0(w4, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q4_0(w4, ref, nb))) fail("dot_q4_0", nb);
        float *l1o8 = hx_guarded(16u), *l1o4 = hx_guarded(16u), l1r8[4], l1r4[4];
        if (!l1o8 || !l1o4) { fail("l1 alloc", nb); return; }
        t->dot_q8_0_l1(l1q8, l1s, out, nb, l1o8); ampk_tier_scalar.dot_q8_0_l1(l1q8, l1s, ref, nb, l1r8);
        t->dot_q4_0_l1(l1q4, l1s, out, nb, l1o4); ampk_tier_scalar.dot_q4_0_l1(l1q4, l1s, ref, nb, l1r4);
        for (size_t j = 0; j < 4; j++) {
            if (ampk_f32_bits(l1o8[j]) != ampk_f32_bits(l1r8[j])) fail("dot_q8_0_l1", nb);
            if (ampk_f32_bits(l1o4[j]) != ampk_f32_bits(l1r4[j])) fail("dot_q4_0_l1", nb);
        }
        uint8_t *toks[9];
        for (size_t tk = 0; tk < 9; tk++) {
            toks[tk] = hx_guarded(AMPK_A8_32_BYTES * nb);
            if (!toks[tk]) { fail("l2 tok alloc", tk); return; }
            for (size_t i = 0; i < k; i++) x[i] = val(i, nb * 17 + tk + 1);
            ampk_tier_scalar.quant_a8_32(x, k, toks[tk]);
        }
        static const size_t ms[6] = {1, 2, 3, 5, 8, 9};
        for (size_t mi = 0; mi < 6; mi++) {
            size_t m = ms[mi];
            const uint8_t **ap = (const uint8_t **)hx_guarded(m * sizeof(const uint8_t *));
            float *go8 = hx_guarded(4u * 8u * m), *go4 = hx_guarded(4u * 8u * m);
            float *gl1 = hx_guarded(4u * 4u * m), *gl1q4 = hx_guarded(4u * 4u * m);
            float ro8[72], ro4[72], rl1[36], rl1q4[36];
            if (!ap || !go8 || !go4 || !gl1 || !gl1q4) { fail("l2 alloc", m); return; }
            for (size_t j = 0; j < m; j++) ap[j] = toks[j];
            t->dot_q8_0_l1_mt(l1q8, l1s, ap, m, nb, gl1); ampk_tier_scalar.dot_q8_0_l1_mt(l1q8, l1s, ap, m, nb, rl1);
            t->dot_q4_0_l1_mt(l1q4, l1s, ap, m, nb, gl1q4); ampk_tier_scalar.dot_q4_0_l1_mt(l1q4, l1s, ap, m, nb, rl1q4);
            for (size_t j = 0; j < 4u * m; j++) {
                if (ampk_f32_bits(gl1[j]) != ampk_f32_bits(rl1[j])) { fail("dot_q8_0_l1_mt", m); break; }
                if (ampk_f32_bits(gl1q4[j]) != ampk_f32_bits(rl1q4[j])) { fail("dot_q4_0_l1_mt", m); break; }
            }
            t->dot_q8_0_l2(l2q8, l2s, ap, m, nb, go8); ampk_tier_scalar.dot_q8_0_l2(l2q8, l2s, ap, m, nb, ro8);
            t->dot_q4_0_l2(l2q4, l2s, ap, m, nb, go4); ampk_tier_scalar.dot_q4_0_l2(l2q4, l2s, ap, m, nb, ro4);
            for (size_t j = 0; j < 8u * m; j++) {
                if (ampk_f32_bits(go8[j]) != ampk_f32_bits(ro8[j])) { fail("dot_q8_0_l2", m); break; }
                if (ampk_f32_bits(go4[j]) != ampk_f32_bits(ro4[j])) { fail("dot_q4_0_l2", m); break; }
            }
        }
    }
}

/* A8_256 + Q4_K/Q6_K L0 and L3 at trailing guard pages. */
static void check_kquants(const ampk_tier *t) {
    static uint8_t ref[2 * AMPK_A8_256_BYTES];
    for (size_t nb = 1; nb <= 2; nb++) {
        size_t k = 256u * nb;
        float *x = hx_guarded(4u * k);
        uint8_t *out = hx_guarded(AMPK_A8_256_BYTES * nb);
        uint8_t *w4k = hx_guarded(AMPK_Q4_K_BYTES * nb);
        uint8_t *w4kq = hx_guarded(AMPK_Q4_K_Q_BYTES * nb), *w4kh = hx_guarded(AMPK_Q4_K_HDR_BYTES * nb);
        uint8_t *w6k = hx_guarded(AMPK_Q6_K_BYTES * nb);
        uint8_t *w6kq = hx_guarded(AMPK_Q6_K_Q_BYTES * nb), *w6kh = hx_guarded(AMPK_Q6_K_HDR_BYTES * nb);
        if (!x || !out || !w4k || !w4kq || !w4kh || !w6k || !w6kq || !w6kh) { fail("kq alloc", nb); return; }
        for (size_t i = 0; i < k; i++) x[i] = val(i, nb + 5);
        for (size_t b = 0; b < nb; b++) {
            uint8_t *p4 = w4k + b * AMPK_Q4_K_BYTES;
            p4[0] = 0x00; p4[1] = 0x38; p4[2] = 0x00; p4[3] = 0x34;
            for (size_t i = 4; i < AMPK_Q4_K_BYTES; i++) p4[i] = (uint8_t)(i * 41 + b * 17);
            AMPK_MEMCPY(w4kh + b * AMPK_Q4_K_HDR_BYTES, p4, AMPK_Q4_K_HDR_BYTES);
            AMPK_MEMCPY(w4kq + b * AMPK_Q4_K_Q_BYTES, p4 + AMPK_Q4_K_HDR_BYTES, AMPK_Q4_K_Q_BYTES);
            uint8_t *p6 = w6k + b * AMPK_Q6_K_BYTES;
            for (size_t i = 0; i < 208; i++) p6[i] = (uint8_t)(i * 23 + b * 13);
            p6[208] = 0x00; p6[209] = 0x38;
            AMPK_MEMCPY(w6kq + b * AMPK_Q6_K_Q_BYTES, p6, AMPK_Q6_K_Q_BYTES);
            AMPK_MEMCPY(w6kh + b * AMPK_Q6_K_HDR_BYTES, p6 + AMPK_Q6_K_Q_BYTES, AMPK_Q6_K_HDR_BYTES);
        }
        int rc = t->quant_a8_256(x, k, out), rr = ampk_tier_scalar.quant_a8_256(x, k, ref);
        if (rc != rr) fail("quant256 status", nb);
        for (size_t i = 0; i < AMPK_A8_256_BYTES * nb; i++) if (out[i] != ref[i]) { fail("quant256 bytes", nb); break; }
        if (ampk_f32_bits(t->dot_q4_k(w4k, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q4_k(w4k, ref, nb))) fail("dot_q4_k", nb);
        if (ampk_f32_bits(t->dot_q4_k_l3(w4kq, w4kh, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q4_k(w4k, ref, nb))) fail("dot_q4_k_l3", nb);
        if (ampk_f32_bits(t->dot_q6_k(w6k, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q6_k(w6k, ref, nb))) fail("dot_q6_k", nb);
        if (ampk_f32_bits(t->dot_q6_k_l3(w6kq, w6kh, out, nb)) != ampk_f32_bits(ampk_tier_scalar.dot_q6_k(w6k, ref, nb))) fail("dot_q6_k_l3", nb);
        uint8_t *ktoks[16];
        for (size_t tk = 0; tk < 16u; tk++) {
            ktoks[tk] = hx_guarded(AMPK_A8_256_BYTES * nb);
            if (!ktoks[tk]) { fail("kq mt alloc", tk); return; }
            for (size_t i = 0; i < k; i++) x[i] = val(i, nb * 19 + tk + 3);
            ampk_tier_scalar.quant_a8_256(x, k, ktoks[tk]);
        }
        static const size_t kms[6] = {1, 2, 3, 4, 7, 16};
        uint8_t *w4kh4 = hx_guarded(4u * nb * AMPK_Q4_K_HDR_BYTES), *w4kq4 = hx_guarded(4u * nb * AMPK_Q4_K_Q_BYTES);
        uint8_t *w6kh4 = hx_guarded(4u * nb * AMPK_Q6_K_HDR_BYTES), *w6kq4 = hx_guarded(4u * nb * AMPK_Q6_K_Q_BYTES);
        uint8_t *w4kl0 = hx_guarded(4u * nb * AMPK_Q4_K_BYTES), *w6kl0 = hx_guarded(4u * nb * AMPK_Q6_K_BYTES);
        if (!w4kh4 || !w4kq4 || !w6kh4 || !w6kq4 || !w4kl0 || !w6kl0) { fail("kq 4r alloc", nb); return; }
        for (size_t r = 0; r < 4u; r++) {
            for (size_t i = 0; i < nb * AMPK_Q4_K_HDR_BYTES; i++) w4kh4[r * nb * AMPK_Q4_K_HDR_BYTES + i] = w4kh[i] ^ (uint8_t)(r * 0x17u);
            for (size_t i = 0; i < nb * AMPK_Q4_K_Q_BYTES; i++) w4kq4[r * nb * AMPK_Q4_K_Q_BYTES + i] = w4kq[i] ^ (uint8_t)(r * 0x29u);
            for (size_t i = 0; i < nb * AMPK_Q6_K_HDR_BYTES; i++) w6kh4[r * nb * AMPK_Q6_K_HDR_BYTES + i] = w6kh[i] ^ (uint8_t)(r * 0x13u);
            for (size_t i = 0; i < nb * AMPK_Q6_K_Q_BYTES; i++) w6kq4[r * nb * AMPK_Q6_K_Q_BYTES + i] = w6kq[i] ^ (uint8_t)(r * 0x31u);
            for (size_t b = 0; b < nb; b++) {
                uint8_t *h4 = w4kh4 + (r * nb + b) * AMPK_Q4_K_HDR_BYTES;
                const uint8_t *q4 = w4kq4 + (r * nb + b) * AMPK_Q4_K_Q_BYTES;
                h4[0] = w4kh[b * AMPK_Q4_K_HDR_BYTES]; h4[1] = w4kh[b * AMPK_Q4_K_HDR_BYTES + 1u];
                h4[2] = w4kh[b * AMPK_Q4_K_HDR_BYTES + 2u]; h4[3] = w4kh[b * AMPK_Q4_K_HDR_BYTES + 3u];
                uint8_t *d4 = w4kl0 + (r * nb + b) * AMPK_Q4_K_BYTES;
                for (size_t i = 0; i < 16u; i++) d4[i] = h4[i];
                for (size_t i = 0; i < 128u; i++) d4[16u + i] = q4[i];
                uint8_t *h6 = w6kh4 + (r * nb + b) * AMPK_Q6_K_HDR_BYTES;
                const uint8_t *q6 = w6kq4 + (r * nb + b) * AMPK_Q6_K_Q_BYTES;
                h6[16] = w6kh[b * AMPK_Q6_K_HDR_BYTES + 16u]; h6[17] = w6kh[b * AMPK_Q6_K_HDR_BYTES + 17u];
                uint8_t *d6 = w6kl0 + (r * nb + b) * AMPK_Q6_K_BYTES;
                for (size_t i = 0; i < 192u; i++) d6[i] = q6[i];
                for (size_t i = 0; i < 18u; i++) d6[192u + i] = h6[i];
            }
        }
        for (size_t mi = 0; mi < 6u; mi++) {
            size_t m = kms[mi];
            const uint8_t **ap = (const uint8_t **)hx_guarded(m * sizeof(const uint8_t *));
            float *g4 = hx_guarded(4u * m), *g6 = hx_guarded(4u * m), r4[16], r6[16];
            if (!ap || !g4 || !g6) { fail("kq mt out", m); return; }
            for (size_t j = 0; j < m; j++) ap[j] = ktoks[j];
            t->dot_q4_k_mt(w4kh, AMPK_Q4_K_HDR_BYTES, w4kq, AMPK_Q4_K_Q_BYTES, ap, m, nb, g4);
            ampk_tier_scalar.dot_q4_k_mt(w4kh, AMPK_Q4_K_HDR_BYTES, w4kq, AMPK_Q4_K_Q_BYTES, ap, m, nb, r4);
            t->dot_q6_k_mt(w6kh, AMPK_Q6_K_HDR_BYTES, w6kq, AMPK_Q6_K_Q_BYTES, ap, m, nb, g6);
            ampk_tier_scalar.dot_q6_k_mt(w6kh, AMPK_Q6_K_HDR_BYTES, w6kq, AMPK_Q6_K_Q_BYTES, ap, m, nb, r6);
            for (size_t j = 0; j < m; j++) {
                if (ampk_f32_bits(g4[j]) != ampk_f32_bits(r4[j])) { fail("dot_q4_k_mt", m); break; }
                if (ampk_f32_bits(g6[j]) != ampk_f32_bits(r6[j])) { fail("dot_q6_k_mt", m); break; }
            }
            if (t->dot_q4_k_4r) {
                float *g4r = hx_guarded(16u * m), *g4l0 = hx_guarded(16u * m);
                if (!g4r || !g4l0) { fail("q4k 4r out", m); return; }
                t->dot_q4_k_4r(w4kh4, AMPK_Q4_K_HDR_BYTES, nb * AMPK_Q4_K_HDR_BYTES,
                               w4kq4, AMPK_Q4_K_Q_BYTES, nb * AMPK_Q4_K_Q_BYTES, 1u, ap, m, nb, g4r);
                t->dot_q4_k_4r(w4kl0, AMPK_Q4_K_BYTES, nb * AMPK_Q4_K_BYTES,
                               w4kl0 + 16u, AMPK_Q4_K_BYTES, nb * AMPK_Q4_K_BYTES, 1u, ap, m, nb, g4l0);
                for (size_t r = 0; r < 4u; r++) {
                    for (size_t tk = 0; tk < m; tk++) {
                        float refv = ampk_tier_scalar.dot_q4_k_l3(w4kq4 + r * nb * AMPK_Q4_K_Q_BYTES,
                                                                  w4kh4 + r * nb * AMPK_Q4_K_HDR_BYTES, ap[tk], nb);
                        if (ampk_f32_bits(g4r[tk * 4u + r]) != ampk_f32_bits(refv)) { fail("dot_q4_k_4r", m); break; }
                        if (ampk_f32_bits(g4l0[tk * 4u + r]) != ampk_f32_bits(refv)) { fail("dot_q4_k_4r_l0", m); break; }
                    }
                }
            }
            if (t->dot_q6_k_4r) {
                float *g6r = hx_guarded(16u * m), *g6l0 = hx_guarded(16u * m);
                if (!g6r || !g6l0) { fail("q6k 4r out", m); return; }
                t->dot_q6_k_4r(w6kh4, AMPK_Q6_K_HDR_BYTES, nb * AMPK_Q6_K_HDR_BYTES,
                               w6kq4, AMPK_Q6_K_Q_BYTES, nb * AMPK_Q6_K_Q_BYTES, 1u, ap, m, nb, g6r);
                t->dot_q6_k_4r(w6kl0 + 192u, AMPK_Q6_K_BYTES, nb * AMPK_Q6_K_BYTES,
                               w6kl0, AMPK_Q6_K_BYTES, nb * AMPK_Q6_K_BYTES, 1u, ap, m, nb, g6l0);
                for (size_t r = 0; r < 4u; r++) {
                    for (size_t tk = 0; tk < m; tk++) {
                        float refv = ampk_tier_scalar.dot_q6_k_l3(w6kq4 + r * nb * AMPK_Q6_K_Q_BYTES,
                                                                  w6kh4 + r * nb * AMPK_Q6_K_HDR_BYTES, ap[tk], nb);
                        if (ampk_f32_bits(g6r[tk * 4u + r]) != ampk_f32_bits(refv)) { fail("dot_q6_k_4r", m); break; }
                        if (ampk_f32_bits(g6l0[tk * 4u + r]) != ampk_f32_bits(refv)) { fail("dot_q6_k_4r_l0", m); break; }
                    }
                }
            }
        }
    }
}

/* Zero-length calls with pointers right at a PROT_NONE guard page (or NULL) must touch zero bytes and return +0 / OK. */
static void check_zero_len(const ampk_tier *t) {
    void *guard = hx_guarded(0);
    if (guard == 0) { fail("allocation", 0); return; }
    const uint8_t *ap[2] = {(const uint8_t *)guard, (const uint8_t *)guard};
    float o8[72], o4[72];
    for (int i = 0; i < 72; i++) { o8[i] = 1.0f; o4[i] = 1.0f; }
    if (t->quant_a8_32((const float *)guard, 0, (uint8_t *)guard) != AMPK_OK) fail("quant k=0", 0);
    if (t->quant_a8_32(0, 0, 0) != AMPK_OK) fail("quant null k=0", 0);
    if (t->quant_a8_256((const float *)guard, 0, (uint8_t *)guard) != AMPK_OK) fail("quant256 k=0", 0);
    if (t->quant_a8_256(0, 0, 0) != AMPK_OK) fail("quant256 null k=0", 0);
    if (ampk_f32_bits(t->dot_q8_0((const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q8_0 nb=0", 0);
    if (ampk_f32_bits(t->dot_q8_0(0, 0, 0)) != 0u) fail("dot_q8_0 null nb=0", 0);
    if (ampk_f32_bits(t->dot_q4_0((const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q4_0 nb=0", 0);
    if (ampk_f32_bits(t->dot_q4_0(0, 0, 0)) != 0u) fail("dot_q4_0 null nb=0", 0);
    t->dot_q8_0_l1((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *)guard, 0, o8);
    t->dot_q4_0_l1((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *)guard, 0, o4);
    for (int i = 0; i < 4; i++) {
        if (ampk_f32_bits(o8[i]) != 0u) fail("l1 q8 nb=0", (size_t)i);
        if (ampk_f32_bits(o4[i]) != 0u) fail("l1 q4 nb=0", (size_t)i);
        o8[i] = 1.0f; o4[i] = 1.0f;
    }
    t->dot_q8_0_l1(0, 0, 0, 0, o8);
    t->dot_q4_0_l1(0, 0, 0, 0, o4);
    for (int i = 0; i < 4; i++) {
        if (ampk_f32_bits(o8[i]) != 0u) fail("l1 q8 null nb=0", (size_t)i);
        if (ampk_f32_bits(o4[i]) != 0u) fail("l1 q4 null nb=0", (size_t)i);
        o8[i] = 1.0f; o4[i] = 1.0f;
    }
    if (ampk_f32_bits(t->dot_q4_k((const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q4_k nb=0", 0);
    if (ampk_f32_bits(t->dot_q4_k(0, 0, 0)) != 0u) fail("dot_q4_k null nb=0", 0);
    if (ampk_f32_bits(t->dot_q4_k_l3((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q4_k_l3 nb=0", 0);
    if (ampk_f32_bits(t->dot_q4_k_l3(0, 0, 0, 0)) != 0u) fail("dot_q4_k_l3 null nb=0", 0);
    if (ampk_f32_bits(t->dot_q6_k((const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q6_k nb=0", 0);
    if (ampk_f32_bits(t->dot_q6_k(0, 0, 0)) != 0u) fail("dot_q6_k null nb=0", 0);
    if (ampk_f32_bits(t->dot_q6_k_l3((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *)guard, 0)) != 0u) fail("dot_q6_k_l3 nb=0", 0);
    if (ampk_f32_bits(t->dot_q6_k_l3(0, 0, 0, 0)) != 0u) fail("dot_q6_k_l3 null nb=0", 0);
    t->dot_q8_0_l1_mt((const uint8_t *)guard, (const uint8_t *)guard, ap, 0, 2, (float *)guard);
    t->dot_q8_0_l1_mt(0, 0, 0, 0, 2, 0);
    t->dot_q8_0_l1_mt((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *const *)guard, 2, 0, o8);
    for (int i = 0; i < 8; i++) {
        if (ampk_f32_bits(o8[i]) != 0u) fail("l1_mt nb=0", (size_t)i);
        o8[i] = 1.0f;
    }
    t->dot_q4_0_l1_mt((const uint8_t *)guard, (const uint8_t *)guard, ap, 0, 2, (float *)guard);
    t->dot_q4_0_l1_mt(0, 0, 0, 0, 2, 0);
    t->dot_q4_0_l1_mt((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *const *)guard, 2, 0, o4 + 8);
    for (int i = 0; i < 8; i++) {
        if (ampk_f32_bits(o4[8 + i]) != 0u) fail("l1q4_mt nb=0", (size_t)i);
        o4[8 + i] = 1.0f;
    }
    t->dot_q4_k_mt((const uint8_t *)guard, 16, (const uint8_t *)guard, 128, ap, 0, 2, (float *)guard);
    t->dot_q4_k_mt(0, 16, 0, 128, 0, 2, 0, o4);
    t->dot_q6_k_mt((const uint8_t *)guard, 18, (const uint8_t *)guard, 192, ap, 0, 2, (float *)guard);
    t->dot_q6_k_mt(0, 18, 0, 192, 0, 2, 0, o4 + 2);
    for (int i = 0; i < 4; i++) {
        if (ampk_f32_bits(o4[i]) != 0u) fail("qk_mt nb=0", (size_t)i);
        o4[i] = 1.0f;
    }
    if (t->dot_q4_k_4r) {
        t->dot_q4_k_4r((const uint8_t *)guard, 16, 32, (const uint8_t *)guard, 128, 256, 0, ap, 8, 2, (float *)guard);
        t->dot_q4_k_4r((const uint8_t *)guard, 16, 32, (const uint8_t *)guard, 128, 256, 2, ap, 0, 2, (float *)guard);
        for (int i = 0; i < 16; i++) o4[i] = 1.0f;
        t->dot_q4_k_4r(0, 16, 32, 0, 128, 256, 2, 0, 2, 0, o4);
        for (int i = 0; i < 16; i++) {
            if (ampk_f32_bits(o4[i]) != 0u) fail("q4k_4r nb=0", (size_t)i);
            o4[i] = 1.0f;
        }
    }
    if (t->dot_q6_k_4r) {
        t->dot_q6_k_4r((const uint8_t *)guard, 18, 36, (const uint8_t *)guard, 192, 384, 0, ap, 8, 2, (float *)guard);
        t->dot_q6_k_4r((const uint8_t *)guard, 18, 36, (const uint8_t *)guard, 192, 384, 2, ap, 0, 2, (float *)guard);
        for (int i = 0; i < 16; i++) o4[i] = 1.0f;
        t->dot_q6_k_4r(0, 18, 36, 0, 192, 384, 2, 0, 2, 0, o4);
        for (int i = 0; i < 16; i++) {
            if (ampk_f32_bits(o4[i]) != 0u) fail("q6k_4r nb=0", (size_t)i);
            o4[i] = 1.0f;
        }
    }
    if (t->dot_q8_0_l2_rg) {
        t->dot_q8_0_l2_rg((const uint8_t *)guard, (const uint8_t *)guard, 512, 32, 0, ap, 4, 2, (float *)guard);
        t->dot_q8_0_l2_rg((const uint8_t *)guard, (const uint8_t *)guard, 512, 32, 2, ap, 0, 2, (float *)guard);
        for (int i = 0; i < 64; i++) o8[i] = 1.0f;
        t->dot_q8_0_l2_rg(0, 0, 512, 32, 2, 0, 4, 0, o8);
        for (int i = 0; i < 64; i++) {
            if (ampk_f32_bits(o8[i]) != 0u) fail("q8_l2_rg nb=0", (size_t)i);
            o8[i] = 1.0f;
        }
    }
    t->dot_q8_0_l2((const uint8_t *)guard, (const uint8_t *)guard, ap, 0, 2, (float *)guard);
    t->dot_q4_0_l2((const uint8_t *)guard, (const uint8_t *)guard, ap, 0, 2, (float *)guard);
    t->dot_q8_0_l2(0, 0, 0, 0, 2, 0);
    t->dot_q4_0_l2(0, 0, 0, 0, 2, 0);
    t->dot_q8_0_l2((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *const *)guard, 2, 0, o8);
    t->dot_q4_0_l2((const uint8_t *)guard, (const uint8_t *)guard, (const uint8_t *const *)guard, 2, 0, o4);
    for (int i = 0; i < 16; i++) {
        if (ampk_f32_bits(o8[i]) != 0u) fail("l2 q8 nb=0", (size_t)i);
        if (ampk_f32_bits(o4[i]) != 0u) fail("l2 q4 nb=0", (size_t)i);
        o8[i] = 1.0f; o4[i] = 1.0f;
    }
    t->dot_q8_0_l2(0, 0, 0, 9, 0, o8);
    t->dot_q4_0_l2(0, 0, 0, 9, 0, o4);
    for (int i = 0; i < 72; i++) {
        if (ampk_f32_bits(o8[i]) != 0u) fail("l2 q8 null m=9 nb=0", (size_t)i);
        if (ampk_f32_bits(o4[i]) != 0u) fail("l2 q4 null m=9 nb=0", (size_t)i);
    }
    if (ampk_f32_bits(t->dot_f32((const float *)guard, (const float *)guard, 0)) != 0u) fail("dot_f32 n=0", 0);
    if (ampk_f32_bits(t->dot_f32(0, 0, 0)) != 0u) fail("dot_f32 null n=0", 0);
    if (hx_guarded(~(size_t)0) != 0) fail("wrap", 0);
    if (hx_guarded_lead(~(size_t)0) != 0) fail("wrap_lead", 0);
}

static void fill_bytes(uint8_t *p, size_t n, uint32_t seed) {
    for (size_t i = 0u; i < n; i++) p[i] = (uint8_t)((i * 73u + seed * 19u + (i >> 3) * 11u) & 0xFFu);
}

/* Check batched Q8_0 Layout-2 I8MM kernel across K_TILE=16 boundaries ((1,1), (3,1), (17,8),
 * (32,16), (35,8), (33,9)) for m={4,8} (and m={1,5} on n_rg={1,9}) plus b0..b32 cancellation. */
static void check_rg_q8(const ampk_tier *t) {
    const ampk_tier *ref = &ampk_tier_scalar;
    if (t->dot_q8_0_4r) {
        float *o4g = hx_guarded(4u * sizeof(float));
        for (int i = 0; i < 4; i++) o4g[i] = 1.0f;
        t->dot_q8_0_4r(0, 0, 0, 0, o4g);
        for (int i = 0; i < 4; i++) {
            if (ampk_f32_bits(o4g[i]) != 0u) fail("q8_0_4r nb=0", (size_t)i);
        }
        const size_t nbs4[4] = {1u, 2u, 3u, 28u};
        for (int bi = 0; bi < 4; bi++) {
            size_t nb = nbs4[bi], rs = nb * AMPK_Q8_0_BYTES;
            uint8_t *w4 = hx_guarded(4u * rs), *a4 = hx_guarded(nb * AMPK_A8_32_BYTES);
            fill_bytes(w4, 4u * rs, 71u + (uint32_t)bi * 17u);
            fill_bytes(a4, nb * AMPK_A8_32_BYTES, 97u + (uint32_t)bi * 11u);
            for (size_t r = 0u; r < 4u; r++) {
                for (size_t b = 0u; b < nb; b++) {
                    uint16_t d = (r == 0u && b == 0u) ? 0x8000u : (uint16_t)(0x3300u + ((r + b) & 7u) * 0x0080u);
                    ampk_store_u16(w4 + r * rs + b * AMPK_Q8_0_BYTES, d);
                    if (r == 1u && b == 0u) for (size_t j = 0u; j < 32u; j++) w4[r * rs + 2u + j] = 0x80u;
                }
            }
            for (size_t b = 0u; b < nb; b++) {
                uint16_t d = (b == 1u) ? 0x8000u : (uint16_t)(0x3400u + (b & 7u) * 0x0080u);
                ampk_store_u16(a4 + b * AMPK_A8_32_BYTES, d);
                if (b == 0u) for (size_t j = 0u; j < 32u; j++) a4[4u + j] = 0x80u;
            }
            t->dot_q8_0_4r(w4, rs, a4, nb, o4g);
            for (size_t r = 0u; r < 4u; r++) {
                float wref = ref->dot_q8_0(w4 + r * rs, a4, nb);
                if (ampk_f32_bits(o4g[r]) != ampk_f32_bits(wref)) fail("dot_q8_0_4r parity", (size_t)bi * 4u + r);
            }
        }
    }
    if (!t->dot_q8_0_l2_rg) return;
    const size_t nbs[6] = {1u, 3u, 17u, 32u, 35u, 33u};
    const size_t rgs[6] = {1u, 1u, 8u, 16u, 8u, 9u};
    const size_t ms[4] = {1u, 4u, 5u, 8u};
    for (int bi = 0; bi < 6; bi++) {
        size_t nb = nbs[bi], n_rg = rgs[bi], q_rg = nb * 256u, s_rg = nb * 16u;
        uint8_t *wq = hx_guarded(n_rg * q_rg), *ws = hx_guarded(n_rg * s_rg);
        uint8_t *ab[8];
        const uint8_t *ap[8];
        for (size_t tk = 0u; tk < 8u; tk++) {
            ab[tk] = hx_guarded(nb * AMPK_A8_32_BYTES);
            ap[tk] = ab[tk];
            fill_bytes(ab[tk], nb * AMPK_A8_32_BYTES, 17u + (uint32_t)tk * 31u + (uint32_t)bi * 7u);
            for (size_t b = 0u; b < nb; b++) {
                uint16_t d = (uint16_t)(0x3400u + ((b + tk) & 7u) * 0x0080u);
                ampk_store_u16(ab[tk] + b * AMPK_A8_32_BYTES, d);
            }
        }
        fill_bytes(wq, n_rg * q_rg, 41u + (uint32_t)bi * 13u);
        for (size_t i = 0u; i < n_rg * nb * 8u; i++) {
            uint16_t d = (uint16_t)(0x3300u + (i & 15u) * 0x0040u);
            ampk_store_u16(ws + i * 2u, d);
        }
        for (int mi = 0; mi < 4; mi++) {
            size_t m = ms[mi];
            if (m != 4u && m != 8u && n_rg != 1u && n_rg != 9u) continue;
            float *got = hx_guarded(n_rg * m * 8u * sizeof(float));
            float *want = hx_guarded(m * 8u * sizeof(float));
            t->dot_q8_0_l2_rg(wq, ws, q_rg, s_rg, n_rg, ap, m, nb, got);
            for (size_t rg = 0u; rg < n_rg; rg++) {
                ref->dot_q8_0_l2(wq + rg * q_rg, ws + rg * s_rg, ap, m, nb, want);
                for (size_t k = 0u; k < m * 8u; k++) {
                    if (ampk_f32_bits(got[rg * m * 8u + k]) != ampk_f32_bits(want[k])) {
                        fail("dot_q8_0_l2_rg parity", rg * 1000u + k);
                    }
                }
            }
        }
    }
    /* Multi-tile even/odd cancellation trap across K_TILE=16 (nb=33): b0=+2^24, b1=+1, b32=-2^24 -> exact 1.0f. */
    size_t nb = 33u, q_rg = nb * 256u, s_rg = nb * 16u;
    uint8_t *wq = hx_guarded(q_rg), *ws = hx_guarded(s_rg);
    uint8_t *ab[4];
    const uint8_t *ap[4];
    for (size_t i = 0u; i < q_rg; i++) wq[i] = 0u;
    for (size_t i = 0u; i < s_rg; i++) ws[i] = 0u;
    for (size_t tk = 0u; tk < 4u; tk++) {
        ab[tk] = hx_guarded(nb * AMPK_A8_32_BYTES);
        ap[tk] = ab[tk];
        for (size_t i = 0u; i < nb * AMPK_A8_32_BYTES; i++) ab[tk][i] = 0u;
        ampk_store_u16(ab[tk] + 0u * AMPK_A8_32_BYTES, 0x6C00u);  /* 2^12 */
        ab[tk][0u * AMPK_A8_32_BYTES + 4u] = 1u;
        ampk_store_u16(ab[tk] + 1u * AMPK_A8_32_BYTES, 0x3C00u);  /* 1.0 */
        ab[tk][1u * AMPK_A8_32_BYTES + 4u] = 1u;
        ampk_store_u16(ab[tk] + 32u * AMPK_A8_32_BYTES, 0x6C00u); /* 2^12 */
        ab[tk][32u * AMPK_A8_32_BYTES + 4u] = 1u;
    }
    ampk_store_u16(ws + 0u * 16u, 0x6C00u); wq[0u * 256u] = 1u;                  /* +2^24 */
    ampk_store_u16(ws + 1u * 16u, 0x3C00u); wq[1u * 256u] = 1u;                  /* +1.0 */
    ampk_store_u16(ws + 32u * 16u, 0x6C00u); wq[32u * 256u] = (uint8_t)(int8_t)-1; /* -2^24 */
    float *got = hx_guarded(4u * 8u * sizeof(float)), want[32];
    t->dot_q8_0_l2_rg(wq, ws, q_rg, s_rg, 1u, ap, 4u, nb, got);
    ref->dot_q8_0_l2(wq, ws, ap, 4u, nb, want);
    for (size_t tk = 0u; tk < 4u; tk++) {
        if (ampk_f32_bits(got[tk * 8u]) != ampk_f32_bits(1.0f) ||
            ampk_f32_bits(got[tk * 8u]) != ampk_f32_bits(want[tk * 8u])) {
            fail("dot_q8_0_l2_rg cancel", tk);
        }
    }
}

/* Check batched Q4_K/Q6_K 4-row kernels across n_rg={5,16,17}, Q6_K extremes (0/63, -128/127),
 * and isolated Q4_K subgroup scale transpose lanes. */
static void check_rg_qk(const ampk_tier *t) {
    const ampk_tier *ref = &ampk_tier_scalar;
    if (!t->dot_q4_k_4r && !t->dot_q6_k_4r) return;
    {
        const size_t nb = 3u;
        const size_t n_rgs[3] = {5u, 16u, 17u};
        uint8_t *ab[9];
        const uint8_t *ap[9];
        for (size_t tk = 0u; tk < 9u; tk++) {
            /* Odd-align even tokens (incl. tk=0 for m=1 decode) so ab[tk] is genuinely odd-addressed
             * (hx_guarded(bytes) returns guard_page - bytes; odd skew yields guard_page - (828+1) == 3 mod 4),
             * while odd tokens sit flush against the trailing guard page. */
            size_t skew = (tk + 1u) & 1u;
            ab[tk] = hx_guarded(nb * AMPK_A8_256_BYTES + skew);
            if (((uintptr_t)ab[tk] & 1u) != skew) fail("a8_256 alignment skew", tk);
            ap[tk] = ab[tk];
            fill_bytes(ab[tk], nb * AMPK_A8_256_BYTES, 73u + (uint32_t)tk * 19u);
            for (size_t s = 0u; s < nb; s++) {
                float df = 0.015625f * (float)(1u + ((s + tk) & 7u));
                ampk_store_u32(ab[tk] + s * AMPK_A8_256_BYTES, ampk_f32_bits(df));
            }
        }
        for (int gi = 0; gi < 3; gi++) {
            size_t n_rg = n_rgs[gi];
            const size_t ms[3] = {1u, 8u, 9u};
            if (t->dot_q4_k_4r) {
                size_t hrs = nb * AMPK_Q4_K_HDR_BYTES, qrs = nb * AMPK_Q4_K_Q_BYTES;
                uint8_t *hb = hx_guarded(n_rg * 4u * hrs), *qb = hx_guarded(n_rg * 4u * qrs);
                fill_bytes(hb, n_rg * 4u * hrs, 101u + (uint32_t)gi); fill_bytes(qb, n_rg * 4u * qrs, 103u + (uint32_t)gi);
                for (size_t r = 0u; r < n_rg * 4u; r++) {
                    for (size_t s = 0u; s < nb; s++) {
                        uint8_t *h = hb + r * hrs + s * AMPK_Q4_K_HDR_BYTES;
                        ampk_store_u16(h, (uint16_t)(0x3400u + ((r + s) & 7u) * 0x0040u));
                        ampk_store_u16(h + 2u, (uint16_t)(0x3200u + ((r * 3u + s) & 7u) * 0x0040u));
                    }
                }
                for (int mi = 0; mi < 3; mi++) {
                    size_t m = ms[mi];
                    if (n_rg > 5u && m != 8u) continue;
                    float *got = hx_guarded(n_rg * m * 4u * sizeof(float));
                    t->dot_q4_k_4r(hb, AMPK_Q4_K_HDR_BYTES, hrs, qb, AMPK_Q4_K_Q_BYTES, qrs, n_rg, ap, m, nb, got);
                    for (size_t rg = 0u; rg < n_rg; rg++) {
                        for (size_t r = 0u; r < 4u; r++) {
                            float want[9];
                            ref->dot_q4_k_mt(hb + (rg * 4u + r) * hrs, AMPK_Q4_K_HDR_BYTES,
                                             qb + (rg * 4u + r) * qrs, AMPK_Q4_K_Q_BYTES, ap, m, nb, want);
                            for (size_t tk = 0u; tk < m; tk++) {
                                if (ampk_f32_bits(got[(rg * m + tk) * 4u + r]) != ampk_f32_bits(want[tk])) {
                                    fail("dot_q4_k_4r_rg parity", rg * 100u + tk * 4u + r);
                                }
                            }
                        }
                    }
                }
            }
            if (t->dot_q6_k_4r) {
                size_t hrs = nb * AMPK_Q6_K_HDR_BYTES, qrs = nb * AMPK_Q6_K_Q_BYTES;
                uint8_t *hb = hx_guarded(n_rg * 4u * hrs), *qb = hx_guarded(n_rg * 4u * qrs);
                fill_bytes(hb, n_rg * 4u * hrs, 131u + (uint32_t)gi); fill_bytes(qb, n_rg * 4u * qrs, 137u + (uint32_t)gi);
                for (size_t r = 0u; r < n_rg * 4u; r++) {
                    for (size_t s = 0u; s < nb; s++) {
                        ampk_store_u16(hb + r * hrs + s * AMPK_Q6_K_HDR_BYTES + 16u,
                                       (uint16_t)(0x3400u + ((r + s) & 7u) * 0x0040u));
                    }
                }
                for (int mi = 0; mi < 3; mi++) {
                    size_t m = ms[mi];
                    if (n_rg > 5u && m != 8u) continue;
                    float *got = hx_guarded(n_rg * m * 4u * sizeof(float));
                    t->dot_q6_k_4r(hb, AMPK_Q6_K_HDR_BYTES, hrs, qb, AMPK_Q6_K_Q_BYTES, qrs, n_rg, ap, m, nb, got);
                    for (size_t rg = 0u; rg < n_rg; rg++) {
                        for (size_t r = 0u; r < 4u; r++) {
                            float want[9];
                            ref->dot_q6_k_mt(hb + (rg * 4u + r) * hrs, AMPK_Q6_K_HDR_BYTES,
                                             qb + (rg * 4u + r) * qrs, AMPK_Q6_K_Q_BYTES, ap, m, nb, want);
                            for (size_t tk = 0u; tk < m; tk++) {
                                if (ampk_f32_bits(got[(rg * m + tk) * 4u + r]) != ampk_f32_bits(want[tk])) {
                                    fail("dot_q6_k_4r_rg parity", rg * 100u + tk * 4u + r);
                                }
                            }
                        }
                    }
                }
            }
        }
        /* Extreme Q6_K boundary (quants 0 and 63, acts -128 and 127, scales -128 and 127) + isolated Q4_K scale lanes. */
        if (t->dot_q6_k_4r) {
            uint8_t *hb = hx_guarded(4u * AMPK_Q6_K_HDR_BYTES), *qb = hx_guarded(4u * AMPK_Q6_K_Q_BYTES);
            uint8_t *ex_ab[8]; const uint8_t *ex_ap[8];
            for (size_t tk = 0u; tk < 8u; tk++) {
                ex_ab[tk] = hx_guarded(AMPK_A8_256_BYTES); ex_ap[tk] = ex_ab[tk];
                ampk_store_u32(ex_ab[tk], ampk_f32_bits(1.0f));
                for (size_t i = 20u; i < AMPK_A8_256_BYTES; i++) ex_ab[tk][i] = (uint8_t)((tk & 1u) ? 0x80u : 0x7Fu);
            }
            for (size_t r = 0u; r < 4u; r++) {
                uint8_t qv = (r & 1u) ? 0xFFu : 0x00u;
                for (size_t i = 0u; i < AMPK_Q6_K_Q_BYTES; i++) qb[r * AMPK_Q6_K_Q_BYTES + i] = qv;
                for (size_t i = 0u; i < 16u; i++) hb[r * AMPK_Q6_K_HDR_BYTES + i] = (uint8_t)((r >= 2u) ? 0x80u : 0x7Fu);
                ampk_store_u16(hb + r * AMPK_Q6_K_HDR_BYTES + 16u, 0x3C00u);
            }
            float *got = hx_guarded(8u * 4u * sizeof(float));
            t->dot_q6_k_4r(hb, AMPK_Q6_K_HDR_BYTES, AMPK_Q6_K_HDR_BYTES, qb, AMPK_Q6_K_Q_BYTES, AMPK_Q6_K_Q_BYTES, 1u, ex_ap, 8u, 1u, got);
            for (size_t r = 0u; r < 4u; r++) {
                float want[8];
                ref->dot_q6_k_mt(hb + r * AMPK_Q6_K_HDR_BYTES, AMPK_Q6_K_HDR_BYTES, qb + r * AMPK_Q6_K_Q_BYTES, AMPK_Q6_K_Q_BYTES, ex_ap, 8u, 1u, want);
                for (size_t tk = 0u; tk < 8u; tk++) {
                    if (ampk_f32_bits(got[tk * 4u + r]) != ampk_f32_bits(want[tk])) fail("dot_q6_k_4r extreme", tk * 4u + r);
                }
            }
        }
        if (t->dot_q4_k_4r) {
            uint8_t *hb = hx_guarded(4u * AMPK_Q4_K_HDR_BYTES), *qb = hx_guarded(4u * AMPK_Q4_K_Q_BYTES);
            for (size_t i = 0u; i < 4u * AMPK_Q4_K_Q_BYTES; i++) qb[i] = 0x11u;
            for (size_t r = 0u; r < 4u; r++) {
                uint8_t *h = hb + r * AMPK_Q4_K_HDR_BYTES;
                ampk_store_u16(h, 0x3C00u); ampk_store_u16(h + 2u, 0x0000u);
                for (size_t j = 0u; j < 12u; j++) h[4u + j] = (uint8_t)((r * 13u + j * 5u + 3u) & 0x3Fu);
            }
            for (unsigned sg = 0u; sg < 8u; sg++) {
                uint8_t *sg_ab[8]; const uint8_t *sg_ap[8];
                for (size_t tk = 0u; tk < 8u; tk++) {
                    sg_ab[tk] = hx_guarded(AMPK_A8_256_BYTES); sg_ap[tk] = sg_ab[tk];
                    for (size_t i = 0u; i < AMPK_A8_256_BYTES; i++) sg_ab[tk][i] = 0u;
                    ampk_store_u32(sg_ab[tk], ampk_f32_bits(1.0f));
                    sg_ab[tk][20u + sg * 32u] = (uint8_t)(tk + 1u);
                }
                float *got = hx_guarded(8u * 4u * sizeof(float));
                t->dot_q4_k_4r(hb, AMPK_Q4_K_HDR_BYTES, AMPK_Q4_K_HDR_BYTES, qb, AMPK_Q4_K_Q_BYTES, AMPK_Q4_K_Q_BYTES, 1u, sg_ap, 8u, 1u, got);
                for (size_t r = 0u; r < 4u; r++) {
                    float want[8];
                    ref->dot_q4_k_mt(hb + r * AMPK_Q4_K_HDR_BYTES, AMPK_Q4_K_HDR_BYTES, qb + r * AMPK_Q4_K_Q_BYTES, AMPK_Q4_K_Q_BYTES, sg_ap, 8u, 1u, want);
                    for (size_t tk = 0u; tk < 8u; tk++) {
                        if (ampk_f32_bits(got[tk * 4u + r]) != ampk_f32_bits(want[tk])) fail("dot_q4_k_4r sc_lane", sg * 32u + tk * 4u + r);
                    }
                }
            }
        }
    }
}

int hx_main(int argc, char **argv) {
    if (argc > 1 && argv[1][0] == '-') {
        volatile float *x = hx_guarded(4);
        if (x == 0) { hx_puts(2, "[FAIL] guard canary: no guard page could be set up\n"); return 3; }
        x[0] = 1.0f;
        hx_puts(1, "guard canary armed\n");
        float past = x[1];
        hx_puts(1, past == 0.0f ? "guard canary read zero\n" : "guard canary read a value\n");
        return 0;
    }
    const ampk_tier *t = ampk_find_tier(argc > 1 ? argv[1] : "scalar");
    if (t == 0) { hx_puts(2, "[FAIL] guard: unknown or unavailable tier\n"); return 2; }
    check_zero_len(t);
    check_dots(t);
    check_blocks(t);
    check_kquants(t);
    check_rg_q8(t);
    check_rg_qk(t);
    if (g_bad != 0) return 1;
    hx_puts(1, "[PASS] guard: every input and output at a guard page, no fault, every result equal to scalar (tier ");
    hx_puts(1, t->name);
    hx_puts(1, ")\n");
    return 0;
}
