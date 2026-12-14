;; R5c symbol-to-shard map for rebasing edits to the pre-split AArch64 backend.
;; The rules apply to the decomposed single-file source (R5c first splits every over-cap definition into
;; same-file helpers and promotes 16 cross-shard private helpers to def); shard headers were added afterwards.
(split-manifest
  (source "src/xa_be_a64.aln")
  (default "tests/compiler/selftest/xa_be_a64_selftest_b.aln")
  (rules
    (slice-until (top "xa-be-a64-emit-obj-bundle") "src/xa_be_a64.aln")
    (slice-until (top "xa-be-a64-peep-fpd-env") "src/xa_be_a64_asm_a.aln")
    (slice-until (top "xa-be-a64-peep-split-blks") "src/xa_be_a64_asm_b.aln")
    (slice-until (top "xa-be-a64-emit-air-raw-elf") "src/xa_be_a64_elf.aln")
    (slice-until (top "xa-be-a64-build-mir") "src/xa_be_a64_abi.aln")
    (slice-until (top "xa-be-a64-split-recv-dsts") "src/xa_be_a64_isel_a.aln")
    (slice-until (top "xa-be-a64-lower-inst-op-g6") "src/xa_be_a64_isel_b.aln")
    (slice-until (top "xa-be-a64-check-ir") "src/xa_be_a64_term.aln")
    (slice-until (top "xa-be-a64-sw-retarget-br") "src/xa_be_a64_api_a.aln")
    (slice-until (top "xa-be-a64-compile-mod") "src/xa_be_a64_api_b.aln")
    (slice-until (top "xa-be-a64-tramp-sb-ir-p4") "src/xa_be_a64_prog_a.aln")
    (slice-until (top "xa-be-a64-emit-linux-c-main") "src/xa_be_a64_prog_b.aln")
    (slice-until (top "xa-be-a64-pcmix-run") "tests/compiler/selftest/xa_be_a64_selftest_a.aln")))
