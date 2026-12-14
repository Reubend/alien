/* Live Win64 COFF ms_abi parity host for Wave 4D fixture pc_w4e.aln.
 * Loads an x86-64-pc-windows-msvc --lib COFF .obj of pc_w4e.aln into RWX memory, resolves Win32 imports via ms_abi
 * shims, verifies zero TlsGetValue calls and LastError preservation on all 3 Win64 Tier-1 leaves, and verifies exact
 * parity across all 9 exports (including Tier-2-declined-to-Tier-0 BigInt paths) under Win64 ms_abi.
 * Usage: host_w4e_win64 <path/to/pc_w4e_win64.obj>. Prints "W4E_WIN64_OK" on success. */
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
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4E_WIN64_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

#pragma pack(push, 1)
typedef struct { uint16_t machine, nsec; uint32_t ts, symptr, nsym; uint16_t optsz, ch; } CoffHdr;
typedef struct { char name[8]; uint32_t vsize, vaddr, rawsz, rawptr, relptr, lnptr; uint16_t nrel, nln; uint32_t ch; } CoffSec;
typedef struct { union { char sname[8]; struct { uint32_t zero, off; } l; } n; uint32_t value; int16_t sec; uint16_t type; uint8_t cls, naux; } CoffSym;
typedef struct { uint32_t va, sym; uint16_t type; } CoffRel;
#pragma pack(pop)

typedef struct {
  uint8_t *file; CoffHdr *h; CoffSec *secs; CoffSym *syms; char *strtab;
  uint8_t *base; size_t map_sz; uint64_t secbase[64]; uint8_t *thunks; int nthunk;
} CoffImg;

static const char *coff_symname(const CoffImg *c, const CoffSym *s, char buf[9]) {
  if (s->n.l.zero == 0) return c->strtab + s->n.l.off;
  memcpy(buf, s->n.sname, 8); buf[8] = '\0'; return buf;
}
static int coff_skip_sec(const CoffSec *s) {
  return !strncmp(s->name, ".pdata", 8) || !strncmp(s->name, ".xdata", 8) ||
         !strncmp(s->name, ".alienlf", 8) || !strncmp(s->name, ".debug", 6);
}

static __thread uint32_t t_last_err;
static volatile int64_t g_tlsget_calls;
static MS uint32_t shim_GetLastError(void) { return t_last_err; }
static MS void shim_SetLastError(uint32_t e) { t_last_err = e; }
static MS uint32_t shim_TlsAlloc(void) {
  pthread_key_t k; return pthread_key_create(&k, NULL) == 0 ? (uint32_t)k : 0xffffffffu;
}
static MS int shim_TlsFree(uint32_t k) { return pthread_key_delete((pthread_key_t)k) == 0; }
static MS void *shim_TlsGetValue(uint32_t k) {
  __atomic_add_fetch(&g_tlsget_calls, 1, __ATOMIC_RELAXED);
  void *v = pthread_getspecific((pthread_key_t)k);
  t_last_err = 0;
  return v;
}
static MS int shim_TlsSetValue(uint32_t k, void *v) { return pthread_setspecific((pthread_key_t)k, v) == 0; }
static MS void shim_AcquireSRWLockExclusive(uintptr_t *l) { while (__atomic_exchange_n(l, 1, __ATOMIC_ACQUIRE)) sched_yield(); }
static MS void shim_ReleaseSRWLockExclusive(uintptr_t *l) { __atomic_store_n(l, 0, __ATOMIC_RELEASE); }
static MS int shim_SleepConditionVariableSRW(void *cv, uintptr_t *l, uint32_t ms, uint32_t fl) {
  (void)cv; (void)ms; (void)fl; shim_ReleaseSRWLockExclusive(l); usleep(50); shim_AcquireSRWLockExclusive(l); return 1;
}
static MS void shim_WakeAllConditionVariable(void *cv) { (void)cv; }
static MS int shim_CloseHandle(void *h) { (void)h; return 1; }
static MS void *shim_CreateFileA(const char *n, uint32_t a, uint32_t s, void *sa, uint32_t c, uint32_t f, void *t) {
  (void)n; (void)a; (void)s; (void)sa; (void)c; (void)f; (void)t; t_last_err = 2; return (void *)(intptr_t)-1;
}
static MS int shim_ReadFile(void *h, void *b, uint32_t n, uint32_t *got, void *ov) {
  (void)h; (void)b; (void)n; (void)ov; if (got) *got = 0; return 1;
}
static MS int shim_WriteFile(void *h, const void *b, uint32_t n, uint32_t *put, void *ov) {
  (void)ov; int fd = (h == (void *)2) ? 2 : 1; ssize_t r = write(fd, b, n);
  if (put) *put = r > 0 ? (uint32_t)r : 0; return r >= 0;
}
static MS void *shim_GetStdHandle(uint32_t id) { return (id == (uint32_t)-12) ? (void *)2 : (void *)1; }
static MS void *shim_VirtualAlloc(void *addr, size_t sz, uint32_t type, uint32_t prot) {
  int p = ((prot & 0xffu) == 0x40) ? (PROT_READ | PROT_WRITE | PROT_EXEC) :
          ((prot & 0xffu) == 0x01) ? PROT_NONE : (PROT_READ | PROT_WRITE);
  if (type & 0x2000u) {
    void *m = mmap(addr, sz, (type & 0x1000u) ? p : PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS | (addr ? MAP_FIXED_NOREPLACE : 0), -1, 0);
    return m == MAP_FAILED ? NULL : m;
  }
  if (type & 0x1000u) return mprotect(addr, sz, p) == 0 ? addr : NULL;
  return NULL;
}
static MS int shim_VirtualFree(void *addr, size_t sz, uint32_t type) {
  if (type & 0x4000u) { mprotect(addr, sz, PROT_NONE); madvise(addr, sz, MADV_DONTNEED); }
  return 1;
}
static MS int shim_VirtualProtect(void *a, size_t s, uint32_t np, uint32_t *op) {
  int p = ((np & 0xffu) == 0x40) ? (PROT_READ | PROT_WRITE | PROT_EXEC) : (PROT_READ | PROT_WRITE);
  if (op) *op = 4; return mprotect(a, s, p) == 0;
}
static MS void shim_ExitProcess(uint32_t c) { _exit((int)c); }
static MS uint32_t shim_GetCurrentThreadId(void) { return (uint32_t)syscall(SYS_gettid); }
static MS void shim_GetCurrentThreadStackLimits(uintptr_t *lo, uintptr_t *hi) {
  pthread_attr_t a; void *base = NULL; size_t sz = 0;
  pthread_getattr_np(pthread_self(), &a); pthread_attr_getstack(&a, &base, &sz); pthread_attr_destroy(&a);
  *lo = (uintptr_t)base; *hi = (uintptr_t)base + sz;
}
static MS int shim_GetProcessTimes(void *h, void *a, void *b, void *c, void *d) { (void)h;(void)a;(void)b;(void)c;(void)d; return 0; }
static MS int shim_GetThreadTimes(void *h, void *a, void *b, void *c, void *d) { (void)h;(void)a;(void)b;(void)c;(void)d; return 0; }
static MS void shim_GetSystemTimePreciseAsFileTime(uint64_t *ft) {
  struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
  *ft = (uint64_t)ts.tv_sec * 10000000ULL + (uint64_t)ts.tv_nsec / 100ULL + 116444736000000000ULL;
}
static MS int shim_SetFilePointerEx(void *h, int64_t d, int64_t *n, uint32_t m) { (void)h;(void)d;(void)n;(void)m; return 0; }
static MS int shim_SwitchToThread(void) { sched_yield(); return 1; }
static MS int shim_WSAGetLastError(void) { return 0; }
static MS int shim_WSAPoll(void *a, unsigned long n, int t) { (void)a;(void)n;(void)t; return -1; }
static MS int shim_closesocket(uintptr_t s) { (void)s; return 0; }
static MS int shim_sendto(uintptr_t s, const char *b, int l, int f, const void *to, int tl) { (void)s;(void)b;(void)l;(void)f;(void)to;(void)tl; return -1; }
static MS int shim_QueryPerformanceFrequency(int64_t *f) { *f = 1000000000LL; return 1; }
static MS int shim_QueryPerformanceCounter(int64_t *c) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  *c = (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec; return 1;
}
static MS void shim_Sleep(uint32_t ms) { usleep(ms * 1000); }
static MS void *shim_CreateThread(void *a, size_t ss, void *fn, void *p, uint32_t f, uint32_t *id) {
  (void)a; (void)ss; (void)fn; (void)p; (void)f; (void)id; return NULL;
}
static MS uint32_t shim_WaitForSingleObject(void *h, uint32_t ms) { (void)h; (void)ms; return 0; }
static MS void shim_GetSystemInfo(uint8_t *si) { memset(si, 0, 48); uint32_t n = 4; memcpy(si + 32, &n, 4); }
static MS uint32_t shim_GetEnvironmentVariableA(const char *k, char *b, uint32_t n) { (void)k; (void)b; (void)n; return 0; }
static MS int shim_BCryptGenRandom(void *a, uint8_t *b, uint32_t n, uint32_t f) {
  (void)a; (void)f; for (uint32_t i = 0; i < n; i++) b[i] = (uint8_t)(i * 37 + 13); return 0;
}
static MS void shim_chkstk(void) {}

static const struct { const char *name; void *fn; } g_imports[] = {
  {"GetLastError", (void *)shim_GetLastError}, {"SetLastError", (void *)shim_SetLastError},
  {"TlsAlloc", (void *)shim_TlsAlloc}, {"TlsFree", (void *)shim_TlsFree},
  {"TlsGetValue", (void *)shim_TlsGetValue}, {"TlsSetValue", (void *)shim_TlsSetValue},
  {"AcquireSRWLockExclusive", (void *)shim_AcquireSRWLockExclusive},
  {"ReleaseSRWLockExclusive", (void *)shim_ReleaseSRWLockExclusive},
  {"SleepConditionVariableSRW", (void *)shim_SleepConditionVariableSRW},
  {"WakeAllConditionVariable", (void *)shim_WakeAllConditionVariable},
  {"CloseHandle", (void *)shim_CloseHandle}, {"CreateFileA", (void *)shim_CreateFileA},
  {"ReadFile", (void *)shim_ReadFile}, {"WriteFile", (void *)shim_WriteFile},
  {"GetStdHandle", (void *)shim_GetStdHandle}, {"VirtualAlloc", (void *)shim_VirtualAlloc},
  {"VirtualFree", (void *)shim_VirtualFree}, {"VirtualProtect", (void *)shim_VirtualProtect},
  {"ExitProcess", (void *)shim_ExitProcess}, {"GetCurrentThreadId", (void *)shim_GetCurrentThreadId},
  {"GetCurrentThreadStackLimits", (void *)shim_GetCurrentThreadStackLimits},
  {"GetProcessTimes", (void *)shim_GetProcessTimes}, {"GetThreadTimes", (void *)shim_GetThreadTimes},
  {"GetSystemTimePreciseAsFileTime", (void *)shim_GetSystemTimePreciseAsFileTime},
  {"SetFilePointerEx", (void *)shim_SetFilePointerEx}, {"SwitchToThread", (void *)shim_SwitchToThread},
  {"WSAGetLastError", (void *)shim_WSAGetLastError}, {"WSAPoll", (void *)shim_WSAPoll},
  {"closesocket", (void *)shim_closesocket}, {"sendto", (void *)shim_sendto},
  {"QueryPerformanceFrequency", (void *)shim_QueryPerformanceFrequency},
  {"QueryPerformanceCounter", (void *)shim_QueryPerformanceCounter},
  {"Sleep", (void *)shim_Sleep}, {"CreateThread", (void *)shim_CreateThread},
  {"WaitForSingleObject", (void *)shim_WaitForSingleObject}, {"GetSystemInfo", (void *)shim_GetSystemInfo},
  {"GetEnvironmentVariableA", (void *)shim_GetEnvironmentVariableA},
  {"BCryptGenRandom", (void *)shim_BCryptGenRandom}, {"__chkstk", (void *)shim_chkstk},
  {NULL, NULL}
};

static uint64_t coff_thunk(CoffImg *c, void *fn) {
  uint8_t *t = c->thunks + (size_t)c->nthunk * 16; c->nthunk++;
  uint64_t addr = (uint64_t)(uintptr_t)fn;
  t[0] = 0x49; t[1] = 0xbb; memcpy(t + 2, &addr, 8); t[10] = 0x41; t[11] = 0xff; t[12] = 0xe3;
  return (uint64_t)(uintptr_t)t;
}
static int coff_load(CoffImg *c, const char *path) {
  memset(c, 0, sizeof(*c));
  FILE *f = fopen(path, "rb"); CHECK(f != NULL);
  CHECK(fseek(f, 0, SEEK_END) == 0); long sz = ftell(f); CHECK(sz > 20);
  CHECK(fseek(f, 0, SEEK_SET) == 0);
  c->file = malloc((size_t)sz); CHECK(c->file != NULL);
  CHECK(fread(c->file, 1, (size_t)sz, f) == (size_t)sz); fclose(f);
  c->h = (CoffHdr *)c->file; CHECK(c->h->machine == 0x8664 && c->h->nsec < 64);
  c->secs = (CoffSec *)(c->file + sizeof(CoffHdr) + c->h->optsz);
  c->syms = (CoffSym *)(c->file + c->h->symptr);
  c->strtab = (char *)(c->syms + c->h->nsym);
  size_t off = 0;
  for (uint16_t i = 0; i < c->h->nsec; i++) {
    if (coff_skip_sec(&c->secs[i])) continue;
    off = (off + 4095) & ~4095UL;
    size_t ssz = c->secs[i].rawsz ? c->secs[i].rawsz : c->secs[i].vsize;
    off += ssz ? ssz : 64;
  }
  off = (off + 4095) & ~4095UL;
  size_t thunk_off = off; off += 4096;
  c->map_sz = off;
  c->base = mmap(NULL, c->map_sz, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  CHECK(c->base != MAP_FAILED);
  c->thunks = c->base + thunk_off;
  off = 0;
  for (uint16_t i = 0; i < c->h->nsec; i++) {
    if (coff_skip_sec(&c->secs[i])) continue;
    off = (off + 4095) & ~4095UL;
    c->secbase[i] = (uint64_t)(uintptr_t)(c->base + off);
    if (c->secs[i].rawptr && c->secs[i].rawsz) memcpy(c->base + off, c->file + c->secs[i].rawptr, c->secs[i].rawsz);
    size_t ssz = c->secs[i].rawsz ? c->secs[i].rawsz : c->secs[i].vsize;
    off += ssz ? ssz : 64;
  }
  uint64_t *saddr = calloc(c->h->nsym, sizeof(uint64_t)); CHECK(saddr != NULL);
  for (uint32_t i = 0; i < c->h->nsym; i++) {
    CoffSym *s = &c->syms[i]; char nb[9]; const char *nm = coff_symname(c, s, nb);
    if (s->sec > 0 && s->sec <= c->h->nsec) saddr[i] = c->secbase[s->sec - 1] + s->value;
    else if (s->sec == 0 && s->cls == 2) {
      const char *imp = strncmp(nm, "__imp_", 6) == 0 ? nm + 6 : nm;
      void *fn = NULL;
      for (int k = 0; g_imports[k].name; k++) if (!strcmp(imp, g_imports[k].name)) { fn = g_imports[k].fn; break; }
      if (!fn) { fprintf(stderr, "unresolved Win64 import: %s\n", nm); free(saddr); return __LINE__; }
      if (strncmp(nm, "__imp_", 6) == 0) {
        uint64_t *slot = (uint64_t *)(c->thunks + (size_t)c->nthunk * 16); c->nthunk++;
        *slot = (uint64_t)(uintptr_t)fn; saddr[i] = (uint64_t)(uintptr_t)slot;
      } else saddr[i] = coff_thunk(c, fn);
    }
    i += s->naux;
  }
  for (uint16_t i = 0; i < c->h->nsec; i++) {
    if (coff_skip_sec(&c->secs[i]) || !c->secs[i].nrel) continue;
    CoffRel *rs = (CoffRel *)(c->file + c->secs[i].relptr);
    for (uint16_t k = 0; k < c->secs[i].nrel; k++) {
      uint8_t *p = (uint8_t *)(uintptr_t)(c->secbase[i] + rs[k].va);
      uint64_t target = saddr[rs[k].sym]; CHECK(target != 0);
      if (rs[k].type == 1) { int64_t add; memcpy(&add, p, 8); uint64_t v = target + (uint64_t)add; memcpy(p, &v, 8); }
      else if (rs[k].type == 4) {
        int32_t add; memcpy(&add, p, 4);
        int64_t d = (int64_t)target + add - (int64_t)(uintptr_t)(p + 4);
        CHECK(d >= INT32_MIN && d <= INT32_MAX);
        int32_t d32 = (int32_t)d; memcpy(p, &d32, 4);
      } else { fprintf(stderr, "unsupported COFF reloc %u\n", rs[k].type); free(saddr); return __LINE__; }
    }
  }
  free(saddr); return 0;
}
static void *coff_find(const CoffImg *c, const char *name) {
  for (uint32_t i = 0; i < c->h->nsym; i++) {
    CoffSym *s = &c->syms[i]; char nb[9];
    if (s->sec > 0 && s->cls == 2 && !strcmp(coff_symname(c, s, nb), name))
      return (void *)(uintptr_t)(c->secbase[s->sec - 1] + s->value);
    i += s->naux;
  }
  return NULL;
}

typedef MS int64_t (*fn0_t)(void);
typedef MS int64_t (*fn1_t)(int64_t);
typedef MS int64_t (*fn1u_t)(uint64_t);
typedef MS int64_t (*fn2_t)(int64_t, int64_t);
typedef MS int64_t (*fn2p_t)(int64_t, void *);
typedef MS int64_t (*fn2pi_t)(void *, int64_t);
typedef MS int64_t (*fn3_t)(int64_t, int64_t, int64_t);
typedef MS int64_t (*fn3p_t)(int64_t, int64_t, void *);
typedef MS int64_t (*fn3pi_t)(void *, int64_t, int64_t);
typedef MS int64_t (*fn3ppi_t)(void *, void *, int64_t);
typedef MS int64_t (*fn4_t)(int64_t, void *, void *, void *);
typedef MS int64_t (*fn12_t)(int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t,int64_t);

typedef MS int64_t (*fn4i_t)(int64_t, int64_t, int64_t, int64_t);
typedef MS int64_t (*fn7_t)(void *, int64_t, int64_t, int64_t, int64_t, int64_t, void *);
typedef MS int64_t (*fn8_t)(int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t);
typedef MS int64_t (*fn3pip_t)(void *, int64_t, void *);

int main(int argc, char **argv) {
  CHECK(argc == 2);
  CoffImg img; CHECK(coff_load(&img, argv[1]) == 0);
  fn0_t init = (fn0_t)coff_find(&img, "alien_lib_init"); CHECK(init != NULL);
  CHECK(init() == 0);

  fn2_t rpart = (fn2_t)coff_find(&img, "w4e_u64_range_partition"); CHECK(rpart);
  fn3p_t senc = (fn3p_t)coff_find(&img, "w4e_struct_encode"); CHECK(senc);
  fn7_t squery = (fn7_t)coff_find(&img, "w4e_sketch_query"); CHECK(squery);
  fn4i_t vcodes = (fn4i_t)coff_find(&img, "w4e_verify_codes"); CHECK(vcodes);
  fn8_t bdec = (fn8_t)coff_find(&img, "w4e_bool_decide"); CHECK(bdec);
  fn2_t gdiv = (fn2_t)coff_find(&img, "w4e_guarded_div"); CHECK(gdiv);
  fn3pip_t r8fw = (fn3pip_t)coff_find(&img, "w4e_r8nc_fast_write"); CHECK(r8fw);
  fn2pi_t nstub = (fn2pi_t)coff_find(&img, "w4e_neg_err_stub"); CHECK(nstub);
  fn4i_t at1 = (fn4i_t)coff_find(&img, "w4e_aligned_tier1"); CHECK(at1);

  /* All 3 Win64 Tier-1 leaves: zero TlsGetValue calls, LastError preserved, and 16B alignment! */
  CHECK((((uintptr_t)at1) & 15u) == 0u);
  CHECK((((uintptr_t)vcodes) & 15u) == 0u);
  CHECK((((uintptr_t)bdec) & 15u) == 0u);
  t_last_err = 0x55aa1234u;
  int64_t c0 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED);
  CHECK(vcodes(1, 1, 1, 0) == -1 && vcodes(1, 0, 0, 1) == 1 && vcodes(2, 1, 1, 1) == 0);
  CHECK(vcodes(1, 1, 0, 2) == 1 && vcodes(1, 0, 1, 2) == 0 && vcodes(1, 1, 1, 3) == 1 && vcodes(1, 1, 2, 3) == 0);
  CHECK(bdec(5, 50, 1, 0, 0, 0, 0, 0) == 1 && bdec(5, 50, 0, 10, 20, 0, 0, 0) == 1);
  CHECK(bdec(5, 50, 0, 10, 60, 0, 0, 0) == 0 && bdec(0, 50, 0, 0, 0, 7, 9, 4) == 1 && bdec(0, 50, 0, 0, 0, 7, 4, 9) == 0);
  CHECK(at1(10, 20, 30, 12) == (30 + 40 - (30 ^ 12)));
  CHECK(at1(-500, 1234, -77, 99) == (-1500 + 2468 - ((-77) ^ 99)));
  CHECK(at1(2000000, 1, 2, 3) == 0);
  CHECK(__atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED) == c0);
  CHECK(t_last_err == 0x55aa1234u);

  /* Tier-2-declined-to-Tier-0 exports and Tier-0 negative control still produce exact semantics on Win64. */
  CHECK(rpart(0, 42) == -1 && rpart(1, 42) == 0 && rpart(2, -2) == 0 && rpart(2, -1) == 1 && rpart(2, 0) == 1);
  CHECK(rpart(100, 0) == 50 && rpart(100, (-9223372036854775807LL - 1LL)) == 0 && rpart(100, 9223372036854775807LL) == 99);
  int64_t eo = 0;
  CHECK(senc(0xa82f30eaLL, 0xa82f3000LL, &eo) == 2 && eo == 0x30eaLL);
  CHECK(senc(-5, 10, &eo) == 1);
  uint32_t tbl[256]; for (uint32_t i = 0; i < 256; i++) tbl[i] = (i * 17u + 3u) & 255u;
  int32_t qo = -1;
  CHECK(squery(tbl, 256 * 4, 16, 4, 1000, 42, &qo) == 0 && qo >= 0 && qo < 256);
  CHECK(squery(tbl, 256 * 4, 13, 5, 1000, 999, &qo) == 0 && qo >= 0 && qo < 256);
  CHECK(gdiv(100, 7) == 14 && gdiv(-100, 7) == -15 && gdiv(100, 0) == -77);
  uint8_t msg[24] = "hello_wave4e_slow_path!!";
  int64_t fwo = 0;
  CHECK(r8fw(msg, 10, &fwo) == 0 && fwo == 20);
  CHECK(r8fw(msg, 20, &fwo) == 1 && fwo == 20);
  CHECK(nstub(NULL, 5) == -1 && nstub(msg, 5000) == -2 && nstub(msg, 12) == 12);

  fn2_t nmix = (fn2_t)coff_find(&img, "w4e_neg_mixed_sort");
  typedef MS int64_t (*fn1_t)(int64_t);
  fn1_t r7sib = (fn1_t)coff_find(&img, "w4e_r7b_sib_false");
  CHECK(nmix && r7sib);
  CHECK(nmix(2, -5) == -1 && nmix(100, 0) == -26 && nmix(100, 5) == 50);
  int64_t c1 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED);
  CHECK(r7sib(0) == 0 && r7sib(1) == 1 && r7sib(2) == 1 && r7sib(99) == 0);
  CHECK(__atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED) == c1);

  printf("W4E_WIN64_OK\n");
  return 0;
}
