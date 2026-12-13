/* tests/multi_target/fixtures/leaf_cabi/host_w4b_a64.c -- Freestanding multi-threaded Linux AArch64 host
 * (qemu-aarch64) for Wave 4B-1 Tests #13a (8-thread isolation), #13b (nested callbacks), #13c (runtime-owned actor
 * threads), #13g (Section 3.2 counterfactual gate with live forced-slow xfn_1 body-entry witness reading [x28, #320]),
 * and #13h (AArch64 classified-lane staging). Uses real Linux AArch64 syscalls (clone, futex, mmap, munmap, mprotect,
 * exit) and per-thread TPIDR_EL0 TLS with zero external libc dependency. Globalized symbols: rt_lib_tc_count,
 * rt_lib_err_active, rt_lib_tc_key, xa_lf_slow_a64_leaf_read, xfn_1. */
typedef long i64;
typedef unsigned long u64;
typedef unsigned int u32;
typedef int i32;

u64 entry_sp;

__asm__(
  ".text\n.global _start\n_start:\n"
  " mov x0, sp\n adrp x1, entry_sp\n str x0, [x1, :lo12:entry_sp]\n"
  " bl main\n mov x8, #94\n svc #0\n"
);

/* =========================================================================================================
 * Minimal freestanding Linux AArch64 pthread runtime over clone(2) + futex(2) + TPIDR_EL0
 * ========================================================================================================= */
#define A64_MAX_KEYS 32
#define A64_MAX_THRS 64
#define A64_DEF_STACK (2ul << 20)

struct a64_attr {
  void *stack_base;
  u64 stack_size;
};

struct a64_thr {
  void *tls[A64_MAX_KEYS];
  volatile i32 tid_futex;
  i32 own_stack;
  void *stack_base;
  u64 stack_size;
  void *(*fn)(void *);
  void *arg;
  void *ret;
  volatile i32 in_use;
};

static struct a64_thr g_main_thr __attribute__((aligned(64)));
static struct a64_thr g_thr_pool[A64_MAX_THRS] __attribute__((aligned(64)));
static void (*g_key_dtors[A64_MAX_KEYS])(void *);
static volatile u32 g_next_key = 1;
static volatile u64 g_tls_reads;

static inline struct a64_thr *cur_thr(void) {
  struct a64_thr *t;
  __asm__ volatile("mrs %0, tpidr_el0" : "=r"(t));
  return t;
}

static inline void set_cur_thr(struct a64_thr *t) {
  __asm__ volatile("msr tpidr_el0, %0" :: "r"(t) : "memory");
}

static i64 sys6(u64 nr, u64 a0, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5) {
  register u64 x0 __asm__("x0") = a0, x1 __asm__("x1") = a1, x2 __asm__("x2") = a2;
  register u64 x3 __asm__("x3") = a3, x4 __asm__("x4") = a4, x5 __asm__("x5") = a5;
  register u64 x8 __asm__("x8") = nr;
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5), "r"(x8) : "memory");
  return (i64)x0;
}

static void report(const char *s, u64 n) {
  (void)sys6(64, 1, (u64)s, n, 0, 0, 0);
}

static void futex_wait(volatile i32 *addr, i32 val) {
  (void)sys6(98, (u64)addr, 0, (u64)(u32)val, 0, 0, 0);
}

static void futex_wake(volatile i32 *addr, i32 n) {
  (void)sys6(98, (u64)addr, 1, (u64)(u32)n, 0, 0, 0);
}

__attribute__((used)) void a64_thr_entry(struct a64_thr *t) {
  t->ret = t->fn(t->arg);
  for (u32 k = 1; k < A64_MAX_KEYS; k++) {
    void *v = t->tls[k];
    void (*dtor)(void *) = g_key_dtors[k];
    if (v && dtor) {
      t->tls[k] = 0;
      dtor(v);
    }
  }
  (void)sys6(93 /* SYS_exit */, 0, 0, 0, 0, 0, 0);
  for (;;) {}
}

/* Raw AArch64 SYS_clone(flags, child_stack, ptid=0, newtls=t, ctid=&t->tid_futex).
 * Child receives x0 == 0 on child_stack with t saved at [child_stack], calls a64_thr_entry(t). */
extern i64 a64_clone_raw(u64 flags, void *child_sp, struct a64_thr *t, volatile i32 *ctid);
__asm__(
  ".text\n"
  ".global a64_clone_raw\n"
  "a64_clone_raw:\n"
  "  sub x1, x1, #16\n"
  "  str x2, [x1]\n"
  "  mov x4, x3\n"
  "  mov x3, x2\n"
  "  mov x2, #0\n"
  "  mov x8, #220\n"
  "  svc #0\n"
  "  cbnz x0, 1f\n"
  "  ldr x0, [sp]\n"
  "  add sp, sp, #16\n"
  "  mov x29, #0\n"
  "  bl a64_thr_entry\n"
  "  mov x8, #93\n"
  "  svc #0\n"
  "1:\n"
  "  ret\n"
);

u64 pthread_self(void) { return (u64)cur_thr(); }

int pthread_attr_init(void *a) {
  struct a64_attr *at = (struct a64_attr *)a;
  at->stack_base = 0;
  at->stack_size = 0;
  return 0;
}

int pthread_attr_setstack(void *a, void *base, u64 sz) {
  struct a64_attr *at = (struct a64_attr *)a;
  at->stack_base = base;
  at->stack_size = sz;
  return 0;
}

int pthread_getattr_np(u64 t, void *a) {
  struct a64_thr *th = (struct a64_thr *)t;
  struct a64_attr *at = (struct a64_attr *)a;
  if (!th) th = cur_thr();
  at->stack_base = th->stack_base;
  at->stack_size = th->stack_size;
  return 0;
}

int pthread_attr_getstack(void *a, void **b, u64 *n) {
  struct a64_attr *at = (struct a64_attr *)a;
  *b = at->stack_base;
  *n = at->stack_size;
  return 0;
}

int pthread_attr_destroy(void *a) { (void)a; return 0; }

int pthread_key_create(u32 *k, void (*d)(void *)) {
  u32 id = __atomic_fetch_add(&g_next_key, 1, __ATOMIC_SEQ_CST);
  if (id >= A64_MAX_KEYS) return 11;
  g_key_dtors[id] = d;
  *k = id;
  return 0;
}

int pthread_key_delete(u32 k) {
  if (k < A64_MAX_KEYS) {
    g_key_dtors[k] = 0;
    g_main_thr.tls[k] = 0;
    for (int i = 0; i < A64_MAX_THRS; i++) g_thr_pool[i].tls[k] = 0;
  }
  return 0;
}

void *pthread_getspecific(u32 k) {
  __atomic_add_fetch(&g_tls_reads, 1, __ATOMIC_RELAXED);
  struct a64_thr *t = cur_thr();
  return (t && k < A64_MAX_KEYS) ? t->tls[k] : 0;
}

int pthread_setspecific(u32 k, const void *p) {
  struct a64_thr *t = cur_thr();
  if (!t || k >= A64_MAX_KEYS) return 22;
  t->tls[k] = (void *)p;
  return 0;
}

int pthread_create(u64 *out, const void *attr, void *(*fn)(void *), void *arg) {
  struct a64_thr *t = 0;
  for (int i = 0; i < A64_MAX_THRS; i++) {
    i32 exp = 0;
    if (__atomic_compare_exchange_n(&g_thr_pool[i].in_use, &exp, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
      t = &g_thr_pool[i];
      break;
    }
  }
  if (!t) return 11;
  for (u32 k = 0; k < A64_MAX_KEYS; k++) t->tls[k] = 0;
  t->fn = fn;
  t->arg = arg;
  t->ret = 0;
  t->tid_futex = 1;
  const struct a64_attr *at = (const struct a64_attr *)attr;
  if (at && at->stack_base && at->stack_size >= 65536) {
    t->stack_base = at->stack_base;
    t->stack_size = at->stack_size;
    t->own_stack = 0;
  } else {
    i64 m = sys6(222 /* SYS_mmap */, 0, A64_DEF_STACK, 3, 0x22, (u64)-1, 0);
    if (m < 0 && m > -4096) { __atomic_store_n(&t->in_use, 0, __ATOMIC_RELEASE); return 12; }
    t->stack_base = (void *)m;
    t->stack_size = A64_DEF_STACK;
    t->own_stack = 1;
  }
  u64 sp_top = ((u64)t->stack_base + t->stack_size) & ~15ul;
  /* CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_CHILD_CLEARTID */
  u64 flags = 0x002d0f00ul;
  i64 rc = a64_clone_raw(flags, (void *)sp_top, t, &t->tid_futex);
  if (rc < 0) {
    if (t->own_stack) (void)sys6(215 /* SYS_munmap */, (u64)t->stack_base, t->stack_size, 0, 0, 0, 0);
    __atomic_store_n(&t->in_use, 0, __ATOMIC_RELEASE);
    return 11;
  }
  *out = (u64)t;
  return 0;
}

int pthread_join(u64 tid, void **res) {
  struct a64_thr *t = (struct a64_thr *)tid;
  if (!t) return 22;
  i32 v;
  while ((v = __atomic_load_n(&t->tid_futex, __ATOMIC_ACQUIRE)) != 0) {
    futex_wait(&t->tid_futex, v);
  }
  if (res) *res = t->ret;
  if (t->own_stack && t->stack_base) {
    (void)sys6(215 /* SYS_munmap */, (u64)t->stack_base, t->stack_size, 0, 0, 0, 0);
    t->stack_base = 0;
  }
  __atomic_store_n(&t->in_use, 0, __ATOMIC_RELEASE);
  return 0;
}

int pthread_tryjoin_np(u64 tid, void **res) {
  struct a64_thr *t = (struct a64_thr *)tid;
  if (!t) return 22;
  if (__atomic_load_n(&t->tid_futex, __ATOMIC_ACQUIRE) != 0) return 16; /* EBUSY */
  return pthread_join(tid, res);
}

struct a64_barrier {
  volatile i32 arrived;
  volatile i32 phase;
  i32 count;
};

static void a64_barrier_wait(struct a64_barrier *b) {
  i32 ph = __atomic_load_n(&b->phase, __ATOMIC_ACQUIRE);
  if (__atomic_add_fetch(&b->arrived, 1, __ATOMIC_ACQ_REL) == b->count) {
    __atomic_store_n(&b->arrived, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&b->phase, ph + 1, __ATOMIC_RELEASE);
    futex_wake(&b->phase, b->count);
  } else {
    while (__atomic_load_n(&b->phase, __ATOMIC_ACQUIRE) == ph) {
      futex_wait(&b->phase, ph);
    }
  }
}

/* =========================================================================================================
 * Alien exports + true live forced-slow target body-entry witness (reading [x28, #320] at xfn_1 entry!)
 * ========================================================================================================= */
int alien_lib_init(void), alien_lib_thread_detach(void), alien_lib_shutdown(void);
const char *alien_last_error(void);
i64 a64_leaf_read(void *), xa_lf_slow_a64_leaf_read(void *), a64_leaf_write(void *, i64);
i64 a64_probe_entry(i64), a64_nest_cleanup(i64), a64_inner_cstr(const char *), a64_actor_run(i64);
i64 a64_zero_i64(void), a64_one_gpr(i64), a64_one_gpr_trap(i64);
double a64_zero_f64(void), a64_one_fpr_trap(double);
double a64_mix_1g_10f(i64, double, double, double, double, double, double, double, double, double, double);
i64 a64_mix_10g_1f(i64, i64, i64, i64, i64, i64, i64, i64, i64, i64, double);
extern void xfn_1(void);

extern i64 rt_lib_tc_count;
extern i64 rt_lib_err_active;
extern u64 rt_lib_tc_key;

static unsigned char g_buf[16] = { 89, 13, 5, 7 };
static volatile i32 g_probe_calls;
static volatile i32 g_concurrent_phase;

volatile i64 g_slow_witness_calls;
volatile i64 g_slow_witness_bad;
volatile i64 g_slow_witness_last_sb;
extern void w4b_a64_slow_witness_stub(void);

__asm__(
  ".text\n"
  ".global w4b_a64_slow_witness_stub\n"
  "w4b_a64_slow_witness_stub:\n"
  "  stp x9, x10, [sp, #-48]!\n"
  "  stp x11, x12, [sp, #16]\n"
  "  stp x13, x14, [sp, #32]\n"
  "  mrs x14, nzcv\n"
  "  ldr x9, [x28, #320]\n"
  "  adrp x10, g_slow_witness_last_sb\n"
  "  str x9, [x10, :lo12:g_slow_witness_last_sb]\n"
  "  adrp x10, g_slow_witness_calls\n"
  "  add x10, x10, :lo12:g_slow_witness_calls\n"
  "1:\n"
  "  ldxr x11, [x10]\n"
  "  add x11, x11, #1\n"
  "  stxr w13, x11, [x10]\n"
  "  cbnz w13, 1b\n"
  "  cmp x9, #3\n"
  "  b.eq 3f\n"
  "  adrp x10, g_slow_witness_bad\n"
  "  add x10, x10, :lo12:g_slow_witness_bad\n"
  "2:\n"
  "  ldxr x11, [x10]\n"
  "  add x11, x11, #1\n"
  "  stxr w13, x11, [x10]\n"
  "  cbnz w13, 2b\n"
  "3:\n"
  "  msr nzcv, x14\n"
  "  ldp x13, x14, [sp, #32]\n"
  "  ldp x11, x12, [sp, #16]\n"
  "  ldp x9, x10, [sp], #48\n"
  "  b xfn_1\n"
);

static int install_a64_slow_witness(void) {
  u32 *fn = (u32 *)(u64)xa_lf_slow_a64_leaf_read;
  u64 target = (u64)xfn_1;
  u64 stub = (u64)w4b_a64_slow_witness_stub;
  u32 *hit = 0;
  int hits = 0;
  for (u64 i = 0; i < 1024; i++) {
    u32 ins = fn[i];
    if ((ins & 0xfc000000u) == 0x94000000u) {
      i64 imm = (i64)(ins & 0x03ffffffu);
      if (imm & 0x02000000ll) imm |= ~0x03ffffffll;
      u64 dst = (u64)(fn + i) + (u64)(imm << 2);
      if (dst == target) {
        hit = fn + i;
        hits++;
      }
    }
  }
  if (hits != 1 || !hit) return -1;
  i64 disp = (i64)stub - (i64)(u64)hit;
  if ((disp & 3) != 0 || disp < -(1ll << 27) || disp >= (1ll << 27)) return -2;
  u64 pg = ((u64)hit) & ~4095ul;
  if (sys6(226 /* SYS_mprotect */, pg, 4096, 7 /* RWX */, 0, 0, 0) != 0) return -3;
  *hit = 0x94000000u | ((u32)(disp >> 2) & 0x03ffffffu);
  __asm__ volatile("dc cvau, %0\n dsb ish\n ic ivau, %0\n dsb ish\n isb\n" :: "r"(hit) : "memory");
  if (sys6(226 /* SYS_mprotect */, pg, 4096, 5 /* RX */, 0, 0, 0) != 0) return -4;
  return 0;
}

static char *cur_tc(void) {
  u32 key = (u32)__atomic_load_n(&rt_lib_tc_key, __ATOMIC_ACQUIRE);
  struct a64_thr *t = cur_thr();
  return (t && key < A64_MAX_KEYS) ? (char *)t->tls[key] : 0;
}

static int streq(const char *a, const char *b) {
  while (*a && *b) { if (*a != *b) return 0; a++; b++; }
  return *a == *b;
}

static i64 cstrlen(const char *s) {
  i64 n = 0;
  while (s[n]) n++;
  return n;
}

#define CHECK(x) do { if (!(x)) { report("FAIL:" #x "\n", sizeof("FAIL:" #x "\n") - 1); return __LINE__; } } while (0)

i64 w4b_a64_probe_sb(i64 tag) {
  char *tc = cur_tc();
  __atomic_add_fetch(&g_probe_calls, 1, __ATOMIC_SEQ_CST);
  if (!tc) return -1;
  i64 sb = *(volatile i64 *)(tc + 320);
  if (sb != 3) return -2;
  return tag + sb;
}

i64 w4b_a64_nest_cb(const char *s, i64 mode) {
  char *tc = cur_tc();
  if (!tc || !s || !streq(s, "a64-live-cleanup-buf")) return -10;
  i64 saved_head = *(volatile i64 *)(tc + 70064);
  if (saved_head == 0) return -11;
  i64 orig_sb = *(volatile i64 *)(tc + 320);
  *(volatile i64 *)(tc + 320) = mode;

  if (a64_probe_entry(30) != 34 || *(volatile i64 *)(tc + 320) != mode) return -12;
  i64 w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  i64 lf = a64_leaf_read(g_buf);
  i64 w1 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  i64 sl = xa_lf_slow_a64_leaf_read(g_buf);
  i64 w2 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (lf != 89 || sl != 89) return -13;
  if (!__atomic_load_n(&g_concurrent_phase, __ATOMIC_ACQUIRE)) {
    if (w1 != w0 || w2 != w0 + 1) return -21;
  } else {
    if (w2 <= w1) return -21;
  }
  if (__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) return -20;
  if (*(volatile i64 *)(tc + 320) != mode) return -14;
  if (a64_inner_cstr("a64-inner") != 9 || *(volatile i64 *)(tc + 70064) != saved_head) return -15;
  if (a64_one_gpr_trap(1) != -42 || alien_last_error() == 0) return -16;
  if (*(volatile i64 *)(tc + 320) != mode || *(volatile i64 *)(tc + 70064) != saved_head) return -17;
  if (a64_one_gpr(5) != 16 || alien_last_error() != 0) return -18;
  if (!streq(s, "a64-live-cleanup-buf")) return -19;
  *(volatile i64 *)(tc + 320) = orig_sb;
  return cstrlen(s);
}

/* Test #13c & #13g arm (2): runtime-owned AArch64 actor thread calling exports. */
i64 w4b_a64_actor_cb(i64 id) {
  char *tc = cur_tc();
  if (!tc) return -30;
  if (*(volatile i64 *)(tc + 70072) != 1) return -31;
  i64 w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  i64 lf = a64_leaf_read(g_buf);
  i64 w1 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  i64 sl = xa_lf_slow_a64_leaf_read(g_buf);
  i64 w2 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (lf != 89 || sl != 89 || w1 != w0 || w2 != w0 + 1) return -32;
  if (__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) return -38;
  if (a64_probe_entry(id) != id + 4) return -33;
  if (a64_zero_i64() != 3) return -34;
  if (a64_one_gpr_trap(1) != -42 || alien_last_error() == 0) return -35;
  if (a64_zero_i64() != 3 || alien_last_error() != 0) return -36;
  if (*(volatile i64 *)(tc + 70072) != 1) return -37;
  return id * 10 + 7;
}

/* Test #13g arm (1) on a fresh unattached AArch64 pthread. */
struct cf_arg { i32 err; };
static void *cf_unattached_a64(void *p) {
  struct cf_arg *a = (struct cf_arg *)p;
  i64 c0 = __atomic_load_n(&rt_lib_tc_count, __ATOMIC_SEQ_CST);
  u64 r0 = __atomic_load_n(&g_tls_reads, __ATOMIC_SEQ_CST);
  i64 w0 = __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (cur_tc() != 0) { a->err = 1; return 0; }
  i64 rf = a64_leaf_read(g_buf);
  if (rf != 89 || __atomic_load_n(&rt_lib_tc_count, __ATOMIC_SEQ_CST) != c0 ||
      cur_tc() != 0 || __atomic_load_n(&g_tls_reads, __ATOMIC_SEQ_CST) != r0 ||
      __atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST) != w0) { a->err = 2; return 0; }
  i64 rs = xa_lf_slow_a64_leaf_read(g_buf);
  char *tc = cur_tc();
  if (rs != rf || !tc || *(volatile i64 *)(tc + 320) != 3) { a->err = 3; return 0; }
  if (__atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST) != w0 + 1 ||
      __atomic_load_n(&g_slow_witness_last_sb, __ATOMIC_SEQ_CST) != 3 ||
      __atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) { a->err = 6; return 0; }
  if (a64_probe_entry(10) != 14) { a->err = 4; return 0; }
  if (alien_lib_thread_detach() != 0) { a->err = 5; return 0; }
  a->err = 0;
  return 0;
}

/* Test #13a: 8 concurrent AArch64 threads under qemu-aarch64. */
struct w13a_arg { i32 tid; struct a64_barrier *bar; i32 err; };
static void *worker_a64_13a(void *p) {
  struct w13a_arg *a = (struct w13a_arg *)p;
  i32 out = 0;
  for (i32 i = 0; i < 120; i++) {
    if (a64_leaf_read(g_buf) != 89) { a->err = 10; return 0; }
    if (a64_leaf_write(&out, a->tid * 100 + i) != 1 || out != a->tid * 100 + i) { a->err = 11; return 0; }
    if (a64_one_gpr(i) != i * 3 + 1) { a->err = 12; return 0; }
    char *tc = cur_tc();
    if (!tc || *(volatile i64 *)(tc + 70040) != 0 || *(volatile i64 *)(tc + 208) != 0 ||
        *(volatile i64 *)(tc + 70064) != 0) { a->err = 13; return 0; }
    if ((i & 7) == 0) {
      if (a64_leaf_write(0, 1) != -5 || alien_last_error() == 0) { a->err = 14; return 0; }
      if (a64_leaf_write(&out, 7) != 1 || alien_last_error() != 0) { a->err = 15; return 0; }
    }
    if ((i & 31) == 1) {
      if (a64_nest_cleanup((i & 32) ? 1 : 0) != 21) { a->err = 16; return 0; }
    }
  }
  if ((a->tid & 1) == 0) {
    if (a64_one_gpr_trap(1) != -42 || alien_last_error() == 0) { a->err = 17; return 0; }
  }
  a64_barrier_wait(a->bar);
  if ((a->tid & 1) == 0) {
    if (alien_last_error() == 0) { a->err = 18; return 0; }
    if (a64_zero_i64() != 3 || alien_last_error() != 0) { a->err = 19; return 0; }
  } else {
    if (alien_last_error() != 0) { a->err = 20; return 0; }
    if (a64_zero_i64() != 3 || alien_last_error() != 0) { a->err = 21; return 0; }
  }
  if (alien_lib_thread_detach() != 0) { a->err = 22; return 0; }
  a->err = 0;
  return 0;
}

int main(void) {
  g_main_thr.stack_size = 4ul << 20;
  g_main_thr.stack_base = (void *)((entry_sp & ~4095ul) - g_main_thr.stack_size);
  set_cur_thr(&g_main_thr);

  CHECK(install_a64_slow_witness() == 0);
  CHECK(alien_lib_init() == 0);

  /* 1. Section 3.2 counterfactual gate arm (1) on a fresh unattached pthread. */
  {
    struct cf_arg ca = { -1 };
    u64 th = 0;
    CHECK(pthread_create(&th, 0, cf_unattached_a64, &ca) == 0);
    CHECK(pthread_join(th, 0) == 0 && ca.err == 0);
  }

  /* 2. Depth-0 TC[70064] != 0 admission guard check on AArch64. */
  CHECK(a64_zero_i64() == 3);
  {
    char *tc = cur_tc();
    u64 dummy[2] = { 0, 0 };
    CHECK(tc != 0);
    CHECK(*(volatile i64 *)(tc + 70040) == 0 && *(volatile i64 *)(tc + 70064) == 0);
    *(volatile i64 *)(tc + 70064) = (i64)(u64)dummy;
    CHECK(a64_zero_i64() == 3);
    CHECK(*(volatile i64 *)(tc + 70064) == (i64)(u64)dummy);
    *(volatile i64 *)(tc + 70064) = 0;
  }

  /* 3. Test #13h: AArch64 classified-lane staging (distinct input vs output regs, sentinels, mixed-bank overflow). */
  CHECK(a64_zero_i64() == 3);
  CHECK(a64_zero_f64() == 2.5);
  CHECK(a64_one_gpr(17) == 52);
  CHECK(a64_one_gpr_trap(-3) == 4 && alien_last_error() == 0);
  CHECK(a64_one_gpr_trap(9) == -42 && alien_last_error() != 0);
  CHECK(a64_one_fpr_trap(-2.0) == -0.75 && alien_last_error() == 0);
  CHECK(a64_one_fpr_trap(5.0) == 0.0 && alien_last_error() != 0);
  CHECK(a64_zero_i64() == 3 && alien_last_error() == 0);

  double r1 = a64_mix_1g_10f(100, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0);
  CHECK(r1 == 156.0);
  i64 r2 = a64_mix_10g_1f(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 42.0);
  CHECK(r2 == 98);

  /* 4. Test #13b & #13g arm (3): nested C callbacks with outer sandbox modes 0, 1, 2, 3 + live cleanup. */
  i64 modes[4] = { 0, 1, 2, 3 };
  for (int i = 0; i < 4; i++) {
    CHECK(a64_nest_cleanup(modes[i]) == 21);
  }

  /* 5. Test #13c & #13g arm (2): real runtime-owned AArch64 actor threads calling exports. */
  for (i64 i = 1; i <= 4; i++) {
    CHECK(a64_actor_run(i) == i * 10 + 7);
  }
  CHECK(__atomic_load_n(&g_probe_calls, __ATOMIC_SEQ_CST) >= 9);
  CHECK(__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) == 0);
  CHECK(__atomic_load_n(&g_slow_witness_calls, __ATOMIC_SEQ_CST) >= 9);

  /* 6. Test #13a: 8 concurrent AArch64 threads with barrier-synchronized per-thread error isolation. */
  __atomic_store_n(&g_concurrent_phase, 1, __ATOMIC_RELEASE);
  {
    u64 ths[8];
    struct w13a_arg args[8];
    struct a64_barrier bar = { 0, 0, 8 };
    for (int i = 0; i < 8; i++) {
      args[i].tid = i;
      args[i].bar = &bar;
      args[i].err = -1;
      CHECK(pthread_create(&ths[i], 0, worker_a64_13a, &args[i]) == 0);
    }
    for (int i = 0; i < 8; i++) {
      CHECK(pthread_join(ths[i], 0) == 0 && args[i].err == 0);
    }
  }

  CHECK(__atomic_load_n(&g_slow_witness_bad, __ATOMIC_SEQ_CST) == 0);
  CHECK(alien_lib_thread_detach() == 0);
  CHECK(__atomic_load_n(&rt_lib_err_active, __ATOMIC_SEQ_CST) == 0);
  CHECK(alien_lib_shutdown() == 0);
  report("W4B_A64_OK\n", 11);
  return 0;
}
