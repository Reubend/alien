# Alien Verification & Security

This page documents Alien's formal verification pipeline and security architecture:
- **Formal verification:** contracts, Lean 4 extraction and model fidelity, the zero-dependency native certifying verifier, and proof-carrying E-graph optimization.
- **Runtime security:** static effect/capability isolation, W^X + `seccomp-bpf` sandboxes, and authenticated TCP actor transport.
- **Cryptography:** for Alien's zero-dependency cryptography stack, constant-time assurance matrix, and audit/FIPS/zeroization status, see **[Cryptography](CRYPTOGRAPHY.md)**.

> **Related docs:** [README](../README.md) · [Cryptography](CRYPTOGRAPHY.md) · [Language Guide](language-guide.md) · [API Reference](api-reference.md) · [CLI & Tooling](cli-and-tooling.md) · [Internals & Known Issues](internals.md) · [AIR Spec](AIR.md)

## Table of Contents

- [Why Formal Verification (and Why Lean 4)?](#why-formal-verification-and-why-lean-4)
  - [How Auto-Extracted Verification Catches Bugs (Example Workflows)](#how-auto-extracted-verification-catches-bugs-example-workflows)
  - [What Happens When Requirements Change?](#what-happens-when-requirements-change)
  - [Beyond Rust: What Alien Proves That a Borrow Checker Cannot](#beyond-rust-what-alien-proves-that-a-borrow-checker-cannot)
  - [Real Extracted Theorems in This Repository](#real-extracted-theorems-in-this-repository)
  - [Empirical Proof: Real Bugs Caught by Verification](#empirical-proof-real-bugs-caught-by-verification)
1. [Contracts & Inline Refinements](#1-contracts--inline-refinements)
2. [Mechanized Lean 4 Extraction & `alien --verify`](#2-mechanized-lean-4-extraction--alien---verify)
3. [Zero-Dependency Native Certifying Verifier (`--verify-native` / `alien-verify`)](#3-zero-dependency-native-certifying-verifier---verify-native--alien-verify)
4. [Proof-Carrying Parallel E-Graph Optimizer (`--opt` / `alien-opt`)](#4-proof-carrying-parallel-e-graph-optimizer---opt--alien-opt)
5. [Static Effect & Capability System (`!caps` / `!dyn`)](#5-static-effect--capability-system-caps--dyn)
6. [Hardened W^X Sandboxing (Tier 1 & Tier 2)](#6-hardened-wx-sandboxing-tier-1--tier-2)
7. [Authenticated Loopback TCP Actor Transport (`node-listen` / `node-connect`)](#7-authenticated-loopback-tcp-actor-transport-node-listen--node-connect)

---

## Why Formal Verification (and Why Lean 4)?

In plain terms, Alien's built-in verification provides machine-checked prevention for entire bug classes (use-after-free, data races, integer overflow, SQL/HTML injection, out-of-bounds access, and broken business invariants) across **every possible input**, not just tested cases.

You do not need to know Lean or formal-methods theory to use it: write ordinary pure functions with short one-line contracts, and Alien's verifiers prove them automatically.

When you see **"zero `sorry`"** in Alien's docs or output, every proof step was checked by a small mathematical kernel with zero unproven assumptions or skipped cases.

Most software engineers are used to catching bugs with **unit tests**, **fuzzing**, and **type checkers**. Formal verification solves a different problem: proving that a rule holds for **every possible input**, not just the inputs you tested.

- **Unit tests:**
  - **What It Guarantees:** Specific input/output examples pass.
  - **What It Can Still Miss:** Untested boundary values, rare combinations, or subtle bugs that tests written by the same author (or AI agent) share blind spots on.
- **Fuzzing / property tests:**
  - **What It Guarantees:** Thousands or millions of sampled inputs pass.
  - **What It Can Still Miss:** Rare edge cases (for example, a specific 64-bit boundary, deep AST shape, or rare branch condition) that random search never hits.
- **Formal verification (`--verify` / `--verify-native`):**
  - **What It Guarantees:** A mathematical proof that the property holds for **all** valid inputs, checked by a small independent proof kernel.
  - **What It Can Still Miss:** Bugs in the specification itself (if you specify the wrong requirement) or behavior outside the verified model (see [Model-Fidelity Policy](#model-fidelity-policy)).

### What Is Lean 4?

**Lean 4** is an open-source theorem prover and programming language. When Alien runs `alien --verify`, it translates your pure Alien functions and contracts into Lean 4 definitions and theorems.

Lean's small, independently audited type-checking kernel then checks every step of the proof. If any branch is missing, any assumption is unjustified, or any edge case can violate a postcondition, the kernel rejects it. A result with **`0 sorry`** means the proof has zero skipped steps and zero unproven holes.

### Why It Matters in Practice (Especially for AI Agents)

- **Closing the AI review gap**: AI coding agents can write thousands of lines of code and matching unit tests in minutes, but tests authored by the same agent can silently mirror the same misunderstanding. A proof kernel cannot be talked into passing a buggy branch.
- **Zero-cost safety invariants**: Proving bounds checks, non-negative quantities, exhaustive `match` handling, termination (`decreases`), and security-filter invariants eliminates whole bug classes statically while adding zero runtime overhead in release builds.
- **Trusting aggressive compiler optimizations**: With proof-carrying optimization (`alien-opt --emit-lean-proof`), the optimizer emits a machine-checkable proof that each algebraic rewrite preserves the original program's behavior.

### Why Verification Is Practical in Alien (Unlike C, Rust, Go, or Python)

Formal verification has historically been expensive in mainstream languages because you must manually model mutable memory, pointer aliasing, framing conditions (proving a write to `A` did not corrupt `B`), and signed-integer undefined behavior before you can prove anything about your actual logic.

Alien removes that overhead by construction:

- **Strictly immutable & pure by default**: A pure Alien function behaves directly like a mathematical function, with no mutable globals or hidden side effects.
- **Managed GC & exact integers**: No raw pointer arithmetic, no manual `malloc`/`free`, and no signed `int64_t` overflow undefined behavior.
- **1-to-1 mechanical extraction**: `alien-lean` translates unmodified pure Alien code straight into Lean 4 in a few milliseconds (median `extraction_ms` is in [`verif_results.json`](../bench/verify/verif_results.json)).
  - On Workload 5, verifying the same 7 theorems takes **5.09x less handwritten proof code** (`103` vs `524` LOC) than C11.
  - It also requires **53x fewer manual preconditions** (`1` vs `53`) than C11.

### How Auto-Extracted Verification Catches Bugs (Example Workflows)

A fair question from any engineer seeing automatic Lean extraction is: *"If the Lean code and theorems are generated automatically from my Alien file, wouldn't a buggy code change just change the generated theorem too?"*

No, because Alien separates the **specification** (what must hold) from the **implementation** (how it is computed) in two complementary workflows:

#### Workflow 1: Contract-Guarded Refactoring (Zero Handwritten Lean)

Suppose an engineer or AI agent maintains a billing helper whose contract guarantees the remaining balance stays in `[0, balance]` for every non-negative input ([`debit-safe`](../bench/verify/contracts_demo.aln#L41) in [`bench/verify/contracts_demo.aln`](../bench/verify/contracts_demo.aln)):

```lisp
;; Contract (spec): balance >= 0 and spend >= 0 implies 0 <= result <= balance
(def debit-safe ((balance i64 (>= balance 0)) (spend i64 (>= spend 0)))
    -> (i64 (and (>= result 0) (<= result balance)))
  (if (> spend balance) 0 (- balance spend)))
```

`alien --verify-native` checks the postcondition with Alien's native proof kernel. `alien --verify` generates and checks a Lean 4 theorem like [`debit_safe_spec`](../bench/verify/contracts_demo.lean#L2370). Neither route requires handwritten proofs for this example.

Now suppose an agent simplifies or refactors the body and accidentally drops the overdraft guard:

```lisp
;; Same contract on the signature, buggy body:
(def debit-safe ((balance i64 (>= balance 0)) (spend i64 (>= spend 0)))
    -> (i64 (and (>= result 0) (<= result balance)))
  (- balance spend))
```

Ordinary unit tests with normal inputs like `(debit-safe 100 30) => 70` and `(debit-safe 50 50) => 0` still **pass**. Because the contract on the signature did not change, the generated theorem still demands `0 <= result <= balance` for **all** `balance >= 0` and `spend >= 0`, so both verifiers immediately catch the bug:

```bash
# Fast zero-dependency native verifier (compile + verify)
build/alien --file debit_bug.aln --verify-native --json
# => {"ok":false,"stage":"verify-native","kind":"runtime_error","fn":"debit-safe","error":"alien-verify: error: Verification failed: could not prove ensures in debit-safe","rc":1,...}

# Lean 4 kernel check
build/alien --file debit_bug.aln --verify --json
# => {"ok":false,"stage":"verify","kind":"runtime_error","fn":"","error":".../verify.lean:<line>:<column>: error: unsolved goals","rc":1,...}
```

In code review and CI, a reviewer only needs to verify that the one-line contract signature was not weakened rather than auditing every branch of a complex body refactor.

#### Workflow 2: Separate Locked Spec Files (High-Assurance Code)

For critical subsystems (parsers, compilers, authorization checks, financial ledgers), keep the theorems in a **separate `.lean` file** (protected by CODEOWNERS or CI rules) that imports the auto-extracted definitions. This is how Alien itself verifies [`bench/verify/verif_targets.aln`](../bench/verify/verif_targets.aln):

1. An agent freely rewrites or optimizes the Alien implementation ([`verif_targets.aln`](../bench/verify/verif_targets.aln)).
2. `build/alien-lean` mechanically re-extracts the body into [`bench/verify/alien_extracted.lean`](../bench/verify/alien_extracted.lean) in `~4–6 ms`.
3. Lean 4 checks the untouched spec file [`bench/verify/alien_proofs.lean`](../bench/verify/alien_proofs.lean) against the new extracted definitions.

Even if an agent completely changes an algorithm or introduces a subtle bug on one rare AST shape, the external theorem file cannot be silently weakened by editing `.aln` code, and Lean rejects the change.

### What Happens When Requirements Change?

A common concern is that formal checks will become tedious whenever product requirements change. In practice, Alien avoids proof churn through three design choices:

- **Inline contracts update in one line, with zero proof maintenance**:
  - Changing a rule on an auto-verified function (for example, allowing `debit-safe` to overdraft to `-100` instead of `0`) is a one-line signature edit (`(>= result 0)` -> `(>= result -100)`), comparable to updating a type annotation.
  - Both `--verify-native` and `--verify` re-prove the updated function automatically.
- **Failed checks become a precise refactoring checklist**:
  - When a requirement changes, the verifier flags every **caller** whose own contract relied on the old guarantee (such as assuming `debit-safe` is never negative).
  - Stale assumptions are caught at compile time instead of slipping into production or requiring brittle mock rewrites.
- **Opt-in and gradual by design**:
  - Contracts are optional: put inline contracts on invariants that should hold across refactors (bounds, non-negativity, valid state transitions, non-zero divisors) and skip them on fast-churning glue code.
  - Reserve separate handwritten `.lean` spec files (Workflow 2) for stable, high-stakes core subsystems (parsers, ledgers, security boundaries, compiler passes).
  - If a change temporarily moves a property beyond automatic tactics (such as nonlinear arithmetic), keep the auto-provable part in the contract and check the rest with `--check-contracts` or unit tests.

### Beyond Rust: What Alien Proves That a Borrow Checker Cannot

Rust is widely respected for compile-time safety, and its borrow checker genuinely prevents use-after-free and data races in safe code. However, memory safety is only the floor, not functional correctness:

- **Memory safety without `unsafe`:**
  - **Rust (Borrow Checker):** Proven in safe subset ([`mini_alien.rs`](../bench/mini_alien.rs) still needed **146** static hazards: 2 `unsafe` blocks, 9 FFI sites, 124 `mut` bindings, 10 `RefCell`s, and 1 raw-pointer dereference)
  - **Alien (`--verify-native` / `--verify`):** Guaranteed by strict immutability + managed GC (**0** static hazards in [`mini_alien.aln`](../bench/mini_alien.aln))
- **Pure-by-default effect isolation:**
  - **Rust (Borrow Checker):** No (any `fn` can perform I/O, mutate statics/interior state, or call FFI)
  - **Alien (`--verify-native` / `--verify`):** Statically enforced across modules (`!io`, `!fs`, `!net`, `!exec`, `!actors`, `!jit`, `!try`, `!dyn`)
- **Array / vector bounds without runtime panics:**
  - **Rust (Borrow Checker):** Runtime bounds checks panic on out-of-bounds access
  - **Alien (`--verify-native` / `--verify`):** Provable in-bounds indexing via `requires` / refinements ([`set_len_spec`](../bench/verify/contracts_demo.lean#L2523), [`ref_set_same_spec`](../bench/verify/contracts_demo.lean#L2547)) with zero runtime panic
- **Arbitrary postconditions & business invariants:**
  - **Rust (Borrow Checker):** Runtime `assert!` / `debug_assert!` or unit tests only
  - **Alien (`--verify-native` / `--verify`):** Automatically proved for **all inputs** via `--verify-native` or Lean 4 (`0 sorry`)
- **Termination of recursive functions:**
  - **Rust (Borrow Checker):** Not checked (infinite loops compile)
  - **Alien (`--verify-native` / `--verify`):** Kernel-checked via `(decreases ...)` ([`countdown_spec`](../bench/verify/contracts_demo.lean#L2600))
- **Proof-carrying optimizer rewrites:**
  - **Rust (Borrow Checker):** Trusted LLVM backend (miscompilations are unchecked)
  - **Alien (`--verify-native` / `--verify`):** 53/53 E-graph laws kernel-checked + live Lean 4 [`AlienOptCert`](../tools/opt/xa_opt_lean.aln#L980) certificates
- **Direct 1-to-1 Lean 4 extraction:**
  - **Rust (Borrow Checker):** Requires heavy external translation pipelines (e.g. Charon/Aeneas) and ownership modeling
  - **Alien (`--verify-native` / `--verify`):** Built into the compiler (`~4–6 ms`, zero Mathlib)

### Real Extracted Theorems in This Repository

Every link below points to real Lean 4 proofs checked with `0 sorry` and `0 sorryAx`:

- **Auto-extracted "freebie" contract proofs *(0 lines handwritten Lean)*:**
  - **Source `.aln`:** [`bench/verify/contracts_demo.aln`](../bench/verify/contracts_demo.aln)
  - **Lean 4 File:** [`bench/verify/contracts_demo.lean`](../bench/verify/contracts_demo.lean)
  - **Auto-Proved Lean Scope:** **13/13** auto-discharged `theorem *_spec` proofs:
    - Arithmetic & bounds: [`unwrap_positive_spec`](../bench/verify/contracts_demo.lean#L2295), [`score_result_spec`](../bench/verify/contracts_demo.lean#L2319), [`clamp_spec`](../bench/verify/contracts_demo.lean#L2343), [`debit_safe_spec`](../bench/verify/contracts_demo.lean#L2370), [`abs_val_spec`](../bench/verify/contracts_demo.lean#L2397), [`max2_spec`](../bench/verify/contracts_demo.lean#L2424), [`half_nonneg_spec`](../bench/verify/contracts_demo.lean#L2451)
    - Containers & termination: [`list_empty_len_spec`](../bench/verify/contracts_demo.lean#L2475), [`make_len_spec`](../bench/verify/contracts_demo.lean#L2499), [`set_len_spec`](../bench/verify/contracts_demo.lean#L2523), [`ref_set_same_spec`](../bench/verify/contracts_demo.lean#L2547), [`list_nonneg_spec`](../bench/verify/contracts_demo.lean#L2571), [`countdown_spec`](../bench/verify/contracts_demo.lean#L2600)
  - **Native Verifier Scope:** Passes `--verify-native` (**93** VCs, **67** kernel certs; `~7 ms` standalone `alien-verify`).
- **Mechanically extracted compiler/evaluator targets:**
  - **Source `.aln`:** [`bench/verify/verif_targets.aln`](../bench/verify/verif_targets.aln)
  - **Lean 4 File:** [`bench/verify/alien_extracted.lean`](../bench/verify/alien_extracted.lean) + [`bench/verify/alien_proofs.lean`](../bench/verify/alien_proofs.lean)
  - **Auto-Proved / Checked Scope:** **8** universal theorems directly over extracted Alien code:
    - Optimizer & env: [`opt_factor_sound`](../bench/verify/alien_proofs.lean#L20), [`opt_cancel_sound`](../bench/verify/alien_proofs.lean#L28), [`env_get_put_same`](../bench/verify/alien_proofs.lean#L36), [`env_get_put_other`](../bench/verify/alien_proofs.lean#L40)
    - Purity & lists: [`pure_audit_rejects_defvar`](../bench/verify/alien_proofs.lean#L51), [`pure_audit_rejects_setq`](../bench/verify/alien_proofs.lean#L56), [`list_rev_acc_spec`](../bench/verify/alien_proofs.lean#L61), [`list_rev_involutive`](../bench/verify/alien_proofs.lean#L80)
  - **Proof Compactness:** `103` LOC / `1` hypothesis vs C11's `524` LOC / `53` hypotheses in [`c_model_proofs.lean`](../bench/verify/c_model_proofs.lean).
- **Built-in self-test auto-proofs:**
  - **Source `.aln`:** [`tools/xa_lean.aln`](../tools/xa_lean.aln) & [`tools/xa_verify.aln`](../tools/xa_verify.aln)
  - **Lean 4 File:** Live kernel checks on every `make test`
  - **Lean Self-Test Scope:** **41** Lean 4 self-test blocks (`alien-lean --self-test`), covering auto-discharged contract/`decreases` theorems, generics, refinements, traits, record/type patterns, borrow erasure, and byte-exact models.
  - **Native Verifier Scope:** **35** native verifier suites (`alien-verify --self-test`), covering traits, refinements, typed ADT `match` binders, and rejection checks for invalid contracts and proof certificates.
- **Core Security & Runtime Suites (`make verify`):**
  - **Source `.aln`:** Compiler, runtime, optimizer & macro modules
  - **Lean 4 Files:**
    - [`alien_security_invariants.lean`](../bench/verify/alien_security_invariants.lean) (**140** theorems)
    - [`alien_opt_rules.lean`](../bench/verify/alien_opt_rules.lean) (**159** theorems, 53/53 laws)
    - [`alien_macro_proofs.lean`](../bench/verify/alien_macro_proofs.lean) (**86** theorems)
    - [`alien_compiler_proofs.lean`](../bench/verify/alien_compiler_proofs.lean) (**57** theorems)
    - [`alien_actor_sandbox_proofs.lean`](../bench/verify/alien_actor_sandbox_proofs.lean) (**45** theorems)
    - [`alien_gc_hamt_proofs.lean`](../bench/verify/alien_gc_hamt_proofs.lean) (**25** theorems)
  - **Auto-Proved / Checked Scope:** **512** kernel-checked theorems covering fixnum tagging, capability isolation, FBIP uniqueness, `with-arena`, AVX2 lane equivalence, `seccomp-bpf` [Invariant 9](../bench/verify/alien_security_invariants.lean#L3221), 2-gen Cheney GC, 32-way HAMT persistence, x86-64 encoder bounds, and macro hygiene.

### Empirical Proof: Real Bugs Caught by Verification

Verification in Alien is not theoretical: the repo's verification passes have caught real compiler, GC-root, GPU kernel, and specification bugs during active development. Below are concrete, in-tree examples grouped by verification layer:

- **GPU SMEM & Barrier Verifier ([`lib/ml/gpu_bank_check.aln`](../lib/ml/gpu_bank_check.aln), [`lib/ml/gpu_verify.aln`](../lib/ml/gpu_verify.aln)):**
  - **Real Issue Caught:** Caught **32-way / 16-way shared-memory bank conflicts** in [`flash-attn-fwd-kernel`](../lib/ml/flash_attn.aln#L59) and `flash-attn-bwd-kernel` (`lib/ml/flash_attn.aln`).
  - **Additional Faults Caught:** Also caught PTX 7.x `f64` ISA mismatches (`rsqrt-approx` / `exp2-approx` / `log2-approx`), divergent barriers, un-awaited `cp.async`, and OOB SMEM indexing.
  - **Resolution & Locked Regression:** Added odd SMEM row-stride padding (`head-dim + 1` when even) in [`lib/ml/flash_attn.aln`](../lib/ml/flash_attn.aln), verified down to **1-way conflict-free, 0 OOB** in [`tests/ml/m8_formal_proofs_test.aln`](../tests/ml/m8_formal_proofs_test.aln).
- **x86-64 IR & GC-Root Verification ([`tools/xa_ir_verify.aln`](../tools/xa_ir_verify.aln), post-RA checkers):**
  - **Real Issue Caught:** During x86-64 hot-cold codegen optimization, GC-root verification surfaced an **uninitialized GC-root slot** on hot paths entering `.Lhc_` bridges, where a major GC could scan garbage as a tagged pointer.
  - **Resolution & Locked Regression:** Added forward must-def/may-def analysis ([`xa-be-x64-ccw-def-fix`](../src/xa_be_x64_opts_b.aln#L2061)) ensuring every bridge nil-initializes non-definitely-defined GC slots, locked with [`tests/regress/r4_x64_ccw_undef_root_gc.aln`](../tests/regress/r4_x64_ccw_undef_root_gc.aln).
- **AIR-L Optimization & Dynamic GC Liveness ([`tools/xa_ir_verify.aln`](../tools/xa_ir_verify.aln)):**
  - **Real Issue Caught:** Caught unsafe diamond-fusion edges across `ptr` / `unique` / `young` / `arena` / pinned `h.refine` prefixes, unmodeled below-window float/SIMD stack slots under dynamic `-O2` GC slot-count liveness, and dead kind-contradicted guards rejected by ACR post-RA checks.
  - **Resolution & Locked Regression:** Forced **17 verifier-backed safety gates** in [`xa-air-opt-l-fuse-diamonds-core`](../src/xa_air_opt_airl_b.aln#L2629) (`xa-air-opt-st-w8-fd-gates-p`) and exact below-window slot tracking in [`tools/xa_ir_verify.aln`](../tools/xa_ir_verify.aln).
  - **Encoder Cross-Check:** `33,777/33,777` ELF-vs-GAS exact encoding checks whenever GNU `as`/`objdump` are installed.
- **Lean 4 & Native Contract Proofs ([`tools/xa_lean.aln`](../tools/xa_lean.aln), [`tools/xa_verify.aln`](../tools/xa_verify.aln)):**
  - **Real Issue Caught:** Formalizing and auditing the 35 Lean 4 theorems for the PagedKV Radix manager ([`lib/ml/verify_paged_kv.aln`](../lib/ml/verify_paged_kv.aln), [`lib/ml/verify_infer.aln`](../lib/ml/verify_infer.aln)) forced explicit fixnum-overflow, refcount, reclamation, and prefix-cache isolation guards in [`lib/ml/kv_pager.aln`](../lib/ml/kv_pager.aln), and exposed weakened/vacuous theorem predicates during review.
  - **Resolution & Locked Regression:** Hardened [`lib/ml/kv_pager.aln`](../lib/ml/kv_pager.aln) and locked all 35 `0 sorry` theorems alongside the 320-step invariant fuzzer in [`tests/ml/m9_formal_infer_test.aln`](../tests/ml/m9_formal_infer_test.aln).
- **Fail-Closed Verifier Hardening (negative self-test suites):**
  - **Real Issue Caught:** Adversarial audits caught real soundness holes in the verifiers themselves: `:when` guard extraction, jump-table and GC-root tracking in [`tools/xa_ir_verify.aln`](../tools/xa_ir_verify.aln), and branch `cp.async` state merging in [`lib/ml/gpu_bank_check.aln`](../lib/ml/gpu_bank_check.aln).
  - **Resolution & Locked Regression:** Every soundness bug became a permanent negative self-test (`1,058` x86-64 and `874` AArch64 rejected IR faults in `alien-ir-verify --self-test`, refuted Lean 4 cases in `alien-lean --self-test`, and negative GPU/contract checks in `m8_formal_proofs_test.aln` and `alien-verify --self-test`).

**What works best in practice:**

- **Highest immediate bug-catching ROI:**
  - Low-level automated verifiers ([`alien-ir-verify`](../tools/xa_ir_verify.aln), post-RA CFG/register-allocation checkers, and [`gpu_bank_check`](../lib/ml/gpu_bank_check.aln) / [`gpu_verify`](../lib/ml/gpu_verify.aln)) run on every build with zero manual specs.
  - They automatically catch real GC-root, ABI, encoding, barrier, and shared-memory bugs.
- **Highest long-term assurance ROI:**
  - Lean 4 extraction (`--verify`) and `--verify-native` force explicit invariants on high-stakes subsystems (compilers, pagers, schedulers, ledgers) and act as a permanent anti-regression lock across refactors.
  - Pair them with differential fuzzing (`alien-fuzz`) and adversarial review for I/O, protocols, and runtime code.

### How Tests and Verification Work Together

Formal verification complements tests rather than replacing them:

- Use **formal verification** (`--verify-native` in fast local/CI loops, `--verify` with Lean 4 for high-assurance gates) to lock down core pure logic, invariants, parsers, bounds, security filters, and compiler/optimizer rules across all inputs.
- Use **unit and integration tests** to check real I/O, network protocols, end-to-end UX, performance, and whether your contracts actually match what users want.

---

## 1. Contracts & Inline Refinements

Alien supports both **block contract clauses** and **inline parameter/return refinements** directly on function definitions:

- **Block clauses**: `requires` (precondition), `ensures` (postcondition), and `decreases` (termination measure).
- **Inline refinements**: `(x i64 (> x 0)) -> (i64 (>= result 0))` attaches predicates directly to typed parameters and return types.
- **Refinement types and refinement aliases**:
  - `(i64 p (and (>= p 1) (<= p 65535)))` is a type in its own right, nameable as `(type Port (i64 p ...))` and chainable as `(type PrivPort (Port p (<= p 1023)))`.
  - Usable in parameters, return types, `struct` fields, or `data` variant fields; every use expands into the same precondition and postcondition obligations as an inline refinement (see [Language Guide: Refinement Type Aliases & Field Invariants](language-guide.md#refinement-type-aliases-type-with-a-binder)).
- **Field invariants are closed over**:
  - A refined `struct` or `data` field is enforced on the generated constructor and on every `-with-` updater.
  - `vec-set` is rejected fail-closed on any value whose static type is a declared `struct` or `data` type (or a union containing one), so field invariants cannot be forged; use a constructor or `<Struct>-with-<field>` instead.
  - Chained aliases conjoin their predicates by capture-avoiding substitution, and an alias cycle fails closed.
- **`match` binders carry field invariants**:
  - **`alien --verify` (Lean 4):** Models a refined `data` field (a refined alias, an inline refinement, or a closed symbol union, including generic type arguments such as `(Result Port str)`) as a Lean subtype, so a `match` binder proves the invariant and every typed constructor call must prove its argument.
  - **Fail-closed unextracted paths:** Rejects top-level expressions or effectful functions naming a proof-carrying or refined constructor, struct maker/updater, function carrying such a field or precondition (`(pl (Tcp (- 0 5)))` at top level, including `recv-match` `:after`), or raw `vec-set`/`put`.
  - **Untyped and unextractable boundaries:** Also rejects untyped functions building such values (a generic ADT constructor counts once any signature or field instantiates it with a refined argument) or using `vec-set`/`put`, and functions returning such a type whose typed model cannot be extracted. A declaration's own type parameters shadow same-named refinement aliases in its fields.
  - **`alien --verify-native`:** Applies the same field invariants to `match` binders, rejects top-level forms outright, treats a struct or ADT as invariant-carrying when any nested field is, rejects `vec-set`/`put` in effectful code of such a program, and rejects passing an unvalidated value (such as a container element) into a call, constructor, maker, or updater slot storing such a type unless it is a `match` binder of a validated scrutinee.
- **Container elements and records**:
  - **Runtime (`--check-contracts`):** A refined element type in `(list Port)`, `(vec Port)`, `(pvec Port)`, or `(map K Port)` on a parameter or return is checked element by element; writes (`vec-set`, `put`, `map-put`, `pvec-set`, `pvec-push`) into a declared binder check the written element.
  - **`alien --verify-native`:**
    - Assumes a universal element fact (`forall x in xs. P x`) at callee entry, proves it at every call site, return, construction, and write, and yields the element fact on bounds- or presence-guarded reads.
    - Models the negative-index wrap of `vec-get-or` / `pvec-get-or` exactly, requires `0 <= i < len` for other refined-container indices, and fails closed on refined map keys, nested refined containers, refined containers in `let`/`lambda` annotations/fields/aliases, and unrefined or unknown containers passed to a refined parameter.
  - **`alien --verify` (Lean 4):** Models the same quantifiers (`aAllList`, `aAllVec`, `aAllPvec`, `aAllMapVals`, with write proof obligations via `aVecSetChecked` / `aMapPutChecked`), including container aliases (`(type PortList (list Port))`). Refined-container `vec-set` / `put` needs a proven in-bounds index; nested refined containers, refined map keys, inline element specs, `pvec` element indexing, and `fx*` operations inside a refinement predicate (which trap outside the fixnum range) fail closed.
  - **Refined & open records:**
    - A refined record field (`(record (:host str) (:port Port))`) yields a record-invariant hypothesis (`aIsRecRef_<h>`) only where every call site and return proves it; top-level, effectful, untyped, `law`, `any`-cast, generic forgery paths, and nested refined records fail closed.
    - An open record (`(record (:host str) (:port i64) &open)`) supports `get`, `get-or`, `has`, `put`, and optional-key `del` on declared keys in both tools while preserving unknown extra keys (no key-count conjunct, opaque rest in `alien-verify`), while `map-keys`, `map-vals`, `len`, dynamic keys, and undeclared keys fail closed.
  - **Regression fixtures:** Self-tests carry positive theorems and kernel-refuted negatives for each case (bad element in `(list Port)`, `vec-set` of a bad element, `:port 0` into a refined-record callee, an extra key assumed absent on an `&open` record), and `bench/verify/t18_neg_*.lean` are expected-failure proof jobs of `make verify`.
- **Closed-world `(dyn Trait)`**:
  - **Closed-world extraction:** Both proof tools model a pure target reaching `(dyn T)` by closing the world. Every `(pack-dyn T e)` in the verified input (including dead code, impl bodies, trait default methods, type-alias predicates, `law` bodies, and top-level forms, following lexical shadowing) contributes the statically determined type of `e`; a pack at a `T`-bounded type parameter contributes every impl of `T`.
  - **Symbolic variant model:** Each `dyn` type becomes a generated variant type over that closed set implementing `T` and its supertraits with one total dispatcher per method (in Lean, an `inductive` whose constructors are named by the module-qualified, z-encoded packed type). Each `dyn` value (including two parameters `d1` and `d2`) gets its own symbolic variant, so contracts assuming two values dispatch alike are refuted.
  - **Fail-closed rejections (`D1..D9`):**
    - Shapes outside the model fail closed with fixed errors: undetermined pack operand (`D1`), unresolved type parameter or unmatched instance (`D2`), reached `dyn` with no pack site (`D3`), impure packed method under `dyn` effect variance (`D4`), and packed type containing `dyn`/`fn`/`any` (`D5`).
    - Also rejects exported trait without `main` (`D6`), precompiled unit that may pack the trait (`D7`), dispatcher recursion without `decreases` on every member (`D8`), and `> 256` case splits in one function or `> 64` packed types (`D9`).
  - **Typecheck & kernel gates:** `--verify` and `--verify-native` refuse `--no-typecheck` because the closed-world argument depends on typechecked pack sites, `dyn` flows, and `dyn` opacity. `make verify` regenerates kernel-refuted negatives live through `alien-lean` next to a companion `decide` proof of the negation on a concrete packed value and a positive twin.
- **Anonymous inline refinements and `let` / `lambda` predicates**:
  - **Supported positions & predicates:** `(x (i64 p (> p 0)))`, `(x (? (i64 p (> p 0))))`, and `-> (i64 r (>= r 0))` work in parameter and return positions in both proof tools. Predicates may reference their binder, every parameter, `result` in a return, and local pure `let`/`let*` bindings, and reduce `(funcall (lambda (p ...) body) a ...)` (preserving typed lambda parameter kind tests).
  - **Hygiene & fail-closed boundaries:** Every predicate-local name is renamed to a fresh `__xa_rf<k>` before substitution so `(type Small (i64 x (let ((y 5)) (< x y))))` cannot capture a parameter named `y`; user binders starting with `__xa_` are rejected. Nested container or `let`/`lambda` refinements (`R1`), any other `lambda` (`R2`), and impure or unmodelled operations in a predicate (`R3`) fail closed.

### Runtime & Static Semantics

- **Refinement aliases and field invariants**: a refined type alias (`(type Port (i64 p (and (>= p 1) (<= p 65535))))`)
  and a refined `struct` / `data` field desugar into exactly these inline refinements before contract lowering, so a
  refined parameter becomes a `requires`, a refined return an `ensures`, and a refined field the `requires` of its
  constructor and updater plus the `ensures` of its accessor. Standalone `alien-lean`, `alien-verify`, and `alien-eval`
  all accept and check refined type aliases and field invariants. See
  [Refinement Type Aliases](language-guide.md#refinement-type-aliases-type-with-a-binder).

- **Zero overhead by default**: Contract predicates are erased in ordinary builds unless **`--check-contracts`** is passed, which inserts runtime precondition/postcondition assertions on both targets (`x86-64-linux` and `aarch64-linux`).
- **`ensures` sees `!T` parameters at entry**:
  - Under `--check-contracts`, an `ensures` naming a uniquely owned (`!T`) parameter reads the parameter's entry value.
  - When the body may update that parameter in place (`put`, `*-set`, `strbuf-push-*!`, in-place SIMD/beam builtins like `f64-beam-reset` or `f32-vec-dot-rows`, or a `!T` callee argument), the body runs on a private copy (`!strbuf` clones into a fresh builder).
  - A parameter the body only reads or moves is never updated in place, even through `if`, `cond`, or `let` joins.
- **Automated proof discharge**: Under `alien-lean` and one-command `alien --verify [--opt] [--json]` (or `alien --verify-native`), contracts, inline refinements, and `decreases` clauses are automatically discharged (`0 sorry` in Lean 4), including:
  - Provable bounds enforcement on packed vectors ([`i64-vec`](api-reference.md#packed-i64-vec-7), [`i32-vec`](api-reference.md#packed-8-wide-avx2-i32-vec-9), [`u8-vec`](api-reference.md#packed-32-wide-avx2-u8-vec-19), [`f32-vec`](api-reference.md#packed-8-wide-avx2-f32-vec-10)).
  - Exhaustiveness of guarded and ADT `match` expressions.
- **Macro pruning preservation**: Private helpers (`def-`) that carry contracts or refinements are never pruned after macro expansion.
- **Traits & constrained generics**:
  - Contracts and inline refinements on `impl` methods and constrained generics (`trait` / `impl`, `(def (f (a Ord) ...) ...)`) are checked per monomorphized concrete instantiation.
  - Each instantiation emits its own theorem (`__xat_impl_<trait>_<type>_<method>_spec` for an `impl` member; `<fn>__xat_<type>_spec` for a constrained generic) and counts toward the `--verify` proof-count gate so unextracted contracts fail instead of being silently dropped.
- **Supertraits, default methods & parameterized impls**:
  - A `:super` clause is discharged structurally by requiring the supertrait's `impl` before the subtrait's is registered, so supertrait calls resolve to already-verified concrete functions.
  - Default trait methods are verified once per inheriting instantiation under `__xat_impl_<trait>_<type>_<method>_spec`, so inheriting a default never drops a contract.
  - Parameterized `impl`s are verified per element instantiation (`(Ord (list i64))` and `(Ord (list str))` yield separate theorems), with constraint resolution finished during monomorphization so no dictionary indirection reaches the model.
- **Module-scoped trait verification**:
  - `(trait ...)` and `(impl ...)` inside `(module m ...)` take canonical identity `m/Name` (methods `m/method`) and preserve whole-program coherence across modules and `.xao` units.
  - Both `alien-verify` and `alien-lean` flatten module-scoped traits and impls under `m/Name` and verify their monomorphized instances and contracts like top-level traits.
- **`fx` operands across calls**:
  - The `fx` family (`fx+`, `fx<`, `fx=`, ...) traps on non-fixnum operands, so an operand is accepted only where the 61-bit fixnum range is static.
  - Both declared `i64` parameters and calls returning `-> i64` qualify (the runtime guards typed `i64` returns with `i64 overflow: value is outside the 61-bit i64 range`), enabling contracts on monomorphized bodies like `(if (fx> (cmp x y) 0) x y)`.

Both trait cases together, as one verified program:

```lisp
(trait (Ord a) (cmp ((x a) (y a)) -> i64))
(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (ensures (= result 0)) 0))
(def (mx (a Ord)) ((x a) (y a)) -> a (ensures (equal result y)) (if (fx> (cmp x y) 0) x y))
(def main () -> i64 (mx 3 7))
```

```bash
build/alien --file traits.aln --verify
# [VERIFIED] traits.aln (SHA-256 ...): pure --caps none OK, Lean 4 kernel exit=0, contracts=2, theorems=2, sorry=0
```

Both declared contracts are proved: `__xat_impl_ord_i64_cmp_spec` for the `impl` member and `mx__xat_i64_spec` for the single monomorphized instance. Weakening either `ensures` to a false predicate (`(= result 1)` on the member, `(equal result x)` on the generic) makes the Lean 4 kernel reject the program.

---

## 2. Mechanized Lean 4 Extraction & `alien --verify`

`build/alien-lean` ([`tools/xa_lean.aln`](../tools/xa_lean.aln)) translates unmodified pure-by-default Alien programs directly into **self-contained, zero-`partial`, zero-Mathlib Lean 4** in **`~4–6 ms`** (`6.34 ms` recorded in [`bench/verify/verif_results.json`](../bench/verify/verif_results.json)).

```bash
# Extract pure Alien to Lean 4
build/alien --file bench/verify/verif_targets.aln --lean --out /tmp/out.lean --stats

# One-command pure compilation + Lean 4 extraction + Lean 4 kernel check
build/alien --verify --file app.aln --opt --json

# Standalone extractor self-test (proves kernel checks & rejects wrong values)
build/alien-lean --self-test
```

### What Gets Extracted

- `data` definitions -> native Lean 4 **`inductive`** types
- `struct` definitions -> native Lean 4 **`structure`** types
- `match` expressions -> native Lean 4 **`match`**
- [`par-let`](api-reference.md#zero-capability-pure-concurrency) -> direct pure Lean 4 extraction
- Typed scalar `def` -> native **`_typed`** Lean definitions
- `(type ...)` aliases (cycle-checked and arity-checked expansion), explicit function-level type/effect parameters `(def (name a b !e) ...)`, parameterized/unique containers `(pvec T)`, `(!vec T)`, `(!map K V)`, and 3-arg `(fn (A ...) R eff)` validation (rejects nested `!`, undeclared `!e`, `!e` in `struct`/`data`/`type` headers, and invalid type args)
- Nullable, union, tuple, variadic, multi-value & lambda types:
  - Nullable `(? T)` (collapses `(? (? T))`, `AVal` runtime guards) and closed unions `(or T1 T2 ...)` (guarded `AVal` disjunctions)
  - Typed `&rest (xs (list T))` (`List AVal` tail parameter) and fixed-arity `(tuple T1 T2 ...)` (`AVal.vec` exact length `N` guard)
  - Statically checked `(values T1 T2 ...)` with typed `bind`/`mv-let` (rejects `!` unique binders) and typed `lambda` (`AVal` parameter/return guards, distinct closure tags; rejects `!` unique params/returns)
- Effect-parameterized `struct`/`data`/`type` headers and length-indexed vectors are **erasable annotations**:
  - An effect argument (`(Router !io)`) has no value representation and leaves the verified value model identical to `(Router !pure)`.
  - `(vec T N)` and `(i64-vec N)`..`(u8-vec N)` keep their unindexed representation and add only an entry length check, so no proof obligation is widened or dropped.
- Symbolic length variables (`N` on a generic `def`/`def-` header):
  - Shared-parameter entry equality becomes an implicit `requires` (`(= (len b) (len a))`) and a length-indexed return becomes a proven `ensures` for `(vec T N)`, `(i64-vec N)`, `(i32-vec N)`, and `(u8-vec N)`.
  - Float lanes accept a symbolic `N` as well-formed without adding assumptions or obligations: literal float-lane indices keep `Unmodelled float-lane length index`, and an unanchored symbolic `N` in return position **fails closed**.
- Singleton symbol types `'ok` and closed unions of them `(or 'get 'post 'put 'delete)`:
  - Verified as the guarded symbol-equality disjunction they lower to, so exhaustive `case` discharges coverage structurally like a guarded `match`.
  - Structural coverage holds only for **closed** singleton unions (all symbol literals); mixed unions like `(or 'ok str)` still need a `t`/`else` arm, and plain `sym` scrutinees without one **fail closed**.
- Division of labour on length facts:
  - `alien-verify` proves bounds-safe indexing for `(vec i64 N)`, while `alien-lean` proves `(i64-vec N)` and `(u8-vec N)` (accepting `(vec T N)` length facts while `(vec T k)` element typing stays unmodelled in Lean).
  - Call-site length mismatches are caught across literal-vs-literal (`(i64-vec 4)` vs `(i64-vec 8)`), rigid-vs-rigid (`M` vs `N`), and literal-vs-rigid.
  - Because `(i64-vec-ref v i)` yields a raw 64-bit `int` rather than a 61-bit `i64`, verified examples over `(i64-vec N)` declare `-> int`.
- Where a refinement attaches: an inline refined field refines a **base** type (`(hi (i64 h (>= h 0)))`); to refine an existing refinement alias, chain it (`(type PrivPort (Port p (<= p 1023)))`). Struct accessors carry the field invariant on a validated struct receiver, and an ADT field invariant is verified at the constructor site
- Lightweight traits & constrained generics (`trait`, `impl`, `(def (f (a Ord) ...) ...)`):
  - Static monomorphization resolves trait dispatch into direct calls to concrete `impl` functions, so Lean 4 verifies each concrete instance with zero runtime dictionaries or vtables.
  - Explicit `(dyn Trait)` extracts as a closed-world variant `inductive` with total dispatchers.
- Safe stdlib helpers:
  - [`map-get-or`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6) / [`get-or`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6): [`aMapGetOr`](../tools/lean/xa_lean_prelude.aln#L1796) + [`aMapGetOrList_remove_ne`](../tools/lean/xa_lean_prelude.aln#L1837) with key-safety and NaN guards.
  - [`vec-get-or`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6): [`aVecGetOr`](../tools/lean/xa_lean_prelude.aln#L1882) with an [`aUnmodelled`](../tools/lean/xa_lean_prelude.aln#L1465) ADT-tag guard.
  - [`list-head-or`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6): [`aListHeadOr`](../tools/lean/xa_lean_prelude.aln#L1739).
- Inline refinements and `requires`/`ensures`/`decreases` -> auto-discharged **`termination_by`** + **`theorem <fn>_spec`**
- Enforces **lexical hygiene**, **value-position effect blocking**, and **contract domain checking**.
- On Workload 5 ([`bench/verify/`](../bench/verify/)), Alien requires **5.09x less handwritten proof LOC** (`103` vs `524` LOC) and **53x fewer hypotheses** (`1` vs `53`, `0` vs `968` hazards) than C11 across 7 universal theorems.

*(CLI notes:)*
- *`--verify` and `--verify-native` compose with `--strict-types` to enforce complete user annotations before formal verification.*
- *`--verify`, `--verify-native`, and `--lean` operate on source and fail closed on `--no-typecheck` (closed-world and refinement proofs assume a typechecked program) and `--target aarch64-linux`.*
- *`--verify` and `--verify-native` reject `--aln-manifest`, non-`none` `--caps`, and `--opt-laws` (custom uncertified laws cannot be kernel-certified); `--verify` also rejects `--xao-cache`.*

### Model-Fidelity Policy

Every detail below defines what a Lean 4 theorem over extracted Alien code **does** and **does not** prove:

1. **Partial correctness semantics**:
   - Where the compiled runtime traps (type errors, out-of-range indices, division by zero, BigInt operands to `fx*` operations), the Lean 4 model returns an arbitrary total value.
   - A proven theorem therefore means: *"if the compiled program returns a value, it is this one."*
2. **Exact value equality where the runtime returns**:
   - **Symbols**: Interned with **ASCII-only case folding** (e.g. `(sym "ABC")` evaluates to `abc`).
     - [`aPrint`](../tools/lean/xa_lean_prelude.aln#L2414) / [`aSymRepr`](../tools/lean/xa_lean_prelude.aln#L2398) escapes float-like, uppercase ASCII `A-Z`, and special symbols identically to [`format-sexp`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15) with no vector depth cutoff.
   - **String-to-int parsing**: `int` matches the runtime's lenient arbitrary-precision parser (`(int "12abc")` is `12`, `(int "abc")` is `0`).
   - **Compound `str`**: `str` on compound values matches the runtime printer (`(str (list 1 "a"))` is `"(1 \"a\")"`).
   - **Byte strings**:
     - Alien strings are immutable byte sequences, modeled as `AVal.str (bs : List UInt8)` with exact byte-list literals ([`xa_lean_prelude_bytes.aln`](../tools/lean/xa_lean_prelude_bytes.aln)).
     - `byte`/`char-code-at` and `sub` match runtime negative-index and clamping rules; `bytes-u{16,32,56,64}-at` and `bytes-u{16,32}be-at` check string type, fixnum offset, and bounds; `bytes-byte`/`bytes-u32`/`bytes-u64` build exact bytes.
     - `strbuf-new`/`-len`/`-to-str`/`-push-byte!`/`-push-str!`/`-push-u{16,32,56,64}!` model immutable `AVal.strbuf` builders with the runtime's `2^28`-byte cap (affine `!strbuf` and shared builders compute the same value). Non-UTF-8 symbol/print conversions stay `aUnmodelled`.
   - **`fxmulhi`**: `aFxMulHiInt a b = aFxWrap (Int.fdiv (a * b) 2^60)`, the exact high half of the product, which the `bytes-fxmulhi-exact-lean4` self-test proves equal to the runtime's tagged-word formula (`((mulh 8a 8b) << 1) & -8`, read back by `sar 3`).
   - **Struct predicates, ADT guards & `match`**:
     - `<struct>-p` and struct `match` arms are subtag-exact: raw all-`f64` or all-`i64` predicates match only `AVal.rawStruct` values of that kind, and boxed structs match only `AVal.vec`, preventing forged `(vec '__struct_<name> ...)` values.
     - ADT runtime guards (`aIsDataTag`) match the compiled tag-range check (independent of payload length), leaving forged integer-tagged vectors to `aIsUnmodelledTag`.
3. **Explicit interpretations for unmodelled operations (`AValModel`)**:
   - **Unmodelled values**: Non-UTF-8 symbol/print conversions, float printing, `NaN` equality/map lookups, ADT data-tag vs integer-tagged vector comparisons in `equal`/`case`/`member`/`assoc`/`map-*`, and `at` on maps evaluate to **[`aUnmodelled`](../tools/lean/xa_lean_prelude.aln#L1465)** from an arbitrary `AValModel` instance.
   - **Unmodelled runtime predicates**: [`aIsPid`](../tools/lean/xa_lean_prelude.aln#L1932) (`pidp`/`(pid M)`) and [`aIsUnmodelledTag`](../tools/lean/xa_lean_prelude.aln#L1944) are fields of the same instance.
   - **Unvalidated integer payloads**: Arithmetic on two unvalidated payloads (such as generic ADT payloads or container elements where float operands would not trap) lowers through **[`aUtdInt`](../tools/lean/xa_lean_prelude.aln#L1467)** (built on [`aUnmodelled`](../tools/lean/xa_lean_prelude.aln#L1465)) so no unsound integer identity can be proved.
   - **Zero `opaque` / `axiom` / bypass tokens**:
     - The extractor emits no `opaque`, `axiom`, or default instance; definitions reaching unmodelled ops take `[AValModel]` so every theorem holds across all interpretations.
     - `make verify` and `alien --verify` reject every `opaque` token unconditionally. `alien-lean --self-test` checks the prelude without Lean (`prelude-zero-opaque`) and compiles live bypass witnesses (`prelude-scanner-live-bypasses`).
     - Rejected escape hatches include `opaque`, `axiom`, `partial`, `unsafe`, `admit`/`sorry`/`sorryAx`, `native_decide`/`decide +native`/`DecideConfig`/`config`/`native`, `bv_decide`/`bv_check`, `lcProof`/`lcCast`/`lcErased`/`lcUnreachable`/`lcAny`/`lcVoid`/`lcInv`/`unsafeCast`, and `ofReduceBool`/`ofReduceNat`/`reduceBool`/`reduceNat`/`trustCompiler`.
     - Also rejects `implemented_by`/`extern`/`csimp`, import-time IO attributes (`init`/`builtin_init`, `attribute [init]`, `«init»`), `prelude`/`Lake`, `dbgTrace*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!`, `include_str`, `Macro`/`Syntax` builders, and `Lean`/`LeanExport`/`LeanIR`/`Leanc`/`LeanChecker` or imports outside `AlienPrelude*`/`Init`/`Std`.
     - Also rejects glued numeral/ellipsis keywords (`0b1dbg_trace`, `3 ..axiom`), `meta`, `run_tac`/`run_cmd`/`run_elab`/`run_meta`/`by_elab`, `simproc*`/`tactic_extension`/`grind_propagator`, non-prelude `set_option` (`debug.*`, `warningAsError`, `warn.sorry`), focusing-dot tactics (`.native_decide`), `trace`/`trace_state`/`show_term*`/`by?`, `#` commands, syntax extensions (`binder_predicate`), guillemet/qualified escapes, and unplaced comment/char/string delimiters on Lean 4.36.0 token boundaries.
   - When extending extracted code with handwritten Lean, declare `variable [YourExtractionNamespace.AValModel]`, as [`alien_proofs.lean`](../bench/verify/alien_proofs.lean) does. An `#eval` needs a concrete instance, and its result reflects that instance, not the Alien runtime.
   - The differential fuzzer ([`alien-fuzz`](../tools/xa_fuzz.aln) `--lean-oracle`) proves each `oracle_match` for every interpretation, so an oracle claim that depends on a particular unmodelled result fails to prove.
4. **Forms rejected fail-closed by `alien-lean` / `--verify`**:
   - `(values ...)` returning anything other than one value outside a direct `bind` producer.
   - Contracts over string or symbol operations.
   - **Float literals** anywhere in a program (parse error: `"not modelled"`).
   - **Packed float ops**: [`f64-vec-*`](api-reference.md#native-scalar-f64--256-bit-avx2fma3-f64-vec-24), [`f32-vec-dot`](api-reference.md#packed-8-wide-avx2-f32-vec-10), and [`f32-vec-sum`](api-reference.md#packed-8-wide-avx2-f32-vec-10) fail closed as `"forbidden impure form"`.
     - The predicate [`f64-vecp`](api-reference.md#native-scalar-f64--256-bit-avx2fma3-f64-vec-24) is accepted and maps to [`aF64VecP`](../tools/lean/xa_lean_prelude.aln#L1755) over [`AVal.f64vec`](../tools/lean/xa_lean_prelude.aln#L1385).
   - **Unmodelled safe stdlib helpers**: [`pvec-get-or`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6) and [`try-parse-lisp`](api-reference.md#safe-container-lookups--pure-parse-embedded-stdlib-6) fail closed as `"disallowed or unmodeled op"`.
     - `map-get-or`/`get-or`, `vec-get-or`, and `list-head-or` are modeled via [`aMapGetOr`](../tools/lean/xa_lean_prelude.aln#L1796), [`aVecGetOr`](../tools/lean/xa_lean_prelude.aln#L1882), and [`aListHeadOr`](../tools/lean/xa_lean_prelude.aln#L1739).
   - **Concurrency & impure callbacks**: `future` / `(future T)` / `force`, typed actor handles `(pid M)`, and concrete impure `(fn (...) R !cap)` function types are syntax-validated then rejected fail-closed.
     - A pure instantiation of an effect-polymorphic annotation does not make an indirect `(f x)` call through a function parameter extractable.
   - **Asymmetric `or`-patterns** and trailing/nested catch-all `match` arms over unvalidated ADT/struct payloads (fail closed in both `alien-lean` and `alien-verify`).
   - Programs whose result depends on **`eq` of two BigInts or heap values** (`eq` on heap objects is implementation-defined pointer identity; use `equal` instead).
   - **Functions used as bare values**: Call a zero-argument function explicitly with `(f)`.
5. **Map, `assoc`, and `member` key rules**:
   - Accepted when key comparison can be modeled faithfully: literal integers, quoted symbols, strings, and small maps composed of these values.
   - For an arbitrary parameter, a `symbolp` or `stringp` check in the condition of an `if` establishes the key type inside its true branch.
   - Keys with unknown structure or floating-point identity are **rejected**.
6. **Self-test validation**: `alien-lean --self-test` proves the corrected semantics directly with the Lean 4 kernel (`0 sorry`) and asserts that the old wrong values are rejected.
7. **Read-only borrows `(&T)`**:
   - `alien-lean` and `alien-verify` erase `&` parameter types to their base type before extraction (exact for value semantics because borrow rules restrict only aliasing).
   - Borrow programs extract byte-identically to their base-type twins (checked by both self-tests), and a borrow type outside a parameter fails closed as an invalid type.

### Verification Suite (`make verify`)

`make verify` ([`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln), using [`bench/verify/audit_verif.aln`](../bench/verify/audit_verif.aln) and [`bench/verify/opt_law_obligations.aln`](../bench/verify/opt_law_obligations.aln)) requires **only `lean`** (zero `python3`) and **fails closed (exit 1)** if `lean` is absent. It asserts minimum theorem counts and executes:

- **512 Lean 4.36.0 kernel-checked security and guarantee theorems** (`0 sorry`, `0 sorryAx`).
- **Static proof-file audit** (before Lean runs; standalone via `run_verify.aln --audit-lean-file FILE`):
  - **Fail-closed Lean 4.36.0 lexer:** Follows `whitespace`, `tokenFnAux`, `identFnAux`, and `numberFnAux`, marking parser-dependent forms as forbidden: non-whitespace-gapped `--`/`/-` (`<--`, `//-`, `\/-`), `{` in any string, quotes/raw strings glued to symbols (`!'"'`, `[0]' '"'`, `!r"\"`, while `xs[i]'(by omega)` stays legal), identifiers glued to numerals (`1axiom`, `1_000axiom`, `0x1_amacro`, `1.5_0axiom`, `p.1theorem`), invalid numerals, guillemet identifiers, and unclosed literals or comments.
  - **Inert literals & exact Unicode/numeral rules:** Strings, raw strings, char literals (including raw newlines as in `charLitFnAux`), and name literals (`` `x ``, `` `private ``, `` `end ``) become single inert tokens (never whitespace), while forbidden words inside name literals are still reported. Identifiers use Lean's `isIdFirst`/`isIdRest` ranges, numerals accept `_` separators per `takeDigitsFn`, and whitespace is strictly space, tab, LF, and CR.
  - **Rejected escape hatches & imports:**
    - Rejects `axiom`, `sorry`, `native_decide`, `macro_rules`, `prelude`, `dbgTrace*`/`panic*`/`debug_assert!`, `trace`/`trace_state`/`show_term*`/`by?`, suggestion printers (`recall?`, `simp?`, `simp_all?`, `dsimp?`, `simpa?`, `exact?`, `apply?`, `rw?`, `try?`, `∎`, `grind?`, `termination_by?`), and grind state printers (`show_state`, `show_goals`, `show_true`).
    - Also rejects `Macro`/`Syntax` builders, `with_weak_namespace`, `include_str`, imports outside `Init`/`Std`/`alien_*` (`Lean`, `Lake`, `LeanExport`), non-allowlisted attributes (`init`, `macro`), non-allowlisted `set_option`, `notation` beyond the two `c_model_proofs.lean` aliases, and `macro` beyond one static `macro "name" : tactic => `(tactic| ...)` quotation (whose body is re-scanned).
  - **Declaration & command scanner:**
    - Reads whole identifiers left to right, handles dot-identifiers (`.end`, `(x).private`) vs focusing-dot tactics (`.set_option`), and restricts `|` constructor keyword names (`rawIdent` with `declModifiers` in grammar order) strictly to `inductive`/`coinductive` constructor lists without tactic blocks.
    - Rejects unmodelled Lean 4.36.0 commands (`unif_hint`, `declare_*_theorems`, `gen_injective_theorems%`, `seal`/`unseal`, `grind_pattern`, `*simproc_pattern%`, `register_*`, `add_decl_doc`, standalone `deriving instance ... for ...`).
  - **Axiom audit & domain gates:**
    - Axiom reports must match `#print axioms` commands 1-to-1 with only `propext`, `Classical.choice`, and `Quot.sound` (duplicates, unrequested reports, or `PANIC` fail closed).
    - `make verify-acr` runs `--verify-acr-file` (zero `macro` allowed + `lean -DwarningAsError=true`; `SessionSafety.lean` and `DirectHandoff.lean` audit every theorem; `--scan-lean-file` runs static scan only).
    - `make verify-ml` runs `--verify-acr-file` on [`bench/verify/ml/`](../bench/verify/ml/) plus `tests/ml/m13_lean_ml_proofs_test.aln --require-lean` (auditing every theorem and verifying rejection of bypass fixtures). `--lean FILE` selects an absolute, permission-checked (`sh/safe-exe-p`) Lean binary.
- **Crypto bridge gate (`make verify-crypto`)**:
  - **Allowlisted imports & byte-exact extraction:**
    - Every file in [`bench/verify/crypto/`](../bench/verify/crypto/) passes `--verify-acr-file`; local imports must match the exact allowlist in `run_verify.aln` (`Field25519Extracted`, `Field25519Proofs`, `Scalar25519Extracted`, `Ed25519Proofs`, `MlKemNttExtracted`, `MlKemProofs`, `MlDsaNttExtracted`, `P256Extracted`, `AesCtExtracted`, `ChaChaGhashAesProofs`, `ChaChaGhashExtracted`, `Poly1305Extracted`, `Poly1305Proofs`, `TlsQuicKeyScheduleExtracted`, `TlsSansIoExtracted`, `NoiseExtracted`).
    - Each extracted module is regenerated via `alien --expand-macros` + `alien-lean --roots` (for `Poly1305Extracted`, the listed blocks of `lib/crypto.aln`), checked byte-for-byte against the checked-in file, and compiled into a private `LEAN_PATH`.
  - **Extracted-to-model bridges:**
    - [`Field25519ExtractedProof.lean`](../bench/verify/crypto/Field25519ExtractedProof.lean) proves `fp-add`, `fp-sub`, `fp-mul`, `fp-square`, `fp-a24`, `fp-select`, `ct-eq-mask`, `fp-chain250`, and `fp-inv` ([`lib/crypto_field25519.aln`](../lib/crypto_field25519.aln)) equal [`Field25519Proofs.lean`](../bench/verify/crypto/Field25519Proofs.lean) modulo `2^255 - 19` for every `AValModel`.
    - [`Scalar25519ExtractedProof.lean`](../bench/verify/crypto/Scalar25519ExtractedProof.lean) proves `cond-add-l`, `sub-l-borrow`, and `muladd-inner` ([`lib/crypto_scalar25519.aln`](../lib/crypto_scalar25519.aln)) against [`Ed25519Proofs.lean`](../bench/verify/crypto/Ed25519Proofs.lean).
    - [`MlKemNttExtractedProof.lean`](../bench/verify/crypto/MlKemNttExtractedProof.lean) proves `montgomery-reduce`, `barrett-reduce`, `fqmul`, `compress-d`, and `decompress-d` ([`lib/crypto_mlkem_ntt.aln`](../lib/crypto_mlkem_ntt.aln)) against [`MlKemProofs.lean`](../bench/verify/crypto/MlKemProofs.lean).
    - [`AesCtExtractedProof.lean`](../bench/verify/crypto/AesCtExtractedProof.lean) proves the bitsliced S-box, `xtime`, ShiftRows, and MixColumns ([`lib/crypto_aes_ct.aln`](../lib/crypto_aes_ct.aln)) against FIPS 197.
    - [`Poly1305ExtractedProof.lean`](../bench/verify/crypto/Poly1305ExtractedProof.lean) proves Poly1305 clamp, multiply-reduce, and freeze limbs ([`lib/crypto.aln`](../lib/crypto.aln)) exact modulo `2^130 - 5`.
  - **Parity scripts, counts & audit scope:**
    - `make crypto-extract` regenerates extracted modules; [`check-crypto-extraction.aln`](../bench/verify/crypto/check-crypto-extraction.aln), [`check-aes-poly-extraction.aln`](../bench/verify/crypto/check-aes-poly-extraction.aln), [`check-mldsa-extraction.aln`](../bench/verify/crypto/check-mldsa-extraction.aln), [`check-p256-extraction.aln`](../bench/verify/crypto/check-p256-extraction.aln), [`check-chacha-ghash-extraction.aln`](../bench/verify/crypto/check-chacha-ghash-extraction.aln), [`check-tls-quic-extraction.aln`](../bench/verify/crypto/check-tls-quic-extraction.aln), [`check-tls-sansio-extraction.aln`](../bench/verify/crypto/check-tls-sansio-extraction.aln), and [`check-noise-extraction.aln`](../bench/verify/crypto/check-noise-extraction.aln) verify standalone parity and fail on tampered bridges.
    - The [crypto proof inventory](CRYPTO-AUDIT-SCOPE.md#4-lean-4-proof-inventory-extraction-vs-reference-model) covers `AlienPrelude.lean` + 31 crypto files (**1,339** crypto public / **1,667** total theorems; **1,440** deduplicated public with prelude), plus OpenSSL 3.5.9 / reference-oracle checks, CT-taint checks, and the machine-code leaf audit (see [Crypto Audit Scope](CRYPTO-AUDIT-SCOPE.md); not third-party audited or FIPS 140-3 validated).
- **ChaCha20, GHASH, Noise and QUIC/TLS models**:
  - [`ChaChaGhashExtractedProof.lean`](../bench/verify/crypto/ChaChaGhashExtractedProof.lean) proves the extracted ChaCha20 quarter round matches RFC 8439 (bijective on 32-bit words) and proves Karatsuba carry-less multiplication and polynomial reduction equal `GF(2^128)` multiplication modulo `x^128 + x^7 + x^2 + x + 1` in NIST bit order (`check-chacha-ghash-extraction.aln` supports `--check` and `--generate`).
  - [`TlsQuicKeyScheduleExtractedProof.lean`](../bench/verify/crypto/TlsQuicKeyScheduleExtractedProof.lean) proves extracted TLS suite widths, record sequence/limit guards, QUIC replay/header guards, nonce boundaries, and AEAD counter updates.
  - [`TlsSansIoExtractedProof.lean`](../bench/verify/crypto/TlsSansIoExtractedProof.lean) proves extracted sans-I/O TLS 1.3 and QUIC suite/ctag bijections, single-HRR stage guards, RFC 8446 record-length bounds, AEAD limits, and QUIC RFC 9001 `bswap32` involution/injectivity directly over `lib/acr_tls_sansio_core.aln` and `lib/acr_quic_sansio_core.aln`.
  - [`NoiseExtractedProof.lean`](../bench/verify/crypto/NoiseExtractedProof.lean) proves Noise Protocol Framework rev 34 Section 3 message/tag budgets, 64-bit `inc_nonce_pair` validity/exhaustion/successor monotonicity across the 32-bit carry boundary, `bswap32` involution and 64-bit AESGCM word-pair injectivity, and XX/IK/NK handshake wire overheads directly over `lib/noise.aln` (`make-aesgcm-nonce` serialization is covered by OpenSSL differential tests).
  - [`QuicTlsStateProofs.lean`](../bench/verify/crypto/QuicTlsStateProofs.lean) models authenticated QUIC key updates and 1-RTT sealing limits, TLS suite-bound key derivation and HRR transcript framing, and hybrid share validation/guessing bounds (not a network implementation refinement or IND-CCA2 proof).
- **`53/53` audited E-graph laws** verified live against [`alien_opt_rules.lean`](../bench/verify/alien_opt_rules.lean) via [`opt_law_obligations.aln`](../bench/verify/opt_law_obligations.aln).
- **Core-name shadowing guard** (part of the static audit):
  - **Reserved Lean core names:** No declaration, `namespace` component, structure/class field (bare or in `(...)`/`{...}`/`[...]`), constructor, `where` helper, or `let rec` may use a Lean 4.36.0 `Init` capitalized root (`False`, `Nat`, `Std`, `Init.Foo`, `Ordering`, `max`, `not`, ...), bare-resolvable lowercase `Init`/`Std` root (`isTrue`, `get`, `throw`, `decEq`, `outParam`, `mixHash`; only `set`, `insert`, and `hash64` are exempt), or `inst<Capital>` instance name. The deprecated `structure ... :=` field list is refused.
  - **Qualified core names & `open` isolation:** Core functions (`id`, `toString`, `hash`, ...) and `some`/`none`/`flip`/`trans`/`tryCatch`/`read`/`bool` are forbidden bare; qualified members (`GCReloc.id`, `OptionVal.some`, `CapSet.none`) are allowed only where no later `namespace`, dotted declaration, `mutual` sibling, or file-local `open` resolves them bare (constructor heads in `induction`/`match` are not uses).
  - **Header, field-list & `extends` parsing:** Type headers, `where` blocks, and `let rec` blocks handle `set_option ... in` / `open ... in` prefixes, focusing dots (`.open ... in`, `.let rec`, `.set_option`), multi-line entry heads (including after `by`), `public` modifiers, untyped binder groups, `structCtor` binders before `::`, renamed `extends` projections, and auto-generated `to<Parent>` projections (every `extends` parent must be an earlier file-local structure applied to plain arguments).
  - **Fail-closed field-list & `instance` rules:**
    - Field lists forbid depth-0 `by`/`do` blocks, low-precedence closed `Init`/`Std` term parsers (`nat_lit`, `eval_prec`, `eval_prio`, `println!`, `...*`, `<...*`, `←`/`<-`, `]'` of `GetElem`), extra depth-0 `:` outside binder headers, and implicit/instance binder groups (`{Foo : Type}`, `[False : Prop]`, `⦃Foo : Type⦄`).
    - An `instance` target must be an allowlisted capitalized class applied to plain arguments (no depth-0 operators), with a unique basename checked in every namespace it elaborates into.
- **Live IR gate**:
  - Compiles [`bench/verify/verif_targets.aln`](../bench/verify/verif_targets.aln) through AIR x86-64 at `-O1` and `-O2` (`xa-dump-air-lean-to` / `xa-dump-air-lean-o2-to`), emits `RawEncCheck` obligations, and kernel-checks `AlienLiveIR.live_ir_encoding_valid` (unknown opcodes become `.invalidOp` and fail closed).
  - AIR-H/AIR-L/MIR CFG, SSA, P1, and R1–R4 invariants are machine-checked by [`alien-ir-verify`](../tools/xa_ir_verify.aln) `--file` and the post-RA checker, with differential testing across lowering and instruction selection.
- **Live Opt-Cert gate**: Verifies live Lean 4 [`AlienOptCert`](../tools/opt/xa_opt_lean.aln#L980) optimization certificates emitted by `alien-opt --emit-lean-proof`.
- **Live `seccomp-bpf` Bytecode Parity gate**: Verifies that the 35-instruction filter built by the portable runtime routine [`rt_build_seccomp_bpf`](../src/xa_air_rt_w2_sb.aln#L712) (its x86-64 arm in `src/xa_air_rt_w2_sb.aln`) matches Lean 4 **[Invariant 9](../bench/verify/alien_security_invariants.lean#L3221)** instruction for instruction.
- **Live CFG/Encoder gates**: Cross-checks the x86-64 encoder's per-opcode sizing and, when GNU `as`/`objdump` are installed, its encodings against them across opcodes `0..261` (excluding reserved and COFF-only pseudo-opcodes).

### Complete Lean 4 Verification Inventory

Across `bench/verify/**/*.lean` (excluding negative refutation fixtures `*_neg_*.lean`), **216** Lean 4 proof files prove **10,498 public / 13,412 total deduplicated theorems** with **`0 sorry`** and **`0 axiom`** (shared `alien-lean` prelude theorems live once in [`bench/verify/AlienPrelude.lean`](../bench/verify/AlienPrelude.lean); totals include private helpers).

`make verify` runs the core suites and live compiler gates together with:
- **Runtime, ML, crypto & MVC:** `make verify-acr`, `make verify-ml`, `make verify-crypto`, `make verify-mvc`
- **Parallel domain batch (`make verify-domains`):** `verify-web-core`, `verify-wave6`, `verify-wave7`, `verify-wave75`, `verify-wave8`, `verify-db`, `verify-db-mobile`, `verify-media`, `verify-dw`, `verify-playground`, `verify-browser`, `verify-touch`, `verify-contracts`
- **OS, Typed Alien-S, interlock, audio, games & mobile ML:** `make verify-os`, `make verify-os-extract`, `make verify-os-unified-extract`, `make verify-alien-s-extract`, `make verify-os-capstone`, `make verify-alienfs`, `make verify-aliennet`, `make verify-alienboot`, `make verify-alienhal`, `make verify-interlock`, `make verify-os-ui`, `make verify-audio-rt`, `make verify-game`, `make verify-ml-mobile`, `make verify-os-whole-access`, `make verify-alienvault`
- **AlienOS `unified_x64` Extracted-Code Refinement Proofs:**
  - **Directory / Files:** [`bench/verify/os/extract/`](../bench/verify/os/extract/) (`ExtractedUnified`, `UnifiedRefinementProofs`)
  - **Files:** 2
  - **Public Theorems:** 49
  - **Total Theorems:** 80
  - **Make Target / Notes:** `make verify-os-unified-extract` (also run by `make verify`; 0-drift extraction from `examples/alien_os/unified_x64/{kernel_emit,virtio_gpu_input,capstone_leaves,capstone_net_leaves}.aln` + 49 `#print axioms`-audited theorems; see [AlienOS Extracted-Code & SMP Proofs](ALIEN-OS-FORMAL-EXTRACT.md))
- **AlienOS Capstone Compositional Bridge Proofs (`C1..C13` + Boot Stage-1, IPC32 & A64 Tier-2):**
  - **Directory / Files:** [`bench/verify/os/OsCapstoneBridge.lean`](../bench/verify/os/OsCapstoneBridge.lean)
  - **Files:** 1
  - **Public Theorems:** 100
  - **Total Theorems:** 120
  - **Make Target / Notes:** `make verify-os-capstone` (also run by `make verify` and `make check`; Init-only Lean 4.36.0 compositional bridge over `ExtractedUnified` + `UnifiedRefinementProofs` covering `C1..C10` kernel-linked leaves, direct Boot Stage-1 `AOSC`/`AOSSLOT1`/Root-3/egress & `IpcDesc32` proofs, `C4b` AlienNet parity, `C5` structural policy join with live `CAP_SVC_TABLE`/`CAP_NET_GRANTS`/`kernel.h` `OBJ_*` parity + `OBJ_KEYSTORE = 14`, `C6a`/`C6b` consent & export admission with post-burn/replay + mutation witnesses, `C7` dial/export SSRF impossibility, `C8..C10` vTPM 2.0 / KeystoreCap / AOSKBLK1 CoW / C-PQ1 hybrid signature soundness, `A64-C8..C11` `AOSFLR1` pure dual-mirror selection model, extracted `a64_pte_*` three-state algebraic disjointness, sequential ASID/generation slot model, floor-advance admission predicate invariants, and `C11..C13` extracted pure decision-model leaves (`--strict-unpriv` MIR-verified on x86-64 and AArch64): `C11` `cap_v21_afs_flow_admit` modeling `docs/ALIEN-FS-HW-STORAGE-DESIGN.md` Section 2.2 store-fence / client-op gating (`kcapstone_afs.inc` `afs_client_admit_locked`) and the `docs/ALIEN-FS-PROVEN-ACCESS-DESIGN.md` Section 3.1 write-down / sink-confinement / reply taint-fold half (not full Rule A3(a)-(d)), `C12` `cap_aosw1_snap_admit` as an abstract whole-OS provenance decision model complementing `tools/os_whole_audit.aln` (`os-wc-coherent-p` / `os-wc-epoch-step-ok`) and `kkeystore.c`/`ktpm.c` PCR-12 closure invariants, and `C13` `cap_a64_boot_admit` / `cap_a64_quarantine_latch` mirroring `examples/alien_os/unified_a64/{kernel_a64.c,virtio_mmio_a64.c}` Slot A/B, `AOSFLR1`, and permanent Stage-1 DMA fault-quarantine latching, 100/100 `#print axioms`-audited; see [AlienOS Capstone V2 Integration Design](ALIEN-OS-CAPSTONE-DESIGN.md))

- **Shared Extracted Prelude:**
  - **Directory / Files:** [`bench/verify/AlienPrelude.lean`](../bench/verify/AlienPrelude.lean)
  - **Files:** 1
  - **Public Theorems:** 101
  - **Total Theorems:** 110
  - **Make Target / Notes:** Shared `alien-lean` prelude imported by extracted crypto, DB, AlienFS, and privacy proof modules
- **Core Security, Opt, Macro, Compiler, GC & Actor Suites:**
  - **Directory / Files:** [`bench/verify/`](../bench/verify/) (`alien_{security_invariants,opt_rules,macro_proofs,compiler_proofs,actor_sandbox_proofs,gc_hamt_proofs}.lean`)
  - **Files:** 6
  - **Public Theorems:** 518
  - **Total Theorems:** 851
  - **Make Target / Notes:** `make verify` (core suites; includes 6 Init-only proofs for disjoint-bit `l.or -> l.add` BCE, Wasm32 shadow-slot interference coloring / `ssync`, and guarded `g_memlim` loop splits in `alien_compiler_proofs.lean`)
- **Core Extracted Targets & C Model:**
  - **Directory / Files:** [`bench/verify/`](../bench/verify/) (`contracts_demo.lean`, `c_model_proofs.lean`, `alien_extracted.lean`, `alien_proofs.lean`)
  - **Files:** 4
  - **Public Theorems:** 240
  - **Total Theorems:** 258
  - **Make Target / Notes:** `make verify` (Workload 5: 101+17+8) & `make verify-contracts` (114, via `verify-domains`)
- **ACR Green-Actor Runtime:**
  - **Directory / Files:** [`bench/verify/acr/`](../bench/verify/acr/) (18 modules: `A64PreemptSafe`, `AcrProtocols`, `AdaptiveNurseryEpollH3Safety`, `ChaseLevDequeSafety`, `CrdtSec`, `DirectHandoff`, `DirtyIoOffloadSafety`, `GcSemiSpaceSafety`, `PreemptSafe`, `QuicH2Safety`, `RaftSafety`, `RaftWalMembershipSafety`, `SessionSafety`, `SlabDetachment`, `TemplateDeltaLaneSafety`, `TreeShakePoolSafety`, `UringPbufSafety`, `UringSendZcSafety`)
  - **Files:** 18
  - **Public Theorems:** 1,722
  - **Total Theorems:** 1,888
  - **Make Target / Notes:** `make verify-acr` (also run by `make verify`; atomic-step SC transition models including `ChaseLevDequeSafety.lean` with hardware x86-64/AArch64 barriers verified separately via `objdump`)
- **Cryptography & TLS/ASN.1:**
  - **Directory / Files:** [`bench/verify/crypto/`](../bench/verify/crypto/) (`AesCt*`, `ChaChaGhash*`, `Ed25519Proofs`, `Field25519*`, `MlDsa*`, `MlKem*`, `Noise*`, `P256*`, `Poly1305*`, `QuicTlsStateProofs`, `Scalar25519*`, `SlhDsaProofs`, `TlsAndAsn1Proofs`, `TlsQuicKeySchedule*`, `TlsSansIo*`)
  - **Files:** 31
  - **Public Theorems:** 1,339
  - **Total Theorems:** 1,667
  - **Make Target / Notes:** `make verify-crypto` / `make verify-crypto-lean` (also run by `make verify`; imports `AlienPrelude.lean` for 1,440 deduplicated public theorems; breakdown in [Crypto Audit Scope](CRYPTO-AUDIT-SCOPE.md#4-lean-4-proof-inventory-extraction-vs-reference-model) and [Cryptography](CRYPTOGRAPHY.md))
- **AlienWeb Safety:**
  - **Directory / Files:** [`bench/verify/web/`](../bench/verify/web/) (`AlienWebSafety.lean`, `AlienWebWave6Safety.lean`, `AlienWebWave7Safety.lean`, `AlienWebWave75Safety.lean`, `AlienWebWave8Safety.lean`)
  - **Files:** 5
  - **Public Theorems:** 925
  - **Total Theorems:** 1,167
  - **Make Target / Notes:** `make verify-web-core`, `make verify-wave6`, `make verify-wave7`, `make verify-wave75`, `make verify-wave8` (via `verify-domains`)
- **Alien-ML:**
  - **Directory / Files:** [`bench/verify/ml/`](../bench/verify/ml/) (`ArenaPlanProofs`, `QuantBoundProofs`, `SpecDecodeProofs`, `ServingSafetyProofs`, `RecSysProofs`)
  - **Files:** 5
  - **Public Theorems:** 416
  - **Total Theorems:** 416
  - **Make Target / Notes:** `make verify-ml` (also run by `make verify`)
- **AlienMVC Safety:**
  - **Directory / Files:** [`bench/verify/mvc/AlienMvcSafety.lean`](../bench/verify/mvc/AlienMvcSafety.lean)
  - **Files:** 1
  - **Public Theorems:** 143
  - **Total Theorems:** 143
  - **Make Target / Notes:** `make verify-mvc` (also run by `make verify`)
- **AlienDB Safety & Extracted Code:**
  - **Directory / Files:** [`bench/verify/db/`](../bench/verify/db/) (`AlienDbSafety.lean`, `AlienDbExtracted.lean`, `AlienDbExtractedProof.lean`)
  - **Files:** 3
  - **Public Theorems:** 424
  - **Total Theorems:** 626
  - **Make Target / Notes:** `make verify-db` (via `verify-domains`; `AlienDbSafety.lean` 356 public / 510 total + `AlienDbExtractedProof.lean` 68 public / 116 total, imports `AlienPrelude.lean`, frozen `AlienDbSafetyContract.txt` & `AlienDbExtractedContract.txt` verified in a clean Lean scope, extracted/prelude shadow rejection, and `check-db-extraction.aln` 0-drift gate; regenerate via `./bench/verify/run_verify.aln --db-extract`)
- **AlienDB Mobile Safety & Convergence:**
  - **Directory / Files:** [`bench/verify/db_mobile/DbMobileProofs.lean`](../bench/verify/db_mobile/DbMobileProofs.lean)
  - **Files:** 1
  - **Public Theorems:** 50
  - **Total Theorems:** 213
  - **Make Target / Notes:** `make verify-db-mobile` (via `verify-domains`; Init-only executable model proofs for obligations P1-P6, R2 `ext-bytes` bounds/owner/epoch/unmap-unlink lifecycle safety, `ADMH v1` HNSW `mmap` + byte-derived CSR bounds, Wave P2-1b SIMD `ext-bytes-f32-certify-slab` bit-trick & cosine-band exactness, Wave P2-1b margin retention & deterministic `(dist ASC, pk ASC)` total tie order + `udiv` overflow-free beam section bounds, `ADMS v2` 64 KiB block-CRC lazy reopen + single-session `VerifiedView` cache soundness & read domination + lazy bisect termination/bounds, `ADME v1` online DEK rotation alternate-slot crash safety & rollback-floor protection, declarative migration monotonicity/idempotency, relational hash equi-join NULL exclusion & key soundness, and full `ADMF` live-header parity; 50 `#print axioms`-audited)
- **Mobile Media Geometry & Predictor:**
  - **Directory / Files:** [`bench/verify/media/`](../bench/verify/media/) (`MediaExtracted.lean`, `MediaProofs.lean`)
  - **Files:** 2
  - **Public Theorems:** 82
  - **Total Theorems:** 169
  - **Make Target / Notes:** `make verify-media` (via `verify-domains`; P1 scanline bytes, P2 Adam7 partition & scatter bounds, P3 branchless Paeth equivalence, P4 packed/planar frame dimension guards, P5 bilinear & exact-overlap area taps/weights/accumulators, P6 plane byte-span bounds & interval disjointness, P7 Q14 ITU-R BT.601/BT.709 YUV to RGB accuracy within 1, P8 3D tetrahedral LUT positions/weights/identity/affine/premultiply, P9-P11 VP8 macroblock grid, token partition stepping, and ANMF canvas rect bounds, P12-P14 JPEG MCU/payload bounds, scan/AC step bounds, and encoder DQT scaling & strict Kraft DHT postcondition, P15-P16 EXIF TIFF IFD0 bounds, D4 orientation bijection over all positive dimensions, and VP8 lossy encoder qindex/bool-step/RIFF cap bounds, P17-P19 animated WebP encoder dims/rect/budget/RIFF bounds, unified metadata ICC/EXIF/XMP bounds, and streaming tiled ROI/strip/working-memory caps directly over `alien-lean`-extracted `lib/png_geom.aln`, `lib/media_geom.aln`, `lib/jpeg_enc_geom.aln`, `lib/media_exif_geom.aln`, `lib/webp_vp8_enc_geom.aln`, `lib/webp_anim_enc_geom.aln`, `lib/media_meta_geom.aln`, `lib/media_tile_geom.aln`, and `lib/jpeg_thumb_geom.aln` (incl. P20-P21 scaled JPEG thumbnail & tiled SOF2/VP8/VP8L admission), imports `AlienPrelude.lean` + frozen `MediaContract.txt` + `check-media-extraction.aln` structural caller drift & 14-root decode-only isolation gate; regenerate with `./bench/verify/run_verify.aln --media-extract`)
- **AlienDW Optimizer & GPU Layout:**
  - **Directory / Files:** [`bench/verify/dw/DwOptProofs.lean`](../bench/verify/dw/DwOptProofs.lean)
  - **Files:** 1
  - **Public Theorems:** 150
  - **Total Theorems:** 159
  - **Make Target / Notes:** `make verify-dw` (via `verify-domains`; 150 `#print axioms`-audited)
- **AlienOS Layer-0 Microkernel:**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`AlienOSModel`, `CapProofs`, `FrameProofs`, `IpcProofs`, `KernelInvariants`, `MovePageProofs`)
  - **Files:** 6
  - **Public Theorems:** 215
  - **Total Theorems:** 389
  - **Make Target / Notes:** `make verify-os` (also run by `make verify`; see [AlienOS Formal Verification](ALIEN-OS-FORMAL.md))
- **AlienOS Proven Access (AlienFS & Flash Journal `AOSEJ2`):**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsAccessExtracted`, `OsAccessSafety`, `OsAccessObligations`, `AlienOsAccessCert`, `OsFsFlashJournalSafety`)
  - **Files:** 5
  - **Public Theorems:** 185
  - **Total Theorems:** 195
  - **Make Target / Notes:** `make verify-alienfs` and `make test-alienfs-hw-storage-release` (also run by `make verify`; includes `OsFsFlashJournalSafety.lean` `EJ1..EJ8` abstract `AOSEJ2` v2.6 restart-closure, 4-segment floor, recovery-gated `E1`/`E2`, torn-pressure, two-phase `AOSW1` promotion/genesis disjointness, and physical wipe non-forgery; see [AlienFS & Proven Access](ALIEN-FS-PROVEN-ACCESS-DESIGN.md) and [AlienFS Hardware Storage](ALIEN-FS-HW-STORAGE-DESIGN.md))
- **AlienOS Boot, Packages & Keystore:**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsBootAccessExtracted`, `OsBootAccessSafety`, `OsBootAccessObligations`, `AlienOsBootCert`, `OsBootSmExtracted`, `OsBootCtlSafety`, `OsBootCommitSafety`, `OsKeystoreSafety`, `OsInitSafety`, `OsBootM5SmExtracted`, `OsBootM5Safety`)
  - **Files:** 11
  - **Public Theorems:** 616
  - **Total Theorems:** 631
  - **Make Target / Notes:** `make verify-alienboot` (also run by `make verify`; `B0..B22`, 161 Appendix D witnesses and 10 supplementary witnesses, Appendix C pin certificate, stateful v1 `lib/os_boot_sm.aln` extraction with 68 public theorems across `OsBootCtlSafety` (19), `OsBootCommitSafety` (17), `OsKeystoreSafety` (17), and `OsInitSafety` (15), plus post-v1 `lib/os_boot_m5_sm.aln` extraction with 47 public universal/multi-step inductive & boxed-agreement theorems in `OsBootM5Safety` covering `AOSHF-AGG1`, Display Lock Fence, `T-RESERVE`/`AOSPR1`/2-phase uninstall, and `AOSPV2` rollover; see [AlienOS Boot, Packages & Keystore](ALIEN-OS-BOOT-PKG-KEYSTORE-DESIGN.md) and [Post-v1 Amendments](ALIEN-OS-BOOT-PKG-POSTV1-DESIGN.md))
- **AlienOS HW-HAL Proven Device Access:**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsDevAccessExtracted`, `OsDevAccessSafety`, `OsDevAccessObligations`, `AlienOsDevCert`)
  - **Files:** 4
  - **Public Theorems:** 233
  - **Total Theorems:** 233
  - **Make Target / Notes:** `make verify-alienhal` (also run by `make verify`; see [AlienOS Hardware HAL](ALIEN-OS-HW-HAL-DESIGN.md))
- **AlienOS Desktop Decision Kernel, Wrapper, Protocol, Media, Compositor, Session, V2 Shell & End-to-End State Machines:**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsUiAccessExtracted`, `OsUiAccessSafety`, `OsUiAccessObligations`, `AlienOsDesktopCert`, `OsUiHwSmExtracted`, `OsUiHwSmSafety`, `OsUiProtoSmExtracted`, `OsUiProtoSmSafety`, `OsUiMediaSmExtracted`, `OsUiMediaSmSafety`, `OsUiCompositorExtracted`, `OsUiCompositorSafety`, `OsUiSessionSmExtracted`, `OsUiSessionSmSafety`, `OsUiV2SmExtracted`, `OsUiV2SmSafety`, `AlienOsDesktopEndToEnd`)
  - **Files:** 17
  - **Public Theorems:** 573
  - **Total Theorems:** 750
  - **Make Target / Notes:** `make verify-os-ui` (also run by `make verify`; `U0..U16`, 34 Appendix D witnesses, the `AOSD1` certificate, 55 wrapper state-machine & multi-step inductive trace theorems across P3/P7/P6/Lock-Fence, 53 Section 3.3/4.2/7.7 protocol theorems covering UI transfer/custody scrubbing, seqlock slot-reuse, `(HAL + 7-lock)` DAG acyclicity, and `P8` `receipt-burn` single-use safety, 48 Section 8 media & indicator theorems proving indicator-before-capture, revocation-before-next-frame, and single-shot trusted shutter burn, 44 Section 5 compositor geometry theorems proving universal strip immunity, clip bounds, and hit-test/paint-order agreement, 55 pure session state-machine theorems covering boot nonce format and non-constant validation (randomness is a host-side requirement), sticky `framed_ro`, monotonic host clock, 2-step handoff, Root 6 overlay delay, and SAK teardown, 93 pure V2 shell state-machine theorems (`OsUiV2SmSafety`, `V2-T1..V2-T6`, 27 parallel witness mutations) composing WM 2.0 snap/fence/ingress, capability clipboard mode-0 noninterference & Root 10 provenance merge, Store `AOSA1`/`AOSPKG2` Boot Roots 13/14/15 refinement, and live camera/mic V1 Root 15 sensor-power & bounded drain lifecycle, and 11 composed end-to-end `DesktopWorld` security theorems chaining Boot -> Unlock -> Focus -> Consent -> Media Indicator -> Strip Non-Interference -> SAK Teardown; see [AlienOS Desktop User Guide](ALIEN-OS-DESKTOP-GUIDE.md), [AlienOS Desktop Shell Specification](ALIEN-OS-DESKTOP-SHELL-DESIGN.md), and [AlienOS Desktop Shell V2 Design](ALIEN-OS-DESKTOP-V2-DESIGN.md))
- **AlienNet & Wireless Decision Kernels:**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsNetAccessExtracted`, `OsNetAccessSafety`, `OsNetAccessObligations`, `AlienOsNetCert`, `OsNetAccessBridge`, `OsNetTcpExtracted`, `OsNetTcpSafety`, `OsNetIpv6Extracted`, `OsNetIpv6Safety`, `OsNetTcpSrvExtracted`, `OsNetTcpSrvSafety`, `OsNetTlsNativeExtracted`, `OsNetTlsNativeSafety`, `OsNetQuicExtracted`, `OsNetQuicSafety`, `OsNetH3Extracted`, `OsNetH3Safety`, `OsNetBrowserTabExtracted`, `OsNetBrowserTabSafety`, `OsNetHardeningSafety`, `OsNetWlExtracted`, `OsNetWlSafety`, `OsNetWlObligations`, `OsNetWlSmSafety`, `AlienOsWlCert`, `OsNetWlV4Extracted`, `OsNetWlV4Safety`, `OsNetWlV4SmSafety`, `OsNetWlV4CompExtracted`, `OsNetWlV4CompSafety`, `extract/ExtractedOsNetFreestanding`, `OsNetFreestandingBridge`)
  - **Files:** 32
  - **Public Theorems:** 815
  - **Total Theorems:** 1155
  - **Make Target / Notes:** `make verify-aliennet` (also run by `make verify`; see [AlienOS Networking & Proven Egress Specification](ALIEN-OS-NETWORKING-DESIGN.md), [AlienOS Wireless Networking Specification](ALIEN-OS-WIRELESS-DESIGN.md), and [AlienOS Wireless Networking v4 Specification](ALIEN-OS-WIRELESS-V4-DESIGN.md)):
    - Covers `N1..N19` including `N17_prov_rule_matches_os_access` in `OsNetAccessBridge` (106 `N19` clause lemmas tied to `n19_clauses.txt`, per-root `N16` lemmas to `n16_domains.txt`), `NW1..NW19`, the `AOSN1` certificate, native TCP safety `NT1..NT8` (`OsNetTcpExtracted` + `OsNetTcpSafety`), dual-stack IPv6/NDP safety `V6_1..V6_6` (`OsNetIpv6Extracted` + `OsNetIpv6Safety`), native TCP server safety `NS1..NS8` (`OsNetTcpSrvExtracted` + `OsNetTcpSrvSafety`), native TLS 1.3 safety `TL1..TL8` (`OsNetTlsNativeExtracted` + `OsNetTlsNativeSafety`), QUIC v1 / HTTP/3 safety (`OsNetQuic*`, `OsNetH3*`), post-v3 hardening & pure codec proofs `NH1..NH18` (`OsNetHardeningSafety`: bounded `os_net_quic_reasm` sorted OOO interval-geometry reassembly & PTO clamp, RFC 7541 Appendix B Huffman Section 5.2 padding/max-out + RFC 9113 header/whole-entry FIFO dynamic-table guards, and TCP server 60 s / 120 s idle expiry, backward-clock invalidation & two-stage capacity-triggered SYN-cookie rotation), freestanding Typed Alien-S scalar leaf equivalence `F1..F6` (`extract/ExtractedOsNetFreestanding` + `OsNetFreestandingBridge`), the 23-root Wireless v3 decision kernel `WL1..WL12` + 46 root witnesses + `AOSWL1` certificate (`OsNetWlExtracted`, `OsNetWlSafety`, `OsNetWlObligations`, `AlienOsWlCert`), 20 v3 wireless broker state-machine safety theorems `WSM1..WSM20` (`OsNetWlSmSafety`), the additive 13-root Wireless v4 decision kernel `WL4_S1..WL4_S13` + 4 v3 refinement proofs (`WL4_REF_R11/R12/R13/R15`) + 26 executable witnesses + 10 v4 state-machine theorems `WSM4_1..WSM4_10` (`OsNetWlV4Extracted`, `OsNetWlV4Safety`, `OsNetWlV4SmSafety`), and 47 public / 78 total Wireless v4 OS-composition proofs (`OsNetWlV4CompExtracted`, `OsNetWlV4CompSafety`) covering all 6 `AOSW3` roots (`os_whole_wl_v4_access`), `os_vault_ble_bridge` monotonic `WlVaultGateLock` & `VLT-KIND-OS-BLE-BOND=12`, and `os_boot_wl_v4_policy` joint `AOSWL1` v2 + `AOSN1POL` v7 validation.
    - Includes 8 AlienNet killed mutation fixtures and 4 redundant-guard fixtures (each with a Lean equivalence lemma), plus 14 Wireless killed mutation fixtures verified natively and by Lean `decide` witnesses.
- **AlienOS Whole-OS Composed Proven Access (V1 `AOSW1`):**
  - **Directory / Files:** [`bench/verify/os/`](../bench/verify/os/) (`OsWholeSystemExtracted`, `OsWholeSystemSafety`, `OsWholeSystemObligations`, `AlienOsWholeSystemCert`)
  - **Files:** 4
  - **Public Theorems:** 271
  - **Total Theorems:** 271
  - **Make Target / Notes:** `make verify-os-whole-access` (also run by `make verify` and `make check`; `W1..W6` over Roots `1..20` (182 Safety theorems), 33 typed obligations (`Obl_inFix61_pin` plus 32 `Obl_W*`) with 6 `link_*` lemmas, and the `AOSW1`/`AOSW2` certificate for all five tiers (+10 V2 tier matrix theorems) emitted by [`tools/os_whole_audit.aln`](../tools/os_whole_audit.aln); see [Whole-OS Composed Proven Access](ALIEN-OS-PROVEN-ACCESS-COMPOSED-DESIGN.md))
- **AlienOS Whole-OS Composed Proven Access V2 (`AOSW2`):**
  - **Directory / Files:** [`bench/verify/whole_v2/`](../bench/verify/whole_v2/) (`OsWholeSystemSafetyV2`)
  - **Files:** 1
  - **Public Theorems:** 64
  - **Total Theorems:** 108
  - **Make Target / Notes:** `make verify-os-whole-access` (also run by `make verify` and `make check`; V2 `W5-V2` 26 `rfl` bridges, 6 named mask derivations, and `W7..W9` over Roots `21..33` composing frozen Wireless `os_net_wl_access` and AlienKey Vault `os_vault_access` with 0 B impact on `T0`/`T1`/`T1-Enc`/Stage-1; see [Whole-OS Composed Proven Access V2](ALIEN-OS-WHOLE-ACCESS-V2-DESIGN.md))
- **AlienOS Whole-OS Composed Proven Access V3 (`AOSW3`):**
  - **Directory / Files:** [`bench/verify/whole_v3/`](../bench/verify/whole_v3/) (`OsWholeSystemSafetyV3`)
  - **Files:** 1
  - **Public Theorems:** 87
  - **Total Theorems:** 166
  - **Make Target / Notes:** `make verify-os-whole-access` checks `W5-V3` bridges and `W10..W12` over Roots `34..44`, covering IPv6/TCP server policy, Vault V2, Desktop V2, and composed epoch coherence. See [Whole-OS Composed Proven Access V3](ALIEN-OS-WHOLE-ACCESS-V3-DESIGN.md).
- **AlienOS Whole-OS Composed Proven Access V4 (`AOSW4`):**
  - **Directory / Files:** [`bench/verify/whole_v4/`](../bench/verify/whole_v4/) (`OsWholeSystemV4Extracted`, `OsWholeSystemSafetyV4`)
  - **Files:** 2
  - **Public Theorems:** 50
  - **Total Theorems:** 113
  - **Make Target / Notes:** `make verify-os-whole-access` and `make test-os-capstone-aosw4` check 0-drift extraction of Roots `45..56` from [`lib/os_whole_v4_access.aln`](../lib/os_whole_v4_access.aln), 28 `W5-V4` `rfl` peer bridges across 11 frozen peer extracts, 40-bit pairwise bit disjointness & 7-role mutual exclusion `W13a`, Display Lock Fence & Media Capture non-leakage `W13`, native TCP/TLS/QUIC/H3 & Wireless v4 IFC `W14`, Wave M5 super-root / PQ quorum / physical flash `SiliconQualAuth` command admission `W15`, and low-28 preservation / eligibility / sticky `framed_ro` / constructive witnesses `W16`. See [Whole-OS Composed Proven Access V4](ALIEN-OS-WHOLE-ACCESS-V4-DESIGN.md).
- **AlienOS Extracted Code & SMP:**
  - **Directory / Files:** [`bench/verify/os/extract/`](../bench/verify/os/extract/) (`ExtractedS1`, `S1RefinementProofs`, `ConcurrentSmpProofs`)
  - **Files:** 3
  - **Public Theorems:** 178
  - **Total Theorems:** 178
  - **Make Target / Notes:** `make verify-os-extract` (also run by `make verify`; see [AlienOS Extracted-Code & SMP Proofs](ALIEN-OS-FORMAL-EXTRACT.md))
- **Hardware Sensor Interlock FSM & Embedded Safety-Critical Reference Kit:**
  - **Directory / Files:** [`bench/verify/interlock/`](../bench/verify/interlock/) (`InterlockFsm`, `EmbeddedKitProofs`, `DspSignalExtracted`, `InterlockExtracted`, `Crc8FrameExtracted`, `PowerBudgetExtracted`)
  - **Files:** 6
  - **Public Theorems:** 24
  - **Total Theorems:** 69
  - **Make Target / Notes:** `make verify-interlock` (also run by `make verify`; Init-only capability interlock FSM + 288-entry transition-table parity & one-byte tamper gate, plus zero-drift `alien-lean` extracted proofs over all 4 modules in `examples/wasm_embedded/{dsp_signal,interlock_fsm,crc8_frame,power_budget}.aln`, audited via `bench/verify/run_verify.aln --verify-acr-file`)
- **Audio DSP (`audio_rt`) Shared Model, Kernels & Helpers:**
  - **Directory / Files:** [`bench/verify/audio_rt/`](../bench/verify/audio_rt/) (`AdspCertificates`, `AdspHelpers`, `AdspWave345`, `AdspPhase2`, `AdspPhase3`)
  - **Files:** 5
  - **Public Theorems:** 248
  - **Total Theorems:** 248
  - **Make Target / Notes:** `make verify-audio-rt` (also run by `make verify`; see [Audio DSP Design](ALIEN-AUDIO-DSP-DESIGN.md#64-lean-4-theorems), [Extended Architecture Design](ALIEN-AUDIO-DSP-PHASE2-DESIGN.md), and [Neural, Opus & Plugin Architecture Design](ALIEN-AUDIO-DSP-PHASE3-DESIGN.md)):
    - `AdspCertificates.lean` (**151** Init-only theorems) is generated by [`audio_rt.cert`](../lib/audio_rt/cert.aln) and [`audio_rt.cert_emit`](../lib/audio_rt/cert_emit.aln) from `AdspModel.lean.in` and six certified DSP kernels (`adsp_w1_gain_mix`, `adsp_w1_biquad8`, `adsp_w2_svf16`, `adsp_w1_delay`, `adsp_w3_synth64`, `adsp_w6_comp_lim`), with `AdspContract.txt` freezing the 133 shared-model theorems.
    - `AdspHelpers.lean` (**16** theorems importing `AlienPrelude`, including `voice_alloc_unique`, `voice_alloc_bounded`, and `voice_alloc_steals_oldest`, frozen by `AdspHelpersContract.txt`) proves properties over extracted [`audio_rt.voice_alloc`](../lib/audio_rt/voice_alloc.aln) with byte-exact freshness checks.
    - `AdspWave345.lean` (**27** Init-only theorems, frozen by `AdspWave345Contract.txt`) proves AArch64 linear-scan bitmask register/spill disjointness and architectural range safety (`a64_regalloc`), mixed-radix FFT butterfly bounds/distinctness, W4 transposed FDL/H bounds, 48 kHz 3-band polyphase DCT `ext[1+sh]` alignment, Freeverb cursor wrap bounds, operational SPSC FIFO u32-wrapping push/pop trace invariants and power-of-two bitmask equivalence, operational full-duplex callback frame conservation and bounded xrun drain loop termination, and W9 AEC rotating tail-partition projection + bounded double-talk/divergence counter transitions.
    - `AdspPhase2.lean` (**23** Init-only theorems, frozen by `AdspPhase2Contract.txt`) proves `SFor` interchange iteration conservation and disjoint strided `KState` indexing, x86-64 XMM local bounds (`xmm4..13`), 16-byte stack frame alignment (`<= 4096`), CPUID/XCR0 ISA gate soundness, and canonical `MXCSR = 0x1F80`, RNN-VAD 480-pt mixed-radix FFT (`2*16*3*5`) / 201-entry Tansig LUT clamp / 4-wide Dense & GRU tile bounds / 8-frame cepstral ring & silence-reset transitions, Binaural HRTF `M*P*528` atlas bounds, phase-vocoder `fftshift` involution, 4-hop reversible `0..1024` unity handoff trace invariant, deterministic ROI peak tie-breaking, and 3-band LR4 multiband compressor 32-frame latency equality.
    - `AdspPhase3.lean` (**31** Init-only theorems, frozen by `AdspPhase3Contract.txt`) proves 4x `int8` `KConst` packing/unpacking and exact IEEE-754 binary32 dyadic representability of `w * 2^-8`, 480-pt `4*4*2*3*5` complex + 960-pt real FFT bounds, 22-band ERB accumulation and 12 packed neural tensor slices, RFC 6716 Opus TOC packet/duration ceilings, range-coder renorm termination and `libopus`-matched write/`ec_enc_done` safety, 22 CELT `eBands` bounds, RFC 7845 Ogg page/continuation/granule `-1` safety, Win64 stack frame disjointness (`< 4096` guard page) and exact `120 B`/`130 B` prologue & unwind slot bounds, CLAP/AUv3 chunk partitioning, `ADSP_OK`-conditioned `pending_note_off_mask` drain, 64-slot dirty mask decoupling and overflow-free timestamp clamping, wavetable/granular index wrap, inductive ZDF ladder `[-4, 4]` state box and `F'(u) >= 1`, 31-tap Kaiser half-band FIR symmetry/unity/`15`-frame latency/DC pole, shimmer Hann convex + `|fb_out| <= 0.92` bounds, MIDI 2.0 piecewise normalization, translation-stamped MPE generation-steal stale-release safety, plus 4-phase AVX2/NEON xcorr bounds, A64 Mach-O `LC_BUILD_VERSION` minos encoding, and dual-slot hot-swap crossfade conservation.
- **On-Device Mobile AI (`ml_mobile`) Proofs & Extracted Contracts:**
  - **Directory / Files:** [`bench/verify/ml_mobile/`](../bench/verify/ml_mobile/) (`MlMobileQuantContracts`, `MlMobileLayoutContracts`, `MlMobilePlanContracts`, `MlMobileQuantProofs`, `MlMobileLayoutProofs`, `MlMobilePlanProofs`)
  - **Files:** 6
  - **Public Theorems:** 62
  - **Total Theorems:** 146
  - **Make Target / Notes:** `make verify-ml-mobile` (also run by `make verify` and `make check`; see [Alien-ML Mobile Design](ALIEN-ML-MOBILE-DESIGN.md#101-proofs)):
    - 8 mechanically extracted `[E]` contracts from `lib/ml_mobile/verify_{quant,layout,plan}.aln` (including B35 `encoder_kv_index_bound` for Whisper `ENCODER_KV`, with byte-exact freshness checks, inlining the shared `alien-lean` prelude deduplicated in `AlienPrelude.lean`).
    - 54 Init-only `[M]` mathematical-model proofs (+ 57 private helpers) covering block quantization bounds (Q8_0, Q4_0, Q4_K, Q6_K, A8 group sum & clamp bounds, `smmla` 4-step lane bounds, zero-`c32` Q6_K `bsum16 * 32` algebraic equivalence and superblock non-overflow, WebAssembly SIMD128 `i32x4.dot_i16x8_s` exactness, Q4_K/Q6_K vectorized lane-accumulation linearity, branchless 3x`uint32` Q4_K scale-unpack equivalence, `K_TILE=32` parity and even/odd split-sum exactness, and WebAssembly relaxed-SIMD `relaxed_dot_correction` / 7-bit domain / XOR-0x88 involution), layouts 0..3 size formulas, interleaving bijection/extent, A8_256 16-byte `bsum` slice disjointness and little-endian signed-16-bit byte-pair round-trip (`a8_256_bsum_slice_disjoint_and_inbounds`, `le16_u8_pair_reinterpret_exact`), batched row-group output injectivity/chunk cover/Layout-0+3 weight bounds, static 1..64-thread row-group partition cover, 16 KiB-aligned Metal no-copy weight-span uniqueness and offset cover (`span_cover`, B20), buffer/interval non-aliasing, latest-writer init coverage, view/tensor bounds across layouts 0..3, attention tile cover, 1D/2D op-ordered role write completeness, non-vacuous STEP prefill/append row equivalence, CONV1D `<= 2048`-channel scratch overflow freedom, static threadpool `slice_for` disjoint-complete partition, 4-token prefill tiling bounds, acyclic I8MM call-DAG (including external DotProd fallbacks) mutual exclusion and `<= 8,192 B` call-chain stack ceiling (`i8mm_dag_core_and_dotprod_exclusive`, `i8mm_dag_call_chain_stack_bound`), saturating `matmul_probe_sp` monotonicity, and masked single-pass greedy argmax optimality/tiebreak, masked finiteness rejection, and 4-wide block-vs-scalar argmax equivalence (`greedy_chunk4_equiv_scalar`), pinned by kernel-elaborated SHA-256 obligation closures in `theorems.txt` via `check_manifest.aln`.
- **AlienPrivacy:**
  - **Directory / Files:** [`bench/verify/privacy/`](../bench/verify/privacy/) (`AlienPicPrivacyCert`, `PrivacyPolicyExtracted`, `PrivacySafety`)
  - **Files:** 3
  - **Public Theorems:** 69
  - **Total Theorems:** 95
  - **Make Target / Notes:** `make verify-mvc` (also run by `make verify`; imports `AlienPrelude.lean`; see [Verified Privacy Guide](ALIEN-PRIVACY-GUIDE.md))
- **AlienGames:**
  - **Directory / Files:** [`bench/verify/game/`](../bench/verify/game/) (`GameExtracted`, `GameProofs`)
  - **Files:** 2
  - **Public Theorems:** 140
  - **Total Theorems:** 148
  - **Make Target / Notes:** `make verify-game` (fresh `alien-lean` extraction check over 21 pure modules `lib/game/{core_step,agin_frame,agdl_frame,agst_frame,agmp_guard,rollback,math3d_guard,net_frame_guard,audio_guard,cam3d_guard,lockstep_guard,agmp_v2_guard,depth3d_guard,metal_depth_guard,remote_agmp_guard,studio_replay_guard,wasm_iv32_guard,wasm_frame_elision_guard,android_jni_guard,wasm_f64x2_guard,ptw_ipa_guard}.aln` + 140 Init-only theorems covering G-P1..G-P20, where G-P19 and G-P20 are standalone extracted guard-kernel specification proofs modeling the f64x2 u32/tlim/bitmask bounds and PTW tag/subtag/sandbox/writability/RO-leaf/lpres/widening predicates; pointer-disjointness aliasing is checked in `src/xa_comp_rec*.aln` and verified by `xa-air-opt-selftest` + `games_v10_wasm_simd_test.mjs`; see [AlienGames Design](ALIEN-GAMES-DESIGN.md))
- **AlienKey Credential Vault & Blind Agent Auth:**
  - **Directory / Files:** [`bench/verify/vault/`](../bench/verify/vault/) (`OsVaultExtracted`, `OsVaultLockDag`, `AlienOsVaultCert`, `OsVaultSafety`, `OsVaultObligations`, `OsVaultSmExtracted`, `OsVaultStateSafety`, `OsVaultV2Extracted`, `OsVaultV2Safety`, `OsVaultV2SmExtracted`, `OsVaultV2StateSafety`, `OsVaultPqExtracted`, `OsVaultPqSafety`)
  - **Files:** 15
  - **Public Theorems:** 184
  - **Total Theorems:** 226
  - **Make Target / Notes:** `make verify-alienvault` (also run by `make verify` and `make check`; byte-exact `alien-lean` extraction of all 18 v1 roots of `lib/os_vault_access.aln`, stateful `lib/os_vault_sm.aln`, 11 v2 roots of `lib/os_vault_v2_access.aln`, stateful `lib/os_vault_v2_sm.aln`, and 7 PQ hybrid roots `PQ-0..PQ-6` of `lib/os_vault_pq_access.aln`, universal `V1..V20`, multi-step inductive `S1..S6`, v2 `V2_1..V2_17`, multi-step inductive `VS1..VS8`, PQ hybrid `PQ1..PQ11` incl. constructive finite-set quorum intersection & chain-wide vote-linearization unique finality, strict lock DAG acyclicity, 60 executable witnesses, 70+ mutants, byte-mutation fuzz suite, and 5 pinned `AOSVP1` policy digests; see [AlienKey Vault Design](ALIEN-OS-VAULT-DESIGN.md), [AlienKey v2 Amendment](ALIEN-OS-VAULT-V2-DESIGN.md), and [AlienKey v2.1 PQ Hybrid Amendment](ALIEN-OS-VAULT-V2-PQ-DESIGN.md))
- **AlienTouch (Extracted):**
  - **Directory / Files:** [`bench/verify/touch/`](../bench/verify/touch/) (`TouchExtracted`, `TouchExtractedProof`)
  - **Files:** 2
  - **Public Theorems:** 35
  - **Total Theorems:** 86
  - **Make Target / Notes:** `make verify-touch` (fresh `alien-lean` extraction check over AlienTouch guards)
- **AlienPic Playground:**
  - **Directory / Files:** [`bench/verify/playground/`](../bench/verify/playground/) (`PlaygroundGuardProofs`)
  - **Files:** 1
  - **Public Theorems:** 34
  - **Total Theorems:** 35
  - **Make Target / Notes:** Init-only Lean 4.36.0 proofs covering AlienDW `wh_guard` abstract model bounds (`<= 512` AST nodes, rows, cols, no-Cartesian joins with `<= 4,096` dim rows & `sr.rows * rightRowBytes <= 16 MiB`, CTEs, all-window quadratic caps), AlienOS Wasm32 host fail-closed trap recovery (`opRevokedObjs` & `opRevokedSlots` preservation) vs explicit operator reboot (sticky `framed_ro` trace monotonicity, `bootId` monotonicity, terminal `faulted` state), Wasm32 linear-memory no-wrap/disjointness/resize-cap arithmetic, exact-byte `ffi-state` cache soundness & non-poisoning, `HashStr2` 2-string NULL-isolation injectivity, `PlanFilter` cardinality preservation, `fe_sexpr` depth bounds, fused Star-Join packed slot disjointness & bounds, lazy `ChunkStrDict` load-factor safety, flat `f32-vec` AD row-major injectivity, and custom-section strip preservation (see [AlienPic Playground Design](ALIENPIC-PLAYGROUND-DESIGN.md) and [AlienOS Playground Design](ALIEN-OS-PLAYGROUND-DESIGN.md))
- **Typed Alien-S (Direct Extracted Leaves):**
  - **Directory / Files:** [`bench/verify/alien_s/`](../bench/verify/alien_s/) (`AlienSModel`, `ExtractedA64Hal`, `A64HalRefinementProofs`, `ExtractedRuntimeLeaves`, `RuntimeLeavesProofs`, `ExtractedIsrAtomics`, `IsrAtomicsProofs`, `ExtractedAlienFsS2`, `AlienFsS2Proofs`)
  - **Files:** 9
  - **Public Theorems:** 156
  - **Total Theorems:** 303
  - **Make Target / Notes:** `make verify-alien-s-extract` (also run by `make verify`; byte-exact `build/alien-lean --alien-s ... --check` freshness across 5 generated files, Init-only Lean 4.36.0 `AlienSModel` prelude including universal `sPopcntSwar_eq_sPopcnt`, exact MMIO/sysreg/stride-walk trace proofs over all 13 extracted AArch64 HAL leaves, 16 proofs over 5 extracted `(attrs isr)` atomic spinlock/counter leaves, 40 safety & functional proofs over all 7 extracted AlienFS S2 data-plane leaves including exhaustive 256/256 Castagnoli inner-loop refinement, RFC 3720 `0xE3069283` check value, AOSLOG1 framing/tamper/PAD rejection, `INT64_MIN` non-mutation, 12 B FNV-1a read, and 32 B CID snapshot pin, and full SWAR + scalar-tail functional correctness proofs over all 4 extracted standalone portable runtime leaves `rt_w1d_eq_bytes_raw` (portable/AArch64; x86-64 uses hand-assembled SSE2), `rt_w1d_cmp_bytes`, `rt_w1d_find_byte_raw`, and `rt_w1n_scan_dec_exp` (`<= 10^15 + 9`), with 156/156 `#print axioms` and SHA-256 statement pins; see [Typed Alien-S](ALIEN-S.md))
- **Total:**
  - **Directory / Files:** `bench/verify/**/*.lean`
  - **Files:** **216**
  - **Public Theorems:** **10,498**
  - **Total Theorems:** **13,412**
  - **Make Target / Notes:** **`0 sorry`, `0 axiom`**

**Additional AlienWeb safety proofs:**
- **Compression, rate limits & cache (`make verify-wave7`):**
  - [`AlienWebWave7Safety.lean`](../bench/verify/web/AlienWebWave7Safety.lean) covers BREACH-aware compression, conditional responses, GCRA rate limits, bounded S3-FIFO cache eviction (by induction over get, put, and namespace purge, including busy-put states), canonical cache keys, and OpenAPI secret exclusion.
  - `make verify-wave7` checks the pinned model prefix, required theorem names, generated vectors, and `#print axioms` on every public theorem (logical models, not runtime allocation/mailboxes).
- **Range requests & `103 Early Hints` (`make verify-wave75`):** [`AlienWebWave75Safety.lean`](../bench/verify/web/AlienWebWave75Safety.lean) proves RFC 9110 `HEAD` framing across H1/H2/H3, single byte-range / `If-Range` / bounded pread slicing across LocalFs/Memory/S3, and RFC 8297 `103 Early Hints` injection freedom and protocol suppression (**49 public / 50 total theorems**).
- **LivePatch, auth replay, admin disclosure, redirects & Brotli (`make verify-wave8`):** [`AlienWebWave8Safety.lean`](../bench/verify/web/AlienWebWave8Safety.lean) proves five Init-only Lean 4.36.0 safety models (`W8-M1 LivePatchSafety`, `W8-M2 AuthReplaySafety`, `W8-M3 AdminDisclosureSafety`, `W8-M4 ClientRedirectSafety`, `W8-M5 BrotliStreamSafety`) totaling **294 public / 379 total theorems** (193 headline obligations, 57 joint non-vacuity witnesses, and 44 kernel-checked vectors from [`tests/web/w8_vectors.sexp`](../tests/web/w8_vectors.sexp)).
  - `make verify-wave8` enforces canonical path/marker line, Init-only imports, explicit `#print axioms` on every public theorem, witness-map completeness, whole-prefix SHA-256 pinning ([`AlienWebWave8Safety.pins`](../bench/verify/web/AlienWebWave8Safety.pins)), exact vector freshness (`--gen-w8-vectors --check`), and `lean -DwarningAsError=true`; rejection paths are tested by [`tests/web/w8_verify_neg_test.aln`](../tests/web/w8_verify_neg_test.aln).

**Library-local Lean 4 proofs:**
- **[`lib/browser/`](../lib/browser/):** `verify_sec_theorems.lean` (**760 public / 781 total** including 21 private helpers) plus 90 extracted public theorems from `verify_sec.aln` (81) and `verify_sec_v18.aln` (9) (**850 public / 871 total**, verified by `make verify-browser` via `verify-domains` with Gate 24 zero-drift SHA-256 manifest & `9/9` V18 production caller pinning; paired with **1,684/1,684** security assertions, **25.0M** fuzz trials, **180/180** offline corpus pages, **86** WPT/html5lib/Acid2/layout-snapshot checks (Gate 25), and **25/25** unified verification gates).
- **[`lib/touch/`](../lib/touch/):** `verify_touch_theorems.lean` (**475 public / 504 total** Init-only theorems including 29 private helpers, verified by `make verify-touch` via `verify-domains`).

---

## 3. Zero-Dependency Native Certifying Verifier (`--verify-native` / `alien-verify`)

For fast local iteration or environments without Lean 4 or Python, Alien ships a pure-Alien certifying formal verifier (`build/alien-verify`, [`tools/xa_verify.aln`](../tools/xa_verify.aln)) with **0 Lean, 0 Python, and 0 libc**.

It gives agents sub-second mathematical contract and equivalence checks inside the normal edit-compile loop without external toolchain setup, while keeping a tiny zero-trust proof kernel so solver bugs cannot produce false passes.

```bash
# Via the alien CLI (--verify --native is an alias for --verify-native)
build/alien --verify-native --file app.aln --opt --json
build/alien --verify --native --file app.aln --json

# Standalone verifier (including optimizer equivalence check against original source)
build/alien-verify --file app_opt.aln --equiv-orig app.aln --json --stats
build/alien-verify --self-test
```

### Architecture & Checks

- **Untrusted solver + independent kernel**: An untrusted solver combining **linear integer arithmetic (LIA)**, **congruence closure (CC)**, and **polynomial reasoning** produces proof objects that are independently checked by a small trusted kernel.
- **Full typing, effect & safe stdlib support**:
  - Expands `(type ...)` aliases (capture-avoiding, cycle-detected), verifies polymorphic/effect-polymorphic `(def (name a b !e) ...)` headers and 3-arg `(fn (A ...) R eff)` types, and distinguishes `(pvec T)` from flat `(vec T)`.
  - Models nullable `(? T)` (collapsing `(? (? T))`, flow narrowing, fix61 guards), closed unions `(or T1 T2 ...)`, typed `&rest (xs (list T))`, fixed-arity `(tuple T1 T2 ...)` (`vec-len == N` and safe `vec-ref` VCs), `(values T1 T2 ...)` with typed `bind`/`mv-let`, and typed `lambda` (rejecting `!` unique annotations on `bind`/`lambda`).
  - Fails closed on `future` / `(future T)` / `force` and typed actor handles `(pid M)` (unmodelled concurrency), and emits sound VCs for all 6 safe stdlib helpers (`map-get-or`, `get-or`, `vec-get-or`, `pvec-get-or`, `list-head-or`, `try-parse-lisp`).
- **Properties checked**: Purity, static capabilities, types, `match` exhaustiveness, `requires`/`ensures` contracts, termination (`decreases`), algebraic laws, and optimizer equivalence (`--equiv-orig`).
- **Lightweight traits & constrained generics**: Because `trait`/`impl` dispatch is resolved statically by monomorphization, `alien-verify` verifies each monomorphized concrete instantiation and its resolved `impl` calls directly, with no runtime dictionary or vtable indirection.
- **Fail-closed on unguarded returns and lambda parameters**: The verifier trusts a declared type only where compiled code checks it at runtime, so these checks run on every function, even one with no contracts:
  - A `def` declared `-> (values ...)` gets no runtime return guard (unlike single-value `-> T` or a `lambda` with explicit `-> (values ...)`). Returning an unvalidated value (such as a `vec-get-or` element) in a non-`bool` slot fails with `Unvalidated value cannot be returned in unguarded (values ...) slot` (or `... without runtime return guard` for 1-arg `(values T)`).
  - Unannotated `lambda` parameters get no entry guard, so the verifier treats them as unvalidated (no fix61 range assumed), even when an expected `(fn (A ...) R)` names `A`. A `lambda` without `-> RetType` gets no return guard, failing with `Unvalidated value cannot be returned without runtime return guard`; annotate parameters or add `-> RetType` to verify.
- **CLI requirements**: Requires `--caps none` (or omitted), built-in optimizer laws only (disallows `--opt-laws`), a single `--file` (no `--aln-manifest`), composes cleanly with `--strict-types`, and rejects `--no-typecheck` and `--target aarch64-linux` (fail-closed).
- **`alien --verify-native` vs standalone `alien-verify --file`**:
  - **Pruning of unreferenced library helpers:** Like `alien --verify`, `alien --verify-native` prunes contract-free `def`s inside `(module ...)` bodies unreachable from any contract, law, or top-level form ([`xac-prune-verify-file`](../tools/alien_cli/xa_cli_verify.aln#L1202)).
  - **Preservation of obligated entry definitions:**
    - Inside entry-file modules (not bundled library modules), any `def` that may carry a derived type/refinement obligation is kept: generic headers, signatures or inner `lambda`/`let`/`bind` annotations beyond plain builtins (refined aliases, structs, ADTs, singleton unions, length-indexed `(i64-vec N)` / `(vec T N)`), or references to declared types/constructors/accessors/variants.
    - Modules count as library modules only when the staged bundle ends with the exact entry text ([`xac-prune-obligated-names`](../tools/alien_cli/xa_cli_verify.aln#L979)).
  - **Standalone mode:** `alien-verify --file` checks every typed definition, so contract-free typed recursive list helpers (such as [`lib/ml/shape.aln`](../lib/ml/shape.aln)) are rejected without `(decreases ...)` or an ADT structural parameter, and `car`/`cdr` bodies are outside its model; verify library modules via `alien --verify-native`.
- **Contracts never run their guards**:
  - **Unvalidated arguments in contracts:** `requires`, `ensures`, `decreases`, and `law` predicates are proof obligations, not executed code. Any call, ADT constructor, `make-S`, or `S-with-f` inside a contract passing an unvalidated value (container element, list head, tuple slot, ADT payload) to a runtime-guarded non-`bool` parameter/field (or unvalidated `S-with-f` receiver) fails with `Contract calls f with an unvalidated argument for a runtime-guarded parameter`.
  - **Which fields & parameters are guarded:** Every concrete-typed field (including concrete fields of generic structs/ADTs like `n` in `(struct (G a) (v a) (n i64))`) and every parameter with a concrete outer constructor (`(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)`, `(fn (a) b)`) gets a runtime guard. Only bare type parameters `a`, `any`, `bool`, and their `(? T)` forms are unchecked.
  - **Inlined & opaque calls in contracts:**
    - Inlined callee return guards and struct accessor field re-checks leave their results unvalidated (no fix61 range).
    - Opaque calls (recursive or past inlining depth) contribute neither return-guard ranges nor `ensures`: non-null tests on `(? i64)` assume no fix61 range, `vec-len`/`len`/`vec-ref` reject tuple results, guarded-parameter passes fail closed, and `(values ...)` slots bound by `bind`/`mv-let` stay unvalidated. Integer comparisons, `null` tests, and `bool` branches still verify; only a real body call establishes facts.
- **Record and type patterns**:
  - **Exact semantics:** `alien-verify` and `alien-lean` model `(record ...)` and `(: p T)` natively: key presence and value guards become facts, class tests become kind facts, and `(: n i64)` enforces `[-2^60, 2^60-1]` (`aIsFix61` in Lean) so BigInts never match `i64`. Defaults evaluate only when a key is absent after all arm structural tests, trapping defaults propagate errors instead of falling through, fall-through raises `Match failure`, and binding forms desugar to `let`/`if`/`match`.
  - **Fail-closed cases & fixtures:**
    - Class tests for `fn`, `slice`, `pid`, and `future` report `Unmodelled type pattern <T>`. `alien-verify` rejects record-sensitive patterns over unions holding a structural record, defaults in untyped functions or naming arm binders, and closed/unknown-key patterns over open records.
    - `alien-lean` extracts those via the untyped if-chain (no typed companion) and rejects record-alias and refined-alias type patterns. `bench/verify/t18a_neg_*.lean` test expected kernel rejections (missing required key, `i64` arm accepting `2^60`, trapping default fall-through).
- **Trap-preserving optimizer equivalence (`--equiv-orig`)**:
  - **Runtime-check event matching:**
    - Equal returning values are insufficient because inputs passing entry guards can still trap (unvalidated container/tuple/ADT elements in arithmetic/comparisons/guards, boxed accessor field re-checks on concrete/`(? T)`/`(tuple ...)` fields, ADT `match` arity checks, or calls).
    - The verifier logs each check as an event and re-runs both bodies in check mode in both directions; every check in one body must match a provably equal check in the other (or follow from integer + proved fix61 range), rejecting unsound folds like `(- (+ e 1) e)` -> `1` on a `vec-get-or` element or dropping a dead `(G-n g)` read.
  - **Exact read-backs, closures & `(values ...)`:**
    - Shared `requires` run as contracts and never justify body checks. Exact read-backs from a constructor built on the same path with a validated `i64` (`match` binder or accessor directly on `make-S`) cannot trap and neither need nor satisfy another term's trap check (`requires` equalities do not qualify).
    - Returned closures are compared body-against-body under their return guards, guarded `(values ...)` re-checks count as events (both explicit `(values ...)` and forwarded calls), and rewritten `match` with `:when` guards fails closed.

---

## 4. Proof-Carrying Parallel E-Graph Optimizer (`--opt` / `alien-opt`)

`build/alien-opt` ([`tools/xa_opt.aln`](../tools/xa_opt.aln)) is an optional HAMT-accelerated equality-saturation AST optimizer written in 100% pure Alien. It uses `!map`, `with-arena`, and **4-chunk [`pmap-vec`](api-reference.md#zero-capability-pure-concurrency) per-defun parallelism** (`1.88x–2.39x` faster).

Unlike conventional optimizing compilers where miscompilations can silently break tested code, `alien-opt` applies formally proved rewrite rules and can emit a Lean 4 certificate proving the optimized AST equals the input.

```bash
# Optimize and emit a kernel-checkable Lean 4 certificate
build/alien-opt --file app.aln --out app_opt.aln --emit-lean-proof /tmp/opt_cert.lean --stats

# Inspect built-in certified laws
build/alien-opt --list-builtin-laws
build/alien-opt --list-builtin-law-definitions

# Optimize inline during compilation (or verification)
build/alien --file app.aln --opt --opt-stats --bin build/app
```

### Certified Built-in Rewrites & Safety Guarantees

- **53 formally certified `eq`-safe built-in laws**: Verified live against [`alien_opt_rules.lean`](../bench/verify/alien_opt_rules.lean) via [`opt_law_obligations.aln`](../bench/verify/opt_law_obligations.aln) (`53/53` kernel-checked).
- **Typing & safe stdlib handling**:
  - Preserves `(type ...)` aliases, polymorphic/effect-polymorphic `(def (name a b !e) ...)` headers, typed `lambda`/`bind`/`mv-let` annotations, nullable `(? T)`, closed unions `(or T1 T2 ...)` (without dropping or reordering union guards), typed actor handles `(pid M)`, typed `&rest (xs (list T))`, fixed-arity `(tuple ...)`, `(future T)`, `(values ...)`, `(pvec T)`, `(!vec T)`, `(!map K V)`, and 3-arg `(fn (A ...) R eff)` types.
  - Classifies all 6 safe stdlib helpers (`map-get-or`, `get-or`, `vec-get-or`, `pvec-get-or`, `list-head-or`, `try-parse-lisp`) as **pure non-total** so they are never dropped or reordered across traps while staying eligible for sound pure rewrites.
- **Optimization passes**: Greedy-trap escape, `fx*` strength reduction, dead-branch elimination, and stream fusion.
- **Inter-procedural side-effect guards**: Prevents hoisting, reordering, or eliminating effectful expressions.
- **Macro-calling functions untouched**: Because `alien-opt` operates on pre-expansion source, any `def`/`def-` that calls macros is left untouched.
- **Zero `f64` rewrites**: All arithmetic laws require proven fixnum/integer operands, and the constant folder only folds integers. `0.0` and `-0.0` are kept distinct, and float literals are printed back verbatim as literals.
- **Live Lean 4 certificates (`--emit-lean-proof`)**: Emits an [`AlienOptCert`](../tools/opt/xa_opt_lean.aln#L980) Lean 4 proof artifact checkable by the Lean 4 kernel (automatically invoked and checked during `alien --verify --opt`).

### Custom Agent Laws (`--opt-laws` / `--laws`)

```bash
build/alien-opt --file app.aln --laws custom_laws.aln --out app_opt.aln --stats
build/alien --file app.aln --opt --opt-laws custom_laws.aln --opt-stats --bin build/app
```

- **Trusted, NOT proven**: Custom `(law ...)` / `(bidi-law ...)` rules supplied by an agent are **not** formally proved.
- **Refutation filter**: A randomized integer differential check rejects refutable custom laws before applying them.
- **Explicit accounting & warning**: Any rewrite using a custom law is reported in `--stats` as **`unverified_custom=N`** (never as `verified`), and a warning is printed to `stderr`.
- **Disallowed in verification modes**: Both `alien --verify --opt` and `alien --verify-native --opt` reject `--opt-laws`.

---

## 5. Static Effect & Capability System (`!caps` / `!dyn`)

Alien is **strictly immutable** (zero mutable globals and zero heap write barriers) and **pure by default**.

### Effect Annotations

Every `def` or `def-` with zero effect annotations is pure. Side effects require explicit, transitive capability tags:

- **`!io`:**
  - **`--caps` Name:** `io`
  - **Grants:** Standard output / I/O ([`print`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15), etc.)
- **`!fs-ro`:**
  - **`--caps` Name:** `fs-ro`
  - **Grants:** Read-only filesystem access & OS CSPRNG ([`read-file`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15), [`mmap-file`](api-reference.md#os-filesystem--process-syscalls), [`sys-stat`](api-reference.md#os-filesystem--process-syscalls), [`sys-readdir`](api-reference.md#os-filesystem--process-syscalls), [`sys-random-bytes`](api-reference.md#os-filesystem--process-syscalls), read-only `fd-*` / `fd-mmap-*` / `uring-*`)
- **`!fs`:**
  - **`--caps` Name:** `fs` (or `fs-rw`)
  - **Grants:** Read/write filesystem access ([`write-file`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15), [`bytes-write-file`](api-reference.md#5-byte-scanners--immutable-binary-operations), [`sys-mkdir`](api-reference.md#os-filesystem--process-syscalls), [`sys-rename`](api-reference.md#os-filesystem--process-syscalls), [`sys-unlink`](api-reference.md#os-filesystem--process-syscalls), writable `fd-*` / `uring-*`)
- **`!net`:**
  - **`--caps` Name:** `net`
  - **Grants:** Network / TCP actor transport, `AF_UNIX` sockets, and POSIX SHM rings ([`node-listen`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`node-connect`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`unix-*`](api-reference.md#generation-pinned-af_unix-domain-sockets-8), `shm-ring-*`)
- **`!exec`:**
  - **`--caps` Name:** `exec`
  - **Grants:** External process execution ([`sys-exec`](api-reference.md#os-filesystem--process-syscalls), `proc-*`)
- **`!actors`:**
  - **`--caps` Name:** `actors`
  - **Grants:** Actor concurrency ([`spawn`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`pmap`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`send`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`recv`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`recv-timeout`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`recv-match`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`monitor`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`self`](api-reference.md#os-thread-actors--distributed-tcp-nodes))
- **`!jit`:**
  - **`--caps` Name:** `jit`
  - **Grants:** In-process JIT & sandboxes ([`xa-jit-call`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4), [`xa-jit-sandbox*`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4))
- **`!try`:**
  - **`--caps` Name:** `try`
  - **Grants:** Error trapping ([`xa-try`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15)); **independent of `jit`**
- **`!ffi`:**
  - **`--caps` Name:** `ffi`
  - **Grants:** Foreign C-ABI calls (`extern-c`) and foreign memory builtins (`ffi-*`); requires `--out-obj` and is unconditionally rejected inside sandboxes
- **`!dyn`:**
  - **`--caps` Name:** *(annotation only)*
  - **Grants:** Required only for dynamic effectful closures/indirect calls not statically bounded by an effect-annotated or effect-polymorphic `(fn (A ...) R eff)` type

### Effect-Annotated & Effect-Polymorphic Function Types (Static Capabilities Without `!dyn`)

Higher-order functions do not need `!dyn` to accept effectful callbacks safely:

- **Guaranteed pure callbacks**: `(fn (A ...) R ())` or `(fn (A ...) R !pure)` statically rejects any effectful function or closure argument.
- **Concrete capability bounds**: `(fn (A ...) R !io)` or `(fn (A ...) R (!io !fs))` permits pure callbacks or callbacks whose effects are a subset of the declared capabilities, while requiring the caller to hold those capabilities.
- **Effect polymorphism**:
  - Declaring `!e` in `(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e ...)` propagates `f`'s exact capabilities to each call site statically.
  - Pure callers instantiate `!e = ()` (passing `--caps none`); effectful callers check `f`'s capabilities against their declared caps and `--caps` ceiling, including across `.xao` units via `XIF1`.
- **Gradual interop**: 2-argument `(fn (A ...) R)` signatures keep gradual effect handling.
- **Lightweight traits add no new capability surface**:
  - Static monomorphization resolves `trait`/`impl` dispatch into direct calls, so ordinary `!caps` and `--caps` rules govern `impl` methods and constrained generics (including headers mixing trait bounds with effect variables like `(def (max-of (a Ord) (b Show) !e) ...)`).
  - Explicit `(dyn Trait)` calls are charged the called method's effects at the `dyn` type's effect arguments, and effectful packs publish the module's `EFF_ESCAPE` flag; pure instantiations continue to pass `--caps none`.

### Static & Cross-Module Enforcement

- **Intra-module & cross-`.xao2` soundness**: Enforced statically within single files and across `.xao2` module boundaries via `CAP_EXPORT`, `CAP_CHECKED`, `EFF_ESCAPE`, and `PURE_IND_CALL`. For example, a pure function in module A calling an `!io` function in module B fails at link time with `Capability error ... requires !io`.
- **Pure-worker concurrency gates**: [`pmap`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`pmap-vec`](api-reference.md#zero-capability-pure-concurrency), [`pfold`](api-reference.md#zero-capability-pure-concurrency), [`par-let`](api-reference.md#zero-capability-pure-concurrency), and [`future`](api-reference.md#zero-capability-pure-concurrency) statically require pure worker functions.
- **Module capability ceiling**: Pass `--caps none|all|<comma list>` to `alien` (valid names: `io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`, `jit`, `try`, `ffi`; unknown names are a compile error).

### Effect Erasure & the `!dyn` Trust Boundary

A call through a handler read out of an effect-carrying value, such as `(funcall (Router-h r) x)` on `r` typed `(Router !pure)`, needs no `!dyn`: the checker charges the effect the type names. Because effect arguments are erased at runtime, the checker ensures every effect claim is backed by a checked value:

- **No value of unknown type reaches a claim**:
  - `any`, untyped binders, bare `list`/`vec`/`map`/`fn`, unknown collection elements (including `apply` spread lists, `pfold` collections/init values, joins, and type variables meeting unknown values) are refused wherever a type makes a definite effect claim.
  - Definite claims include effect arguments (`(Router !pure)`), strict `(fn ... !pure)`, user `struct`/`data` with claiming fields, and type parameters instantiated with such types; struct predicates never narrow unknown values into them.
- **Heterogeneous list literals owe their elements' obligations**:
  - A literal like `(list 1 pure-g)` records element types owing a negative effect obligation (`("h" "list" nil obl)` across nesting, `append`, joins, `cons`/`reverse`, `let`, and type variables).
  - `car`, `cdr`, `cadr`, `cddr`, `nth`, `elt`, list `match` patterns, `pmap`/`pfold`, and untyped `apply` callees refuse to type its elements as `any`, and it never passes as bare `list` or `any`.
  - Declaring a closed-union element type (`((xs (list (or i64 (fn ((fn (i64) i64 !pure)) i64)))) (list 1 pure-g))`) checks each element and keeps the claim.
- **`apply` binds what it passes**:
  - `apply` checks every positional argument and every element of its spread list against the target parameter, binding generic type variables to argument types (`(apply id (list r))` preserves `r`'s type) or to `any` on unknown/mismatched arguments so none stay open to claim `(Router !pure)`.
- **Generic bodies are re-checked per claiming instantiation**:
  - When a direct call, `funcall`/`apply` of a generic reference, or `let`-polymorphic alias binds a returning type parameter to a claiming type, the body is re-checked with that parameter treated as claiming (blocking `(def (sneak A) ((x A) (y any)) -> A y)`).
  - Generics without a declared return type treat parameters mentioned in their inferred return type (or all parameters if unknown) as returning, and nested `let`-polymorphic lambdas re-record each use with its own variables.
  - Separately compiled `.xao` generics have no body to re-check and fail closed (`generic <name> is defined in a separately compiled unit ...`); build those units together or keep the parameter in argument positions only.
- **Function joins only take arguments both branches accept**:
  - The joined type of `(if c f1 f2)` meets the parameter types of `f1` and `f2` (`(pair A B)` meets `(list E)` only when `A` fits `E` and `B` fits `(list E)`).
  - When no argument suits both, the gradual join falls back to bare `fn` (checked by callees' runtime guards) and `--strict-types` rejects the join.
- **The pure higher-order exemption trusts no contract**:
  - In a module with escaping effectful closures, a function whose untracked dynamic calls target only its own parameters avoids `!dyn` only when every argument is a pure, indirection-free function whose parameters make no effect claim.
  - An argument typed `(r (Router !pure))` (or a lambda inferred as one) is pure only under a contract the dynamic call cannot check, so the callee requires `!dyn`.
- **`!dyn` is the trust boundary**:
  - A `!dyn` function's dynamic calls are not checked against parameter effect contracts, so `(def call-any ((h any) (r any)) -> i64 !dyn (funcall h r 1))` can pass `(Router !io)` as `any` to a pure helper expecting `(Router !pure)`.
  - No forged static type exists and the effect is attributable to the `!dyn` function; audit `!dyn` code as effectful.

### Runtime Capability Bitmask & Stack Red-Zone Guards

- **Runtime capability bitmask**: Enforced via the per-thread context slot **`TC+496`** (`gs:` base on x86-64, `x28` on AArch64).
- **Stack red-zone guards**: Enforced via limit checks against **`TC+504`** backed by **`PROT_NONE`** guard pages:
  - **Main thread**: Limit derived from `RLIMIT_STACK`, capped at **1 GiB**.
  - **Actor & worker-pool threads**: Fixed **2 MiB** stack limit.
  - Exceeding the limit raises a clean **`LispError: Stack overflow`** with a backtrace and **exit code `1`** instead of crashing with `SIGSEGV`.

---

## 6. Hardened W^X Sandboxing (Tier 1 & Tier 2)

Alien provides two layered sandboxes for executing untrusted or agent-generated Alien ASTs safely.

```bash
# Tier 1 in-process sandbox via CLI
build/alien --jit-aln untrusted.aln --sandbox --max-bytes 4194304 --max-steps 1000000 --run entry

# Tier 2 OS-isolated seccomp-bpf sandbox via CLI
build/alien --jit-aln untrusted.aln --safe-jit --timeout-ms 5000 --run entry
```

```lisp
;; Tier 1 in-process sandbox from Alien code (returns #(ok value) or #(err msg))
(xa-jit-sandbox forms "entry" args "none" 1048576 100000)
(xa-jit-sandbox-stats forms "entry" args "none" 1048576 100000)

;; Tier 2 OS-isolated subprocess sandbox (optional wall-clock timeout-ms)
(xa-jit-sandbox-isolated forms "entry" args "none" 1048576 100000 5000)
```

### Tier 1: Hardened In-Process Sandbox (`xa-jit-sandbox` / `xa-jit-sandbox-stats` / `--sandbox`)

- **Strict W^X**: JIT code pages are never simultaneously writable and executable.
- **Hard fuel metering (`max-steps`)**:
  - Enforces a strict execution step budget (CLI default `1,000,000`), including **BigInt**, **SHA-256**, and **[`map-keys`](api-reference.md#persistent-32-way-hamt-maps-map)** (**4 fuel units per key** upfront for HAMT traversal plus the sandbox's own fuel-metered, stack-guarded [`xa-std-sort-keys`](../src/xa_stdlib.aln#L1552)).
  - Every O(n) runtime walk is metered proportionally: map-key hashing (strings, slices, BigInts, maps, shared vector DAGs), structural `equal` on maps/packed vectors, and BigInt comparisons.
- **Cumulative memory limit (`max-bytes`)**: Bounds cumulative allocations across **nursery + oldgen + `with-arena`** (CLI defaults: `4,194,304` bytes for `--sandbox`/`--safe-jit`, `1,048,576` bytes for `--eval-fast`). Permanent symbols are charged string size plus their 32-byte table node.
- **Isolated sandbox stack**: Runs on a dedicated **16 MiB `mmap`** stack.
- **Pre- and post-macro AST/expansion budgets**: Caps input and expanded ASTs at **`<= 10,000` pre-expansion**, **`<= 20,000` post-expansion**, and **`<= 64` `or`-branches**.
- **Uniqueness entry guard**: Rejects affine unique (`!`) parameters on host-callable JIT/sandbox entry functions.
- **Host closures keep the sandbox's capabilities**:
  - A host closure (or first-class builtin like `print`) called inside a sandbox executes under the sandbox's runtime capability mask (`TC+496`).
  - Any ungranted capability raises `Capability violation` (`print`/`print-err` like other `!io` builtins, and `ffi-*` always since no sandbox holds `ffi`).
- **No escape primitives & `!try` nesting boundaries**:
  - [`xa-try`](api-reference.md#higher-order-call-parsing-formatting-error-trapping--io-15) is **nestable outside sandboxes** (active mode `TC+320 == 3` saves/restores the unwind frame) and **strictly forbidden inside [`xa-jit-sandbox`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4)** (`"xa-try is not available inside a sandbox"`).
  - [`xa-jit-call`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4), [`xa-jit-sandbox`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4), and [`xa-jit-sandbox-isolated`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4) remain non-nestable inside both sandboxes and `xa-try` (a sandbox can never be granted the `jit` capability).
- **Macro expansion sandbox**: Compile-time `defmacro` expansion runs natively inside `xa-jit-sandbox` with `--caps none` (depth 256, 200,000 expansions, `5e7` base steps + bounded call-site bonus, `2e8`–`1e9` compilation step pool, 64 MiB batch allocation; see [Language Guide](language-guide.md)).

### Tier 2: OS-Isolated Subprocess Sandbox (`xa-jit-sandbox-isolated` / `--safe-jit`)

For high-risk untrusted code, Tier 2 wraps Tier 1 execution inside an OS-isolated child process:

- **Linux `fork` + `RLIMIT_*`**: Isolates address space and kernel resource limits from the host process.
- **Strict 35-instruction `seccomp-bpf` filter**: Installed before running guest code and verified by the **Live `seccomp-bpf` Bytecode Parity Gate** against **[Lean 4 Invariant 9](../bench/verify/alien_security_invariants.lean#L3221)** (`make verify`).
- **Wall-clock deadline (`timeout-ms`)**: Hard wall-clock timeout (CLI `--timeout-ms`, default `5000` ms) with `--caps none`.
- **`--no-typecheck` compatibility**: `--jit-aln --safe-jit --no-typecheck` propagates `--no-typecheck` to the Tier 2 `fork` + `RLIMIT_*` + `seccomp-bpf` worker to skip offline static typechecking without weakening any isolation boundary or runtime guard.

---

## 7. Authenticated Loopback TCP Actor Transport (`node-listen` / `node-connect`)

Alien's distributed actor primitives ([`node-listen`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`node-connect`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`make-pid`](api-reference.md#os-thread-actors--distributed-tcp-nodes), [`send`](api-reference.md#os-thread-actors--distributed-tcp-nodes)) authenticate every TCP connection before parsing any frame or allocating message memory.

### Loopback-Only Default & Mandatory Cookie

- **Bind address**: `node-listen` binds **`127.0.0.1` only** by default. Listening on any other IPv4 interface requires explicit opt-in via environment variable **`ALIEN_NODE_BIND=<dotted-quad>`** (e.g. `0.0.0.0`; an invalid dotted-quad raises a `LispError`).
- **Mandatory shared secret (`ALIEN_NODE_COOKIE`)**: Both `node-listen` and `node-connect` require `ALIEN_NODE_COOKIE` (a random secret of **16..256 bytes**). If missing or outside `16..256` bytes, both raise `LispError: node-listen/node-connect require env ALIEN_NODE_COOKIE ...`.
- **The cookie never crosses the wire.**
- **Reserved node ids and node `0` on the wire**:
  - A pid minted before `node-listen` carries node `0`; remote frames substitute the sending node's id so replies route back (a node-0 pid from a sender without a node id decodes as unroutable node `4294967295`, never as a local actor).
  - On stock and `--acr` runtimes alike, node `0` stays a local alias after `node-listen`, and `node-listen`/`node-connect` reject reserved ids `0` and `4294967295` (`use 1..4294967294`; see [ACR](ACR.md#bounded-dirty-io-pool--dedicated-epoll-reactor)).

```bash
export ALIEN_NODE_COOKIE="$(head -c 24 /dev/urandom | od -An -tx1 | tr -d ' \n')"
```

### Mutual HMAC-SHA256 Challenge-Response Protocol

SHA-256 and HMAC-SHA256 are implemented directly in runtime IR, verified against FIPS 180-4 and RFC 4231 test vectors (and exposed as pure builtins [`sha256`](api-reference.md#6-cryptography-13) / [`hmac-sha256`](api-reference.md#6-cryptography-13)). Every TCP connection executes:

1. **Listener -> Connector**: `"ALNODE02" | Ns`, where `Ns` is 32 random bytes from `getrandom`.
2. **Connector -> Listener**: `Nc | HMAC(cookie, "ALNODE-C" | Ns | Nc)` (`Nc` = 32 random bytes).
3. **Listener check**: Verifies the client MAC in **constant time** (`ct_eq`). Only on success does it reply with `HMAC(cookie, "ALNODE-S" | Nc | Ns)`.
4. **Connector check**: Verifies the server MAC in **constant time** **before sending anything else**.

- **Zero pre-auth parsing/allocation**: No wire frame is parsed and no message memory is allocated before the listener's MAC check succeeds.
- **Handshake timeout**: Every handshake read is bounded by a **5 s** `SO_RCVTIMEO` on both sides.

### Connection Budgets, Flood Eviction & Memory Back-Pressure

- **Pre-auth handshake slots:**
  - **Value:** **32**
  - **Enforcement & Behavior:** Under >32 concurrent unauthenticated handshakes, evicts one pre-auth slot round-robin (**never** evicts an authenticated peer). Under flood, ~7.5% of legitimate connects may be evicted; `node-connect` raises a `LispError` naming the cause and callers should retry.
- **Authenticated connections:**
  - **Value:** **128**
  - **Enforcement & Behavior:** Refuses before greeting when possible, otherwise returns a short rejection after client MAC; connector reports `listener at capacity`.
- **Per-connection pending queue cap:**
  - **Value:** **16 MiB**
  - **Enforcement & Behavior:** Counts bytes of TCP-delivered messages queued in mailboxes (each small message costs its 4 KiB node size). A connection with nothing outstanding always receives its next frame.
- **Process-wide pending queue cap:**
  - **Value:** **256 MiB** (+ **32 MiB** exemption pool = **288 MiB** hard total)
  - **Enforcement & Behavior:** Admits quiet peers holding `<= 256 KiB`, bounding both live and orphaned (closed) connections (2,000–6,000 queueing connections plateau at `~288 MiB` RSS).
- **Flow-control polling & stall disconnect:**
  - **Value:** **`1..50 ms`** backoff / **`30 s`** stall
  - **Enforcement & Behavior:** Once capped, the connection reader stops reading its socket (applying TCP flow control) and polls with backoff `1 ms -> 50 ms` (which also detects dead peers). If target actors consume nothing for **30 s**, the peer is disconnected. Local `send` stays unbounded.
- **Wire decoding & quotas:**
  - **Value:** **61-bit fixnum** / **8 MiB** symbols / **256** depth / **16 MiB** frame
  - **Enforcement & Behavior:** Rejects int tags outside 61-bit fixnum range as malformed; enforces `SO_RCVTIMEO`, AST depth `<= 256`, frames `<= 16 MiB`, and an **8 MiB** remote-symbol interning quota. Packed `f32`/`i32`/`u8-vec` use wire tags `16..18`; futures and closures are rejected on remote TCP messages on every backend.

### Post-Handshake Security & Remote Code Shipping

Before copying the distributed JIT pattern in [`examples/remote_jit_tcp.aln`](../examples/remote_jit_tcp.aln), observe four hard security rules:

1. **No post-handshake encryption or MAC**: Frames *after* the initial challenge-response are **neither encrypted nor MACed**, so an on-path network attacker can read or hijack the stream. Keep TCP actors on **loopback (`127.0.0.1`)** or wrap cross-host traffic in **SSH or WireGuard**.
2. **No port channel binding**: On multi-user hosts, a local user who pre-squats a predictable port could relay an authenticated conversation. Random ports from `/dev/urandom` reduce pre-squatting risk; loopback/tunnel isolation is the real defense.
3. **Never feed remote code to [`xa-jit-call`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4)**:
   - Even an authenticated peer's code is untrusted: run remote ASTs inside **[`(xa-jit-sandbox ...)`](api-reference.md#9-live-wx-jit--hardened-sandboxes-4)** with capabilities **`"none"`** and strict `max-bytes` / `max-steps` limits.
   - **Never grant `"net"`** to sandboxed remote code (otherwise [`node-connect`](api-reference.md#os-thread-actors--distributed-tcp-nodes) turns the host into an HMAC oracle for any dialed peer).
4. **Validate message shapes before execution**: Always validate incoming message structure, AST node count, nesting depth, and string lengths before dispatching (see [`valid-req-fields-p`](../examples/remote_jit_tcp.aln#L100) in [`examples/remote_jit_tcp.aln`](../examples/remote_jit_tcp.aln)), dropping malformed messages instead of crashing.
