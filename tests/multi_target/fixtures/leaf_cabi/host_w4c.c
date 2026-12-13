/* tests/multi_target/fixtures/leaf_cabi/host_w4c.c -- Wave 4C live fast-vs-slow parity host.
 * Runs on glibc x86-64 (Linux SysV & Android tc-r15) and freestanding AArch64 (-DFREESTANDING under qemu-aarch64
 * with pthread_getspecific counter proving zero TC lookups on fast calls and real bailouts on overflow/trap cases).
 * Prints "W4C_OK". */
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
#define BAIL_CHK() do { if (tls_reads == r0_) return __LINE__; } while (0)
#else
#include <stdio.h>
static void say(const char *s, u64 n) { (void)fwrite(s, 1, n, stdout); }
#define FAST_MARK() do {} while (0)
#define FAST_CHK() do {} while (0)
#define BAIL_CHK() do {} while (0)
#endif

int alien_lib_init(void); const char *alien_last_error(void);
#define D1(R, n, A) R n(A); R xa_lf_slow_##n(A);
#define D2(R, n, A, B) R n(A, B); R xa_lf_slow_##n(A, B);
#define D3(R, n, A, B, C) R n(A, B, C); R xa_lf_slow_##n(A, B, C);
#define D4(R, n, A, B, C, D) R n(A, B, C, D); R xa_lf_slow_##n(A, B, C, D);

D4(i64, w4c_fsm_140, i64, i64, i64, i64)
D4(i64, w4c_varint_dec, void *, i64, void *, void *)
D3(i64, w4c_pkt_hdr_parse, void *, i64, void *)
D3(i64, w4c_hash_chunk4, void *, i64, i64)
D3(i64, w4c_bigint_bounds, i64, i64, i64)
D2(i64, w4c_add_bail, i64, i64)
D2(i64, w4c_sub_bail, i64, i64)
D2(i64, w4c_mul_bail, i64, i64)
D2(i64, w4c_div_bail, i64, i64)
D2(i64, w4c_mod_bail, i64, i64)
D3(i64, w4c_div_chain, i64, i64, i64)
D3(i64, w4c_clamped_div, i64, i64, i64)
D3(i64, w4c_pos_div_t1, i64, i64, i64)
D2(i64, w4c_checked_div_t1, i64, i64)
D1(i64, w4c_cold_str_t1, i64)
i64 w4c_neg_post_effect_ovf(void *, i64, i64);

#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); FAST_CHK(); \
    CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_); \
  } while (0)
#define PAR_BAIL_OK(fn, want, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); BAIL_CHK(); CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_ && a_ == (want)); \
  } while (0)
#define PAR_TRAP(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); BAIL_CHK(); CHECK(a_ == -77 && alien_last_error() != 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(b_ == -77 && alien_last_error() != 0); \
  } while (0)

int main(void) {
  CHECK(alien_lib_init() == 0);
  const i64 MIN_FX = -(1L << 60);
  const i64 MAX_FX = (1L << 60) - 1;
  const i64 I64_MIN = (-9223372036854775807L - 1L);
  const i64 I64_MAX = 9223372036854775807L;

  /* 1. w4c_fsm_140 (269 pre-unbox blocks -> Tier 1): sweep states/events/flags/versions. */
  PAR_FAST(w4c_fsm_140, -1, 0, 0, 1); CHECK(w4c_fsm_140(-1, 0, 0, 1) == -1);
  PAR_FAST(w4c_fsm_140, 0, 16, 0, 1); CHECK(w4c_fsm_140(0, 16, 0, 1) == -1);
  for (i64 st = 0; st < 16; st++) {
    for (i64 ev = 0; ev < 16; ev += 3) {
      PAR_FAST(w4c_fsm_140, st, ev, (st + ev) & 7, (ev & 3));
    }
    PAR_FAST(w4c_fsm_140, st, (st + 1) & 15, st & 7, (st % 3) + 1);
  }
  CHECK(w4c_fsm_140(0, 1, 0, 2) == 1 && w4c_fsm_140(15, 0, 0, 0) == 0);

  /* 2. w4c_varint_dec (100 pre-unbox blocks -> Tier 1): 1/2/4/8-byte + errors. */
  {
    u8 v1[1] = { 42 };
    u8 v2[2] = { 0x40 | 0x12, 0x34 };
    u8 v4[4] = { 0x80 | 0x12, 0x34, 0x56, 0x78 };
    u8 v8[8] = { 0xC0 | 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
    i64 val1 = 0, val2 = 0; i32 used1 = 0, used2 = 0;
    { FAST_MARK(); CHECK(w4c_varint_dec(v1, 1, &val1, &used1) == 0); FAST_CHK(); }
    CHECK(xa_lf_slow_w4c_varint_dec(v1, 1, &val2, &used2) == 0 && val1 == 42 && val1 == val2 && used1 == 1 && used1 == used2);
    { FAST_MARK(); CHECK(w4c_varint_dec(v2, 2, &val1, &used1) == 0); FAST_CHK(); }
    CHECK(xa_lf_slow_w4c_varint_dec(v2, 2, &val2, &used2) == 0 && val1 == 0x1234 && val1 == val2 && used1 == 2 && used1 == used2);
    { FAST_MARK(); CHECK(w4c_varint_dec(v4, 4, &val1, &used1) == 0); FAST_CHK(); }
    CHECK(xa_lf_slow_w4c_varint_dec(v4, 4, &val2, &used2) == 0 && val1 == 0x12345678L && val1 == val2 && used1 == 4 && used1 == used2);
    { FAST_MARK(); CHECK(w4c_varint_dec(v8, 8, &val1, &used1) == 0); FAST_CHK(); }
    CHECK(xa_lf_slow_w4c_varint_dec(v8, 8, &val2, &used2) == 0 && val1 == 0x0102030405060708L && val1 == val2 && used1 == 8 && used1 == used2);
    PAR_FAST(w4c_varint_dec, 0, 8, &val1, &used1); CHECK(w4c_varint_dec(0, 8, &val1, &used1) == -1);
    PAR_FAST(w4c_varint_dec, v4, 2, &val1, &used1); CHECK(w4c_varint_dec(v4, 2, &val1, &used1) == -2);
    PAR_FAST(w4c_varint_dec, v8, 4, &val1, &used1); CHECK(w4c_varint_dec(v8, 4, &val1, &used1) == -2);
  }

  /* 3. w4c_pkt_hdr_parse (103 pre-unbox blocks -> Tier 1): valid + rejection codes. */
  {
    u8 pkt[32]; for (int i = 0; i < 32; i++) pkt[i] = 0;
    pkt[0] = 171; pkt[1] = 2; pkt[2] = 3; pkt[3] = 7;
    pkt[4] = 0; pkt[5] = 0; pkt[6] = 0x12; pkt[7] = 0x34;
    pkt[8] = 0; pkt[9] = 0; pkt[10] = 0; pkt[11] = 16;
    i32 o1[3] = {0,0,0}, o2[3] = {0,0,0};
    FAST_MARK(); CHECK(w4c_pkt_hdr_parse(pkt, 32, o1) == 0); FAST_CHK();
    CHECK(xa_lf_slow_w4c_pkt_hdr_parse(pkt, 32, o2) == 0);
    CHECK(o1[0] == o2[0] && o1[1] == 0x1234 && o1[1] == o2[1] && o1[2] == 16 && o1[2] == o2[2]);
    PAR_FAST(w4c_pkt_hdr_parse, 0, 32, o1); CHECK(w4c_pkt_hdr_parse(0, 32, o1) == -1);
    pkt[0] = 99; PAR_FAST(w4c_pkt_hdr_parse, pkt, 32, o1); CHECK(w4c_pkt_hdr_parse(pkt, 32, o1) == -2);
    pkt[0] = 171; pkt[1] = 9; PAR_FAST(w4c_pkt_hdr_parse, pkt, 32, o1); CHECK(w4c_pkt_hdr_parse(pkt, 32, o1) == -3);
    pkt[1] = 2; pkt[2] = 8; pkt[3] = 40; pkt[6] = 0; pkt[7] = 0;
    PAR_FAST(w4c_pkt_hdr_parse, pkt, 32, o1); CHECK(w4c_pkt_hdr_parse(pkt, 32, o1) == -14);
  }

  /* 4. w4c_hash_chunk4 (loop-header offset + helper splice -> Tier 1). */
  {
    u8 buf[67]; for (int i = 0; i < 67; i++) buf[i] = (u8)(i * 37 + 11);
    int lens[] = { 0, 1, 3, 4, 5, 7, 8, 15, 16, 31, 32, 67 };
    for (int k = 0; k < 12; k++) PAR_FAST(w4c_hash_chunk4, buf, lens[k], 12345);
    PAR_FAST(w4c_hash_chunk4, 0, 16, 12345); CHECK(w4c_hash_chunk4(0, 16, 12345) == -1);
    PAR_FAST(w4c_hash_chunk4, buf, -1, 12345); CHECK(w4c_hash_chunk4(buf, -1, 12345) == -1);
  }

  /* 5. w4c_bigint_bounds (R1b constant BigInt folding -> Tier 1). */
  PAR_FAST(w4c_bigint_bounds, 1, 2, 3); CHECK(w4c_bigint_bounds(1, 2, 3) == 1);
  PAR_FAST(w4c_bigint_bounds, 1, 5, 3); CHECK(w4c_bigint_bounds(1, 5, 3) == 2);
  PAR_FAST(w4c_bigint_bounds, 9, 2, 3); CHECK(w4c_bigint_bounds(9, 2, 3) == 3);
  PAR_FAST(w4c_bigint_bounds, 5, 2, 9); CHECK(w4c_bigint_bounds(5, 2, 9) == 4);
  PAR_FAST(w4c_bigint_bounds, 4, 4, 4); CHECK(w4c_bigint_bounds(4, 4, 4) == 5);
  PAR_FAST(w4c_bigint_bounds, 4, 4, 7); CHECK(w4c_bigint_bounds(4, 4, 7) == 6);
  PAR_FAST(w4c_bigint_bounds, MIN_FX, 0, MAX_FX); CHECK(w4c_bigint_bounds(MIN_FX, 0, MAX_FX) == 1);
  /* Out-of-fixnum C i64 values enter via Tier-1/Tier-2 tag check -> slow path parity! */
  PAR_BAIL_OK(w4c_bigint_bounds, 1, I64_MIN, 0, I64_MAX);
  PAR_BAIL_OK(w4c_bigint_bounds, 3, I64_MAX, 0, I64_MIN);

  /* 6a. w4c_add_bail (Tier 2 rt_add2: fast, positive overflow, negative underflow, out-of-i64 sentinel trap). */
  PAR_FAST(w4c_add_bail, 0, 0);
  PAR_FAST(w4c_add_bail, 123456, -789); CHECK(w4c_add_bail(123456, -789) == 122667L);
  PAR_FAST(w4c_add_bail, MAX_FX, 0); CHECK(w4c_add_bail(MAX_FX, 0) == MAX_FX);
  PAR_FAST(w4c_add_bail, MIN_FX, 0); CHECK(w4c_add_bail(MIN_FX, 0) == MIN_FX);
  PAR_FAST(w4c_add_bail, MAX_FX - 10, 10); CHECK(w4c_add_bail(MAX_FX - 10, 10) == MAX_FX);
  PAR_FAST(w4c_add_bail, MIN_FX + 10, -10); CHECK(w4c_add_bail(MIN_FX + 10, -10) == MIN_FX);
  PAR_BAIL_OK(w4c_add_bail, (1L << 60), MAX_FX, 1);
  PAR_BAIL_OK(w4c_add_bail, (1L << 61) - 2, MAX_FX, MAX_FX);
  PAR_BAIL_OK(w4c_add_bail, -(1L << 60) - 1, MIN_FX, -1);
  PAR_BAIL_OK(w4c_add_bail, -(1L << 61), MIN_FX, MIN_FX);
  PAR_TRAP(w4c_add_bail, I64_MAX, 1);
  PAR_TRAP(w4c_add_bail, I64_MIN, -1);
  CHECK(w4c_add_bail(10, 20) == 30 && alien_last_error() == 0);

  /* 6b. w4c_sub_bail (Tier 2 rt_sub2: fast, positive overflow, negative underflow, out-of-i64 sentinel trap). */
  PAR_FAST(w4c_sub_bail, 0, 0);
  PAR_FAST(w4c_sub_bail, 123456, 789); CHECK(w4c_sub_bail(123456, 789) == 122667L);
  PAR_FAST(w4c_sub_bail, MAX_FX, 0); CHECK(w4c_sub_bail(MAX_FX, 0) == MAX_FX);
  PAR_FAST(w4c_sub_bail, MIN_FX, 0); CHECK(w4c_sub_bail(MIN_FX, 0) == MIN_FX);
  PAR_FAST(w4c_sub_bail, MIN_FX + 10, 10); CHECK(w4c_sub_bail(MIN_FX + 10, 10) == MIN_FX);
  PAR_FAST(w4c_sub_bail, MAX_FX - 10, -10); CHECK(w4c_sub_bail(MAX_FX - 10, -10) == MAX_FX);
  PAR_BAIL_OK(w4c_sub_bail, (1L << 60), MAX_FX, -1);
  PAR_BAIL_OK(w4c_sub_bail, (1L << 61) - 1, MAX_FX, MIN_FX);
  PAR_BAIL_OK(w4c_sub_bail, -(1L << 60) - 1, MIN_FX, 1);
  PAR_BAIL_OK(w4c_sub_bail, -(1L << 61) + 1, MIN_FX, MAX_FX);
  PAR_TRAP(w4c_sub_bail, I64_MIN, 1);
  PAR_TRAP(w4c_sub_bail, I64_MAX, -1);
  CHECK(w4c_sub_bail(20, 10) == 10 && alien_last_error() == 0);

  /* 6c. w4c_mul_bail (Tier 2 rt_mul2 overflow bailout). */
  PAR_FAST(w4c_mul_bail, 0, 0);
  PAR_FAST(w4c_mul_bail, 123456, -789); CHECK(w4c_mul_bail(123456, -789) == -97406784L);
  PAR_FAST(w4c_mul_bail, -(1L << 30), (1L << 30)); CHECK(w4c_mul_bail(-(1L << 30), (1L << 30)) == MIN_FX);
  PAR_FAST(w4c_mul_bail, MAX_FX, 1); CHECK(w4c_mul_bail(MAX_FX, 1) == MAX_FX);
  PAR_FAST(w4c_mul_bail, MIN_FX, 0); CHECK(w4c_mul_bail(MIN_FX, 0) == 0);
  /* Exact BigInt overflow bailouts (result > MAX_FX, fits in signed i64): */
  PAR_BAIL_OK(w4c_mul_bail, (1L << 60), (1L << 30), (1L << 30));
  PAR_BAIL_OK(w4c_mul_bail, (1L << 60), MIN_FX, -1);
  PAR_BAIL_OK(w4c_mul_bail, -(1L << 61), -(1L << 31), (1L << 30));
  PAR_BAIL_OK(w4c_mul_bail, (1L << 62), (1L << 31), (1L << 31));

  /* 7. w4c_div_bail (Tier 2 rt_div2: floored division, div-by-zero trap, MIN_FIXNUM/-1, INT64_MIN/-1). */
  PAR_FAST(w4c_div_bail, 7, 3); CHECK(w4c_div_bail(7, 3) == 2);
  PAR_FAST(w4c_div_bail, -7, 3); CHECK(w4c_div_bail(-7, 3) == -3);
  PAR_FAST(w4c_div_bail, 7, -3); CHECK(w4c_div_bail(7, -3) == -3);
  PAR_FAST(w4c_div_bail, -7, -3); CHECK(w4c_div_bail(-7, -3) == 2);
  PAR_FAST(w4c_div_bail, 6, -3); CHECK(w4c_div_bail(6, -3) == -2);
  PAR_FAST(w4c_div_bail, -6, 3); CHECK(w4c_div_bail(-6, 3) == -2);
  PAR_FAST(w4c_div_bail, 0, 5); CHECK(w4c_div_bail(0, 5) == 0);
  PAR_FAST(w4c_div_bail, 0, -5); CHECK(w4c_div_bail(0, -5) == 0);
  PAR_FAST(w4c_div_bail, MAX_FX, -1); CHECK(w4c_div_bail(MAX_FX, -1) == -MAX_FX);
  PAR_FAST(w4c_div_bail, MIN_FX, 1); CHECK(w4c_div_bail(MIN_FX, 1) == MIN_FX);
  PAR_TRAP(w4c_div_bail, 42, 0);
  PAR_TRAP(w4c_div_bail, 0, 0);
  PAR_TRAP(w4c_div_bail, MIN_FX, 0);
  PAR_BAIL_OK(w4c_div_bail, (1L << 60), MIN_FX, -1);
  PAR_BAIL_OK(w4c_div_bail, I64_MIN / 2, I64_MIN, 2);
  /* INT64_MIN / -1 = +2^63 exceeds signed i64 -> Alien C-ABI marshals exact trap sentinel -77 on both fast & slow! */
  PAR_TRAP(w4c_div_bail, I64_MIN, -1);
  /* First succeeding call after a trap routes through slow path to clear alien_last_error() / g_err_active. */
  CHECK(w4c_div_bail(7, 3) == 2 && alien_last_error() == 0);

  /* 8. w4c_mod_bail (Tier 2 rt_mod2: floored modulo, mod-by-zero trap, MIN_FIXNUM mod -1, INT64_MIN mod -1). */
  PAR_FAST(w4c_mod_bail, 7, 3); CHECK(w4c_mod_bail(7, 3) == 1);
  PAR_FAST(w4c_mod_bail, -7, 3); CHECK(w4c_mod_bail(-7, 3) == 2);
  PAR_FAST(w4c_mod_bail, 7, -3); CHECK(w4c_mod_bail(7, -3) == -2);
  PAR_FAST(w4c_mod_bail, -7, -3); CHECK(w4c_mod_bail(-7, -3) == -1);
  PAR_FAST(w4c_mod_bail, 6, -3); CHECK(w4c_mod_bail(6, -3) == 0);
  PAR_FAST(w4c_mod_bail, -6, 3); CHECK(w4c_mod_bail(-6, 3) == 0);
  PAR_FAST(w4c_mod_bail, 0, 5); CHECK(w4c_mod_bail(0, 5) == 0);
  PAR_FAST(w4c_mod_bail, 0, -5); CHECK(w4c_mod_bail(0, -5) == 0);
  PAR_TRAP(w4c_mod_bail, 42, 0);
  PAR_TRAP(w4c_mod_bail, 0, 0);
  PAR_BAIL_OK(w4c_mod_bail, 0, MIN_FX, -1);
  PAR_BAIL_OK(w4c_mod_bail, 0, I64_MIN, -1);

  /* 9. w4c_div_chain (Tier 2: PRE non-trapping div + ordered W2 + ccmp-i). */
  PAR_FAST(w4c_div_chain, 0, 1024, 16); CHECK(w4c_div_chain(0, 1024, 16) == -1);
  PAR_FAST(w4c_div_chain, 32, 0, 16); CHECK(w4c_div_chain(32, 0, 16) == -1);
  PAR_FAST(w4c_div_chain, 32, 1024, 0); CHECK(w4c_div_chain(32, 1024, 0) == -1);
  PAR_FAST(w4c_div_chain, 2048, 1024, 16); CHECK(w4c_div_chain(2048, 1024, 16) == -1);
  PAR_FAST(w4c_div_chain, 100, 1000, 16); CHECK(w4c_div_chain(100, 1000, 16) == 96);
  PAR_FAST(w4c_div_chain, 73, 4096, 8); CHECK(w4c_div_chain(73, 4096, 8) == 72);
  PAR_FAST(w4c_div_chain, 1, 1, 1); CHECK(w4c_div_chain(1, 1, 1) == 1);
  PAR_BAIL_OK(w4c_div_chain, (I64_MAX / (I64_MAX / 100)) - ((I64_MAX / (I64_MAX / 100)) % 16), 100, I64_MAX, 16);

  /* 10. w4c_clamped_div (Tier 2: sole W2 preservation + cmov/csel zwalk + BigInt overflow bailout). */
  PAR_FAST(w4c_clamped_div, 10, 20, 0); CHECK(w4c_clamped_div(10, 20, 0) == 10030);
  PAR_FAST(w4c_clamped_div, 10, 20, -500); CHECK(w4c_clamped_div(10, 20, -500) == 10030);
  PAR_FAST(w4c_clamped_div, 10, 20, 50000); CHECK(w4c_clamped_div(10, 20, 50000) == 2030);
  PAR_FAST(w4c_clamped_div, 10, 20, 99999999); CHECK(w4c_clamped_div(10, 20, 99999999) == 130);
  PAR_BAIL_OK(w4c_clamped_div, MAX_FX + 10000, MAX_FX, 0, 0);

  /* 11. w4c_pos_div_t1 (Tier 1: ordered W2 + ccmp-i + rdx copy-alias). */
  PAR_FAST(w4c_pos_div_t1, 0, 3, 5); CHECK(w4c_pos_div_t1(0, 3, 5) == -1);
  PAR_FAST(w4c_pos_div_t1, 10, 0, 5); CHECK(w4c_pos_div_t1(10, 0, 5) == -1);
  PAR_FAST(w4c_pos_div_t1, 10, 3, 0); CHECK(w4c_pos_div_t1(10, 3, 0) == -1);
  PAR_FAST(w4c_pos_div_t1, 100, 7, 5); CHECK(w4c_pos_div_t1(100, 7, 5) == 4);
  PAR_FAST(w4c_pos_div_t1, MAX_FX, 13, 97); CHECK(w4c_pos_div_t1(MAX_FX, 13, 97) == (MAX_FX / 13) % 97);

  /* 12. w4c_checked_div_t1 (Tier 1: inlined `(error "...")` helper pruned under caller `(> b 0)` guard). */
  PAR_FAST(w4c_checked_div_t1, 100, 7); CHECK(w4c_checked_div_t1(100, 7) == 14);
  PAR_FAST(w4c_checked_div_t1, -7, 3); CHECK(w4c_checked_div_t1(-7, 3) == -3);
  PAR_FAST(w4c_checked_div_t1, 42, 0); CHECK(w4c_checked_div_t1(42, 0) == 0);
  PAR_FAST(w4c_checked_div_t1, 42, -5); CHECK(w4c_checked_div_t1(42, -5) == 0);
  PAR_FAST(w4c_checked_div_t1, MIN_FX, 1); CHECK(w4c_checked_div_t1(MIN_FX, 1) == MIN_FX);
  PAR_BAIL_OK(w4c_checked_div_t1, I64_MIN / 2, I64_MIN, 2);

  /* 13. w4c_cold_str_t1 (Tier 1: cold-arm string comparison below -2^60 pruned in fast path, live in slow path). */
  PAR_FAST(w4c_cold_str_t1, 0); CHECK(w4c_cold_str_t1(0) == 0);
  PAR_FAST(w4c_cold_str_t1, 123456); CHECK(w4c_cold_str_t1(123456) == 123456);
  PAR_FAST(w4c_cold_str_t1, MIN_FX); CHECK(w4c_cold_str_t1(MIN_FX) == MIN_FX);
  PAR_FAST(w4c_cold_str_t1, MAX_FX); CHECK(w4c_cold_str_t1(MAX_FX) == MAX_FX);
  PAR_BAIL_OK(w4c_cold_str_t1, 42, MIN_FX - 1);
  PAR_BAIL_OK(w4c_cold_str_t1, 42, I64_MIN);
  PAR_BAIL_OK(w4c_cold_str_t1, I64_MAX, I64_MAX);

  /* 14. w4c_neg_post_effect_ovf (Tier 0 negative control). */
  {
    i32 cell = 0;
    CHECK(w4c_neg_post_effect_ovf(&cell, 7, 6) == 42 && cell == 42 && alien_last_error() == 0);
    cell = 0;
    CHECK(w4c_neg_post_effect_ovf(&cell, (1L << 30), (1L << 30)) == (1L << 60) && cell == 42 && alien_last_error() == 0);
  }

  say("W4C_OK\n", 7);
  return 0;
}
