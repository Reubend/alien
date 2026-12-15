/* bench/perf_guard/leaf_call.c -- Leaf C-ABI call-latency driver for tools/scripts/check_perf_guard.aln.
 * Linked with bench/perf_guard/leaf_call.aln built -O2 --lib --strict-c-abi --strict-types --caps ffi.
 * Usage: leaf_call <calls> <alien|c>. Initializes the Alien library and checks both exports against C reference values
 * (exit 2 on a mismatch, 3 when init fails), then makes <calls> calls of each target through volatile function
 * pointers: the two Alien exports in "alien" mode, or two noinline C functions with the same signatures and results
 * in "c" mode. Prints "RESULT leaf mode=<m> calls=<n> add1_ps=<ps per call> mix_ps=<ps per call> verify=OK".
 * The guard subtracts the "c" run's instructions from the "alien" run's, so the loop, the indirect call and library
 * init cancel and the metric is the export overhead alone, independent of which C compiler (or flags) built this file. */
#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int alien_lib_init(void);
int64_t pg_add1(int64_t);
uint64_t pg_mix(uint64_t, uint64_t);
/* Baseline callees. On x86-64 and AArch64 they are fixed assembly, so C compiler flags that change function prologues
 * (-fcf-protection's endbr64, -mbranch-protection's bti/pac, stack protectors, instrumentation) cannot change the
 * baseline; elsewhere they fall back to C. c_mix_ref is the C reference used only for the result checks. */
static uint64_t c_mix_ref(uint64_t a, uint64_t b) {
  uint64_t x = a + b;
  return ((x << 13) | (x >> 51)) * 11400714819323198485ULL;
}
#if defined(__x86_64__)
int64_t pg_c_add1(int64_t);
uint64_t pg_c_mix(uint64_t, uint64_t);
/* Machine-code bytes, so the block assembles the same under AT&T or Intel syntax (-masm=intel):
 * pg_c_add1: lea 0x1(%rdi),%rax; ret.
 * pg_c_mix:  lea (%rdi,%rsi),%rax; rol $13,%rax; movabs $0x9e3779b97f4a7c15,%rdx; imul %rdx,%rax; ret. */
__asm__(".text\n.p2align 4\n.globl pg_c_add1\n.type pg_c_add1,@function\npg_c_add1:\n"
        ".byte 0x48,0x8d,0x47,0x01,0xc3\n.size pg_c_add1,.-pg_c_add1\n"
        ".p2align 4\n.globl pg_c_mix\n.type pg_c_mix,@function\npg_c_mix:\n"
        ".byte 0x48,0x8d,0x04,0x37,0x48,0xc1,0xc0,0x0d\n"
        ".byte 0x48,0xba,0x15,0x7c,0x4a,0x7f,0xb9,0x79,0x37,0x9e\n"
        ".byte 0x48,0x0f,0xaf,0xc2,0xc3\n.size pg_c_mix,.-pg_c_mix\n");
#define c_add1 pg_c_add1
#define c_mix pg_c_mix
#elif defined(__aarch64__) && defined(__ELF__)
int64_t pg_c_add1(int64_t);
uint64_t pg_c_mix(uint64_t, uint64_t);
__asm__(".text\n.p2align 4\n.globl pg_c_add1\n.type pg_c_add1,%function\npg_c_add1:\n  add x0, x0, #1\n  ret\n"
        ".size pg_c_add1,.-pg_c_add1\n"
        ".p2align 4\n.globl pg_c_mix\n.type pg_c_mix,%function\npg_c_mix:\n  add x0, x0, x1\n  ror x0, x0, #51\n"
        "  movz x2, #0x7c15\n  movk x2, #0x7f4a, lsl #16\n  movk x2, #0x79b9, lsl #32\n  movk x2, #0x9e37, lsl #48\n"
        "  mul x0, x0, x2\n  ret\n.size pg_c_mix,.-pg_c_mix\n");
#define c_add1 pg_c_add1
#define c_mix pg_c_mix
#else
__attribute__((noinline)) static int64_t c_add1(int64_t x) { return x + 1; }
__attribute__((noinline)) static uint64_t c_mix(uint64_t a, uint64_t b) { return c_mix_ref(a, b); }
#endif
static int64_t (*volatile add1_fp)(int64_t);
static uint64_t (*volatile mix_fp)(uint64_t, uint64_t);
static volatile uint64_t sink;
static double now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
int main(int argc, char **argv) {
  if (argc != 3) return 2;
  long calls = atol(argv[1]);
  int alien = strcmp(argv[2], "alien") == 0;
  if (calls < 0 || (!alien && strcmp(argv[2], "c") != 0)) return 2;
  if (alien_lib_init() != 0) return 3;
  if (pg_add1(41) != 42 || pg_add1(-1) != 0 || pg_mix(1, 2) != c_mix_ref(1, 2) || pg_mix(~0ULL, 7) != c_mix_ref(~0ULL, 7)) return 2;
  if (c_add1(41) != 42 || c_mix(1, 2) != c_mix_ref(1, 2) || c_mix(~0ULL, 7) != c_mix_ref(~0ULL, 7)) return 2;
  add1_fp = alien ? pg_add1 : c_add1;
  mix_fp = alien ? pg_mix : c_mix;
  double t0 = now_ns();
  int64_t acc = 0;
  for (long i = 0; i < calls; i++) acc = add1_fp(acc);
  double t1 = now_ns();
  uint64_t m = 0;
  for (long i = 0; i < calls; i++) m = mix_fp(m, (uint64_t)i);
  double t2 = now_ns();
  sink = (uint64_t)acc ^ m;
  if (acc != calls) return 2;
  long add1_ps = calls ? (long)((t1 - t0) * 1000.0 / calls) : 0, mix_ps = calls ? (long)((t2 - t1) * 1000.0 / calls) : 0;
  printf("RESULT leaf mode=%s calls=%ld add1_ps=%ld mix_ps=%ld verify=OK\n", argv[2], calls, add1_ps, mix_ps);
  return 0;
}
