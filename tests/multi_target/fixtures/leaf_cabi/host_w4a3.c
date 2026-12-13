/* tests/multi_target/fixtures/leaf_cabi/host_w4a3.c -- Wave 4A-3 live fast-vs-slow parity, Test #11 raw-slot
 * callee-saved & caller-stack immutability canary, and AArch64 per-PC signal probe host.
 * Works on glibc x86-64 (SysV & Android tc-r15, linked with w4a3_cs_x64.S) and freestanding AArch64 Linux
 * (-DFREESTANDING under qemu-aarch64, linked with w4a3_cs_a64.S, with pthread_getspecific counter proving zero TC
 * lookups on every fast call and >0 on bailouts / guard misses).
 * Modes:
 *   (default / "parity")  typed C fast vs forced-slow parity across all 12 pc_w4a3.aln exports -> "W4A3_OK"
 *   "cs"                  Test #11 raw-slot callee-saved + caller-stack immutability canary with dirty upper 32/56
 *                         bits in i32/u32/bool register & stack slots + canary negative controls -> "W4A3_CS_OK"
 *   "sig"                 (AArch64 freestanding, qemu-aarch64 -one-insn-per-tb) per-PC SIGALRM at every non-NOP PC
 *                         of framed stack-arg leaves stk_press_10 (Tier 1 <cs>), stk_t2_bail10 (Tier 2), and
 *                         stk_press_10_t2 (Tier 2 <cs>) -> "W4A3_SIG_OK"
 *   scenario args         gdb entry-counter probes (`tag60_fast`, `tag60_slow`, `i32_fast`, `i32_bail`, `bail10_null`)
 *                         -> "SC_OK" */
typedef long i64; typedef unsigned long u64; typedef unsigned char u8; typedef int i32; typedef unsigned u32;
#ifdef FREESTANDING
u64 entry_sp; static void *tls; static unsigned tls_reads;
__asm__(".text\n.global _start\n_start:\n mov x0,sp\n adrp x1,entry_sp\n str x0,[x1,:lo12:entry_sp]\n bl main\n mov x8,#94\n svc #0\n");
u64 pthread_self(void) { return 1; }
int pthread_getattr_np(u64 t, void *a) { return 0; }
int pthread_attr_getstack(void *a, void **b, u64 *n) { *n = 4ul << 20; *b = (void *)((entry_sp & ~4095ul) - *n); return 0; }
int pthread_attr_destroy(void *a) { return 0; }
int pthread_key_create(unsigned *k, void (*d)(void *)) { *k = 0; return 0; }
int pthread_key_delete(unsigned k) { tls = 0; return 0; }
void *pthread_getspecific(unsigned k) { tls_reads++; return tls; }
int pthread_setspecific(unsigned k, const void *p) { tls = (void *)p; return 0; }
int pthread_join(u64 t, void **r) { if (r) *r = 0; return 0; }
static void say(const char *s, u64 n) {
  register u64 x0 __asm__("x0") = 1, x1 __asm__("x1") = (u64)s, x2 __asm__("x2") = n, x8 __asm__("x8") = 64;
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory");
}
static u64 slen(const char *s) { u64 n = 0; while (s[n]) n++; return n; }
static void out(const char *s) { say(s, slen(s)); }
static void outn(u64 v) { char b[24]; int i = 23; b[i] = 0; do { b[--i] = (char)('0' + v % 10); v /= 10; } while (v); out(b + i); }
static int streq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
#define FAST_MARK() unsigned r0_ = tls_reads
#define FAST_CHK() do { if (tls_reads != r0_) return __LINE__; } while (0)
#define SLOW_CHK() do { if (tls_reads <= r0_) return __LINE__; } while (0)
#else
#include <stdio.h>
#include <string.h>
static void say(const char *s, u64 n) { (void)fwrite(s, 1, n, stdout); }
static int streq(const char *a, const char *b) { return strcmp(a, b) == 0; }
#define FAST_MARK() do {} while (0)
#define FAST_CHK() do {} while (0)
#define SLOW_CHK() do {} while (0)
#endif

int alien_lib_init(void); const char *alien_last_error(void);
#define D7(R, n, A, B, C, D, E, F, G) R n(A,B,C,D,E,F,G); R xa_lf_slow_##n(A,B,C,D,E,F,G);
#define D8(R, n, A, B, C, D, E, F, G, H) R n(A,B,C,D,E,F,G,H); R xa_lf_slow_##n(A,B,C,D,E,F,G,H);
#define D10(R, n, A, B, C, D, E, F, G, H, I, J) R n(A,B,C,D,E,F,G,H,I,J); R xa_lf_slow_##n(A,B,C,D,E,F,G,H,I,J);

D10(i64, stk_i64_10, i64, i64, i64, i64, i64, i64, i64, i64, i64, i64)
D7(i64, stk_i32_7, i32, i32, i32, i32, i32, i32, i32)
D7(i64, stk_i32_7_t2, void *, i32, i32, i32, i32, i32, i32)
D7(i64, stk_u64_tag7, i32, i32, i32, i32, i32, i32, u64)
D7(u64, stk_u64_raw7, i32, i32, i32, i32, i32, i32, u64)
D8(double, stk_f64_sum8, double, double, double, double, double, double, double, double)
D10(double, stk_f64_10, double, double, double, double, double, double, double, double, double, double)
D10(i64, stk_apple_pack, i32, i32, i32, i32, i32, i32, i32, i32, u8, i32)
D10(double, stk_mixed_10, void *, i32, double, i32, double, i32, i32, u32, u8, double)
D10(i64, stk_t2_bail10, void *, i32, i32, i32, i32, i32, i32, u32, u8, i32)
D10(i64, stk_press_10, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32)
D10(i64, stk_press_10_t2, void *, i32, i32, i32, i32, i32, i32, i32, i32, i32)
i64 stk_neg_11(i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32);

static u64 d2u(double d) { union { double d; u64 u; } x; x.d = d; return x.u; }
static double u2d(u64 u) { union { double d; u64 u; } x; x.u = u; return x.d; }
static u64 pi32(i32 v, u64 hi) { return (hi & 0xffffffff00000000ULL) | (u64)(u32)v; }
static u64 pu32(u32 v, u64 hi) { return (hi & 0xffffffff00000000ULL) | (u64)v; }
static u64 pbool(u8 v, u64 hi) { return (hi & 0xffffffffffffff00ULL) | (u64)v; }

#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(T, fn, ...) do { \
    FAST_MARK(); T a_ = fn(__VA_ARGS__); FAST_CHK(); \
    T b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(a_ == b_); CHECK(alien_last_error() == 0); \
  } while (0)
#define PAR_FAST_D(fn, ...) do { \
    FAST_MARK(); double a_ = fn(__VA_ARGS__); FAST_CHK(); \
    double b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(d2u(a_) == d2u(b_)); CHECK(alien_last_error() == 0); \
  } while (0)

#if defined(__aarch64__)
typedef struct {
  u64 fn, gp[8], fp[8], nbytes, stk[8], out_x0, out_d0, bad, frame_guard;
} RawCtx;
extern void w4a3_a64_call(RawCtx *c);
extern u64 w4a3_a64_sp0;
extern void w4a3_a64_bad_x19(void), w4a3_a64_bad_d8(void), w4a3_a64_bad_stk(void);
extern void w4a3_a64_bad_below_sp(void), w4a3_a64_bad_below_fp(void);
static void raw_zero(RawCtx *c) {
  u64 *p = (u64 *)c;
  for (u64 i = 0; i < sizeof(*c) / 8; i++) p[i] = 0;
  c->nbytes = 64;
  c->frame_guard = ~0ULL;
}
static void raw_call(RawCtx *c) { w4a3_a64_call(c); }
#define RAW_OUT_I(c) ((c).out_x0)
#define RAW_OUT_F(c) ((c).out_d0)
#define N_GP 8
#else
typedef struct {
  u64 fn, gp[6], fp[8], nstk, stk[8], out_rax, out_xmm0, bad;
} RawCtx;
extern void w4a3_sv_call(RawCtx *c);
extern void w4a3_sv_bad_rbx(void), w4a3_sv_bad_stk(void);
static void raw_zero(RawCtx *c) {
  u64 *p = (u64 *)c;
  for (u64 i = 0; i < sizeof(*c) / 8; i++) p[i] = 0;
  c->nstk = 8;
}
static void raw_call(RawCtx *c) { w4a3_sv_call(c); }
#define RAW_OUT_I(c) ((c).out_rax)
#define RAW_OUT_F(c) ((c).out_xmm0)
#define N_GP 6
#endif

static void set_i_arg(RawCtx *c, int gi, int *si, u64 v) {
  if (gi < N_GP) c->gp[gi] = v; else c->stk[(*si)++] = v;
}
static void set_f_arg(RawCtx *c, int fi, int *si, u64 v) {
  if (fi < 8) c->fp[fi] = v; else c->stk[(*si)++] = v;
}

static int raw_par_i(void *fast_fn, void *slow_fn, const RawCtx *base, int expect_fast, int expect_err) {
  RawCtx cf = *base, cs = *base;
  cf.fn = (u64)fast_fn; cs.fn = (u64)slow_fn;
  FAST_MARK();
  raw_call(&cf);
  if (expect_fast) FAST_CHK(); else SLOW_CHK();
  CHECK(cf.bad == 0);
  const char *ef = alien_last_error();
  CHECK(expect_err ? (ef != 0) : (ef == 0));
  if (expect_err) { CHECK(stk_i32_7(1,2,3,4,5,6,7) == 28 && alien_last_error() == 0); }
  raw_call(&cs);
  CHECK(cs.bad == 0);
  const char *es = alien_last_error();
  CHECK(expect_err ? (es != 0) : (es == 0));
  if (expect_err) { CHECK(stk_i32_7(1,2,3,4,5,6,7) == 28 && alien_last_error() == 0); }
  CHECK(RAW_OUT_I(cf) == RAW_OUT_I(cs));
  return 0;
}

static int raw_par_f(void *fast_fn, void *slow_fn, const RawCtx *base, int expect_fast) {
  RawCtx cf = *base, cs = *base;
  cf.fn = (u64)fast_fn; cs.fn = (u64)slow_fn;
  FAST_MARK();
  raw_call(&cf);
  if (expect_fast) FAST_CHK(); else SLOW_CHK();
  CHECK(cf.bad == 0);
  CHECK(alien_last_error() == 0);
  raw_call(&cs);
  CHECK(cs.bad == 0);
  CHECK(alien_last_error() == 0);
  CHECK(RAW_OUT_F(cf) == RAW_OUT_F(cs));
  return 0;
}

/* Test #11 raw-slot callee-saved + caller-stack immutability canary across ALL 12 pc_w4a3.aln kernels,
 * including garbage upper 32/56 bits in narrow register & stack slots and negative canary controls. */
static int run_cs(void) {
  static u8 buf[8] = { 42, 7, 9, 11, 13, 17, 19, 23 };
  const u64 LIM60 = 1ULL << 60;
  const u64 G1 = 0xdeadbeef00000000ULL, G2 = 0xfeedfacecafebe00ULL, G3 = 0xffffffff00000000ULL;
  RawCtx c;

  /* 0. Canary negative controls: prove clobbers of callee-saved regs, caller stack, or below-SP writes ARE caught! */
#if defined(__aarch64__)
  raw_zero(&c); c.fn = (u64)w4a3_a64_bad_x19; raw_call(&c); CHECK((c.bad & 1ULL) != 0);
  raw_zero(&c); c.fn = (u64)w4a3_a64_bad_d8; raw_call(&c); CHECK((c.bad & (1ULL << 11)) != 0);
  raw_zero(&c); c.fn = (u64)w4a3_a64_bad_stk; raw_call(&c); CHECK((c.bad & (1ULL << 20)) != 0);
  raw_zero(&c); c.fn = (u64)w4a3_a64_bad_below_sp; c.frame_guard = 0; raw_call(&c); CHECK((c.bad & (1ULL << 21)) != 0);
#else
  raw_zero(&c); c.fn = (u64)w4a3_sv_bad_rbx; raw_call(&c); CHECK((c.bad & 1ULL) != 0);
  raw_zero(&c); c.fn = (u64)w4a3_sv_bad_stk; raw_call(&c); CHECK((c.bad & 128ULL) != 0);
#endif

  /* 1. stk_press_10 (<cs>-using 10-arg Tier-1 stack leaf) with dirty upper 32 bits in EVERY slot! */
  for (int t = 0; t < 32; t++) {
    raw_zero(&c); int si = 0;
    for (int k = 0; k < 10; k++) {
      i32 v = ((t * 17 + k * 31) % 201) - 100;
      u64 hi = (k & 1) ? G1 : G3;
      set_i_arg(&c, k, &si, pi32(v, hi ^ ((u64)t << 40)));
    }
    int rc = raw_par_i((void *)stk_press_10, (void *)xa_lf_slow_stk_press_10, &c, 1, 0);
    if (rc) return rc;
  }

  /* 2. stk_press_10_t2 (<cs>-using 10-arg Tier-2 stack leaf): fast calls + NULL bailouts with dirty upper bits! */
  for (int t = 0; t < 16; t++) {
    raw_zero(&c); int si = 0;
    set_i_arg(&c, 0, &si, (u64)buf);
    for (int k = 1; k < 10; k++) set_i_arg(&c, k, &si, pi32(((t * 13 + k * 7) % 101) - 50, G1));
    int rc = raw_par_i((void *)stk_press_10_t2, (void *)xa_lf_slow_stk_press_10_t2, &c, 1, 0);
    if (rc) return rc;
  }
  {
    raw_zero(&c); int si = 0;
    set_i_arg(&c, 0, &si, 0);
    for (int k = 1; k < 10; k++) set_i_arg(&c, k, &si, pi32(-k * 11, G3));
    int rc = raw_par_i((void *)stk_press_10_t2, (void *)xa_lf_slow_stk_press_10_t2, &c, 0, 1);
    if (rc) return rc;
  }

  /* 3. stk_i64_10: fast + stack guard miss + intermediate overflow bailout. */
  {
    raw_zero(&c); int si = 0;
    for (int k = 0; k < 10; k++) set_i_arg(&c, k, &si, (u64)(i64)((k & 1) ? -(k + 1) : (k + 1)));
    int rc = raw_par_i((void *)stk_i64_10, (void *)xa_lf_slow_stk_i64_10, &c, 1, 0); if (rc) return rc;
    raw_zero(&c); si = 0;
    for (int k = 0; k < 9; k++) set_i_arg(&c, k, &si, (u64)(k + 1));
    set_i_arg(&c, 9, &si, LIM60);
    rc = raw_par_i((void *)stk_i64_10, (void *)xa_lf_slow_stk_i64_10, &c, 0, 0); if (rc) return rc;
    raw_zero(&c); si = 0;
    for (int k = 0; k < 8; k++) set_i_arg(&c, k, &si, 0);
    set_i_arg(&c, 8, &si, LIM60 - 1ULL); set_i_arg(&c, 9, &si, 1);
    rc = raw_par_i((void *)stk_i64_10, (void *)xa_lf_slow_stk_i64_10, &c, 0, 0); if (rc) return rc;
  }

  /* 4. stk_i32_7 & stk_i32_7_t2 with dirty upper 32 bits in every register and stack i32 slot. */
  i32 i32s[] = { -1, -5, -2147483647 - 1, 2147483647, 0, 1 };
  for (int j = 0; j < 6; j++) {
    raw_zero(&c); int si = 0;
    for (int k = 0; k < 6; k++) set_i_arg(&c, k, &si, pi32((k & 1) ? -10 * (k + 1) : 10 * (k + 1), G1));
    set_i_arg(&c, 6, &si, pi32(i32s[j], G3));
    int rc = raw_par_i((void *)stk_i32_7, (void *)xa_lf_slow_stk_i32_7, &c, 1, 0); if (rc) return rc;
    raw_zero(&c); si = 0;
    set_i_arg(&c, 0, &si, (u64)buf);
    for (int k = 1; k < 6; k++) set_i_arg(&c, k, &si, pi32(k, G1));
    set_i_arg(&c, 6, &si, pi32(i32s[j], G3));
    rc = raw_par_i((void *)stk_i32_7_t2, (void *)xa_lf_slow_stk_i32_7_t2, &c, 1, 0); if (rc) return rc;
  }
  {
    raw_zero(&c); int si = 0;
    set_i_arg(&c, 0, &si, 0);
    for (int k = 1; k < 6; k++) set_i_arg(&c, k, &si, pi32(k, G1));
    set_i_arg(&c, 6, &si, pi32(-5, G3));
    int rc = raw_par_i((void *)stk_i32_7_t2, (void *)xa_lf_slow_stk_i32_7_t2, &c, 0, 1); if (rc) return rc;
  }

  /* 5. stk_u64_tag7 (2^60-1 fast, 2^60 slow) & stk_u64_raw7 (full 64-bit fast). */
  {
    raw_zero(&c); int si = 0;
    for (int k = 0; k < 6; k++) set_i_arg(&c, k, &si, pi32(k + 1, G1));
    set_i_arg(&c, 6, &si, LIM60 - 1ULL);
    int rc = raw_par_i((void *)stk_u64_tag7, (void *)xa_lf_slow_stk_u64_tag7, &c, 1, 0); if (rc) return rc;
    raw_zero(&c); si = 0;
    for (int k = 0; k < 6; k++) set_i_arg(&c, k, &si, pi32(k + 1, G1));
    set_i_arg(&c, 6, &si, LIM60);
    rc = raw_par_i((void *)stk_u64_tag7, (void *)xa_lf_slow_stk_u64_tag7, &c, 0, 0); if (rc) return rc;
    u64 u64s[] = { 0ULL, LIM60 - 1ULL, LIM60, 1ULL << 63, ~0ULL };
    for (int j = 0; j < 5; j++) {
      raw_zero(&c); si = 0;
      for (int k = 0; k < 6; k++) set_i_arg(&c, k, &si, pi32(k + 1, G3));
      set_i_arg(&c, 6, &si, u64s[j]);
      rc = raw_par_i((void *)stk_u64_raw7, (void *)xa_lf_slow_stk_u64_raw7, &c, 1, 0); if (rc) return rc;
    }
  }

  /* 6. stk_f64_sum8 & stk_f64_10 (including NaN payload and -0.0). */
  {
    raw_zero(&c); int si = 0;
    for (int k = 0; k < 8; k++) set_f_arg(&c, k, &si, d2u((double)(k + 1)));
    int rc = raw_par_f((void *)stk_f64_sum8, (void *)xa_lf_slow_stk_f64_sum8, &c, 1); if (rc) return rc;
    raw_zero(&c); si = 0;
    for (int k = 0; k < 8; k++) set_f_arg(&c, k, &si, d2u((double)(k + 1) * 0.5));
    set_f_arg(&c, 8, &si, 0x7ff8000000001234ULL);
    set_f_arg(&c, 9, &si, d2u(-0.0));
    rc = raw_par_f((void *)stk_f64_10, (void *)xa_lf_slow_stk_f64_10, &c, 1); if (rc) return rc;
  }

  /* 7. stk_apple_pack: dirty upper 56 bits on bool (0, 1, 2, 0xff) and dirty upper 32 bits on i32. */
  u8 bs[] = { 0, 1, 2, 0xff };
  for (int bi = 0; bi < 4; bi++) {
    for (int ki = 0; ki < 4; ki++) {
      raw_zero(&c); int si = 0;
      for (int k = 0; k < 8; k++) set_i_arg(&c, k, &si, pi32(k + 1, G1));
      set_i_arg(&c, 8, &si, pbool(bs[bi], G2));
      set_i_arg(&c, 9, &si, pi32(i32s[ki], G3));
      int rc = raw_par_i((void *)stk_apple_pack, (void *)xa_lf_slow_stk_apple_pack, &c, 1, 0); if (rc) return rc;
    }
  }

  /* 8. stk_mixed_10: interleaved GPR/FPR/u32/bool/f64 with dirty upper bits! */
  for (int fl = 0; fl < 3; fl++) {
    raw_zero(&c); int si = 0;
    set_i_arg(&c, 0, &si, fl == 2 ? 0ULL : (u64)buf);
    set_i_arg(&c, 1, &si, pi32(10, G1));
    set_f_arg(&c, 0, &si, d2u(1.5));
    set_i_arg(&c, 2, &si, pi32(-3, G3));
    set_f_arg(&c, 1, &si, d2u(2.25));
    set_i_arg(&c, 3, &si, pi32(4, G1));
    set_i_arg(&c, 4, &si, pi32(5, G3));
    set_i_arg(&c, 5, &si, pu32(4000000000U, G1));
    set_i_arg(&c, 6, &si, pbool(fl == 0 ? 0 : (fl == 1 ? 0x80 : 1), G2));
    set_f_arg(&c, 2, &si, d2u(0.5));
    int rc = raw_par_f((void *)stk_mixed_10, (void *)xa_lf_slow_stk_mixed_10, &c, 1); if (rc) return rc;
  }

  /* 9. stk_t2_bail10: fast (fl=0, fl=2 with dirty upper bits) + NULL bailout with dirty upper bits. */
  for (int mode = 0; mode < 3; mode++) {
    raw_zero(&c); int si = 0;
    set_i_arg(&c, 0, &si, mode == 2 ? 0ULL : (u64)buf);
    for (int k = 1; k < 7; k++) set_i_arg(&c, k, &si, pi32(k, G1));
    set_i_arg(&c, 7, &si, pu32(3000000000U, G3));
    set_i_arg(&c, 8, &si, pbool(mode == 0 ? 0 : 0xff, G2));
    set_i_arg(&c, 9, &si, pi32(-9, G1));
    int rc = raw_par_i((void *)stk_t2_bail10, (void *)xa_lf_slow_stk_t2_bail10, &c, mode != 2, mode == 2);
    if (rc) return rc;
  }

  say("W4A3_CS_OK\n", 11);
  return 0;
}

#ifdef FREESTANDING
/* Test #11 AArch64 per-PC signal probe for Wave 4A-3 framed stack-arg leaves: delivers 20 us SIGALRM at every
 * instruction boundary under qemu-aarch64 -one-insn-per-tb until EVERY non-NOP instruction of the fast ranges of
 * stk_press_10 (Tier 1 <cs>), stk_t2_bail10 (Tier 2), and stk_press_10_t2 (Tier 2 <cs>) has been interrupted while:
 *   1. main-stack signal delivery clobbers [sp - 4608, sp) and w4a3_a64_call verifies x19..x29, d8..d15, sp, 64B caller stack;
 *   2. w4a3_chk_store_sp decodes every hit AArch64 store at pc against live ucontext regs/sp and fails immediately on any
 *      stack store below the effective post-writeback sp (Sol-R2-M1, catches even write-only below-SP stores);
 *   3. post-signal hardware below-SP canary checks 256 bytes below each fast leaf's live-measured max frame depth. */
void xa_lf_fast_stk_press_10(void), xa_lf_fast_stk_t2_bail10(void), xa_lf_fast_stk_press_10_t2(void), w4a3_sf_restorer(void);
__asm__(".text\n.global w4a3_sf_restorer\nw4a3_sf_restorer:\n mov x8,#139\n svc #0\n");
#define NSF 3
static u64 sf_lo[NSF], sf_hi[NSF], sf_stk_lo, sf_stk_hi;
static volatile u8 sf_hit[NSF][256];
static volatile u64 sf_n, sf_max_depth[NSF], sf_below_sp_hits, sf_below_sp_pc;

/* Decode AArch64 instruction at pc and return 1 if it stores to the thread stack strictly below effective sp (or
 * misaligns sp on a pre-decrement sp push); 0 otherwise. Covers STP/STNP, STUR/STR (imm12, simm9 pre/post/unscaled,
 * reg-offset), LSE atomics, and store-exclusives/releases. */
static int w4a3_chk_store_sp(u64 pc, const u64 *regs, u64 live_sp, u64 stk_lo, u64 stk_hi) {
  u32 w = *(const u32 *)pc;
  if ((w & 0x3a000000u) == 0x28000000u && ((w >> 22) & 1u) == 0u) {
    u32 opc = (w >> 30) & 3u, v = (w >> 26) & 1u, rn = (w >> 5) & 31u, mode = (w >> 23) & 3u;
    u32 sc = v ? (2u + opc) : (2u + (opc >> 1));
    i32 imm7 = ((i32)((w >> 15) & 0x7fu) << 25) >> 25;
    i64 off = (i64)imm7 << sc;
    u64 base = (rn == 31u) ? live_sp : regs[rn];
    u64 ea = (mode == 1u) ? base : (u64)((i64)base + off);
    u64 new_sp = (rn == 31u && (mode == 1u || mode == 3u)) ? (u64)((i64)live_sp + off) : live_sp;
    if (rn == 31u && mode == 3u && off < 0 && (new_sp & 15ULL) != 0) return 1;
    if (ea >= stk_lo && ea < stk_hi && ea < new_sp) return 1;
    return 0;
  }
  if ((w & 0x3a000000u) == 0x38000000u) {
    u32 sz = (w >> 30) & 3u, v = (w >> 26) & 1u, opc = (w >> 22) & 3u;
    int is_st = (!v && opc == 0u) || (v && (opc == 0u || (opc == 2u && sz == 0u)));
    if (!is_st) return 0;
    u32 rn = (w >> 5) & 31u, sc = (v && opc == 2u) ? 4u : sz;
    u64 base = (rn == 31u) ? live_sp : regs[rn], ea = base, new_sp = live_sp;
    if ((w >> 24) & 1u) {
      ea = base + (((u64)((w >> 10) & 0xfffu)) << sc);
    } else if (!((w >> 21) & 1u)) {
      u32 m = (w >> 10) & 3u;
      i32 imm9 = ((i32)((w >> 12) & 0x1ffu) << 23) >> 23;
      ea = (m == 1u) ? base : (u64)((i64)base + (i64)imm9);
      new_sp = (rn == 31u && (m == 1u || m == 3u)) ? (u64)((i64)live_sp + (i64)imm9) : live_sp;
      if (rn == 31u && m == 3u && imm9 < 0 && (new_sp & 15ULL) != 0) return 1;
    } else if ((w & 0x00000c00u) == 0x00000800u) {
      u32 rm = (w >> 16) & 31u, opt = (w >> 13) & 7u, s = (w >> 12) & 1u;
      u64 idx = (rm == 31u) ? 0ULL : regs[rm];
      if (opt == 2u) idx = (u64)(u32)idx; else if (opt == 6u) idx = (u64)(i64)(i32)idx;
      ea = base + (idx << (s ? sc : 0u));
    }
    if (ea >= stk_lo && ea < stk_hi && ea < new_sp) return 1;
    return 0;
  }
  if ((w & 0x3f000000u) == 0x08000000u && ((w >> 22) & 1u) == 0u) {
    u32 rn = (w >> 5) & 31u;
    u64 ea = (rn == 31u) ? live_sp : regs[rn];
    if (ea >= stk_lo && ea < stk_hi && ea < live_sp) return 1;
  }
  return 0;
}

static void w4a3_sf_handler(int s, void *si, void *uc) {
  const u64 *regs = (const u64 *)((const char *)uc + 184);
  u64 live_sp = *(const u64 *)((const char *)uc + 432);
  u64 pc = *(const u64 *)((const char *)uc + 440);
  sf_n++; (void)s; (void)si;
  for (int k = 0; k < NSF; k++) {
    if (pc >= sf_lo[k] && pc < sf_hi[k]) {
      sf_hit[k][(pc - sf_lo[k]) >> 2] = 1;
      if (w4a3_a64_sp0 >= live_sp) {
        u64 depth = w4a3_a64_sp0 - live_sp;
        if (depth > sf_max_depth[k]) sf_max_depth[k] = depth;
      }
      if (w4a3_chk_store_sp(pc, regs, live_sp, sf_stk_lo, sf_stk_hi)) {
        sf_below_sp_hits++;
        if (!sf_below_sp_pc) sf_below_sp_pc = pc;
      }
    }
  }
}
static long w4a3_sys4(long n, long a, long b, long c, long d) {
  register long x8 __asm__("x8") = n, x0 __asm__("x0") = a, x1 __asm__("x1") = b, x2 __asm__("x2") = c, x3 __asm__("x3") = d;
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory"); return x0;
}
static int w4a3_sf_missing(int *need) {
  int m = 0; *need = 0;
  for (int k = 0; k < NSF; k++) {
    const unsigned *w = (const unsigned *)sf_lo[k];
    for (u64 i = 0; i < (sf_hi[k] - sf_lo[k]) / 4; i++)
      if (w[i] != 0xd503201fu && w[i] != 0) { (*need)++; if (!sf_hit[k][i]) m++; }
  }
  return m;
}
static int run_sig(void) {
  static u8 buf[8] = { 42, 7, 9, 11, 13, 17, 19, 23 };
  const u64 G1 = 0xdeadbeef00000000ULL, G2 = 0xfeedfacecafebe00ULL;
  int need = 0, miss = 1; long it = 0;
  sf_stk_lo = (entry_sp & ~4095ULL) - (4ULL << 20);
  sf_stk_hi = entry_sp + 4096ULL;
  sf_below_sp_hits = 0; sf_below_sp_pc = 0;
  for (int k = 0; k < NSF; k++) sf_max_depth[k] = 0;
  sf_lo[0] = (u64)xa_lf_fast_stk_press_10; sf_hi[0] = (u64)(void *)xa_lf_slow_stk_press_10;
  sf_lo[1] = (u64)xa_lf_fast_stk_t2_bail10; sf_hi[1] = (u64)(void *)xa_lf_slow_stk_t2_bail10;
  sf_lo[2] = (u64)xa_lf_fast_stk_press_10_t2; sf_hi[2] = (u64)(void *)xa_lf_slow_stk_press_10_t2;
  for (int k = 0; k < NSF; k++) CHECK(sf_hi[k] > sf_lo[k] && sf_hi[k] - sf_lo[k] <= 1024);
  /* Decoder negative & positive controls before starting signals (Sol-R2-M1). */
  {
    u64 fake_regs[31]; for (int j = 0; j < 31; j++) fake_regs[j] = 0;
    u64 fake_sp = (entry_sp & ~15ULL) - 1024ULL;
    fake_regs[29] = fake_sp + 16ULL;
    CHECK(w4a3_chk_store_sp((u64)w4a3_a64_bad_below_sp, fake_regs, fake_sp, sf_stk_lo, sf_stk_hi) == 1);
    CHECK(w4a3_chk_store_sp((u64)w4a3_a64_bad_below_fp, fake_regs, fake_sp, sf_stk_lo, sf_stk_hi) == 1);
    CHECK(w4a3_chk_store_sp(sf_lo[0], fake_regs, fake_sp, sf_stk_lo, sf_stk_hi) == 0);
  }
  i64 ref_p10 = xa_lf_slow_stk_press_10(1, -2, 3, -4, 5, -6, 7, -8, 9, -10);
  i64 ref_p10t = xa_lf_slow_stk_press_10_t2(buf, -2, 3, -4, 5, -6, 7, -8, 9, -10);
  i64 ref_b10_t = xa_lf_slow_stk_t2_bail10(buf, 1, 2, 3, 4, 5, 6, 70U, 1, -9);
  i64 ref_b10_f = xa_lf_slow_stk_t2_bail10(buf, 1, 2, 3, 4, 5, 6, 70U, 0, -9);
  struct { void *h; u64 flags; void *restorer; u64 mask; } act = {
    (void *)w4a3_sf_handler, 0x4ul | 0x04000000ul | 0x10000000ul, (void *)w4a3_sf_restorer, 0
  };
  CHECK(w4a3_sys4(134, 14, (long)&act, 0, 8) == 0);
  long itv[4] = { 0, 20, 0, 20 }; CHECK(w4a3_sys4(103, 0, (long)itv, 0, 0) == 0);
  RawCtx c;
  i32 p10v[10] = { 1, -2, 3, -4, 5, -6, 7, -8, 9, -10 };
  for (; it < 400000 && miss && !sf_below_sp_hits; it++) {
    raw_zero(&c); int si = 0; c.fn = (u64)stk_press_10;
    for (int k = 0; k < 10; k++) set_i_arg(&c, k, &si, pi32(p10v[k], G1));
    raw_call(&c); CHECK(c.bad == 0 && (i64)c.out_x0 == ref_p10);

    raw_zero(&c); si = 0; c.fn = (u64)stk_press_10_t2;
    set_i_arg(&c, 0, &si, (u64)buf);
    for (int k = 1; k < 10; k++) set_i_arg(&c, k, &si, pi32(p10v[k], G1));
    raw_call(&c); CHECK(c.bad == 0 && (i64)c.out_x0 == ref_p10t);

    raw_zero(&c); si = 0; c.fn = (u64)stk_t2_bail10;
    u8 fl = (it & 1) ? 0xff : 0;
    set_i_arg(&c, 0, &si, (u64)buf);
    for (int k = 1; k < 7; k++) set_i_arg(&c, k, &si, pi32(k, G1));
    set_i_arg(&c, 7, &si, pu32(70U, G1));
    set_i_arg(&c, 8, &si, pbool(fl, G2));
    set_i_arg(&c, 9, &si, pi32(-9, G1));
    raw_call(&c); CHECK(c.bad == 0 && (i64)c.out_x0 == (fl ? ref_b10_t : ref_b10_f));

    if ((it & 7) == 3) {
      raw_zero(&c); si = 0; c.fn = (u64)stk_t2_bail10;
      set_i_arg(&c, 0, &si, 0);
      for (int k = 1; k < 7; k++) set_i_arg(&c, k, &si, pi32(k, G1));
      set_i_arg(&c, 7, &si, pu32(70U, G1)); set_i_arg(&c, 8, &si, pbool(1, G2)); set_i_arg(&c, 9, &si, pi32(-9, G1));
      raw_call(&c); CHECK(c.bad == 0 && (i64)c.out_x0 == -88);
      CHECK(stk_i32_7(1,2,3,4,5,6,7) == 28);
    }
    if ((it & 7) == 5) {
      raw_zero(&c); si = 0; c.fn = (u64)stk_press_10_t2;
      set_i_arg(&c, 0, &si, 0);
      for (int k = 1; k < 10; k++) set_i_arg(&c, k, &si, pi32(p10v[k], G1));
      raw_call(&c); CHECK(c.bad == 0 && (i64)c.out_x0 == -99);
      CHECK(stk_i32_7(1,2,3,4,5,6,7) == 28);
    }
    if ((it & 63) == 0) miss = w4a3_sf_missing(&need);
  }
  long z[4] = { 0, 0, 0, 0 }; w4a3_sys4(103, 0, (long)z, 0, 0);
  miss = w4a3_sf_missing(&need);
  /* Layer 3: post-signal hardware below-SP memory canary pass below each leaf's live-measured max frame depth. */
  int canary_bad = 0;
  if (!miss && !sf_below_sp_hits) {
    for (int k = 0; k < NSF; k++) if (sf_max_depth[k] > 512ULL || (sf_max_depth[k] & 15ULL) != 0) canary_bad = 1;
    if (!canary_bad) {
      raw_zero(&c); int si = 0; c.fn = (u64)stk_press_10; c.frame_guard = sf_max_depth[0];
      for (int k = 0; k < 10; k++) set_i_arg(&c, k, &si, pi32(p10v[k], G1));
      raw_call(&c); if (c.bad != 0 || (i64)c.out_x0 != ref_p10) canary_bad = 2;
      raw_zero(&c); si = 0; c.fn = (u64)stk_t2_bail10; c.frame_guard = sf_max_depth[1];
      set_i_arg(&c, 0, &si, (u64)buf);
      for (int k = 1; k < 7; k++) set_i_arg(&c, k, &si, pi32(k, G1));
      set_i_arg(&c, 7, &si, pu32(70U, G1)); set_i_arg(&c, 8, &si, pbool(1, G2)); set_i_arg(&c, 9, &si, pi32(-9, G1));
      raw_call(&c); if (c.bad != 0 || (i64)c.out_x0 != ref_b10_t) canary_bad = 3;
      raw_zero(&c); si = 0; c.fn = (u64)stk_press_10_t2; c.frame_guard = sf_max_depth[2];
      set_i_arg(&c, 0, &si, (u64)buf);
      for (int k = 1; k < 10; k++) set_i_arg(&c, k, &si, pi32(p10v[k], G1));
      raw_call(&c); if (c.bad != 0 || (i64)c.out_x0 != ref_p10t) canary_bad = 4;
      /* Negative control: verify hardware below-SP canary catches write-only stur xzr, [sp, #-8]. */
      raw_zero(&c); c.fn = (u64)w4a3_a64_bad_below_sp; c.frame_guard = 0;
      raw_call(&c); if ((c.bad & (1ULL << 21)) == 0) canary_bad = 5;
    }
  }
  int fail = miss || sf_below_sp_hits || canary_bad;
  out(fail ? "W4A3_SIG_FAIL" : "W4A3_SIG_OK"); out(" pcs "); outn((u64)(need - miss)); out("/"); outn((u64)need);
  out(" below_sp "); outn(sf_below_sp_hits); out(" canary "); outn((u64)canary_bad);
  out(" signals "); outn(sf_n); out(" iterations "); outn((u64)it);
  if (sf_below_sp_pc) { out(" bad_pc "); outn(sf_below_sp_pc); }
  for (int k = 0; k < NSF; k++) {
    const unsigned *wd = (const unsigned *)sf_lo[k];
    for (u64 i = 0; i < (sf_hi[k] - sf_lo[k]) / 4; i++)
      if (wd[i] != 0xd503201fu && wd[i] != 0 && !sf_hit[k][i]) { out(" miss "); outn((u64)k); out("+"); outn(i * 4); }
  }
  out("\n");
  return fail ? 1 : 0;
}
#endif

#ifdef FREESTANDING
int main(void) {
  u64 *sp = (u64 *)entry_sp;
  int argc = (int)sp[0];
  const char **argv = (const char **)(sp + 1);
#else
int main(int argc, char **argv) {
#endif
  CHECK(alien_lib_init() == 0);
  u8 buf[8] = { 42, 7, 9, 11, 13, 17, 19, 23 };
  const u64 LIM60 = 1ULL << 60;

  if (argc > 1 && !streq(argv[1], "parity")) {
    if (streq(argv[1], "cs")) return run_cs();
#ifdef FREESTANDING
    if (streq(argv[1], "sig")) return run_sig();
#endif
    if (streq(argv[1], "tag60_fast")) { CHECK(stk_u64_tag7(1,2,3,4,5,6, LIM60 - 1ULL) == (i64)(LIM60 - 1ULL)); say("SC_OK\n", 6); return 0; }
    if (streq(argv[1], "tag60_slow")) { CHECK(stk_u64_tag7(1,2,3,4,5,6, LIM60) == (i64)LIM60); say("SC_OK\n", 6); return 0; }
    if (streq(argv[1], "i32_fast")) { CHECK(stk_i32_7_t2(buf, 1,2,3,4,5, -5) == 52); say("SC_OK\n", 6); return 0; }
    if (streq(argv[1], "i32_bail")) { CHECK(stk_i32_7_t2(0, 1,2,3,4,5, -5) == -77 && alien_last_error() != 0); say("SC_OK\n", 6); return 0; }
    if (streq(argv[1], "bail10_null")) { CHECK(stk_t2_bail10(0, 1,2,3,4,5,6, 700U, 1, -9) == -88 && alien_last_error() != 0); say("SC_OK\n", 6); return 0; }
    return 99;
  }

  /* 1. stk_i64_10: 10 signed i64 args (in-range fast + >2^60 stack guard miss -> slow + BigInt overflow bailout). */
  PAR_FAST(i64, stk_i64_10, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10);
  CHECK(stk_i64_10(1, -2, 3, -4, 5, -6, 7, -8, 9, -10) == -5);
  { FAST_MARK(); i64 r = stk_i64_10(1,2,3,4,5,6, 7, 8, 9, (i64)LIM60); SLOW_CHK();
    CHECK(r == 45L + (i64)LIM60 && alien_last_error() == 0); }
  { FAST_MARK(); i64 r = stk_i64_10(0,0,0,0,0,0, 0, 0, (i64)(LIM60 - 1ULL), 1); SLOW_CHK();
    CHECK(r == (i64)LIM60 && alien_last_error() == 0); }

  /* 2. stk_i32_7: signed 7th i32 (-1, -5, INT32_MIN, INT32_MAX, 0, 1). */
  i32 i32s[] = { -1, -5, -2147483647 - 1, 2147483647, 0, 1, -1234567 };
  for (int k = 0; k < 7; k++) {
    PAR_FAST(i64, stk_i32_7, 10, -20, 30, -40, 50, -60, i32s[k]);
    CHECK(stk_i32_7(10, -20, 30, -40, 50, -60, i32s[k]) == -30L + (i64)i32s[k]);
  }

  /* 3. stk_i32_7_t2: Tier-2 pre-effect bailout preserving negative 7th i32 stack arg. */
  PAR_FAST(i64, stk_i32_7_t2, buf, 1, 2, 3, 4, 5, -5);
  CHECK(stk_i32_7_t2(buf, 1, 2, 3, 4, 5, -2147483647 - 1) == 42L + 15L - 2147483648L);
  { FAST_MARK(); i64 r1 = stk_i32_7_t2(0, 1, 2, 3, 4, 5, -5); SLOW_CHK();
    CHECK(r1 == -77 && alien_last_error() != 0);
    i64 r2 = xa_lf_slow_stk_i32_7_t2(0, 1, 2, 3, 4, 5, -5);
    CHECK(r2 == -77 && alien_last_error() != 0);
    CHECK(stk_i32_7(1,2,3,4,5,6, -1) == 20 && alien_last_error() == 0);
    PAR_FAST(i64, stk_i32_7_t2, buf, 1, 2, 3, 4, 5, -1); }

  /* 4. stk_u64_tag7 (`tagged-60-unsigned` stack arm: 2^60 - 1 fast, 2^60 slow!). */
  PAR_FAST(i64, stk_u64_tag7, 1, 2, 3, 4, 5, 6, 99ULL);
  CHECK(stk_u64_tag7(1, 2, 3, 4, 5, 6, 99ULL) == 120);
  PAR_FAST(i64, stk_u64_tag7, 1, 2, 3, 4, 5, 6, LIM60 - 1ULL);
  { FAST_MARK(); i64 r = stk_u64_tag7(1, 2, 3, 4, 5, 6, LIM60); SLOW_CHK();
    CHECK(r == (i64)LIM60 && alien_last_error() == 0); }

  /* 5. stk_u64_raw7 (`raw-u64-mod` stack arm: full 64-bit values ALL fast!). */
  u64 u64s[] = { 0ULL, 1ULL, LIM60 - 1ULL, LIM60, (1ULL << 63) - 1ULL, 1ULL << 63, ~0ULL };
  for (int k = 0; k < 7; k++) PAR_FAST(u64, stk_u64_raw7, 1, 2, 3, 4, 5, 6, u64s[k]);

  /* 6. stk_f64_sum8 and stk_f64_10 (special IEEE-754 values + bit-exact NaN payload parity). */
  PAR_FAST_D(stk_f64_sum8, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0);
  CHECK(stk_f64_sum8(1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0) == 36.0);
  PAR_FAST_D(stk_f64_10, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0);
  CHECK(stk_f64_10(1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0) == 55.0);
  PAR_FAST_D(stk_f64_10, u2d(0x8000000000000000ULL), -0.0, 0.0, -0.0, 0.0, -0.0, 0.0, -0.0, u2d(1ULL), u2d(1ULL));
  PAR_FAST_D(stk_f64_10, 1.5, -2.5, 3.25, -4.75, 5.5, -6.5, 7.125, -8.875, u2d(0x7ff8000000001234ULL), 9.0);

  /* 7. stk_apple_pack: bool (0, 1, noncanonical 0x02, 0xff) + signed i32 stack args. */
  u8 bs[] = { 0, 1, 2, 0xff };
  for (int bi = 0; bi < 4; bi++)
    for (int ki = 0; ki < 4; ki++)
      PAR_FAST(i64, stk_apple_pack, 1, 2, 3, 4, 5, 6, 7, 8, bs[bi], i32s[ki]);

  /* 8. stk_mixed_10: mixed GPR/FPR/c-ptr/u32/bool/f64 stack slots. */
  PAR_FAST_D(stk_mixed_10, buf, 10, 1.5, -3, 2.25, 4, 5, 4000000000U, 1, 0.5);
  PAR_FAST_D(stk_mixed_10, buf, 10, 1.5, -3, 2.25, 4, 5, 4000000000U, 0, 100.25);
  PAR_FAST_D(stk_mixed_10, 0, 10, 1.5, -3, 2.25, 4, 5, 4000000000U, 1, 0.5);

  /* 9. stk_t2_bail10: 10-arg Tier-2 fast + NULL bailout + recovery. */
  PAR_FAST(i64, stk_t2_bail10, buf, 1, 2, 3, 4, 5, 6, 3000000000U, 2, -9);
  PAR_FAST(i64, stk_t2_bail10, buf, 1, 2, 3, 4, 5, 6, 3000000000U, 0, -9);
  { FAST_MARK(); i64 r = stk_t2_bail10(0, 1, 2, 3, 4, 5, 6, 3000000000U, 1, -9); SLOW_CHK();
    CHECK(r == -88 && alien_last_error() != 0);
    CHECK(stk_i32_7(1,2,3,4,5,6, 7) == 28 && alien_last_error() == 0);
    PAR_FAST(i64, stk_t2_bail10, buf, 1, 2, 3, 4, 5, 6, 10U, 0xff, -2); }

  /* 10. stk_press_10 & stk_press_10_t2 (<cs>-using high-pressure 10-arg stack leaves). */
  PAR_FAST(i64, stk_press_10, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10);
  PAR_FAST(i64, stk_press_10_t2, buf, -2, 3, -4, 5, -6, 7, -8, 9, -10);
  { FAST_MARK(); i64 r = stk_press_10_t2(0, -2, 3, -4, 5, -6, 7, -8, 9, -10); SLOW_CHK();
    CHECK(r == -99 && alien_last_error() != 0);
    CHECK(stk_i32_7(1,2,3,4,5,6, 7) == 28 && alien_last_error() == 0);
    PAR_FAST(i64, stk_press_10_t2, buf, 11, -12, 13, -14, 15, -16, 17, -18, 19); }

  /* 11. stk_neg_11: 11-arg declined control still computes exact sum. */
  CHECK(stk_neg_11(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11) == 66 && alien_last_error() == 0);

  say("W4A3_OK\n", 8);
  return 0;
}
