/* Live Win64 COFF ms_abi parity host for the untagged Tier-1 leaf fixture pc_w4g.aln (raw `c-ptr` carriers, R12, R13).
 * Loads an x86-64-pc-windows-msvc --lib COFF .obj of pc_w4g.aln into RWX memory (the loader and the ms_abi Win32
 * shims are those of host_w4e_win64.c), checks every Tier-1 export against a C reference with zero TlsGetValue calls
 * and LastError preserved, including the ten-pointer exports whose last six pointers are stack-passed under Win64, a
 * stack-passed pointer >= 2^56 that must bail at the entry check, and a Tier-2 bailout (built with --win64-leaf-tier2).
 * Usage: host_w4g_win64 <path/to/pc_w4g_win64.obj>. Prints "W4G_WIN64_OK" on success. */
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
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4G_WIN64_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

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
  if (put) *put = r > 0 ? (uint32_t)r : 0;
  return r >= 0;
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
  if (op) *op = 4;
  return mprotect(a, s, p) == 0;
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
typedef MS int64_t (*fnpi_t)(void *, int32_t);
typedef MS int64_t (*fnpp_t)(void *, void *);
typedef MS int64_t (*fnp_t)(void *);
typedef MS int64_t (*fn10p_t)(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
typedef MS int64_t (*fnpw_t)(void *, int64_t);

static uint8_t buf[8192] __attribute__((aligned(16)));
static int64_t ref_chase(const uint8_t *p, int64_t n) {
  int64_t acc = 0;
  for (int64_t i = 0; i < n; i++) { uint32_t w; memcpy(&w, p + 4 * i, 4); acc = (acc + ((w & 65535u) ^ ((w >> 16) & 4095u))) & 4294967295LL; }
  return acc;
}
static int64_t ref_mix(const uint8_t *p, int64_t n) { uint64_t acc = 0; for (int64_t i = 0; i < n; i++) acc = ((acc << 3) + p[i]) & ((1ULL << 60) - 1); return (int64_t)acc; }
static int64_t ref_stride(const uint8_t *p, int64_t n) { int64_t acc = 0; for (int64_t i = 0; i < n; i += 3) acc += p[2 * i]; return acc; }

int main(int argc, char **argv) {
  CHECK(argc == 2);
  CoffImg img; CHECK(coff_load(&img, argv[1]) == 0);
  fn0_t init = (fn0_t)coff_find(&img, "alien_lib_init"); CHECK(init != NULL);
  CHECK(init() == 0);
  fnpi_t chase = (fnpi_t)coff_find(&img, "w4g_chase"); CHECK(chase);
  fnpp_t pkt = (fnpp_t)coff_find(&img, "w4g_pkt"); CHECK(pkt);
  fn10p_t many = (fn10p_t)coff_find(&img, "w4g_many"); CHECK(many);
  fnpi_t stride = (fnpi_t)coff_find(&img, "w4g_stride"); CHECK(stride);
  fnp_t pid = (fnp_t)coff_find(&img, "w4g_ptr_id"); CHECK(pid);
  fnpp_t pdiff = (fnpp_t)coff_find(&img, "w4g_ptr_diff"); CHECK(pdiff);
  fn10p_t pick = (fn10p_t)coff_find(&img, "w4g_pick"); CHECK(pick);
  fnpw_t wr = (fnpw_t)coff_find(&img, "w4g_wr"); CHECK(wr);
  fnpi_t mix = (fnpi_t)coff_find(&img, "w4g_mix"); CHECK(mix);
  for (int i = 0; i < 8192; i++) buf[i] = (uint8_t)(i * 37 + (i >> 3) + 11);

  t_last_err = 0x55aa1234u;
  int64_t c0 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED);
  for (int32_t n = 0; n <= 300; n += 7) CHECK(chase(buf, n) == ref_chase(buf, n));
  CHECK(chase(buf, 2048) == ref_chase(buf, 2048) && chase(buf, -1) == -1 && chase(NULL, 5) == -1);
  int64_t o = 0;
  CHECK(pkt(buf, &o) == 1 && o == (int64_t)buf[0] + (int64_t)(((uint32_t)buf[1] << 24) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 8) | buf[4]));
  CHECK(pkt(NULL, &o) == -1 && pkt(buf, NULL) == -1);
  CHECK(many(buf, buf + 1, buf + 2, buf + 3, buf + 4, buf + 5, buf + 6, buf + 7, buf + 8, buf + 9) ==
        (int64_t)buf[0] + buf[2] + buf[4] + buf[6] + buf[8] + buf[10] + buf[12] + buf[14] + buf[16] + buf[18]);
  CHECK(many(buf, buf, buf, buf, buf, buf, buf, buf, buf, NULL) == -1);
  CHECK(many(buf, buf, buf, buf, NULL, buf, buf, buf, buf, buf) == -1);
  for (int32_t n = 0; n <= 1000; n += 13) CHECK(stride(buf + 1, n) == ref_stride(buf + 1, n));
  CHECK(pid(buf) == (int64_t)(uintptr_t)buf && pid((void *)0x00ffffffffffffffULL) == 0x00ffffffffffffffLL);
  CHECK(pdiff(buf, buf + 100) == 100 && pdiff(buf + 7, buf) == -7);
  for (int32_t n = 0; n <= 4096; n += 97) CHECK(mix(buf, n) == ref_mix(buf, n));
  CHECK(mix(buf, 4097) == -1 && mix(NULL, 3) == -1);
  CHECK(pick(NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, buf) == (int64_t)(uintptr_t)buf);
  CHECK(pick(buf, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, buf + 5) == buf[5]);
  int32_t w32[4] = {0, 0, 0, 0};
  CHECK(wr(w32, -12345) == 1 && w32[1] == -12345 && wr(NULL, 5) == 0);
  CHECK(__atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED) == c0);
  CHECK(t_last_err == 0x55aa1234u);
  /* A stack-passed pointer >= 2^56 (the tenth Win64 argument) and a register one both take the entry's 56-bit check to
   * the slow path (which calls TlsGetValue) and keep exact semantics; an out-of-range i32 write bails too (Tier 2). */
  int64_t c1 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED);
  CHECK(pick(NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (void *)0x0100000000000000ULL) == 0x0100000000000000LL);
  int64_t c2 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED); CHECK(c2 > c1);
  CHECK(many(NULL, buf, buf, buf, buf, buf, buf, buf, buf, (void *)0x0100000000000000ULL) == -1);
  int64_t c3 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED); CHECK(c3 > c2);
  CHECK(pid((void *)0x0100000000000000ULL) == 0x0100000000000000LL);
  int64_t c4 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED); CHECK(c4 > c3);
  /* Pointers at or above 2^56 take the slow path and keep exact semantics. */
  CHECK(pid((void *)0x0100000000000000ULL) == 0x0100000000000000LL && pid((void *)0x7ffffffffffffff8ULL) == 0x7ffffffffffffff8LL);
  CHECK(pdiff((void *)0x0100000000000000ULL, (void *)0x0100000000000010ULL) == 16);

  /* Last: an out-of-range i32 write takes the Tier-2 bailout to the slow path (TlsGetValue) and stores nothing. */
  int64_t c5 = __atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED);
  (void)wr(w32, 1LL << 40); CHECK(w32[1] == -12345);
  CHECK(__atomic_load_n(&g_tlsget_calls, __ATOMIC_RELAXED) > c5);
  (void)c4;

  printf("W4G_WIN64_OK\n");
  return 0;
}
