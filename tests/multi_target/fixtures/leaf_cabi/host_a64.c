/* tests/multi_target/fixtures/leaf_cabi/host_a64.c -- Wave 4A-1 Part C freestanding AArch64 Linux host under
 * qemu-aarch64 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.2). Linked with pc.aln built for aarch64-linux (every
 * selected export's xa_lf_slow_<c-sym> globalized) and cs_a64.S. Usage: host <group>: parity (Tests #1, #3 with the
 * TBI-tagged dereferencing arm, #4, #6, #8, #9, #15b against the forced-slow calls), cs (Test #11: x19..x28 and
 * d8..d15 across framed leaves, bailouts, and slow calls), sig (Test #11 per-PC signal probe, run under
 * qemu-aarch64 -one-insn-per-tb), or a single-call scenario for the exec-trace counters (null_rd, hi56, tbi_rd,
 * fast_rd, lazy1, lazy2). Prints "<GROUP>_OK". */
typedef long i64; typedef unsigned long u64; typedef unsigned char u8; typedef int i32; typedef unsigned u32;
u64 entry_sp; static void *tls;
__asm__(".text\n.global _start\n_start:\n mov x0,sp\n adrp x1,entry_sp\n str x0,[x1,:lo12:entry_sp]\n bl main\n mov x8,#94\n svc #0\n");
u64 pthread_self(void) { return 1; }
int pthread_getattr_np(u64 t, void *a) { return 0; }
int pthread_attr_getstack(void *a, void **b, u64 *n) { *n = 4ul << 20; *b = (void *)((entry_sp & ~4095ul) - *n); return 0; }
int pthread_attr_destroy(void *a) { return 0; }
int pthread_key_create(unsigned *k, void (*d)(void *)) { *k = 0; return 0; }
int pthread_key_delete(unsigned k) { tls = 0; return 0; }
void *pthread_getspecific(unsigned k) { return tls; }
int pthread_setspecific(unsigned k, const void *p) { tls = (void *)p; return 0; }
int pthread_join(u64 t, void **r) { if (r) *r = 0; return 0; }
int alien_lib_init(void); const char *alien_last_error(void);
#define D1(R, n, A) R n(A); R xa_lf_slow_##n(A);
#define D2(R, n, A, B) R n(A, B); R xa_lf_slow_##n(A, B);
D1(i64, rd_u8, void *) D2(i64, wr_i32, void *, i64) D2(u64, padd, u64, i64) D2(i64, rd_off, u64, i64) D2(i64, wr_u8, void *, i64)
D2(u64, u64_mix, u64, u64) D2(u64, mix_i, i64, i64) D2(i64, div_scalar, i32, i32) D2(u64, udiv, u64, u64) D2(i64, div_g, i32, i32)
D2(i64, add_ovf, i64, i64) D2(i64, mul_ovf, i64, i64) D1(_Bool, bool_id, _Bool) D1(u64, u64_inc, void *) D1(u64, u64_inc_g, void *)
i64 press(i32, i32, i32, i32); double f64_wide(double, double, double, double); i64 p2_ne_neg1_branch(void *, i32);
extern i64 cs_probe4(void *fn, i64 a, i64 b, i64 c, i64 d); extern double cs_probe_f(void *fn, double a, double b, double c, double d); extern int cs_bad;
static u64 slen(const char *s) { u64 n = 0; while (s[n]) n++; return n; }
static void out(const char *s) { register u64 x0 __asm__("x0") = 1, x1 __asm__("x1") = (u64)s, x2 __asm__("x2") = slen(s), x8 __asm__("x8") = 64; __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x8) : "memory"); }
static int seq(const char *a, const char *b) { if (!a || !b) return a == b; while (*a && *a == *b) { a++; b++; } return *a == *b; }
static int has(const char *h, const char *n) { if (!h) return 0; for (; *h; h++) { const char *a = h, *b = n; while (*a && *b && *a == *b) { a++; b++; } if (!*b) return 1; } return !*n; }
static char ema[256];
static int snap(void) { const char *e = alien_last_error(); if (!e) return 0; u64 i = 0; for (; e[i] && i < 255; i++) ema[i] = e[i]; ema[i] = 0; return 1; }
#define FAIL(m) do { out("FAIL: "); out(m); out("\n"); return __LINE__; } while (0)
#define CHECK(x) do { if (!(x)) FAIL(#x); } while (0)
#define PAR(T, call, ...) do { T a_ = call(__VA_ARGS__); int ha_ = snap(); T b_ = xa_lf_slow_##call(__VA_ARGS__); const char *eb_ = alien_last_error(); \
    if (a_ != b_ || ha_ != (eb_ != 0) || (ha_ && !seq(ema, eb_))) FAIL(#call "(" #__VA_ARGS__ ") fast != slow"); } while (0)
#define EXPECT(T, v, sub, call) do { T r_ = (call); const char *e_ = alien_last_error(); if (r_ != (T)(v) || (sub ? !has(e_, sub) : e_ != 0)) FAIL(#call); } while (0)
static u64 rotl(u64 x, int k) { return (x << k) | (x >> (64 - k)); }
static int parity(void) {
  static u8 buf[64] __attribute__((aligned(16))); for (int i = 0; i < 64; i++) buf[i] = (u8)(i * 7 + 3); u64 B = (u64)buf;
  CHECK(alien_lib_init() == 0);
  EXPECT(i64, -9, "null pointer", rd_u8(0)); EXPECT(i64, -9, "null pointer", wr_i32(0, 1)); PAR(i64, rd_u8, 0); PAR(i64, rd_u8, buf);
  out("T1_OK\n");
  EXPECT(i64, -1, "null pointer", p2_ne_neg1_branch(0, 0)); EXPECT(i64, buf[0], 0, p2_ne_neg1_branch(buf, 0)); EXPECT(i64, 0, 0, p2_ne_neg1_branch(buf, 1));
  out("NE1_OK\n");
  u64 hi[] = { 1ul << 56, 0x8000000000000000ul, ~0ul, (0x2aul << 56) | B };
  for (int i = 0; i < 4; i++) { PAR(u64, padd, hi[i], 0); PAR(u64, padd, hi[i], 1); }
  PAR(i64, rd_u8, (void *)((0x2aul << 56) | B)); PAR(i64, rd_off, (0x2aul << 56) | B, 4);
  out("T3_OK\n");
  EXPECT(i64, -9, "overflow", rd_off(16, -32)); EXPECT(i64, -9, "null pointer", rd_off(16, -16)); EXPECT(u64, 0, 0, padd(16, -16));
  EXPECT(i64, buf[4], 0, rd_off(B + 8, -4)); PAR(i64, rd_off, 0xfffffffffffffff0ul, 32); PAR(u64, padd, (1ul << 56) - 1, (1l << 60) - 1);
  out("T4_OK\n");
  { u8 b = 5; EXPECT(i64, -9, "out of range", wr_u8(&b, -1)); EXPECT(i64, -9, "out of range", wr_u8(&b, 256)); PAR(i64, wr_u8, &b, 256); CHECK(b == 5);
    i32 w = 5; EXPECT(i64, -9, "out of range", wr_i32(&w, -2147483649l)); EXPECT(i64, -9, "out of range", wr_i32(&w, 4294967296l)); CHECK(w == 5); }
  out("T6_OK\n");
  { u64 vs[] = { 0, 1, (1ul << 60) - 1, 1ul << 60, 0x7ffffffffffffffful, 0x8000000000000000ul, ~0ul };
    for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) { PAR(u64, u64_mix, vs[i], vs[j]); PAR(u64, mix_i, (i64)vs[i], (i64)vs[j]);
      CHECK(u64_mix(vs[i], vs[j]) == rotl(vs[i] + vs[j], 13) * 11400714819323198485ul); } }
  out("T8_OK\n");
  EXPECT(i64, -9, "Division by zero", div_scalar(7, 0)); EXPECT(i64, -3, 0, div_scalar(-7, 3)); EXPECT(u64, 0x100000000ul, 0, udiv(0x100000000ul, 1));
  EXPECT(u64, 0xdeadbeeful, 0, udiv(0xdeadbeefcafebabeul, 0x100000000ul)); EXPECT(u64, 9, "Division by zero", udiv(5, 0)); EXPECT(i64, -1, 0, div_g(5, 0));
  PAR(i64, div_scalar, 7, 0); PAR(u64, udiv, 5, 0); EXPECT(i64, 1l << 60, 0, add_ovf((1l << 60) - 1, 1)); PAR(i64, add_ovf, 1l << 62, 1l << 62); PAR(i64, mul_ovf, 1l << 32, 1l << 32);
  out("T9_OK\n");
  { typedef u8 (*bfn)(u64); bfn f = (bfn)(void *)bool_id, s = (bfn)(void *)xa_lf_slow_bool_id; u64 in[] = { 0, 1, 0xdeadbeef00000002ul, 0x12345600000000fful };
    for (int i = 0; i < 4; i++) { u8 a = f(in[i]), b = s(in[i]); CHECK(a == b && a <= 1); } }
  { static i64 vs[] = { 0, 1, -2, (1l << 60) - 1, 1l << 60, -(1l << 60) - 1, 0x7fffffffffffffffl, (i64)0x8000000000000000ul, -1 };
    for (int i = 0; i < 9; i++) {
      EXPECT(u64, (u64)vs[i] + 1, 0, u64_inc(&vs[i])); PAR(u64, u64_inc, &vs[i]); EXPECT(u64, (u64)vs[i] + 1, 0, u64_inc_g(&vs[i])); PAR(u64, u64_inc_g, &vs[i]); }
    EXPECT(u64, 9, "null pointer", u64_inc(0)); PAR(u64, u64_inc, 0); EXPECT(u64, 0, 0, u64_inc_g(0)); PAR(u64, u64_inc_g, 0); }
  out("T15B_OK\nPARITY_OK\n");
  return 0;
}
static int cs(void) {
  CHECK(alien_lib_init() == 0);
  for (int t = 0; t < 2000; t++) {
    CHECK(cs_probe4((void *)press, t * 77, -t, t ^ 12345, 7) == press(t * 77, -t, t ^ 12345, 7) && !cs_bad);
    double r = cs_probe_f((void *)f64_wide, t / 3.0, -1.5, t * 0.25, 9.0), q = f64_wide(t / 3.0, -1.5, t * 0.25, 9.0);
    CHECK(r == q && !cs_bad);
  }
  CHECK(cs_probe4((void *)add_ovf, (1l << 60) - 1, 1, 0, 0) == (1l << 60) && !cs_bad);
  CHECK(cs_probe4((void *)wr_i32, 0, 5, 0, 0) == -9 && !cs_bad);
  CHECK(cs_probe4((void *)div_scalar, 7, 0, 0, 0) == -9 && !cs_bad);
  out("CS_OK\n");
  return 0;
}
/* Test #11 per-PC signal probe: a SIGALRM itimer (20 us) interrupts the framed Tier-2 leaves rd_u8, wr_i32, and
 * div_scalar (fast arms and every bailout) under qemu-aarch64 -one-insn-per-tb, which delivers a pending signal at any
 * instruction boundary, until every instruction of each fast range [xa_lf_fast_, xa_lf_slow_) has been interrupted at
 * least once. The signal frame lands directly below the interrupted sp, so a leaf that kept live data below sp, or a
 * prologue / epilogue that stored before allocating, corrupts a result or a callee-saved register (checked on every
 * call through cs_probe4). */
void xa_lf_fast_rd_u8(void), xa_lf_fast_wr_i32(void), xa_lf_fast_div_scalar(void), sf_restorer(void);
__asm__(".text\n.global sf_restorer\nsf_restorer:\n mov x8,#139\n svc #0\n");
#define NSF 3
static u64 sf_lo[NSF], sf_hi[NSF]; static volatile u8 sf_hit[NSF][64]; static volatile u64 sf_n;
static void sf_handler(int s, void *si, void *uc) {
  u64 pc = *(u64 *)((char *)uc + 440); sf_n++; (void)s; (void)si;
  for (int k = 0; k < NSF; k++) if (pc >= sf_lo[k] && pc < sf_hi[k]) sf_hit[k][(pc - sf_lo[k]) >> 2] = 1;
}
static long sys3(long n, long a, long b, long c, long d) {
  register long x8 __asm__("x8") = n, x0 __asm__("x0") = a, x1 __asm__("x1") = b, x2 __asm__("x2") = c, x3 __asm__("x3") = d;
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x8) : "memory"); return x0;
}
static int sf_missing(int *need) {
  int m = 0; *need = 0;
  for (int k = 0; k < NSF; k++) { const unsigned *w = (const unsigned *)sf_lo[k];
    for (u64 i = 0; i < (sf_hi[k] - sf_lo[k]) / 4; i++) if (w[i] != 0xd503201fu && w[i] != 0) { (*need)++; if (!sf_hit[k][i]) m++; } }
  return m;
}
static void outn(u64 v) { char b[24]; int i = 23; b[i] = 0; do { b[--i] = (char)('0' + v % 10); v /= 10; } while (v); out(b + i); }
static int sig(void) {
  static u8 buf[8] = { 42 }; i32 w = 0; int need = 0, miss = 1; long it = 0;
  CHECK(alien_lib_init() == 0);
  sf_lo[0] = (u64)xa_lf_fast_rd_u8; sf_hi[0] = (u64)(void *)xa_lf_slow_rd_u8; sf_lo[1] = (u64)xa_lf_fast_wr_i32; sf_hi[1] = (u64)(void *)xa_lf_slow_wr_i32;
  sf_lo[2] = (u64)xa_lf_fast_div_scalar; sf_hi[2] = (u64)(void *)xa_lf_slow_div_scalar;
  for (int k = 0; k < NSF; k++) CHECK(sf_hi[k] > sf_lo[k] && sf_hi[k] - sf_lo[k] <= 256);
  struct { void *h; u64 flags; void *restorer; u64 mask; } act = { (void *)sf_handler, 0x4ul | 0x04000000ul | 0x10000000ul, (void *)sf_restorer, 0 };
  CHECK(sys3(134, 14, (long)&act, 0, 8) == 0);
  long itv[4] = { 0, 20, 0, 20 }; CHECK(sys3(103, 0, (long)itv, 0, 0) == 0);
  for (; it < 400000 && miss; it++) {
    CHECK(cs_probe4((void *)rd_u8, (i64)buf, 0, 0, 0) == 42 && !cs_bad);
    CHECK(cs_probe4((void *)wr_i32, (i64)&w, it, 0, 0) == 1 && w == it && !cs_bad);
    CHECK(cs_probe4((void *)div_scalar, it + 7, 3, 0, 0) == (it + 7) / 3 && !cs_bad);
    if ((it & 7) == 0) CHECK(cs_probe4((void *)wr_i32, (i64)&w, 1l << 40, 0, 0) == -9 && w == it && !cs_bad);
    if ((it & 7) == 3) CHECK(cs_probe4((void *)div_scalar, 7, 0, 0, 0) == -9 && !cs_bad);
    if ((it & 7) == 5) CHECK(cs_probe4((void *)rd_u8, 0, 0, 0, 0) == -9 && !cs_bad);
    if ((it & 63) == 0) miss = sf_missing(&need);
  }
  long z[4] = { 0, 0, 0, 0 }; sys3(103, 0, (long)z, 0, 0);
  miss = sf_missing(&need);
  out(miss ? "SIG_FAIL" : "SIG_OK"); out(" pcs "); outn((u64)(need - miss)); out("/"); outn((u64)need); out(" signals "); outn(sf_n); out(" iterations "); outn((u64)it);
  for (int k = 0; k < NSF; k++) { const unsigned *wd = (const unsigned *)sf_lo[k];
    for (u64 i = 0; i < (sf_hi[k] - sf_lo[k]) / 4; i++) if (wd[i] != 0xd503201fu && wd[i] != 0 && !sf_hit[k][i]) { out(" miss "); outn((u64)k); out("+"); outn(i * 4); } }
  out("\n");
  return miss ? 1 : 0;
}
int main(void) {
  u64 *sp = (u64 *)entry_sp; const char *g = sp[0] > 1 ? (const char *)sp[2] : "parity";
  static u8 buf[8] = { 42 };
  if (seq(g, "parity")) return parity();
  if (seq(g, "cs")) return cs();
  if (seq(g, "sig")) return sig();
  if (seq(g, "null_rd")) { CHECK(alien_lib_init() == 0); EXPECT(i64, -9, "null pointer", rd_u8(0)); out("SC_OK\n"); return 0; }
  if (seq(g, "hi56")) { CHECK(alien_lib_init() == 0); EXPECT(u64, 1ul << 56, 0, padd(1ul << 56, 0)); out("SC_OK\n"); return 0; }
  if (seq(g, "tbi_rd")) { CHECK(alien_lib_init() == 0); i64 r = rd_u8((void *)((0x2aul << 56) | (u64)buf)); (void)r; out("SC_OK\n"); return 0; }
  if (seq(g, "fast_rd")) { CHECK(alien_lib_init() == 0); EXPECT(i64, 42, 0, rd_u8(buf)); out("SC_OK\n"); return 0; }
  if (seq(g, "lazy1")) { EXPECT(i64, 42, 0, rd_u8(buf)); out("SC_OK\n"); return 0; }
  if (seq(g, "lazy2")) { EXPECT(i64, 42, 0, rd_u8(buf)); EXPECT(i64, 42, 0, rd_u8(buf)); out("SC_OK\n"); return 0; }
  FAIL("unknown group");
}
