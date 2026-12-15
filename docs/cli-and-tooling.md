# Alien CLI & Tooling Reference

This page is the complete operational reference for building, testing, compiling across all 12 targets (10 hosted native/Wasm32 plus 2 freestanding bare-metal), optimizing, formatting, rendering, profiling, and debugging Alien programs (including the Alien-native LSP `tools/scripts/alien-lsp.aln`, flamegraph profiler `tools/scripts/alien-flamegraph.aln`, and shrinking property tester `tools/scripts/alien-prop.aln`).

> **Related docs:** [README](../README.md) · [Language Guide](language-guide.md) · [Concurrency Guide](concurrency-guide.md) · [ACR Reference](ACR.md) · [API Reference](api-reference.md) · [Verification & Security](verification-and-security.md) · [Internals & Known Issues](internals.md) · [Benchmarks & Charts](benchmarks.md) · [AIR Spec](AIR.md)

## Table of Contents

- [Execution & Checking Tradeoff Continuum](#execution--checking-tradeoff-continuum)
1. [Building & Test Targets (`Makefile` & `build/alien-runner`)](#1-building--test-targets-makefile--buildalien-runner)
2. [Dependencies & Optional Tools](#2-dependencies--optional-tools)
3. [The `alien` CLI (`build/alien`)](#3-the-alien-cli-buildalien)
4. [Runtime Flags & Telemetry of Compiled Binaries](#4-runtime-flags--telemetry-of-compiled-binaries)
5. [Warm `AF_UNIX` Compile Daemon (`--daemon-*`, `--fast`, `--eval-fast`)](#5-warm-af_unix-compile-daemon---daemon----fast---eval-fast)
6. [Multi-File Incremental Builds (`alien-link` & XAO Cache)](#6-multi-file-incremental-builds-alien-link--xao-cache)
7. [Human Code-Review Rendering & Git Diffs (`alien-render`)](#7-human-code-review-rendering--git-diffs-alien-render)
8. [Formatting & Automatic Macro Discovery (`alien-fmt`)](#8-formatting--automatic-macro-discovery-alien-fmt)
9. [Standalone Toolchain Reference](#9-standalone-toolchain-reference)

---

## Execution & Checking Tradeoff Continuum

Alien lets you dial static checking, build latency, and optimization intensity across one language and runtime, from sub-millisecond exploratory scripting (`--eval-fast` / `--no-typecheck`) through default gradual typing and opt-in `--strict-types` to release SIMD binaries and mechanized Lean 4 proofs:

```text
--eval-fast / --fast  <->  --no-typecheck  <->  default gradual typing  <->  --strict-types  <->  --check-contracts / --verify-native / --verify (Lean 4)
```

- **1. Fast scripting / immediate launch:**
  - **Entrypoint / Flags:** `alien-run` (`#!` shebang, optional `--no-typecheck` or `--strict-types`) · `--eval-fast` · `--jit-aln`
  - **Typical Latency:** Warm W^X RPC (`--eval-fast`) or cached script
  - **Static Checking:** Optional `--no-typecheck` skips offline static typechecking & inference rounds while keeping syntax, arity, `!T` uniqueness, and `--caps`; `--strict-types` enforces full annotations
  - **Runtime & Codegen Profile:** Immediate W^X JIT or cached script launch; all runtime type/bounds/memory guards (`opt:*`, `tup:N`, `future`, `pvec`), `!T` checks, `--caps`, and sandbox limits stay active
- **2. Warm daemon AOT:**
  - **Entrypoint / Flags:** `--fast` (`-O1` / `-O2` / `--shake` / `--caps` / `--no-typecheck` / `--strict-types`)
  - **Typical Latency:** Warm `AF_UNIX` RPC, no compiler start-up
  - **Static Checking:** Full static checking by default, or per-request `--no-typecheck` / `--strict-types` in the `compile-v2` RPC
  - **Runtime & Codegen Profile:** Zero-fork standalone static ELF64 emitted by the persistent pure-Alien daemon
- **3. Fast dev `-O0` & default `-O1` AOT + full gradual typing:**
  - **Entrypoint / Flags:** `alien --file app.aln -O0` *(fast unoptimized dev compile)* or `alien --file app.aln` *(default `-O1`)*
  - **Typical Latency:** Sub-second cold (`-O0` skips AIR-H/AIR-L optimization passes and `--lib` leaf C-ABI clone search for fastest edit-compile-run turnaround; low-level compiler entries: `xa-compile-air-m4b-elf-o0`, `xa-compile-air-a64-to-elf-o0`, and `xa-compile-air-obj-cli -O0`)
  - **Static Checking:** Full unification typechecking: `(? T)` + flow narrowing, `(tuple ...)`, `(future T)`, `(values ...)` + typed `bind`/`lambda`, effect-polymorphic `(fn ... !e)`, parameterized containers, generic `struct`/`data`, `(def (name a b) ...)`, and `(type ...)` aliases
  - **Runtime & Codegen Profile:** Native ELF64 (or `--out-obj` / `--lib` / `wasm32`) with full runtime safety guards and zero libc (`-O0` rejects `--acr`, `--verify-ir`, `-g`, `--debug-prefix-map`, `--xao-cache`, `--auto-xao`, `--fast`, `--profile`, `--trace`, `--check-contracts`, `--caps`, `--no-shake`, `--freestanding`, and freestanding targets; use `-O1` or `-O2` with those flags)
- **4. Release `-O2` & `--strict-types`:**
  - **Entrypoint / Flags:** `alien --file app.aln -O2 --strict-types`
  - **Typical Latency:** Sub-second cold
  - **Static Checking:** `--strict-types` rejects unannotated user defs, explicit `any`/`t`, bare containers/generics/`fn`/`future`, and unconstrained untyped lambdas; full static typing enables type-assumed guard elision
  - **Runtime & Codegen Profile:** `-O2` AST rewrites (CSE, SRA, BCE, inlining), FBIP in-place reuse, known-closure specialization, and running GC-slot counts *(with `-O2 --no-typecheck`, type-assumed guard elision is conservatively disabled so runtime safety and `-O1 == -O2` guard parity hold)*
- **5. Contracts & formal verification:**
  - **Entrypoint / Flags:** `--check-contracts` for runtime checks; `--verify-native` or `--verify` for static proofs (optional `--opt` and `--strict-types`)
  - **Typical Latency:** `~4 to 6 ms` extract + prover
  - **Static Checking:** Mandatory static typechecking for proofs; `--verify-native` rejects `--check-contracts`
  - **Runtime & Codegen Profile:** Runtime contract guards, zero-dependency native proofs (`--verify-native`), or Lean 4 kernel-checked theorems (`--verify`)

---

## 1. Building & Test Targets (`Makefile` & `build/alien-runner`)

### Makefile Targets

If you already have a native `build/alien-compiler` (or set `BOOTSTRAP_BIN=/path/to/compiler`):

- **`make all`:**
  - Builds `build/alien-compiler` (**Stage-2 == Stage-3 fixed point**: Stage 1 via C Stage-0 VM, Stage 2 via Stage 1, Stage 3 via Stage 2; Stage 2 and Stage 3 are byte-identical).
  - Builds all 16 native tools (`build/alien*`) and incrementally re-renders changed `.aln` files into [`docs/rendered/`](rendered/) (pass `NO_RENDER=1` to skip rendering).
- **`make render-src`:** Incrementally re-renders changed modular `.aln` files (`src/xa_*.aln` excluding [`xa_compiler_all.aln`](../src/xa_compiler_all.aln), `tools/xa_*.aln`, `lib/*.aln`, `examples/*.aln`) into all 9 languages under [`docs/rendered/`](rendered/) via [`./tools/scripts/render-src.aln`](../tools/scripts/render-src.aln) (`RENDER_JOBS=4`; override with `$RENDER_LANGS` or `--langs`).
- **`make compiler`:** Builds `build/alien-compiler` from [`src/xa_compiler_all.aln`](../src/xa_compiler_all.aln), verifying exact byte-for-byte **Stage-2 == Stage-3**. Uses a SHA-256-checked `.build_cache` entry when present; pass `NO_CACHE=1` to bypass the cache and re-verify the fixed point.
- **`make build/alien-compiler-selftest`:** Builds the on-demand Linux selftest compiler (`build/alien-compiler-selftest`) by combining [`src/xa_compiler_all.aln`](../src/xa_compiler_all.aln) with the 17 compiler unit-selftest modules under `tests/compiler/selftest/` (keeping selftest fixtures out of the shipped `build/alien-compiler` binary and Stage-1/2/3 bootstrap). Built automatically by `make test`, `make check`, Linux `make test-mt`, `alien-test`, and `tk/resolve-selftest-compiler` (override with `SELFTEST_COMPILER=/path/to/bin`; on macOS, selftests dispatch via `tests/multi_target/darwin_portable_test.aln`).
- **`make compiler-fast`:** Incremental per-module `.xao` developer build (`build/alien-compiler-fast`) via `build/alien-link`. Uses `XAO_CACHE_DIR` (default `~/.cache/alien-xao`) and `XAO_WORKERS` (default `4`); `NO_CACHE=1` keeps linker intermediates in disposable scratch.
- **`make tools`:** Builds all 16 self-hosted native tools: `alien`, `alien-link`, `alien-eval`, `alien-air-eval`, `alien-opt`, `alien-test`, `alien-lean`, `alien-verify`, `alien-render`, `alien-fuzz`, `alien-ir-verify`, `alien-fmt`, `alien-run`, `alien-runner`, `alien-mvc`, `alien-pkg`.
- **`make assemble`:** Re-assembles [`src/xa_compiler_all.aln`](../src/xa_compiler_all.aln) from the 238 modules in `COMPILER_MODULES` (`218` core + `20` ACR; `~14 ms`). Run after editing any compiler module.
- **`make test`:** Builds `all`, then runs all 24 phases of `alien-test` (zero Python) plus `test-lib` ([`lib/`](../lib/)), tool self-tests (`alien-opt`, `alien-render`, `alien-ir-verify`, `alien-lean`, `alien-run`, `alien-runner`, `alien-fuzz`), and AIR/runtime/backend self-tests via `build/alien-runner`. Auto-generates `ALIEN_NODE_COOKIE` for TCP actor suites.
- **`make test-mt`:** Runs multi-target smoke checks (swarm selftest, seeded multi-target differential oracle, Win64 SIMD spill, and native macOS host/SDK checks on Darwin).
- **`make test-darwin-full`:** On Apple Silicon macOS hosts, runs a cold bootstrap verifying byte-exact Stage-2 == Stage-3 Mach-O objects, `alien-test --only 0`, `make render-src`, and portable `build/alien-test` suites.
- **`make test-lib` / `test-lib-fast`:**
  - Runs the [`lib/`](../lib/) package, scripting, and cross-library suites ([`./tests/run_pkg_test.aln`](../tests/run_pkg_test.aln) `all`: full mode runs `-O1`, `-O2`, and 64 KiB heap; `test-lib-fast` runs parallel `--fast` omitting `-O1` duplicates), plus Lean 4 extraction of [`path`](api-reference.md#path-libpathaln).
  - The opt-in ML suites have their own [test runner](../tests/ml/run_ml_tests.aln).
- **`make test-web`:** Runs the AlienWeb test suite (`tests/web/run_web_tests.aln $(WEB_TEST_ARGS)`).
- **`make test-mvc` / `test-mvc-fast`:** Runs the AlienMVC core, full-stack, and `alien-mvc` CLI test suites (`tests/mvc/run_mvc_tests.aln`; `test-mvc-fast` runs the parallel `--fast` tier).
- **`make test-db` / `test-dw` / `test-dw-stream`:** Runs the parallel AlienDB suites (`tests/db/run_all_db_tests.aln`), the AlienDW warehouse suite (`tests/run_pkg_test.aln dw`), or the C11 `rt_dw_stream` host test (`test-dw-stream`).
- **`make test-touch` / `test-browser` / `test-ml-cpu`:** Runs the consolidated AlienTouch (`tests/touch/run_touch_tests.aln`), AlienBrowser (`tests/browser/run_browser_tests.aln`), or parallel Alien-ML CPU fast (`tests/ml/run_ml_tests.aln --fast cpu`) regression suites.
- **`make ml-runtime`:** Builds the native Alien-ML host-device runtime (`alien-ml-rt` and `libalien_ml_rt.so`).
  - **PTX packing:** `make ml-runtime` runs [`tools/scripts/pack-ptx.aln`](../tools/scripts/pack-ptx.aln) through `build/alien-run` and compiles both binaries from a generated overlay (`ext/ml/build/ptx_z/`, with `MANIFEST.txt` and the `rt_ptxz_pool.h` blob registry) in which every large embedded PTX literal is an LZMA blob; [`ext/ml/rt_ptx_codec.h`](../ext/ml/rt_ptx_codec.h) decodes a registered blob only when its module is loaded (about 12 ms per decoded MB, once per module) and frees it right after `cuModuleLoadDataEx`, so each binary is about 10 MB instead of about 47 MB. The `ext/ml` sources stay unchanged; `ML_RT_PACK_PTX=0` builds them directly as plain C without the Alien toolchain, and toggling it rebuilds both binaries.
- **`make ml-mobile-runtime`:** Builds the [on-device ML runtime](ALIEN-ML-MOBILE-DESIGN.md)'s C11 executor objects (`build/ml_mobile/libampk.a`, the `full` profile: text + speech + vision sharing `ampk_ops_full_attn.c`, with `-DAMPK_SPEECH_STRONG=1 -DAMPK_VISION_STRONG=1` on the cold units) with contraction/fast-math off and no LTO. AArch64 hosts pin baseline ARMv8-A for every unit and `-march=armv8.2-a+dotprod` for DotProd (`-mcpu=generic` on Apple).
- **`make build-aln-tools`:** Builds the opt-in native [checkpoint, scorecard, and recommender CLIs and the batching model server](../tools/aln/README.md) under `build/aln/`.
- **`make test-aln-tools`:** Runs the native utilities on synthetic fixtures, runs the recommender engine's CPU self-test, and runs a live loopback CPU smoke of every model server endpoint. The engine builds require a C11 compiler, but no CUDA SDK or GPU.
- **`make alien-serve`:** Builds the standalone ACR OpenAI-compatible ML serving binary (`build/alien-serve` from `tools/ml/alien_serve.aln`).
- **`make ptx-check`:** Runs the optional CUDA PTX reproducibility and SASS register-spill audit (`verify-ptx-repro.aln` and `audit-all-ptx-sass.aln --fail-on-spill`).
- **`make test-ml-vulkan`:** Runs the Alien-ML Vulkan compute and runtime tests (`m13_vulkan_ml_test.aln`, `p8_vulkan_rt_test.aln`).
- **`make test-acr`:** Runs the [strict x86-64 ACR suite](../tests/acr/run-acr-tests.aln), covering green-actor scheduling, supervision, structured parallelism, HTTP/SSE, UDP/IPv6/DNS, non-blocking I/O, distributed nodes, TLS 1.3/HTTPS, WebSockets, gRPC/H2/QUIC, QoS, hot reload, stock parity, fail-closed CLI rejections, and scale.
- **`make test-acr-a64`:** Runs the [AArch64 ACR suite](../tests/acr/run-acr-a64-tests.aln). The runner finds `qemu-aarch64` in `/usr/bin`, `/bin`, `/usr/local/bin`, then `PATH`; override with `make test-acr-a64 QEMU_AARCH64=<path>` (or `--qemu <path>`).
- **`make bench-acr`:** Runs the head-to-head [ACR vs. stock OS-thread benchmarks](../bench/acr/run_acr_bench.aln). Requires GNU `/usr/bin/time` and a host that can create at least 1,001 OS threads for the stock fan-out arm.
- **`make check`:** Runs the consolidated full verification gate (`test` + `examples` + `test-db-mobile` + full domain `verify` + `stage0-smoke` in one run, non-mutating with `UPDATE_BENCH_DOCS=0`, zero duplicate work).
- **`make fuzz`:** Runs the pure-Alien differential fuzzer (`alien-fuzz`) with the live Lean 4 oracle.
- **`make examples`:** Compiles and runs the six core showcase programs in [`examples/`](../examples/) (auto-generates `ALIEN_NODE_COOKIE` for TCP examples). The ML showcases under [`examples/ml/`](../examples/ml/) and mobile demos under [`examples/touch/`](../examples/touch/) run separately.
- **`make bench`:** Runs the 7-language head-to-head Mini-Alien benchmark suite ([`./bench/run_bench.aln`](../bench/run_bench.aln): Alien `-O1`/`-O2` vs C, Rust, Go, Node.js, Erlang, and Python) and automatically updates benchmark charts and tables (`update-bench-docs`).
- **`make verify`:**
  - Runs Workload 5 Lean 4.36.0 extraction, core suite proofs, and live compiler gates (AIR x86-64 `-O1`/`-O2` encoding proofs, optimizer certificates, `seccomp-bpf` bytecode parity, x86-64 encoder over opcodes `0..272`).
  - Runs all subsystem Make prerequisites before [`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln): `verify-acr`, `verify-ml`, `verify-crypto`, `verify-mvc`, `verify-domains` (`verify-web-core`, `verify-wave6`, `verify-wave7`, `verify-wave75`, `verify-wave8`, `verify-db`, `verify-db-mobile`, `verify-media`, `verify-dw`, `verify-browser`, `verify-touch`, `verify-contracts` in parallel), `verify-os`, `verify-os-extract`, `verify-os-unified-extract`, `verify-alien-s-extract`, `verify-os-capstone`, `verify-alienfs`, `verify-aliennet`, `verify-alienboot`, `verify-alienhal`, `verify-interlock`, `verify-os-ui`, `verify-audio-rt`, `verify-game`, `verify-ml-mobile`, `verify-os-whole-access`, and `verify-alienvault`.
  - Updates benchmark charts and docs (`update-bench-docs`, skipped when `UPDATE_BENCH_DOCS=0`). **Needs only `lean` (zero `python3`); fails closed (exit 1) if `lean` is missing.**
- **`make verify-acr` / `verify-ml` / `verify-crypto-lean` / `verify-crypto` / `verify-mvc` / `verify-wave6`:**
  - `verify-acr` (`bench/verify/acr/*.lean`, 18 files), `verify-ml` (`bench/verify/ml/*.lean`, 5 files, including `ServingSafetyProofs.lean` and `RecSysProofs.lean`), and `verify-mvc` (`bench/verify/mvc/*.lean` + `bench/verify/privacy/*.lean`).
  - `verify-crypto-lean` (`bench/verify/crypto/*.lean`, 27 files with extracted provenance checks); `verify-crypto` adds MIR CT-taint audits, the [crypto footgun audit](../tests/crypto/crypto_footgun_audit.aln), strict pure-crypto import checks, and a Web Live binary-size budget.
  - `verify-wave6` checks the AlienWeb + AlienMVC security models in `bench/verify/web/AlienWebWave6Safety.lean` (`W6-M1..W6-M7`, fail-closed headline manifest). All run automatically under `make verify`.
- **`make verify-domains` / `verify-web-core` / `verify-db` / `verify-db-mobile` / `verify-media` / `verify-dw` / `verify-browser` / `verify-touch` / `verify-contracts`:**
  - Parallel single-file Lean 4.36.0 domain batch (`VERIFY_JOBS=16`) or individual domain gates (all run automatically under `make verify`):
  - Web: `bench/verify/web/AlienWebSafety.lean`, `AlienWebWave6Safety.lean`, `AlienWebWave7Safety.lean`, `AlienWebWave75Safety.lean`, `AlienWebWave8Safety.lean`.
  - DB & DW: `bench/verify/db/AlienDbSafety.lean` (356 public, frozen by `AlienDbSafetyContract.txt`) + `AlienDbExtractedProof.lean` (68 public theorems across 11 shipped `lib/db/*.aln` modules over `AlienDbExtracted.lean` with `AlienDbExtractedContract.txt`, clean-scope Lean contract re-check, extracted/prelude shadow rejection, and `check-db-extraction.aln` 0-drift gate; regenerate via `./bench/verify/run_verify.aln --db-extract`); `bench/verify/db_mobile/DbMobileProofs.lean` (50 public / 213 total Init-only executable model theorems covering obligations P1-P6, R2 `ext-bytes` bounds/owner/epoch/unmap-unlink lifecycle safety, `ADMH v1` HNSW `mmap` + CSR bounds, Wave P2-1b SIMD certifier/beam/tie-order soundness, `ADMS v2` 64 KiB block-CRC lazy reopen + single-session `VerifiedView` read domination + lazy bisect termination/bounds, `ADME v1` online DEK rotation crash/rollback safety, migration monotonicity & equi-join soundness, and full `ADMF` live-header parity: whole-row cell/row-granularity LWW join semilattice & schema-validated visibility, multi-table sync-message monotonicity & DB validity, executable bounded Merkle reconciliation pass with `children`/`keys`/`tooMany` fallback/`transfer`/`pause`/`resume`, whole-pass well-founded `passRankLt`, duplicate-free accepted prefix-request cost bound (`<= 17 * d` expanded + `<= 17 * d` `tooMany` = `<= 34 * d` total accepted prefix requests), first-transfer progress & multi-replica set-equality convergence, HLC monotonicity/invalid-stamp rejection/unconditional lenient ceiling/recovery, byte-driven read-tracing decoders matching shipped `ADML`/`ADMS` v1-v2/`ADMN`/`ADMQ`-`ADMR` (exact depth 1..8)/`ADMC` v1/`ADRS` v2/`ADMF`/`ADMH` v1 wire layouts with salted frame, CRC32C oracle bridges, and zero-copy `RowSegView` + `SearchSegView` + `VectorSegView` fail-closed bounds proofs, and concrete two-slot manifest Invariant-M engine transitions with non-sticky §6.8 read-only/low-storage gating, 12-log operational / 16-log ADMN limits, `activeLogSeq`-preserving checkpoints, `opSyncManifest` publication fence before commits/deletions, torn-manifest recovery proofs & exact crash-recovery replay); `bench/verify/media/MediaProofs.lean` (82 public / 169 total theorems covering P1-P21 over `MediaExtracted.lean` from `lib/png_geom.aln`, `lib/media_geom.aln`, `lib/jpeg_enc_geom.aln`, `lib/media_exif_geom.aln`, `lib/webp_vp8_enc_geom.aln`, `lib/webp_anim_enc_geom.aln`, `lib/media_meta_geom.aln`, `lib/media_tile_geom.aln`, and `lib/jpeg_thumb_geom.aln` with `MediaContract.txt`, clean-scope Lean contract re-check, and `check-media-extraction.aln` structural caller drift & 14-root isolation gate; regenerate via `./bench/verify/run_verify.aln --media-extract`), `bench/verify/dw/DwOptProofs.lean` (150 public / 159 total).
  - Browser, Touch & Contracts: `lib/browser/verify_sec_theorems.lean` (760 public / 781 total; 850 public / 871 total with 81 extracted from `verify_sec.aln` and 9 from `verify_sec_v18.aln`), `lib/touch/verify_touch_theorems.lean` (475 public / 504 total, Init-only), and `bench/verify/contracts_demo.lean` (freshness diff vs `contracts_demo.aln` + 114 public).
- **`make verify-wave7`:** Kernel-checks the [AlienWeb compression and cache proof models](../bench/verify/web/AlienWebWave7Safety.lean) with Lean 4.36.0, checks the whole model prefix against its SHA-256 pin, checks the theorem manifest and vector drift, and audits axioms for every public theorem (also run by `make verify`).
- **`make verify-wave75`:** Kernel-checks the [AlienWeb range and Early Hints proof models](../bench/verify/web/AlienWebWave75Safety.lean) (`W75-M1..W75-M3`: **49 public / 50 total** theorems covering RFC 9110 `HEAD`, byte-range/`If-Range`/bounded slicing, and RFC 8297 `103 Early Hints`) with explicit `#print axioms` (also run by `make verify`).
- **`make verify-wave8`:** Kernel-checks the [AlienWeb LivePatch, auth, and Brotli proof models](../bench/verify/web/AlienWebWave8Safety.lean) (`W8-M1..W8-M5`: **294 public / 379 total** theorems) with Lean 4.36.0, enforcing canonical path, Init-only imports, whole-prefix SHA-256 pinning, non-vacuity witness mapping, vector drift (`--gen-w8-vectors --check`), and explicit `#print axioms` (also run by `make verify`).
- **`make verify-os`:** Runs the Init-only Lean 4.36.0 gate for AlienOS Layer-0 (`bench/verify/os/*.lean`, 6 modules, **215 public / 389 total** theorems, 100% `#print axioms` audited) plus `--verify-native` and `--verify` extraction of `bench/verify/os/os_spec_extract.aln` via [`tests/run_os_formal_test.aln`](../tests/run_os_formal_test.aln) (`--require-lean`; fails closed exit 1 without `lean`). See [AlienOS Layer-0 Formal Verification](ALIEN-OS-FORMAL.md).
- **`make verify-os-extract`:** Runs [`tests/run_os_extract_lean_test.aln`](../tests/run_os_extract_lean_test.aln) `--require-lean`: re-extracts `bench/verify/os/extract/ExtractedS1.lean` from `tests/alien_s_os_selftest.aln` via [`tools/os_lean_extract.aln`](../tools/os_lean_extract.aln) `--check` (0-byte drift), scans all 3 modules, builds with `lean -DwarningAsError=true`, and audits `#print axioms` (see [AlienOS Extracted-Code & SMP Proofs](ALIEN-OS-FORMAL-EXTRACT.md)).
- **`make verify-os-unified-extract`:** Runs [`tests/run_os_unified_extract_test.aln`](../tests/run_os_unified_extract_test.aln) `--require-lean`: re-extracts `bench/verify/os/extract/ExtractedUnified.lean` directly from `examples/alien_os/unified_x64/{kernel_emit,virtio_gpu_input,capstone_leaves,capstone_net_leaves}.aln` via [`tools/os_unified_extract.aln`](../tools/os_unified_extract.aln) `--check` (0-byte drift plus tail and mid-file semantic mutation rejection), statically scans both modules, builds `ExtractedUnified.lean` and `UnifiedRefinementProofs.lean` (**49 public / 80 total** Init-only theorems covering Cap32 one-shot & unconditional ABA non-forgery, C6a `capstone_consent_mint_admit_sound`, VirtIO-GPU trusted-overlay isolation, linear moved-page IPC & `upt_*`, and D4a 8/16-bit VirtIO/IOAPIC bounds safety) with `lean -DwarningAsError=true`, and audits `#print axioms` 1-to-1 on every public theorem (see [AlienOS Extracted-Code & SMP Proofs](ALIEN-OS-FORMAL-EXTRACT.md)).
- **`make verify-alien-s-extract`:** Runs [`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln) `--alien-s-extract`: verifies byte-exact freshness (`build/alien-lean --alien-s ... --check`) across `bench/verify/alien_s/{AlienSModel,ExtractedA64Hal,ExtractedRuntimeLeaves,ExtractedIsrAtomics,ExtractedAlienFsS2}.lean`, compiles all 9 Init-only Lean 4.36.0 modules (`bench/verify/alien_s/*.lean`, **156 public / 303 total** theorems covering all 13 AArch64 HAL leaves, 5 `(attrs isr)` atomic spinlock/counter leaves, 4 standalone portable runtime leaves, and all 7 AlienFS S2 data-plane leaves from `bench/alien_os/alienfs_s2_leaves.aln`) under isolated `LEAN_PATH` with `-DwarningAsError=true`, and audits `#print axioms` plus SHA-256 statement pins 1-to-1 on every public theorem (also run by `make verify`; see [Typed Alien-S](ALIEN-S.md)).
- **`make verify-os-capstone`:** Runs [`tests/run_os_capstone_verify_test.aln`](../tests/run_os_capstone_verify_test.aln) `--require-lean`: checks 0-drift extraction of `ExtractedUnified.lean`, emits and verifies all 4 `C11..C13` extracted pure decision-model leaves through `build/alien-ir-verify --strict-unpriv` on both x86-64 and AArch64, verifies structural 1-to-1 `CAP_SVC_TABLE`/`CAP_POLICY_C5_SUMMARY`/`CAP_NET_GRANTS` and `kernel.h`/`kcapstone.h` `OBJ_*` (`0..14` + `OBJ_DOM`) parity, scans and compiles [`bench/verify/os/OsCapstoneBridge.lean`](../bench/verify/os/OsCapstoneBridge.lean) (**100 public / 120 total** Init-only theorems covering `C1..C10` kernel-linked leaves, direct Boot Stage-1 `AOSC`/`AOSSLOT1`/Root-3/egress & `IpcDesc32` proofs, `C4b` AlienNet leaf parity, `C5` policy join + `OBJ_KEYSTORE = 14` disjointness, `C6a`/`C6b` consent & export admission with post-burn/replay and mutation witnesses, `C7` dial/export SSRF impossibility, `C8..C10` vTPM 2.0 / KeystoreCap / AOSKBLK1 CoW / C-PQ1 hybrid signature soundness, `A64-C8..C11` `AOSFLR1` pure dual-mirror selection model, extracted `a64_pte_*` three-state algebraic disjointness, sequential ASID/generation slot model, floor-advance admission predicate invariants, and `C11..C13` extracted pure decision-model leaves: `C11` `cap_v21_afs_flow_admit` modeling `docs/ALIEN-FS-HW-STORAGE-DESIGN.md` Section 2.2 store-fence / client-op gating in `kcapstone_afs.inc` and the `docs/ALIEN-FS-PROVEN-ACCESS-DESIGN.md` Section 3.1 write-down / sink-confinement / reply taint-fold half (not full Rule A3(a)-(d)), `C12` `cap_aosw1_snap_admit` as an abstract whole-OS provenance decision model complementing `tools/os_whole_audit.aln` (`os-wc-coherent-p` / `os-wc-epoch-step-ok`) and `kkeystore.c`/`ktpm.c` PCR-12 closure invariants, and `C13` `cap_a64_boot_admit` / `cap_a64_quarantine_latch` mirroring `examples/alien_os/unified_a64/{kernel_a64.c,virtio_mmio_a64.c}` Slot A/B, `AOSFLR1`, and permanent Stage-1 DMA fault-quarantine latching) with `lean -DwarningAsError=true`, and audits `#print axioms` 1-to-1 on every public theorem (also run by `make verify` and `make check`; see [AlienOS Capstone V2 Integration Design](ALIEN-OS-CAPSTONE-DESIGN.md)).
- **`make test-os-capstone-v21`:** Runs [`tests/run_os_capstone_v21_test.aln`](../tests/run_os_capstone_v21_test.aln) `--require-kvm`: verifies the AlienOS Capstone V2.1 live KVM vTPM 2.0 CRB MMIO transport, CLI validation, 12-command wire builder & HMAC round-trip checks, S0->S6 provisioning & cold reboot, CRB transport spike, NEG-10a..NEG-13 fault injection, KeystoreCap & AES-256-GCM-SIV AOSKBLK1 CoW lifecycle, real in-guest `CAPSTONE_PQ_STAGE1=1` ML-DSA-65 hybrid signatures (`NEG-13`), CAP-B4 timings, and `tools/os_capstone_pack.aln --verify-fs-region --aosk-key`.
- **`make test-os-capstone-pq`:** Runs [`tests/run_os_capstone_v21_test.aln`](../tests/run_os_capstone_v21_test.aln) `--pq --require-kvm`: builds `unified_pq.elf` (`CAPSTONE_PQ_STAGE1=1`) linked against the `--strict-unpriv`-verified `mldsa65-leaf.x64.S` (`20/20` leaves, `0` SSE/AVX/MMX/x87 instructions, link-time fail-closed gate without the PQ leaf) and executes the full live KVM `NEG-13` real-leaf matrix (positive S0->S6 + cold S6 reboot, PCR 13 `pq_stage1_active=1`, `bad_sig_flip`, `bad_pq_sig`, `bad_pq_ctx`, `wrong_role_only`, `dup_key_vv`, `dup_key_vi`, unchanged `TPM_H_CTR_SVN`, and `mixed_role`).
- **`make test-os-capstone-aosw1`:** Runs [`tests/run_os_capstone_aosw1_test.aln`](../tests/run_os_capstone_aosw1_test.aln) `--require-kvm`: builds fresh `unified.elf`, `kvm_unified`, and all 6 Ring-3 Capstone ELFs in an auto-cleaned temporary directory, boots live 4-vCPU Capstone KVM (`V1 --floor-file` and `V2.1 --tpm-file`), parses live transcript fields (`svn`, `floor`, `space3_oid`, V2.1 `eff_svn`/`tpm` provisioning, VirtIO IRQ counters, and live `ERR_ROLLBACK`/`ERR_TPM_TAMPERED`/downgrade markers), combines them with the verified Capstone policy model to emit canonical `AOSW1` and `AOSWS1` artifacts, and audits them with [`tools/os_whole_audit.aln`](../tools/os_whole_audit.aln) for 0-error acceptance, deterministic manifest generation, and fail-closed `ERR_WOS_*` rejection on rollback, TPM tamper, downgrade, containment, flow, device ceiling, and stale-epoch mutations.
- **`make test-os-capstone-aosw3`:** Runs [`tests/run_os_capstone_aosw3_test.aln`](../tests/run_os_capstone_aosw3_test.aln) with `--require-kvm`. It boots and cold-reboots a 4-vCPU Capstone V2.1 guest, binds a digest of the local TPM boot transcript to an `AOSW3` manifest with static V3 policy, checks deterministic certificate emission for that manifest, and verifies exact rejection codes for the negative manifests. This does not attest runtime enforcement of the V3 policy.
- **`make test-os-capstone-aosw4`:** Runs [`tests/run_os_capstone_aosw4_test.aln`](../tests/run_os_capstone_aosw4_test.aln) with `--require-kvm`. It boots and cold-reboots a 4-vCPU Capstone V2.1 guest (verifying export content replay, `space3_oid` 1->2, and persisted TPM state hashes), runs [`tools/os_whole_audit.aln`](../tools/os_whole_audit.aln) `--require-v4` with independent host pins (`--expect-policy-digest`, `--expect-anchor`, `--expect-boot-pair`, `--expect-step-sha256`), checks byte-exact certificate emission and row-deletion rejection, kernel-verifies all 3 emitted Lean 4.36.0 theorems (`wos_v4_digest_and_anchor_pinned`, `wos_v4_boot_step_sound`, `wos_v4_domains_all_closed`), and verifies all 17 hostile mutation cases.
- **`make test-os-capstone-dyn-pkg`:** Runs [`tests/run_os_capstone_dyn_pkg_test.aln`](../tests/run_os_capstone_dyn_pkg_test.aln) with `--require-kvm`: verifies dynamic signed package admission, install, and execution over the live 4-vCPU Capstone V2.1 guest.
- **`make test-alienfs`:** Runs [`tests/run_alienfs_test.aln`](../tests/run_alienfs_test.aln): verifies AlienFS golden vectors, HAL D1/D2(`i..l`), NOR crash/rollover, CoW/PolicyFloor/GC, broker sink-16 & transport handoffs, fast append-only logs, Stage-2 compaction, `FsService` coordinator, and the AlienPic T1 demo.
- **`make test-alienfs-hw-storage`:** Runs [`tests/run_alienfs_hw_storage_test.aln`](../tests/run_alienfs_hw_storage_test.aln). It first compiles both opt-in modules for real (not just `--check-only`) with `--caps none --strict-types` and runs a caps-free NOR lifecycle smoke. It then tests read-only `AOSEJ2` replay and `AOSW1` evidence over captured media and runs the simulated writable NOR/NAND lifecycle: qualified admission, authorized and restartable `FORMAT`, authorized genesis, permit-bound two-phase promotion, stepwise journal rotation and power-cut recovery. Stores that need metadata repair or encrypted Step C mount read-only as maintenance-required. It prints `[SKIP]` lines for the missing flash release evidence, Capstone and footprint gates and ends with `[PASSED-WITH-SKIPS]`; a local pass is never release acceptance.
- **`make test-alienfs-hw-storage-release`:** Runs [`tests/run_alienfs_hw_storage_test.aln`](../tests/run_alienfs_hw_storage_test.aln) with Layer-1 software-certification flags `--require-flash --require-kvm --require-footprint`: verifies Lean 4.36.0 `OsFsFlashJournalSafety.lean` (`EJ1..EJ8`, `-DwarningAsError=true`, `100% #print axioms`), deterministic exhaustive HAL v2.6 Section 5 BFS model check (`run_flash_journal_model_check.aln --check`, `3/3` mutants killed), mechanically derived transitive D2 ratification manifest (`flash_journal_d2_manifest.json`, externally pinned SHA-256), real native `-O2` host-native measurement-only linked peak RAM (`alienfs_hw_storage_ram.aln --check`), live 4-vCPU x86-64 Capstone Ring-3 AlienFS service + 24/24 strict MIR + `qemu-aarch64` leaf parity (`run_os_capstone_test.aln --require-kvm --afs-only`), and freestanding `x86_64-none` & `aarch64-none` fixture + Layer-1 `T0` 4-root leaf ELF audits (`run_alienfs_footprint_test.aln`). Physical SPI-NOR/NAND silicon bench qualification (`--require-silicon-qual`) and full 4-profile bare-metal QEMU TCG execution (`--require-baremetal-qemu`) remain separate fail-closed Layer-2 deployment flags; unknown flags exit `2`.
- **`make test-alienfs-modularity`:**
  - Runs [`tests/run_os_fs_modularity_test.aln`](../tests/run_os_fs_modularity_test.aln) (`--require-git-base`): verifies compiler-exact 6-profile transitive import closures (`T0`, `T1`, `T1-Enc`, `T2`, `T3-Wasm`, `T3-HW`) plus the Desktop FS / sync roots (`T3-Wasm-Desktop`, `T2-Sync`, `T3-HW-Sync`) and per-module import/LOC boundaries for `os_fs_desktop` and `os_fs_net_sync`, negative forbidden-import and multi-hop/dotted/unresolved probes, zero-crypto & zero-`!actors` audits (including git diff/status check), and linked x86-64 ELF + `wasm32-web` artifact deltas via [`examples/alien_os/embedded/build_embedded.aln`](../examples/alien_os/embedded/build_embedded.aln).
  - Override the comparison base via `ALIENFS_MODULARITY_BASE_REF=<ref>` (defaults to `origin/main`; requires a usable merge base in Git checkouts; source archives without `.git` skip only the Git audit unless an explicit base ref is set).
- **`make test-alienfs-extensions`:** Runs [`tests/run_alienfs_extensions_test.aln`](../tests/run_alienfs_extensions_test.aln): verifies the opt-in AlienFS extensions (`os_fs_crypto`, `os_fs_crypto_aosk`, `os_fs_query`, `os_fs_sync`, `os_fs_compat`).
- **`make test-alienfs-desktop-sync`:** Runs [`tests/run_alienfs_desktop_sync_test.aln`](../tests/run_alienfs_desktop_sync_test.aln) (runs Node >= 24 Wasm32 E2E automatically when supported Node is present, printing `[SKIP]` when Node is absent or `< 24`; pass `ALIEN_REQUIRE_NODE=1 ... --require-node` to fail closed):
  - A source-level strict-typing gate on `lib/os_fs_desktop.aln` and `lib/os_fs_net_sync.aln` (zero explicit `any`, fully typed `def`/`def-`/`lambda`/`struct` forms, self-tested against a planted violation) plus `--caps none --check-only`. The compiler's own `--strict-types` pass stops at legacy `any` fields in imported dependencies, so it cannot certify these modules by itself.
  - Pure Desktop AlienFS lifecycle, revocation, quarantine, and media mount fixtures.
  - `AOSYNC1` codecs and the independent receiver state machines (unsolicited, pipelined, and partial-EOF frames, FINAL placement, multi-fragment manifest continuity).
  - The in-process `AOSYNC1` session over paired AlienNet brokers on `T2` and `T3` stores: supervisor-paired binding roles, HELLO/HELLO-ACK cross-checks, lockstep CID rounds, canonical `MSG-ERROR`, frame cap and per-frame deadline, Step-0 admission, in-process reconnect (fresh broker, pipe, and nonce required), proposal and receipt persistence callbacks, journal-reconstructed receiver gate, lost-ACK re-ACK, equivocation, supervisor CAS, abandonment, and peer reset. Live TLS and socket transports are out of scope for the fixture.
  - Node Wasm32 E2E: exact ABI signatures and memory limits, peak linear memory, kernel clock and watchdog fences, the JS delivery fence (live kernel lock and destination checks), OPFS/IDB crash recovery through mock backends with a flush durability model, degraded-slot repair, and the automatic security-fence double write.
- **`make test-os-desktop-browser`:** Builds the desktop bundle, runs the interactive Chromium journey in [`tests/web/desktop_e2e_test.mjs`](../tests/web/desktop_e2e_test.mjs), then runs [`tests/web/desktop_fs_sync_e2e.mjs`](../tests/web/desktop_fs_sync_e2e.mjs) `--browser-only --require-browser` (strict IndexedDB CAS, write-ahead intent and reload durability, cross-tab Web Lock `ERR_BUSY`, and Dedicated Worker OPFS). It fails when Node, Playwright, or Chromium is unavailable instead of reporting a skip.
- **`make test-alienfs-footprint`:** Runs [`tests/run_alienfs_footprint_test.aln`](../tests/run_alienfs_footprint_test.aln). Checks static ELF layout, exact fixture bytes, strict MIR, the publication schema, and negative audits. It does not qualify the AlienFS tiers or execute a system image.
  - To retain local evidence, run `build/alien-run --lib-dir lib examples/alien_os/embedded/freestanding_footprint.aln --audit-fixtures DIR` with a new directory. AArch64 uses `AARCH64_CLANG` and `LLD` overrides if set; they must be safe absolute executable paths.
  - Pass `--base-ref REV` to the test script to check fenced compiler, crypto and workflow paths against a pinned revision, including local changes.
  - `build_embedded.aln --json --freestanding` and `alienfs_bench.aln --freestanding` refuse to publish incomplete profile inventories. `alienfs_bench.aln --check --freestanding` requires structured records in the snapshot; it does not verify system execution.
- **`make bench-alienfs`:** Runs [`bench/alien_os/alienfs_bench.aln`](../bench/alien_os/alienfs_bench.aln): measures Native `x86-64 -O2` and Wasm32 Node v24 latencies across all 9 Section 6.2 AlienFS operations plus `T0`/`T1`/`T1-Enc` footprint deltas and five Typed Alien-S S2 data-plane leaves ([`alienfs_s2_leaves.aln`](../bench/alien_os/alienfs_s2_leaves.aln)) against GCC `-O3` baselines ([`alienfs_c_ref.c`](../bench/alien_os/alienfs_c_ref.c); exact parity, negative and tamper probes, `alien-ir-verify --strict-unpriv` on x86-64 and AArch64; `--check` reruns this gate), refreshing `bench/alien_os/alienfs_results.json` and `bench/alien_os/alienfs_bench_{light,dark}.svg`.
- **`make verify-alienfs`:**
  - Runs [`tests/run_os_access_test.aln`](../tests/run_os_access_test.aln) `--require-lean`, `make test-alienfs`, `make test-alienfs-extensions`, [`tests/run_alienfs_wasm_test.aln`](../tests/run_alienfs_wasm_test.aln), [`bench/alien_os/alienfs_bench.aln`](../bench/alien_os/alienfs_bench.aln) `--check`, **and** [`tests/run_os_fs_modularity_test.aln`](../tests/run_os_fs_modularity_test.aln) (passing `--base-ref` only when `ALIENFS_MODULARITY_BASE_REF` is set; see [AlienFS & Proven Access Specification](ALIEN-FS-PROVEN-ACCESS-DESIGN.md)).
  - Verifies runtime parity for `A1..A16` / `W1..W6c`, `AOSP1`/`AOSBS1` golden digests, byte-exact freshness of `AlienOsAccessCert.lean`, negative mutation tests, all 4 Init-only Lean 4 modules (`OsAccessExtracted`, `OsAccessSafety`, `OsAccessObligations`, `AlienOsAccessCert`) via `run_verify.aln --verify-acr-file`, core and opt-in extension suites, T2/T3-Wasm/T3-HW deployment roots + Node v24 OPFS/IDB persistence E2E, benchmark SVG/JSON freshness, and all 6 modularity profiles (`T0`, `T1`, `T1-Enc`, `T2`, `T3-Wasm`, `T3-HW`).
- **`make test-os-whole-access` / `make verify-os-whole-access`:**
  - [`tools/os_whole_audit.aln`](../tools/os_whole_audit.aln) checks the repository tables of all five tiers (`--canonical`) or an `AOSW1`, `AOSW2`, or `AOSW3` manifest (`--manifest`). `--require-v3` rejects older manifest versions. The auditor reports `ERR_WOS_*` findings and can emit or byte-check a Lean certificate (`--emit-lean`, `--check`).
  - Options are parsed once: an unknown switch, a missing/empty or duplicated operand, or an incompatible combination (for example `--canonical` with `--manifest`, `--emit-lean` with `--check`, or an `--app` that names no app) exits `2`; `--snapshot` with a manifest runs only after the manifest passes its range checks; `--app NAME --emit-lean` writes the per-app `AlienOsWholeSystemCert_<app>` certificate with exactly that app's theorems.
  - `make test-os-whole-access` runs [`tests/run_os_whole_access_test.aln`](../tests/run_os_whole_access_test.aln) with `--no-lean` (Lean is never invoked, even when installed): kernel discipline, the allocation-free parsed AIR-L call graph and scalar parity, the zero-edit set, the auditor's canonical passes, negative manifests and snapshots, the proof driver's Lean-free structure and Appendix C inventory checks, and the `T0`/`T1`/`T1-Enc` 0 B modularity gate (compiler-exact import closures plus byte-identical linked builds with and without the composed modules).
  - `make verify-os-whole-access` adds `--require-lean`: exact Lean 4.36.0, `run_verify.aln --verify-acr-file` on the [V1](ALIEN-OS-PROVEN-ACCESS-COMPOSED-DESIGN.md), [V2](ALIEN-OS-WHOLE-ACCESS-V2-DESIGN.md), and [V3](ALIEN-OS-WHOLE-ACCESS-V3-DESIGN.md) modules, and zero-drift extraction of the 44 composed roots. It runs 12 proof mutations and 2 independent obligation mutations, compiles emitted certificates, and byte-checks the canonical certificate.
- **`make test-os-vault` / `make verify-alienvault`:** Verifies the AlienKey Credential Vault & Blind Agent Auth v1 decision kernel (`lib/os_vault_access.aln`, 18 extracted roots), stateful v1 kernel (`lib/os_vault_sm.aln`), v2 decision kernel (`lib/os_vault_v2_access.aln`, 11 extracted roots), stateful v2 kernel (`lib/os_vault_v2_sm.aln`), v2.1 PQ hybrid decision kernel (`lib/os_vault_pq_access.aln`, 7 extracted roots `PQ-0..PQ-6`), and extended surfaces decision kernel (`lib/os_vault_ext_access.aln`, 3 extracted roots `EXT-1..EXT-3`), canonical `AOSVLT1`/`AOSVLT2`/`AOSVP1` codecs and `VV1..VV10` validator (`lib/os_vault_{ui_abi,abi,profiles,store_v2}.aln`), companion-subsystem live adapters (`lib/os_vault_{whole,browser_v17,browser_v18,ks,wl,kvm_tpm}_bridge.aln`, `lib/os_vault_tls13.aln`, `lib/os_vault_ssh.aln`, standalone CLI `tools/alienkey.aln`), v2 import/export, COSE hardware unlock/`UV=1` Passkeys (`create()` + `get()`), `AOSVLTSYNC1`/`AOSRLY1` & `AOSVLTSYNC2` hybrid `ML-KEM-768 + ML-DSA-65` multi-device sync (`lib/os_vault_{import,hw_uv,sync,sync_relay,pq_sync}.aln`), 70+ single-check mutants, 8-suite byte-mutation fuzzer (`tests/run_os_vault_fuzz_test.aln`), independent OpenSSL 3.5.9 interop, 0 B headless/Stage-1/Browser-Cold modularity (`tests/run_os_vault_modularity_test.aln`), and 15 Init-only Lean 4.36.0 proof files under `bench/verify/vault/` (`OsVaultExtracted`, `OsVaultLockDag`, `AlienOsVaultCert`, `OsVaultSafety`, `OsVaultObligations`, `OsVaultSmExtracted`, `OsVaultStateSafety`, `OsVaultV2Extracted`, `OsVaultV2Safety`, `OsVaultV2SmExtracted`, `OsVaultV2StateSafety`, `OsVaultPqExtracted`, `OsVaultPqSafety`, `OsVaultExtExtracted`, `OsVaultExtSafety`, `V1..V20`, `S1..S6`, `V2_1..V2_17`, `VS1..VS8`, `PQ1..PQ11`, `EXT1..EXT15`, 184 public / 225 total theorems, `0 sorry`, `#print axioms` audited; see [AlienKey Vault Design](ALIEN-OS-VAULT-DESIGN.md), [AlienKey v2 Amendment](ALIEN-OS-VAULT-V2-DESIGN.md), and [AlienKey v2.1 PQ Hybrid Amendment](ALIEN-OS-VAULT-V2-PQ-DESIGN.md)).
- **`make verify-alienboot`:**
  - Runs [`tests/run_os_boot_access_test.aln`](../tests/run_os_boot_access_test.aln) `--require-lean`, [`tests/run_os_boot_sm_test.aln`](../tests/run_os_boot_sm_test.aln) `--require-lean`, and [`tests/run_os_boot_m5_sm_test.aln`](../tests/run_os_boot_m5_sm_test.aln) `--require-lean`: checks all Appendix D witnesses against the 24 decision roots of [`lib/os_boot_access.aln`](../lib/os_boot_access.aln), stateful extraction of `lib/os_boot_sm.aln` (`OsBootSmExtracted.lean`) backing 68 theorems across `OsBootCtlSafety.lean` (19), `OsBootCommitSafety.lean` (17), `OsKeystoreSafety.lean` (17), and `OsInitSafety.lean` (15), plus post-v1 extraction of `lib/os_boot_m5_sm.aln` (`OsBootM5SmExtracted.lean`) backing `OsBootM5Safety.lean` (47) (0 `sorry`, audited via `run_verify.aln --verify-acr-file`, column-0 targeted mutant gates, and live production caller links across `os_boot_ctl`, `os_boot_commit`, `os_keystore`, `os_init`, `os_keystore_user`, `os_pkg_install`, and `os_boot_ops_v2`).
  - Verifies `AlienOsBootCert.lean` freshness against [`lib/os_boot_cert.aln`](../lib/os_boot_cert.aln) and all 4 Init-only Lean modules (`OsBootAccessExtracted`, `OsBootAccessSafety`, `OsBootAccessObligations`, `AlienOsBootCert`; `--alienfs-extract` regenerates extracted AlienOS modules in place).
  - Runs [`tests/run_os_bpk_codec_test.aln`](../tests/run_os_bpk_codec_test.aln): Appendix C boot-pkg codec vectors ([`os_boot_codec`](../lib/os_boot_codec.aln), [`os_boot_blob`](../lib/os_boot_blob.aln), [`os_boot_sig`](../lib/os_boot_sig.aln), [`os_boot_kdf`](../lib/os_boot_kdf.aln), [`os_boot_policy`](../lib/os_boot_policy.aln)), BlobRef parity, hybrid signature/framing negatives, KDF parity, v1 fixture, and [`tools/scripts/alien-pkg.aln`](../tools/scripts/alien-pkg.aln) end to end.
  - Runs [`tests/run_os_vboot_test.aln`](../tests/run_os_vboot_test.aln): [`lib/os_boot_ctl.aln`](../lib/os_boot_ctl.aln) (Appendix C/B.7 checks, ledgers, selection table, Stage 1 and kernel transitions, dual-mirror crash cuts, `BootBackend` over `SimMedia` NOR fault injection, `FloorPort`, and anchor-copy planner) plus [`lib/os_keystore_be.aln`](../lib/os_keystore_be.aln) and [`lib/os_keystore_sim.aln`](../lib/os_keystore_sim.aln) (Section 6.6 writer table, checked 64-bit unsigned counter math, freshness prepare/commit, and indeterminate freeze reconciliation).
  - Runs [`tests/run_os_keystore_tpm_s1_test.aln`](../tests/run_os_keystore_tpm_s1_test.aln): [`lib/os_keystore_tpm_wire.aln`](../lib/os_keystore_tpm_wire.aln) and [`lib/os_keystore_tpm_s1.aln`](../lib/os_keystore_tpm_s1.aln) (Appendix B.12 pinned NV Names for 163/179/195-byte profiles, CS-7 `KDFa` and `ct-eq` HMAC verify, Section 6.2 (i)-(v), 10-step `PROVISION` crash cuts, and `Unseal` + PCR 12 close over an in-process TPM 2.0 emulator; live external `libtpms` certification runs in `run_os_keystore_tpm_sim_test.aln` and `run_os_bpk_m5_tpm_sim_test.aln` below).
  - Runs [`tests/run_os_stage1_commit_test.aln`](../tests/run_os_stage1_commit_test.aln): Appendix B.13 `BootHandoff`/secret-page codecs, Section 6.5 static `ET_EXEC` ELF64 admission, [`lib/os_boot_commit.aln`](../lib/os_boot_commit.aln) (`StoreStatusWord`, `HealthToken`, `C2..C6`/`R0`, phase-2 formatter), and [`examples/alien_os/boot_stage1/stage1.aln`](../examples/alien_os/boot_stage1/stage1.aln) end-to-end Steps 0..10.
  - Runs [`tests/run_os_keystore_tpm_test.aln`](../tests/run_os_keystore_tpm_test.aln) and [`tests/run_os_keystore_test.aln`](../tests/run_os_keystore_test.aln): [`lib/os_keystore_tpm.aln`](../lib/os_keystore_tpm.aln) runtime TPM 2.0 `MODE-VENDOR` sessions, pacing, hostile-transport freeze, and `os_hal_rot_drv` bridge, plus [`lib/os_keystore.aln`](../lib/os_keystore.aln) `KeystoreCap` broker, opaque `crypto_safe` key hierarchy, Root 21/`ONESHOT`, `BootOutcome`, and Section 8.6 `AoskAnchor`/genesis.
  - Runs [`tests/run_os_init_test.aln`](../tests/run_os_init_test.aln): [`lib/os_boot_policy.aln`](../lib/os_boot_policy.aln) + [`lib/os_boot_policy_wire.aln`](../lib/os_boot_policy_wire.aln) authoritative `AOSP1`/`AOSN1`/`AOSH1`/`AOSD1` companion decoders and cross-policy validators, [`lib/os_init.aln`](../lib/os_init.aln) declarative `os_init` supervisor core (Roots 8 and 16..20, Kahn order, health set, quarantine claims, runtime `AOSV1` chain), [`lib/os_init_pkg.aln`](../lib/os_init_pkg.aln) verified launch gate, `X19-M13` companion cut, `X19-M7`/`Z19-M3` decoder binding, resource broker, and `alien-pkg` companion/`--strict-runtime` checks.
  - Runs [`bench/verify/os/run_boot_protocol_model_check.aln`](../bench/verify/os/run_boot_protocol_model_check.aln) `--check`, [`tests/run_os_bpk_fuzz_test.aln`](../tests/run_os_bpk_fuzz_test.aln), [`tests/run_os_bpk_tcb_mir_test.aln`](../tests/run_os_bpk_tcb_mir_test.aln), [`tests/run_os_bpk_ota_tls_test.aln`](../tests/run_os_bpk_ota_tls_test.aln), [`tests/run_os_bpk_real_validation_test.aln`](../tests/run_os_bpk_real_validation_test.aln), [`tests/run_os_keystore_tpm_sim_test.aln`](../tests/run_os_keystore_tpm_sim_test.aln), [`tests/run_os_bpk_m5_tpm_sim_test.aln`](../tests/run_os_bpk_m5_tpm_sim_test.aln), [`tests/run_os_bpk_kvm_test.aln`](../tests/run_os_bpk_kvm_test.aln), [`tests/run_os_bpk_spine_test.aln`](../tests/run_os_bpk_spine_test.aln), and [`tests/run_os_bpk_m5_test.aln`](../tests/run_os_bpk_m5_test.aln): exhaustive 5-protocol BFS crash/power-cut model checker with mutant gates (`boot_protocol_model_evidence.json`), 12-decoder seeded binary fuzzer + C11 differential wire parity, core TCB `build/alien-ir-verify` MIR gate, live loopback TLS 1.3 `AOSUPD1` OTA-to-`BootCommitSvc` E2E, live Node v24 Wasm32 `AOSKW1` OPFS/WebCrypto (`AES-GCM`) + `qemu-aarch64` native & freestanding execution, live TCG `libtpms` TPM 2.0 hostile-transport (`L1..L11`) and shared `AOSHF-AGG1` super-root (`LM1..LM6`) certification, bare-metal `/dev/kvm` Stage-1 fixture + `libtpms` CRB MMIO (incl. `K8` `MODE-RECOVERY=3`, `K9` `AOSPV2`, and `K10` zero-libc `x86_64-none`/`aarch64-none` ELFs), live cross-subsystem spine wiring ([`lib/os_keystore_fs_bridge.aln`](../lib/os_keystore_fs_bridge.aln), [`lib/os_init_ui_bridge.aln`](../lib/os_init_ui_bridge.aln), 2-module Wasm32 handoff, compiled native `build/alien-pkg` v1 + post-v1 `inspect`/`install-verify`/`rotate-pub`/`ota-stage`/`board-qual` CLI), and post-v1 unit/integration suites.
  - Runs [`tests/run_os_bpk_modularity_test.aln`](../tests/run_os_bpk_modularity_test.aln) (accepts `--no-build` and `--base-ref <ref>`, rejecting invalid flags; override via `BPK_MODULARITY_BASE_REF=<ref>`): Section 2.1 LOC caps and `try-parse-lisp` AST direct-import allowlists, recursive Section 2.2/2.3 closure rules across `Stage1`/`T0`/`T1-offline`/`T1-udp`/`T2-HOST` (`os_net_host_loop`)/`T2-native-noTPM` (`os_net_native_loop` + `os_fs_core`)/`T2-TPM` (`os_net_native_loop` + `os_fs_crypto`)/`T3-Wasm`/`T3-HW` (incl. T2 desktop `os_ui_*`, `os_fs_crypto*`, and runtime host-tool `os_boot_cert` prohibitions), recursive plain/dotted entry-dir closure shadow audit + Stage 1 AST `os_sys` trap scan, 17 negative rule probes + dotted-shadow regression, 10 live ELF64 `-O2 -g` relocatable header (`e_ehsize=64`, `SHN_XINDEX` rejected) & full-section-extent `SHT_SYMTAB`/`.text` probes (including real `examples/alien_os/boot_stage1/stage1.aln` + `os_keystore_tpm_s1`, `T1-udp`, `T2-HOST`, `T2-native-noTPM`, `T2-TPM`, and `T3-HW`), tree-shaken Stage 1 binary trap and module-ban audit (`0` linked `os_sys` trap symbols), strictly ascending non-empty Wasm32 `name`-section + full Table-limits-bounded slot-1 Element-section complement-bijection closure-trampoline bytecode + malformed custom-section rejection + byte-for-byte non-custom `--wasm-strip` parity (`name` removal verified) audit + live Node.js instantiation of `s1_tree.wasm` and execution of [`examples/alien_os/bpk_wasm.aln`](../examples/alien_os/bpk_wasm.aln) (P2 auth-before-parse + Root 3 + derived-`entry_mask` Root 14 + board `aosh1` pin + zero `aosn1`/`aosp1`/`aosbs1`/`aosd1` + `InitPolicy` header + v1 `source_kind`/`session_scope`/1-service shape + empty `fs`/`net`/`ipc`/`ui` + 11 full / 25 isolated = 36 negative regressions), and `env -i` allowlisted `LC_ALL=C` bpk-scoped working-tree (`--ignored=matching`) + `ls-files` hidden-flag + qualified `refs/remotes/origin/main` NUL-delimited `CRYPTO_HITS = 0` check (pure crypto-owner diffs `[SKIP]` matching AlienFS) + 10 isolated scratch-git fixtures (incl. unambiguous short `main`, branch/tag collision, `assume-unchanged` hidden edit, git-ignored crypto addition, pure-crypto skip, and mixed bpk+crypto failure).
  - See [AlienOS Boot, Packages & Keystore Design](ALIEN-OS-BOOT-PKG-KEYSTORE-DESIGN.md).
- **`make bench-alienboot`:** Runs [`bench/alien_os/run_bpk_bench.aln`](../bench/alien_os/run_bpk_bench.aln) (native x86-64 `-O2` 19-metric [`bpk_bench.aln`](../bench/alien_os/bpk_bench.aln) incl. all 5 individual scalar roots, 64-service Kahn start plan, 16-root post-v1 SM kernel & tri-signed `AOSPR1` verify, `wasm32-web` Node runner [`bpk_bench_wasm.mjs`](../bench/alien_os/bpk_bench_wasm.mjs), live Node instantiation of `s1_tree.wasm`, per-image 10 ELF64 + 2 Wasm32 linked crypto-byte probes, writing [`bench/alien_os/bpk_results.json`](../bench/alien_os/bpk_results.json) and Light/Dark SVGs [`bpk_bench_light.svg`](../bench/alien_os/bpk_bench_light.svg) / [`bpk_bench_dark.svg`](../bench/alien_os/bpk_bench_dark.svg); invoke `bench/alien_os/run_bpk_bench.aln --out-dir <dir>` directly to write to a scratch directory without modifying tracked files).
- **`make verify-alienhal`:**
  - Runs [`tests/run_os_dev_access_test.aln`](../tests/run_os_dev_access_test.aln) `--require-lean`: verifies runtime parity of all 28 roots of `lib/os_dev_access.aln` with `H1..H27` (117 witnesses, 112,000 mutation and 136,432 exhaustive checks, Root 1 parity with `os-acc-chain-alive`), the `V1..V12` validator, `AOSH1` digests, `AlienOsDevCert.lean` freshness, and the `DevOutcome` ABI (`lib/os_dev.aln`).
  - Audits all 4 Init-only Lean 4 modules (`OsDevAccessExtracted`, `OsDevAccessSafety`, `OsDevAccessObligations`, `AlienOsDevCert`; regenerate via `--alienhal-extract`) and runs 12 negative mutation tests.
  - Then runs pure HW-HAL suites [`tests/run_alienhal_platform_test.aln`](../tests/run_alienhal_platform_test.aln), [`tests/run_os_hal_core_test.aln`](../tests/run_os_hal_core_test.aln), [`tests/run_alienhal_rot_test.aln`](../tests/run_alienhal_rot_test.aln), [`tests/run_alienhal_bus_test.aln`](../tests/run_alienhal_bus_test.aln), [`tests/run_alienhal_brokers_test.aln`](../tests/run_alienhal_brokers_test.aln) (model-first time/power brokers), [`tests/run_alienhal_flash_test.aln`](../tests/run_alienhal_flash_test.aln) (v1 read-only raw-flash reader, `boot-slot-read`, and Section 6.5 RAM `FsBackend`), [`tests/run_alienhal_auth_rng_test.aln`](../tests/run_alienhal_auth_rng_test.aln) (Roughtime draft-12, quorum, Root 14 X.509, `os_rng` SP 800-90B/DRBG, consented power transitions and `T3-Wasm` host bridge), [`tests/run_alienhal_drivers_test.aln`](../tests/run_alienhal_drivers_test.aln) (NVMe, overwritable `FsBackend`, joint NIC `LinkBackend` fault-join, xHCI, HID, `inputd`, and sensors/capture permits/speaker), [`tests/run_alienhal_integration_test.aln`](../tests/run_alienhal_integration_test.aln) (4-leg cross-subsystem integration across `os_input`/`os_consent`, `os_net_*`, `os_keystore_tpm*`, and `os_fs_*`), [`tests/run_os_hal_capstone_a64_test.aln`](../tests/run_os_hal_capstone_a64_test.aln) (Capstone Unified AArch64 `CAPSTONE-A64-V1` 13-leaf Typed Alien-S GICv3/VirtIO-MMIO MIR/provenance/live `qemu-aarch64` parity and full Tier-2 EL1 kernel link gate; pass `OS_HAL_A64_ARGS="--require-a64-user --require-a64-link"` to fail closed on missing optional AArch64 tools), and [`tests/run_os_hal_freestanding_t0_test.aln`](../tests/run_os_hal_freestanding_t0_test.aln) (bare-metal `x86-64-none` and `aarch64-none` `T0` freestanding ELF64 builder [`examples/alien_os/hal/t0_freestanding_build.aln`](../examples/alien_os/hal/t0_freestanding_build.aln), `.text <= 24 KiB`, `.rodata+.data+.bss <= 8 KiB`, mechanical static stack `<= 4 KiB`, `0` undefined/forbidden/outside-allowlist symbols, live x86-64 + `qemu-aarch64` 15-root `os_dev_access` parity, and 9 negative self-tests; see [AlienOS Hardware HAL & Universal Device Brokers](ALIEN-OS-HW-HAL-DESIGN.md)).
- **`make test-os-hal`:**
  - Builds `lib/os_hal_types.aln` (`--caps none --strict-types`), `lib/os_hal_leaf.aln`, `lib/os_hal_core.aln`, `lib/os_hal_{uart,gpio,spi,i2c,dma,spinor,spinand,sim_bus,fdt,acpi}.aln`, `lib/os_hal_{pci,iommu,sim_plat,gic,psci}.aln`, `lib/os_hal_{tpm,otp,stage1,rot_drv}.aln`, `lib/os_time.aln`, `lib/os_time_auth.aln`, `lib/os_rng.aln`, `lib/os_power.aln`, `lib/os_power_xn.aln`, `lib/os_hal_flash_ro.aln`, `lib/os_hal_flash.aln`, `lib/os_hal_sim_flash.aln`, `lib/os_hal_nvme.aln`, `lib/os_hal_sim_dev.aln`, and `lib/os_hal_{xhci,hid,inputd,sensor}.aln` (`--caps none`), and runs [`tests/run_os_hal_core_test.aln`](../tests/run_os_hal_core_test.aln), [`tests/run_alienhal_platform_test.aln`](../tests/run_alienhal_platform_test.aln), [`tests/run_alienhal_rot_test.aln`](../tests/run_alienhal_rot_test.aln), [`tests/run_alienhal_bus_test.aln`](../tests/run_alienhal_bus_test.aln), [`tests/run_alienhal_brokers_test.aln`](../tests/run_alienhal_brokers_test.aln) (model-first time/power brokers), [`tests/run_alienhal_flash_test.aln`](../tests/run_alienhal_flash_test.aln) (v1 read-only raw-flash reader, `boot-slot-read`, and Section 6.5 RAM `FsBackend`), [`tests/run_alienhal_auth_rng_test.aln`](../tests/run_alienhal_auth_rng_test.aln), [`tests/run_alienhal_drivers_test.aln`](../tests/run_alienhal_drivers_test.aln) (NVMe, overwritable `FsBackend`, joint NIC `LinkBackend` fault-join, xHCI, HID, `inputd`, and sensors/capture permits/speaker), and [`tests/run_alienhal_integration_test.aln`](../tests/run_alienhal_integration_test.aln) (cross-subsystem integration across desktop input/consent, networking `LinkBackend`/entropy, Root-of-Trust TPM/OTP/keystore, and AlienFS NVMe/RamFs storage).
  - Runs [`tests/run_os_hal_leaf_test.aln`](../tests/run_os_hal_leaf_test.aln) (`BusOp` codec, `HalDmaWin` packer, 15 unprivileged and 20 x86-64 / 21 AArch64 privileged Typed Alien-S leaves verified with `alien-ir-verify --strict-unpriv` / `xa-air-verify-mod-opts`, zero-safepoint AIR checks, `hal_a64_dma_sync` mutants, live x86-64 and `qemu-aarch64` MMIO/watchdog/DMA/counter/PIO/FwCall legs; `i6300ESB` refused via `EXEC-ERR-NOSYS`).
  - Runs [`tests/run_os_hal_modularity_test.aln`](../tests/run_os_hal_modularity_test.aln) (manifests, recursive import closures, forbidden imports, native ELF / `wasm32-web` probe sizes and symbol audits of [`examples/alien_os/hal/build_hal.aln`](../examples/alien_os/hal/build_hal.aln), and rename-aware zero-crypto-edit check; not part of `make verify`), [`tests/run_os_hal_freestanding_t0_test.aln`](../tests/run_os_hal_freestanding_t0_test.aln) (bare-metal `x86-64-none` + `aarch64-none` `T0` freestanding ELF64 footprint, stack, MIR, provenance, and live parity suite), and [`bench/alien_os/alienhal_bench.aln`](../bench/alien_os/alienhal_bench.aln) `--check` (JSON schema, Light/Dark SVGs, and live Alien vs. C11 parity). See [AlienOS Hardware HAL & Universal Device Brokers](ALIEN-OS-HW-HAL-DESIGN.md).
- **`make bench-alienhal`:** Runs [`bench/alien_os/alienhal_bench.aln`](../bench/alien_os/alienhal_bench.aln) (full Section 10 HW-HAL benchmark suite: native x86-64 `-O2`, Typed Alien-S S2 `TimePage` seqlock leaf, Wasm32 `-O2`, C11 `-O3` twin, linked-delta footprints, writing `bench/alien_os/alienhal_results.json` and responsive Light/Dark SVGs).
- **`make bench-aliennet`:** Runs [`bench/os_net/run_bench.aln`](../bench/os_net/run_bench.aln) (AlienOS Networking v3 Section 8 comparative benchmark suite: pinned 1-core userspace TCP ring, provenance loopback, HTTP/1.1/2/3 codecs vs Go `net/http`, live TLS 1.3 vs OpenSSL 3 BIO, uniform `smaps_probe` whole-process `Rss`/`Pss`, and Wasm32 + `web_net_bridge.mjs` bundle sizes; writes [`bench/os_net/results.json`](../bench/os_net/results.json) and responsive Light/Dark SVGs under `docs/assets/bench/os-net-{1,2}-{light,dark}.svg`; pass `--check` to verify freshness).
- **`make test-os-unified`:**
  - Runs [`tests/run_os_unified_test.aln`](../tests/run_os_unified_test.aln): builds the AlienOS unified SMP and Ring-3 x86-64 kernel ([`examples/alien_os/unified_x64/build_unified.aln`](../examples/alien_os/unified_x64/build_unified.aln)) and enforces the `alien-ir-verify` MIR gate (`60/60` unprivileged x86-64/AArch64 `--strict-unpriv`, `6/6` x86-64 D4a dual gate, tamper/fake-verifier cases).
  - Checks pre-KVM ELF64/CLI/regular-file/`EXIT_NO_KVM` guards and runs live `/dev/kvm` checks (AC/DF/UMIP, `--nosmap`/`--noumip`, watchdog, preemption, TLB shootdown, XSAVE FPU isolation, VirtIO-Blk/Net/GPU/Input, Cap32, moved-page IPC, and 12 rogue fault modes).
- **`make test-os-capstone`:**
  - Runs [`tests/run_os_capstone_test.aln`](../tests/run_os_capstone_test.aln) `--require-kvm`: verifies the AlienOS Capstone certified-boot, `FloorPort`, two-cut quiescence reaper, `IpcDesc32` / `ReplyTicket`, and AlienFS-on-VirtIO-Blk stack.
  - Runs offline peer policy + `SIG-HYBRID-1` packer self-tests, the `43/43` x86-64/AArch64 `--strict-unpriv` MIR + differential leaf gate, live 4-vCPU `/dev/kvm` verified boot + persistence + cold-reboot controls, `NEG-1` / `NEG-2` / `NEG-3` / `NEG-7D` / `NEG-8` adversarial tests, and strict VMM CLI checks.
- **`make verify-interlock`:** Runs [`tests/run_interlock_verify_test.aln`](../tests/run_interlock_verify_test.aln) `--require-lean`: kernel-checks the Init-only hardware sensor-interlock FSM proofs in [`bench/verify/interlock/InterlockFsm.lean`](../bench/verify/interlock/InterlockFsm.lean) (**8 public / 12 total** theorems, `#print axioms` audited), compiled-vs-Lean 288-entry transition-table parity, and a one-byte tamper gate (also run by `make verify`).
- **`make verify-os-ui`:**
  - Runs [`tests/run_os_ui_access_test.aln`](../tests/run_os_ui_access_test.aln) `--require-lean`, [`tests/run_os_ui_hw_sm_test.aln`](../tests/run_os_ui_hw_sm_test.aln) `--require-lean`, [`tests/run_os_ui_proto_sm_test.aln`](../tests/run_os_ui_proto_sm_test.aln) `--require-lean`, [`tests/run_os_ui_media_comp_sm_test.aln`](../tests/run_os_ui_media_comp_sm_test.aln) `--require-lean`, [`tests/run_os_ui_v2_sm_test.aln`](../tests/run_os_ui_v2_sm_test.aln) `--require-lean`, and [`tests/run_os_ui_end2end_test.aln`](../tests/run_os_ui_end2end_test.aln) `--require-lean`: evaluates 34 Appendix D witnesses, boundary/differential/fuzz mutations of the 18 desktop roots in [`lib/os_ui_access.aln`](../lib/os_ui_access.aln), `AOSD1` and Appendix B.2 vectors of [`lib/os_ui_profiles.aln`](../lib/os_ui_profiles.aln), `AlienOsDesktopCert.lean` freshness ([`lib/os_ui_cert.aln`](../lib/os_ui_cert.aln)), `AOSP1`/SHA-256 pins, live runtime parity for the wrapper (`lib/os_ui_hw_sm.aln`), protocol (`lib/os_ui_proto_sm.aln`), media (`lib/os_media_sm.aln`), compositor (`lib/os_ui_comp_sm.aln`), session (`lib/os_ui_session_sm.aln`), and V2 shell (`lib/os_ui_v2_sm.aln`) state-machine roots.
  - Verifies all 17 Lean 4 modules (`OsUiAccess{Extracted,Safety,Obligations}`, `AlienOsDesktopCert`, `OsUiHwSm{Extracted,Safety}`, `OsUiProtoSm{Extracted,Safety}`, `OsUiMediaSm{Extracted,Safety}`, `OsUiCompositor{Extracted,Safety}`, `OsUiSessionSm{Extracted,Safety}`, `OsUiV2Sm{Extracted,Safety}`, and `AlienOsDesktopEndToEnd`, **573 public / 750 total** theorems, `0 sorry`) via `run_verify.aln --verify-acr-file`, plus gate negatives and semantic mutations (see [AlienOS Desktop Shell Specification](ALIEN-OS-DESKTOP-SHELL-DESIGN.md) and [Desktop Shell V2 Design](ALIEN-OS-DESKTOP-V2-DESIGN.md)).
- **`make test-os-desktop`:** Runs [`tests/run_os_ui_access_test.aln`](../tests/run_os_ui_access_test.aln) (Lean gate optional), [`tests/run_os_ui_hw_sm_test.aln`](../tests/run_os_ui_hw_sm_test.aln) (33-root wrapper state-machine parity + Lean gate optional), [`tests/run_os_ui_proto_sm_test.aln`](../tests/run_os_ui_proto_sm_test.aln) (19-root Section 3.3/4.2/7.7 protocol state-machine parity + Lean gate optional), [`tests/run_os_desktop_test.aln`](../tests/run_os_desktop_test.aln) (`DISP`, `INPUT`, `WM`, `SHELL`, `LOCK`, `MOD`, `JSON-LITE`), [`tests/run_os_desktop_svc_test.aln`](../tests/run_os_desktop_svc_test.aln) (`CONSENT`, `PICKER`, `MEDIA`, `SYS`, `LOCK`, `DISP` fences, `INSPECT`, `MOD`, `HARDENING`), [`tests/run_os_desktop_hw_test.aln`](../tests/run_os_desktop_hw_test.aln) (`P3`, `P7`, `P6`, `LOCK`/`P8`/`KS`, `MOD`), [`tests/run_os_desktop_hw_kvm_test.aln`](../tests/run_os_desktop_hw_kvm_test.aln) (Appendix B.5 `T3-HW` profile vector, VirtIO-GPU PPM verifier, and live `1280x800` `/dev/kvm` Ring-3 CR3 isolation, LAPIC preemption, TPM 2.0 CRB NV anti-rollback, and VirtIO-Input pointer confinement checks when `/dev/kvm` is accessible), [`examples/alien_os/desktop/apps/test_desktop_apps.aln`](../examples/alien_os/desktop/apps/test_desktop_apps.aln), [`examples/alien_os/desktop/render_showcase_gif.aln`](../examples/alien_os/desktop/render_showcase_gif.aln) `--check`, [`tests/run_alienfs_desktop_sync_test.aln`](../tests/run_alienfs_desktop_sync_test.aln) (runs Node >= 24 E2E when available, skipping honestly otherwise; `make test-os-desktop-browser` requires Node + Chromium), and [`examples/alien_os/desktop/build_desktop.aln`](../examples/alien_os/desktop/build_desktop.aln) + [`tests/web/desktop_e2e_test.mjs`](../tests/web/desktop_e2e_test.mjs) (11 Node v24 groups incl. `publish_pages.aln` + live Headless Chromium interactive gate).
- **`make test-os-wasm`:** Runs [`examples/alien_os/test_os_fuzz.aln`](../examples/alien_os/test_os_fuzz.aln), [`examples/alien_os/test_os_wasm.aln`](../examples/alien_os/test_os_wasm.aln), builds the `/os/` Wasm32 demo bundle via [`examples/alien_os/build_os_wasm.aln`](../examples/alien_os/build_os_wasm.aln), and runs [`tests/web/os_wasm_e2e_test.mjs`](../tests/web/os_wasm_e2e_test.mjs) (Capstone V2/V2.1 vTPM 2.0, `KeystoreCap`, `AOSKBLK1` CoW, `NEG-11`/`NEG-12` checks, CSP hash pins, byte-size ratchets, and optional Headless Chromium E2E).
- **`make verify-audio-rt`:**
  - Runs [`tests/audio_rt/run_audio_rt_tests.aln`](../tests/audio_rt/run_audio_rt_tests.aln) `--lean-only --require-lean`: checks byte-exact freshness of `AdspCertificates.lean` ([`audio_rt.cert`](../lib/audio_rt/cert.aln) + `AdspModel.lean.in` + six certified kernel sections) and `AdspHelpers.lean` (extracted from [`lib/audio_rt/voice_alloc.aln`](../lib/audio_rt/voice_alloc.aln); regenerate both with `bench/verify/audio_rt/gen_certs.aln --write`), plus source rules on `AdspWave345.lean`, `AdspPhase2.lean`, and `AdspPhase3.lean`.
  - Validates source rules, required theorems (`voice_alloc_unique`, `voice_alloc_bounded`, `voice_alloc_steals_oldest`, 48 shared-model and 18 per-kernel theorems), frozen contracts (`AdspContract.txt` with 20 negatives; `AdspHelpersContract.txt` with 8 negatives; `AdspWave345Contract.txt` with 4 negatives; `AdspPhase2Contract.txt` with 4 negatives; `AdspPhase3Contract.txt` with 12 negatives), and runs `run_verify.aln --verify-acr-file` (**248 public** theorems: 151 + 27 + 23 + 31 Init-only + 16 `AlienPrelude`, 100% axiom-audited, rejecting `sorry`/dropped axioms/broken proofs, plus emitted zero-step, `SIf`, and deep straight-line certificate compilation). Fails closed without `lean`.
- **`make verify-ml-mobile`:**
  - Runs [`bench/verify/ml_mobile/check_manifest.aln`](../bench/verify/ml_mobile/check_manifest.aln) on the six `ml_mobile` Lean 4 files (`MlMobile{Quant,Layout,Plan}{Contracts,Proofs}.lean`): verifies the pinned Lean 4.36.0 version + commit in [`bench/verify/ml_mobile/theorems.txt`](../bench/verify/ml_mobile/theorems.txt) and byte-exact `alien-lean` extraction freshness of [`lib/ml_mobile/verify_quant.aln`](../lib/ml_mobile/verify_quant.aln), [`lib/ml_mobile/verify_layout.aln`](../lib/ml_mobile/verify_layout.aln), and [`lib/ml_mobile/verify_plan.aln`](../lib/ml_mobile/verify_plan.aln) on single-read private snapshots.
  - Runs `run_verify.aln --verify-acr-file` with exact public-theorem count equality (`0 sorry`, standard axioms only), kernel-elaborated (`Lean.Elab.runFrontend`) Init-only + standard-axiom SHA-256 obligation-closure pins across both unedited and edited snapshots for all **62** required obligations (**62 public / 146 total** deduplicated theorems: 8 extracted `[E]` contracts + 54 Init-only `[M]` proofs + 84 private helpers), and 16 self-tests. Fails closed without `lean`; also run by `make verify` and `make check`.
- **`make verify-aliennet`:**
  - Runs [`tests/run_os_net_access_test.aln`](../tests/run_os_net_access_test.aln) `--require-lean`, [`tests/run_os_net_wl_access_test.aln`](../tests/run_os_net_wl_access_test.aln) `--require-lean`, [`tests/run_aliennet_l2l3_test.aln`](../tests/run_aliennet_l2l3_test.aln), [`tests/run_aliennet_dns_test.aln`](../tests/run_aliennet_dns_test.aln), [`tests/run_aliennet_test.aln`](../tests/run_aliennet_test.aln), [`tests/run_aliennet_pipe_test.aln`](../tests/run_aliennet_pipe_test.aln), [`tests/run_aliennet_flow_test.aln`](../tests/run_aliennet_flow_test.aln), [`tests/run_os_net_proto_test.aln`](../tests/run_os_net_proto_test.aln), [`tests/run_os_net_v3_policy_test.aln`](../tests/run_os_net_v3_policy_test.aln), [`tests/run_os_net_tcp_srv_test.aln`](../tests/run_os_net_tcp_srv_test.aln), [`tests/run_os_net_dualstack_test.aln`](../tests/run_os_net_dualstack_test.aln), [`tests/run_os_net_modularity_test.aln`](../tests/run_os_net_modularity_test.aln), [`tests/run_aliennet_integration_test.aln`](../tests/run_aliennet_integration_test.aln), [`tests/run_aliennet_mock_test.aln`](../tests/run_aliennet_mock_test.aln), [`tests/run_aliennet_flow_exec_test.aln`](../tests/run_aliennet_flow_exec_test.aln), [`tests/run_aliennet_fuzz_test.aln`](../tests/run_aliennet_fuzz_test.aln), [`tests/run_os_net_tcp_test.aln`](../tests/run_os_net_tcp_test.aln), [`tests/run_os_net_hal_link_test.aln`](../tests/run_os_net_hal_link_test.aln), [`tests/run_os_net_browser_tab_test.aln`](../tests/run_os_net_browser_tab_test.aln), [`tests/run_os_net_tls_native_test.aln`](../tests/run_os_net_tls_native_test.aln), [`tests/run_os_net_tls_live_test.aln`](../tests/run_os_net_tls_live_test.aln), [`tests/run_os_net_quic_v1_test.aln`](../tests/run_os_net_quic_v1_test.aln), and [`tests/run_os_net_freestanding_test.aln`](../tests/run_os_net_freestanding_test.aln) `--require-lean` (44 AlienNet + 23 Wireless decision roots, dual-stack IPv6/TCPv6, bounded TCP server, native TLS 1.3, `AOSN1`/`AOSWL1`/`AOSWLP1` codecs & vectors, `AlienOsNetCert.lean` & `AlienOsWlCert.lean` freshness, L2/L3/UDP/DNS/NetBroker/FLOW/HTTP, modularity/closure checks, native virtio/HAL/T1/T2 integration, Wasm/browser-live/mock/chrome E2E, hosted AlienFS FLOW execution, and 9,350-case deterministic differential/mutation fuzzing).
  - Verifies all 24 Init-only Lean 4 modules (`OsNetAccess{Extracted,Safety,Obligations}`, `AlienOsNetCert`, `OsNetAccessBridge`, `OsNetTcp{Extracted,Safety}`, `OsNetIpv6{Extracted,Safety}`, `OsNetTcpSrv{Extracted,Safety}`, `OsNetTlsNative{Extracted,Safety}`, `OsNetQuic{Extracted,Safety}`, `OsNetH3{Extracted,Safety}`, `OsNetWl{Extracted,Safety,Obligations,SmSafety}`, `AlienOsWlCert`, `extract/ExtractedOsNetFreestanding`, `OsNetFreestandingBridge`, **686 public / 939 total** theorems, `0 sorry`) via `run_verify.aln --verify-acr-file`, plus mutation tests and `os_sys` ABI error-code checks. `make test-aliennet` runs the runtime suites without `--require-lean` plus `bench/alien_os/aliennet_bench.aln --check` (see [AlienOS Networking & Proven Egress Specification](ALIEN-OS-NETWORKING-DESIGN.md) and [AlienOS Wireless Networking Specification](ALIEN-OS-WIRELESS-DESIGN.md)).
- **`make crypto-extract`:** Regenerates checked-in extracted crypto Lean 4 bridge modules (`bench/verify/crypto/*Extracted.lean`) from their `lib/` `.aln` sources via `run_verify.aln --crypto-extract`, then checks the ChaCha20/GHASH bridge with `check-chacha-ghash-extraction.aln --check`.
- **`make air-m*-selftest` / `air-m6-selfhost`:** Individual AIR milestone self-test gates (`air-m2-selftest`, `air-m3-selftest`, `air-m4b-selftest`, `air-m4b-jit-selftest`, `air-m5a-selftest`, `air-m5b-selftest`, `air-m6-selftest`, `air-m6-selfhost`).
- **`make update-bench-docs`:**
  - Regenerates all 230 managed benchmark outputs (12 combined SVGs under `docs/assets/bench-*.svg`, 214 Light/Dark per-panel SVGs under `docs/assets/bench/` including 8 A100 RecSys + 80 A100/H100/B300 ML charts via [`gen-recsys-svgs.aln`](../tools/scripts/gen-recsys-svgs.aln) + 6 AlienAudio DSP charts via [`bench/audio_rt/gen_charts.aln`](../bench/audio_rt/gen_charts.aln), plus [`README.md`](../README.md), [`docs/benchmarks.md`](benchmarks.md), [`docs/concurrency-guide.md`](concurrency-guide.md), and [`docs/ML-GUIDE.md`](ML-GUIDE.md)) via [`update-bench-docs.aln`](../tools/scripts/update-bench-docs.aln) (pure Alien; `--check` verifies freshness).
  - Reads all 38 benchmark JSONs:
    - Core, web, DB, DW, OS, audio DSP, crypto & proofs: `bench/results.json`, `acr/conc_bench`, `db`, `web/{results,techempower,mvc}`, `dw`, `alien_os/{results,kvm_md_results,density_results}`, `audio_rt/{results_mac_a64,results_w45}`, `crypto`, and `verify/verif_results.json`.
    - Alien-ML core & RecSys (`14` JSONs): `ml/{results,results_a100_infer,results_a100_multigpu,results_msl_2xh100_sm90a_oss,results_msl_4xgb300_blackwell_oss,results_a100_recsys,results_a100_tabular,results_a100_recsys_cross,results_a100_gbdt_oblivious,results_a100_gbdt_hist_leafwise,results_a100_gbdt_multitask,results_a100_recsys_loss,results_a100_listwise_attn,results_a100_recsys_hstu}`.
    - Alien-ML pipelines & fused ops (`10` JSONs): `ml/{results_a100_recsys_e2e,results_a100_recsys_sparse_emb,results_a100_recsys_mmoe,results_a100_recsys_fullstack,results_a100_recsys_fullstack_v2,results_a100_fp8_quant_fused,results_a100_recsys_fused_ln,results_a100_recsys_adamw_fused,results_a100_fused_swiglu,results_a100_fused_qkv_rope}`.
- **`make sync-doc-links`:** Synchronizes shifted `#L<line>` source deep links and verifies all relative Markdown links (image embeds included) and `#anchor` fragments via [`./tools/scripts/sync-doc-links.aln`](../tools/scripts/sync-doc-links.aln) (pure Alien, zero `python3`; `./tools/scripts/sync-doc-links.aln --check` is wired into `make test`).
- **`make bootstrap`:** **One-time cold Stage-0 bootstrap** on a fresh Linux x86-64 host with no prebuilt `build/alien-compiler`. Uses `$(CC)` (C11) + `libm` once to compile [`tools/bootstrap/stage0_vm.c`](../tools/bootstrap/stage0_vm.c), bootstraps Stage-1 -> Stage-2 == Stage-3, then builds `tools`.
- **`make test-sanitizers`:** Runs [`tests/run_sanitizers_test.aln`](../tests/run_sanitizers_test.aln): validates C11 sources (`stage0_vm.c`, AlienTouch core, `ext/ml_mobile/`, `ext/db_mobile/core/`) under `-Wall -Wextra -Werror` with ASan+UBSan, trapping UBSan, and Valgrind (`SAN_STRICT_FLAG=--strict` fails on missing optional tools).
- **`make check-test-hygiene`:** Runs [`tools/scripts/check-test-hygiene.aln`](../tools/scripts/check-test-hygiene.aln) (v2, `< 1 s`): audits test execution wiring across compiler/web/browser/touch/mvc/audio_rt/multi_target/`ml_mobile`, all Lean proofs across `bench/verify/**` and `lib/{browser,touch}/`, and `Makefile` `verify:` prerequisites.
- **`make check-perf-guard` / `make check-perf-guard-quick`:** Run [`tools/scripts/check_perf_guard.aln`](../tools/scripts/check_perf_guard.aln) against [`bench/perf_guard/budgets.json`](../bench/perf_guard/budgets.json). It covers cold compile instructions (`perf stat -e instructions:u`) and wall time; a size matrix (x86-64, AArch64 and Wasm32 outputs at `-O1/-O2/-Os`, ELF code/data segments, Wasm32 gzip sizes, the compiler binary and hand-written `src/` lines); compiler peak RSS and runtime GC allocation; startup, AWFY, stdlib, domain (FFT, HTML5, PNG, JPEG) and actor runtime instructions; and zero-tolerance invariants (no W+X or executable-stack segments, fully static outputs, no `(bad)` disassembly, no `src/` file over 3,000 lines, the browser Wasm32 bundle under 1 MiB, the Stage-2 fixed point). The script exits `1` on a regression (compile instructions `+5%`, runtime instructions `+3%`, sizes `+2%`, memory `+5%`, any invariant violation; wall time `+10%` only without `perf` on quiet cores) and `2` on a harness or budget-file error; `make` then fails with its own status. `-quick` runs one repetition of the x86-64 and Wasm32 core set; the full target runs `--full --heavy` (the AArch64/`-Os` matrix, media, browser, AOT, domain and actor workloads, 3 repetitions, plus the Stage-2 self-compile). `RATCHET=1` tightens beaten budgets (never loosens) and `PERF_GUARD_ARGS` passes `--cpus`, `--only`, `--json-out` or `--no-perf`. Details: [`bench/perf_guard/README.md`](../bench/perf_guard/README.md).
- **`make stage0-smoke`:** Builds [`tools/bootstrap/stage0_vm.c`](../tools/bootstrap/stage0_vm.c) in a temp dir with `$(CC)` and runs [`tests/stage0_t15_smoke.aln`](../tests/stage0_t15_smoke.aln) plus `tests/stage0_t18*_parse.aln` (`[SKIP]` when `cc` is absent; wired into `make check`).
- **`make setup-deps`:** Runs [`./tools/scripts/setup-deps.sh`](../tools/scripts/setup-deps.sh) to install optional dev/test/verify/bench host dependencies (supports rootless `~/.local`).
- **`make check-deps` / `make deps`:** Runs [`./tools/scripts/setup-deps.sh`](../tools/scripts/setup-deps.sh) `--check` or `build/alien-runner deps` dependency preflight.
- **`make setup-git-merge`:** Registers [`tools/scripts/git-merge-derived.sh`](../tools/scripts/git-merge-derived.sh) in local git config as the `merge=alien-derived` driver for generated files (`src/xa_compiler_all.aln`, `src/xa_air_rt_x64_tmpl*.aln`, `docs/rendered/*/**`), keeping hand-written edits intact.
- **`make templates` / `make templates-check` *(aliases `air-m4b-templates*`)*:**
  - Regenerates (or checks freshness of) x86-64 runtime template shards `src/xa_air_rt_x64_tmpl_*.aln` through the shared derived cache (`$ALIEN_DERIVED_CACHE` or `<git-common-dir>/alien-derived-cache`, bypassed with `NO_CACHE=1`; `templates-check` never consults the cache).
  - Rewrites only changed shards and runs `make assemble`; run after changing the runtime, AIR pipeline, or x86-64 backend kit.
- **`make clean` / `make clean-cache`:**
  - `clean` removes `build` and `.xao_cache`.
  - `clean-cache` removes `BUILD_CACHE_DIR`, `XAO_CACHE_DIR`, and the shared derived cache only when each is a plain directory with `.alien-cache-marker` (refusing symlinked cache paths, `/`, `$HOME`, and the working tree or its ancestors).

```bash
# Brand-new host with no prebuilt compiler (cold bootstrap, runs once)
make bootstrap
make test

# Everyday workflow once build/alien-compiler exists
make assemble     # after editing src/xa_*.aln
make all
make check        # full gate: test + examples + verify
```

### Building & Testing Without `make`

`make` itself ([`Makefile`](../Makefile)) is optional. Once `build/alien-compiler` exists, build each native tool with the command its Makefile rule runs: `build/alien-compiler --call <entry> --aln-file-arg tools/<source>.aln --out-elf build/<tool>`, where `<entry>` is the packed-ELF compiler entry named in that rule (`build/alien-eval` uses its own evaluator entry).

The CLI builds `build/alien-runner` from [`tools/xa_run_tests.aln`](../tools/xa_run_tests.aln), which imports [`tools/xa_run_tests_lib.aln`](../tools/xa_run_tests_lib.aln) for the library suite manifests. Every gate runs through `build/alien-runner` (or [`./tools/xa_run_tests.aln`](../tools/xa_run_tests.aln) via `build/alien-run`):

```sh
# Build alien-runner (importing lib/*)
build/alien --lib-dir lib --file tools/xa_run_tests.aln --bin build/alien-runner

# Run gates without make (pure Alien, zero Python)
build/alien-runner [-j N|--jobs N] [--fast|--full] [deps|test|web|examples|verify|all|fuzz|summary-selftest]
# Or run the source script directly via alien-run:
PATH="$PWD/build:$PATH" ./tools/xa_run_tests.aln [-j N|--jobs N] [--fast|--full] [deps|test|web|examples|verify|all|fuzz|summary-selftest]
```

### Regression Corpus & `alien-test`

Regression cases live in [`tests/regress/`](../tests/regress/README) (`NAME.aln` + `NAME.expected`) and run inside `build/alien-test`. A first-line header `;; regress: modes=...` picks a subset of the modes `o1`, `o2`, `gc64k` (the `-O1` binary on a 64 KiB heap), `eval` (`alien-eval`), and `a64` (`--target aarch64-linux`, which mirrors the listed x86-64 modes: `-O1`, plus `-O2` when `o2` is listed and a 64 KiB heap rerun when `gc64k` is listed); a case that names an x86-64 compiled mode also runs `a64` unless it adds `noa64`.

A value case can also list `notc`, which rebuilds it with `--no-typecheck` (no static checking, every runtime guard kept) at `-O1` and `-O2` on x86-64 and, under `qemu-aarch64`, on AArch64; every build must print the expected line.

```bash
# Run the full 24-phase test suite (phase 6 requires ALIEN_NODE_COOKIE)
ALIEN_NODE_COOKIE="$(head -c 24 /dev/urandom | od -An -tx1 | tr -d ' \n')" \
  build/alien-test

# Run a single phase (0..23; values outside 0..23 exit with status 2)
build/alien-test --only 12

# Run specific phases with custom parallelism and regression directory
build/alien-test --phases 0,1,8,19 --jobs 8 --regress-dir tests/regress
```

- **`--dir <D>`:** Repository root directory (defaults next to `alien-test`, `build/` -> repo root, else CWD).
- **`--compiler <P>`, `--eval <P>`, `--linker <P>`, `--cli <P>`:** Override paths to `alien-compiler`, `alien-eval`, `alien-link`, `alien`.
- **`--regress-dir <D>`:** Override regression corpus directory ([`tests/regress/`](../tests/regress/README)).
- **`--only <N>`:** Run only phase `N` (`0..23`); any other value exits `2`.
- **`--phases <LIST>`:** Run a specific list of phases.
- **`--jobs <N>`:** Parallel worker count (`1..16`).
- **`--work-dir <ABS>`:** Parent for a private per-run scratch directory. The runner removes its own scratch, not this directory or existing files in it.

> **Actors/TCP suite (`alien-test --only 6`):** Requires `ALIEN_NODE_COOKIE` (16..256 bytes) in the environment. `make test` and `build/alien-runner` generate one automatically; invoke standalone runs with `ALIEN_NODE_COOKIE=$(head -c 24 /dev/urandom | od -An -tx1 | tr -d ' \n') build/alien-test`.
>
> **AArch64 runs:** checks that execute AArch64 binaries run natively on AArch64 hosts or under `qemu-aarch64`, and print `[SKIP]` when neither is available.

---

## 2. Dependencies & Optional Tools

### Kernel-Only Core vs. Dev Tooling & Stated Exceptions

- **Compiled Alien binaries and `alien-compiler`**: Require **only the Linux kernel** (x86-64; or AArch64 when targeting `--target aarch64-linux`). Zero `gcc`, zero `as`/`ld`, zero `libc`, zero Python.
- **Developer tooling (`alien-link --cache-dir`, `alien-test`, `alien-run`, `alien-runner`)**: Prebuilt zero-libc `build/alien*` binaries that additionally assume a POSIX shell and standard coreutils/findutils: `sh`, `find`, `stat`, `mkdir`, `touch`, `mktemp`, `timeout`, `sha256sum`, `realpath`, `id`, `getent`, plus `cat`, `grep`, `sed`, `awk`, and `sort`.
- **Two stated exceptions**:
  1. **One-time cold `make bootstrap`**: Requires a C11 compiler (`cc`) + `libm` once on a machine with no prebuilt `build/alien-compiler` to compile [`tools/bootstrap/stage0_vm.c`](../tools/bootstrap/stage0_vm.c).
  2. **`make verify` ([`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln))**: Requires **only `lean`** (zero `python3`: the verification harness, [`bench/verify/audit_verif.aln`](../bench/verify/audit_verif.aln), and [`bench/verify/opt_law_obligations.aln`](../bench/verify/opt_law_obligations.aln) are all pure Alien) and **fails closed (exit 1)** if `lean` is missing.

### Optional Host Tools

Everything outside the core and the two exceptions above is optional and enables extra cross-checks only:

- **GNU `as` / `ld`:**
  - **What it enables when present:** Cross-checks of the direct x86-64 encoder against GNU binutils output
  - **Behavior when missing:** Checks `[SKIP]`; the direct ELF64 path is unaffected
- **`qemu-aarch64`:**
  - **What it enables when present:** Runs AArch64 binaries on x86-64 hosts (`--target aarch64-linux --run`, AArch64 `--jit-aln`, AArch64 self-tests and regressions)
  - **Behavior when missing:** AArch64 runs `[SKIP]`; cross-compilation still works
- **`objdump`:**
  - **What it enables when present:** Zero-`(bad)`-opcode disassembly checks, encoder cross-check in `alien-ir-verify`
  - **Behavior when missing:** `[SKIP]` (the `0..272` opcode size check still runs)
- **`ldd`:**
  - **What it enables when present:** Static-binary (zero `libc`) assertions
  - **Behavior when missing:** `[SKIP]`
- **`node` / `python3`:**
  - **What it enables when present:** Purely optional: renderer output execution & syntax checks (`alien-render --self-test`), Node.js & Python benchmark arms ([`bench/mini_alien.js`](../bench/mini_alien.js), [`bench/acr/conc_bench/bench_node.js`](../bench/acr/conc_bench/bench_node.js), [`bench/mini_alien.py`](../bench/mini_alien.py))
  - **Behavior when missing:** `[SKIP]` per missing tool (never required by `make verify` or `make update-bench-docs`)
- **`cc` (C11 + `libm`):**
  - **What it enables when present:** One-time cold `make bootstrap` ([`tools/bootstrap/stage0_vm.c`](../tools/bootstrap/stage0_vm.c)) on a host without `build/alien-compiler` (stated exception)
  - **Behavior when missing:** Not needed once a compiler binary exists
- **`gcc` / `rustc` (+`cargo`) / `go` / `erlc`+`erl`:**
  - **What it enables when present:** C, Rust, Go, and Erlang/OTP baselines in `make bench`
  - **Behavior when missing:** Those arms `[SKIP]`; Alien arms still run
- **`lean` (`~/.local/lean4/bin/lean`, `~/.local/bin/lean`, `~/.elan/bin/lean`, or `PATH`):**
  - **What it enables when present:** Lean 4 kernel checks (`--verify`, `alien-lean --self-test`, `alien-fuzz --lean-oracle`, and Workload 5 `make verify` via [`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln) + [`audit_verif.aln`](../bench/verify/audit_verif.aln) + [`opt_law_obligations.aln`](../bench/verify/opt_law_obligations.aln), zero `python3`)
  - **Behavior when missing:** `[SKIP]` in `make test`/`alien-lean --self-test`; **FAIL (exit 1)** in `make verify` (stated exception)
- **`make`:**
  - **What it enables when present:** Convenience build/test targets
  - **Behavior when missing:** Use `build/alien-runner [-j N\|--jobs N] [--fast\|--full] [deps\|test\|web\|examples\|verify\|all\|fuzz\|summary-selftest]` (or [`./tools/xa_run_tests.aln`](../tools/xa_run_tests.aln); pure Alien, zero Python)

### Dependency Setup Script (`tools/scripts/setup-deps.sh`)

Run with `bash` (not plain POSIX `sh`):

```bash
./tools/scripts/setup-deps.sh --check          # exit 1 only if a REQUIRED tool is missing
./tools/scripts/setup-deps.sh --check --strict # exit 1 if ANY tool of the profile is missing
./tools/scripts/setup-deps.sh --core           # check/install core + bootstrap + test deps only
./tools/scripts/setup-deps.sh --all            # check/install all deps incl. gcc/rustc (default; same as `make setup-deps`)
./tools/scripts/setup-deps.sh --allow-unpinned # permit downloads whose SHA-256 is still TODO-PIN
```

- **Rootless & non-destructive**: Uses `sudo apt-get` when available or installs rootlessly into `~/.local/{bin,opt,share}` and `~/.cargo/bin`. Pre-existing files in `~/.local/bin` and `~/.local/share/nodejs` are moved to timestamped `*.bak.<stamp>` backups rather than deleted.
- **Supply-chain pinning**: Every downloaded installer/artifact is pinned to an exact version and SHA-256 digest and verified before execution or extraction. Any digest still marked `TODO-PIN` refuses to run unless `--allow-unpinned` is passed (which prints the exact URL and actual downloaded digest first).

### `[SKIP]` Reporting Policy & `sys-exec` Path Resolution

To regenerate Lean web vector sections from the repository root with `build` on `PATH` (add `--check` to compare without rewriting; `make check` runs both drift checks without Lean):
- **`AlienWebWave7Safety.lean` vectors ([`tests/web/w7_vectors.sexp`](../tests/web/w7_vectors.sexp)):** Run [`tools/scripts/gen-w7-vectors.aln`](../tools/scripts/gen-w7-vectors.aln) or `bench/verify/run_verify.aln --gen-w7-vectors`.
- **`AlienWebWave8Safety.lean` vectors ([`tests/web/w8_vectors.sexp`](../tests/web/w8_vectors.sexp)):** Run [`tools/scripts/gen-w8-vectors.aln`](../tools/scripts/gen-w8-vectors.aln) or `bench/verify/run_verify.aln --gen-w8-vectors [--check]`.

- **Explicit skip reporting**:
  - Every gate (`make deps`, `alien-test`, tool `--self-test`s, [`./bench/run_bench.aln`](../bench/run_bench.aln), [`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln)) prints detected optional tools first.
  - Checks missing an optional tool print `[SKIP] <check>: <tool> not found`, are **never counted as `PASS`**, and are tallied (`PASS=n FAIL=m SKIP=k`; headline reads `PASSED WITH N SKIPPED CHECKS`). Only real failures exit non-zero.
- **Required pieces fail closed**: Missing `build/alien*` binaries, missing `alien-eval`, or a broken [`tests/regress`](../tests/regress/README) corpus (missing, empty, bad `modes=`, wrong exit code, or `--only` outside `0..23`) always fails; `make verify` exits non-zero if `lean` is missing.
- **`sys-exec` path trust model**:
  - [`sys-exec`](api-reference.md#os-filesystem--process-syscalls) runs `argv[0]` verbatim if it contains `/`, and resolves bare names **only** in `/usr/bin:/bin:/usr/local/bin` (never CWD or `$PATH`; failed exec exits `127`).
  - Toolchain wrappers also probe `$HOME/.local/bin` via absolute paths only when both the file and directory are owned by the current user and not other-writable.

---

## 3. The `alien` CLI (`build/alien`)

The unified driver ([`tools/xa_cli.aln`](../tools/xa_cli.aln)) wraps compilation, JIT, sandboxing, optimization, formal verification, rendering, formatting, macro expansion, AIR emission, and the compile daemon.

### Mode Flags

- **`--file <path>`:** Input `.aln` source file to compile, execute, verify, render, format, or extract.
- **`--aln-manifest <path>`:** Manifest file listing `.aln` sources to compile, instead of `--file`.
- **`--assemble [dir]`:** Writes all compiler modules to `<dir>/xa_compiler_all.aln` (`dir` defaults to `.`), in the same order and byte format as `make assemble`. Run `build/alien --assemble src` from the repository root. Standalone `--assemble` (without `--file` or `--aln-manifest`) rejects compile-only multi-target flags (such as `--out-obj`, `--lib`, `--wasm-*`, `--a64-lse`/`--no-a64-lse`, `--a64-dotprod`/`--no-a64-dotprod`, `--minos`, `--sdk-version`, `--android-api`, and `--link-*`).
- **`--jit-aln <path>`:** Run in-process W^X JIT directly via the native compiler (no temp ELF). Cannot be combined with `--file` or `--aln-manifest`. The compiler binary must carry the JIT capability ELF `PT_NOTE`; with `--target aarch64-linux`, pass an AArch64 compiler binary (`--compiler`), run natively or via `qemu-aarch64` (`--safe-jit` on AArch64 requires a native AArch64 host).
- **`--sandbox`:** Run `--jit-aln` in the Tier 1 hardened in-process sandbox.
- **`--safe-jit`:** Run `--jit-aln` in the Tier 2 OS-isolated `seccomp-bpf` sandbox (`--caps none`).
- **`--compile-daemon`:** Invoke native compiler `--compile-daemon` (batch stdin mode).
- **`--daemon-input <file>`:** Batch stdin file for `--compile-daemon`.
- **`--daemon-start`:** Start persistent background `AF_UNIX` compile daemon in `--daemon-dir`.
- **`--daemon-stop`:** Stop persistent background compile daemon.
- **`--daemon-status`:** Report persistent compile daemon status.
- **`--daemon-dir <dir>`:** Daemon socket/PID directory (default: private per-user mode-`0700` dir).
- **`--eval-fast <code-str>`:** Evaluate a Lisp snippet in the warm daemon sandbox (with `--run <fn>`).
- **`--reader-self-test`:** Check all toolchain source readers against the compiler reader ([`tests/reader_corpus.aln`](../tests/reader_corpus.aln)).
- **`--verify`:** Verify pure compilation + Lean 4 extraction + Lean 4 kernel (`0 sorry`).
- **`--verify-native`:** Verify pure compilation + zero-dependency native certifying verifier (`alien-verify`).
- **`--native`:** Use native verifier backend with `--verify` (alias for `--verify-native`).
- **`--lean`:** Extract pure Alien `--file` to Lean 4 via `alien-lean`.
- **`--render <py\|js\|ts\|rust\|go\|erl\|cpp\|compact>`:** Render `--file` to human-readable Python/JS/TS/Rust/Go/Erlang/C++20 (with `;;` docblocks preserved) or compact 1-token Alien via `alien-render` (`swift` and `kotlin`/`kt` are available via standalone `alien-render --lang`).
- **`--fmt`:** Format/flatten `--file` (`let`->`let*`, `->>`, `cond`, `and`/`or`) via `alien-fmt`.
- **`--fmt-in-place`, `-i`:** Format `--file` in place (implies `--fmt`; requires a regular file).
- **`--fmt-check`:** Check if `--file` needs formatting (implies `--fmt`; exits non-zero on diff).
- **`--expand-macros`, `--macroexpand`:** Expand pure `defmacro` forms in `--file` via native sandbox (stdout or `--out <path>`).
- **`--no-macro-cache`:** Bypass both tiers of the [macro expansion cache](#macro-expansion-cache).
- **`--emit-air`:** Emit verified AIR-H IR for `--file` (stdout or `--out <path>`).
- **`--emit-air-l`:** Emit verified AIR-L IR for `--file` (stdout or `--out <path>`).
- **`--setup-git-diff <py\|js\|ts\|rust\|go\|erl>`:** Configure Git `diff.alien.textconv` + `.gitattributes` atomically.

### Target, Optimization, Verification & Output Flags

- **`--target <triple>`:** Target OS/arch (default `x86-64-linux`, or `aarch64-apple-darwin` on a [macOS Apple Silicon host](MULTI-TARGET.md#native-macos-apple-silicon-host-build); see [Multi-Target Guide](MULTI-TARGET.md)):
  - **Linux & Android:** `x86-64-linux`, `aarch64-linux`, `aarch64-linux-android`, `x86-64-linux-android` (aliases: `x86_64-linux`, `arm64-linux`, `aarch64`, `arm64-android`, `android-x64`)
  - **Apple & Windows:** `aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim`, `x86-64-pc-windows-msvc` (aliases: `arm64-macos`, `arm64-ios`, `arm64-ios-sim`, `win64`)
  - **WebAssembly:** `wasm32-unknown-unknown` (`wasm32`, `wasm32-web`), `wasm32-wasi` (`wasm32-wasip1`)
  - **Freestanding bare-metal (Typed Alien-S):** `x86-64-none` (aliases: `x86_64-none`, `x86_64-unknown-none`, `x86-64-unknown-none`, `x86_64-none-elf`) and `aarch64-none` (aliases: `arm64-none`, `aarch64-unknown-none`, `aarch64-none-elf`)
- **`--a64-lse` / `--no-a64-lse`:**
  - Force ARMv8.1-A LSE atomics (`casal`/`ldaddal`/`swpal`) on or off (baseline ARMv8.0 LL/SC) for AArch64 targets (also `ALIEN_A64_LSE=1|0`; CLI overrides env).
  - Auto-enabled on `aarch64-apple-darwin`, `aarch64-apple-ios-sim`, and `aarch64-apple-ios` with `--minos >= 16` (default `17.0`); disabled on iOS `< 16`, `aarch64-linux`, and `aarch64-linux-android`.
- **`--a64-dotprod` / `--no-a64-dotprod`:**
  - Emit ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` (`--a64-dotprod`) or baseline ARMv8.0-A NEON `smull`/`saddlp`/`addp` (`--no-a64-dotprod`) for signed-byte `v.sdot` on AArch64 targets.
  - Disabled by default on every AArch64 target (including `aarch64-linux`, `aarch64-linux-android`, `aarch64-apple-darwin`, `aarch64-apple-ios-sim`, and `aarch64-apple-ios`) so default builds stay portable across ARMv8.0-A and A10/A11/A12-class devices without `FEAT_DotProd`.
- **`--fp-contract=<fast\|off>`:** `off` (default) preserves separate multiply and add/subtract rounding; `fast` may fuse eligible single-use products. Explicit FMA builtins always fuse, XAO isolates `fast` cache keys, and JIT accepts `off` only.
- **`--acr`:**
  - Opt into the first-party **ACR** M:N preemptive green-actor runtime (`--runtime=acr`; zero overhead on default stock builds; see [Concurrency Guide](concurrency-guide.md) and [ACR Reference](ACR.md)).
  - ELF builds honor `--caps`, `--check-contracts`, and `-g` (DWARF 4), and fail closed on `--trace` and `--profile`/`--profile-json`.
  - Apple targets (`darwin`/`ios`/`ios-sim`) require `--out-obj`/`--link-*` (Mach-O with kqueue + libSystem pthreads; iOS is always `--lib`); Android and Linux `--lib` emit pthread ELF64 objects supporting `--file`, `--lib`, `--lib-prefix`, `--emit-header`, `--emit-modulemap`, `--gc-size`, `--strict-types`, and `-O2` (`<pfx>alien_lib_shutdown()` joins all ACR threads before returning `0`; see [ACR Reference](ACR.md#4-cli-flags-and-runtime-configuration-knobs)).
- **`--runtime <stock\|acr>`, `--runtime=<stock\|acr>`:** Explicitly select the default OS-thread runtime (`stock`) or the opt-in M:N green-actor runtime (`acr`).
- **`--acr-workers <N>`, `--acr-workers=<N>`:** Set `ALIEN_ACR_WORKERS` for the driver-launched run (`1..256`). For a standalone binary, set that environment variable at launch; the flag is not embedded in the binary.
- **`--acr-coop`:** Omit preemption polls for ACR fairness ablations. Requires `--acr` and cannot be combined with `-O2`.
- **`--acr-rt-qos`:** Opt-in soft-real-time QoS build: stamps `lib/acr_qos.aln` enabled (requires `--acr`; runtime alternative is `ALIEN_ACR_RT_QOS=1`).
- **`--no-actor-fastpath`:** Disable [stock delegation](ACR.md#1-zero-stock-cost--repository-layout) for eligible actor-free x86-64 files under `--acr`.
- **`--bin`, `--out-elf <path>`:** Output ELF64 path (or a clang-linked Mach-O on a macOS host; default: temp file cleaned up after run).
- **`--out-obj <path>`:** Emit a relocatable object (`ELF64` `.o` on Linux/Android, `Mach-O` `.o` on Apple, `COFF` `.obj` on Windows) or a final `.wasm` module (`wasm32`); zero external tools.
- **`--lib`:** Library mode (valid with `--out-obj`/`--link-*`; implied and required on `aarch64-apple-ios*`). Exports `(export-c ...)` symbols plus the 5 lifecycle exports.
- **`--lib-prefix <ident>`:** ASCII C identifier prefix for the 5 library lifecycle exports (`<pfx>alien_*`).
- **`--lib-tc=<gs|r15>` (`--lib-tc <gs|r15>`):**
  - Thread Context base-register mode for `x86-64-linux --lib` objects (default: `gs`).
  - `r15` emits a closed-bundle object pinning `r15` as TC with zero `%gs:`, `rdgsbase`/`wrgsbase`, or `arch_prctl` GS syscalls (compiling runtime helpers live instead of using `gs:` templates), fails closed on `!jit`, `--freestanding`, `--check-only`, XAO, and daemon modes, and isolates `--mod-cache` keys.
  - Under `r15` (and on Android x86-64, which also pins `r15`), a function that reaches no call, trap, heap allocation, write barrier, multi-value return or thread-context access may still allocate `r15` as an ordinary callee-saved register, saved and restored around its body.
  - Register-heavy call-free code such as the scalar SHA-256 block routine therefore spills no more than under `gs`, and the `-g` call-frame information records the save, so debuggers and unwinders recover the caller's thread context.
  - `--acr --lib` rejects any explicit `--lib-tc` value (`gs` or `r15`).
- **`--strict-c-abi`:** Reject narrow 61-bit `i64`/`fixnum` Alien target parameters for C `i64` (`int64_t`) `export-c` and `ffi-callback` entries (requires `--out-obj` or `--link-*`; still allows `i64`/`fixnum` returns and C `i32`/`u32` parameters).
- **`--win64-leaf-tier2`:** On `x86-64-pc-windows-msvc --lib`, let leaf `export-c` entries with a pre-effect bailout use the Tier-2 fast clone (an SEH epilogue form, recognized by the Windows unwinder, that jumps to the general trampoline). It is off by default, and the Win64 Tier-2 outcomes then keep the general trampoline. It is rejected on other targets and without `--lib`, and is live-qualified on Windows 11 23H2 ([design](ALIEN-LEAF-CABI-DESIGN.md#77-wave-4f-3-win64-tier-2-leaf-bailout-via-the-live-rtlvirtualunwind-gate-landed)).
- **`--wasm-no-eh`:** `wasm32`: emit no exception handling (no tag section, `try`, or `throw`; Alien errors trap with `unreachable` while keeping `alien_last_error`; a host exception thrown out of an `extern-c` import requires `alien_wasm_reset()` from top level before reuse).
- **`--wasm-no-simd`:** `wasm32`: emit no `v128` types or `0xFD` SIMD opcodes (runtime copies scalarized to `i64` pairs; loops stay scalar; explicit vector ops fail closed).
- **`--wasm-no-tail-call`:** `wasm32`: emit `call` + `return` instead of `return_call` / `return_call_indirect` (self tail loops keep constant stack; other tail-call chains use the host stack).
- **`--wasm-compact`:** `wasm32`: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena, and 64 KiB default nursery (explicit `--gc-size` still overrides).
- **`--wasm-strip`:** `wasm32`: omit the custom `name` section.
- **`--wasm-min-pages <N>`:** `wasm32`: initial linear memory floor in 64 KiB pages, `1..65536` (default `min(128, max-pages)`; actual initial pages = `max(image pages, N)`).
- **`--wasm-max-pages <N>`:** `wasm32`: linear memory maximum in 64 KiB pages, `1..65536` (default `4096` = 256 MiB; e.g. `32768` = 2 GiB).
- **`--wasm-stack-size <KiB>`:** `wasm32`: shadow root stack size in KiB, `128..16384` (default `1024` KiB; `192` KiB under `--wasm-compact`; 64 KiB red zone preserved; validated against `--wasm-max-pages`).
- **`--wasm-import-memory`:** `wasm32-web` only: import non-shared `env.memory` with certified `(init-pages, max-pages)` limits and omit section 5 (no defined memory).
- **`--wasm-embedded`:** `wasm32`: shorthand for `--wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip --wasm-min-pages 1` (needs no exception-handling, SIMD, or tail-call Wasm proposal; pure-scalar zero-GC modules compact down to a single 64 KiB page under `--wasm-max-pages 1`).
- **`--freestanding`:** Native Linux ELF64 `--lib --out-obj` (`x86-64-linux`, `aarch64-linux`): fail-closed zero-GC, zero-libc, `0`-undefined-symbol dead-GC shaking (`-nostdlib` linkable; rejects heap-allocating exports, pointer/string FFI, `extern-c` imports, and non-trivial top-level init).
- **`--emit-header <path>`:** Emit a deterministic C99/C++ header for lifecycle and `(export-c ...)` symbols.
- **`--emit-modulemap <path>`:** Emit a Clang/Swift `module.modulemap` for the `--emit-header` header.
- **`--android-api <N>`:** Android API level (`21..99`, default `26`) for NDK linking.
- **`--minos <ver>`:** Apple `LC_BUILD_VERSION.minos` (`major.minor[.patch]`, Apple targets only).
- **`--sdk-version <ver>`:** Apple `LC_BUILD_VERSION.sdk` (`major.minor[.patch]`, Apple targets only).
- **`--link-exe <path>`:** Emit a temp `.o` and link a native executable via host `cc`.
- **`--link-shared <path>`:** Emit a temp `.o` (`--lib`) and link a shared library (`.so`/`.dylib`/`.dll`) via host `cc` (NDK clang on Android; `lld-link`/`link.exe` on Windows; unsupported on `wasm32`).
- **`--soname <name>`:**
  - ELF `DT_SONAME` for `--link-shared` on Linux/Android (`1..255` bytes of `[A-Za-z0-9._+-]`, passed as `-Xlinker -soname -Xlinker <name>`).
  - Android defaults soname to the output filename, always adds `-Wl,-z,noexecstack` and `-Wl,-z,text`, and keeps only `(export-c ...)` plus the 5 lifecycle symbols `GLOBAL` (`rt_*`/`xa_*` stay `LOCAL`).
- **`--link-staticlib <path>`:** Emit a temp `.o` (`--lib`) and archive a static library (`.a`/`.lib`) via host `ar` (`llvm-ar rcsD --format=darwin` on non-macOS Apple cross-builds).
- **`--link-lib <name>`:** Repeatable library name (`-l<name>`) forwarded to `--link-exe`/`--link-shared`.
- **`--link-dir <dir>`:** Repeatable library search directory (`-L<dir>`) forwarded to `--link-exe`/`--link-shared`.
- **`-O1`, `--O1`:** Default fast optimization tier (full AIR-H/AIR-L optimizer and register allocator).
- **`-O2`, `--O2`:** Release optimization tier (AST CSE/SRA/BCE/inlining, FBIP reuse, known-closure specialization, running GC-slot counts).
- **`-Os`, `--Os`:** Size-aware optimization tier (keeps zero-bloat `-O2` CSE/GVN/LICM/FBIP/SIMD passes while capping inlining, skipping loop cloning/peeling, and shaking unused `--lib` `ext-bytes` runtime routines).
- **`-g`, `--debug-info`:**
  - Add DWARF 4 debug info to x86-64 and AArch64 Linux output (static ELF, `--out-obj`, `--link-*`), Apple Silicon Mach-O 64 (`--out-obj`, `--link-staticlib`, plus macOS-host `--link-exe` / `--link-shared` emitting `<out>.dSYM` via `dsymutil`), Windows x64 PE/COFF (`x86-64-pc-windows-msvc` `--out-obj`, `--link-staticlib`), and WebAssembly (`wasm32-web`, `wasm32-wasi`, `wasm32-unknown-unknown` `--out-obj` `.wasm` custom sections; see [DEBUG-INFO.md](DEBUG-INFO.md)).
  - Emits `.debug_line` (function entries plus exact per-statement lines), `.debug_info` subprograms (with formal parameters, `DW_TAG_variable` locals via `.debug_loc`, and nested `DW_TAG_inlined_subroutine` frames across ELF and Apple Mach-O 64, plus formal parameters on Win64 COFF), `.debug_frame` unwind rules on native targets (including x86-64 `rbx`/`r14`/`r15` and AArch64 `x19`..`x28` callee-saved registers), and source-named symbols for `gdb`, `lldb`, `dsymutil`, `addr2line`, `perf --call-graph=dwarf`, and WebAssembly DWARF consumers (`llvm-dwarfdump`, browser DevTools) while keeping code/data bytes identical.
- **`--debug-prefix-map OLD=NEW`:** With `-g`, rewrites source paths matching `OLD` or `OLD/` to `NEW` (repeatable, first match wins; splits on first `=`, so use `.=.` when a path contains `=`; see [DEBUG-INFO.md](DEBUG-INFO.md#7-paths--reproducible-builds---debug-prefix-map)).
- **`--diag-format=rich|plain` (`--diag-format <rich|plain>`):** Controls compiler error and warning formatting. `rich` (default) preserves the original error line and appends source-line caret snippets plus bounded edit-distance (`<= 2`) "did you mean" hints; `plain` (or `ALIEN_DIAG_PLAIN=1`) prints only single-line raw diagnostics.
- **`--warn=<unused|shadow|unreachable|non-exhaustive|implicit-any|all>` (`--warn <list>`):** Opt-in static source warnings (off by default; comma-separated such as `--warn=unused,non-exhaustive` or repeatable). `unused` reports unused imports, unused private `def-`/`defun-local` functions, and unused `let`/`let*` bindings (ignoring `_`-prefixed names and conservatively skipping `let`/`let*` bodies that invoke a locally defined `defmacro`); `shadow` reports inner `let`/`let*` bindings that shadow an outer parameter or local binding; `unreachable` reports `cond` arms after an unshadowed unconditional catch-all (`t`, `else`, `otherwise`), `match` arms after an unguarded wildcard or catch-all variable pattern (preserving guarded `:when` arms and literal/constructor patterns), and dead constant-condition `(if nil ...)` / `(if t ...)` branches present in user source; `non-exhaustive` reports `(match ...)` expressions over locally declared `(data ...)` ADTs that omit one or more constructors without an unguarded catch-all; `implicit-any` reports top-level `def`/`def-` parameters or return types that omit type annotations or use explicit `any` (explicit opt-in; not included in `all` so gradual-typed code stays clean under `--warn=all`); `all` enables `unused`, `shadow`, `unreachable`, and `non-exhaustive`. Respects `--diag-format=rich|plain`, `ALIEN_DIAG_PLAIN=1`, and `--json` (emitting a structured `"warnings"` array).
- **`-Werror`, `--warn-error`:** Treat any emitted `--warn` diagnostic as a compile error (exits non-zero in both text and `--json` modes, aborting before writing any output artifact).
- **`--shake` / `--no-shake`:** Whole-program dead-code elimination (tree-shaken ELF64, AArch64, ACR, `--out-obj`/`--lib`, and Wasm32 user/data/post-pass shaking) is on by default. In programs with entry-unit code or `export-c` roots, unreachable imported module exports (`mod/fn`) and their transitive helpers are stripped before AIR lowering; standalone `(module ...)` units with no entry-unit forms retain all module exports automatically. `--no-shake` disables shaking on both native and Wasm32 (retaining unreachable imported `mod/fn` exports for direct `--call mod/fn` invocation and unshaken closure audits such as `examples/alien_os/hal/build_hal.aln`, whose Wasm `[SIZE]` lines therefore report unshaken closure sizes rather than shipped tree-shaken sizes). Dropped user definitions are still validated (name/arity, static types, `--strict-types`), so shaking never hides compile errors.
- **`--caps <list>`:** Restrict static capabilities: `none`, `all`, or a comma list of `io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`, `jit`, `try`, `ffi` (unknown names are an error).
- **`--check-contracts`:** Enable runtime `requires`/`ensures` contract checks (both targets; rejected with `--xao-cache`, `--jit-aln`, `--eval-fast`, `--compile-daemon` and the daemon controls).
- **`--verify-ir`:** Check lowered user AIR and backend invariants for x86-64 or AArch64 ELF, native objects, XAO (isolated XAO cache keys; `--fast` runs cold), and Wasm32 (`wasm32-wasi`/`wasm32-web` user AIR verification, target-sized shadow-stack frame bounds, and independent binary section/function/code-framing/memory/data checks). Rejects privileged AIR (including native FFI) and is unsupported on JIT and ACR.
- **`--no-typecheck`:** Skip offline static type checking and type-inference rounds for fast scripting/JIT iteration (see [`--no-typecheck` Reference](#--no-typecheck-reference--compatibility)).
- **`--check-only`:**
  - Run all compile checks on `--file` / `--aln-manifest` (reader, macros, name/arity, static types, `--strict-types`, `!T`, `--caps`, codegen) into a temp directory and discard the artifact without running it.
  - Prints `Checked <file> (no errors, no artifact) in <ms> ms` (or JSON `stage: "check"`); rejected with `--bin`/`--out-elf`, `--out-obj`, `--link-*`, `--run`, `--acr`, `--lib`, `--strict-c-abi`, `--a64-lse`/`--no-a64-lse`, `--a64-dotprod`/`--no-a64-dotprod`, `--assemble`, and non-compile modes.
- **`--strict-types`:** Require explicit type annotations on all top-level user defs and forbid implicit/explicit `any`, bare containers/generics, and unconstrained untyped lambdas (see [`--strict-types` Reference](#--strict-types-reference--compatibility)).
- **`--opt`:** Run proof-carrying E-Graph AST optimizer (`alien-opt`) before compile or verify.
- **`--opt-laws <path>`:** Custom agent rewrite laws file for `--opt` (disallowed with `--verify` / `--verify-native`).
- **`--opt-stats`:** Pass `--stats` to `alien-opt` and print OPT summary before compile.
- **`--opt-bin <path>`:** Override path to `alien-opt`.
- **`--out`, `--lean-out`, `--render-out <path>`:** Output path for `--lean`, `--render`, `--expand-macros`, `--emit-air`, or `--emit-air-l` (default: stdout).
- **`--module`, `--lean-module <Name>`:** Lean 4 namespace name for `--lean` (default: `AlienExtracted`).
- **`--stats`:** Print summary statistics in `--lean` or `--render` mode.
- **`--lean-bin <path>` / `--verify-bin <path>`:** Override paths to `alien-lean` / `alien-verify`.
- **`--annotate`:** Include original Alien signature comments above top-level defs in `--render` output.
- **`--render-bin <path>` / `--fmt-bin <path>`:** Override paths to `alien-render` / `alien-fmt`.
- **`--no-letstar`, `--no-thread`, `--no-cond`, `--no-and`:** Disable individual flattening passes in `--fmt` mode.
- **`--fast`:** Route compile through the warm `AF_UNIX` daemon when eligible (falls back to a cold compile).
- **`--json`:** Emit machine-readable single-line JSON output and diagnostics.
- **`--dry-run`:** Preview `--setup-git-diff` changes without writing Git config or `.gitattributes`.
- **`--profile` / `--profile-json`:** Compile an instrumented ELF64 binary and pass `--profile` / `--profile-json` on run.
- **`--trace <fn>`:** Trace calls to function `<fn>` (or `"*"` for all functions) during compiled execution.
- **`--max-bytes <N>`:** Sandbox heap limit in bytes (defaults: `--eval-fast` `1048576`, `--sandbox`/`--safe-jit` `4194304`).
- **`--max-steps <N>`:** Sandbox fuel/step limit (default: `1000000`).
- **`--timeout-ms <N>`:** Wall-clock timeout in milliseconds for `--safe-jit` (default: `5000`).
- **`--lib-dir <dir>`:** Additional trusted search root for `(import ...)` modules.
- **`--xao-cache <dir>`:** Incremental `.xao` object cache via `alien-link`.
- **`--auto-xao`:** Auto incremental `.xao` cache in `<entry_dir>/.alien_xao_cache`. Cannot be combined with `--aln-manifest`.
- **`--mod-cache [dir]`:** Opt-in all-target content-addressed module frontend and single-output artifact cache (auto-defaults to a private mode-`0700` directory under `$ALIEN_MOD_CACHE`, `$ALIEN_DERIVED_CACHE/modcache`, `$XDG_CACHE_HOME/alien-modcache`, `$HOME/.cache/alien-modcache`, `$HOME/.alien-modcache`, or `$XDG_RUNTIME_DIR/alien-modcache`; never falls back to shared `/tmp`, refuses unsafe/non-`0700`/symlinked explicit directories, and honors `NO_CACHE=1`, `ALIEN_NO_DERIVED_CACHE=1`, and `ALIEN_SCRIPT_NO_CACHE=1`). Caches per-module import metadata, parsed compiler input forms on `--out-obj` builds, and eligible single-output builds (verified on Linux ELF, Apple Silicon Mach-O `.o`, and Wasm32) using verified CLI/compiler SHA-256 digests, a deny-by-default flag allowlist, key-bound SHA-256 checksums, atomic staged output writes, and bounded pruning.
- **`--xao-linker <path>` / `--workers <N>`:** Override `alien-link` binary path / parallel compile workers for `--xao-cache`.
- **`--compiler`, `--native-compiler <path>`:** Native Stage-2 compiler binary (auto-probes `alien-compiler`, `xa_stage2`).
- **`--`:** End of options; arguments after `--` are rejected by `alien` (use `--args` for function arguments).

### Freestanding Typed Alien-S & `--lean --alien-s` Flags

Freestanding compilation (`--target x86-64-none` or `--target aarch64-none`) and direct Typed Alien-S Lean 4 extraction (`--lean --alien-s`) validate against strict positive option allowlists (see [`ALIEN-S.md`](ALIEN-S.md) and [`ALIEN-S-FREESTANDING-LEAN-DESIGN.md`](ALIEN-S-FREESTANDING-LEAN-DESIGN.md)):

- **Freestanding compile flags (`--target x86-64-none`, `--target aarch64-none`):**
  - **`--alien-s`:** Explicit Typed Alien-S mode (implied on freestanding `*-none` targets; selects the Typed Alien-S extractor under `--lean`).
  - **`--quoted-def <d1,d2,...>`:** Repeatable or comma-separated list of 0-arg quoted-def functions in `--file` providing Typed Alien-S module forms via the canonical Lisp reader (zero evaluation).
  - **`--out-bin <path>`:** Emit flat position-independent machine code bytes (combine freely with `--out-obj` and `--out-elf`; at least one primary output is required).
  - **`--emit-symmap <path>`:** Emit a deterministic manifest of leaf offsets, non-padded sizes, trap mapping, 4-tuple relocations, and per-leaf SHA-256 digests (S-expression by default; JSON when `<path>` ends in `.json`).
  - **`--emit-mir <path>`:** Emit the canonical post-RA x86-64 or AArch64 MIR dump.
  - **`--base-addr <addr>`:** Page-aligned virtual load address (`p_vaddr`, decimal or `0x`-hex) for `--out-elf`, validated across the full mapped 48-bit canonical VA span (default `0x02000000` on `x86-64-none`, `0x42000000` on `aarch64-none`).
  - **`--phys-addr <addr>`:** Page-aligned physical load address (`p_paddr`) for `--out-elf` (defaults to `--base-addr` in the low VA half; required when `--base-addr` is in the high VA half).
  - **`--entry <leaf>`:** Exported leaf name for `ET_EXEC` `e_entry` under `--out-elf` (default: first leaf in module order).
  - **`--section <name>`:** Executable section name for `--out-obj` (default `.text`).
  - **`--sym-prefix <pfx>`:** Optional ASCII symbol prefix prepended to emitted ELF, C header, and symmap leaf names.
  - **`--leaf-align <1|4|16|32|64>`:** Per-leaf code alignment in bytes (default `32`; `1` is rejected on `aarch64-none`).
  - **`--trap-mode <inline|extern|sym:NAME>`:** Bounds-trap (`rt_prim_oob`) lowering: `inline` appends a local `ud2`/`brk #1` stub (default); `extern` and `sym:NAME` emit direct external calls to a `noreturn` assembly panic stub (`--out-obj` only).
  - **`--allow-priv-isa`:** Opt-in permission for target-matching privileged `l.isa` intrinsics (`x64-*` on `x86-64-none`, `a64-*` on `aarch64-none`; off by default).
  - **`--allow-fp-simd`:** Opt-in permission for hardware `(popcnt x)` in non-ISR leaves (off by default; `(attrs isr)` leaves always require `(popcnt-swar x)`).
  - **`--ir-verify-bin <path>`:** Override path to `alien-ir-verify` invoked by `--verify-ir` (`--target *-none --strict-unpriv [--allow-priv-isa]`) prior to atomic output publication.
- **Direct Lean 4 extraction passthrough (`build/alien --lean --alien-s`):**
  - Accepts `--out <path>` only (rejecting `--lean-out`, `--render-out`, `--opt`, `--no-typecheck`, `--strict-types`, and hosted `--target` triples). Passing `--target x86-64-none` or `--target aarch64-none` automatically forwards `--isa-oracle x86-64` or `--isa-oracle aarch64` (rejecting conflicting pairs).
  - **`--source <file[:d1,d2,...]>`:** Repeatable multi-source input (mutually exclusive with `--file` and `--quoted-def`).
  - **`--standalone-leaves`:** Enable standalone runtime-leaf extraction (`xa-air-rt-s-expand` quoted-def shape, relaxing the 6-word ABI cap and `rt_*` name reservation while disallowing `struct-layout` and `call-leaf`).
  - **`--roots <a,b,...>`:** Extract only the listed root leaves, their transitive `call-leaf` callees, and referenced `struct-layout` definitions.
  - **`--emit-prelude`:** Emit the complete versioned Init-only `AlienSModel.lean` prelude (`SRes`, `Flow`, `IoEnv`, checked RAM/MMIO/atomic/ISA operations, and proved `sPopcntSwar_eq_sPopcnt`).
  - **`--import-prelude` / `--prelude-module <Mod>`:** Import the shared prelude module (default `AlienSModel`; `--prelude-module` overrides the imported module name and requires `--import-prelude`).
  - **`--mmio-model <trace|ram>`:** Select MMIO semantics (`trace` default via unified stepped `IoEnv`; `ram` opt-in for RAM-backed device fixtures).
  - **`--isa-oracle <x86-64|aarch64>`:** Opt-in target-gated privileged ISA modeling via unified stepped `IoEnv` (off by default; wrong-ISA ops fail closed).
  - **`--model-unchecked-as-checked`:** Opt-in modeling of `at-unchecked` as checked byte loads with explicit provenance comments (rejected by default).
  - **`--check`:** Re-extract in memory and compare byte-for-byte against existing `--out` (exits non-zero on 1-byte drift).
  - **`--verify-lean` / `--lean-exe <path>`:** Elaborate the emitted Lean 4 file with `lean -DwarningAsError=true` in an isolated private temporary directory (`--lean-exe` forwards as `alien-lean --lean <path>`).

### Execution Flags (`--run` / `--call` / `--jit-aln`)

- **`--run`, `--call <fn>`:** Exported function to invoke on the compiled binary or JIT (entry-unit public `def`s, reachable imported `mod/fn` exports, or any export of a standalone `(module ...)` unit; pass `--no-shake` if a binary needs to `--call` an otherwise-unreachable imported `mod/fn`). A compiled program that exports `(def xa-cli-main () ...)` owns its argv and ignores `--call`, so `--run <fn>` naming another top-level function of such a `--file` is rejected instead of silently running `xa-cli-main` (use `--run xa-cli-main`, or `--jit-aln` to call `fn`).
- **`--args <sexp>`:** S-expression argument list for `--run`/`--call` (e.g. `'("hello" 42)'`).
- **`--file-arg <path>`:** Pass raw file contents as a string argument to `--run`/`--call`.
- **`--aln-file-arg <path>`:** Pass parsed Alien forms from file as an argument to `--run`/`--call`.
- **`--raw`:** Print raw string return value (no S-expression quoting).
- **`--format-program`:** Format returned Lisp forms as a readable program.
- **`--bench <N>`:** Run benchmark loop `N` iterations.
- **`--gc-stats`:** Print GC statistics.
- **`--gc-size <bytes>`:** Override semispace GC nursery size in bytes (`1..4294967296`, clamped to 64 KiB..1 GiB, rounded up to 4 KiB on x86-64 / 64 KiB on AArch64). Also propagates at compile time into staged `--out-elf` executables (both direct and XAO builds) and scales the old-gen VA ring reservation (`clamp(semi * 16, 4 MiB, 1 GiB)`, disabled for new rings under finite `RLIMIT_AS`/`RLIMIT_DATA`, override with `ALIEN_OLD_VA_CAP=<bytes|0>`).
- **`--gc-max-heap <bytes>`:** Bake a hard old-gen heap cap (`1..4294967296` bytes) into native Linux ELF64 executables (`x86-64-linux`, `aarch64-linux`); override at runtime with `ALIEN_MAX_HEAP=<bytes>` (`ALIEN_MAX_HEAP=0` explicitly unlocks uncapped mode). Exceeding the cap raises a recoverable `Out of memory` error. On Wasm32 use `--wasm-max-pages`.
- **`--help`, `-h`:** Show help message.

### `--no-typecheck` Reference & Compatibility

`--no-typecheck` skips offline static typechecking and type-inference rounds to minimize compile/JIT latency during interactive development while keeping all runtime and isolation guarantees intact.

- **Supported modes**:
  - AOT `--file` and `--aln-manifest` (`-O1` and `-O2`)
  - Both targets: `x86-64-linux` and `aarch64-linux`
  - Direct and sandboxed JIT: `--jit-aln`, `--jit-aln --sandbox`, and Tier 2 `--jit-aln --safe-jit` (propagated to the isolated worker without weakening `fork`/`RLIMIT_*`/`seccomp-bpf` boundaries)
  - Warm daemon: `--fast` (per-request flag in the `compile-v2` RPC) and `--eval-fast` (per-request flag in the `eval` RPC)
  - Executable scripts: `alien-run --no-typecheck` (separates SHA-256 cache keys between typechecked and `--no-typecheck` builds, and works with `--no-cache` and `--build-only`)
  - Standalone incremental linker & CLI cache: `alien-link --no-typecheck` and `alien --xao-cache` / `--auto-xao --no-typecheck` (isolates cache keys per typecheck mode)
- **Rejected modes (fail closed)**:
  - Verification & extraction: `--verify`, `--verify-native`, `--lean`
  - Source/IR/tooling utilities: `--fmt` (`--fmt-in-place`/`--fmt-check`), `--emit-air` / `--emit-air-l`, `--expand-macros` (`--macroexpand`), `--render`, `--setup-git-diff`, `--reader-self-test`, standalone `--assemble`
  - Daemon lifecycle commands: `--daemon-start`, `--daemon-stop`, `--daemon-status` *(pass `--no-typecheck` per request on `--fast` or `--eval-fast` instead)*
- **`-O2 --no-typecheck` parity**: Conservatively disables type-assumed guard elision so runtime safety and `-O1 == -O2` guard parity remain preserved. At every tier, `--no-typecheck` also turns off closed-world `def-` guard elision and the unboxed `f64` internal calling convention, including the dual entries of exported `f64` functions.
- **Runtime safety invariant**: `--no-typecheck` **never** disables memory safety, runtime parameter/return/struct/`pvec`/`opt:*`/`tup:N`/`future` guards, `!T` uniqueness checks, `--caps` capability isolation, or W^X / `seccomp-bpf` sandbox limits.

### `--strict-types` Reference & Compatibility

`--strict-types` is the strict counterpart to `--no-typecheck` on Alien's checking continuum, turning gradual defaults into hard compile errors for user code:

- **What `--strict-types` rejects**:
  - Any unannotated parameter or missing `-> RetType` on user `def`, `def-`, `defun`, or `defun-local` definitions.
  - Explicit `any` or `t` in user signatures, `struct`/`data` fields, `(type ...)` targets, and inline `let`/`bind`/`lambda` annotations.
  - Bare unparameterized containers, function/future/actor-handle types, or generic user types (`vec`, `vector`, `list`, `map`, `pair`, `pvec`, `fn`, `function`, `future`, `tuple`, `pid`, or bare generic `struct`/`data` names like `Option`).
  - Unconstrained untyped `lambda` parameters (an untyped parameter on `lambda` is allowed only when constrained by a concrete expected `(fn (E ...) R)` context).
  - Branch joins of functions whose parameter types admit no common argument (`Strict type error: branches join function types ...`), whose gradual result would be a bare `fn`.
- **Import scope and macros**: The check covers imported runtime definitions, not just the entry point, so gradual modules (such as most `lib/*` modules) cannot be imported unchanged. User `defmacro` expansion helpers run in a scratch sandbox without `--strict-types`, and the expanded user code is then checked under `--strict-types`.
- **Conflict with `--no-typecheck`**: Combining `--strict-types` and `--no-typecheck` is always an error (`--strict-types cannot be combined with --no-typecheck`) across `alien`, `alien-run`, `alien-link`, and `alien-compiler`.
- **Supported modes**:
  - AOT `--file` and `--aln-manifest` (`-O1` and `-O2`) on Linux (`x86-64-linux` and `aarch64-linux`), and ACR `--out-obj` builds, including Apple Mach-O (`--target arm64-macos` or `--target arm64-apple-macos`)
  - Direct and sandboxed JIT: `--jit-aln`, `--jit-aln --sandbox`, and Tier 2 `--jit-aln --safe-jit`
  - Warm daemon: `--fast` (`compile-v2` RPC passing `strict` in the typecheck slot) and `--eval-fast` (`eval` RPC passing `strict` in the typecheck slot)
  - Verification & AIR emission: `--verify`, `--verify-native`, `--emit-air`, and `--emit-air-l`
  - Executable scripts: `alien-run --strict-types` (uses a distinct `strict` SHA-256 cache key separate from default `tc` and `--no-typecheck` `no-tc` builds, and works with `--no-cache` and `--build-only`)
  - Standalone incremental linker & CLI cache: `alien-link --strict-types` and `alien --xao-cache` / `--auto-xao --strict-types` (isolates cache keys per typecheck mode)
- **Rejected modes (fail closed)**:
  - `--no-typecheck` (mutually exclusive)
  - Source/tooling utilities: `--lean`, `--render`, `--fmt` (`--fmt-in-place`/`--fmt-check`), `--expand-macros` (`--macroexpand`), `--setup-git-diff`, `--reader-self-test`, standalone `--assemble`
  - Daemon lifecycle commands: `--daemon-start`, `--daemon-stop`, `--daemon-status` *(pass `--strict-types` per request on `--fast` or `--eval-fast` instead)*

### Compiler Environment Variables

- **`ALIEN_PAR_WORKERS=<N>`:** Controls parallel Wasm32 lowering/finishing worker count. `1` forces deterministic sequential lowering, `2..64` sets an explicit worker count with overflow-safe decimal parsing that clamps values above `64` to `64`, and `0`, empty, or non-digit values select automatic chunking. Read from `/proc/self/environ` without forking on Linux, with `/bin/sh` fallback when procfs is absent; on macOS/Darwin where `/proc/cpuinfo` is absent, automatic mode probes `/usr/sbin/sysctl -n hw.ncpu` (capped to `1..16`). Output is bit-identical across all worker counts.

### Common Recipes

```bash
# Fast scripting / JIT iteration with --no-typecheck
build/alien-run --no-typecheck my_script.aln
build/alien --jit-aln app.aln --no-typecheck --run demo
build/alien --fast --file app.aln --no-typecheck --bin build/app
build/alien --eval-fast '(def sq ((x i64)) -> i64 (* x x))' --no-typecheck --run sq --args '(9)'

# Strict static typing across AOT, script runner, and formal verification
build/alien --file app.aln --strict-types --run demo
build/alien-run --strict-types my_script.aln
build/alien --verify --strict-types --file app.aln --json
build/alien --verify-native --strict-types --file app.aln --json

# Compile, optimize, and run a pure program (-O1 default or -O2 release)
build/alien --file examples/hello_pure.aln --opt --opt-stats --run demo
build/alien --file bench/mini_alien.aln -O2 --out-elf build/mini_alien_o2

# Tree-shaken AOT binary with contract checks, strict caps, and JSON output
build/alien --file app.aln --shake --check-contracts --caps none --json --bin build/app

# Zero-temp-file W^X JIT execution (or Tier 1 / Tier 2 sandboxed JIT)
build/alien --jit-aln examples/multicore_actors.aln --run demo
build/alien --jit-aln untrusted.aln --sandbox --max-steps 500000 --run entry
build/alien --jit-aln untrusted.aln --safe-jit --timeout-ms 2000 --run entry

# One-command formal verification (Lean 4 or zero-dep native verifier)
build/alien --verify --file app.aln --opt --json
build/alien --verify-native --file app.aln --opt --json

# Trace and profile a run
build/alien --file app.aln --trace my-fn --profile-json --run main

# Run the Concurrency Guide's loopback TCP echo example (save as tcp_echo.aln)
build/alien --acr -O2 --lib-dir lib --acr-workers 4 --file tcp_echo.aln --run main
# Cross-compile the same example for Linux AArch64
build/alien --acr --target aarch64-linux -O2 --lib-dir lib --file tcp_echo.aln --out-elf build/tcp_echo_arm64
```

### `--json` Diagnostic Schema

Across all CLI modes, `--json` emits a single-line JSON object containing:

- **`ok`:** Boolean (`true` on success, `false` on error).
- **`stage`:** Pipeline stage where execution completed or failed (e.g. `cli`, `opt`, `compile`, `verify`, `eval-fast`, `fmt`).
- **`kind`:** Error or result classification.
- **`fn`:** Function name associated with a diagnostic (when applicable).
- **`error`:** Human-readable error message on failure.
- **`ms`:** Elapsed wall-clock time in milliseconds.
- **`backend`:** On build results, the path that produced the binary: `x86-64`, `aarch64`, `daemon` (warm-daemon build), or `xao` (incremental `.xao` link).

---

## 4. Runtime Flags & Telemetry of Compiled Binaries

Standalone ELF64 executables produced by Alien (for programs that do not define their own [`xa_cli_main`](../src/xa_comp_mod_mir.aln#L1370)) accept the following runtime flags directly:

- **`--call <fn>`:**
  - **Value / Range:** Exported function name
  - **Description:** Function to invoke as entry point.
- **`--args '(<sexp> ...)'`:**
  - **Value / Range:** S-expression list
  - **Description:** Argument list passed to `<fn>`.
- **`--arg <str>`:**
  - **Value / Range:** String
  - **Description:** Pass a single string argument.
- **`--int-arg <n>`:**
  - **Value / Range:** Integer
  - **Description:** Pass a single integer argument.
- **`--bench <n>`:**
  - **Value / Range:** `0..4294967295`
  - **Description:** Execute the call in a benchmark loop for `n` iterations.
- **`--gc-size <bytes>`, `--gc-thresh <bytes>`:**
  - **Value / Range:** Decimal digits only, `0..4294967296`
  - **Description:** Override semispace GC heap size/threshold in bytes; values below `65536` clamp up to the `65536`-byte minimum.
- **`--gc-stats`:**
  - **Value / Range:** *(flag)*
  - **Description:** Print GC statistics on exit.
- **`--profile`:**
  - **Value / Range:** *(flag)*
  - **Description:** Print profiling summary (requires binary compiled with `--profile`; under `--profile`, [`apply`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15) uses the ordinary call path).
- **`--profile-json`:**
  - **Value / Range:** *(flag)*
  - **Description:** Emit JSON profiling summary (requires binary compiled with `--profile-json`).
- **`--`:**
  - **Value / Range:** *(delimiter)*
  - **Description:** Stop runtime flag parsing; all remaining arguments are forwarded as user arguments ([`sys-argv`](api-reference.md#os-filesystem--process-syscalls)).

**Flag error behavior:** A flag missing its required value, a malformed or out-of-range numeric argument, or an unknown option prints a single-line `error: ...` message to `stderr` and exits with status **`2`**.

**Standalone ELF size budget:**
- The CLI regression suite caps a stock `hello, world` `main` at **200,000 bytes** (`x86-64 -O1`), **208,000 bytes** (`x86-64 -O2`), and **171,000 bytes** (AArch64 `-O1`/`-O2`), including the generic dispatcher, `--call`, and runtime telemetry.
- Exported `xa-cli-main` programs own argv and omit the generic dispatcher; programs referencing `xa-jit-call` without an embedded compiler retain only argument checks and the missing-compiler diagnostic across `x86-64 -O1/-O2` and AArch64 (ACR keeps its dedicated runtime layout).

### `read-file` Input Limits

- [`read-file`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15) supports regular files as well as pipes, devices, and `/proc` files (reading until EOF).
- **Caps:** **64 MiB** for non-regular or unsized files; **256 MiB** for regular files. Exceeding either cap raises a `LispError`.
- For immutable zero-copy-style snapshots of regular files, see [`mmap-file`](api-reference.md#10-zero-libc-linux-syscalls-file-descriptors-io_uring-mmap-file--ipc) in the [API Reference](api-reference.md) (falls back to reading to EOF on empty/`st_size=0` files such as `/proc/...`, and raises `mmap-file: not a regular file` on other non-regular files).

### Telemetry & Tracing

- **`--profile` / `--profile-json`**: Compiles an instrumented ELF64 and outputs text (`PROFILE_TOP:`) or structured JSON timing/call counts on exit (cycle counter: `rdtsc` on x86-64, `CNTVCT_EL0` on AArch64). Supported on both targets (rejected with `--xao-cache`, `--jit-aln`, `--eval-fast`, `--compile-daemon` and the daemon controls).
- **`--trace <fn|*>`**: Emits UTF-8-safe JSON call trace events to `stderr` via raw `write(2)` on both targets. Any invalid UTF-8 bytes in traced values are escaped as `\u00xx`. Rejected with `--xao-cache`, `--jit-aln`, `--eval-fast`, `--compile-daemon` and the daemon controls, which cannot instrument the code they run.
- **Environment variables**:
  - `ALIEN_GC_STATS=1`: Enables GC statistics output without changing CLI arguments.
  - `ALIEN_PROFILE_JSON=1`: Enables JSON profile output on instrumented binaries.
- **Hardware crypto dispatch switches** (read once per process by the lazy capability probes, for A/B parity tests):
  - `ALIEN_NO_HW_AEAD=1`: AES-GCM, AES-ECB and ChaCha20-Poly1305 use the portable runtime code. `ALIEN_NO_HW_AEAD=2` keeps x86-64 hardware but disables the wide leaves: AES-GCM runs the 4-block AES-NI + PCLMULQDQ loop instead of 8-block VAES + VPCLMULQDQ, and ChaCha20-Poly1305 uses AVX2 shift rotates and `mul` instead of AVX-512VL `vprold` and BMI2 `mulx`.
  - `ALIEN_NO_HW_SHA=1`: `bytes-sha512` / `bytes-sha384` use the portable compressor instead of the AArch64 `SHA512H` leaf or the x86-64 BMI2 + AVX leaf.
  - `ALIEN_NO_HW_PQC=1`: the Keccak builtins (`bytes-keccak-*`), `i64-vec-ntt` and `i64-vec-pqmul` use the portable runtime routines instead of the x86-64 scalar or AArch64 SHA3 Keccak leaf, AVX2 4-lane Keccak, and AVX2 or NEON polynomial leaves.

### Profiling Reports & Flamegraphs (`tools/scripts/alien-flamegraph.aln`)

[`tools/scripts/alien-flamegraph.aln`](../tools/scripts/alien-flamegraph.aln) is the zero-dependency front end over the pure [`prof`](../lib/prof.aln) core: it reads Alien `--profile-json`, `--profile` and `--trace` output, `--gc-stats` lines, folded stacks (`root;child;leaf 42`) or `perf script` text, prints a hotspot table (or one `--json` object) and writes a self-contained SVG.

```bash
# Build app.aln with --profile-json, run it under ALIEN_PROFILE_JSON=1 ALIEN_GC_STATS=1, write flame.svg
PATH="$PWD/build:$PATH" ./tools/scripts/alien-flamegraph.aln --run -- app.aln arg1 arg2
# Sample with perf record --call-graph fp instead and keep the symbolized folded stacks for a later --diff
PATH="$PWD/build:$PATH" ./tools/scripts/alien-flamegraph.aln --run --perf --save before.folded --out before.svg -- app.aln
# Report an existing capture, or compare two captures (red grew, green shrank)
PATH="$PWD/build:$PATH" ./tools/scripts/alien-flamegraph.aln --in before.folded --out flame.svg --top 20
PATH="$PWD/build:$PATH" ./tools/scripts/alien-flamegraph.aln --diff before.folded after.folded --normalize --out diff.svg
# Check that an SVG is well-formed XML and count its script elements, on* handlers and javascript: URLs (no python3 or xmllint)
PATH="$PWD/build:$PATH" ./tools/scripts/alien-flamegraph.aln --check flame.svg --json
```

- **Profiles**:
  - Folded stacks and `perf script` samples render as interactive flamegraphs (click to zoom, Search to highlight; `--no-js` drops JS and keeps tooltips).
  - `--profile-json`/`--profile` (inclusive cycles for the top 25 functions) and `--trace` (exact call counts) render as flat hotspot charts; `--perf` symbolizes frames via `BTBL` (`[alien-rt]` for runtime) and falls back with `[SKIP]` when `perf` / `$ALIEN_PERF` is absent.
- **Diffs**: `--diff BEFORE AFTER` subtracts self weights of two hierarchical profiles (inclusive weights otherwise) and `--normalize` scales BEFORE to the AFTER total. Two profiles whose weight units differ (`cycles`, `ns` or `samples`, for example a `--profile-json` capture against folded stacks) are refused with exit status `1`.
- **Untrusted names**:
  - Frame names are sanitized once (C0/DEL/C1 -> `?`, invalid UTF-8 -> U+FFFD, truncated at 1,024 bytes, leading BOM stripped) and XML-escaped in SVG.
  - Counters cap at `2^59`, stacks deeper than 256 fold into `[+N frames]`, and ELF symbolization bounds every table walk.
- **I/O and exit codes**:
  - `--in -` reads stdin (pipe into the binary printed by `build/alien-run --build-only tools/scripts/alien-flamegraph.aln`, since `alien-run` gives scripts empty stdin); `--out -` writes only SVG to stdout (incompatible with `--json`).
  - SVG and `--save` files write atomically and refuse symlinks. Exit codes: `0` success, `1` input/build/run error, `2` usage error.

---

### Macro Expansion Cache

On Linux, `alien --file`, direct `--jit-aln`, and source-tooling modes (`--opt`, `--lean`, `--render`, `--verify`, `--expand-macros`) reuse native sandbox expansions while still applying optimization, typechecking, and capability checks (XAO and sandboxed JIT keep their own expansion paths).

1. **Imported module tier:** Caches eligible private-macro modules with no imports or macro-free transitive imports (including already-cached dependencies); the key covers only the target and those dependencies.
2. **Whole-program tier:** If macros remain, caches the full source or ordered import bundle with native SHA-256 verification and zero expansion subprocess forks on hit.

- **Key & fingerprinting:** Includes source bytes, entry kind, runtime mode (`acr` vs `stock`), format version, and compiler fingerprint (resolved path, stat tuple, and SHA-256 cached in `comp_*.sha256`).
- **Permissions & eviction:** Payloads and sidecars use mode `0600` in a private mode-`0700` directory (symlinks bypassed); corrupt entries rebuild, and writes prune to ~512 entries plus stale staging files older than 24h.
- **Directory precedence & bypass:** Uses `ALIEN_MACRO_CACHE`, then `ALIEN_DERIVED_CACHE/macros` (Makefile default), then `XDG_CACHE_HOME/alien-macros`, then `$HOME/.cache/alien-macros` (fallback `$HOME/.alien-macros` / `$XDG_RUNTIME_DIR/alien-macros`; relative `ALIEN_MACRO_CACHE` / `ALIEN_DERIVED_CACHE` disables caching). Bypass with `--no-macro-cache`, `NO_CACHE=1`, `ALIEN_NO_MACRO_CACHE=1`, `ALIEN_NO_DERIVED_CACHE=1`, or `ALIEN_SCRIPT_NO_CACHE=1`. `make clean-cache` clears marked entries in the derived cache only.

---

## 5. Warm `AF_UNIX` Compile Daemon (`--daemon-*`, `--fast`, `--eval-fast`)

For high-frequency agent edit -> compile -> run loops, Alien includes a pure-Alien, zero-libc persistent compile daemon communicating over an [`AF_UNIX`](api-reference.md#generation-pinned-af_unix-domain-sockets-8) socket.

```bash
# Start the background daemon
build/alien --daemon-start

# Warm compile (no compiler start-up per request) supporting all compile flags
build/alien --fast --file app.aln -O2 --caps none --bin build/app

# Snippet evaluation over zero-fork W^X RPC in an isolated sandbox
build/alien --eval-fast '(def sq (x) (* x x))' --run sq --args '(9)' --json

# Check status or stop
build/alien --daemon-status
build/alien --daemon-stop
```

### Operational Details & Security

- **Speed**: Warm `--fast` compiles skip compiler start-up, and `--eval-fast` evaluates over zero-fork RPC; measured latencies are in [Benchmarks & Charts](benchmarks.md).
- **Supported compile flags**:
  - `--fast` supports `-O1`, `-O2`, `--shake`/`--no-shake`, `--caps`, `--check-contracts`, `--trace`, and per-request `--no-typecheck`/`--strict-types`, falling back to a cold compile for `--profile*`, `--gc-size`, `--xao-cache`, or `--target aarch64-linux`.
  - `--eval-fast` accepts per-request `--no-typecheck`/`--strict-types` and fails closed on build-only flags (`--check-contracts`, `--trace`, `--profile*`, `-O2`, `--target aarch64-linux`, `--shake`/`--no-shake`). Daemon lifecycle commands reject build flags and restrictive `--caps`.
- **Socket & process isolation**: Uses a private per-user mode-`0700` `--daemon-dir` and **generation-pinned bounded Unix socket FDs**. `--eval-fast` executes in a subprocess-isolated sandbox guarded with `prlimit`/`timeout`.
- **Lazy sibling resolution**: Sibling tool binaries are resolved lazily via `/proc/<pid>/exe`.
- **Source-path resolution**: `--fast` resolves relative source paths from the **invoking checkout**, not the daemon's startup directory.
- **Compiler upgrades**: `--fast` and `--eval-fast` check the daemon's compiler identity (device, inode, size, mtime) on every request. After rebuilding `build/alien-compiler`, `--fast` builds cold and `--eval-fast` fails closed until you restart (`build/alien --daemon-stop && build/alien --daemon-start`).
- **Batch stdin mode**: `--compile-daemon` with `--daemon-input <file>` uses default flags (x86-64, `-O1`, shaken, all caps) and rejects restrictive `--caps`, `--check-contracts`, `--trace`, `--profile*`, `-O2`, `--target aarch64-linux`, or `--no-shake` (`--no-typecheck`, `--strict-types`, `--gc-size`, and `--gc-stats` still apply).

---

## 6. Multi-File Incremental Builds (`alien-link` & XAO Cache)

Multi-file projects using `(module ...)` and `(import ... :as ... :only ...)` compile incrementally to authenticated `.xao` object files and link into a single static ELF64 binary via `build/alien-link` ([`tools/xa_xao_linker.aln`](../tools/xa_xao_linker.aln)).

```bash
# Direct parallel incremental link (4 OS-thread workers)
build/alien-link --manifest app.manifest --out-elf build/app \
  --compiler build/alien-compiler --cache-dir .xao_cache --workers 4

# Or automatically via the alien CLI
build/alien --file app.aln --lib-dir lib --auto-xao --workers 4 --bin build/app
build/alien --file app.aln --xao-cache .xao_cache --workers 4 --bin build/app
```

### `alien-link` Flags

- **`--manifest <file>`:** Newline-delimited list of `.aln` module files to compile and link.
- **`--out-elf <path>` / `--out <path>`:** Output static ELF64 binary path (or Apple Silicon Mach-O executable / deterministic BSD `__.SYMDEF SORTED` `.a` archive under `aarch64-apple-darwin`, `aarch64-apple-ios`, and `aarch64-apple-ios-sim`, or standard Win64 COFF `.lib` archive under `x86_64-pc-windows-msvc`).
- **`--compiler <path>`:** Path to `alien-compiler`.
- **`--cache-dir <dir>`:** Incremental `.xao`, Mach-O, or COFF object cache directory.
- **`--target <x86_64-linux\|aarch64-linux\|aarch64-apple-darwin\|aarch64-apple-ios\|aarch64-apple-ios-sim\|x86_64-pc-windows-msvc>`:** Target architecture of the cached objects and output artifact (default `x86_64-linux`; aliases `x86-64-linux`, `aarch64`, `arm64-linux`, `arm64`, `arm64-darwin`, `macos-arm64`, `arm64-ios`, `arm64-apple-ios`, `arm64-ios-sim`, `arm64-apple-ios-sim`, `x86-64-pc-windows-msvc`, `x86-64-windows`, `x86_64-windows`, `win64`; cache keys and plan/signature indices are isolated per target).
  - Under `aarch64-apple-darwin`, `alien-link` caches per-module import metadata and the topologically ordered whole-program ARM64 Mach-O `.o` object (`MH_SUBSECTIONS_VIA_SYMBOLS`; `--acr`/`--acr-coop` are rejected); on macOS it links directly with `clang -arch arm64 -Wl,-dead_strip`, and on Linux it writes a deterministic BSD `__.SYMDEF SORTED` `.a` archive plus `<out>.darwin-link.json`.
  - Under `aarch64-apple-ios` and `aarch64-apple-ios-sim`, `alien-link` caches per-module import metadata and the whole-program `--lib` ARM64 Mach-O `.o` object, emitting an 8-byte aligned BSD `__.SYMDEF SORTED` `.a` archive plus `<out>.ios-link.json` (`--acr`/`--acr-coop` are rejected).
  - Under `x86_64-pc-windows-msvc`, `alien-link` caches per-module import metadata and the whole-program Win64 COFF `.obj` object, emitting a standard COFF `.lib` archive (with `/` linker member TOC) plus `<out>.win64-link.json` (`--acr`/`--acr-coop` are rejected).
- **`--workers <0..64>`:** Parallel compile worker count.
- **`--bss-size <N>`:** Override `.bss` size.
- **`--strict-types`:** Compile user units with `--strict-types` (uses isolated cache keys; mutually exclusive with `--no-typecheck`).
- **`--no-typecheck`:** Compile user units with `--no-typecheck` (uses isolated cache keys; mutually exclusive with `--strict-types`).
- **`-O2` / `--O2`:** Compile `x86_64-linux` and `aarch64-linux` user and stdlib units with `-O2` optimizations (isolated cache key; mutually exclusive with `--acr-coop`).
- **`--a64-dotprod` / `--no-a64-dotprod`:** Opt-in ARMv8.2-A `+dotprod` `sdot` codegen for AArch64 targets (OFF by default on every AArch64 target; isolated XAO cache key; mutually exclusive with each other and rejected on non-AArch64 targets).
- **`--acr` / `--acr-coop`:** Compile and link x86-64 units with the ACR green-actor runtime (preemptive or cooperative; caches `_runtime_acr_<sha>.xao2` once per compiler; `--acr-coop` is mutually exclusive with `-O2`).
- **`-g` / `--debug-info`:** Whole-program content-addressed cached Linux ELF64 `-g` build preserving full DWARF sections across all manifest modules (`x86_64-linux` and `aarch64-linux` only; rejected with a clear error on macOS, iOS, iOS-Sim, and Windows targets). Cache keys isolate `-g`, `--debug-prefix-map`, `--bss-size` (minimum `180224`), and compiler flags; reports whole-program `-g` ELF cache hits/misses (`cache_mode: "whole_program_dbg_elf"`, `elf_hit: true|false`).
- **`--debug-prefix-map OLD=NEW`:** With `-g` on Linux ELF64 targets, rewrites source paths matching `OLD` or `OLD/` to `NEW` in DWARF compile units (repeatable; requires `-g`).
- **`--json`:** Emit single-line JSON status/diagnostics.
- **`--self-test`:** Run built-in linker verification suite.
- **`--help`:** Print usage.

### Authenticated Cache Formats & Compiler-Derived Interfaces

- **Artifact formats**:
  - Uses HMAC-SHA256-authenticated **`XSG8`**, **`XAO7`** (with `BTBL` backtrace tables and non-user code barriers on both targets; units with `&` borrows use **`XAO8`**, adding `UNIQ_BORROW` / `UNIQ_BORROW_CHECKED` tables behind a 100-byte header), **`XPL2`**, and **`XIF1`** containers with `.xpu` prelude slices, `.xme` cache keys, full SHA-256 macro keys, and an explicit target tag.
  - `--xao-cache` / `--auto-xao` compile imported files as separate units and support `--strict-types`, `--no-typecheck`, `-O2`, `--acr`/`--acr-coop` (x86-64), and whole-program cached `-g` / `--debug-prefix-map` builds across Linux ELF64 (`x86_64-linux`, `aarch64-linux`), Apple Silicon (`aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim`), and Windows x64 COFF (`x86_64-pc-windows-msvc`) (rejecting `--shake`, `--caps`, `--check-contracts`, `--acr-rt-qos`, `--profile*`, `--trace`, and Android/Wasm32 targets).
- **Isolated unit parsing & exported macros**: Every module unit is parsed in isolation; only exported macros generate across units (`__xam_p<digits>_` helper aliases, separate private/public helper maps, dedicated type map). Authenticated `.xme` expansions preserve vector-literal identity without merging distinct equal literals.
- **Compiler-derived interfaces (`XIF1`)**:
  - The compiler derives each module's full interface (`struct`/`data`, `!T`, parameterized containers, `(? T)`, `(tuple ...)`, `(future T)`, `-> (values ...)`, `(def (name a b !e) ... !e)`, `(fn (A ...) R eff)`, `(type ...)` aliases, explicit typed signatures) and enforces it across `.xao2` boundaries (`UNIQ_EXPORT`/`UNIQ_CHECKED`, `UNIQ_BORROW`/`UNIQ_BORROW_CHECKED` failing with `cross-unit &borrow contract mismatch`).
  - Whole-program `data` tag bases are replayed in manifest order and pinned (`__xa_data_base`) so colliding ADT name hashes across units never share discriminants.
  - **Inferred-only types are not exported** (calls to untyped cross-unit functions receive dynamic return values); `--xao-cache` and `--auto-xao` forward `--no-typecheck` and `--strict-types` to `alien-link`.
- **Cross-module capability/effect enforcement**: Static effects are enforced at link time (`CAP_EXPORT`/`CAP_CHECKED`/`EFF_ESCAPE`/`PURE_IND_CALL`); a pure function in module A calling an `!io` function in module B is rejected at link time with `Capability error ... requires !io`.

### Cache Directory Security Requirements

`alien-link` and `--xao-cache` / `--auto-xao` enforce strict filesystem hygiene:

- The cache directory must be **user-owned** with permissions **mode `0700`** (symlinked cache paths are refused).
- The cache directory, output path, and signing key must all live beneath directories owned by **the current user or `root`**.
- Any group- or world-writable ancestor directory (such as `/tmp`) must have the **sticky bit** set.

- `alien-link` refuses any `--out-elf` path (whether existing or not yet created, including symlinks, dangling symlinks, and trailing slashes) that aliases the XAO cache key file, plan file, cache directory, or private staging directory.

---

## 7. Human Code-Review Rendering & Git Diffs (`alien-render`)

Alien keeps repositories 100% pure S-expression AST while projecting code on demand into familiar languages for human review, or into canonical 1-token Alien.

`make build/alien-render` compiles the gitignored `build/xa_render_all.aln`. The Makefile's `RENDER_MODULES` lists the [`tools/render/`](../tools/render/) shards in order: shared core, Python/JS/TS/Rust, Compact, Go, Erlang, C++, Swift, Kotlin, and self-tests. The [`tools/xa_render.aln`](../tools/xa_render.aln) CLI driver comes last so macros are defined before use.

```bash
# Render via the alien CLI
build/alien --file bench/mini_alien.aln --render py --annotate
build/alien --file examples/hello_pure.aln --render ts
build/alien --file your_app.aln --render compact --render-out app_compact.aln  # --out also works

# Standalone alien-render (9 human targets + compact)
build/alien-render --file app.aln --lang rust --annotate --out app_review.rs --stats
build/alien-render --file app.aln --lang cpp --out app_review.cpp
build/alien-render --lang swift examples/touch/counter.aln
build/alien-render --lang kotlin examples/touch/counter.aln
```

### Supported Targets & Options

- **Targets (`--render` / `--lang`)**:
  - `py` (`python`): PEP 484 typed Python
  - `js` (`javascript`): JSDoc JavaScript
  - `ts` (`typescript`): TypeScript
  - `rust` (`rs`): Rust-style view
  - `go` (`golang`): `gofmt`-clean Go with sealed-interface ADTs, generics, and multi-value returns
  - `erl` (`erlang`): Idiomatic Erlang with `-module`/`-export`/`-record`, tagged-tuple ADTs, single-assignment scoping, and native `spawn`/`!`/`receive ... after` actors
  - `cpp` (`c++`, `cxx`): C++20 with `::` namespaces, `std::variant` ADTs, `std::optional`, `std::get_if` matching, and a selective `AlVal`/`AlSym`/`AlPid` prelude
  - `swift`: Idiomatic Swift with `struct`/`enum` ADTs, `Int64`/`Double`/`String` types, `switch` matching, and `///` doc comments (available via standalone `alien-render --lang swift`)
  - `kotlin` (`kt`): Idiomatic Kotlin with `data class`/`sealed interface` ADTs, `Long`/`Double`/`String` types, `when` matching, and `//` doc comments (available via standalone `alien-render --lang kotlin` / `kt`)
  - `compact` (`alien`): Canonical 1-token Alien (`--render compact` only canonicalizes provably identical aliases)
- **Docblock preservation**: All nine human targets automatically preserve contiguous Alien `;;` docblock comments directly above top-level and module-level declarations as native doc comments (`#` in Python, `/** ... */` in JS/TS, `///` in Rust, C++20, and Swift, `//` in Go and Kotlin, `%%` in Erlang), while ignoring file banners and `;;; ====` section dividers.
- **Options**: `--annotate` emits original Alien signature comments (`# Alien:` / `// Alien:` / `% Alien:` / `; Alien:`) above top-level definitions; `--stats` prints renderer statistics; `--self-test` runs Python `ast.parse`, Node `--check`, `gofmt -e`, `erlc`, `g++ -std=c++20 -fsyntax-only` (when present), structural Erlang, Swift, Kotlin, docblock, and compact round-trip checks (skipping missing optional tools with `[SKIP]`).

### Semantics-Preserving Review Helpers

Rendered Python/JS/TS/Rust/Go/Erlang/C++20/Swift/Kotlin (plus `compact`, all 10 targets) preserves Alien's exact evaluation semantics and full typing syntax:
- Generic `data`/`struct`, `(pvec T)`, `(!vec T)`, `(!map K V)`, nullable `(? T)` (`T | null` in TS, `Option<T>` in Rust), `(tuple T1 T2 ...)`, `(future T)`, `(values T1 T2 ...)`, and typed `bind`/`mv-let`/`lambda`.
- Function-level type/effect parameters `(def (name a b !e) ... !e)`, 3-arg `(fn (A ...) R eff)`, exact numeric types `int`/`num`, `trait` (`:super`, defaults) and concrete/parameterized `impl`, `(type ...)` aliases, inline modules, `par-let`/`future`/`pmap-vec`/`pfold`, `!caps`/`!dyn`/`!unique`, inline refinements, and contracts.

- **Safe stdlib lookup helpers**:
  - [`al_map_get_or`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L476), [`al_vec_get_or`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L489), and [`al_list_head_or`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L496) cover all 6 pure stdlib helpers (`map-get-or`, `get-or`, `vec-get-or`, `pvec-get-or`, `list-head-or`, `try-parse-lisp`; see [API Reference](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6)).
  - Match Alien's strict container/index type guards, preserve `nil` map values when a key is present, and support negative vector indices.

- **Truthiness ([`al_truthy`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L336) / [`alTruthy`](../tools/render/xa_render_go_forms.aln#L1175))**: Only `nil` is falsy (`0`, `""`, and empty containers are truthy).
- **Floored integer division ([`al_div`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L509), [`al_mod`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L518))**: `/` and `mod` match Alien's floored division semantics rather than host truncation.
- **Structural equality ([`al_equal`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L427))**: Preserves structural [`equal`](api-reference.md#predicates--equality) comparisons.
- **Negative indexing**: [`at`](api-reference.md#1-1-token-type-directed-polymorphic-operations) preserves negative-index access.
- **61-bit fixnum wrap ([`al_wrap`](../tools/render/xa_render_py_js_ts_rust_expr.aln#L406))**: [`fx+`](api-reference.md#7-unchecked-61-bit-fixnum--bitwise-operations-16), `fx-`, `fx*`, and `fxshl` wrap at 61 bits.
- **Closed unions, typed actors, typed `&rest`, multi-parameter traits, and structural records**:
  - **Unions & actors:** `(or T1 T2 ...)` renders as PEP 604 `T1 | T2` (Python), JSDoc alternatives, TS union, Rust `AlienVal<(T1, T2)>`, Erlang `-type`, or `any`/`AlVal` + `/* T1 | T2 */` comment (Go/C++20). `(pid M)` renders as `Pid[M]`/`Pid<M>`/`AlPid[M]`/`AlPid<M>` (erased to `pid()` in Erlang).
  - **Variadics, traits & records:** Typed `&rest (xs (list T))` uses native variadics (`*xs: T`, `...xs`, `xs ...T`) or a packed tail collection (`Vec<T>`, `const std::vector<T>&`, Erlang list). Multi-parameter traits, `:where`, associated types `(:type Elem)` / `(Elem c)`, and return-only witness calls render across all 10 targets with erasure-collision detection; `(record ...)` / `(!record ...)` renders as TS `AlRecord<{...}>` / `ReadonlyMap<unknown, unknown>`, Python `Annotated[dict[_AlSym, Any], ...]`, Rust `HashMap<Val, Val>`, and Go `map[any]any`.
- **Idiomatic read-only borrow views (`&T`)**:
  - Non-compact targets render `&T` using native read-only views (`tools/render/xa_render_t21.aln`): Rust `&[T]`/`&HashMap<K, V>`/`&Strbuf`/`&T` (with `&arg` calls, bare re-lending, and negative-index-safe `al_vec_ref`), C++20 `const T&`, TS `readonly T[]`/`ReadonlyMap<K, V>`/`Readonly<...>`, and Python `Sequence[T]`/`Mapping[K, V]` (`collections.abc`).
  - Go and Erlang keep native collection types plus a `&borrow:` comment; Swift and Kotlin keep native read-only types; `compact` preserves `&` verbatim.
- **Collision-free identifiers**: Distinct Alien identifiers never collapse under sanitization (e.g. `foo-bar` and `foo_bar` render as `foo_bar` and `foo_bar_2`).
- **Float literals**: Rendered as native host float literals in `py`/`js`/`ts`/`rust`/`go`/`erl`/`cpp`/`swift`/`kotlin` (with helper constants for non-finite values where required) and preserved verbatim in `compact`.

### Incremental `docs/rendered/` Multi-Language Views (`make render-src`)

[`./tools/scripts/render-src.aln`](../tools/scripts/render-src.aln) (executable pure-Alien script, invoked automatically by `make all` unless `NO_RENDER=1`, or directly via `make render-src`) keeps [`docs/rendered/`](rendered/)`{py,js,ts,rust,go,erlang,cpp,swift,kotlin}/` (all 9 languages by default, overridable via `$RENDER_LANGS` or `--langs`) synchronized with every modular `.aln` source file (`src/xa_*.aln` excluding assembled [`src/xa_compiler_all.aln`](../src/xa_compiler_all.aln), `tools/xa_*.aln`, `tools/render/xa_*.aln`, `lib/*.aln`, and `examples/*.aln`):

```bash
make render-src                                            # incremental rerender (RENDER_JOBS=4, all 9 languages)
PATH="$PWD/build:$PATH" ./tools/scripts/render-src.aln --force -j 8             # force all 9 languages
PATH="$PWD/build:$PATH" ./tools/scripts/render-src.aln --langs "py go erlang"    # render a subset (or set $RENDER_LANGS)
NO_RENDER=1 make all                                       # skip docs/rendered/ during build
```

Change detection hashes both the source `.aln` file and `build/alien-render` into `.build_cache/render-stamps/`, skipping unchanged files and atomically rewriting only modified ones.

### Git Human-Readable Diffs (`--setup-git-diff`)

Configure Git so `git diff` renders `.aln` changes in Python, JS, TS, Rust, Go, or Erlang automatically:

```bash
build/alien --setup-git-diff py --dry-run   # preview config + .gitattributes changes
build/alien --setup-git-diff py             # apply atomically (also accepts js, ts, rust, go, erl)
```

`--setup-git-diff` updates Git `diff.alien.textconv` and `.gitattributes` atomically in one command, recording the **canonical absolute path** of `alien-render`.

---

## 8. Formatting & Automatic Macro Discovery (`alien-fmt`)

`build/alien-fmt` ([`tools/xa_fmt.aln`](../tools/xa_fmt.aln)) is a comment-preserving AST formatter, flattener, macro folder, and macro discoverer.

### Formatting & Checking

```bash
# Check formatting (exits 1 if any file needs formatting)
build/alien --file app.aln --fmt-check
build/alien-fmt --check src/*.aln

# Format in place (atomic rename with safety checks)
build/alien --file app.aln --fmt-in-place   # or -i
build/alien-fmt -i app.aln
```

- **Default flattening passes** (disable individually with `--no-letstar`, `--no-thread`, `--no-cond`, `--no-and`):
  - Nested `let` -> `let*`
  - Linear `let*` chains -> `->>`
  - Nested `if`/`else-if` -> `cond`
  - `then`-guard / `and` / `or` flattening
- **Structural indentation**:
  - Every mode (stdout, `-i`, `--check`) moves top-level forms/comments to column 0, top-level `(module ...)` body items/comments to module column + 2, and `def`/`def-`/`defun`/`defun-local`/`defmacro` body items/comments to definition column + 2.
  - Moved items keep their inner layout (all lines shift together), deeper forms are untouched, and multi-line strings / `|symbol|` literals never change; `--check` exits `1` exactly when `-i` would rewrite the file.
- **Typing syntax support**:
  - Preserves and formats `(type ...)` aliases, `(def (name a b !e) ... !e)`, `:where` tails (inline or one constraint per line), `(:type Elem ...)` and `(Elem c)`, N-ary/parameterized `impl` headers (never folded/macro-discovered), and `(record ...)` / `(!record ...)` (inline or one field per line with `&open [r]` last).
  - Also supports 3-arg `(fn (A ...) R eff)`, `(? T)`, `(tuple ...)`, `(future T)`, `(values ...)`, typed `lambda`/`bind`/`mv-let`/`let`/`let*`, and `(!vec T)`, `(!map K V)`, `(pvec T)`.
- **In-place safety (`-i` / `--in-place`)**: Rewrites via atomic rename and **refuses symlinks, non-regular files, read-only files, and files with more than one hard link**.

### Macro Folding & Discovery

- **`--fold-macros`**: Rewrites repeated expressions into calls of:
  - **Tier 1**: All 15 standard library macro exports from [`lib/macros.aln`](../lib/macros.aln) (`when`, `unless`, `if-let`, `when-let`, `->`, `doto`, `let-ok`, `cond-let`, `some->`, `as->`, `cond->`, `and-let*`, `let-result`, `let-some`, `do-with`); `newtype` is a compiler declaration.
  - **Tier 2**: In-file `defmacro` definitions via template anti-unification.
  - Every rewrite is **round-trip verified**: a fold is kept only if re-expanding it reproduces the original expression.
- **`--discover-macros`**: Suggests new macro definitions for repeated shapes using deterministic least-general generalization ranked by syntax nodes saved. Choose either `--discover-macros` or `--discover-higher-order`; both require an input file and cannot be combined with `-i`/`--in-place`, `--check`, `--self-test`, or formatting flags. Use `--discover-prefix <pfx>`, `--discover-min-gain <n>`, and `--discover-max <n>` only with a discovery mode.
- **`--discover-higher-order`**: Searches top-level function bodies for repeated shapes that share a `let`, `lambda`, or `bind` wrapper while parameterizing a step that references the wrapper's local variables.
  - The generated macro accepts the relevant binder names and dependent expressions as syntax so it **restores the original lexical scope** at expansion time.
  - For each shape group, it evaluates pairs from up to **5 evenly spaced source sites**.
  - A candidate requires at least **3 non-overlapping matches**.
  - **Gain metric**: Number of syntax nodes removed after accounting for the size of the new macro definition itself.
- **`--fold-discovered`**: Folds macros defined at the top of the input back into the body, checking original expressions in source order and **skipping any site where a template's free names would capture local bindings**.

### Macro Discovery Workflow

```sh
# 1. Discover candidate higher-order macro(s)
build/alien-fmt --discover-higher-order --discover-min-gain 1 --discover-max 1 input.aln > suggested.aln

# 2. Insert the suggested macro(s) before the source, but keep any shebang on line 1
{
  IFS= read -r first || :
  case "$first" in
    '#!'*) printf '%s\n' "$first"; cat suggested.aln ;;
    *) cat suggested.aln; printf '%s\n' "$first" ;;
  esac
  cat
} < input.aln > combined.aln

# 3. Fold capture-safe call sites and review the diff before adopting
build/alien-fmt --fold-discovered combined.aln > folded.aln
```

---

## 9. Standalone Toolchain Reference

All 16 native tools are written in pure-by-default Alien, compile to zero-libc static ELF64 binaries, and live in `build/`.

- **`alien`:**
  - **Source:** [`tools/xa_cli.aln`](../tools/xa_cli.aln)
  - **Purpose & Key Flags:** Unified compiler/JIT/sandbox/verify/render/fmt/daemon CLI (see [Section 3](#3-the-alien-cli-buildalien)).
- **`alien-link`:**
  - **Source:** [`tools/xa_xao_linker.aln`](../tools/xa_xao_linker.aln)
  - **Purpose & Key Flags:** Parallel HMAC-authenticated `.xao` (`XAO7`/`XSG8`/`XPL2`/`XIF1`) linker: `--manifest <file>`, `--out-elf <path>`, `--compiler <path>`, `--cache-dir <dir>`, `--target x86_64-linux\|aarch64-linux`, `--workers 0..64`, `--bss-size <N>`, `--strict-types`, `--no-typecheck`, `-O2`/`--O2`, `--a64-dotprod`/`--no-a64-dotprod`, `--acr`, `--acr-coop`, `--verify-ir`, `-g`/`--debug-info`, `--debug-prefix-map OLD=NEW`, `--fp-contract=fast\|off` (hidden; `fast` isolates the compiler cache key), `--json`, `--self-test`.
- **`alien-opt`:**
  - **Source:** [`tools/xa_opt.aln`](../tools/xa_opt.aln)
  - **Purpose & Key Flags:** Proof-carrying parallel E-Graph AST optimizer: `--file <in.aln>`, `--out <out.aln>`, `--lib-dir <dir>` (repeatable), `--emit-lean-proof <out.lean>`, `--laws <laws.aln>`, `--iters <N>` (default `4`), `--node-cap <N>` (default `250`), `--stats`, `--list-builtin-laws`, `--list-builtin-law-definitions`, `--self-test`.
- **`alien-lean`:**
  - **Source:** [`tools/xa_lean.aln`](../tools/xa_lean.aln)
  - **Pure Alien Extraction Flags:** Mechanized pure Alien -> Lean 4 extractor: `--file <in.aln>`, `--out <out.lean>`, `--module <Name>` (default `AlienExtracted`), `--roots <a,b,...>` (extract only the named definitions and their callees, module-qualified names optional; an unknown or ambiguous name fails, and only the kept code must be modelled), `--emit-prelude`, `--import-prelude`, `--lean <path>`, `--jobs <1..16>` (default `12`, capped at 8 or 12 by CPU affinity), `--stats`, `--self-test`.
  - **Typed Alien-S Extraction Flags (`--alien-s`):** Direct mechanized Typed Alien-S -> Init-only Lean 4 extractor (`AlienSModel`): `--alien-s`, `--file <in.aln>` + repeatable `--quoted-def <d1,d2,...>`, repeatable `--source <path[:defs]>`, `--standalone-leaves`, `--roots <a,b,...>`, `--out <out.lean>`, `--module <Name>` (default `AlienSExtracted`), `--emit-prelude`, `--import-prelude`, `--prelude-module <Mod>`, `--mmio-model <trace|ram>`, `--isa-oracle <x86-64|aarch64>`, `--model-unchecked-as-checked`, `--check`, `--verify-lean`, `--lean <path>` (invoked via `--lean-exe <path>` on `build/alien --lean --alien-s`), `--stats`.
- **`alien-verify`:**
  - **Source:** [`tools/xa_verify.aln`](../tools/xa_verify.aln)
  - **Purpose & Key Flags:** Zero-dependency native certifying formal verifier (0 Lean, 0 Python, 0 libc): `--file <path>`, `--equiv-orig <orig.aln>`, `--json`, `--stats`, `--self-test` (27 suites).
- **`alien-render`:**
  - **Source:** [`tools/xa_render.aln`](../tools/xa_render.aln)
  - **Purpose & Key Flags:** Code-review & compact Alien renderer (with `;;` docblock preservation): `--file <in.aln>` (or positional), `--lang py\|python\|js\|javascript\|ts\|typescript\|rust\|rs\|go\|golang\|erl\|erlang\|cpp\|c++\|cxx\|swift\|kotlin\|kt\|compact\|alien`, `--out <file>`, `--annotate`, `--stats`, `--self-test` (all 9 human targets plus `compact`, including singleton symbol types, length-variable vectors, refinement types, multi-parameter traits, associated types, and structural records).
- **`alien-fmt`:**
  - **Source:** [`tools/xa_fmt.aln`](../tools/xa_fmt.aln)
  - **Purpose & Key Flags:** Comment-preserving formatter, macro folder & discoverer: `-i`/`--in-place`, `--check`, `--no-letstar`, `--no-thread`, `--no-cond`, `--no-and`, `--fold-macros`, `--fold-discovered`, `--discover-macros`, `--discover-higher-order`, `--discover-prefix <pfx>`, `--discover-min-gain <n>`, `--discover-max <n>`, `--self-test` (299 cases), `--` before filenames that start with a dash.
- **`alien-eval`:**
  - **Source:** [`tools/eval/`](../tools/eval/) + [CLI driver](../tools/xa_eval_ext.aln)
  - **Purpose:** Self-hosted reference evaluator/interpreter with full parity for all 6 pure stdlib helpers, nestable [`xa-try`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15), parameterized containers, type/effect params, `(? T)`/`(tuple ...)`/`(future T)`/`(values ...)`, `(type ...)` refinement aliases, field invariants, [singleton symbol types](language-guide.md#singleton-symbol-types-ok--exhaustive-case), [length-polymorphic vectors](language-guide.md#polymorphic-length-parameters-f64-vec-n), and whole-program static `match`/`recv-match` validation.
  - **Key Flags:** `--eval-file <path>` (`--call <fn>`, `--args <sexp>`) or `--eval <expr>`; `--raw`, `--check-contracts`, `--gc-size <N>`, `--gc-thresh <N>`, `--gc-stats`, `--profile`, `--dist-node2`, `--self-test`. Modules must be defined in the same input (no `lib/` import resolution).
- **`alien-ir-verify`:**
  - **Source:** [`tools/xa_ir_verify.aln`](../tools/xa_ir_verify.aln)
  - **IR & MIR Verification:** `--file <aln>` checks `-O1` and `-O2` (flattening imports via sibling `alien --expand-macros` and `--lib-dir <dir>`); `--air-file <dump>` checks AIR/MIR dumps; `--strict-unpriv` enforces Tier B capability-free MIR policy (rejecting FFI, JIT, I/O, effectful closures); `--allow-priv-isa` (valid only with `--strict-unpriv`) permits strictly the narrow Typed Alien-S `l.isa` MIR lowering matrix while retaining all capability-free, no-FFI, no-JIT, and no-GC checks. AArch64 MIR dumps use the versioned `xa-air-a64-mir-dump-v2` root with per-function `csp-v1` cold-safepoint evidence; `--legacy-dump` accepts a historical `-v1` root (no gate passes it), and `--strict-binding` rejects any `csp-v1` AIR binding the post-emission passes left inconsistent (see [Verification and Security](verification-and-security.md)).
  - **Constant-Time Taint (`--ct-check` / `--ct-check-all`):** Audits AIR-L and post-RA x86-64/AArch64 MIR (`--arch aarch64`, `--ct-declassify <fn>`, `--ct-level a\|b\|both`, per-field struct specs `<fn>:<i[s\|v\|n\|x\|[fields]\|r[fields]],...>`, or `;; ct-check:` docblocks) with remediation hints and `CT-CHECK SUMMARY` (see [Constant-Time Taint Verification](CRYPTOGRAPHY.md#constant-time-taint-verification---ct-check)).
  - **Machine-Code Leaf Audit & Misc:** `--ct-leaf <elf>` / `--ct-leaf-hex <hex>` with `--leaf <sym>` audits hand-emitted crypto leaves (see [Machine-Code Leaf Audit](CRYPTOGRAPHY.md#machine-code-leaf-audit---ct-leaf)). Also supports `--arch x86-64\|aarch64`, `--target x86_64-linux\|aarch64-linux\|x86-64-none\|aarch64-none` (freestanding `*-none` targets bind the dump root to the selected ISA and require `--strict-unpriv`), `--check-encoder`, `--jobs <1..16>` (default `8`), `--compiler <path>`, `--verbose`/`-v`, `--self-test` (`--selftest`).
- **`alien-air-eval`:**
  - **Source:** [`tools/xa_air_eval.aln`](../tools/xa_air_eval.aln)
  - **Purpose & Key Flags:** Portable AIR-H / AIR-L reference interpreter & fact checker: `--file <path>`, `--eval '<air-mod>'`, `--call <fn>` (default `xa_main`/`main`), `--args '(<arg> ...)'`, `--check-facts`, `--fuel <N>` (default `10000000`), `--expect-trap <KIND>`, `--self-test` (122 checks).
- **`alien-fuzz`:**
  - **Source:** [`tools/xa_fuzz.aln`](../tools/xa_fuzz.aln)
  - **Core Flags:** Pure differential fuzzer + IR verifier + AIR-eval + batch JIT + Lean 4 oracle: `--seed <N>` (default `1337`), `--count <K>` (default `25`, self-test `15`), `--jit-batch <N>` (default `60`, self-test `40`, `0` disables), `--jobs <1..16>` (default `6`), `--compiler`, `--eval`, `--air-eval <path>`, `--opt`, `--ir-verifier`, `--ir-verify`/`--no-ir-verify`, `--lean`, `--lean-bin`, `--lean-oracle`, `--keep-workspace` (also `ALIEN_FUZZ_KEEP_WORK=1`), `--self-test`.
  - **Opt-in Families:** `--family t18a` (random closed/open records, record/type patterns, typed matches across `-O1`/`-O2`/GC64K/AArch64/`alien-eval`; `--parse-only` skips compilation) and `--family t21c` (linear length equations across all 6 vector families with literal length oracles).
- **`alien-test`:**
  - **Source:** [`tools/xa_self_test.aln`](../tools/xa_self_test.aln)
  - **Purpose & Key Flags:** 24-phase self-test harness: `--dir <D>`, `--compiler <P>`, `--eval <P>`, `--linker <P>`, `--cli <P>`, `--regress-dir <D>`, `--only <0..23>`, `--phases <LIST>`, `--jobs <1..16>`, `--work-dir <ABS>`.
- **`alien-run`:**
  - **Source:** [`tools/xa_run.aln`](../tools/xa_run.aln)
  - **Purpose & Key Flags:** Native executable script runner (`#!/usr/bin/env alien-run`, zero-fork `~11 ms` warm SHA-256 cache, `ALIEN_SCRIPT_PATH` injection, `ALIEN_SCRIPT_NO_CACHE=1` bypass, verbatim arg forwarding): `--lib-dir <dir>`, `--compiler <path>`, `--cli <path>`, `--cache-dir <dir>`, `--caps <list>`, `--check-contracts`, `--fast`, `--shake`, `--no-typecheck`, `--strict-types`, `--build-only`, `--no-cache`, `-O2`/`--O2`/`--o2`, `--gc-size <N>`/`--gc-thresh <N>`, `--self-test`, `-h`/`--help`.
- **`alien-runner`:**
  - **Source:** [`tools/xa_run_tests.aln`](../tools/xa_run_tests.aln)
  - **Purpose & Key Flags:** Native parallel test, web, examples, fuzz, and verify orchestrator: `[-j N\|--jobs N] [--gc-size <N>] [--gc-thresh <N>] [--fast\|--full] [deps\|test\|web\|examples\|verify\|all\|fuzz\|summary-selftest]` (`--fast`/`--full` apply to `web`). Also runnable as [`./tools/xa_run_tests.aln`](../tools/xa_run_tests.aln) via `alien-run`.
- **`alien-mvc`:**
  - **Source:** [`tools/mvc/alien_mvc.aln`](../tools/mvc/alien_mvc.aln)
  - **Purpose & Key Flags:** Native AlienMVC project, scaffold, route, and migration CLI: `new <app> [--template mvc\|web-api] [--prod] [--dir <parent>]`, `gen scaffold\|model\|touch-schema <Model> field:type ... [--table-id <N>]`, `gen migration <name> [--version <N>]`, `gen openapi --file <meta.aln>`, `gen client --lang ts\|aln --file <meta.aln>` (both accept `--routes-from <app.aln>`, `--fn <name>`, and `--check <path>`), `routes --file <app.aln>`, `db:status --file <app.aln>`, `db:migrate --file <app.aln>`, `dev --file <app.aln> [--port 8080]`.

### Packed ELF-to-MIR binding

`build/alien-ir-verify --strict-unpriv --verify-elf-mir <elf> --air-file <mir>` checks one nonempty `xa-air-mir-dump` under the strict MIR policy and binds it to one closed x86-64 file. The binding mode always applies `--strict-unpriv`, even if the flag is omitted.

- The `.text` payload is the complete function list in dump order. The canonical packed encoder uses an `_start` alias at the first instruction. No separately supplied startup code, runtime, or raw data directives are allowed.
- The `.data` payload consists only of the jump-table manifests in that same function order. Each ordered slot is an absolute 64-bit little-endian relocation to a verified local target. Every function entry must have a manifest field, even if empty.
- The verifier checks both `PT_LOAD` records and compares the entire image, including code, data, headers, and padding, with the trusted native encoder's output. `--compiler` selects that trusted encoder. There is no section or symbol table to trust, and an unresolved label is an error.

**MIR lowering & dump flags:**
- `--x64-edge-table` prints the verifier's x86-64 lowering edge table (runtime calls, jumps, and addresses per AIR-L op/terminator) and fails on malformed rows; `--image <exe>` also verifies a production executable's linked layout (code end, data offset, file/memory sizes with BSS, entry point).
- `--legacy-dump` is reserved for `-v1` fixtures (unused by gates). Both x86-64 (`xa-air-mir-dump-v2`) and AArch64 (`xa-air-a64-mir-dump-v2`) emit `-v2` MIR dumps with mandatory `(ev 1 ...)` evidence elements; `tests/compiler/w13_x64_edge_table_test.aln` verifies every `"rt_` literal in the x86-64 selectors against the table.

The profile caps ELF images at 16 MiB and requires printable ASCII for MIR string operands and manifest names. It does not accept ordinary runtime-linked `alien --bin` output. A successful match is a statement about the bytes read, not a SIP isolation certificate or authorization to execute the file in-process. The verifier does not load or run it.

From the repository root, run [`tests/run_os_sip_test.aln`](../tests/run_os_sip_test.aln) for the binding prerequisite gate. It rebuilds the tools and runs the binding and strict MIR regressions, without attempting SIP execution.

### Executable Alien Scripts (`build/alien-run`)

Alien's source reader skips a leading `#!` shebang on line 0, enabling directly executable scripts (`#!/usr/bin/env alien-run`) backed by a verified binary cache (`~11 ms` zero-fork warm cache hit):

```bash
# Run directly with shebang (or invoke via build/alien-run)
PATH="$PWD/build:$PATH" ./tools/scripts/render-src.aln --force -j 8
PATH="$PWD/build:$PATH" ./tools/scripts/sync-doc-links.aln --check
build/alien-run --caps none --check-contracts my_script.aln arg1 arg2

# Compile/fetch cached ELF binary path only, or bypass cache / offline typechecking
build/alien-run -O2 --shake --build-only my_script.aln
build/alien-run --no-cache --fast --no-typecheck my_script.aln --dry-run

# Built-in self-test suite
build/alien-run --self-test
```

- **Caching & environment**:
  - Hashes the script, transitively imported modules (auto-detecting `<repo>/lib`), compile flags (`-O2`, `--caps`, `--check-contracts`, `--shake`, `--fast`, `--no-typecheck`, `--strict-types`, giving distinct `tc`/`no-tc`/`strict` cache keys), and compiler/CLI fingerprints into a mode-`0700` user-owned `--cache-dir` (`$ALIEN_SCRIPT_CACHE`, else `<repo>/.build_cache/scripts`, else `${TMPDIR:-/tmp}/alien-script-cache-<uid>`).
  - `ALIEN_SCRIPT_NO_CACHE=1` bypasses caching (unless `--build-only` is passed); warm hits reuse the ELF and inject canonical `ALIEN_SCRIPT_PATH`.
- **Entrypoint & source consistency**:
  - Scripts must define an exported `(def xa-cli-main () ...)` (defining `main`, `def-`/`defun-local`, module-scoped `xa-cli-main`, or omitting it from `(export ...)` fails with exit `1`).
  - Edits during compilation trigger a re-hash/recompile, and the compiler reads a private staged snapshot of the exact hashed bytes so symlink retargets or concurrent files cannot poison a cache key.
- **Capabilities & flags**:
  - `--caps <list>` accepts `none`, `all`, `*`, or a comma list of `io,fs-ro,fs-rw,fs,net,exec,actors,jit,try`.
  - `--gc-size <N>` / `--gc-thresh <N>` before `<script.aln>` tune `alien-run` itself, while after `<script.aln>` they tune the script; all args after `<script.aln>` (or `--`) forward verbatim to [`(def xa-cli-main () ...)`](../tools/xa_run.aln#L7).
- See [`lib/SCRIPTING.md`](../lib/SCRIPTING.md) for the complete `alien-run` guide and opt-in [`lib/`](../lib/) scripting modules ([`{str,sjson,cli,sh,bench,testkit,san_probe,prof}`](api-reference.md#scripting-extensions)).
### AlienOS Release Tool (`build/alien-pkg` / `tools/scripts/alien-pkg.aln`)

`build/alien-pkg` (built by `make build/alien-pkg` or `make tools` from [`tools/scripts/alien-pkg.aln`](../tools/scripts/alien-pkg.aln)) builds and checks AlienOS boot-pkg artifacts ([AlienOS Boot, Packages & Keystore Design](ALIEN-OS-BOOT-PKG-KEYSTORE-DESIGN.md) Sections 4, 5 and 9.1, Appendix B) over the shared codecs, so its envelope, signature and CID checks are the boot path's own; `verify` is codec-level slot verification and does not cover executable image admission or the kernel's companion-policy bindings (`AOSP1`, `AOSN1`, `AOSD1`, `AOSH1`):

```bash
./build/alien-pkg anchors --epoch 1 --device-class 1 --thr 1,1,1,1 --pin <aosbs1> --key demo:1 --key demo:2 --key demo:3 --key demo:4 --out aost1.bin
./build/alien-pkg build --spec files.spec --out files.bundle
./build/alien-pkg release --spec release.spec --out slot.bin --first-release --history-out releases.txt
./build/alien-pkg release --spec next.spec --out slot2.bin --history releases.txt --history-out releases2.txt
./build/alien-pkg verify --slot slot.bin --anchors aost1.bin --partition-size 1048576 --tier 1 --stage1-version 1 --svn-bound 4294967295
./build/alien-pkg inspect slot.bin
```

- **Subcommands**:
  - `anchors` writes a validated `AOST1` set; `build` compiles a manifest spec into `SysBundle`; `sign` writes a `SIG-HYBRID-1` SigBlock; `inspect` decodes `AOST1`/`AOSU1`/`AOSA1`/`AOSI1`, slot images, bundles, and post-v1 `AOSPR1`/`AOSUPD1`/`AOSUF1`/`AOSKW1` artifacts by magic (within 1 MiB or `--partition-size`, clamped to `BPK-STR-CAP`; post-v1 helpers live in [`tools/scripts/alien_pkg_m5.aln`](../tools/scripts/alien_pkg_m5.aln)).
  - `verify` checks a slot image against anchors and device facts (partition size, tier/chunk size, Stage 1 version, svn bound, floor, epoch budget, `--lineage`, `--rotation`, `--recovery-slots`) in Section 4.4 order, including roots 3 and 10, committed rotations (`trust_pkg_digest`), tier masks, and CIDs.
  - `release` reads inputs once (pre-open `S_IFREG` check + `O_NONBLOCK`/`O_NOCTTY` open + kernel `AT_EMPTY_PATH` `S_IFREG` check), recomputes bundles and blobs, validates `AOSI1` and companion `AOSP1`/`AOSN1`/`AOSH1`/`AOSD1` policies (including `dom=2` trust, V6 trust agreement, pre-mount closure, `dom=17` decoder binding, and 1-to-1 FS/Net/UI projections), checks release history, runs full `verify` on the finished slot, and always acquires `<out>.lck` (plus ordered `<ho>.lck` when `--history-out` is set) so slot-only and `--history-out` invocations targeting the same `--out` serialize cleanly: `--history-out` stages both slot and history before linking history with no-clobber `ln -T` and committing the slot via `sys-rename` (reporting complete vs incomplete inode-checked rollback on failure; a dedicated private directory isolates from uncooperative concurrent writers, while process interruption strictly between `link` and `rename` or power loss without filesystem `fsync` across distinct filesystems can still leave history and slot diverged).
  - Optional companion and board keys: `aosp1_profile`/`aosp1_file`, `aosn1_file`, `aosh1_file`, `aosd1_file`, `ui_tier` (`0|1`), `ui_refresh_hz` (`1..1000`), `ui_takeover_credits` (`0..2`), `ui_resident_max` (`1..2^52-1`), `net_prereqs_ok` (`0|1`), `arch_abi` (`1|2`), `ram_base`, and `ram_len`.
  - `--strict-runtime` additionally enforces native ELF64 admission on `kernel` and `init` (plus exact ELF/MIR parity) and requires real companion inputs for non-zero policy digests (`aosp1_file` or `aosp1_profile` for `aosp1`, anchor-pin verification for `aosbs1`, and `aosn1_file`/`aosh1_file`/`aosd1_file` for non-zero `aosn1`/`aosh1`/`aosd1`).
  - **Post-v1 subcommands** ([Post-v1 Spec](ALIEN-OS-BOOT-PKG-POSTV1-DESIGN.md), Sections 2-3):
    - `install-verify` verifies a dynamic `.aosa` (`--aosa`, `--store-sig`, `--anchors`, manifest-driven `--pub-sig`/`--pub-key`/`--pub-thr` required iff `sig_policy=3`, and either `--entry`/`--resource` for full payload CID+size verification or explicit `--manifest-only`) auth-before-parse through `lib/os_boot_sig.aln` and `lib/os_pkg_install.aln` across full up-to-32-anchor `AOST1` sets (including >16 STORE anchors), refusing `ipc`/`ks`/`ui` requests.
    - `rotate-pub` emits and self-verifies a tri-signed `AOSPR1` publisher key-rotation bundle (`<out>.aospr1` + `.{old,new,store}.sig`) from `--app-id`, `--rot-seq`, `--device-class`, `--lineage` (non-zero), `--old-key`/`--old-thr`, `--new-key`/`--new-thr`, `--store-key`, and `--out`, refusing pre-existing destination paths, identity rotations, duplicate keys or component public keys, STORE/publisher component-key reuse, and output/key path collisions, serializing cooperating invocations under `<out>.lck` via exact-destination no-clobber `ln -T` (rejecting files, directories, and symlinks to directories with `EEXIST`) with `(st_dev, st_ino)`-checked best-effort non-recursive rollback (callers sharing an output directory with uncooperative concurrent writers should publish into a dedicated private directory, since POSIX provides no atomic compare-and-unlink syscall).
    - `ota-stage` is an offline host preflight validator for `AOSUPD1` containers (`--ota`, `--anchors`, `--device-class` bound to `AOST1`, `--tier`, `--stage1-version`, `--svn-floor`, `--rec-floor`, `--max-svn`, `--run-seq`, `--run-svn`, `--run-schema`, `--aosh1`, optional `--retained-rec-svn`) via `lib/os_boot_ops_v2.aln` (sets `net_prereqs_ok=true`; on-device AlienNet certification and retained-recovery provenance are enforced at runtime).
    - `board-qual` evaluates all 25 fields of a Section 11.1 `BoardQualReport` from `--spec <file>` (`qual_mode fixture|physical`, watchdog/memory/TPM-NV/reset/MOR/CRB/NOR/VB gates) via `lib/os_boot_ops_v2.aln` with zero aliased or hardcoded fields.
    - `sign` also accepts post-v1 signature kinds `4` (`APP-STORE`), `5` (`APP-PUB`), and `10` (`PUB-ROT`).
  - Unknown/repeated options (other than repeatable `--key`, `--pub-key`, `--entry`, `--resource`, `--old-key`, `--new-key`, and `--store-key`), unknown/unsupported spec keys (`net`, `ui`, `ks` in `build`), or out-of-range fields (including optional board keys) fail before reading payload files. Exit status: `0` ok, `1` refused, `2` usage.
- **Keys**: `demo:1..8` are public test seeds (never for devices): `1..4` are the Appendix C anchors and `5..8` a second set for rotations to distinct keys; otherwise a key file holds two hex lines, the Ed25519 seed and the ML-DSA-65 seed. Signatures are deterministic.
- **Device facts**:
  - Uncommitted rotations require `--lineage` (Stage 1 `lineage_id`), profiles without `--rotation` (or spec `rotation 0`) accept only the embedded epoch-1 anchors, and recovery releases carry no device-store binding.
  - History rows are `kind class schema_epoch release_seq aosu1 spaces`; `--history` requires an earlier matching row, while `--first-release` starts a new kind/class lineage.
- **Tests**: `make verify-alienboot` runs [`tests/run_os_bpk_codec_test.aln`](../tests/run_os_bpk_codec_test.aln) and [`tests/run_os_init_test.aln`](../tests/run_os_init_test.aln), which exercise the tool end to end including companion policy files and `--strict-runtime`.

### Alien-ML Serving Launcher (`tools/scripts/alien-ml-serve.aln`)

[`tools/scripts/alien-ml-serve.aln`](../tools/scripts/alien-ml-serve.aln) is a one-command OpenAI serving launcher built on [`lib/ml/model_detect.aln`](../lib/ml/model_detect.aln). It detects the architecture, quantization, shard set, weight size, TP degree and engine of a model directory, prints a startup plan with the exact launch line, and serves the 4-GPU TP4 engines (`tp4-awq`, `tp4-qwen3`) through [`lib/ml/tp4_oai_server.aln`](../lib/ml/tp4_oai_server.aln):

```bash
./tools/scripts/alien-ml-serve.aln --model /path/to/llama3_3_70b_awq_int4 --vram-gb 24 --plan-only
./tools/scripts/alien-ml-serve.aln --model /path/to/qwen3_235b_a22b_gptq_int4 --plan-only --json
./tools/scripts/alien-ml-serve.aln --model /path/to/llama3_3_70b_awq_int4 --vram-gb 24 --port 8080
```

- **Flags:** `--model <dir>` (required), `--vram-gb N` (per-GPU VRAM for the TP recommendation, default `80`), `--port P` (`1..65535`, default `8080`), `--plan-only`, `--json`, `--help`, and the serving knobs `--max-seqs`, `--max-ctx`, `--nblocks`, `--tmax` (a supported token bucket), `--rt-bin`, `--ready-file`, `--stop-file` and `--alien-bin` (default `build/alien`).
- **Plan:** `--plan-only` never touches a GPU or daemon. The launch line is POSIX-shell quoted and, for `tp4-*` engines, carries `ALIEN_ML_SHM=0 CUDA_VISIBLE_DEVICES=0,1,2,3`. The `235B` MoE engine defaults to `fcfs` prefill with a `192` mix budget, and AWQ to `aged-srpf` with `128`.
- **Live launch:** runs only for `tp4-*` engines and only from the repo root (`lib/`, the `alien` compiler and the script must resolve). Because the HTTP server needs the ACR runtime, the launcher compiles an ACR build of itself (`build/alien --acr -O2`) into a temp directory and re-runs it with `ALIEN_ML_SHM=0` and `CUDA_VISIBLE_DEVICES=0,1,2,3` (unless already set), streaming its output.
- **Relationship to `build/alien-serve`:** `make alien-serve` builds the separate single-GPU Llama server from [`tools/ml/alien_serve.aln`](../tools/ml/alien_serve.aln). Plans for the `llama3-serve` engine print a `make alien-serve && build/alien-serve --call main -- --ckpt-dir ...` launch line; other engines are plan only.
- **Exit status:** `0` for a printed plan, `--help`, or a server that shut down cleanly; `1` for invalid or flag-shaped arguments, any `model_detect` error, an engine without a launcher, a launch outside the repo root, or a failed ACR build.
- **Tests:** [`tests/ml/m15_tp4_serve_ux_preempt_test.aln`](../tests/ml/m15_tp4_serve_ux_preempt_test.aln) (run by `tests/ml/run_ml_tests.aln`) checks plans over mock model directories, every fail-closed path, and a live 70B launch on 4 GPUs.

### Parallel Subsystem Test Targets & Fast/Full Tiers

All major subsystem and formal-verification runners support parallel execution and fast/full optimization tiers:

- **`make test-lib` / `make test-lib-fast`:**
  - **Runner / Behavior:** `tests/run_pkg_test.aln` (201 library suites including `audio_rt`; `--fast` runs `-O2` + `-O2 GC64K` and omits `-O1` & QEMU `aarch64`)
  - **Parallelism & Tier Knobs:** `PKG_TEST_JOBS=16`, `PKG_TEST_FAST=1`, `PKG_TEST_ARGS='--fast\|--full --jobs N'`
- **`make test-mvc` / `make test-mvc-fast`:**
  - **Runner / Behavior:** `tests/mvc/run_mvc_tests.aln` (parallel pure/negative/wasm32/ACR/AlienPic suites; `--fast` omits `-O1` duplicates, QEMU, and slow CLI scaffold)
  - **Parallelism & Tier Knobs:** `MVC_TEST_JOBS=16`, `MVC_TEST_ARGS='--fast\|--full --jobs N'`
- **`make test-db`:**
  - **Runner / Behavior:** `tests/db/run_all_db_tests.aln` (parallel fail-closed runner over all `tests/db/*.aln` suites)
  - **Parallelism & Tier Knobs:** `DB_TEST_JOBS=16` (`--jobs N`, `--filter SUBSTR`)
- **`make test-db-mobile`:**
  - **Runner / Behavior:** `tests/db_mobile/run_db_mobile_tests.aln` over [`lib/suite_runner.aln`](../lib/suite_runner.aln): runs `tests/db_mobile/*_test.aln` in parallel temp dirs (`--caps none --strict-types -O2` for pure suites, `build/alien-run` for scripts), then re-runs pure suites as `wasm32-wasi` under Node `>= 20` (`[SKIP]` if Node or trusted `timeout` is absent); part of `make check`.
  - **Parallelism & Tier Knobs:** `DB_MOBILE_TEST_JOBS=8` (`1..16`), plus direct `--filter SUBSTR` and `--no-wasm` (skips wasm32 pass and Node fixtures with `[SKIP]`).
- **`make test-audio-rt`:**
  - **Runner / Behavior:** `tests/audio_rt/run_audio_rt_tests.aln` (fail-closed runner over the `audio_rt` suites listed in its manifest: pure suites run in parallel with `--caps none --strict-types -O2`, effectful toolchain audit/oracle suites run with `-O2`, plus the Lean gate of `make verify-audio-rt`, skipped with a `[SKIP]` line when `lean` is missing)
  - **Parallelism & Tier Knobs:** `AUDIO_RT_TEST_JOBS=4` (`--jobs N` in 1..16, `--filter SUBSTR`, `--lean-only`, `--require-lean`)
- **`make test-game` / `make verify-game` / `make games-site`:**
  - **Runner / Behavior:** `tests/game/run_game_tests.aln` runs pure `--caps none --strict-types -O2` AlienGames SDK, schema-hash drift, *Saucer Breaker*, *Nebula Drop*, *Swarm of Gliese*, *Kepler Dash*, `AGMP` live mutator, Ed25519 signed `AGMP1` remote stream, and native serve-loop host suites (`tests/game/*.aln`), builds the zero-server Wasm32 showcase static site (`tools/scripts/build-games-site.aln` -> `build/games-site/`), and executes headless Wasm32 E2E tests (`tests/web/games_wasm_e2e_test.mjs`) under Node; `make verify-game` runs `bench/verify/game/check-game-extraction.aln` (fresh `alien-lean` extraction check + 21 Lean 4 theorems over `lib/game/{core_step,agin_frame,agdl_frame,agst_frame,agmp_guard}.aln`, `0 sorry`, standard axioms only).
  - **Parallelism & Tier Knobs:** `make games-site` builds `build/games-site/` directly for local preview or static Pages deployment; companion scripts [`tools/scripts/alien-games.aln`](../tools/scripts/alien-games.aln) and [`tools/scripts/emit-game-sfx.aln`](../tools/scripts/emit-game-sfx.aln) provide CLI packaging and Wasm SFX generation.
- **`make test-dw`:**
  - **Runner / Behavior:** `tests/run_pkg_test.aln dw` (AlienDW warehouse + loopback `dw.dist_net` suite)
  - **Parallelism & Tier Knobs:** `PKG_TEST_FAST=1`
- **`make test-dw-stream`:**
  - **Runner / Behavior:** [Native ALDW streaming C ABI](ALIEN-DW-GUIDE.md#live-aldw-batch-streaming): CPU validation and live CUDA parity and throughput on supported devices
  - **Parallelism & Tier Knobs:** `CC`
- **`make test-touch`:**
  - **Runner / Behavior:** `tests/touch/run_touch_tests.aln` (consolidated mobile VM/AOT/Wasm32/MVC suite)
  - **Parallelism & Tier Knobs:** none
- **`make test-touch-native-codegen`:**
  - **Runner / Behavior:** `tests/touch/test_native_codegen_parity.aln` (4-engine `ATOB v2` semantic parity across `AMBC v1`, `C11 AOT`, `swiftc` Swift 6, and `kotlinc`/JVM 21 Kotlin, compiled-C constant drift check, multi-unit coexistence, binary `.class` checks, and atomic eject/asset containment security tests)
  - **Parallelism & Tier Knobs:** none
- **`make bench-media`:**
  - **Runner / Behavior:** `bench/media/run.aln` (pinned libpng, Wuffs, and libwebp arms against Alien on the 18-row baseline scored set: parity, then rotated pinned rounds into `results.json`; `--oracles` and charts per `bench/media/README.md`)
  - **Parallelism & Tier Knobs:** `MEDIA_BENCH_DIR`, `MEDIA_BENCH_ROUNDS`, `MEDIA_BENCH_CPU`, `ALIEN_MEDIA_DEPS_DIR`
- **`make test-media`:**
  - **Runner / Behavior:** `tests/media/run_media_tests.aln` (PNG and VP8L golden vectors against the pinned libpng and libwebp decodes, 2,000-mutant presubmit fuzz tiers, `wasm32` build check; also `run_pkg_test.aln media`, which always runs the fast tier; `--oracles` adds the differential oracle job against prebuilt C arms; `MEDIA_TIER=full` runs the 100,000-mutant tier and adds -O1, -O1 GC64K, and AArch64)
  - **Parallelism & Tier Knobs:** `MEDIA_TIER=full`, `ALIEN_MEDIA_DEPS_DIR`
- **`make test-browser`:**
  - **Runner / Behavior:** `tests/browser/run_browser_tests.aln` (security, corpus, fuzz, wasm32, live loopback)
  - **Parallelism & Tier Knobs:** none
- **`make test-ml-cpu`:**
  - **Runner / Behavior:** `tests/ml/run_ml_tests.aln --fast cpu` (`m0,m1a,m1b,m2b,m3a,m3b,m4`; pass `ML_TEST_ARGS=--full` for `m2a,m8` + 3-mode matrix), then `tests/ml/m15_model_detect_and_size_test.aln` (the `lib/ml/model_detect.aln` model auto-detector and the size ratchet) and `tools/scripts/check-ml-rt-size.aln --check` (per-header, embedded-PTX, and `alien-ml-rt` / `libalien_ml_rt.so` byte budgets: 12 MiB for packed-PTX builds, the legacy budget for unpacked ones; `--require-packed`, passed when `ML_RT_PACK_PTX=1`, fails an unpacked build; `--lib PATH` overrides the library path, and an artifact that is not built is a `[SKIP]`)
  - **Parallelism & Tier Knobs:** `ML_TEST_JOBS=8`, `ML_TEST_ARGS='--fast\|--full --jobs N'`
- **`make test-ml-mobile`:**
  - **Runner / Behavior:** `tests/ml_mobile/run_ml_mobile_tests.aln --full --jobs 4` ([on-device ML runtime](ALIEN-ML-MOBILE-DESIGN.md)): runs all 18 suites of `tests/ml_mobile/manifest.txt` in parallel (manifest audit, strict pure builds, `alien-fmt --check`, size caps, bit-exact kernel vectors across GCC/Clang `-O0`/`-O2`/`-O3`/`-Os` for scalar/NEON/DotProd/I8MM under sanitizers, `qemu-aarch64` `cortex-a53`/`cortex-a76`/`max`, wasm32 under Node/Bun, container/plan/runtime/packer/tokenizer/mobile/Metal suites, the Whisper + Silero VAD v5 speech suite, the SigLIP + CLIP vision suite, and the Alien-native `Q8_0` kernel suite).
  - **Additional Audits:** Dispatch/ISA/FMA/shipped-object/FP-env/footprint audits, container/plan validators (C vs Alien parity on prefix/TENSORS/PLAN/MEMPLAN fixtures), validator mutation self-check, and faulting guard canaries.
  - **Parallelism & Tier Knobs:** `MLM_TEST_JOBS=4`, `MLM_TEST_ARGS=--full` (or `--fast` for `-O2` only), `LLD`, `WASM_LD`, `LLVM_OBJDUMP`.
- **`make test-os-hal`:**
  - **Runner / Behavior:** `tests/run_os_hal_core_test.aln`, `tests/run_os_hal_leaf_test.aln`, `tests/run_os_hal_modularity_test.aln`, `tests/run_alienhal_platform_test.aln`, `tests/run_alienhal_rot_test.aln`, `tests/run_alienhal_bus_test.aln`, `tests/run_alienhal_brokers_test.aln`, `tests/run_alienhal_flash_test.aln`, `tests/run_alienhal_auth_rng_test.aln`, `tests/run_alienhal_drivers_test.aln`, `tests/run_alienhal_integration_test.aln`, `tests/run_os_hal_capstone_a64_test.aln` (optional `OS_HAL_A64_ARGS` such as `--require-a64-user --require-a64-link`), and `bench/alien_os/alienhal_bench.aln --check` (HW-HAL core API, layer-1 leaves, profile closures, firmware-table/Arm64 platform, Root-of-Trust / `BOOT-STAGE1` TPM CRB/TIS and OTP, embedded bus/read-only flash, model-first time/power/auth/RNG/consented-power brokers, v1 raw-flash reader/`boot-slot-read`/RAM `FsBackend`, `web_hal_bridge.mjs`, NVMe / overwritable `FsBackend` / joint NIC `LinkBackend` / Ring-3 xHCI/HID/`inputd`/sensor drivers, 4-leg cross-subsystem integration across desktop/networking/keystore/AlienFS, Capstone Unified AArch64 13-leaf Typed Alien-S GICv3/VirtIO-MMIO MIR/provenance/live parity + full Tier-2 EL1 kernel link gate, `examples/alien_os/hal/build_hal.aln` linked deltas, and Section 10 benchmark JSON/SVG/C11 parity check; `--no-build` skips the compile probes).
  - **Parallelism & Tier Knobs:** none
- **`make bench-alienhal`:**
  - **Runner / Behavior:** `bench/alien_os/alienhal_bench.aln` (full HW-HAL Section 10 benchmark suite against C11 `-O3` twin `bench/alien_os/alienhal_c_ref.c`, Typed Alien-S S2 seqlock leaf, Wasm32 `-O2`, linked-delta footprints, JSON + responsive Light/Dark SVGs)
  - **Parallelism & Tier Knobs:** none
- **`make test-os-unified`:**
  - **Runner / Behavior:** `tests/run_os_unified_test.aln` (AlienOS unified SMP and Ring-3 x86-64 kernel: D4a MIR gate, pre-KVM ELF64/CLI/file guards, and live `/dev/kvm` runs; pass `--require-kvm` when invoked directly)
  - **Parallelism & Tier Knobs:** none
- **`make test-os-capstone`:**
  - **Runner / Behavior:** `tests/run_os_capstone_test.aln --require-kvm` (AlienOS Capstone certified boot, `FloorPort`, two-cut quiescence reaper, `IpcDesc32` / `ReplyTicket`, AlienFS-on-VirtIO-Blk persistence, and `NEG-1`/`NEG-2`/`NEG-3`/`NEG-7D`/`NEG-8` live 4-vCPU `/dev/kvm` suite)
  - **Parallelism & Tier Knobs:** none
- **`make test-os-capstone-aosw1`:**
  - **Runner / Behavior:** `tests/run_os_capstone_aosw1_test.aln --require-kvm` (Parses live 4-vCPU Capstone V1 + V2.1 KVM transcripts (`svn`, `floor`, `oid`, V2.1 `eff_svn`/`tpm`, rollback/tamper markers) and combines them with the verified Capstone policy model into `AOSW1`/`AOSWS1` artifacts audited by `tools/os_whole_audit.aln`)
  - **Parallelism & Tier Knobs:** none
- **`make test-os-unified-a64`:**
  - **Runner / Behavior:** `tests/run_os_unified_a64_test.aln --require-a64-user` (AlienOS Unified AArch64 Tier-1 `--strict-unpriv` MIR verification, byte-for-byte provenance, bit-for-bit x86-64 vs `qemu-aarch64` leaf parity, Tier-2 freestanding `EM_AARCH64` compile gate, and `A64-T8` honest gating)
  - **Parallelism & Tier Knobs:** `--require-a64-user`, `--require-a64-qemu`, `--require-a64-kvm`
- **`make test-sanitizers`:**
  - **Runner / Behavior:** `tests/run_sanitizers_test.aln` (`-Wall -Wextra -Werror` + ASan+UBSan, trapping UBSan, and Valgrind on `stage0_vm.c`, AlienTouch C11 core, `ext/ml_mobile/`, and `ext/db_mobile/core/`)
  - **Parallelism & Tier Knobs:** `SAN_STRICT_FLAG=--strict`
- **`make verify` (`verify-{acr,ml,crypto,mvc,domains,os,os-extract,os-unified-extract,alien-s-extract,os-capstone,alienfs,aliennet,alienboot,alienhal,os-ui,interlock,audio-rt,game,ml-mobile,os-whole-access,alienvault}`):**
  - **Runner / Behavior:** Lean 4 formal proof gates (`verify-acr`, `verify-ml`, `verify-domains`, and `verify-os` run in parallel)
  - **Parallelism & Tier Knobs:** `VERIFY_JOBS=16`

- **`build/alien-test`**: supports `--jobs N` (`1..64`, default `16`) and `--skip-bootstrap` (omits the `alien-test --only 2` Stage-2==Stage-3 rebuild with an explicit `[SKIP]` when `make compiler` already verified the fixed point).
- **`make check-test-hygiene`** (`tools/scripts/check-test-hygiene.aln`, v2): fast (`< 1 s`) audit verifying zero orphaned test suites (`tests/compiler` against `tools/xa_run_tests.aln`, `tests/{web,browser,touch,mvc,media,audio_rt,multi_target}`), zero unwired Lean proofs across `bench/verify/**` and `lib/{browser,touch}/`, and complete non-duplicate `Makefile` `verify:` prerequisites.
