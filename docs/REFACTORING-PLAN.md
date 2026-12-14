# Alien Codebase Size Policy & Phased Monolith Refactoring Plan

**Status**: Completed (2026-12-06; originally Rev 5, converged across Opus, Sol, and Neon)
**Goal**: Eliminate giant `.aln` files and giant functions across `src/`, `tools/`, and `lib/` via an enforceable Phase 0 ratchet and staged mechanical splits, while keeping parallel agent swarms, `make compiler-fast`, `make verify`, multi-target builds, and 7-language benchmarks green at every commit.

> **Completion Note (2026-12-06):** All monolith-splitting waves are complete. [`tools/size_ratchet.sexp`](../tools/size_ratchet.sexp) is now empty (`0` files and `0` functions over cap, `(max-waivers 0)`) across all policy-scoped `.aln` files (`963` at campaign close; `981` currently as new modules land under cap). Permanent enforcement lives in Phase 0 (`xat-phase0-size-lint` and `xat-phase0-modlist-sync`, documented in [`AGENTS.md`](../AGENTS.md)). Note on landed tool shard directories vs. the initial Wave R2 draft table below: the self-test suite landed under `tools/self_test/` (drafted as `tools/selftest/`) and the XAO linker landed under `tools/xao_linker/` (drafted as `tools/link/`). The baseline tables and wave history below are preserved as historical record.

## 1. Motivation & Baseline (`origin/main`, 2026-12-05)

Across 241 hand-written `.aln` source files (35,341 definitions; excluding generated `src/xa_compiler_all.aln`, `src/xa_air_rt_x64_tmpl_*.aln`, and `docs/rendered/**`):

- **`src/` *(excl. generated)*:**
  - **Files:** 41
  - **Median File:** 4,014 LOC
  - **Files > 3k / > 5k LOC:** 24 / 18
  - **Max File:** `src/xa_be_a64.aln` (28,553)
  - **Median Fn:** 7 LOC
  - **Fns > 150 / > 300 LOC:** 125 / 75
- **`tools/` *(incl. render, scripts)*:**
  - **Files:** 30
  - **Median File:** 3,437 LOC
  - **Files > 3k / > 5k LOC:** 18 / 13
  - **Max File:** `tools/xa_lean.aln` (22,623)
  - **Median Fn:** 7 LOC
  - **Fns > 150 / > 300 LOC:** 89 / 24
- **`lib/` *(incl. `ml/`, `db/`, `web/`)*:**
  - **Files:** 163
  - **Median File:** 721 LOC
  - **Files > 3k / > 5k LOC:** 9 / 1
  - **Max File:** `lib/sql.aln` (5,275)
  - **Median Fn:** 5 LOC
  - **Fns > 150 / > 300 LOC:** 18 / 5

98.8% of functions are already <= 100 LOC, but 66 files exceed target caps (`src/` > 3k: 24, `tools/` > 3k: 18, `lib/` > 2k: 24) and 232 functions exceed 150 LOC. Giant files drive merge conflicts across parallel swarms, bloat agent context windows, hide dead code, and degrade `docs/rendered/` readability.

## 2. Permanent Size Policy & Phase 0 Ratchet Linter (Wave R0)

Enforced by `AGENTS.md` and a fast (~50 ms) pure-Alien static check (`xat-phase0-size-lint`) in `tools/xa_self_test.aln` Phase 0 (wired into `make test` and `alien-test --only 0`):

### 2.1 Caps & Exact Counting Semantics
- **LOC definition**: physical newline-delimited lines in the `.aln` file (identical to `wc -l`).
- **File caps**:
  - `lib/**/*.aln`: **`<= 2,000 LOC`**.
  - `src/*.aln` and `tools/**/*.aln` *(including `tools/scripts/*.aln`)*: **`<= 3,000 LOC`**.
  - Excluded generated files: `src/xa_compiler_all.aln`, `src/xa_air_rt_x64_tmpl_*.aln`, `docs/rendered/**`.
- **Function caps**:
  - Any top-level, `(module ...)` body, or `(impl ...)` body definition (`def`, `def-`, `defun`, `defun-local`, `defmacro`, including generic headers like `(def (name a !e) ...)`): **`<= 150 LOC`** hard cap (target `<= 80-100 LOC`).
  - Keep `case` / `cond` opcode and AST dispatchers thin (1-3 LOC arms calling named helpers).
  - **Reader-compatible span scanner (One Reader invariant)**: `xat-phase0-size-lint` uses a single-pass character scanner respecting `"..."` strings (with `\"`, `\\`, multiline), `;...\n` line comments, `|...|` quoted symbols, `#(` vector literals, and quote/quasiquote (`'`, `` ` ``, `,`, `,@`) nesting. Forms nested inside `(defmacro ...)` templates or quoted datums are never counted as definitions.
  - **Structured, collision-free function identity**:
    - Every function entry keys by `(rel-path scope lowercase-name)` where `scope` is one of:
      - `top` (file top-level definition)
      - `(mod "<mod-name>")` (definition inside `(module <mod-name> ...)`)
      - `(impl "<trait>" "<type>")` (method inside a top-level `(impl (<trait> <type>) ...)`)
      - `(mod-impl "<mod-name>" "<trait>" "<type>")` (method inside `(module <mod-name> ... (impl (<trait> <type>) ...))`)
    - This guarantees zero key collisions across multi-module files or multiple trait `impl`s sharing a method name.
- **Explicit waiver escape hatch (for unavoidable declarative tables only)**:
  - Default policy is decomposition, not waivers (`(max-waivers 0)` at R0).
  - When a purely declarative data/prelude/test table cannot reasonably be decomposed below 150 LOC (and still fits inside its file cap), it may carry `;; lint:allow-long-fn <non-empty reason>` inside the immediately adjacent contiguous `;;` docblock (a blank line breaks attachment; empty reason is rejected), paired with an explicitly reviewed increment to `(max-waivers N)` in `tools/size_ratchet.sexp`.

### 2.2 Strict Ratchet Table (`tools/size_ratchet.sexp`)
- Stored as sorted one-entry-per-line s-expressions parsed via `xa-std-parse-lisp`:
  ```lisp
  (size-ratchet
    (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))
    (max-waivers 0)
    (files
      ("src/xa_be_a64.aln" 28653)
      ...)
    (funcs
      ("src/xa_air_rt_w1_data.aln" top "xa-air-rt-w1d-map-routines" 4006)
      ...))
  ```
- **Transition grace**: pre-existing grandfathered entries at R0 initialize to `current + 100 LOC` (files) and `current + 10 LOC` (functions) so active peer bugfix PRs are not blocked mid-flight. **All new files and new functions have zero grace.**
- **Schema & hygiene checks enforced on every Phase 0 run**:
  - Anchored to the checkout selected by Phase 0 `--dir`: a root with a `Makefile` but no `tools/size_ratchet.sexp` fails closed, and the lint skips cleanly only when `--dir` is an isolated scratch directory whose root has no `Makefile`. It scans `src/*.aln` and every `.aln` file under `tools/` and `lib/` at any depth (`tools/cli/` included).
  - Rejects unknown forms, duplicate keys, non-canonical paths, non-positive limits, modified `(caps ...)`, waiver count exceeding `max-waivers`, **stale entries** (file or function no longer exists), and **under-cap entries** (either `ceiling <= cap` OR `actual_loc <= cap`, ensuring split or shrunk files/functions are removed from the ratchet immediately).
- **Monotonicity & manifest-backed transfer rule** (enforced in `AGENTS.md` + adversarial review / CI diff check against `origin/main`):
  - **No brand-new exemptions** may be added to `(files ...)` or `(funcs ...)` after R0, and fixed `(caps ...)` may never be loosened.
  - **Existing ceilings** may only decrease or be removed, never increase.
  - **Mechanical split re-keying**: when `tools/scripts/split-file.aln` moves a grandfathered function unchanged to a new shard file, it re-keys the matching `(old-path scope name ceiling)` entry to `(new-path scope name new-ceiling)` with `new-ceiling <= old-ceiling` (preserving exact entry count and monotonically non-increasing sum of ceilings; CI/review validates re-keys against the checked-in split manifest).
  - **`max-waivers`** is audited separately from file/func ceilings: any increase requires explicit reviewer justification for a declarative table.
  - R5 removes all `src/` and `tools/` file ceilings and eliminates transition grace; remaining R3b `lib/` file ceilings are removed upon R3b split completion (after the module `(include ...)` / `(re-export ...)` RFC lands and those libraries split).

## 3. Splitting Architecture & Repo-Wide Invariants

### 3.1 Core Compiler (`src/xa_*.aln`)
- **Single Make-3.81-safe declaration + zero-drift parity check**: `Makefile` keeps a single-line `COMPILER_MODULES := $(addprefix src/xa_,...)` (100% GNU Make 3.81 compatible for macOS and compatible with `tests/tooling_harness_check.aln` and `tests/air_m6_features_test.aln`). Phase 0 adds `xat-phase0-modlist-sync` asserting exact ordered parity between `Makefile` `COMPILER_MODULES`, `xat-compiler-modules`, `tools/xa_cli.aln` (`xac-compiler-modules`, followed into `tools/alien_cli/` after R2), `tools/xa_run_tests.aln` (`xrt-compiler-modules`), `tests/run_air_m5b_selftest.aln`, and `tests/run_alien_s_num_selftest.aln` (replacing hardcoded `"48-module"` literals with dynamic counts). `--assemble <dir>` and `--help` remain disk-free outside repo roots.
- **`alien-compiler-fast` (`def-` visibility) rule**: `Makefile` builds `build/alien-compiler-fast` by compiling each file in `COMPILER_MODULES` as an independent `.xao` unit via `alien-link --manifest` (where `def-` is unit-private and not exported in XAO1). Therefore every `src/` split MUST either:
  1. Keep every `def-` helper in the same shard as all its callers (preserving both `make compiler-fast` and 0-byte ELF diff on contiguous-slice splits), OR
  2. Explicitly promote cross-shard helpers from `def-` to `def` (annotated as a visibility change in the commit message, dropping the 0-byte ELF diff claim for that commit while keeping full behavioral + fixed-point parity).
- **Mandatory `src/` split gates**: Stage-2 == Stage-3 fixed point, **clean + warm `make compiler-fast`** (and running the resulting compiler binary), `make templates-check`, Darwin Mach-O object compile check (via `xa-compile-air-obj-cli --target aarch64-apple-darwin`), `alien-ir-verify`, `tests/multi_target/win64_coff_test.aln` (when touching `air_rt_pal`), and `make test-acr` / Phases 0-23.
- **Note on `src/xa_compiler_all.aln` bytes & 0-byte ELF parity**: `make assemble` inserts `\n` between modules, so assembled source bytes change on splits; 0-byte ELF parity applies to contiguous original-order slices with unchanged visibility (if a split reorders definitions or promotes `def-` to `def`, behavioral + Stage-2 == Stage-3 parity is verified instead).
- **Alien-S routine bundles exceeding the 3,000-LOC file cap**: functions like `xa-air-rt-w1d-map-routines` (3,996 LOC) cannot fit inside a 3,000-LOC shard even with a waiver; in R5 they are decomposed into same-shard `def-` per-routine helpers assembled by a single exported `def` shard-aggregator (e.g. `def xa-air-rt-w1d-hamt-routines`) called by the top-level runtime builder, preserving `make compiler-fast` XAO1 cross-unit visibility cleanly.

### 3.2 Native Tools (`tools/xa_*.aln` -> `tools/<subtool>/xa_<subtool>_*.aln`)
- Generalize `tools/render/xa_render_*.aln` -> `build/xa_render_all.aln`:
  - **Explicit ordered Make variable** per sharded tool (e.g. `OPT_MODULES`, `LEAN_MODULES`, `VERIFY_MODULES`) -- never `$(wildcard)`, whose sort order differs across GNU Make 3.81 / 4.2 / 4.3 and breaks macro ordering.
  - **Safe concatenation**: loop with `printf '\n'` between shards (matching `src/xa_compiler_all.aln`) so a shard without a trailing newline never glues tokens across shards.
  - **Cache-key safety**: `build/xa_<tool>_all.aln` MUST be the **first prerequisite (`$<`)** of `build/alien-<tool>` so `compile-native-tool` hashes the assembled source, never just a thin driver.
  - **No `tools/cli/` collision**: `tools/cli/xa_compiler_main.aln` already holds the macOS compiler entrypoint (`COMPILER_MAIN`, defines `xa-cli-main`). Shards for `tools/xa_cli.aln` MUST live under **`tools/alien_cli/`** (never `tools/cli/`).
  - **Explicit shared shard-dir registry**: `tools/scripts/render-src.aln` (`rs-ensure-lang-dirs-loop`, `rs-discover-sources`, `rs-prune-lang-subdirs-loop`), `tools/xa_self_test.aln` (Phase 0 tool-collision scanner), and `tools/xa_run_tests.aln` (`xrt-fmt-check-files` + per-assembled-tool duplicate-def check) all scan the registered tool shard directories (explicitly excluding `tools/cli/`); the Phase 0 size lint alone walks all of `tools/**`, `tools/cli/` included.
  - **Template classification & cross-file doc link relocation**: `tools/scripts/sync-doc-links.aln` updates `aln-template-mode` for `tools/lean/` and `tools/opt/`, and adds `--move-map <sexp>` support so existing `docs/*.md` deep links (`old_path#L...`) automatically retarget to `new_shard#L...` when a symbol moves files.
  - **Native scripts (`tools/scripts/*.aln`)**: executed via `alien-run` (where `xar-find-mod-file` probes the script's directory first), so `tools/scripts/update-bench-docs.aln` splits cleanly via sibling `(import ...)` helper modules under `tools/scripts/` without `Makefile` concatenation changes (with `xrt-fmt-check-files` covering all `tools/scripts/*.aln`).

### 3.3 Libraries (`lib/**/*.aln`) -- Module Semantics & Tier-1 Cache Reality
- Alien's current `(module outer (export foo))` requires every exported symbol (function, `struct`, `data` constructor, `trait`, or `defmacro`) to be defined in `outer` ([`xa-mod-verify-exports`](../src/xa_comp_mac_hygiene.aln#L409), [`xae-mod-verify-exports`](../tools/eval/xa_eval_builtins.aln#L1653)) and has no transparent `re-export`. Furthermore, Tier-1 macro caching (`tools/xa_cli.aln:6840-6900`) only caches a single private-macro module whose transitive imports are **macro-free** (importing a shard that contains macros drops callers to whole-program Tier-2).
- Therefore Wave R3 is explicitly split into two honest phases:
  - **R3a (No compiler changes needed)**:
    1. Split fat functions (> 150 LOC) in place into focused private helpers.
    2. Extract cohesive **macro-free internal helper sub-modules** (e.g., pure byte scanners, codec math, table builders operating on primitive/shared values) imported internally by the public module, while keeping all public `struct`/`data`/ADT constructors, `trait`s, public exports, and private `defmacro`s in the public module. This preserves **100% public import compatibility** (plain, `:as`, `:only`), **Tier-1 `mod_*.aln` cache hits** (verified on caller-only edit, shard edit invalidation, and `--no-macro-cache` parity), and `def-` guard-elision/unboxed-f64 hot paths.
    3. Update `RUNNER_SRCS`, `TMPL_GEN_SRCS`, `xrt-fmt-check-files`, and `tests/` source-grepping checks (`m12_recsys_perf_c3_test`, `run_pkg_test`) whenever a library adds internal sub-modules.
  - **R3b (Remaining > 2,000 LOC libraries such as `sql.aln`, `acr_tls.aln`)**:
    - Gated on a separate compiler + One-Reader + XIF1 RFC for transparent module-internal `(include "...")` or `(re-export ...)` coordinated with `alien types` & `alien compiler`, followed by splitting those remaining libraries and removing their `tools/size_ratchet.sexp` file ceilings.

### 3.4 Complete Inventory of Direct Source-Path Callers & Benchmark Corpus
Every direct file-path reader/compiler in `tests/`, `tools/`, and `bench/` MUST be migrated in the **same commit** as the split that touches its target file (never silently downgraded to `[SKIP]`):

- **`tests/tooling_harness_check.aln` (`tr-build`, `tr-derived`):**
  - **Hardcoded Targets:** Single-line `COMPILER_MODULES`, `RENDER_MODULES`, 13 `tools/$f.aln`
  - **Required Action & Wave:** **R0**: parse/stub all `*_MODULES` variables generically from `Makefile`; verify clean parallel Make 3.81 plan.
- **`tests/air_m6_features_test.aln:654`:**
  - **Hardcoded Targets:** Single-line `COMPILER_MODULES`
  - **Required Action & Wave:** **R0**: keep single-line `Makefile` format & verify test green.
- **`tools/xa_run_tests.aln:876,944,978,1132,1662`:**
  - **Hardcoded Targets:** `tools/xa_self_test.aln` (Stage-0 lists), `src/xa_acr_compile_a64.aln`, flat `tools/` & `lib/` lists
  - **Required Action & Wave:** **R0**: dynamic shard discovery in `xrt-fmt-check-files` (incl. `tools/scripts/*.aln`) + per-tool dup check + derive last compiler module dynamically; **R2**: read Stage-0 lists from `tools/selftest/xa_test_core.aln` (or assembled).
- **`tools/scripts/render-src.aln:755,793,1401`:**
  - **Hardcoded Targets:** Hardcoded `tools/render` in create/discover/prune
  - **Required Action & Wave:** **R0**: shared `rs-tool-shard-dirs` list across all 3 functions (safe pruning).
- **`tools/scripts/sync-doc-links.aln:1460`:**
  - **Hardcoded Targets:** `tools/xa_lean.aln`, `tools/xa_opt.aln`, `tools/render/`
  - **Required Action & Wave:** **R0**: classify `tools/lean/` & `tools/opt/` as `'lean`, add `--move-map` cross-file link relocation.
- **`bench/mini_alien.{aln,c,erl,go,js,py,rs}` & `bench/SPEC.md:49`:**
  - **Hardcoded Targets:** 18 `src/xa_*.aln` & `tools/xa_*.aln` files
  - **Required Action & Wave:** **Pre-R2/R4 Gate**: coordinate with `alien perf` to freeze a versioned snapshot corpus (`bench/corpus/`) atomically across all 7 languages BEFORE splitting any of the 18 benchmarked files so published benchmark workloads remain comparable.
- **`bench/verify/run_verify.aln:2384,2450-2499` & `alien_macro_proofs.lean`:**
  - **Hardcoded Targets:** `tools/xa_xao_linker.aln`, `src/xa_comp_mod.aln`, `src/xa_air_rt_w2_sb.aln`
  - **Required Action & Wave:** **R2 / R4 / R5**: update `run_verify.aln` in the same commit to read the target shard(s) or assembled file; keep `make verify` green.
- **`tools/xa_self_test.aln:5364,7927`:**
  - **Hardcoded Targets:** `../tools/xa_xao_linker.aln`, `../tools/xa_cli.aln`
  - **Required Action & Wave:** **R2**: update to read the exact shard containing `pgdecide`/`pgsafe` (assert non-skip!).
- **[`macos_host_test.aln`](../tests/multi_target/macos_host_test.aln) & `Makefile`:**
  - **Hardcoded Targets:** `tools/eval/` and the CLI, runner, and formatter prelude shards
  - **Required Action & Wave:** **R1b / R2**: point the evaluator compile at `build/xa_eval_all.aln` and keep [`mh-eval-shards`](../tests/multi_target/macos_host_test.aln#L158) in `EVAL_MODULES` order for Make-free runs. Prelude checks read the shards that define `*-sh-portable-fns`.
- **`tests/run_air_m4b_jit_selftest.aln:678` (`Makefile:602`), `tests/run_alien_s_num_selftest.aln:245,280` (`tools/xa_run_tests.aln:1763`), `tests/multi_target/elf_stream_and_acr_android_r16_test.aln:200,216,244,249`:**
  - **Hardcoded Targets:** `tools/xa_cli.aln` (both CLI object builds at lines 244 & 249), `src/xa_ir_asm.aln` (full assembler read at lines 200 & 216)
  - **Required Action & Wave:** **R2 / R4**: add `build/xa_cli_all.aln` prereq to `air-m4b-jit-selftest` in `Makefile`, wire `tools/xa_run_tests.aln:1763` to ensure `build/xa_cli_all.aln` (plus Make-free in-process assembly fallback via `lib/testkit.aln` for direct script callers), migrate **both** CLI object builds (`:244` & `:249`) in `elf_stream_and_acr_android_r16_test.aln` to `build/xa_cli_all.aln`; in R4 keep `src/xa_ir_asm.aln` as shard 1 AND update `:200,216` to concatenate all `src/xa_ir_asm*.aln` shards.
- **`tools/xa_self_test.aln:12607` (Phase 19):**
  - **Hardcoded Targets:** `src/xa_comp_mac.aln` (`xa-builtin-info-a`, `xa-builtin-arity-range`)
  - **Required Action & Wave:** **R4**: update Phase 19 in the same commit as the `xa_comp_mac` split to read all ordered `src/xa_comp_mac*.aln` shards (or assembled `src/xa_compiler_all.aln`) and verify Phase 19 passes.
- **`tests/ml/m12_recsys_perf_c3_test`, `m8_bug_swarm_r2_test`, `t2_tool_perf`, `tests/run_pkg_test.aln`:**
  - **Hardcoded Targets:** `recsys_serve.aln`, `tensor.aln`, `sql.aln`
  - **Required Action & Wave:** **R3a**: widen `!dyn` / render / grep checks to cover all internal sub-modules of split libraries.
- **`tests/multi_target/win64_coff_test.aln:153-154` & `tests/run_air_m5b_selftest.aln:825`:**
  - **Hardcoded Targets:** `src/xa_air_rt_pal.aln` (`rt_pal_madvise`), `src/xa_air_rt_w2_sb.aln` (AArch64 seccomp constants)
  - **Required Action & Wave:** **R5**: update both callers in the same commit to read the owning shard(s) or assembled source, and run `win64_coff_test.aln` explicitly in the R5 gate.

## 4. Phased Execution Schedule (Pilot-First, Lowest to Highest Contention)

- **R0:**
  - **Scope:** **Guardrails, Linter & Multi-Shard Infra** (0 file moves)
  - **Files:** `AGENTS.md`, `docs/REFACTORING-PLAN.md`, `tools/size_ratchet.sexp`, `tools/xa_self_test.aln`, `tools/xa_run_tests.aln`, `tools/scripts/{render-src,sync-doc-links,split-file}.aln`, `tests/tooling_harness_check.aln`
  - **Primary Active Peer Overlap:** Low (0 file moves; +100/+10 transition grace protects active PRs)
  - **Exit Gate:** Phase 0 size-lint + modlist-sync + negative unit tests PASS; `tooling_harness_check` PASS
- **R1a:**
  - **Scope:** **Single-Tool End-to-End Pilot**
  - **Files:** `tools/xa_opt.aln` (12.7k -> contiguous slices `tools/opt/xa_opt_*.aln` + thin driver, with manifest-backed re-key of its existing >150 LOC fns)
  - **Primary Active Peer Overlap:** Minimal (not in `mini_alien`, not in `run_verify`, not in `macos_host_test`)
  - **Exit Gate:** Proves entire sharding pipeline: Make 3.81, `compile-native-tool` cache key, `alien-fmt`, `render-src`, `sync-doc-links --move-map`, `tooling_harness_check`, 0-byte ELF diff. While `alien types` finishes Wave-T11 on `tools/xa_opt.aln`, `tools/xa_air_eval.aln` (from R1b) may run as the R1a pilot instead, with the same exit gate
- **R1b:**
  - **Scope:** **Remaining Low-Contention Tools**
  - **Files:** `tools/xa_air_eval.aln` (10.8k -> `tools/air_eval/`, split `xaire-exec-inst` & `xaire-run-all-self-tests`), `tools/xa_fmt.aln` (9.0k -> `tools/fmt/`), `tools/xa_run.aln` (3.5k -> `tools/run/`), `tools/render/xa_render_*.aln` (6 shards > 3k), `tools/scripts/update-bench-docs.aln` (6.0k -> sibling `(import ...)` modules under `tools/scripts/`), plus `tools/xa_lean.aln` (22.6k -> `tools/lean/`) & `tools/xa_verify.aln` (18.2k -> `tools/verify/`) once `alien types` clears Wave-T11
  - **Primary Active Peer Overlap:** `alien types` (`xa_lean`, `xa_verify`), `Alien CI failures`
  - **Exit Gate:** Every R1 tool/script shard <= 3,000 LOC; `macos_host_test`, `make test`, `make verify` green
- **R2:**
  - **Scope:** **High-Traffic Tools + Direct-Caller Migrations** *(after `bench/corpus/` freeze with `alien perf`)*
  - **Files:** `tools/xa_xao_linker.aln` (11.9k -> `tools/link/`), `tools/xa_eval_ext.aln` (20.5k -> `tools/eval/`), `tools/xa_self_test.aln` (15.2k -> `tools/selftest/`), `tools/xa_ir_verify.aln` (15.0k -> `tools/ir_verify/`, split 4.3k `xav-air-negative-tests`), `tools/xa_cli.aln` (9.5k -> `tools/alien_cli/`)
  - **Primary Active Peer Overlap:** `alien bugs`, `alien perf`, `Alien CI failures`, `alien compiler`
  - **Exit Gate:** All `tools/` shards <= 3,000 LOC; zero skipped source-extraction tests; `make verify`, `air-m4b-jit-selftest`, `run_alien_s_num_selftest`, `elf_stream_and_acr_android_r16_test` & `test-mt` green
- **R3a:**
  - **Scope:** **`lib/` Fat Dispatchers & Macro-Free Helper Splits**
  - **Files:** Fat fns in `gpu_verify`, `exec_rt`, `autograd`, `fuse_rt`, `tensor`; macro-free internal helper sub-modules for over-2k `lib/`, `lib/acr_*`, `lib/ml/` where clean without breaking nominal exports or Tier-1 cache
  - **Primary Active Peer Overlap:** `alien bugs` (`lib/`), `alien acr` (`lib/acr_*`), `alien ml`/`recsys`/`gpu` (`lib/ml`)
  - **Exit Gate:** 100% public import compat, Tier-1 `mod_*.aln` hits verified, `--no-macro-cache` parity, `run_pkg_test` + ACR + ML green
- **R3b:**
  - **Scope:** **Remaining > 2k `lib/` Modules**
  - **Files:** `sql.aln`, `acr_tls.aln`, etc. remaining > 2,000 LOC after R3a
  - **Primary Active Peer Overlap:** `alien types`, `alien compiler`
  - **Exit Gate:** Module-internal `(include ...)` / `(re-export ...)` RFC approved + implemented, remaining >2k `lib/` modules split <= 2,000 LOC, and their `tools/size_ratchet.sexp` file ceilings removed
- **R4:**
  - **Scope:** **Compiler Frontend & AIR Core (`src/`)**
  - **Files:** `xa_comp_mod` (16.0k), `xa_air_lower` (15.2k), `xa_comp_types` (12.7k), `xa_comp_mac` (12.4k), `xa_air_opt` (10.4k), `xa_air_ra` (9.1k), `xa_air` (8.8k), `xa_comp_o2` (8.7k), `xa_comp_traits` (5.8k), `xa_ir_asm` (5.2k, keep `xa_ir_asm.aln` as shard 1), `xa_comp_caps` (4.6k)
  - **Primary Active Peer Overlap:** `alien types`, `alien perf`, `alien bugs`
  - **Exit Gate:** Stage-2 == Stage-3, clean+warm `make compiler-fast`, Darwin Mach-O check, `make verify`, Phase 19 + `elf_stream_and_acr_android_r16_test`, all R4 shards <= 3,000 LOC
- **R5:**
  - **Scope:** **Compiler Backends, Runtime & ACR (`src/`)**
  - **Files:** `xa_be_a64` (28.6k), `xa_be_x64` (22.6k), `xa_be_wasm` (4.0k), `xa_air_rt` (8.1k), `xa_air_rt_w1_data` (13.0k -> Groups A-G + same-shard `def-` helpers + exported shard-aggregator `def`s), `xa_air_rt_w2_par` (8.0k), `xa_air_rt_w1_sys` (7.4k), `xa_air_rt_pal` (4.8k), `xa_air_rt_w2_sb` (3.6k), `xa_air_rt_w1_num` (3.3k), `xa_acr_reactor` (6.7k), `xa_acr_runtime` (5.5k), `xa_acr_dirty_io` (3.4k)
  - **Primary Active Peer Overlap:** `alien perf`, `alien acr`, `alien bugs`, `alien touch`
  - **Exit Gate:** Stage-2 == Stage-3, `make compiler-fast`, `make templates-check`, `make verify`, `win64_coff_test`, `run_air_m5b_selftest`, ACR 439/439; all `src/` & `tools/` file ceilings and transition grace removed (remaining `lib/` ceilings close with R3b)

## 5. Peer Agent Coordination & Deterministic Rebase Protocol

Git rename detection cannot map a 1-to-N file split cleanly when the original path remains as a thin driver. To make peer rebasing fast and lossless:

1. **Per-wave pre-announcement & file freeze window**: before starting any wave, coordinator messages all active Alien peer sessions (`alien bugs`, `alien perf`, `alien types`, `alien acr`, `alien ml`, `alien recsys`, `alien gpu`, `Alien CI failures`, `alien compiler`, `alien touch`) with the wave's exact file list. Active PRs close to landing finish first, or hold and rebase cleanly after the mechanical split lands.
2. **Deterministic split manifests (`tools/scripts/split-file.aln`)**: every split commit is generated from a checked-in manifest mapping each structured definition key `(scope lowercase-name)` -> `<target-shard>` (using the exact §2.1 `scope` grammar: `top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`), keeping contiguous slices in original order where 0-byte ELF parity is claimed, exact symbol names, zero behavioral edits, and automated `tools/size_ratchet.sexp` re-keying. `split-file.aln` reads source exactly as `parse-lisp` does and keys definitions exactly as the Phase 0 lint does (a compound impl type keeps its source text, e.g. `(impl "Show" "(list i64)")`); it fails when a `(funcs ...)` entry of the split file matches no definition or matches copies placed in different shards. It also refuses to separate two top-level forms that share a line, a manifest path outside the workspace, a shard that would overwrite the ratchet, move-map or manifest, and a plan whose default shard is the source but leaves it no forms (the source would not be rewritten). A `#!` script keeps its shebang and file header in the original file. Commit messages include the manifest path.
3. **Peer rebase steps after a wave lands**:
   - Fetch latest `origin/main` and rebase: `git fetch origin main && git rebase origin/main`.
   - For any hunk targeting a split file, transfer it by its structured `(scope lowercase-name)` key to the target shard specified in the split commit's manifest (using `git diff` against the pre-split base to verify zero dropped hunks).
   - Regenerate any derived files flagged by the `alien-derived` merge driver (`make -B assemble`, `make templates`, `make render-src`, `make sync-doc-links`).
   - Run `./build/alien-test --only 0` to verify `tools/size_ratchet.sexp` and module-list parity before submitting for adversarial review.
4. **Serialized shared-file updates**: `Makefile`, `tools/size_ratchet.sexp`, `docs/rendered/**`, and `docs/*.md` link syncs are merged by the coordinator at wave boundaries, never edited concurrently by parallel worker branches.
