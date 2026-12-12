/* tests/multi_target/fixtures/leaf_cabi/host_x64.c -- Wave 4A-1 Part C live host for x86-64 SysV and Android
 * (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.2). Linked against pc.aln built for the target, with every selected
 * export's xa_lf_slow_<c-sym> globalized so the host can make a direct forced-slow call. Usage: host <group>, one of
 * parity (Tests #1, #3, #4, #6, #7c, #8, #9, #15b, #15c: every selected call equals the forced-slow call in result,
 * memory effect, and alien_last_error), cs (Test #11 callee-saved stress), and the single-call scenarios used by
 * the debug-counter and gdb arms (null_rd, null_wr, hi56, add_ovf, add_ok, cs_add_ovf, cs_add_ok, fast_rd, lazy1, lazy2) and the Test #14
 * lifecycle arms (fail, busy, stop). Prints "<GROUP>_OK" on success. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <sys/resource.h>

int alien_lib_init(void);
int alien_lib_shutdown(void);
int alien_lib_thread_detach(void);
const char *alien_last_error(void);
extern int64_t rt_lib_init_state;

#define DECL1(R, n, A) R n(A); R xa_lf_slow_##n(A);
#define DECL2(R, n, A, B) R n(A, B); R xa_lf_slow_##n(A, B);
#define DECL3(R, n, A, B, C) R n(A, B, C); R xa_lf_slow_##n(A, B, C);
DECL1(int64_t, rd_u8, void *)
DECL2(int64_t, wr_i32, void *, int64_t)
DECL2(uint64_t, padd, uint64_t, int64_t)
DECL2(int64_t, rd_off, uint64_t, int64_t)
DECL3(int64_t, wr_off, uint64_t, int64_t, int64_t)
DECL1(int64_t, rd_i64, void *)
DECL1(uint64_t, rd_u64be, void *)
DECL2(int64_t, wr_u8, void *, int64_t)
DECL1(uint32_t, ret_u32, int64_t)
DECL1(int32_t, ret_i32, int64_t)
DECL1(int64_t, id_u32, uint32_t)
DECL2(uint64_t, mix_i, int64_t, int64_t)
DECL2(uint64_t, u64_mix, uint64_t, uint64_t)
DECL2(int64_t, div_scalar, int32_t, int32_t)
DECL2(uint64_t, udiv, uint64_t, uint64_t)
DECL2(uint64_t, urem, uint64_t, uint64_t)
DECL2(int64_t, div_g, int32_t, int32_t)
DECL2(int64_t, add_ovf, int64_t, int64_t)
DECL2(int64_t, sub_ovf, int64_t, int64_t)
DECL2(int64_t, mul_ovf, int64_t, int64_t)
DECL1(_Bool, bool_id, _Bool)
DECL1(uint64_t, u64_inc, void *)
DECL1(uint64_t, u64_inc_g, void *)
int64_t press(int32_t, int32_t, int32_t, int32_t);
double f64_wide(double, double, double, double);
int64_t rd_big(void *), rd_i64fx(void *), rd_u64be_i(void *), wr_rd(void *, void *), rd_wr(void *, void *, int64_t), hot_rt(uint64_t);
uint64_t udiv_mem(void *, uint64_t);
int64_t p2_ne_neg1_branch(void *, int32_t);

extern int64_t cs_probe4(void *fn, int64_t a, int64_t b, int64_t c, int64_t d);
extern double cs_probe_f(void *fn, double a, double b, double c, double d);
extern int cs_bad;

#define FAIL(...) do { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); return 1; } while (0)
#define CHECK(x) do { if (!(x)) FAIL("%s", #x); } while (0)

static char ema[512];
static int err_snap(void) { const char *e = alien_last_error(); if (!e) { ema[0] = 0; return 0; } snprintf(ema, sizeof ema, "%s", e); return 1; }
static int err_same(int ha) { const char *e = alien_last_error(); return ha ? (e && !strcmp(e, ema)) : !e; }
static int err_has(const char *sub) { const char *e = alien_last_error(); return sub ? (e && strstr(e, sub)) : !e; }

/* Fast (through c-sym) and forced-slow calls agree on the value and on alien_last_error. */
#define PAR(T, call, ...) do { T _a = call(__VA_ARGS__); int _ha = err_snap(); T _b = xa_lf_slow_##call(__VA_ARGS__); \
    if (_a != _b || !err_same(_ha)) FAIL("%s(%s): fast %llx err %s, slow %llx", #call, #__VA_ARGS__, (unsigned long long)_a, _ha ? ema : "-", (unsigned long long)_b); } while (0)
/* A call returns v and either no error (sub NULL) or an error containing sub. */
#define EXPECT(T, v, sub, call) do { T _r = (call); if (_r != (T)(v) || !err_has(sub)) FAIL("%s = %llx (error %s)", #call, (unsigned long long)_r, alien_last_error() ? alien_last_error() : "-"); } while (0)

static uint64_t rotl(uint64_t x, int k) { return (x << k) | (x >> (64 - k)); }
static uint64_t mixref(uint64_t a, uint64_t b) { return rotl(a + b, 13) * 11400714819323198485ULL; }
static void be64(unsigned char *p, uint64_t v) { for (int i = 0; i < 8; i++) p[i] = (unsigned char)(v >> (56 - 8 * i)); }

static int parity(void) {
  static unsigned char buf[64] __attribute__((aligned(16)));
  for (int i = 0; i < 64; i++) buf[i] = (unsigned char)(i * 7 + 3);
  uint64_t B = (uint64_t)(uintptr_t)buf;
  CHECK(alien_lib_init() == 0);
  /* Test #1: NULL c-ptr without a user guard traps "FFI: null pointer" (Tier-2 bailout), positive reads stay fast. */
  EXPECT(int64_t, -9, "null pointer", rd_u8(0)); EXPECT(int64_t, -9, "null pointer", wr_i32(0, 1));
  EXPECT(int64_t, buf[0], NULL, rd_u8(buf)); PAR(int64_t, rd_u8, 0); PAR(int64_t, rd_u8, buf);
  { int32_t w1 = 0, w2 = 0; CHECK(wr_i32(&w1, 77) == 1 && xa_lf_slow_wr_i32(&w2, 77) == 1 && w1 == 77 && w2 == 77); }
  EXPECT(int64_t, buf[0], NULL, rd_big(buf));
  puts("T1_OK");
  /* Neon R1 CRITICAL-1: x != (k - 1) against a computed -1 keeps the NULL check: a trap, never SIGSEGV. */
  EXPECT(int64_t, -1, "null pointer", p2_ne_neg1_branch(0, 0)); EXPECT(int64_t, buf[0], NULL, p2_ne_neg1_branch(buf, 0));
  EXPECT(int64_t, 0, NULL, p2_ne_neg1_branch(buf, 1)); EXPECT(int64_t, -1, "null pointer", p2_ne_neg1_branch(0, 0));
  puts("NE1_OK");
  /* Test #3: high-bit / tagged pointers fail the 56-bit entry check and route unmodified to the slow path. */
  uint64_t hi[] = { 1ULL << 56, 0x8000000000000000ULL, 0xffffffffffffffffULL, (0x2aULL << 56) | B, (1ULL << 56) - 1 };
  for (int i = 0; i < 5; i++) { PAR(uint64_t, padd, hi[i], 0); PAR(uint64_t, padd, hi[i], 1); PAR(uint64_t, padd, hi[i], -1); }
  EXPECT(uint64_t, 1ULL << 56, NULL, padd(1ULL << 56, 0)); EXPECT(uint64_t, 0x8000000000000000ULL, NULL, padd(0x8000000000000000ULL, 0));
  EXPECT(uint64_t, 9, "overflow", padd(0xffffffffffffffffULL, 1));
  puts("T3_OK");
  /* Test #4: exact pointer + offset arithmetic and interval boundaries. */
  EXPECT(int64_t, -9, "overflow", rd_off(16, -32)); PAR(int64_t, rd_off, 16, -32);
  EXPECT(int64_t, -9, "null pointer", rd_off(16, -16)); PAR(int64_t, rd_off, 16, -16);
  EXPECT(uint64_t, 0, NULL, padd(16, -16));
  EXPECT(int64_t, -9, "overflow", rd_off(0xfffffffffffffff0ULL, 32)); PAR(int64_t, rd_off, 0xfffffffffffffff0ULL, 32);
  EXPECT(uint64_t, (1ULL << 56) - 1 + (1ULL << 60) - 1, NULL, padd((1ULL << 56) - 1, (1LL << 60) - 1)); PAR(uint64_t, padd, (1ULL << 56) - 1, (1LL << 60) - 1);
  EXPECT(int64_t, buf[4], NULL, rd_off(B + 8, -4)); PAR(int64_t, rd_off, B + 8, -4);
  { static unsigned char w1[16], w2[16]; CHECK(wr_off((uint64_t)(uintptr_t)w1 + 8, -4, 77) == 1 && xa_lf_slow_wr_off((uint64_t)(uintptr_t)w2 + 8, -4, 77) == 1 && w1[4] == 77 && !memcmp(w1, w2, 16)); }
  { static int64_t big = 1LL << 60; EXPECT(int64_t, -9, "out of range", rd_i64fx(&big)); }
  { static int64_t pats[] = { 1LL << 60, 0x7fffffffffffffffLL, (int64_t)0x8000000000000000ULL, -1 };
    for (int i = 0; i < 4; i++) { PAR(int64_t, rd_i64, &pats[i]); unsigned char b8[8]; be64(b8, (uint64_t)pats[i]); PAR(uint64_t, rd_u64be, b8); }
    CHECK(rd_i64(&pats[1]) == 0x7fffffffffffffffLL && rd_i64(&pats[3]) == -1); }
  puts("T4_OK");
  /* Test #6: out-of-range write values bail cleanly and trap "FFI: integer out of range". */
  { unsigned char b1 = 5, b2 = 5; int32_t w1 = 5, w2 = 5;
    EXPECT(int64_t, -9, "out of range", wr_u8(&b1, -1)); EXPECT(int64_t, -9, "out of range", wr_u8(&b1, 256));
    EXPECT(int64_t, -9, "out of range", wr_i32(&w1, -2147483649LL)); EXPECT(int64_t, -9, "out of range", wr_i32(&w1, 4294967296LL));
    PAR(int64_t, wr_u8, &b2, -1); PAR(int64_t, wr_u8, &b2, 256); PAR(int64_t, wr_i32, &w2, -2147483649LL); PAR(int64_t, wr_i32, &w2, 4294967296LL);
    CHECK(b1 == 5 && w1 == 5 && b2 == 5 && w2 == 5);
    EXPECT(int64_t, 1, NULL, wr_u8(&b1, 255)); EXPECT(int64_t, 1, NULL, wr_i32(&w1, -2147483648LL)); CHECK(b1 == 255 && w1 == -2147483647 - 1); }
  puts("T6_OK");
  /* Test #7c: raw boundaries and 32-bit boundaries against the general trampoline. */
  { unsigned char b8[8]; be64(b8, 0x8000000000000000ULL);
    EXPECT(uint64_t, 0x8000000000000000ULL, NULL, rd_u64be(b8)); EXPECT(int64_t, -9, "", rd_u64be_i(b8));
    int64_t xs[] = { -2147483649LL, -2147483648LL, 2147483647LL, 2147483648LL, 4294967295LL, 4294967296LL, 0, -1 };
    for (int i = 0; i < 8; i++) { PAR(uint32_t, ret_u32, xs[i]); PAR(int32_t, ret_i32, xs[i]); }
    EXPECT(uint32_t, 4294967295u, NULL, ret_u32(4294967295LL)); EXPECT(uint32_t, 9, "", ret_u32(4294967296LL));
    EXPECT(int32_t, -2147483647 - 1, NULL, ret_i32(-2147483648LL)); EXPECT(int32_t, -9, "", ret_i32(-2147483649LL));
    uint32_t us[] = { 0, 1, 2147483647u, 2147483648u, 4294967295u };
    for (int i = 0; i < 5; i++) { PAR(int64_t, id_u32, us[i]); CHECK(id_u32(us[i]) == (int64_t)us[i]); } }
  puts("T7_OK");
  /* Test #8: full-range raw-u64-mod parity (C u64) and the bit-equal C i64 patterns. */
  { uint64_t vs[] = { 0, 1, (1ULL << 60) - 1, 1ULL << 60, 0x7fffffffffffffffULL, 0x8000000000000000ULL, 0xffffffffffffffffULL };
    for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) {
      PAR(uint64_t, u64_mix, vs[i], vs[j]); EXPECT(uint64_t, mixref(vs[i], vs[j]), NULL, u64_mix(vs[i], vs[j]));
      PAR(uint64_t, mix_i, (int64_t)vs[i], (int64_t)vs[j]); EXPECT(uint64_t, mixref(vs[i], vs[j]), NULL, mix_i((int64_t)vs[i], (int64_t)vs[j])); } }
  puts("T8_OK");
  /* Test #9: division and overflow edge cases. */
  EXPECT(int64_t, -9, "Division by zero", div_scalar(7, 0)); PAR(int64_t, div_scalar, 7, 0);
  EXPECT(int64_t, -3, NULL, div_scalar(-7, 3)); EXPECT(int64_t, 2147483648LL, NULL, div_scalar(-2147483647 - 1, -1));
  EXPECT(uint64_t, 0x100000000ULL, NULL, udiv(0x100000000ULL, 1)); EXPECT(uint64_t, 0xdeadbeefULL, NULL, udiv(0xdeadbeefcafebabeULL, 0x100000000ULL));
  EXPECT(uint64_t, 9, "Division by zero", udiv(5, 0)); PAR(uint64_t, udiv, 5, 0); PAR(uint64_t, udiv, 0xffffffffffffffffULL, 3);
  EXPECT(uint64_t, 1, NULL, urem(10, 3)); EXPECT(uint64_t, 9, "Division by zero", urem(5, 0)); PAR(uint64_t, urem, 5, 0);
  EXPECT(int64_t, -1, NULL, div_g(5, 0)); EXPECT(int64_t, -4, NULL, div_g(-7, 2)); PAR(int64_t, div_g, 5, 0); PAR(int64_t, div_g, -2147483647 - 1, -1);
  { static unsigned char z = 0; EXPECT(uint64_t, 9, "Division by zero", udiv_mem(&z, 5)); }
  EXPECT(int64_t, 1LL << 60, NULL, add_ovf((1LL << 60) - 1, 1)); EXPECT(int64_t, -9, "", add_ovf(1LL << 62, 1LL << 62));
  PAR(int64_t, add_ovf, (1LL << 60) - 1, 1); PAR(int64_t, add_ovf, 1LL << 62, 1LL << 62); PAR(int64_t, add_ovf, -(1LL << 60), -1);
  EXPECT(int64_t, -(1LL << 62) - 1, NULL, sub_ovf(-(1LL << 62), 1)); PAR(int64_t, sub_ovf, (int64_t)0x8000000000000000ULL, 1);
  EXPECT(int64_t, 1LL << 62, NULL, mul_ovf(1LL << 31, 1LL << 31)); EXPECT(int64_t, -9, "", mul_ovf(1LL << 32, 1LL << 32)); PAR(int64_t, mul_ovf, 1LL << 32, 1LL << 32);
  puts("T9_OK");
  /* Test #15b: bool identity, the noncanonical bytes through a uint8_t-typed call with garbage upper bits. */
  { typedef uint8_t (*bfn)(uint64_t); bfn f = (bfn)(void *)bool_id, s = (bfn)(void *)xa_lf_slow_bool_id;
    uint64_t in[] = { 0, 1, 0xdeadbeef00000002ULL, 0x12345600000000ffULL, 0xffffffffffffff00ULL };
    for (int i = 0; i < 5; i++) { uint8_t a = f(in[i]), b = s(in[i]); if (a != b || a > 1) FAIL("bool_id(%llx) fast %u slow %u", (unsigned long long)in[i], a, b); } }
  /* Test #15b: (u64+ (ffi-read-i64 p 0) 1) -> u64 through the R4 diamond on the collapsed word, unguarded (Tier 2, NULL
   * bails to the slow trap) and under (> p 0) (Tier 1, NULL returns 0), over 61-bit, wide, and wrapping words. */
  { static int64_t vs[] = { 0, 1, -2, (1LL << 60) - 1, 1LL << 60, -(1LL << 60) - 1, 0x7fffffffffffffffLL, (int64_t)0x8000000000000000ULL, -1 };
    for (int i = 0; i < 9; i++) {
      EXPECT(uint64_t, (uint64_t)vs[i] + 1, NULL, u64_inc(&vs[i])); PAR(uint64_t, u64_inc, &vs[i]);
      EXPECT(uint64_t, (uint64_t)vs[i] + 1, NULL, u64_inc_g(&vs[i])); PAR(uint64_t, u64_inc_g, &vs[i]); }
    EXPECT(uint64_t, 9, "null pointer", u64_inc(NULL)); PAR(uint64_t, u64_inc, NULL);
    EXPECT(uint64_t, 0, NULL, u64_inc_g(NULL)); PAR(uint64_t, u64_inc_g, NULL); }
  puts("T15B_OK");
  /* Test #5 / #15c: declined exports keep the general trampoline with exact results. */
  { int32_t w = 0; static unsigned char z1 = 0x41; EXPECT(int64_t, 0x41, NULL, wr_rd(&w, &z1)); CHECK(w == 1);
    EXPECT(int64_t, 0x41, NULL, rd_wr(&z1, &w, 9)); CHECK(w == 9); EXPECT(int64_t, -9, "null pointer", wr_rd(&w, 0));
    EXPECT(int64_t, 5, NULL, hot_rt(5)); EXPECT(int64_t, (int64_t)0x8000000000000000ULL, NULL, hot_rt(0x8000000000000000ULL)); }
  puts("T5_OK");
  puts("PARITY_OK");
  return 0;
}

static int64_t press_ref(int64_t A, int64_t B, int64_t C, int64_t D) {
  uint64_t a = (uint64_t)A << 3, b = (uint64_t)B << 3, c = (uint64_t)C << 3, d = (uint64_t)D << 3;
  uint64_t e = a ^ (b << 1), f = b ^ (c << 2), g = c ^ (d << 3), h = d ^ (a << 4), i = e & f, j = g & h, k = e | g, l = f | h, m = i ^ k, n = j ^ l, o = e + (f + (g + h)), p = i - (j - (k - l));
  return (int64_t)((((a ^ b) ^ (c ^ d)) ^ ((e ^ f) ^ (g ^ h))) ^ (((i ^ j) ^ (k ^ l)) ^ ((m ^ n) ^ ((o ^ p) ^ ((m + o) + (n + p)))))) >> 3;
}
static double wide_ref(double a, double b, double c, double d) {
  double e = a * b, f = c * d, g = a + c, h = b + d, i = e - f, j = g - h, k = i * j, l = e + g;
  return ((k * l) + (e * h)) + ((f * g) + (i - (j * l)));
}

/* Test #11: rbx, rbp, r12..r15 keep their caller values across framed leaves, Tier-2 bailouts, and slow calls. */
static int cs(void) {
  CHECK(alien_lib_init() == 0);
  uint64_t s = 0x9e3779b97f4a7c15ULL;
  for (int t = 0; t < 20000; t++) {
    s = s * 6364136223846793005ULL + 1442695040888963407ULL; int32_t a = (int32_t)(s >> 20), b = (int32_t)(s >> 33), c = t, d = -t * 7;
    CHECK(cs_probe4((void *)press, a, b, c, d) == press_ref(a, b, c, d) && !cs_bad);
    double x = (double)(int32_t)(s >> 7) / 8.0, y = (double)t / 3.0, z = -1.25, w = (double)(int32_t)s / 1024.0;
    double r = cs_probe_f((void *)f64_wide, x, y, z, w), q = wide_ref(x, y, z, w);
    CHECK(memcmp(&r, &q, 8) == 0 && !cs_bad);
  }
  CHECK(cs_probe4((void *)add_ovf, (1LL << 60) - 1, 1, 0, 0) == (1LL << 60) && !cs_bad);
  CHECK(cs_probe4((void *)add_ovf, 1LL << 62, 1LL << 62, 0, 0) == -9 && !cs_bad);
  CHECK(cs_probe4((void *)wr_i32, 0, 5, 0, 0) == -9 && !cs_bad);
  CHECK(cs_probe4((void *)div_scalar, 7, 0, 0, 0) == -9 && !cs_bad);
  CHECK(cs_probe4((void *)rd_u8, 0, 0, 0, 0) == -9 && !cs_bad);
  puts("CS_OK");
  return 0;
}

static volatile int t_go, t_stop;
static void *attached(void *arg) {
  (void)arg;
  if (hot_rt(3) != 3) return (void *)1; /* a declined export: the general trampoline attaches this thread */
  t_go = 1;
  while (!t_stop) { }
  return (void *)(intptr_t)alien_lib_thread_detach();
}

int main(int argc, char **argv) {
  const char *g = argc > 1 ? argv[1] : "parity";
  static unsigned char buf[8] = { 42, 1, 2, 3 };
  if (!strcmp(g, "parity")) return parity();
  if (!strcmp(g, "cs")) return cs();
  /* Single-call scenarios for the debug counters (breakpoints on xa_lf_fast_<c-sym> and xa_lf_slow_<c-sym>). */
  if (!strcmp(g, "null_rd")) { CHECK(alien_lib_init() == 0); EXPECT(int64_t, -9, "null pointer", rd_u8(0)); puts("SC_OK"); return 0; }
  if (!strcmp(g, "null_wr")) { CHECK(alien_lib_init() == 0); EXPECT(int64_t, -9, "null pointer", wr_i32(0, 1)); puts("SC_OK"); return 0; }
  if (!strcmp(g, "hi56")) { CHECK(alien_lib_init() == 0); EXPECT(uint64_t, 1ULL << 56, NULL, padd(1ULL << 56, 0)); puts("SC_OK"); return 0; }
  if (!strcmp(g, "add_ovf")) { CHECK(alien_lib_init() == 0); EXPECT(int64_t, 1LL << 60, NULL, add_ovf((1LL << 60) - 1, 1)); puts("SC_OK"); return 0; }
  if (!strcmp(g, "add_ok")) { CHECK(alien_lib_init() == 0); EXPECT(int64_t, 3, NULL, add_ovf(1, 2)); puts("SC_OK"); return 0; }
  /* Test #12 stepping arms: the same two calls made through cs_probe4, which holds distinct patterns in rbx, rbp and
   * r12..r15 that a debugger must recover in the probe's frame at every PC of the guard, the fast body and the slow entry. */
  if (!strcmp(g, "cs_add_ovf")) { CHECK(alien_lib_init() == 0); CHECK(cs_probe4((void *)add_ovf, (1LL << 60) - 1, 1, 0, 0) == 1LL << 60 && !cs_bad); puts("SC_OK"); return 0; }
  if (!strcmp(g, "cs_add_ok")) { CHECK(alien_lib_init() == 0); CHECK(cs_probe4((void *)add_ovf, 1, 2, 0, 0) == 3 && !cs_bad); puts("SC_OK"); return 0; }
  if (!strcmp(g, "fast_rd")) { CHECK(alien_lib_init() == 0); EXPECT(int64_t, 42, NULL, rd_u8(buf)); puts("SC_OK"); return 0; }
  /* Test #14: the first eligible call before alien_lib_init routes slow, initializes lazily, and succeeds. */
  if (!strcmp(g, "lazy1")) { EXPECT(int64_t, 42, NULL, rd_u8(buf)); puts("SC_OK"); return 0; }
  if (!strcmp(g, "lazy2")) { EXPECT(int64_t, 42, NULL, rd_u8(buf)); EXPECT(int64_t, 42, NULL, rd_u8(buf)); puts("SC_OK"); return 0; }
  /* Test #14a: failed initialization (address space too small for the runtime heap) -> :on-error. */
  if (!strcmp(g, "fail")) {
    unsigned long pages = 0; FILE *f = fopen("/proc/self/statm", "r"); CHECK(f && fscanf(f, "%lu", &pages) == 1); fclose(f);
    puts("LC_FAIL_START"); fflush(stdout);
    struct rlimit rl; rl.rlim_cur = rl.rlim_max = pages * 4096ul + (1ul << 20); CHECK(setrlimit(RLIMIT_AS, &rl) == 0);
    CHECK(rd_u8(buf) == -9); CHECK(rd_u8(buf) == -9); puts("LC_FAIL_OK"); return 0; }
  /* Test #14b/c: busy shutdown with an attached thread, then terminal shutdown, then rejection. */
  if (!strcmp(g, "busy")) {
    CHECK(alien_lib_init() == 0); pthread_t th; CHECK(pthread_create(&th, 0, attached, 0) == 0);
    while (!t_go) { }
    CHECK(alien_lib_shutdown() == -1);
    t_stop = 1; void *r; CHECK(pthread_join(th, &r) == 0 && r == 0);
    CHECK(alien_lib_shutdown() == 0);
    CHECK(rd_u8(buf) == -9);
    puts("LC_BUSY_OK"); return 0; }
  /* Test #14b (POSIX): the intermediate stopping state 3 routes every leaf entry to the slow path and :on-error. */
  if (!strcmp(g, "stop")) {
    CHECK(alien_lib_init() == 0); CHECK(rd_u8(buf) == 42);
    __atomic_store_n(&rt_lib_init_state, 3, __ATOMIC_RELEASE); CHECK(rd_u8(buf) == -9); CHECK(wr_i32(buf, 1) == -9);
    __atomic_store_n(&rt_lib_init_state, 1, __ATOMIC_RELEASE); CHECK(rd_u8(buf) == 42);
    puts("LC_STOP_OK"); return 0; }
  FAIL("unknown group %s", g);
}
