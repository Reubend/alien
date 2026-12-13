/* tests/multi_target/fixtures/leaf_cabi/host_w4c_win64.c -- Live Win64 COFF ms_abi loader & parity host for Wave 4C.
 * Loads an x86-64-pc-windows-msvc --lib COFF .obj of pc_w4c.aln into RWX memory, resolves Win32 imports via ms_abi
 * shims, verifies zero TlsGetValue calls and LastError preservation on all 8 Win64 Tier-1 leaves, and verifies exact
 * BigInt / div-by-zero / MIN_FIXNUM / INT64_MIN / negative-modulo / cold-string semantics on all 16 exports under Win64 ms_abi.
 * Usage: host_w4c_win64 <path/to/pc_w4c_win64.obj>. Prints "W4C_WIN64_OK" on success. */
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
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "W4C_WIN64_FAIL line %d: %s\n", __LINE__, #x); return __LINE__; } } while (0)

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
static MS void shim_ExitProcess(uint32_t c) { _exit((int)c); }
static MS uint32_t shim_GetCurrentThreadId(void) { return (uint32_t)syscall(SYS_gettid); }
static MS void shim_GetCurrentThreadStackLimits(uintptr_t *lo, uintptr_t *hi) {
  pthread_attr_t a; void *base = NULL; size_t sz = 0;
  pthread_getattr_np(pthread_self(), &a); pthread_attr_getstack(&a, &base, &sz); pthread_attr_destroy(&a);
  *lo = (uintptr_t)base; *hi = (uintptr_t)base + sz;
}
static MS uint32_t shim_GetEnvironmentVariableA(const char *n, char *b, uint32_t sz) {
  const char *v = getenv(n);
  if (!v) { t_last_err = 203; return 0; }
  uint32_t l = (uint32_t)strlen(v);
  if (l + 1 > sz) return l + 1;
  memcpy(b, v, l + 1); return l;
}
static MS int shim_GetProcessTimes(void *h, void *a, void *b, void *c, void *d) { (void)h;(void)a;(void)b;(void)c;(void)d; return 0; }
static MS int shim_GetThreadTimes(void *h, void *a, void *b, void *c, void *d) { (void)h;(void)a;(void)b;(void)c;(void)d; return 0; }
static MS void *shim_GetStdHandle(int n) { return (void *)(intptr_t)(n == -11 ? 1 : n == -12 ? 2 : 0x100); }
static MS void shim_GetSystemTimePreciseAsFileTime(uint64_t *ft) {
  struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
  *ft = (uint64_t)ts.tv_sec * 10000000ULL + (uint64_t)ts.tv_nsec / 100ULL + 116444736000000000ULL;
}
static MS int shim_QueryPerformanceCounter(int64_t *c) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  *c = (int64_t)ts.tv_sec * 1000000000LL + (int64_t)ts.tv_nsec; return 1;
}
static MS int shim_QueryPerformanceFrequency(int64_t *f) { *f = 1000000000LL; return 1; }
static MS int shim_SetFilePointerEx(void *h, int64_t d, int64_t *n, uint32_t m) { (void)h;(void)d;(void)n;(void)m; return 0; }
static MS void shim_Sleep(uint32_t ms) { usleep(ms * 1000u); }
static MS int shim_SwitchToThread(void) { sched_yield(); return 1; }
static int win_prot(uint32_t p) {
  switch (p & 0xffu) {
    case 0x01: return PROT_NONE; case 0x02: return PROT_READ; case 0x04: return PROT_READ | PROT_WRITE;
    case 0x10: return PROT_EXEC; case 0x20: return PROT_READ | PROT_EXEC; case 0x40: return PROT_READ | PROT_WRITE | PROT_EXEC;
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
  if (type & 0x1000u) { if (mprotect(addr, sz, win_prot(prot)) != 0) { t_last_err = 87; return NULL; } return addr; }
  t_last_err = 87; return NULL;
}
static MS int shim_VirtualFree(void *addr, size_t sz, uint32_t type) {
  if (type & 0x4000u) { mprotect(addr, sz, PROT_NONE); madvise(addr, sz, MADV_DONTNEED); } return 1;
}
static MS int shim_VirtualProtect(void *addr, size_t sz, uint32_t np, uint32_t *op) {
  if (op) *op = 4; return mprotect(addr, sz, win_prot(np)) == 0;
}
static MS int shim_WSAGetLastError(void) { return 0; }
static MS int shim_WSAPoll(void *a, unsigned long n, int t) { (void)a;(void)n;(void)t; return -1; }
static MS int shim_closesocket(uintptr_t s) { (void)s; return 0; }
static MS int shim_sendto(uintptr_t s, const char *b, int l, int f, const void *to, int tl) { (void)s;(void)b;(void)l;(void)f;(void)to;(void)tl; return -1; }
static MS int shim_WriteFile(void *h, const void *b, uint32_t n, uint32_t *w, void *ov) {
  (void)ov; ssize_t r = write((int)(intptr_t)h, b, n); if (w) *w = r > 0 ? (uint32_t)r : 0; return r >= 0;
}

static void *resolve_external(const char *nm) {
  static const struct { const char *name; void *fn; } tbl[] = {
    { "AcquireSRWLockExclusive", (void *)shim_AcquireSRWLockExclusive },
    { "CloseHandle", (void *)shim_CloseHandle }, { "CreateFileA", (void *)shim_CreateFileA },
    { "ExitProcess", (void *)shim_ExitProcess }, { "GetCurrentThreadId", (void *)shim_GetCurrentThreadId },
    { "GetCurrentThreadStackLimits", (void *)shim_GetCurrentThreadStackLimits },
    { "GetEnvironmentVariableA", (void *)shim_GetEnvironmentVariableA },
    { "GetLastError", (void *)shim_GetLastError }, { "GetProcessTimes", (void *)shim_GetProcessTimes },
    { "GetStdHandle", (void *)shim_GetStdHandle },
    { "GetSystemTimePreciseAsFileTime", (void *)shim_GetSystemTimePreciseAsFileTime },
    { "GetThreadTimes", (void *)shim_GetThreadTimes },
    { "QueryPerformanceCounter", (void *)shim_QueryPerformanceCounter },
    { "QueryPerformanceFrequency", (void *)shim_QueryPerformanceFrequency },
    { "ReleaseSRWLockExclusive", (void *)shim_ReleaseSRWLockExclusive },
    { "SetFilePointerEx", (void *)shim_SetFilePointerEx }, { "SetLastError", (void *)shim_SetLastError },
    { "Sleep", (void *)shim_Sleep }, { "SleepConditionVariableSRW", (void *)shim_SleepConditionVariableSRW },
    { "SwitchToThread", (void *)shim_SwitchToThread }, { "TlsAlloc", (void *)shim_TlsAlloc },
    { "TlsFree", (void *)shim_TlsFree }, { "TlsGetValue", (void *)shim_TlsGetValue },
    { "TlsSetValue", (void *)shim_TlsSetValue }, { "VirtualAlloc", (void *)shim_VirtualAlloc },
    { "VirtualFree", (void *)shim_VirtualFree }, { "VirtualProtect", (void *)shim_VirtualProtect },
    { "WSAGetLastError", (void *)shim_WSAGetLastError }, { "WSAPoll", (void *)shim_WSAPoll },
    { "WakeAllConditionVariable", (void *)shim_WakeAllConditionVariable },
    { "WriteFile", (void *)shim_WriteFile }, { "closesocket", (void *)shim_closesocket },
    { "sendto", (void *)shim_sendto },
  };
  for (size_t i = 0; i < sizeof(tbl) / sizeof(tbl[0]); i++)
    if (strcmp(tbl[i].name, nm) == 0) return tbl[i].fn;
  return NULL;
}

static uint64_t make_abs_thunk(CoffImg *c, void *target) {
  uint8_t *t = c->thunks + 16 * c->nthunk++;
  t[0] = 0xff; t[1] = 0x25; memset(t + 2, 0, 4); memcpy(t + 6, &target, 8);
  return (uint64_t)(uintptr_t)t;
}

static int coff_load_and_reloc(CoffImg *c, const char *path) {
  memset(c, 0, sizeof(*c));
  FILE *f = fopen(path, "rb"); if (!f) return -1;
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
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
    total = (total + sz + 127) & ~63ul;
  }
  c->map_sz = total + (size_t)(c->h->nsym + 8) * 16 + 4096;
  c->base = (uint8_t *)mmap(NULL, c->map_sz, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (c->base == MAP_FAILED) return -5;
  size_t off = 0;
  for (int i = 0; i < c->h->nsec; i++) {
    CoffSec *s = &c->secs[i];
    if (coff_skip_sec(s)) { c->secbase[i + 1] = 0; continue; }
    c->secbase[i + 1] = (uint64_t)(uintptr_t)(c->base + off);
    if (s->rawptr && s->rawsz) memcpy(c->base + off, c->file + s->rawptr, s->rawsz);
    size_t sz = s->rawsz > s->vsize ? s->rawsz : s->vsize;
    off = (off + sz + 127) & ~63ul;
  }
  c->thunks = c->base + off;
  uint64_t *cache = (uint64_t *)calloc(c->h->nsym, sizeof(uint64_t));
  if (!cache) return -6;
  for (int i = 0; i < c->h->nsec; i++) {
    CoffSec *s = &c->secs[i];
    if (coff_skip_sec(s) || !c->secbase[i + 1]) continue;
    CoffRel *r = (CoffRel *)(c->file + s->relptr);
    uint32_t nrel = s->nrel, start = 0;
    if ((s->ch & 0x01000000u) && nrel == 0xffffu) { nrel = r[0].va; start = 1; }
    for (uint32_t k = start; k < nrel; k++) {
      uint64_t P = c->secbase[i + 1] + r[k].va;
      uint32_t si = r[k].sym;
      if (!cache[si]) {
        CoffSym *sym = &c->syms[si]; char buf[9];
        if (sym->sec > 0) cache[si] = c->secbase[sym->sec] + sym->value;
        else {
          const char *nm = coff_symname(c, sym, buf);
          void *ext = resolve_external(nm);
          if (!ext) { fprintf(stderr, "W4C_WIN64_FAIL unresolved import: %s\n", nm); free(cache); return -7; }
          cache[si] = make_abs_thunk(c, ext);
        }
      }
      uint64_t S = cache[si];
      switch (r[k].type) {
        case 1: *(uint64_t *)(uintptr_t)P += S; break;
        case 2: *(uint32_t *)(uintptr_t)P += (uint32_t)S; break;
        case 4: case 5: case 6: case 7: case 8: case 9: {
          int64_t d = (int64_t)S - (int64_t)(P + 4 + (r[k].type - 4));
          if (d < INT32_MIN || d > INT32_MAX) { free(cache); return -8; }
          *(int32_t *)(uintptr_t)P += (int32_t)d; break;
        }
        default: free(cache); return -9;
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
    if (strcmp(coff_symname(c, s, buf), name) == 0)
      return (void *)(uintptr_t)(c->secbase[s->sec] + s->value);
  }
  return NULL;
}

int main(int argc, char **argv) {
  CHECK(argc == 2);
  CoffImg img;
  CHECK(coff_load_and_reloc(&img, argv[1]) == 0);
  MS int (*fn_init)(void) = coff_find_sym(&img, "alien_lib_init");
  MS const char *(*fn_err)(void) = coff_find_sym(&img, "alien_last_error");
  MS int64_t (*fn_fsm)(int64_t, int64_t, int64_t, int64_t) = coff_find_sym(&img, "w4c_fsm_140");
  MS int64_t (*fn_fsm_s)(int64_t, int64_t, int64_t, int64_t) = coff_find_sym(&img, "xa_lf_slow_w4c_fsm_140");
  MS int64_t (*fn_vi)(void *, int64_t, void *, void *) = coff_find_sym(&img, "w4c_varint_dec");
  MS int64_t (*fn_pkt)(void *, int64_t, void *) = coff_find_sym(&img, "w4c_pkt_hdr_parse");
  MS int64_t (*fn_hash)(void *, int64_t, int64_t) = coff_find_sym(&img, "w4c_hash_chunk4");
  MS int64_t (*fn_hash_s)(void *, int64_t, int64_t) = coff_find_sym(&img, "xa_lf_slow_w4c_hash_chunk4");
  MS int64_t (*fn_bi)(int64_t, int64_t, int64_t) = coff_find_sym(&img, "w4c_bigint_bounds");
  MS int64_t (*fn_pos)(int64_t, int64_t, int64_t) = coff_find_sym(&img, "w4c_pos_div_t1");
  MS int64_t (*fn_pos_s)(int64_t, int64_t, int64_t) = coff_find_sym(&img, "xa_lf_slow_w4c_pos_div_t1");
  MS int64_t (*fn_cdiv)(int64_t, int64_t) = coff_find_sym(&img, "w4c_checked_div_t1");
  MS int64_t (*fn_cdiv_s)(int64_t, int64_t) = coff_find_sym(&img, "xa_lf_slow_w4c_checked_div_t1");
  MS int64_t (*fn_cstr)(int64_t) = coff_find_sym(&img, "w4c_cold_str_t1");
  MS int64_t (*fn_cstr_s)(int64_t) = coff_find_sym(&img, "xa_lf_slow_w4c_cold_str_t1");
  MS int64_t (*fn_add)(int64_t, int64_t) = coff_find_sym(&img, "w4c_add_bail");
  MS int64_t (*fn_sub)(int64_t, int64_t) = coff_find_sym(&img, "w4c_sub_bail");
  MS int64_t (*fn_mul)(int64_t, int64_t) = coff_find_sym(&img, "w4c_mul_bail");
  MS int64_t (*fn_div)(int64_t, int64_t) = coff_find_sym(&img, "w4c_div_bail");
  MS int64_t (*fn_mod)(int64_t, int64_t) = coff_find_sym(&img, "w4c_mod_bail");
  MS int64_t (*fn_chain)(int64_t, int64_t, int64_t) = coff_find_sym(&img, "w4c_div_chain");
  MS int64_t (*fn_clamp)(int64_t, int64_t, int64_t) = coff_find_sym(&img, "w4c_clamped_div");
  MS int64_t (*fn_neg)(void *, int64_t, int64_t) = coff_find_sym(&img, "w4c_neg_post_effect_ovf");
  CHECK(fn_init && fn_err && fn_fsm && fn_fsm_s && fn_vi && fn_pkt && fn_hash && fn_hash_s &&
        fn_bi && fn_pos && fn_pos_s && fn_cdiv && fn_cdiv_s && fn_cstr && fn_cstr_s &&
        fn_add && fn_sub && fn_mul && fn_div && fn_mod && fn_chain && fn_clamp && fn_neg);
  CHECK(fn_init() == 0);

  const int64_t MIN_FX = -(1LL << 60), MAX_FX = (1LL << 60) - 1;
  const int64_t I64_MIN = (-9223372036854775807LL - 1LL), I64_MAX = 9223372036854775807LL;

  /* Verify all 8 Win64 Tier-1 leaves run with ZERO TlsGetValue calls and preserve Win32 LastError! */
  uint8_t v8[8] = { 0xC1, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };
  uint8_t pkt[32] = { 171, 2, 3, 7, 0, 0, 0x12, 0x34, 0, 0, 0, 16 };
  uint8_t buf[35]; for (int i = 0; i < 35; i++) buf[i] = (uint8_t)(i * 37 + 11);
  int64_t out_v = 0; int32_t out_u = 0, out_p[3] = {0,0,0};

  shim_SetLastError(7777u);
  int64_t t0 = g_tlsget_calls;
  CHECK(fn_fsm(0, 1, 0, 2) == 1 && fn_fsm(15, 0, 0, 0) == 0 && fn_fsm(-1, 0, 0, 1) == -1);
  CHECK(fn_vi(v8, 8, &out_v, &out_u) == 0 && out_v == 0x0102030405060708LL && out_u == 8);
  CHECK(fn_pkt(pkt, 32, out_p) == 0 && out_p[1] == 0x1234 && out_p[2] == 16);
  int64_t hf = fn_hash(buf, 35, 12345);
  CHECK(fn_bi(1, 2, 3) == 1 && fn_bi(MIN_FX, 0, MAX_FX) == 1);
  CHECK(fn_pos(100, 7, 5) == 4 && fn_pos(0, 7, 5) == -1);
  CHECK(fn_cdiv(100, 7) == 14 && fn_cdiv(-7, 3) == -3 && fn_cdiv(42, 0) == 0 && fn_cdiv(42, -5) == 0);
  CHECK(fn_cstr(0) == 0 && fn_cstr(123456) == 123456 && fn_cstr(MIN_FX) == MIN_FX && fn_cstr(MAX_FX) == MAX_FX);
  CHECK(g_tlsget_calls == t0);
  CHECK(shim_GetLastError() == 7777u);
  CHECK(fn_fsm_s(0, 1, 0, 2) == 1 && hf == fn_hash_s(buf, 35, 12345) && fn_pos_s(100, 7, 5) == 4);
  CHECK(fn_cdiv_s(100, 7) == 14 && fn_cdiv(I64_MIN, 2) == I64_MIN / 2 && fn_err() == NULL);
  CHECK(fn_cstr_s(MIN_FX) == MIN_FX && fn_cstr(MIN_FX - 1) == 42 && fn_cstr(I64_MIN) == 42 && fn_err() == NULL);

  /* Verify Win64 ms_abi parity on add / sub / mul / div / mod / div_chain / clamped_div / post-effect negative. */
  CHECK(fn_add(123456, -789) == 122667LL && fn_err() == NULL);
  CHECK(fn_add(MAX_FX, 1) == (1LL << 60) && fn_err() == NULL);
  CHECK(fn_add(MIN_FX, -1) == -(1LL << 60) - 1 && fn_err() == NULL);
  CHECK(fn_add(I64_MAX, 1) == -77 && fn_err() != NULL);
  CHECK(fn_add(I64_MIN, -1) == -77 && fn_err() != NULL);
  CHECK(fn_add(10, 20) == 30 && fn_err() == NULL);
  CHECK(fn_sub(123456, 789) == 122667LL && fn_err() == NULL);
  CHECK(fn_sub(MAX_FX, -1) == (1LL << 60) && fn_err() == NULL);
  CHECK(fn_sub(MIN_FX, 1) == -(1LL << 60) - 1 && fn_err() == NULL);
  CHECK(fn_sub(I64_MIN, 1) == -77 && fn_err() != NULL);
  CHECK(fn_sub(I64_MAX, -1) == -77 && fn_err() != NULL);
  CHECK(fn_sub(20, 10) == 10 && fn_err() == NULL);
  CHECK(fn_mul(123456, -789) == -97406784LL && fn_err() == NULL);
  CHECK(fn_mul(1LL << 30, 1LL << 30) == (1LL << 60) && fn_err() == NULL);
  CHECK(fn_mul(MIN_FX, -1) == (1LL << 60) && fn_err() == NULL);
  CHECK(fn_div(7, 3) == 2 && fn_div(-7, 3) == -3 && fn_div(7, -3) == -3 && fn_div(-7, -3) == 2);
  CHECK(fn_div(42, 0) == -77 && fn_err() != NULL);
  CHECK(fn_div(MIN_FX, -1) == (1LL << 60) && fn_err() == NULL);
  CHECK(fn_div(I64_MIN, -1) == -77 && fn_err() != NULL);
  CHECK(fn_mod(7, 3) == 1 && fn_mod(-7, 3) == 2 && fn_mod(7, -3) == -2 && fn_mod(-7, -3) == -1);
  CHECK(fn_mod(42, 0) == -77 && fn_err() != NULL);
  CHECK(fn_mod(MIN_FX, -1) == 0 && fn_err() == NULL);
  CHECK(fn_mod(I64_MIN, -1) == 0 && fn_err() == NULL);
  CHECK(fn_chain(100, 1000, 16) == 96 && fn_chain(0, 1000, 16) == -1);
  CHECK(fn_clamp(10, 20, 0) == 10030 && fn_clamp(MAX_FX, 0, 0) == MAX_FX + 10000);
  int32_t cell = 0;
  CHECK(fn_neg(&cell, 1LL << 30, 1LL << 30) == (1LL << 60) && cell == 42 && fn_err() == NULL);
  CHECK(fn_bi(I64_MIN, 0, I64_MAX) == 1);

  printf("W4C_WIN64_OK\n");
  return 0;
}
