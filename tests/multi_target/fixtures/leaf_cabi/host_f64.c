/* tests/multi_target/fixtures/leaf_cabi/host_f64.c -- Test #15a f64 arms (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.2):
 * every selected arm of pc_f64.aln returns bit-identical results on the fast call and the direct forced-slow call of
 * xa_lf_slow_<c-sym>, over +0.0, -0.0, +/-inf, the smallest subnormal, 1.5, and a quiet NaN with a nonzero payload.
 * Compiled with -DHAVE_<ARM> for each arm the object selects. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int alien_lib_init(void);
#define FAIL(...) do { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); return 1; } while (0)
static uint64_t bits(double d) { uint64_t u; memcpy(&u, &d, 8); return u; }
static double dbl(uint64_t u) { double d; memcpy(&d, &u, 8); return d; }
double leaf_f64_id(double), xa_lf_slow_leaf_f64_id(double), leaf_f64_add(double, double), xa_lf_slow_leaf_f64_add(double, double);
double leaf_mix_4(double, int64_t, double, _Bool), xa_lf_slow_leaf_mix_4(double, int64_t, double, _Bool);
#ifdef HAVE_ADD_RAW
double leaf_f64_add_raw(double, double), xa_lf_slow_leaf_f64_add_raw(double, double);
#endif
int main(void) {
  uint64_t in[] = { 0, 0x8000000000000000ULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL, 1, 0x3ff8000000000000ULL, 0x7ff8000000012345ULL };
  if (alien_lib_init() != 0) FAIL("init");
  for (int i = 0; i < 7; i++) {
    double a = dbl(in[i]);
    if (bits(leaf_f64_id(a)) != bits(xa_lf_slow_leaf_f64_id(a)) || bits(leaf_f64_id(a)) != in[i]) FAIL("leaf_f64_id %d", i);
    for (int j = 0; j < 7; j++) {
      double b = dbl(in[j]);
      if (bits(leaf_f64_add(a, b)) != bits(xa_lf_slow_leaf_f64_add(a, b))) FAIL("leaf_f64_add %d %d", i, j);
#ifdef HAVE_ADD_RAW
      if (bits(leaf_f64_add_raw(a, b)) != bits(xa_lf_slow_leaf_f64_add_raw(a, b))) FAIL("leaf_f64_add_raw %d %d", i, j);
#endif
      for (int n = -1; n <= 1; n++) for (int c = 0; c <= 1; c++)
        if (bits(leaf_mix_4(a, n * 3, b, c)) != bits(xa_lf_slow_leaf_mix_4(a, n * 3, b, c))) FAIL("leaf_mix_4 %d %d %d %d", i, j, n, c);
    }
  }
  puts("F64_OK");
  return 0;
}
