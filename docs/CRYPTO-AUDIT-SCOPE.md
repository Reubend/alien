# Alien Cryptography: External Audit Scope & Readiness Package

**Version 3.1** (every count below reflects `VERIFY_CRYPTO_STRICT=1 make verify-crypto` and `./bench/crypto/run.aln <dir> 163 11` on the current tree).

This document is the self-contained scoping package for an **independent third-party cryptographic audit** of Alien's built-in cryptography. It lists every primitive in scope, where its code lives and how large it is, which capability boundary it runs under, its constant-time (CT) status and machine-checked CT-taint coverage, which Lean 4 theorems exist for it (separating proofs about **directly extracted** source from proofs about **hand-written reference models**), which differential and adversarial tests run against it, and what is explicitly out of scope. It ends with a threat model, single-command reproduction instructions, a prioritized checklist for auditors and the results of an internal red-team pass over that checklist.

> **Status:** Alien's cryptography has **not** undergone an independent external third-party audit. Everything below is internal assurance (formal proofs, differential testing, CT-taint analysis, machine-code leaf audit, statistical timing tests, hostile-input CVE fuzzing, static footgun linting and an internal mock audit; see [Section 10](#10-internal-red-team-pass-v30)). The internal pass is not a substitute for an external audit. Alien is not FIPS 140-3 or Common Criteria validated.
>
> **Related docs:** [Security & Cryptography Showcase](SECURITY-SHOWCASE.md) · [Cryptography Architecture & Disclaimers](CRYPTOGRAPHY.md) · [Verification & Security](verification-and-security.md) · [Crypto Benchmarks](../bench/crypto/README.md) · [`tests/crypto/README.md`](../tests/crypto/README.md)

## Table of Contents

1. [Audit Target & Ground Rules](#1-audit-target--ground-rules)
2. [Assurance Evidence at a Glance](#2-assurance-evidence-at-a-glance)
3. [Primitive Inventory](#3-primitive-inventory)
4. [Lean 4 Proof Inventory: Extraction vs Reference Model](#4-lean-4-proof-inventory-extraction-vs-reference-model)
5. [Constant-Time Evidence & Its Limits](#5-constant-time-evidence--its-limits)
6. [Reproducible Verification](#6-reproducible-verification)
7. [Threat Model](#7-threat-model)
8. [Out of Scope & Known Boundaries](#8-out-of-scope--known-boundaries)
9. [Priority Audit Focus Checklist](#9-priority-audit-focus-checklist)
10. [Internal Red-Team Pass (v3.0)](#10-internal-red-team-pass-v30)

---

## 1. Audit Target & Ground Rules

- **Pin a commit.** Record `git rev-parse HEAD` at kickoff; every count in this document was measured on the revision that added it and must be re-measured on the pinned commit with the commands in [Section 6](#6-reproducible-verification).
- **Language and toolchain.** All primitives are written in Alien (an S-expression language) and compiled by Alien's own self-hosted compiler to static x86-64 and AArch64 ELF binaries with no libc, OpenSSL or C code. Hardware AEAD and SHA leaves are machine code emitted by the compiler's own encoders (no external assembler). The compiler is therefore part of the trusted computing base (TCB); its Stage-2 == Stage-3 byte-for-byte fixed point is checked by `make`.
- **Two tiers of code.**
  - *Pure library modules* under [`lib/`](../lib/) compile under `--caps none --strict-types`: the compiler statically rejects any filesystem, network, process or FFI effect in them.
  - *Runtime builtins* under [`src/`](../src/) (AES-GCM, ChaCha20-Poly1305, SHA-256, Keccak, `i64-vec-ntt`, CSPRNG, zeroization) are written in Alien-S (a typed runtime dialect lowered through the same AIR pipeline), plus hand-emitted ISA-specific leaves.
- **Protocol layer.** TLS 1.3 and QUIC live in [`lib/acr_tls*.aln`](../lib/acr_tls.aln) and [`lib/acr_quic*.aln`](../lib/acr_quic.aln) and run under the opt-in ACR actor runtime (`--acr`), with `!io`, `!fs-ro` and `!actors` capabilities (sockets go through the `--acr` runtime's `!io` builtins).

## 2. Assurance Evidence at a Glance

Runtime evidence below comes from a baseline `VERIFY_CRYPTO_STRICT=1 make verify-crypto` run on x86-64 with Lean 4.36.0, OpenSSL 3.5.9 and `qemu-aarch64`. The current proof inventory is in [Section 4](#4-lean-4-proof-inventory-extraction-vs-reference-model).

- **Lean 4.36.0 proof gate:**
  - **Measured value:** `AlienPrelude.lean` (101) + **31** crypto files (**32** files / **1,440** public theorems total, including `NoiseExtractedProof.lean` with 28 Noise rev 34 proofs, `TlsSansIoExtractedProof.lean` with 32 TLS/QUIC sans-I/O proofs, `SlhDsaProofs.lean` with 20 FIPS 205 proofs, `P256ExtractedProof.lean` with 53 incl. SafeGCD `divsteps_26_invariants`, and `TlsQuicKeyScheduleExtractedProof.lean` with 33); 0 `sorry` / `axiom` / `opaque` / `native_decide` / `macro`, `-DwarningAsError=true`, all public theorems axiom-audited
  - **Source:** [Section 4](#4-lean-4-proof-inventory-extraction-vs-reference-model), [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln)
- **Extraction drift checks:**
  - **Measured value:** `AlienPrelude` + all **11** bridges re-extracted on every gate run; **8/8** live drift checks; **7/7** negative checks (hand-edited Field25519, ML-DSA, P-256, ChaCha20/GHASH, TLS/QUIC key-schedule, TLS/QUIC sans-I/O, and Noise rev 34 bridges must be rejected)
  - **Source:** `check-mldsa-extraction.aln`, `check-p256-extraction.aln`, `check-crypto-extraction.aln`, `check-aes-poly-extraction.aln`, `check-chacha-ghash-extraction.aln`, `check-tls-quic-extraction.aln`, `check-tls-sansio-extraction.aln`, `check-noise-extraction.aln`
- **OpenSSL 3.5.9 differential checks:**
  - **Measured value:** **86,781+**, 0 mismatches (41,484 classical + runtime AEAD; 42,452 SHA-3 / ML-KEM / hybrids; 1,080 ML-DSA; **344/344 FIPS 205 SLH-DSA** via `diff_slhdsa_openssl.py`; 96 JWKS/JWS; 485 RFC 9180 HPKE / X-Wing; 840 RFC 8452 AES-256-GCM-SIV)
  - **Source:** [`tests/crypto/diff_*.py`](../tests/crypto/)
- **HW AEAD v2 OpenSSL sweep:**
  - **Measured value:** 1,289 lengths in `0..16384`, 7 sweeps (8,062 digest-line comparisons: six full 1,289-length sweeps and one 328-length quick sweep) across hardware, `ALIEN_NO_HW_AEAD=2` (4-block AES-NI), `ALIEN_NO_HW_AEAD=3` (8-block ymm VAES), `ALIEN_NO_HW_AEAD=1`, and AArch64, plus 5 AES block-mode builtins, dead-stack scrub probe, and the Windows x64 / Apple arm64 leaf-linkage audit; 25/25 checks
  - **Source:** [`tests/crypto/hw_aead_v2_driver.aln`](../tests/crypto/hw_aead_v2_driver.aln)
- **Live protocol interop & `SecretSlot` zero-residue:**
  - **Measured value:** ML-DSA-44/65/87 X.509 with OpenSSL, TLS 1.3 and QUIC `X25519MLKEM768` with OpenSSL `s_server` / `s_client` on x86-64 and AArch64, **7/7** live OpenSSL 3.5.9 `libssl` memory-BIO TLS 1.3 sans-I/O interop cases (1-RTT, HRR+cookie, PQ hybrid, mTLS Ed25519); live `/proc/self/mem` zero-residue verification for non-moving `SecretSlot` key slabs (`tests/crypto/secret_slot_residue_test.aln`)
  - **Source:** `pqc_x509_ssh_test.aln`, `tls_sansio_openssl_test.aln`, `t63_acr_tls_aes256_mldsa_pq.aln`, `t64_acr_quic_pq_hw_aead.aln`, [`tests/crypto/secret_slot_residue_test.aln`](../tests/crypto/secret_slot_residue_test.aln)
- **CT-taint verifier:**
  - **Measured value:** **2,739** checks in `ct_taint_test.aln` (AIR-L Level A + post-RA MIR Level B on **x86-64 and AArch64** at `-O1` and `-O2`, field-sensitive struct taint, cross-label GPR equality tracking, variable-shift taint, Noise rev 34 AESGCM, QUIC sans-I/O, SHA-512/SHA-384, `secret-slot-aead-{seal,open}-into`/`secret-slot-quic-1rtt-{seal,open}-into`/`bytes-aes256-gcm-siv`/`bytes-modexp-ct`/keyed HMAC summaries, and all 10 borrowed-buffer `rt_zc_*`/`rt_w1d_aead_tag_eq`/`rt_zc_zero_bytes` runtime kernels plus `rt_ffi_zc_*` wrappers via `--ct-rt`, **zero pinned findings**) + **20** SLH-DSA CT-taint checks (`slhdsa_ct_taint_test.aln`) + **52** user-facing diagnostic & `;; ct-check:` docblock checks + **53** `crypto_safe` static misuse/CT checks
  - **Source:** [`tests/crypto/ct_taint_test.aln`](../tests/crypto/ct_taint_test.aln), [`tests/crypto/slhdsa_ct_taint_test.aln`](../tests/crypto/slhdsa_ct_taint_test.aln), [`user_ct_ergonomics_test.aln`](../tests/crypto/user_ct_ergonomics_test.aln), [`crypto_safe_static_test.aln`](../tests/crypto/crypto_safe_static_test.aln)
- **Machine-code CT leaf audit:**
  - **Measured value:** **307** end-to-end leaf and C-ABI shim checks across all x86-64 (VAES, AVX-512 IFMA/VL ChaCha20/Keccak/SHA-512/GCM-SIV, AVX2, BMI2/ADX ECC, SHA-NI) and AArch64 (AESE/PMULL, NEON, SHA-1/SHA-2/SHA-3) leaves plus all 24 C-ABI zero-copy shims (`alien_*`, `xa_lf_fast_alien_*`, `xa_lf_slow_alien_*`) and AArch64 TC trampoline helpers across `--lib-tc=gs`, `--lib-tc=r15`, and `aarch64-linux`, plus **96/96** decoder and taint unit tests
  - **Source:** [`tests/crypto/ct_leaf_audit_test.aln`](../tests/crypto/ct_leaf_audit_test.aln), `alien-ir-verify --ct-leaf`
- **Hostile-input CVE fuzzer & repo footgun audit:**
  - **Measured value:** **190** CVE-class parser/verifier checks + **2,800** deterministic fuzz mutations (1,600 asserted + 1,200 crash-only) across `-O1`/`-O2`/GC64K; repo-wide static crypto footgun linter + **34** pure `--caps none --strict-types` crypto modules + `HELLO_WORLD_CRYPTO_SYMS=0` + Web Live import-size budget (`752,168 <= 819,200 B`)
  - **Source:** [`adversarial_cve_suite.aln`](../tests/crypto/adversarial_cve_suite.aln), [`crypto_footgun_audit.aln`](../tests/crypto/crypto_footgun_audit.aln)
- **Statistical timing:**
  - **Measured value:** `dudect` Welch t-test harnesses (7 CT rows + gated non-CT positive control; 7 linked native experiments + early-exit control)
  - **Source:** [`ct_dudect_harness.aln`](../tests/crypto/ct_dudect_harness.aln), [`ct_dudect_linked.aln`](../tests/crypto/ct_dudect_linked.aln)
- **Adversarial vectors:**
  - **Measured value:** **946** Wycheproof-derived assertions over every classical primitive (AES-128/256-GCM, ChaCha20-Poly1305, X25519, Ed25519, ECDSA P-256, RSA PKCS#1 v1.5 / PSS, HMAC, HKDF, PBKDF2) and **271** ACVP-style FIPS 203 / 204 known-answer and edge assertions (ML-KEM-768/1024, ML-DSA-44/65/87), every expected value pinned against OpenSSL 3.5.9, at `-O1`/`-O2`/GC64K and AArch64 (all 946 + 271 pass); plus the earlier curated set. Vectors are generated locally in the upstream Wycheproof and ACVP test-group taxonomy (**not** an import of the upstream JSON files and **not** an ACVP certificate)
  - **Source:** [`wycheproof_corpus_test.aln`](../tests/crypto/wycheproof_corpus_test.aln), [`acvp_pqc_kat_test.aln`](../tests/crypto/acvp_pqc_kat_test.aln), [`wycheproof_acvp_test.aln`](../tests/crypto/wycheproof_acvp_test.aln)

## 3. Primitive Inventory

Line counts are physical lines (`wc -l`), refreshed for v2.0. "CT-taint" means the named functions pass `alien-ir-verify --ct-check` at both levels on both targets; "not audited" means no function of that primitive is checked by the verifier today (its CT status rests on construction, review and `dudect` sampling). OpenSSL, Wycheproof-style and `dudect` columns refer to the drivers in [Section 2](#2-assurance-evidence-at-a-glance).

- **SHA-256, HMAC-SHA256:**
  - **Standard:** FIPS 180-4, RFC 2104/4231
  - **Code (lines):** Builtin in [`src/xa_air_rt_w1_data_str.aln`](../src/xa_air_rt_w1_data_str.aln) (2,032), SHA-NI leaf in [`src/xa_comp_mod_tramp.aln`](../src/xa_comp_mod_tramp.aln) (2,566), [`lib/crypto.aln`](../lib/crypto.aln) (1,467), [`lib/crypto_hash.aln`](../lib/crypto_hash.aln) (47)
  - **Capability:** Pure builtin / `--caps none`
  - **Constant-time status / CT-taint:** Data-independent compression; the hand-emitted `rt_sha256_blocks_shani` leaf (x86-64 SHA-NI, AArch64 SHA-2) is audited by `--ct-leaf`; the portable compressor is not CT-taint audited
  - **Lean 4:** None
  - **Tests:** OpenSSL diff (`sha256`, `hmac_sha256`), HW/scalar parity at 518 lengths on both targets
  - **Known boundaries:** Tag compare must use `ct-eq` / `bytes-ct-eq`
- **SHA-512 / HMAC-SHA512 / HKDF / PBKDF2 / keyed HMAC / BLAKE2b / SHA-1 / CT ModExp:**
  - **Standard:** FIPS 180-4, RFC 2104/4231/5869/8018, RFC 7693, FIPS 180-4 SHA-1 (legacy)
  - **Code (lines):** `bytes-sha512` / `bytes-sha384` (`src/xa_air_rt_w1_data_aead.aln`, AVX-512VL 4-word leaf `rt_sha512_blocks_avx512` in [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln)), `bytes-blake2b` ([`src/xa_air_rt_w1_data_blake2b.aln`](../src/xa_air_rt_w1_data_blake2b.aln)), `bytes-sha1`/`bytes-hmac-sha1` ([`src/xa_air_rt_w1_data_sha1.aln`](../src/xa_air_rt_w1_data_sha1.aln)), reusable keyed `bytes-hmac-sha256-{init,mac}` ([`src/xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln)), `bytes-modexp-ct` ([`src/xa_air_rt_w1_data_modexp.aln`](../src/xa_air_rt_w1_data_modexp.aln)), [`lib/crypto.aln`](../lib/crypto.aln), [`lib/acr_tls_crypto.aln`](../lib/acr_tls_crypto.aln)
  - **Capability:** `--caps none` / pure builtin
  - **Constant-time status / CT-taint:** Data-independent; AVX-512VL/BMI2 SHA-512, SHA-1 HW (x86-64 SHA-NI + AArch64 ARMv8 SHA-1), and BMI2+ADX+AVX2 `bytes-modexp-ct` leaves audited by `--ct-leaf`; CT summaries modeled in `ct_taint_test.aln`
  - **Lean 4:** None
  - **Tests:** OpenSSL diff (`sha512`, `hmac_sha512`, `hkdf_sha256`, `pbkdf2_sha256`), Wycheproof corpus, SHA-512/384 HW/portable parity over 4,101 lengths on both targets
  - **Known boundaries:** SHA-1/HMAC-SHA1 are legacy/compatibility only (RFC 9155)
- **SHA-3 / SHAKE:**
  - **Standard:** FIPS 202
  - **Code (lines):** Keccak builtins in [`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln) (1,861), [`lib/crypto_sha3.aln`](../lib/crypto_sha3.aln) (146)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Branch-free builtins with a CT summary (public pointer, lengths, rate, domain byte); SHA3-256/512 and SHAKE128 callers pass CT-taint
  - **Lean 4:** None
  - **Tests:** 42,452-check PQC OpenSSL driver incl. every rate boundary
  - **Known boundaries:** Builtin bodies are trusted through the summary
- **ChaCha20, Poly1305, ChaCha20-Poly1305:**
  - **Standard:** RFC 8439
  - **Code (lines):** [`lib/crypto.aln`](../lib/crypto.aln), AVX2 leaf in [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), 16-block ZMM ChaCha20 + 8-way ZMM Poly1305 leaf `rt_aead_chacha20_avx512` in [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln), portable runtime in [`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln), [`lib/acr_quic_crypto.aln`](../lib/acr_quic_crypto.aln)
  - **Capability:** `--caps none` / pure builtin
  - **Constant-time status / CT-taint:** ARX and masked Poly1305 final subtraction; fused AVX-512 / AVX2 / NEON opens authenticate while decrypting into a private buffer and wipe on mismatch. Portable opens verify before decrypting. Pure Alien: the quarter round, the full ChaCha20 block, the Poly1305 clamp, limb update, full-block loop, freeze and finish pass CT-taint on both targets; hand-emitted AVX-512 / AVX2 / NEON leaves audited by `--ct-leaf`
  - **Lean 4:** `ChaChaGhashAesProofs` (model), `ChaChaGhashExtractedProof` (extracted quarter round), `Poly1305Proofs` (model), `Poly1305ExtractedProof` (extraction)
  - **Tests:** OpenSSL diff (`chacha20_xor`, `poly1305`, seal/open, runtime AEAD incl. forced portable and AArch64, 7 AVX2 leaf cases), Wycheproof corpus (15/16/17-byte padding, every tag byte), `dudect` rows
  - **Known boundaries:** Hardware leaves sit outside MIR (machine-code audit by `--ct-leaf`)
- **AES-128/256 bitsliced:**
  - **Standard:** FIPS 197, SP 800-38A
  - **Code (lines):** [`lib/crypto_aes_ct.aln`](../lib/crypto_aes_ct.aln) (335)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Table-free Boyar-Peralta S-box; S-box circuit and linear layers pass CT-taint; full AES-128 / AES-256 block encryption (rounds, multi-value plane returns) and key schedule pass CT-taint on both targets
  - **Lean 4:** `AesCtExtractedProof` (extraction, 67) + `ChaChaGhashAesProofs`
  - **Tests:** 638 checks at `-O1`/`-O2`/GC64K, OpenSSL diff (`aes_ct_ecb`, `aes_ct_ctr`)
  - **Known boundaries:** Used by HPKE and the portable path
- **AES-128/256-GCM (runtime):**
  - **Standard:** FIPS 197, SP 800-38D
  - **Code (lines):** [`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), [`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)
  - **Capability:** Pure builtin
  - **Constant-time status / CT-taint:** VAES + VPCLMULQDQ or AES-NI + PCLMULQDQ (x86-64), 4-block AESE/AESMC + Karatsuba PMULL/PMULL2 with stitched seal rounds (AArch64 Linux, `AT_HWCAP`-gated); arithmetic S-box + masked GHASH fallback (`ALIEN_NO_HW_AEAD=1`). Hand-emitted GCM leaves audited by `--ct-leaf` (1 declared verdict branch per open); the portable runtime fallback is not CT-taint audited
  - **Lean 4:** `ChaChaGhashAesProofs` (model, GHASH and GCM algebra), `ChaChaGhashExtractedProof` (extracted software GHASH multiplication and reduction)
  - **Tests:** Runtime AEAD OpenSSL diff (2,217 cases x 6 modes), arbitrary-IV OpenSSL diff (`diff_aes_gcm_any_iv_openssl.py`: 1,152 cells x 8 modes + `inc_32` wraparound), HW AEAD v2 sweep, NIST SP 800-38D cases 1-6 / 13-18, QEMU op-log evidence, Wycheproof corpus (runtime and pure paths: tag / AAD / ciphertext mutations, inc32 wrap)
  - **Known boundaries:** Default `bytes-aes*-gcm-{seal,open}` and high-level `crypto` APIs accept only 96-bit IVs (non-96-bit IVs fail closed); explicit `bytes-aes*-gcm-{seal,open}-iv` builtins support SP 800-38D Section 7.1 arbitrary-length IVs (`1..2^28` B); feature-detection and dispatch are in scope
- **AES-256-GCM-SIV, nonce-unique AEAD streams, typed keys:**
  - **Standard:** RFC 8452, RFC 8439, SP 800-38D, RFC 5869
  - **Code (lines):** [`src/xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln) (670), 16-block ZMM VAES + VPCLMULQDQ Montgomery POLYVAL leaf `rt_aead_aes256_gcm_siv_hw` in [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln) (866), [`lib/crypto_safe.aln`](../lib/crypto_safe.aln)
  - **Capability:** `--caps none` / pure builtin
  - **Constant-time status / CT-taint:** Hardware ZMM VAES+VPCLMULQDQ leaf audited by `--ct-leaf`; runtime `bytes-aes256-gcm-siv-{seal,open}` modeled in `ct_taint_test.aln`; pure-Alien GCM-SIV per-nonce key derivation, POLYVAL, tag block, and little-endian CTR pass CT-taint on both targets (`crypto_safe_static_test.aln`). Affine `AeadStream`/`AeadOpenStream` handles are `SecretSlot`-backed and wiped on close/final
  - **Lean 4:** None
  - **Tests:** RFC 8452 C.2 / C.3 vectors, 840 OpenSSL `AES-256-GCM-SIV` checks, stream wire-format KATs, 12 compile-time misuse rejections (uniqueness and nominal key types)
  - **Known boundaries:** Uniqueness stops accidental nonce reuse, not deliberate re-wrapping of the opaque state in a fresh record literal; one stream per `(key, alg, role, context)`
- **X25519:**
  - **Standard:** RFC 7748
  - **Code (lines):** [`lib/crypto_field25519.aln`](../lib/crypto_field25519.aln) (511), [`lib/crypto.aln`](../lib/crypto.aln), [`lib/acr_tls.aln`](../lib/acr_tls.aln) (1,981)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Fixed 255-step ladder with masked swaps; CT low-order rejection; `acr_tls` base uses a masked comb. The native ladder caller passes CT-taint on both targets using the `i64-vec-ecc` summary; Wasm32 keeps the pure Alien field path
  - **Lean 4:** `Field25519Proofs` (model, 132), `Field25519ExtractedProof` (extraction, 72)
  - **Tests:** RFC 7748 1,000-iteration, OpenSSL diff (`x25519`, `x25519_base`), Wycheproof corpus (all low-order encodings, twist points, `u >= p`), `dudect`
- **Ed25519:**
  - **Standard:** RFC 8032
  - **Code (lines):** [`lib/crypto.aln`](../lib/crypto.aln), [`lib/crypto_scalar25519.aln`](../lib/crypto_scalar25519.aln) (185), [`lib/acr_tls.aln`](../lib/acr_tls.aln)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Masked fixed-base comb; scalar `mod L` (`ed-reduce64-ct`, `ed-scalar-muladd-ct`, `ed-scalar-lt-l-ct`) passes CT-taint; verification vartime on public data
  - **Lean 4:** `Ed25519Proofs` (model, 71), `Scalar25519ExtractedProof` (extraction, 23)
  - **Tests:** 3,047 scalar checks, OpenSSL diff (sign/verify/pub, TLS variants), Wycheproof corpus (S >= L, small-order and non-canonical A / R, lengths), `dudect`
  - **Known boundaries:** Native signing uses the ECC VM's masked table scan. The `fp-*` field code and test-only `EdPoint` formulas also pass CT-taint
- **ECDSA P-256 (sign, keygen, verify):**
  - **Standard:** FIPS 186-4, RFC 6979
  - **Code (lines):** [`lib/crypto_p256.aln`](../lib/crypto_p256.aln), re-exported by [`lib/x509_crypto.aln`](../lib/x509_crypto.aln), delegated from [`lib/acr_tls_crypto.aln`](../lib/acr_tls_crypto.aln)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Precomputed fixed-base comb (masked full-table scans, exception-free mixed additions), complete formulas for the final combination, allocation-free fixed-limb Montgomery mod `p` and `n`, constant-time safegcd inversions; the limb helpers, the masked comb-table scans, the comb digit recoding, the 5-limb reductions, the field and scalar Montgomery arithmetic, both safegcd inversions (divstep kernel and `i64-vec` batch updates) and the whole fixed-base comb scalar multiplication (`comb-mul`, points as 16-lane `i64-vec`s) pass CT-taint on both targets
  - **Lean 4:** `P256ExtractedProof` (extracted field add/sub/neg and Montgomery mul/sq, scalar add/reduce, masks)
  - **Tests:** OpenSSL diff (`ecdsa_p256_*`), RFC 6979 vectors, [`tests/crypto/p256_fast_test.aln`](../tests/crypto/p256_fast_test.aln) (comb vs reference ladder, table provenance, edge cases), Wycheproof corpus (range, DER, key and extreme-scalar classes on both verifiers), linked `dudect` (key derivation, signing)
  - **Known boundaries:** Verify is variable-time wNAF on public data
- **RSA PKCS#1 v1.5 / PSS verify:**
  - **Standard:** RFC 8017
  - **Code (lines):** [`lib/x509_crypto.aln`](../lib/x509_crypto.aln), [`lib/acr_tls_crypto.aln`](../lib/acr_tls_crypto.aln)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Public-key only (no RSA private operations). Not applicable
  - **Lean 4:** `TlsAndAsn1Proofs` (model, encoding canonicality)
  - **Tests:** OpenSSL diff (`rsa_pkcs1_verify`, `rsa_pss_verify`), Bleichenbacher hostile suite, Wycheproof corpus (DigestInfo, padding, salt, trailer, range and exponent classes on both verifiers)
  - **Known boundaries:** `3 <= e < 2^32`, 16,384-bit cap
- **ML-KEM-768/1024:**
  - **Standard:** FIPS 203
  - **Code (lines):** [`lib/crypto_mlkem.aln`](../lib/crypto_mlkem.aln) (484), [`lib/crypto_mlkem_ntt.aln`](../lib/crypto_mlkem_ntt.aln) (728), `i64-vec-ntt` & `i64-vec-pqmul` builtins
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Barrett/Montgomery/`fqmul`/`compress-d`/`decompress-d` and full NTT/INTT pass CT-taint; the FO implicit-rejection compare and masked select pass CT-taint; the decapsulation core over the `DecapsKey` struct (K-PKE decryption with the secret `s` field, `G(m' || H(ek))`, `J(z || c)` and the FO select) passes field-sensitively, the re-encryption step is not audited
  - **Lean 4:** `MlKemProofs` (model, 123), `MlKemNttExtractedProof` (extracted arithmetic and coefficient round trip)
  - **Tests:** 100 KAT checks, 42,452-check OpenSSL driver, ACVP-style suite (boundary seeds, Section 7.2 modulus checks, `H(ek)` mismatch, FO rejection KATs), linked `dudect` (valid vs FO rejection)
- **ML-DSA-44/65/87:**
  - **Standard:** FIPS 204
  - **Code (lines):** [`lib/crypto_mldsa.aln`](../lib/crypto_mldsa.aln), [`lib/crypto_mldsa_ntt.aln`](../lib/crypto_mldsa_ntt.aln)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Oblivious `ExpandS` / `SampleInBall` compaction, combined reject mask; reductions, hints, NTT, the allocation-free `decompose-ct` signing uses, the combined reject mask, hint generation and both oblivious compactions pass CT-taint; verify vartime
  - **Lean 4:** `MlDsaProofs` (model, 17), `MlDsaNttExtractedProof` (extracted arithmetic, masks, and coefficient round trip)
  - **Tests:** 1,080 checks on x86-64 and AArch64 (945 OpenSSL), ACVP-style suite (contexts 0 / 4 / 255 / 256 bytes, hint and `z` bound encodings)
  - **Known boundaries:** The signing kernels are audited through probes, also over a field-sensitive `SignState` (secret `s1` / `s2` / `t0`, public `A` and `Params`); the rejection-loop driver itself is not
- **SLH-DSA (all 12 SHA2 / SHAKE parameter sets, Pure + Pre-Hash `HashSLH-DSA`):**
  - **Standard:** FIPS 205
  - **Code (lines):** [`lib/crypto_slhdsa.aln`](../lib/crypto_slhdsa.aln) (367), [`lib/crypto_slhdsa_hash.aln`](../lib/crypto_slhdsa_hash.aln) (464), [`lib/crypto_slhdsa_internal.aln`](../lib/crypto_slhdsa_internal.aln) (781), opt-in [`lib/crypto_slhdsa_secret.aln`](../lib/crypto_slhdsa_secret.aln) (75)
  - **Capability:** `--caps none` (core), `!ffi` (opt-in `crypto_slhdsa_secret`)
  - **Constant-time status / CT-taint:** 4-lane AVX2 Keccak (`PRF4`/`F4`/`H4`); **20/20** CT-taint checks across x86-64 and AArch64 (`tests/crypto/slhdsa_ct_taint_test.aln`: 4 production kernels + `slh-prf` + 3 negative controls)
  - **Lean 4:** `SlhDsaProofs` (model, 20 theorems, `0 sorry`, `0 axiom`)
  - **Tests:** **344/344** bit-exact OpenSSL 3.5.9 differential checks (`tests/crypto/diff_slhdsa_openssl.py`) + 18 standalone offline KATs (`tests/crypto/slhdsa_test.aln`)
  - **Known boundaries:** Pure + Pre-Hash `HashSLH-DSA` over all 12 standardized parameter sets (`SHA2`/`SHAKE` `{128,192,256}{s,f}`)
- **HPKE + X-Wing:**
  - **Standard:** RFC 9180, `0x647A`
  - **Code (lines):** [`lib/crypto_hpke.aln`](../lib/crypto_hpke.aln) (1,052)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Composition of the primitives above
  - **Lean 4:** None
  - **Tests:** 121 checks (all 4 modes + X-Wing KATs), 485-check bidirectional differential against an independent Python + OpenSSL RFC 9180 / X-Wing oracle (4 modes x AES-128-GCM / AES-256-GCM / ChaCha20-Poly1305)
  - **Known boundaries:** OpenSSL has no HPKE API, so the oracle is a reference implementation over OpenSSL primitives
- **TLS 1.3 (+ `X25519MLKEM768`, ML-DSA certs, PSK):**
  - **Standard:** RFC 8446, `0x11EC`, `0x0904`-`0x0906`
  - **Code (lines):** [`lib/acr_tls.aln`](../lib/acr_tls.aln) (1,981), [`acr_tls_msg.aln`](../lib/acr_tls_msg.aln) (1,048), [`acr_tls_asn1.aln`](../lib/acr_tls_asn1.aln) (1,080), [`acr_tls_psk.aln`](../lib/acr_tls_psk.aln) (366), [`acr_tls_pqc.aln`](../lib/acr_tls_pqc.aln) (118), [`acr_tls_vault.aln`](../lib/acr_tls_vault.aln) (87), [`acr_grpc_tls.aln`](../lib/acr_grpc_tls.aln) (366)
  - **Capability:** `!io !fs-ro !actors` (`--acr`)
  - **Constant-time status / CT-taint:** Inherits primitive status; Finished/binder compares use `bytes-ct-eq`. Not audited
  - **Lean 4:** `TlsAndAsn1Proofs` (model, 70: single-owner epochs, record limits, DER canonicality), `TlsQuicKeyScheduleExtractedProof` (extracted suite and record guards); `QuicTlsStateProofs` (model: dual-hash key schedule, PSK suite binding, HelloRetryRequest transcript, hybrid share sizes and zero-share rejection)
  - **Tests:** `t63` (x86-64 `-O1`/`-O2`, AArch64), `t62`, `t_m4_tls_hardening`, `t34` mTLS, live OpenSSL interop
  - **Known boundaries:** No 0-RTT; no composite certs; opt-in `SecretBuf` vaults ([`acr_tls_vault.aln`](../lib/acr_tls_vault.aln)) hold ticket keys, client tickets and single-use handshake seeds, while the live connection keeps GC-string copies of its traffic secrets (dropped, not wiped)
- **QUIC v1 (+ hybrid, AES-256-GCM-SHA384, ML-DSA, HW AEAD):**
  - **Standard:** RFC 9000/9001 subset
  - **Code (lines):** [`lib/acr_quic.aln`](../lib/acr_quic.aln) (2,000), [`acr_quic_crypto.aln`](../lib/acr_quic_crypto.aln) (868), [`acr_quic_wire.aln`](../lib/acr_quic_wire.aln) (1,172), [`acr_quic_cc.aln`](../lib/acr_quic_cc.aln) (323), [`acr_quic_pqc.aln`](../lib/acr_quic_pqc.aln) (55)
  - **Capability:** `!io !fs-ro !actors` (`--acr`)
  - **Constant-time status / CT-taint:** Zero-share checks with `ct-eq`; header protection rows in linked `dudect`. Not audited
  - **Lean 4:** `TlsQuicKeyScheduleExtractedProof` (extracted guards and AEAD counters); `QuicTlsStateProofs` (model: RFC 9001 Section 6 Key Update and 6.6 AEAD limits), `QuicH2Safety` (model, in [`bench/verify/acr/`](../bench/verify/acr/))
  - **Tests:** `t64` (111 offline vectors incl. pinned SHA-384 schedule, 11 `SecretBuf` vault checks, 13 live handshakes incl. ML-DSA-44/65/87 with key updates, 4 OpenSSL PQ / AES-256-GCM-SHA384 interop, `ALIEN_NO_HW_AEAD=1` child) on x86-64 and AArch64
  - **Known boundaries:** Subset implementation; `SecretBuf` vaults ([`acr_quic_pqc.aln`](../lib/acr_quic_pqc.aln)) hold 1-RTT secrets of either hash, but the connection actor's own GC-string copies are dropped, not wiped; the hybrid ML-KEM seed and X25519 scalar are HKDF-derived from one CSPRNG X25519 scalar under distinct labels
- **ASN.1 / X.509 / PEM:**
  - **Standard:** X.690, RFC 5280/6125/7468
  - **Code (lines):** [`lib/asn1.aln`](../lib/asn1.aln) (1,434), [`x509.aln`](../lib/x509.aln) (1,510), [`x509_ext.aln`](../lib/x509_ext.aln) (1,137), [`x509_verify.aln`](../lib/x509_verify.aln) (421), [`pem.aln`](../lib/pem.aln) (416)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Public-data parsing with byte, depth and node bounds
  - **Lean 4:** `TlsAndAsn1Proofs` (model, DER)
  - **Tests:** Hostile PKI suite (65,000 mutants), Wycheproof corpus DER / key classes, live OpenSSL oracle
  - **Known boundaries:** Parsers are a primary DoS surface
- **ML-DSA X.509:**
  - **Standard:** LAMPS ML-DSA certs
  - **Code (lines):** [`lib/x509_pqc.aln`](../lib/x509_pqc.aln) (367)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** `both` keys checked with `ct-eq`
  - **Lean 4:** None
  - **Tests:** `pqc_x509_ssh_test` at `-O1`/`-O2` with live OpenSSL
- **JWT / JWKS / OTP:**
  - **Standard:** RFC 7515-7519, 8037, 8725, 4226, 6238
  - **Code (lines):** [`lib/webauth.aln`](../lib/webauth.aln) (1,513), [`lib/webauth_jwks.aln`](../lib/webauth_jwks.aln) (515)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** `ct-eq` for HMAC tags; P-256 via `x509_crypto`
  - **Lean 4:** None
  - **Tests:** 96/96 OpenSSL JWKS/JWS on 4 configurations
  - **Known boundaries:** Algorithm-confusion policy is in scope
- **Noise, age, Argon2, Bech32:**
  - **Standard:** Noise rev 34 XX/IK/NK (all 12 `ChaChaPoly` + `AESGCM` x `SHA256` + `BLAKE2b` suites), age v1, RFC 9106, BIP-173/350
  - **Code (lines):** [`noise.aln`](../lib/noise.aln) (845), [`age.aln`](../lib/age.aln) (548), [`argon2.aln`](../lib/argon2.aln) (762), [`bech32.aln`](../lib/bech32.aln) (396)
  - **Capability:** `--caps none`
  - **Constant-time status / CT-taint:** Noise SHA-256 HKDF and AESGCM nonce/AEAD helpers audited by `--ct-check` (BLAKE2b HKDF path not CT-taint audited); `NoiseSlotTransport` moves live traffic keys into `SecretSlot` (callers should drop the initial `TransportState`; `noise-slot-rekey-{send,recv}!` passes a transient 32-byte key slice through GC; `noise-slot-encrypt-into` and `noise-slot-decrypt-into!` reuse the `!u8-vec` destination buffer while still allocating a 12-byte nonce string); Argon2d data-dependent by spec; Bech32 uniform scanning
  - **Lean 4:** `NoiseExtractedProof` (extracted from `lib/noise.aln`, 28 theorems: 64-bit `inc_nonce_pair` successor/monotonicity/exhaustion, `bswap32` involution and 64-bit AESGCM word-pair injectivity, XX/IK/NK wire overheads)
  - **Tests:** 326 protocol checks (incl. OpenSSL-pinned KATs for all 6 AESGCM suites, wired via `run_pkg_test.aln cryptoproto`) + 8,000 hostile inputs + OpenSSL-pinned Wasm32 parity (`noise` and `noise-aesgcm` incl. 32-bit carry)
- **OS CSPRNG, `SecretSlot`, `SecretBuf`, zeroization:**
  - **Standard:** `getrandom(2)`, `arc4random_buf`, `BCryptGenRandom`
  - **Code (lines):** [`src/xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln) (`secret-slot-*` builtins + expanded AES-GCM/TLS 1.3 cache), [`src/xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln) (`secret-slot-quic-1rtt-{seal,open}-into`), [`src/xa_air_rt_w1_sys.aln`](../src/xa_air_rt_w1_sys.aln), [`src/xa_air_rt_pal_lib.aln`](../src/xa_air_rt_pal_lib.aln), [`src/xa_air_rt_pal_ffi.aln`](../src/xa_air_rt_pal_ffi.aln), [`lib/crypto_secret.aln`](../lib/crypto_secret.aln)
  - **Capability:** Pure builtin (`secret-slot-*`, zero `!ffi`), `!fs-ro` (entropy), `!ffi` (`SecretBuf`)
  - **Constant-time status / CT-taint:** `SecretSlot` provides a `4,096 x 128 B` (`512 KiB`) non-moving slab (`MADV_DONTDUMP` + `MADV_WIPEONFORK`) with opaque generation-checked fixnum handles, CAS spinlock, and DSE-immune `store-rel + fence` wipe; integrated into `crypto_safe`, TLS 1.3 (`acr_tls_pqc`, `acr_tls`), gRPC-TLS (`acr_grpc_tls`), and QUIC (`acr_quic_crypto`). No userspace CSPRNG pool; `secret-slot-ct-eq` and `secret-ct-eq` run full-length constant-time compares
  - **Lean 4:** None
  - **Tests:** Live `/proc/self/mem` zero-residue test (`tests/crypto/secret_slot_residue_test.aln`), full CSPRNG/SecretBuf suite incl. AArch64 parity, `mlock` VmLck/`ulimit -l 0` fallback and `--caps none` separation
  - **Known boundaries:** Handshake ephemeral scalars/transcripts and non-slot `str` callers still pass through the GC heap until vaulted (`SecretBuf`/`SecretSlot`)
- **CT-taint verifier (assurance tool):**
  - **Standard:** n/a
  - **Code (lines):** [`tools/ir_verify/xa_irv_ct_air.aln`](../tools/ir_verify/xa_irv_ct_air.aln) (2,676), [`xa_irv_ct.aln`](../tools/ir_verify/xa_irv_ct.aln) (2,759), [`xa_irv_ct_a64.aln`](../tools/ir_verify/xa_irv_ct_a64.aln) (1,173), leaf auditor [`xa_irv_ct_leaf.aln`](../tools/ir_verify/xa_irv_ct_leaf.aln) and [`xa_irv_ct_leaf_a64.aln`](../tools/ir_verify/xa_irv_ct_leaf_a64.aln)
  - **Capability:** Tool
  - **Constant-time status / CT-taint:** A false PASS here undermines every CT-taint and `--ct-leaf` row above
  - **Lean 4:** None
  - **Tests:** 2,739 CT-taint + 20 SLH-DSA + 52 user-ergonomics + 53 `crypto_safe` static checks; 307 leaf and C-ABI shim audit checks on both targets and 96 decoder/taint unit regressions
  - **Known boundaries:** Soundness review requested

## 4. Lean 4 Proof Inventory: Extraction vs Reference Model

The proof gate runs `./bench/verify/run_verify.aln --verify-acr-file <file>` on every file (`Init`/`Std` imports only, exact project-module allowlist, `lean -DwarningAsError=true`, one audited `#print axioms` per public theorem). Counts are the gate's own public-theorem counts.

- **Extraction-grounded** files state theorems about Lean definitions that `alien-lean` generated from the shipped `.aln` source. The bridge modules are re-extracted on every gate run and any stale or hand-edited byte fails. They model the source arithmetic (including 61-bit fixnum wrapping) on the stated input ranges, **not** the compiled machine code or its timing.
- **Reference-model** files state theorems about Lean definitions written by hand to mirror the shipped algorithm. A divergence between model and code would not be caught by Lean; it is covered only by tests and review.

- **[`Field25519Extracted.lean`](../bench/verify/crypto/Field25519Extracted.lean):**
  - **Lines:** 2,014
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** `alien-lean` output for `lib/crypto_field25519.aln` (101 generic value-model lemmas)
- **[`Field25519ExtractedProof.lean`](../bench/verify/crypto/Field25519ExtractedProof.lean):**
  - **Lines:** 487
  - **Public theorems:** 72
  - **Kind:** **Extraction**
  - **What it covers:** Field limb arithmetic over the extracted definitions
- **[`Scalar25519Extracted.lean`](../bench/verify/crypto/Scalar25519Extracted.lean):**
  - **Lines:** 1,953
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** `cond-add-l`, `sub-l-borrow`, `muladd-inner` from `crypto_scalar25519.aln`
- **[`Scalar25519ExtractedProof.lean`](../bench/verify/crypto/Scalar25519ExtractedProof.lean):**
  - **Lines:** 453
  - **Public theorems:** 23
  - **Kind:** **Extraction**
  - **What it covers:** CT `s < L` borrow chain, canonical `[0, L)` output, overflow-free diagonals
- **[`MlKemNttExtracted.lean`](../bench/verify/crypto/MlKemNttExtracted.lean):**
  - **Lines:** 2,012
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Montgomery / Barrett / `fqmul` / `compress-d` / `decompress-d`
- **[`MlKemNttExtractedProof.lean`](../bench/verify/crypto/MlKemNttExtractedProof.lean):**
  - **Lines:** 724
  - **Public theorems:** 57
  - **Kind:** **Extraction**
  - **What it covers:** Exact reduction mod 3329 with ranges, FIPS 203 compression, and full seven-layer forward/inverse coefficient round trip with Montgomery normalization
- **[`MlDsaNttExtracted.lean`](../bench/verify/crypto/MlDsaNttExtracted.lean):**
  - **Lines:** 2,117
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Scalar FIPS 204 source slice; generic value-model lemmas
- **[`MlDsaNttExtractedProof.lean`](../bench/verify/crypto/MlDsaNttExtractedProof.lean):**
  - **Lines:** 2,038
  - **Public theorems:** 87
  - **Kind:** **Extraction**
  - **What it covers:** Full eight-layer forward/inverse coefficient round trip with Montgomery normalization, Power2Round, both Decompose parameter sets, bounded hint round trips, norm and reject masks
- **[`P256Extracted.lean`](../bench/verify/crypto/P256Extracted.lean):**
  - **Lines:** 2,216
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Macro-expanded field and scalar limbs, including multiplication and squaring
- **[`P256ExtractedProof.lean`](../bench/verify/crypto/P256ExtractedProof.lean):**
  - **Public theorems:** 53
  - **Kind:** **Extraction**
  - **What it covers:** Field addition, subtraction, negation, canonicalization, overflow-free Montgomery multiplication and squaring on loose operands below `4p`, SafeGCD `divsteps_26_invariants`, scalar addition and reduction, and masks
- **[`AesCtExtracted.lean`](../bench/verify/crypto/AesCtExtracted.lean):**
  - **Lines:** 1,989
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Bitsliced AES core of `crypto_aes_ct.aln`
- **[`AesCtExtractedProof.lean`](../bench/verify/crypto/AesCtExtractedProof.lean):**
  - **Lines:** 641
  - **Public theorems:** 67
  - **Kind:** **Extraction**
  - **What it covers:** 113-gate S-box equals FIPS 197 S-box, MixColumns, ShiftRows, `rcon-next`
- **[`Poly1305Extracted.lean`](../bench/verify/crypto/Poly1305Extracted.lean):**
  - **Lines:** 1,953
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Poly1305 clamp, multiply-reduce and freeze limbs of `crypto.aln`
- **[`Poly1305ExtractedProof.lean`](../bench/verify/crypto/Poly1305ExtractedProof.lean):**
  - **Lines:** 299
  - **Public theorems:** 37
  - **Kind:** **Extraction**
  - **What it covers:** RFC 8439 clamp, no 61-bit overflow, congruence mod `2^130 - 5`, canonical freeze
- **[`ChaChaGhashExtracted.lean`](../bench/verify/crypto/ChaChaGhashExtracted.lean):**
  - **Lines:** 2,004
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** ChaCha20 quarter-round macro of `crypto.aln`, software GHASH carry-less multiply and GCM reduction of `crypto_hpke.aln`
- **[`ChaChaGhashExtractedProof.lean`](../bench/verify/crypto/ChaChaGhashExtractedProof.lean):**
  - **Lines:** 1,622
  - **Public theorems:** 55
  - **Kind:** **Extraction**
  - **What it covers:** Quarter round for every u32 input (fixnum bounds, both inverse laws, RFC 8439 2.3.2 block via the model schedule); exact Karatsuba GHASH multiplication and reduction mod `x^128 + x^7 + x^2 + x + 1` for every pair of 128-bit operands
- **[`TlsQuicKeyScheduleExtracted.lean`](../bench/verify/crypto/TlsQuicKeyScheduleExtracted.lean):**
  - **Lines:** 2,361
  - **Public theorems:** 101
  - **Kind:** Extraction bridge
  - **What it covers:** Source slices from `lib/acr_tls*.aln` and `lib/acr_quic*.aln`
- **[`TlsQuicKeyScheduleExtractedProof.lean`](../bench/verify/crypto/TlsQuicKeyScheduleExtractedProof.lean):**
  - **Public theorems:** 33
  - **Kind:** **Extraction**
  - **What it covers:** TLS suite widths, record sequence/limit guards, and key-schedule invariants; QUIC replay-floor and interval logic, reserved-bit guards, nonce boundary, and AEAD counter updates that preserve the remaining key-update state
- **[`TlsSansIoExtracted.lean`](../bench/verify/crypto/TlsSansIoExtracted.lean):**
  - **Lines:** 361
  - **Kind:** Extraction bridge
  - **What it covers:** Pure sans-I/O TLS 1.3 (HRR/mTLS/record/suite/limit) and QUIC (`bswap32`, `MAX_HS_BUF`, spaces) slices from `lib/acr_tls_sansio_core.aln` and `lib/acr_quic_sansio_core.aln`
- **[`TlsSansIoExtractedProof.lean`](../bench/verify/crypto/TlsSansIoExtractedProof.lean):**
  - **Lines:** 445
  - **Public theorems:** 32
  - **Kind:** **Extraction**
  - **What it covers:** Cipher-suite/ctag bijection, RFC 8446 single-HRR stage guard and 8-stage distinctness (incl. `HRR_SENT` and `CR_DONE`), outer record-length bounds, PQ hybrid KEX group distinctness, `MAX_HS_BUF` equality, and QUIC RFC 9001 `bswap32` involution/injectivity and zero-hi XOR identity
- **[`NoiseExtracted.lean`](../bench/verify/crypto/NoiseExtracted.lean):**
  - **Lines:** 119
  - **Kind:** Extraction bridge
  - **What it covers:** Pure Noise Protocol Framework rev 34 slices from `lib/noise.aln`
- **[`NoiseExtractedProof.lean`](../bench/verify/crypto/NoiseExtractedProof.lean):**
  - **Lines:** 608
  - **Public theorems:** 28
  - **Kind:** **Extraction**
  - **What it covers:** Section 3 message/tag budget (`65519 + 16 = 65535`), cipher/hash/SecretSlot mappings, 64-bit nonce validity and `2^64 - 1` exhaustion guard, `bswap32` involution and 64-bit AESGCM word-pair injectivity, raw `AVal` `inc_nonce_pair` exact arithmetic successor across the 32-bit carry boundary, and exact XX/IK/NK handshake wire overheads (`make-aesgcm-nonce` serialization and `advance-nonce` wrapper are covered by differential tests)
- **[`Field25519Proofs.lean`](../bench/verify/crypto/Field25519Proofs.lean):**
  - **Lines:** 1,576
  - **Public theorems:** 132
  - **Kind:** Reference model
  - **What it covers:** `GF(2^255 - 19)` arithmetic, inversion, ladder invariants
- **[`Ed25519Proofs.lean`](../bench/verify/crypto/Ed25519Proofs.lean):**
  - **Lines:** 1,029
  - **Public theorems:** 71
  - **Kind:** Reference model
  - **What it covers:** Edwards group laws, scalar reduction, canonical signature checks
- **[`Poly1305Proofs.lean`](../bench/verify/crypto/Poly1305Proofs.lean):**
  - **Lines:** 1,610
  - **Public theorems:** 75
  - **Kind:** Reference model
  - **What it covers:** 5x26-bit limb bounds, carry reduction, final subtraction
- **[`ChaChaGhashAesProofs.lean`](../bench/verify/crypto/ChaChaGhashAesProofs.lean):**
  - **Lines:** 2,335
  - **Public theorems:** 196
  - **Kind:** Reference model
  - **What it covers:** ChaCha20 quarter-round, counters, GHASH `GF(2^128)`, AES-GCM algebra
- **[`MlKemProofs.lean`](../bench/verify/crypto/MlKemProofs.lean):**
  - **Lines:** 3,496
  - **Public theorems:** 123
  - **Kind:** Reference model
  - **What it covers:** NTT / INTT, basemul, `Compress_d`, modulus check, FO rejection
- **[`MlDsaProofs.lean`](../bench/verify/crypto/MlDsaProofs.lean):**
  - **Lines:** 267
  - **Public theorems:** 17
  - **Kind:** Reference model
  - **What it covers:** ML-DSA reductions and rounding
- **[`TlsAndAsn1Proofs.lean`](../bench/verify/crypto/TlsAndAsn1Proofs.lean):**
  - **Lines:** 2,124
  - **Public theorems:** 70
  - **Kind:** Reference model
  - **What it covers:** TLS single-owner epochs, record limits, DER / PKCS#1 / PSS canonicality
- **[`QuicTlsStateProofs.lean`](../bench/verify/crypto/QuicTlsStateProofs.lean):**
  - **Lines:** 1,151
  - **Public theorems:** 91
  - **Kind:** Reference model
  - **What it covers:** QUIC RFC 9001 Section 6 Key Update (commit only after next-phase authentication, `rx_phase = updates mod 2` on reachable states, 6.2 initiation guard) and 6.6 AEAD limits; TLS 1.3 dual-hash widths, PSK suite binding, HelloRetryRequest transcript binding, `X25519MLKEM768` sizes, zero-share rejection, combiner injectivity
- **[`SlhDsaProofs.lean`](../bench/verify/crypto/SlhDsaProofs.lean):**
  - **Public theorems:** 20
  - **Kind:** Reference model
  - **What it covers:** FIPS 205 SLH-DSA parameter invariants, WOTS+ chain bounds, FORS tree height/index bounds, and hypertree address encoding (`0 sorry`, `0 axiom`)
- **Total (`AlienPrelude.lean` + 31 crypto files = 32 files, 1,440 public theorems):**
  - **Audit gate:** `AlienPrelude.lean` (101 theorems) + all 31 files in `bench/verify/crypto/` pass `run_verify.aln --verify-acr-file` (`0 sorry`, `0 axiom`, `0 opaque`, `0 native_decide`, `0 macro`, `-DwarningAsError=true`, 100% `#print axioms` audited)

**Extraction-grounded total**: 645 public theorems (`101` shared `AlienPrelude` + `544` across 11 extraction-proof files) are stated over `alien-lean` output of shipped source; 795 public theorems across 9 files prove reference-model invariants (`1,440` public theorems total).

**NTT scaling and scope**: The shipped inverse transforms return `R * f mod q` after the forward transform, with `R = 2^32` for ML-DSA and `R = 2^16` for ML-KEM. One additional Montgomery reduction recovers `f mod q`. The proofs compose extracted scalar arithmetic over the portable coefficient schedules and bound the intermediate arithmetic. They do not extract the `i64-vec-ntt` builtin, vector mutation, offsets, or architecture-specific leaves.

**Remaining extraction gaps**: P-256 point arithmetic and safegcd are not proved. ChaCha20 block I/O and live round scheduling are not extracted. TLS/QUIC extraction covers suite and guard logic and selected counter transitions, not HKDF, TLS nonce construction, authenticated QUIC Key Update, or socket-owner CAS; [`QuicTlsStateProofs.lean`](../bench/verify/crypto/QuicTlsStateProofs.lean) remains a reference model. Mask theorems establish which values the masks select or reject, not timing guarantees.

**No Lean coverage**: SHA-2, HMAC, HKDF, PBKDF2, SHA-3, HPKE composition, RSA arithmetic, X.509 path validation, JWKS policy, CSPRNG, zeroization, and the TLS / QUIC handshake state machines beyond the modeled invariants (QUIC Key Update and AEAD limits, TLS dual hash, PSK binding, HelloRetryRequest and hybrid key exchange).

## 5. Constant-Time Evidence & Its Limits

Four independent kinds of evidence exist, and none of them alone is a CT proof of the shipped binary:

1. **Construction**: masked selects, fixed iteration counts, no secret-indexed tables, no secret division or variable shifts, verify-before-decrypt.
2. **`alien-ir-verify --ct-check`**: two-level taint analysis over the compiler's own output. Level A runs on AIR-L; Level B runs on post-RA MIR for **both** x86-64 ([`xa_irv_ct.aln`](../tools/ir_verify/xa_irv_ct.aln)) and AArch64 ([`xa_irv_ct_a64.aln`](../tools/ir_verify/xa_irv_ct_a64.aln)). It rejects secret branches, secret memory addresses, secret division and variable shifts, secret allocation lengths, unaudited runtime calls and unmodeled opcodes. Functions that pass on both targets at `-O1` and `-O2`: `bytes-ct-eq`, `ct-diff-mask`, `ct-select-bytes` (the ML-KEM FO compare and masked select), the Ed25519 scalar functions and native comb caller, the native X25519 ladder caller, the pure-Alien ChaCha20 quarter round and block, the Poly1305 clamp, limb update, full-block loop, freeze and finish, the GHASH `GF(2^128)` multiply, ML-KEM reductions and NTT/INTT, ML-DSA reductions, hints, NTT, `decompose-ct`, the combined reject mask and the oblivious `ExpandS` / `SampleInBall` compactions, SHA3-256/512 and SHAKE128 callers, full bitsliced AES-128 / AES-256 encryption and key schedule, and the P-256 field and scalar arithmetic, safegcd inversions and comb scalar multiplication, plus the struct-field code: the Ed25519 `Field` arithmetic and RFC 8032 point formulas over a test-only `EdPoint` probe, the ML-KEM decapsulation core over `DecapsKey` and ML-DSA signing kernels over `SignState`. Heap regions are field-sensitive: every exact aligned word of a fresh allocation (and of a struct parameter declared with a field list such as `0[[3SVVS]ns]`) keeps its own abstract value, and any other write collapses the object to region-wide taint. No pinned finding remains; the only expected failures are negative audits (`i64-vec-ntt` with a secret offset or length, a secret `bytes-keccak-xof4x` length or `i64-vec-pqmul` spec) and mutated copies of audited functions with one injected secret branch, index or allocation. Details: [CRYPTOGRAPHY.md, `--ct-check`](CRYPTOGRAPHY.md#constant-time-taint-verification---ct-check).
3. **`alien-ir-verify --ct-leaf`**: a machine-code auditor ([`xa_irv_ct_leaf.aln`](../tools/ir_verify/xa_irv_ct_leaf.aln), [`xa_irv_ct_leaf_a64.aln`](../tools/ir_verify/xa_irv_ct_leaf_a64.aln)) for the hand-emitted leaves that never pass through MIR. It decodes the actual bytes of every leaf symbol of a `-g` ELF with a pure Alien x86-64 (legacy, SSE, VEX, the EVEX rotate group) and AArch64 decoder and runs a taint fixpoint over every path: every instruction must decode to a modeled form (unknown opcodes, literal pools, unreachable non-padding bytes, calls, indirect branches and divides fail), conditional branches and load/store bases and indices must be public (stack offsets and bounded public counters are tracked exactly), and at every `ret` no xmm/ymm half, `v0..v31` register, AArch64 `x30` link register or frame cell may hold secret data. Contents of every argument pointer (keys, plaintext, state, tables) are secret; only context-struct fields, lengths, counters and probe inputs are public. Each leaf declares how many verdict branches it may take on any execution path (an OR fold or `vptest` of a whole accumulated tag difference or range-gate mask directly followed by the branch): the GCM and ChaCha20-Poly1305 opens take 1, the AVX2 NTT 4 and the NTT-domain product 2 (exact-range gates). The x86-64 ECC arithmetic leaves additionally require clean GPRs and flags and have no verdict branches. This does not audit the ECC VM interpreter, its masked table scan, or its portable AArch64 arithmetic: the caller CT checks trust the VM summary, and portable arithmetic is tested by differential parity. For other leaves, residual secrets in general-purpose registers are out of scope except AArch64 `x30`. Per-instruction latency other than forbidden divides and secret-operand bit scans is also out of scope. Details: [CRYPTOGRAPHY.md, `--ct-leaf`](CRYPTOGRAPHY.md#machine-code-leaf-audit---ct-leaf).
4. **`dudect`**: Welch t-tests on native timings. Informational only; only the intentional non-CT positive control gates CI.

**Not covered by any constant-time machine check**: the ML-KEM re-encryption inside decapsulation and the ML-DSA rejection-loop driver (variadic string concatenation and loop-precision limits of the verifier, not struct fields), the Poly1305 / ChaCha20-Poly1305 wrappers (tail padding via concatenation) and `wasm32` code generation.

## 6. Reproducible Verification

Prerequisites (checked and installable with `./tools/scripts/setup-deps.sh --check` / `./tools/scripts/setup-deps.sh`): a POSIX shell with coreutils, `make`, Lean 4.36.0 (`lean` on `PATH` or in `$HOME/.local/bin`), OpenSSL 3.5+ with ML-KEM / ML-DSA, `/usr/bin/python3` (OpenSSL oracle drivers only), and `qemu-aarch64` for AArch64 runs on x86-64 hosts. A one-time cold bootstrap needs a C11 compiler.

```bash
# Build the self-hosted toolchain (checks the Stage-2 == Stage-3 fixed point)
make

# The full 8-step cryptography gate; strict mode turns every [SKIP] into a failure
VERIFY_CRYPTO_STRICT=1 make verify-crypto
# expected: 98 passed, 0 failed, proofs: 32 file(s) / 1440 theorem(s), 0 distinct skip(s), and VERIFY_CRYPTO_OK

# Lean 4 proofs (run in parallel via sh/run-parallel; VERIFY_JOBS controls concurrency) and drift checks only
make verify-crypto-lean

# One proof file through the same static gate
./bench/verify/run_verify.aln --verify-acr-file bench/verify/crypto/Scalar25519ExtractedProof.lean

# Constant-time taint check of a single function (x86-64, then AArch64 Level B)
build/alien-ir-verify --file prog.aln --ct-check ed-reduce64-ct:0s
build/alien-ir-verify --arch aarch64 --file prog.aln --ct-check ed-reduce64-ct:0s

# Machine-code audit of every hand-emitted crypto leaf linked into a -g binary (either ISA)
build/alien --file prog.aln --bin prog -g && build/alien-ir-verify --ct-leaf prog

# Classical + PQC benchmark versus OpenSSL and Go (digest parity is checked before timing)
mkdir -p /tmp/crypto-bench && ./bench/crypto/run.aln /tmp/crypto-bench 7 5
```

Gate steps (implemented in [`tests/crypto/run_verify_crypto.aln`](../tests/crypto/run_verify_crypto.aln)):
- (1) `bench/verify/AlienPrelude.lean` + all 31 required crypto Lean files verified in parallel via `sh/run-parallel` (32 files, 1,440 public theorems) + 7 hand-edit rejections + 8 extraction drift checks.
- (2) `tests/run_pkg_test.aln crypto` (17 standalone pure-module compiles, functional/Wycheproof/ACVP/P-256/SLH-DSA/SHA/BLAKE2b/SHA-1 suites) and `tests/run_pkg_test.aln cryptoproto` (4 pure-module compiles + 326 Noise/age/Argon2/Bech32 checks incl. all 6 Noise AESGCM OpenSSL-pinned suites + 8,000 hostile inputs across `-O1`/`-O2`/GC64K/AArch64).
- (3) Hostile-input CVE red-team suite (`adversarial_cve_suite.aln`), bitsliced AES, CSPRNG/`SecretBuf`, HW AEAD v2 (`hw_aead_v2_driver.aln`), AArch64 SIMD parity (`a64_simd_crypto_test.aln`), ML-DSA X.509, live OpenSSL 3.5.9 `libssl` TLS 1.3 sans-I/O interop (`tls_sansio_openssl_test.aln`), multi-threaded `SecretSlot` + `--lib` regression (`secret_slot_mt_lib_test.aln`), WebAssembly crypto parity (`wasm32_crypto_test.aln`), user CT ergonomics (`user_ct_ergonomics_test.aln`), and `crypto_safe` static misuse rejection + GCM-SIV CT audit.
- (4) `dudect` positive control; (5) 8 required OpenSSL / reference-oracle differential drivers (`diff_aes_gcm_any_iv_openssl.py`, `diff_gcm_siv_openssl.py`, `diff_hpke_xwing.py`, `diff_mldsa_openssl.py`, `diff_openssl_fuzz.py`, `diff_pqc_openssl.py`, `diff_slhdsa_openssl.py`, `diff_webauth_jwks_openssl.py`).
- (6) CT-taint suite (`2,739` checks + `20` SLH-DSA checks) and machine-code leaf + C-ABI shim audit (`307` checks + 96 unit tests); (7) post-quantum ACR TLS / QUIC suites on x86-64 and AArch64; (8) repository-wide static crypto footgun audit, 34 pure `--caps none` module checks, and Web Live import-size budget (`752,168 <= 819,200 B`).

### WebAssembly functional parity

Run `build/alien-run tests/crypto/wasm32_crypto_test.aln` from the repository root. The standalone suite compiles the same deterministic driver with `--caps none --strict-types --shake` for x86-64 Linux, `wasm32-web` and `wasm32-wasi`. It checks all 256 bits of 13 SHA-256 vectors and 21 SHA-256 fingerprints of cryptographic output transcripts (including OpenSSL-pinned `noise-aesgcm` with 32-bit counter carry), with separate assertions for successful verification, opening and rejection. It also checks minimal Wasm name-section tree shaking and default-build byte budgets for `crypto_sha256` (`46 KB`), `field25519` (`85 KB`), and HS256-only `webauth_hs256` (`230 KB`, zero Ed25519/SHA-512/ECC symbols; compact-stripped builds measure `195 KB` raw / `79 KB` gz9). Node and Bun are optional hosts; a missing engine is reported as `[SKIP]`, not a pass. See the [test README](../tests/crypto/README.md#webassembly-crypto-parity) for coverage and limits.

## 7. Threat Model

**Assets**: long-term private keys (Ed25519, P-256, ML-DSA, ML-KEM seeds, X25519), TLS / QUIC traffic and resumption secrets, session tickets, password hashes, and the integrity of verified signatures and certificate chains.

**Adversaries in scope**:

- **Active network attacker** (on-path, can inject, drop, replay, reorder and modify TLS 1.3 / QUIC traffic, and run malicious servers or clients): downgrade, key-share and HelloRetryRequest manipulation, PSK binder and ticket confusion, record-limit and sequence wrap, KeyUpdate, Finished and CertificateVerify forgery, transcript confusion between SHA-256 and SHA-384 suites.
- **Malicious input supplier**: hostile DER / PEM / X.509 / JWKS / SSH key / ciphertext / signature encodings aimed at memory exhaustion, parser confusion, signature malleability, algorithm confusion (`alg=none`, `HS*` vs `kty=oct`), low-order points, invalid ML-KEM keys and Bleichenbacher-style oracles.
- **Remote and same-host timing attacker** able to time operations on secrets (no physical access): secret-dependent branches, memory addresses, variable-latency instructions, early-exit comparisons.
- **Post-compromise memory disclosure** (core dumps, forked children, freed pages) against key material.

**Out of the model**: physical side channels (power, EM, acoustic), fault injection and Rowhammer, speculative-execution attacks beyond avoiding secret-dependent branches and addresses, a compromised OS kernel or hypervisor, and a malicious compiler binary (the compiler is in the TCB; its fixed point and differential tests are the mitigation).

## 8. Out of Scope & Known Boundaries

- **No external audit yet; no FIPS / CC validation.** This package exists to start one.
- **Hand-emitted machine-code leaves** (AEAD, SHA and PQC on both ISAs) are outside MIR CT-taint; `alien-ir-verify --ct-leaf` audits their machine code under the model in [Section 5](#5-constant-time-evidence--its-limits) (all pointed-to data secret, declared verdict branches, no general-purpose register residue check), and they are tested differentially and by `dudect`.
- **Lean reference models** (775 public theorems in 8 files, including the 91-theorem `QuicTlsStateProofs`) are not tied to the source by extraction; model-to-code divergence is a review target.
- **Extraction semantics**: `alien-lean` models the source language (61-bit fixnum wrapping, Alien value model), not the compiled code; the extractor and the compiler are both trusted.
- **`wasm32`** has sampled functional parity coverage under Node and Bun only. No browser, standalone WASI runtime, constant-time analysis, or JIT timing test is included.
- **Garbage-collected `str` values vs `SecretSlot` / `SecretBuf`**: Live traffic keys in `lib/crypto_safe.aln` (`Aead256SlotKey`, `GcmSiv256SlotKey`, `AeadStream`/`AeadOpenStream`), TLS 1.3 (`lib/acr_tls_pqc.aln`, `lib/acr_tls.aln` with lane-scoped duplex slot ownership and abort/EOF wipes), gRPC-TLS (`lib/acr_grpc_tls.aln`), and QUIC (`lib/acr_quic_crypto.aln`) are stored in non-moving `SecretSlot` slabs (`MADV_DONTDUMP` + `MADV_WIPEONFORK`, DSE-immune `store-rel + fence` wipe, verified by `/proc/self/mem` in `tests/crypto/secret_slot_residue_test.aln`), eliminating live traffic-key GC residue. Handshake ephemeral scalars/transcripts and non-slot `str` callers still pass through the GC heap until vaulted (`SecretBuf`/`SecretSlot`), and only `secret-new-locked` / `secret-lock!` buffers are `mlock`ed (best effort).
- **Adversarial vectors** are generated locally in the Wycheproof and ACVP test-group taxonomy and pinned against OpenSSL 3.5.9; they are not an import of the upstream Wycheproof JSON corpus and not an ACVP certificate. Strict high-level `crypto` and 12-byte AES-GCM entrypoints reject non-96-bit IVs by policy; explicit `bytes-aes{128,256}-gcm-{seal,open}-iv` builtins support NIST SP 800-38D Section 7.1 arbitrary-length IVs (`1..2^28` B) when needed for protocol interoperability (`diff_aes_gcm_any_iv_openssl.py`).
- **Protocol scope**: TLS 1.3 only (no TLS 1.2, no 0-RTT); composite certificates are not negotiated; QUIC is a subset implementation (and `quic-client-config ""` with an empty pin performs certificate-key proof-of-possession without X.509 CA/hostname verification; callers requiring server authentication must supply a non-empty SPKI pin).
- **Performance** (see [`bench/crypto/README.md`](../bench/crypto/README.md), [`bench/crypto/results.json`](../bench/crypto/results.json), and [`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json)) is not an audit target: on quiet pinned AMD EPYC Genoa x86-64 core 163 (sibling 162 at 98.7% idle, 11 interleaved rounds, Go built with `GOFIPS140=off`), Alien is **faster than OpenSSL 3.5.9 on 15/16 workloads (`1.06x-3.51x`) and faster than Go 1.27.3 on 14/15 Go-supported workloads (`1.18x-4.59x`), with SHA-NI hardware-floor parity on `sha256_64k`** (`1,429` MB/s Alien vs `1,425` OpenSSL, Alien faster 11/11 rounds, and `1,432` Go, Go faster 10/11 rounds by about 0.2%), and leads OpenSSL 3.5.9 on all 11/11 TLS 1.3 SansIO / QUIC 1-RTT / Noise AESGCM workloads (`1.02x-2.09x`). In a separate pinned head-to-head measurement (outside `results.json`), 16 KiB RFC 8452 AES-256-GCM-SIV runs at `7,743 MB/s` (`22.6x` OpenSSL 3.5.9).

## 9. Priority Audit Focus Checklist

Ordered by estimated risk times exposure. Each item names the files to start from.

1. **Hand-emitted AEAD, SHA-512 and PQC leaves**: 8-block VAES + VPCLMULQDQ and 4-block AES-NI + PCLMULQDQ GCM, the fused AVX2 / AVX-512VL ChaCha20-Poly1305 leaf, the BMI2 + AVX SHA-512 leaf, and the scalar and AVX2 4-lane Keccak-f[1600], AVX2 ML-DSA / ML-KEM NTT and NTT-domain product leaves with their exact-range gates ([`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln)), stitched AESE / PMULL, fused NEON ChaCha20-Poly1305, SHA512H, SHA3 Keccak and NEON polynomial leaves ([`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)): constant-time behavior, the one-pass ChaCha20-Poly1305 opens on both targets and x86-64 GCM opens (decrypt, constant-time tag compare, output wipe on mismatch), counter and length overflow, tail handling, frame and register wiping, CPUID / OSXSAVE / XCR0 / `AT_HWCAP` dispatch and the `ALIEN_NO_HW_AEAD=1|2` / `ALIEN_NO_HW_SHA=1` / `ALIEN_NO_HW_PQC=1` fallbacks ([`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln)). Branch, address and register / frame-wipe invariants of the emitted bytes are machine-checked by `alien-ir-verify --ct-leaf`; review its leaf policy table and verdict-branch declassification ([`tools/ir_verify/xa_irv_ct_leaf.aln`](../tools/ir_verify/xa_irv_ct_leaf.aln)).
2. **P-256 signing and key derivation**: the precomputed comb tables and their exception-freedom argument, complete formulas, safegcd inversions, Montgomery scalar arithmetic and RFC 6979 nonce generation in [`lib/crypto_p256.aln`](../lib/crypto_p256.aln), and the delegation from [`lib/acr_tls_crypto.aln`](../lib/acr_tls_crypto.aln) (5-limb results and extra arguments travel through the GC-scanned thread-context value slots, which the CT verifier models).
3. **ML-KEM decapsulation and hybrids**: FO implicit rejection, 7.2 modulus check, `X25519MLKEM768` combiner and zero-share handling in TLS ([`lib/acr_tls_pqc.aln`](../lib/acr_tls_pqc.aln)) and QUIC ([`lib/acr_quic_crypto.aln`](../lib/acr_quic_crypto.aln)).
4. **ML-DSA signing side channels**: rejection loop, oblivious `ExpandS` / `SampleInBall` compaction, hint generation and the allocation-free `decompose-ct` ([`lib/crypto_mldsa.aln`](../lib/crypto_mldsa.aln), [`lib/crypto_mldsa_ntt.aln`](../lib/crypto_mldsa_ntt.aln)).
5. **TLS 1.3 state machine**: key schedule (SHA-256 and SHA-384), HelloRetryRequest, PSK binders and ticket cipher binding, KeyUpdate, record budgets, single-owner epochs, ML-DSA CertificateVerify, certificate path validation, SAN / NameConstraints ([`lib/acr_tls.aln`](../lib/acr_tls.aln), [`lib/acr_tls_msg.aln`](../lib/acr_tls_msg.aln), [`lib/acr_tls_psk.aln`](../lib/acr_tls_psk.aln), [`lib/acr_tls_asn1.aln`](../lib/acr_tls_asn1.aln)).
6. **QUIC packet protection**: header protection, packet number recovery, key update, Initial secrets and CRYPTO reassembly limits ([`lib/acr_quic.aln`](../lib/acr_quic.aln), [`lib/acr_quic_wire.aln`](../lib/acr_quic_wire.aln)).
7. **Parsers on hostile input**: DER / X.509 / PEM / SSH / JWKS bounds and canonicality, RSA verify padding checks, ML-DSA AlgorithmIdentifier strictness ([`lib/asn1.aln`](../lib/asn1.aln), [`lib/x509*.aln`](../lib/x509.aln), [`lib/webauth_jwks.aln`](../lib/webauth_jwks.aln)).
8. **Assurance-tool soundness**: false-PASS risks in the CT-taint verifier ([`tools/ir_verify/`](../tools/ir_verify/)) and semantic gaps between the `alien-lean` value model and the runtime ([`tools/lean/`](../tools/lean/), [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln)).
9. **Key lifecycle**: `SecretBuf` allocation, wipe and unmap, `rt_ffi_zeroize` surviving optimization, and residual GC copies ([`lib/crypto_secret.aln`](../lib/crypto_secret.aln), [`src/xa_air_rt_pal_ffi.aln`](../src/xa_air_rt_pal_ffi.aln)); CSPRNG plumbing ([`src/xa_air_rt_w1_sys.aln`](../src/xa_air_rt_w1_sys.aln)).
10. **CT paths outside every machine check**: the ML-KEM re-encryption step of decapsulation and the ML-DSA rejection-loop driver, the Poly1305 / ChaCha20-Poly1305 library wrappers (tail padding via concatenation), the portable runtime AEAD / SHA fallbacks, general-purpose register residue at leaf return, HPKE compositions, Argon2 and `wasm32` code generation. (The X25519 ladder, Ed25519 comb scan and struct point formulas, the ML-KEM decapsulation core over `DecapsKey`, the ML-DSA kernels over `SignState`, pure-Alien ChaCha20 / Poly1305 / GHASH and the P-256 core now pass CT-taint on both targets; the hand-emitted leaves are covered by `--ct-leaf`.)

## 10. Internal Red-Team Pass (v3.0)

Before publishing v3.0, the maintainers ran a mock external audit across every item of [Section 9](#9-priority-audit-focus-checklist), closed the remaining Lean extraction gaps (P-256 general Montgomery mul/sq, ML-KEM/ML-DSA full NTT round-trips, universal 128-bit GHASH Karatsuba equivalence, and direct TLS/QUIC guard extraction), added field-sensitive struct CT-taint and user-facing `--ct-check-all` diagnostics, added the hostile-input CVE red-team fuzzer (`adversarial_cve_suite.aln`, fixing IP-literal hostname handling in `lib/x509_ext.aln` and negative timestamps in `lib/x509_verify.aln`) and the repo-wide static crypto footgun linter (`crypto_footgun_audit.aln`), and re-verified all 73 strict checks. This is internal review by the project, **not** an independent third-party audit, and it does not replace one.

1. **Hand-emitted leaves.**
   - Checked: the `--ct-leaf` policy table ([`xa_irv_ct_leaf.aln`](../tools/ir_verify/xa_irv_ct_leaf.aln), `xcl-policy`) names every leaf symbol emitted by `src/xa_comp_aead_{x64,a64}.aln` plus the SHA-NI / SHA-2 leaf. The verdict-branch budget is one for each GCM and ChaCha20-Poly1305 open. The x86-64 NTT and NTT-domain product leaves have budgets of four and two for exact-range checks. The AArch64 polynomial leaves have no verdict branches.
   - Checked: `ALIEN_NO_HW_AEAD`, `ALIEN_NO_HW_SHA` and `ALIEN_NO_HW_PQC` are honored by the runtime and by both kits.
   - Fixed: the SHA-256, SHA-512 and AES-GCM rows of [Section 3](#3-primitive-inventory) still said "Not audited" after `--ct-leaf` landed.
   - Residual: general-purpose register residue at return is not checked.
2. **P-256.**
   - Checked: RFC 6979 `bits2octets` reduces the digest mod `n` before the HMAC-DRBG. The candidate loop is bounded at 64 tries and releases only an accept bit. `sign-finish` rejects `r = 0` or `s = 0` with a masked zero test and draws the next candidate. Verification range-checks `r` and `s` before it decodes the point. Uncompressed and compressed SEC1 coordinates are range-checked before the curve check.
   - Residual (cosmetic): the error strings keep the `x509_crypto:` prefix from before the split into `crypto_p256`.
3. **ML-KEM hybrids.**
   - Checked: QUIC (`quic-srv-kex` / `quic-cli-kex`) and TLS (`tls-shared-secret`) reject all-zero X25519 outputs with full-length constant-time compares, and the QUIC hybrid also requires a non-zero ML-KEM half. Share sizes are exact (1216 / 1120 / 32 bytes). A tampered ML-KEM ciphertext yields the FIPS 203 implicit-rejection secret, which then fails Finished.
   - Documented: QUIC derives the hybrid ML-KEM seed and X25519 scalar from one CSPRNG X25519 scalar with HKDF under distinct labels.
4. **ML-DSA signing.** Checked: the reductions, hints, `decompose-ct`, combined reject mask and both oblivious compactions pass CT-taint on both targets, and the ACVP-style suite covers 0 / 4 / 255 / 256-byte contexts. The high-part extraction, hints and reject mask also pass over a field-sensitive `SignState`. Residual: the rejection-loop driver itself is outside the verifier.
5. **TLS 1.3 state machine.**
   - Fixed: the TLS SHA-384 schedule now uses the hardware-dispatched `bytes-sha384` builtin, so the caveat that it used the portable core was stale and is removed.
   - New: `QuicTlsStateProofs` models the dual-hash widths, PSK suite binding, HelloRetryRequest transcript binding and hybrid share rules. It is a hand-written reference model, not an extraction.
6. **QUIC packet protection.**
   - Checked: reserved header bits are rejected after header protection is removed, and Key Update commits only after next-phase authentication. These are the `ku-unprotect-1rtt` / `on-1rtt-packet` paths in `QuicTlsStateProofs`.
   - Checked: QUIC reaches TLS parity for `TLS_AES_256_GCM_SHA384` and ML-DSA-44/65/87 in `t64` on x86-64 and AArch64.
7. **Hostile parsers.** Checked: the Wycheproof-derived corpus (946 assertions) and the ACVP-style PQC suite (271) pass at `-O1`, `-O2`, GC64K and AArch64. These are local generations in the upstream taxonomy, not the upstream JSON files.
8. **Assurance-tool soundness.**
   - Fixed: all 9 extracted bridge modules (`Field25519`, `Scalar25519`, `MlKemNtt`, `MlDsaNtt`, `P256`, `AesCt`, `Poly1305`, `ChaChaGhash`, and `TlsQuicKeySchedule`), the shared `AlienPrelude`, and their proof files are required files, verified in parallel with 6 live extraction drift checks and 5 negative hand-edit rejections; deleting or hand-editing any bridge fails the gate.
   - Checked: `diff_hpke_xwing.py` and `diff_gcm_siv_openssl.py` are part of the 6 required differential drivers.
9. **Key lifecycle.**
   - Fixed: the CSPRNG source audit in `csprng_secret_test.aln` read `rt_pal_getrandom` from `src/xa_air_rt_pal.aln` after the routine moved to `src/xa_air_rt_pal_lib.aln`, so the strict gate failed (1 of 132 checks). The test now reads the new file and passes 132/132.
   - Documented: `SecretBuf` vaults cover TLS ticket keys, tickets, handshake seeds and QUIC 1-RTT secrets, but live connection secrets are GC strings that are dropped, not wiped.
10. **CT paths outside every machine check.** Fixed: the list was stale (it still named the X25519 ladder, the Ed25519 comb scan and pure-Alien ChaCha20 / Poly1305 / GHASH, all now CT-taint audited). It is rewritten in [Section 9](#9-priority-audit-focus-checklist) to name only what remains.
