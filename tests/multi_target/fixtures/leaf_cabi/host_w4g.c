/* tests/multi_target/fixtures/leaf_cabi/host_w4g.c
 * Live fast-vs-slow parity harness for the untagged Tier-1 leaf fixture `pc_w4g.aln` (raw `c-ptr` carriers, R12 shift
 * cancellation, R13 induction descale). Runs on glibc x86-64 and on freestanding AArch64 (-DFREESTANDING under
 * qemu-aarch64, where a pthread_getspecific counter proves zero TC lookups on every fast call and real slow-path
 * bailouts on the Tier-2 export). Every export is checked against a C reference and its globalized slow path, on
 * pointers straddling the 2^56 entry bound. Prints "W4G_OK". */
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
D2(i64, w4g_chase, void *, i32)
D2(i64, w4g_pkt, void *, void *)
D2(i64, w4g_stride, void *, i32)
D1(i64, w4g_ptr_id, void *)
D2(i64, w4g_ptr_diff, void *, void *)
D2(i64, w4g_wr, void *, i64)
D2(i64, w4g_mix, void *, i32)
typedef void *P;
i64 w4g_many(P, P, P, P, P, P, P, P, P, P); i64 xa_lf_slow_w4g_many(P, P, P, P, P, P, P, P, P, P);
i64 w4g_pick(P, P, P, P, P, P, P, P, P, P); i64 xa_lf_slow_w4g_pick(P, P, P, P, P, P, P, P, P, P);

#define CHECK(e) do { if (!(e)) return __LINE__; } while (0)
#define PAR_FAST(fn, ...) do { \
    FAST_MARK(); i64 a_ = fn(__VA_ARGS__); FAST_CHK(); CHECK(alien_last_error() == 0); \
    i64 b_ = xa_lf_slow_##fn(__VA_ARGS__); CHECK(alien_last_error() == 0); \
    CHECK(a_ == b_); \
  } while (0)

static u8 buf[8192] __attribute__((aligned(16)));

static i64 ref_chase(const u8 *p, i64 n) {
  i64 acc = 0;
  for (i64 i = 0; i < n; i++) {
    u32 w = (u32)p[4 * i] | ((u32)p[4 * i + 1] << 8) | ((u32)p[4 * i + 2] << 16) | ((u32)p[4 * i + 3] << 24);
    acc = (acc + ((w & 65535u) ^ ((w >> 16) & 4095u))) & 4294967295l;
  }
  return acc;
}
static i64 ref_mix(const u8 *p, i64 n) { u64 acc = 0; for (i64 i = 0; i < n; i++) acc = ((acc << 3) + p[i]) & ((1ul << 60) - 1); return (i64)acc; }
static i64 ref_stride(const u8 *p, i64 n) { i64 acc = 0; for (i64 i = 0; i < n; i += 3) acc += p[2 * i]; return acc; }

int main(void) {
  CHECK(alien_lib_init() == 0);
  for (int i = 0; i < 8192; i++) buf[i] = (u8)(i * 37 + (i >> 3) + 11);
  /* Pointers below and at/above the 2^56 entry bound (the bound itself goes to the slow path). */
  P ps[] = {(P)0, (P)1, (P)8, (P)buf, (P)0x00ffffffffffff00ul, (P)0x00fffffffffffffful, (P)0x0100000000000000ul, (P)0x7ffffffffffffff8ul};
  const int np = (int)(sizeof(ps) / sizeof(ps[0]));

  /* 1. w4g_chase across the small-n, unrolled and remainder loops, plus the -1 arms. */
  for (i32 n = 0; n <= 300; n += 7) { PAR_FAST(w4g_chase, buf, n); CHECK(w4g_chase(buf, n) == ref_chase(buf, n)); }
  PAR_FAST(w4g_chase, buf, 2048); CHECK(w4g_chase(buf, 2048) == ref_chase(buf, 2048));
  PAR_FAST(w4g_chase, buf, -1); PAR_FAST(w4g_chase, (P)0, 5); CHECK(w4g_chase(buf, 65537) == -1);

  /* 2. w4g_pkt. */
  {
    i64 o1 = 0, o2 = 0;
    FAST_MARK(); i64 r1 = w4g_pkt(buf, &o1); FAST_CHK();
    i64 r2 = xa_lf_slow_w4g_pkt(buf, &o2);
    CHECK(r1 == 1 && r2 == 1 && o1 == o2);
    CHECK(o1 == (i64)buf[0] + (i64)(((u32)buf[1] << 24) | ((u32)buf[2] << 16) | ((u32)buf[3] << 8) | (u32)buf[4]));
    PAR_FAST(w4g_pkt, (P)0, &o1); PAR_FAST(w4g_pkt, buf, (P)0);
  }

  /* 3. w4g_many: ten pointers (stack-passed on every ABI), every null position. */
  PAR_FAST(w4g_many, buf, buf + 1, buf + 2, buf + 3, buf + 4, buf + 5, buf + 6, buf + 7, buf + 8, buf + 9);
  CHECK(w4g_many(buf, buf, buf, buf, buf, buf, buf, buf, buf, buf) ==
        (i64)buf[0] + buf[1] + buf[2] + buf[3] + buf[4] + buf[5] + buf[6] + buf[7] + buf[8] + buf[9]);
  PAR_FAST(w4g_many, buf, buf, buf, buf, buf, buf, buf, buf, buf, (P)0);
  PAR_FAST(w4g_many, (P)0, buf, buf, buf, buf, buf, buf, buf, buf, buf);
  PAR_FAST(w4g_many, buf, buf, buf, buf, buf, buf, (P)0, buf, buf, buf);

  /* 4. w4g_stride. */
  for (i32 n = 0; n <= 1000; n += 13) { PAR_FAST(w4g_stride, buf + 1, n); CHECK(w4g_stride(buf + 1, n) == ref_stride(buf + 1, n)); }
  PAR_FAST(w4g_stride, buf, 1001);

  /* 5./6. w4g_ptr_id and w4g_ptr_diff over in-range pointers (fast), and the slow path at/above 2^56. */
  for (int i = 0; i < np; i++) {
    i64 a = w4g_ptr_id(ps[i]), b = xa_lf_slow_w4g_ptr_id(ps[i]);
    CHECK(a == b);
    if ((u64)ps[i] < (1ul << 56)) { CHECK(a == (i64)ps[i]); PAR_FAST(w4g_ptr_id, ps[i]); }
    for (int j = 0; j < np; j++) {
      CHECK(w4g_ptr_diff(ps[i], ps[j]) == xa_lf_slow_w4g_ptr_diff(ps[i], ps[j]));
      if ((u64)ps[i] < (1ul << 56) && (u64)ps[j] < (1ul << 56)) { PAR_FAST(w4g_ptr_diff, ps[i], ps[j]); CHECK(w4g_ptr_diff(ps[i], ps[j]) == (i64)ps[j] - (i64)ps[i]); }
    }
  }

  /* 7. w4g_wr: fast in-range store, Tier-2 bailout on an out-of-range i32, null pointer arm. */
  {
    i32 w[4] = {0, 0, 0, 0};
    FAST_MARK(); i64 r1 = w4g_wr(w, -12345); FAST_CHK(); CHECK(r1 == 1 && w[1] == -12345);
    FAST_MARK(); r1 = w4g_wr(w, 1l << 40); BAIL_CHK();
    i64 r2 = xa_lf_slow_w4g_wr(w, 1l << 40);
    CHECK(r1 == r2 && w[1] == -12345);
    (void)xa_lf_slow_w4g_ptr_id(buf); /* clear the pending error so rt_lib_err_active returns to 0 */
    PAR_FAST(w4g_wr, (P)0, 5);
  }

  /* 8. w4g_pick: the tenth pointer is stack-passed and raw-ptr56. A null first pointer returns it undereferenced, so a
   * stack pointer >= 2^56 must take the entry's 56-bit check to the slow path (BAIL_CHK counts the slow path's TC
   * lookups on AArch64) and still return the exact value; below the bound the call stays fast. */
  {
    P bad = (P)(1ul << 56), top = (P)0x7ffffffffffffff8ul;
    FAST_MARK(); i64 r1 = w4g_pick(0, 0, 0, 0, 0, 0, 0, 0, 0, buf); FAST_CHK(); CHECK(r1 == (i64)buf);
    PAR_FAST(w4g_pick, buf, buf, buf, buf, buf, buf, buf, buf, buf, buf + 5); CHECK(w4g_pick(buf, 0, 0, 0, 0, 0, 0, 0, 0, buf + 5) == buf[5]);
    FAST_MARK(); r1 = w4g_pick(0, 0, 0, 0, 0, 0, 0, 0, 0, bad); BAIL_CHK();
    CHECK(r1 == (i64)(1ul << 56) && r1 == xa_lf_slow_w4g_pick(0, 0, 0, 0, 0, 0, 0, 0, 0, bad));
    FAST_MARK(); r1 = w4g_pick(0, 0, 0, 0, 0, 0, 0, 0, 0, top); BAIL_CHK(); CHECK(r1 == (i64)top);
    /* A bad pointer in an earlier stack slot bails too (w4g_many's tenth pointer is never reached on the slow path's null arm). */
    FAST_MARK(); r1 = w4g_many(0, buf, buf, buf, buf, buf, buf, buf, buf, bad); BAIL_CHK(); CHECK(r1 == -1);
    FAST_MARK(); r1 = w4g_ptr_id(bad); BAIL_CHK(); CHECK(r1 == (i64)(1ul << 56));
  }

  /* 9. w4g_mix: the tagged accumulator wraps past 64 bits every few steps; the raw loop carrier must match exactly. */
  for (i32 n = 0; n <= 4096; n += 97) { PAR_FAST(w4g_mix, buf, n); CHECK(w4g_mix(buf, n) == ref_mix(buf, n)); }
  PAR_FAST(w4g_mix, buf, 4097); PAR_FAST(w4g_mix, (P)0, 3);

  say("W4G_OK\n", 7);
  return 0;
}
