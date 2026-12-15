/*
 * tests/touch/test_wave1b_core.c -- Phase 1B C11 core engine test suite
 * (TOUCH 3, 4, 5.3) for ext/touch/core/am_{codec,vm,layout,reconcile,
 * reload,runtime}.c.
 *
 * Contains a tiny in-test AMBC v1 assembler so every app under test is real
 * verified bytecode executed by am_vm.c through the public am_app_* FSM.
 *
 * Covers: LIS move planning (exhaustive permutations 0..5 at kernel AND full
 * pipeline level + canonical cases), Flexbox freeze/shrink/gap remainder,
 * SCROLL_VIEW content height + scale-aware overflow, LazyList windowing
 * (kernel + pipeline: VIEWPORT_ROWS, NO_ROW_RENDERER, sub-row frame shrink),
 * two-space old-gen compaction (commit / abort / OOM mid-compaction with a
 * zero-dangling-pointer heap walk), direct snapshot recovery, AMBC verifier
 * positive / negative corpus, VM opcodes + fuel / stack / depth traps, State
 * conformance, measure_env_gen multi-round suspension, TEXT_FIELD rev gate,
 * QUARANTINE_ASYNC + EFFECTS_PENDING, mutual HMAC hot reload + migration,
 * and owner-thread / reentrancy guards.
 *
 * Build (hosted, links pthread):
 *   clang -std=c11 -Iext/touch/core tests/touch/test_wave1b_core.c \
 *     ext/touch/core/am_{codec,vm,layout,reconcile,reload,runtime}.c -lpthread
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#include <pthread.h>
#include "am_runtime.h"

/* ========================================================================= */
/* Minimal check framework                                                   */
/* ========================================================================= */

static int g_fail = 0;
static int g_checks = 0;

#define CHECK(c) do { g_checks++; if (!(c)) { g_fail++; \
    fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
#define CHECK_EQ(a, b) do { long long _a = (long long)(a), _b = (long long)(b); g_checks++; \
    if (_a != _b) { g_fail++; fprintf(stderr, "FAIL %s:%d: %s == %s (%lld vs %lld)\n", \
    __FILE__, __LINE__, #a, #b, _a, _b); } } while (0)
#define REQUIRE(c) do { if (!(c)) { fprintf(stderr, "FATAL %s:%d: %s\n", __FILE__, __LINE__, #c); \
    exit(2); } } while (0)

/* ========================================================================= */
/* AMBC v1 assembler                                                         */
/* ========================================================================= */

#define BC_MAX_FN    64
#define BC_MAX_CONST 256
#define BC_MAX_STR   128

typedef struct {
    uint32_t code[1024];
    uint32_t n;
    uint16_t arity, locals;
} BFn;

typedef struct {
    uint8_t  consts[BC_MAX_CONST * 12];
    uint32_t nconst;
    uint8_t *pool;
    uint32_t pool_len, pool_cap;
    uint32_t str_off[BC_MAX_STR], str_len[BC_MAX_STR];
    uint32_t nstr;
    BFn      fn[BC_MAX_FN];
    uint32_t nfn;
    uint8_t  desc[512];
    uint32_t desc_len;
    uint32_t cap_mask;
    uint16_t e_init, e_update, e_view, e_migrate, e_row;
} Bc;

static Bc *bc_new(void) {
    Bc *b = (Bc *)calloc(1, sizeof(Bc));
    REQUIRE(b != NULL);
    b->e_migrate = AM_BC_ENTRY_ABSENT;
    b->e_row = AM_BC_ENTRY_ABSENT;
    return b;
}

static void bc_free(Bc *b) {
    free(b->pool);
    free(b);
}

static void bc_desc(Bc *b, const uint8_t *d, uint32_t n) {
    memcpy(b->desc, d, n);
    b->desc_len = n;
}

static BFn *bc_fn(Bc *b, uint16_t arity, uint16_t locals, uint16_t *idx) {
    REQUIRE(b->nfn < BC_MAX_FN);
    BFn *f = &b->fn[b->nfn];
    f->arity = arity;
    f->locals = locals;
    if (idx != NULL) *idx = (uint16_t)b->nfn;
    b->nfn += 1U;
    return f;
}

static uint16_t bc_const(Bc *b, uint8_t kind, int64_t payload) {
    REQUIRE(b->nconst < BC_MAX_CONST);
    uint8_t *c = b->consts + 12U * b->nconst;
    memset(c, 0, 12);
    c[0] = kind;
    am_wr_i64(c + 4, payload);
    return (uint16_t)b->nconst++;
}

static uint16_t bc_str(Bc *b, const void *s, uint32_t len) {
    REQUIRE(b->nstr < BC_MAX_STR);
    if (b->pool_len + len > b->pool_cap) {
        uint32_t nc = (b->pool_cap + len) * 2U + 64U;
        b->pool = (uint8_t *)realloc(b->pool, nc);
        REQUIRE(b->pool != NULL);
        b->pool_cap = nc;
    }
    if (len) memcpy(b->pool + b->pool_len, s, len);
    b->str_off[b->nstr] = b->pool_len;
    b->str_len[b->nstr] = len;
    b->pool_len += len;
    uint32_t si = b->nstr++;
    return bc_const(b, AM_CONST_STR, (int64_t)si);
}

static void E(BFn *f, uint32_t w) {
    REQUIRE(f->n < 1024);
    f->code[f->n++] = w;
}

#define ABC(op, a, bb, c) am_bc_enc_abc((uint8_t)(op), (uint8_t)(a), (uint8_t)(bb), (uint8_t)(c))

static void ld(Bc *b, BFn *f, uint8_t r, int64_t v) {
    if (v >= -32768 && v <= 32767) E(f, am_bc_enc_ad_s16(AM_OP_LOAD_IMM, r, (int16_t)v));
    else E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, r, bc_const(b, AM_CONST_I59, v)));
}
static void lds(Bc *b, BFn *f, uint8_t r, const char *s) {
    E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, r, bc_str(b, s, (uint32_t)strlen(s))));
}
static void ldc(BFn *f, uint8_t r, uint16_t c) { E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, r, c)); }
static void mov(BFn *f, uint8_t a, uint8_t s) { E(f, ABC(AM_OP_MOV, a, s, 0)); }
static void nil(BFn *f, uint8_t a) { E(f, ABC(AM_OP_LOAD_NIL, a, 0, 0)); }
static void ret(BFn *f, uint8_t a) { E(f, ABC(AM_OP_RET, a, 0, 0)); }
static void op3(BFn *f, uint8_t op, uint8_t a, uint8_t x, uint8_t y) { E(f, ABC(op, a, x, y)); }
static void prim(BFn *f, uint8_t a, uint8_t base, uint8_t id) { E(f, ABC(AM_OP_PRIM, a, base, id)); }
static void cons(BFn *f, uint8_t a, uint8_t base) { prim(f, a, base, AM_PRIM_CONS); }
static void mkvec(BFn *f, uint8_t a, uint8_t base, uint8_t n) { E(f, ABC(AM_OP_MAKE_VEC, a, base, n)); }
static void vnode(BFn *f, uint8_t a, uint8_t base, uint8_t n) { E(f, ABC(AM_OP_MAKE_VNODE, a, base, n)); }
static void sget(BFn *f, uint8_t a, uint8_t s, uint8_t idx) { E(f, ABC(AM_OP_STRUCT_GET, a, s, idx)); }
static void call(BFn *f, uint8_t dst, uint8_t base, uint16_t fn) { E(f, am_bc_enc_call(AM_OP_CALL, dst, base, fn)); }
static void tcall(BFn *f, uint8_t base, uint16_t fn) { E(f, am_bc_enc_call(AM_OP_TAIL_CALL, 0, base, fn)); }
static uint32_t jif(BFn *f, uint8_t r) { E(f, am_bc_enc_ad_s16(AM_OP_JMP_IF_FALSE, r, 0)); return f->n - 1U; }
static void here(BFn *f, uint32_t at) {
    uint32_t w = f->code[at];
    int32_t off = (int32_t)f->n - (int32_t)(at + 1U);
    f->code[at] = am_bc_enc_ad_s16(am_bc_op(w), am_bc_a(w), (int16_t)off);
}
/* dst = (ka . vb) with immediate ints, using scratch s, s+1 */
static void pair_ii(Bc *b, BFn *f, uint8_t dst, uint8_t s, int64_t ka, int64_t vb) {
    ld(b, f, s, ka);
    ld(b, f, (uint8_t)(s + 1), vb);
    cons(f, dst, s);
}
/* 17-field style vector into dst via scratch s..s+16; vals[1] may be a reg (h_reg >= 0) */
static void style(Bc *b, BFn *f, uint8_t dst, uint8_t s, const int64_t v[17], int h_reg) {
    for (uint32_t i = 0; i < 17U; ++i) {
        if (i == 1U && h_reg >= 0) mov(f, (uint8_t)(s + 1), (uint8_t)h_reg);
        else ld(b, f, (uint8_t)(s + i), v[i]);
    }
    mkvec(f, dst, s, 17);
}

static const int64_t STYLE_DEFAULT[17] = {
    -1, -1, 0, AM_Q4_COORD_MAX, 0, AM_Q4_COORD_MAX, 0, 0, 0, 0, 0, 0, 1, -1, AM_ALIGN_STRETCH, 0, 255
};

static void bc_rehash(uint8_t *buf, size_t len) {
    am_sha256(buf, len - 32U, buf + len - 32U);
}

static uint8_t *bc_build(Bc *b, size_t *out_len) {
    uint32_t padded = (b->pool_len + 3U) & ~3U;
    uint32_t words = 0;
    for (uint32_t i = 0; i < b->nfn; ++i) words += b->fn[i].n;
    size_t len = 48U + 12U * b->nconst + 4U + 8U * b->nstr + padded + 12U * b->nfn + 4U * words +
                 4U + b->desc_len + 32U;
    uint8_t *o = (uint8_t *)calloc(1, len);
    REQUIRE(o != NULL);
    am_wr_u32(o, AM_MAGIC_AMBC);
    am_wr_u16(o + 4, 1);
    am_wr_u16(o + 6, 0);
    am_wr_u32(o + 8, (uint32_t)len);
    am_wr_u32(o + 12, b->cap_mask);
    am_wr_u64(o + 16, am_schema_hash(b->desc, b->desc_len));
    am_wr_u32(o + 24, b->nconst);
    am_wr_u32(o + 28, b->nstr);
    am_wr_u16(o + 32, (uint16_t)b->nfn);
    am_wr_u16(o + 34, b->e_init);
    am_wr_u16(o + 36, b->e_update);
    am_wr_u16(o + 38, b->e_view);
    am_wr_u16(o + 40, b->e_migrate);
    am_wr_u16(o + 42, b->e_row);
    am_wr_u32(o + 44, words);
    size_t p = 48;
    memcpy(o + p, b->consts, 12U * b->nconst);
    p += 12U * b->nconst;
    am_wr_u32(o + p, b->pool_len);
    p += 4;
    for (uint32_t i = 0; i < b->nstr; ++i) {
        am_wr_u32(o + p, b->str_off[i]);
        am_wr_u32(o + p + 4, b->str_len[i]);
        p += 8;
    }
    if (b->pool_len) memcpy(o + p, b->pool, b->pool_len);
    p += padded;
    uint32_t pc = 0;
    for (uint32_t i = 0; i < b->nfn; ++i) {
        am_wr_u32(o + p, pc);
        am_wr_u32(o + p + 4, pc + b->fn[i].n);
        am_wr_u16(o + p + 8, b->fn[i].arity);
        am_wr_u16(o + p + 10, b->fn[i].locals);
        pc += b->fn[i].n;
        p += 12;
    }
    for (uint32_t i = 0; i < b->nfn; ++i) {
        for (uint32_t k = 0; k < b->fn[i].n; ++k) {
            am_wr_u32(o + p, b->fn[i].code[k]);
            p += 4;
        }
    }
    am_wr_u32(o + p, b->desc_len);
    p += 4;
    memcpy(o + p, b->desc, b->desc_len);
    p += b->desc_len;
    REQUIRE(p + 32U == len);
    bc_rehash(o, len);
    *out_len = len;
    return o;
}

/* Schema descriptors */
static const uint8_t DESC_I59[] = { 0, 0, 2 };
static const uint8_t DESC_UTF8[] = { 0, 0, 3 };
static const uint8_t DESC_VEC_I59[] = { 0, 0, 5, 2 };
static const uint8_t DESC_VEC_UTF8[] = { 0, 0, 5, 3 };
/* struct S { n: I59, h: UTF8 } root REF 0 */
static const uint8_t DESC_S[] = { 1, 0, 6, 1, 0, 'S', 2, 0, 1, 0, 'n', 2, 1, 0, 'h', 3, 8, 0, 0 };
/* adt L = Nil | Cons(I59, L), root REF 0 */
static const uint8_t DESC_LIST_ADT[] = {
    1, 0, 7, 1, 0, 'L', 2, 0, 3, 0, 'N', 'i', 'l', 0, 0, 4, 0, 'C', 'o', 'n', 's', 2, 0, 2, 8, 0, 0,
    8, 0, 0
};

/* Common trivial update: returns (state . nil). */
static void emit_update_identity(BFn *f) {
    mov(f, 5, 0);
    nil(f, 6);
    cons(f, 7, 5);
    ret(f, 7);
}

/* ========================================================================= */
/* Apps                                                                      */
/* ========================================================================= */

/* KEYS: State = vec I59. view = VSTACK(key 0, TAP->1, LONG_PRESS->2, TOGGLE->3)
 * with BOX children keyed by the state. TAP(1): state = nibble-decode(arg0);
 * LONG_PRESS(2): LOG effect; TOGGLE(3): TIMER effect (tracked async). */
static uint8_t *app_keys(size_t *len, uint32_t cap_mask) {
    Bc *b = bc_new();
    bc_desc(b, DESC_VEC_I59, sizeof(DESC_VEC_I59));
    b->cap_mask = cap_mask;
    uint16_t fi, fu, fv, fdec, fbuild;
    BFn *f = bc_fn(b, 0, 2, &fi);
    mkvec(f, 0, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 16, &fu);
    BFn *v = bc_fn(b, 1, 32, &fv);
    BFn *d = bc_fn(b, 2, 8, &fdec);
    BFn *bl = bc_fn(b, 3, 12, &fbuild);
    /* update */
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j1 = jif(u, 4);
    sget(u, 5, 1, 2);
    mkvec(u, 6, 0, 0);
    call(u, 7, 5, fdec);
    nil(u, 8);
    cons(u, 9, 7);
    ret(u, 9);
    here(u, j1);
    ld(b, u, 3, 2);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j2 = jif(u, 4);
    ld(b, u, 5, AM_EFF_LOG);
    lds(b, u, 6, "log!");
    prim(u, 7, 5, AM_PRIM_MAKE_EFFECT);
    mkvec(u, 8, 7, 1);
    mov(u, 10, 0);
    mov(u, 11, 8);
    cons(u, 12, 10);
    ret(u, 12);
    here(u, j2);
    ld(b, u, 3, 3);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j3 = jif(u, 4);
    ld(b, u, 5, AM_EFF_TIMER);
    lds(b, u, 6, "100");
    prim(u, 7, 5, AM_PRIM_MAKE_EFFECT);
    mkvec(u, 8, 7, 1);
    mov(u, 10, 0);
    mov(u, 11, 8);
    cons(u, 12, 10);
    ret(u, 12);
    here(u, j3);
    mov(u, 10, 0);
    nil(u, 11);
    cons(u, 12, 10);
    ret(u, 12);
    /* view */
    mov(v, 1, 0);
    ld(b, v, 2, 0);
    mkvec(v, 3, 0, 0);
    call(v, 4, 1, fbuild);
    ld(b, v, 10, AM_VIEW_VSTACK);
    ld(b, v, 11, 0);
    nil(v, 12);
    pair_ii(b, v, 22, 20, AM_EV_TAP, 1);
    pair_ii(b, v, 23, 20, AM_EV_LONG_PRESS, 2);
    pair_ii(b, v, 24, 20, AM_EV_TOGGLE, 3);
    mkvec(v, 13, 22, 3);
    mov(v, 14, 4);
    vnode(v, 15, 10, 5);
    ret(v, 15);
    /* decode(n, acc) */
    ld(b, d, 2, 0);
    op3(d, AM_OP_CMP_EQ, 3, 0, 2);
    uint32_t jd = jif(d, 3);
    ret(d, 1);
    here(d, jd);
    ld(b, d, 2, 15);
    op3(d, AM_OP_BIT_AND, 3, 0, 2);
    mov(d, 4, 1);
    mov(d, 5, 3);
    prim(d, 1, 4, AM_PRIM_VEC_PUSH);
    ld(b, d, 2, 4);
    op3(d, AM_OP_SHR_L, 4, 0, 2);
    mov(d, 5, 1);
    tcall(d, 4, fdec);
    /* build(v, i, acc) */
    E(bl, ABC(AM_OP_VEC_LEN, 3, 0, 0));
    op3(bl, AM_OP_CMP_EQ, 4, 1, 3);
    uint32_t jb = jif(bl, 4);
    ret(bl, 2);
    here(bl, jb);
    op3(bl, AM_OP_VEC_GET, 3, 0, 1);
    ld(b, bl, 5, AM_VIEW_BOX);
    mov(bl, 6, 3);
    vnode(bl, 7, 5, 2);
    mov(bl, 8, 2);
    mov(bl, 9, 7);
    prim(bl, 2, 8, AM_PRIM_VEC_PUSH);
    ld(b, bl, 3, 1);
    op3(bl, AM_OP_ADD, 4, 1, 3);
    mov(bl, 5, 0);
    mov(bl, 6, 4);
    mov(bl, 7, 2);
    tcall(bl, 5, fbuild);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* RICH: State = I59 counter c. view = [VSTACK(key0, TAP->7) {TEXT_FIELD(key1,
 * field 5, text=str(c), TEXT_CHANGE->9), BOX(key 100+c, TAP->11), LAZY_LIST(
 * key3, list 42, total 100, item_h 160, ov 2/4, jump c*1000 seq c, SCROLL->12,
 * h 1600)}, screen(1, NAV, "Title", BOX(key 9, TAP->13))]. */
static uint8_t *app_rich(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv, fr;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 7);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j = jif(u, 4);
    ld(b, u, 3, 1);
    op3(u, AM_OP_ADD, 5, 0, 3);
    nil(u, 6);
    cons(u, 7, 5);
    ret(u, 7);
    here(u, j);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 64, &fv);
    /* TEXT_FIELD -> r40 */
    ld(b, v, 30, AM_VIEW_TEXT_FIELD);
    ld(b, v, 31, 1);
    pair_ii(b, v, 52, 50, AM_PROP_FIELD_ID, 5);
    ld(b, v, 50, AM_PROP_TEXT);
    E(v, ABC(AM_OP_STR_OP, 51, 0, AM_STR_FROM_INT));
    cons(v, 53, 50);
    mkvec(v, 32, 52, 2);
    pair_ii(b, v, 54, 50, AM_EV_TEXT_CHANGE, 9);
    mkvec(v, 33, 54, 1);
    vnode(v, 40, 30, 4);
    /* BOX -> r41 */
    ld(b, v, 30, AM_VIEW_BOX);
    ld(b, v, 50, 100);
    op3(v, AM_OP_ADD, 31, 0, 50);
    nil(v, 32);
    pair_ii(b, v, 54, 50, AM_EV_TAP, 11);
    mkvec(v, 33, 54, 1);
    vnode(v, 41, 30, 4);
    /* LAZY_LIST -> r42 */
    ld(b, v, 30, AM_VIEW_LAZY_LIST);
    ld(b, v, 31, 3);
    nil(v, 32);
    pair_ii(b, v, 54, 50, AM_EV_SCROLL, 12);
    mkvec(v, 33, 54, 1);
    nil(v, 34);
    int64_t st[17];
    memcpy(st, STYLE_DEFAULT, sizeof(st));
    st[1] = 1600;
    st[12] = 0;
    style(b, v, 35, 44, st, -1);
    ld(b, v, 44, 42);
    ld(b, v, 45, 100);
    ld(b, v, 46, 160);
    ld(b, v, 47, 2);
    ld(b, v, 48, 4);
    ld(b, v, 51, 1000);
    op3(v, AM_OP_MUL, 49, 0, 51);
    mov(v, 50, 0);
    mkvec(v, 36, 44, 7);
    vnode(v, 42, 30, 7);
    /* main VSTACK -> r43 */
    mkvec(v, 34, 40, 3);
    ld(b, v, 30, AM_VIEW_VSTACK);
    ld(b, v, 31, 0);
    nil(v, 32);
    pair_ii(b, v, 54, 50, AM_EV_TAP, 7);
    mkvec(v, 33, 54, 1);
    vnode(v, 43, 30, 5);
    /* screen root BOX -> r45, screen vec -> r46 */
    ld(b, v, 30, AM_VIEW_BOX);
    ld(b, v, 31, 9);
    nil(v, 32);
    pair_ii(b, v, 54, 50, AM_EV_TAP, 13);
    mkvec(v, 33, 54, 1);
    vnode(v, 45, 30, 4);
    ld(b, v, 50, 1);
    ld(b, v, 51, AM_PRES_NAV);
    lds(b, v, 52, "Title");
    mov(v, 53, 45);
    mkvec(v, 46, 50, 4);
    mov(v, 56, 43);
    mov(v, 57, 46);
    mkvec(v, 58, 56, 2);
    ret(v, 58);
    BFn *r = bc_fn(b, 3, 6, &fr);
    ld(b, r, 3, AM_VIEW_BOX);
    mov(r, 4, 2);
    vnode(r, 5, 3, 2);
    ret(r, 5);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    b->e_row = fr;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* TEXT: State = UTF8 ("ab"). view = VSTACK{TEXT_FIELD(key1, field 5, text =
 * state, TEXT_CHANGE->9)}. update(TEXT_CHANGE) = normalize to <= 3 bytes. */
static uint8_t *app_text(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_UTF8, sizeof(DESC_UTF8));
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    lds(b, f, 0, "ab");
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 12, &fu);
    sget(u, 2, 1, 255);
    ld(b, u, 3, (int64_t)am_struct_tag(AM_EVENT_TYPE_ID, AM_EV_TEXT_CHANGE));
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j = jif(u, 4);
    sget(u, 5, 1, 7);
    E(u, ABC(AM_OP_STR_OP, 6, 5, AM_STR_BYTE_LEN));
    ld(b, u, 7, 3);
    op3(u, AM_OP_CMP_LE, 8, 6, 7);
    uint32_t j2 = jif(u, 8);
    mov(u, 9, 5);
    nil(u, 10);
    cons(u, 11, 9);
    ret(u, 11);
    here(u, j2);
    ld(b, u, 6, 0);
    ld(b, u, 7, 3);
    E(u, ABC(AM_OP_STR_OP, 9, 5, AM_STR_SLICE));
    nil(u, 10);
    cons(u, 11, 9);
    ret(u, 11);
    here(u, j);
    mov(u, 9, 0);
    nil(u, 10);
    cons(u, 11, 9);
    ret(u, 11);
    BFn *v = bc_fn(b, 1, 32, &fv);
    ld(b, v, 20, AM_VIEW_TEXT_FIELD);
    ld(b, v, 21, 1);
    pair_ii(b, v, 12, 10, AM_PROP_FIELD_ID, 5);
    ld(b, v, 10, AM_PROP_TEXT);
    mov(v, 11, 0);
    cons(v, 13, 10);
    mkvec(v, 22, 12, 2);
    pair_ii(b, v, 14, 10, AM_EV_TEXT_CHANGE, 9);
    mkvec(v, 23, 14, 1);
    vnode(v, 24, 20, 4);
    mkvec(v, 19, 24, 1);
    ld(b, v, 15, AM_VIEW_VSTACK);
    ld(b, v, 16, 0);
    nil(v, 17);
    nil(v, 18);
    vnode(v, 25, 15, 5);
    ret(v, 25);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* LAZY: State = I59 list height. view = VSTACK(TAP->1){LAZY_LIST(key1, list
 * 42, total 1000, item 160, ov 2/4, style h = state, shrink 0)}. */
static uint8_t *app_lazy(size_t *len, bool with_row) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv, fr;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 1600);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j = jif(u, 4);
    sget(u, 5, 1, 2);
    nil(u, 6);
    cons(u, 7, 5);
    ret(u, 7);
    here(u, j);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 64, &fv);
    ld(b, v, 30, AM_VIEW_LAZY_LIST);
    ld(b, v, 31, 1);
    nil(v, 32);
    nil(v, 33);
    nil(v, 34);
    int64_t st[17];
    memcpy(st, STYLE_DEFAULT, sizeof(st));
    st[12] = 0;
    style(b, v, 35, 40, st, 0);
    ld(b, v, 40, 42);
    ld(b, v, 41, 1000);
    ld(b, v, 42, 160);
    ld(b, v, 43, 2);
    ld(b, v, 44, 4);
    ld(b, v, 45, 0);
    ld(b, v, 46, 0);
    mkvec(v, 36, 40, 7);
    vnode(v, 37, 30, 7);
    mkvec(v, 24, 37, 1);
    ld(b, v, 20, AM_VIEW_VSTACK);
    ld(b, v, 21, 0);
    nil(v, 22);
    pair_ii(b, v, 26, 10, AM_EV_TAP, 1);
    mkvec(v, 23, 26, 1);
    vnode(v, 25, 20, 5);
    ret(v, 25);
    BFn *r = bc_fn(b, 3, 6, &fr);
    ld(b, r, 3, AM_VIEW_BOX);
    mov(r, 4, 2);
    vnode(r, 5, 3, 2);
    ret(r, 5);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    b->e_row = with_row ? fr : AM_BC_ENTRY_ABSENT;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* LAZY_BOUND_SCROLL: like app_lazy, but binds AM_EV_SCROLL->7 on LAZY_LIST:
 *   handler=7 & arg0==111 -> mutates state to 1760
 *   handler=7 & arg0==122 -> keeps state, emits AM_EFF_LOG("scroll")
 *   handler=7 otherwise   -> returns (state . nil) unchanged (fast-scroll eligible) */
static uint8_t *app_lazy_bound_scroll(size_t *len) {
    Bc *b = bc_new();
    b->cap_mask = AM_CAP_LOG;
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv, fr;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 1600);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 16, &fu);
    sget(u, 2, 1, 1); /* handler_id */
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j_tap = jif(u, 4);
    sget(u, 5, 1, 2);
    nil(u, 6);
    cons(u, 7, 5);
    ret(u, 7);
    here(u, j_tap);
    ld(b, u, 3, 7);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j_scr = jif(u, 4);
    sget(u, 5, 1, 2); /* scroll_y */
    ld(b, u, 6, 111);
    op3(u, AM_OP_CMP_EQ, 7, 5, 6);
    uint32_t j_mut = jif(u, 7);
    ld(b, u, 8, 1760);
    nil(u, 9);
    cons(u, 10, 8);
    ret(u, 10);
    here(u, j_mut);
    ld(b, u, 6, 133);
    op3(u, AM_OP_CMP_EQ, 7, 5, 6);
    uint32_t j_rev = jif(u, 7);
    ld(b, u, 8, 1600);
    nil(u, 9);
    cons(u, 10, 8);
    ret(u, 10);
    here(u, j_rev);
    ld(b, u, 6, 122);
    op3(u, AM_OP_CMP_EQ, 7, 5, 6);
    uint32_t j_eff = jif(u, 7);
    ld(b, u, 8, AM_EFF_LOG);
    lds(b, u, 9, "scroll");
    prim(u, 10, 8, AM_PRIM_MAKE_EFFECT);
    mkvec(u, 11, 10, 1);
    mov(u, 12, 0);
    mov(u, 13, 11);
    cons(u, 14, 12);
    ret(u, 14);
    here(u, j_eff);
    here(u, j_scr);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 64, &fv);
    ld(b, v, 30, AM_VIEW_LAZY_LIST);
    ld(b, v, 31, 1);
    nil(v, 32);
    pair_ii(b, v, 38, 12, AM_EV_SCROLL, 7);
    mkvec(v, 33, 38, 1);
    nil(v, 34);
    int64_t st[17];
    memcpy(st, STYLE_DEFAULT, sizeof(st));
    st[12] = 0;
    style(b, v, 35, 40, st, 0);
    ld(b, v, 40, 42);
    ld(b, v, 41, 1000);
    ld(b, v, 42, 160);
    ld(b, v, 43, 2);
    ld(b, v, 44, 4);
    ld(b, v, 45, 0);
    ld(b, v, 46, 0);
    mkvec(v, 36, 40, 7);
    vnode(v, 37, 30, 7);
    mkvec(v, 24, 37, 1);
    ld(b, v, 20, AM_VIEW_VSTACK);
    ld(b, v, 21, 0);
    nil(v, 22);
    pair_ii(b, v, 26, 10, AM_EV_TAP, 1);
    mkvec(v, 23, 26, 1);
    vnode(v, 25, 20, 5);
    ret(v, 25);
    BFn *r = bc_fn(b, 3, 6, &fr);
    ld(b, r, 3, AM_VIEW_BOX);
    mov(r, 4, 2);
    vnode(r, 5, 3, 2);
    ret(r, 5);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    b->e_row = fr;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* SCROLL: State = I59 child height. view = SCROLL_VIEW(key0, TAP->1, pad top
 * 32 bot 48){BOX(key1, h = state)}. */
static uint8_t *app_scroll(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 160);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j = jif(u, 4);
    sget(u, 5, 1, 2);
    nil(u, 6);
    cons(u, 7, 5);
    ret(u, 7);
    here(u, j);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 64, &fv);
    ld(b, v, 30, AM_VIEW_BOX);
    ld(b, v, 31, 1);
    nil(v, 32);
    nil(v, 33);
    nil(v, 34);
    style(b, v, 35, 40, STYLE_DEFAULT, 0);
    vnode(v, 37, 30, 6);
    mkvec(v, 24, 37, 1);
    int64_t st[17];
    memcpy(st, STYLE_DEFAULT, sizeof(st));
    st[6] = 32;
    st[8] = 48;
    style(b, v, 25, 40, st, -1);
    ld(b, v, 20, AM_VIEW_SCROLL_VIEW);
    ld(b, v, 21, 0);
    nil(v, 22);
    pair_ii(b, v, 26, 10, AM_EV_TAP, 1);
    mkvec(v, 23, 26, 1);
    vnode(v, 27, 20, 6);
    ret(v, 27);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* MEASURE: view = VSTACK{TEXT(key1, text "hello world")}. */
static uint8_t *app_measure(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 32, &fv);
    ld(b, v, 10, AM_PROP_TEXT);
    lds(b, v, 11, "hello world");
    cons(v, 12, 10);
    ld(b, v, 13, AM_PROP_TEXT);
    mkvec(v, 22, 12, 1);
    ld(b, v, 20, AM_VIEW_TEXT);
    ld(b, v, 21, 1);
    vnode(v, 24, 20, 3);
    mkvec(v, 19, 24, 1);
    ld(b, v, 15, AM_VIEW_VSTACK);
    ld(b, v, 16, 0);
    nil(v, 17);
    nil(v, 18);
    vnode(v, 25, 15, 5);
    ret(v, 25);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* GC: State = vec UTF8. TAP(1): s = cat(BIG, ""), mode arg1: 0 freeze s,
 * 1 unfrozen, 2 freeze the whole new vec; keep last arg0 elements (0 = all). */
#define GC_BIG (1024U * 1024U)
static uint8_t *app_gc(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_VEC_UTF8, sizeof(DESC_VEC_UTF8));
    uint8_t *big = (uint8_t *)malloc(GC_BIG);
    REQUIRE(big != NULL);
    memset(big, 'x', GC_BIG);
    uint16_t cbig = bc_str(b, big, GC_BIG);
    free(big);
    uint16_t cempty = bc_str(b, "", 0);
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    mkvec(f, 0, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 24, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t jdef = jif(u, 4);
    sget(u, 5, 1, 2);
    sget(u, 6, 1, 3);
    ldc(u, 7, cbig);
    ldc(u, 8, cempty);
    E(u, ABC(AM_OP_STR_OP, 9, 7, AM_STR_CAT));
    ld(b, u, 3, 0);
    op3(u, AM_OP_CMP_EQ, 4, 6, 3);
    uint32_t ja = jif(u, 4);
    prim(u, 9, 9, AM_PRIM_FREEZE);
    here(u, ja);
    mov(u, 10, 0);
    mov(u, 11, 9);
    prim(u, 12, 10, AM_PRIM_VEC_PUSH);
    E(u, ABC(AM_OP_VEC_LEN, 13, 12, 0));
    ld(b, u, 3, 0);
    op3(u, AM_OP_CMP_LT, 4, 3, 5);
    uint32_t jb = jif(u, 4);
    op3(u, AM_OP_CMP_LT, 4, 5, 13);
    uint32_t jc = jif(u, 4);
    op3(u, AM_OP_SUB, 16, 13, 5);
    mov(u, 15, 12);
    mov(u, 17, 13);
    prim(u, 12, 15, AM_PRIM_VEC_SLICE);
    here(u, jb);
    here(u, jc);
    ld(b, u, 3, 2);
    op3(u, AM_OP_CMP_EQ, 4, 6, 3);
    uint32_t jd = jif(u, 4);
    prim(u, 12, 12, AM_PRIM_FREEZE);
    here(u, jd);
    mov(u, 20, 12);
    nil(u, 21);
    cons(u, 22, 20);
    ret(u, 22);
    here(u, jdef);
    mov(u, 20, 0);
    nil(u, 21);
    cons(u, 22, 20);
    ret(u, 22);
    BFn *v = bc_fn(b, 1, 16, &fv);
    ld(b, v, 10, AM_VIEW_BOX);
    ld(b, v, 11, 0);
    nil(v, 12);
    pair_ii(b, v, 14, 1, AM_EV_TAP, 1);
    mkvec(v, 13, 14, 1);
    vnode(v, 15, 10, 4);
    ret(v, 15);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* COUNTER (hot reload): variant 0/1 State = I59 (TAP->1 increments; view BOX
 * key = c (+1000 for variant 1)); variant 2 State = S{n, h} with migrate(amst,
 * hex) = S{10 * old, hex}; variant 3 = variant 2 without migrate. */
static uint8_t *app_counter(size_t *len, int variant) {
    Bc *b = bc_new();
    bool st = variant >= 2;
    if (st) bc_desc(b, DESC_S, sizeof(DESC_S));
    else bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv, fm;
    int64_t tag_s = (int64_t)am_struct_tag(1, 0);
    BFn *f = bc_fn(b, 0, 8, &fi);
    if (st) {
        ld(b, f, 1, tag_s);
        ld(b, f, 2, 0);
        lds(b, f, 3, "");
        E(f, ABC(AM_OP_MAKE_STRUCT, 0, 1, 2));
    } else {
        ld(b, f, 0, 0);
    }
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 12, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j = jif(u, 4);
    if (st) {
        sget(u, 6, 0, 0);
        ld(b, u, 3, 1);
        op3(u, AM_OP_ADD, 9, 6, 3);
        ld(b, u, 8, tag_s);
        sget(u, 10, 0, 1);
        E(u, ABC(AM_OP_MAKE_STRUCT, 5, 8, 2));
    } else {
        ld(b, u, 3, 1);
        op3(u, AM_OP_ADD, 5, 0, 3);
    }
    nil(u, 6);
    cons(u, 7, 5);
    ret(u, 7);
    here(u, j);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 16, &fv);
    ld(b, v, 10, AM_VIEW_BOX);
    if (st) sget(v, 11, 0, 0);
    else mov(v, 11, 0);
    if (variant == 1) {
        ld(b, v, 2, 1000);
        op3(v, AM_OP_ADD, 11, 11, 2);
    }
    nil(v, 12);
    pair_ii(b, v, 14, 1, AM_EV_TAP, 1);
    mkvec(v, 13, 14, 1);
    vnode(v, 15, 10, 4);
    ret(v, 15);
    if (variant == 2) {
        BFn *m = bc_fn(b, 2, 16, &fm);
        sget(m, 2, 0, 0);
        ld(b, m, 3, 10);
        op3(m, AM_OP_MUL, 11, 2, 3);
        ld(b, m, 10, tag_s);
        mov(m, 12, 1);
        E(m, ABC(AM_OP_MAKE_STRUCT, 13, 10, 2));
        ret(m, 13);
        b->e_migrate = fm;
    }
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* ========================================================================= */
/* Host-side helpers: AMEV builder, measurement driver, AMBP parser          */
/* ========================================================================= */

typedef struct {
    uint8_t  buf[65536];
    size_t   len;
    uint32_t n;
    uint16_t flags;
    uint32_t epoch, seq;
} Ev;

static void ev_begin(Ev *e, uint16_t flags, uint32_t epoch, uint32_t seq) {
    e->len = AM_AMEV_HDR_SIZE;
    e->n = 0;
    e->flags = flags;
    e->epoch = epoch;
    e->seq = seq;
    am_amev_write_header(e->buf, sizeof(e->buf), flags, epoch, seq, 0);
}

static void ev_sync(Ev *e, const AmApp *app, uint16_t flags) {
    ev_begin(e, flags, am_app_committed_view_epoch(app), am_app_committed_frame_seq(app));
}

static void ev_add(Ev *e, const AmEvRec *r) {
    int n = am_amev_write_record(e->buf + e->len, sizeof(e->buf) - e->len, r);
    REQUIRE(n > 0);
    e->len += (size_t)n;
    e->n += 1U;
    am_amev_write_header(e->buf, sizeof(e->buf), e->flags, e->epoch, e->seq, e->n);
}

static void ev_viewport(Ev *e, int32_t scale, int32_t w, int32_t h, uint32_t gen) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = AM_EV_VIEWPORT;
    r.arg0 = scale;
    r.arg1 = w;
    r.arg2 = h;
    r.aux_seq = gen;
    ev_add(e, &r);
}

static void ev_ui(Ev *e, uint8_t kind, uint32_t node, uint32_t handler, int64_t arg0, int32_t arg1,
                  uint32_t epoch) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = kind;
    r.target_node_id = node;
    r.handler_id = handler;
    r.arg0 = arg0;
    r.arg1 = arg1;
    r.arg3 = am_u32_to_i32(epoch);
    ev_add(e, &r);
}

static void ev_text(Ev *e, uint32_t node, uint32_t handler, uint32_t rev, const char *s, uint32_t epoch) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = AM_EV_TEXT_CHANGE;
    r.target_node_id = node;
    r.handler_id = handler;
    r.arg1 = am_u32_to_i32(rev);
    r.arg3 = am_u32_to_i32(epoch);
    r.str = (const uint8_t *)s;
    r.str_len = (uint16_t)strlen(s);
    ev_add(e, &r);
}

static void ev_async(Ev *e, uint8_t kind, uint32_t id, uint32_t code_epoch) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = kind;
    r.arg1 = am_u32_to_i32(id);
    r.arg3 = am_u32_to_i32(code_epoch);
    ev_add(e, &r);
}

/* Deterministic fake text measurement: 10 pt / byte, 20 pt line height. */
static void fake_measure(uint32_t text_len, int32_t max_w, int32_t *w, int32_t *h) {
    int64_t natural = (int64_t)text_len * 160;
    int64_t mw = max_w <= 0 ? 1 : max_w;
    int64_t lines = natural == 0 ? 1 : (natural + mw - 1) / mw;
    *w = (int32_t)(natural < mw ? natural : mw);
    *h = (int32_t)(320 * lines);
}

static uint8_t g_ammr[AM_AMMR_HDR_SIZE + 12U * AM_MAX_MEASURE_BATCH];

/* Builds a full AMMR answer for one AMMQ batch (gen override when != 0). */
static size_t build_ammr(const AmMeasureEnvelope *me, uint32_t gen_override, int drop_last,
                         uint64_t token_override) {
    const uint8_t *q = me->ammq_bytes;
    REQUIRE(me->ammq_len >= AM_AMMQ_HDR_SIZE);
    REQUIRE(am_rd_u32(q) == AM_MAGIC_AMMQ);
    uint32_t count = am_rd_u32(q + 20);
    size_t pos = AM_AMMQ_HDR_SIZE;
    uint32_t out = (uint32_t)count - (drop_last ? 1U : 0U);
    am_ammr_write_header(g_ammr, sizeof(g_ammr), am_rd_u16(q + 6),
                         token_override ? token_override : am_rd_u64(q + 8),
                         gen_override ? gen_override : am_rd_u32(q + 16), out);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t id = am_rd_u32(q + pos);
        int32_t mw = am_rd_i32(q + pos + 12);
        uint16_t tl = am_rd_u16(q + pos + 18);
        int32_t w, h;
        fake_measure(tl, mw, &w, &h);
        if (i < out) {
            uint8_t *r = g_ammr + AM_AMMR_HDR_SIZE + 12U * i;
            am_wr_u32(r, id);
            am_wr_i32(r + 4, w);
            am_wr_i32(r + 8, h);
        }
        pos += 20U + tl;
    }
    REQUIRE(pos == me->ammq_len);
    return AM_AMMR_HDR_SIZE + 12U * (size_t)out;
}

static uint32_t g_rounds = 0;

static int drive(AmApp *app, int rc, AmPatchEnvelope *pe, AmMeasureEnvelope *me) {
    g_rounds = 0;
    while (rc == AM_STATUS_MEASURE_PENDING) {
        g_rounds += 1U;
        REQUIRE(g_rounds < 64);
        size_t n = build_ammr(me, 0, 0, 0);
        rc = am_app_provide_measures(app, me->pending_token, g_ammr, n, pe, me);
    }
    return rc;
}

static int step(AmApp *app, const Ev *e, AmPatchEnvelope *pe) {
    AmMeasureEnvelope me;
    int rc = am_app_step(app, e->buf, e->len, pe, &me);
    return drive(app, rc, pe, &me);
}

static int step_commit(AmApp *app, const Ev *e) {
    AmPatchEnvelope pe;
    int rc = step(app, e, &pe);
    if (rc != AM_STATUS_PATCH_PENDING) return rc;
    return am_app_commit(app, pe.pending_token);
}

typedef struct {
    uint16_t flags;
    uint32_t epoch, seq, count;
    uint32_t n;
    AmBpOp   ops[8192];
} Patch;

static Patch g_patch;

static int parse_patch(const AmPatchEnvelope *pe, Patch *p) {
    memset(p, 0, sizeof(*p) - sizeof(p->ops));
    int rc = am_ambp_parse_header(pe->patch_bytes, pe->patch_len, &p->flags, &p->epoch, &p->seq, &p->count);
    if (rc != AM_OK) return rc;
    size_t pos = AM_AMBP_HDR_SIZE;
    while (pos < pe->patch_len) {
        if (p->n >= 8192U) return AM_ERR_INVALID;
        rc = am_ambp_next_op(pe->patch_bytes, pe->patch_len, &pos, &p->ops[p->n]);
        if (rc != AM_OK) return rc;
        p->n += 1U;
    }
    if (pos != pe->patch_len || p->n != p->count) return AM_ERR_INVALID;
    return AM_OK;
}

static uint32_t patch_count(const Patch *p, uint8_t op) {
    uint32_t n = 0;
    for (uint32_t i = 0; i < p->n; ++i) n += p->ops[i].op == op ? 1U : 0U;
    return n;
}

static const AmBpOp *patch_find_prop(const Patch *p, uint8_t op, uint32_t node, uint16_t prop) {
    for (uint32_t i = 0; i < p->n; ++i) {
        if (p->ops[i].op == op && p->ops[i].node_id == node && p->ops[i].prop_id == prop) return &p->ops[i];
    }
    return NULL;
}

static const AmBpOp *patch_find(const Patch *p, uint8_t op, uint32_t node) {
    for (uint32_t i = 0; i < p->n; ++i) {
        if (p->ops[i].op == op && p->ops[i].node_id == node) return &p->ops[i];
    }
    return NULL;
}

static const AmTNode *find_node(AmApp *app, uint8_t kind, int64_t key) {
    uint8_t *tb = app->tree_buf[app->tree_active];
    AmTreeHdr *h = am_tree_hdr(tb);
    AmTNode *n = am_tree_nodes(tb);
    for (uint32_t i = 0; i < h->node_count; ++i) {
        if (n[i].kind == kind && n[i].key == key && (n[i].flags & AM_TN_ROW) == 0U) return &n[i];
    }
    return NULL;
}

static AmApp *mk_app(uint32_t policy, const uint8_t *bc, size_t len) {
    AmApp *app = am_app_create(policy);
    REQUIRE(app != NULL);
    int rc = am_app_load_bytecode(app, bc, len);
    if (rc != AM_OK) fprintf(stderr, "load_bytecode rc=%d\n", rc);
    REQUIRE(rc == AM_OK);
    return app;
}

static void bootstrap(AmApp *app, int32_t scale, int32_t w, int32_t h, uint32_t gen) {
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, scale, w, h, gen);
    int rc = step_commit(app, &e);
    if (rc != AM_OK) fprintf(stderr, "bootstrap rc=%d\n", rc);
    REQUIRE(rc == AM_OK);
}

static uint64_t fnv(const uint8_t *p, size_t n) {
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

/* ========================================================================= */
/* 1. LIS move planner                                                       */
/* ========================================================================= */

/* Reference (spec-literal O(m^2)) LIS + right-to-left anchor simulation. */
static uint32_t lis_ref(const uint32_t *pos, uint32_t m, uint32_t *rk, uint32_t *rti, uint32_t *lis_len) {
    uint32_t tails[16], prev[16], in_lis[16], len = 0;
    *lis_len = 0;
    if (m == 0) return 0;
    for (uint32_t k = 0; k < m; ++k) {
        uint32_t lo = 0, hi = len;
        while (lo < hi) {
            uint32_t mid = (lo + hi) / 2;
            if (pos[tails[mid]] < pos[k]) lo = mid + 1;
            else hi = mid;
        }
        prev[k] = lo > 0 ? tails[lo - 1] : 0xFFFFFFFFU;
        tails[lo] = k;
        if (lo == len) len++;
    }
    memset(in_lis, 0, sizeof(in_lis));
    for (uint32_t k = tails[len - 1]; k != 0xFFFFFFFFU; k = prev[k]) in_lis[k] = 1;
    *lis_len = len;
    uint32_t cur[16], cn = m;
    for (uint32_t i = 0; i < m; ++i) cur[i] = i;
    uint32_t anchor = 0xFFFFFFFFU, moves = 0;
    for (uint32_t k = m; k > 0; --k) {
        uint32_t i = k - 1, u = pos[i];
        if (in_lis[i]) {
            anchor = u;
            continue;
        }
        uint32_t at = 0;
        while (cur[at] != u) at++;
        for (uint32_t x = at; x + 1 < cn; ++x) cur[x] = cur[x + 1];
        cn--;
        uint32_t ti = cn;
        if (anchor != 0xFFFFFFFFU) {
            ti = 0;
            while (cur[ti] != anchor) ti++;
        }
        for (uint32_t x = cn; x > ti; --x) cur[x] = cur[x - 1];
        cur[ti] = u;
        cn++;
        rk[moves] = i;
        rti[moves] = ti;
        moves++;
        anchor = u;
    }
    for (uint32_t i = 0; i < m; ++i) REQUIRE(cur[i] == pos[i]);
    return moves;
}

static bool next_perm(uint32_t *a, uint32_t n) {
    if (n < 2) return false;
    uint32_t i = n - 1;
    while (i > 0 && a[i - 1] >= a[i]) i--;
    if (i == 0) return false;
    uint32_t j = n - 1;
    while (a[j] <= a[i - 1]) j--;
    uint32_t t = a[i - 1];
    a[i - 1] = a[j];
    a[j] = t;
    for (uint32_t l = i, r = n - 1; l < r; ++l, --r) {
        t = a[l];
        a[l] = a[r];
        a[r] = t;
    }
    return true;
}

static void test_lis_kernel(void) {
    uint32_t scratch[AM_LIS_SCRATCH(16)];
    uint32_t total_perms = 0;
    for (uint32_t m = 0; m <= 5; ++m) {
        uint32_t p[8];
        for (uint32_t i = 0; i < m; ++i) p[i] = i;
        do {
            uint32_t ok[8], oti[8], rk[8], rti[8], lis_len;
            uint32_t mv = am_lis_moves(p, m, ok, oti, scratch);
            uint32_t rmv = lis_ref(p, m, rk, rti, &lis_len);
            CHECK_EQ(mv, rmv);
            CHECK_EQ(mv, m - lis_len);
            /* simulate the emitted moves on the old order */
            uint32_t cur[8], cn = m;
            for (uint32_t i = 0; i < m; ++i) cur[i] = i;
            for (uint32_t x = 0; x < mv && x < rmv; ++x) {
                CHECK_EQ(ok[x], rk[x]);
                CHECK_EQ(oti[x], rti[x]);
                uint32_t u = p[ok[x]], at = 0;
                while (at < cn && cur[at] != u) at++;
                REQUIRE(at < cn);
                for (uint32_t y = at; y + 1 < cn; ++y) cur[y] = cur[y + 1];
                cn--;
                CHECK(oti[x] <= cn);
                for (uint32_t y = cn; y > oti[x]; --y) cur[y] = cur[y - 1];
                cur[oti[x]] = u;
                cn++;
            }
            for (uint32_t i = 0; i < m; ++i) CHECK_EQ(cur[i], p[i]);
            total_perms++;
        } while (next_perm(p, m));
    }
    CHECK_EQ(total_perms, 1 + 1 + 2 + 6 + 24 + 120);
    /* canonical: [A,B,C] -> [C,B,A]: MOVE(B,0), MOVE(C,0) */
    {
        uint32_t p[3] = { 2, 1, 0 }, k[3], ti[3];
        uint32_t mv = am_lis_moves(p, 3, k, ti, scratch);
        CHECK_EQ(mv, 2);
        CHECK_EQ(p[k[0]], 1); CHECK_EQ(ti[0], 0);
        CHECK_EQ(p[k[1]], 2); CHECK_EQ(ti[1], 0);
    }
    /* canonical: [C,D,A,B] -> [A,B,D,C] (old C0 D1 A2 B3): MOVE(C,3), MOVE(D,2) */
    {
        uint32_t p[4] = { 2, 3, 1, 0 }, k[4], ti[4];
        uint32_t mv = am_lis_moves(p, 4, k, ti, scratch);
        CHECK_EQ(mv, 2);
        CHECK_EQ(p[k[0]], 0); CHECK_EQ(ti[0], 3);
        CHECK_EQ(p[k[1]], 1); CHECK_EQ(ti[1], 2);
    }
    /* canonical retained part of [A,B] -> [N0,B,N1,A]: MOVE(B,0) */
    {
        uint32_t p[2] = { 1, 0 }, k[2], ti[2];
        uint32_t mv = am_lis_moves(p, 2, k, ti, scratch);
        CHECK_EQ(mv, 1);
        CHECK_EQ(p[k[0]], 1); CHECK_EQ(ti[0], 0);
    }
    /* Defensive guards: NULL pointers, out-of-range elements, duplicate positions, huge m. */
    {
        uint32_t p_ok[2] = { 1, 0 }, k[3], ti[3];
        CHECK_EQ(am_lis_moves(NULL, 2, k, ti, scratch), 0);
        CHECK_EQ(am_lis_moves(p_ok, 2, NULL, ti, scratch), 0);
        CHECK_EQ(am_lis_moves(p_ok, 2, k, NULL, scratch), 0);
        CHECK_EQ(am_lis_moves(p_ok, 2, k, ti, NULL), 0);
        CHECK_EQ(am_lis_moves(p_ok, UINT32_MAX, k, ti, scratch), 0);
        uint32_t p_oob[2] = { 50000U, 0 };
        CHECK_EQ(am_lis_moves(p_oob, 2, k, ti, scratch), 0);
        uint32_t p_dup[3] = { 1, 1, 0 };
        CHECK_EQ(am_lis_moves(p_dup, 3, k, ti, scratch), 0);
    }
}

static int64_t keys_encode(const uint32_t *k, uint32_t n) {
    int64_t v = 0;
    for (uint32_t i = n; i > 0; --i) v = (v << 4) | (int64_t)k[i - 1];
    return v;
}

static uint32_t root_children(AmApp *app, uint32_t *ids, int64_t *keys) {
    uint8_t *tb = app->tree_buf[app->tree_active];
    AmTreeHdr *h = am_tree_hdr(tb);
    AmTNode *n = am_tree_nodes(tb);
    REQUIRE(h->main_root != 0);
    AmTNode *r = &n[h->main_root - 1];
    for (uint32_t i = 0; i < r->child_count; ++i) {
        ids[i] = n[r->first_child + i].node_id;
        keys[i] = n[r->first_child + i].key;
    }
    return r->child_count;
}

/* Sets keys through the pipeline; returns rc and leaves the patch in g_patch. */
static int keys_set(AmApp *app, const uint32_t *k, uint32_t n, bool commit) {
    Ev e;
    ev_sync(&e, app, 0);
    const AmTNode *root = find_node(app, AM_VIEW_VSTACK, 0);
    REQUIRE(root != NULL);
    ev_ui(&e, AM_EV_TAP, root->node_id, 1, keys_encode(k, n), 0, am_app_committed_view_epoch(app));
    AmPatchEnvelope pe;
    int rc = step(app, &e, &pe);
    if (rc != AM_STATUS_PATCH_PENDING) return rc;
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    if (commit) {
        rc = am_app_commit(app, pe.pending_token);
        if (rc != AM_OK) return rc;
    }
    return AM_STATUS_PATCH_PENDING;
}

/* Host-side child list simulation of steps 3-4 against the committed tree. */
static void sim_children(AmApp *app, const Patch *p, const uint32_t *exp_keys, uint32_t exp_n) {
    uint32_t ids[64], cn;
    int64_t keys[64];
    cn = root_children(app, ids, keys);
    uint32_t root_id = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
    for (uint32_t i = 0; i < p->n; ++i) {
        const AmBpOp *o = &p->ops[i];
        if ((o->op == AM_BP_REMOVE_CHILD || o->op == AM_BP_MOVE_CHILD || o->op == AM_BP_INSERT_CHILD) &&
            o->a == root_id) {
            if (o->op != AM_BP_INSERT_CHILD) {
                uint32_t at = 0;
                while (at < cn && ids[at] != o->b) at++;
                REQUIRE(at < cn);
                for (uint32_t y = at; y + 1 < cn; ++y) ids[y] = ids[y + 1];
                cn--;
                if (o->op == AM_BP_REMOVE_CHILD) continue;
                CHECK(o->c <= cn);
                if (cn > 0) CHECK(o->c <= cn);
            } else {
                CHECK(o->c <= cn);
            }
            for (uint32_t y = cn; y > o->c; --y) ids[y] = ids[y - 1];
            ids[o->c] = o->b;
            cn++;
        }
    }
    CHECK_EQ(cn, exp_n);
    (void)exp_keys;
    (void)keys;
    /* the final host order must equal the staged tree's child ids */
    uint8_t *tb = app->tree_buf[1U - app->tree_active];
    AmTreeHdr *h = am_tree_hdr(tb);
    AmTNode *nn = am_tree_nodes(tb);
    AmTNode *r = &nn[h->main_root - 1];
    CHECK_EQ(r->child_count, exp_n);
    for (uint32_t i = 0; i < cn && i < r->child_count; ++i) {
        CHECK_EQ(ids[i], nn[r->first_child + i].node_id);
        CHECK_EQ(nn[r->first_child + i].key, exp_keys[i]);
    }
}

static void test_lis_pipeline(void) {
    size_t len;
    uint8_t *bc = app_keys(&len, AM_CAP_LOG | AM_CAP_TIMER);
    AmApp *app = mk_app(AM_CAP_LOG | AM_CAP_TIMER, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    uint32_t perms = 0;
    for (uint32_t m = 0; m <= 5; ++m) {
        uint32_t id[8], p[8];
        for (uint32_t i = 0; i < m; ++i) {
            id[i] = i + 1;
            p[i] = i + 1;
        }
        do {
            REQUIRE(keys_set(app, id, m, true) == AM_STATUS_PATCH_PENDING);
            int rc = keys_set(app, p, m, false);
            CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
            uint32_t pos[8], k[8], ti[8], lis_len;
            for (uint32_t i = 0; i < m; ++i) pos[i] = p[i] - 1;
            uint32_t rmv = lis_ref(pos, m, k, ti, &lis_len);
            CHECK_EQ(patch_count(&g_patch, AM_BP_MOVE_CHILD), rmv);
            CHECK_EQ(patch_count(&g_patch, AM_BP_CREATE), 0);
            CHECK_EQ(patch_count(&g_patch, AM_BP_DESTROY), 0);
            sim_children(app, &g_patch, p, m);
            REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
            perms++;
        } while (next_perm(p, m));
    }
    CHECK_EQ(perms, 154);

    /* canonical [A,B,C] -> [C,B,A] */
    uint32_t abc[3] = { 1, 2, 3 }, cba[3] = { 3, 2, 1 };
    REQUIRE(keys_set(app, abc, 3, true) == AM_STATUS_PATCH_PENDING);
    uint32_t idA = find_node(app, AM_VIEW_BOX, 1)->node_id, idB = find_node(app, AM_VIEW_BOX, 2)->node_id;
    uint32_t idC = find_node(app, AM_VIEW_BOX, 3)->node_id;
    REQUIRE(keys_set(app, cba, 3, false) == AM_STATUS_PATCH_PENDING);
    {
        uint32_t mv = 0;
        for (uint32_t i = 0; i < g_patch.n; ++i) {
            const AmBpOp *o = &g_patch.ops[i];
            if (o->op != AM_BP_MOVE_CHILD) continue;
            if (mv == 0) { CHECK_EQ(o->b, idB); CHECK_EQ(o->c, 0); }
            if (mv == 1) { CHECK_EQ(o->b, idC); CHECK_EQ(o->c, 0); }
            mv++;
        }
        CHECK_EQ(mv, 2);
        (void)idA;
        sim_children(app, &g_patch, cba, 3);
        REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
    }
    /* canonical [C,D,A,B] -> [A,B,D,C] */
    uint32_t cdab[4] = { 3, 4, 1, 2 }, abdc[4] = { 1, 2, 4, 3 };
    REQUIRE(keys_set(app, cdab, 4, true) == AM_STATUS_PATCH_PENDING);
    idC = find_node(app, AM_VIEW_BOX, 3)->node_id;
    uint32_t idD = find_node(app, AM_VIEW_BOX, 4)->node_id;
    REQUIRE(keys_set(app, abdc, 4, false) == AM_STATUS_PATCH_PENDING);
    {
        uint32_t mv = 0;
        for (uint32_t i = 0; i < g_patch.n; ++i) {
            const AmBpOp *o = &g_patch.ops[i];
            if (o->op != AM_BP_MOVE_CHILD) continue;
            if (mv == 0) { CHECK_EQ(o->b, idC); CHECK_EQ(o->c, 3); }
            if (mv == 1) { CHECK_EQ(o->b, idD); CHECK_EQ(o->c, 2); }
            mv++;
        }
        CHECK_EQ(mv, 2);
        sim_children(app, &g_patch, abdc, 4);
        REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
    }
    /* canonical [A,B] -> [N0,B,N1,A] */
    uint32_t ab[2] = { 1, 2 }, nbna[4] = { 5, 2, 6, 1 };
    REQUIRE(keys_set(app, ab, 2, true) == AM_STATUS_PATCH_PENDING);
    idB = find_node(app, AM_VIEW_BOX, 2)->node_id;
    REQUIRE(keys_set(app, nbna, 4, false) == AM_STATUS_PATCH_PENDING);
    {
        /* order: CREATE N0, CREATE N1, MOVE(B,0), INSERT(N0,0), INSERT(N1,2) */
        uint32_t seq_i = 0, n0 = 0, n1 = 0;
        for (uint32_t i = 0; i < g_patch.n; ++i) {
            const AmBpOp *o = &g_patch.ops[i];
            if (o->op == AM_BP_CREATE) {
                if (seq_i == 0) n0 = o->node_id;
                if (seq_i == 1) n1 = o->node_id;
                CHECK(seq_i < 2);
                seq_i++;
            } else if (o->op == AM_BP_MOVE_CHILD) {
                CHECK_EQ(seq_i, 2);
                CHECK_EQ(o->b, idB);
                CHECK_EQ(o->c, 0);
                seq_i++;
            } else if (o->op == AM_BP_INSERT_CHILD) {
                if (seq_i == 3) { CHECK_EQ(o->b, n0); CHECK_EQ(o->c, 0); }
                if (seq_i == 4) { CHECK_EQ(o->b, n1); CHECK_EQ(o->c, 2); }
                seq_i++;
            }
        }
        CHECK_EQ(seq_i, 5);
        CHECK(n0 != 0 && n1 != 0 && n0 < n1);
        sim_children(app, &g_patch, nbna, 4);
        REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
    }
    /* deletions + insertions + reorders: every subset of [1..5], reversed, with
     * fresh keys 6 (front) and 7 (middle) */
    for (uint32_t mask = 0; mask < 32U; ++mask) {
        uint32_t full5[5] = { 1, 2, 3, 4, 5 }, kept[5], kn = 0, tgt[8], tn = 0;
        for (uint32_t i = 0; i < 5; ++i) if (mask & (1U << i)) kept[kn++] = i + 1;
        tgt[tn++] = 6;
        for (uint32_t i = kn; i > 0; --i) {
            tgt[tn++] = kept[i - 1];
            if (i - 1 == kn / 2) tgt[tn++] = 7;
        }
        if (kn == 0) tgt[tn++] = 7;
        REQUIRE(keys_set(app, full5, 5, true) == AM_STATUS_PATCH_PENDING);
        REQUIRE(keys_set(app, tgt, tn, false) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(patch_count(&g_patch, AM_BP_CREATE), 2);
        CHECK_EQ(patch_count(&g_patch, AM_BP_DESTROY), 5 - kn);
        CHECK_EQ(patch_count(&g_patch, AM_BP_REMOVE_CHILD), 5 - kn);
        CHECK_EQ(patch_count(&g_patch, AM_BP_INSERT_CHILD), 2);
        CHECK_EQ(patch_count(&g_patch, AM_BP_MOVE_CHILD), kn > 0 ? kn - 1 : 0);
        sim_children(app, &g_patch, tgt, tn);
        REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
    }
    /* duplicate sibling keys fail closed */
    {
        uint32_t dup[3] = { 1, 2, 1 };
        uint32_t seq = am_app_committed_frame_seq(app);
        CHECK_EQ(keys_set(app, dup, 3, false), AM_ERR_DUP_KEY);
        CHECK_EQ(app->turn_state, AM_TURN_IDLE);
        CHECK_EQ(am_app_committed_frame_seq(app), seq);
    }
    /* frame_seq rollover promotes to FULL_RESET with ids restarting at 1 */
    {
        uint32_t k2[2] = { 1, 2 };
        REQUIRE(keys_set(app, k2, 2, true) == AM_STATUS_PATCH_PENDING);
        app->committed_frame_seq = AM_ROLLOVER_LIMIT - 1U;
        uint32_t nve = app->next_view_epoch;
        REQUIRE(keys_set(app, k2, 2, false) == AM_STATUS_PATCH_PENDING);
        CHECK(g_patch.flags & AMBP_FLAG_FULL_RESET);
        CHECK_EQ(g_patch.epoch, nve);
        CHECK_EQ(g_patch.seq, 1);
        CHECK_EQ(g_patch.ops[0].op, AM_BP_CREATE);
        CHECK_EQ(g_patch.ops[0].node_id, 1);
        REQUIRE(am_app_commit(app, app->turn.token) == AM_OK);
        CHECK_EQ(am_app_committed_frame_seq(app), 1);
        /* epoch exhaustion fails closed on every FULL_RESET path */
        app->next_view_epoch = AM_ROLLOVER_LIMIT;
        AmPatchEnvelope pe;
        CHECK_EQ(am_app_emit_recovery_reset(app, &pe), AM_ERR_EPOCH_EXHAUSTED);
        app->committed_frame_seq = AM_ROLLOVER_LIMIT - 1U;
        CHECK_EQ(keys_set(app, k2, 2, false), AM_ERR_EPOCH_EXHAUSTED);
        CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    }
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 2. Flexbox + SCROLL_VIEW                                                  */
/* ========================================================================= */

static void flex(const AmFlexItem *it, uint32_t n, int64_t inner, int64_t gaps, int64_t *out) {
    uint8_t fl[16];
    uint32_t un[16];
    int64_t work = 1000000;
    CHECK_EQ(am_flex_resolve(it, n, inner, gaps, out, fl, un, &work), AM_OK);
}

static void test_flex(void) {
    int64_t s[8];
    {   /* grow with max-violation freeze, then +1 DOM-order remainder */
        AmFlexItem it[3] = { { 0, 0, 50, 1, 1 }, { 0, 0, AM_Q4_COORD_MAX, 1, 1 }, { 0, 0, AM_Q4_COORD_MAX, 2, 1 } };
        flex(it, 3, 300, 0, s);
        CHECK_EQ(s[0], 50); CHECK_EQ(s[1], 84); CHECK_EQ(s[2], 166);
    }
    {   /* shrink weighted by shrink*basis, -1 remainder to first */
        AmFlexItem it[2] = { { 100, 0, AM_Q4_COORD_MAX, 0, 1 }, { 50, 0, AM_Q4_COORD_MAX, 0, 1 } };
        flex(it, 2, 100, 0, s);
        CHECK_EQ(s[0], 66); CHECK_EQ(s[1], 34);
    }
    {   /* shrink with min-violation freeze */
        AmFlexItem it[2] = { { 100, 90, AM_Q4_COORD_MAX, 0, 1 }, { 100, 0, AM_Q4_COORD_MAX, 0, 1 } };
        flex(it, 2, 100, 0, s);
        CHECK_EQ(s[0], 90); CHECK_EQ(s[1], 10);
    }
    {   /* gaps subtract before distribution */
        AmFlexItem it[3] = { { 0, 0, AM_Q4_COORD_MAX, 1, 1 }, { 0, 0, AM_Q4_COORD_MAX, 1, 1 }, { 0, 0, AM_Q4_COORD_MAX, 1, 1 } };
        flex(it, 3, 100, 10, s);
        CHECK_EQ(s[0], 30); CHECK_EQ(s[1], 30); CHECK_EQ(s[2], 30);
        flex(it, 3, 101, 10, s);
        CHECK_EQ(s[0], 31); CHECK_EQ(s[1], 30); CHECK_EQ(s[2], 30);
    }
    {   /* flex_shrink == 0 items frozen; overflow stays (E empty) */
        AmFlexItem it[2] = { { 80, 0, AM_Q4_COORD_MAX, 0, 0 }, { 80, 0, AM_Q4_COORD_MAX, 0, 0 } };
        flex(it, 2, 100, 0, s);
        CHECK_EQ(s[0], 80); CHECK_EQ(s[1], 80);
    }
    {   /* all items reach max: remainder stays as underflow */
        AmFlexItem it[2] = { { 0, 0, 10, 1, 1 }, { 0, 0, 20, 1, 1 } };
        flex(it, 2, 100, 0, s);
        CHECK_EQ(s[0], 10); CHECK_EQ(s[1], 20);
    }
    {   /* min == max frozen, base clamped */
        AmFlexItem it[2] = { { 5, 40, 40, 1, 1 }, { 0, 0, AM_Q4_COORD_MAX, 1, 1 } };
        flex(it, 2, 100, 0, s);
        CHECK_EQ(s[0], 40); CHECK_EQ(s[1], 60);
    }
    {   /* exact 128-bit muldiv with large shrink weights */
        AmFlexItem it[2] = { { AM_Q4_COORD_MAX, 0, AM_Q4_COORD_MAX, 0, 4096 }, { AM_Q4_COORD_MAX, 0, AM_Q4_COORD_MAX, 0, 4096 } };
        flex(it, 2, AM_Q4_COORD_MAX, 0, s);
        CHECK_EQ(s[0] + s[1], AM_Q4_COORD_MAX);
        CHECK(s[0] - s[1] <= 1 && s[0] - s[1] >= -1);
    }
    {   /* work pre-charge fails closed */
        AmFlexItem it[2] = { { 0, 0, 100, 1, 1 }, { 0, 0, 100, 1, 1 } };
        uint8_t fl[2];
        uint32_t un[2];
        int64_t work = 1;
        CHECK_EQ(am_flex_resolve(it, 2, 100, 0, s, fl, un, &work), AM_ERR_FUEL);
    }
    /* justify gap remainders: +1 to the first r gaps */
    int64_t sz[3] = { 10, 10, 10 }, pos[3];
    am_flex_positions(sz, 3, 101, 0, AM_JUSTIFY_BETWEEN, pos);
    CHECK_EQ(pos[0], 0); CHECK_EQ(pos[1], 46); CHECK_EQ(pos[2], 91);
    am_flex_positions(sz, 3, 100, 0, AM_JUSTIFY_EVENLY, pos);
    CHECK_EQ(pos[0], 18); CHECK_EQ(pos[1], 46); CHECK_EQ(pos[2], 73);
    am_flex_positions(sz, 3, 100, 0, AM_JUSTIFY_AROUND, pos);
    CHECK(pos[0] >= 0 && pos[2] + 10 <= 100 && pos[1] > pos[0] + 10 && pos[2] > pos[1] + 10);
    am_flex_positions(sz, 3, 100, 5, AM_JUSTIFY_CENTER, pos);
    CHECK_EQ(pos[0], 30); CHECK_EQ(pos[1], 45); CHECK_EQ(pos[2], 60);
    am_flex_positions(sz, 3, 100, 5, AM_JUSTIFY_END, pos);
    CHECK_EQ(pos[0], 60); CHECK_EQ(pos[2], 90);
    {   /* Extreme int64/int32 inputs saturate cleanly without signed-overflow UB or NULL deref. */
        AmFlexItem ext_it[2] = {
            { INT64_MAX, 0, INT64_MAX, 1, INT32_MAX },
            { 1, 0, INT64_MAX, -1, -1 }
        };
        int64_t ext_s[2] = { 0, 0 };
        uint8_t fl[2];
        uint32_t un[2];
        int64_t work = 1000;
        CHECK_EQ(am_flex_resolve(ext_it, 2, 100, 0, ext_s, fl, un, &work), AM_OK);
        CHECK_EQ(am_flex_resolve(NULL, 1, 100, 0, ext_s, fl, un, &work), AM_ERR_INVALID);
        int64_t ext_sz[2] = { INT64_MAX, 10 };
        int64_t ext_pos[2] = { 0, 0 };
        CHECK_EQ(am_flex_positions(ext_sz, 2, INT64_MAX, INT64_MAX, AM_JUSTIFY_BETWEEN, ext_pos), AM_OK);
        CHECK_EQ(am_flex_positions(ext_sz, 2, INT64_MIN, INT64_MIN, AM_JUSTIFY_START, ext_pos), AM_OK);
        CHECK_EQ(am_flex_positions(NULL, 1, 100, 0, AM_JUSTIFY_START, ext_pos), AM_ERR_INVALID);
    }
}

static void test_scroll_view(void) {
    size_t len;
    uint8_t *bc = app_scroll(&len);
    AmApp *app = mk_app(0, bc, len);
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 1600, 1);
    AmPatchEnvelope pe;
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(g_patch.flags & AMBP_FLAG_FULL_RESET);
    /* root SCROLL_VIEW = id 1: content = pad_top 32 + 160 + pad_bot 48 */
    const AmBpOp *op = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 1, AM_PROP_SCROLL_CONTENT_H);
    CHECK(op != NULL && op->i32 == 240);
    CHECK(patch_find(&g_patch, AM_BP_SCROLL_RESTORE, 1) != NULL);
    const AmBpOp *fr = patch_find(&g_patch, AM_BP_SET_FRAME, 2);
    CHECK(fr != NULL && fr->y == 32 && fr->h == 160);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* 9,000,000 q4 child: content * 16 <= 4194304 * 256 at 1x */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 9000000, 0, am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    op = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 1, AM_PROP_SCROLL_CONTENT_H);
    CHECK(op != NULL && op->i32 == 9000080);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* same content at 8x display scale exceeds 4,194,304 px -> AM_ERR_OVERFLOW */
    uint32_t seq = am_app_committed_frame_seq(app);
    ev_sync(&e, app, 0);
    ev_viewport(&e, 128, 1600, 1600, 2);
    CHECK_EQ(step(app, &e, &pe), AM_ERR_OVERFLOW);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    CHECK_EQ(am_app_committed_frame_seq(app), seq);
    /* fits again at 8x once content shrinks below 8388608 q4 */
    ev_sync(&e, app, 0);
    ev_viewport(&e, 128, 1600, 1600, 2);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8388608 - 80, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(step_commit(app, &e), AM_OK);
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8388608 - 79, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(step(app, &e, &pe), AM_ERR_OVERFLOW);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 3. LazyList                                                               */
/* ========================================================================= */

static void test_lazy_kernel(void) {
    AmLazyIn in;
    AmLazyOut o;
    memset(&in, 0, sizeof(in));
    in.total = 0;
    in.item_h = 160;
    in.viewport_h = 1600;
    in.display_scale = 16;
    in.base_ov = 4;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK(o.first_idx == 0 && o.end_idx == 0 && o.vis_first == 0 && o.vis_end == 0);
    in.total = 1000;
    in.viewport_h = 0;
    in.committed_eff = 5000;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK(o.first_idx == 0 && o.end_idx == 0);
    CHECK_EQ(o.max_scroll, 160000);
    CHECK_EQ(o.clamped_scroll, 5000);
    /* worst_vis_rows is offset-independent: (vh-1)/ih + 2 > max_rows fails for every offset */
    in.item_h = 16;
    in.display_scale = 16;
    in.viewport_h = 16 * 255 + 1; /* worst = 255 + 2 = 257 > 256 */
    for (int64_t off = 0; off < 64; off += 7) {
        in.committed_eff = off;
        CHECK_EQ(am_lazy_compute_window(&in, &o), AM_ERR_VIEWPORT_ROWS);
    }
    in.viewport_h = 16 * 254 + 1; /* worst = 256: never fails for any sub-row offset */
    for (int64_t off = 0; off < 64; off += 1) {
        in.committed_eff = off;
        CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
        CHECK(o.end_idx - o.first_idx <= 256);
        CHECK(o.first_idx <= o.vis_first && o.vis_end <= o.end_idx);
    }
    /* scale-aware max_rows: 8x display with 65536 q4 rows -> 64 rows */
    CHECK_EQ(am_lazy_max_rows(128, 65536), 64);
    in.item_h = 65536;
    in.display_scale = 128;
    in.viewport_h = 65536 * 62 + 1; /* worst = 64 */
    in.committed_eff = 0;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    in.viewport_h = 65536 * 63 + 1; /* worst = 65 > 64 */
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_ERR_VIEWPORT_ROWS);
    /* visible-first overscan trimming: budget 256 - 250 = 6 rows of overscan */
    in.item_h = 16;
    in.display_scale = 128;
    in.total = 100000;
    in.viewport_h = 16 * 250;
    in.base_ov = 40;
    in.max_ov = 20;
    in.velocity = 100000;
    in.committed_eff = 16 * 5000;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK_EQ(o.vis_first, 5000);
    CHECK_EQ(o.vis_end, 5250);
    CHECK_EQ(o.first_idx, 4997);
    CHECK_EQ(o.end_idx, 5253);
    CHECK_EQ(o.window_origin, 4997 * 16);
    /* near top: ov_top limited by vis_first, ov_bot by rem - ov_top */
    in.committed_eff = 16;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK_EQ(o.first_idx, 0);
    CHECK_EQ(o.end_idx, 1 + 250 + 5);
    /* jump: new jump_seq clamps target and bumps gen; stale jump ignored */
    in.committed_jump_seq = 3;
    in.req_jump_seq = 4;
    in.req_jump_target = INT64_C(1) << 40;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK(o.gen_bumped && o.new_jump && o.staged_jump_seq == 4);
    CHECK_EQ(o.clamped_scroll, o.max_scroll);
    in.req_jump_seq = 3;
    in.committed_max_scroll = o.max_scroll;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK(!o.gen_bumped && !o.new_jump && o.staged_jump_seq == 3);
    /* contraction bumps gen */
    in.committed_max_scroll = o.max_scroll + 1;
    CHECK_EQ(am_lazy_compute_window(&in, &o), AM_OK);
    CHECK(o.gen_bumped);
    /* fail-closed NULL & out-of-envelope guards prevent div-by-zero and signed overflow */
    CHECK_EQ(am_lazy_compute_window(NULL, &o), AM_ERR_INVALID);
    CHECK_EQ(am_lazy_compute_window(&in, NULL), AM_ERR_INVALID);
    AmLazyIn bad = in;
    bad.item_h = 0;
    CHECK_EQ(am_lazy_compute_window(&bad, &o), AM_ERR_INVALID);
    bad = in;
    bad.item_h = INT32_MIN;
    CHECK_EQ(am_lazy_compute_window(&bad, &o), AM_ERR_INVALID);
    bad = in;
    bad.display_scale = 0;
    CHECK_EQ(am_lazy_compute_window(&bad, &o), AM_ERR_INVALID);
    bad = in;
    bad.total = AM_MAX_LAZY_TOTAL + 1U;
    CHECK_EQ(am_lazy_compute_window(&bad, &o), AM_ERR_INVALID);
}

static void test_lazy_pipeline(void) {
    size_t len;
    uint8_t *bc = app_lazy(&len, true);
    AmApp *app = mk_app(0, bc, len);
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 16000, 1);
    AmPatchEnvelope pe;
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    const AmBpOp *lw = patch_find(&g_patch, AM_BP_LIST_WINDOW, 2);
    CHECK(lw != NULL);
    if (lw != NULL) {
        CHECK_EQ(lw->list_id, 42);
        CHECK_EQ(lw->total, 1000);
        CHECK_EQ(lw->first, 0);
        CHECK_EQ(lw->end, 12);
        CHECK_EQ(lw->content_h, 160000);
        CHECK_EQ(lw->scroll_gen, 0);
    }
    CHECK_EQ(patch_count(&g_patch, AM_BP_CREATE), 2 + 12);
    /* window-relative row frames */
    for (uint32_t r = 0; r < 12; ++r) {
        const AmBpOp *f = patch_find(&g_patch, AM_BP_SET_FRAME, 3 + r);
        CHECK(f != NULL && f->y == (int32_t)(r * 160) && f->h == 160 && f->w == 1600);
    }
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* sub-row frame shrink 1600 -> 1590: same window, OP_LIST_WINDOW still emitted */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1590, 0, am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(!(g_patch.flags & AMBP_FLAG_FULL_RESET));
    lw = patch_find(&g_patch, AM_BP_LIST_WINDOW, 2);
    CHECK(lw != NULL && lw->first == 0 && lw->end == 12);
    const AmBpOp *f = patch_find(&g_patch, AM_BP_SET_FRAME, 2);
    CHECK(f != NULL && f->h == 1590);
    CHECK_EQ(patch_count(&g_patch, AM_BP_CREATE), 0);
    CHECK_EQ(patch_count(&g_patch, AM_BP_SET_FRAME), 1);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* unchanged frame -> no LIST_WINDOW */
    ev_sync(&e, app, 0);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK_EQ(g_patch.n, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* viewport taller than 256 rows fails closed */
    uint32_t seq = am_app_committed_frame_seq(app);
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 160 * 256, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(step(app, &e, &pe), AM_ERR_VIEWPORT_ROWS);
    CHECK_EQ(am_app_committed_frame_seq(app), seq);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 160 * 254 + 1, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(step_commit(app, &e), AM_OK);
    am_app_destroy(app);
    free(bc);

    /* LAZY_LIST with total > 0 but no render_row -> AM_ERR_NO_ROW_RENDERER */
    bc = app_lazy(&len, false);
    app = mk_app(0, bc, len);
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 16000, 1);
    CHECK_EQ(step(app, &e, &pe), AM_ERR_NO_ROW_RENDERER);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    CHECK(!app->has_tree);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 4. Two-space old-gen compaction                                           */
/* ========================================================================= */

typedef struct {
    AmApp   *app;
    uint32_t objs, old_objs, strs;
    bool     bad;
} Walk;

static const AmArena *walk_space(AmApp *app, const void *p) {
    const AmArena *all[7] = { &app->nursery[0], &app->nursery[1], &app->old_gen[0], &app->old_gen[1],
                              &app->frame, &app->code[0].str_arena, &app->code[1].str_arena };
    for (uint32_t i = 0; i < 7; ++i) {
        if (am_arena_contains(all[i], p, 8)) return all[i];
    }
    return NULL;
}

/* Every pointer reachable from the committed root must lie in the committed
 * nursery or committed old space; old-gen objects may only reference old-gen. */
static void walk_val(Walk *w, AmVal v, bool parent_old, uint32_t depth) {
    if (!am_val_is_ptr(v) || depth > 70) return;
    void *p = am_val_raw_ptr(v);
    const AmArena *s = walk_space(w->app, p);
    const AmArena *cn = &w->app->nursery[w->app->state_active];
    const AmArena *co = &w->app->old_gen[w->app->old_active];
    if (s != cn && s != co) {
        w->bad = true;
        return;
    }
    if (parent_old && s != co) {
        w->bad = true;
        return;
    }
    if (!am_ptr_valid(s, p, (uint8_t)am_val_tag(v))) {
        w->bad = true;
        return;
    }
    w->objs++;
    bool is_old = s == co;
    if (is_old) w->old_objs++;
    AmObjHdr *h = (AmObjHdr *)p;
    if (h->kind_tag == AM_TAG_VEC) {
        AmVal *el = am_vec_elems(h);
        for (uint32_t i = 0; i < am_vec_count(h); ++i) walk_val(w, el[i], is_old, depth + 1);
    } else if (h->kind_tag == AM_TAG_STR) {
        w->strs++;
        const uint8_t *b = am_str_bytes(h);
        if (h->payload_len != GC_BIG || b[0] != 'x' || b[GC_BIG - 1] != 'x') w->bad = true;
    } else if (h->kind_tag == AM_TAG_PAIR) {
        AmPairObj *pr = (AmPairObj *)h;
        walk_val(w, pr->car, is_old, depth + 1);
        walk_val(w, pr->cdr, is_old, depth + 1);
    } else if (h->kind_tag == AM_TAG_STRUCT) {
        AmStructObj *so = (AmStructObj *)h;
        for (uint32_t i = 0; i < so->field_count; ++i) walk_val(w, am_struct_fields(so)[i], is_old, depth + 1);
    }
}

static Walk walk_committed(AmApp *app) {
    Walk w;
    memset(&w, 0, sizeof(w));
    w.app = app;
    walk_val(&w, app->committed_state, false, 0);
    return w;
}

static uint32_t gc_state_len(AmApp *app) {
    AmObjHdr *h = am_val_obj(&app->ctx, app->committed_state, AM_TAG_VEC);
    return h != NULL ? am_vec_count(h) : 0xFFFFFFFFU;
}

static int gc_tap(AmApp *app, int64_t keep, int32_t mode, AmPatchEnvelope *pe) {
    Ev e;
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, keep, mode, am_app_committed_view_epoch(app));
    return step(app, &e, pe);
}

static void test_gc(void) {
    size_t len;
    uint8_t *bc = app_gc(&len);
    AmPatchEnvelope pe;

    /* (a) compaction commit with K = 3 live strings */
    AmApp *app = mk_app(0, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    uint32_t old0 = app->old_active, comps0 = app->gc_compactions;
    bool compacted = false;
    for (uint32_t i = 0; i < 24 && !compacted; ++i) {
        size_t before = app->old_gen[app->old_active].used;
        REQUIRE(gc_tap(app, 3, 0, &pe) == AM_STATUS_PATCH_PENDING);
        compacted = app->turn.compacted;
        CHECK(app->turn.state_changed);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        Walk w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, i + 1 < 3 ? i + 1 : 3);
        if (!compacted) CHECK(app->old_gen[app->old_active].used >= before);
    }
    CHECK(compacted);
    CHECK(app->old_active != old0);
    CHECK(app->gc_compactions > comps0);
    CHECK(app->old_gen[app->old_active].used < 5U * 1024U * 1024U);
    {
        Walk w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, 3);
        CHECK_EQ(w.old_objs, 3);
        CHECK_EQ(gc_state_len(app), 3);
    }
    /* keep working after compaction */
    REQUIRE(gc_tap(app, 3, 2, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    {
        Walk w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, 3);
        CHECK_EQ(w.objs, w.old_objs); /* fully frozen: vec + strings old */
    }

    /* (b) abort after a staged compaction */
    bool aborted = false;
    for (uint32_t i = 0; i < 24 && !aborted; ++i) {
        size_t before = app->old_gen[app->old_active].used;
        uint32_t oa = app->old_active, sa = app->state_active;
        AmVal cs = app->committed_state;
        REQUIRE(gc_tap(app, 3, 0, &pe) == AM_STATUS_PATCH_PENDING);
        if (app->turn.compacted) {
            CHECK(app->old_gen[1U - oa].used > 0);
            CHECK_EQ(am_app_abort(app, pe.pending_token, AM_ABORT_VALIDATION), AM_OK);
            aborted = true;
            CHECK_EQ(app->old_active, oa);
            CHECK_EQ(app->state_active, sa);
            CHECK_EQ(app->committed_state, cs);
            CHECK_EQ(app->old_gen[oa].used, before);
            CHECK_EQ(app->old_gen[1U - oa].used, 0);
            CHECK_EQ(app->nursery[1U - sa].used, 0);
            Walk w = walk_committed(app);
            CHECK(!w.bad);
            CHECK_EQ(w.strs, 3);
            /* retried turn compacts again and commits */
            REQUIRE(gc_tap(app, 3, 0, &pe) == AM_STATUS_PATCH_PENDING);
            CHECK(app->turn.compacted);
            REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
            CHECK(app->old_active != oa);
            w = walk_committed(app);
            CHECK(!w.bad);
            CHECK_EQ(w.strs, 3);
        } else {
            REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        }
    }
    CHECK(aborted);
    am_app_destroy(app);

    /* (c) keep-all: post-compaction occupancy still > 80% -> AM_ERR_OOM */
    app = mk_app(0, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    int rc = AM_OK;
    uint32_t committed = 0;
    for (uint32_t i = 0; i < 24; ++i) {
        uint32_t oa = app->old_active;
        size_t before = app->old_gen[oa].used;
        AmVal cs = app->committed_state;
        rc = gc_tap(app, 0, 0, &pe);
        if (rc != AM_STATUS_PATCH_PENDING) {
            CHECK_EQ(rc, AM_ERR_OOM);
            CHECK_EQ(app->turn_state, AM_TURN_IDLE);
            CHECK_EQ(app->old_active, oa);
            CHECK_EQ(app->old_gen[oa].used, before);
            CHECK_EQ(app->old_gen[1U - oa].used, 0);
            CHECK_EQ(app->committed_state, cs);
            break;
        }
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        committed++;
    }
    CHECK_EQ(rc, AM_ERR_OOM);
    CHECK(committed >= 11 && committed <= 13);
    {
        Walk w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, committed);
        CHECK_EQ(gc_state_len(app), committed);
    }
    /* a non-allocating turn still commits */
    {
        Ev e;
        ev_sync(&e, app, 0);
        CHECK_EQ(step_commit(app, &e), AM_OK);
    }
    am_app_destroy(app);

    /* (d) OOM mid-copy in BOTH the minor attempt and the compaction copy */
    app = mk_app(0, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    for (uint32_t i = 0; i < 12; ++i) {
        REQUIRE(gc_tap(app, 0, 0, &pe) == AM_STATUS_PATCH_PENDING);
        CHECK(!app->turn.compacted);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    }
    for (uint32_t i = 0; i < 3; ++i) {
        REQUIRE(gc_tap(app, 0, 1, &pe) == AM_STATUS_PATCH_PENDING);
        CHECK(!app->turn.compacted);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    }
    {
        Walk w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, 15);
        CHECK_EQ(w.old_objs, 12);
        uint32_t oa = app->old_active, sa = app->state_active;
        size_t before = app->old_gen[oa].used;
        uint32_t comps = app->gc_compactions;
        AmVal cs = app->committed_state;
        /* freeze-all promotes 3 nursery strings + 1 new: 12 + 4 MiB > 16 MiB */
        CHECK_EQ(gc_tap(app, 0, 2, &pe), AM_ERR_OOM);
        CHECK_EQ(app->gc_compactions, comps + 1U);
        CHECK_EQ(app->old_active, oa);
        CHECK_EQ(app->state_active, sa);
        CHECK_EQ(app->committed_state, cs);
        CHECK_EQ(app->old_gen[oa].used, before);
        CHECK_EQ(app->old_gen[1U - oa].used, 0);
        CHECK_EQ(app->nursery[1U - sa].used, 0);
        w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, 15);
        CHECK_EQ(w.old_objs, 12);
        /* still alive: dropping state to 1 string commits via compaction */
        REQUIRE(gc_tap(app, 1, 0, &pe) == AM_STATUS_PATCH_PENDING);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        w = walk_committed(app);
        CHECK(!w.bad);
        CHECK_EQ(w.strs, 1);
    }
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 5. Direct snapshot recovery                                               */
/* ========================================================================= */

static void test_recovery(void) {
    size_t len;
    uint8_t *bc = app_rich(&len);
    AmApp *app = mk_app(0, bc, len);
    bootstrap(app, 16, 3200, 16000, 1);
    const AmTNode *root = find_node(app, AM_VIEW_VSTACK, 0);
    REQUIRE(root != NULL);
    Ev e;
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, root->node_id, 7, 0, 0, am_app_committed_view_epoch(app));
    AmPatchEnvelope pe;
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(!(g_patch.flags & AMBP_FLAG_FULL_RESET));
    const AmTNode *lst = NULL;
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    lst = find_node(app, AM_VIEW_LAZY_LIST, 3);
    REQUIRE(lst != NULL);
    CHECK_EQ(lst->scroll_gen, 1);
    CHECK_EQ(lst->jump_seq, 1);
    CHECK_EQ(lst->eff_scroll, 1000);
    const AmTNode *tf = find_node(app, AM_VIEW_TEXT_FIELD, 1);
    REQUIRE(tf != NULL);
    CHECK_EQ(tf->text_rev, 3);
    const AmTNode *bx = find_node(app, AM_VIEW_BOX, 101);
    REQUIRE(bx != NULL);
    uint8_t *ctb = app->tree_buf[app->tree_active];
    AmTreeHdr *ch = am_tree_hdr(ctb);
    uint32_t N = ch->node_count;
    {
        uint32_t max_id = 0;
        for (uint32_t i = 0; i < N; ++i) {
            if (am_tree_nodes(ctb)[i].node_id > max_id) max_id = am_tree_nodes(ctb)[i].node_id;
        }
        CHECK(max_id > N); /* incremental remounts left ids sparse: renumbering is observable */
        CHECK_EQ(bx->node_id, 18); /* fresh monotonic id after the 17-node bootstrap */
    }

    /* committed pre-order (old ids, binds) */
    uint32_t pre_old[64], pre_n = 0;
    {
        AmTNode *nodes = am_tree_nodes(ctb);
        uint32_t stack[64], sp = 0;
        AmTPresent *pr = (AmTPresent *)(void *)(ctb + ch->present_off);
        for (int32_t i = (int32_t)ch->present_count - 1; i >= 0; --i) stack[sp++] = pr[i].root - 1;
        stack[sp++] = ch->main_root - 1;
        while (sp > 0) {
            uint32_t ix = stack[--sp];
            pre_old[pre_n++] = ix;
            for (int32_t c = (int32_t)nodes[ix].child_count - 1; c >= 0; --c) stack[sp++] = nodes[ix].first_child + (uint32_t)c;
        }
    }
    CHECK_EQ(pre_n, N);

    /* snapshot of untouched State spaces */
    uint32_t sa = app->state_active, oa = app->old_active, ta = app->tree_active;
    AmVal cs = app->committed_state;
    size_t nu0 = app->nursery[0].used, nu1 = app->nursery[1].used;
    size_t og0 = app->old_gen[0].used, og1 = app->old_gen[1].used;
    uint64_t hn = fnv(app->nursery[sa].base, app->nursery[sa].used);
    uint64_t ho = fnv(app->old_gen[oa].base, app->old_gen[oa].used);
    uint64_t ht = fnv(ctb, am_tree_bytes(ch));
    uint32_t next_epoch = app->next_view_epoch;
    uint32_t gc_runs = app->gc_runs;

    REQUIRE(am_app_emit_recovery_reset(app, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app->ctx.fuel, AM_MAX_FUEL_INSTR); /* zero update()/view()/render_row */
    CHECK_EQ(app->gc_runs, gc_runs);
    CHECK_EQ(pe.consumed_count, 0);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    CHECK_EQ(pe.measure_env_gen, ch->measure_env_gen);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(g_patch.flags & AMBP_FLAG_FULL_RESET);
    CHECK_EQ(g_patch.epoch, next_epoch);
    CHECK_EQ(g_patch.seq, 1);
    /* CREATE ids 1..N in pre-order with the committed kinds */
    uint32_t ci = 0;
    AmTNode *on = am_tree_nodes(ctb);
    for (uint32_t i = 0; i < g_patch.n; ++i) {
        const AmBpOp *o = &g_patch.ops[i];
        if (o->op != AM_BP_CREATE) continue;
        CHECK_EQ(o->node_id, ci + 1);
        if (ci < pre_n) CHECK_EQ(o->a, on[pre_old[ci]].kind);
        ci++;
    }
    CHECK_EQ(ci, N);
    const AmBpOp *sr = NULL;
    for (uint32_t i = 0; i < g_patch.n; ++i) if (g_patch.ops[i].op == AM_BP_SET_ROOT) sr = &g_patch.ops[i];
    CHECK(sr != NULL && sr->node_id == 1);
    /* presentation stack root remapped */
    const AmBpOp *ps = NULL;
    for (uint32_t i = 0; i < g_patch.n; ++i) if (g_patch.ops[i].op == AM_BP_PRESENT_STACK) ps = &g_patch.ops[i];
    CHECK(ps != NULL);
    if (ps != NULL) {
        CHECK_EQ(ps->payload[0], 1);
        CHECK_EQ(am_rd_u32(ps->payload + 1), 1);
        CHECK_EQ(am_rd_u32(ps->payload + 5), N);
        CHECK_EQ(ps->payload[9], AM_PRES_NAV);
        CHECK_EQ(am_rd_u16(ps->payload + 10), 5);
        CHECK(memcmp(ps->payload + 12, "Title", 5) == 0);
    }
    /* bindings remapped old id -> new pre-order id */
    uint32_t binds = 0;
    for (uint32_t k = 0; k < pre_n; ++k) {
        const AmTNode *o = &on[pre_old[k]];
        const AmTBind *b = am_tree_binds(ctb, o);
        for (uint32_t j = 0; j < o->bind_count; ++j) {
            bool found = false;
            for (uint32_t i = 0; i < g_patch.n; ++i) {
                const AmBpOp *op = &g_patch.ops[i];
                if (op->op == AM_BP_BIND_EVENT && op->node_id == k + 1 && op->a == b[j].ev_kind &&
                    op->b == b[j].handler_id) found = true;
            }
            CHECK(found);
            binds++;
        }
    }
    CHECK_EQ(binds, 5);
    CHECK_EQ(patch_count(&g_patch, AM_BP_BIND_EVENT), 5);
    /* TEXT_FIELD rebased: (TEXT "1", TEXT_REV 1) */
    uint32_t tf_new = 2;
    const AmBpOp *rev = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, tf_new, AM_PROP_TEXT_REV);
    CHECK(rev != NULL && rev->i32 == 1);
    const AmBpOp *txt = patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, tf_new, AM_PROP_TEXT);
    CHECK(txt != NULL && txt->str_len == 1 && txt->str[0] == '1');
    /* LAZY_LIST rebased scroll_gen 0, committed offset + jump watermark */
    const AmBpOp *lw = NULL;
    for (uint32_t i = 0; i < g_patch.n; ++i) if (g_patch.ops[i].op == AM_BP_LIST_WINDOW) lw = &g_patch.ops[i];
    CHECK(lw != NULL);
    if (lw != NULL) {
        CHECK_EQ(lw->node_id, 4);
        CHECK_EQ(lw->scroll_gen, 0);
        CHECK_EQ(lw->restore, 1000);
        CHECK_EQ(lw->jump_seq, 1);
        CHECK_EQ(lw->list_id, 42);
        CHECK_EQ(lw->first, lst->first_idx);
        CHECK_EQ(lw->end, lst->end_idx);
    }
    CHECK_EQ(patch_count(&g_patch, AM_BP_SCROLL_TO), 0);
    /* State spaces and committed tree untouched */
    CHECK_EQ(app->state_active, sa);
    CHECK_EQ(app->old_active, oa);
    CHECK_EQ(app->committed_state, cs);
    CHECK_EQ(app->nursery[0].used, nu0);
    CHECK_EQ(app->nursery[1].used, nu1);
    CHECK_EQ(app->old_gen[0].used, og0);
    CHECK_EQ(app->old_gen[1].used, og1);
    CHECK_EQ(fnv(app->nursery[sa].base, app->nursery[sa].used), hn);
    CHECK_EQ(fnv(app->old_gen[oa].base, app->old_gen[oa].used), ho);
    CHECK_EQ(fnv(ctb, am_tree_bytes(ch)), ht);
    /* staged snapshot equals the committed one in size (0-byte delta) */
    AmTreeHdr *sh = am_tree_hdr(app->tree_buf[1U - ta]);
    CHECK_EQ(am_tree_bytes(sh), am_tree_bytes(ch));
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(app->tree_active, 1U - ta);
    CHECK_EQ(app->state_active, sa);
    CHECK_EQ(app->old_active, oa);
    CHECK_EQ(app->committed_state, cs);
    CHECK_EQ(am_app_committed_view_epoch(app), next_epoch);
    CHECK_EQ(am_app_committed_frame_seq(app), 1);
    lst = find_node(app, AM_VIEW_LAZY_LIST, 3);
    CHECK(lst != NULL && lst->scroll_gen == 0 && lst->node_id == 4 && lst->eff_scroll == 1000);
    tf = find_node(app, AM_VIEW_TEXT_FIELD, 1);
    CHECK(tf != NULL && tf->text_rev == 1 && tf->node_id == 2);
    /* renumbered bindings are authoritative: TAP on new root id 1 handler 7 */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, 1, 7, 0, 0, am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(!(g_patch.flags & AMBP_FLAG_FULL_RESET));
    txt = patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT);
    CHECK(txt != NULL && txt->str_len == 1 && txt->str[0] == '2');
    rev = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_TEXT_REV);
    CHECK(rev != NULL && rev->i32 == 3);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);

    /* Wave 19D: recovery FULL_RESET fails closed on AM_ROLLOVER_LIMIT with zero epoch advance. */
    {
        uint32_t saved_ep = app->next_view_epoch;
        app->next_view_epoch = AM_ROLLOVER_LIMIT;
        CHECK_EQ(am_app_emit_recovery_reset(app, &pe), AM_ERR_EPOCH_EXHAUSTED);
        CHECK_EQ(app->next_view_epoch, AM_ROLLOVER_LIMIT);
        app->next_view_epoch = saved_ep;
    }

    /* host-sync divergence -> recovery, damped on the recorded mismatch */
    uint32_t ep = am_app_committed_view_epoch(app);
    ev_begin(&e, 0, ep + 77, 5);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(g_patch.flags & AMBP_FLAG_FULL_RESET);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    ev_begin(&e, 0, ep + 77, 5);
    AmMeasureEnvelope me;
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_OK);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    /* in-sync REQUEST_RESET with zero events -> recovery path */
    ev_sync(&e, app, AM_EV_FLAG_REQUEST_RESET);
    uint32_t fuel_before_runs = app->gc_runs;
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app->ctx.fuel, AM_MAX_FUEL_INSTR);
    CHECK_EQ(app->gc_runs, fuel_before_runs);
    REQUIRE(am_app_abort(app, pe.pending_token, AM_ABORT_HOST_RESET) == AM_OK);
    CHECK(app->force_full_reset);
    REQUIRE(am_app_emit_recovery_reset(app, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK(!app->force_full_reset);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 6. AMBC verifier corpus                                                   */
/* ========================================================================= */

static int verify(const uint8_t *b, size_t len, uint32_t policy) {
    static uint8_t scratch[AM_BC_VERIFY_SCRATCH];
    AmBcView v;
    return am_bc_verify(b, len, policy, scratch, &v);
}

/* Minimal valid module + one extra (possibly invalid) function body. */
static uint8_t *mod_with(size_t *len, void (*extra)(Bc *b), uint32_t cap) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    b->cap_mask = cap;
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 8, &fv);
    ld(b, v, 1, AM_VIEW_BOX);
    ld(b, v, 2, 0);
    vnode(v, 3, 1, 2);
    ret(v, 3);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    if (extra != NULL) extra(b);
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

static void x_oob_reg(Bc *b) { BFn *f = bc_fn(b, 1, 2, NULL); mov(f, 0, 2); ret(f, 0); }
static void x_oob_vec_window(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); mkvec(f, 0, 1, 4); ret(f, 0); }
static void x_oob_call_window(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); call(f, 0, 3, 1); ret(f, 0); }
static void x_oob_vnode_window(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); vnode(f, 0, 0, 5); ret(f, 0); }
static void x_bad_argc_vnode(Bc *b) { BFn *f = bc_fn(b, 1, 8, NULL); vnode(f, 0, 0, 1); ret(f, 0); }
static void x_no_term(Bc *b) { BFn *f = bc_fn(b, 1, 2, NULL); nil(f, 0); }
static void x_bad_branch(Bc *b) { BFn *f = bc_fn(b, 1, 2, NULL); E(f, am_bc_enc_ad_s16(AM_OP_JMP, 0, 5)); ret(f, 0); }
static void x_branch_other_fn(Bc *b) { BFn *f = bc_fn(b, 1, 2, NULL); E(f, am_bc_enc_ad_s16(AM_OP_JMP, 0, -3)); ret(f, 0); }
static void x_bad_utf8(Bc *b) { BFn *f = bc_fn(b, 0, 2, NULL); E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, 0, bc_str(b, "\xC3\x28", 2))); ret(f, 0); }
static void x_bad_opcode(Bc *b) { BFn *f = bc_fn(b, 0, 2, NULL); E(f, ABC(36, 0, 0, 0)); ret(f, 0); }
static void x_trap_nonneg(Bc *b) { BFn *f = bc_fn(b, 0, 2, NULL); E(f, am_bc_enc_ad_s16(AM_OP_TRAP, 0, 1)); }
static void x_bad_subop(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); E(f, ABC(AM_OP_STR_OP, 0, 0, 9)); ret(f, 0); }
static void x_bad_prim(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); prim(f, 0, 0, 40); ret(f, 0); }
static void x_bad_const_idx(Bc *b) { BFn *f = bc_fn(b, 0, 2, NULL); ldc(f, 0, 200); ret(f, 0); }
static void x_bad_callee(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); call(f, 0, 0, 999); ret(f, 0); }
static void x_vecset_window(Bc *b) { BFn *f = bc_fn(b, 1, 4, NULL); E(f, ABC(AM_OP_VEC_SET, 0, 0, 3)); ret(f, 0); }
static void x_locals_too_many(Bc *b) { BFn *f = bc_fn(b, 0, 65, NULL); ret(f, 0); }
static void x_arity_gt_locals(Bc *b) { BFn *f = bc_fn(b, 3, 2, NULL); ret(f, 0); }
static void x_bad_const_kind(Bc *b) { uint16_t c = bc_const(b, 4, 0); BFn *f = bc_fn(b, 0, 2, NULL); ldc(f, 0, c); ret(f, 0); }
static void x_const_oor(Bc *b) { uint16_t c = bc_const(b, AM_CONST_I59, AM_I_MOB_MAX + 1); BFn *f = bc_fn(b, 0, 2, NULL); ldc(f, 0, c); ret(f, 0); }
static void x_str_const_oob(Bc *b) { uint16_t c = bc_const(b, AM_CONST_STR, 50); BFn *f = bc_fn(b, 0, 2, NULL); ldc(f, 0, c); ret(f, 0); }
static void x_good_extra(Bc *b) {
    BFn *f = bc_fn(b, 1, 4, NULL);
    uint32_t j = jif(f, 0);
    E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, 1, bc_str(b, "a\0b\xF0\x9F\x8E\x89", 7)));
    ret(f, 1);
    here(f, j);
    E(f, am_bc_enc_ad_s16(AM_OP_TRAP, 0, AM_ERR_DIV_ZERO));
}
static void x_two_strs(Bc *b) {
    BFn *f = bc_fn(b, 0, 2, NULL);
    E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, 0, bc_str(b, "abcd", 4)));
    E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, 1, bc_str(b, "efgh", 4)));
    ret(f, 0);
}

static void test_verifier(void) {
    size_t len;
    uint8_t *m = mod_with(&len, x_good_extra, 0);
    CHECK_EQ(verify(m, len, 0), AM_OK);
    /* also loads + boots */
    AmApp *app = am_app_create(0);
    REQUIRE(app != NULL);
    CHECK_EQ(am_app_load_bytecode(app, m, len), AM_OK);
    CHECK_EQ(am_app_load_bytecode(app, m, len), AM_ERR_INVALID); /* slot already loaded */
    am_app_destroy(app);
    /* truncated */
    CHECK_EQ(verify(m, len - 1, 0), AM_ERR_VERIFY);
    CHECK_EQ(verify(m, 40, 0), AM_ERR_VERIFY);
    {
        uint8_t *t = (uint8_t *)malloc(len);
        memcpy(t, m, len);
        am_wr_u32(t + 8, (uint32_t)(len - 4));
        bc_rehash(t, len - 4);
        CHECK_EQ(verify(t, len - 4, 0), AM_ERR_VERIFY); /* section overrun */
        free(t);
    }
    /* bad SHA-256 */
    {
        uint8_t *t = (uint8_t *)malloc(len);
        memcpy(t, m, len);
        t[len / 2] ^= 0x40;
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len);
        t[len - 1] ^= 1;
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        /* header mutations rehashed: flags, version, entry arity, schema hash */
        memcpy(t, m, len); am_wr_u16(t + 6, 1); bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len); am_wr_u16(t + 4, 2); bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len); am_wr_u16(t + 38, 1); bc_rehash(t, len); /* view -> update fn (arity 2) */
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len); am_wr_u16(t + 42, 0); bc_rehash(t, len); /* render_row -> arity 0 */
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len); t[16] ^= 1; bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        free(t);
    }
    free(m);
    /* cap escalation */
    m = mod_with(&len, NULL, AM_CAP_NET);
    CHECK_EQ(verify(m, len, AM_CAP_LOG | AM_CAP_TIMER), AM_ERR_CAP_DENIED);
    CHECK_EQ(verify(m, len, AM_CAP_NET), AM_OK);
    app = am_app_create(AM_CAP_LOG);
    CHECK_EQ(am_app_load_bytecode(app, m, len), AM_ERR_CAP_DENIED);
    am_app_destroy(app);
    free(m);
    struct { void (*fn)(Bc *); const char *name; } neg[] = {
        { x_oob_reg, "oob reg" }, { x_oob_vec_window, "oob vec window" },
        { x_oob_call_window, "oob call window" }, { x_oob_vnode_window, "oob vnode window" },
        { x_bad_argc_vnode, "vnode argc" }, { x_no_term, "missing terminator" },
        { x_bad_branch, "bad branch" }, { x_branch_other_fn, "branch into other fn" },
        { x_bad_utf8, "invalid utf8" }, { x_bad_opcode, "opcode 36" },
        { x_trap_nonneg, "trap >= 0" }, { x_bad_subop, "str subop" }, { x_bad_prim, "prim id" },
        { x_bad_const_idx, "const idx" }, { x_bad_callee, "callee idx" },
        { x_vecset_window, "vec_set window" }, { x_locals_too_many, "locals > 64" },
        { x_arity_gt_locals, "arity > locals" }, { x_bad_const_kind, "const kind" },
        { x_const_oor, "I59 const out of range" }, { x_str_const_oob, "str const idx" },
    };
    for (uint32_t i = 0; i < sizeof(neg) / sizeof(neg[0]); ++i) {
        m = mod_with(&len, neg[i].fn, 0);
        int rc = verify(m, len, 0);
        if (rc != AM_ERR_VERIFY) fprintf(stderr, "verifier accepted: %s (rc=%d)\n", neg[i].name, rc);
        CHECK_EQ(rc, AM_ERR_VERIFY);
        free(m);
    }
    /* overlapping string entries / OOB string entry */
    m = mod_with(&len, x_two_strs, 0);
    CHECK_EQ(verify(m, len, 0), AM_OK);
    {
        uint32_t nconst = am_rd_u32(m + 24);
        size_t ent = 48U + 12U * nconst + 4U;
        uint8_t *t = (uint8_t *)malloc(len);
        memcpy(t, m, len);
        am_wr_u32(t + ent + 8, 2); /* second entry starts inside the first */
        bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len);
        am_wr_u32(t + ent + 12, 100); /* byte_len beyond pool */
        bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        memcpy(t, m, len); /* function table gap: fn0 pc_end -= 1 */
        uint32_t pool = am_rd_u32(m + 48U + 12U * nconst);
        size_t ft = ent + 8U * am_rd_u32(m + 28) + ((pool + 3U) & ~3U);
        am_wr_u32(t + ft + 4, am_rd_u32(t + ft + 4) - 1U);
        bc_rehash(t, len);
        CHECK_EQ(verify(t, len, 0), AM_ERR_VERIFY);
        free(t);
    }
    free(m);
    /* malformed schema descriptor */
    {
        Bc *b = bc_new();
        uint8_t bad_desc[] = { 0, 0, 9 };
        bc_desc(b, bad_desc, 3);
        BFn *f = bc_fn(b, 0, 1, &b->e_init);
        ret(f, 0);
        f = bc_fn(b, 2, 1, &b->e_update);
        ret(f, 0);
        f = bc_fn(b, 1, 1, &b->e_view);
        ret(f, 0);
        m = bc_build(b, &len);
        CHECK_EQ(verify(m, len, 0), AM_ERR_VERIFY);
        free(m);
        bc_free(b);
    }
    /* schema checks */
    CHECK_EQ(am_schema_check(DESC_S, sizeof(DESC_S)), AM_OK);
    CHECK_EQ(am_schema_check(DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_OK);
    {
        uint8_t d[sizeof(DESC_S)];
        memcpy(d, DESC_S, sizeof(d));
        d[sizeof(d) - 2] = 1; /* REF idx 1 >= type_count */
        CHECK_EQ(am_schema_check(d, sizeof(d)), AM_ERR_VERIFY);
        CHECK_EQ(am_schema_check(DESC_S, sizeof(DESC_S) - 1), AM_ERR_VERIFY);
    }
}

/* ========================================================================= */
/* 7. VM opcodes, traps, State conformance                                   */
/* ========================================================================= */

typedef struct {
    uint16_t bin[14];
    uint16_t not_, str[6], mkvec3, vget, vlen, vset, prim[AM_PRIM_COUNT];
    uint16_t mkstruct, sget0, stag, mkvn, sum, rec, fib, loop, trap, uninit, cnul, cbig, tc_a, call_b;
    uint16_t tloop;
} OpsIdx;

static uint8_t *app_ops(size_t *len, OpsIdx *ix, int bad_init) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    if (bad_init) lds(b, f, 0, "not an int");
    else ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    emit_update_identity(u);
    BFn *v = bc_fn(b, 1, 8, &fv);
    ld(b, v, 1, AM_VIEW_BOX);
    ld(b, v, 2, 0);
    vnode(v, 3, 1, 2);
    ret(v, 3);
    static const uint8_t bins[14] = { AM_OP_ADD, AM_OP_SUB, AM_OP_MUL, AM_OP_DIV, AM_OP_MOD, AM_OP_SHL,
                                      AM_OP_SHR_A, AM_OP_SHR_L, AM_OP_BIT_AND, AM_OP_BIT_OR,
                                      AM_OP_BIT_XOR, AM_OP_CMP_EQ, AM_OP_CMP_LT, AM_OP_CMP_LE };
    for (uint32_t i = 0; i < 14; ++i) {
        f = bc_fn(b, 2, 3, &ix->bin[i]);
        op3(f, bins[i], 2, 0, 1);
        ret(f, 2);
    }
    f = bc_fn(b, 1, 2, &ix->not_);
    E(f, ABC(AM_OP_NOT, 1, 0, 0));
    ret(f, 1);
    for (uint8_t s = 0; s < AM_STR_OP_COUNT; ++s) {
        uint8_t n = am_bc_str_arity(s);
        f = bc_fn(b, n, (uint16_t)(n + 1), &ix->str[s]);
        E(f, ABC(AM_OP_STR_OP, n, 0, s));
        ret(f, n);
    }
    f = bc_fn(b, 3, 4, &ix->mkvec3);
    mkvec(f, 3, 0, 3);
    ret(f, 3);
    f = bc_fn(b, 2, 3, &ix->vget);
    op3(f, AM_OP_VEC_GET, 2, 0, 1);
    ret(f, 2);
    f = bc_fn(b, 1, 2, &ix->vlen);
    E(f, ABC(AM_OP_VEC_LEN, 1, 0, 0));
    ret(f, 1);
    f = bc_fn(b, 3, 4, &ix->vset);
    E(f, ABC(AM_OP_VEC_SET, 3, 0, 1));
    ret(f, 3);
    for (uint8_t p = 0; p < AM_PRIM_COUNT; ++p) {
        uint8_t n = am_bc_prim_arity(p);
        f = bc_fn(b, n, (uint16_t)(n + 1), &ix->prim[p]);
        prim(f, n, 0, p);
        ret(f, n);
    }
    f = bc_fn(b, 3, 4, &ix->mkstruct);
    E(f, ABC(AM_OP_MAKE_STRUCT, 3, 0, 2));
    ret(f, 3);
    f = bc_fn(b, 1, 2, &ix->sget0);
    sget(f, 1, 0, 0);
    ret(f, 1);
    f = bc_fn(b, 1, 2, &ix->stag);
    sget(f, 1, 0, 255);
    ret(f, 1);
    f = bc_fn(b, 2, 3, &ix->mkvn);
    vnode(f, 2, 0, 2);
    ret(f, 2);
    /* sum(n, acc) tail loop */
    f = bc_fn(b, 2, 6, &ix->sum);
    ld(b, f, 2, 0);
    op3(f, AM_OP_CMP_EQ, 3, 0, 2);
    uint32_t j = jif(f, 3);
    ret(f, 1);
    here(f, j);
    op3(f, AM_OP_ADD, 5, 1, 0);
    ld(b, f, 2, 1);
    op3(f, AM_OP_SUB, 4, 0, 2);
    tcall(f, 4, ix->sum);
    /* rec(n) non-tail depth n */
    f = bc_fn(b, 1, 5, &ix->rec);
    ld(b, f, 1, 0);
    op3(f, AM_OP_CMP_EQ, 2, 0, 1);
    j = jif(f, 2);
    ret(f, 1);
    here(f, j);
    ld(b, f, 1, 1);
    op3(f, AM_OP_SUB, 3, 0, 1);
    call(f, 4, 3, ix->rec);
    op3(f, AM_OP_ADD, 4, 4, 1);
    ret(f, 4);
    /* fib(n) exponential */
    f = bc_fn(b, 1, 8, &ix->fib);
    ld(b, f, 1, 2);
    op3(f, AM_OP_CMP_LT, 2, 0, 1);
    j = jif(f, 2);
    ret(f, 0);
    here(f, j);
    ld(b, f, 1, 1);
    op3(f, AM_OP_SUB, 3, 0, 1);
    call(f, 4, 3, ix->fib);
    ld(b, f, 1, 2);
    op3(f, AM_OP_SUB, 5, 0, 1);
    call(f, 6, 5, ix->fib);
    op3(f, AM_OP_ADD, 7, 4, 6);
    ret(f, 7);
    f = bc_fn(b, 0, 1, &ix->loop);
    E(f, am_bc_enc_ad_s16(AM_OP_JMP, 0, -1));
    f = bc_fn(b, 1, 2, &ix->tloop);
    tcall(f, 0, ix->tloop);
    f = bc_fn(b, 0, 1, &ix->trap);
    E(f, am_bc_enc_ad_s16(AM_OP_TRAP, 0, AM_ERR_DIV_ZERO));
    f = bc_fn(b, 1, 8, &ix->uninit);
    ret(f, 7);
    f = bc_fn(b, 0, 1, &ix->cnul);
    E(f, am_bc_enc_ad_u16(AM_OP_LOAD_CONST, 0, bc_str(b, "a\0b", 3)));
    ret(f, 0);
    f = bc_fn(b, 0, 1, &ix->cbig);
    ld(b, f, 0, AM_I_MOB_MIN);
    ret(f, 0);
    /* peek3(a): returns r3 (must be NIL on every activation) */
    uint16_t peek3, dirty;
    f = bc_fn(b, 1, 4, &peek3);
    ret(f, 3);
    f = bc_fn(b, 1, 4, &dirty);
    ld(b, f, 3, 99);
    ret(f, 0);
    f = bc_fn(b, 1, 4, &ix->tc_a);
    ld(b, f, 3, 77);
    tcall(f, 0, peek3);
    f = bc_fn(b, 1, 6, &ix->call_b);
    call(f, 4, 0, dirty);
    call(f, 5, 0, peek3);
    ret(f, 5);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

static AmApp *g_ops_app;
static int vm(uint16_t fn, const AmVal *args, uint32_t argc, AmVal *out) {
    AmApp *app = g_ops_app;
    AmExecCtx *ctx = &app->ctx;
    ctx->fuel = AM_MAX_FUEL_INSTR;
    ctx->work = AM_MAX_WORK_UNITS;
    ctx->trap = 0;
    ctx->depth = 0;
    *out = AM_NIL;
    int rc = am_vm_invoke(app, &app->code[app->code_active], ctx, fn, args, argc, out);
    CHECK_EQ(ctx->depth, 0);
    return rc;
}
static AmVal I(int64_t x) { return am_val_from_i59(x); }
static AmVal S(const char *s, uint32_t n) {
    int err = 0;
    AmVal v = am_rt_mk_str(&g_ops_app->ctx, (const uint8_t *)s, n, &err);
    REQUIRE(err == 0);
    return v;
}
static int64_t vm_i(uint16_t fn, AmVal a, AmVal b, int *rc) {
    AmVal args[2] = { a, b }, out;
    *rc = vm(fn, args, 2, &out);
    int64_t x = 0;
    if (*rc == AM_OK && !am_val_get_i64(out, &x)) *rc = 999;
    return x;
}
static bool str_is(AmVal v, const char *s, uint32_t n) {
    const uint8_t *b;
    uint32_t l;
    return am_val_get_str(&g_ops_app->ctx, v, &b, &l) && l == n && memcmp(b, s, n) == 0;
}

static void test_vm(void) {
    size_t len;
    OpsIdx ix;
    memset(&ix, 0, sizeof(ix));
    uint8_t *bc = app_ops(&len, &ix, 1);
    AmApp *app = am_app_create(0);
    CHECK_EQ(am_app_load_bytecode(app, bc, len), AM_ERR_SCHEMA_MISMATCH); /* init conformance */
    CHECK(!app->code[0].loaded);
    am_app_destroy(app);
    free(bc);
    bc = app_ops(&len, &ix, 0);
    app = mk_app(0, bc, len);
    g_ops_app = app;
    am_turn_begin(app, AM_TK_STEP);
    int rc;
    const int64_t MX = AM_I_MOB_MAX, MN = AM_I_MOB_MIN;
    /* arithmetic */
    CHECK_EQ(vm_i(ix.bin[0], I(40), I(2), &rc), 42); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[0], I(MX), I(1), &rc); CHECK_EQ(rc, AM_ERR_OVERFLOW);
    CHECK_EQ(vm_i(ix.bin[1], I(MN + 1), I(1), &rc), MN); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[1], I(MN), I(1), &rc); CHECK_EQ(rc, AM_ERR_OVERFLOW);
    CHECK_EQ(vm_i(ix.bin[2], I(-(INT64_C(1) << 57)), I(2), &rc), MN); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[2], I(MN), I(-1), &rc); CHECK_EQ(rc, AM_ERR_OVERFLOW);
    CHECK_EQ(vm_i(ix.bin[3], I(-7), I(2), &rc), -3); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[3], I(7), I(0), &rc); CHECK_EQ(rc, AM_ERR_DIV_ZERO);
    vm_i(ix.bin[3], I(MN), I(-1), &rc); CHECK_EQ(rc, AM_ERR_OVERFLOW);
    CHECK_EQ(vm_i(ix.bin[4], I(-7), I(2), &rc), -1); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[4], I(MN), I(-1), &rc), 0); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[4], I(1), I(0), &rc); CHECK_EQ(rc, AM_ERR_DIV_ZERO);
    CHECK_EQ(vm_i(ix.bin[5], I(3), I(4), &rc), 48); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[5], I(1), I(58), &rc); CHECK_EQ(rc, AM_ERR_OVERFLOW);
    CHECK_EQ(vm_i(ix.bin[5], I(-1), I(58), &rc), MN); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[5], I(1), I(59), &rc); CHECK_EQ(rc, AM_ERR_SHIFT);
    vm_i(ix.bin[5], I(1), I(-1), &rc); CHECK_EQ(rc, AM_ERR_SHIFT);
    CHECK_EQ(vm_i(ix.bin[6], I(-3), I(1), &rc), -2); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[6], I(MN), I(58), &rc), -1); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[7], I(-1), I(1), &rc), MX); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[7], I(-1), I(0), &rc), -1); CHECK_EQ(rc, AM_OK);
    vm_i(ix.bin[7], I(1), I(60), &rc); CHECK_EQ(rc, AM_ERR_SHIFT);
    /* bitwise */
    CHECK_EQ(vm_i(ix.bin[8], I(-1), I(255), &rc), 255); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[9], I(-256), I(15), &rc), -241); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[10], I(5), I(3), &rc), 6); CHECK_EQ(rc, AM_OK);
    CHECK_EQ(vm_i(ix.bin[10], I(MX), I(-1), &rc), MN); CHECK_EQ(rc, AM_OK);
    /* comparisons */
    AmVal out, args[3];
    args[0] = I(1); args[1] = I(2);
    CHECK_EQ(vm(ix.bin[12], args, 2, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = I(2);
    CHECK_EQ(vm(ix.bin[12], args, 2, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    CHECK_EQ(vm(ix.bin[13], args, 2, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = S("ab", 2); args[1] = S("ab", 2);
    CHECK(args[0] != args[1]);
    CHECK_EQ(vm(ix.bin[11], args, 2, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[1] = S("ac", 2);
    CHECK_EQ(vm(ix.bin[11], args, 2, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    args[1] = I(1);
    CHECK_EQ(vm(ix.bin[11], args, 2, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    CHECK_EQ(vm(ix.bin[0], args, 2, &out), AM_ERR_INVALID); /* ADD on a string */
    CHECK_EQ(vm(ix.bin[12], args, 2, &out), AM_ERR_INVALID);
    args[0] = AM_NIL;
    CHECK_EQ(vm(ix.not_, args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = I(0);
    CHECK_EQ(vm(ix.not_, args, 1, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    /* strings (multibyte, emoji, embedded NUL) */
    const char *he = "h\xC3\xA9llo\xF0\x9F\x8E\x89";
    args[0] = S(he, 10);
    CHECK_EQ(vm(ix.str[AM_STR_BYTE_LEN], args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 10);
    CHECK_EQ(vm(ix.str[AM_STR_CODEPOINTS], args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 6);
    args[1] = I(0); args[2] = I(3);
    CHECK_EQ(vm(ix.str[AM_STR_SLICE], args, 3, &out), AM_OK); CHECK(str_is(out, "h\xC3\xA9", 3));
    args[1] = I(1); args[2] = I(2);
    CHECK_EQ(vm(ix.str[AM_STR_SLICE], args, 3, &out), AM_ERR_UTF8);
    args[1] = I(2); args[2] = I(4);
    CHECK_EQ(vm(ix.str[AM_STR_SLICE], args, 3, &out), AM_ERR_UTF8);
    args[1] = I(3); args[2] = I(11);
    CHECK_EQ(vm(ix.str[AM_STR_SLICE], args, 3, &out), AM_ERR_INVALID);
    args[0] = S("a\0b", 3); args[1] = S("\0", 1);
    CHECK_EQ(vm(ix.str[AM_STR_CAT], args, 2, &out), AM_OK); CHECK(str_is(out, "a\0b\0", 4));
    CHECK_EQ(vm(ix.str[AM_STR_EQ], args, 2, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    args[1] = S("a\0b", 3);
    CHECK_EQ(vm(ix.str[AM_STR_EQ], args, 2, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[1] = S("a", 1);
    CHECK_EQ(vm(ix.str[AM_STR_EQ], args, 2, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    args[0] = I(-1234);
    CHECK_EQ(vm(ix.str[AM_STR_FROM_INT], args, 1, &out), AM_OK); CHECK(str_is(out, "-1234", 5));
    args[0] = I(MN);
    CHECK_EQ(vm(ix.str[AM_STR_FROM_INT], args, 1, &out), AM_OK); CHECK(str_is(out, "-288230376151711744", 19));
    CHECK_EQ(vm(ix.cnul, NULL, 0, &out), AM_OK); CHECK(str_is(out, "a\0b", 3));
    CHECK(am_arena_contains(&app->code[app->code_active].str_arena, am_val_raw_ptr(out), 8));
    CHECK_EQ(vm(ix.cbig, NULL, 0, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), MN);
    /* vectors */
    args[0] = I(10); args[1] = I(20); args[2] = I(30);
    AmVal v3;
    CHECK_EQ(vm(ix.mkvec3, args, 3, &v3), AM_OK);
    args[0] = v3;
    CHECK_EQ(vm(ix.vlen, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 3);
    args[1] = I(2);
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 30);
    args[1] = I(3);
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_ERR_INVALID);
    args[1] = I(-1);
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_ERR_INVALID);
    args[1] = I(1); args[2] = I(99);
    AmVal vs;
    CHECK_EQ(vm(ix.vset, args, 3, &vs), AM_OK);
    args[0] = vs; args[1] = I(1);
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 99);
    args[0] = v3;
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 20); /* persistent */
    args[0] = v3; args[1] = I(40);
    CHECK_EQ(vm(ix.prim[AM_PRIM_VEC_PUSH], args, 2, &out), AM_OK);
    args[0] = out;
    CHECK_EQ(vm(ix.vlen, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 4);
    args[0] = v3; args[1] = I(1); args[2] = I(3);
    CHECK_EQ(vm(ix.prim[AM_PRIM_VEC_SLICE], args, 3, &out), AM_OK);
    args[0] = out; args[1] = I(0);
    CHECK_EQ(vm(ix.vget, args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 20);
    args[0] = v3; args[1] = I(2); args[2] = I(1);
    CHECK_EQ(vm(ix.prim[AM_PRIM_VEC_SLICE], args, 3, &out), AM_ERR_INVALID);
    args[0] = v3; args[1] = v3;
    CHECK_EQ(vm(ix.bin[11], args, 2, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    /* pairs + predicates + clamp/min/max/abs */
    args[0] = I(1); args[1] = I(2);
    AmVal pr;
    CHECK_EQ(vm(ix.prim[AM_PRIM_CONS], args, 2, &pr), AM_OK);
    args[0] = pr;
    CHECK_EQ(vm(ix.prim[AM_PRIM_CAR], args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 1);
    CHECK_EQ(vm(ix.prim[AM_PRIM_CDR], args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 2);
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_PAIR], args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_VEC], args, 1, &out), AM_OK); CHECK_EQ(out, AM_FALSE);
    args[0] = I(5);
    CHECK_EQ(vm(ix.prim[AM_PRIM_CAR], args, 1, &out), AM_ERR_INVALID);
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_INT], args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = AM_NIL;
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_NIL], args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = I(5); args[1] = I(0); args[2] = I(3);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_CLAMP], args, 3, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 3);
    args[1] = I(4); args[2] = I(3);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_CLAMP], args, 3, &out), AM_ERR_INVALID);
    args[0] = I(-5); args[1] = I(7);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_MIN], args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), -5);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_MAX], args, 2, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 7);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_ABS], args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 5);
    args[0] = I(MN);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MOB_ABS], args, 1, &out), AM_ERR_OVERFLOW);
    args[0] = I(AM_EFF_LOG); args[1] = S("x", 1);
    CHECK_EQ(vm(ix.prim[AM_PRIM_MAKE_EFFECT], args, 2, &out), AM_ERR_CAP_DENIED); /* cap_mask 0 */
    args[0] = S("fz", 2);
    CHECK_EQ(vm(ix.prim[AM_PRIM_FREEZE], args, 1, &out), AM_OK);
    CHECK(((AmObjHdr *)am_val_raw_ptr(out))->flags & AM_OBJ_FLAG_FROZEN);
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_STR], args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    /* structs */
    args[0] = I(0x00010002); args[1] = I(11); args[2] = S("f", 1);
    AmVal so;
    CHECK_EQ(vm(ix.mkstruct, args, 3, &so), AM_OK);
    args[0] = so;
    CHECK_EQ(vm(ix.sget0, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 11);
    CHECK_EQ(vm(ix.stag, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 0x00010002);
    CHECK_EQ(vm(ix.prim[AM_PRIM_IS_STRUCT], args, 1, &out), AM_OK); CHECK_EQ(out, AM_TRUE);
    args[0] = I((int64_t)am_struct_tag(AM_EVENT_TYPE_ID, 2)); args[1] = I(0); args[2] = I(0);
    CHECK_EQ(vm(ix.mkstruct, args, 3, &out), AM_ERR_INVALID); /* reserved event type */
    args[0] = I((int64_t)am_struct_tag(AM_EFFECT_TYPE_ID, 2));
    CHECK_EQ(vm(ix.mkstruct, args, 3, &out), AM_ERR_INVALID);
    /* vnodes */
    args[0] = I(AM_VIEW_TEXT); args[1] = I(77);
    CHECK_EQ(vm(ix.mkvn, args, 2, &out), AM_OK);
    {
        AmVNodeObj *vn = (AmVNodeObj *)am_val_obj(&app->ctx, out, AM_TAG_VNODE);
        CHECK(vn != NULL && vn->kind == AM_VIEW_TEXT && vn->key == 77 && vn->child_count == 0);
        CHECK(vn != NULL && vn->style.w_q4 == -1 && vn->style.flex_shrink == 1);
    }
    args[0] = I(AM_VIEW_KIND_COUNT);
    CHECK_EQ(vm(ix.mkvn, args, 2, &out), AM_ERR_INVALID);
    args[0] = I(AM_VIEW_TEXT_FIELD); /* TEXT_FIELD without field_id */
    CHECK_EQ(vm(ix.mkvn, args, 2, &out), AM_ERR_INVALID);
    /* tail calls run in O(1) frames; frame reinit */
    CHECK_EQ(vm_i(ix.sum, I(10000), I(0), &rc), 50005000); CHECK_EQ(rc, AM_OK);
    args[0] = I(1);
    CHECK_EQ(vm(ix.tc_a, args, 1, &out), AM_OK); CHECK_EQ(out, AM_NIL);
    CHECK_EQ(vm(ix.call_b, args, 1, &out), AM_OK); CHECK_EQ(out, AM_NIL);
    CHECK_EQ(vm(ix.uninit, args, 1, &out), AM_OK); CHECK_EQ(out, AM_NIL);
    /* traps: fuel (infinite loop, infinite tail loop, long tail loop, fib(90)), stack, TRAP */
    CHECK_EQ(vm(ix.loop, NULL, 0, &out), AM_ERR_FUEL);
    CHECK_EQ(app->ctx.fuel, 0);
    CHECK_EQ(vm(ix.tloop, args, 1, &out), AM_ERR_FUEL);
    vm_i(ix.sum, I(1000000), I(0), &rc); CHECK_EQ(rc, AM_ERR_FUEL);
    args[0] = I(90);
    CHECK_EQ(vm(ix.fib, args, 1, &out), AM_ERR_FUEL);
    args[0] = I(20);
    CHECK_EQ(vm(ix.fib, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 6765);
    args[0] = I(255);
    CHECK_EQ(vm(ix.rec, args, 1, &out), AM_OK); CHECK_EQ(am_val_to_i59(out), 255);
    args[0] = I(256);
    CHECK_EQ(vm(ix.rec, args, 1, &out), AM_ERR_STACK);
    args[0] = I(100000);
    CHECK_EQ(vm(ix.rec, args, 1, &out), AM_ERR_STACK);
    CHECK_EQ(vm(ix.trap, NULL, 0, &out), AM_ERR_DIV_ZERO);
    /* arity mismatch rejected */
    CHECK_EQ(vm(ix.sum, args, 1, &out), AM_ERR_INVALID);
    /* work budget: str_cat pre-charges proportional work */
    {
        args[0] = S("abcdefghabcdefgh", 16); args[1] = args[0];
        app->ctx.work = 1;
        app->ctx.fuel = AM_MAX_FUEL_INSTR;
        app->ctx.trap = 0;
        CHECK_EQ(am_vm_invoke(app, &app->code[app->code_active], &app->ctx, ix.str[AM_STR_CAT], args, 2, &out),
                 AM_ERR_FUEL);
    }

    /* State conformance: mismatch vs AM_ERR_STATE_TOO_LARGE */
    AmExecCtx *ctx = &app->ctx;
    ctx->work = AM_MAX_WORK_UNITS;
    ctx->trap = 0;
    int err = 0;
    AmVal el[2] = { I(1), I(2) };
    AmVal vec = am_rt_mk_vec(ctx, el, 2, &err);
    CHECK_EQ(am_state_conforms(ctx, vec, DESC_VEC_I59, sizeof(DESC_VEC_I59)), AM_OK);
    el[1] = S("a", 1);
    vec = am_rt_mk_vec(ctx, el, 2, &err);
    CHECK_EQ(am_state_conforms(ctx, vec, DESC_VEC_I59, sizeof(DESC_VEC_I59)), AM_ERR_SCHEMA_MISMATCH);
    CHECK_EQ(am_state_conforms(ctx, I(1), DESC_VEC_I59, sizeof(DESC_VEC_I59)), AM_ERR_SCHEMA_MISMATCH);
    CHECK_EQ(am_state_conforms(ctx, I(MN), DESC_I59, sizeof(DESC_I59)), AM_OK);
    {
        uint32_t big = AM_AMST_MAX_NODES;
        AmVal *e2 = (AmVal *)malloc(8U * big);
        for (uint32_t i = 0; i < big; ++i) e2[i] = I(i);
        vec = am_rt_mk_vec(ctx, e2, big - 1, &err); /* 1 + 99999 nodes */
        CHECK_EQ(err, 0);
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_state_conforms(ctx, vec, DESC_VEC_I59, sizeof(DESC_VEC_I59)), AM_OK);
        vec = am_rt_mk_vec(ctx, e2, big, &err); /* 1 + 100000 nodes */
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_state_conforms(ctx, vec, DESC_VEC_I59, sizeof(DESC_VEC_I59)), AM_ERR_STATE_TOO_LARGE);
        free(e2);
    }
    {
        /* recursive ADT list: depth 63 conforms, depth > 64 is STATE_TOO_LARGE */
        uint32_t tag_nil = am_struct_tag(1, 0), tag_cons = am_struct_tag(1, 1);
        AmVal lst = am_rt_mk_struct(ctx, tag_nil, NULL, 0, &err);
        AmVal at63 = AM_NIL;
        for (uint32_t d = 1; d <= 70; ++d) {
            AmVal fl[2] = { I(d), lst };
            lst = am_rt_mk_struct(ctx, tag_cons, fl, 2, &err);
            if (d == 62) at63 = lst;
        }
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_state_conforms(ctx, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_OK);
        CHECK_EQ(am_state_conforms(ctx, lst, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_STATE_TOO_LARGE);
        AmVal bad1[1] = { I(1) };
        AmVal bad = am_rt_mk_struct(ctx, tag_cons, bad1, 1, &err);
        CHECK_EQ(am_state_conforms(ctx, bad, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_SCHEMA_MISMATCH);
        bad = am_rt_mk_struct(ctx, am_struct_tag(1, 5), NULL, 0, &err);
        CHECK_EQ(am_state_conforms(ctx, bad, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_SCHEMA_MISMATCH);
        bad = am_rt_mk_struct(ctx, am_struct_tag(2, 0), NULL, 0, &err);
        CHECK_EQ(am_state_conforms(ctx, bad, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_SCHEMA_MISMATCH);
        /* AMST round trip of the depth-62 list */
        static uint8_t amst[1 << 16];
        uint32_t al = 0;
        CHECK_EQ(am_amst_encode(ctx, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), amst, sizeof(amst), &al), AM_OK);
        AmVal back = AM_NIL;
        CHECK_EQ(am_amst_decode_direct(ctx, amst, al, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), &back), AM_OK);
        CHECK(am_rt_val_eq(ctx, back, at63, &err) && err == 0);
        CHECK_EQ(am_amst_encode(ctx, lst, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), amst, sizeof(amst), &al),
                 AM_ERR_STATE_TOO_LARGE);
        CHECK_EQ(am_amst_decode_direct(ctx, amst, 20, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), &back), AM_ERR_INVALID);
        /* Public codec NULL-argument guards fail closed without dereferencing NULL. */
        AmExecCtx no_arena;
        am_memset(&no_arena, 0, sizeof(no_arena));
        CHECK_EQ(am_state_conforms(NULL, AM_NIL, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_INVALID);
        CHECK_EQ(am_state_conforms(&no_arena, AM_NIL, DESC_LIST_ADT, sizeof(DESC_LIST_ADT)), AM_ERR_INVALID);
        CHECK_EQ(am_amst_encode(NULL, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), amst, sizeof(amst), &al), AM_ERR_INVALID);
        CHECK_EQ(am_amst_encode(&no_arena, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), amst, sizeof(amst), &al), AM_ERR_INVALID);
        CHECK_EQ(am_amst_encode(ctx, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), NULL, sizeof(amst), &al), AM_ERR_INVALID);
        CHECK_EQ(am_amst_encode(ctx, at63, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), amst, sizeof(amst), NULL), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_direct(NULL, amst, al, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), &back), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_direct(&no_arena, amst, al, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), &back), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_direct(ctx, amst, al, NULL, sizeof(DESC_LIST_ADT), &back), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_direct(ctx, amst, al, DESC_LIST_ADT, sizeof(DESC_LIST_ADT), NULL), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_amstval(NULL, amst, al, &back), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_amstval(&no_arena, amst, al, &back), AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_amstval(ctx, amst, al, NULL), AM_ERR_INVALID);
        CHECK_EQ(am_ammq_write_header(NULL, 0, 1, 1, 0), AM_ERR_INVALID);
        AmPw pw;
        uint8_t pw_buf[64];
        am_pw_begin(&pw, pw_buf, sizeof(pw_buf), false);
        am_pw_set_str(&pw, 1, AM_PROP_TEXT, NULL, 4);
        CHECK(pw.overflow);
        am_pw_begin(&pw, pw_buf, sizeof(pw_buf), false);
        am_pw_present_entry(&pw, 1, 1, AM_PRES_NAV, NULL, 4);
        CHECK(pw.overflow);
    }
    am_turn_rollback(app);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 8. measure_env_gen multi-round suspension                                 */
/* ========================================================================= */

static void test_measure(void) {
    size_t len;
    uint8_t *bc = app_measure(&len);
    AmApp *app = mk_app(0, bc, len);
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 1600, 1);
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    int rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_MEASURE_PENDING);
    CHECK_EQ(app->turn_state, AM_TURN_MEASURE);
    CHECK_EQ(me.round, 1);
    CHECK_EQ(me.measure_env_gen, 1);
    CHECK_EQ(am_rd_u32(me.ammq_bytes + 16), 1);
    CHECK_EQ(am_rd_u64(me.ammq_bytes + 8), me.pending_token);
    CHECK_EQ(am_rd_u32(me.ammq_bytes + 20), 1);
    CHECK_EQ(am_rd_i32(me.ammq_bytes + 24 + 12), AM_Q4_COORD_MAX);
    uint64_t tok = me.pending_token;
    AmMeasureEnvelope me1 = me;
    /* wrong env gen -> AM_ERR_MEASURE_ENV, still pending */
    size_t n = build_ammr(&me1, 7, 0, 0);
    CHECK_EQ(am_app_provide_measures(app, tok, g_ammr, n, &pe, &me), AM_ERR_MEASURE_ENV);
    CHECK_EQ(app->turn_state, AM_TURN_MEASURE);
    /* wrong token, missing req, wrong round */
    n = build_ammr(&me1, 0, 0, tok + 1);
    CHECK_EQ(am_app_provide_measures(app, tok, g_ammr, n, &pe, &me), AM_ERR_INVALID);
    CHECK_EQ(am_app_provide_measures(app, tok + 1, g_ammr, n, &pe, &me), AM_ERR_INVALID);
    n = build_ammr(&me1, 0, 1, 0);
    CHECK_EQ(am_app_provide_measures(app, tok, g_ammr, n, &pe, &me), AM_ERR_INVALID);
    n = build_ammr(&me1, 0, 0, 0);
    am_wr_u16(g_ammr + 6, 2);
    CHECK_EQ(am_app_provide_measures(app, tok, g_ammr, n, &pe, &me), AM_ERR_INVALID);
    /* step / reload / recovery blocked while pending */
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_PENDING);
    CHECK_EQ(am_app_emit_recovery_reset(app, &pe), AM_ERR_PENDING);
    CHECK_EQ(am_app_commit(app, tok), AM_ERR_INVALID);
    /* correct round 1 -> round 2 (wrap: 11 * 160 = 1760 > 1600) */
    n = build_ammr(&me1, 0, 0, 0);
    rc = am_app_provide_measures(app, tok, g_ammr, n, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_MEASURE_PENDING);
    CHECK_EQ(me.round, 2);
    CHECK_EQ(me.pending_token, tok);
    CHECK_EQ(me.measure_env_gen, 1);
    CHECK_EQ(am_rd_i32(me.ammq_bytes + 24 + 12), 1600);
    n = build_ammr(&me, 0, 0, 0);
    rc = am_app_provide_measures(app, tok, g_ammr, n, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.measure_env_gen, 1);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    const AmBpOp *fr = patch_find(&g_patch, AM_BP_SET_FRAME, 2);
    CHECK(fr != NULL && fr->w == 1600 && fr->h == 640);
    CHECK_EQ(am_app_commit(app, tok), AM_OK);
    /* same env: pure cache hits, zero AMMQ */
    AmAppStats st0, st1;
    am_app_get_stats(app, &st0);
    ev_sync(&e, app, 0);
    rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    am_app_get_stats(app, &st1);
    CHECK_EQ(st1.measure_cache_misses, st0.measure_cache_misses);
    CHECK(st1.measure_cache_hits >= st0.measure_cache_hits + 2);
    CHECK_EQ(am_app_commit(app, pe.pending_token), AM_OK);
    /* scale change without gen bump -> AM_ERR_MEASURE_ENV; gen decrease too */
    ev_sync(&e, app, 0);
    ev_viewport(&e, 32, 1600, 1600, 1);
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_MEASURE_ENV);
    ev_sync(&e, app, 0);
    ev_viewport(&e, 16, 1600, 1600, 2);
    ev_viewport(&e, 16, 1600, 1600, 1);
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_MEASURE_ENV);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    /* gen 2 (same scale): whole cache invalidated, AMMQ carries gen 2 */
    ev_sync(&e, app, 0);
    ev_viewport(&e, 16, 1600, 1600, 2);
    rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_MEASURE_PENDING);
    CHECK_EQ(me.measure_env_gen, 2);
    CHECK_EQ(am_rd_u32(me.ammq_bytes + 16), 2);
    CHECK_EQ(app->mcache_env_gen, 2);
    rc = drive(app, rc, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.measure_env_gen, 2);
    CHECK_EQ(am_app_commit(app, pe.pending_token), AM_OK);
    CHECK_EQ(app->committed_measure_env_gen, 2);
    /* aborted turn under gen 3 flushes; next gen-2 turn must re-measure */
    ev_sync(&e, app, 0);
    ev_viewport(&e, 32, 1600, 1600, 3);
    rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_MEASURE_PENDING);
    CHECK_EQ(me.measure_env_gen, 3);
    n = build_ammr(&me, 0, 0, 0);
    rc = am_app_provide_measures(app, me.pending_token, g_ammr, n, &pe, &me);
    CHECK(rc == AM_STATUS_MEASURE_PENDING || rc == AM_STATUS_PATCH_PENDING);
    uint64_t t3 = rc == AM_STATUS_PATCH_PENDING ? pe.pending_token : me.pending_token;
    CHECK_EQ(am_app_abort(app, t3, AM_ABORT_VALIDATION), AM_OK);
    CHECK_EQ(app->committed_measure_env_gen, 2);
    ev_sync(&e, app, 0);
    rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_MEASURE_PENDING);
    CHECK_EQ(me.measure_env_gen, 2);
    CHECK_EQ(am_app_abort(app, me.pending_token, AM_ABORT_VALIDATION), AM_OK);
    CHECK_EQ(am_app_abort(app, me.pending_token, AM_ABORT_VALIDATION), AM_ERR_INVALID);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 9. TEXT_FIELD odd/even revisions                                          */
/* ========================================================================= */

static int text_step(AmApp *app, uint32_t rev, const char *s, AmPatchEnvelope *pe) {
    Ev e;
    ev_sync(&e, app, 0);
    const AmTNode *tf = find_node(app, AM_VIEW_TEXT_FIELD, 1);
    REQUIRE(tf != NULL);
    ev_text(&e, tf->node_id, 9, rev, s, am_app_committed_view_epoch(app));
    int rc = step(app, &e, pe);
    if (rc == AM_STATUS_PATCH_PENDING) REQUIRE(parse_patch(pe, &g_patch) == AM_OK);
    return rc;
}

static void test_text_field(void) {
    size_t len;
    uint8_t *bc = app_text(&len);
    AmApp *app = mk_app(0, bc, len);
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 1600, 1);
    AmPatchEnvelope pe;
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    const AmBpOp *t = patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT);
    const AmBpOp *r = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_TEXT_REV);
    CHECK(t != NULL && t->str_len == 2 && memcmp(t->str, "ab", 2) == 0);
    CHECK(r != NULL && r->i32 == 1);
    CHECK(patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_FIELD_ID) != NULL);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* accepted even rev, text echoes -> no (TEXT, TEXT_REV) emitted */
    REQUIRE(text_step(app, 2, "abc", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 1);
    CHECK(pe.committed_text_revs[0].field_id == 5 && pe.committed_text_revs[0].rev == 2);
    CHECK(patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT) == NULL);
    CHECK(patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_TEXT_REV) == NULL);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK(app->turn.staged_edit_count == 1);
    CHECK_EQ(find_node(app, AM_VIEW_TEXT_FIELD, 1)->last_host_rev, 2);
    /* odd rev (core space) and duplicate/stale rev are discarded before update() */
    REQUIRE(text_step(app, 3, "zzz", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    CHECK_EQ(g_patch.n, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    REQUIRE(text_step(app, 2, "zzz", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    CHECK_EQ(g_patch.n, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    REQUIRE(text_step(app, 0, "zzz", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* update normalizes "abcd" -> "abc": forced corrective (TEXT, TEXT_REV odd) */
    REQUIRE(text_step(app, 4, "abcd", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 1);
    t = patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT);
    r = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_TEXT_REV);
    CHECK(t != NULL && t->str_len == 3 && memcmp(t->str, "abc", 3) == 0);
    CHECK(r != NULL && r->i32 == 5);
    if (t != NULL && r != NULL) CHECK(r < t); /* ascending prop_id: TEXT_REV(13) before TEXT(100) */
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* text equals previous committed tree but differs from submission: still emitted */
    REQUIRE(text_step(app, 6, "abcz", &pe) == AM_STATUS_PATCH_PENDING);
    t = patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT);
    r = patch_find_prop(&g_patch, AM_BP_SET_PROP_I32, 2, AM_PROP_TEXT_REV);
    CHECK(t != NULL && t->str_len == 3 && memcmp(t->str, "abc", 3) == 0);
    CHECK(r != NULL && r->i32 == 7);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* aborted edit is not published: rev 8 is still admissible afterwards */
    REQUIRE(text_step(app, 8, "q", &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_abort(app, pe.pending_token, AM_ABORT_VALIDATION) == AM_OK);
    REQUIRE(text_step(app, 8, "q", &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 1);
    CHECK(patch_find_prop(&g_patch, AM_BP_SET_PROP_STR, 2, AM_PROP_TEXT) == NULL);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* wrong handler / stale view epoch are dropped */
    ev_sync(&e, app, 0);
    ev_text(&e, 2, 8, 10, "w", am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    ev_sync(&e, app, 0);
    ev_text(&e, 2, 9, 10, "w", am_app_committed_view_epoch(app) + 1);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.committed_text_rev_count, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    /* invalid UTF-8 text is rejected at decode */
    ev_sync(&e, app, 0);
    ev_text(&e, 2, 9, 12, "\xC3", am_app_committed_view_epoch(app));
    CHECK_EQ(step(app, &e, &pe), AM_ERR_UTF8);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 10. QUARANTINE_ASYNC + EFFECTS_PENDING                                    */
/* ========================================================================= */

static void test_effects_quarantine(void) {
    size_t len;
    uint8_t *bc = app_keys(&len, AM_CAP_LOG | AM_CAP_TIMER);
    AmApp *app = mk_app(AM_CAP_LOG | AM_CAP_TIMER, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    uint32_t root = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
    Ev e;
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    /* LOG effect */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_LONG_PRESS, root, 2, 0, 0, am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    const uint8_t *eb;
    uint32_t el;
    CHECK_EQ(am_app_read_effects(app, &eb, &el), AM_OK);
    CHECK(eb == NULL && el == 0); /* not exposed before commit */
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK(app->unacked_effects);
    CHECK_EQ(am_app_read_effects(app, &eb, &el), AM_OK);
    uint32_t ce = 0, cnt = 0;
    CHECK(eb != NULL && am_amef_parse_header(eb, el, &ce, &cnt) == AM_OK);
    CHECK_EQ(cnt, 1);
    CHECK_EQ(ce, am_app_committed_code_epoch(app));
    CHECK_EQ(eb[16 + 4], AM_EFF_LOG);
    CHECK_EQ(am_rd_u16(eb + 16 + 6), 4);
    CHECK(memcmp(eb + 24, "log!", 4) == 0);
    /* retryable read */
    const uint8_t *eb2;
    uint32_t el2;
    CHECK_EQ(am_app_read_effects(app, &eb2, &el2), AM_OK);
    CHECK(eb2 == eb && el2 == el);
    /* step / hot_reload / emit_recovery_reset all blocked until ack */
    ev_sync(&e, app, 0);
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_EFFECTS_PENDING);
    CHECK_EQ(am_app_hot_reload(app, bc, len, NULL, 0, &pe, &me), AM_ERR_EFFECTS_PENDING);
    CHECK_EQ(am_app_emit_recovery_reset(app, &pe), AM_ERR_EFFECTS_PENDING);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    CHECK_EQ(am_app_ack_effects(app), AM_OK);
    CHECK(!app->unacked_effects);
    CHECK_EQ(am_app_read_effects(app, &eb, &el), AM_OK);
    CHECK(eb == NULL && el == 0);
    /* TIMER effect: tracked async id */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TOGGLE, root, 3, 0, 1, am_app_committed_view_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(app->pending_async_count, 1);
    uint32_t tid = app->pending_async[0].id;
    CHECK_EQ(app->pending_async[0].kind, AM_EV_TIMER);
    CHECK_EQ(am_app_read_effects(app, &eb, &el), AM_OK);
    CHECK(eb != NULL && am_rd_u32(eb + 16) == tid && eb[20] == AM_EFF_TIMER);
    CHECK_EQ(am_app_ack_effects(app), AM_OK);
    /* quarantine with a wrong code epoch / wrong kind / 2 events is rejected */
    ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 0, 0);
    ev_async(&e, AM_EV_TIMER, tid, am_app_committed_code_epoch(app) + 1);
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
    ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 0, 0);
    ev_ui(&e, AM_EV_TAP, root, 1, 0, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
    ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 0, 0);
    ev_async(&e, AM_EV_TIMER, tid, am_app_committed_code_epoch(app));
    ev_async(&e, AM_EV_TIMER, tid, am_app_committed_code_epoch(app));
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
    /* quarantine: 0 ops, no update/view, tree_active untouched */
    uint32_t ta = app->tree_active, sa = app->state_active, fs = am_app_committed_frame_seq(app);
    uint32_t ve = am_app_committed_view_epoch(app), next_ve = app->next_view_epoch;
    uint64_t th = fnv(app->tree_buf[ta], am_tree_bytes(am_tree_hdr(app->tree_buf[ta])));
    AmVal cs = app->committed_state;
    ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 12345, 678); /* bypasses host-sync check */
    ev_async(&e, AM_EV_TIMER, tid, am_app_committed_code_epoch(app));
    int rc = am_app_step(app, e.buf, e.len, &pe, &me);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app->ctx.fuel, AM_MAX_FUEL_INSTR);
    CHECK_EQ(pe.consumed_count, 1);
    CHECK(pe.consumed_async[0].kind == AM_EV_TIMER && pe.consumed_async[0].id == tid);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK_EQ(g_patch.n, 0);
    CHECK_EQ(g_patch.flags, 0);
    CHECK_EQ(g_patch.epoch, ve);
    CHECK_EQ(g_patch.seq, fs);
    CHECK(!app->turn.tree_changed && !app->turn.state_changed);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(app->tree_active, ta);
    CHECK_EQ(app->state_active, sa);
    CHECK_EQ(app->committed_state, cs);
    CHECK_EQ(am_app_committed_frame_seq(app), fs);
    CHECK_EQ(am_app_committed_view_epoch(app), ve);
    CHECK_EQ(app->next_view_epoch, next_ve);
    CHECK_EQ(app->pending_async_count, 0);
    CHECK(!app->unacked_effects);
    CHECK_EQ(fnv(app->tree_buf[ta], am_tree_bytes(am_tree_hdr(app->tree_buf[ta]))), th);
    /* normal stepping continues in-sync */
    ev_sync(&e, app, 0);
    CHECK_EQ(step_commit(app, &e), AM_OK);
    CHECK_EQ(am_app_committed_frame_seq(app), fs + 1);
    /* consumed TIMER completion through normal step: receipt + update() */
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TOGGLE, root, 3, 0, 0, am_app_committed_view_epoch(app));
    REQUIRE(step_commit(app, &e) == AM_OK);
    CHECK_EQ(app->pending_async_count, 1);
    uint32_t tid2 = app->pending_async[0].id;
    CHECK(tid2 > tid); /* never reused within a code epoch */
    CHECK_EQ(am_app_ack_effects(app), AM_OK);
    ev_sync(&e, app, 0);
    ev_async(&e, AM_EV_TIMER, tid2, am_app_committed_code_epoch(app));
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.consumed_count, 1);
    CHECK_EQ(pe.consumed_async[0].id, tid2);
    REQUIRE(am_app_abort(app, pe.pending_token, AM_ABORT_VALIDATION) == AM_OK);
    CHECK_EQ(app->pending_async_count, 1); /* abort keeps the completion pending */
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(app->pending_async_count, 0);
    /* effect cap denied by host policy */
    am_app_destroy(app);
    app = mk_app(AM_CAP_LOG | AM_CAP_TIMER, bc, len);
    app->host_policy_mask = AM_CAP_TIMER; /* narrower live policy */
    bootstrap(app, 16, 1600, 1600, 1);
    root = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_LONG_PRESS, root, 2, 0, 0, am_app_committed_view_epoch(app));
    CHECK_EQ(step(app, &e, &pe), AM_ERR_CAP_DENIED);
    am_app_destroy(app);
    free(bc);
}

/* ========================================================================= */
/* 11. Hot reload: mutual HMAC, migration, replay / bad MAC                  */
/* ========================================================================= */

static uint8_t *mk_reload_req(const uint8_t key[32], const uint8_t nonce_h[16], const uint8_t nonce_c[16],
                              uint64_t seq, const uint8_t *ambc, uint32_t n, size_t *out_len) {
    size_t len = AM_RELOAD_REQ_HDR + n;
    uint8_t *r = (uint8_t *)malloc(len);
    memcpy(r, nonce_c, 16);
    am_wr_u64(r + 16, seq);
    am_wr_u32(r + 24, n);
    am_reload_client_mac(key, nonce_h, nonce_c, seq, ambc, n, r + 28);
    memcpy(r + 60, ambc, n);
    *out_len = len;
    return r;
}

static int counter_tap(AmApp *app) {
    Ev e;
    ev_sync(&e, app, 0);
    const AmTNode *n = NULL;
    uint8_t *tb = app->tree_buf[app->tree_active];
    n = &am_tree_nodes(tb)[am_tree_hdr(tb)->main_root - 1];
    ev_ui(&e, AM_EV_TAP, n->node_id, 1, 0, 0, am_app_committed_view_epoch(app));
    return step_commit(app, &e);
}

static void test_hot_reload(void) {
    size_t l1, l2, l3, l4;
    uint8_t *v1 = app_counter(&l1, 0), *v2 = app_counter(&l2, 1), *v3 = app_counter(&l3, 2);
    uint8_t *v4 = app_counter(&l4, 3);
    AmApp *app = mk_app(0, v1, l1);
    bootstrap(app, 16, 1600, 1600, 1);
    for (int i = 0; i < 5; ++i) REQUIRE(counter_tap(app) == AM_OK);
    CHECK_EQ(am_val_to_i59(app->committed_state), 5);
    uint8_t key[32], nh[16], nc[16];
    for (int i = 0; i < 32; ++i) key[i] = (uint8_t)(i * 7 + 1);
    for (int i = 0; i < 16; ++i) { nh[i] = (uint8_t)(0xA0 + i); nc[i] = (uint8_t)(0x10 + i); }
    AmReloadAuth auth;
    am_reload_auth_init(&auth, key);
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    uint8_t hmac[32];
    size_t rl;
    uint8_t *req = mk_reload_req(key, nh, nc, 1, v2, (uint32_t)l2, &rl);
    /* no open challenge */
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_AUTH);
    /* prebody cap */
    uint32_t bl = 0;
    CHECK_EQ(am_reload_check_prebody(req, AM_RELOAD_REQ_HDR, &bl), AM_OK);
    CHECK_EQ(bl, l2);
    {
        uint8_t h2[AM_RELOAD_REQ_HDR];
        memcpy(h2, req, sizeof(h2));
        am_wr_u32(h2 + 24, AM_BC_MAX_BYTES + 1U);
        CHECK_EQ(am_reload_check_prebody(h2, sizeof(h2), &bl), AM_ERR_INVALID);
        CHECK_EQ(am_reload_check_prebody(h2, 20, &bl), AM_ERR_INVALID);
    }
    /* authenticated reload with identical schema: direct decode, state kept */
    uint32_t ce = am_app_committed_code_epoch(app), ve = am_app_committed_view_epoch(app);
    uint32_t next_ve = app->next_view_epoch;
    am_reload_challenge(&auth, nh);
    Ev vp;
    ev_begin(&vp, 0, 0, 0);
    ev_viewport(&vp, 16, 1600, 1600, 2);
    int rc = am_app_hot_reload_authenticated(app, &auth, req, rl, vp.buf, vp.len, &pe, &me, hmac);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    CHECK(am_reload_verify_host_mac(key, nh, nc, 1, rc, hmac));
    CHECK(!am_reload_verify_host_mac(key, nh, nc, 1, AM_OK, hmac));
    CHECK(!am_reload_verify_host_mac(key, nh, nc, 2, rc, hmac));
    CHECK_EQ(pe.code_epoch, ce + 1);
    CHECK_EQ(pe.measure_env_gen, 2);
    REQUIRE(parse_patch(&pe, &g_patch) == AM_OK);
    CHECK(g_patch.flags & AMBP_FLAG_FULL_RESET);
    CHECK_EQ(g_patch.epoch, next_ve);
    CHECK_EQ(g_patch.seq, 1);
    CHECK_EQ(am_app_committed_code_epoch(app), ce); /* not before commit */
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(am_app_committed_code_epoch(app), ce + 1);
    CHECK(am_app_committed_view_epoch(app) > ve);
    CHECK_EQ(am_val_to_i59(app->committed_state), 5);
    CHECK(find_node(app, AM_VIEW_BOX, 1005) != NULL);
    CHECK_EQ(app->committed_measure_env_gen, 2);
    REQUIRE(counter_tap(app) == AM_OK);
    CHECK_EQ(am_val_to_i59(app->committed_state), 6);
    /* replay of the same request (same nonce, same seq) -> AM_ERR_RELOAD_SEQ */
    am_reload_challenge(&auth, nh);
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_RELOAD_SEQ);
    CHECK(!auth.challenge_open);
    free(req);
    /* replay of an old seq with a correct MAC under a new nonce -> AM_ERR_RELOAD_SEQ */
    uint8_t nh2[16];
    for (int i = 0; i < 16; ++i) nh2[i] = (uint8_t)(0x55 ^ i);
    am_reload_challenge(&auth, nh2);
    req = mk_reload_req(key, nh2, nc, 1, v1, (uint32_t)l1, &rl);
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_RELOAD_SEQ);
    free(req);
    /* stale nonce: MAC computed for nh but challenge is nh2 -> AM_ERR_AUTH */
    am_reload_challenge(&auth, nh2);
    req = mk_reload_req(key, nh, nc, 9, v1, (uint32_t)l1, &rl);
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_AUTH);
    free(req);
    /* bad MAC / wrong key / tampered body */
    am_reload_challenge(&auth, nh2);
    req = mk_reload_req(key, nh2, nc, 2, v3, (uint32_t)l3, &rl);
    req[30] ^= 1;
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_AUTH);
    req[30] ^= 1;
    req[rl - 40] ^= 1;
    am_reload_challenge(&auth, nh2);
    CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac), AM_ERR_AUTH);
    req[rl - 40] ^= 1;
    {
        uint8_t k2[32];
        memcpy(k2, key, 32);
        k2[0] ^= 0x80;
        size_t rl2;
        uint8_t *bad = mk_reload_req(k2, nh2, nc, 2, v3, (uint32_t)l3, &rl2);
        am_reload_challenge(&auth, nh2);
        CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, bad, rl2, NULL, 0, &pe, &me, hmac), AM_ERR_AUTH);
        free(bad);
        am_reload_challenge(&auth, nh2);
        CHECK_EQ(am_app_hot_reload_authenticated(app, &auth, req, rl - 1, NULL, 0, &pe, &me, hmac), AM_ERR_INVALID);
    }
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    CHECK_EQ(am_val_to_i59(app->committed_state), 6);
    /* schema change without migrate -> SCHEMA_MISMATCH, committed untouched */
    uint32_t ce2 = am_app_committed_code_epoch(app);
    CHECK_EQ(am_app_hot_reload(app, v4, l4, NULL, 0, &pe, &me), AM_ERR_SCHEMA_MISMATCH);
    CHECK_EQ(am_app_committed_code_epoch(app), ce2);
    CHECK(!app->code[1U - app->code_active].loaded);
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    REQUIRE(counter_tap(app) == AM_OK);
    CHECK_EQ(am_val_to_i59(app->committed_state), 7);
    /* invalid AMBC rejected before any staging */
    {
        uint8_t *t = (uint8_t *)malloc(l3);
        memcpy(t, v3, l3);
        t[l3 - 1] ^= 1;
        CHECK_EQ(am_app_hot_reload(app, t, l3, NULL, 0, &pe, &me), AM_ERR_VERIFY);
        free(t);
    }
    /* migration with schema change: S{n = 10 * old, h = old schema hex} */
    uint64_t old_hash = app->code[app->code_active].schema_hash;
    am_reload_challenge(&auth, nh2);
    rc = am_app_hot_reload_authenticated(app, &auth, req, rl, NULL, 0, &pe, &me, hmac);
    CHECK_EQ(rc, AM_STATUS_PATCH_PENDING);
    CHECK(am_reload_verify_host_mac(key, nh2, nc, 2, rc, hmac));
    /* abort first: nothing published, old code keeps running */
    REQUIRE(am_app_abort(app, pe.pending_token, AM_ABORT_VALIDATION) == AM_OK);
    CHECK_EQ(am_app_committed_code_epoch(app), ce2);
    CHECK_EQ(am_val_to_i59(app->committed_state), 7);
    REQUIRE(counter_tap(app) == AM_OK);
    CHECK_EQ(am_val_to_i59(app->committed_state), 8);
    CHECK_EQ(am_app_hot_reload(app, v3, l3, NULL, 0, &pe, &me), AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK_EQ(am_app_committed_code_epoch(app), ce2 + 1);
    {
        AmStructObj *so = (AmStructObj *)am_val_obj(&app->ctx, app->committed_state, AM_TAG_STRUCT);
        CHECK(so != NULL);
        if (so != NULL) {
            CHECK_EQ(so->type_tag, am_struct_tag(1, 0));
            CHECK_EQ(am_val_to_i59(am_struct_fields(so)[0]), 80);
            char hex[17];
            snprintf(hex, sizeof(hex), "%016llx", (unsigned long long)old_hash);
            const uint8_t *hb = NULL;
            uint32_t hl = 0;
            CHECK(am_val_get_str(&app->ctx, am_struct_fields(so)[1], &hb, &hl) && hl == 16 &&
                  memcmp(hb, hex, 16) == 0);
            /* migrated strings live in the committed nursery, not the retired code arena */
            CHECK(am_arena_contains(&app->nursery[app->state_active], hb, 1) ||
                  am_arena_contains(&app->old_gen[app->old_active], hb, 1));
        }
    }
    CHECK(find_node(app, AM_VIEW_BOX, 80) != NULL);
    REQUIRE(counter_tap(app) == AM_OK);
    {
        AmStructObj *so = (AmStructObj *)am_val_obj(&app->ctx, app->committed_state, AM_TAG_STRUCT);
        CHECK(so != NULL && am_val_to_i59(am_struct_fields(so)[0]) == 81);
    }
    free(req);
    am_app_destroy(app);
    free(v1); free(v2); free(v3); free(v4);
}

/* ========================================================================= */
/* 12. Owner thread + reentrancy                                             */
/* ========================================================================= */

typedef struct {
    AmApp *app;
    int    step_rc, commit_rc, enter_rc;
    const uint8_t *ev;
    size_t ev_len;
} ThrArg;

static void *thr_main(void *p) {
    ThrArg *a = (ThrArg *)p;
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    a->step_rc = am_app_step(a->app, a->ev, a->ev_len, &pe, &me);
    a->commit_rc = am_app_commit(a->app, 1);
    a->enter_rc = am_app_ack_effects(a->app);
    am_app_destroy(a->app); /* refused off-thread */
    return NULL;
}

static AmApp *g_reent_app;
static int g_reent_rc = 1;
static int g_reent_commit_rc = 1;
static int aot_init(AmExecCtx *ctx, AmVal *out) { (void)ctx; *out = am_val_from_i59(0); return AM_OK; }
static int aot_update(AmExecCtx *ctx, AmVal st, AmVal ev, AmVal *out) {
    (void)ev;
    int err = 0;
    *out = am_rt_mk_pair(ctx, st, AM_NIL, &err);
    return err;
}
static int aot_view(AmExecCtx *ctx, AmVal st, AmVal *out) {
    (void)st;
    if (am_rt_enter_fn(ctx) != AM_OK) return ctx->trap;
    Ev e;
    ev_begin(&e, 0, 0, 0);
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    g_reent_rc = am_app_step(g_reent_app, e.buf, e.len, &pe, &me);
    g_reent_commit_rc = am_app_commit(g_reent_app, g_reent_app->turn.token);
    int err = 0;
    AmVal a[2] = { am_val_from_i59(AM_VIEW_BOX), am_val_from_i59(0) };
    *out = am_rt_mk_vnode(ctx, a, 2, &err);
    am_rt_leave_fn(ctx);
    return err;
}

static void test_threads(void) {
    size_t len;
    uint8_t *bc = app_counter(&len, 0);
    AmApp *app = mk_app(0, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    Ev e;
    ev_sync(&e, app, 0);
    ThrArg a;
    memset(&a, 0, sizeof(a));
    a.app = app;
    a.ev = e.buf;
    a.ev_len = e.len;
    pthread_t th;
    REQUIRE(pthread_create(&th, NULL, thr_main, &a) == 0);
    pthread_join(th, NULL);
    CHECK_EQ(a.step_rc, AM_ERR_WRONG_THREAD);
    CHECK_EQ(a.commit_rc, AM_ERR_WRONG_THREAD);
    CHECK_EQ(a.enter_rc, AM_ERR_WRONG_THREAD);
    CHECK_EQ(app->magic, AM_APP_MAGIC); /* destroy refused off-thread */
    CHECK_EQ(app->turn_state, AM_TURN_IDLE);
    /* busy flag (re-entrant admission) */
    atomic_store(&app->busy, 1U);
    AmPatchEnvelope pe;
    AmMeasureEnvelope me;
    CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_BUSY);
    CHECK_EQ(am_app_emit_recovery_reset(app, &pe), AM_ERR_BUSY);
    CHECK_EQ(am_app_ack_effects(app), AM_ERR_BUSY);
    am_app_destroy(app); /* refused while busy */
    CHECK_EQ(app->magic, AM_APP_MAGIC);
    atomic_store(&app->busy, 0U);
    CHECK_EQ(step_commit(app, &e), AM_OK);
    CHECK_EQ(am_app_step(NULL, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
    am_app_destroy(app);
    free(bc);

    /* real reentrancy: AOT view() calls back into am_app_step/commit */
    AmApp *ra = am_app_create(0);
    REQUIRE(ra != NULL);
    g_reent_app = ra;
    static AmAotVTable vt;
    memset(&vt, 0, sizeof(vt));
    vt.abi_version = 1;
    vt.schema_desc = DESC_I59;
    vt.schema_desc_len = sizeof(DESC_I59);
    vt.schema_hash = am_schema_hash(DESC_I59, sizeof(DESC_I59));
    vt.fn_init = aot_init;
    vt.fn_update = aot_update;
    vt.fn_view = aot_view;
    CHECK_EQ(am_app_register_aot(ra, &vt), AM_OK);
    bootstrap(ra, 16, 1600, 1600, 1);
    CHECK_EQ(g_reent_rc, AM_ERR_BUSY);
    CHECK_EQ(g_reent_commit_rc, AM_ERR_BUSY);
    am_app_destroy(ra);
    /* AOT vtable validation */
    ra = am_app_create(0);
    vt.schema_hash ^= 1;
    CHECK_EQ(am_app_register_aot(ra, &vt), AM_ERR_VERIFY);
    vt.schema_hash ^= 1;
    vt.cap_mask = AM_CAP_NET;
    CHECK_EQ(am_app_register_aot(ra, &vt), AM_ERR_CAP_DENIED);
    am_app_destroy(ra);
}

/* ========================================================================= */
/* 13. AMEV strict decode                                                    */
/* ========================================================================= */

static void test_amev(void) {
    static AmEvRec recs[4];
    AmEvHdr h;
    Ev e;
    ev_begin(&e, 0, 1, 2);
    ev_viewport(&e, 16, 100, 100, 1);
    CHECK_EQ(am_amev_decode(e.buf, e.len, &h, recs, 4), AM_OK);
    CHECK_EQ(h.event_count, 1);
    CHECK_EQ(am_amev_decode(e.buf, e.len - 1, &h, recs, 4), AM_ERR_INVALID);
    uint8_t t[256];
    memcpy(t, e.buf, e.len);
    am_wr_u16(t + 6, 4);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* reserved flag */
    memcpy(t, e.buf, e.len);
    t[21] = 1;
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* reserved byte */
    memcpy(t, e.buf, e.len);
    am_wr_i64(t + 20 + 16, 8);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* scale < 16 */
    memcpy(t, e.buf, e.len);
    am_wr_u32(t + 20 + 40, 0);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* measure_env_gen 0 */
    memcpy(t, e.buf, e.len);
    am_wr_u32(t + 20 + 40, AM_ROLLOVER_LIMIT);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID);
    ev_begin(&e, 0, 0, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, AM_I_MOB_MAX, 0, 0);
    CHECK_EQ(am_amev_decode(e.buf, e.len, &h, recs, 4), AM_OK);
    memcpy(t, e.buf, e.len);
    am_wr_i64(t + 20 + 16, AM_I_MOB_MAX + 1);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* arg0 outside I_MOB */
    memcpy(t, e.buf, e.len);
    am_wr_u32(t + 20 + 40, 3);
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* aux_seq on TAP */
    memcpy(t, e.buf, e.len);
    t[20] = 10;
    CHECK_EQ(am_amev_decode(t, e.len, &h, recs, 4), AM_ERR_INVALID); /* kind */
    ev_begin(&e, 0, 0, 0);
    ev_ui(&e, AM_EV_TOGGLE, 1, 1, 0, 2, 0);
    CHECK_EQ(am_amev_decode(e.buf, e.len, &h, recs, 4), AM_ERR_INVALID);
    ev_begin(&e, 0, 0, 0);
    ev_text(&e, 1, 1, 2, "a\0b", 0);
    CHECK_EQ(am_amev_decode(e.buf, e.len, &h, recs, 4), AM_OK);
    ev_begin(&e, 0, 0, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 0, 0, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 0, 0, 0);
    CHECK_EQ(am_amev_decode(e.buf, e.len, &h, recs, 1), AM_ERR_INVALID); /* > max_recs */
    /* AMEF / AMMR strict parse */
    AmEfWriter w;
    uint8_t ef[128];
    am_amef_begin(&w, ef, sizeof(ef));
    CHECK_EQ(am_amef_add(&w, 1, AM_EFF_LOG, (const uint8_t *)"hi", 2), AM_OK);
    am_amef_finish(&w, 3);
    uint32_t ce, cnt;
    CHECK_EQ(am_amef_parse_header(ef, w.len, &ce, &cnt), AM_OK);
    CHECK(ce == 3 && cnt == 1);
    CHECK_EQ(am_amef_parse_header(ef, w.len + 1, &ce, &cnt), AM_ERR_INVALID);
    CHECK_EQ(am_amef_add(&w, 2, AM_EFF_LOG, ef, 200), AM_ERR_EFFECT_CAP);
    uint8_t mr[AM_AMMR_HDR_SIZE + 12];
    am_ammr_write_header(mr, sizeof(mr), 1, 9, 1, 1);
    uint16_t rd;
    uint64_t tk;
    uint32_t g, c;
    CHECK_EQ(am_ammr_parse_header(mr, sizeof(mr), &rd, &tk, &g, &c), AM_OK);
    CHECK_EQ(am_ammr_parse_header(mr, sizeof(mr) - 1, &rd, &tk, &g, &c), AM_ERR_INVALID);
}

/* ========================================================================= */
/* 14. Caller-owned slab determinism (garbage / uninitialized memory)        */
/* ========================================================================= */

static uint64_t rich_sequence(AmApp *app) {
    uint64_t h = 0;
    AmPatchEnvelope pe;
    Ev e;
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 32, 3200, 16000, 1);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    h ^= fnv(pe.patch_bytes, pe.patch_len);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    for (int i = 0; i < 3; ++i) {
        ev_sync(&e, app, 0);
        ev_ui(&e, AM_EV_TAP, find_node(app, AM_VIEW_VSTACK, 0)->node_id, 7, 0, 0, am_app_committed_view_epoch(app));
        const AmTNode *tf = find_node(app, AM_VIEW_TEXT_FIELD, 1);
        ev_text(&e, tf->node_id, 9, (uint32_t)(2 * i + 2), "zz", am_app_committed_view_epoch(app));
        REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
        h = h * 31U + fnv(pe.patch_bytes, pe.patch_len);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    }
    REQUIRE(am_app_emit_recovery_reset(app, &pe) == AM_STATUS_PATCH_PENDING);
    h = h * 31U + fnv(pe.patch_bytes, pe.patch_len);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    size_t l2;
    uint8_t *bc2 = app_rich(&l2);
    AmMeasureEnvelope me;
    int rc = drive(app, am_app_hot_reload(app, bc2, l2, NULL, 0, &pe, &me), &pe, &me);
    REQUIRE(rc == AM_STATUS_PATCH_PENDING);
    h = h * 31U + fnv(pe.patch_bytes, pe.patch_len);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    free(bc2);
    return h;
}

static void test_in_buffer(void) {
    size_t len;
    uint8_t *bc = app_rich(&len);
    AmApp *a = mk_app(0, bc, len);
    uint64_t h1 = rich_sequence(a);
    am_app_destroy(a);
    size_t need = am_app_required_bytes();
    void *buf = NULL;
    REQUIRE(posix_memalign(&buf, 64, need) == 0);
    if (getenv("W1B_NO_FILL") == NULL) memset(buf, 0xA5, need); /* valgrind: leave undefined */
    CHECK(am_app_create_in_buffer(0, (uint8_t *)buf + 8, need) == NULL); /* misaligned */
    CHECK(am_app_create_in_buffer(0, buf, need - 1) == NULL);           /* too small */
    AmApp *b = am_app_create_in_buffer(0, buf, need);
    REQUIRE(b != NULL);
    REQUIRE(am_app_load_bytecode(b, bc, len) == AM_OK);
    uint64_t h2 = rich_sequence(b);
    CHECK_EQ(h1, h2);
    am_app_destroy(b); /* never frees a caller-owned buffer */
    free(buf);
    free(bc);
}

/* ========================================================================= */
/* main                                                                      */
/* ========================================================================= */

/* ========================================================================= */
/* 15. R15 audit regressions (H-1, H-6, H-8, M-6)                            */
/* ========================================================================= */

/* ECHO: State = I59. update(s, ev) = ev.arg1 + ev.arg4 (the raw u32 slots as
 * update() sees them); view = VSTACK(key 0, TAP->1). */
static uint8_t *app_echo(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 8, &fu);
    sget(u, 2, 1, 3);                 /* arg1 */
    sget(u, 3, 1, 6);                 /* arg4 */
    op3(u, AM_OP_ADD, 4, 2, 3);
    nil(u, 5);
    cons(u, 6, 4);
    ret(u, 6);
    BFn *v = bc_fn(b, 1, 32, &fv);
    ld(b, v, 10, AM_VIEW_VSTACK);
    ld(b, v, 11, 0);
    nil(v, 12);
    pair_ii(b, v, 22, 20, AM_EV_TAP, 1);
    mkvec(v, 13, 22, 1);
    nil(v, 14);
    vnode(v, 15, 10, 5);
    ret(v, 15);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* adt Opt = None | Some(I59); root LIST(REF 0). */
static const uint8_t DESC_LIST_OPT[] = {
    1, 0, 7, 3, 0, 'O', 'p', 't', 2, 0, 4, 0, 'N', 'o', 'n', 'e', 0, 0,
    4, 0, 'S', 'o', 'm', 'e', 1, 0, 2, 4, 8, 0, 0
};

static void test_r15_core(void) {
    /* H-1: VIEWPORT insets share the q4 size envelope at decode... */
    {
        uint8_t buf[AM_AMEV_HDR_SIZE + AM_AMEV_REC_HDR_SIZE];
        AmEvHdr hdr;
        AmEvRec recs[1];
        AmEvRec r;
        const int32_t tops[4] = { AM_Q4_COORD_MAX + 1, 0, INT32_MAX, AM_Q4_COORD_MAX };
        const int32_t bots[4] = { 0, AM_Q4_COORD_MAX + 1, INT32_MAX, AM_Q4_COORD_MAX };
        const int want[4] = { AM_ERR_INVALID, AM_ERR_INVALID, AM_ERR_INVALID, AM_OK };
        for (int i = 0; i < 4; ++i) {
            memset(&r, 0, sizeof(r));
            r.kind = AM_EV_VIEWPORT;
            r.arg0 = 16;
            r.arg1 = 320 * 16;
            r.arg2 = 640 * 16;
            r.arg3 = tops[i];
            r.arg4 = bots[i];
            r.aux_seq = 1;
            int n = am_amev_write_header(buf, sizeof(buf), 0, 0, 0, 1);
            REQUIRE(am_amev_write_record(buf + n, sizeof(buf) - (size_t)n, &r) > 0);
            CHECK_EQ(am_amev_decode(buf, sizeof(buf), &hdr, recs, 1), want[i]);
        }
        /* ...and at direct admission. */
        size_t len;
        uint8_t *bc = app_echo(&len);
        AmApp *app = mk_app(0, bc, len);
        am_turn_begin(app, AM_TK_STEP);
        memset(&r, 0, sizeof(r));
        r.kind = AM_EV_VIEWPORT;
        r.arg0 = 16;
        r.arg3 = INT32_MAX;
        r.aux_seq = 2;
        CHECK_EQ(am_viewport_admit(app, &r), AM_ERR_INVALID);
        am_turn_rollback(app);
        /* Layout fails closed (no int32 overflow, no out-of-range root frame)
         * when a viewport outside the envelope was planted behind admission. */
        bootstrap(app, 16, 320 * 16, 640 * 16, 1);
        AmViewport saved = app->committed_vp;
        app->committed_vp.h = 0;
        app->committed_vp.safe_top = INT32_MAX;
        app->committed_vp.safe_bot = INT32_MAX;
        Ev e;
        AmPatchEnvelope pe;
        ev_sync(&e, app, 0);
        CHECK_EQ(step(app, &e, &pe), AM_ERR_INVALID);
        CHECK_EQ(app->turn_state, AM_TURN_IDLE);
        app->committed_vp = saved;
        ev_sync(&e, app, 0);
        CHECK_EQ(step_commit(app, &e), AM_OK);
        /* M-6: update() sees arg1/arg4 as raw u32 bits (0xFFFFFFFE + 0xFFFFFFFD). */
        uint32_t root = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
        memset(&r, 0, sizeof(r));
        r.kind = AM_EV_TAP;
        r.target_node_id = root;
        r.handler_id = 1;
        r.arg1 = -2;
        r.arg3 = am_u32_to_i32(am_app_committed_view_epoch(app));
        r.arg4 = -3;
        ev_sync(&e, app, 0);
        ev_add(&e, &r);
        CHECK_EQ(step_commit(app, &e), AM_OK);
        int64_t got = 0;
        CHECK(am_val_get_i64(app->committed_state, &got));
        CHECK_EQ(got, INT64_C(4294967294) + INT64_C(4294967293));
        am_app_destroy(app);
        free(bc);
    }
    /* H-6: 2,100 small ADTs decode within the 4 MiB frame arena (the old
     * fixed 255-slot field scratch needed ~4.3 MB), both directly and as
     * generic AmstVal; an element count beyond the remaining input is
     * rejected before any scratch is sized from it. */
    {
        size_t len;
        uint8_t *bc = app_echo(&len);
        AmApp *app = mk_app(0, bc, len);
        am_turn_begin(app, AM_TK_STEP);
        AmExecCtx *ctx = &app->ctx;
        int err = 0;
        AmVal lst = AM_NIL;
        for (uint32_t i = 0; i < 2100U; ++i) {
            AmVal fv[1] = { am_val_from_i59((int64_t)i) };
            AmVal o = (i % 3U == 0U) ? am_rt_mk_struct(ctx, am_struct_tag(1, 0), NULL, 0, &err)
                                     : am_rt_mk_struct(ctx, am_struct_tag(1, 1), fv, 1, &err);
            REQUIRE(err == 0);
            lst = am_rt_mk_pair(ctx, o, lst, &err);
            REQUIRE(err == 0);
        }
        static uint8_t amst[1 << 17];
        uint32_t al = 0;
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_amst_encode(ctx, lst, DESC_LIST_OPT, sizeof(DESC_LIST_OPT), amst, sizeof(amst), &al),
                 AM_OK);
        size_t mark = app->frame.used;
        AmVal back = AM_NIL;
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_amst_decode_direct(ctx, amst, al, DESC_LIST_OPT, sizeof(DESC_LIST_OPT), &back), AM_OK);
        CHECK(am_rt_val_eq(ctx, back, lst, &err) && err == 0);
        CHECK(app->frame.used - mark < (size_t)(512U * 1024U));
        AmVal gen = AM_NIL;
        ctx->work = AM_MAX_WORK_UNITS;
        CHECK_EQ(am_amst_decode_amstval(ctx, amst, al, &gen), AM_OK);
        /* LIST header claiming 50 elements with no element bytes left. */
        uint32_t vo = 20U + (uint32_t)sizeof(DESC_LIST_OPT);
        static uint8_t shortbuf[256];
        memcpy(shortbuf, amst, vo);
        shortbuf[vo] = 4; /* AMST_TAG_LIST */
        am_wr_u32(shortbuf + vo + 1, 50);
        CHECK_EQ(am_amst_decode_direct(ctx, shortbuf, vo + 5U, DESC_LIST_OPT, sizeof(DESC_LIST_OPT), &back),
                 AM_ERR_INVALID);
        CHECK_EQ(am_amst_decode_amstval(ctx, shortbuf, vo + 5U, &gen), AM_ERR_INVALID);
        am_turn_rollback(app);
        am_app_destroy(app);
        free(bc);
    }
    /* H-8: only issued, still-pending completions run update(). */
    {
        size_t len;
        uint8_t *bc = app_keys(&len, AM_CAP_LOG | AM_CAP_TIMER);
        AmApp *app = mk_app(AM_CAP_LOG | AM_CAP_TIMER, bc, len);
        bootstrap(app, 16, 1600, 1600, 1);
        uint32_t root = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
        Ev e;
        AmPatchEnvelope pe;
        AmMeasureEnvelope me;
        ev_sync(&e, app, 0);
        ev_ui(&e, AM_EV_TOGGLE, root, 3, 0, 1, am_app_committed_view_epoch(app));
        REQUIRE(step_commit(app, &e) == AM_OK);
        REQUIRE(app->pending_async_count == 1U);
        uint32_t tid = app->pending_async[0].id;
        CHECK_EQ(am_app_ack_effects(app), AM_OK);
        uint32_t ce = am_app_committed_code_epoch(app);
        /* never-issued timer id and a wrong-kind completion: no receipt */
        ev_sync(&e, app, 0);
        ev_async(&e, AM_EV_TIMER, tid + 77U, ce);
        ev_async(&e, AM_EV_EFFECT_RESULT, tid, ce);
        REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(pe.consumed_count, 0);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        CHECK_EQ(app->pending_async_count, 1);
        /* the issued completion is consumed once; its replay in the same batch is dropped */
        ev_sync(&e, app, 0);
        ev_async(&e, AM_EV_TIMER, tid, ce);
        ev_async(&e, AM_EV_TIMER, tid, ce);
        REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(pe.consumed_count, 1);
        CHECK(pe.consumed_async[0].kind == AM_EV_TIMER && pe.consumed_async[0].id == tid);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        CHECK_EQ(app->pending_async_count, 0);
        /* a later replay is dropped too */
        ev_sync(&e, app, 0);
        ev_async(&e, AM_EV_TIMER, tid, ce);
        REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(pe.consumed_count, 0);
        REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
        /* quarantine has nothing to retire for consumed or unissued ids */
        ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 0, 0);
        ev_async(&e, AM_EV_TIMER, tid, ce);
        CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
        ev_begin(&e, AM_EV_FLAG_QUARANTINE_ASYNC, 0, 0);
        ev_async(&e, AM_EV_EFFECT_RESULT, 999U, ce);
        CHECK_EQ(am_app_step(app, e.buf, e.len, &pe, &me), AM_ERR_INVALID);
        CHECK_EQ(app->turn_state, AM_TURN_IDLE);
        am_app_destroy(app);
        free(bc);
    }
}

/* TICK: State = I59. TAP(handler 1): state + 1 and a TIMER effect; any other
 * event (a TIMER completion has handler 0): state + 100. view = VSTACK(key 0,
 * TAP->1). */
static uint8_t *app_tick(size_t *len) {
    Bc *b = bc_new();
    bc_desc(b, DESC_I59, sizeof(DESC_I59));
    b->cap_mask = AM_CAP_TIMER;
    uint16_t fi, fu, fv;
    BFn *f = bc_fn(b, 0, 1, &fi);
    ld(b, f, 0, 0);
    ret(f, 0);
    BFn *u = bc_fn(b, 2, 16, &fu);
    sget(u, 2, 1, 1);
    ld(b, u, 3, 1);
    op3(u, AM_OP_CMP_EQ, 4, 2, 3);
    uint32_t j1 = jif(u, 4);
    ld(b, u, 5, 1);
    op3(u, AM_OP_ADD, 10, 0, 5);
    ld(b, u, 5, AM_EFF_TIMER);
    lds(b, u, 6, "100");
    prim(u, 7, 5, AM_PRIM_MAKE_EFFECT);
    mkvec(u, 8, 7, 1);
    mov(u, 11, 8);
    cons(u, 12, 10);
    ret(u, 12);
    here(u, j1);
    ld(b, u, 5, 100);
    op3(u, AM_OP_ADD, 10, 0, 5);
    nil(u, 11);
    cons(u, 12, 10);
    ret(u, 12);
    BFn *v = bc_fn(b, 1, 32, &fv);
    ld(b, v, 10, AM_VIEW_VSTACK);
    ld(b, v, 11, 0);
    nil(v, 12);
    pair_ii(b, v, 22, 20, AM_EV_TAP, 1);
    mkvec(v, 13, 22, 1);
    nil(v, 14);
    vnode(v, 15, 10, 5);
    ret(v, 15);
    b->e_init = fi;
    b->e_update = fu;
    b->e_view = fv;
    uint8_t *o = bc_build(b, len);
    bc_free(b);
    return o;
}

/* Neon HIGH-1: a completion in the same batch as the event that emitted its
 * effect names an effect the host has not even received yet; it must be
 * dropped, not consume the staged pending slot. */
static void test_r15_same_batch_async(void) {
    size_t len;
    uint8_t *bc = app_tick(&len);
    AmApp *app = mk_app(AM_CAP_TIMER, bc, len);
    bootstrap(app, 16, 1600, 1600, 1);
    uint32_t root = find_node(app, AM_VIEW_VSTACK, 0)->node_id;
    uint32_t ce = am_app_committed_code_epoch(app);
    uint32_t tid = app->next_effect_id;
    Ev e;
    AmPatchEnvelope pe;
    ev_sync(&e, app, 0);
    ev_ui(&e, AM_EV_TAP, root, 1, 0, 0, am_app_committed_view_epoch(app));
    ev_async(&e, AM_EV_TIMER, tid, ce);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.consumed_count, 0);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    int64_t st = -1;
    CHECK(am_val_get_i64(app->committed_state, &st));
    CHECK_EQ(st, 1);
    CHECK_EQ(app->pending_async_count, 1);
    CHECK(app->pending_async[0].kind == AM_EV_TIMER && app->pending_async[0].id == tid);
    const uint8_t *eb;
    uint32_t el, ece = 0, cnt = 0;
    CHECK_EQ(am_app_read_effects(app, &eb, &el), AM_OK);
    CHECK(eb != NULL && am_amef_parse_header(eb, el, &ece, &cnt) == AM_OK);
    CHECK_EQ(cnt, 1);
    CHECK(am_rd_u32(eb + 16) == tid && eb[20] == AM_EFF_TIMER);
    CHECK_EQ(am_app_ack_effects(app), AM_OK);
    /* Once delivered (committed), the same completion is accepted exactly once. */
    ev_sync(&e, app, 0);
    ev_async(&e, AM_EV_TIMER, tid, ce);
    REQUIRE(step(app, &e, &pe) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pe.consumed_count, 1);
    REQUIRE(am_app_commit(app, pe.pending_token) == AM_OK);
    CHECK(am_val_get_i64(app->committed_state, &st));
    CHECK_EQ(st, 101);
    CHECK_EQ(app->pending_async_count, 0);
    am_app_destroy(app);
    free(bc);
}

/* Regression coverage for am_rt_mk_vnode invariants:
 *   1. Prior sticky ctx->trap is preserved across OOM retry (nb < bn) and OOM + VN_FAIL.
 *   2. Peeked arena slot never exposes [saved_used, ...) to am_val_obj during validation.
 *   3. Implicit AmVNodeObj struct padding bytes are deterministically zeroed in the frame arena.
 *   4. NULL ctx->arena preserves INVALID > OOM precedence and fails closed with AM_ERR_OOM. */
static void test_vnode_oom_trap_and_provenance(void) {
    uint8_t buf[4096];
    AmArena frame;
    AmExecCtx ctx;
    int err = 0;

    /* Helper style vector (17 fields, auto w/h/basis, unbounded max). */
    am_arena_init(&frame, buf, sizeof(buf), AM_ARENA_FRAME);
    memset(&ctx, 0, sizeof(ctx));
    ctx.arena = &frame;
    ctx.spaces[0] = &frame;
    ctx.nspaces = 1;
    ctx.fuel = 100000;
    ctx.work = 100000;

    AmVal sv[17];
    sv[0] = am_val_from_i59(-1); sv[1] = am_val_from_i59(-1);
    for (int i = 2; i <= 10; ++i) sv[i] = am_val_from_i59(0);
    sv[3] = am_val_from_i59(AM_Q4_COORD_MAX);
    sv[5] = am_val_from_i59(AM_Q4_COORD_MAX);
    sv[11] = am_val_from_i59(0); sv[12] = am_val_from_i59(0);
    sv[13] = am_val_from_i59(-1);
    sv[14] = am_val_from_i59(0); sv[15] = am_val_from_i59(0); sv[16] = am_val_from_i59(255);

    AmVal st = am_rt_mk_vec(&ctx, sv, 17, &err);
    REQUIRE(err == 0);
    AmVal dead_b = am_rt_mk_pair(&ctx, am_val_from_i59(AM_EV_TAP), am_val_from_i59(0), &err);
    AmVal b_arr[4] = { dead_b, dead_b, dead_b, dead_b };
    AmVal binds = am_rt_mk_vec(&ctx, b_arr, 4, &err);
    REQUIRE(err == 0);

    /* Case 1a: prior sticky trap survives OOM retry when handler-0 binds shrink payload. */
    size_t base = am_align8(sizeof(AmVNodeObj) - 8U);
    frame.cap = frame.used + 8U + base + 16U;
    ctx.trap = AM_ERR_UTF8;
    AmVal args1[6] = {
        am_val_from_i59(AM_VIEW_BUTTON), am_val_from_i59(1),
        AM_NIL, binds, AM_NIL, st
    };
    AmVal vn1 = am_rt_mk_vnode(&ctx, args1, 6, &err);
    CHECK(vn1 != AM_NIL);
    CHECK_EQ(err, 0);
    CHECK_EQ(ctx.trap, AM_ERR_UTF8);

    /* Case 1b: prior sticky trap survives OOM + VN_FAIL(AM_ERR_INVALID). */
    frame.used = 0;
    frame.cap = sizeof(buf);
    st = am_rt_mk_vec(&ctx, sv, 17, &err);
    REQUIRE(err == 0);
    frame.cap = frame.used + 8U;
    ctx.trap = AM_ERR_FUEL;
    AmVal args2[6] = {
        am_val_from_i59(AM_VIEW_TEXT_FIELD), am_val_from_i59(1),
        AM_NIL, AM_NIL, AM_NIL, st
    };
    AmVal vn2 = am_rt_mk_vnode(&ctx, args2, 6, &err);
    CHECK(vn2 == AM_NIL);
    CHECK_EQ(err, AM_ERR_INVALID);
    CHECK_EQ(ctx.trap, AM_ERR_FUEL);

    /* Case 2: forged pointer into stale bytes beyond saved_used is rejected. */
    frame.used = 0;
    frame.cap = sizeof(buf);
    ctx.trap = 0;
    st = am_rt_mk_vec(&ctx, sv, 17, &err);
    AmVal pv_arr[1] = { AM_NIL };
    AmVal pvec = am_rt_mk_vec(&ctx, pv_arr, 1, &err);
    REQUIRE(err == 0);
    void *future_ptr = frame.base + frame.used + 16U;
    AmPairObj *stale = (AmPairObj *)future_ptr;
    stale->hdr.kind_tag = AM_TAG_PAIR;
    stale->hdr.arena_id = AM_ARENA_FRAME;
    stale->hdr.flags = 0;
    stale->hdr.payload_len = 16;
    stale->car = am_val_from_i59(AM_PROP_BG_RGBA);
    stale->cdr = am_val_from_i59(0x11223344);
    am_vec_elems(am_val_obj(&ctx, pvec, AM_TAG_VEC))[0] = am_val_make_ptr(future_ptr, AM_TAG_PAIR);
    AmVal args3[6] = {
        am_val_from_i59(AM_VIEW_BOX), am_val_from_i59(1),
        pvec, AM_NIL, AM_NIL, st
    };
    AmVal vn3 = am_rt_mk_vnode(&ctx, args3, 6, &err);
    CHECK(vn3 == AM_NIL);
    CHECK_EQ(err, AM_ERR_INVALID);

    /* Case 3: implicit AmVNodeObj padding bytes are deterministically zeroed. */
    frame.used = 0;
    frame.cap = sizeof(buf);
    ctx.trap = 0;
    memset(buf, 0xA5, sizeof(buf));
    st = am_rt_mk_vec(&ctx, sv, 17, &err);
    REQUIRE(err == 0);
    AmVal args4[6] = {
        am_val_from_i59(AM_VIEW_BOX), am_val_from_i59(7),
        AM_NIL, AM_NIL, AM_NIL, st
    };
    AmVal vn4 = am_rt_mk_vnode(&ctx, args4, 6, &err);
    REQUIRE(vn4 != AM_NIL && err == 0);
    const AmVNodeObj *vo = (const AmVNodeObj *)am_val_obj(&ctx, vn4, AM_TAG_VNODE);
    REQUIRE(vo != NULL);
    size_t pad0_off = offsetof(AmVNodeObj, lazy_max_overscan) + sizeof(vo->lazy_max_overscan);
    for (size_t k = pad0_off; k < offsetof(AmVNodeObj, scroll_target_y_q4); ++k) {
        CHECK_EQ(((const uint8_t *)vo)[k], 0);
    }
    size_t pad2_off = offsetof(AmVNodeObj, style) + sizeof(vo->style);
    for (size_t k = pad2_off; k < offsetof(AmVNodeObj, props); ++k) {
        CHECK_EQ(((const uint8_t *)vo)[k], 0);
    }

    /* Case 4: NULL ctx->arena preserves INVALID > OOM precedence and fails closed with AM_ERR_OOM. */
    ctx.trap = 0;
    ctx.arena = NULL;
    AmVal args5_bad[6] = {
        am_val_from_i59(AM_VIEW_TEXT_FIELD), am_val_from_i59(1),
        AM_NIL, AM_NIL, AM_NIL, st
    };
    AmVal vn5_bad = am_rt_mk_vnode(&ctx, args5_bad, 6, &err);
    CHECK(vn5_bad == AM_NIL);
    CHECK_EQ(err, AM_ERR_INVALID);
    ctx.trap = 0;
    AmVal vn5 = am_rt_mk_vnode(&ctx, args4, 6, &err);
    CHECK(vn5 == AM_NIL);
    CHECK_EQ(err, AM_ERR_OOM);
}

/* am_rt_const_str's O(1) code_slot cache is valid only while ctx->spaces[3] is that slot's str_arena: with a stale
 * cache (customized spaces holding the other slot) the literal must be interned into the slot that is actually
 * dereferenceable through ctx->spaces, so the returned AmVal passes provenance. */
static void test_const_str_slot_guard(void) {
    AmApp *app = (AmApp *)calloc(1, sizeof(AmApp));
    REQUIRE(app != NULL);
    static uint8_t fbuf[1024], s0buf[256], s1buf[256];
    AmVal strs0[4] = { 0 }, strs1[4] = { 0 };
    app->cfg.bc_max_strs = 4;
    for (int i = 0; i < 2; ++i) {
        app->code[i].loaded = true;
        app->code[i].is_aot = true;
    }
    app->code[0].strs = strs0;
    app->code[1].strs = strs1;
    am_arena_init(&app->code[0].str_arena, s0buf, sizeof(s0buf), AM_ARENA_CODE);
    am_arena_init(&app->code[1].str_arena, s1buf, sizeof(s1buf), AM_ARENA_CODE);
    AmArena frame, nur, old;
    am_arena_init(&frame, fbuf, sizeof(fbuf), AM_ARENA_FRAME);
    am_arena_init(&nur, NULL, 0, AM_ARENA_STATE_0);
    am_arena_init(&old, NULL, 0, AM_ARENA_OLD_0);
    AmExecCtx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.app = app;
    ctx.arena = &frame;
    ctx.fuel = 1000;
    ctx.work = 1000;
    ctx.spaces[0] = &frame;
    ctx.spaces[1] = &nur;
    ctx.spaces[2] = &old;
    ctx.spaces[3] = &app->code[1].str_arena;
    ctx.nspaces = 4;
    ctx.code_slot = &app->code[0];   /* stale cache: spaces[3] belongs to code[1] */
    int err = -99;
    AmVal v = am_rt_const_str(&ctx, 0, (const uint8_t *)"ab", 2, &err);
    CHECK_EQ(err, 0);
    const uint8_t *p = NULL;
    uint32_t l = 0;
    CHECK(am_val_get_str(&ctx, v, &p, &l) && l == 2U && memcmp(p, "ab", 2) == 0);
    CHECK(strs1[0] == v);
    CHECK(strs0[0] == 0U);
    free(app);
}

/* Non-OOM commit with dropped dead binds (handler 0): the VNode payload and arena->used must shrink to the exact
 * live-bind footprint, so no slack (unwritten) bytes stay inside [base, base + used). */
static void test_vnode_dead_bind_commit(void) {
    static uint8_t buf[4096];
    AmArena frame;
    am_arena_init(&frame, buf, sizeof(buf), AM_ARENA_FRAME);
    AmExecCtx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.arena = &frame;
    ctx.spaces[0] = &frame;
    ctx.nspaces = 1;
    ctx.fuel = 100000;
    ctx.work = 100000;
    int err = 0;
    AmVal live = am_rt_mk_pair(&ctx, am_val_from_i59(AM_EV_TAP), am_val_from_i59(5), &err);
    AmVal dead = am_rt_mk_pair(&ctx, am_val_from_i59(AM_EV_LONG_PRESS), am_val_from_i59(0), &err);
    AmVal b_arr[4] = { dead, live, dead, dead };
    AmVal binds = am_rt_mk_vec(&ctx, b_arr, 4, &err);
    REQUIRE(err == 0);
    size_t before = frame.used;
    AmVal args[4] = { am_val_from_i59(AM_VIEW_BUTTON), am_val_from_i59(3), AM_NIL, binds };
    AmVal vn = am_rt_mk_vnode(&ctx, args, 4, &err);
    REQUIRE(vn != AM_NIL && err == 0);
    const AmVNodeObj *vo = (const AmVNodeObj *)am_val_obj(&ctx, vn, AM_TAG_VNODE);
    REQUIRE(vo != NULL);
    size_t base = am_align8(sizeof(AmVNodeObj) - 8U);
    CHECK_EQ(vo->bind_count, 1);
    CHECK_EQ(vo->hdr.payload_len, base + sizeof(AmBindEntry));
    CHECK_EQ(frame.used - before, 8U + base + sizeof(AmBindEntry));
}

/* Peek-path commit guards in am_rt_mk_vnode: the capacity check counts the 8-byte header, the header is
 * written in full over stale arena bytes (kind_tag, arena_id, flags, payload_len), and a NULL arena with
 * dropped dead binds fails closed with AM_ERR_OOM instead of allocating through the NULL arena. */
static void test_vnode_peek_commit_guards(void) {
    static uint8_t buf[4096];
    AmArena frame;
    am_arena_init(&frame, buf, sizeof(buf), 3U);
    AmExecCtx ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.arena = &frame;
    ctx.spaces[0] = &frame;
    ctx.nspaces = 1;
    ctx.fuel = 100000;
    ctx.work = 100000;
    int err = 0;
    AmVal live = am_rt_mk_pair(&ctx, am_val_from_i59(AM_EV_TAP), am_val_from_i59(5), &err);
    AmVal dead = am_rt_mk_pair(&ctx, am_val_from_i59(AM_EV_LONG_PRESS), am_val_from_i59(0), &err);
    AmVal b_arr[2] = { dead, live };
    AmVal binds = am_rt_mk_vec(&ctx, b_arr, 2, &err);
    REQUIRE(err == 0);
    size_t mark = frame.used;
    size_t base = am_align8(sizeof(AmVNodeObj) - 8U);
    AmVal sp[2] = { am_val_from_i59(AM_VIEW_SPACER), am_val_from_i59(7) };

    /* Payload fits but the header does not: OOM, arena untouched. */
    memset(buf + mark, 0xA5, sizeof(buf) - mark);
    frame.cap = mark + base;
    ctx.trap = 0;
    AmVal v = am_rt_mk_vnode(&ctx, sp, 2, &err);
    CHECK(v == AM_NIL);
    CHECK_EQ(err, AM_ERR_OOM);
    CHECK_EQ(frame.used, mark);
    size_t dirty = 0;
    for (size_t k = mark; k < mark + base + 8U; ++k) dirty += (buf[k] != 0xA5U);
    CHECK_EQ(dirty, 0U);

    /* Exact fit over stale bytes: every header field is written and the node passes provenance. */
    frame.cap = mark + 8U + base;
    ctx.trap = 0;
    v = am_rt_mk_vnode(&ctx, sp, 2, &err);
    REQUIRE(v != AM_NIL && err == 0);
    CHECK_EQ(frame.used, frame.cap);
    const AmObjHdr *h = (const AmObjHdr *)(const void *)(buf + mark);
    CHECK_EQ(h->kind_tag, AM_TAG_VNODE);
    CHECK_EQ(h->arena_id, 3U);
    CHECK_EQ(h->flags, 0U);
    CHECK_EQ(h->payload_len, base);
    CHECK(am_val_obj(&ctx, v, AM_TAG_VNODE) == (const void *)h);

    /* NULL arena with a dropped dead bind: fails closed with OOM. */
    frame.cap = sizeof(buf);
    ctx.arena = NULL;
    ctx.trap = 0;
    AmVal bt[4] = { am_val_from_i59(AM_VIEW_BUTTON), am_val_from_i59(8), AM_NIL, binds };
    v = am_rt_mk_vnode(&ctx, bt, 4, &err);
    CHECK(v == AM_NIL);
    CHECK_EQ(err, AM_ERR_OOM);

    /* Cold retry over stale bytes: the full 2-bind node does not fit but the exact 1-live-bind node does, so the
     * out-of-line path allocates it; its implicit padding bytes must be zeroed exactly as on the hot path. */
    ctx.arena = &frame;
    frame.used = mark;
    memset(buf + mark, 0xA5, sizeof(buf) - mark);
    frame.cap = mark + 8U + base + am_align8(sizeof(AmBindEntry));
    ctx.trap = 0;
    v = am_rt_mk_vnode(&ctx, bt, 4, &err);
    REQUIRE(v != AM_NIL && err == 0);
    CHECK_EQ(frame.used, frame.cap);
    const AmVNodeObj *so = (const AmVNodeObj *)am_val_obj(&ctx, v, AM_TAG_VNODE);
    REQUIRE(so != NULL);
    CHECK_EQ(so->bind_count, 1);
    size_t stale_pad = 0;
    size_t sp0 = offsetof(AmVNodeObj, lazy_max_overscan) + sizeof(so->lazy_max_overscan);
    for (size_t k = sp0; k < offsetof(AmVNodeObj, scroll_target_y_q4); ++k) stale_pad += (((const uint8_t *)so)[k] != 0U);
    size_t sp2 = offsetof(AmVNodeObj, style) + sizeof(so->style);
    for (size_t k = sp2; k < offsetof(AmVNodeObj, props); ++k) stale_pad += (((const uint8_t *)so)[k] != 0U);
    CHECK_EQ(stale_pad, 0U);
}

/* Wave 21C regressions: AM_EV_SCROLL range validation + unconditional viewport env commit. */
static void test_w21c_scroll_and_vp_commit(void) {
    /* 1. AM_EV_SCROLL rejects negative arg0, huge arg0, and out-of-range arg2 velocity. */
    uint8_t evbuf[128];
    AmEvHdr hdr;
    AmEvRec rec;
    AmEvRec bad;
    memset(&bad, 0, sizeof(bad));
    bad.kind = AM_EV_SCROLL;
    bad.target_node_id = 1U;
    bad.handler_id = 1U;
    bad.aux_seq = 1U;
    bad.arg0 = -16;
    int h = am_amev_write_header(evbuf, sizeof(evbuf), 0U, 1U, 1U, 1U);
    int rlen = am_amev_write_record(evbuf + h, sizeof(evbuf) - (size_t)h, &bad);
    CHECK(am_amev_decode(evbuf, (size_t)(h + rlen), &hdr, &rec, 1U) == AM_ERR_INVALID);

    bad.arg0 = (int64_t)AM_MAX_LAZY_TOTAL * (int64_t)AM_LAZY_ITEM_H_MAX + 1;
    rlen = am_amev_write_record(evbuf + h, sizeof(evbuf) - (size_t)h, &bad);
    CHECK(am_amev_decode(evbuf, (size_t)(h + rlen), &hdr, &rec, 1U) == AM_ERR_INVALID);

    bad.arg0 = 160;
    bad.arg2 = AM_Q4_COORD_MAX + 1;
    rlen = am_amev_write_record(evbuf + h, sizeof(evbuf) - (size_t)h, &bad);
    CHECK(am_amev_decode(evbuf, (size_t)(h + rlen), &hdr, &rec, 1U) == AM_ERR_INVALID);

    bad.arg2 = 0;
    rlen = am_amev_write_record(evbuf + h, sizeof(evbuf) - (size_t)h, &bad);
    CHECK(am_amev_decode(evbuf, (size_t)(h + rlen), &hdr, &rec, 1U) == AM_OK);

    /* 2. am_app_commit commits measure_env_gen & vp even when tree_changed is false. */
    static uint8_t slab[2 * 1024 * 1024];
    AmApp *app = am_app_init_with_config(0x1FU, slab, sizeof(slab), &AM_SLAB_WIDGET);
    CHECK(app != NULL);
    if (app != NULL) {
        app->turn_state = AM_TURN_PATCH;
        app->turn.token = 77U;
        app->turn.tree_changed = false;
        app->turn.measure_env_gen = 9U;
        app->turn.vp.scale = 48;
        app->committed_measure_env_gen = 5U;
        app->committed_vp.scale = 32;
        CHECK(am_app_commit(app, 77U) == AM_OK);
        CHECK(app->committed_measure_env_gen == 9U);
        CHECK(app->committed_vp.scale == 48);
        am_app_destroy(app);
    }
}

static void ev_scroll_lazy(Ev *e, uint32_t nid, int64_t y, uint32_t ep, uint32_t gen, uint32_t sseq) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = AM_EV_SCROLL;
    r.target_node_id = nid;
    r.arg0 = y;
    r.arg1 = 1600;
    r.arg3 = am_u32_to_i32(ep);
    r.arg4 = am_u32_to_i32(gen);
    r.aux_seq = sseq;
    ev_add(e, &r);
}

static void test_intra_window_scroll_fast_path(void) {
    size_t len;
    uint8_t *bc = app_lazy(&len, true);
    /* app_fast uses the intra-window scroll fast path; app_ref pairs each
     * scroll with a no-op bound TAP (arg0=1600 keeps identical frame height)
     * so run_update() forces the full view+layout+reconcile slow path. */
    AmApp *app_fast = mk_app(0, bc, len);
    AmApp *app_ref  = mk_app(0, bc, len);
    Ev e;
    AmPatchEnvelope pf, pr;

    /* Boot both apps identically on a 1600x16000 viewport (list node_id=2,
     * list_id=42, total=1000, item_h=160, h=1600, base_ov=2 -> [0, 12)). */
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 16000, 1);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    REQUIRE(step(app_ref,  &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 1. Zero-change scroll at y=0 (already committed at 0) -> 0-op patch, fast path hit. */
    uint32_t sseq = 1;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 2, 0, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    CHECK_EQ(pf.committed_scroll_ack_count, 1U);
    CHECK_EQ(pf.committed_scroll_acks[0].sample_seq, sseq);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 2, 0, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_ref->turn.fast_scroll_state, 1U);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(parse_patch(&pf, &g_patch) == AM_OK);
    CHECK_EQ(g_patch.n, 0U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 2a. Transition y=0 -> 16 q4 widens partial bottom visibility [0, 12) -> [0, 13):
     * fast path MUST bail to slow path and match ref byte-for-byte. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 2, 16, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 0U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 2, 16, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 2b. Sub-row intra-window scroll sequence (48..159 q4 inside row 0 -> window
     * [0, 13) stays unchanged): every frame hits fast path & matches slow path
     * byte-for-byte on AMBP wire bytes + scroll_acks. */
    static const int64_t intra_ys[] = { 48, 96, 144, 159 };
    for (size_t i = 0; i < sizeof(intra_ys) / sizeof(intra_ys[0]); ++i) {
        sseq += 1U;
        ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
        ev_scroll_lazy(&e, 2, intra_ys[i], am_app_committed_view_epoch(app_fast), 0, sseq);
        REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
        ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
        ev_scroll_lazy(&e, 2, intra_ys[i], am_app_committed_view_epoch(app_ref), 0, sseq);
        ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
        REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(app_ref->turn.fast_scroll_state, 1U);
        CHECK_EQ(pf.patch_len, pr.patch_len);
        CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
        REQUIRE(parse_patch(&pf, &g_patch) == AM_OK);
        CHECK_EQ(g_patch.n, 1U);
        const AmBpOp *lw = patch_find(&g_patch, AM_BP_LIST_WINDOW, 2);
        CHECK(lw != NULL && lw->restore == intra_ys[i] && lw->first == 0 && lw->end == 13 && lw->scroll_gen == 0);
        REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
        REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    }

    /* 3. Abort rollback after staging a fast-scroll frame leaves committed tree
     * untouched so re-submitting the exact same sample_seq succeeds cleanly. */
    uint32_t pre_seq = am_app_committed_frame_seq(app_fast);
    uint32_t try_sseq = sseq + 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), pre_seq);
    ev_scroll_lazy(&e, 2, 120, am_app_committed_view_epoch(app_fast), 0, try_sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    REQUIRE(am_app_abort(app_fast, pf.pending_token, AM_ABORT_VALIDATION) == AM_OK);
    CHECK_EQ(am_app_committed_frame_seq(app_fast), pre_seq);
    /* Committed tree still holds eff_scroll == 159 and last_sample_seq == sseq. */
    const AmTNode *lnode = &am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[1];
    CHECK_EQ(lnode->kind, AM_VIEW_LAZY_LIST);
    CHECK_EQ(lnode->eff_scroll, 159);
    CHECK_EQ(lnode->last_sample_seq, sseq);
    /* Re-submitting try_sseq now commits cleanly. */
    sseq = try_sseq;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 2, 120, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 2, 120, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 4. Window boundary crossing (scroll to bottom max_scroll = 158400 -> [988, 1000)):
     * fast path bails cleanly to slow path and matches ref byte-for-byte. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 2, 158400, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 0U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 2, 158400, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 5. Positive overscroll past max_scroll (200000 > 158400): stays in window
     * [988, 1000), bumps scroll_gen 0 -> 1, resets last_sample_seq = 0. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 2, 200000, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 2, 200000, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(parse_patch(&pf, &g_patch) == AM_OK);
    const AmBpOp *lw_ov = patch_find(&g_patch, AM_BP_LIST_WINDOW, 2);
    CHECK(lw_ov != NULL && lw_ov->restore == 158400 && lw_ov->scroll_gen == 1U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[1].scroll_gen, 1U);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[1].last_sample_seq, 0U);

    /* 6. Recovery reset after fast-scroll commits preserves updated scroll offset. */
    REQUIRE(am_app_emit_recovery_reset(app_fast, &pf) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_emit_recovery_reset(app_ref,  &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    am_app_destroy(app_fast);
    am_app_destroy(app_ref);
    free(bc);
}

static void ev_scroll_lazy_h(Ev *e, uint32_t nid, uint32_t hid, int64_t y,
                             uint32_t ep, uint32_t gen, uint32_t sseq) {
    AmEvRec r;
    memset(&r, 0, sizeof(r));
    r.kind = AM_EV_SCROLL;
    r.target_node_id = nid;
    r.handler_id = hid;
    r.arg0 = y;
    r.arg1 = 1600;
    r.arg3 = am_u32_to_i32(ep);
    r.arg4 = am_u32_to_i32(gen);
    r.aux_seq = sseq;
    ev_add(e, &r);
}

/* Verify run_update() preserves fast_scroll_state when a bound AM_EV_SCROLL
 * handler leaves state unchanged and emits zero effects, while still falling
 * back to the full pipeline on state mutations, emitted effects, or mixed
 * batches containing another non-scroll event. */
static void test_bound_scroll_noop_fast_path(void) {
    size_t len;
    uint8_t *bc = app_lazy_bound_scroll(&len);
    AmApp *app_fast = mk_app(AM_CAP_LOG, bc, len);
    AmApp *app_ref  = mk_app(AM_CAP_LOG, bc, len);
    Ev e;
    AmPatchEnvelope pf, pr;

    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 16000, 1);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    REQUIRE(step(app_ref,  &e, &pr) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* Prime to y=16 so window widens [0, 12) -> [0, 13) before sub-row checks. */
    uint32_t sseq = 1;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 16, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy_h(&e, 2, 7, 16, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 1. Bound AM_EV_SCROLL returning unchanged state + 0 effects hits fast path (2U) byte-exact. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 64, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy_h(&e, 2, 7, 64, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_ref->turn.fast_scroll_state, 1U);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 2. Mixed batch [TAP (no-op), bound SCROLL (no-op)]: prev_fast=1U stays blocked (1U). */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 80, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 1U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    ev_scroll_lazy_h(&e, 2, 7, 80, am_app_committed_view_epoch(app_ref), 0, sseq);
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    /* 2b. Multiple no-op bound AM_EV_SCROLL events in one batch hit fast path (2U)
     *     with coalesced offset and 2 scroll acks; reverse mixed order [SCROLL, TAP] bails (1U). */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 70, am_app_committed_view_epoch(app_fast), 0, sseq);
    ev_scroll_lazy_h(&e, 2, 7, 84, am_app_committed_view_epoch(app_fast), 0, sseq + 1U);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 2U);
    CHECK_EQ(pf.committed_scroll_ack_count, 2U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy_h(&e, 2, 7, 70, am_app_committed_view_epoch(app_ref), 0, sseq);
    ev_scroll_lazy_h(&e, 2, 7, 84, am_app_committed_view_epoch(app_ref), 0, sseq + 1U);
    ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_ref->turn.fast_scroll_state, 1U);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    sseq += 1U;

    /* 2c. Velocity bucket transitions (arg2): 0 -> 256 bails (0U); 256 -> 256 & 256 -> -256
     *     hit fast path (2U); -256 -> 512 & AM_Q4_COORD_MIN bail (0U) byte-exact;
     *     out-of-range INT32_MIN fails closed with AM_ERR_INVALID. */
    {
        const int32_t vels[5] = { 256, 256, -256, 512, AM_Q4_COORD_MIN };
        const uint8_t want_fast[5] = { 0U, 2U, 2U, 0U, 0U };
        for (int vi = 0; vi < 5; ++vi) {
            sseq += 1U;
            AmEvRec rv;
            memset(&rv, 0, sizeof(rv));
            rv.kind = AM_EV_SCROLL;
            rv.target_node_id = 2;
            rv.handler_id = 7;
            rv.arg0 = 88 + vi;
            rv.arg1 = 1600;
            rv.arg2 = vels[vi];
            rv.arg3 = am_u32_to_i32(am_app_committed_view_epoch(app_fast));
            rv.arg4 = 0;
            rv.aux_seq = sseq;
            ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
            ev_add(&e, &rv);
            REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
            CHECK_EQ(app_fast->turn.fast_scroll_state, want_fast[vi]);

            rv.arg3 = am_u32_to_i32(am_app_committed_view_epoch(app_ref));
            ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
            ev_add(&e, &rv);
            ev_ui(&e, AM_EV_TAP, 1, 1, 1600, 0, am_app_committed_view_epoch(app_ref));
            REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
            CHECK_EQ(pf.patch_len, pr.patch_len);
            CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
            REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
            REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
            CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[1].velocity, vels[vi]);
        }
        AmEvRec badv;
        memset(&badv, 0, sizeof(badv));
        badv.kind = AM_EV_SCROLL;
        badv.target_node_id = 2;
        badv.handler_id = 7;
        badv.arg0 = 96;
        badv.arg1 = 1600;
        badv.arg2 = INT32_MIN;
        badv.arg3 = am_u32_to_i32(am_app_committed_view_epoch(app_fast));
        badv.arg4 = 0;
        badv.aux_seq = sseq + 1U;
        ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
        ev_add(&e, &badv);
        CHECK_EQ(step(app_fast, &e, &pf), AM_ERR_INVALID);
    }

    /* 3. Bound AM_EV_SCROLL emitting AM_EFF_LOG (y=122) keeps state unchanged but MUST bail (1U). */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 122, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 1U);
    CHECK_EQ(app_fast->turn.effect_count, 1U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    const uint8_t *eb = NULL;
    uint32_t el = 0;
    REQUIRE(am_app_read_effects(app_fast, &eb, &el) == AM_OK);
    CHECK(el > 0U);
    REQUIRE(am_app_ack_effects(app_fast) == AM_OK);

    /* 4. Same-batch mutate-then-revert ([SCROLL(111 -> 1760), SCROLL(133 -> 1600)]):
     *    even though final state equals initial 1600, intermediate mutation sets fast_scroll_state=1U
     *    so prev_fast=1U stays blocked. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 111, am_app_committed_view_epoch(app_fast), 0, sseq);
    ev_scroll_lazy_h(&e, 2, 7, 133, am_app_committed_view_epoch(app_fast), 0, sseq + 1U);
    sseq += 1U;
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 1U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    CHECK_EQ(am_val_to_i59(app_fast->committed_state), 1600);

    /* 5. Bound AM_EV_SCROLL mutating state (y=111 -> state=1760) MUST bail (1U) and commit new height. */
    sseq += 1U;
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy_h(&e, 2, 7, 111, am_app_committed_view_epoch(app_fast), 0, sseq);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 1U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    CHECK_EQ(am_val_to_i59(app_fast->committed_state), 1760);

    am_app_destroy(app_fast);
    am_app_destroy(app_ref);
    free(bc);

    /* 6. Bound AM_EV_SCROLL no-op on AM_VIEW_SCROLL_VIEW hits fast_scroll_state == 3U byte-exact. */
    {
        Bc *b = bc_new();
        bc_desc(b, DESC_I59, sizeof(DESC_I59));
        uint16_t fi, fu, fv;
        BFn *f = bc_fn(b, 0, 1, &fi);
        ld(b, f, 0, 8000);
        ret(f, 0);
        BFn *u = bc_fn(b, 2, 8, &fu);
        sget(u, 2, 1, 1);
        ld(b, u, 3, 1);
        op3(u, AM_OP_CMP_EQ, 4, 2, 3);
        uint32_t j = jif(u, 4);
        sget(u, 5, 1, 2);
        nil(u, 6);
        cons(u, 7, 5);
        ret(u, 7);
        here(u, j);
        emit_update_identity(u);
        BFn *v = bc_fn(b, 1, 64, &fv);
        ld(b, v, 30, AM_VIEW_BOX);
        ld(b, v, 31, 1);
        nil(v, 32);
        nil(v, 33);
        nil(v, 34);
        style(b, v, 35, 40, STYLE_DEFAULT, 0);
        vnode(v, 37, 30, 6);
        mkvec(v, 24, 37, 1);
        style(b, v, 25, 40, STYLE_DEFAULT, -1);
        ld(b, v, 20, AM_VIEW_SCROLL_VIEW);
        ld(b, v, 21, 0);
        nil(v, 22);
        pair_ii(b, v, 26, 10, AM_EV_TAP, 1);
        pair_ii(b, v, 27, 12, AM_EV_SCROLL, 7);
        mkvec(v, 23, 26, 2);
        vnode(v, 29, 20, 6);
        ret(v, 29);
        b->e_init = fi;
        b->e_update = fu;
        b->e_view = fv;
        size_t slen = 0;
        uint8_t *sbc = bc_build(b, &slen);
        bc_free(b);
        AmApp *sf = mk_app(0, sbc, slen);
        AmApp *sr = mk_app(0, sbc, slen);
        ev_begin(&e, 0, 0, 0);
        ev_viewport(&e, 16, 1600, 1600, 1);
        REQUIRE(step_commit(sf, &e) == AM_OK);
        REQUIRE(step_commit(sr, &e) == AM_OK);
        ev_sync(&e, sf, 0);
        ev_scroll_lazy_h(&e, 1, 7, 320, am_app_committed_view_epoch(sf), 0, 1);
        REQUIRE(step(sf, &e, &pf) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(sf->turn.fast_scroll_state, 3U);
        ev_sync(&e, sr, 0);
        ev_scroll_lazy_h(&e, 1, 7, 320, am_app_committed_view_epoch(sr), 0, 1);
        ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(sr));
        REQUIRE(step(sr, &e, &pr) == AM_STATUS_PATCH_PENDING);
        CHECK_EQ(sr->turn.fast_scroll_state, 1U);
        CHECK_EQ(pf.patch_len, pr.patch_len);
        CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
        REQUIRE(am_app_commit(sf, pf.pending_token) == AM_OK);
        REQUIRE(am_app_commit(sr, pr.pending_token) == AM_OK);
        am_app_destroy(sf);
        am_app_destroy(sr);
        free(sbc);
    }
}

/* Round R1: verify AM_VIEW_SCROLL_VIEW 120 Hz intra-frame scroll fast path
 * (fast_scroll_state == 3) matches the full pipeline byte-for-byte on normal
 * scrolls, abort rollback, coalesced multi-event batches, <0 & >max_scroll
 * clamping, bound-handler bailout, and recovery reset OP_SCROLL_RESTORE. */
static void test_scroll_view_fast_path(void) {
    size_t len;
    uint8_t *bc = app_scroll(&len);
    AmApp *app_fast = mk_app(0, bc, len);
    AmApp *app_ref  = mk_app(0, bc, len);
    Ev e;
    AmPatchEnvelope pf, pr;

    /* Boot both to content_h = 8080 (pad_t=32 + child_h=8000 + pad_b=48), vp_h=1600 -> max_scroll=6480. */
    ev_begin(&e, 0, 0, 0);
    ev_viewport(&e, 16, 1600, 1600, 1);
    REQUIRE(step_commit(app_fast, &e) == AM_OK);
    REQUIRE(step_commit(app_ref,  &e) == AM_OK);
    ev_sync(&e, app_fast, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_fast));
    REQUIRE(step_commit(app_fast, &e) == AM_OK);
    ev_sync(&e, app_ref, 0);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step_commit(app_ref, &e) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].max_scroll, 6480);

    /* 1. Normal smooth scroll y=1200 -> fast_scroll_state == 3U, 0-op 20B AMBP byte-exact vs ref. */
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, 1200, am_app_committed_view_epoch(app_fast), 0, 1);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 3U);
    CHECK_EQ(pf.patch_len, AM_AMBP_HDR_SIZE);

    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 1, 1200, am_app_committed_view_epoch(app_ref), 0, 1);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_ref)); /* same state, forces slow path */
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_ref->turn.fast_scroll_state, 1U);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);

    /* 2. Abort rollback: aborting staged fast_scroll_state == 3U leaves committed eff_scroll untouched (0). */
    REQUIRE(am_app_abort(app_fast, pf.pending_token, AM_ABORT_VALIDATION) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 0);

    /* Re-run y=1200 and commit both. */
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, 1200, am_app_committed_view_epoch(app_fast), 0, 1);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 3U);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 1200);

    /* 3. Coalesced multi-scroll batch on same ScrollView (y=2000 then y=2450 -> last offset wins, state 3U). */
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, 2000, am_app_committed_view_epoch(app_fast), 0, 2);
    ev_scroll_lazy(&e, 1, 2450, am_app_committed_view_epoch(app_fast), 0, 3);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 3U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 1, 2000, am_app_committed_view_epoch(app_ref), 0, 2);
    ev_scroll_lazy(&e, 1, 2450, am_app_committed_view_epoch(app_ref), 0, 3);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 2450);

    /* 4. Negative scroll_y fails closed with AM_ERR_INVALID; y=0 clamps to 0 and y=99999 clamps to 6480. */
    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, -500, am_app_committed_view_epoch(app_fast), 0, 4);
    CHECK_EQ(step(app_fast, &e, &pf), AM_ERR_INVALID);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 2450);

    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, 0, am_app_committed_view_epoch(app_fast), 0, 4);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 3U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 1, 0, am_app_committed_view_epoch(app_ref), 0, 4);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 0);

    ev_begin(&e, 0, am_app_committed_view_epoch(app_fast), am_app_committed_frame_seq(app_fast));
    ev_scroll_lazy(&e, 1, 99999, am_app_committed_view_epoch(app_fast), 0, 5);
    REQUIRE(step(app_fast, &e, &pf) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(app_fast->turn.fast_scroll_state, 3U);
    ev_begin(&e, 0, am_app_committed_view_epoch(app_ref), am_app_committed_frame_seq(app_ref));
    ev_scroll_lazy(&e, 1, 99999, am_app_committed_view_epoch(app_ref), 0, 5);
    ev_ui(&e, AM_EV_TAP, 1, 1, 8000, 0, am_app_committed_view_epoch(app_ref));
    REQUIRE(step(app_ref, &e, &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);
    CHECK_EQ(am_tree_nodes(app_fast->tree_buf[app_fast->tree_active])[0].eff_scroll, 6480);

    /* 5. Recovery reset after fast-scroll commits restores exact committed eff_scroll=6480 via OP_SCROLL_RESTORE. */
    REQUIRE(am_app_emit_recovery_reset(app_fast, &pf) == AM_STATUS_PATCH_PENDING);
    REQUIRE(am_app_emit_recovery_reset(app_ref,  &pr) == AM_STATUS_PATCH_PENDING);
    CHECK_EQ(pf.patch_len, pr.patch_len);
    CHECK(memcmp(pf.patch_bytes, pr.patch_bytes, pf.patch_len) == 0);
    REQUIRE(parse_patch(&pf, &g_patch) == AM_OK);
    const AmBpOp *sr = patch_find(&g_patch, AM_BP_SCROLL_RESTORE, 1);
    CHECK(sr != NULL && sr->restore == 6480);
    REQUIRE(am_app_commit(app_fast, pf.pending_token) == AM_OK);
    REQUIRE(am_app_commit(app_ref,  pr.pending_token) == AM_OK);

    am_app_destroy(app_fast);
    am_app_destroy(app_ref);
    free(bc);
}

int main(void) {
    printf("am_app_required_bytes = %zu\n", am_app_required_bytes());
    test_lis_kernel();
    printf("[ok] lis kernel\n");
    test_lis_pipeline();
    printf("[ok] lis pipeline\n");
    test_flex();
    printf("[ok] flex\n");
    test_scroll_view();
    test_scroll_view_fast_path();
    printf("[ok] scroll view (+ 120 Hz intra-frame scroll fast path)\n");
    test_lazy_kernel();
    test_lazy_pipeline();
    test_intra_window_scroll_fast_path();
    test_bound_scroll_noop_fast_path();
    printf("[ok] lazy list (+ intra-window scroll fast path)\n");
    test_gc();
    printf("[ok] gc compaction\n");
    test_recovery();
    printf("[ok] recovery\n");
    test_verifier();
    printf("[ok] verifier\n");
    test_vm();
    printf("[ok] vm\n");
    test_measure();
    printf("[ok] measure\n");
    test_text_field();
    printf("[ok] text field\n");
    test_effects_quarantine();
    printf("[ok] effects + quarantine\n");
    test_hot_reload();
    printf("[ok] hot reload\n");
    test_threads();
    printf("[ok] threads\n");
    test_amev();
    printf("[ok] amev/amef/ammr codecs\n");
    test_in_buffer();
    printf("[ok] caller-owned slab determinism\n");
    test_r15_core();
    printf("[ok] R15 regressions: viewport envelope, AMST scratch, async admission, u32 event slots\n");
    test_r15_same_batch_async();
    printf("[ok] R15 Neon HIGH-1: same-batch completions cannot consume undelivered effects\n");
    test_vnode_oom_trap_and_provenance();
    printf("[ok] VNode OOM sticky-trap, provenance & deterministic padding regressions\n");
    test_const_str_slot_guard();
    printf("[ok] am_rt_const_str stale code_slot cache falls back to the spaces scan\n");
    test_vnode_dead_bind_commit();
    printf("[ok] VNode dead-bind commit shrinks payload and arena->used exactly\n");
    test_vnode_peek_commit_guards();
    printf("[ok] VNode peek-path capacity, header and NULL-arena commit guards\n");
    test_w21c_scroll_and_vp_commit();
    printf("[ok] Wave 21C AM_EV_SCROLL range validation & unconditional viewport env commit\n");
    /* Wave 23C Neon audit regressions:
     * 1. am_rt_mk_vnode rejects kind >= 2^32 (prevents uint32_t truncation to AM_VIEW_TEXT).
     * 2. am_vm_load_slot invalidates slot->loaded on verification failure over a previously loaded slot. */
    {
        uint8_t mem[4096];
        AmArena ar = { mem, sizeof(mem), 0, 1 };
        AmExecCtx ctx;
        memset(&ctx, 0, sizeof(ctx));
        ctx.arena = &ar;
        ctx.spaces[0] = &ar;
        ctx.nspaces = 1;
        ctx.fuel = 1000;
        ctx.work = 1000;
        AmVal args[2] = { am_val_from_i59(((int64_t)1 << 32) + AM_VIEW_TEXT), am_val_from_i59(1) };
        int err = 0;
        AmVal vn = am_rt_mk_vnode(&ctx, args, 2, &err);
        CHECK_EQ(err, AM_ERR_INVALID);
        CHECK_EQ(vn, AM_NIL);

        AmApp *app = am_app_create(0);
        REQUIRE(app != NULL);
        AmCodeSlot *slot = &app->code[0];
        slot->loaded = true;
        uint8_t bad_bc[AM_AMBC_HDR_SIZE + AM_BC_SHA256_BYTES];
        memset(bad_bc, 0xAB, sizeof(bad_bc));
        int lrc = am_vm_load_slot(app, slot, bad_bc, sizeof(bad_bc));
        CHECK(lrc != AM_OK);
        CHECK(!slot->loaded);

        /* Neon #4: SCROLL_VIEW with single child ending at exact AM_Q4_COORD_MAX and gap_q4 > 0
         * must succeed without spurious trailing-gap AM_ERR_OVERFLOW. */
        {
            AmExecCtx lctx;
            memset(&lctx, 0, sizeof(lctx));
            am_arena_reset(&app->frame);
            lctx.arena = &app->frame; lctx.spaces[0] = &app->frame; lctx.nspaces = 1;
            lctx.fuel = 10000; lctx.work = 10000;
            int e1 = 0;
            AmVal cf[17];
            for (int k = 0; k < 17; k++) cf[k] = am_val_from_i59(0);
            cf[0] = am_val_from_i59(160);             /* w_q4 */
            cf[1] = am_val_from_i59(AM_PHYS_SCROLL_MAX_PX * 16); /* exact max valid scroll content height at 1x */
            cf[3] = am_val_from_i59(AM_Q4_COORD_MAX); /* max_w_q4 */
            cf[5] = am_val_from_i59(AM_Q4_COORD_MAX); /* max_h_q4 */
            cf[12] = am_val_from_i59(1);              /* flex_shrink */
            cf[13] = am_val_from_i59(-1);             /* flex_basis */
            cf[16] = am_val_from_i59(255);            /* align_self = auto */
            AmVal child_style = am_rt_mk_vec(&lctx, cf, 17, &e1);
            REQUIRE(e1 == 0 && child_style != AM_NIL);
            AmVal c_args[6] = { am_val_from_i59(AM_VIEW_BOX), am_val_from_i59(2), AM_NIL, AM_NIL, AM_NIL, child_style };
            AmVal child = am_rt_mk_vnode(&lctx, c_args, 6, &e1);
            REQUIRE(e1 == 0 && child != AM_NIL);
            AmVal kids = am_rt_mk_vec(&lctx, &child, 1, &e1);
            REQUIRE(e1 == 0 && kids != AM_NIL);
            AmVal sf[17];
            for (int k = 0; k < 17; k++) sf[k] = am_val_from_i59(0);
            sf[0] = am_val_from_i59(160);
            sf[1] = am_val_from_i59(1600);
            sf[3] = am_val_from_i59(AM_Q4_COORD_MAX);
            sf[5] = am_val_from_i59(AM_Q4_COORD_MAX);
            sf[10] = am_val_from_i59(AM_Q4_COORD_MAX); /* large gap_q4 that would overflow if added after last child */
            sf[12] = am_val_from_i59(1);
            sf[13] = am_val_from_i59(-1);
            sf[16] = am_val_from_i59(255);
            AmVal sv_style = am_rt_mk_vec(&lctx, sf, 17, &e1);
            REQUIRE(e1 == 0 && sv_style != AM_NIL);
            AmVal sv_args[6] = { am_val_from_i59(AM_VIEW_SCROLL_VIEW), am_val_from_i59(1), AM_NIL, AM_NIL, kids, sv_style };
            AmVal sv = am_rt_mk_vnode(&lctx, sv_args, 6, &e1);
            REQUIRE(e1 == 0 && sv != AM_NIL);
            app->turn.vp.scale = AM_SCALE_Q4_MIN; /* 1x scale => content == AM_PHYS_SCROLL_MAX_PX * 16 */
            app->turn.vp.w = 1600; app->turn.vp.h = 1600;
            app->turn.view_root = sv;
            app->turn.frame_mark = app->frame.used;
            app->turn.fuel_mark = 10000;
            app->turn.work_mark = 10000;
            app->ctx = lctx;
            int lay_rc = am_layout_run(app);
            CHECK_EQ(lay_rc, AM_OK);
        }
        am_app_destroy(app);
    }
    printf("[ok] Wave 23C am_rt_mk_vnode kind upper-bound, am_vm_load_slot invalidation & SCROLL_VIEW trailing-gap fix\n");
    printf("%s: %d checks, %d failures\n", g_fail ? "FAIL" : "PASS", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
