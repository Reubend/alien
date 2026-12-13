/* tests/multi_target/fixtures/leaf_cabi/host_w4b_win64_emu.c -- Self-contained Win64 COFF ms_abi loader & live
 * execution harness for Wave 4B-1 Tests #13a, #13b, and #13g (arms 1 & 3) on a Linux x86-64 host. Loads an
 * x86-64-pc-windows-msvc --lib COFF .obj (w4b_lib.aln) into RWX memory, resolves Win32 imports via ms_abi shims
 * (with TlsGetValue clearing LastError just like real Windows), installs a live forced-slow xfn_1 body-entry witness
 * reading 320(%r15) at xfn_1 entry, and verifies lazy init + LastError preservation, 100 fast-path LastError calls,
 * counterfactual arm (1), poisoned TC[70064] admission decline, nested callbacks across outer sandbox modes 0/1/2/3
 * with nested traps & callback trap sentinels, and 8-thread x 300-iter stress checking TC[70040]==TC[208]==TC[70064]==0.
 * Usage: host_w4b_win64_emu <path/to/w4b_lib.obj>. Prints "W4B_WIN64_EMU_OK" on success. */
#define _GNU_SOURCE
#include <pthread.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#define MS __attribute__((ms_abi, force_align_arg_pointer))
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4B_WIN64_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

/* =========================================================================================================
 * Minimal x86-64 PE/COFF object loader (maps .text/.data/.rdata/.bss + 14B abs-jmp thunks in <2 GiB)
 * ========================================================================================================= */
#pragma pack(push, 1)
typedef struct { uint16_t machine, nsec; uint32_t ts, symptr, nsym; uint16_t optsz, ch; } CoffHdr;
typedef struct { char name[8]; uint32_t vsize, vaddr, rawsz, rawptr, relptr, lnptr; uint16_t nrel, nln; uint32_t ch; } CoffSec;
typedef struct { union { char sname[8]; struct { uint32_t zero, off; } l; } n; uint32_t value; int16_t sec; uint16_t type; uint8_t cls, naux; } CoffSym;
typedef struct { uint32_t va, sym; uint16_t type; } CoffRel;
#pragma pack(pop)

typedef struct {
  uint8_t *file;
  CoffHdr *h;
  CoffSec *secs;
  CoffSym *syms;
  char *strtab;
  uint8_t *base;
  size_t map_sz;
  uint64_t secbase[64];
  uint8_t *thunks;
  int nthunk;
  uint8_t *witness_slot;
} CoffImg;

static const char *coff_symname(const CoffImg *c, const CoffSym *s, char buf[9]) {
  if (s->n.l.zero == 0) return c->strtab + s->n.l.off;
  memcpy(buf, s->n.sname, 8);
  buf[8] = '\0';
  return buf;
}

static int coff_skip_sec(const CoffSec *s) {
  return !strncmp(s->name, ".pdata", 8) || !strncmp(s->name, ".xdata", 8) ||
         !strncmp(s->name, ".alienlf", 8) || !strncmp(s->name, ".debug", 6);
}

/* =========================================================================================================
 * Win32 ms_abi shims (TlsGetValue intentionally clears LastError like real Win32!)
 * ========================================================================================================= */
static __thread uint32_t t_last_err;
static volatile int64_t g_tlsget_calls;

static MS uint32_t shim_GetLastError(void) { return t_last_err; }
static MS void shim_SetLastError(uint32_t e) { t_last_err = e; }
static MS uint32_t shim_TlsAlloc(void) {
  pthread_key_t k;
  if (pthread_key_create(&k, NULL) != 0) return 0xffffffffu;
  return (uint32_t)k;
}
static MS int shim_TlsFree(uint32_t k) { return pthread_key_delete((pthread_key_t)k) == 0; }
static MS void *shim_TlsGetValue(uint32_t k) {
  __atomic_add_fetch(&g_tlsget_calls, 1, __ATOMIC_RELAXED);
  void *v = pthread_getspecific((pthread_key_t)k);
  t_last_err = 0; /* Authentic Win32 behavior: TlsGetValue clears LastError on success! */
  return v;
}
static MS int shim_TlsSetValue(uint32_t k, void *v) { return pthread_setspecific((pthread_key_t)k, v) == 0; }
static MS void shim_AcquireSRWLockExclusive(uintptr_t *l) {
  while (__atomic_exchange_n(l, 1, __ATOMIC_ACQUIRE)) sched_yield();
}
static MS void shim_ReleaseSRWLockExclusive(uintptr_t *l) {
  __atomic_store_n(l, 0, __ATOMIC_RELEASE);
}
static MS int shim_SleepConditionVariableSRW(void *cv, uintptr_t *l, uint32_t ms, uint32_t fl) {
  (void)cv; (void)ms; (void)fl;
  shim_ReleaseSRWLockExclusive(l);
  usleep(50);
  shim_AcquireSRWLockExclusive(l);
  return 1;
}
static MS void shim_WakeAllConditionVariable(void *cv) { (void)cv; }
static MS int shim_CloseHandle(void *h) { (void)h; return 1; }
static MS void *shim_CreateFileA(const char *n, uint32_t a, uint32_t s, void *sa, uint32_t c, uint32_t f, void *t) {
  (void)n; (void)a; (void)s; (void)sa; (void)c; (void)f; (void)t;
  t_last_err = 2;
  return (void *)(intptr_t)-1;
}
static MS void shim_ExitProcess(uint32_t c) { _exit((int)c); }
static MS uint32_t shim_GetCurrentThreadId(void) { return (uint32_t)syscall(SYS_gettid); }
static MS void shim_GetCurrentThreadStackLimits(uintptr_t *lo, uintptr_t *hi) {
  pthread_attr_t a;
  void *base = NULL;
  size_t sz = 0;
  pthread_getattr_np(pthread_self(), &a);
  pthread_attr_getstack(&a, &base, &sz);
  pthread_attr_destroy(&a);
  *lo = (uintptr_t)base;
  *hi = (uintptr_t)base + sz;
}
static MS uint32_t shim_GetEnvironmentVariableA(const char *n, char *b, uint32_t sz) {
  const char *v = getenv(n);
  if (!v) { t_last_err = 203; return 0; }
  uint32_t l = (uint32_t)strlen(v);
  if (l + 1 > sz) return l + 1;
  memcpy(b, v, l + 1);
  return l;
}
static MS int shim_GetProcessTimes(void *h, void *a, void *b, void *c, void *d) {
  (void)h; (void)a; (void)b; (void)c; (void)d; return 0;
}
static MS int shim_GetThreadTimes(void *h, void *a, void *b, void *c, void *d) {
  (void)h; (void)a; (void)b; (void)c; (void)d; return 0;
}
static MS void *shim_GetStdHandle(int n) {
  return (void *)(intptr_t)(n == -11 ? 1 : n == -12 ? 2 : 0x100);
}
static MS void shim_GetSystemTimePreciseAsFileTime(uint64_t *ft) {
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);
  *ft = (uint64_t)ts.tv_sec * 10000000ULL + (uint64_t)ts.tv_nsec / 100ULL + 116444736000000000ULL;
}
static MS int shim_QueryPerformanceCounter(int64_t *c) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  *c = (int64_t)ts.tv_sec * 1000000000LL + (int64_t)ts.tv_nsec;
  return 1;
}
static MS int shim_QueryPerformanceFrequency(int64_t *f) { *f = 1000000000LL; return 1; }
static MS int shim_SetFilePointerEx(void *h, int64_t d, int64_t *n, uint32_t m) {
  (void)h; (void)d; (void)n; (void)m; return 0;
}
static MS void shim_Sleep(uint32_t ms) { usleep(ms * 1000u); }
static MS int shim_SwitchToThread(void) { sched_yield(); return 1; }
static int win_prot(uint32_t p) {
  switch (p & 0xffu) {
    case 0x01: return PROT_NONE;
    case 0x02: return PROT_READ;
    case 0x04: return PROT_READ | PROT_WRITE;
    case 0x10: return PROT_EXEC;
    case 0x20: return PROT_READ | PROT_EXEC;
    case 0x40: return PROT_READ | PROT_WRITE | PROT_EXEC;
    default: return PROT_READ | PROT_WRITE;
  }
}
static MS void *shim_VirtualAlloc(void *addr, size_t sz, uint32_t type, uint32_t prot) {
  if (type & 0x2000u) {
    void *p = mmap(addr, sz, (type & 0x1000u) ? win_prot(prot) : PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS | (addr ? MAP_FIXED_NOREPLACE : 0), -1, 0);
    if (p == MAP_FAILED) { t_last_err = 8; return NULL; }
    return p;
  }
  if (type & 0x1000u) {
    if (mprotect(addr, sz, win_prot(prot)) != 0) { t_last_err = 87; return NULL; }
    return addr;
  }
  t_last_err = 87;
  return NULL;
}
static MS int shim_VirtualFree(void *addr, size_t sz, uint32_t type) {
  if (type & 0x4000u) {
    mprotect(addr, sz, PROT_NONE);
    madvise(addr, sz, MADV_DONTNEED);
  }
  return 1;
}
static MS int shim_VirtualProtect(void *addr, size_t sz, uint32_t np, uint32_t *op) {
  if (op) *op = 4;
  return mprotect(addr, sz, win_prot(np)) == 0;
}
static MS int shim_WSAGetLastError(void) { return 0; }
static MS int shim_WSAPoll(void *a, unsigned long n, int t) { (void)a; (void)n; (void)t; return -1; }
static MS int shim_closesocket(uintptr_t s) { (void)s; return 0; }
static MS int shim_sendto(uintptr_t s, const char *b, int l, int f, const void *to, int tl) {
  (void)s; (void)b; (void)l; (void)f; (void)to; (void)tl; return -1;
}
static MS int shim_WriteFile(void *h, const void *b, uint32_t n, uint32_t *w, void *ov) {
  (void)ov;
  ssize_t r = write((int)(intptr_t)h, b, n);
  if (w) *w = r > 0 ? (uint32_t)r : 0;
  return r >= 0;
}

/* =========================================================================================================
 * Resolved Alien Win64 exports, callbacks, and true live forced-slow xfn_1 body-entry witness (320(%r15))
 * ========================================================================================================= */
static MS int (*fn_lib_init)(void), (*fn_lib_detach)(void), (*fn_lib_shutdown)(void);
static MS const char *(*fn_last_error)(void);
static MS int64_t (*fn_leaf_read)(void *), (*fn_slow_leaf_read)(void *);
static MS int64_t (*fn_leaf_write)(void *, int64_t), (*fn_nonleaf_alloc)(int64_t), (*fn_trap_err)(int64_t);
static MS int64_t (*fn_probe_entry)(int64_t), (*fn_nest_cleanup)(int64_t), (*fn_nest_try)(int64_t);
static MS int64_t (*fn_inner_cstr)(const char *), (*fn_reg_cbs)(void);
static MS uint64_t (*fn_leaf_mix)(uint64_t, uint64_t);
static void *g_xfn1_addr;
static int64_t *p_err_active, *p_tc_count;
static uint64_t *p_tc_key;

static MS int64_t (*g_cb_ok)(int64_t), (*g_cb_trap)(int64_t);
static unsigned char g_buf[16] = { 73, 19, 27, 41 };
static volatile int g_probe_fail, g_probe_calls;
static volatile int g_concurrent_phase;

volatile int64_t g_w64_slow_witness_calls;
volatile int64_t g_w64_slow_witness_bad;
volatile int64_t g_w64_slow_witness_last_sb;
volatile uintptr_t g_w64_xfn1_target;
extern void w4b_w64_slow_witness_stub(void);

__asm__(
  ".text\n"
  ".globl w4b_w64_slow_witness_stub\n"
  "w4b_w64_slow_witness_stub:\n"
  "  pushfq\n"
  "  pushq %rax\n"
  "  movq 320(%r15), %rax\n"
  "  movq %rax, g_w64_slow_witness_last_sb(%rip)\n"
  "  lock incq g_w64_slow_witness_calls(%rip)\n"
  "  cmpq $3, %rax\n"
  "  je 1f\n"
  "  lock incq g_w64_slow_witness_bad(%rip)\n"
  "1:\n"
  "  popq %rax\n"
  "  popfq\n"
  "  jmp *g_w64_xfn1_target(%rip)\n"
);

static char *cur_tc(void) { return (char *)pthread_getspecific((pthread_key_t)(*p_tc_key)); }

static MS int64_t cb_reg_cb(MS int64_t (*ok)(int64_t), MS int64_t (*bad)(int64_t)) {
  g_cb_ok = ok;
  g_cb_trap = bad;
  return 1;
}

static MS int64_t cb_probe_sb(int64_t tag) {
  char *tc = cur_tc();
  __atomic_add_fetch(&g_probe_calls, 1, __ATOMIC_SEQ_CST);
  if (!tc) { g_probe_fail = 1; return -1; }
  int64_t sb = *(volatile int64_t *)(tc + 320);
  if (sb != 3) { g_probe_fail = 2; return -2; }
  if (*(volatile int64_t *)(tc + 70040) < 1) { g_probe_fail = 3; return -3; }
  return tag + sb;
}

static MS int64_t cb_actor_cb(int64_t id) { (void)id; return -30; }

static MS int64_t cb_nest_cb(const char *s, int64_t mode) {
  char *tc = cur_tc();
  if (!tc || !s) return -10;
  if (strcmp(s, "outer-live-cleanup-buf") != 0 && strcmp(s, "outer-try-cleanup-buf") != 0) return -11;
  int64_t saved_head = *(volatile int64_t *)(tc + 70064);
  if (saved_head == 0) return -12;
  int64_t orig_sb = *(volatile int64_t *)(tc + 320);
  *(volatile int64_t *)(tc + 320) = mode;

  shim_SetLastError(4242u);
  int64_t pr = fn_probe_entry(40);
  if (shim_GetLastError() != 4242u) return -22;
  if (pr != 44 || *(volatile int64_t *)(tc + 320) != mode) return -13;

  int64_t w0 = __atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t lf = fn_leaf_read(g_buf);
  int64_t w1 = __atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST);
  int64_t sl = fn_slow_leaf_read(g_buf);
  int64_t w2 = __atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (lf != 73 || sl != 73) return -14;
  if (!__atomic_load_n(&g_concurrent_phase, __ATOMIC_ACQUIRE)) {
    if (w1 != w0 || w2 != w0 + 1) return -28;
  } else {
    if (w2 <= w1) return -28;
  }
  if (__atomic_load_n(&g_w64_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) return -25;
  if (*(volatile int64_t *)(tc + 320) != mode) return -26;
  if (shim_GetLastError() != 4242u) return -27;

  if (fn_inner_cstr("nested-inner") != 12) return -15;
  if (*(volatile int64_t *)(tc + 70064) != saved_head) return -16;
  if (fn_trap_err(1) != -99 || fn_last_error() == NULL) return -17;
  if (*(volatile int64_t *)(tc + 320) != mode || *(volatile int64_t *)(tc + 70064) != saved_head) return -18;
  if (g_cb_ok && g_cb_ok(5) != 105) return -19;
  if (fn_last_error() != NULL) return -20;
  if (g_cb_trap && (g_cb_trap(1) != 0 || fn_last_error() == NULL)) return -23;
  if (g_cb_ok && (g_cb_ok(6) != 106 || fn_last_error() != NULL)) return -24;
  if (strcmp(s, "outer-live-cleanup-buf") != 0 && strcmp(s, "outer-try-cleanup-buf") != 0) return -21;

  *(volatile int64_t *)(tc + 320) = orig_sb;
  return (int64_t)strlen(s);
}

static void *resolve_external(const char *nm) {
  static const struct { const char *name; void *fn; } tbl[] = {
    { "AcquireSRWLockExclusive", (void *)shim_AcquireSRWLockExclusive },
    { "CloseHandle", (void *)shim_CloseHandle },
    { "CreateFileA", (void *)shim_CreateFileA },
    { "ExitProcess", (void *)shim_ExitProcess },
    { "GetCurrentThreadId", (void *)shim_GetCurrentThreadId },
    { "GetCurrentThreadStackLimits", (void *)shim_GetCurrentThreadStackLimits },
    { "GetEnvironmentVariableA", (void *)shim_GetEnvironmentVariableA },
    { "GetLastError", (void *)shim_GetLastError },
    { "GetProcessTimes", (void *)shim_GetProcessTimes },
    { "GetStdHandle", (void *)shim_GetStdHandle },
    { "GetSystemTimePreciseAsFileTime", (void *)shim_GetSystemTimePreciseAsFileTime },
    { "GetThreadTimes", (void *)shim_GetThreadTimes },
    { "QueryPerformanceCounter", (void *)shim_QueryPerformanceCounter },
    { "QueryPerformanceFrequency", (void *)shim_QueryPerformanceFrequency },
    { "ReleaseSRWLockExclusive", (void *)shim_ReleaseSRWLockExclusive },
    { "SetFilePointerEx", (void *)shim_SetFilePointerEx },
    { "SetLastError", (void *)shim_SetLastError },
    { "Sleep", (void *)shim_Sleep },
    { "SleepConditionVariableSRW", (void *)shim_SleepConditionVariableSRW },
    { "SwitchToThread", (void *)shim_SwitchToThread },
    { "TlsAlloc", (void *)shim_TlsAlloc },
    { "TlsFree", (void *)shim_TlsFree },
    { "TlsGetValue", (void *)shim_TlsGetValue },
    { "TlsSetValue", (void *)shim_TlsSetValue },
    { "VirtualAlloc", (void *)shim_VirtualAlloc },
    { "VirtualFree", (void *)shim_VirtualFree },
    { "VirtualProtect", (void *)shim_VirtualProtect },
    { "WSAGetLastError", (void *)shim_WSAGetLastError },
    { "WSAPoll", (void *)shim_WSAPoll },
    { "WakeAllConditionVariable", (void *)shim_WakeAllConditionVariable },
    { "WriteFile", (void *)shim_WriteFile },
    { "closesocket", (void *)shim_closesocket },
    { "sendto", (void *)shim_sendto },
    { "w4b_actor_cb", (void *)cb_actor_cb },
    { "w4b_nest_cb", (void *)cb_nest_cb },
    { "w4b_probe_sb", (void *)cb_probe_sb },
    { "w4b_reg_cb", (void *)cb_reg_cb },
  };
  for (size_t i = 0; i < sizeof(tbl) / sizeof(tbl[0]); i++) {
    if (strcmp(tbl[i].name, nm) == 0) return tbl[i].fn;
  }
  return NULL;
}

static uint64_t make_abs_thunk(CoffImg *c, void *target) {
  uint8_t *t = c->thunks + 16 * c->nthunk++;
  t[0] = 0xff; t[1] = 0x25; memset(t + 2, 0, 4); memcpy(t + 6, &target, 8);
  return (uint64_t)(uintptr_t)t;
}

static int coff_load_and_reloc(CoffImg *c, const char *path) {
  memset(c, 0, sizeof(*c));
  FILE *f = fopen(path, "rb");
  if (!f) return -1;
  fseek(f, 0, SEEK_END);
  long n = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (n < (long)sizeof(CoffHdr)) { fclose(f); return -2; }
  c->file = (uint8_t *)malloc((size_t)n);
  if (!c->file || fread(c->file, 1, (size_t)n, f) != (size_t)n) { fclose(f); return -3; }
  fclose(f);
  c->h = (CoffHdr *)c->file;
  if (c->h->machine != 0x8664 || c->h->nsec > 63) return -4;
  c->secs = (CoffSec *)(c->file + sizeof(CoffHdr) + c->h->optsz);
  c->syms = (CoffSym *)(c->file + c->h->symptr);
  c->strtab = (char *)(c->syms + c->h->nsym);

  size_t total = 0;
  for (int i = 0; i < c->h->nsec; i++) {
    if (coff_skip_sec(&c->secs[i])) continue;
    size_t sz = c->secs[i].rawsz > c->secs[i].vsize ? c->secs[i].rawsz : c->secs[i].vsize;
    total += sz + 64;
    total = (total + 63) & ~63ul;
  }
  size_t thunk_sz = (size_t)(c->h->nsym + 8) * 16 + 4096;
  c->map_sz = total + thunk_sz;
  c->base = (uint8_t *)mmap(NULL, c->map_sz, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (c->base == MAP_FAILED) return -5;

  size_t off = 0;
  for (int i = 0; i < c->h->nsec; i++) {
    CoffSec *s = &c->secs[i];
    if (coff_skip_sec(s)) { c->secbase[i + 1] = 0; continue; }
    c->secbase[i + 1] = (uint64_t)(uintptr_t)(c->base + off);
    if (s->rawptr && s->rawsz) memcpy(c->base + off, c->file + s->rawptr, s->rawsz);
    size_t sz = s->rawsz > s->vsize ? s->rawsz : s->vsize;
    off += sz + 64;
    off = (off + 63) & ~63ul;
  }
  c->thunks = c->base + off;
  c->nthunk = 0;

  uint64_t *cache = (uint64_t *)calloc(c->h->nsym, sizeof(uint64_t));
  if (!cache) return -6;
  for (int i = 0; i < c->h->nsec; i++) {
    CoffSec *s = &c->secs[i];
    if (coff_skip_sec(s) || !c->secbase[i + 1]) continue;
    CoffRel *r = (CoffRel *)(c->file + s->relptr);
    uint32_t nrel = s->nrel;
    uint32_t start = 0;
    if ((s->ch & 0x01000000u) && nrel == 0xffffu) {
      nrel = r[0].va;
      start = 1;
    }
    for (uint32_t k = start; k < nrel; k++) {
      uint64_t P = c->secbase[i + 1] + r[k].va;
      uint32_t si = r[k].sym;
      if (!cache[si]) {
        CoffSym *sym = &c->syms[si];
        char buf[9];
        if (sym->sec > 0) {
          cache[si] = c->secbase[sym->sec] + sym->value;
        } else {
          const char *nm = coff_symname(c, sym, buf);
          void *ext = resolve_external(nm);
          if (!ext) { fprintf(stderr, "W4B_WIN64_FAIL unresolved import: %s\n", nm); free(cache); return -7; }
          cache[si] = make_abs_thunk(c, ext);
        }
      }
      uint64_t S = cache[si];
      switch (r[k].type) {
        case 1: *(uint64_t *)(uintptr_t)P += S; break;
        case 2: *(uint32_t *)(uintptr_t)P += (uint32_t)S; break;
        case 4: case 5: case 6: case 7: case 8: case 9: {
          int64_t d = (int64_t)S - (int64_t)(P + 4 + (r[k].type - 4));
          if (d < INT32_MIN || d > INT32_MAX) { fprintf(stderr, "W4B_WIN64_FAIL rel32 overflow\n"); free(cache); return -8; }
          *(int32_t *)(uintptr_t)P += (int32_t)d;
          break;
        }
        default:
          fprintf(stderr, "W4B_WIN64_FAIL unsupported reloc %u\n", r[k].type);
          free(cache);
          return -9;
      }
    }
  }
  free(cache);
  return 0;
}

static void *coff_find_sym(const CoffImg *c, const char *name) {
  char buf[9];
  for (uint32_t i = 0; i < c->h->nsym; i += 1u + c->syms[i].naux) {
    const CoffSym *s = &c->syms[i];
    if (s->sec <= 0 || !c->secbase[s->sec]) continue;
    if (strcmp(coff_symname(c, s, buf), name) == 0) {
      return (void *)(uintptr_t)(c->secbase[s->sec] + s->value);
    }
  }
  return NULL;
}

static int install_w64_slow_witness(CoffImg *c) {
  uint8_t *fn = (uint8_t *)(uintptr_t)fn_slow_leaf_read;
  uintptr_t target = (uintptr_t)g_xfn1_addr;
  g_w64_xfn1_target = target;
  uint64_t stub_thunk = make_abs_thunk(c, (void *)w4b_w64_slow_witness_stub);
  uint8_t *hit = NULL;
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
  int64_t new_rel = (int64_t)stub_thunk - (int64_t)(uintptr_t)(hit + 5);
  if (new_rel < INT32_MIN || new_rel > INT32_MAX) return -2;
  int32_t rel32 = (int32_t)new_rel;
  memcpy(hit + 1, &rel32, 4);
  return 0;
}

/* Section 3.2 counterfactual arm (1) on a fresh unattached pthread. */
static void *cf_unattached_w64(void *p) {
  int *err = (int *)p;
  int64_t c0 = __atomic_load_n(p_tc_count, __ATOMIC_SEQ_CST);
  int64_t tg0 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_SEQ_CST);
  int64_t w0 = __atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST);
  if (cur_tc() != NULL) { *err = 1; return NULL; }
  shim_SetLastError(0xABCDEF01u);
  int64_t rf = fn_leaf_read(g_buf);
  if (rf != 73 || __atomic_load_n(p_tc_count, __ATOMIC_SEQ_CST) != c0 ||
      __atomic_load_n(&g_tlsget_calls, __ATOMIC_SEQ_CST) != tg0 ||
      cur_tc() != NULL || __atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST) != w0 ||
      shim_GetLastError() != 0xABCDEF01u) { *err = 2; return NULL; }
  /* Direct forced-slow attaches TC, preserves LastError across TLS-miss attach, and witnesses live 320(%r15) == 3. */
  int64_t rs = fn_slow_leaf_read(g_buf);
  char *tc = cur_tc();
  if (rs != rf || !tc || *(volatile int64_t *)(tc + 320) != 3) { *err = 3; return NULL; }
  if (shim_GetLastError() != 0xABCDEF01u) { *err = 6; return NULL; }
  if (__atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST) != w0 + 1 ||
      __atomic_load_n(&g_w64_slow_witness_last_sb, __ATOMIC_SEQ_CST) != 3 ||
      __atomic_load_n(&g_w64_slow_witness_bad, __ATOMIC_SEQ_CST) != 0) { *err = 7; return NULL; }
  if (fn_probe_entry(10) != 14) { *err = 4; return NULL; }
  if (fn_lib_detach() != 0) { *err = 5; return NULL; }
  *err = 0;
  return NULL;
}

/* Test #13a: 8 concurrent threads x 300 iterations checking LastError preservation + TC[70040]==TC[208]==TC[70064]==0. */
struct w_arg { int tid; pthread_barrier_t *bar; int err; };
static void *worker_w64(void *p) {
  struct w_arg *a = (struct w_arg *)p;
  int32_t out = 0;
  for (int i = 0; i < 300; i++) {
    uint64_t u = (uint64_t)(a->tid * 1000 + i) | (1ULL << 62);
    uint64_t expected = (((u + 9ULL) << 13) | ((u + 9ULL) >> 51)) * 11400714819323198485ULL;
    uint32_t tag = (uint32_t)(0x10000u + a->tid * 1000 + i);
    shim_SetLastError(tag);
    if (fn_leaf_mix(u, 9ULL) != expected) { a->err = 10; return NULL; }
    if (fn_nonleaf_alloc(i) != 2) { a->err = 13; return NULL; }
    if (shim_GetLastError() != tag) { a->err = 30; return NULL; }
    if (fn_leaf_read(g_buf) != 73) { a->err = 11; return NULL; }
    if (fn_leaf_write(&out, a->tid * 100 + i) != 1 || out != a->tid * 100 + i) { a->err = 12; return NULL; }
    if ((i & 7) == 0) {
      if (fn_leaf_write(NULL, 1) != -5 || fn_last_error() == NULL) { a->err = 14; return NULL; }
      if (fn_leaf_write(&out, 7) != 1 || fn_last_error() != NULL) { a->err = 15; return NULL; }
    }
    if ((i & 15) == 1) {
      if (fn_nest_cleanup((i & 16) ? 1 : 3) != 23) { a->err = 16; return NULL; }
    }
    char *tc = cur_tc();
    if (!tc || *(volatile int64_t *)(tc + 70040) != 0 || *(volatile int64_t *)(tc + 208) != 0 ||
        *(volatile int64_t *)(tc + 70064) != 0) { a->err = 31; return NULL; }
  }
  if ((a->tid & 1) == 0) {
    if (fn_trap_err(1) != -99 || fn_last_error() == NULL) { a->err = 17; return NULL; }
  }
  pthread_barrier_wait(a->bar);
  if ((a->tid & 1) == 0) {
    if (fn_last_error() == NULL) { a->err = 18; return NULL; }
    if (fn_nonleaf_alloc(1) != 2 || fn_last_error() != NULL) { a->err = 19; return NULL; }
  } else {
    if (fn_last_error() != NULL) { a->err = 20; return NULL; }
    if (fn_nonleaf_alloc(2) != 2 || fn_last_error() != NULL) { a->err = 21; return NULL; }
  }
  if (fn_lib_detach() != 0) { a->err = 22; return NULL; }
  a->err = 0;
  return NULL;
}

int main(int argc, char **argv) {
  CHECK(argc == 2);
  CoffImg img;
  CHECK(coff_load_and_reloc(&img, argv[1]) == 0);

  fn_lib_init = (MS int (*)(void))coff_find_sym(&img, "alien_lib_init");
  fn_lib_detach = (MS int (*)(void))coff_find_sym(&img, "alien_lib_thread_detach");
  fn_lib_shutdown = (MS int (*)(void))coff_find_sym(&img, "alien_lib_shutdown");
  fn_last_error = (MS const char *(*)(void))coff_find_sym(&img, "alien_last_error");
  fn_leaf_read = (MS int64_t (*)(void *))coff_find_sym(&img, "w4b_leaf_read");
  fn_slow_leaf_read = (MS int64_t (*)(void *))coff_find_sym(&img, "xa_lf_slow_w4b_leaf_read");
  fn_leaf_write = (MS int64_t (*)(void *, int64_t))coff_find_sym(&img, "w4b_leaf_write");
  fn_nonleaf_alloc = (MS int64_t (*)(int64_t))coff_find_sym(&img, "w4b_nonleaf_alloc");
  fn_trap_err = (MS int64_t (*)(int64_t))coff_find_sym(&img, "w4b_trap_err");
  fn_probe_entry = (MS int64_t (*)(int64_t))coff_find_sym(&img, "w4b_probe_entry");
  fn_nest_cleanup = (MS int64_t (*)(int64_t))coff_find_sym(&img, "w4b_nest_with_cleanup");
  fn_nest_try = (MS int64_t (*)(int64_t))coff_find_sym(&img, "w4b_nest_try");
  fn_inner_cstr = (MS int64_t (*)(const char *))coff_find_sym(&img, "w4b_inner_cstr");
  fn_reg_cbs = (MS int64_t (*)(void))coff_find_sym(&img, "w4b_reg_cbs");
  fn_leaf_mix = (MS uint64_t (*)(uint64_t, uint64_t))coff_find_sym(&img, "w4b_leaf_mix");
  g_xfn1_addr = coff_find_sym(&img, "xfn_1");
  p_err_active = (int64_t *)coff_find_sym(&img, "rt_lib_err_active");
  p_tc_count = (int64_t *)coff_find_sym(&img, "rt_lib_tc_count");
  p_tc_key = (uint64_t *)coff_find_sym(&img, "rt_lib_tc_key");

  CHECK(fn_lib_init && fn_lib_detach && fn_lib_shutdown && fn_last_error);
  CHECK(fn_leaf_read && fn_slow_leaf_read && fn_leaf_write && fn_nonleaf_alloc && fn_trap_err);
  CHECK(fn_probe_entry && fn_nest_cleanup && fn_nest_try && fn_inner_cstr && fn_reg_cbs && fn_leaf_mix);
  CHECK(g_xfn1_addr && p_err_active && p_tc_count && p_tc_key);
  CHECK(install_w64_slow_witness(&img) == 0);

  /* 1. Lazy init through inline rt_lib_enter miss path with LastError preserved! */
  shim_SetLastError(0x13572468u);
  CHECK(fn_nonleaf_alloc(1) == 2);
  CHECK(shim_GetLastError() == 0x13572468u);
  CHECK(fn_lib_init() == 0);
  CHECK(fn_reg_cbs() == 1 && g_cb_ok != NULL && g_cb_trap != NULL);

  /* 2. 100 fast-path calls each preserving distinct LastError + clean TC state. */
  for (uint32_t i = 0; i < 100; i++) {
    uint32_t e = 0x20000000u + i * 17u;
    shim_SetLastError(e);
    CHECK(fn_nonleaf_alloc((int64_t)i) == 2);
    CHECK(shim_GetLastError() == e);
    char *tc = cur_tc();
    CHECK(tc && *(volatile int64_t *)(tc + 70040) == 0 && *(volatile int64_t *)(tc + 208) == 0 &&
          *(volatile int64_t *)(tc + 70064) == 0);
  }

  /* 3. Section 3.2 counterfactual arm (1) on fresh unattached pthread + LastError across TLS-miss attach. */
  {
    int err = -1;
    pthread_t th;
    CHECK(pthread_create(&th, NULL, cf_unattached_w64, &err) == 0);
    CHECK(pthread_join(th, NULL) == 0 && err == 0);
  }

  /* 4. Poisoned depth-0 TC[70064] 4-slot admission decline. */
  {
    char *tc = cur_tc();
    uint64_t dummy[2] = { 0, 0 };
    CHECK(tc != NULL);
    CHECK(*(volatile int64_t *)(tc + 70040) == 0 && *(volatile int64_t *)(tc + 70072) == 0 &&
          *(volatile int64_t *)(tc + 70064) == 0);
    *(volatile int64_t *)(tc + 70064) = (int64_t)(uintptr_t)dummy;
    CHECK(fn_nonleaf_alloc(5) == 2);
    CHECK(*(volatile int64_t *)(tc + 70064) == (int64_t)(uintptr_t)dummy);
    *(volatile int64_t *)(tc + 70064) = 0;
  }

  /* 5. Nested callbacks across outer sandbox modes 0, 1, 2, 3 + nested traps + callback trap sentinel. */
  int modes[4] = { 0, 1, 2, 3 };
  for (int i = 0; i < 4; i++) {
    CHECK(fn_nest_cleanup(modes[i]) == 23);
    CHECK(fn_nest_try(modes[i]) == 21);
  }
  CHECK(fn_trap_err(1) == -99 && fn_last_error() != NULL);
  CHECK(fn_nonleaf_alloc(3) == 2 && fn_last_error() == NULL);

  /* 6. 8-thread x 300-iter stress checking TC[70040]==TC[208]==TC[70064]==0 and LastError preservation. */
  __atomic_store_n(&g_concurrent_phase, 1, __ATOMIC_RELEASE);
  {
    pthread_t th[8];
    struct w_arg args[8];
    pthread_barrier_t bar;
    CHECK(pthread_barrier_init(&bar, NULL, 8) == 0);
    for (int i = 0; i < 8; i++) {
      args[i].tid = i;
      args[i].bar = &bar;
      args[i].err = -1;
      CHECK(pthread_create(&th[i], NULL, worker_w64, &args[i]) == 0);
    }
    for (int i = 0; i < 8; i++) {
      CHECK(pthread_join(th[i], NULL) == 0 && args[i].err == 0);
    }
    pthread_barrier_destroy(&bar);
  }

  CHECK(g_probe_fail == 0 && g_probe_calls >= 12);
  CHECK(__atomic_load_n(&g_w64_slow_witness_bad, __ATOMIC_SEQ_CST) == 0);
  CHECK(__atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST) >= 9);
  CHECK(fn_lib_detach() == 0);
  CHECK(__atomic_load_n(p_err_active, __ATOMIC_SEQ_CST) == 0);
  CHECK(fn_lib_shutdown() == 0);
  printf("W4B_WIN64_EMU_OK tls_gets=%lld probes=%d slow_witness=%lld\n",
         (long long)__atomic_load_n(&g_tlsget_calls, __ATOMIC_SEQ_CST),
         g_probe_calls,
         (long long)__atomic_load_n(&g_w64_slow_witness_calls, __ATOMIC_SEQ_CST));
  return 0;
}
