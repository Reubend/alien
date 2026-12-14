# Alien Cryptography: Architecture, Assurance & Security Disclaimers

Alien ships a self-contained, zero-dependency cryptography stack written directly in Alien, paired with constant-time hardware-dispatched runtime leaves for AEAD, hashing, Keccak, NTT/PQMul, ECC, and non-moving `SecretSlot` key storage. This page explains the architecture, misuse-resistant APIs, formal and constant-time assurance, **explicit security disclaimers and limitations**, the `make verify-crypto` gate, and pinned benchmark results.

> **Related docs:** [README](../README.md) · [Security Showcase](SECURITY-SHOWCASE.md) · [External Audit Scope](CRYPTO-AUDIT-SCOPE.md) · [Verification & Security](verification-and-security.md) · [Multi-Target & FFI v2](MULTI-TARGET.md) · [ACR Runtime](ACR.md) · [API Reference](api-reference.md) · [Opt-in `lib/` Catalog](../lib/README.md)

## Table of Contents

1. [Overview: Why Alien Uses Pure Zero-Dependency Cryptography](#1-overview-why-alien-uses-pure-zero-dependency-cryptography)
2. [What Alien Crypto Does Well](#2-what-alien-crypto-does-well)
3. [Primitive-by-Primitive Assurance Matrix](#3-primitive-by-primitive-assurance-matrix)
4. [Important Security Disclaimers & Current Limitations](#4-important-security-disclaimers--current-limitations)
5. [Quickstart Examples & Verification Commands](#5-quickstart-examples--verification-commands)
6. [The `make verify-crypto` Gate](#6-the-make-verify-crypto-gate)
7. [Performance Snapshot](#7-performance-snapshot)
8. [Zero-Copy C-ABI Static Library (`lib/crypto_cabi.aln`)](#8-zero-copy-c-abi-static-library-libcrypto_cabialn)

Auditors: the self-contained external audit scoping package (primitive inventory, threat model, reproduction commands, and priority checklist) is [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md).

---

## 1. Overview: Why Alien Uses Pure Zero-Dependency Cryptography

Alien's core design invariant is **zero external dependencies** across compilation, linking, and runtime execution:

- **Zero OpenSSL / BoringSSL across all 10 targets:** Static Linux ELF64 binaries (`x86-64-linux`, `aarch64-linux`) are completely libc-free. Library and archive targets (Linux `--lib`, Apple Mach-O, Android NDK, Windows COFF64, `wasm32`) link only the platform system library, never an external crypto library. Zero crypto symbols are linked into a hello-world ELF (`HELLO_WORLD_CRYPTO_SYMS=0`).
- **Static `--caps none --strict-types` isolation:** **34** pure cryptographic and parser modules compile under `--caps none --strict-types` (including `crypto*`, ML-KEM, ML-DSA, SLH-DSA, HPKE, `crypto_safe`, `asn1`, `x509*`, `pem`, `noise`, `age`, `argon2`, `bech32`, and `webauth*`). The compiler statically proves they perform zero filesystem, network, process-exec, or FFI I/O.
- **Hardware-accelerated runtime primitives (`--ct-leaf` audited):**
  - [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln): x86-64 leaves for AES-128/256-GCM (VAES+VPCLMULQDQ / AES-NI+PCLMULQDQ), AVX2 ChaCha20-Poly1305, SHA-512, Keccak 1x/4x, AVX2 NTT/PQMul, BMI2+ADX/AVX2 Curve25519/Ed25519 and P-256 (`rt_p256_dbl_hw`, `rt_p256_madd_hw`, `rt_fe25519_ed_dbl_hw`, `rt_fe25519_ed_add_hw`, `rt_ecc_lookup_hw` with 64-table P-256 comb & Co-Z Straus), and `bytes-modexp-ct` Montgomery modexp leaves.
  - [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln): AVX-512 leaves `rt_aead_aes256_gcm_siv_hw` (16-block ZMM VAES + VPCLMULQDQ Montgomery POLYVAL), `rt_sha512_blocks_avx512` (4-word AVX-512VL schedule + 5-cycle rounds), and `rt_aead_chacha20_avx512` (16-block ZMM ChaCha20 + 8-way ZMM Poly1305).
  - [`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln): AArch64 Linux/Android `AT_HWCAP`-gated leaves for AESE/AESMC + PMULL/PMULL2 AES-GCM, NEON ChaCha20-Poly1305, ARMv8 SHA-1/SHA-2/SHA-512, FEAT_SHA3 Keccak, and NEON polynomial kernels.
  - Portable Alien-S data-runtime shards: [`xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln), [`xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln) (`bytes-aes256-gcm-siv-{seal,open}`, `secret-slot-*` builtins with lazily mapped sharded expanded AES-GCM/TLS 1.3 key cache, and compiled P-256 comb), and [`xa_air_rt_w1_data_blake2b.aln`](../src/xa_air_rt_w1_data_blake2b.aln) (`bytes-blake2b`).
  - Additional portable CT shards: [`xa_air_rt_w1_data_sha1.aln`](../src/xa_air_rt_w1_data_sha1.aln) (`bytes-sha1`/`bytes-hmac-sha1`), [`xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln) (reusable keyed `bytes-hmac-sha256-{init,mac}` and zero-allocation QUIC v1 1-RTT packet protection `secret-slot-quic-1rtt-{seal,open}-into`), and [`xa_air_rt_w1_data_modexp.aln`](../src/xa_air_rt_w1_data_modexp.aln) (`bytes-modexp-ct`).
- **Direct Lean 4 formal verifiability:** Pure immutable cryptographic cores map directly to Lean 4.36.0 via `alien-lean` extraction and reference models without modeling C pointer aliasing or undefined behavior.

---

## 2. What Alien Crypto Does Well

### Strict Canonical RFC Enforcement

Alien's cryptographic primitives fail closed on non-canonical encodings, malformed inputs, and malleable signatures:

- **X25519 (RFC 7748):** Applies RFC 7748 scalar clamping, masks bit 255 on u-coordinate decode, and rejects all-zero low-order shared secrets in constant time (`lib/crypto.aln`).
- **Ed25519 (RFC 8032):** Enforces canonical `0 <= S < L`, canonical `y < p` decoding, rejection of non-zero sign bits when `x = 0`, and `[8]P = O` small-order torsion rejection on both `R` and `A`. Opaque `ed25519-expand-key` derives the public key internally from the seed, preventing double-public-key nonce reuse bugs.
- **ChaCha20 & AEAD (RFC 8439 / SP 800-38D / RFC 8452):** Enforces 32-bit block counter bounds, verifies 16-byte authentication tags in constant time before releasing plaintext (wiping one-pass hardware output buffers on mismatch), and provides nonce-misuse-resistant RFC 8452 `AES-256-GCM-SIV`.
- **Complete NIST Post-Quantum Triad (FIPS 202 / 203 / 204 / 205) & RFC 9180 HPKE:**
  - **SHA-3 & SHAKE (FIPS 202)** ([`lib/crypto_sha3.aln`](../lib/crypto_sha3.aln)): Constant-time Keccak-f[1600] builtins plus 4-lane AVX2 `bytes-keccak-xof4x`.
  - **ML-KEM-768 & ML-KEM-1024 (FIPS 203)** ([`lib/crypto_mlkem.aln`](../lib/crypto_mlkem.aln), [`lib/crypto_mlkem_ntt.aln`](../lib/crypto_mlkem_ntt.aln)): Enforces FIPS 203 7.2 modulus checks (`coeff < 3329`), division-free Barrett `Compress_d`, constant-time FO implicit rejection, expanded keys (`mlkem768-expand-{ek,dk}`), and TLS `X25519MLKEM768` (`0x11EC`).
  - **ML-DSA-44 / 65 / 87 (FIPS 204)** ([`lib/crypto_mldsa.aln`](../lib/crypto_mldsa.aln), [`lib/crypto_mldsa_ntt.aln`](../lib/crypto_mldsa_ntt.aln)): Hedged/deterministic signing with oblivious `O(n log n)` `ExpandS`/`SampleInBall` compaction, combined 4-bound rejection mask, AVX2 NTT/PQMul builtins, strict context-length (`<= 255`) and hint checks, and expanded keys (`mldsa-expand-{sk,pk}`).
  - **SLH-DSA (FIPS 205)** ([`lib/crypto_slhdsa.aln`](../lib/crypto_slhdsa.aln), [`lib/crypto_slhdsa_hash.aln`](../lib/crypto_slhdsa_hash.aln), [`lib/crypto_slhdsa_internal.aln`](../lib/crypto_slhdsa_internal.aln), opt-in [`lib/crypto_slhdsa_secret.aln`](../lib/crypto_slhdsa_secret.aln)): All 12 standardized `SHA2`/`SHAKE` `{128,192,256}{s,f}` sets, Pure + Pre-Hash `HashSLH-DSA`, 4-lane AVX2 Keccak (`PRF4`/`F4`/`H4`), 344/344 OpenSSL 3.5.9 diff checks, 18 KATs, 20/20 CT-taint checks, and 20 Lean 4 proofs.
  - **HPKE + X-Wing (RFC 9180 / `0x647A`)** ([`lib/crypto_hpke.aln`](../lib/crypto_hpke.aln)): `DHKEM(X25519, HKDF-SHA256)` and `MLKEM768-X25519` across all 4 HPKE modes with AES-128-GCM, AES-256-GCM, and ChaCha20-Poly1305.
- **TLS 1.3 (RFC 8446) & QUIC v1 (RFC 9000/9001 subset):**
  - Supports `TLS_AES_128_GCM_SHA256`, `TLS_AES_256_GCM_SHA384`, and `TLS_CHACHA20_POLY1305_SHA256`, default `X25519MLKEM768` (`0x11EC`), ML-DSA-44/65/87 certificates (`0x0904`-`0x0906`), ALPN, mTLS, opt-in PSK session tickets, RFC 6125 mandatory SAN/IP validation (no CN fallback), single-owner socket epochs (`rt_acr_tcp_owner_cas`), conservative record budgets (`2^23` AES-GCM / `2^36` ChaCha20), and `SecretSlot` live traffic keys with abort/EOF wipes.
- **Strict Codecs (RFC 4648):** Hex, Base64, Base64url, and unpadded Base64url decoders reject odd lengths, invalid characters, bad padding, and non-canonical trailing bits.

### Branch-Free, Table-Free Masked Core Paths

- **X25519 & Ed25519:** Fixed 255-step Montgomery ladder (`fp-select`), masked fixed-base comb scans, BMI2+ADX hardware field leaves (`rt_fe25519_ed_{dbl,add}_hw`, `rt_ecc_lookup_hw`), and CT fixed-limb `mod L` scalar reduction (`lib/crypto_scalar25519.aln`).
- **ECDSA P-256:** 64-table fixed-base comb with masked full-table scans, BMI2+ADX hardware leaves (`rt_p256_{dbl,madd}_hw`), Co-Z Straus verification, constant-time SafeGCD inversions, and fixed-limb Montgomery `mod p` / `mod n` arithmetic (`lib/crypto_p256.aln`).
- **Symmetric & MAC primitives:** Table-free Boyar-Peralta bitsliced AES (`lib/crypto_aes_ct.aln`), ARX ChaCha20, branch-free 5x26-bit Poly1305, Karatsuba GHASH, and full-length constant-time comparisons (`ct-eq`, `bytes-ct-eq`, `secret-slot-ct-eq`, `secret-ct-eq`).

### Misuse-Resistant by Construction (`crypto_safe`)

Most real-world AEAD and signature compromises are API misuse rather than broken math. [`lib/crypto_safe.aln`](../lib/crypto_safe.aln) (`--caps none --strict-types`) turns those mistakes into compile-time errors:

- **Nonce reuse is a compile-time uniqueness error:** `AeadStream` and `AeadOpenStream` are affine unique `!record` handles backed by `SecretSlot` and wiped on close/final. `aead-stream-seal!` consumes the handle and returns the advanced state; sealing twice with the same handle is rejected at compile time (even under `--no-typecheck`).
  - Nonces are derived internally (`IV XOR (0^3 || final || BE64(counter))`), never caller-supplied.
  - Keys and IVs are HKDF-derived per direction (`'client` vs `'server`) and caller context, preventing reflection.
  - Senders fail closed at per-key limits (`2^24` messages / `2^38` bytes for AES-256-GCM; `2^48` for ChaCha20-Poly1305); receivers verify before releasing plaintext and close on first tamper/replay/truncation.
- **Stateless nonce misuse is survivable:** `aes256-gcm-siv-seal` / `aes256-gcm-siv-open` implement RFC 8452 AES-256-GCM-SIV (backed by hardware `bytes-aes256-gcm-siv-{seal,open}` with pure bitsliced fallback). Repeated nonces reveal only `(aad, plaintext)` equality.
- **Key confusion is a compile-time type error:** Nominal key types (`Aead256Key`, `Aead256SlotKey`, `GcmSiv256Key`, `GcmSiv256SlotKey`, `Ed25519SignKey`/`VerifyKey`, `MlDsa65SignKey`/`VerifyKey`, `HybridKemSecretKey`/`PublicKey`) validate lengths and key well-formedness on construction, never export raw secret bytes, compare via `key-ct-eq`, and derive subkeys via domain-separated `derive-subkey`.

```lisp
(import crypto_safe :as cs)
(import result :as res)

;; Seal one message client -> server and open it on the server side.
(def main () -> str
  (match (cs/aead256-key "0123456789abcdef0123456789abcdef")
    ((res/Err e) e)
    ((res/Ok key)
     (let* (((tx cs/AeadStream) (cs/aead-stream-new key 'chacha20-poly1305 'client "transcript"))
            ((tx cs/AeadStream) (cs/aead-stream-seal! tx "hdr" "hello"))
            ((rx cs/AeadOpenStream) (cs/aead-open-stream-new key 'chacha20-poly1305 'server "transcript")))
       (match (cs/aead-stream-out tx)
         ((res/Err e) e)
         ((res/Ok ct)
          (let (((rx cs/AeadOpenStream) (cs/aead-stream-open! rx "hdr" ct)))
            (match (cs/aead-open-stream-out rx)
              ((res/Ok pt) pt)
              ((res/Err e) e)))))))))
```

```lisp
(import crypto_safe :as cs)
(import result :as res)

;; Stateless at-rest encryption: a repeated nonce cannot leak the key stream.
(def main () -> str
  (match (cs/gcm-siv256-key "0123456789abcdef0123456789abcdef")
    ((res/Err e) e)
    ((res/Ok key)
     (match (cs/aes256-gcm-siv-seal key "fixed-nonce!" "file.txt" "attack at dawn")
       ((res/Err e) e)
       ((res/Ok ct)
        (match (cs/aes256-gcm-siv-open key "fixed-nonce!" "file.txt" ct)
          ((res/Ok pt) pt)
          ((res/Err e) e)))))))
```

Run either with `build/alien --strict-types --caps none --lib-dir lib --file <file> --run main`. Verified by [`tests/crypto/crypto_safe_test.aln`](../tests/crypto/crypto_safe_test.aln), [`tests/crypto/crypto_safe_static_test.aln`](../tests/crypto/crypto_safe_static_test.aln) (12 compile-time misuse rejections + CT audit), and [`tests/crypto/diff_gcm_siv_openssl.py`](../tests/crypto/diff_gcm_siv_openssl.py) (840 OpenSSL 3.5.9 checks).

### Formal Verification, Differential Fuzzing & CT-Taint Suite (Shipped on `main`)

Alien's cryptography assurance is continuously enforced by [`make verify-crypto`](#6-the-make-verify-crypto-gate):

- **Lean 4.36.0 kernel-checked proofs (`AlienPrelude.lean` + `31` crypto files = `32` files / `1,440` public theorems):** All pass `run_verify.aln --verify-acr-file` with `0 sorry`, `0 axiom`, `0 opaque`, `0 native_decide`, `Init`/`Std` only, `-DwarningAsError=true`, and 100% `#print axioms` auditing. See the [proof inventory](CRYPTO-AUDIT-SCOPE.md#4-lean-4-proof-inventory-extraction-vs-reference-model) for exact per-file details:
  - **11 zero-drift `alien-lean` extracted proof pairs:** `Field25519ExtractedProof.lean` (72), `Scalar25519ExtractedProof.lean` (23), `P256ExtractedProof.lean` (53 incl. SafeGCD `divsteps_26_invariants`), `MlKemNttExtractedProof.lean` (57), `MlDsaNttExtractedProof.lean` (87), `AesCtExtractedProof.lean` (67), `Poly1305ExtractedProof.lean` (37), `ChaChaGhashExtractedProof.lean` (55), `TlsQuicKeyScheduleExtractedProof.lean` (33), `TlsSansIoExtractedProof.lean` (32), and `NoiseExtractedProof.lean` (28).
  - **9 reference-model proof files:** `Field25519Proofs.lean` (132), `Ed25519Proofs.lean` (71), `Poly1305Proofs.lean` (75), `ChaChaGhashAesProofs.lean` (196), `MlKemProofs.lean` (123), `MlDsaProofs.lean` (17), `SlhDsaProofs.lean` (20, FIPS 205), `TlsAndAsn1Proofs.lean` (70), and `QuicTlsStateProofs.lean` (91).
- **86,781+ live OpenSSL 3.5.9 / reference-oracle differential checks (`0 mismatches`):**
  - Classical + runtime AEAD (`diff_openssl_fuzz.py`, 41,484), SHA-3 / ML-KEM / hybrids (`diff_pqc_openssl.py`, 42,452), ML-DSA (`diff_mldsa_openssl.py`, 1,080), **FIPS 205 SLH-DSA** (`diff_slhdsa_openssl.py`, 344/344 across all 12 sets), JWKS/JWS (`diff_webauth_jwks_openssl.py`, 96), HPKE/X-Wing (`diff_hpke_xwing.py`, 485), and RFC 8452 AES-256-GCM-SIV (`diff_gcm_siv_openssl.py`, 840).
  - Additional live OpenSSL checks: 1,289-length HW AEAD v2 sweep (`hw_aead_v2_driver.aln`), ML-DSA X.509 interop (`pqc_x509_ssh_test.aln`), **7/7** live OpenSSL 3.5.9 `libssl` TLS 1.3 sans-I/O interop cases (`tls_sansio_openssl_test.aln`), and live OpenSSL TLS 1.3 / QUIC handshakes.
- **Two-level CT-taint verifier (`alien-ir-verify --ct-check`):** **2,739** checks in [`tests/crypto/ct_taint_test.aln`](../tests/crypto/ct_taint_test.aln) (including Noise rev 34 AESGCM, QUIC sans-I/O, SHA-512/SHA-384, variable-shift taint, cross-label GPR equality tracking, `secret-slot-aead-{seal,open}-into` / `secret-slot-quic-1rtt-{seal,open}-into` / `bytes-aes256-gcm-siv` / `bytes-modexp-ct` / keyed HMAC summaries, and all 10 borrowed-buffer `rt_zc_*` / `rt_w1d_aead_tag_eq` / `rt_zc_zero_bytes` runtime kernels plus boxed `rt_ffi_zc_*` wrappers under `--ct-rt`, zero pinned findings) plus **20/20** SLH-DSA checks in [`tests/crypto/slhdsa_ct_taint_test.aln`](../tests/crypto/slhdsa_ct_taint_test.aln) across x86-64 and AArch64 at `-O1` and `-O2`.
- **Machine-code leaf auditor (`alien-ir-verify --ct-leaf`):** **307** end-to-end checks in [`tests/crypto/ct_leaf_audit_test.aln`](../tests/crypto/ct_leaf_audit_test.aln) covering every x86-64 and AArch64 hardware crypto leaf plus all 24 C-ABI zero-copy entry/fast/slow shims (`alien_*`, `xa_lf_fast_alien_*`, `xa_lf_slow_alien_*`) and AArch64 TC trampoline helpers across `--lib-tc=gs`, `--lib-tc=r15`, and `aarch64-linux` directly from `-g` ELF bytes, plus 96/96 decoder/taint unit tests.
- **Zero-residue `SecretSlot` verification:** [`tests/crypto/secret_slot_residue_test.aln`](../tests/crypto/secret_slot_residue_test.aln) scans live `/proc/self/mem` to confirm zero traffic-key residue on the GC heap and scrubbed slots after wipe.
- **Hostile CVE fuzzing & repo footgun linting:** [`tests/crypto/adversarial_cve_suite.aln`](../tests/crypto/adversarial_cve_suite.aln) (190 CVE checks + 2,800 fuzz mutations), [`tests/crypto/crypto_footgun_audit.aln`](../tests/crypto/crypto_footgun_audit.aln) (34 `--caps none` modules + `HELLO_WORLD_CRYPTO_SYMS=0`), AArch64 SIMD parity (`a64_simd_crypto_test.aln`), Wasm32 parity (`wasm32_crypto_test.aln`, 21 transcript pins + HS256 tree-shaking budget), Wycheproof/ACVP-style suites, and `dudect` timing harnesses.

---

## 3. Primitive-by-Primitive Assurance Matrix

Each entry reflects the live state of the repository, distinguishing constant-time paths from public-input verifiers:

- **SHA-256 / HMAC-SHA256 / keyed HMAC-SHA256:**
  - **Standard:** FIPS 180-4 / RFC 2104 / RFC 4231
  - **Modules:** `sha256`, `hmac-sha256` ([`src/xa_air_rt_w1_data_str.aln`](../src/xa_air_rt_w1_data_str.aln)), `bytes-hmac-sha256-{init,mac}` ([`src/xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln)), [`lib/crypto.aln`](../lib/crypto.aln), [`lib/crypto_hash.aln`](../lib/crypto_hash.aln)
  - **CT & Verification:** Data-independent compression (x86-64 SHA-NI + ARMv8 SHA-2 `--ct-leaf` audited + scalar fallback); pair with `ct-eq` / `bytes-ct-eq`; OpenSSL diff + HW parity tests.
- **SHA-512 / SHA-384 / HMAC-SHA512:**
  - **Standard:** FIPS 180-4 / RFC 4231
  - **Modules:** `bytes-sha512` / `bytes-sha384` ([`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln), [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), [`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)), [`lib/crypto.aln`](../lib/crypto.aln)
  - **CT & Verification:** 4-word AVX-512VL leaf (`rt_sha512_blocks_avx512`), BMI2+AVX fallback, ARMv8.2 SHA512H, and portable fallback (`ALIEN_NO_HW_SHA=1`); `--ct-leaf` audited; 4,101-length HW/portable parity + OpenSSL diff.
- **SHA-3 / SHAKE (FIPS 202):**
  - **Modules:** [`lib/crypto_sha3.aln`](../lib/crypto_sha3.aln), Keccak 1x/4x builtins ([`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln))
  - **CT & Verification:** Branch-free Keccak-f[1600] + 4-lane AVX2 `bytes-keccak-xof4x` (`--ct-leaf` audited); 42,452-check OpenSSL rate-boundary sweep.
- **BLAKE2b / Argon2d,i,id / Bech32(m):**
  - **Standard:** RFC 7693 / RFC 9106 / BIP-173,350
  - **Modules:** `bytes-blake2b` ([`src/xa_air_rt_w1_data_blake2b.aln`](../src/xa_air_rt_w1_data_blake2b.aln)), [`lib/argon2.aln`](../lib/argon2.aln), [`lib/bech32.aln`](../lib/bech32.aln)
  - **CT & Verification:** Native CT 64-bit BLAKE2b with scrubbed scratch; Argon2i/Argon2id pass-0 data-independent indexing (Argon2d data-dependent by spec); uniform CT Bech32 scanning; 8,000+ hostile fuzz tests.
- **SHA-1 / HMAC-SHA1 *(legacy/compat only)*:**
  - **Standard:** FIPS 180-4 / RFC 2104 / RFC 9155
  - **Modules:** `bytes-sha1` / `bytes-hmac-sha1` ([`src/xa_air_rt_w1_data_sha1.aln`](../src/xa_air_rt_w1_data_sha1.aln)), [`lib/crypto_hash.aln`](../lib/crypto_hash.aln)
  - **CT & Verification:** x86-64 SHA-NI + AArch64 ARMv8 SHA-1 leaves (`--ct-leaf` audited) + scalar fallback. Collision-broken; use only for legacy protocols (Git/WebSocket/TOTP).
- **HKDF-SHA256 / PBKDF2-HMAC-SHA256 / `bytes-modexp-ct`:**
  - **Standard:** RFC 5869 / RFC 8018 / CT Montgomery modexp
  - **Modules:** [`lib/crypto.aln`](../lib/crypto.aln), [`src/xa_air_rt_w1_data_modexp.aln`](../src/xa_air_rt_w1_data_modexp.aln)
  - **CT & Verification:** Constant-time for fixed lengths/parameters; `bytes-modexp-ct` uses 4-bit fixed window + masked linear gather + BMI2/ADX/AVX2 leaves (`--ct-leaf` audited) and `store-rel + fence` scratch wipe.
- **ChaCha20 & ChaCha20-Poly1305 (RFC 8439):**
  - **Modules:** [`lib/crypto.aln`](../lib/crypto.aln), [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), [`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)
  - **CT & Verification:** 16-block ZMM ChaCha20 + 8-way ZMM Poly1305 (`rt_aead_chacha20_avx512`), AVX2, NEON, and portable paths; `--ct-leaf` + `--ct-check` audited; Lean 4 extracted `Poly1305ExtractedProof` (37) + `ChaChaGhashExtractedProof` (55) + reference models.
- **AES-128/256 Bitsliced & AES-128/256-GCM (FIPS 197 / SP 800-38D):**
  - **Modules:** [`lib/crypto_aes_ct.aln`](../lib/crypto_aes_ct.aln), [`src/xa_air_rt_w1_data_aead.aln`](../src/xa_air_rt_w1_data_aead.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), [`src/xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)
  - **CT & Verification:** Table-free Boyar-Peralta bitsliced AES (`AesCtExtractedProof`, 67 thms, `--ct-check` audited); VAES+VPCLMULQDQ, AES-NI+PCLMULQDQ, AArch64 AESE+PMULL leaves (`--ct-leaf` audited) with one-pass wipe on tag mismatch and arbitrary-IV `-iv` builtins.
- **AES-256-GCM-SIV & `crypto_safe` Streams (RFC 8452):**
  - **Modules:** [`src/xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln), [`src/xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln), [`lib/crypto_safe.aln`](../lib/crypto_safe.aln)
  - **CT & Verification:** 16-block ZMM VAES + VPCLMULQDQ Montgomery POLYVAL leaf (`rt_aead_aes256_gcm_siv_hw`, `--ct-leaf` audited) + CT pure fallback (`--ct-check` audited); `SecretSlot`-backed affine streams; 840 OpenSSL diff checks + 12 compile-time misuse rejections.
- **X25519 & Ed25519 (RFC 7748 / RFC 8032):**
  - **Modules:** [`lib/crypto.aln`](../lib/crypto.aln), [`lib/crypto_field25519.aln`](../lib/crypto_field25519.aln), [`lib/crypto_scalar25519.aln`](../lib/crypto_scalar25519.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln)
  - **CT & Verification:** Masked ladder & comb + BMI2/ADX hardware leaves (`rt_fe25519_ed_{dbl,add}_hw`, `rt_ecc_lookup_hw`, `--ct-leaf` audited); `--ct-check` audited; Lean 4 `Field25519ExtractedProof` (72) + `Scalar25519ExtractedProof` (23) + reference models. Public verify is vartime.
- **ECDSA P-256 (FIPS 186-4 / RFC 6979):**
  - **Modules:** [`lib/crypto_p256.aln`](../lib/crypto_p256.aln), [`lib/x509_crypto.aln`](../lib/x509_crypto.aln), [`lib/acr_tls_crypto.aln`](../lib/acr_tls_crypto.aln), [`src/xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln)
  - **CT & Verification:** Constant-time signing & keygen (64-table masked comb, SafeGCD inversions, BMI2+ADX `rt_p256_{dbl,madd}_hw`, `--ct-check` + `--ct-leaf` audited); Co-Z Straus vartime verify on public inputs; Lean 4 `P256ExtractedProof` (53 thms incl. SafeGCD `divsteps_26_invariants`).
- **ML-KEM-768/1024 (FIPS 203) & ML-DSA-44/65/87 (FIPS 204):**
  - **Modules:** [`lib/crypto_mlkem*.aln`](../lib/crypto_mlkem.aln), [`lib/crypto_mldsa*.aln`](../lib/crypto_mldsa.aln)
  - **CT & Verification:** Constant-time NTT/PQMul, Barrett `Compress_d`, FO implicit rejection, oblivious `ExpandS`/`SampleInBall`, combined reject mask (`--ct-check` + `--ct-leaf` audited); Lean 4 extracted NTT round-trips + 43,532 OpenSSL diff checks.
- **SLH-DSA (FIPS 205, all 12 SHA2/SHAKE `{128,192,256}{s,f}` sets):**
  - **Modules:** [`lib/crypto_slhdsa.aln`](../lib/crypto_slhdsa.aln), [`lib/crypto_slhdsa_hash.aln`](../lib/crypto_slhdsa_hash.aln), [`lib/crypto_slhdsa_internal.aln`](../lib/crypto_slhdsa_internal.aln), opt-in [`lib/crypto_slhdsa_secret.aln`](../lib/crypto_slhdsa_secret.aln)
  - **CT & Verification:** Pure + Pre-Hash `HashSLH-DSA`, 4-lane AVX2 Keccak (`PRF4`/`F4`/`H4`), 344/344 bit-exact OpenSSL 3.5.9 diff checks, 18 offline KATs, 20/20 CT-taint checks across x86-64 & AArch64, and 20 Lean 4 proofs (`SlhDsaProofs.lean`).
- **HPKE + X-Wing (`0x647A`), Noise, `age`, X.509 / ML-DSA X.509, JWT/JWKS, RSA Verify:**
  - **Modules:** [`lib/crypto_hpke.aln`](../lib/crypto_hpke.aln), [`lib/noise.aln`](../lib/noise.aln), [`lib/age.aln`](../lib/age.aln), [`lib/x509*.aln`](../lib/x509.aln), [`lib/webauth*.aln`](../lib/webauth.aln)
  - **CT & Verification:** `--caps none` isolation, canonical DER/PEM/JWKS checks, Bleichenbacher-safe RSA public verify, OpenSSL differential + hostile CVE fuzz suites.
- **TLS 1.3, gRPC-TLS & QUIC v1:**
  - **Modules:** [`lib/acr_tls*.aln`](../lib/acr_tls.aln), [`lib/acr_grpc_tls.aln`](../lib/acr_grpc_tls.aln), [`lib/acr_quic*.aln`](../lib/acr_quic.aln)
  - **CT & Verification:** Default `X25519MLKEM768`, ML-DSA certs, single-owner epochs, `SecretSlot` live traffic keys with abort/EOF wipes, Lean 4 `TlsQuicKeyScheduleExtractedProof` (33) + `TlsAndAsn1Proofs` (70) + `QuicTlsStateProofs` (91), live OpenSSL interop on x86-64 & AArch64.
- **OS CSPRNG, `SecretSlot` & `SecretBuf`:**
  - **Modules:** `sys-random-bytes` ([`src/xa_air_rt_w1_sys.aln`](../src/xa_air_rt_w1_sys.aln)), `secret-slot-*` builtins ([`src/xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln) and [`src/xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln)), [`lib/crypto_secret.aln`](../lib/crypto_secret.aln)
  - **CT & Verification:** Native `getrandom`/`arc4random_buf`/`BCryptGenRandom` with zero userspace pool; non-moving `MADV_DONTDUMP` + `MADV_WIPEONFORK` storage with DSE-immune `store-rel + fence` wipes; live `/proc/self/mem` zero-residue test (`secret_slot_residue_test.aln`).

---

## 4. Important Security Disclaimers & Current Limitations

Please read these disclaimers carefully before using Alien's built-in cryptography in security-critical deployments:

### 1. No Independent External Cryptographic Audit Yet

The scoping package prepared for an independent firm is [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md); no external audit has been performed or commissioned yet. Alien's cryptography stack undergoes Lean 4 formal verification, OpenSSL 3.5.9 differential fuzzing, two-level CT-taint checking, machine-code leaf auditing, and multi-model adversarial review, but internal verification does **not** replace an independent third-party cryptographic audit.

### 2. Not FIPS 140-3 or Common Criteria Validated

Alien's built-in primitives are **not** FIPS 140-3, FIPS 140-2, or Common Criteria validated. Do not claim regulatory FIPS compliance using Alien's built-in cryptography.

### 3. Known Side-Channel Gaps (Explicitly Tracked & Actively Being Closed)

- **Hand-emitted assembly leaves and C-ABI shims sit outside MIR CT-taint:** Machine-code leaves in `src/xa_comp_aead_{x64,simd_x64,a64}.aln` and the C-ABI entry/fast/slow shims (`alien_*`, `xa_lf_fast_alien_*`, `xa_lf_slow_alien_*`) never pass through MIR, so [`alien-ir-verify --ct-leaf`](#machine-code-leaf-audit---ct-leaf) audits their emitted ELF bytes directly (`307` checks across x86-64 `--lib-tc=gs`/`r15` + AArch64). General-purpose register residue (outside ECC leaves and AArch64 `x30`/ECB key regs) and per-instruction latency beyond divides/bit-scans are not modeled.
- **Unreached high-level drivers:** `alien-ir-verify --ct-check` has zero pinned findings (`2,739` + `20` checks), including field-sensitive struct slots (`EdPoint`, `DecapsKey`, `SignState`), packed-vector metadata separation (`i64-vec`, `i32-vec`, `u8-vec`), and borrowed-buffer zero-copy runtime kernels (`rt_zc_*`, `rt_w1d_aead_tag_eq`, `rt_zc_zero_bytes` via `--ct-rt`). The ML-KEM re-encryption step inside decapsulation, the ML-DSA rejection-loop driver, and `wasm32` code generation are not covered by CT-taint and rest on construction, review, and differential/`dudect` testing. In `secret-slot-quic-1rtt-open-into`, unmasked packet-number length (`1..4` bytes) and `full_pn >= 2^62` range rejection follow standard QUIC stack branching behavior before AEAD open.
- **Heap-metadata integrity boundary:** Level B MIR CT-taint assumes runtime heap-metadata integrity: object headers, slab refcount words, and slab freeze-memo words (the words the x86-64 leaf `rt_x64_wr_slow` reads) are written only by the runtime. A store past the end of an object that lands on a neighbour's metadata is outside the checker: heap-store bounds are a property of compiler-generated bounds checks, not something `--ct-check` verifies on MIR supplied with `--air-file`. Level B is stricter than the `meta0` summary of `rt_w1d_vec_writable` used at Level A and on AArch64, which trusts headers outright: it rejects unattributed object pointers and secret headers, requires an unmodified (clean-header) metadata word for runtime containers (`str`/`i64vec`/`sbuf`), and permits a visibly rewritten header only when field tracking proves `fld[0]` is a public header with bit 2 clear (so slab refcount and freeze-memo reads at `[r10-8]` and `[r10+([r10]>>8)]` are never reached).
- **`dudect` is statistical sampling, not proof:** Timing rows in `ct_dudect_harness.aln` and `ct_dudect_linked.aln` are informational; only the intentional non-CT positive control gates CI.
- **TLS / QUIC scope:** TLS 1.3 has no 0-RTT and does not negotiate composite certificates; QUIC is a subset implementation.
- **Direct Lean extraction covers algebraic and key-schedule cores, not the entire compiler/runtime:** **11** bridge modules are directly extracted via `alien-lean` with zero-drift checks, while higher-level protocol and SLH-DSA proofs model the shipped algorithms in Lean.

### 4. Garbage-Collected Memory & Secret Zeroization

Alien strings (`str`) are immutable and managed by Alien's two-generation copying GC, so raw `str` keys cannot be deterministically wiped. Alien provides two non-moving, wipeable storage mechanisms off the GC heap:

- **`SecretSlot` runtime slab (zero `!ffi`, [`src/xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln), [`src/xa_air_rt_w1_data_hmac.aln`](../src/xa_air_rt_w1_data_hmac.aln)):**
  - A `4,096 x 128 B` (`512 KiB`) non-moving slab plus a lazily mapped 16-shard `256 x 2,048 B` (`512 KiB`, demand-paged) expanded AES-GCM, TLS 1.3, and QUIC 1-RTT key/GHASH/ECB cache, both mapped with `MADV_DONTDUMP` + `MADV_WIPEONFORK` and accessed through the `secret-slot-*` builtins (including zero-allocation FBIP `!u8-vec` `secret-slot-aead-{seal,open}-into` and `secret-slot-quic-1rtt-{seal,open}-into`) using opaque generation-checked fixnum handles, per-slot seqlocks and per-entry locks, and DSE-immune `store-rel + fence` wipes.
  - Integrated directly into [`lib/crypto_safe.aln`](../lib/crypto_safe.aln) (`Aead256SlotKey`, `GcmSiv256SlotKey`, `SecretSlot`-backed affine `AeadStream`/`AeadOpenStream` wiped on close/final), live TLS 1.3 ([`lib/acr_tls_pqc.aln`](../lib/acr_tls_pqc.aln), [`lib/acr_tls.aln`](../lib/acr_tls.aln) with lane-scoped duplex slot ownership and abort/EOF wipes), gRPC-TLS ([`lib/acr_grpc_tls.aln`](../lib/acr_grpc_tls.aln)), and QUIC ([`lib/acr_quic_crypto.aln`](../lib/acr_quic_crypto.aln), [`lib/acr_quic_sansio_core.aln`](../lib/acr_quic_sansio_core.aln)).
  - Verified by [`tests/crypto/secret_slot_residue_test.aln`](../tests/crypto/secret_slot_residue_test.aln) and [`tests/crypto/quic_1rtt_zc_test.aln`](../tests/crypto/quic_1rtt_zc_test.aln), which scan live `/proc/self/mem` to confirm zero traffic-key GC residue and zero unauthenticated plaintext residue on authentication failure.
- **Opt-in `SecretBuf` pages (`!ffi`, [`lib/crypto_secret.aln`](../lib/crypto_secret.aln)):**
  - Page-aligned private anonymous mappings (`MADV_DONTDUMP`, `MADV_WIPEONFORK`, optional best-effort `mlock` via `secret-new-locked`/`secret-lock!`) with 56-bit generation cookies, RAII `with-secret`, and DSE-immune `rt_ffi_zeroize` wipes (verified by `-O2` `objdump`). Used for arbitrary-size vaults (TLS ticket keys, handshake seeds, QUIC key phases, opt-in `lib/crypto_slhdsa_secret.aln`).
- **Scope of the guarantee:** Live traffic keys in `crypto_safe`, TLS 1.3, gRPC-TLS, and QUIC avoid the GC heap via `SecretSlot`. However, **handshake ephemeral scalars/transcripts and non-slot `str` callers still pass through the GC heap until vaulted** (`SecretBuf`/`SecretSlot`), and `SIGKILL` skips userspace wipes (the kernel discards pages and `MADV_DONTDUMP` keeps them out of core files).

### 5. OS Entropy Source Unification

- Alien's runtime PAL (`rt_pal_getrandom` in [`src/xa_air_rt_pal_lib.aln`](../src/xa_air_rt_pal_lib.aln) and [`src/xa_air_rt_pal_win.aln`](../src/xa_air_rt_pal_win.aln)) calls the native OS CSPRNG: Linux/Android `getrandom(2)`, Apple `arc4random_buf`, and Windows `BCryptGenRandom`.
- `sys-random-bytes` (`!fs-ro`) and `secret-slot-random` retry `EINTR`/short reads and fail closed on any other error, with zero userspace entropy pool or clock fallback (fork-safe by construction).

### 6. When to Use Alien Built-In Crypto vs. External Libraries

- **Zero-dependency static Linux binaries, `wasm32`, or mobile `--lib` archives:** **Alien built-in (`crypto*` / `acr_tls`)** provides single-binary portability, `--caps none` isolation, Lean 4 proofs, and strict RFC checks.
- **Pure verifiable business logic (hashing, HMAC, HKDF, AEAD, Ed25519/X25519/P-256, ML-KEM/ML-DSA/SLH-DSA/HPKE):** **Alien built-in (`crypto*` / `crypto_safe`)** with `--caps none --strict-types` and `SecretSlot` keys.
- **Regulatory FIPS 140-3 / Common Criteria compliance required:** **External FIPS-validated library / proxy** (e.g. BoringSSL, OpenSSL FIPS provider, or TLS termination proxy via Alien FFI v2 in [Multi-Target & C-ABI](MULTI-TARGET.md)).
- **Mandated independent third-party crypto audit:** **External audited library / proxy** until Alien completes an independent external audit.
- **Multi-tenant hosts exposed to co-resident local cache-timing attackers:** **External hardened library / proxy** (or strictly CT-taint-audited primitives on x86-64 / AArch64 with `SecretSlot`/`SecretBuf` key storage).

### 7. TLS 1.3 PSK Session Tickets

Server resumption is opt-in (`'session-tickets` for a fresh random key, or `'ticket-key` with a 32-byte secret). mTLS configurations do not issue or accept tickets, and there is no 0-RTT. Treat tickets from `acr-tls-take-ticket` as credentials; expired tickets and bad binders fail closed.

---

## 5. Quickstart Examples & Verification Commands

### Pure End-to-End Example (`--caps none --strict-types`)

The following complete program performs RFC 7748 X25519 key agreement, RFC 5869 HKDF-SHA256 key derivation, RFC 8439 ChaCha20-Poly1305 authenticated encryption, and RFC 8032 Ed25519 signing/verification with zero I/O capabilities:

```lisp
(import crypto :as c)
(import result :as res)

;; Pure X25519 + HKDF-SHA256 + ChaCha20-Poly1305 AEAD + Ed25519 sign/verify roundtrip.
(def roundtrip ((alice-sk str) (bob-sk str) (sign-seed str) (nonce str) (aad str) (msg str)) -> (res/Result str str)
  (match (c/x25519-base bob-sk)
    ((res/Err e) (res/Err e))
    ((res/Ok bob-pk)
     (match (c/x25519 alice-sk bob-pk)
       ((res/Err e) (res/Err e))
       ((res/Ok shared)
        (match (c/hkdf-sha256 "" shared "alien-demo-aead-v1" 32)
          ((res/Err e) (res/Err e))
          ((res/Ok aead-key)
           (match (c/chacha20-poly1305-seal aead-key nonce aad msg)
             ((res/Err e) (res/Err e))
             ((res/Ok ct-tag)
              (match (c/ed25519-public-key sign-seed)
                ((res/Err e) (res/Err e))
                ((res/Ok verify-pk)
                 (match (c/ed25519-sign sign-seed ct-tag)
                   ((res/Err e) (res/Err e))
                   ((res/Ok sig)
                    (if (not (c/ed25519-verify verify-pk ct-tag sig))
                      (res/Err "signature verification failed")
                      (c/chacha20-poly1305-open aead-key nonce aad ct-tag)))))))))))))))

(def main () -> str
  ;; Fixed test inputs for a deterministic pure demo (never hardcode keys or nonces in production).
  (let* ((alice-sk (c/sha256 "demo-alice-secret"))
         (bob-sk (c/sha256 "demo-bob-secret"))
         (sign-seed (c/sha256 "demo-ed25519-seed"))
         (nonce (sub (c/sha256 "demo-nonce-1") 0 12)))
    (match (roundtrip alice-sk bob-sk sign-seed nonce "hdr:v1" "hello zero-dep crypto")
      ((res/Ok pt) pt)
      ((res/Err e) (cat "ERR: " e)))))
```

Compile and run with strict types and zero capabilities:

```bash
./build/alien --caps none --strict-types --lib-dir lib -O2 --file demo_crypto.aln --run main
# => "hello zero-dep crypto"
```

### Constant-Time Taint Verification (`--ct-check`)

`alien-ir-verify --ct-check <fn>:<i,j,...>` checks that the named function never lets a secret parameter reach a timing sink across two compiler levels, failing closed on anything unmodeled:

- **Level A** ([`tools/ir_verify/xa_irv_ct_air.aln`](../tools/ir_verify/xa_irv_ct_air.aln)) analyzes target-independent AIR-L using a `(value-taint, region-set)` lattice, field-sensitive heap slots, and interprocedural summaries.
- **Level B** analyzes final post-RA MIR on both x86-64 ([`tools/ir_verify/xa_irv_ct.aln`](../tools/ir_verify/xa_irv_ct.aln)) and AArch64 ([`tools/ir_verify/xa_irv_ct_a64.aln`](../tools/ir_verify/xa_irv_ct_a64.aln), `--arch aarch64`), tracking physical registers, flags (`RFLAGS`/`NZCV`), exact spill slots, and thread-context value slots.
- **Rejected sinks:** Secret branch conditions, secret switch/jump-table indices, secret memory bases/indices, secret divides (`div`/`idiv`/`sdiv`/`udiv`/`srem`), secret variable shifts (`cl`/`lslv`/`lsrv`/`asrv`/`rorv`), secret allocation lengths, secret floating-point operands, unaudited runtime calls, and unmodeled opcodes. Branchless `cmovcc`/`csel`/`adc`/`sbb`/`mul` and constant shifts are allowed and propagate taint.
- **Field-sensitive struct slots:** Fresh allocations and struct parameters (`[...]` boxed or `r[...]` raw `i64`) track exact 8-byte aligned words independently, collapsing conservatively to region-wide taint on any unknown offset or runtime write.
- **Built-in CT summaries:** Models `sha256`, `hmac-sha256`, `bytes-hmac-sha256-{init,mac}`, `bytes-aes256-gcm-siv-{seal,open}`, `bytes-modexp-ct`, Keccak builtins, `i64-vec-{ntt,pqmul,ecc}`, `cat`, `sub` (ruling out 1-byte interned lookup on secrets), and `rt_alloc`.

```bash
build/alien-ir-verify --file prog.aln --ct-check ed-reduce64-ct:0s --ct-check ct-select-bytes:0x,1s,2s
build/alien-ir-verify --arch aarch64 --file prog.aln --ct-check ed-reduce64-ct:0s
build/alien --strict-types --lib-dir lib -O2 --file tests/crypto/ct_taint_test.aln --run main      # 2,739 checks
build/alien --strict-types --lib-dir lib -O2 --file tests/crypto/slhdsa_ct_taint_test.aln --run main # 20 SLH-DSA checks
```

#### Checking your own code

Any application function can be checked with `;; ct-check: <i,j,...>` docblock annotations and `--ct-check-all` (nonzero exit on any violation). See [`examples/crypto_ct_verified.aln`](../examples/crypto_ct_verified.aln):

```bash
build/alien --strict-types --caps none --file examples/crypto_ct_verified.aln --run main
build/alien-ir-verify --file examples/crypto_ct_verified.aln --ct-check-all                  # x86-64, exit 0
build/alien-ir-verify --arch aarch64 --file examples/crypto_ct_verified.aln --ct-check-all   # AArch64, exit 0
build/alien-ir-verify --file examples/crypto_ct_verified.aln --ct-check insecure-early-exit-eq:0s,1s   # exit 1
```

- **Specs:** Suffixes name secret parameter kinds (`s` secret-byte string, `x` secret fixnum, `v`/`n` i64-vec, `[...]`/`r[...]` struct field list). `--ct-declassify <fn>` or `;; ct-declassify` permits intentional verdict-only declassification.
- **Diagnostics:** Each failure names the level (`[A]` AIR-L or `[B]` post-RA MIR), instruction index, violation `class:`, and one-line `hint:` remediation, followed by `CT-CHECK SUMMARY PASS|FAIL`.

### Machine-Code Leaf Audit (`--ct-leaf`)

`alien-ir-verify --ct-leaf <elf>` decodes the actual shipped machine bytes of every hand-emitted crypto leaf in a `-g` x86-64 or AArch64 ELF ([`xa_irv_ct_leaf.aln`](../tools/ir_verify/xa_irv_ct_leaf.aln), [`xa_irv_ct_leaf_a64.aln`](../tools/ir_verify/xa_irv_ct_leaf_a64.aln)) and runs a taint fixpoint over every path:

- **Allowlist:** Every byte must decode to a modeled opcode (legacy, SSE, VEX, EVEX, AArch64); unknown opcodes, inline data, calls, indirect branches, divides, and secret bit-scans fail closed.
- **Branches & verdict budgets:** Conditional branches must test public flags/registers, except declared per-path verdict branches (e.g., 1 tag-compare verdict per hardware AEAD open; exact-range gates on AVX2 NTT/PQMul).
- **Addresses & zeroization:** Load/store bases and indices must be public with exact stack-offset tracking. At every `ret`, the stack must be balanced and all vector registers (`xmm`/`ymm`/`zmm`, `v0..v31`) and frame scratch cells must be scrubbed of secrets (x86-64 ECC leaves also require clean GPRs and flags).

```bash
build/alien --file prog.aln --bin prog -g [--target aarch64-linux]
build/alien-ir-verify --ct-leaf prog
build/alien-ir-verify --ct-leaf-hex "488b07 4885c0 7400 c3"            # fails: secret jz
build/alien --strict-types -O2 --file tests/crypto/ct_leaf_audit_test.aln --run main   # 307 checks
```

---

## 6. The `make verify-crypto` Gate

`make verify-crypto` ([`tests/crypto/run_verify_crypto.aln`](../tests/crypto/run_verify_crypto.aln)) is the canonical CI gate for Alien's cryptography stack. Set `VERIFY_CRYPTO_STRICT=1` so **any** `[SKIP]` fails closed.

- **1. Lean 4.36.0 Proof & Extraction Gate (`make verify-crypto-lean`):** Verifies `AlienPrelude.lean` + all **31** files in [`bench/verify/crypto/`](../bench/verify/crypto/) (**32** files / **1,440** public theorems) in parallel (`0 sorry`, `0 axiom`, `#print axioms` audited), **8/8** live extraction drift checks, and **7/7** negative hand-edit rejections.
- **2. Pure & Linked Crypto Suites (`run_pkg_test.aln crypto`):** Compiles pure `--caps none --strict-types` modules standalone and runs functional, Wycheproof-style, ACVP-style, P-256, SLH-DSA (18 offline KATs), SHA-256/512 HW parity, BLAKE2b, SHA-1, and `dudect` suites across `-O1`, `-O2`, GC64K, and AArch64 QEMU.
- **3. Hardening, `SecretSlot`, HW AEAD v2 & PQ X.509:** Runs `adversarial_cve_suite.aln`, `aes_ct_test.aln`, `csprng_secret_test.aln`, `secret_slot_residue_test.aln` (live `/proc/self/mem` scan), `secret_slot_mt_lib_test.aln`, `quic_1rtt_zc_test.aln` (zero-allocation RFC 9001 A.2/A.3/A.5, `--gc-stats` 0-byte allocation proof, AArch64, `/proc/self/mem` zeroing, and OpenSSL parity), `tls_sansio_openssl_test.aln` (7/7 live OpenSSL `libssl` interop), `hw_aead_v2_driver.aln`, `a64_simd_crypto_test.aln`, `pqc_x509_ssh_test.aln`, `wasm32_crypto_test.aln` (21 transcript pins + HS256 tree-shaking budget), `user_ct_ergonomics_test.aln`, and `crypto_safe_static_test.aln`.
- **4. `dudect` Positive Control:** Runs [`tests/crypto/ct_dudect_harness.aln`](../tests/crypto/ct_dudect_harness.aln) and gates on non-CT control detection.
- **5. Live OpenSSL 3.5.9 Differential Fuzzers:** Runs `diff_openssl_fuzz.py`, `diff_pqc_openssl.py`, `diff_mldsa_openssl.py`, `diff_slhdsa_openssl.py` (344/344 checks), `diff_webauth_jwks_openssl.py`, `diff_hpke_xwing.py`, `diff_gcm_siv_openssl.py`, and `diff_aes_gcm_any_iv_openssl.py` (**0 mismatches**).
- **6. CT-Taint & Machine-Code Leaf Audit:** Runs `ct_taint_test.aln` (**2,739** checks), `slhdsa_ct_taint_test.aln` (**20** checks), and `ct_leaf_audit_test.aln` (**307** checks + 96 unit tests).
- **7. Post-Quantum ACR TLS 1.3 & QUIC:** Runs `t63_acr_tls_aes256_mldsa_pq.aln` and `t64_acr_quic_pq_hw_aead.aln` on x86-64 (`-O1`, `-O2`) and AArch64 (`qemu-aarch64`) with live OpenSSL interop.
- **8. Static Crypto Footgun Audit:** Runs `crypto_footgun_audit.aln` enforcing **34** pure `--caps none` modules, `HELLO_WORLD_CRYPTO_SYMS=0`, and Web Live import-size budgets (`752,168 <= 819,200 B`).

```bash
# Lean 4 proof & extraction provenance gate only (zero python3; also run by `make verify`)
make verify-crypto-lean

# Full 8-step cryptography CI gate (strict mode forbids any skipped check)
VERIFY_CRYPTO_STRICT=1 make verify-crypto

# ACR TLS 1.3 + M4 single-owner + X25519MLKEM768 + PSK/HW AEAD suites
./build/alien --acr --strict-types --lib-dir lib -O2 --file tests/acr/t_m4_tls_hardening.aln --run main
./build/alien --acr --strict-types --lib-dir lib -O2 --file tests/acr/t62_acr_hw_aead_tls_psk.aln --run main
./build/alien --acr --strict-types --lib-dir lib -O2 --file tests/acr/t63_acr_tls_aes256_mldsa_pq.aln --run main
./build/alien --acr --strict-types --lib-dir lib -O2 --acr-workers 4 --file tests/acr/t64_acr_quic_pq_hw_aead.aln
```

---

## 7. Performance Snapshot

Measured on AMD EPYC Genoa x86-64 (quiet pinned core 163, sibling 162 at 98.7% idle, host load about 11, 11 interleaved rounds, OpenSSL 3.5.9, Go 1.27.3 `GOFIPS140=off`, Alien `-O2`), with **16/16 SHA-256 bit-exact digest parity with OpenSSL 3.5.9** (15/16 Go with 1 SKIP for ChaCha20-Poly1305). See [`bench/crypto/results.json`](../bench/crypto/results.json), [`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), and [`bench/crypto/README.md`](../bench/crypto/README.md).

Alien is **faster than OpenSSL 3.5.9 on 15/16 workloads (`1.06x-3.51x`) and faster than Go 1.27.3 on 14/15 Go-supported workloads (`1.18x-4.59x`), with SHA-NI hardware-floor parity on `sha256_64k`** (`1,429` MB/s Alien vs `1,425` OpenSSL, Alien faster 11/11 rounds, and `1,432` Go, Go faster 10/11 rounds by about 0.2%):

- **Post-Quantum (5/5 faster than both OpenSSL & Go):**
  - `mlkem768_encaps`: **59,153 ops/s** (`+-2.1%`) vs OpenSSL 24,239 (**2.44x**) vs Go 12,899 (**4.59x**)
  - `mlkem768_decaps`: **39,120 ops/s** (`+-0.8%`) vs OpenSSL 16,124 (**2.43x**) vs Go 12,374 (**3.16x**)
  - `mlkem768_keygen`: **33,893 ops/s** (`+-1.6%`) vs OpenSSL 17,898 (**1.89x**) vs Go 13,733 (**2.47x**)
  - `mldsa65_verify`: **16,924 ops/s** (`+-0.5%`) vs OpenSSL 4,818 (**3.51x**) vs Go 4,326 (**3.91x**)
  - `mldsa65_sign`: **1,628 ops/s** (`+-1.1%`) vs OpenSSL 874 (**1.86x**) vs Go 1,134 (**1.44x**)
- **Elliptic-Curve Cryptography (5/5 faster than both OpenSSL & Go):**
  - `ed25519_sign`: **53,955 ops/s** (`+-0.8%`) vs OpenSSL 21,204 (**2.54x**) vs Go 36,394 (**1.48x**)
  - `ed25519_verify`: **18,386 ops/s** (`+-0.5%`) vs OpenSSL 7,608 (**2.42x**) vs Go 15,540 (**1.18x**)
  - `x25519`: **14,060 ops/s** (`+-0.4%`) vs OpenSSL 11,495 (**1.22x**) vs Go 8,901 (**1.58x**)
  - `p256_sign`: **41,372 ops/s** (`+-0.5%`) vs OpenSSL 35,889 (**1.15x**) vs Go 29,744 (**1.39x**)
  - `p256_verify`: **14,154 ops/s** (`+-0.4%`) vs OpenSSL 13,366 (**1.06x**) vs Go 11,203 (**1.26x**)
- **Hashes & AEAD (5/6 faster than OpenSSL, 4/5 faster than Go, plus SHA-NI hardware-floor parity on SHA-256; AEAD rows time 16 KiB seal + open pairs with pre-expanded keys and reused buffers):**
  - `aes128gcm_16k`: **4,629 MB/s** (`+-0.8%`) vs OpenSSL 4,234 (**1.09x**) vs Go 2,097 (**2.21x**)
  - `aes256gcm_16k`: **4,049 MB/s** (`+-0.2%`) vs OpenSSL 3,682 (**1.10x**) vs Go 1,941 (**2.09x**)
  - `chacha20poly1305_16k`: **1,606 MB/s** (`+-0.9%`) vs OpenSSL 1,375 (**1.17x**) vs Go `SKIP`
  - `sha256_64k`: **1,429 MB/s** (`+-0.1%`) vs OpenSSL 1,425 (`1.00x`, Alien faster 11/11 rounds) vs Go 1,432 (`1.00x`, Go faster 10/11 rounds by about 0.2%; parity at the SHA-NI hardware floor: a pure dependent `sha256rnds2` chain over 11,264,000 blocks takes `1.460e9` core cycles vs whole-process `1.471e9` Alien, `1.476e9` Go, and `1.480e9` OpenSSL)
  - `sha512_64k`: **743 MB/s** (`+-0.2%`) vs OpenSSL 688 (**1.08x**) vs Go 613 (**1.21x**)
  - `sha3_256_16k`: **502 MB/s** (`+-0.2%`) vs OpenSSL 399 (**1.26x**) vs Go 335 (**1.50x**)
- **Protocol Suites (`bench/crypto/tls_results.json` & `bench/crypto_proto`):**
  - `TLS 1.3 SansIO, QUIC 1-RTT & Noise AESGCM` ([`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), **11/11 = 100% `#1`** vs OpenSSL 3.5.9, `1.02x-2.09x`, quiet pinned core 163, 11 interleaved rounds): 1-RTT X25519 **3,378 ops/s** (**1.96x**), PQ `X25519MLKEM768` **1,940 ops/s** (**1.64x**), HRR+cookie **2,823 ops/s** (**1.77x**), mTLS PQ **1,784 ops/s** (**2.09x**), 16 KiB AES-128-GCM **4,415 MB/s** (**1.62x**), 1200 B AES-128-GCM **1,768 MB/s** (**1.96x**), 16 KiB AES-256-GCM **3,869 MB/s** (**1.55x**), 16 KiB ChaCha20-Poly1305 **1,439 MB/s** (**1.25x**), QUIC 1-RTT 1200 B with cached AES-128-ECB HP **2,161 MB/s** (**1.13x**), QUIC 1-RTT 16 KiB **4,271 MB/s** (**1.02x**), and `Noise_XX_25519_AESGCM_SHA256` 10 MiB **4,231 MB/s** (**1.07x**)
  - `Argon2id, Noise XX ChaChaPoly & age` ([`bench/crypto_proto/run.aln`](../bench/crypto_proto/run.aln), **6/6 = 100% `#1`** vs C/Go/Node/Python on 4 distinct quiet cores `163,19,161,165`, 11 interleaved rounds, 6/6 SHA-256 digests matched): Argon2id 64 MiB **37.7 ms** `p=1` (**1.52x** C `57.2 ms`) / **14.5 ms** `p=4` (**1.39x** C `20.1 ms`), Noise XX **473.0 ms** 1k HS (**1.10x** C `518.3 ms`) / **6.9 ms** 10 MiB enc+dec (**10.70x** C `73.3 ms`), `age` 10 MiB **5.2 ms** enc (**7.49x** C `39.1 ms`) / **5.0 ms** dec (**7.94x** C `39.8 ms`)
- **Separate pinned head-to-head measurements (outside `bench/crypto/results.json` and `bench/crypto/tls_results.json`, SHA-256 bit-exact with OpenSSL 3.5.9):**
  - `AES-256-GCM-SIV` (16 KiB, RFC 8452): Alien `-O2` (16-block ZMM VAES + VPCLMULQDQ Montgomery POLYVAL) **7,743 MB/s** vs OpenSSL 3.5.9 342 MB/s (**22.6x faster**)
  - `SLH-DSA-SHA2-128f` (FIPS 205, pure `--caps none` + SHA-256 midstate): Keygen **2,674 ops/s** vs OpenSSL 1,416 (**1.89x**), Sign **100.6 ops/s** vs OpenSSL 60.3 (**1.67x**), Verify **1,793 ops/s** vs OpenSSL 968 (**1.85x**)
  - `SLH-DSA-SHAKE-128f` (FIPS 205, pure `--caps none` + 4-lane AVX2 Keccak): Keygen **677 ops/s** vs OpenSSL 489 (**1.38x**), Sign **25.6 ops/s** vs OpenSSL 20.9 (**1.22x**), Verify **433 ops/s** vs OpenSSL 343 (**1.26x**)
  - `SLH-DSA-SHA2-256f` (FIPS 205, pure `--caps none` + SHA-256 midstate): Keygen **661 ops/s** vs OpenSSL 362 (**1.83x**), Sign **21.8 ops/s** vs OpenSSL 16.2 (**1.35x**), Verify **919 ops/s** vs OpenSSL 613 (**1.50x**)
- **Zero-Copy C-ABI (`bench/crypto/cabi_results.json`, quiet pinned core 165, 11 interleaved rounds vs OpenSSL 3.5.9 one-shot EVP, bit-exact parity across all 48 sizes and algorithms, matched `--lib-tc=gs` and `--lib-tc=r15` latency):**
  - `AES-128-GCM` (16 B to 16 KiB, 16 B AAD):
    - Seal: **1.22x-2.13x faster** (`169.3 ns` vs `359.8 ns` at 16 B; `8,759 MB/s` vs `6,572 MB/s` at 16 KiB)
    - Open: **1.18x-2.21x faster** (`159.8 ns` vs `353.5 ns` at 16 B; `9,385 MB/s` vs `7,939 MB/s` at 16 KiB)
  - `AES-256-GCM` (16 B to 16 KiB, 16 B AAD):
    - Seal: **1.16x-2.05x faster** (`185.8 ns` vs `381.8 ns` at 16 B; `2,039.7 ns` vs `2,372.2 ns` at 16 KiB)
    - Open: **1.20x-2.10x faster** (`172.0 ns` vs `361.3 ns` at 16 B; `1,970.6 ns` vs `2,360.7 ns` at 16 KiB)
  - `ChaCha20-Poly1305` (16 B to 16 KiB, 16 B AAD):
    - Seal: **1.24x-2.06x faster** (`308.4 ns` vs `635.0 ns` at 16 B; `5,135.5 ns` vs `6,375.3 ns` at 16 KiB)
    - Open: **1.20x-2.09x faster** (`310.3 ns` vs `636.3 ns` at 16 B; `5,093.1 ns` vs `6,095.7 ns` at 16 KiB)
  - `SHA-256` (16 B to 16 KiB): **1.04x-1.30x faster** at 16 B to 1 KiB (`70.4 ns` vs `87.4 ns` at 16 B; `105.3 ns` vs `136.4 ns` at 64 B), and parity at 8 KiB to 16 KiB (`11,509 ns` vs `11,526 ns`, where both hit the SHA-NI `sha256rnds2` dependency-chain floor measured by hardware counters in `bench/crypto/results.json`)
  - `HMAC-SHA256` (16 B to 16 KiB, 32 B key): **1.03x-2.14x faster** (`214.1 ns` vs `457.2 ns` at 16 B; `11,728 ns` vs `12,040 ns` at 16 KiB; note the OpenSSL baseline re-keys per call to match the one-shot C-ABI surface)

---

## 8. Zero-Copy C-ABI Static Library (`lib/crypto_cabi.aln`)

C and C++ hosts embedding Alien via `--lib` can link [`lib/crypto_cabi.aln`](../lib/crypto_cabi.aln) and include the companion C99 header [`lib/crypto_cabi.h`](../lib/crypto_cabi.h) to call Alien's constant-time hardware crypto kernels directly on caller-owned buffers with zero copying, zero GC allocation, and zero thread-context access on the hot path.

- **Eight C99 entry points (signed `int64_t` lengths, detached 16-byte AEAD tag pointer and length):**
  - `alien_aes128_gcm_seal(key, key_len, nonce, nonce_len, aad, aad_len, src, src_len, dst, dst_cap, tag_out, tag_len)`
  - `alien_aes128_gcm_open(key, key_len, nonce, nonce_len, aad, aad_len, src, src_len, tag, tag_len, dst, dst_cap)`
  - `alien_aes256_gcm_seal(...)` / `alien_aes256_gcm_open(...)`
  - `alien_chacha20_poly1305_seal(...)` / `alien_chacha20_poly1305_open(...)`
  - `alien_sha256(msg, msg_len, out, out_cap)`
  - `alien_hmac_sha256(key, key_len, msg, msg_len, out, out_cap)`
- **Return codes (`int64_t`):**
  - `>= 0`: success; exact byte count written to `dst` / `out` (`src_len` for AEAD seal/open, `32` for SHA-256 and HMAC-SHA256).
  - `-1` (`ALIEN_CRYPTO_ERR_ARG`): invalid argument (NULL for required or non-empty buffer, negative length, length `> 1 GiB`, invalid key/nonce/tag length, `dst_cap < src_len` or `out_cap < 32`, 64-bit unsigned pointer wraparound, or forbidden buffer overlap). Zero bytes are written to `dst`, `tag_out`, or `out`.
  - `-2` (`ALIEN_CRYPTO_ERR_AUTH`): constant-time tag verification failed on `open`. `dst[0..src_len)` is wiped to zero via release stores and a memory fence (dead-store-elimination immune) before returning.
  - **Tier-1 sandbox enforcement:** invoking the underlying boxed Alien `!ffi` builtins from inside a Tier-1 sandbox raises a capability violation (`rt_sb_cap_err`), matching every other `ffi-*` builtin.
- **Aliasing and in-place rules:**
  - Exact in-place operation (`dst == src` for AEAD, `out == msg` for SHA-256 and HMAC-SHA256) and contiguous `ct || tag` layouts (`dst = buf, dst_cap = N + 16, tag_out = buf + N`) are supported.
  - Partial overlap between `dst` and `src`, any overlap between `dst` and `key`/`nonce`/`aad`/`tag`/`tag_out`, any overlap between `tag_out` and `src`/`key`/`nonce`/`aad`, partial overlap between `out` and `msg`, and any overlap between HMAC `out` and `key` fail closed with `-1` before any write.
- **Target execution model and zero-bloat shaking:**
  - **x86-64 SysV (`--lib-tc=gs` and `--lib-tc=r15`, Linux and Android) and AArch64 (Linux, Android, Apple macOS/iOS):** After `alien_lib_init()`, calls execute a TC-free leaf fast path (`alien_*` -> `xa_lf_fast_alien_*` -> `rt_zc_*`) with zero `%gs:`, `rdgsbase`/`wrgsbase`, `r15`, `x28`, `x18`, or `TPIDR_EL0` accesses and zero per-thread TC attachment. Calling before `alien_lib_init()` or while `alien_last_error()` is set routes automatically through `xa_lf_slow_alien_*` for lazy initialization or error clearing.
  - **Windows x64 (`x86-64-pc-windows-msvc`) and Wasm32 (`wasm32`):** Fall back cleanly through their general export trampolines (`rt_ffi_zc_*`). Wasm32 additionally validates every `(ptr, len)` and `(ptr, cap)` span against live linear memory `[0, memory.size * 65536]`, returning `-1` for out-of-bounds spans without trapping.
  - **Zero bloat when unused:** Programs and `--lib` libraries that do not import `crypto_cabi` or call the `ffi-*` crypto builtins link zero `rt_zc_*` or `rt_ffi_zc_*` symbols, and single-algorithm users shake out unused algorithms.
- **Constant-time verification coverage (zero exemptions or declassification):**
  - **Runtime kernels (`alien-ir-verify --air-file <dump> --ct-rt --ct-check`):** All 10 zero-copy runtime kernels (`rt_zc_aes128_gcm_{seal,open}_ctx`, `rt_zc_aes256_gcm_{seal,open}_ctx`, `rt_zc_chacha20_poly1305_{seal,open}_ctx`, `rt_zc_sha256_raw`, `rt_zc_hmac_sha256_raw`, `rt_w1d_aead_tag_eq`, `rt_zc_zero_bytes`) pass Level A (AIR-L) and Level B (post-RA MIR) at both `-O1` and `-O2` on both x86-64 and AArch64 (`40/40`), treating key, nonce, AAD, plaintext/ciphertext, message, tag, and output buffer contents as secret (`p` / `c[bpbpbpbpbpbp]`) and only lengths, pointers, and return codes as public. Scalar `l.select` lowers branchlessly (`cmovcc` on x86-64 even under spills, `csel` on AArch64), and software AEAD open paths use branchless mask-zeroing.
  - **C-ABI entry shims (`alien-ir-verify --ct-leaf <obj.o>`):** Audits all 24 C-ABI shims (`alien_*`, `xa_lf_fast_alien_*`, `xa_lf_slow_alien_*`) plus the 2 AArch64 TC trampoline helpers and every linked hardware leaf directly from `-g` ELF object bytes across `--lib-tc=gs` (47/47), `--lib-tc=r15` (47/47), and `aarch64-linux` (31/31), proving TC-free fast-path isolation, exact incoming stack-arg read windows, catch-handler reachability, and zero secret dereferences, branches, or TCB stores.

```bash
# Build a zero-copy C-ABI static library (supports --lib-tc=gs or --lib-tc=r15)
./build/alien -O2 --lib --lib-tc=gs --strict-types --strict-c-abi --verify-ir \
  --file lib/crypto_cabi.aln --out-obj libalien_crypto.o
ar rcs libalien_crypto.a libalien_crypto.o

# Link from C with lib/crypto_cabi.h
cc -std=c11 -O3 -Ilib app.c libalien_crypto.a -pthread -o app
```
