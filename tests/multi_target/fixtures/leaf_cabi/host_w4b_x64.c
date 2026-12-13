/* tests/multi_target/fixtures/leaf_cabi/host_w4b_x64.c -- Live x86-64 C host for Wave 4B-1 / 4B-2 Tests #13a, #13b,
 * #13c, #13d, and #13g (Section 3.2 counterfactual gate). Globalized symbols: rt_lib_err_active, rt_lib_tc_key,
 * rt_lib_tc_count, rt_has_fsgsbase, xa_lf_slow_w4b_leaf_read, xfn_1. Compile with -DFORCE_NO_FSGSBASE=1 to interpose
 * getauxval(AT_HWCAP2) and exercise the non-FSGSBASE arch_prctl path (asserting rt_has_fsgsbase == 0), and with
 * -DMODE_R15=1 or -DMODE_ANDROID=1 when the object pins r15 as TC so the forced-slow body-entry witness reads live
 * 320(%r15) instead of %gs:320. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/auxv.h>
#include <sys/mman.h>
#include <unistd.h>

#if defined(FORCE_NO_FSGSBASE) && FORCE_NO_FSGSBASE
unsigned long getauxval(unsigned long type) {
  typedef unsigned long (*fn_t)(unsigned long);
  static fn_t real_fn;
  if (!real_fn) real_fn = (fn_t)dlsym(RTLD_NEXT, "getauxval");
  unsigned long v = real_fn ? real_fn(type) : 0UL;
  if (type == AT_HWCAP2) return v & ~2UL;
  return v;
}
#endif

int alien_lib_init(void), alien_lib_thread_detach(void), alien_lib_shutdown(void);
const char *alien_last_error(void);
int64_t w4b_leaf_read(void *), xa_lf_slow_w4b_leaf_read(void *);
int64_t w4b_leaf_write(void *, int64_t), w4b_nonleaf_alloc(int64_t), w4b_trap_err(int64_t);
int64_t w4b_probe_entry(int64_t), w4b_nest_with_cleanup(int64_t), w4b_nest_try(int64_t);
int64_t w4b_inner_cstr(const char *), w4b_reg_cbs(void), w4b_actor_run(int64_t);
uint64_t w4b_leaf_mix(uint64_t, uint64_t);
extern void xfn_1(void);

extern int64_t rt_lib_err_active;
extern uint64_t rt_lib_tc_key;
extern int64_t rt_lib_tc_count;
extern int64_t rt_has_fsgsbase;

static int64_t (*g_cb_ok)(int64_t), (*g_cb_trap)(int64_t);
static unsigned char g_buf[16] = {73, 19, 27, 41};
static int g_probe_fail;
static int g_probe_calls;
static volatile int g_concurrent_phase;

/* True forced-slow target body-entry witness (Section 3.2 / Test #13g): patches the single `callq xfn_1` inside
 * `xa_lf_slow_w4b_leaf_read` at startup to enter this naked stub, which reads LIVE TC[320] directly from `%gs:320`
 * (gs mode) or `320(%r15)` (r15 mode) at the exact moment the forced-slow target body begins executing, verifies
 * `TC[320] == 3` (never `2`), and tail-jumps to unmodified `xfn_1` with all registers and flags preserved. The fast
 * leaf `w4b_leaf_read` / `xa_lf_fast_w4b_leaf_read` is untouched and carries zero TC dependency. */
volatile int64_t g_slow_witness_calls;
volatile int64_t g_slow_witness_bad;
volatile int64_t g_slow_witness_last_sb;
extern void w4b_x64_slow_witness_stub(void);

#if defined(MODE_R15) || defined(MODE_ANDROID)
__asm__(
  ".text\n"
  ".globl w4b_x64_slow_witness_stub\n"
  "w4b_x64_slow_witness_stub:\n"
  "  pushfq\n"
  "  pushq %rax\n"
  "  movq 320(%r15), %rax\n"
  "  movq %rax, g_slow_witness_last_sb(%rip)\n"
  "  lock incq g_slow_witness_calls(%rip)\n"
  "  cmpq $3, %rax\n"
  "  je 1f\n"
  "  lock incq g_slow_witness_bad(%rip)\n"
  "1:\n"
  "  popq %rax\n"
  "  popfq\n"
  "  jmp xfn_1\n"
);
#else
__asm__(
  ".text\n"
  ".globl w4b_x64_slow_witness_stub\n"
  "w4b_x64_slow_witness_stub:\n"
  "  pushfq\n"
  "  pushq %rax\n"
  "  movq %gs:320, %rax\n"
  "  movq %rax, g_slow_witness_last_sb(%rip)\n"
  "  lock incq g_slow_witness_calls(%rip)\n"
  "  cmpq $3, %rax\n"
  "  je 1f\n"
  "  lock incq g_slow_witness_bad(%rip)\n"
  "1:\n"
  "  popq %rax\n"
  "  popfq\n"
  "  jmp xfn_1\n"
);
#endif

static int install_slow_witness(void) {
  unsigned char *fn = (unsigned char *)(uintptr_t)xa_lf_slow_w4b_leaf_read;
  uintptr_t target = (uintptr_t)xfn_1;
  uintptr_t stub = (uintptr_t)w4b_x64_slow_witness_stub;
  unsigned char *hit = NULL;
  int hits = 0;
  for (size_t off = 0; off < 4096; off++) {
    if (fn[off] == 0xe8) {
      int32_t rel = 0;
      memcpy(&rel, fn + off + 1, 4);
      uintptr_t dst = (uintptr_t)(fn + off + 5) + (intptr_t)rel;
      if (dst == target) {
        hit = fn + off;
        hits++;
      }
    }
  }
  if (hits != 1 || !hit) return -1;
  intptr_t new_rel = (intptr_t)stub - (intptr_t)(hit + 5);
  if (new_rel < INT32_MIN || new_rel > INT32_MAX) return -2;
  long pg = sysconf(_SC_PAGESIZE);
  if (pg <= 0) pg = 4096;
  uintptr_t p0 = ((uintptr_t)(hit + 1)) & ~((uintptr_t)pg - 1);
  uintptr_t p1 = (((uintptr_t)(hit + 5)) + (uintptr_t)pg - 1) & ~((uintptr_t)pg - 1);
  if (mprotect((void *)p0, p1 - p0, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) return -3;
  int32_t rel32 = (int32_t)new_rel;
  memcpy(hit + 1, &rel32, 4);
  if (mprotect((void *)p0, p1 - p0, PROT_READ | PROT_EXEC) != 0) return -4;
  return 0;
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4B_X64_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

static char *cur_tc(void) {
  return (char *)pthread_getspecific((pthread_key_t)rt_lib_tc_key);
}

int64_t w4b_reg_cb(int64_t (*ok)(int64_t), int64_t (*bad)(int64_t)) {
  g_cb_ok = ok;
  g_cb_trap = bad;
  return 1;
}

/* Body-entry witness for non-leaf export: reads live TC[320] inside an active export body and asserts TC[320] == 3. */
int64_t w4b_probe_sb(int64_t tag) {
  char *tc = cur_tc();
  __atomic_add_fetch(&g_probe_calls, 1, __ATOMIC_SEQ_CST);
  if (!tc) {
    __atomic_store_n(&g_probe_fail, 1, __ATOMIC_SEQ_CST);
    return -1;
  }
  int64_t sb = *(volatile int64_t *)(tc + 320);
  if (sb == 2 || sb != 3) {
    __atomic_store_n(&g_probe_fail, 2, __ATOMIC_SEQ_CST);
    return -2;
  }
  return tag + sb;
}

/* Nested callback with live outer c-str cleanup buffer and simulated outer sandbox modes 0, 1, 2, 3. */
int64_t w4b_nest_cb(const char *s, int64_t mode) {
  char *tc = cur_tc();
  if (!tc || !s) return -10;
  if (strcmp(s, "outer-live-cleanup-buf") != 0 && strcmp(s, "outer-try-cleanup-buf") != 0) return -11;
  int64_t saved_head = *(volatile int64_t *)(tc + 70064);
  if (saved_head == 0) return -12; /* outer c-str temp buffer must be active on TC[70064] */
  int64_t orig_sb = *(volatile int64_t *)(tc + 320);
  *(volatile int64_t *)(tc + 320) = mode;

  /* Nested slow probe must enter target body with TC[320] == 3 != 2, then restore outer TC[320] == mode. */
  int64_t pr = w4b_probe_entry(40);
  if (pr != 44 || *(volatile int64_t *)(tc + 320) != mode) return -13;

  /* Fast leaf vs forced-slow counterfactual equivalence + ACTUAL forced-slow target body-entry witness! */
  int64_t w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t lf = w4b_leaf_read(g_buf);
  int64_t w1 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t sl = xa_lf_slow_w4b_leaf_read(g_buf);
  int64_t w2 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (lf != 73 || sl != 73) return -14;
  if (!__atomic_load_n(&g_concurrent_phase, __ATOMIC_ACQUIRE)) {
    if (w1 != w0 || w2 != w0 + 1) return -24;
  } else {
    if (w2 <= w1) return -24;
  }
  if (__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) return -22;
  if (*(volatile int64_t *)(tc + 320) != mode) return -23;

  /* Nested c-str push/pop and nested caught trap must preserve outer TC[70064] and outer string buffer. */
  if (w4b_inner_cstr("nested-inner") != 12) return -15;
  if (*(volatile int64_t *)(tc + 70064) != saved_head) return -16;
  if (w4b_trap_err(1) != -99 || alien_last_error() == NULL) return -17;
  if (*(volatile int64_t *)(tc + 320) != mode || *(volatile int64_t *)(tc + 70064) != saved_head) return -18;
  if (g_cb_ok && g_cb_ok(5) != 105) return -19;
  if (alien_last_error() != NULL) return -20;

  /* Verify outer c-str buffer was NOT freed or corrupted by any nested call or trap. */
  if (strcmp(s, "outer-live-cleanup-buf") != 0 && strcmp(s, "outer-try-cleanup-buf") != 0) return -21;
  *(volatile int64_t *)(tc + 320) = orig_sb;
  return (int64_t)strlen(s);
}

/* Runtime-owned actor thread callback (Tests #13c and #13g arm 2). */
int64_t w4b_actor_cb(int64_t id) {
  char *tc = cur_tc();
  if (!tc) return -30;
  if (*(volatile int64_t *)(tc + 70072) != 1) return -31; /* must be runtime-owned actor TC */
  int64_t w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t lf = w4b_leaf_read(g_buf);
  int64_t w1 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t sl = xa_lf_slow_w4b_leaf_read(g_buf);
  int64_t w2 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (lf != 73 || sl != 73 || w1 != w0 || w2 != w0 + 1) return -32;
  if (__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) return -38;
  if (w4b_probe_entry(id) != id + 4) return -33;
  if (w4b_nonleaf_alloc(id) != 2) return -34;
  if (w4b_trap_err(1) != -99 || alien_last_error() == NULL) return -35;
  if (w4b_nonleaf_alloc(id + 1) != 2 || alien_last_error() != NULL) return -36;
  if (*(volatile int64_t *)(tc + 70072) != 1) return -37;
  return id * 10 + 7;
}

/* Section 3.2 counterfactual arm (1): unattached fresh host thread must NOT attach a TC on fast leaf call. */
struct cf_arg { int err; };
static void *cf_unattached_thr(void *p) {
  struct cf_arg *a = (struct cf_arg *)p;
  int64_t cnt0 = __atomic_load_n(&rt_lib_tc_count, __ATOMIC_SEQ_CST);
  int64_t w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (cur_tc() != NULL) { a->err = 1; return NULL; }
  int64_t r_fast = w4b_leaf_read(g_buf);
  int64_t cnt1 = __atomic_load_n(&rt_lib_tc_count, __ATOMIC_SEQ_CST);
  int64_t w1 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (r_fast != 73 || cnt1 != cnt0 || cur_tc() != NULL || w1 != w0) { a->err = 2; return NULL; }
  /* Direct forced-slow attaches TC, witnesses live TC[320] == 3 != 2 AT xfn_1 ENTRY, and matches fast result. */
  int64_t r_slow = xa_lf_slow_w4b_leaf_read(g_buf);
  int64_t w2 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  char *tc = cur_tc();
  if (r_slow != r_fast || !tc || *(volatile int64_t *)(tc + 320) != 3) { a->err = 3; return NULL; }
  if (w2 != w0 + 1 || __atomic_load_n(&g_slow_witness_last_sb, __ATOMIC_SEQ_CST) != 3 ||
      __atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) { a->err = 6; return NULL; }
  if (w4b_probe_entry(10) != 14) { a->err = 4; return NULL; }
  if (alien_lib_thread_detach() != 0) { a->err = 5; return NULL; }
  a->err = 0;
  return NULL;
}

/* Test #13a / #13d: 8 concurrent host threads mixing framed leaves, NULL traps, allocations, and outstanding errors. */
struct w_arg { int tid; pthread_barrier_t *bar; int err; };
static void *worker_13a(void *p) {
  struct w_arg *a = (struct w_arg *)p;
  int32_t out = 0;
  for (int i = 0; i < 400; i++) {
    uint64_t u = (uint64_t)(a->tid * 1000 + i) | (1ULL << 62);
    uint64_t expected = (((u + 9ULL) << 13) | ((u + 9ULL) >> 51)) * 11400714819323198485ULL;
    if (w4b_leaf_mix(u, 9ULL) != expected) { a->err = 10; return NULL; }
    if (w4b_leaf_read(g_buf) != 73) { a->err = 11; return NULL; }
    if (w4b_leaf_write(&out, a->tid * 100 + i) != 1 || out != a->tid * 100 + i) { a->err = 12; return NULL; }
    if (w4b_nonleaf_alloc(i) != 2) { a->err = 13; return NULL; }
    char *tc = cur_tc();
    if (!tc || *(volatile int64_t *)(tc + 70040) != 0 || *(volatile int64_t *)(tc + 208) != 0 ||
        *(volatile int64_t *)(tc + 70064) != 0) { a->err = 23; return NULL; }
    if ((i & 7) == 0) {
      if (w4b_leaf_write(NULL, 1) != -5 || alien_last_error() == NULL) { a->err = 14; return NULL; }
      if (w4b_leaf_write(&out, 7) != 1 || alien_last_error() != NULL) { a->err = 15; return NULL; }
    }
    if ((i & 15) == 1) {
      if (w4b_nest_with_cleanup((i & 16) ? 1 : 0) != 23) { a->err = 16; return NULL; }
    }
  }
  /* Even threads leave an intentional outstanding error while odd threads verify per-thread isolation. */
  if ((a->tid & 1) == 0) {
    if (w4b_trap_err(1) != -99 || alien_last_error() == NULL) { a->err = 17; return NULL; }
  }
  pthread_barrier_wait(a->bar);
  if ((a->tid & 1) == 0) {
    if (alien_last_error() == NULL) { a->err = 18; return NULL; }
    if (w4b_nonleaf_alloc(1) != 2 || alien_last_error() != NULL) { a->err = 19; return NULL; }
  } else {
    if (alien_last_error() != NULL) { a->err = 20; return NULL; }
    if (w4b_nonleaf_alloc(2) != 2 || alien_last_error() != NULL) { a->err = 21; return NULL; }
  }
  if (alien_lib_thread_detach() != 0) { a->err = 22; return NULL; }
  a->err = 0;
  return NULL;
}

int main(void) {
  CHECK(install_slow_witness() == 0);
  CHECK(alien_lib_init() == 0);
  CHECK(w4b_reg_cbs() == 1 && g_cb_ok != NULL && g_cb_trap != NULL);

#if defined(FORCE_NO_FSGSBASE) && FORCE_NO_FSGSBASE
  CHECK(__atomic_load_n(&rt_has_fsgsbase, __ATOMIC_SEQ_CST) == 0);
#elif !defined(MODE_ANDROID) && !defined(MODE_R15)
  /* On native FSGSBASE-capable x86-64 Linux, verify probe populated rt_has_fsgsbase == 1. */
  CHECK(__atomic_load_n(&rt_has_fsgsbase, __ATOMIC_SEQ_CST) == 1);
#endif

  /* 1. Section 3.2 counterfactual gate arm (1): unattached host thread. */
  {
    struct cf_arg ca = { -1 };
    pthread_t th;
    CHECK(pthread_create(&th, NULL, cf_unattached_thr, &ca) == 0);
    CHECK(pthread_join(th, NULL) == 0 && ca.err == 0);
  }

  /* 2. Depth-0 TC[70064] != 0 admission guard check: fast path MUST decline when TC[70064] != 0. */
  CHECK(w4b_nonleaf_alloc(1) == 2);
  {
    char *tc = cur_tc();
    CHECK(tc != NULL);
    uint64_t dummy_node[2] = { 0, 0 };
    CHECK(*(volatile int64_t *)(tc + 70040) == 0);
    CHECK(*(volatile int64_t *)(tc + 70072) == 0);
    CHECK(*(volatile int64_t *)(tc + 70064) == 0);
    *(volatile int64_t *)(tc + 70064) = (int64_t)(uintptr_t)dummy_node;
    CHECK(w4b_nonleaf_alloc(5) == 2);
    CHECK(*(volatile int64_t *)(tc + 70064) == (int64_t)(uintptr_t)dummy_node);
    *(volatile int64_t *)(tc + 70064) = 0;
  }

  /* 3. Test #13b & #13g arm (3): nested C callbacks with outer sandbox modes 0, 1, 2, 3 + live catch/cleanup. */
  int modes[4] = { 0, 1, 2, 3 };
  for (int i = 0; i < 4; i++) {
    CHECK(w4b_nest_with_cleanup(modes[i]) == 23);
    CHECK(w4b_nest_try(modes[i]) == 21);
  }

  /* 4. Test #13c & #13g arm (2): runtime-owned actor threads calling exports. */
  for (int i = 1; i <= 4; i++) {
    CHECK(w4b_actor_run(i) == i * 10 + 7);
  }
  CHECK(__atomic_load_n(&g_probe_fail, __ATOMIC_SEQ_CST) == 0);
  CHECK(__atomic_load_n(&g_probe_calls, __ATOMIC_SEQ_CST) >= 12);
  CHECK(__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) == 0);
  CHECK(__atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST) >= 13);

  /* 5. Test #13a / #13d: 8-thread concurrent isolation & error accounting. */
  __atomic_store_n(&g_concurrent_phase, 1, __ATOMIC_RELEASE);
  {
    pthread_t ths[8];
    struct w_arg args[8];
    pthread_barrier_t bar;
    CHECK(pthread_barrier_init(&bar, NULL, 8) == 0);
    for (int i = 0; i < 8; i++) {
      args[i].tid = i;
      args[i].bar = &bar;
      args[i].err = -1;
      CHECK(pthread_create(&ths[i], NULL, worker_13a, &args[i]) == 0);
    }
    for (int i = 0; i < 8; i++) {
      CHECK(pthread_join(ths[i], NULL) == 0);
      CHECK(args[i].err == 0);
    }
    pthread_barrier_destroy(&bar);
  }

  CHECK(__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) == 0);
  CHECK(alien_lib_thread_detach() == 0);
  CHECK(__atomic_load_n(&rt_lib_err_active, __ATOMIC_SEQ_CST) == 0);
  CHECK(alien_lib_shutdown() == 0);
  printf("W4B_X64_OK slow_witness=%lld\n", (long long)__atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST));
  return 0;
}
