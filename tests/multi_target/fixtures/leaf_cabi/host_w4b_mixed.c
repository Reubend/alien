/* tests/multi_target/fixtures/leaf_cabi/host_w4b_mixed.c -- Test #13e: independent 8-thread mixed gs + r15
 * two-library coexistence stress test linking libA (--lib-tc=gs --lib-prefix a_) and libB (--lib-tc=r15
 * --lib-prefix b_) into one C process (tested both as .a static archives and .so shared libraries, with
 * FSGSBASE both ON and OFF). Exercises nested cross-library callbacks, actor spawns via rt_thr_pthread_start,
 * caught traps, allocations, and strict TLS/TC/error isolation. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/auxv.h>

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

int a_alien_lib_init(void), a_alien_lib_thread_detach(void), a_alien_lib_shutdown(void);
const char *a_alien_last_error(void);
int64_t a_leaf_add(int64_t), a_alloc(int64_t), a_trap(int64_t), a_hop(int64_t, int64_t);
int64_t a_cstr(const char *), a_actor(int64_t);

int b_alien_lib_init(void), b_alien_lib_thread_detach(void), b_alien_lib_shutdown(void);
const char *b_alien_last_error(void);
int64_t b_leaf_add(int64_t), b_alloc(int64_t), b_trap(int64_t), b_hop(int64_t, int64_t);
int64_t b_cstr(const char *), b_reg(void), b_actor(int64_t);

static int64_t (*g_b_cb)(int64_t);
int64_t mix_b_reg(int64_t (*cb)(int64_t)) { g_b_cb = cb; return 1; }

/* Ping-pong nested cross-library C callbacks: A -> C -> B -> C -> A -> C -> B. */
int64_t mix_a_hop(int64_t x, int64_t depth) {
  if (depth <= 0) return b_leaf_add(x);
  return b_hop(x + 1, depth - 1);
}

int64_t mix_b_hop(int64_t x, int64_t depth) {
  if (depth <= 0) return a_leaf_add(x);
  return a_hop(x + 2, depth - 1);
}

/* Actor thread in libA calls into BOTH libA and libB (including libB static callback & trap isolation). */
int64_t mix_a_actor_cb(int64_t id) {
  if (a_alloc(id) != 3) return -1;
  if (b_alloc(id) != 4) return -2;
  if (b_trap(1) != -201 || b_alien_last_error() == NULL) return -3;
  if (a_alien_last_error() != NULL) return -4; /* libB trap must never leak to libA */
  if (g_b_cb && g_b_cb(id) != id * 2 + 1) return -5;
  if (b_alien_last_error() != NULL) return -6;
  if (b_alien_lib_thread_detach() != 0) return -7;
  return id * 100 + 1;
}

/* Actor thread in libB (started via tc-r15 rt_thr_pthread_start) calls into BOTH libB and libA. */
int64_t mix_b_actor_cb(int64_t id) {
  if (b_alloc(id) != 4) return -11;
  if (a_alloc(id) != 3) return -12;
  if (a_trap(1) != -101 || a_alien_last_error() == NULL) return -13;
  if (b_alien_last_error() != NULL) return -14; /* libA trap must never leak to libB */
  if (a_alloc(id + 1) != 3 || a_alien_last_error() != NULL) return -15;
  if (a_alien_lib_thread_detach() != 0) return -16;
  return id * 100 + 2;
}

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4B_MIXED_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

struct thr_arg { int tid; pthread_barrier_t *bar; int err; };
static void *mix_worker(void *p) {
  struct thr_arg *a = (struct thr_arg *)p;
  for (int i = 0; i < 300; i++) {
    int64_t x = a->tid * 100 + i;
    if (a_leaf_add(x) != x + 7) { a->err = 1; return NULL; }
    if (b_leaf_add(x) != x + 11) { a->err = 2; return NULL; }
    if (a_alloc(x) != 3 || b_alloc(x) != 4) { a->err = 3; return NULL; }
    if (a_cstr("hello-a") != 7 || b_cstr("hello-libb") != 10) { a->err = 4; return NULL; }
    /* Cross-library nested callbacks starting from A and from B. */
    /* a_hop(x, 2) -> 10 + b_hop(x+1, 1) -> 10 + 20 + a_hop(x+3, 0) -> 30 + 10 + b_leaf_add(x+3) = x + 54 */
    if (a_hop(x, 2) != x + 54) { a->err = 5; return NULL; }
    /* b_hop(x, 2) -> 20 + a_hop(x+2, 1) -> 20 + 10 + b_hop(x+3, 0) -> 30 + 20 + a_leaf_add(x+3) = x + 60 */
    if (b_hop(x, 2) != x + 60) { a->err = 6; return NULL; }
    if (g_b_cb(x) != x * 2 + 1) { a->err = 7; return NULL; }
    if ((i & 7) == 0) {
      /* Trap in A must not touch B's error state; trap in B must not touch A's. */
      if (a_trap(1) != -101 || a_alien_last_error() == NULL || b_alien_last_error() != NULL) { a->err = 8; return NULL; }
      if (b_trap(1) != -201 || b_alien_last_error() == NULL || a_alien_last_error() == NULL) { a->err = 9; return NULL; }
      if (a_alloc(1) != 3 || a_alien_last_error() != NULL || b_alien_last_error() == NULL) { a->err = 10; return NULL; }
      if (b_alloc(1) != 4 || b_alien_last_error() != NULL) { a->err = 11; return NULL; }
    }
    if ((i & 63) == 0) {
      if (a_actor(a->tid + 1) != (a->tid + 1) * 100 + 1) { a->err = 12; return NULL; }
      if (b_actor(a->tid + 1) != (a->tid + 1) * 100 + 2) { a->err = 13; return NULL; }
    }
  }
  pthread_barrier_wait(a->bar);
  if (a_alien_last_error() != NULL || b_alien_last_error() != NULL) { a->err = 14; return NULL; }
  if (a_alien_lib_thread_detach() != 0 || b_alien_lib_thread_detach() != 0) { a->err = 15; return NULL; }
  a->err = 0;
  return NULL;
}

int main(void) {
  CHECK(a_alien_lib_init() == 0);
  CHECK(b_alien_lib_init() == 0);
  CHECK(b_reg() == 1 && g_b_cb != NULL);

  pthread_t ths[8];
  struct thr_arg args[8];
  pthread_barrier_t bar;
  CHECK(pthread_barrier_init(&bar, NULL, 8) == 0);
  for (int i = 0; i < 8; i++) {
    args[i].tid = i;
    args[i].bar = &bar;
    args[i].err = -1;
    CHECK(pthread_create(&ths[i], NULL, mix_worker, &args[i]) == 0);
  }
  for (int i = 0; i < 8; i++) {
    CHECK(pthread_join(ths[i], NULL) == 0);
    CHECK(args[i].err == 0);
  }
  pthread_barrier_destroy(&bar);

  CHECK(a_alien_lib_thread_detach() == 0);
  CHECK(b_alien_lib_thread_detach() == 0);
  CHECK(a_alien_lib_shutdown() == 0);
  CHECK(b_alien_lib_shutdown() == 0);
  puts("W4B_MIXED_OK");
  return 0;
}
