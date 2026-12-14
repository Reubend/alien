;; R4b symbol-to-shard map for replaying the mechanical AIR split on the parent.
;; R4b also decomposes instruction typing and the M4a self-test.
(split-manifest
  (source "src/xa_air.aln")
  (default "tests/compiler/selftest/xa_air_selftest.aln")
  (rules
    (slice-until (top "xa-air-op-info") "src/xa_air.aln")
    (slice-until (top "xa-air-print-mod") "src/xa_air_fmt.aln")
    (slice-until (top "xa-air-v-has-imm-data-arg-p") "src/xa_air.aln")
    (slice-until (top "xa-air-v-check-blks-struct") "src/xa_air_verify.aln")
    (slice-until (top "xa-air-v-check-unique-blks") "src/xa_air.aln")
    (slice-until (top "xa-air-v-check-consume") "src/xa_air_verify_b.aln")
    (slice-until (top "xa-air-verify-str-priv") "src/xa_air_verify.aln")))