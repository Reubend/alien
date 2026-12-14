/* tests/multi_target/fixtures/leaf_cabi/host_w4e.c
 * Live fast-vs-slow parity harness for Wave 4E Leaf C-ABI fixture `pc_w4e.aln`.
 * Runs on glibc x86-64 (Linux SysV gs:, Linux --lib-tc=r15, Android tc-r15) and freestanding AArch64
 * (-DFREESTANDING under qemu-aarch64 with pthread_getspecific counter proving zero TC lookups on fast calls
 * and real slow-path bailouts on Tier-2 fallback paths). Prints "W4E_OK". */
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
static unsigned r0_;
#define FAST_MARK() do { r0_ = tls_reads; } while (0)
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
#define D7(R, n, A, B, C, D, E, F, G) R n(A, B, C, D, E, F, G); R xa_lf_slow_##n(A, B, C, D, E, F, G);
#define D8(R, n) R n(i64,i64,i64,i64,i64,i64,i64,i64); R xa_lf_slow_##n(i64,i64,i64,i64,i64,i64,i64,i64);

D2(i64, w4e_u64_range_partition, i64, i64)
D3(i64, w4e_struct_encode, i64, i64, void *)
D7(i64, w4e_sketch_query, void *, i64, i64, i64, i64, i64, void *)
D4(i64, w4e_verify_codes, i64, i64, i64, i64)
D8(i64, w4e_bool_decide)
D2(i64, w4e_guarded_div, i64, i64)
D3(i64, w4e_r8nc_fast_write, void *, i64, void *)
D4(i64, w4e_aligned_tier1, i64, i64, i64, i64)
i64 w4e_neg_err_stub(void *, i64);
i64 w4e_neg_mixed_sort(i64, i64);
i64 w4e_r7b_sib_false(i64);

#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); FAST_CHK(); CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_); \
  } while (0)
#define PAR_BAIL(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); BAIL_CHK(); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); \
    CHECK(a_ == b_); \
  } while (0)

static const i64 FIX_MAX = (1l << 60) - 1;
static const i64 FIX_MIN = -(1l << 60);

int main(void) {
  CHECK(alien_lib_init() == 0);
#if defined(__x86_64__)
  CHECK((((u64)&w4e_aligned_tier1) & 15ul) == 0ul);
  CHECK((((u64)&w4e_u64_range_partition) & 15ul) == 0ul);
#endif

  /* 1. w4e_u64_range_partition: R5u64a + R5s (cons lo hi) SRA, zero bailout on all valid fixnum inputs. */
  {
    const i64 shards[] = {-1, 0, 1, 2, 3, 7, 16, 100, 1024, 65535};
    const i64 keys[] = {FIX_MIN, -1000000000l, -1, 0, 1, 42, 1000000000l, FIX_MAX};
    for (int i = 0; i < 10; i++)
      for (int j = 0; j < 8; j++)
        PAR_FAST(w4e_u64_range_partition, shards[i], keys[j]);
    /* Full 64-bit boundary inputs outside 61-bit fixnum range cleanly bail on trampoline with exact parity. */
    PAR_BAIL(w4e_u64_range_partition, 100, (-9223372036854775807l - 1l));
    PAR_BAIL(w4e_u64_range_partition, 100, 9223372036854775807l);
  }

  /* 2. w4e_struct_encode: R5s immutable struct SRA fast path + R8nc slow-arm bailout. */
  {
    i64 a = 0, b = 0;
    const i64 vs[] = {0, 10, 0x123456, 0xa82f30ea};
    const i64 refs[] = {0, 10, 0x123400, 0xa82f3000};
    for (int i = 0; i < 4; i++) {
      FAST_MARK(); i64 r1 = w4e_struct_encode(vs[i], refs[i], &a); FAST_CHK();
      i64 r2 = xa_lf_slow_w4e_struct_encode(vs[i], refs[i], &b);
      CHECK(r1 == r2 && a == b && r1 >= 1 && r1 <= 4);
    }
    PAR_FAST(w4e_struct_encode, 10, 5, 0);
    /* Negative fixnum stays fast; >61-bit input bails to slow path with exact parity. */
    FAST_MARK(); i64 r1 = w4e_struct_encode(-5, 10, &a); FAST_CHK();
    i64 r2 = xa_lf_slow_w4e_struct_encode(-5, 10, &b);
    CHECK(r1 == r2 && a == b);
    FAST_MARK(); r1 = w4e_struct_encode(FIX_MAX + 1, 10, &a); BAIL_CHK();
    r2 = xa_lf_slow_w4e_struct_encode(FIX_MAX + 1, 10, &b);
    CHECK(r1 == r2 && a == b);
  }

  /* 3. w4e_sketch_query: pow2 4-row unrolled (3*w SR-lin) + generic loop (rule g + coinductive wwalk) + 7 params. */
  {
    u32 tbl[256];
    for (u32 i = 0; i < 256; i++) tbl[i] = (i * 17u + 3u) & 255u;
    i32 o1 = -1, o2 = -1;
    FAST_MARK(); i64 r1 = w4e_sketch_query(tbl, 256 * 4, 16, 4, 1000, 42, &o1); FAST_CHK();
    i64 r2 = xa_lf_slow_w4e_sketch_query(tbl, 256 * 4, 16, 4, 1000, 42, &o2);
    CHECK(r1 == 0 && r2 == 0 && o1 == o2);
    FAST_MARK(); r1 = w4e_sketch_query(tbl, 256 * 4, 13, 5, 1000, 999, &o1); FAST_CHK();
    r2 = xa_lf_slow_w4e_sketch_query(tbl, 256 * 4, 13, 5, 1000, 999, &o2);
    CHECK(r1 == 0 && r2 == 0 && o1 == o2);
    PAR_FAST(w4e_sketch_query, 0, 256 * 4, 16, 4, 1000, 42, &o1);
    PAR_FAST(w4e_sketch_query, tbl, 16, 16, 4, 1000, 42, &o1);
  }

  /* 4. w4e_verify_codes: R3-eq fixnum-constant equality ret-select diamond (Tier 1). */
  PAR_FAST(w4e_verify_codes, 1, 1, 1, 0);
  PAR_FAST(w4e_verify_codes, 1, 0, 0, 1);
  PAR_FAST(w4e_verify_codes, 2, 1, 1, 1);
  PAR_FAST(w4e_verify_codes, 1, 1, 0, 2);
  PAR_FAST(w4e_verify_codes, 1, 0, 1, 2);
  PAR_FAST(w4e_verify_codes, 1, 1, 1, 3);
  PAR_FAST(w4e_verify_codes, 1, 1, 2, 3);
  PAR_FAST(w4e_verify_codes, 1, 1, 1, 4);

  /* 5. w4e_bool_decide: R7b multi-level nested l.select + 8 framed args (Tier 1). */
  PAR_FAST(w4e_bool_decide, 5, 50, 1, 0, 0, 0, 0, 0);
  PAR_FAST(w4e_bool_decide, 5, 50, 0, 10, 20, 0, 0, 0);
  PAR_FAST(w4e_bool_decide, 5, 50, 0, 10, 60, 0, 0, 0);
  PAR_FAST(w4e_bool_decide, 0, 50, 0, 0, 0, 7, 9, 4);
  PAR_FAST(w4e_bool_decide, 0, 50, 0, 0, 0, 7, 4, 9);

  /* 6. w4e_guarded_div: R9g W2 guard on fast path + real Tier-2 bailout -> :on-error -77 on divisor == 0. */
  PAR_FAST(w4e_guarded_div, 100, 7);
  PAR_FAST(w4e_guarded_div, -100, 7);
  PAR_FAST(w4e_guarded_div, 0, -3);
  {
    FAST_MARK(); i64 r1 = w4e_guarded_div(100, 0); BAIL_CHK();
    i64 r2 = xa_lf_slow_w4e_guarded_div(100, 0);
    CHECK(r1 == -77 && r2 == -77);
    (void)xa_lf_slow_w4e_aligned_tier1(0, 0, 0, 0); /* clear pending error so rt_lib_err_active returns to 0 */
  }

  /* 7. w4e_r8nc_fast_write + w4e_neg_err_stub. */
  {
    u8 msg[25] = "hello_wave4e_slow_path!!";
    i64 a = 0, b = 0;
    FAST_MARK(); i64 r1 = w4e_r8nc_fast_write(msg, 10, &a); FAST_CHK();
    i64 r2 = xa_lf_slow_w4e_r8nc_fast_write(msg, 10, &b);
    CHECK(r1 == 0 && r2 == 0 && a == 20 && b == 20);
    FAST_MARK(); r1 = w4e_r8nc_fast_write(msg, 20, &a); BAIL_CHK();
    r2 = xa_lf_slow_w4e_r8nc_fast_write(msg, 20, &b);
    CHECK(r1 == 1 && r2 == 1 && a == 20 && b == 20);
    CHECK(w4e_neg_err_stub(0, 5) == -1);
    CHECK(w4e_neg_err_stub(msg, 5000) == -2);
    CHECK(w4e_neg_err_stub(msg, 12) == 12);
  }

  /* 8. w4e_aligned_tier1. */
  PAR_FAST(w4e_aligned_tier1, 10, 20, 30, 12);
  PAR_FAST(w4e_aligned_tier1, -500, 1234, -77, 99);
  PAR_FAST(w4e_aligned_tier1, 2000000, 1, 2, 3);

  /* 9. w4e_neg_mixed_sort (Opus R1 C1 pin: mixed-sort join stays Tier 0 with exact semantics). */
  CHECK(w4e_neg_mixed_sort(2, -5) == -1);
  CHECK(w4e_neg_mixed_sort(100, 0) == -26);
  CHECK(w4e_neg_mixed_sort(100, 5) == 50);

  /* 10. w4e_r7b_sib_false (Sol R1 H1 pin: sibling select false arm stays 0, never 7 -> true). */
  FAST_MARK();
  CHECK(w4e_r7b_sib_false(0) == 0 && w4e_r7b_sib_false(1) == 1 && w4e_r7b_sib_false(2) == 1 && w4e_r7b_sib_false(99) == 0);
  FAST_CHK();

  say("W4E_OK\n", 7);
  return 0;
}
