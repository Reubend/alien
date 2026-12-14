;; R4a symbol-to-shard map for rebasing edits to the pre-split optimizer.
;; Replay on the parent revision to recover the mechanical move; R4a also
;; updates visibility and decomposes the three over-cap definitions.
(split-manifest
  (source "src/xa_air_opt.aln")
  (default "tests/compiler/selftest/xa_air_opt_selftest_a.aln")
  (rules
    (slice-until (top "xa-air-opt-h-facts-non-nil-p") "src/xa_air_opt.aln")
    (slice-until (top "xa-air-opt-h-cfold") "src/xa_air_opt_airh.aln")
    (slice-until (top "xa-air-opt-dce-fn") "src/xa_air_opt.aln")
    (slice-until (top "xa-air-opt-h-mod") "src/xa_air_opt_airh.aln")
    (slice-until (top "xa-air-opt-l-cfg-dce") "src/xa_air_opt_airl_a.aln")
    (slice-until (top "xa-air-opt-l-mod") "src/xa_air_opt_airl_b.aln")))
