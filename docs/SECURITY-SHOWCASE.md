# Alien Security & Built-In Cryptography Showcase

Alien ships a zero-dependency cryptography stack compiled by its own self-hosted compiler across Linux (`x86-64`, `aarch64`), macOS/iOS, Android, Windows, and WebAssembly (`wasm32-web`, `wasm32-wasi`), with no OpenSSL, BoringSSL, libsodium, or C runtime dependency. Every claim below maps directly to a reproducible command in this repository.

> **Honest assurance status:** Alien's built-in cryptography has **not** undergone an independent external third-party audit and is **not** FIPS 140-3 or Common Criteria validated. Everything below is internal, machine-checked assurance designed to make real-world misuse hard and third-party auditing concrete. For full caveats, threat model, and out-of-scope boundaries, see [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md) (v3.0).

---

## 1. Compile-Time Misuse Resistance (`lib/crypto_safe.aln`)

Most real-world cryptographic compromises come from caller misuse (reused nonces, swapped keys across roles, unauthenticated decryption) rather than broken math. [`lib/crypto_safe.aln`](../lib/crypto_safe.aln) eliminates those classes in the type system under `--caps none --strict-types`:

- **Compile-time nonce-reuse prevention (`!AeadStream`):** linear/unique stream state (`!AeadStream`) is consumed on every seal call and returns the next state with a monotonically incremented counter. Passing the same stream state twice is a **compile-time error** (verified by 12 negative compiler-rejection tests in [`tests/crypto/crypto_safe_static_test.aln`](../tests/crypto/crypto_safe_static_test.aln)).
- **Nonce-misuse-resistant AEAD (RFC 8452 `AES-256-GCM-SIV`):** hardware-accelerated (`bytes-aes256-gcm-siv-{seal,open}` backed by 16-block ZMM VAES + VPCLMULQDQ Montgomery POLYVAL at **7,743 MB/s**, **22.6x** OpenSSL 3.5.9 on 16 KiB in a separate pinned measurement) with pure `--caps none` fallback, verified against RFC 8452 C.2/C.3 vectors, 840 OpenSSL 3.5.9 differential checks (`diff_gcm_siv_openssl.py`), and two-level CT-taint audits. Even accidental nonce repetition cannot recover the authentication key or leak XORed plaintexts.
- **Zero-GC-residue `SecretSlot` key storage:** 4,096 x 128 B non-moving slab (`512 KiB`, `MADV_DONTDUMP` + `MADV_WIPEONFORK`) with opaque generation-checked fixnum handles, CAS spinlock, DSE-immune `store-rel + fence` wipe, and zero `!ffi`. Integrated into `lib/crypto_safe.aln` (`Aead256SlotKey`, `GcmSiv256SlotKey`, `SecretSlot`-backed affine `AeadStream`/`AeadOpenStream` wiped on close/final), live TLS 1.3 (`lib/acr_tls_pqc.aln`, `lib/acr_tls.aln`), gRPC-TLS (`lib/acr_grpc_tls.aln`), and QUIC (`lib/acr_quic_crypto.aln`), verified with a live `/proc/self/mem` zero-residue test (`tests/crypto/secret_slot_residue_test.aln`).
- **Domain-separated nominal keys:** opaque nominal key types prevent passing a signing key where an AEAD key is expected or reusing raw key material across distinct protocols without HKDF domain separation.
- **Live ecosystem adoption:** [`lib/db/backup_enc.aln`](../lib/db/backup_enc.aln) (AlienDB ADBE v1 encrypted backups) imports `lib/crypto_safe.aln` read-only for RFC 8452 `AES-256-GCM-SIV` under `--caps none` and `--target wasm32`.

```bash
# Run functional, GC64K, AArch64 (qemu-aarch64), and compile-time misuse rejection tests:
build/alien-run --lib-dir lib tests/crypto/crypto_safe_test.aln
```

---

## 2. Built-In Constant-Time Verification (`--ct-check` & `--ct-leaf`)

Alien embeds constant-time verification directly into the compiler's IR verifier ([`tools/ir_verify/`](../tools/ir_verify/)) so both library authors and application developers can check secret-handling functions against compiled output:

- **Two-level compiler IR taint (`alien-ir-verify --ct-check`):** analyzes both AIR-L (Level A) and post-register-allocation MIR (Level B) on **x86-64 and AArch64** at `-O1` and `-O2`, with field-sensitive struct tracking and cross-label GPR equality tracking (`2,476` checks in [`tests/crypto/ct_taint_test.aln`](../tests/crypto/ct_taint_test.aln) plus `20` SLH-DSA checks in [`tests/crypto/slhdsa_ct_taint_test.aln`](../tests/crypto/slhdsa_ct_taint_test.aln), zero pinned findings). Rejects secret-dependent branches, secret memory addresses, variable-latency divides/shifts, secret allocation lengths, and unmodeled opcodes fail-closed.
- **User-facing annotations (`--ct-check-all`):** annotate any function with `;; ct-check: 0s,1s` and run `--ct-check-all` to get actionable violation classes (`secret branch`, `secret address`, etc.) with offending IR/MIR locations and remediation hints. See [`examples/crypto_ct_verified.aln`](../examples/crypto_ct_verified.aln) (52 checks in [`tests/crypto/user_ct_ergonomics_test.aln`](../tests/crypto/user_ct_ergonomics_test.aln)).
- **Machine-code leaf auditor (`alien-ir-verify --ct-leaf`):** decodes raw machine bytes of every hand-emitted crypto leaf (x86-64 VAES/VPCLMULQDQ/AVX-512/AVX-512 IFMA/AVX2/BMI2/ADX/SHA-NI and AArch64 AESE/PMULL/NEON/SHA-1/SHA-2/SHA-3) directly from `-g` ELF binaries, verifying modeled opcodes, public addresses/branches, exact verdict-branch budgets, and vector-register/stack-frame zeroization at `ret` (`174` end-to-end checks in [`tests/crypto/ct_leaf_audit_test.aln`](../tests/crypto/ct_leaf_audit_test.aln) + `96/96` decoder/taint unit tests).

```bash
# Verify annotated user functions on x86-64 and AArch64 (no QEMU needed for static MIR audit):
build/alien-ir-verify --file examples/crypto_ct_verified.aln --ct-check-all
build/alien-ir-verify --arch aarch64 --file examples/crypto_ct_verified.aln --ct-check-all

# Inspect an intentional secret-branch violation diagnostic:
build/alien-ir-verify --file examples/crypto_ct_verified.aln --ct-check insecure-early-exit-eq:0s,1s
```

---

## 3. Zero-Drift Lean 4.36.0 Extraction Proofs

Across [`bench/verify/crypto/`](../bench/verify/crypto/), `AlienPrelude.lean` + **31** crypto Lean 4.36.0 files (**32** files / **1,440** public theorems total) prove **0 sorry**, **0 axiom**, **0 opaque**, **0 native_decide**, **0 macro**, `-DwarningAsError=true`, and 100% `#print axioms` auditing (`Init`/`Std` only, zero Mathlib):

- **11 directly extracted bridge modules (`alien-lean`):** `Field25519` (72 theorems), `Scalar25519` (23), `MlKemNtt` (57), `MlDsaNtt` (87), `P256` (53 incl. SafeGCD `divsteps_26_invariants`), `AesCt` (67), `Poly1305` (37), `ChaChaGhash` (55), `TlsQuicKeySchedule` (33), `TlsSansIo` (32: RFC 8446 HRR/mTLS/record/suite guards + QUIC RFC 9001 `bswap32` involution/injectivity), and `Noise` (28: Noise rev 34 64-bit `inc_nonce_pair` monotonicity/exhaustion, `bswap32` involution and 64-bit AESGCM word-pair injectivity, XX/IK/NK wire overheads).
- **Zero silent drift:** `make verify-crypto-lean` runs all 32 proof files in parallel (`sh/run-parallel`), runs **8/8** live extraction drift checks (`check-*-extraction.aln --check`), and runs **7/7** negative tamper checks confirming that hand-editing a single literal in an extracted Lean bridge fails the gate.

```bash
# Run all 32 crypto Lean 4.36.0 proof files in parallel + drift checks + tamper rejections:
VERIFY_JOBS=16 make verify-crypto-lean
```

---

## 4. Capability-Isolated Parsers, CVE Fuzzing & Static Footgun Linting

- **Static zero-capability isolation (`--caps none`):** **34** pure cryptographic and parser modules (ASN.1/DER, X.509/CRL, PEM, JWT/JWKS, AEAD, ECC, ML-KEM, ML-DSA, SLH-DSA, Noise rev 34, `crypto_safe`) compile under `--caps none --strict-types` -- the compiler statically rejects any filesystem, network, process, or FFI call inside them. Zero crypto symbols appear in a hello-world ELF (`HELLO_WORLD_CRYPTO_SYMS=0`).
- **Hostile-input CVE-class red-team suite:** [`tests/crypto/adversarial_cve_suite.aln`](../tests/crypto/adversarial_cve_suite.aln) runs **190** targeted CVE-class checks (DER/X.509/PEM/JWKS/TLS/QUIC parser abuse, algorithm confusion, IP-literal hostname rejection, negative timestamp fail-closed checks, Bleichenbacher padding, low-order points) plus **2,800** deterministic fuzz mutations across `-O1`, `-O2`, and 64 KiB GC stress.
- **Repo-wide static crypto footgun linter:** [`tests/crypto/crypto_footgun_audit.aln`](../tests/crypto/crypto_footgun_audit.aln) scans the repository for non-CT equality on auth tags/secrets, weak/legacy algorithms, clock-seeded RNG, `alg=none` bypasses, and unpinned TLS, while enforcing the 34-module `--caps none` invariant and Web Live binary-size budget (`752,168 <= 819,200 B`).

```bash
# Run the repo-wide static crypto footgun audit + 34-module --caps none check:
build/alien-run --lib-dir lib tests/crypto/crypto_footgun_audit.aln --caps
```

---

## 5. Post-Quantum by Default at Native Speed (+ Compact Wasm32)

- **Complete NIST post-quantum triad:** FIPS 203 ML-KEM (`lib/crypto_mlkem*.aln`), FIPS 204 ML-DSA (`lib/crypto_mldsa*.aln`), and FIPS 205 SLH-DSA (`lib/crypto_slhdsa*.aln`, all 12 SHA2/SHAKE parameter sets, Pure + Pre-Hash `HashSLH-DSA`, 344/344 bit-exact OpenSSL 3.5.9 differential checks). TLS 1.3 and QUIC negotiate `X25519MLKEM768` (`0x11EC`) by default with ML-DSA-44/65/87 certificate support.
- **Native throughput vs OpenSSL 3.5.9 & Go 1.27.3** (single-source [`bench/crypto/results.json`](../bench/crypto/results.json) & [`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), plus separate pinned measurements noted below):
  - **Core 16-workload suite (quiet pinned core 163, 11 interleaved rounds): faster than OpenSSL 3.5.9 on 15/16 (`1.06x-3.51x`) and faster than Go 1.27.3 on 14/15 (`1.18x-4.59x`), with SHA-NI hardware-floor parity on SHA-256 (`1,429` vs `1,425` OpenSSL [Alien faster 11/11 rounds] / `1,432 MB/s` Go [Go faster 10/11 rounds by about 0.2%], `1.00x`):** 5/5 PQC (`1.86x-3.51x` OpenSSL, `1.44x-4.59x` Go), 5/5 ECC (`1.06x-2.54x` OpenSSL, `1.18x-1.58x` Go), and AEAD & hashes (`1.08x-1.26x` OpenSSL on 5/6 and `1.21x-2.21x` Go on 4/5, plus SHA-256 parity at the `sha256rnds2` dependency-chain floor).
  - **11/11 = 100% TLS 1.3 SansIO, QUIC 1-RTT & Noise AESGCM workloads faster than OpenSSL 3.5.9 (`1.02x-2.09x`, quiet pinned core 163, 11 interleaved rounds):** 1-RTT X25519 (`3,378 ops/s`, `1.96x`), PQ `X25519MLKEM768` (`1,940 ops/s`, `1.64x`), HRR+cookie (`2,823 ops/s`, `1.77x`), mTLS PQ (`1,784 ops/s`, `2.09x`), 1200B/16KiB TLS 1.3 records across AES-128-GCM, AES-256-GCM, and ChaCha20-Poly1305 (`1.25x-1.96x`, verified by **7/7** live OpenSSL 3.5.9 `libssl` interop cases), QUIC 1-RTT 1200 B with cached AES-128-ECB HP (`2,161 MB/s`, `1.13x`), QUIC 1-RTT 16 KiB (`4,271 MB/s`, `1.02x`), and `Noise_XX_25519_AESGCM_SHA256` 10 MiB (`4,231 MB/s`, `1.07x`).
  - **6/6 protocol workloads faster than C/Go/Node/Python (`bench/crypto_proto`, 4 distinct quiet cores `163,19,161,165`, 11 interleaved rounds, 6/6 SHA-256 digests matched across all arms):** `age` 10 MiB (`7.49x` enc / `7.94x` dec vs C), `Noise` XX ChaChaPoly (`1.10x` 1k HS / `10.70x` 10 MiB enc+dec vs C), and Argon2id 64 MiB (`1.52x` `p=1` / `1.39x` `p=4` vs C).
  - **Separate pinned head-to-head measurements (outside `results.json` and `tls_results.json`):** `AES-256-GCM-SIV` **7,743 MB/s** (**22.6x** OpenSSL 3.5.9) and `SLH-DSA` (`1.22x-1.89x` OpenSSL 3.5.9).
- **Zero-bloat opt-in Wasm32 parity:** [`tests/crypto/wasm32_crypto_test.aln`](../tests/crypto/wasm32_crypto_test.aln) verifies bit-exact SHA-256 and **21** crypto transcript digests (including OpenSSL-pinned `noise-aesgcm` with 32-bit carry, arbitrary-IV AES-GCM, BLAKE2b, and legacy SHA-1/HMAC-SHA1) across native x86-64, `wasm32-web`, and `wasm32-wasi` (Node & Bun) with minimal `.wasm` name-section shaking and default-build budgets (`crypto_sha256` `46 KB`, `field25519` `85 KB`, HS256-only `webauth_hs256` `230 KB` with zero Ed25519/SHA-512/ECC symbols; compact-stripped `195 KB` raw / `79 KB` gz9).

---

## 6. One-Command Full Strict Verification

```bash
# Run all 8 verification steps (0 skips allowed in strict mode):
VERIFY_CRYPTO_STRICT=1 VERIFY_JOBS=16 make verify-crypto
# Verifies 32 Lean 4.36.0 files / 1,440 public theorems, 8 OpenSSL diff drivers, 2,476 CT-taint + 174 CT-leaf checks,
# 7/7 live OpenSSL 3.5.9 libssl interop cases, Wasm32 parity, and 34 pure --caps none modules.
```

For the full primitive-by-primitive assurance table, threat model, known gaps (including GC-string key lifetimes vs `SecretBuf` vaults), and external audit checklist, read [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md) and [`CRYPTOGRAPHY.md`](CRYPTOGRAPHY.md).
