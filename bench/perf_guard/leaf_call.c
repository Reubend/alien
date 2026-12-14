/* bench/perf_guard/leaf_call.c -- Leaf C-ABI call-latency driver for tools/scripts/check_perf_guard.aln.
 * Linked with bench/perf_guard/leaf_call.aln built -O2 --lib --strict-c-abi --strict-types --caps ffi.
 * Usage: leaf_call <calls>. Checks both exports against C reference values first (exit 2 on a mismatch), then makes
 * <calls> calls of each export through volatile function pointers and prints
 * "RESULT leaf calls=<n> add1_ps=<ps per call> mix_ps=<ps per call> verify=OK". With <calls> = 0 it only initializes and
 * checks, so the guard derives exact instructions per call as (insns(N) - insns(0)) / (2 N). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int alien_lib_init(void);
int64_t pg_add1(int64_t);
uint64_t pg_mix(uint64_t, uint64_t);
static int64_t (*volatile add1_fp)(int64_t) = pg_add1;
static uint64_t (*volatile mix_fp)(uint64_t, uint64_t) = pg_mix;
static volatile uint64_t sink;
static double now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static uint64_t c_mix(uint64_t a, uint64_t b) { uint64_t x = a + b; return ((x << 13) | (x >> 51)) * 11400714819323198485ULL; }
int main(int argc, char **argv) {
  long calls = argc > 1 ? atol(argv[1]) : 10000000L;
  if (calls < 0) return 2;
  if (alien_lib_init() != 0) return 3;
  if (pg_add1(41) != 42 || pg_add1(-1) != 0 || pg_mix(1, 2) != c_mix(1, 2) || pg_mix(~0ULL, 7) != c_mix(~0ULL, 7)) return 2;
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
  printf("RESULT leaf calls=%ld add1_ps=%ld mix_ps=%ld verify=OK\n", calls, add1_ps, mix_ps);
  return 0;
}
