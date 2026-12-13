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
extern double w64_probe_f8(void *fn, double a, double b, double c, double d, double e, double f, double g, double h);
extern int64_t w64_probe_i10(void *fn, const uint64_t *args10);
extern void w64_probe_bad_rbx(void), w64_probe_bad_xmm6(void), w64_probe_bad_stk(void);
extern int w64_bad;

static int64_t ref_press10(int32_t a0, int32_t b0, int32_t c0, int32_t d0, int32_t e0,
                           int32_t f0, int32_t g0, int32_t h0, int32_t i0, int32_t j0) {
  int64_t a = a0, b = b0, c = c0, d = d0, e = e0, f = f0, g = g0, h = h0, i = i0, j = j0;
  int64_t s1 = a * b + c * d, s2 = e * f + g * h, s3 = i * j + a * c, s4 = b * d + e * g;
  int64_t s5 = f * h + i * a, s6 = j * b + c * e, s7 = d * f - g * i, s8 = h * j - a * e;
  return (s1 + s2 + s3 + s4) + (s5 + s6 + s7 + s8) + (a + b + c + d + e + f + g + h + i + j);
}

static double ref_sum8(double a, double b, double c, double d, double e, double f, double g, double h) {
  return ((a + b) + (c + d)) + ((e + f) + (g + h));
}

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
  if (argc != 6 && argc != 5 && argc != 4) { printf("usage\n"); return 2; }
  FILE *fp = fopen(argv[1], "rb");
  if (!fp) { printf("FAIL open\n"); return 1; }
  static unsigned char obj[1 << 23];
  size_t on = fread(obj, 1, sizeof obj, fp);
  fclose(fp);
  if (on < 20 || u16(obj) != 0x8664) { printf("FAIL not an x86-64 COFF object\n"); return 1; }
  uint32_t ns = u16(obj + 2), sh = 20 + u16(obj + 16), n = 0, raw = 0, rel = 0, nrel = 0;
  for (uint32_t k = 0; k < ns && sh + 40 * (k + 1) <= on; k++) {
    const unsigned char *h = obj + sh + 40 * k;
    if (!memcmp(h, ".text\0\0\0", 8)) { n = u32(h + 16); raw = u32(h + 20); rel = u32(h + 24); nrel = u16(h + 32); }
  }
  if (n == 0 || raw + n > on || rel + 10 * nrel > on) { printf("FAIL no .text\n"); return 1; }
  if (argc == 5 && !strcmp(argv[2], "--press10")) {
    /* Opus-R2-L2 Test #11 live Win64 <cs> stack-arg leaf `stk_press_10`: `host_w64 <obj> --press10 <off> <len>`. */
    long po = atol(argv[3]), pl = atol(argv[4]);
    if (pl <= 0 || po + pl > (long)n) { printf("FAIL press10 extents\n"); return 1; }
    for (uint32_t k = 0; k < nrel; k++) {
      long va = (long)u32(obj + rel + 10 * k);
      if (va >= po && va < po + pl) { printf("FAIL relocation at %ld inside press10 fast range\n", va); return 1; }
    }
    unsigned char *code = mmap(0, n, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (code == MAP_FAILED) { printf("FAIL mmap\n"); return 1; }
    memcpy(code, obj + raw, n);
    void *press10 = code + po;
    uint64_t z10[10] = { 0 };
    w64_bad = 0; (void)w64_probe_i10((void *)w64_probe_bad_rbx, z10);
    if (!w64_bad) { printf("FAIL neg bad_rbx not caught\n"); return 1; }
    w64_bad = 0; (void)w64_probe_i10((void *)w64_probe_bad_xmm6, z10);
    if (!w64_bad) { printf("FAIL neg bad_xmm6 not caught\n"); return 1; }
    w64_bad = 0; (void)w64_probe_i10((void *)w64_probe_bad_stk, z10);
    if (!w64_bad) { printf("FAIL neg bad_stk not caught\n"); return 1; }
    w64_bad = 0;
    const uint64_t G1 = 0xdeadbeef00000000ULL, G3 = 0xffffffff00000000ULL;
    int calls = 0;
    for (int t = 0; t < 64; t++) {
      int32_t v[10]; uint64_t a10[10];
      for (int k = 0; k < 10; k++) {
        v[k] = ((t * 29 + k * 43 + 7) % 401) - 200;
        if (k < 4) a10[k] = (uint64_t)((int64_t)v[k] << 3);
        else a10[k] = (((k & 1) ? G1 : G3) ^ ((uint64_t)t << 40)) | (uint64_t)(uint32_t)v[k];
      }
      int64_t r = w64_probe_i10(press10, a10);
      int64_t q = ref_press10(v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9]);
      if (r != q || w64_bad) { printf("FAIL press10(%d) = %lld want %lld bad %d\n", t, (long long)r, (long long)q, w64_bad); return 1; }
      calls++;
    }
    printf("W64_PRESS10_OK %d calls\n", calls);
    return 0;
  }
  if (argc == 4) {
    /* Wave 4A-3 Test #11 / #15a live Win64 `leaf_f64_sum8` arm: `host_w64 <obj> <sum8_off> <sum8_len>`. */
    long so = atol(argv[2]), sl = atol(argv[3]);
    if (sl <= 0 || so + sl > (long)n) { printf("FAIL sum8 extents\n"); return 1; }
    for (uint32_t k = 0; k < nrel; k++) {
      long va = (long)u32(obj + rel + 10 * k);
      if (va >= so && va < so + sl) { printf("FAIL relocation at %ld inside sum8 fast range\n", va); return 1; }
    }
    unsigned char *code = mmap(0, n, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (code == MAP_FAILED) { printf("FAIL mmap\n"); return 1; }
    memcpy(code, obj + raw, n);
    void *sum8 = code + so;
    double vs[] = { 0.0, -0.0, 1.5, -2.25, 3.0, 1e100, -1e-100, 4.9e-324, 0.1, 7.75, -8.5, 1e10 };
    int nv = (int)(sizeof vs / sizeof vs[0]), calls = 0;
    for (int i = 0; i < nv; i++)
      for (int j = 0; j < nv; j++) {
        double a = vs[i], b = vs[j], c = vs[(i + 1) % nv], d = vs[(j + 2) % nv];
        double e = vs[(i + 3) % nv], f = vs[(j + 4) % nv], g = vs[(i + j + 5) % nv], h = vs[(i * 3 + j + 7) % nv];
        double r = w64_probe_f8(sum8, a, b, c, d, e, f, g, h), q = ref_sum8(a, b, c, d, e, f, g, h);
        if (!same(r, q) || w64_bad) { printf("FAIL sum8(%d,%d) = %a want %a bad %d\n", i, j, r, q, w64_bad); return 1; }
        calls++;
      }
    printf("W64_SUM8_OK %d calls\n", calls);
    return 0;
  }
  long bo = atol(argv[2]), bl = atol(argv[3]), wo = atol(argv[4]), wl = atol(argv[5]);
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
