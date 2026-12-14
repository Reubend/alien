/* tests/multi_target/fixtures/leaf_cabi/host_w4a2.c -- Wave 4A-2 + B0 live fast-vs-slow parity host.
 * Works on glibc x86-64 (SysV & Android tc-r15) and freestanding AArch64 Linux (-DFREESTANDING under qemu-aarch64
 * with pthread_getspecific counter proving zero TC lookups on every Tier-1 fast call). Prints "W4A2_OK". */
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
#define FAST_MARK() unsigned r0_ = tls_reads
#define FAST_CHK() do { if (tls_reads != r0_) return __LINE__; } while (0)
#else
#include <stdio.h>
#include <string.h>
static void say(const char *s, u64 n) { (void)fwrite(s, 1, n, stdout); }
#define FAST_MARK() do {} while (0)
#define FAST_CHK() do {} while (0)
#endif

int alien_lib_init(void); const char *alien_last_error(void);
#define D2(R, n, A, B) R n(A, B); R xa_lf_slow_##n(A, B);
#define D3(R, n, A, B, C) R n(A, B, C); R xa_lf_slow_##n(A, B, C);
#define D4(R, n, A, B, C, D) R n(A, B, C, D); R xa_lf_slow_##n(A, B, C, D);

D2(u64, u64_hash_16, void *, i32)
D4(i64, buf_diff_32, void *, void *, void *, i32)
D2(i64, b1_call_tail, void *, i32)
D3(u64, b1_word_hash, void *, i32, u64)
D3(i64, b1_bytes_eq, void *, void *, i32)
D2(i64, b1_countdown, void *, i32)
D2(i64, b1_helper_t2, i64, i64)
D3(double, b1_f64_helper, double, double, double)
D4(i64, b0_varint2, void *, i64, void *, void *)
D2(i64, b0_gm_pct, void *, u64)
D2(i64, b0_gm_masked, u64, u64)
D2(i64, b0_gm_chained, u64, u64)
D2(i64, b0_cmp_bool_eq, i64, i64)
D2(_Bool, b0_ret_bool_and, i64, i64)
D2(i64, b0_bool_params_eq, u8, u8)
D2(i64, b0_rw_u64be, void *, void *)
D3(i64, b0_wr_i64_signed, u64, u64, void *)
i64 b1_neg_rec(i32); i64 b1_neg_alloc(i64); i64 b1_neg_post_store(void *, void *); i64 b0_neg_unbounded_wr(void *, u64, void *);

static u64 d2u(double d) { union { double d; u64 u; } x; x.d = d; return x.u; }
#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(T, fn, ...) do { \
    FAST_MARK(); T a_ = fn(__VA_ARGS__); FAST_CHK(); \
    T b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(a_ == b_); CHECK(alien_last_error() == 0); \
  } while (0)

int main(void) {
  CHECK(alien_lib_init() == 0);
  u8 buf[32], buf2[32];
  for (int i = 0; i < 32; i++) { buf[i] = (u8)(i * 13 + 7); buf2[i] = buf[i]; }

  /* Test #15d: u64_hash_16 (n=0 -> 7, n=1, n=-1 -> 0, NULL -> 0, n=16 >= 2^60 BigInt on slow path). */
  PAR_FAST(u64, u64_hash_16, buf, 0); CHECK(u64_hash_16(buf, 0) == 7ULL);
  PAR_FAST(u64, u64_hash_16, buf, 1);
  PAR_FAST(u64, u64_hash_16, buf, -1); CHECK(u64_hash_16(buf, -1) == 0ULL);
  PAR_FAST(u64, u64_hash_16, 0, 16); CHECK(u64_hash_16(0, 16) == 0ULL);
  PAR_FAST(u64, u64_hash_16, buf, 16);
  CHECK(u64_hash_16(buf, 16) >= (1ULL << 60));

  /* Test #4i: buf_diff_32 (n=0, n=3 small path, n=32 vectorized/versioned entry_lf0 path, NULL -> -1). */
  u32 da[32], db[32]; i32 dout1[32], dout2[32];
  for (int i = 0; i < 32; i++) { da[i] = (u32)(0x01020304U + (u32)i * 7U); db[i] = (u32)(0x01010101U + (u32)i * 3U); }
  for (int n = 0; n <= 32; n = (n == 0 ? 3 : (n == 3 ? 32 : 33))) {
    FAST_MARK(); i64 r1 = buf_diff_32(da, db, dout1, n); FAST_CHK();
    i64 r2 = xa_lf_slow_buf_diff_32(da, db, dout2, n);
    CHECK(r1 == n && r2 == n);
    for (int i = 0; i < n; i++) CHECK(dout1[i] == dout2[i]);
  }
  PAR_FAST(i64, buf_diff_32, 0, db, dout1, 4); CHECK(buf_diff_32(0, db, dout1, 4) == -1);

  /* Test #10: call -> tailcall post-call +100 runs, word_hash, bytes_eq (uiv2), countdown (l.sub), helper_t2, f64. */
  PAR_FAST(i64, b1_call_tail, buf, 0); CHECK(b1_call_tail(buf, 0) == 110);
  PAR_FAST(i64, b1_call_tail, buf, 8);
  PAR_FAST(u64, b1_word_hash, buf, 16, 0x9e3779b97f4a7c15ULL);
  PAR_FAST(i64, b1_bytes_eq, buf, buf2, 16); CHECK(b1_bytes_eq(buf, buf2, 16) == 1);
  buf2[11] ^= 1;
  PAR_FAST(i64, b1_bytes_eq, buf, buf2, 16); CHECK(b1_bytes_eq(buf, buf2, 16) == 0);
  PAR_FAST(i64, b1_countdown, buf, 16);
  PAR_FAST(i64, b1_helper_t2, 10, 20); CHECK(b1_helper_t2(10, 20) == 31);
  /* Tier-2 overflow bailout inside spliced helper! */
  CHECK(b1_helper_t2((1L << 60) - 1, 0) == xa_lf_slow_b1_helper_t2((1L << 60) - 1, 0));
  CHECK(b1_helper_t2((1L << 60) - 1, 0) == (1L << 60));
  {
    FAST_MARK(); double fa = b1_f64_helper(2.5, 1.25, -0.5); FAST_CHK();
    double fb = xa_lf_slow_b1_f64_helper(2.5, 1.25, -0.5);
    CHECK(d2u(fa) == d2u(fb));
  }

  /* B0: 1-byte and 8-byte 62-bit varint decode (R3 + R4 + R3w), GM u64-rem 100 (R5u), R7b/R11bj bools, R3w wide writes. */
  u8 v1[8] = { 0x2a, 0, 0, 0, 0, 0, 0, 0 };
  u8 v8[8] = { 0xff, 0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc, 0xde };
  i64 ov1 = 0, ov2 = 0; i32 ou1 = 0, ou2 = 0;
  {
    FAST_MARK(); i64 a = b0_varint2(v1, 2, &ov1, &ou1); FAST_CHK();
    i64 b = xa_lf_slow_b0_varint2(v1, 2, &ov2, &ou2);
    CHECK(a == 0 && b == 0 && ov1 == 0x2a && ov1 == ov2 && ou1 == 1 && ou1 == ou2);
  }
  {
    FAST_MARK(); i64 a = b0_varint2(v8, 8, &ov1, &ou1); FAST_CHK();
    i64 b = xa_lf_slow_b0_varint2(v8, 8, &ov2, &ou2);
    CHECK(a == 0 && b == 0 && ov1 == 0x3f123456789abcdeLL && ov1 == ov2 && ou1 == 8 && ou1 == ou2);
  }
  PAR_FAST(i64, b0_varint2, 0, 8, &ov1, &ou1); CHECK(b0_varint2(0, 8, &ov1, &ou1) == -1);
  PAR_FAST(i64, b0_varint2, v8, 4, &ov1, &ou1); CHECK(b0_varint2(v8, 4, &ov1, &ou1) == -2);

  u32 pct = 37;
  PAR_FAST(i64, b0_gm_pct, &pct, 0ULL); CHECK(b0_gm_pct(&pct, 0ULL) == 1);
  PAR_FAST(i64, b0_gm_pct, &pct, 36ULL); CHECK(b0_gm_pct(&pct, 36ULL) == 1);
  PAR_FAST(i64, b0_gm_pct, &pct, 37ULL); CHECK(b0_gm_pct(&pct, 37ULL) == 0);
  PAR_FAST(i64, b0_gm_pct, &pct, ~0ULL); CHECK(b0_gm_pct(&pct, ~0ULL) == 1); /* (~0ULL % 100) == 15 < 37 */

  /* B0 bounded-dividend GM: every masked dividend (x ^ y low 16 bits == v) plus high-bit noise, fast == slow == C. */
  for (u64 v = 0; v < 65536; v += 1) {
    u64 x = v ^ (v << 17) ^ 0xA5A5000000000000ULL, y = (v * 0x9E3779B97F4A7C15ULL) & ~0xFFFFULL;
    PAR_FAST(i64, b0_gm_masked, x, y); CHECK(b0_gm_masked(x, y) == (i64)(((x ^ y) & 1023ULL) % 100ULL));
    PAR_FAST(i64, b0_gm_chained, x, y); CHECK(b0_gm_chained(x, y) == (i64)((((x ^ y) & 65535ULL) % 257ULL) % 100ULL));
  }

  PAR_FAST(i64, b0_cmp_bool_eq, 0, 0); CHECK(b0_cmp_bool_eq(0, 0) == 1);
  PAR_FAST(i64, b0_cmp_bool_eq, 0, 5); CHECK(b0_cmp_bool_eq(0, 5) == 0);
  PAR_FAST(i64, b0_cmp_bool_eq, -3, 9); CHECK(b0_cmp_bool_eq(-3, 9) == 1);
  PAR_FAST(_Bool, b0_ret_bool_and, 5, 10); CHECK(b0_ret_bool_and(5, 10) == 1);
  PAR_FAST(_Bool, b0_ret_bool_and, -1, 10); CHECK(b0_ret_bool_and(-1, 10) == 0);
  PAR_FAST(_Bool, b0_ret_bool_and, 11, 10); CHECK(b0_ret_bool_and(11, 10) == 0);
  /* Noncanonical bool bytes 0x02 / 0xff must agree between fast and slow! */
  PAR_FAST(i64, b0_bool_params_eq, 0x00, 0x00); CHECK(b0_bool_params_eq(0x00, 0x00) == 1);
  PAR_FAST(i64, b0_bool_params_eq, 0x02, 0xff); CHECK(b0_bool_params_eq(0x02, 0xff) == 1);
  PAR_FAST(i64, b0_bool_params_eq, 0x00, 0x02); CHECK(b0_bool_params_eq(0x00, 0x02) == 0);

  u8 wsrc[8] = { 0xde, 0xad, 0xbe, 0xef, 0x11, 0x22, 0x33, 0x44 };
  u64 wo1 = 0, wo2 = 0;
  {
    FAST_MARK(); i64 a = b0_rw_u64be(wsrc, &wo1); FAST_CHK();
    i64 b = xa_lf_slow_b0_rw_u64be(wsrc, &wo2);
    CHECK(a == 0 && b == 0 && wo1 == wo2);
  }
  {
    FAST_MARK(); i64 a = b0_wr_i64_signed(0xf000000000000001ULL, 0x0123456789abcdefULL, &wo1); FAST_CHK();
    i64 b = xa_lf_slow_b0_wr_i64_signed(0xf000000000000001ULL, 0x0123456789abcdefULL, &wo2);
    CHECK(a == 0 && b == 0 && wo1 == (0xf000000000000001ULL ^ 0x0123456789abcdefULL) && wo1 == wo2);
  }

  /* Strict negative controls (Tier 0 declined) still execute with exact semantics! */
  CHECK(b1_neg_rec(5) == 120);
  CHECK(b1_neg_alloc(9) == 1);
  {
    i32 st = 0;
    CHECK(b1_neg_post_store(&st, 0) == -9 && st == 42 && alien_last_error() != 0);
    CHECK(b1_neg_post_store(&st, v1) == 0x2a && alien_last_error() == 0);
  }
  {
    i64 outv = 0;
    CHECK(b0_neg_unbounded_wr(v1, (1ULL << 63), &outv) == -9 && alien_last_error() != 0);
    CHECK(b0_neg_unbounded_wr(v1, 10ULL, &outv) == 0 && outv == 0x2a + 10 && alien_last_error() == 0);
  }

  say("W4A2_OK\n", 8);
  return 0;
}
