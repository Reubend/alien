/* tests/multi_target/fixtures/leaf_cabi/host_odd.c -- Wave 4A-1 Test #12 live host for the framed Tier-2 odd_cs
 * kernel of pc_odd.aln on x86-64 SysV (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.2). Usage: host_odd <scenario>, one of
 * cs_odd_ok (inputs whose sum stays inside the 61-bit fixnum range: the fast body returns) and cs_odd_ovf (inputs found
 * by a deterministic search whose sum leaves it: the overflow bailout re-runs the call on xa_lf_slow_odd_cs). Each call
 * goes through cs_probe4 (cs_x64.S), which holds distinct patterns in rbx, rbp and r12..r15, and must equal the C
 * reference with the callee-saved registers intact. Prints SC_OK on success. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int alien_lib_init(void);
int64_t odd_cs(int32_t, int32_t, int32_t, int32_t);
extern int64_t cs_probe4(void *fn, int64_t a, int64_t b, int64_t c, int64_t d);
extern int cs_bad;

#define CHECK(c) do { if (!(c)) { printf("CHECK failed at line %d: %s\n", __LINE__, #c); return 1; } } while (0)

/* The 61-bit fixnum view: fxshl wraps to 61 signed bits. */
static int64_t w61(uint64_t x) { return (int64_t)(x << 3) >> 3; }
static int64_t sh(int64_t y, int k) { return w61((uint64_t)y << k); }
static int64_t ref(int64_t a, int64_t b, int64_t c, int64_t d) {
  int64_t e1 = b ^ sh(c, 2), e2 = c ^ sh(d, 3), e3 = d ^ sh(a, 4), e4 = a ^ sh(b, 5), e5 = b ^ sh(c, 1), e6 = c ^ sh(d, 2);
  int64_t e7 = d ^ sh(a, 3), e8 = a ^ sh(b, 4), e9 = b ^ sh(c, 5), e10 = c ^ sh(d, 1), e11 = d ^ sh(a, 2), e12 = a ^ sh(b, 3);
  int64_t e13 = b ^ sh(c, 4), e14 = c ^ sh(d, 5);
  int64_t t = ((((e1 ^ e2) ^ (e3 ^ e4)) ^ ((e5 ^ e6) ^ (e7 ^ e8))) ^ (((e9 ^ e10) ^ (e11 ^ e12)) ^ (e13 ^ e14))) ^ ((a ^ b) & 3);
  return sh(t, 24) + sh(d, 29);
}
static int fits61(int64_t v) { return v >= -(1LL << 60) && v < (1LL << 60); }

int main(int argc, char **argv) {
  const char *g = argc > 1 ? argv[1] : "";
  int32_t a = 1, b = 2, c = 3, d = 4;
  CHECK(alien_lib_init() == 0);
  if (!strcmp(g, "cs_odd_ovf")) {
    uint32_t s = 12345u; int found = 0;
    for (int i = 0; i < 100000 && !found; i++) {
      s = s * 1103515245u + 12345u; a = (int32_t)s; s = s * 1103515245u + 12345u; b = (int32_t)s;
      s = s * 1103515245u + 12345u; c = (int32_t)s; s = s * 1103515245u + 12345u; d = (int32_t)s;
      found = !fits61(ref(a, b, c, d));
    }
    CHECK(found);
  } else {
    CHECK(!strcmp(g, "cs_odd_ok") && fits61(ref(a, b, c, d)));
  }
  CHECK(cs_probe4((void *)odd_cs, a, b, c, d) == ref(a, b, c, d) && !cs_bad);
  CHECK(odd_cs(a, b, c, d) == ref(a, b, c, d));
  puts("SC_OK");
  return 0;
}
