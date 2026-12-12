/* tests/multi_target/fixtures/leaf_cabi/host_ns.c -- Test #7b host (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.2): the
 * pc_ns.aln exports built without --strict-c-abi, each fast call against its direct forced-slow call. Usage: host_ns
 * parity | id60 (one nar_id(2^60) call for the debug counter: the tagged-61-signed entry gate must route slow). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int alien_lib_init(void);
const char *alien_last_error(void);
int64_t nar_id(int64_t), xa_lf_slow_nar_id(int64_t), nar_ret(int64_t), xa_lf_slow_nar_ret(int64_t), nar_add(int64_t), xa_lf_slow_nar_add(int64_t);
static char ema[512];
#define FAIL(...) do { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); return 1; } while (0)
#define PAR(call, x) do { int64_t a = call(x); const char *e = alien_last_error(); int ha = e != 0; if (ha) snprintf(ema, sizeof ema, "%s", e); \
    int64_t b = xa_lf_slow_##call(x); const char *f = alien_last_error(); \
    if (a != b || ha != (f != 0) || (ha && strcmp(ema, f))) FAIL("%s(%lld): fast %lld/%s slow %lld/%s", #call, (long long)(x), (long long)a, ha ? ema : "-", (long long)b, f ? f : "-"); } while (0)
int main(int argc, char **argv) {
  if (alien_lib_init() != 0) FAIL("init");
  if (argc > 1 && !strcmp(argv[1], "id60")) { int64_t r = nar_id(1LL << 60); if (r != -9 || !alien_last_error()) FAIL("nar_id(2^60) = %lld", (long long)r); puts("SC_OK"); return 0; }
  int64_t xs[] = { 0, 5, -5, (1LL << 60) - 1, -(1LL << 60), 1LL << 60, -(1LL << 60) - 1, 0x7fffffffffffffffLL, (int64_t)0x8000000000000000ULL };
  for (int i = 0; i < 9; i++) { PAR(nar_id, xs[i]); PAR(nar_ret, xs[i]); PAR(nar_add, xs[i]); }
  if (nar_id(1LL << 60) != -9 || !alien_last_error()) FAIL("nar_id(2^60) must trap like the forced-slow call");
  if (nar_add((1LL << 60) - 1) != (1LL << 60) || alien_last_error()) FAIL("nar_add(2^60 - 1)");
  puts("NS_OK");
  return 0;
}
