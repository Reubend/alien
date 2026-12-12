/* tests/multi_target/fixtures/leaf_cabi/host_t9.c -- Test #9 full-replay division arm (docs/ALIEN-LEAF-CABI-DESIGN.md
 * Section 5.2): the selected Tier-2 fast bodies xa_lf_fast_sdivu / xa_lf_fast_sremu of the synthetic two-parameter
 * R11 u64 fixture (each followed by a stand-in xa_lf_slow_* returning 0xdeadbeef), linked from the object the compiler
 * writes with xa-be-leaf-st-write-t9. Built for the x86-64 host (libc) or freestanding for qemu-aarch64 (-DFREESTANDING,
 * exit status 0 on success). Checks INT64_MIN / -1 (quotient INT64_MIN, remainder 0), truncating signed division, and
 * the b = 0 bailout to the slow arm. */
typedef unsigned long long u64;
u64 xa_lf_fast_sdivu(u64, u64);
u64 xa_lf_fast_sremu(u64, u64);
#ifdef FREESTANDING
__asm__(".text\n.global _start\n_start:\n bl main\n mov x8,#93\n svc #0\n");
#else
#include <stdio.h>
#endif
static const u64 V[][4] = {
  { 0x8000000000000000ULL, 0xffffffffffffffffULL, 0x8000000000000000ULL, 0 },
  { 7, 2, 3, 1 },
  { (u64)-7, 2, (u64)-3, (u64)-1 },
  { 100, (u64)-3, (u64)-33, 1 },
  { 0x8000000000000000ULL, 1, 0x8000000000000000ULL, 0 },
  { 0x7fffffffffffffffULL, (u64)-1, 0x8000000000000001ULL, 0 },
  { 0x8000000000000000ULL, 2, 0xc000000000000000ULL, 0 },
};
int main(void) {
  for (int i = 0; i < (int)(sizeof V / sizeof V[0]); i++) {
    if (xa_lf_fast_sdivu(V[i][0], V[i][1]) != V[i][2]) return 10 + i;
    if (xa_lf_fast_sremu(V[i][0], V[i][1]) != V[i][3]) return 30 + i;
  }
  if (xa_lf_fast_sdivu(5, 0) != 0xdeadbeefULL || xa_lf_fast_sremu(5, 0) != 0xdeadbeefULL) return 50;
#ifndef FREESTANDING
  printf("T9R_OK\n");
#endif
  return 0;
}
