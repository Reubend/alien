/* Live C parity host for Wave 4D Leaf C-ABI fixture pc_w4d.aln.
 * Runs on glibc x86-64 (Linux SysV gs:, Linux --lib-tc=r15, Android tc-r15) and freestanding AArch64
 * (-DFREESTANDING under qemu-aarch64 with pthread_getspecific counter proving zero TC lookups on fast calls
 * and real slow-path bailouts on Tier-2 overflow / BigInt paths). Prints "W4D_OK". */
typedef long i64; typedef unsigned long u64; typedef unsigned char u8; typedef int i32; typedef unsigned u32;
#ifdef FREESTANDING
u64 entry_sp; static void *tls; static unsigned tls_reads;
__asm__(".text\n.global _start\n_start:\n mov x2,sp\n adrp x3,entry_sp\n str x2,[x3,:lo12:entry_sp]\n ldr x0,[sp]\n add x1,sp,#8\n bl main\n mov x8,#94\n svc #0\n");
u64 pthread_self(void) { return 1; }
int pthread_getattr_np(u64 t, void *a) { (void)t; (void)a; return 0; }
int pthread_attr_getstack(void *a, void **b, u64 *n) { (void)a; *n = 4ul << 20; *b = (void *)((entry_sp & ~4095ul) - *n); return 0; }
int pthread_attr_destroy(void *a) { (void)a; return 0; }
int pthread_key_create(unsigned *k, void (*d)(void *)) { (void)d; *k = 0; return 0; }
int pthread_key_delete(unsigned k) { (void)k; tls = 0; return 0; }
void *pthread_getspecific(unsigned k) { (void)k; tls_reads++; return tls; }
int pthread_setspecific(unsigned k, const void *p) { (void)k; tls = (void *)p; return 0; }
int pthread_join(u64 t, void **r) { (void)t; if (r) *r = 0; return 0; }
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
#define D12(R, n) R n(i64,i64,i64,i64,i64,i64,i64,i64,i64,i64,i64,i64); R xa_lf_slow_##n(i64,i64,i64,i64,i64,i64,i64,i64,i64,i64,i64,i64);

D3(i64, w4d_u64_mix_mod, i64, i64, i64)
D1(i64, w4d_u64_mod7, u64)
D1(i64, w4d_u64_mod9, u64)
D1(i64, w4d_u64_mod_max, u64)
D3(i64, w4d_mv_pair_hash, i64, i64, void *)
D2(i64, w4d_mv_tri_split, i64, void *)
D3(i64, w4d_bsearch_u32, void *, i64, i64)
D2(i64, w4d_ptr_len_scan, void *, i64)
D2(i64, w4d_bigint_tag_bail, i64, i64)
D12(i64, w4d_args_12_sum)
D4(i64, w4d_unrolled_diff, i64, void *, void *, void *)
D3(i64, st2, void *, void *, i64)
D3(i64, w4d_sel_bot, void *, i32, i32)
i64 w4d_neg_u64_escape(i64);

#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); FAST_CHK(); CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_); \
  } while (0)
#define PAR_BAIL(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); BAIL_CHK(); CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_); \
  } while (0)

static const i64 FIX_MAX = (1l << 60) - 1;
static const i64 FIX_MIN = -(1l << 60);
static const i64 I64_MAX_V = 0x7fffffffffffffffL;
static const i64 I64_MIN_V = (i64)0x8000000000000000UL;

int main(int argc, char **argv) {
  (void)argv;
  CHECK(alien_lib_init() == 0);

  /* Fresh-process first-call NULL-pointer regression (Opus-R1-C1): call st2(buf, NULL, 3) BEFORE any error sets
   * the sticky slow-path gate, proving it bails out cleanly with -77 instead of SIGSEGV. */
  if (argc > 1) {
    u8 sbuf[8] = {42, 1, 2, 3, 4, 5, 6, 7};
    CHECK(alien_last_error() == 0);
    i64 ra = st2(sbuf, (void *)0, 3);
    CHECK(ra == -77);
    i64 rb = xa_lf_slow_st2(sbuf, (void *)0, 3);
    CHECK(rb == -77);
    say("W4D_ST2_OK\n", 11);
    return 0;
  }

  /* 1. R5u64 closed-network u64 mix + mod (full 64-bit unsigned high-bit values, Tier 1 zero-TC on fixnum inputs). */
  const i64 seeds[] = {0, 1, -1, 42, 0x7fffffffL, FIX_MAX, FIX_MIN, I64_MAX_V, I64_MIN_V};
  for (int i = 0; i < 7; i++) {
    for (int r = 0; r <= 4; r += 2) {
      PAR_FAST(w4d_u64_mix_mod, seeds[i], r, 100);
      PAR_FAST(w4d_u64_mix_mod, seeds[i], r, 999983);
    }
    PAR_FAST(w4d_u64_mix_mod, seeds[i], -1, 100);
    PAR_FAST(w4d_u64_mix_mod, seeds[i], 2, 0);
  }
  for (int i = 7; i < 9; i++) {
    PAR_BAIL(w4d_u64_mix_mod, seeds[i], 2, 100);
  }

  /* 1b. Opus-R2-M1 constant-divisor -O2 fast-arm shapes: (q<<3)-q (dk=7), (q<<3)+q (dk=9), and _c64_ (dk=2^60-1). */
  {
    const u64 K_MOD = 11400714819323198485UL;
    const u64 D_MAX = (1UL << 60) - 1UL;
    const u64 u_vals[] = {
      0UL, 1UL, 6UL, 7UL, 8UL, 9UL, 14UL, 18UL,
      D_MAX - 1UL, D_MAX, D_MAX + 1UL, D_MAX + 2UL,
      (1UL << 63), K_MOD, ~0UL
    };
    for (int i = 0; i < 15; i++) {
      u64 u = u_vals[i], x = u ^ K_MOD;
      PAR_FAST(w4d_u64_mod7, x);
      CHECK(w4d_u64_mod7(x) == (i64)(u % 7UL));
      PAR_FAST(w4d_u64_mod9, x);
      CHECK(w4d_u64_mod9(x) == (i64)(u % 9UL));
      PAR_FAST(w4d_u64_mod_max, x);
      CHECK(w4d_u64_mod_max(x) == (i64)(u % D_MAX));
    }
    const u64 x_raw[] = {0UL, 1UL, 7UL, D_MAX, D_MAX + 1UL, (1UL << 63), ~0UL};
    for (int i = 0; i < 7; i++) {
      u64 x = x_raw[i], u = x ^ K_MOD;
      PAR_FAST(w4d_u64_mod7, x);
      CHECK(w4d_u64_mod7(x) == (i64)(u % 7UL));
      PAR_FAST(w4d_u64_mod9, x);
      CHECK(w4d_u64_mod9(x) == (i64)(u % 9UL));
      PAR_FAST(w4d_u64_mod_max, x);
      CHECK(w4d_u64_mod_max(x) == (i64)(u % D_MAX));
    }
  }

  /* 2. 2-return multi-value helper + u32->i32 select narrowing (Tier 1 zero-TC on fixnum inputs). */
  for (int i = 0; i < 7; i++) {
    i32 oa[2] = {-1, -1}, ob[2] = {-1, -1};
    FAST_MARK(); i64 ra = w4d_mv_pair_hash(seeds[i], seeds[(i + 3) % 7], oa); FAST_CHK();
    i64 rb = xa_lf_slow_w4d_mv_pair_hash(seeds[i], seeds[(i + 3) % 7], ob);
    CHECK(ra == rb && oa[0] == ob[0] && oa[1] == ob[1]);
  }
  {
    i32 oa[2] = {-1, -1}, ob[2] = {-1, -1};
    FAST_MARK(); i64 ra = w4d_mv_pair_hash(I64_MAX_V, I64_MIN_V, oa); BAIL_CHK();
    i64 rb = xa_lf_slow_w4d_mv_pair_hash(I64_MAX_V, I64_MIN_V, ob);
    CHECK(ra == rb && oa[0] == ob[0] && oa[1] == ob[1]);
  }
  PAR_FAST(w4d_mv_pair_hash, 1, 2, (void *)0);

  /* 3. 3-return multi-value helper + Tier-2 bailout on BigInt input. */
  {
    i64 oa[2] = {0, 0}, ob[2] = {0, 0};
    { FAST_MARK(); i64 ra = w4d_mv_tri_split(12345, oa); FAST_CHK();
      i64 rb = xa_lf_slow_w4d_mv_tri_split(12345, ob);
      CHECK(ra == rb && ra == 168 && oa[0] == ob[0] && oa[1] == ob[1]); }
    { FAST_MARK(); i64 ra = w4d_mv_tri_split(-12345, oa); FAST_CHK();
      i64 rb = xa_lf_slow_w4d_mv_tri_split(-12345, ob);
      CHECK(ra == rb && oa[0] == ob[0] && oa[1] == ob[1]); }
    { FAST_MARK(); i64 ra = w4d_mv_tri_split(FIX_MAX + 1, oa); BAIL_CHK();
      i64 rb = xa_lf_slow_w4d_mv_tri_split(FIX_MAX + 1, ob);
      CHECK(ra == rb && oa[0] == ob[0] && oa[1] == ob[1]); }
    { FAST_MARK(); i64 ra = w4d_mv_tri_split(I64_MIN_V, oa); BAIL_CHK();
      i64 rb = xa_lf_slow_w4d_mv_tri_split(I64_MIN_V, ob);
      CHECK(ra == rb && oa[0] == ob[0] && oa[1] == ob[1]); }
  }

  /* 4. Binary search over uint32_t[] (midpoint convexity + directional widening, Tier 1 zero-TC). */
  {
    u32 arr[128];
    for (int i = 0; i < 128; i++) arr[i] = (u32)(64 * (i + 1));
    const i64 ns[] = {0, 1, 2, 7, 32, 65, 128, 1025};
    const i64 ts[] = {-1, 0, 1, 64, 65, 512, 8192, 8193};
    for (int i = 0; i < 8; i++)
      for (int j = 0; j < 8; j++)
        PAR_FAST(w4d_bsearch_u32, arr, ns[i], ts[j]);
    PAR_FAST(w4d_bsearch_u32, (void *)0, 10, 64);
  }

  /* 5. Nullable (p, n) 8-byte chunk + byte tail scan (imp + mask-rem, Tier 1 zero-TC). */
  {
    u8 buf[67];
    for (int i = 0; i < 67; i++) buf[i] = (u8)((i * 37 + 11) & 0xff);
    const i64 ls[] = {-1, 0, 1, 3, 7, 8, 9, 15, 16, 31, 32, 67, 70000};
    for (int i = 0; i < 13; i++) PAR_FAST(w4d_ptr_len_scan, buf, ls[i]);
    PAR_FAST(w4d_ptr_len_scan, (void *)0, 0);
    PAR_FAST(w4d_ptr_len_scan, (void *)0, 5);
  }

  /* 6. Constant-BigInt tag-6 fold (R1bt) + Tier-2 bailout on negative/BigInt inputs. */
  PAR_FAST(w4d_bigint_tag_bail, 0, 50);
  PAR_FAST(w4d_bigint_tag_bail, 42, 50);
  PAR_FAST(w4d_bigint_tag_bail, 99, 50);
  PAR_FAST(w4d_bigint_tag_bail, FIX_MAX, 50);
  PAR_BAIL(w4d_bigint_tag_bail, -1, 50);
  PAR_BAIL(w4d_bigint_tag_bail, FIX_MIN, 50);
  PAR_BAIL(w4d_bigint_tag_bail, FIX_MAX + 1, 50);
  PAR_BAIL(w4d_bigint_tag_bail, I64_MIN_V, 50);

  /* 7. 12-argument framed C-stack validator (Tier 1 zero-TC on fixnums, slow gate on out-of-fixnum). */
  PAR_FAST(w4d_args_12_sum, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12);
  PAR_FAST(w4d_args_12_sum, 100, -50, 200, -100, 300, -150, 400, -200, 500, -250, 600, -300);
  PAR_BAIL(w4d_args_12_sum, FIX_MAX + 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12);

  /* 8. 4x-unrolled int32 array diff (spilling register-arg leaf with early-exit guard, Tier 1 zero-TC). */
  {
    i32 a[65], b[65], pa[130], pb[130];
    for (int i = 0; i < 65; i++) { a[i] = i % 7; b[i] = (i % 5 == 0) ? (i % 7) + 1 : i % 7; }
    const i64 ns[] = {-1, 0, 1, 4, 5, 16, 17, 65};
    for (int k = 0; k < 8; k++) {
      for (int i = 0; i < 130; i++) pa[i] = pb[i] = -99;
      FAST_MARK(); i64 ca = w4d_unrolled_diff(ns[k], a, b, pa); FAST_CHK();
      i64 cb = xa_lf_slow_w4d_unrolled_diff(ns[k], a, b, pb);
      CHECK(ca == cb);
      for (int i = 0; i < 130; i++) CHECK(pa[i] == pb[i]);
    }
    PAR_FAST(w4d_unrolled_diff, 16, (void *)0, b, pa);
  }

  /* 9. Negative control (Tier 0) & st2 non-NULL fast-path parity. */
  CHECK(w4d_neg_u64_escape(0) == -3);
  CHECK(alien_last_error() == 0);
  {
    u8 sbuf[8] = {42, 1, 2, 3, 4, 5, 6, 7};
    PAR_FAST(st2, sbuf, sbuf, 3);
    PAR_FAST(st2, (void *)0, sbuf, 3);
    PAR_FAST(w4d_sel_bot, sbuf, 25, 7);
    PAR_FAST(w4d_sel_bot, sbuf, 5, 7);
    PAR_FAST(w4d_sel_bot, (void *)0, 25, 7);
    CHECK(w4d_sel_bot(sbuf, 25, 7) == 42 + 21);
    CHECK(w4d_sel_bot(sbuf, 5, 7) == 0);
    CHECK(w4d_sel_bot((void *)0, 25, 7) == -1);
  }

  say("W4D_OK\n", 7);
  return 0;
}
