/* bench/leaf_cabi/harness.c -- Section 6.3 timing harness of docs/ALIEN-LEAF-CABI-DESIGN.md. Linked with the Section
 * 6.1 kernels (plus arms.aln) built -O2 --lib --strict-c-abi --strict-types --caps ffi. Built with -DNEW_LAYOUT against a
 * Wave 4A-1 object whose xa_lf_slow_<c-sym> symbols are globalized (forced-slow arms), or without it against the
 * pre-Wave-4A-1 baseline object. Every arm's call is first checked against its expected result (exit 2 on a mismatch,
 * so no arm is timed unless it executes cleanly). Prints one line per arm: "ARM <name> <median_ps> <median_mtsc>
 * <min_ps>" (picoseconds and thousandths of a TSC tick per call, integers), each the median over REPS repetitions of
 * CALLS calls made through volatile function pointers, then BENCH_DONE. The cold-TLS arms (Section 6.3 arm (2)) also
 * print "PMU <name> <median_cycles> <threads>": the median over fresh threads of each thread's own first-call core
 * cycles from a per-thread perf_event counter (an empty enable / disable window subtracted; the counted window holds the
 * first call alone, never a clock read). Every pthread_create and pthread_join, every counter, and every first-call
 * result is checked: any failure exits 3 before BENCH_DONE. */
#define _GNU_SOURCE
#include <linux/perf_event.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <x86intrin.h>

int alien_lib_init(void);
const char *alien_last_error(void);
int64_t pkt_parse(void *, void *), add1_int_pure(int64_t), read_u8(void *), write_i32(void *, int64_t), noop_alloc(int64_t), buf_diff_32(void *, void *, void *, int32_t);
int64_t nest_run(int64_t);
uint64_t u64_mix(uint64_t, uint64_t), u64_hash_16(void *, int32_t), ptr_add(uint64_t, int64_t);
#ifdef NEW_LAYOUT
int64_t xa_lf_slow_pkt_parse(void *, void *), xa_lf_slow_add1_int_pure(int64_t), xa_lf_slow_read_u8(void *), xa_lf_slow_write_i32(void *, int64_t);
uint64_t xa_lf_slow_u64_mix(uint64_t, uint64_t), xa_lf_slow_ptr_add(uint64_t, int64_t);
#endif

static long CALLS = 5000000, REPS = 7;
static unsigned char buf[64] __attribute__((aligned(64)));
static int64_t out64; static int32_t w32; static int32_t da[16], db[16], dc[16];
static volatile uint64_t sink;

/* C -O3 comparators (noinline, called through pointers like the exports). */
__attribute__((noinline)) static int64_t c_pkt_parse(void *p, void *o) {
  if (!p || !o) return -1; unsigned char *b = p; uint32_t v = ((uint32_t)b[1] << 24) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 8) | b[4];
  *(int64_t *)o = (int64_t)b[0] + v; return 1; }
__attribute__((noinline)) static int64_t c_add1(int64_t x) { return x + 1; }
__attribute__((noinline)) static int64_t c_read_u8(void *p) { return p ? *(unsigned char *)p : -1; }
__attribute__((noinline)) static int64_t c_write_i32(void *p, int64_t v) { if (!p || v < INT32_MIN || v > INT32_MAX) return 0; *(int32_t *)p = (int32_t)v; return 1; }
__attribute__((noinline)) static uint64_t c_u64_mix(uint64_t a, uint64_t b) { uint64_t x = a + b; return ((x << 13) | (x >> 51)) * 11400714819323198485ULL; }
__attribute__((noinline)) static uint64_t c_ptr_add(uint64_t p, int64_t o) {
  uintptr_t uo = (uintptr_t)o; int ok = (o >= 0) ? (p <= UINTPTR_MAX - uo) : (p >= (uintptr_t)0 - uo); return ok ? p + uo : 9; }

static double now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }

typedef void (*loop_fn)(long n);
static const char *ONLY;
static void report(const char *name, loop_fn f) {
  double ns[64], cy[64];
  if (ONLY && strcmp(ONLY, name)) return;
  f(CALLS / 10);
  for (long r = 0; r < REPS; r++) {
    double t0 = now_ns(); uint64_t c0 = __rdtsc(); f(CALLS); uint64_t c1 = __rdtsc(); double t1 = now_ns();
    ns[r] = (t1 - t0) / CALLS; cy[r] = (double)(c1 - c0) / CALLS;
  }
  double mn = ns[0]; for (long r = 1; r < REPS; r++) if (ns[r] < mn) mn = ns[r];
  qsort(ns, REPS, sizeof(double), cmpd); qsort(cy, REPS, sizeof(double), cmpd);
  printf("ARM %s %.0f %.0f %.0f\n", name, ns[REPS / 2] * 1000.0, cy[REPS / 2] * 1000.0, mn * 1000.0); fflush(stdout);
}

#define LOOP(nm, expr) static void nm(long n) { uint64_t s = 0; for (long i = 0; i < n; i++) { s += (uint64_t)(expr); } sink = s; }
static int64_t (*volatile p_pkt)(void *, void *) = pkt_parse, (*volatile p_add1)(int64_t) = add1_int_pure, (*volatile p_rd)(void *) = read_u8;
static int64_t (*volatile p_wr)(void *, int64_t) = write_i32, (*volatile p_noop)(int64_t) = noop_alloc;
static int64_t (*volatile p_diff)(void *, void *, void *, int32_t) = buf_diff_32;
static uint64_t (*volatile p_mix)(uint64_t, uint64_t) = u64_mix, (*volatile p_hash)(void *, int32_t) = u64_hash_16, (*volatile p_padd)(uint64_t, int64_t) = ptr_add;
static int64_t (*volatile c_pkt)(void *, void *) = c_pkt_parse, (*volatile c_a1)(int64_t) = c_add1, (*volatile c_rd)(void *) = c_read_u8, (*volatile c_wr)(void *, int64_t) = c_write_i32;
static uint64_t (*volatile c_mix)(uint64_t, uint64_t) = c_u64_mix, (*volatile c_padd)(uint64_t, int64_t) = c_ptr_add;
LOOP(l_pkt, p_pkt(buf, &out64)) LOOP(l_add1, p_add1(i & 1023)) LOOP(l_rd, p_rd(buf)) LOOP(l_wr, p_wr(&w32, i & 1023))
LOOP(l_mix, p_mix((uint64_t)i | (1ULL << 61), (uint64_t)i << 3 | (1ULL << 63))) LOOP(l_noop, p_noop(i & 1023)) LOOP(l_hash, p_hash(buf, 16)) LOOP(l_diff, p_diff(da, db, dc, 8))
LOOP(c_l_pkt, c_pkt(buf, &out64)) LOOP(c_l_add1, c_a1(i & 1023)) LOOP(c_l_rd, c_rd(buf)) LOOP(c_l_wr, c_wr(&w32, i & 1023))
LOOP(c_l_mix, c_mix((uint64_t)i | (1ULL << 61), (uint64_t)i << 3 | (1ULL << 63)))
/* Section 6.3 arm (1): forced slow without dereferencing a noncanonical address. */
LOOP(l_add1_big, p_add1((1LL << 60) + (i & 7))) LOOP(c_l_add1_big, c_a1((1LL << 60) + (i & 7)))
LOOP(l_padd_hi, p_padd((1ULL << 56) + (uint64_t)(i & 1023), 8)) LOOP(c_l_padd_hi, c_padd((1ULL << 56) + (uint64_t)(i & 1023), 8))
/* Section 6.3 arm (4): the trapped error path (a NULL write traps and returns :on-error). */
LOOP(l_trap, p_wr(0, 1))
#ifdef NEW_LAYOUT
static int64_t (*volatile s_pkt)(void *, void *) = xa_lf_slow_pkt_parse, (*volatile s_add1)(int64_t) = xa_lf_slow_add1_int_pure, (*volatile s_rd)(void *) = xa_lf_slow_read_u8;
static int64_t (*volatile s_wr)(void *, int64_t) = xa_lf_slow_write_i32;
static uint64_t (*volatile s_mix)(uint64_t, uint64_t) = xa_lf_slow_u64_mix;
LOOP(s_l_pkt, s_pkt(buf, &out64)) LOOP(s_l_add1, s_add1(i & 1023)) LOOP(s_l_rd, s_rd(buf)) LOOP(s_l_wr, s_wr(&w32, i & 1023))
LOOP(s_l_mix, s_mix((uint64_t)i | (1ULL << 61), (uint64_t)i << 3 | (1ULL << 63)))
#endif

/* Section 6.3 arm (3): exports called from inside a C callback that an Alien export invoked (the nested reentrant
 * entry: nest_run(n) -> bench_nest(n), an outer Alien frame live on the thread). Modes: 0 the leaf read_u8 through its
 * c-sym, 1 the declined noop_alloc, 2 the forced-slow xa_lf_slow_read_u8 (Wave 4A-1 objects only). */
static volatile int nest_mode;
static int64_t (*volatile p_nest)(int64_t) = nest_run;
int64_t bench_nest(int64_t n) {
  uint64_t s = 0;
  if (nest_mode == 0) for (int64_t i = 0; i < n; i++) s += (uint64_t)p_rd(buf);
  else if (nest_mode == 1) for (int64_t i = 0; i < n; i++) s += (uint64_t)p_noop(i & 1023);
#ifdef NEW_LAYOUT
  else for (int64_t i = 0; i < n; i++) s += (uint64_t)s_rd(buf);
#endif
  sink = s; return (int64_t)(s & 1);
}
static void l_nest_rd(long n) { nest_mode = 0; sink += (uint64_t)p_nest(n); }
static void l_nest_noop(long n) { nest_mode = 1; sink += (uint64_t)p_nest(n); }
#ifdef NEW_LAYOUT
static void s_l_nest_rd(long n) { nest_mode = 2; sink += (uint64_t)p_nest(n); }
#endif

/* Every timed call returns its expected value first (the arm executes cleanly): 0, or the failing check's number. */
static int verify(void) {
  int64_t o1 = 0, o2 = 0;
  if (p_pkt(buf, &o1) != 1 || c_pkt(buf, &o2) != 1 || o1 != o2) return 1;
  if (p_add1(5) != 6 || p_add1((1LL << 60) + 3) != (1LL << 60) + 4) return 2;
  if (p_rd(buf) != buf[0] || p_rd(0) != -1) return 3;
  if (p_wr(&w32, 77) != 1 || w32 != 77) return 4;
  uint64_t ma = 5 | (1ULL << 61), mb = 40 | (1ULL << 63);
  if (p_mix(ma, mb) != c_mix(ma, mb)) return 5;
  if (p_noop(3) != 1) return 6;
  if (p_hash(buf, 16) == 0 || p_diff(da, db, dc, 8) != 8) return 7;
  if (p_padd((1ULL << 56) + 5, 8) != c_padd((1ULL << 56) + 5, 8) || p_padd((1ULL << 56) + 5, 8) != (1ULL << 56) + 13) return 8;
  if (p_wr(0, 1) != 0 || !alien_last_error()) return 9;
  nest_mode = 0; if (p_nest(3) != (int64_t)(((uint64_t)buf[0] * 3) & 1)) return 10;
  nest_mode = 1; if (p_nest(2) < 0) return 11;
#ifdef NEW_LAYOUT
  if (s_pkt(buf, &o1) != 1 || s_add1(5) != 6 || s_rd(buf) != buf[0] || s_wr(&w32, 9) != 1 || s_mix(ma, mb) != c_mix(ma, mb)) return 12;
  nest_mode = 2; if (p_nest(3) != (int64_t)(((uint64_t)buf[0] * 3) & 1)) return 13;
#endif
  return 0;
}

/* Section 6.3 arm (2): the first export call on a fresh thread (cold TLS), k = 0 read_u8 (expects buf[0]), k = 1
 * noop_alloc(3) (expects 1). Pass 1 (wall clock): two clock reads around the first call. Pass 2 (PMU): each fresh thread
 * opens its own cycles counter (user + kernel, as perf stat counts), runs one discarded enable / disable window (so the
 * counter's syscall path is warm in both measured windows), measures an empty window, then the window around its first
 * call with no clock read inside it (Sol R3-M1), so both measured windows differ only by the call; its sample is the
 * difference (a cheap call can still come out slightly negative from syscall-path jitter, so the median over the threads
 * is reported). Each slot records the result check, so a failed create / join / counter read / result is seen. */
#define COLD_T 2000
struct cold_slot { int k, pmu, ok; double ns; int64_t cy; };
static int64_t pmu_window(int fd) { uint64_t c = 0; if (ioctl(fd, PERF_EVENT_IOC_DISABLE, 0) != 0 || read(fd, &c, sizeof c) != (ssize_t)sizeof c) return -1; return (int64_t)c; }
static uint64_t first_call(int k) { return k ? (uint64_t)p_noop(3) : (uint64_t)p_rd(buf); }
static void *fresh(void *arg) {
  struct cold_slot *s = arg; uint64_t v; int counted = 1;
  if (s->pmu) {
    int fd; int64_t c0 = 0, c1;
    struct perf_event_attr a; memset(&a, 0, sizeof a); a.size = sizeof a; a.type = PERF_TYPE_HARDWARE; a.config = PERF_COUNT_HW_CPU_CYCLES; a.disabled = 1; a.exclude_hv = 1;
    fd = (int)syscall(SYS_perf_event_open, &a, 0, -1, -1, 0);
    if (fd < 0 || ioctl(fd, PERF_EVENT_IOC_RESET, 0) != 0 || ioctl(fd, PERF_EVENT_IOC_ENABLE, 0) != 0 || pmu_window(fd) < 0
        || ioctl(fd, PERF_EVENT_IOC_RESET, 0) != 0 || ioctl(fd, PERF_EVENT_IOC_ENABLE, 0) != 0 || (c0 = pmu_window(fd)) < 0
        || ioctl(fd, PERF_EVENT_IOC_RESET, 0) != 0 || ioctl(fd, PERF_EVENT_IOC_ENABLE, 0) != 0) { if (fd >= 0) close(fd); s->ok = 0; return 0; }
    v = first_call(s->k);
    c1 = pmu_window(fd); close(fd);
    s->cy = c1 - c0; counted = c1 >= 0;
  } else {
    double t0 = now_ns();
    v = first_call(s->k);
    double t1 = now_ns();
    s->ns = t1 - t0;
  }
  s->ok = (v == (s->k ? 1u : (uint64_t)buf[0])) && counted; sink += v;
  return 0;
}
static int cmpi(const void *a, const void *b) { int64_t x = *(const int64_t *)a, y = *(const int64_t *)b; return x < y ? -1 : x > y; }
/* Run COLD_T fresh threads one after another; 0 when every create, join, counter and result checks out, else 3. */
static int cold_pass(int k, int pmu, double *ns, int64_t *cy) {
  for (int t = 0; t < COLD_T; t++) {
    struct cold_slot s = {k, pmu, 0, 0.0, 0}; pthread_t th; int e = pthread_create(&th, 0, fresh, &s);
    if (e != 0) { printf("COLD_FAIL pthread_create %d at trial %d\n", e, t); return 3; }
    if ((e = pthread_join(th, 0)) != 0) { printf("COLD_FAIL pthread_join %d at trial %d\n", e, t); return 3; }
    if (!s.ok) { printf("COLD_FAIL %s at trial %d\n", pmu ? "PMU counter or first-call result" : "first-call result", t); return 3; }
    ns[t] = s.ns; cy[t] = s.cy;
  }
  return 0;
}
static int cold_tls(int k, const char *name) {
  static double ns[COLD_T]; static int64_t cy[COLD_T]; int r;
  if (ONLY && strcmp(ONLY, name)) return 0;
  if ((r = cold_pass(k, 0, ns, cy)) != 0) return r;
  qsort(ns, COLD_T, sizeof(double), cmpd);
  printf("ARM %s %.0f 0 %.0f\n", name, ns[COLD_T / 2] * 1000.0, ns[0] * 1000.0);
  if ((r = cold_pass(k, 1, ns, cy)) != 0) return r;
  qsort(cy, COLD_T, sizeof(int64_t), cmpi);
  printf("PMU %s %lld %d\n", name, (long long)cy[COLD_T / 2], COLD_T); fflush(stdout);
  return 0;
}

int main(int argc, char **argv) {
  if (argc > 1) CALLS = atol(argv[1]);
  if (argc > 2) REPS = atol(argv[2]);
  if (argc > 3) ONLY = argv[3]; /* time one arm only (for an external cycle counter) */
  for (int i = 0; i < 64; i++) buf[i] = (unsigned char)(i * 13 + 1);
  for (int i = 0; i < 16; i++) { da[i] = i * 1000; db[i] = i * 7; }
  if (alien_lib_init() != 0) return 1;
  { int v = verify(); if (v) { printf("VERIFY_FAIL %d\n", v); return 2; } }
  report("pkt_parse/leaf", l_pkt); report("add1_int_pure/leaf", l_add1); report("read_u8/leaf", l_rd); report("write_i32/leaf", l_wr);
  report("u64_mix/leaf", l_mix); report("noop_alloc/cs", l_noop); report("u64_hash_16/cs", l_hash); report("buf_diff_32/cs", l_diff);
  report("pkt_parse/c", c_l_pkt); report("add1_int_pure/c", c_l_add1); report("read_u8/c", c_l_rd); report("write_i32/c", c_l_wr); report("u64_mix/c", c_l_mix);
#ifdef NEW_LAYOUT
  report("pkt_parse/slow", s_l_pkt); report("add1_int_pure/slow", s_l_add1); report("read_u8/slow", s_l_rd); report("write_i32/slow", s_l_wr); report("u64_mix/slow", s_l_mix);
#endif
  report("arm1_add1_2p60/cs", l_add1_big); report("arm1_add1_2p60/c", c_l_add1_big);
  report("arm1_ptr_add_2p56/cs", l_padd_hi); report("arm1_ptr_add_2p56/c", c_l_padd_hi);
  { long keep = CALLS; CALLS = CALLS / 10; report("arm4_trap_null_write/cs", l_trap); CALLS = keep; }
  report("arm3_nested_read_u8/leaf", l_nest_rd); report("arm3_nested_noop_alloc/cs", l_nest_noop);
#ifdef NEW_LAYOUT
  report("arm3_nested_read_u8/slow", s_l_nest_rd);
#endif
  if (cold_tls(0, "arm2_cold_tls_read_u8/cs") != 0 || cold_tls(1, "arm2_cold_tls_noop_alloc/cs") != 0) return 3;
  printf("BENCH_DONE\n");
  return 0;
}
