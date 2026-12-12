;; Wave R2a split manifest for tools/xa_ir_verify.aln.
;; IR_VERIFY_MODULES concatenates these original-order shards and then the CLI driver.
;; Replay split-file.aln --check at the mechanical split commit, using its parent's
;; tools/xa_ir_verify.aln as --source-file; the later decomposition changes the shards and splits
;; xa_irv_tests_neg.aln into xa_irv_tests_neg_a.aln + xa_irv_tests_neg_b.aln.
;; Post-split additions (outside the historical slice rules):
;; xa_irv_elf_bind.aln, xa_irv_tests_sip.aln, xa_irv_tests_leaf.aln.
(split-manifest
  (source "tools/xa_ir_verify.aln")
  (default "tools/xa_ir_verify.aln")
  (rules
    (slice-until (top "xav-block-succs") "tools/ir_verify/xa_irv_core.aln")
    (slice-until (top "xav-zero-guard-edge") "tools/ir_verify/xa_irv_dataflow.aln")
    (slice-until (top "xav-write-tailfall-reg") "tools/ir_verify/xa_irv_encoder.aln")
    (slice-until (top "xav-air-verify-mod-opts") "tools/ir_verify/xa_irv_air.aln")
    (slice-until (top "xav-amir-root-word-store-err") "tools/ir_verify/xa_irv_mir.aln")
    (slice-until (top "xav-verify-lisp-air-rt") "tools/ir_verify/xa_irv_mir_step.aln")
    (slice-until (top "xav-air-negative-tests") "tools/ir_verify/xa_irv_tests_neg.aln")
    (slice-until (top "xav-run-self-test") "tools/ir_verify/xa_irv_selftest.aln")))
