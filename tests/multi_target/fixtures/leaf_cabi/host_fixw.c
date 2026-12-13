/* tests/multi_target/fixtures/leaf_cabi/host_fixw.c -- Wave 4A-2 R2 live parity regression for Sol-H1
 * (`l.fix.word` low-3-bit mask semantics on immediate and variable words: positive unaligned 7, negative unaligned -1,
 * aligned control 16, and variable unaligned 0+7). Linked against the ELF object written by `xa-be-leaf-st-write-fixw`
 * on x86-64 (libc) and AArch64 (-DFREESTANDING under qemu-aarch64, exit 0 on success). */
typedef long long i64;
i64 xa_lf_fast_fw_pos7(i64);
i64 xa_lf_fast_fw_neg1(i64);
i64 xa_lf_fast_fw_al16(i64);
i64 xa_lf_fast_fw_var7(i64);
#ifdef FREESTANDING
__asm__(".text\n.global _start\n_start:\n bl main\n mov x8,#93\n svc #0\n");
#else
#include <stdio.h>
#endif
int main(void) {
  if (xa_lf_fast_fw_pos7(0) != 0) return 10;
  if (xa_lf_fast_fw_neg1(0) != 1) return 11;
  if (xa_lf_fast_fw_al16(0) != 1) return 12;
  if (xa_lf_fast_fw_var7(0) != 0) return 13;
#ifndef FREESTANDING
  printf("FIXW_OK\n");
#endif
  return 0;
}
