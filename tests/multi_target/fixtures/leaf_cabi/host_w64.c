/* tests/multi_target/fixtures/leaf_cabi/host_w64.c -- Test #11 live Win64 leaf execution on a Linux x86-64 host
 * (docs/ALIEN-LEAF-CABI-DESIGN.md Sections 3.6 and 5.2). The selected Win64 Tier-1 fast bodies of pc.aln contain no
 * relocation, no call and no system interface, so their exact bytes run here through w64_probe.S with the Win64 calling
 * convention: every result is compared bit for bit against the C reference, and rbx, rbp, rdi, rsi, r12..r15 and all
 * 128 bits of xmm6..xmm15 must survive each call. The host reads the COFF object itself (the `.text` raw data and its
 * relocation table: no relocation may patch either fast range). Usage: host_w64 <obj> <boom_off> <boom_len> <wide_off>
 * <wide_len>. Prints "W64_OK" on success. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

extern double w64_probe_f(void *fn, double a, double b, double c, double d);
extern int w64_bad;

static double ref_boom(double a, double b, double c, double d) {
  double e = b * c, f = c * d, g = b + d, h = e - f, i = g * h, j = e + g, k = i - j, l = k * f, m = l * g + h * j;
  return m < d ? a : a + m;
}
static double ref_wide(double a, double b, double c, double d) {
  double e = a * b, f = c * d, g = a + c, h = b + d, i = e - f, j = g - h, k = i * j, l = e + g;
  return (k * l + e * h) + (f * g + (i - j * l));
}
static int same(double x, double y) { return memcmp(&x, &y, sizeof x) == 0; }

static uint32_t u32(const unsigned char *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint32_t u16(const unsigned char *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8; }

int main(int argc, char **argv) {
  if (argc != 6) { printf("usage\n"); return 2; }
  FILE *fp = fopen(argv[1], "rb");
  if (!fp) { printf("FAIL open\n"); return 1; }
  static unsigned char obj[1 << 23];
  size_t on = fread(obj, 1, sizeof obj, fp);
  fclose(fp);
  long bo = atol(argv[2]), bl = atol(argv[3]), wo = atol(argv[4]), wl = atol(argv[5]);
  if (on < 20 || u16(obj) != 0x8664) { printf("FAIL not an x86-64 COFF object\n"); return 1; }
  uint32_t ns = u16(obj + 2), sh = 20 + u16(obj + 16), n = 0, raw = 0, rel = 0, nrel = 0;
  for (uint32_t k = 0; k < ns && sh + 40 * (k + 1) <= on; k++) {
    const unsigned char *h = obj + sh + 40 * k;
    if (!memcmp(h, ".text\0\0\0", 8)) { n = u32(h + 16); raw = u32(h + 20); rel = u32(h + 24); nrel = u16(h + 32); }
  }
  if (n == 0 || raw + n > on || rel + 10 * nrel > on) { printf("FAIL no .text\n"); return 1; }
  if (bl <= 0 || wl <= 0 || bo + bl > (long)n || wo + wl > (long)n) { printf("FAIL extents\n"); return 1; }
  for (uint32_t k = 0; k < nrel; k++) {
    long va = (long)u32(obj + rel + 10 * k);
    if ((va >= bo && va < bo + bl) || (va >= wo && va < wo + wl)) { printf("FAIL relocation at %ld inside a fast range\n", va); return 1; }
  }
  unsigned char *code = mmap(0, n, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (code == MAP_FAILED) { printf("FAIL mmap\n"); return 1; }
  memcpy(code, obj + raw, n);
  void *boom = code + bo, *wide = code + wo;
  double vs[] = { 0.0, -0.0, 1.5, -2.25, 3.0, 1e300, -1e-300, 4.9e-324, 0.1, 7.75, -8.5, 1e10 };
  int nv = (int)(sizeof vs / sizeof vs[0]), calls = 0, arms = 0;
  for (int i = 0; i < nv; i++)
    for (int j = 0; j < nv; j++) {
      double a = vs[i], b = vs[j], c = vs[(i + j) % nv], d = vs[(i * 7 + j * 3) % nv];
      double r = w64_probe_f(boom, a, b, c, d), q = ref_boom(a, b, c, d);
      if (!same(r, q) || w64_bad) { printf("FAIL p5_boom(%g, %g, %g, %g) = %a want %a bad %d\n", a, b, c, d, r, q, w64_bad); return 1; }
      double s = w64_probe_f(wide, a, b, c, d), t = ref_wide(a, b, c, d);
      if (!same(s, t) || w64_bad) { printf("FAIL f64_wide(%g, %g, %g, %g) = %a want %a bad %d\n", a, b, c, d, s, t, w64_bad); return 1; }
      if (same(r, a)) arms |= 1; else arms |= 2;
      calls += 2;
    }
  if (arms != 3) { printf("FAIL p5_boom did not take both arms (%d)\n", arms); return 1; }
  printf("W64_OK %d calls\n", calls);
  return 0;
}
