/* tests/multi_target/fixtures/leaf_cabi/host_w4b_r15_only.c -- Test #13f: dedicated r15-only process linking ONLY
 * libB (--lib-tc=r15 --lib-prefix b_) with FSGSBASE disabled via getauxval interposer (asserting rt_has_fsgsbase == 0),
 * exercising 8 host threads, actor spawn via rt_thr_pthread_start, caught traps, and callbacks under
 * `strace -f -e trace=arch_prctl` (asserting zero ARCH_GET_GS / ARCH_SET_GS). Compile with -DGS_CONTROL to run the
 * matching libA (--lib-tc=gs) positive control proving strace captures ARCH_GET_GS / ARCH_SET_GS when FSGSBASE is off. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/auxv.h>

unsigned long getauxval(unsigned long type) {
  typedef unsigned long (*fn_t)(unsigned long);
  static fn_t real_fn;
  if (!real_fn) real_fn = (fn_t)dlsym(RTLD_NEXT, "getauxval");
  unsigned long v = real_fn ? real_fn(type) : 0UL;
  if (type == AT_HWCAP2) return v & ~2UL;
  return v;
}

extern int64_t rt_has_fsgsbase;

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4B_R15_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

#ifdef GS_CONTROL
#include <sys/syscall.h>
#include <unistd.h>
int a_alien_lib_init(void), a_alien_lib_thread_detach(void), a_alien_lib_shutdown(void);
const char *a_alien_last_error(void);
int64_t a_leaf_add(int64_t), a_alloc(int64_t), a_trap(int64_t), a_hop(int64_t, int64_t), a_actor(int64_t);
extern uint64_t rt_lib_tc_key;

int64_t mix_a_hop(int64_t x, int64_t d) { return d <= 0 ? a_alloc(x) : a_hop(x + 1, d - 1); }
int64_t mix_a_actor_cb(int64_t id) { return a_alloc(id) + id; }

int main(void) {
  CHECK(a_alien_lib_init() == 0);
  CHECK(__atomic_load_n(&rt_has_fsgsbase, __ATOMIC_SEQ_CST) == 0);
  CHECK(a_alloc(5) == 3);
  CHECK(a_hop(1, 2) == 33);
  CHECK(a_actor(2) == 5);
  /* Verify old_gs == tc skips ARCH_SET_GS on both entry and exit while preserving gs_base and TC[70032]. */
  {
    void *tc = pthread_getspecific((pthread_key_t)rt_lib_tc_key);
    unsigned long orig_gs = 0, cur_gs = 0;
    CHECK(tc != NULL);
    CHECK(syscall(SYS_arch_prctl, 0x1004 /* ARCH_GET_GS */, &orig_gs) == 0);
    CHECK(syscall(SYS_arch_prctl, 0x1001 /* ARCH_SET_GS */, tc) == 0);
    for (int i = 0; i < 40; i++) {
      CHECK(a_alloc(i) == 3);
    }
    CHECK(syscall(SYS_arch_prctl, 0x1004 /* ARCH_GET_GS */, &cur_gs) == 0);
    CHECK(cur_gs == (unsigned long)tc);
    CHECK(syscall(SYS_arch_prctl, 0x1001 /* ARCH_SET_GS */, orig_gs) == 0);
  }
  CHECK(a_alien_lib_thread_detach() == 0);
  CHECK(a_alien_lib_shutdown() == 0);
  puts("W4B_GS_CTRL_OK");
  return 0;
}
#else
int b_alien_lib_init(void), b_alien_lib_thread_detach(void), b_alien_lib_shutdown(void);
const char *b_alien_last_error(void);
int64_t b_leaf_add(int64_t), b_alloc(int64_t), b_trap(int64_t), b_hop(int64_t, int64_t);
int64_t b_cstr(const char *), b_reg(void), b_actor(int64_t);

static int64_t (*g_cb)(int64_t);
int64_t mix_b_reg(int64_t (*cb)(int64_t)) { g_cb = cb; return 1; }
int64_t mix_b_hop(int64_t x, int64_t d) {
  if (d <= 0) return b_alloc(x) + (g_cb ? g_cb(x) : 0);
  return b_hop(x + 1, d - 1);
}
int64_t mix_b_actor_cb(int64_t id) {
  if (b_alloc(id) != 4) return -1;
  if (b_trap(1) != -201 || b_alien_last_error() == NULL) return -2;
  if (g_cb(id) != id * 2 + 1 || b_alien_last_error() != NULL) return -3;
  return id * 10 + 3;
}

struct r15_arg { int tid; int err; };
static void *r15_worker(void *p) {
  struct r15_arg *a = (struct r15_arg *)p;
  for (int i = 0; i < 150; i++) {
    int64_t x = a->tid * 50 + i;
    if (b_leaf_add(x) != x + 11) { a->err = 1; return NULL; }
    if (b_alloc(x) != 4) { a->err = 2; return NULL; }
    if (b_cstr("r15-str") != 7) { a->err = 3; return NULL; }
    if (b_hop(x, 1) != 40 + 4 + (x + 1) * 2 + 1) { a->err = 4; return NULL; }
    if (b_trap(1) != -201 || b_alien_last_error() == NULL) { a->err = 5; return NULL; }
    if (g_cb(x) != x * 2 + 1 || b_alien_last_error() != NULL) { a->err = 6; return NULL; }
    if ((i & 31) == 0) {
      if (b_actor(a->tid + 1) != (a->tid + 1) * 10 + 3) { a->err = 7; return NULL; }
    }
  }
  if (b_alien_lib_thread_detach() != 0) { a->err = 8; return NULL; }
  a->err = 0;
  return NULL;
}

int main(void) {
  CHECK(b_alien_lib_init() == 0);
  CHECK(__atomic_load_n(&rt_has_fsgsbase, __ATOMIC_SEQ_CST) == 0);
  CHECK(b_reg() == 1 && g_cb != NULL);

  pthread_t ths[8];
  struct r15_arg args[8];
  for (int i = 0; i < 8; i++) {
    args[i].tid = i;
    args[i].err = -1;
    CHECK(pthread_create(&ths[i], NULL, r15_worker, &args[i]) == 0);
  }
  for (int i = 0; i < 8; i++) {
    CHECK(pthread_join(ths[i], NULL) == 0 && args[i].err == 0);
  }

  CHECK(b_alien_lib_thread_detach() == 0);
  CHECK(b_alien_lib_shutdown() == 0);
  puts("W4B_R15_ONLY_OK");
  return 0;
}
#endif
