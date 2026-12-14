# Wave-T18 Design: Structural and Exhaustive Matching, Effect-Polymorphic Traits with `dyn` Existentials, and Zero-Cost Borrows

Status: **SHIPPED**. Every pillar of this design and the Wave-T18 follow-ups are merged on `main`, and Wave-T19
has ported the codebase to them (Section 13 records each porting outcome). The design text is v3, closing every
Round-1 and Round-2 review finding (Section 16 maps each one).

- **T18A:**
  - **Commit on `main`:** `e38088135`, T9C follow-up `dac8797f8`
  - **Scope:** Pillar A: record and type patterns, typed exhaustive `match`, `if-some` / `when-some` / `if-match` / `when-match`
- **T18B:**
  - **Commit on `main`:** `0b7ba1365`
  - **Scope:** Pillar B: effect-polymorphic traits and object-safe `(dyn Trait)` existentials built with `pack-dyn`
- **T18C:**
  - **Commit on `main`:** `9c5b29928`
  - **Scope:** Pillar C: read-only `(&T)` borrows with `XAO8`, branch-merge FBIP, heterogeneous-list negative-claim closure
- **T18D:**
  - **Commit on `main`:** `6046ba522`
  - **Scope:** container-element refinements, inline `lambda` / `defun` refinements, cross-unit XIF1 predicates
- **T18E:**
  - **Commit on `main`:** `031d5590b`
  - **Scope:** cross-unit parameterized impls and trait defaults, `alien-eval` T12 / T15 parity
- **T18F1:**
  - **Commit on `main`:** `2efdda55b`
  - **Scope:** x86-64 SSE SIB `movsd` / `movss`, plain-vector loop proofs, untyped `def-` record-kind inference
- **T18F2:**
  - **Commit on `main`:** `9a1899d2a`
  - **Scope:** unordered `map-fold`, single-pass HAMT `equal`, `--acr` macro-cache fix
- **T19 Track 1:**
  - **Commit on `main`:** `e8bc9f371`
  - **Scope:** record patterns, `:opt` defaults and `if-some` / `when-some` in the ACR, ML-serving and example sources
- **T19 Track 2:**
  - **Commit on `main`:** `6f128fd07`
  - **Scope:** read-only borrows and branch-merge FBIP joins across `lib/`
- **T19 Track 3:**
  - **Commit on `main`:** this revision
  - **Scope:** effect-trait and `dyn` showcases in `examples/`, the remaining Section 13 outcomes

Implementation notes: the five new compiler modules landed as `src/xa_comp_mpat.aln` (planned as `xa_comp_mac_pat`),
`src/xa_comp_mty.aln` (`xa_comp_match_ty`), `src/xa_comp_tref.aln` (`xa_comp_traits_eff`), `src/xa_comp_trdyn.aln`
(`xa_comp_traits_dyn`) and `src/xa_comp_borrow.aln`, with the Pillar B tool shards suffixed `_t18b`. The Pillar C2
prerequisite walk of `18db3f48c` (`xa-air-l-uniq-walk`) is on `main` through `bc87b4c2d`. Pillar A binder types reach
the checker through one more marker spec, `(__xa_msrc sdx ...)` (a static descriptor per `or` alternative), plus
`(__xa_mdflt m k priors)` around each default, `(__xa_many)` around compiler probe reads and `(__xa_mchk sdx)` checking
each type pattern at its own position (nested and wildcard ones included); the ADT matrix counts a nested record or
type pattern as refutable.

Design baseline: the ground truth of Section 1 was verified against `main` at `5b491e922` (168 `COMPILER_MODULES`:
148 core + 20 ACR) and re-checked on `main` at `bce5cd48b`, the base of v3 (since `0d59b2b88`, the v2 base, four cited
files changed: `src/xa_comp_mod_macro.aln`, `src/xa_comp_traits_mono.aln`, `src/xa_be_x64_api.aln`,
`tools/eval/xa_eval_modules.aln`; every function this design names in them still exists, and their counts below are
updated): the commits since `5b491e922` add three compiler modules (`src/xa_be_a64_peep.aln`,
`src/xa_air_opt_loop_vec.aln`, `src/xa_air_opt_sroa.aln`, so the base count is 171 = 151 core + 20 ACR) and the
shared `T9C_MODULES` trait-body audit used by `alien-verify` and `alien-lean` (`tools/t9c/xa_t9c_types.aln`,
`tools/t9c/xa_t9c_audit.aln`). Among the files this design cites they change only line counts, every function and
file it names exists at `bce5cd48b`, and every line count and headroom figure below is taken at `bce5cd48b`. No cited
function changed meaning, and every trait diagnostic quoted in Section 1.4 is unchanged. At that base one in-review
branch was a declared prerequisite of Pillar C2: `perf/air-fbip-if-join-unique-r16` at `18db3f48c` (parent
`9247f4b86`), cited as such wherever it is used.
Scope: Pillar A (record and type patterns in `match`, type-directed exhaustiveness, typed `if-some` / `if-match`),
Pillar B (effect-polymorphic traits and object-safe `(dyn Trait)` existentials), Pillar C (read-only borrows
`(&T)`, the branch-merge FBIP fix, and the heterogeneous-list negative-claim closure), plus the Stage-0 module plan,
the per-tool parity plan, the test plan and the Wave-T19 porting targets.

Every rule below was written against the code on that commit. Section 1 records the facts the design depends on,
each verified by reading the code or by a live `build/alien*` run on the base build. Code sites are named by
function; line numbers are given only where they help a reviewer find a site and may drift.

## Table of Contents

- [0. Decision Summary](#0-decision-summary)
- [1. Ground Truth: What Exists Today](#1-ground-truth-what-exists-today)
- [2. Pillar A: Structural Record Patterns, Type Patterns and Exhaustive Matching](#2-pillar-a-structural-record-patterns-type-patterns-and-exhaustive-matching)
- [3. Pillar B1: Effect-Polymorphic Traits](#3-pillar-b1-effect-polymorphic-traits)
- [4. Pillar B2: Object-Safe `dyn` Existentials](#4-pillar-b2-object-safe-dyn-existentials)
- [5. Pillar C1: Lexical Read-Only Borrows](#5-pillar-c1-lexical-read-only-borrows)
- [6. Pillar C2: Branch-Merge FBIP](#6-pillar-c2-branch-merge-fbip)
- [7. Pillar C3: Heterogeneous List Negative-Claim Closure](#7-pillar-c3-heterogeneous-list-negative-claim-closure)
- [8. Pipeline Placement](#8-pipeline-placement)
- [9. XIF1 and XAO Separate Compilation](#9-xif1-and-xao-separate-compilation)
- [10. Toolchain Parity (15 Native Tools and Stage-0)](#10-toolchain-parity-15-native-tools-and-stage-0)
- [11. Stage-0 Module Plan and Wave R0 Headroom](#11-stage-0-module-plan-and-wave-r0-headroom)
- [12. Test and Verification Matrix](#12-test-and-verification-matrix)
- [13. Wave-T19 Porting Targets](#13-wave-t19-porting-targets)
- [14. Documentation Updates](#14-documentation-updates)
- [15. Non-Goals, Risks and Rejected Alternatives](#15-non-goals-risks-and-rejected-alternatives)
- [16. Review Findings Map](#16-review-findings-map)

## 0. Decision Summary

- **A1:**
  - **Question:** Record pattern
  - **Decision:** `(record fpat ... [&open])` in any pattern position. `fpat` is `(:k p)` (key present, value matches `p`), `(:k)` (pun for `(:k k)`; `:t` / `:nil` cannot be punned), `(:k :opt p)` (present: `p` matches the value; absent: `p` matches `nil`) or `(:k :opt x dflt)` (`x` a binder or `_`; absent: `x` gets `dflt`). Two phases per arm: every structural test of every record in the arm runs before any default, and each default runs at most once, only when its key is absent. Closed by default.
- **A2:**
  - **Question:** Type pattern
  - **Decision:** `(: p T)`: the runtime test of `T` (built from the raw type by `xa-mpat-type-test`, strict for `bool` everywhere) followed by `p` against the narrowed value. `:` cannot name a struct today; the wave also rejects `:` and `record` as ADT variant names. The two new heads are decided before struct and variant lookup; the existing heads keep today's order (they beat struct names, while a same-named variant still wins inside an ADT match).
- **A3:**
  - **Question:** `nil` arms in ADT matches
  - **Decision:** Allowed in a typed match (A4), so `(? Sh)` is matched without an `if (null v)` wrapper.
- **A4:**
  - **Question:** Which matches change
  - **Decision:** Only **typed matches**: a `match` with at least one top-level `(: ...)` or `(record ...)` arm, a `nil` arm beside variant arms, or variant arms of two data types. A typed match falls through to `(__xa_b_error "Match failure")` and gets type-directed exhaustiveness and unreachable-arm checks from the generic checker. Every other `match` expands byte-for-byte as today.
- **A5:**
  - **Question:** Overlapping runtime tags
  - **Decision:** Atoms `(member, class)` over disjoint value classes (`FIX` = the 61-bit `i64` guard range, `BIG`, `F64`, `STR`, `SYM:<s>`, `SYM`, `T`, `NIL`, `PAIR`, `S:*`, `D:*`, `PVEC`, `DYN:*`, `VEC`, `R:*`, `MAP`, packed kinds, `ANY`, ...), with an explicit **predicate inclusion** table: `vecp` passes `VEC`, every struct, ADT, `pvec` and `dyn`; `mapp` passes `MAP` and every record; `symbolp` passes `SYM`, every singleton and `T`; a record predicate passes every record it is not provably disjoint from.
- **A6:**
  - **Question:** Soundness of a class test
  - **Decision:** A type pattern is **admissible** when every residual atom whose values may pass its predicate is a subtype of `T`, or `T` is **exact** (recursively: scalars, strict `bool`, monomorphic claim-free structs and ADTs, records whose fields are all exact, unions of exact types). Inexact types (parameterized nominals, `(vec E)`, refined aliases, row-variable records, every claim-carrying type, `dyn`) are never admissible against `ANY`. `(: v (vec i64))` against `(or Pt (vec i64))` is rejected unless a `Pt` arm comes first.
- **A7:**
  - **Question:** Narrowing binders
  - **Decision:** Pattern binders carry their narrowed type through new specs of the existing 4-slot `__xa_uniq` marker (`__xa_mexh`, `__xa_mty`, `__xa_mfld`, `__xa_nn`), typed by the generic checker and by Pass B's local inferencer, dispatched before `xa-gtyp-mfld-spec` so they never collide with ADT field markers. Variant arms of a typed match read fields from a gensym narrowed to their data type. The user's own scrutinee variable is not narrowed.
- **A8:**
  - **Question:** Optional binders
  - **Decision:** `lib/macros.aln` `if-let` / `when-let` (opt-in, truthiness tests) are untouched. New compiler builtins `if-some` / `when-some` (non-`nil` test, Clojure's spelling) and `if-match` / `when-match` (one pattern) narrow statically. None of the four names occurs in any `.aln` file today.
- **B1:**
  - **Question:** Trait effect parameters
  - **Decision:** `(trait (Store s !e) ...)`: effect parameters are partitioned out of the header with the `def` header classifier. Method effect clauses may name only declared effect parameters, capabilities or `!pure`; an undeclared `!e` is now an error (today it is silently accepted when no impl uses it).
- **B2:**
  - **Question:** Concrete impl binding
  - **Decision:** `(impl (Store Mem) ...)` binds every effect parameter to `!pure`; `(impl (Store FileStore !io) ...)` and `(impl (Store Db (!io !fs)) ...)` bind positionally after the type targets. Each impl method's effect clause must equal the trait method's clause after substitution, compared in normal form (flattened, `!pure` dropped beside capabilities, de-duplicated, sorted): `(!e !io)` under `!e := !pure` is `!io`.
- **B3:**
  - **Question:** Parameterized impl preserving `!e`
  - **Decision:** `(impl (s !e :where (Store s !e)) (Store (Cached s) !e) ...)`: `xa-tr-pimpl-tps` parses effect parameters and the `:where` tail, `xa-tr-pimpl-hps` / `xa-trmp-lower-impl` carry the constraints onto the lowered templates, `xa-trmp-meta2-impl` strips effect arguments before computing patterns. Constraint shorthand `(s Store)` on an effect-parameterized trait is rejected.
- **B4:**
  - **Question:** Coherence
  - **Decision:** Effect arguments never take part in overlap: one impl per target tuple, so the effect set is a function `Eff(Trait, Types)`.
- **B5:**
  - **Question:** Constraints
  - **Decision:** `:where (Store a E)` with concrete `E` is satisfied **by variance**: `Eff` a subset of `E` (covariant), `E` a subset of `Eff` (contravariant), equal (invariant). A header effect variable named in a trait constraint is **determined**: Pass B substitutes `Eff(impl)` for it in each specialization (union over several constraints on one variable), so mono keys stay type-only and every specialization has a concrete effect clause.
- **B6:**
  - **Question:** `dyn` type
  - **Decision:** `(dyn Trait)`, `(dyn (Trait E ...))`, `(dyn (Seq (= (Elem) i64)))`. `dyn` becomes a reserved builtin type name (no `struct`, `data` or `type` of that name exists anywhere). `(dyn Trait)` on an effect-parameterized trait means every effect argument `!pure`; `!dyn` is never a valid effect argument.
- **B7:**
  - **Question:** Object safety
  - **Decision:** One type parameter (`Self`); every method dispatches on `Self` in its first parameter; `Self` occurs nowhere else in any method signature (no binary `Self`, no returned `Self`); every associated type used in a method is bound in the `dyn` type; supertraits are object safe and included. Methods have no type parameters of their own today, so "no generic methods" holds by construction.
- **B8:**
  - **Question:** Representation
  - **Decision:** An **inline vtable**: a plain vector `#(tag self th1 ... thN)` of N + 2 slots, slot 0 the tag of an unnameable metadata-only struct (`" dyn:<trait>"`, no constructor, predicate or accessor `defun`, never published), slot 1 the receiver, slots 2 .. N+1 the method thunks (top-level functions, hence static closures: no closure allocation) in depth-first pre-order over the supertraits with first-visit de-duplication. One allocation per pack; zero new runtime tags, header kinds, runtime routines or template shards.
- **B9:**
  - **Question:** Coercion
  - **Decision:** Explicit only: `(pack-dyn (Source !io) expr)`, checked by effect variance and associated-type equality. Packing never needs `!dyn`; it sets the module's ` ?xe ` flag (`EFF_ESCAPE 1`) whenever a packed thunk has a non-empty effect mask and leaves it clear for all-pure packs (Section 4.5); each `dyn` call is an effect-tracked call charged the method's effects. `as-dyn` is taken (`tests/acr/t12_links_supervisor.aln` defines it). No implicit coercion and no cast from `any` into a `dyn` type.
- **B10:**
  - **Question:** Subtyping
  - **Decision:** Through the existing effect-parameter variance fixpoint: `(dyn (Source !pure))` flows into `(dyn (Source !io))` exactly when `!e` occurs only positively in the trait's method types.
- **B11:**
  - **Question:** Opacity
  - **Decision:** No accessor, `at`, `vec-ref`, `put`, destructuring or non-`dyn` type pattern, `equal`, `eq` or map-key use on a `dyn` value; the only operations are trait method calls, passing, storing and returning.
- **B12:**
  - **Question:** Proof tools
  - **Decision:** `alien-verify` and `alien-lean` verify `!pure` trait instances and fail closed on impure instances and on any `dyn` call (`funcall` is outside the Lean model).
- **C1:**
  - **Question:** Borrow types
  - **Decision:** `(&vec T)`, `(&map K V)`, `(&record ...)`, `&strbuf`, `&i64-vec`, `&f64-vec`, `&f32-vec`, `&i32-vec`, `&u8-vec`, `(&f64-vec N)`, only as parameter types of `def` / `def-` at top level or in modules (impl members take their signatures from traits, which ban `&`). A static qualifier erased before lowering: zero runtime cost, zero new tags.
- **C2:**
  - **Question:** Borrow rules
  - **Decision:** Callee: a borrowed parameter may be read, re-lent to another `&` parameter or given to a read-only builtin; it may not be returned (directly, through `return-val`, `values`, `and` / `or`), stored, captured (checked before the borrow read is accepted), assigned or assigned from, updated, bound to a `!` binder or passed to a non-`&` parameter. Caller: a `!T` variable passed to a `&` parameter stays owned and live; a sibling argument may not consume, update or pass it to a `!` slot. A shared `T` also passes to `(&T)`. Borrow slots never count as unique (`stringp` tests).
- **C3:**
  - **Question:** Cross-unit borrows
  - **Decision:** XIF1 stubs already carry raw types, so importers learn `&` through `xa-parse-param-uniques`. XAO text adds `UNIQ_BORROW` / `UNIQ_BORROW_CHECKED` lines; binary objects move to **`XAO8`** (22 sections, 100-byte header, object slots 25 and 26); `xal-scan-sigs` records ` ?xb` masks; `xal-verify-borrow-links` checks every caller's checked mask; `&` slots at index 60 or above are never published. Missing information is sound (the slot consumes).
- **C4:**
  - **Question:** Branch-merge FBIP
  - **Decision:** Root cause at `5b491e922`: `xa-air-l-uniq-expr-base` has no arm for `if` / `cond` / `case` / `let` / `progn`, so a join falls back to the copying `rt_b_*` routine. Allocating sibling arguments play no part. Fix: land `18db3f48c` (`xa-air-l-uniq-walk`), then add `mv-let`, typed-match fallthrough, `map`-literal freshness parity and `-O2` linear-inference join awareness (with the join's other subexpressions linearity-checked and `has-reuse` only for an arm that updates).
- **C5:**
  - **Question:** Heterogeneous list claims
  - **Decision:** Root cause: `xa-gtyp-het-closed-p` treats function types as open, so `(list 1 pure-g)` types as the element-less `("h" "list")`, which owes nothing. Fix: such a literal records its obligation-owing element types in slot 3, which `xa-gtyp-eff-claim-pol-p` pushes with the current polarity, every `"h"` rebuilder preserves (Section 7.2 table), and `xa-gtyp-het-closed-p` treats as open; every element read (`car`, `cdr`, `nth`, `append`, higher-order builtins, `apply`) of it is then rejected with the existing message unless the value is given a precise type.
- **M:**
  - **Question:** Modules
  - **Decision:** Five new Stage-0 modules (`xa_comp_mac_pat`, `xa_comp_traits_eff`, `xa_comp_traits_dyn`, `xa_comp_match_ty`, `xa_comp_borrow`), each planned at or under 1,700 LOC, every function under 150 LOC, zero `tools/size_ratchet.sexp` entries. `COMPILER_MODULES` grows from 171 to 176 (156 core + 20 ACR).

## 1. Ground Truth: What Exists Today

### 1.1 Pipeline

- `xa-expand-macros-body` (`src/xa_comp_mac_module.aln`) is `xa-expand-macros-post-b` of `xa-expand-macros-pre-b`.
  Pre-B runs `xa-ref-desugar`, `xa-mod-chk-privs-pre`, trait Pass A (`xa-tr-pass-a`, behind `xa-tr-needs-p`),
  `xa-expand-type-aliases-lim`, `xa-mac-collect-structs` into `stbl`, then `xa-mac-expand-top-loop`, which expands
  `struct` / `data` and every body through `xa-mac-rw-eval` (`src/xa_comp_mac_expand.aln`); `match` expands here.
  Post-B runs Pass B (`xa-tr-pass-b`), the sandbox node check and `xa-mod-enforce-privs-opts`. User `defmacro`s
  (including the opt-in `lib/macros.aln`) expand earlier, in `xa-expand-user-macros-*` (`src/xa_comp_mod_macro.aln`).
- After expansion and the scan, the AOT object path (`src/xa_comp_mod_obj.aln`) and the JIT front end
  (`xa-be-x64-jit-frontend`, `src/xa_be_x64_api.aln`) run, in order: `xa-rstl-lower-cmod` (`&rest` packing),
  `xa-check-jit-export-uniq`, `xa-check-fn-caps-mod` (`src/xa_comp_caps_check.aln`), `xa-check-unique-mod` (the
  affine checker), the shake, `xa-check-caps-mod`, the `-O2` declared-type precheck and transforms (including
  `src/xa_comp_o2_fbip.aln`), then `xa-infer-types-mod-opts` (`src/xa_comp_types_chk.aln`). The generic checker
  `xa-gtyp-check-mod-lim` runs on the pre-strip, pre-`-O2` bodies (possibly deferred through
  `xa-typ-gtyp-run-or-defer` / `xa-air-run-deferred-chk`); it only validates, so its verdict never changes the module.
  `xa-strip-let-ann-mod` then removes typed-binder annotations and `__xa_uniq` markers before AIR lowering.
- Consequence for this wave: **the uniqueness checker runs before the generic checker, and both see only expanded
  code**. A pattern feature that needs static types must hand the checker a marker inside the expanded tree; the
  checker cannot rewrite the module.

### 1.2 `match` today (`src/xa_comp_mac_match.aln`, 2,265 LOC)

- `xa-mac-expand-match` splits clauses (`xa-mac-split-match-clause`: `(pat [:when guard] body ...)`), detects an
  ADT from the variant names in the arms (`xa-mac-adt-detect`, never from the scrutinee type), binds the scrutinee
  to a `__xm_` gensym, and either right-folds the arms into an `if` chain (`xa-mac-match-scls-loop`, base `nil`) or,
  for ADTs, validates (`xa-mac-adt-validate-scls`), checks exhaustiveness with a Maranget matrix
  (`xa-mac-adt-check-exhaust`, `xa-mac-mat-exhaust-loop`) and emits a jump table (`xa-mac-adt-build-arms`) or an if
  chain whose base is `(__xa_b_error "Match failure")`.
- Pattern grammar (`xa-mac-pt-eval`, `xa-mac-pt-compound-sym`; heads lowercased): `nil`, `t`, numbers, strings, `_`,
  binders, nullary variants, `quote`, `__xa_vec_lit`, `list`, `cons`, `vec`, `or`, struct names (header test
  `__xa_plain_vec_p` + length + slot-0 tag, or `__xa_raw_{f64,i64}_struct_p`), variant names. Anything else:
  `match: unknown pattern head: <h>`.
- A **non-ADT match with no matching arm returns `nil`**; there is no exhaustiveness for literal, symbol or union
  scrutinees (only `case` over a closed symbol union is checked, by `xa-sym-case-verify` in `src/xa_comp_sym.aln`).
- ADT exhaustiveness is syntactic: `(def f ((v (or Sh i64))) -> i64 (match v ((Ci q) 1) ((Sq s) 2)))` compiles
  and `(f 5)` raises `Match failure` at run time.
- `nil` arms are illegal in any ADT match (`Match error: invalid nil pattern in data match`).
- Narrowing: the checker sees the expanded `if` / `let*` tree. Only the gensym and binders bound from it narrow;
  the user's scrutinee variable never does. `(nil 0) (n ...)` on `(? T)` narrows `n` to `T`. Literal arms never
  narrow a union; boxed-struct and ADT arms do not narrow the remaining arms; unboxed all-i64 / all-f64 struct arms
  do (through `__xa_raw_*_struct_p`).
- Variant field binders go through `xa-mac-adt-fld-proj`, which emits the 4-slot marker
  `(__xa_uniq nil (__xa_b_vec-ref vs i) nil (quote (<accessor> <tname> [hint])))`. `xa-gtyp-mfld-spec` /
  `xa-gtyp-eval-uniq` (`src/xa_comp_types_apply.aln`) type the binder like the accessor call; the strip drops the
  marker. This is the precedent for every marker this design adds.
- Collision facts (live runs): struct names may not be `record`, `type`, `?`, `or`, `vec`, `list`, `tuple`
  (`xa-builtin-type-name-p` via `xa-chk-user-type-name`) or `:` (`Type error: invalid type name :`); ADT **variant**
  names are checked only against `nil`, `t`, `_` (`xa-mac-data-build-vmeta-in`), so variants named `record`, `:`,
  `?`, `is` or `vec` compile today. A repository survey of every `match` in `lib/`, `examples/`, `tests/`, `tools/`
  and `bench/` (17,794 forms) finds zero pattern heads `record`, `:`, `is`, `the`, `as`, `type`, `?`, `tuple` or
  `map`, and no struct or ADT named `is`, `the`, `as` or `type`.
- `(x i64)` already means "struct or variant `x` with a binder named `i64`", so a typed binder needs its own head.

### 1.3 Optional-binding macros

- `lib/macros.aln` (476 LOC) exports `if-let`, `when-let`, `cond-let`, `and-let*`, `let-some`, `let-result` among
  others; a program gets them only with `(import macros)` plus `--lib-dir lib`. `if-let` expands to
  `(let ((val# e)) (if val# (let ((x val#)) then) else))`: a **truthiness** test, so an empty list or a `nil` bool
  takes the else branch. `(if-let (n x) (+ n 1) 0)` on `x : (? i64)` type-checks today only through the checker's
  bare-symbol truthiness rule.
- No compiler builtin `if-let` exists and the name is not reserved: a user `(def if-let ...)` and a user
  `(defmacro if-let ...)` both compile. The reserved-name mirrors are `xa-umac-reserved-p`
  (`src/xa_comp_mod_macro.aln`), `xao-macro-reserved-p` (`tools/opt/xa_opt_core.aln`) and
  `s0_is_reserved_macro_name` (`tools/bootstrap/stage0_vm.c`); the `->>` bad-head mirrors are
  `xa-mac-thread-bad-head-p`, `xae-thread-bad-head-p`, `xaf-thread-bad-head-p`, `xao-thread-bad-head-p` and
  `is_thread_bad_head`.
- `if-some`, `when-some`, `if-match` and `when-match` occur in no `.aln` or `.md` file outside two HTTP header
  string tables (`"if-match"` in `lib/acr_h2_hpack.aln` and `lib/hpack.aln`, string literals) and the renderer
  helper names `xar-render-if-match-*`, which are unrelated function names.

### 1.4 Traits and effects

- Pass A (`xa-tr-pass-a`, `src/xa_comp_traits.aln`, 2,539 LOC) and Pass B (`xa-tr-pass-b`,
  `src/xa_comp_traits_mono.aln`, 2,651 LOC); multi-parameter and associated-type logic in
  `src/xa_comp_traits_mp.aln` (2,112) and `src/xa_comp_traits_at.aln` (1,039).
- `!e` in a trait header is rejected: `xa-tr-add-trait-1` and `xa-trmp-chk-tparams` raise
  `Trait error: effect parameters are not supported in the header of trait <t>`. Stage-0
  (`s0_validate_trait_decl`, `allow_eff = true`) accepts it; `alien-opt` and `alien-fmt` pass it through;
  `alien-render` emits `pub trait Store<BangE>`.
- Method records (`xa-tr-parse-method`) are `(mlow mdisp params ret effs dispatch-index contracts [default])`; the
  effect clause (slot 4) is normalized by `xa-tr-norm-effs` with no validation. A method may carry `-> R !io` or
  `(!io !fs)`; `xa-tr-lower-method` requires the impl to declare the same set (order-insensitive
  `xa-tr-eff-same-p`), else `Impl error: method <m> of trait <t> for <ty> declares effects that differ from the
  trait`. An effectful impl body under a pure header fails in the caps checker (`requires !io`). A constrained
  generic calling an `!io` method fails in its check copy `<fn>__xat__chk` unless it declares `!io`
  (`xa-tr-stub-call` / `xa-tr-stub-caps` give the stub an exact effect-annotated `fn` type).
- Gap: an undeclared `!e` in a method effect clause is accepted when no impl uses it (`alien-eval` rejects the same
  program; an impl repeating it fails with `Unknown capability annotation: !e`).
- Parameterized impls cannot bind `!e` (`xa-tr-pimpl-tps`: `Impl error: invalid type parameter !e of impl of trait
  <t>`); `(impl (Run Router) ...)` over `(struct (Router !e) ...)` is accepted, but every call fails with
  `type (router !e) does not implement trait run`.
- Monomorphization ignores effect parameters: `xa-tr-make-spec` keeps every effect parameter of the template and
  the key uses only the constrained type arguments (one `app__xat_str` served both a pure and an `!io` callback in
  a live `--emit-air` run). Names: `__xat_impl_<trait>_<type>_<method>`, `__xat_bimpl_<trait>_<ctor>_<method>`,
  `<fn>__xat_<t...>`, `<fn>__xat__chk`, components z-encoded by `xa-tr-zenc`.
- Effect polymorphism on functions: header partition in `xa-parse-fn-tparams-loop` (`src/xa_comp_mac.aln`), token
  classifier `xa-eff-token-name`, undeclared-variable check `xa-validate-fn-type-effs`
  (`src/xa_comp_traits_prepass.aln`), call-site instantiation `xa-fncap-callee-eff-params`
  (`src/xa_comp_caps.aln`). `!dyn` is capability bit 256 and is rejected as an effect parameter.
- Struct effect parameters (`(struct (Router !e) ...)`) are covariant exactly when every occurrence is positive
  (`xa-gtyp-effvar-tbl`, `xa-gtyp-eff-cov-at-p`, `src/xa_comp_types_unify.aln`), erased before lowering.
- Negative claims (`src/xa_comp_effclaim.aln`, 236 LOC): a value that must supply a definite-effect callback may
  not escape into `any`; positive claims refuse casts from `any` into the type (`xa-gtyp-eff-claim-pol-p`).
- XIF1: `__xa_trait_meta` / `__xa_impl_meta` (T11) and `__xa_trait_meta2` (8 elements) / `__xa_impl_meta2`
  (6 elements, slot 5 the associated-type bindings) behind the exact marker `(__xa_xif_feat "t15")`, validated by `xa-trmp-valid-meta-p` (compiler),
  `xal-xif-valid-meta-p` (`tools/xao_linker/xa_xao_interfaces.aln`) and `xal-xif-valid-meta2-p`
  (`tools/link/xa_xao_t15.aln`); the linker self-test asserts that `"t99"` is rejected. `xal-sig-scanner-ver`
  (`tools/xao_linker/xa_xao_elf.aln`) is `"xsg8-scan-v7"`.
- Proof tools: `alien-verify` refuses every method effect (`xan-t9c-parse-contracts`: `Impure trait method:
  capability annotations are not allowed in <ctx>`); `alien-lean` refuses method effect tags
  (`xal-t9c-parse-method`), skips effectful definitions silently and forbids `funcall` in extracted code.

### 1.5 Runtime representation relevant to `dyn`

- All eight pointer tags are in use (`docs/AIR.md` section 4). Structs and ADTs are tag-5, header-kind-104 plain
  vectors with slot 0 the symbol `__struct_<name>` (ADTs: an integer tag of at least 1000); closures are tag 4,
  kind 32, built by `rt_alloc_clo` and called through `rt_b_funcall` / `rt_call_clo`.
- A hand-written closure record, `(struct (ShowObj !e) (show (fn () str !e)) (size (fn () i64 !e)))` built from
  receiver-capturing lambdas, compiles and runs under `--strict-types --caps none` and `-O2` with no `!dyn`: a
  callback read from an effect-parameterized struct field is effect-tracked.
- An `any` receiver slot in a user struct is rejected under `--strict-types` (`explicit 'any' is forbidden in
  field`). Struct tags can be forged at run time (`(vec '__struct_pt ...)` passes `pt-p`); statically
  `xa-typ-vec-struct-spec` types such a literal as the struct and checks its fields and caps; `put` / `vec-set` on a
  struct is sealed (`xa-ref-vecset-seal`). Closures have no user-level constructor.
- `equal` on structs is structural; on closures it is identity. A struct prints as `#(__struct_pt 3 "a")`, a
  closure as `#<fn>`. A pure closure `funcall` runs under `--sandbox` and `--safe-jit`.

### 1.6 Uniqueness and FBIP

- `xa-type-fbip-base-p` (`src/xa_comp_mac.aln`) admits `strbuf vec map i64-vec f64-vec f32-vec i32-vec u8-vec`;
  `!` is allowed only at top level (`xa-norm-type-validate-core` / `-app` / `-rec`), so `(values i64 !vec)` is
  rejected. `xa-gtyp-raw-eval` erases `!` statically; `xa-norm-type-in` maps `(!vec i64)` to `"vec"`.
- The affine checker (`src/xa_comp_caps_check.aln`, 2,308 LOC; section starting at `xa-uq-dead-has-p`) tracks
  values `'shared`, `'err`, `(ufresh base)`, `(uvar base uid name ld ad)`. A `!T` variable passed to any ordinary
  parameter of a user function is consumed; only builtin read-only lists (`xa-uq-ro-1arg-p`, `xa-uq-ro-2arg-p`,
  `map-get-or` / `get-or` / `vec-get-or`) borrow, with `xa-uq-collect-ro-borrows` / `xa-uq-check-borrows`
  rejecting a sibling argument that consumes a borrowed variable. Live: `(def- sum-v ((v (vec i64))) -> i64 (len
  v))` then `(len v)` after `(sum-v v)` gives `Uniqueness error: use after consume of v`. A
  `(__xa_uniq nil e 'cc-borrow)` read (contract wrappers `xa-cc-copy-bind`, `xa-cc-shared-binds`) already
  evaluates in borrow mode and returns `'shared`.
- Branch joins: `xa-uq-join-vals` yields `(ufresh base)` when both arms consume the same owner. So the checker
  already proves `(strbuf-push-str! (if c out (strbuf-push-byte! out 44)) (str i))` unique.
- The in-place label is chosen in AST to AIR-H lowering: `xa-air-l-eval-call-planned` calls
  `xa-air-l-fbip-upd-lbl`, which requires `xa-air-l-uniq-expr-base` of the target to be non-nil
  (`src/xa_air_lower_expr.aln`). At `5b491e922` that function has no arm for `if`, `cond`, `case`, `progn`, `let`,
  `let*` or `match` expansions, so every join selects the copying `rt_b_*` routine.
- Live repro (200k iterations, x86-64): no join, `rt_fbip_strbuf_push_str`, 0.01 s; through an `if` join,
  `rt_b_strbuf_push_str`, 3.55 s; the same join with a non-allocating literal sibling, `rt_b_strbuf_push_byte`,
  1.07 s, also copying; the join hoisted into a `!strbuf` `let*` binder, in place again. `!map` `put` through an
  `if` selects `rt_b_put`; `!vec` `vec-set` through `cond` or a plain `let` selects `rt_b_vec_set`; an
  `!i64-vec` update through an ADT `match` selects `rt_b_i64_vec_set`. **Allocating sibling arguments play no
  part**: the label is chosen syntactically before AIR-H optimization.
- `src/xa_comp_o2_fbip.aln` (1,824 LOC) is a separate `-O2` linear-ownership inference for unannotated parameters
  (`xa-o2-lin-*`, `xa-o2-vlin-*`, `xa-o2-mlin-*`, `xa-o2-rlin-*`); lowering consumes only its `mlin` / `rlin`
  tables (`xa-air-l-cmod-fbip-pnames-loop`), and its self-argument check (`xa-o2-mlin-self-arg-k`) does not see
  joins either.
- `18db3f48c` (in review at the v3 base, on `main` through `bc87b4c2d`) replaces the body of `xa-air-l-uniq-expr-base` with an explicit-stack walk
  (`xa-air-l-uniq-walk` and helpers in `src/xa_air_lower_plan.aln`) through `if` / `cond` / `case` / `progn` /
  `let` / `let*`, requiring catch-all `cond` / `case` clauses, treating `error` / `__xa_contract_fail` /
  `return-val` as diverging and refusing `cc-borrow` reads as owners; it also adds old-space `!vec` reuse
  (`rt_w1s_fbip_vec_set_old`). It does not cover non-ADT matches without a catch-all (their fallthrough is `nil`),
  variable-binding `or` patterns (`mv-let`), `!map` old-space HAMT nodes (still path-copied) or the `-O2`
  inference.
- Cross-unit: XIF1 stubs carry raw `!T` types (`xa-xif-sig-line`, re-parsed by `xa-xif-apply-sig-if` through
  `xa-parse-param-uniques`); XAO carries a 60-bit `UNIQ_EXPORT` / `UNIQ_CHECKED` parameter mask
  (`xa-xao-pu-mask`, `xa-xao-fmt-uniq-exports`), checked by `xal-check-one-uniq`. There is no borrow mask.
- `&vec` and friends are ordinary symbols; `(&vec i64)` fails with `Type error: unknown parameterized type &vec`,
  and a bare `&strbuf` annotation is read as a user struct name. No `&vec`, `&map`, `&strbuf`, `&i64-vec`,
  `&f64-vec` or `&record` occurs in `src/`, `lib/`, `tools/` or `docs/`.

### 1.7 The heterogeneous-list hole

- `xa-gtyp-mk-het-list` (`src/xa_comp_types.aln`) records distinct element types as `("h" "list" ds)` only when every
  element is closed per `xa-gtyp-het-closed-p`, which returns nil for any function type (its docblock: so `ds`
  never holds a type "the instantiation, generalization, erasure and effect-binding walkers would have to
  rewrite"). `(list 1 pure-g)` therefore types as the element-less `("h" "list")`.
- `xa-gtyp-eff-claim-pol-p` reads only slot 2 of an `"h"` term, so the element-less term owes nothing; the read check
  `xa-gtyp-read-neg-chk` (`src/xa_comp_types_bipoly.aln`) has nothing to inspect, and `car` / `cdr` / `cadr` /
  `nth` / `elt` of it return `any`.
- Live: with `(def pure-g ((cb (fn (i64) i64 !pure))) -> i64 (funcall cb 41))` and an `!io` `io-cb`,
  `(funcall (car (cdr (list 1 pure-g))) io-cb)` compiles at `-O1` and `-O2` and prints its I/O from inside
  `pure-g`. The caller needs `!dyn`; without it the effectful `io-cb` cannot escape as a first-class value.
  Homogeneous `(list pure-g)` is rejected (`function effect !io exceeds expected ()`) and `(vec 1 pure-g)` is
  rejected by `xa-gtyp-vecref-neg-chk` (`at cannot type an element of vec (heterogeneous), which holds a value owing
  an effect obligation ...`).

### 1.8 Size headroom

`tools/size_ratchet.sexp` is empty (`(max-waivers 0) (files) (funcs)`), so every file and function must meet the
caps outright. Files near the 3,000 cap that this wave must not grow: `src/xa_air_opt_airh.aln` (3,000),
`src/xa_air_lower_mod.aln` (2,994), `src/xa_air_lower_expr.aln` (2,928; 2,911 after `18db3f48c`),
`tools/render/xa_render_t15.aln` (2,993), `tools/eval/xa_eval_t15.aln` (2,978), `tools/verify/xa_verify_t15.aln`
(2,889), `tools/xao_linker/xa_xao_interfaces.aln` (2,798), `tools/fmt/xa_fmt_fold.aln` (2,796). Functions near the
150 cap that must only gain one-line delegating arms: `xa-gtyp-eval-vecref` (142), `xa-gtyp-join-eval` (137),
`xa-gtyp-narrow-env-loop` (134), `xa-gtyp-eval-vecset` (134), `xa-fncap-scan-loop` (129),
`xa-gtyp-eval-bi-poly-cxr` (127), `xa-air-l-eval-call-planned` (127), `xa-o2-rlin-loop` (125),
`xa-fe-scan-form-b` (122), `xa-mac-expand-recv-match` (120).

## 2. Pillar A: Structural Record Patterns, Type Patterns and Exhaustive Matching

### 2.1 Grammar

```text
pattern     ::= <every pattern accepted today>              ; Section 1.2, unchanged
              | (record fpat ... [&open])                   ; record pattern
              | (: pattern type)                            ; type pattern
fpat        ::= (:k)                                        ; pun: (:k k); :t and :nil cannot be punned
              | (:k pattern)                                ; key present; value matches pattern
              | (:k :opt pattern)                           ; present: value matches; absent: nil matches
              | (:k :opt binder-or-_ default-expr)          ; absent: the binder gets default-expr
type        ::= any type accepted in a parameter annotation, including record aliases, (record ...) and (dyn ...)
if-some     ::= (if-some (var expr) then [else])
              | (if-some (binding ...) then [else])         ; binding ::= (var expr) | ((var T) expr)
when-some   ::= (when-some (var expr) body ...) | (when-some (binding ...) body ...)
if-match    ::= (if-match pattern expr then [else])
when-match  ::= (when-match pattern expr body ...)
```

- `:k` is a keyword symbol written bare inside the pattern (a pattern is never evaluated, so the expression rule
  that keywords are written `':k` does not apply). The pun `(:host)` binds `host`. `t` and `nil` are literal
  patterns, never binders: the puns `(:t)` and `(:nil)` and a `t` / `nil` in the binder slot of a defaulted field
  are rejected (Section 2.6).
- A defaulted field takes a binder or `_` only. A refutable pattern over a default could only be tested after the
  default had run, which would make an arm's structural test depend on evaluation; the restriction keeps every
  structural test ahead of every default (Section 2.5.2). `(:k :opt p)` without a default may be refutable.
- Defaults may not appear inside an `or` pattern (`Match error: record pattern defaults are not allowed inside an
  or pattern`), so each arm has a single default phase.
- Record and type patterns nest anywhere a pattern is allowed: inside `cons`, `list`, `vec`, struct, variant, `or`
  and each other, so `((record (:shape (: s Circle)) (:id id)) ...)` and `((cons (: h i64) _) ...)` are valid.
- In an `if-some` binding list each entry uses `let` binding syntax (`(x e)` or `((x T) e)`), so the two forms are
  told apart by the first element alone: a symbol means the single-pair form, a list means a binding list.
  `(if-some ((x T) e) ...)` is therefore a binding list whose first entry is malformed, and it is rejected.

Example (the Section 2.4 rules applied to a closed record and a closed union):

```lisp
(type Req (record (:method str) (:path str) (:timeout :opt i64)))
(type Circle (record (:kind 'circle) (:r f64)))
(type Square (record (:kind 'square) (:side f64)))

(def route ((q Req)) -> i64
  (match q
    ((record (:method "GET") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))
    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))

(def area ((s (or Circle Square))) -> f64
  (match s
    ((record (:kind 'circle) (:r r)) (* 3.0 (* r r)))
    ((record (:kind 'square) (:side x)) (* x x))))

(def describe ((v (or i64 str (? Req)))) -> i64
  (match v
    (nil 0)
    ((: n i64) n)
    ((: s str) (len s))
    ((record (:path p) &open) (len p))))
```

`route` is exhaustive (its last arm covers `Req`), `area` is exhaustive through the singleton `:kind` fields, and
`describe` is exhaustive over `FIX`, `STR`, `NIL` and the `Req` member; deleting any arm of `describe` is a
compile-time error naming the missing atom.

### 2.2 Name Reservation and Collision Analysis

- **pattern head `record`:**
  - **Today:** `match: unknown pattern head: record` unless an ADT variant named `record` exists (structs cannot take the name: `record` is in `xa-builtin-type-name-p`)
  - **Wave-T18:** Builtin record pattern. `xa-mac-data-build-vmeta-in` adds `record` to its reserved set (`Data error: reserved variant name record`). Zero variants of that name exist in the repository.
- **pattern head `:`:**
  - **Today:** unknown head; a variant named `:` compiles; a struct cannot (`invalid type name :`)
  - **Wave-T18:** Builtin type pattern; `:` joins the reserved variant names.
- **`(x i64)`:**
  - **Today:** struct or variant `x` with binder `i64`
  - **Wave-T18:** Unchanged. The type pattern is `(: x i64)`, never `(x i64)`.
- **`is`, `the`, `as`:**
  - **Today:** legal struct and variant names; `(def is ...)` exists in `lib/sql_parse.aln`
  - **Wave-T18:** Not used by this wave.
- **`if-some`, `when-some`, `if-match`, `when-match`, `pack-dyn`:**
  - **Today:** unused (Section 1.3; `pack-dyn` occurs nowhere)
  - **Wave-T18:** Compiler builtins. Added to `xa-umac-reserved-p`, `xao-macro-reserved-p`, `s0_is_reserved_macro_name` and the five `->>` bad-head mirrors.
- **`if-let`, `when-let`:**
  - **Today:** opt-in `lib/macros.aln` macros
  - **Wave-T18:** Unchanged.

Precedence: inside a pattern, `record` and `:` are decided before struct and variant lookup (nothing can be named
after them any more). The existing builtin heads keep today's order exactly: `quote`, `__xa_vec_lit`, `list`,
`cons`, `vec` and `or` beat a struct of the same name (a struct named `cons` cannot be matched by name today),
while inside an ADT match `xa-mac-adt-detect-pat` consults `__data_var:` first, so a variant named `vec` still wins
there. This wave changes neither rule for the existing heads.

### 2.3 Runtime Predicates, Inclusion and Exactness

Coverage, reachability and admissibility are computed on **atoms**: pairs `(member, class)`, where `member` is one
member of the scrutinee's static type (after alias expansion and flattening of `or` and `?`) and `class` one of
the runtime classes its values occupy. Classes partition values, but the **predicates** a pattern emits do not
respect that partition: `vecp` is true of every struct, ADT, `pvec` and `dyn` value, `mapp` of every record, and
`symbolp` of `t`. The analysis therefore never asks "which class is this atom", only "can a value of this atom pass
this predicate".

- **`FIX`:**
  - **Values:** integers in `[-2^60, 2^60-1]` (the `i64` guard range of `xa-inline-type-guard-base`)
  - **Member types that occupy it:** `i64`, `int`, `num`, `fixnum`
- **`BIG`:**
  - **Values:** other integers
  - **Member types that occupy it:** `int`, `num`
- **`F64`:**
  - **Values:** floats
  - **Member types that occupy it:** `f64`, `num`
- **`STR`, `STRBUF`, `SLICE`, `PID`, `FUTURE`, `FN`, packed kinds:**
  - **Values:** one per runtime kind
  - **Member types that occupy it:** the matching type
- **`SYM:<s>` / `SYM`:**
  - **Values:** one symbol other than `t` / other symbols
  - **Member types that occupy it:** `'s` / `sym` (keywords are symbols)
- **`T`:**
  - **Values:** `t`
  - **Member types that occupy it:** `bool`, `sym`
- **`NIL`:**
  - **Values:** `nil` (also the empty list)
  - **Member types that occupy it:** `bool`, `(list X)`, `(? X)`, the literal `nil`
- **`PAIR`:**
  - **Values:** non-empty lists
  - **Member types that occupy it:** `(list X)`, `(pair A B)`
- **`S:<name>`, `D:<name>` (per variant for the matrix), `PVEC`, `DYN:<t>`:**
  - **Values:** tagged plain vectors
  - **Member types that occupy it:** that struct, ADT, `pvec`, `dyn` type
- **`VEC`:**
  - **Values:** other plain vectors
  - **Member types that occupy it:** `vec`, `(vec T)`, `(tuple ...)`
- **`R:<canon>`:**
  - **Values:** one record member
  - **Member types that occupy it:** that record type
- **`MAP`:**
  - **Values:** other maps
  - **Member types that occupy it:** `map`, `(map K V)`
- **`ANY`:**
  - **Values:** anything
  - **Member types that occupy it:** `any`, an unannotated value

**Predicate inclusion.** The table below says which atoms a value can come from when an emitted predicate passes.
It is the only source of overlap in the analysis.

- **`vec`, `(vec T)`, `(tuple ...)` (`__xa_b_vecp`):** `VEC`, every `S:*`, `D:*`, `PVEC`, `DYN:*`
- **struct `S` / ADT `D` / variant (header tag test):** `S:S` / `D:D`, plus `VEC` atoms whose element type admits a symbol (a plain vector whose slot 0 is the tag symbol is, by the language's nominal convention, that struct: `xa-typ-vec-struct-spec` types `(vec '__struct_S ...)` as `S`), plus `ANY`
- **`dyn` type (header tag test):** `DYN:<t>`, plus `ANY` and symbol-admitting `VEC` atoms (forgeries, which Section 4.4 rejects statically)
- **`map`, `(map K V)` (`__xa_b_mapp`):** `MAP`, every `R:*`
- **record `R` (Section 2.5.3 test):** `MAP`, every `R:*` not provably disjoint from `R` (disjoint: a closed side lacks a key the other requires, or a shared key has disjoint field types, such as two different singleton symbols), `ANY`
- **`sym` (`__xa_b_symbolp`):** `SYM`, every `SYM:*`, `T`
- **`bool` (strict test, below):** `T`, `NIL`
- **`int` / `i64` / `num` / `f64`:** `FIX`, `BIG` / `FIX` / `FIX`, `BIG`, `F64` / `F64`
- **`list`, `(list E)`:** `NIL`, `PAIR`
- **every other leaf:** its own class
- **any predicate:** `ANY`

**Exactness (recursive).** A type `T` is exact when passing its emitted test implies membership in `T` to the same
degree a parameter guard of `T` guarantees it today:

1. `i64` (with the 61-bit range test), `int`, `num`, `f64`, `str`, `sym`, `bool` (strict test), `strbuf`, `slice`,
   unindexed packed vector kinds, singleton symbols, `nil`, `any`, and the bare `vec`, `map`, `list`, `fn`, `pid`
   and `future` (no element or signature arguments) are exact.
2. A struct or ADT is exact when it is monomorphic (no type parameters, or only phantom ones that no field
   mentions), is not a refined alias, and none of its field types carries an effect claim of either polarity
   (`xa-gtyp-eff-claim-pol-p` with `pos` true or false). The header test checks the tag only, which is exactly what
   the struct's parameter guard checks; an effect claim is what the guard cannot check.
3. A record is exact when it has no row variable (`&open r`; a plain `&open` is allowed) and every field type is
   exact; its test checks every field (Section 2.5.3).
4. An `(or ...)` or `(? ...)` of exact types is exact.
5. Everything else is **inexact**: a parameterized nominal with a non-phantom argument (`(Box i64)`), `(vec E)`,
   `(list E)`, `(pvec E)`, `(map K V)` with a non-`any` argument, a `fn` type with a signature, `(pid M)`,
   `(future E)`, `(tuple ...)`, `(pair A B)`, a refined alias, a record with a row variable or an inexact field, every
   type for which `xa-gtyp-eff-claim-pol-p` holds in either polarity, and every `dyn` type (which always carries a
   positive claim).

**The test builder.** `xa-mpat-type-test` (new, `src/xa_comp_mac_pat.aln`) builds the test from the **raw** type at
expansion time, with the Pre-B `stbl` of Section 2.5.0, so it never depends on mono codes (which collapse every
union containing `bool` to `0` through `xa-norm-or-trivial-p`). It uses the leaf spellings of
`xa-inline-type-guard-base` where they exist (the `i64` range test, `__xa_b_stringp`, `__xa_b_f64p`, the packed
kind predicates, ...), emits `(or (__xa_b_eq g 't) (__xa_b_null g))` for `bool` wherever it occurs (alone, inside
`or`, inside `?`, as a record field type), builds structs, ADTs and `dyn` types from their `stbl` header data,
recurses through `or`, `?` and record fields, and **never returns `nil` silently**: a type with no runtime test (a
type parameter, an unknown name) is `Match error: type pattern cannot test <T>`. The test is emitted from the raw
type, so it holds under `--no-typecheck`, `-O1`, `-O2`, GC64K and AArch64.

### 2.4 Static Rules

All rules below run in the generic checker (Section 2.5 explains how it sees them). With `--no-typecheck` none of
them runs and a typed match that falls through raises `Match failure` at run time.

1. **Typed match.** A `match` is typed when a top-level arm is a record or type pattern, when a `nil` arm sits
   beside variant arms, or when its variant arms belong to two or more data types. Every other `match` is untouched
   (Section 2.5.5).
2. **Admissibility.** Walking the arms in order, let `Res(i)` be the atoms not covered by the unguarded arms before
   arm `i`. A type pattern `(: p T)` at the top of arm `i` is admissible when every atom of `Res(i)` whose values may
   pass `T`'s predicate (Section 2.3 inclusion table) either has a member type that is a subtype of `T`, or `T` is
   exact; an `ANY` atom that may pass requires `T` exact. Otherwise:
   `Type error in <fn>: type pattern <T> cannot be decided against <S>: <m> passes the same runtime test (match <m> first or test the elements)`.
   So `(: v (vec i64))` against `(or Pt (vec i64))` is rejected (a `Pt` value passes `vecp`) unless a `Pt` arm comes
   first, and `(: m (map str i64))` against `(or Cfg (map str i64))` is rejected unless a `Cfg` arm comes first.
   Nested type patterns are checked against the static type of their projection, without the residual.
   A type parameter is never testable: `Type error in <fn>: type pattern cannot test type parameter <a>`.
3. **Opacity.** A pattern whose predicate may pass a `DYN:<t>` atom must be a `dyn` type pattern or a binder / `_`;
   a `vec` pattern, a non-`dyn` type pattern (including `(: v vec)`) or a `list` / `cons` pattern that could take a
   `dyn` value apart is `Type error in <fn>: dyn values are opaque; call a trait method of <t>`. Through an `ANY`
   atom the rule cannot see a `dyn` value, so `(: v vec)` on `any` is accepted, exactly as `vec-ref` on `any` is; a
   thunk obtained that way is an untyped closure, which the `EFF_ESCAPE` rule of Section 4.5 covers.
4. **Binder types.** A binder under `(: x T)` gets the join of the `Res(i)` members whose atoms may pass `T`'s
   predicate, each clipped to `T` (`(: n num)` against `(or i64 str)` binds `n : i64`). A binder of a final
   irrefutable arm gets the join of the members that still have an uncovered atom (`(n ...)` after `(: s str)` on
   `(or i64 str)` binds `n : i64`). A record field binder gets the member's declared field type: `T` for a required
   field; `(? T)` for a `(? T)` field and for `(:k :opt p)`; `T` for a defaulted field (the default must have type
   `T`). Refined field types keep their alias name; the pattern adds no contract check, since the value was
   validated at its typed boundary. Over a union, a field binder gets the join of the field types of the members
   the record pattern can match, **including `MAP` and `ANY` atoms** (rule 5): a `(map K V)` member contributes `V`
   for `(:k p)` and `(? V)` for `(:k :opt p)` (and `V` for a defaulted field, whose default must also have type
   `V`), a bare `map` member contributes `any`, and an `ANY` atom contributes `any`. The join keeps every effect claim
   (`xa-gtyp-join-keep-neg`, rule 9): with `(or (record (:cb (fn () i64))) (map sym (fn () i64 !io)))`, the binder of
   `(record (:cb cb) &open)` is the join of both `fn` types, so calling it charges `!io`. Variant field binders in a
   typed match read from a gensym narrowed to the data type (Section 2.5.4), so they keep their declared field types
   even when the scrutinee is `(? Sh)` or `(or Sh ...)`.
5. **Record patterns against record members.** For each member record `R` of `Res(i)`: a closed pattern that omits a
   required key of `R` cannot match `R`; a listed key that a closed `R` does not declare means the pattern cannot
   match `R`; a literal or quoted-symbol sub-pattern on a field whose type is a different singleton cannot match `R`
   (which makes `:kind` a discriminant). A pattern that can match no member is
   `Type error in <fn>: match arm <i> (<pat>) can never match <S>`; when `S` is a single rigid record the more specific
   `Type error in <fn>: record pattern key <k> is not a key of <R>` is reported. `(:k :opt ...)` on a key `R` declares
   required is `Type error in <fn>: key <k> is required in <R>; drop :opt`. A default whose type is not the field type
   is `Type error in <fn>: record pattern default for <k> expected <T>, got <D>`. A record pattern **can match** a
   `MAP` atom (a `(map K V)` or bare `map` member) whenever `K` admits keywords, and always an `ANY` atom; such atoms
   never make an arm an error under the "can never match" rule.
6. **Coverage.** An unguarded arm covers an atom when every value of the atom matches it: `_` and binders cover
   everything; `nil` covers `NIL`; `t` covers `T`; a quoted symbol covers `SYM:<s>`; other literals cover nothing;
   `(: p T)` covers an atom when every value of it passes `T`'s predicate (for instance `(: v vec)` covers `S:*`) and
   `p` is irrefutable for the binder type; a record pattern covers `R:<canon>` when it is closed and lists every key
   of `R` (optional ones as `:opt`), or open and lists only keys `R` declares, and every sub-pattern is irrefutable
   for its field type or is the field's singleton literal. A record pattern covers a `MAP` or `ANY` atom only when it
   is open and lists no fields (`(record &open)` matches every map), since any listed key may be absent from a map.
   ADT atoms use the existing Maranget matrix
   (`xa-mac-mat-exhaust-loop` over `xa-mac-mat-field-domains`), fed with the variant arms of that data type plus the
   irrefutable arms.
7. **Exhaustiveness.** A typed match whose scrutinee type has no `ANY` atom must cover every atom:
   `Type error in <fn>: non-exhaustive match on <S>: missing <atom>` (`<atom>` prints as `i64`, `nil`, `int outside
   i64`, `variant <v> of <D>`, or the record type). A scrutinee with an `ANY` atom needs no exhaustiveness (gradual
   code keeps the run-time `Match failure`); `--strict-types` already forbids `any`.
8. **Reachability.** An arm whose matchable atoms are all covered by earlier unguarded arms is
   `Type error in <fn>: unreachable match arm <i> (<pat>): every value it matches is matched by an earlier arm`.
   The synthetic `_` arm of `if-match` / `when-match` is marked synthetic in the arm list and is exempt, so
   `(if-match (: n i64) e ...)` on `e : i64` is accepted. The ADT-only syntactic
   `Match error: unreachable arm after wildcard` stays for untyped matches.
9. **Effects.** A type whose test is inexact because of an effect claim is admissible only when every passing atom
   is a subtype (rule 2), so a value typed `any` can never be narrowed into a claim-carrying type by a pattern; this
   is the same rule the existing cast checks (`xa-gtyp-eff-cast-bad-at-p`) apply at typed boundaries.

### 2.5 Expansion and Lowering

#### 2.5.0 What the Expander Can See (Pre-B `stbl`)

Patterns expand in `xa-mac-expand-top-loop` (pipeline step 7), before Pass B and before any type checking, with
only the `stbl` that `xa-expand-macros-pre-b` builds. Its schema, as this wave uses it:

- **`<struct>` (lowercase):**
  - **Value:** `(... tag . nf)`
  - **Producer:** `xa-mac-collect-structs` (existing)
- **`__struct_raw:<struct>`:**
  - **Value:** `f64` / `i64` / nil
  - **Producer:** existing
- **`__data_var:<variant>`, `__data_type:<data>`:**
  - **Value:** variant and type records
  - **Producer:** existing (`xa-mac-data-put-vars`)
- **`" dyn:<t>"` (a struct entry):**
  - **Value:** `(... tag . nslots)`
  - **Producer:** Pass A (new): for every trait named by a `dyn` type or `pack-dyn` anywhere in the unit, including inside the targets of type aliases seeded from sibling XIF1 metadata, it checks object safety (Section 4.2), emits one internal `(__xa_struct_meta " dyn:<t>" ...)` record and no constructor or predicate `defun`, so `xa-mac-collect-structs` registers the tag and slot count like any struct
- **`" ?dyn:<t>"`:**
  - **Value:** `(slot-order effect-params variance)`
  - **Producer:** Pass A (new), from the trait table, including traits seeded from XIF1 metadata

Record types need no `stbl` entry: their raw types are in the pattern after alias expansion (step 6). With these
entries, `match`, `struct` fields and typed `let` binders at step 7 can mention `(dyn Store)` before Pass B runs.

#### 2.5.1 Markers

The expander (`src/xa_comp_mac_pat.aln`, called from thin arms in `xa-mac-pt-eval`, `xa-mac-pb-loop` and
`xa-mac-expand-match`) and Pass B emit new specs of the existing 4-slot marker
`(__xa_uniq nil <expr> nil (quote <spec>))`, which every pass between the expander and the strip already treats as
transparent (`xa-uq-eval-form` evaluates `<expr>`; the caps walkers and `-O2` passes see a call; the strip removes
it; `18db3f48c`'s ownership walk enters it). Every new spec is headed by a reserved `__xa_` symbol;
`xa-gtyp-eval-uniq` dispatches `__xa_`-headed specs to their handlers **before** `xa-gtyp-mfld-spec` is consulted,
and `xa-gtyp-mfld-spec` returns nil for a spec whose head starts with `__xa_` (no user accessor can have that name),
so no marker is ever misread as an ADT field read.

- **`(__xa_mexh <g> ((<pat> <guarded-p> <synthetic-p>) ...))`:**
  - **Wraps:** the arm chain of a typed match
  - **Checker action:** Rules 2, 3, 5 to 8 over the static type of `<g>`; then types the chain (`xa-mty-eval-mexh`).
- **`(__xa_mty <T> (<prior-pat> ...))`:**
  - **Wraps:** a value read under `(: p T)`, or a variant arm's narrowed gensym
  - **Checker action:** Rule 4 binder type (empty prior list for nested patterns).
- **`(__xa_mfld <g> <k> <mode> (<prior-pat> ...))`:**
  - **Wraps:** a record field value
  - **Checker action:** Rule 4 field type over every record, `MAP` and `ANY` member the arm can match; `<mode>` is `req`, `opt` or `dflt`.
- **`(__xa_nn)`:**
  - **Wraps:** an `if-some` binder whose chain proved it non-`nil`
  - **Checker action:** the non-`nil` part of the value's type
- **`(__xa_dynpack <spec> <C>)`, `(__xa_dynm <t> <i> <E>)`, `(__xa_dynself <C>)`:**
  - **Wraps:** Section 4.5
  - **Checker action:** Section 4.5; intercepted before the wrapped `__xa_b_vec` / `__xa_b_vec-ref` is evaluated, so the opacity rule never fires on compiler-generated reads.

Pass B's local inferencer reads the same markers: `xa-tr-rw-uniq`, `xa-tr-call-ty`, `xa-tr-rw-bnds` and
`xa-tr-pat-env` type `__xa_mty` as its `T`, `__xa_mfld` as the rule 4 join when the scrutinee's type is known
(a `(map K V)` member contributing `V` or `(? V)`, else `any`), `__xa_nn` as the non-`nil` part of its operand and `__xa_mexh` as its chain. When Pass B specializes or
check-copies a template, the substitution it applies to annotations (`xa-tr-subst-env` / `xa-tr-inst-ty` callers,
and Wave-T15 associated-type normalization) is applied to the quoted types inside `__xa_mty` and `__xa_mfld`
specs too, so a typed match inside a generic sees its instantiated types.

#### 2.5.2 Record Patterns: One Probe per Field, Two Phases

Tests and bindings are compiled together, through the bind-once shape `xa-mac-or-bind-once` already uses for
variable-binding `or` patterns (`mv-let` for up to 7 values, a packed `__xa_b_vec` beyond). All record patterns of
an arm (nested ones, ones inside `cons` / `vec` / struct / variant patterns) are flattened into one list of fields in
written, depth-first order, so the arm has one probe phase and one default phase:

1. **Phase 1, structural** (no user code runs): for every flattened field, `__xa_b_mapp` of its map, one
   `__xa_b_map-get`, a presence flag that probes `__xa_b_map-has` only when the value read is `nil`, then the
   sub-pattern test: over the value for a present field; over `nil` for an absent `(:k :opt p)`; none for a defaulted
   field (its binder is irrefutable); then the closed-record exactness tests. The tests form one left-to-right `and`
   chain, so a nested record's probes run only after its parent field's presence and `__xa_b_mapp` test have passed
   (a nested record under an absent `(:k :opt (record ...))` field is tested against `nil` and fails without
   probing), and no probe runs twice.
2. **Phase 2, defaults**, only when phase 1 passed: each absent defaulted field evaluates its default, in flattened
   written order.

For `(record (:a pa) (:o :opt po) (:t :opt tv d))` against `g`:

```lisp
(mv-let (ok va vo vt)
  (if (__xa_b_mapp g)
    (let* ((ra (__xa_b_map-get g ':a)) (ha (if ra t (__xa_b_map-has g ':a)))   ; a second probe only for a nil value
           (ro (__xa_b_map-get g ':o)) (ho (if ro t (__xa_b_map-has g ':o)))
           (rt (__xa_b_map-get g ':t)) (ht (if rt t (__xa_b_map-has g ':t))))
      (if (and ha <test of pa over ra>
               <test of po over ro>                                 ; ro is nil exactly when :o is absent or nil
               (__xa_b_fx= (__xa_b_map-len g)                       ; closed pattern only
                           (__xa_b_fx+ 1 (__xa_b_fx+ (if ho 1 0) (if ht 1 0)))))
        (values t ra ro (if ht rt d))                               ; phase 2: d runs only when :t is absent
        (values nil nil nil nil)))
    (values nil nil nil nil))
  ;; xa-mac-or-selected-arm shape: the slot reads are re-bound for the guard and the body, nothing is re-probed
  (if (if ok (let (<binders>) <guard>) nil) (let (<binders>) body) next))
```

Here `<binders>` bind the binders of `pa` / `po` over their slots wrapped in `__xa_mfld` markers (modes `req`, `opt`)
and `tv` over `vt` (mode `dflt`); an unguarded arm uses `ok` as its test.

- A required field costs one HAMT lookup when its value is non-`nil` (always, for a non-nullable field) and two
  when it is `nil`, the only case where presence is ambiguous (an absent key reads as `nil`, which
  `xa-rec-nonnil-code-p` relies on today). All reads and arithmetic use shadow-proof `__xa_b_` aliases
  (`__xa_b_map-get`, `__xa_b_map-has`, `__xa_b_map-len`, `__xa_b_fx=`, `__xa_b_fx+`), which lower to the inline
  one-level probes of `xa_air_lower_h2l_ops.aln`.
- A default is evaluated in the scope enclosing the `match`: pattern binders are not visible to it, and the probe
  temporaries are `__xm_` gensyms no user name can capture. A failing guard after a default has run does not undo
  it. A default never runs when any structural test of its arm fails, and runs at most once per arm attempt.
- Without a guard, defaults and binders still bind once; an arm without defaults and without binders keeps the
  plain `(if tst body next)` shape.

#### 2.5.3 Type Patterns and Record Tests

`(: p T)` tests `xa-mpat-type-test` of `T` over the scrutinee (hoisted into a gensym when it is not a symbol, as
`xa-mac-pt-compound` does) and then `p` over `(__xa_uniq nil g nil '(__xa_mty T <prior-pats>))`. A record type's test
checks `__xa_b_mapp`, every required key (presence plus the field type's test over the value, recursively), every
present optional key's value and, for a closed record, the key count, with the same one-probe rule; it is built from
the raw record type, never from `xa-rec-guard-ast`'s mono codes, so `bool` fields get the strict test. A struct,
ADT, record or `dyn` type pattern followed by a struct, variant or record sub-pattern shares the header test.

#### 2.5.4 Typed Match Shape

A typed match expands to `(let ((g scrut)) (__xa_uniq nil <chain> nil '(__xa_mexh g <arms>)))`. Its chain is the
sequential if-chain of `xa-mac-match-scls-loop`, with base `(__xa_b_error "Match failure")` instead of `nil`.
Variant arms in a typed match go through the sequential chain (a jump table is used only when every arm is a variant
or wildcard arm of one data type, which a typed match never is); `nil` arms test `__xa_b_null` before any tag read;
each group of variant arms of data type `D` reads its fields from
`(let ((vn (__xa_uniq nil g nil '(__xa_mty D ())))) ...)`, so `xa-mac-adt-fld-proj`'s accessor markers see `vn : D`;
variants of several data types are validated per data type (arity, duplicates and unknown variants keep today's
`Match error` messages; the single-type rule `variant <v> does not belong to data type <T>` is replaced by rules 5
to 7 for typed matches).

#### 2.5.5 Compatibility

Untyped matches, which are every `match` in the repository today, expand byte-for-byte as before: a harness check
compares the expansion of every existing regress case against the base compiler.

#### 2.5.6 Optional Binders

- `(if-some (x e) then else)` expands to `(let ((g e)) (if (__xa_b_null g) else (let ((x g)) then)))`; today's
  `null` narrowing types `x`.
- A binding list keeps one `else`, with no duplication:

  ```lisp
  (let* ((g1 e1)
         (g2 (if (__xa_b_null g1) nil (let ((<b1> g1)) e2)))
         ...
         (gn (if (__xa_b_null g{n-1}) nil (let ((<b1> (__xa_uniq nil g1 nil '(__xa_nn))) ... (<b{n-1}> g{n-1})) en))))
    (if (__xa_b_null gn) else
        (let ((<b1> (__xa_uniq nil g1 nil '(__xa_nn))) ... (<bn> gn)) then)))
  ```

  where `<bi>` is the user's binder exactly as written, `xi` or `(xi Ti)`: a typed binder appears at **every**
  place its variable is bound (inside each later initializer and in the final body), so each placement is checked
  as a typed `let` binder whose initializer has the non-`nil` type (no run-time guard, and no implicit cast from
  `any` into a record, Wave-T15 rule B8). `gn` non-`nil` implies every earlier `gi` was, which is what `__xa_nn`
  records.
- `(if-match pat e then else)` is `(match e (pat then) (_ else))` with the binders of `pat` scoped over `then` only
  and the `_` arm marked synthetic (rule 8); `when-match` and `when-some` have a `nil` else.
- Alien has one false value, `nil`, which is also the empty list, so a non-`nil` test and a truthiness test are the
  same run-time test. The builtins add typed binders, multi-binding forms with a single `else`, pattern binding and
  availability without `(import macros)`.

#### 2.5.7 Pre-Expansion Walkers

One rule governs every walker that sees source patterns before `xa-mac-expand-top-loop`: **a default is an
expression in the scope enclosing the `match`; the `T` of `(: p T)` is a type position; record keys are literal
keywords; pattern binders (including puns) bind in the arm's guard and body only.** Each walker gets an arm:

- **`xa-mod-push-clause-bodies` (privacy and module flattening):**
  - **File:** `src/xa_comp_mac_module.aln`
  - **Arm:** qualifies defaults as expressions and `T` as a type; leaves keys alone
- **`xa-ta-rw-expr-clauses` (type alias expansion):**
  - **File:** `src/xa_comp_mac_module.aln`
  - **Arm:** expands aliases inside `(: p T)` and walks defaults
- **`xa-mod-uses-clauses`, `xa-mod-uses-pat-names`:**
  - **File:** `src/xa_comp_modscope.aln`
  - **Arm:** defaults count as uses, `T` as a type use, record binders and puns as pattern names
- **`__xam_ev_match_cl`, `xa-umac-pat-lex-avl`, `__xam_mr_clr`, `xa-umac-scan-match-cls` (user macros):**
  - **File:** `src/xa_comp_mod_macro.aln`
  - **Arm:** pattern binders and puns are lexical binders; defaults are expanded as expressions; types are left alone
- **`xa-ref-desugar`:**
  - **File:** `src/xa_comp_refine.aln`
  - **Arm:** never rewrites a `(: p T)` type or a record pattern
- **`xaf-disc-alpha-match-cls`, `xaf-disc-push-match-cls`, `xaf-disc-extract-match-cls`:**
  - **File:** `tools/fmt/xa_fmt_discover.aln`
  - **Arm:** the new binders
- **`xae-smv-pt-chk`, `xae-smv-pat-syms`:**
  - **File:** `tools/eval/xa_eval_match.aln`
  - **Arm:** the new heads and binders
- **`xao-collect-match-subpat-vars`, `xao-push-match-clauses-sh`:**
  - **File:** `tools/opt/xa_opt_pure.aln`
  - **Arm:** in `(: p T)` only `p` binds (today every symbol of a compound pattern's arguments would count, so `T` would be listed); record sub-patterns and puns bind; defaults are expressions
- **`xao-pat-walk`, `xao-taint-push-match-clauses`:**
  - **File:** `tools/opt/xa_opt_laws_verify.aln`
  - **Arm:** same rule (the taint walk treats defaults as expressions and pattern binders as fresh names)
- **`xao-opt-pattern-clause`:**
  - **File:** `tools/opt/xa_opt_rewrite.aln`
  - **Arm:** rewrites defaults as expressions, never the pattern or its types
- **`alien-opt` binder tracking:**
  - **File:** `tools/opt/xa_opt_pure.aln`
  - **Arm:** `if-some`, `when-some`, `if-match`, `when-match` are binding forms, scoped as Section 2.5.6

### 2.6 Diagnostics (exact text)

Expander (also produced by `alien-eval`'s static audit, `alien-verify` and `alien-lean`):

- `Match error: record pattern key must be a keyword symbol, got <k>`
- `Match error: duplicate record pattern key <k>`
- `Match error: malformed record field pattern <fp>, expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)`
- `Match error: record pattern default for <k> needs a binder or _ (a refutable pattern cannot follow a default)`
- `Match error: record pattern pun <fp> cannot bind <t|nil>; write (<k> name)`
- `Match error: record pattern defaults are not allowed inside an or pattern`
- `Match error: &open must end a record pattern`
- `Match error: type pattern expects (: pattern type), got <form>`
- `Match error: type pattern cannot test <T>`
- `Data error: reserved variant name <v>` (existing text, now also for `record` and `:`)
- `if-some: expected (var expr) or ((var expr) ...) with valid variable symbols` (same for `when-some`)
- `if-some: expected at most 1 else expression`
- `if-match: expected (if-match pattern expr then [else])` (`when-match`: `(when-match pattern expr body ...)`)

Checker: the rule 2, 3, 5, 7 and 8 messages quoted in Section 2.4.

## 3. Pillar B1: Effect-Polymorphic Traits

### 3.1 Grammar

```text
trait-form   ::= (trait (Trait tp ... ep ...) [:super super-spec] trait-entry ...)   ; ep ::= !name
method-hdr   ::= (m ((x T) ...) -> R [effs] [contracts])        ; effs may name ep
impl-form    ::= (impl (Trait T1 ... Tn [E1 ... Ek]) member ...)                     ; concrete
               | (impl (iparam ... [:where constraint ...]) (Trait P1 ... Pn [E1 ... Ek]) member ...)
iparam       ::= a | (a Trait ...) | !e
constraint   ::= (Trait arg ... [E ...]) | (= (Assoc c) T)                           ; Wave-T15 plus effects
E            ::= !pure | !cap | (!cap ...) | !e
```

Example:

```lisp
(trait (Store s !e)
  (store-get ((x s) (k str)) -> (? str) !e)
  (store-put ((x s) (k str) (v str)) -> s !e))

(struct Mem (m (map str str)))
(struct Disk (dir str))
(struct (Cached s) (inner s) (hot (map str str)))

(impl (Store Mem)                                    ; !e := !pure
  (def store-get ((x Mem) (k str)) -> (? str) (get (Mem-m x) k))
  (def store-put ((x Mem) (k str) (v str)) -> Mem (make-Mem (put (Mem-m x) k v))))

(impl (Store Disk !fs)                               ; !e := !fs
  (def store-get ((x Disk) (k str)) -> (? str) !fs (read-file (cat (Disk-dir x) "/" k)))
  (def store-put ((x Disk) (k str) (v str)) -> Disk !fs (progn (write-file (cat (Disk-dir x) "/" k) v) x)))

(impl (s !e :where (Store s !e)) (Store (Cached s) !e)
  (def store-get ((x (Cached s)) (k str)) -> (? str) !e
    (let ((h (get (Cached-hot x) k))) (if h h (store-get (Cached-inner x) k))))
  (def store-put ((x (Cached s)) (k str) (v str)) -> (Cached s) !e
    (make-Cached (store-put (Cached-inner x) k v) (put (Cached-hot x) k v))))

(def (lookup a !e :where (Store a !e)) ((st a) (k str)) -> str !e
  (let ((v (store-get st k))) (if v v "")))
```

`(lookup (make-Mem (map)) "k")` specializes to a pure `lookup__xat_mem`; `(lookup (make-Disk "/tmp") "k")` to an
`!fs` `lookup__xat_disk`, which a pure caller cannot call (`requires !fs`); `(Cached Disk)` is `!fs` through the
constraint (`read-file` needs `!fs-ro` and `write-file` `!fs`, both within `!fs`).

`Store` is not object safe (`store-put` returns `Self`); Section 4.1 uses an object-safe trait for `dyn`.

### 3.2 Static Rules

Trait declarations (new `src/xa_comp_traits_eff.aln`, called from `xa-tr-add-trait-1` and `xa-trmp-add-trait`):

1. The header is partitioned with the `def` header classifier (`xa-eff-token-name` / the `xa-parse-fn-tparams-loop`
   rules): an effect parameter is a `!name` that is not `!pure`, `!unique`, a capability (`xa-cap-name-valid-p`) or
   an FBIP base; duplicates are rejected; at least one type parameter is required. Effect parameters carry no trait
   constraints (`Trait error: effect parameter !e of trait <t> cannot carry trait constraints`). The two existing
   rejections become `Trait error: invalid effect parameter !<x> in the header of trait <t>` for invalid names only.
   `xa-trmp-trait-form-p` treats a trait with at least one effect parameter as a Wave-T15 trait (N = 1 included),
   so its record and metadata take the `meta2` path.
2. A method effect clause may contain only capabilities, `!pure` and the trait's effect parameters; anything else is
   `Trait error: undeclared effect variable !<x> in method <m> of trait <t>`. This closes the Section 1.4 gap for
   every trait, with or without effect parameters.
3. An effect parameter may also appear in the effect slot of any `fn` type inside a method's parameter or return
   types. The `xa-tr-parse-method` uniqueness check (`uniqueness annotation ! is not supported in the signature`)
   classifies tokens with `xa-eff-token-name` first, so `(f (fn (str) i64 !e))` is no longer misread as a
   uniqueness annotation; `!vec`-style tokens keep the error.
4. An effect parameter no method mentions is `Trait error: effect parameter !e of trait <t> is not used by any
   method`.
5. Variance: each effect parameter gets a variance by the struct rule of Wave-T11 (`xa-gtyp-effvar-tbl`), reading
   each method as a field `(fn (A2 ... An) R effs)` over its non-receiver parameters. A method effect clause and a
   returned `fn`'s effect slot are positive; a parameter `fn`'s effect slot is negative. Only positive occurrences:
   covariant; only negative: contravariant; both: invariant. The variance is stored on the trait record and in
   `meta2` (Section 9) and drives rule 12, `pack-dyn` (Section 4.4) and `dyn` subtyping.
6. **Effect normalization.** Every effect clause is compared in normal form: substitute effect parameters, flatten
   nested lists, drop `!pure` beside any capability, remove duplicates, sort by capability name; the empty set is
   `!pure`. So `(!e !io)` with `!e := !pure` is `!io`, and `(!io (!fs !io))` is `(!fs !io)`. `xa-tr-eff-same-p`
   compares normal forms; `xa-tr-norm-effs` produces them.

Impls:

7. A concrete impl takes `k` effect arguments after its `n` type targets (`k` at most the number of effect
   parameters; elements are classified by `xa-tr-cap-spec-p`, which already recognizes `!cap` and cap lists, so a
   `!vec`-style target type is never read as an effect). Missing arguments are `!pure`. A concrete impl may not use
   an effect variable: `Impl error: concrete impl of trait <t> for <ty> cannot use effect variable !<x>`. Every
   consumer of an impl head strips the trailing effect arguments before reading targets: `xa-tr-lower-impl`,
   `xa-trmp-lower-impl`, `xa-trmp-meta2-impl` (before `xa-trmp-iface-pats` / `xa-trmp-tuple-comp` compute `pats` and
   `comp`), `xa-mod-rw-cimpl-form` and the tool scanners of Section 10.
8. With the substitution `sigma` from effect parameters to the impl's effect arguments, each impl method must
   declare the normal form of `sigma(effs)` (rule 6) and use `sigma` of the trait's parameter and return types. The
   existing message stays: `Impl error: method <m> of trait <t> for <ty> declares effects that differ from the
   trait`.
9. **Parameterized impls** take the parameter list `(iparam ... [:where constraint ...])`:
   - `xa-tr-pimpl-tps` parses type parameters, effect parameters (no longer rejected) and the `:where` tail;
     `xa-tr-pimpl-hps` emits the `:where` constraints (with their effect arguments) on the header of every lowered
     `__xat_bimpl_*` template, so Pass B checks them like any constrained generic; `xa-trmp-lower-impl` does the
     same on the Wave-T15 path. `xa-trmp-iface-ivars` keeps publishing **type** variables only (slot 4 of
     `__xa_impl_meta2`, so `xa-trmp-ivars-used-p` and `xal-t15-ivars-used-p` are unchanged); the impl's effect
     parameters, the target's effect arguments and its full `:where` constraints travel in the new slot 6
     (Section 9.1).
   - Every impl effect parameter must be determined by a `:where` constraint
     (`Impl error: effect parameter !e of impl of trait <t> is not determined by a :where constraint`).
   - When an instance of a parameterized impl is selected, its effects are the normal form of its effect arguments
     after binding the constraint-determined parameters: `Eff(Store, (Cached Disk)) = Eff(Store, Disk) = !fs`.
10. Constraint shorthand on an effect-parameterized trait is rejected, in impls and in generic headers alike:
    `Type error: constraint (<a> <t>) in <ctx> must give the effect arguments of trait <t>; write :where (<t> <a> !e)`.
    Shorthand on traits without effect parameters is unchanged.
11. Coherence: effect arguments are excluded from the Wave-T15 overlap test (`xa-trmp-overlap-p` and the
    manifest-wide `xal-t15-overlap-p`), so `(impl (Store Mem) ...)` and `(impl (Store Mem !io) ...)` overlap. Hence
    the effect set of an instance is the function `Eff(Trait, Types)`. Impl records seeded from Wave-T11
    `__xa_impl_meta` (which has no effect slot) are read as binding every effect parameter to `!pure`.

Constraints and specialization (Pass B):

12. `:where (Store a E)` with a concrete `E` is satisfied, per effect parameter and by its variance (rule 5), when
    `Eff` is a subset of `E` (covariant), `E` is a subset of `Eff` (contravariant) or `Eff` equals `E`
    (invariant), all in normal form: `Type error: impl <t> for <ty> has effects <Eff> incompatible with <E> required
    by <fn> (<variance> effect parameter !<e>)`.
13. A header effect parameter named in the effect position of a trait constraint is **determined**. In each
    specialization Pass B binds it to the union of `Eff` over the constraints naming it, substitutes it in the
    specialized header (parameter types, return type, effect clause), in the typed binders and markers of the copied
    body, and drops it from the specialized header. Undetermined effect parameters (those only callbacks bind) stay
    as today. Mono keys and names are unchanged: the determined effects are a function of the constrained type
    arguments, so `lookup__xat_mem` and `lookup__xat_disk` are already distinct.
14. The abstract check copy `<fn>__xat__chk` keeps the determined parameters as declared effect parameters, and the
    method stubs of `xa-tr-stub-call` carry the constraint's effect arguments (`!e`) in their `fn` types through
    `xa-tr-stub-caps`, so the caps checker checks the template body generically: a template that calls
    `store-get` must itself declare `!e` (today's `g1` / `g2` behavior, now with a variable).
15. Default methods are copied per impl with `sigma` applied; supertrait specs pass effect arguments by position
    (`:super (Base s !e)`), extending the Wave-T15 supertrait index map (`xa-trmp-super-entry`,
    `xa-trmp-super-idxs`) with effect positions.

After Pass B every impl helper and specialization carries a concrete effect clause, so `xa-check-fn-caps-mod`,
`--caps` module bounds (`declared !io not allowed by module --caps`), negative claims and `--sandbox` run unchanged
on the rewritten program. No runtime representation changes: effect arguments are erased, as for effect-parameterized
structs.

### 3.3 Diagnostics (exact text)

The rule 1, 2, 4, 7, 9, 10 and 12 messages above; plus, for `alien-verify` and `alien-lean` (Section 10.1):
`Impure trait instance: <t> for <ty> binds !<e> to <Eff>; only pure instances are verified` (verify) and
`Trait error: instance <t> for <ty> is effectful (<Eff>) and cannot be extracted` (lean), both raised only when a
requested target reaches that instance.

## 4. Pillar B2: Object-Safe `dyn` Existentials

### 4.1 Grammar

```text
type      ::= ... | (dyn dyn-spec)
dyn-spec  ::= Trait | (Trait E ... assoc-bind ...)
assoc-bind::= (= (Assoc) T)
expr      ::= ... | (pack-dyn dyn-spec expr)
```

A `dyn` method call is an ordinary trait method call whose receiver Pass B types as `(dyn ...)`:

```lisp
(trait (Source s !e)
  (read-key ((x s) (k str)) -> (? str) !e))

(impl (Source Mem)
  (def read-key ((x Mem) (k str)) -> (? str) (get (Mem-m x) k)))

(impl (Source Disk !fs)
  (def read-key ((x Disk) (k str)) -> (? str) !fs (read-file (cat (Disk-dir x) "/" k))))

(def total ((xs (list (dyn (Source !fs)))) (k str) (acc i64)) -> i64 !fs
  (if (null xs) acc
      (total (cdr xs) k (+ acc (len (or (read-key (car xs) k) ""))))))

(def main () (!io !fs)
  (print (total (list (pack-dyn (Source !fs) (make-Mem (map "k" "abc")))
                      (pack-dyn (Source !fs) (make-Disk "/tmp")))
                "k" 0)))
```

`!e` occurs only in method effect clauses, so it is covariant, and `(pack-dyn (Source !fs) (make-Mem ...))` is
accepted because `Eff(Source, Mem)` (`!pure`) is a subset of `!fs`.

### 4.2 Object Safety

Checked in Pass A, once per trait named by a `dyn` type or `pack-dyn` anywhere in the unit (new
`src/xa_comp_traits_dyn.aln`; Section 2.5.0 explains why Pass A rather than Pass B). Each failure is
`Trait error: trait <t> is not object safe: <reason>`, with these reasons:

- **O1: exactly one type parameter:** `it has <n> type parameters (dyn needs exactly one)`
- **O2: every method dispatches on `Self` in its first parameter (`xa-tr-disp-idx` is 0):** `method <m> does not take Self as its first parameter`
- **O3: `Self` occurs nowhere else in any method signature, at any depth (no binary `Self`, no returned `Self`, no `(list s)` argument):** `method <m> mentions Self outside its receiver`
- **O4: every supertrait is object safe; its methods are included:** `supertrait <s> is not object safe`
- **O5: methods have no type parameters of their own (true by construction: the method record has no such slot):** n/a

An associated type used by a method signature must be bound in the `dyn` type:
`Type error: (dyn <t>) must bind associated type <A> used by method <m>; write (dyn (<t> (= (<A>) T)))`.
Effect arguments follow Section 3: missing ones are `!pure`; `!dyn` is
`Type error: !dyn is not an effect argument of (dyn <t>)`; effect variables are allowed when the enclosing
`def` header declares them. Contracts and default methods are allowed (the thunk calls the impl helper, which
carries the contracts). Unique (`!`) and borrow (`&`) annotations are already banned in trait signatures.

### 4.3 Representation

- **(a) closure record: one receiver-capturing closure per method:**
  - **Per pack:** N closures + 1 vector
  - **Per call:** field read + `funcall`
  - **Static story:** an existing effect-parameterized struct of `fn` fields (Section 1.5)
  - **Verdict:** Rejected: N + 1 allocations per pack.
- **(b) shared vtable `#(tag vt self)`:**
  - **Per pack:** 1 vector, plus a shared `vt`
  - **Per call:** 2 reads + `funcall`
  - **Static story:** needs a module-level value holding closures
  - **Verdict:** Rejected: Alien has no top-level value definitions (`defvar` is `strictly pure; defvar is not supported`), so `vt` would be rebuilt per pack.
- (c) **inline vtable `#(tag self th1 ... thN)`**:
  - **Per pack:** 1 vector of N + 2 slots
  - **Per call:** 1 read + `funcall`
  - **Static story:** thunks are top-level functions, whose references are static closure objects (`xa-clo-lbl-of`, `xa-be-x64-clo-lbl`: `xclo_*` / `xclo:*`), so no closure is allocated
  - **Verdict:** **Chosen** (Decision B8).
- **(d) pair `(self . vt)`:**
  - **Per pack:** 1 pair
  - **Per call:** 2 reads
  - **Static story:** a pair is a list: `pairp`, `cons` patterns and list printing would see it
  - **Verdict:** Rejected.
- **(e) a new tag or header kind:**
  - **Per pack:** 1 object
  - **Per call:** 1 read
  - **Static story:** all 8 tags are in use; every GC, backend, JIT, ir-verify and air-eval kind table changes
  - **Verdict:** Rejected (non-goal: zero new runtime tags).

Layout and invariants of (c):

- Slot 0 is the struct tag symbol `__struct_ dyn:<t>` (the trait's lowercase, module-qualified name after a space).
  A spec that binds associated types appends `|<bindings>`. A trait name that this spelling could not split back
  (empty, `|`-led, or holding `|(`, since a symbol may contain any byte) is written length-prefixed as `|<len>:<t>`,
  so the nominal is injective in the trait and its bindings (`xa-trdyn-nom-name`); `alien-eval` writes the same tag
  for an unbound spec. The space makes the type unnameable: `xa-chk-user-type-name` already delegates to
  `xa-rec-chk-decl-name`, which rejects space-led type names for structs, data and aliases, and
  `xa-typ-vec-struct-spec` refuses a `(vec '__struct_ dyn:... ...)` literal in user code (`Type error: dyn values are
  built only by pack-dyn`).
- The struct exists only as metadata: Pass A emits one internal `(__xa_struct_meta " dyn:<t>" ...)` record per unit
  and **no** `make-` constructor, `-p` predicate or accessor `defun`, so no user-visible or linkable symbol is
  generated; `xa-xif-pick` never selects it for XIF1, so two XAO units that both use `(dyn t)` never publish
  duplicate struct metadata or symbols (each importer synthesizes its own from the trait metadata).
- Slot 1 is the receiver. Slots 2 .. N+1 are the thunks in canonical order: a **depth-first pre-order** walk of the
  trait and its supertraits, with first-visit de-duplication. `order(T)` is `T`'s own methods in declaration order,
  then, for each supertrait `S` in `:super` order that the walk has not visited yet, `order(S)`. In a diamond
  (`A :super B C`, `B :super D`, `C :super D`) the order is `A, B, D, C`, so `D`'s methods appear once. The order is a
  function of the trait declarations alone, so every unit agrees on it.
- The value is an ordinary immutable plain vector: GC rooting, write barriers (none: it is initialized at
  allocation), forwarding and constant freezing are the vector rules; it allocates through `h.vec.new` like any
  vector literal. No JIT code is generated at run time, so `--sandbox`, `--safe-jit` and W^X are unaffected, and
  AArch64 needs no backend change.
- Entry and return guards for a `(dyn ...)` parameter are the inline struct header test (`__xa_plain_vec_p`, length
  N + 2, slot-0 tag) that `xa-air-l-cmod-struct-guard-expr` builds from the struct metadata, so a forged value
  reaching a typed boundary under `--no-typecheck` is a `Runtime type error`, and a forged slot that is not a
  closure fails in `rt_call_clo` with the existing "not a function" error: memory safe. Effect guarantees, as for
  every effect-parameterized struct, rest on static typing.
- Printing (`print`, `str`, `format-sexp`) shows the underlying vector; the text is not specified beyond being
  identical in the compiler and `alien-eval`.

### 4.4 Typing

- Checker term: the effect-parameterized nominal `" dyn:<t>"` applied to the effect arguments and associated-type
  bindings, encoded as a Wave-T11 effect-parameterized struct instantiation, with the variance of Section 3.2 rule
  5. Hence `(dyn (Source !pure))` flows into `(dyn (Source !io))` because `!e` is covariant; in a trait with a
  callback method `(each ((x s) (f (fn (str) i64 !e))) -> i64 !e)` it is invariant, which is what stops an `!io`
  holder from passing an `!io` callback into a pure instance's thunk.
- `(pack-dyn spec e)`: Pass B types `e` with its local inferencer; the type must be a concrete impl target `C`
  (or, inside a template, a constrained type parameter; the check copy types the pack abstractly and each
  specialization sees a concrete `C`): `Type error: pack-dyn needs a statically known receiver type for trait <t>;
  annotate the operand`. Then, per effect parameter, by its variance: `Eff` a subset of the spec's `E` (covariant),
  `E` a subset of `Eff` (contravariant) or equal (invariant), in normal form:
  `Type error: pack-dyn: impl <t> for <c> has effects <Eff> incompatible with (dyn <spec>) (<variance> effect
  parameter !<e>)`. And every associated type the spec binds must equal the impl's binding:
  `Type error: pack-dyn: impl <t> for <c> binds <A> to <T1>, but (dyn <spec>) requires <T2>`. The receiver is
  sealed, so its conversion is not an `any` cast and no negative claim it owes is erased (it is only ever handed
  back to the thunks, which re-assert `C`).
- No implicit coercion: a value of type `C` passed where `(dyn ...)` is expected is
  `Type error in <fn>: expected (dyn <spec>), got <c>; write (pack-dyn <spec> ...)`. A cast from `any` into a `dyn`
  type is rejected for every effect argument (`dyn` types always carry a positive claim), using the existing
  effect-claim cast rule.
- Opacity: `at`, `vec-ref`, `nth`, `elt`, `put`, `vec-set`, `equal`, `eq`, use as a map key and `vec`/`list`
  destructuring or non-`dyn` type patterns (Section 2.4 rule 3) on a `dyn` value are rejected:
  `Type error in <fn>: dyn values are opaque; call a trait method of <t>`. The checks are one-line delegating arms
  in `xa-gtyp-eval-vecref`, `xa-gtyp-eval-vecset`, `xa-ref-vecset-seal` and the `equal`/`eq` arm of
  `xa-gtyp-eval-bi-poly`, calling `xa-trdyn-opaque-chk`. The compiler's own reads go through the `__xa_dynm` and
  `__xa_dynself` markers, which `xa-gtyp-eval-uniq` types before (and instead of) evaluating the wrapped
  `__xa_b_vec-ref`, so the check never fires on them. Without static typing these operations behave as on any
  vector; nothing unsafe follows, because effects are a static property.
- `--strict-types`: `(dyn ...)` is a precise type; no `any` appears in user-visible positions (the receiver slot is
  internal and unnameable).

### 4.5 Lowering

Per dyn nominal and impl type `C` packed in a unit, Pass B emits one private thunk per slot method `m` (z-encoded
names under the reserved `__xat_` prefix). Its effect clause is the method's own, `sigma_C(effs(m))` in normal form,
not the impl's whole effect set:

```lisp
(def- __xat_dyn_<t>_<c>_<m> ((d (dyn (<t> <Eff>))) (x2 A2) ...) -> R <sigma_C(effs(m))>
  (<impl-helper-of-m-for-C> (__xa_uniq nil (__xa_b_vec-ref d 1) nil '(__xa_dynself <C>)) x2 ...))
```

- The thunk's first parameter has the packed nominal's type, so the thunk is keyed by that nominal too. The name
  above is the one for the plain nominal of `m`'s own trait `t`; any other nominal (a subtrait's `(dyn S)` reaching
  a supertrait method, or a spec that binds associated types) prefixes its z-encoded name,
  `__xat_dyn__<nominal>_<t>_<c>_<m>`. Without it, packing one receiver into `(dyn S)` and `(dyn t)`, or into
  `(dyn t)` and `(dyn (t (= (A) i64)))`, shared one thunk whose entry check refused the second nominal's values
  (`Runtime type error`). A z-encoded component is never empty and never holds `_`, so the two forms cannot meet.
- Two receivers can still share a type component `<c>`: the `_` joins let `(pair list (list bool))` and
  `(pair (list list) bool)` both read `pair_list_list_bool`, and a printed-form argument such as the parameter list of
  `(fn (bool) list)` reads like a struct named `|(bool)|`. The thunk table therefore maps each thunk name to the
  canonical key of the receiver it was built for, and a second receiver with another key fails closed with
  `Impl error: pack-dyn receivers <C1> and <C2> both generate <thunk>`, as `xa-tr-enqueue` does for direct calls,
  instead of calling the first receiver's impl on the second one's value.
- `pack-dyn` lowers to `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:<t>| e __xat_dyn_<t>_<c>_<m1> ...) nil
  '(__xa_dynpack <spec> <C>))`, carrying the receiver type `C` that Pass B inferred. `xa-trdyn-eval-pack` gives the
  checker the `(dyn spec)` result type without the struct-literal path: it evaluates the receiver `e` (slot 2 of the
  wrapped `__xa_b_vec`) through `xa-gtyp-eval` and checks it against `C` like an argument against a parameter
  (Pass B's local inference is re-checked, never trusted), and it bypasses only `xa-typ-vec-struct-spec` (which
  would refuse the reserved tag) and the thunk slots (top-level function references it already knows).
  `xa-trdyn-eval-dynm` and `xa-trdyn-eval-dynself` likewise type the receiver `d` (`__xat_d`, or the thunk's `d`
  parameter) with `xa-gtyp-eval` and check its static type against the marker's `(dyn (<t> E))` / `C` directly,
  bypassing only `xa-trdyn-opaque-chk` for the wrapped `__xa_b_vec-ref`.
- **Caps.** The thunk references inside a `__xa_dynpack` marker are first-class uses of possibly effectful
  functions. The caps checker treats them as effect-tracked escapes: one `__xa_dynpack` arm in
  `xa-fncap-check-escfns` and in `xa-fncap-mark-targs-clo-ok` accepts them, so packing an effectful impl (`Disk`)
  **never requires `!dyn`** and the pack site itself pays no effect (it only allocates). The thunks do escape as
  first-class values inside the `dyn` vector, so, exactly as for an effectful closure stored in a closure-record
  struct today, **the module's ` ?xe ` flag (published as `EFF_ESCAPE 1`) is set whenever any packed thunk has a
  non-empty effect mask**; a module that packs only pure instances leaves it clear. This is what keeps a thunk read
  out of a `dyn` value through untyped code sound: a pure function that receives the value as `any`, reads a slot with
  `vec-ref` (the opacity rule cannot see an `any`) and `funcall`s it is a dynamic call in a module with escaping
  effectful closures, so it needs `!dyn` (`xa-fncap-pass2-loop` with `has-ee`); across units, the linker's existing
  rule in `xal-verify-cap-links` (`Link error: cannot link pure dynamic closure call with escaping effectful closure`)
  rejects a `PURE_IND_CALL` unit linked with the packing unit's `EFF_ESCAPE`. The effect is paid at each call: a method call `(m d x ...)` with `d : (dyn (<t> E))`
  becomes
  `(let ((__xat_d d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xat_d <2+i>) nil '(__xa_dynm <t> <i> <E>)) __xat_d x ...))`,
  and the caps checker treats a `funcall` whose callee is a `__xa_dynm` marker as a call with declared effect
  `sigma_E(effs(m))` (one arm next to the stub handling of `xa-tr-stub-call`). Such a call is effect-tracked, so it
  needs no `!dyn`, and it is never counted as a pure indirect call (the `PURE_IND_CALL` flag, ` ?xi `, is unaffected).
  Any other untyped `funcall` in the same module keeps today's `!dyn` requirement.
- The generic checker types the `__xa_dynm` marker as the method's `fn` type instantiated at `E` and checks that `E`
  matches the static type of `__xat_d` (a mismatch is an internal error: Pass B's local inference is re-checked,
  never trusted).
- Impl helpers referenced by thunks are the published `__xat_impl_*` names of the impl metadata (or, for a
  parameterized impl, its specialization under the Wave-T15 template-transport rules). Thunks are module-private
  (`def-`), so two units that pack the same `(t, C)` emit separate thunks under their own object prefixes; their
  `dyn` values are interchangeable because layout and slot order depend only on the trait.
- Per call: one slot read, `funcall` of a static closure, the thunk's struct header test on `d` (an indirect call
  site gives the closed-world pass nothing to prove, so the guard stays) and the impl helper's own entry guard;
  Section 12.3 measures it against a monomorphized call.
- `-O1 == -O2 == GC64K`: no `-O2` rule inspects `dyn` values; a thunk is an ordinary `def-` (inlinable when the
  call site is a known pack, through the existing AIR-H inliner only).

## 5. Pillar C1: Lexical Read-Only Borrows

### 5.1 Grammar and Reservation

```text
param-type ::= ... | (&vec T) | (&vec T N) | (&map K V) | (&record field ...) | &vec | &map | &strbuf
             | &i64-vec | &f64-vec | &f32-vec | &i32-vec | &u8-vec | (&f64-vec N) | ... (each packed kind)
```

- The accepted spellings are exactly those `xa-type-unique-base` accepts for `!`, with `&` in place of `!`.
  `(&record ...)` is recognized by `xa-rec-type-p` (`src/xa_comp_rec.aln`) beside `(!record ...)`.
- Only as the top-level type of a `def` / `def-` parameter, at top level or inside `(module ...)`. Impl members are
  trait methods whose signatures come from the trait, and trait signatures ban `&` (below), so `&` never appears in an
  impl body. Elsewhere: `Type error: borrow annotation & is only allowed at the top level of a def parameter`
  (returns, `let`/`bind` binders, struct and ADT fields, record fields, container elements, unions, `&rest`
  parameters). Lambdas: `Type error: borrow annotation & is not supported in lambda/bind`. Trait method signatures:
  `Trait error: borrow annotation & is not supported in the signature of method <m> of trait <t>`.
- `xa-chk-user-type-name` (which already rejects a leading `!` and delegates to `xa-rec-chk-decl-name`) also rejects a
  leading `&`: `Struct error: type names may not begin with &` (a bare `&strbuf` annotation is read as a struct name
  today; no such name exists).
- Public `def`s may take `&` parameters: host-supplied arguments are shared values, which a borrow accepts.

### 5.2 Static Rules

Erasure: `xa-gtyp-raw-eval` evaluates `(&vec T)` as `(vec T)` (an arm beside the `!` arm), `xa-norm-type-in` maps it
to the base code (`"vec"`, `"map"`, `"strbuf"`, `rec:<canon>` ...), and entry guards are the base type's guards. So
`&` costs nothing at run time and changes no generated code apart from the rules below being checked.

**Uniqueness-table encoding and caller separation.** `xa-parse-param-uniques` gives each parameter slot a base string
(`!`), `(bor . base)` (`&`) or nil. Every consumer that today asks "is this slot unique" tests `(stringp slot)`, not
"non-nil", so a borrow slot is never mistaken for a unique one: `xa-uq-any-nonnull-p` (which feeds the first-class
rejection `xa-uq-chk-fn-val` and the host-callable rejection `xa-jit-export-uniq-loop`) and `xa-xao-pu-mask` (which
feeds `UNIQ_EXPORT`) both change to `stringp`, so a `&` slot never reaches `UNIQ_EXPORT`, never makes a public `def`
host-uncallable and never forbids first-class use. The module fast-skip (`xa-uq-scan-funs-uses-p`,
`xa-uq-scan-exprs-p`) also triggers on `&` slots, so borrow rules run whenever a `&` parameter exists.

**Callee rules** (new value kind `(ubor base uid name)` in `src/xa_comp_borrow.aln`, consulted from thin arms in
`xa-uq-eval-call`, `xa-uq-sym-readable-ent`, `xa-uq-eval-form`, `xa-uq-join-vals`, the `ro-arg` continuation and the
return check of `xa-uq-check-funs-fast`):

1. A borrowed parameter `b` may appear only in borrow positions: the read-only builtin slots the `!T` checker already
   borrows (`xa-uq-ro-1arg-p`, `xa-uq-ro-2arg-p`, the 3- to 5-argument readers in `xa-uq-eval-call`, the first two
   arguments of `map-get-or` / `get-or` / `vec-get-or`, `xa-uq-fresh-ro-p` producers, all of whose `ro-arg` frames
   accept a `ubor` value), a `cc-borrow` read, and a `&` parameter slot of a user function (re-lending).
2. **Capture first.** `xa-uq-sym-readable-ent` checks `(< vuid (xa-uq-env-lamfloor env))` before it returns
   `'shared` for a `ubor` read, so a read inside a `lambda` body is a capture even in a borrow position.
3. Anywhere else it is an error, `Borrow error: borrowed parameter <b> of <fn> cannot <verb>`, with `<verb>` one of
   `be returned` (as the function result, through `return-val`, inside `values` or as a value arm of `and` / `or`,
   whose result can be `b` itself), `be stored in <ctor>`, `be captured by a closure`,
   `be passed to non-borrowing parameter <i> of <g>`, `be updated by <op>`, `be assigned` (`b` as the target of
   `__xa_setq`), `be stored by assignment` (`b` as the value of `__xa_setq` to any variable) and
   `be bound to the unique binder <y>` (`((y (!vec T)) b)`).
4. `let` / `let*` binding `b` to a plain binder (or a join with a borrowed arm) makes the binder a borrowed alias under
   the same rules; `xa-uq-join-vals` of a `ubor` with anything is `ubor`.
5. Element reads are unrestricted: the spine of a unique container is what in-place updates mutate, and its elements
   are shared values.
6. The borrow-read set is exactly the set the `!T` checker already relies on to return values that never alias the
   argument's storage (otherwise a later in-place update of an owner would be observable today). Workstream C1 adds
   one regression per entry that updates the owner in place after the read and compares the earlier result.
   Zero-copy views not in that set (for example `slice`) are escapes under rule 3.

**Caller rules:**

7. An argument in a `&` slot is evaluated in borrow mode (`borrow-p = (symbolp a)`, as `xa-uq-eval-ro-args` does) and
   joins the call's borrow set, so `xa-uq-check-borrows` rejects a sibling argument that consumes, updates or passes
   the same variable to a `!` slot (existing message: `Uniqueness error: cannot consume borrowed unique variable <v>
   in sibling argument`). For a user function this needs a new `chk-borrows` frame pushed by `xa-uq-eval-fn-args`
   (today only builtin read-only calls collect borrows), so `(f v (vec-set v 0 9))` is rejected. Two `&` slots may
   lend the same variable.
8. A borrowed `!T` variable stays live and owned after the call; a borrow inside a loop does not count as consuming
   an outer variable. A fresh unique argument (a non-symbol expression) in a `&` slot is a temporary consumed by the
   call. A shared value of the base type passes as is.
9. A function with `&` parameters may escape as a first-class value: an unknown caller treats the slot as an ordinary
   parameter, which consumes its argument, which is sound because the callee never stores it.

Soundness: by rules 1 to 6 no reference to a borrowed container's storage outlives the call, and by rule 7 nothing
mutates it during the call, so the caller's next in-place update is unobservable. `alien-verify` and `alien-lean`
erase `&` to the base type, which is exact for value semantics.

### 5.3 Lowering, FBIP and the `-O2` Inference

- No AIR change. A borrowed parameter is never in `xa-air-l-uniq-param-map` (it is not `!`), so it is never an FBIP
  owner; the caller's owner map is unaffected by lending.
- `xa-o2-param-mlin-p` / `xa-o2-param-rlin-p` (`src/xa_comp_o2_noalloc.aln`) return nil for a `&` parameter, and
  `xa-o2-mlin-init-flags` (`src/xa_comp_o2_fbip.aln`) filters `&` parameters out of its candidate set, so the `-O2`
  inference can never pick an in-place routine for a borrowed value.

## 6. Pillar C2: Branch-Merge FBIP

### 6.1 Diagnosis

For `(strbuf-push-str! (if c out (strbuf-push-byte! out 44)) <alloc-arg>)` the uniqueness checker proves the
target unique (`xa-uq-join-vals` of two arms that consume `out`), but lowering chooses the routine from the target
expression alone: `xa-air-l-eval-call-planned` takes the `rt_fbip_*` label from `xa-air-l-fbip-upd-lbl` only when
`xa-air-l-uniq-expr-base` returns a kind, and at `5b491e922` that function recognizes a bare `!T` owner, a
`__xa_uniq` initializer, a fresh constructor, a `!T`-returning module function and an update chain, but no join. The
`if` therefore lowers to `rt_b_strbuf_push_str`, which copies the whole buffer each iteration (Section 1.6: 3.55 s vs
0.01 s for 200k pushes). The allocating sibling argument is irrelevant: the label is fixed before AIR-H
optimization, a non-allocating sibling (`strbuf-push-byte!` with `65`) is defeated the same way (1.07 s), and a GC
between the target and the call can only make a runtime writability guard fall back, never change the label. The
same cause covers `put` on `!map` (`rt_b_put`), `vec-set` on `!vec` through `cond` or `let` (`rt_b_vec_set`) and
packed updates through an ADT `match` (`rt_b_i64_vec_set`). A second, runtime cause applies to boxed `!vec` only:
`rt_fbip_vec_set` updates in place only inside the nursery window, so a promoted vector is copied on every update.

### 6.2 Prerequisite: `18db3f48c`

Commit `18db3f48c` (`perf/air-fbip-if-join-unique-r16`, in review at the v3 base and on `main` through `bc87b4c2d`) fixes both causes with exactly the walk this
design needs: `xa-air-l-uniq-expr-base` delegates to `xa-air-l-uniq-walk`, which accepts a join when every value arm
yields the same unique kind, requires catch-all `cond` / `case` clauses, treats `error`, `__xa_contract_fail` and
`return-val` as diverging, shadows `let` binders, never enters `lambda`, `with-arena`, `catch-return` or a
`cc-borrow` read, and adds `rt_w1s_fbip_vec_set_old` for old-space boxed vectors behind the `rt_rem_slot` barrier.
Its tests (`tests/regress/r16_fbip_if_join*`, `r16_fbip_vec_old_barrier`,
`tests/compiler/r16_fbip_if_join_airl_test.aln`) become part of this wave's gate. Pillar C2 starts only after that
branch is merged to `main` (rebased from its `9247f4b86` parent); if it is still unmerged when C2 starts, C2 rebases
it unchanged and carries its review.

### 6.3 Wave-T18 Additions

1. **`mv-let` arms.** `xa-air-l-uniq-form-step` gains an `mv-let` arm (its value is the last body form; its binders
   shadow as plain names, matching the checker, where `mv-let` binders are always shared). This is what makes
   record-pattern arms (Section 2.5.2), variable-binding `or` patterns (`xa-mac-or-bind-once`) and multi-binding
   `if-some` transparent to the walk.
2. **Typed-match fallthrough.** A typed match ends in `(__xa_b_error "Match failure")`, which the walk already treats
   as diverging, and its `__xa_mexh` marker is a 4-slot `__xa_uniq` with a nil base and a non-`cc-borrow` third
   slot, which the walk enters. So an exhaustive typed match whose arms all return the owner updated in place is a
   unique join with no further change. Untyped non-ADT matches without a catch-all keep their `nil` fallthrough and
   stay copying, consistently with the checker, which joins that `nil` as `'shared`; so do `when` / `unless`.
3. **`map`-literal freshness parity.** `xa-uq-fresh-prod-type` treats a non-empty `(map k v ...)` literal as fresh, but
   `xa-air-l-uniq-fresh-base` accepts only zero-argument `map` / `make-map`. The lowering accepts every even-arity
   `map` literal, so a join of two fresh literals, `(put (if c (map ':a 1) (map ':z 2)) ':b i)`, is a unique producer
   through the walk and selects `rt_fbip_map_put`.
4. **`-O2` linear inference through joins.** `xa-o2-mlin-self-arg-k` and `xa-o2-rlin-self-pass-p` accept a
   self-recursive argument that is a join (`if`, catch-all `cond` / `case`, `let` / `let*`, `progn`) whose every value
   arm is the active parameter itself or an update chain on it, with the same catch-all and divergence rules as the
   walk. The join's test, every non-target subexpression (keys `k`, values `v`, `let` right-hand sides) and every arm
   expression other than the target are returned in the check list, so the existing linearity scan proves none of
   them mentions the parameter; `has-reuse` becomes true only when at least one arm actually updates the active
   parameter (an `if` whose arms both pass it through unchanged reuses nothing). Anything else keeps today's answer.
   This lets unannotated `map-put` / `reverse` loops through `if` keep `rt_fbip_map_put` / `rt_fbip_reverse` at
   `-O2`.
5. **Out of scope, stated.** `!map` updates through a join select `rt_fbip_map_put`, but the runtime still path-copies
   HAMT nodes older than the root (`own_lo = m + 1` in `rt_fbip_map_put`), because a unique map may share subtrees
   with the persistent map it was derived from; reusing old nodes needs a per-node ownership bit (Section 15).

Every addition keeps `-O1 == -O2 == GC64K` values and errors, and the `tests/compiler` label test is extended with
the four new shapes at `-O1` and `-O2` plus `alien-ir-verify`.

## 7. Pillar C3: Heterogeneous List Negative-Claim Closure

### 7.1 Root Cause

`xa-gtyp-mk-het-list` drops all element types when any element is not closed, and `xa-gtyp-het-closed-p` reports
every function type as not closed. A literal `(list 1 pure-g)` is therefore the element-less `("h" "list")`, which
`xa-gtyp-eff-claim-pol-p` reads as owing nothing, so `xa-gtyp-read-neg-chk` lets `car` / `cdr` / `cadr` / `nth` /
`elt` return `any`, and `(funcall x io-cb)` hands `pure-g` an impure callback (Section 1.7). Vectors are not
affected because `(vec ...)` keeps per-slot types (`("h" "vec" ...)`).

### 7.2 Fix

- `xa-gtyp-mk-het-list` computes, alongside `ds`, the distinct element types that owe a negative claim
  (`xa-gtyp-eff-claim-neg-p`, at any depth). When `ds` would be dropped and that set `obl` is non-empty, the literal
  types as `("h" "list" nil obl)`. A list with no obligated element is unchanged, so `(list 1 inc)` and every
  closed-element literal keep today's types.
- `obl` is read by the effect-claim walkers: the `"h"` arm of `xa-gtyp-eff-claim-pol-p` pushes slot 3 with the
  **current polarity `pos`** (exactly as it pushes slot 2 through `xa-gtyp-claim-push-pol`), so the element-less list
  now owes the obligation, and `xa-gtyp-any-neg-p`, `xa-gtyp-erase-neg-p` and `xa-gtyp-join-keep-neg` see it.
  `xa-gtyp-het-closed-p` returns nil for an `"h"` term whose slot 3 is non-nil, so a literal that nests an obligated
  list is itself element-less and collects the nested obligation into its own `obl` (`xa-gtyp-eff-claim-neg-p` sees
  it through slot 3).
- **Every `"h"` rebuilder preserves slot 3.** The complete list at the base commit, each of which today rebuilds
  `("h" "list" ...)` from slots 0 to 2 only:

  - **`xa-gtyp-strip-vec-tp-ev`, `xa-gtyp-strip-vec-tp-cont`, `xa-gtyp-strip-vec-tp`:**
    - **File:** `src/xa_comp_types_unify.aln`
    - **Rebuild:** element-less and element-typed rebuilds during type-parameter stripping
  - **`xa-gtyp-resolve-cont`:**
    - **File:** `src/xa_comp_types.aln`
    - **Rebuild:** substitution lookup
  - **`xa-gtyp-bot-fill-ev`, `xa-gtyp-bot-fill-cont`:**
    - **File:** `src/xa_comp_types_unify.aln`
    - **Rebuild:** bottom filling
  - **`xa-gtyp-eval-append`:**
    - **File:** `src/xa_comp_types_join.aln`
    - **Rebuild:** `append` result (union of the operands' `obl`)
  - **`xa-gtyp-quote-flat-list`, `xa-gtyp-quote-join-elem`, `xa-gtyp-quote-cont`:**
    - **File:** `src/xa_comp_types_join.aln`
    - **Rebuild:** quoted list literals (empty `obl`, but the slot is carried when present)
  - **`xa-gtyp-het-list-join`:**
    - **File:** `src/xa_comp_types.aln`
    - **Rebuild:** branch joins (union of both sides)
  - **the `reverse`, `cons`, `cdr` arms of `xa-gtyp-eval-bi-poly-cxr` / `xa-gtyp-eval-bi-poly-seq`:**
    - **File:** `src/xa_comp_types_bipoly.aln`
    - **Rebuild:** list builders

  A self-test (`t18c_hetlist_rebuilders`) enumerates every `(list "h" ...)` construction in `src/xa_comp_types*.aln`
  by a source scan and fails if one is not in this table, so a new rebuilder cannot silently reopen the hole.
- Reads: `xa-gtyp-read-neg-chk` already wraps the `cxr` and sequence buckets, so `car`, `cdr`, `cadr`, `cddr`,
  `nth` and `elt` of an obligated list are rejected with the existing message (`<op> cannot type an element of list
  (heterogeneous), which holds a value owing an effect obligation (give it a precise type, or read a struct field
  with a literal index or its accessor)`). The higher-order builtins (`xa-gtyp-eval-ho-bi-core`: `map`, `filter`,
  `fold`, `for-each` and the rest of its bucket) and `apply` (`xa-gtyp-chk-apply-unk-callee`) route an obligated
  list argument through the same check. `match` `cons` / `list` patterns expand to `__xa_b_car` / `__xa_b_cdr`
  and are covered by the `cxr` bucket.
- Escape hatch: an expected type. A literal checked against a declared element type, such as a binder
  `((xs (list (or i64 (fn ((fn (i64) i64 !pure)) i64)))) (list 1 pure-g))`, never forms an `"h"` term, and reads
  give the declared union, which keeps the claim.
- `docs/internals.md` drops the Known Issue in the same commit (rule 3 of the doc-sync rules) and the
  `verification-and-security.md` claim table gains the closed case.

## 8. Pipeline Placement

1. Read: no reader change (`:`, `&vec`, `dyn`, `pack-dyn`, `if-some` and keywords are ordinary symbols).
2. User macros (`xa-expand-user-macros-*`): updated per Section 2.5.7 (pattern binders are lexical, defaults are
   expressions); `lib/macros.aln` keeps `if-let` / `when-let`.
3. Module flattening: `dyn` specs, `pack-dyn` specs, impl effect arguments and `:where` effect arguments are
   qualified like trait names (`xa-mod-rw-cimpl-form`, `xa-mod-rw-pimpl-form`, `xa-mod-rw-hdr-tcon`).
4. `xa-ref-desugar`: `xa-ref-param-head-p` learns the `&` heads and `dyn`, so refinement never misreads them.
5. Pass A (`xa-tr-pass-a`): trait effect parameters, method effect validation, impl effect arguments, coherence
   without effects (Section 3.2 rules 1 to 11), through `xa_comp_traits_eff.aln`; object safety and the `dyn` struct
   metadata and `stbl` seeds of Section 2.5.0, through `xa_comp_traits_dyn.aln`.
6. `xa-expand-type-aliases-lim`: `dyn` and `&` types inside aliases expand like any type (an alias may not hide a
   `&` type: `&` is only legal at the top of a parameter, checked after expansion).
7. `xa-mac-expand-top-loop`: record and type patterns, typed matches and the four binding forms
   (`xa_comp_mac_pat.aln`), emitting the Section 2.5.1 markers.
8. Pass B (`xa-tr-pass-b`): constraint effects, determined-effect substitution (including the quoted types of
   pattern markers), `pack-dyn`, thunks and `dyn` call rewriting (`xa_comp_traits_eff.aln`,
   `xa_comp_traits_dyn.aln`).
9. Scan, `&rest` lowering, `xa-check-fn-caps-mod` (`__xa_dynm` calls are effect-tracked), `xa-check-unique-mod`
   (borrows, `xa_comp_borrow.aln`), shake, `xa-check-caps-mod`.
10. `-O2` precheck and transforms (`xa_comp_o2_fbip.aln` join awareness).
11. Generic checker (`xa-gtyp-check-mod-lim`): typed-match analysis and binder types (`xa_comp_match_ty.aln`), `dyn`
    terms, opacity and variance, `&` erasure, heterogeneous-list obligations.
12. `xa-strip-let-ann-mod` removes every marker; AIR lowering with the `18db3f48c` walk plus the Section 6.3 arms.

Fast paths keep compile time flat for programs using none of the features: Pass A/B keep their `need` gate
(`xa-tr-needs-p` gains `pack-dyn`, `dyn` and effect-parameter tokens in trait headers); the pattern expander adds one
head comparison per compound pattern; the checker runs `xa-mty-*` only on `__xa_mexh` / `__xa_mty` / `__xa_mfld` /
`__xa_nn` markers and `xa-trdyn-*` only on `__xa_dyn*` markers; the borrow arms run only when `xa-parse-param-uniques` saw a `&` slot.

## 9. XIF1 and XAO Separate Compilation

### 9.1 Interface Records (XIF1)

- **Feature marker.** A unit that declares an effect-parameterized trait or impl, or exports a signature mentioning a
  `dyn` or `&` type, emits `(__xa_xif_feat "t18")` after `(__xa_xif_feat "t15")` (a Wave-T18 unit always carries
  both). The validators that accept it: the compiler's `xa-trmp-valid-meta-p` and `xa-xao-chk-ifitems`; the linker's
  `xal-xif-valid-meta-p`, whose `__xa_xif_feat` arm (today exactly `(equal m "(__xa_xif_feat \"t15\")")`) accepts the
  two exact texts; and the new `tools/link/xa_xao_t18.aln`. A pre-Wave-T18 linker rejects `"t18"` as it rejects
  `"t99"`, so stale tools fail closed. Every other unit keeps byte-identical XIF1 and XAO text (a harness check over
  the regress corpus).
- **`__xa_trait_meta2`** has 8 elements today (head, trait, `Disp`, type parameters, methods, supertraits, associated
  types, defaulted methods). It gains an optional **9th element** (index 8), `(:eff ("!e" ...) (<variance> ...))`:
  the trait's effect parameters in header order and their variances (`co`, `contra`, `inv`, Section 3.2 rule 5),
  present exactly when there is at least one effect parameter. `xal-t15-trait2-members` and `xal-t15-trait2-p` accept
  length 8 or 9 (9 only with the `t18` marker in the same interface). Method effect lists may contain the declared
  parameter strings; validators check each entry is a capability, `"!pure"` or a declared parameter.
- **`__xa_impl_meta2`** has 6 elements today (head, trait, patterns, methods, impl variables, associated-type
  bindings; `xal-t15-impl2-p` checks length 6). Slot 4 stays the impl's **type** variables only, so
  `xa-trmp-ivars-used-p` and `xal-t15-ivars-used-p` keep their meaning. The record gains an optional **7th element**
  (index 6):

  ```text
  (:eff ("!e" ...)                          ; the impl's effect parameters, in header order
        (E1 ... Ek)                         ; the target's effect arguments: capability-string lists or "!e" strings
        ((<trait> <arg> ... <E> ...) ...))  ; every :where constraint, type arguments then effect arguments
  ```

  `xa-trmp-meta2-impl` strips the trailing effect arguments of the impl head before `xa-trmp-iface-pats` and
  `xa-trmp-tuple-comp` compute the patterns and component key. The validators, `xa-trmp-valid-impl2-p` (compiler) and
  `xal-t15-impl2-p` delegating to `xal-t18-impl-eff-p` in `tools/link/xa_xao_t18.aln` (linker), accept length 6 or 7
  and check that every effect argument is a capability list or a listed effect parameter, that every constraint
  names a trait and uses only slot-4 type variables and listed effect parameters, and that every listed effect
  parameter appears in the effect position of at least one listed constraint (the Section 3.2 rule 9 determination
  rule, re-checked on import). The manifest-wide overlap check (`xal-t15-overlap-p`) never reads index 6. Wave-T11
  `__xa_impl_meta` records (no effect slot) seed as all-`!pure` (Section 3.2 rule 11), so an impl that declares an
  effect parameter or writes an effect argument always publishes `__xa_impl_meta2`: `xa-trmp-meta2-impl-p` reads that
  slot from the impl form alone, including for an impl of a trait a sibling unit declares, which this unit's
  interface pass does not know as a Wave-T15 trait. A pure impl of such a trait keeps its Wave-T11 record (for a
  parameterized impl, the 5-slot form, whose constraint slot lists only inline `((a Trait))` bounds and stops at
  `:where`), and an importer seeds the `pp:` record of a parameterized one from its `__xa_pimpl_meta` transport
  (`xa-trxu-seed-pp-old`).
- **Signatures.** `xa-xif-sig-line` prints `(dyn (<qualified-trait> <E> ... (= (<A>) T) ...))` canonically (effect
  arguments as sorted capability lists, `!pure` written explicitly) and `&` types verbatim;
  `xa-xif-raw-has-param-p` and `xa-xif-hdr-tpset` treat `&` like `!`. On the linker side,
  `xal-xif-valid-stub-ar-p` accepts the `dyn` head through a delegation arm into `xa_xao_t18.aln`,
  `xal-xif-hdr-tparam-p` accepts list effect arguments (`(!io !fs)`) in constraint headers, and `xal-xif-rec-head-p`
  accepts `&record` beside `record` / `!record`.
- **`dyn` across units.** Thunks are private and the `dyn` struct exists only as unpublished metadata (Section 4.3),
  so no new cross-unit symbol exists and two units never collide. The struct tag is an interned symbol, equal across
  units; an importer synthesizes the struct from the trait metadata it already seeds, so guards and slot order agree.
  A sibling's parameterized impl packed in this unit follows the Wave-T15 template-transport rules for its
  specialization.

### 9.2 Borrow Masks (XAO8)

- **Text XAO.** `xa-bor-mask` (in `src/xa_comp_borrow.aln`) computes a 60-bit mask with bit `i` set for a `&`
  parameter `i < 60`, from the `(bor . base)` slots only (Section 5.2: `xa-xao-pu-mask` itself now ignores them).
  `src/xa_comp_mod_xao.aln` emits `UNIQ_BORROW <name> <mask>` for exported functions and
  `UNIQ_BORROW_CHECKED <name> <mask>` for the externs whose `&` slots this unit's callers were checked against, each
  only when the mask is non-zero.
- **`&` at parameter index 60 or above** is checked inside its unit like any other borrow but is never published (no
  bit exists for it). A cross-unit caller therefore treats that slot as an ordinary parameter and consumes its
  argument: sound, only less precise. This mirrors how `xa-xao-pu-mask` bounds `!` slots today.
- **Binary XAO8.** The binary object wire format moves from `XAO7` to **`XAO8`**: the 20 length-prefixed sections of
  `XAO7` (object id, init symbol, object slots 3 to 19, the BTBL of slot 23) plus two new sections, `bexp-bin` and
  `bchk-bin` (`[u32 slen, name, u64 bmask]*`, like `uexp-bin`), for 22 sections; the header grows from 92 to 100
  bytes (magic, flags, 22 lengths, the user-text-end word). In the decoded `XaoObject` vector they are new slots
  **25** (`bexp-bin`) and **26** (`bchk-bin`), appended after `ute` (slot 24), so slots 0 to 24, including the
  `cexp-bin` / `cchk-bin` / `eff-escape` / `pure-ind-call` / arch / BTBL / `ute` slots 18 to 24, keep their meaning.
  The compiler's encoder `xa-xao7-format` (`src/xa_comp_mod_xao.aln`), the linker's `xal-encode-xao2` /
  `xal-decode-xao2` (`tools/xao_linker/xa_xao_objects.aln`), the header check in `xal-compile-one-xao-nt`
  (`xa_xao_interfaces.aln`, today `(fx>= (len raw) 92)` plus the `XAO7` magic) and the CLI self-tests
  `xal-st-btbl-and-xao7` / `xal-st-r16-malformed` (`xa_xao_cli.aln`) learn `XAO8`. The encoder emits `XAO8` only when
  `bexp-bin` or `bchk-bin` is non-empty and keeps emitting byte-identical `XAO7` otherwise, so units without borrows
  cause zero object-cache churn; an `XAO7` object decodes with empty borrow slots, and a pre-Wave-T18 linker rejects
  `XAO8` as it rejects `XAO6`.
- **Signature scan.** `xal-scan-summary` (`tools/xao_linker/xa_xao_elf.aln`, backed by `xal-scan-sigs`) returns an 11-slot summary vector today
  (indices 0 to 10; `xal-merge-all-sigs-loop` reads the uniqueness map at index 8 and the capability map at index 9).
  It appends a `bor-bin` slot (index 11) with the unit's exported borrow masks (carried through `xal-enc-sig-entries` and
  `xal-dec-sig-entries` for warm signature caches); `xal-sig-scanner-ver` becomes `"xsg8-scan-v8"`, which invalidates XSG8 and XPL2 cache entries once.
- **Extern channel (linker to compiler).** In `tools/xao_linker/xa_xao_interfaces.aln`, `xal-merge-all-sigs-loop`
  merges every summary's `bor-bin` into a fourth map `bmap` (returned as a fourth value), `xal-collect-externs-bin`
  threads `bmap`, and `xal-ext-sig-val` extends today's encoding (`arity`, `(arity . umask)`,
  `(arity umask . cmask)`) with `(arity umask cmask . bmask)` when the borrow mask is non-zero. On the compiler side,
  `xa-xao-seed-externs` dispatches on pair shape (`(pairp (cdr rest))` reads `cmask = (car (cdr rest))` and `bmask = (cdr (cdr rest))`, allowing `cmask = 0` when only `bmask` is non-zero) and records `bmask` under ` ?xb <name>` beside ` ?xu` and ` ?xc`;
  `xa-uq-build-tbl-loop` turns a ` ?xb` bit into a `(bor . "!any")` slot, so a caller lends rather than consumes.
- **Link check.** The new `xal-verify-borrow-links` (in `tools/link/xa_xao_t18.aln`, called next to
  `xal-verify-uniq-links`) iterates every caller's `bchk` map **unconditionally**, even when no unit exports a borrow
  mask, and requires every checked bit to be exported by the callee:
  `Link error: cross-unit &borrow contract mismatch for <fn>`. `xal-check-dup-syms`
  (`tools/xao_linker/xa_xao_build.aln`) also compares borrow masks when it folds identical `__xat_` COMDAT
  duplicates, so two copies that disagree on a borrow are a duplicate-symbol error rather than a silent fold.
- **No information is sound.** An importer that has neither XIF1 stubs nor borrow masks for a callee treats its slots
  as ordinary parameters, which consume their arguments.

## 10. Toolchain Parity (15 Native Tools and Stage-0)

The 15 native tools are the 14 of earlier waves plus the MVC CLI (`tools/mvc/alien_mvc.aln`, `alien-mvc`), which
compiles through the compiler and needs no change. Every tool keeps its own reader-compatible implementation. New
logic goes into one new Wave-T18 shard per tool
(Section 11.4); existing shards get thin delegation arms, because the Wave-T15 shards of `alien-render`,
`alien-eval` and `alien-verify` have 7, 22 and 111 lines of headroom.

### 10.1 Per-Tool Contract

- **`alien` (compiler and CLI):**
  - **Pillar A (patterns, typed match, binding forms):** Section 2.
  - **Pillar B (effect traits, `dyn`):** Sections 3 and 4.
  - **Pillar C (borrows, FBIP, het lists):** Sections 5, 6 and 7.
- **`alien-eval`:**
  - **Pillar A (patterns, typed match, binding forms):** Native semantics in `xae-match-pat` (record and type patterns, `nil` arms in ADT matches, `Match failure` fallthrough of typed matches) and the four binding forms; the static audit (`xae-smv-match`, `xae-smv-pt-chk`) repeats the Section 2.6 expander messages and, where it types the scrutinee, the Section 2.4 rules.
  - **Pillar B (effect traits, `dyn`):** Header and impl parsing accept effect parameters and arguments (`xae-parse-trait-hdr` delegates); runtime dispatch is unchanged (effects are erased); `pack-dyn` builds the Section 4.3 vector with interpreter closures as thunks, so printed output matches the compiler; the static audit repeats object safety and the `pack-dyn` messages.
  - **Pillar C (borrows, FBIP, het lists):** `&` annotations are validated like `!` (`xae-check-bang-type` sibling) and not enforced at run time (`alien-eval` enforces no affine rules for `!` either); C2 is a compiler-only performance change; C3 messages come from the compiler's checker, which `alien-eval` does not run, so its regress cases list no `eval` mode.
- **`alien-verify`:**
  - **Pillar A (patterns, typed match, binding forms):** Models record and type patterns natively in `xan-vc-match-pat` (key presence and value guards as facts, class tests as kind facts, defaults evaluated only when absent and after every structural test of the arm) and repeats typed exhaustiveness in `xan-check-match-exhaust`. `(: n i64)` is modelled as the explicit range `[-2^60, 2^60-1]`, never as "is an integer", so `(: n i64)` followed by `(: b int)` cannot pass a BigInt through the first arm. Class tests for `fn`, `slice`, `pid` and `future` fail closed (`Unmodelled type pattern <T>`), as in `alien-lean`. Binding forms desugar to `let` / `if`. The shared `T9C_MODULES` trait-body audit (`xat9-audit`) types the markers and the new type forms (Section 11.4).
  - **Pillar B (effect traits, `dyn`):** Effect-parameterized traits monomorphize as in Wave-T15; an instance whose effect parameters all bind to `!pure` verifies; a requested target reaching an impure instance fails closed (Section 3.3 text); any `dyn` type or `pack-dyn` in a requested target fails closed: `Unmodelled dyn value: (dyn <t>) in <ctx>`. A target that reaches zero checked instances reports `ok:false` (Wave-T15 rule).
  - **Pillar C (borrows, FBIP, het lists):** `&` erases to the base type (sibling of `xan-type-is-unique-p`); C2 and C3 need no model change.
- **`alien-lean`:**
  - **Pillar A (patterns, typed match, binding forms):** Untyped path: `xal-aval-pat-conds` / `xal-aval-pat-binds` gain record (`aMapHasB` / `aMapGet` from the Wave-T15 prelude) and class-test arms; `(: n i64)` tests the existing prelude predicate `aIsFix61 : AVal -> AVal` (emitted by `xal-emit-prelude-fix61` in `tools/lean/xa_lean_prelude.aln`: `aTrue` for an integer in `[-2^60, 2^60-1]`, else `AVal.nil`; no new declaration), distinct from `int`; a default is evaluated in arm order at the point its arm's structural tests have passed, and a trapping default yields its `AVal.err` (the match does not fall through to a later arm, as in Alien); class tests for `fn`, `slice`, `pid` and `future` fail closed (`Unmodelled type pattern <T>`). Typed path: Lean `match` arms for type patterns over the extracted inductive where one exists, else the untyped if-chain; exhaustiveness via `xal-match-exhaust-step`. Live Lean 4.36.0, `0 sorry`, `0 sorryAx`.
  - **Pillar B (effect traits, `dyn`):** Pure instances extract and verify; impure instances fail closed (Section 3.3 text) instead of being skipped silently when a root reaches them; `dyn` fails closed: `Unmodelled dyn type (dyn <t>) in defun <f>` (`funcall` is outside the model). Negative fixture: a forged pure instance that calls an `!io` helper must fail the extraction.
  - **Pillar C (borrows, FBIP, het lists):** `&` stripped like `!` (`xal-unbang-type-str`).
- **`alien-opt`:**
  - **Pillar A (patterns, typed match, binding forms):** The Section 2.5.7 walkers (`xao-collect-match-subpat-vars`, `xao-push-match-clauses-sh`, `xao-pat-walk`): in `(: p T)` only `p` binds, record sub-patterns and puns bind, defaults are expressions; `if-some`, `when-some`, `if-match` and `when-match` are binding forms in its scope tracking; `xao-macro-reserved-p` and `xao-thread-bad-head-p` gain the four forms and `pack-dyn`. No new law.
  - **Pillar B (effect traits, `dyn`):** Trait and impl forms already pass through verbatim; `xao-fn-hdr-valid-p` accepts effect arguments in `:where`; `pack-dyn` is an opaque form whose operand is traversed.
  - **Pillar C (borrows, FBIP, het lists):** `&` types accepted wherever `!` types are (`xao-sym-bang-p` sibling).
- **`alien-render` (10 targets):**
  - **Pillar A (patterns, typed match, binding forms):** Section 10.2.
  - **Pillar B (effect traits, `dyn`):** Section 10.2; effect parameters are erased in every view (today `!e` renders as a `BangE` type parameter, which this wave removes).
  - **Pillar C (borrows, FBIP, het lists):** Section 10.2.
- **`alien-fmt`:**
  - **Pillar A (patterns, typed match, binding forms):** `(record ...)` patterns on one line when they fit, else one field per line; `(: p T)` stays on one line; binder discovery (`xaf-disc-push-match-cls`, `xaf-disc-alpha-match-cls`, `xaf-disc-extract-match-cls`) learns the new binders; `xaf-thread-bad-head-p` gains the four forms. Idempotent, `--check` clean.
  - **Pillar B (effect traits, `dyn`):** Effect arguments stay on the header line.
  - **Pillar C (borrows, FBIP, het lists):** `xaf-bind-params-map` tags `&` binders like `'uniq` (no `->>` folding through them).
- **`alien-link`:**
  - **Pillar A (patterns, typed match, binding forms):** No change.
  - **Pillar B (effect traits, `dyn`):** Section 9: `t18` marker, `meta2` slots, `dyn` signature grammar, scanner version bump.
  - **Pillar C (borrows, FBIP, het lists):** Section 9: borrow masks and the mismatch check.
- **`alien-air-eval`:**
  - **Pillar A (patterns, typed match, binding forms):** No change (the expansion is ordinary AIR).
  - **Pillar B (effect traits, `dyn`):** No change: `dyn` calls are `funcall` of static closures.
  - **Pillar C (borrows, FBIP, het lists):** Executes the new `rt_fbip_*` label choices; parity test on the Section 6.3 shapes.
- **`alien-fuzz`:**
  - **Pillar A (patterns, typed match, binding forms):** Family `t18a`: random closed and open records, record and type patterns over random unions, typed matches with and without defaults, differential across `-O1`, `-O2`, GC64K, AArch64 and `alien-eval`.
  - **Pillar B (effect traits, `dyn`):** Family `t18b`: random effect-parameterized traits, impls and `dyn` packs with pure and `!io` instances.
  - **Pillar C (borrows, FBIP, het lists):** Family `t18c`: random `!T` owners lent to `&` helpers and updated through random joins, comparing values against `alien-eval` and the copying build.
- **`alien-ir-verify`:**
  - **Pillar A (patterns, typed match, binding forms):** No change.
  - **Pillar B (effect traits, `dyn`):** No change (no new opcode, routine or code-label class: thunks are ordinary entries).
  - **Pillar C (borrows, FBIP, het lists):** No change; the `tests/compiler` label test runs it over the new shapes.
- **`alien-test` / `alien-runner` / `xa_run_tests.aln` / self-test:**
  - **Pillar A (patterns, typed match, binding forms):** Module lists (Section 11.2), regress cases (Section 12), Phase 0 `xat-phase0-t18-selfcheck` (Section 11.5).
  - **Pillar B (effect traits, `dyn`):** Same.
  - **Pillar C (borrows, FBIP, het lists):** Same.
- **`alien-run`:**
  - **Pillar A (patterns, typed match, binding forms):** Compiler only.
  - **Pillar B (effect traits, `dyn`):** Compiler only.
  - **Pillar C (borrows, FBIP, het lists):** Compiler only.
- **CLI verifier (`tools/alien_cli/xa_cli_verify.aln`):**
  - **Pillar A (patterns, typed match, binding forms):** No change.
  - **Pillar B (effect traits, `dyn`):** `xac-impl-constrained-p` skips effect arguments in impl headers.
  - **Pillar C (borrows, FBIP, het lists):** No change.
- **`alien-mvc` (`tools/mvc/alien_mvc.aln`):**
  - **Pillar A (patterns, typed match, binding forms):** No change (compiles through the compiler).
  - **Pillar B (effect traits, `dyn`):** No change.
  - **Pillar C (borrows, FBIP, het lists):** No change.

### 10.2 Render Mapping

- **`(record (:k p) (:t :opt q 5))` arm:**
  - **Python:** `isinstance(v, dict)` and key tests, `v.get(":t", 5)` only when absent
  - **JS:** `v instanceof Map` and `has` tests
  - **TypeScript:** same as JS plus the Wave-T15 typed accessors
  - **Rust:** `if let Some(p) = v.get(&k)` on the universal value map
  - **Go:** `p, ok := v[k]` chain
  - **Erlang:** map pattern `#{':k' := P}` with `maps:get(':t', V, 5)`
  - **C++20:** `find` chain over `AlMap`
  - **Swift:** `if let p = v[k]` chain
  - **Kotlin:** `v[k]?.let` chain
  - **compact:** verbatim
- **`(: n i64)`:**
  - **Python:** `type(v) is int and -(1 << 60) <= v < (1 << 60)` (`type`, not `isinstance`, so `bool` is excluded)
  - **JS:** `typeof v === "bigint" && v >= -(1n << 60n) && v < (1n << 60n)`
  - **TypeScript:** same as JS
  - **Rust:** the universal value enum's integer variant plus the same range test
  - **Go:** type switch `case int64` plus the range test
  - **Erlang:** `is_integer(V) andalso V >= -(1 bsl 60) andalso V < (1 bsl 60)`
  - **C++20:** `std::holds_alternative<int64_t>` plus the range test
  - **Swift:** `if case let n as Int64 = v` plus the range test
  - **Kotlin:** `is Long` plus the range test
  - **compact:** verbatim
- **typed-match fallthrough:**
  - **Python:** `raise AlienError("Match failure")`
  - **JS:** `throw`
  - **TypeScript:** `throw`
  - **Rust:** `panic!("Match failure")`
  - **Go:** `panic`
  - **Erlang:** `error(match_failure)`
  - **C++20:** `throw`
  - **Swift:** `fatalError`
  - **Kotlin:** `throw`
  - **compact:** verbatim
- **`(if-some (x e) a b)`:**
  - **Python:** `x = e` then `if x is not None`
  - **JS:** `!== null`
  - **TypeScript:** `!== null` (narrowed)
  - **Rust:** `if let Some(x) = e`
  - **Go:** `if x := e; x != nil`
  - **Erlang:** `case E of nil -> B; X -> A end`
  - **C++20:** `if (auto x = e)`
  - **Swift:** `if let x = e`
  - **Kotlin:** `e?.let { x -> a } ?: b`
  - **compact:** verbatim
- **`(trait (Store s !e) ...)`:**
  - **Python:** `class Store(Protocol)` (effects in a comment)
  - **JS:** frozen impl objects
  - **TypeScript:** `interface Store`
  - **Rust:** `pub trait Store`
  - **Go:** `type Store interface`
  - **Erlang:** callbacks
  - **C++20:** primary template
  - **Swift:** `protocol Store`
  - **Kotlin:** `interface Store`
  - **compact:** verbatim
- **`(dyn (Source !io))`:**
  - **Python:** `Source` (Protocol value)
  - **JS:** an object with the method closures
  - **TypeScript:** `Source`
  - **Rust:** `Box<dyn Source>`
  - **Go:** `Source` interface value
  - **Erlang:** `{dyn, Mod, Recv}` tuple dispatched through `Mod`
  - **C++20:** `std::shared_ptr<SourceDyn>` type-erased wrapper
  - **Swift:** `any Source`
  - **Kotlin:** `Source`
  - **compact:** verbatim
- **`(pack-dyn (Source !io) e)`:**
  - **Python:** `e` (structural Protocol)
  - **JS:** `{readKey: (k) => SourceMem.readKey(e, k), ...}`
  - **TypeScript:** same, typed `Source`
  - **Rust:** `Box::new(e) as Box<dyn Source>`
  - **Go:** `Source(e)`
  - **Erlang:** `{dyn, source_mem, E}`
  - **C++20:** `make_source_dyn(e)` helper emitted per impl
  - **Swift:** `e as any Source`
  - **Kotlin:** `e as Source`
  - **compact:** verbatim
- **`(&vec i64)` parameter:**
  - **Python:** `Sequence[int]`
  - **JS:** as `vec`
  - **TypeScript:** `ReadonlyArray<bigint>`
  - **Rust:** `&Vec<i64>` (callers pass `&v`)
  - **Go:** `[]int64`
  - **Erlang:** list
  - **C++20:** `const std::vector<int64_t>&`
  - **Swift:** `[Int64]`
  - **Kotlin:** `List<Long>`
  - **compact:** verbatim

A view that cannot express a construct (a closed union scrutinee in a target without sum types, for instance)
lowers it to the universal value type the view already uses for unions; where even that is impossible,
`alien-render` reports `render: <construct> is not supported in <target>` rather than emitting wrong code. Fixtures:
every Section 2.1, 3.1 and 4.1 example compiled and run in each view whose toolchain is present (`[SKIP]` otherwise),
results compared with the Alien run; zero new `[SKIP]` on a fully provisioned host.

### 10.3 Stage-0 (`tools/bootstrap/stage0_vm.c`)

Compiler modules may not use any Wave-T18 form (enforced by Section 11.5), so Stage-0 needs validation and
reserved-name parity only:

1. `s0_validate_trait_decl` already accepts `!e` in trait headers; it additionally checks method effect clauses
   against declared effect parameters and capabilities (rule 2 of Section 3.2).
2. `s0_eval_impl_decl` skips trailing effect arguments of an impl header (classified like the compiler, by a leading
   `!` that is not an FBIP base, or a list headed by one) **without incrementing its target or type counters**
   (`ntargets`, `ntys`), so the forwarder arity and the lowered names are those of the type targets alone;
   `s0_impl_emit_dispatcher` never dispatches on them; parameterized impl parameter lists accept `!e` and a `:where`
   tail.
3. `s0_is_reserved_macro_name` and `is_thread_bad_head` gain `if-some`, `when-some`, `if-match`, `when-match` and
   `pack-dyn`.
4. Type annotations stay ignored: `(dyn ...)` and `&` parameter types are accepted wherever an annotation is read;
   `s0_type_is_unique` is unchanged (a `&` type is not unique).
5. `pack-dyn`, record patterns and type patterns are not evaluated by Stage-0; reaching one raises
   `Stage-0: <form> is not supported (compiler modules may not use Wave-T18 forms)`.

Test: `tests/stage0_t18_parse.aln` (every Section 2.1, 3.1, 4.1 and 5.1 form is accepted or rejected exactly as
above), plus cold `make bootstrap`. Neither it nor the existing `tests/stage0_t15_smoke.aln` is run by any gate
today, so this wave adds a `make stage0-smoke` target that builds `stage0_vm` with `$(CC)` into a session-unique
scratch directory and runs both files against their expected output (`[SKIP] stage0-smoke: cc not found` without a
C compiler), wires it into `make check`, and documents it in `docs/cli-and-tooling.md` (doc-sync rule 4).

## 11. Stage-0 Module Plan and Wave R0 Headroom

### 11.1 New Stage-0 Compiler Modules

All five are vanilla Stage-0 (`def`, `let` / `let*`, `->>`, `cond`, zero non-tail direct self-recursion, `xa-`
prefix, no sibling collisions: none of the five prefixes has a single definition in `src/` today), carry a banner
and a 1 to 2 line `;;` docblock on every definition, stay under 3,000 LOC (planned at most 1,700) with every
function under 150 LOC (target 80), and add zero ratchet entries.

- **`src/xa_comp_mac_pat.aln`:**
  - **Prefix:** `xa-mpat-`
  - **Responsibility:** Record and type pattern parsing and validation (puns, `t` / `nil`, defaults only on binders, no defaults inside `or`), arm-wide record flattening and the two-phase one-probe test-and-bind compilation, the raw-type, `stbl`-aware test builder, typed-match detection and sequential shape with narrowed variant gensyms, per-data-type variant validation, the marker emitters, `if-some` / `when-some` / `if-match` / `when-match` expansion.
  - **Planned functions (non-exhaustive):** `xa-mpat-rec-p`, `xa-mpat-parse-rec`, `xa-mpat-chk-field`, `xa-mpat-flatten-recs`, `xa-mpat-rec-phase1`, `xa-mpat-rec-phase2`, `xa-mpat-rec-exact`, `xa-mpat-rec-arm`, `xa-mpat-type-p`, `xa-mpat-type-test`, `xa-mpat-type-test-rec`, `xa-mpat-bool-test`, `xa-mpat-typed-match-p`, `xa-mpat-typed-chain`, `xa-mpat-variant-gensym`, `xa-mpat-adt-validate-typed`, `xa-mpat-mk-mexh`, `xa-mpat-mk-mty`, `xa-mpat-mk-mfld`, `xa-mpat-if-some`, `xa-mpat-if-some-list`, `xa-mpat-if-match`, `xa-mpat-forms-use-p`
  - **Budget:** 1,500
- **`src/xa_comp_match_ty.aln`:**
  - **Prefix:** `xa-mty-`
  - **Responsibility:** Checker half: class table, atoms of a type, the predicate inclusion table, recursive exactness, admissibility over residuals, the `dyn` opacity rule, coverage including the ADT matrix bridge, exhaustiveness, reachability (synthetic arms exempt), residual and binder types, record pattern rules against record members and unions, marker typing.
  - **Planned functions (non-exhaustive):** `xa-mty-classes-of`, `xa-mty-atoms`, `xa-mty-may-pass-p`, `xa-mty-exact-p`, `xa-mty-admissible`, `xa-mty-chk-opaque`, `xa-mty-arm-covers`, `xa-mty-rec-covers`, `xa-mty-adt-rows`, `xa-mty-residual`, `xa-mty-chk-exhaust`, `xa-mty-chk-reach`, `xa-mty-binder-type`, `xa-mty-field-type`, `xa-mty-rec-narrow`, `xa-mty-eval-mexh`, `xa-mty-eval-mty`, `xa-mty-eval-mfld`, `xa-mty-eval-nn`, `xa-mty-fmt-atom`
  - **Budget:** 1,700
- **`src/xa_comp_traits_eff.aln`:**
  - **Prefix:** `xa-tref-`
  - **Responsibility:** Trait effect parameters and method effect validation, effect normal form, variance, impl effect arguments and substitution, parameterized-impl effect parameters, `:where` tails and determination, shorthand rejection, variance-directed constraint checks, specialization and marker substitution, stub effects, `meta2` effect slots and seeding (including all-`!pure` Wave-T11 records).
  - **Planned functions (non-exhaustive):** `xa-tref-split-hdr`, `xa-tref-chk-method-effs`, `xa-tref-chk-used`, `xa-tref-impl-effargs`, `xa-tref-sigma`, `xa-tref-subst-type`, `xa-tref-chk-impl-method`, `xa-tref-pimpl-eparams`, `xa-tref-chk-determined`, `xa-tref-chk-shorthand`, `xa-tref-eff-of`, `xa-tref-chk-subset`, `xa-tref-spec-subst`, `xa-tref-stub-effs`, `xa-tref-variance`, `xa-tref-meta2-trait-slot`, `xa-tref-meta2-impl-slot`, `xa-tref-norm`, `xa-tref-strip-effargs`, `xa-tref-seed`
  - **Budget:** 1,300
- **`src/xa_comp_traits_dyn.aln`:**
  - **Prefix:** `xa-trdyn-`
  - **Responsibility:** `dyn` spec parsing and canonical form, object safety (Pass A), metadata-only struct records and `stbl` seeds, depth-first pre-order slot order, `pack-dyn` typing (variance, associated types) and lowering, per-method thunk generation, method call rewriting, opacity check, marker typing, the caps arms for `__xa_dynpack` and `__xa_dynm`.
  - **Planned functions (non-exhaustive):** `xa-trdyn-spec-parse`, `xa-trdyn-canon`, `xa-trdyn-chk-safe`, `xa-trdyn-slot-order`, `xa-trdyn-struct-decl`, `xa-trdyn-tag`, `xa-trdyn-pack`, `xa-trdyn-chk-pack-effs`, `xa-trdyn-thunk`, `xa-trdyn-thunks`, `xa-trdyn-rw-call`, `xa-trdyn-opaque-chk`, `xa-trdyn-eval-dynm`, `xa-trdyn-eval-pack`, `xa-trdyn-caps-callee`, `xa-trdyn-caps-escape-ok-p`, `xa-trdyn-forms-use-p`
  - **Budget:** 1,600
- **`src/xa_comp_borrow.aln`:**
  - **Prefix:** `xa-bor-`
  - **Responsibility:** `&` type parsing, validation and reservation, uniqueness-table encoding (`(bor . base)` slots, `stringp` unique tests), the `ubor` value kind and its callee rules (capture first, every escape form) and caller rules, borrow-set integration, XAO borrow masks.
  - **Planned functions (non-exhaustive):** `xa-bor-type-p`, `xa-bor-base`, `xa-bor-chk-pos`, `xa-bor-slot-p`, `xa-bor-param-slots`, `xa-bor-bind-params`, `xa-bor-read`, `xa-bor-escape-err`, `xa-bor-call-arg`, `xa-bor-join`, `xa-bor-chk-ret`, `xa-bor-chk-setq`, `xa-bor-mask`, `xa-bor-fmt-xao`
  - **Budget:** 1,000

### 11.2 `COMPILER_MODULES` Insertion (All Six Lists, Identical Order)

```text
... comp_mac_match comp_mac_pat comp_mac_expand ...
... comp_traits_mp comp_traits_at comp_traits_eff comp_traits_dyn comp_types ...
... comp_caps_check comp_borrow comp_effclaim ...
... comp_rec comp_rec_ty comp_match_ty comp_mod ...
```

- **1:**
  - **List:** `COMPILER_MODULES := $(addprefix src/xa_,...)` (single line)
  - **File:** `Makefile`
- **2:**
  - **List:** `xat-compiler-modules`
  - **File:** `tools/self_test/xa_st_core.aln`
- **3:**
  - **List:** `xac-compiler-modules`
  - **File:** `tools/xa_cli.aln`
- **4:**
  - **List:** `xrt-compiler-modules`
  - **File:** `tools/xa_run_tests.aln`
- **5:**
  - **List:** module list
  - **File:** `tests/run_air_m5b_selftest.aln`
- **6:**
  - **List:** module list
  - **File:** `tests/run_alien_s_num_selftest.aln`

Phase 0 (`xat-phase0-modlist-sync`) checks exact ordered parity. Result: 176 entries (156 core + 20 ACR). Then
`make -B assemble`, `make templates-check` (expected clean: no runtime routine changes outside `18db3f48c`),
Stage-2 == Stage-3.

### 11.3 Every Modified Existing Compiler File (Wave R0 Headroom)

LOC and headroom to the 3,000 cap on the base commit named in the status line; "after" adds the planned delta. Sites
are named by function. No function listed as near the cap (Section 1.8) grows by more than a one-line delegating arm.

- **`src/xa_comp_mac_match.aln` (2,265, 735):**
  - **Functions edited:** `xa-mac-pt-eval` / `xa-mac-pt-compound-sym` (`record`, `:` heads), `xa-mac-pb-loop` / `xa-mac-pb-compound-sym`, `xa-mac-expand-match` (typed dispatch), `xa-mac-adt-validate-scls` (delegate when typed), `xa-mac-adt-fld-proj` callers (narrowed gensym), `xa-mac-thread-bad-head-p`
  - **Est. delta:** +45
  - **After:** 2,310
- **`src/xa_comp_mac_expand.aln` (2,144, 856):**
  - **Functions edited:** `xa-mac-rw-eval` / `xa-mac-rw-cont` frames for the four binding forms, `xa-chk-binder-uniq-loop` (`&` on lambda/bind), `xa-lam-ret-has-uniq-p`
  - **Est. delta:** +30
  - **After:** 2,174
- **`src/xa_comp_mac_struct.aln` (1,425, 1,575):**
  - **Functions edited:** `xa-mac-data-build-vmeta-in` (reserve `record`, `:`), `xa-chk-user-type-name` (`&` prefix), metadata-only struct support for `" dyn:<t>"`
  - **Est. delta:** +15
  - **After:** 1,440
- **`src/xa_comp_mac.aln` (2,504, 496):**
  - **Functions edited:** `xa-builtin-type-name-p` (+`dyn`), `xa-norm-type-in`, `xa-norm-type-validate-app` (`&` and `dyn` heads), `xa-is-type-expr-loop` (111 LOC, one arm)
  - **Est. delta:** +30
  - **After:** 2,534
- **`src/xa_comp_mac_module.aln` (2,438, 562):**
  - **Functions edited:** `xa-expand-macros-pre-b` (Section 2.5.0 seeds), `xa-mod-push-clause-bodies`, `xa-ta-rw-expr-clauses` (Section 2.5.7), `xa-mod-rw-cimpl-form`, `xa-mod-rw-pimpl-form`, `xa-mod-rw-hdr-tcon`, qualification of `dyn` / `pack-dyn` specs
  - **Est. delta:** +40
  - **After:** 2,478
- **`src/xa_comp_mod_macro.aln` (2,249, 751):**
  - **Functions edited:** `xa-umac-reserved-p`, `__xam_ev_match_cl`, `xa-umac-pat-lex-avl`, `__xam_mr_clr`, `xa-umac-scan-match-cls` (Section 2.5.7)
  - **Est. delta:** +25
  - **After:** 2,274
- **`src/xa_comp_traits.aln` (2,539, 461):**
  - **Functions edited:** `xa-tr-add-trait-1`, `xa-tr-parse-method` (effect-token classification, undeclared variables), `xa-tr-norm-effs` / `xa-tr-eff-same-p` (normal form), `xa-tr-lower-method` (substitution), `xa-tr-lower-impl` (strip effect arguments), `xa-tr-pimpl-tps`, `xa-tr-pimpl-hps` (`:where` on templates), `xa-tr-needs-p`, `xa-tr-pass-a` (object safety and `dyn` metadata)
  - **Est. delta:** +60
  - **After:** 2,599
- **`src/xa_comp_traits_mono.aln` (2,651, 349):**
  - **Functions edited:** `xa-tr-rw-method` (`dyn` and `pack-dyn` arms), `xa-tr-rw-uniq` / `xa-tr-call-ty` / `xa-tr-rw-bnds` / `xa-tr-pat-env` (marker types), `xa-tr-make-spec` (determined effects, marker substitution), `xa-tr-make-chk`, `xa-tr-stub-caps`, `xa-tr-hdr-cparams` (shorthand); `xa-fe-scan-form-b` (122) untouched
  - **Est. delta:** +55
  - **After:** 2,706
- **`src/xa_comp_traits_mp.aln` (2,112, 888):**
  - **Functions edited:** `xa-trmp-chk-tparams`, `xa-trmp-add-trait`, `xa-trmp-trait-form-p`, `xa-trmp-overlap-p`, `xa-trmp-lower-impl`, `xa-trmp-meta2-trait`, `xa-trmp-meta2-impl` (strip effect arguments before `pats` / `comp`), `xa-trmp-iface-ivars`, `xa-trmp-seed-trait2`, `xa-trmp-seed-impl2`, `xa-trmp-super-entry`
  - **Est. delta:** +60
  - **After:** 2,172
- **`src/xa_comp_traits_at.aln` (1,039, 1,961):**
  - **Functions edited:** `xa-trmp-valid-meta-p` (`t18`), `xa-trmp-valid-trait2-p` (9th element), `xa-trmp-valid-impl2-p` (7th element)
  - **Est. delta:** +25
  - **After:** 1,064
- **`src/xa_comp_traits_prepass.aln` (2,281, 719):**
  - **Functions edited:** `xa-parse-param-uniques` (`(bor . base)` slots), `xa-raw-type-has-param-loop`, `xa-validate-fn-type-effs` (`dyn` effect arguments)
  - **Est. delta:** +20
  - **After:** 2,301
- **`src/xa_comp_types.aln` (2,595, 405):**
  - **Functions edited:** `xa-gtyp-raw-eval` (`&`, `dyn`), `xa-gtyp-mk-het-list`, `xa-gtyp-het-closed-p`, `xa-gtyp-het-list-join`, `xa-gtyp-resolve-cont` (slot 3), `xa-typ-vec-struct-spec` (dyn tag refusal)
  - **Est. delta:** +35
  - **After:** 2,630
- **`src/xa_comp_types_apply.aln` (1,282, 1,718):**
  - **Functions edited:** `xa-gtyp-eval-uniq` (dispatch of `__xa_`-headed specs first), `xa-gtyp-mfld-spec` (nil for `__xa_` heads), `xa-gtyp-eval-ho-bi-core` (108, one arm)
  - **Est. delta:** +20
  - **After:** 1,302
- **`src/xa_comp_types_bipoly.aln` (2,563, 437):**
  - **Functions edited:** `xa-gtyp-eval-bi-poly` (opacity arm for `equal` / `eq`), `xa-gtyp-eval-bi-poly-cxr` (127, one arm) / `xa-gtyp-eval-bi-poly-seq` (slot 3)
  - **Est. delta:** +10
  - **After:** 2,573
- **`src/xa_comp_types_join.aln` (2,481, 519):**
  - **Functions edited:** `xa-gtyp-eval-vecref` (142, one arm), `xa-gtyp-eval-vecset` (134, one arm), `xa-gtyp-eval-append`, `xa-gtyp-quote-flat-list`, `xa-gtyp-quote-join-elem`, `xa-gtyp-quote-cont` (slot 3)
  - **Est. delta:** +12
  - **After:** 2,493
- **`src/xa_comp_types_unify.aln` (2,422, 578):**
  - **Functions edited:** `xa-gtyp-eff-claim-pol-p` (`"h"` slot 3 with `pos`), `xa-gtyp-strip-vec-tp-ev` / `-cont` / `xa-gtyp-strip-vec-tp`, `xa-gtyp-bot-fill-ev` / `-cont` (slot 3), `xa-gtyp-effvar-tbl` (synthesized `dyn` declaration)
  - **Est. delta:** +22
  - **After:** 2,444
- **`src/xa_comp_types_chk.aln` (2,140, 860):**
  - **Functions edited:** `xa-strip-let-ann-mod` (new marker specs), strict-types exemption for the metadata-only struct
  - **Est. delta:** +10
  - **After:** 2,150
- **`src/xa_comp_effclaim.aln` (236, 2,764):**
  - **Functions edited:** `xa-gtyp-erase-neg-p`, `xa-gtyp-any-neg-p`, `xa-gtyp-chk-apply-unk-callee`, new `xa-gtyp-het-obl-*` helpers
  - **Est. delta:** +60
  - **After:** 296
- **`src/xa_comp_rec.aln` (1,137, 1,863):**
  - **Functions edited:** `xa-rec-type-p` (`&record`)
  - **Est. delta:** +3
  - **After:** 1,140
- **`src/xa_comp_caps.aln` (2,543, 457):**
  - **Functions edited:** `xa-fncap-eff-tracked-p` (`__xa_dynm` arm), `xa-fncap-check-escfns` (`__xa_dynpack` arm), `xa-fncap-rawt-calls-eff-p` (`dyn` with explicit effects); `xa-fncap-scan-loop` (129) and `xa-fncap-param-ind-loop` (121) untouched
  - **Est. delta:** +16
  - **After:** 2,559
- **`src/xa_comp_caps_check.aln` (2,308, 692):**
  - **Functions edited:** `xa-uq-eval-call`, `xa-uq-sym-readable-ent`, `xa-uq-eval-form`, `xa-uq-join-vals`, `xa-uq-check-funs-fast`, `xa-uq-scan-funs-uses-p` (thin arms into `xa-bor-*`), `xa-uq-any-nonnull-p` (`stringp`), `xa-fncap-mark-targs-clo-ok` (`__xa_dynpack` arm), `xa-uq-eval-fn-args` (a `chk-borrows` frame over the call's `&` arguments, so `(f v (vec-set v 0 9))` with `f` borrowing its first parameter is rejected)
  - **Est. delta:** +30
  - **After:** 2,338
- **`src/xa_comp_refine.aln` (1,133, 1,867):**
  - **Functions edited:** `xa-ref-param-head-p`, `xa-ref-vecset-seal` (dyn opacity), `xa-ref-desugar` (leaves pattern types alone)
  - **Est. delta:** +8
  - **After:** 1,141
- **`src/xa_comp_mod_iface.aln` (1,932, 1,068):**
  - **Functions edited:** marker emission, `xa-xif-sig-line`, `xa-xif-raw-has-param-p`, `xa-xif-hdr-tpset`, `xa-xif-pick` (never selects a `" dyn:"` struct record)
  - **Est. delta:** +25
  - **After:** 1,957
- **`src/xa_comp_mod_xao.aln` (1,685, 1,315):**
  - **Functions edited:** `xa-xao-chk-ifitems`, `xa-xao-pu-mask` (`stringp`), `xa-xao-fmt-uniq-exports` (borrow lines), `xa-xao-seed-externs`, `xa-xao6-collect-uexp`, `xa-xao7-format` (`XAO8`, two sections)
  - **Est. delta:** +45
  - **After:** 1,730
- **`src/xa_comp_modscope.aln` (868, 2,132):**
  - **Functions edited:** `xa-mod-trait-forms`, `xa-mod-uses-clauses`, `xa-mod-uses-pat-names`
  - **Est. delta:** +15
  - **After:** 883
- **`src/xa_comp_o2_noalloc.aln` (2,570, 430):**
  - **Functions edited:** `xa-o2-param-mlin-p`, `xa-o2-param-rlin-p`
  - **Est. delta:** +4
  - **After:** 2,574
- **`src/xa_comp_o2_fbip.aln` (1,824, 1,176):**
  - **Functions edited:** `xa-o2-mlin-self-arg-k`, `xa-o2-rlin-self-pass-p`, `xa-o2-mlin-init-flags`, new join helpers
  - **Est. delta:** +45
  - **After:** 1,869
- **`src/xa_air_lower_plan.aln` (2,763, 237; +115 from `18db3f48c`):**
  - **Functions edited:** `xa-air-l-uniq-form-step` (`mv-let` arm) plus one helper
  - **Est. delta:** +15
  - **After:** 2,893 with `18db3f48c`
- **`src/xa_air_lower_expr.aln` (2,928, 72; -17 from `18db3f48c`):**
  - **Functions edited:** `xa-air-l-uniq-fresh-base` (`map` literal arity)
  - **Est. delta:** +2
  - **After:** 2,913 with `18db3f48c`
- **`src/xa_air_lower_mod.aln` (2,994, 6), `src/xa_air_lower.aln` (2,804, 196), `src/xa_air_opt_airh.aln` (3,000, 0):**
  - **Functions edited:** none: `dyn` guards come from the metadata-only struct through `xa-air-l-cmod-struct-guard-expr`
  - **Est. delta:** 0
  - **After:** unchanged
- **`tools/bootstrap/stage0_vm.c`:**
  - **Functions edited:** Section 10.3
  - **Est. delta:** +120 (C, not under the `.aln` caps)
  - **After:** n/a
- **`Makefile`:**
  - **Functions edited:** `COMPILER_MODULES`, `FUZZ_MODULES`, the new shards of Section 11.4, the `stage0-smoke` target
  - **Est. delta:** +20
  - **After:** n/a
- **Six module lists (Section 11.2):**
  - **Functions edited:** entries
  - **Est. delta:** +5 each
  - **After:** `tools/xa_run_tests.aln` 2,844

### 11.4 Tool Shards, Build Lists and Edited Tool Files

- **`alien-eval`:**
  - **New shard(s):** `tools/eval/xa_eval_t18.aln`, `tools/eval/xa_eval_t18_tests.aln`
  - **Build list insertion:** `EVAL_MODULES`: after `xa_eval_t15.aln`; tests after `xa_eval_t15_tests.aln`
  - **Edited files (LOC, delegation arms only):** `xa_eval_match.aln` (2,465: `xae-smv-pt-chk`, `xae-smv-pat-syms`), `xa_eval_control.aln` (1,522: `xae-match-pat`), `xa_eval_hot.aln` (1,165), `xa_eval_traits.aln` (2,681)
- **`alien-verify`:**
  - **New shard(s):** `tools/verify/xa_verify_t18.aln`, `tools/verify/xa_verify_t18_selftest.aln`
  - **Build list insertion:** `VERIFY_MODULES`: after `t15.aln`; selftest after `t15_selftest.aln`
  - **Edited files (LOC, delegation arms only):** `xa_verify_vc.aln` (2,533), `xa_verify_audit.aln` (2,706), `xa_verify_traits.aln` (2,588)
- **`alien-lean`:**
  - **New shard(s):** `tools/lean/xa_lean_t18.aln`, `tools/lean/xa_lean_selftest_t18.aln`
  - **Build list insertion:** `LEAN_MODULES`: after `t15.aln`; selftest after `selftest_t15.aln`
  - **Edited files (LOC, delegation arms only):** `xa_lean_values.aln` (2,515), `xa_lean_typed.aln` (2,728), `xa_lean_contracts.aln` (2,541), `xa_lean_pipeline.aln` (2,746), `xa_lean_frontend.aln` (2,489)
- **`alien-verify` and `alien-lean` (shared):**
  - **New shard(s):** none
  - **Build list insertion:** `T9C_MODULES` unchanged
  - **Edited files (LOC, delegation arms only):** `tools/t9c/xa_t9c_types.aln` (1,782) and `tools/t9c/xa_t9c_audit.aln` (1,626, `xat9-audit`): arms so the shared trait-body audit types `dyn`, `&`, effect-argument constraints and the pattern markers
- **`alien-opt`:**
  - **New shard(s):** `tools/opt/xa_opt_t18.aln`, `tools/opt/xa_opt_selftest_t18.aln`
  - **Build list insertion:** `OPT_MODULES`: after `selftest_t15.aln`
  - **Edited files (LOC, delegation arms only):** `xa_opt_pure.aln` (2,505: `xao-collect-match-subpat-vars`, `xao-push-match-clauses-sh`, binding forms), `xa_opt_laws_verify.aln` (2,369: `xao-pat-walk`), `xa_opt_core.aln` (1,199: reserved names)
- **`alien-render`:**
  - **New shard(s):** `tools/render/xa_render_t18.aln`, `tools/render/xa_render_selftest_t18.aln`
  - **Build list insertion:** `RENDER_MODULES`: after `t15.aln`; selftest after `selftest_t15.aln`
  - **Edited files (LOC, delegation arms only):** `xa_render_compact.aln` (1,689: `xar-mnorm-match-form`), one arm in each target's match emitter (`py_js_ts_rust_expr` 2,897, `go` 1,891, `go_forms` 1,646, `erl` 2,201, `cpp_forms` 2,326, `swift_forms` 1,277, `kotlin_forms` 1,283), `xa_render_core.aln` (1,607: effect-token erasure, `xar-strip-bang` for `&`), `xa_render_core_traits.aln` (1,438)
- **`alien-fmt`:**
  - **New shard(s):** `tools/fmt/xa_fmt_t18.aln`
  - **Build list insertion:** `FMT_MODULES`: after `t15.aln`
  - **Edited files (LOC, delegation arms only):** `xa_fmt_discover.aln` (1,955), `xa_fmt_core.aln` (2,005)
- **`alien-link`:**
  - **New shard(s):** `tools/link/xa_xao_t18.aln` (`t18` records, `xal-t18-impl-eff-p`, `xal-verify-borrow-links`)
  - **Build list insertion:** `XAO_LINKER_MODULES`: after `tools/link/xa_xao_t15.aln`
  - **Edited files (LOC, delegation arms only):** `tools/link/xa_xao_t15.aln` (356: `xal-t15-trait2-members`, `xal-t15-trait2-p`, `xal-t15-impl2-p` lengths), `xa_xao_interfaces.aln` (2,798: `xal-xif-valid-meta-p`, `xal-xif-hdr-tparam-p`, `xal-xif-rec-head-p`, `xal-xif-valid-stub-ar-p`, `xal-compile-one-xao-nt`, `xal-merge-all-sigs-loop`, `xal-collect-externs-bin`, `xal-ext-sig-val` arms), `xa_xao_elf.aln` (2,634: `xal-scan-sigs`, `xal-sig-scanner-ver`), `xa_xao_objects.aln` (2,104: `XAO8`, slots 25 and 26), `xa_xao_build.aln` (1,914: `xal-check-dup-syms`), `xa_xao_cli.aln` (1,703: self-tests), `xa_xao_self_test.aln` (1,488)
- **`alien-fuzz`:**
  - **New shard(s):** `tools/fuzz/xa_fuzz_t18.aln` (`tools/xa_fuzz.aln` is 2,789 LOC)
  - **Build list insertion:** new `FUZZ_MODULES := tools/fuzz/xa_fuzz_t18.aln tools/xa_fuzz.aln`, with `build/alien-fuzz` switched to it
  - **Edited files (LOC, delegation arms only):** `tools/xa_fuzz.aln` (registry arm, +5)
- **CLI verifier:**
  - **New shard(s):** none
  - **Build list insertion:** n/a
  - **Edited files (LOC, delegation arms only):** `tools/alien_cli/xa_cli_verify.aln` (2,294): `xac-impl-constrained-p`
- **Self-test:**
  - **New shard(s):** none
  - **Build list insertion:** n/a
  - **Edited files (LOC, delegation arms only):** `tools/self_test/xa_st_phase0.aln` (1,533): `xat-phase0-t18-selfcheck`; `tools/self_test/xa_st_core.aln` (1,990): module list

### 11.5 Stage-0 Source Guard

A new Phase 0 check, `xat-phase0-t18-selfcheck`, reads the 176 compiler modules with the reader and fails on any
record pattern, type pattern (a `match` clause pattern headed by `record` or `:`), binding form (`if-some`,
`when-some`, `if-match`, `when-match`), `dyn` type, `pack-dyn`, trait effect parameter or impl effect argument, or
borrow type. Borrow types are matched by exact symbol, never by prefix: `&vec`, `&map`, `&record`, `&strbuf`,
`&i64-vec`, `&f64-vec`, `&f32-vec`, `&i32-vec`, `&u8-vec`, so `&rest` and `&open` never trip it. The cold bootstrap
therefore never needs Stage-0 evaluation support for any Wave-T18 form.

### 11.6 Swarm Workstreams (Disjoint Ownership)

- **R0:**
  - **Owner scope:** reservations (`record`, `:`, `dyn`, `&` names, the four forms in every mirror), empty new modules in the six lists, `xat-phase0-t18-selfcheck`
  - **Depends on:** none
  - **Gates:** Phase 0, fixed point, `make check` unchanged
- **A1:**
  - **Owner scope:** `xa_comp_mac_pat.aln`, `xa_comp_mac_match.aln`, `xa_comp_mac_expand.aln` arms
  - **Depends on:** R0
  - **Gates:** expansion byte-identity harness over the existing regress corpus, `t18a_*` value cases
- **A2:**
  - **Owner scope:** `xa_comp_match_ty.aln`, checker arms in `xa_comp_types_apply.aln`
  - **Depends on:** A1 marker format frozen
  - **Gates:** `t18a_*` rejection cases
- **B1:**
  - **Owner scope:** `xa_comp_traits_eff.aln`, `xa_comp_traits.aln`, `xa_comp_traits_mp.aln`, `xa_comp_traits_at.aln`, `xa-tr-make-spec` / `xa-tr-make-chk` / `xa-tr-stub-caps`
  - **Depends on:** R0
  - **Gates:** `t18b_eff_*`, fixed point
- **B2:**
  - **Owner scope:** `xa_comp_traits_dyn.aln`, `xa-tr-rw-method` arm, `xa_comp_caps.aln` arm, opacity arms, `xa_comp_mac_struct.aln` synthesized-struct flag
  - **Depends on:** B1
  - **Gates:** `t18b_dyn_*`, `-O1`/`-O2`/GC64K/AArch64
- **B3:**
  - **Owner scope:** interfaces: `xa_comp_mod_iface.aln`, `xa_comp_mod_xao.aln`, `xa_comp_modscope.aln`, `xa_comp_mac_module.aln`, `tools/link/*`, linker arms
  - **Depends on:** B1, B2, C1
  - **Gates:** two- and three-unit XAO cases
- **C1:**
  - **Owner scope:** `xa_comp_borrow.aln`, `xa_comp_caps_check.aln` arms, `xa_comp_mac.aln` / `xa_comp_types.aln` erasure arms, `xa_comp_o2_noalloc.aln`
  - **Depends on:** R0
  - **Gates:** `t18c_borrow_*`
- **C2:**
  - **Owner scope:** `xa_air_lower_plan.aln`, `xa_air_lower_expr.aln`, `xa_comp_o2_fbip.aln` (after `18db3f48c` lands)
  - **Depends on:** `18db3f48c` merged
  - **Gates:** `t18c_fbip_*`, `tests/compiler` label test, `alien-ir-verify`, Before/After benchmarks
- **C3:**
  - **Owner scope:** `xa_comp_effclaim.aln`, `xa_comp_types.aln` het-list functions, `xa_comp_types_unify.aln` `"h"` arm
  - **Depends on:** R0
  - **Gates:** `t18c_hetlist_*`, compat sweep
- **T-eval:**
  - **Owner scope:** `tools/eval/*`
  - **Depends on:** A1, B1, B2 frozen
  - **Gates:** eval modes of every case
- **T-verify:**
  - **Owner scope:** `tools/verify/*`
  - **Depends on:** same
  - **Gates:** verify self-tests, every fail-closed path
- **T-lean:**
  - **Owner scope:** `tools/lean/*`, `bench/verify/*` negative fixtures
  - **Depends on:** same
  - **Gates:** live Lean 4.36.0, `0 sorry`, `0 sorryAx`, negative fixtures fail as intended
- **T-render-fmt:**
  - **Owner scope:** `tools/render/*`, `tools/fmt/*`
  - **Depends on:** same
  - **Gates:** render self-test (10 targets, no new `[SKIP]`), `alien-fmt --check`
- **T-opt-fuzz-cli:**
  - **Owner scope:** `tools/opt/*`, `tools/fuzz/*`, `tools/xa_fuzz.aln`, `tools/alien_cli/xa_cli_verify.aln`
  - **Depends on:** A1, B1
  - **Gates:** opt self-test, fuzz smoke
- **S0:**
  - **Owner scope:** `tools/bootstrap/stage0_vm.c`, `tests/stage0_t18_parse.aln`
  - **Depends on:** B1
  - **Gates:** cold `make bootstrap`
- **D:**
  - **Owner scope:** `docs/*.md`, `README.md`, `AGENTS.md`
  - **Depends on:** all
  - **Gates:** `sync-doc-links.aln --check`, zero em dashes

Each worker builds in a session-unique scratch directory, commits after each passing gate, pushes its topic branch
with an explicit `refs/heads/<topic>:refs/heads/<topic>` refspec (never `main`), and goes through cross-model
adversarial review before merge, per `AGENTS.md`.

## 12. Test and Verification Matrix

### 12.1 Regress Corpus (`tests/regress/`)

Naming: `t18a_*` patterns and binding forms, `t18b_*` traits and `dyn`, `t18c_*` borrows, FBIP and heterogeneous
lists. Value cases list `modes=o1,o2,gc64k,eval,notc` (AArch64 runs automatically, `[SKIP]` without
`qemu-aarch64`); rejection cases list `o1,o2,gc64k`, plus `eval` when the message is an expander message.

- **`t18a_rec_route_ok`, `t18a_rec_area_ok`, `t18a_rec_describe_ok`:**
  - **Kind:** value
  - **Checks:** the Section 2.1 examples
- **`t18a_rec_pun_nested_ok`, `t18a_rec_open_extra_ok`, `t18a_rec_closed_extra_nomatch_ok`:**
  - **Kind:** value
  - **Checks:** puns, nesting, `&open`, closed exactness
- **`t18a_rec_default_lazy_ok`, `t18a_rec_default_once_guard_ok`, `t18a_rec_default_scope_ok`:**
  - **Kind:** value
  - **Checks:** a default with an observable side effect runs only when absent and at most once per arm attempt, also with a failing guard; defaults see the enclosing scope, not pattern binders
- **`t18a_rec_present_nil_ok`:**
  - **Kind:** value
  - **Checks:** `(:k p)` on a `(? T)` field present with `nil` matches; on an absent key it does not
- **`t18a_rec_probe_count_ok`:**
  - **Kind:** value (harness)
  - **Checks:** `--emit-air` of a required non-nullable field shows one map probe per field
- **`t18a_rec_unknown_key_rej`, `t18a_rec_missing_req_rej`, `t18a_rec_opt_on_req_rej`, `t18a_rec_default_type_rej`, `t18a_rec_dup_key_rej`, `t18a_rec_nonkw_rej`, `t18a_rec_open_pos_rej`:**
  - **Kind:** reject
  - **Checks:** Section 2.4 rule 5 and Section 2.6 messages
- **`t18a_type_union_ok`, `t18a_type_num_clip_ok`, `t18a_type_residual_ok`:**
  - **Kind:** value
  - **Checks:** binder types and residuals (`(: n num)` binds `i64`)
- **`t18a_type_inexact_rej`, `t18a_type_inexact_after_ok`, `t18a_type_any_exact_ok`, `t18a_type_any_inexact_rej`, `t18a_type_tparam_rej`:**
  - **Kind:** reject / value
  - **Checks:** admissibility, including residual-based admissibility after an earlier arm
- **`t18a_exh_missing_rej`, `t18a_exh_big_rej`, `t18a_exh_nil_rej`, `t18a_exh_record_disc_ok`, `t18a_exh_adt_union_ok`, `t18a_exh_adt_union_rej`, `t18a_exh_any_runtime_notc`:**
  - **Kind:** value / reject
  - **Checks:** exhaustiveness on unions, `int` vs `i64`, `(? T)`, discriminants, ADT in unions; `Match failure` at run time for an `any` scrutinee
- **`t18a_unreach_rej`, `t18a_unreach_guard_ok`:**
  - **Kind:** reject / value
  - **Checks:** reachability; a guarded arm covers nothing
- **`t18a_adt_nil_arm_ok`, `t18a_adt_two_types_ok`:**
  - **Kind:** value
  - **Checks:** `nil` arms and two data types in one typed match
- **`t18a_variant_record_rej`, `t18a_variant_colon_rej`:**
  - **Kind:** reject
  - **Checks:** reserved variant names
- **`t18a_untyped_identical`:**
  - **Kind:** value (harness)
  - **Checks:** the expansion of every existing regress case is byte-identical to the base
- **`t18a_if_some_ok`, `t18a_if_some_list_ok`, `t18a_if_some_typed_ok`, `t18a_if_match_ok`, `t18a_when_forms_ok`, `t18a_if_some_shape_rej`, `t18a_iflet_lib_unchanged_ok`:**
  - **Kind:** value / reject
  - **Checks:** binding forms; `lib/macros.aln` `if-let` behavior unchanged
- **`t18b_eff_store_ok`, `t18b_eff_cached_ok`, `t18b_eff_spec_split_ok`:**
  - **Kind:** value
  - **Checks:** the Section 3.1 example; `lookup__xat_mem` pure, `lookup__xat_disk` `!fs` (`--emit-air` harness check)
- **`t18b_eff_pure_caller_rej`, `t18b_eff_undeclared_rej`, `t18b_eff_unused_rej`, `t18b_eff_concrete_var_rej`, `t18b_eff_undetermined_rej`, `t18b_eff_shorthand_rej`, `t18b_eff_subset_rej`, `t18b_eff_overlap_rej`, `t18b_eff_method_mismatch_rej`:**
  - **Kind:** reject
  - **Checks:** Section 3.2 messages
- **`t18b_eff_caps_none_ok`, `t18b_eff_caps_none_rej`:**
  - **Kind:** value / reject
  - **Checks:** `--caps none` with only pure instances; with an `!io` instance declared
- **`t18b_eff_callback_neg_rej`:**
  - **Kind:** reject
  - **Checks:** an `!io` callback through a determined `!e` bound to `!pure`
- **`t18b_dyn_total_ok`, `t18b_dyn_list_ok`, `t18b_dyn_super_ok`, `t18b_dyn_assoc_ok`, `t18b_dyn_default_method_ok`, `t18b_dyn_generic_pack_ok`:**
  - **Kind:** value
  - **Checks:** `dyn` calls, collections, supertraits, bound associated types, default methods, packing inside a template
- **`t18b_dyn_unsafe_rej` (one per rule O1 to O4), `t18b_dyn_assoc_unbound_rej`, `t18b_dyn_dyn_effect_rej`:**
  - **Kind:** reject
  - **Checks:** object safety
- **`t18b_dyn_pack_effect_rej`, `t18b_dyn_implicit_rej`, `t18b_dyn_any_cast_rej`, `t18b_dyn_opaque_at_rej`, `t18b_dyn_opaque_equal_rej`, `t18b_dyn_forge_literal_rej`, `t18b_dyn_forged_notc`:**
  - **Kind:** reject / value
  - **Checks:** coercion, opacity, static forging; a forged value under `--no-typecheck` is a `Runtime type error` at the typed boundary
- **`t18b_dyn_variance_ok`, `t18b_dyn_variance_rej`:**
  - **Kind:** value / reject
  - **Checks:** covariant `!e` widens; a callback method makes it invariant
- **`t18b_dyn_tail_loop`:**
  - **Kind:** value
  - **Checks:** 1,000,000 `dyn` calls in a self tail loop, O(1) stack, one allocation per pack
- **`t18c_borrow_sum_ok`, `t18c_borrow_shared_ok`, `t18c_borrow_relend_ok`, `t18c_borrow_two_slots_ok`, `t18c_borrow_loop_ok`, `t18c_borrow_fbip_after_ok`:**
  - **Kind:** value
  - **Checks:** lending a `!vec` / `!strbuf` / `!map` / `!record` / packed vector and updating it in place afterwards; shared arguments; re-lending; two `&` slots; lending inside a loop; `rt_fbip_*` after the call (harness)
- **`t18c_borrow_ret_rej`, `t18c_borrow_store_rej`, `t18c_borrow_capture_rej`, `t18c_borrow_plain_pass_rej`, `t18c_borrow_update_rej`, `t18c_borrow_setq_rej`, `t18c_borrow_alias_ret_rej`, `t18c_borrow_sibling_consume_rej`, `t18c_borrow_bang_slot_rej`, `t18c_borrow_slice_rej`:**
  - **Kind:** reject
  - **Checks:** Section 5.2 rules
- **`t18c_borrow_pos_rej`, `t18c_borrow_lambda_rej`, `t18c_borrow_trait_rej`, `t18c_borrow_typename_rej`:**
  - **Kind:** reject
  - **Checks:** Section 5.1 positions and reservation
- **`t18c_borrow_ro_alias_audit`:**
  - **Kind:** value
  - **Checks:** one case per borrow-read builtin: the result is unchanged after an in-place update of the owner (Section 5.2 rule 6)
- **`t18c_fbip_mvlet_ok`, `t18c_fbip_typed_match_ok`, `t18c_fbip_map_literal_ok`, `t18c_fbip_o2_join_ok`:**
  - **Kind:** value
  - **Checks:** Section 6.3 shapes with `rt_fbip_*` labels at `-O1` and `-O2` (harness) and identical values to the copying build
- **`t18c_fbip_strbuf_join_cost`:**
  - **Kind:** value
  - **Checks:** the Section 6.1 loop at 200k iterations stays within 2x of the no-join loop (it is about 350x slower today)
- **`t18c_hetlist_car_cdr_rej`, `t18c_hetlist_nth_rej`, `t18c_hetlist_cadr_rej`, `t18c_hetlist_map_rej`, `t18c_hetlist_apply_rej`, `t18c_hetlist_reverse_rej`, `t18c_hetlist_cons_rej`, `t18c_hetlist_match_rej`:**
  - **Kind:** reject
  - **Checks:** Section 7.2 read sites
- **`t18c_hetlist_typed_ok`, `t18c_hetlist_plain_fn_ok`, `t18c_hetlist_closed_ok`:**
  - **Kind:** value
  - **Checks:** the typed escape hatch; a function owing nothing; closed element types unchanged
- **`t18a_type_vec_vs_struct_rej`, `t18a_type_map_vs_record_rej`, `t18a_type_struct_first_ok`:**
  - **Kind:** reject / value
  - **Checks:** predicate inclusion: `(: v (vec i64))` against `(or Pt (vec i64))` and `(: m (map str i64))` against `(or Cfg (map str i64))` without an earlier struct / record arm; accepted with it
- **`t18a_type_bool_union_ok`, `t18a_type_bool_field_ok`, `t18a_type_bool_strict_notc`:**
  - **Kind:** value
  - **Checks:** the strict `bool` test inside `(or bool str)`, `(? bool)` and a `(record (:b bool))` field; a non-boolean symbol fails it under `--no-typecheck`
- **`t18a_type_exact_any_ok`, `t18a_type_inexact_nominal_any_rej`, `t18a_type_claim_any_rej`, `t18a_type_row_record_any_rej`, `t18a_type_refined_any_rej`:**
  - **Kind:** value / reject
  - **Checks:** recursive exactness against `any`: exact struct and record accepted; parameterized nominal, claim-carrying `fn` type, row-variable record and refined alias rejected
- **`t18a_rec_opt_subpattern_ok`, `t18a_rec_opt_subpattern_absent_ok`, `t18a_rec_default_refutable_rej`, `t18a_rec_default_in_or_rej`, `t18a_rec_pun_t_rej`, `t18a_rec_default_t_rej`:**
  - **Kind:** value / reject
  - **Checks:** `(:k :opt p)` tests `p` over the value or over `nil`; defaults need a binder; no defaults in `or`; `t` / `nil` are never binders
- **`t18a_rec_multi_record_order_ok`:**
  - **Kind:** value
  - **Checks:** an arm with two record patterns whose second structural test fails runs neither default (an observable default)
- **`t18a_rec_pattern_map_member_rej`, `t18a_rec_pattern_map_member_ok`:**
  - **Kind:** reject / value
  - **Checks:** a record pattern over `(or (record (:cb (fn () i64))) (map sym (fn () i64 !io)))` binds `cb` to the join, so a pure function calling it is rejected (`requires !io`); a `(map sym i64)` member gives `i64` / `(? i64)` binders
- **`t18a_rec_shadowed_plus_ok`:**
  - **Kind:** value
  - **Checks:** a user binding of `+` and `fx+` in scope does not change the closed-record count test
- **`t18a_if_match_irrefutable_ok`, `t18a_if_some_typed_chain_ok`, `t18a_if_some_typed_chain_rej`:**
  - **Kind:** value / reject
  - **Checks:** no reachability error on the synthetic `if-match` arm; typed binders checked at every placement
- **`t18a_adt_option_fields_ok`, `t18a_adt_union_fields_ok`:**
  - **Kind:** value
  - **Checks:** variant field binders keep their declared types under `(? Sh)` and `(or Sh i64)` scrutinees
- **`t18a_generic_typed_match_ok`, `t18a_passb_marker_ok`:**
  - **Kind:** value
  - **Checks:** a typed match inside a constrained generic sees instantiated types in each specialization; Pass B dispatches a trait call on a pattern binder
- **`t18a_walker_module_ok`, `t18a_walker_alias_ok`, `t18a_walker_macro_ok`, `t18a_walker_opt_ok`:**
  - **Kind:** value
  - **Checks:** Section 2.5.7: module-qualified names in defaults and pattern types, an alias as a pattern type, a user macro whose expansion contains a record pattern, `alien-opt` binder tracking
- **`t18b_eff_norm_ok`, `t18b_eff_pimpl_where_ok`, `t18b_eff_contra_where_ok`, `t18b_eff_contra_where_rej`, `t18b_eff_t11_seed_pure_ok`:**
  - **Kind:** value / reject
  - **Checks:** effect normal form (`(!e !io)` under `!pure`); `:where` on a parameterized impl; contravariant constraint checks; a Wave-T11 impl record seeded as `!pure`
- **`t18b_dyn_pack_effectful_nodyn_ok`, `t18b_dyn_pack_pure_noescape_ok`, `t18b_dyn_untyped_funcall_dyn_rej`:**
  - **Kind:** value / reject
  - **Checks:** packing an `!fs` impl needs no `!dyn` and **sets** `EFF_ESCAPE` (XAO harness check); packing only pure instances leaves it clear; an untyped `funcall` in the packing module still needs `!dyn`
- **`t18b_dyn_any_funcall_rej`:**
  - **Kind:** reject (1 unit and 2 units)
  - **Checks:** an `!fs` `dyn` value passed to an unannotated parameter of a pure function that `funcall`s `(vec-ref x 2)`: rejected in one unit (`requires !dyn`) and across two units (`cannot link pure dynamic closure call with escaping effectful closure`)
- **`t18b_dyn_pack_invariant_rej`, `t18b_dyn_pack_contra_ok`, `t18b_dyn_assoc_mismatch_rej`:**
  - **Kind:** reject / value
  - **Checks:** variance-directed packing; associated-type equality at the pack
- **`t18b_dyn_diamond_order_ok`, `t18b_dyn_thunk_effects_ok`, `t18b_dyn_vec_pattern_rej`:**
  - **Kind:** value / reject
  - **Checks:** depth-first pre-order slot order with de-duplication; each thunk carries only its own method's effects (a pure method of an `!fs` instance gets a pure thunk, visible in `--emit-air`); vector and non-`dyn` type patterns on `dyn` values are rejected
- **`t18c_borrow_and_or_rej`, `t18c_borrow_return_val_rej`, `t18c_borrow_values_rej`, `t18c_borrow_setq_rhs_rej`, `t18c_borrow_bang_binder_rej`, `t18c_borrow_lambda_read_rej`:**
  - **Kind:** reject
  - **Checks:** Section 5.2 rule 3 escape forms and rule 2 capture-first
- **`t18c_borrow_public_def_ok`, `t18c_borrow_firstclass_ok`, `t18c_borrow_record_ok`:**
  - **Kind:** value
  - **Checks:** a public `def` with a `&` parameter is host-callable and first-class (`stringp` slot tests); `(&record ...)`
- **`t18c_fbip_o2_join_noreuse_ok`, `t18c_fbip_o2_join_mentions_ok`:**
  - **Kind:** value
  - **Checks:** `-O2` joins: no reuse claimed when no arm updates; a join whose test mentions the parameter keeps the copying routine, same values
- **`t18c_hetlist_let_bound_rej`, `t18c_hetlist_append_rej`, `t18c_hetlist_nested_rej`, `t18c_hetlist_rebuilders`:**
  - **Kind:** reject / self-test
  - **Checks:** the obligation survives a `let`, `append` and nesting; every `"h"` rebuilder is in the Section 7.2 table

### 12.2 Tool Self-Tests and Gates

- `alien-eval`: every `eval`-mode case plus `xa_eval_t18_tests.aln` (record pattern semantics, `pack-dyn` printing
  parity, binding forms).
- `alien-verify`: `xa_verify_t18_selftest.aln`: record and type pattern facts, pure instances verified, impure
  instance and `dyn` fail-closed paths (each must fail; none may pass vacuously), zero-instance targets `ok:false`.
- `alien-lean`: `xa_lean_selftest_t18.aln`; negative fixtures in `bench/verify/` registered as expected-failure jobs
  in `bench/verify/run_verify.aln` (a forged pure instance calling an `!io` helper; a record pattern that skips a
  required key against a closed record; `(: n i64)` followed by `(: b int)` that must not accept a BigInt in the first
  arm through `aIsFix61`; a trapping default that must yield its error rather than fall through to a later arm);
  `make verify` on live Lean 4.36.0 with `0 sorry`, `0 sorryAx`.
- `alien-opt`: `xa_opt_selftest_t18.aln` (binder collection for `(: p T)`, record puns).
- `alien-render`: Section 10.2 for all 10 targets with the execution checks the host provides.
- `alien-fmt`: idempotence on every new regress file and on every example in this document.
- `alien-link`: two-unit XAO builds: (a) trait with effect parameters in one unit, impls and callers in another;
  (b) a `dyn` value packed in one unit and called in another; (c) a `&` helper exported from one unit, lent a
  `!vec` from another and updated in place afterwards; (d) a caller compiled against an object-only extern (no XIF1
  stub and no borrow mask), which treats the slot as consuming and so links whether or not the callee exports a
  mask; (e) a callee whose borrow mask was removed after its caller was checked against it
  (`cross-unit &borrow contract mismatch`), also when no unit in the link exports any borrow mask (the checked maps
  are iterated unconditionally); (f) a pre-Wave-T18 linker rejecting the `t18` marker and an `XAO8` object; (g) an
  `XAO7` object decoding with empty borrow slots; (h) two `__xat_` COMDAT duplicates that differ only in a borrow
  mask, rejected by `xal-check-dup-syms`; (i) a `&` parameter at index 60, which is not published and is consumed by
  a cross-unit caller.
- Stage-0: cold `make bootstrap`; `make stage0-smoke` (Section 10.3) runs `tests/stage0_t15_smoke.aln` and
  `tests/stage0_t18_parse.aln`, `[SKIP]` without a C compiler.
- Compiler: Stage-2 == Stage-3, `make templates-check`, Phase 0 (size lint, modlist sync, sibling collisions,
  `xat-phase0-t18-selfcheck`), `make check`.

### 12.3 Compatibility and Performance Gates

- **Compat sweep** (`tools/scripts/t18-compat-sweep.aln`): compiles every `.aln` under `lib/`, `examples/`,
  `tests/` and `bench/` on the base and the Wave-T18 compiler with identical flags; any newly failing file is a
  blocker. Expected: zero (the reserved names have no users; the closed Section 1.4 gap and the Section 7 hole have
  no users in the sweep set; any that appear are fixed in the same workstream).
- **XIF stability:** every unit using no Wave-T18 feature keeps byte-identical XIF1 and XAO text.
- **Compile time:** Stage-2 self-compile wall time and instructions within noise of the base; warm and cold
  `bench/mini_alien` compile times reported; quiet load windows only.
- **Runtime:** (1) the Section 6.1 joins Before vs After (`strbuf`, `!vec`, `!map`, packed vectors) at `-O1` and
  `-O2`; (2) a `dyn` dispatch loop against the same loop through a monomorphized trait call and through a
  hand-written closure-record struct, reporting per-call cost and allocations per pack; (3) a record-pattern
  dispatch loop against the equivalent `get` / `has` chain. Measured overheads are reported as they are.

## 13. Wave-T19 Porting Targets

Per the type-change follow-through rule, Wave-T19 ports the codebase in small verified diffs, then runs a
compile-time and runtime performance round.

- **`lib/acr_http.aln` (records since Wave-T16, `(record (:method str) ...)` at its request types):**
  - **Today:** route matching reads `(get req ':method)` / `(get req ':path)` field by field (15 lines of `get` / `get-or` on `req` / `opts`)
  - **Port:** record patterns with literal `:method` sub-patterns; typed exhaustive dispatch over the request record union
- **`lib/acr_h2.aln`, `lib/acr_observer.aln`, `lib/mvc/app.aln`, `lib/mvc/router.aln`, `lib/ml/serve_gpu.aln`:**
  - **Today:** `(get req ':k)` / `(get-or opts ':k d)` chains (8, 5, 13, 6 and 4 lines)
  - **Port:** record patterns with `:opt` defaults
- **`lib/prop.aln`:**
  - **Today:** `PropCand` is a hand-written closure record (`(test (fn () Verdict))`, `(show (fn () str))`, `(kids ...)`)
  - **Port:** a `(trait (Candidate c) ...)` and `(dyn Candidate)`, one allocation per candidate instead of one per field closure
- **`lib/graph.aln` `(trait (Seq c) ...)`, `lib/str.aln` `(trait (Ord a) ...)` / `(Convert a b)`, `lib/ml/num_cast.aln` `(trait (Cast a b) ...)`:**
  - **Today:** pure traits only
  - **Port:** effect parameters where an impl wraps an effectful source (file-backed sequences), `dyn` where heterogeneous collections are needed
- **`lib/graphql_print.aln` (232 lines mentioning `!strbuf`), `lib/browser/aml_bin_enc.aln` (150), `lib/dns.aln` (148), `lib/web/html.aln` (91):**
  - **Today:** read-only helpers take and return `!strbuf` or force a `let*` re-binding to keep in-place pushes
  - **Port:** `&strbuf` parameters for the read-only helpers; separator pushes written through `if` joins (Section 6)
- **`lib/db/pager.aln` (267 lines mentioning unique vector types), `lib/crypto_mlkem_ntt.aln` (160), `lib/pathfind_road.aln` (143), `lib/html5_dom.aln` (139), `lib/html5_body.aln` (123), `lib/graph.aln` (109):**
  - **Today:** readers either consume the `!vec` (forcing a copy or a `values` thread) or duplicate logic for shared and unique inputs
  - **Port:** `(&vec T)` / `&i64-vec` reader helpers shared by both
- **`examples/traits_demo.aln`, `examples/macros_demo.aln`:**
  - **Today:** Wave-T9C / T11 / T15 showcases; `if-let` via `(import macros)`
  - **Port:** an effect-trait and `dyn` section; a typed-match and `if-some` section, wired into `make examples`

### 13.1 Porting Status

- **Track 1** (`e8bc9f371`): record patterns, `:opt` defaults and `if-some` / `when-some` in `lib/acr_http.aln`,
  `lib/acr_h2.aln`, `lib/acr_observer.aln`, `lib/ml/serve_gpu.aln` and `examples/ml/serve_llm.aln`, plus the
  typed-match and `if-some` section of `examples/macros_demo.aln`. `lib/mvc/app.aln` and `lib/mvc/router.aln`
  keep their `get` / `get-or` chains.
- **Track 2** (`6f128fd07`): `&` reader parameters and branch-merge joins in `lib/graph.aln`,
  `lib/pathfind_road.aln`, `lib/search_limits.aln`, `lib/graphql_print.aln`, `lib/dns.aln` and
  `lib/web/html.aln`. The other borrow targets in the table above are not ported yet.
- **Track 3**: `examples/traits_demo.aln` gains a Wave-T18B section (an effect-polymorphic `(trait (Store s !e))`
  with a pure `MemStore`, an effect-preserving `(Layered s)` impl, the generic `fetch-or`, and heterogeneous
  `(dyn Show)` and `(dyn Store)` lists) that still runs under `--strict-types --caps none`, `--sandbox` and
  `--safe-jit`. The effectful `!fs-ro` `FileStore` instance lives in the companion `examples/traits_fs_demo.aln`,
  because `--caps none` refuses every capability-declaring function in a module. `tests/regress/t19_traits_demos_ok`
  runs both under their capability bounds.
- **`lib/prop.aln` stays on its closure record.** A `(trait (Candidate c))` / `(dyn Candidate)` port compiles
  and keeps the suite digest in every mode, but it is not backward compatible. Every `dyn` type carries a definite
  effect claim, so a `PropCase` (whose tree function returns the trait object) no longer accepts an untyped value,
  and untyped callers such as `tools/scripts/alien-prop.aln` fail to compile. Packing a `(RoseCand a)` receiver
  also needs a `:where (Candidate (RoseCand a))` template whose type argument every call site can infer. On the
  property suite it allocated 0.05% fewer bytes and ran about 3% slower, so the closure record stays.
- **`lib/graph.aln`, `lib/str.aln`, `lib/ml/num_cast.aln` keep pure traits.** No impl wraps an
  effectful source, and adding an effect parameter to an exported trait rejects the constraint shorthand
  (`(c Seq)`, `(a Ord)`) that pure callers may use (rule 10 of Section 3.2). `Ord` (binary `Self`), `Convert` and
  `Cast` (two type parameters) are not object safe, and no caller needs a heterogeneous `Seq` collection.
- **Compiler follow-ups found by the `prop.aln` prototype: fixed in Wave-T20 Track 3.** (1) A trait method call on a
  value typed by an alias of a `dyn` type, `(type PropCand (dyn Candidate))`, used to resolve as a static call
  (`type  dyn:t does not implement trait t`). Alias expansion writes the nominal as a `(struct | dyn:t|)` reference,
  which the dyn receiver test now looks through, so the call dispatches, packs and stays opaque exactly as through the
  spelled type. (2) Inside a constrained template's check copy, and in a generic such as `lseq-map` re-checked at a
  `dyn` type argument, a nullary constructor such as `(LNil)` returned at `(LSeq (dyn T))` used to type as
  `(LSeq any)` and was rejected. Pass B now gives such a call its expected type when that type applies the
  constructor's own ADT and mentions a dyn nominal or an open type variable (a `__xa_dynnull` marker). The checker
  honors the marker only when the callee is that ADT's generated nullary constructor (no parameters, a tag-only body
  no source can spell), so a user definition that reuses the constructor's name never matches: a nullary variant
  holds no value, so it inhabits every instance. (3) `pack-dyn` of a receiver type with an unconstrained type
  variable used to be refused outside a constrained template. When the trait and every supertrait resolve through a
  blanket impl of the receiver's constructor with no element constraint, and the dyn spec binds no associated type,
  the pack now goes through that impl's one generic instance (its type variables stay header parameters of the
  generated helper, which also serves a blanket-impl method call on an open receiver such as `(list a)`); a
  constrained blanket impl is still refused. Separately compiled units also resolve a trait method called directly
  on a sibling function's result (`(read-key (mk-mem) "k")` with `mk-mem` returning `(dyn Source)` from another
  unit), because Pass B now reads the result types of sibling `xif-sig` stubs, associated-type bindings and effect
  parameters included. The `t20_dyn_ergo_*` regression cases cover all four. Wave-T21 Track 6 closed the two
  cross-unit follow-ups: a sibling unit's generated nullary constructor takes the marker too (its interface stub
  carries the tag-only body as proof, so a user definition of that name never qualifies), and a dyn type binding an
  associated type keeps its type when the trait's own unit returns it (`t21_papercuts_dyn_xu_live`).

## 14. Documentation Updates

- **`docs/language-guide.md`:** New sections "Record and Type Patterns", "Exhaustive Typed `match`", "`if-some`, `when-some`, `if-match`, `when-match`", "Effect-Polymorphic Traits", "`dyn` Existentials", "Read-Only Borrows `(&T)`"; the trait rules list (the `trait values are not first class` bullet, line 952 at the base commit) and the type table updated; the `if-join` FBIP bullet of `18db3f48c` extended with the Section 6.3 shapes.
- **`docs/api-reference.md`:** The four binding forms, `pack-dyn`, the `lib/macros.aln` note that `if-let` is unchanged.
- **`docs/verification-and-security.md`:** Pure and impure instance rules, `dyn` fail-closed rules, borrow erasure, the closed heterogeneous-list claim case; the "no first-class trait objects" sentence (around line 420) updated.
- **`docs/internals.md`:** Module count (176 = 156 core + 20 ACR), the five new modules, the marker specs, the `dyn` layout, the borrow value kind, the removed Known Issue "Negative effect claims inside heterogeneous list literals".
- **`docs/cli-and-tooling.md`:** `alien-render` mappings, `alien-fmt` layout rules, the `UNIQ_BORROW` / `UNIQ_BORROW_CHECKED` XAO lines, the `XAO8` binary format, the `make stage0-smoke` target.
- **`docs/AIR.md`:** Note that `dyn` values are plain vectors and thunks ordinary entries (no new kind).
- **`AGENTS.md`:** The 15-tool list is already current; only the module count changes (row below).
- **`docs/WAVE-T15-DESIGN.md`:** Status note: first-class trait objects (a Wave-T15 non-goal) are specified here.
- **`README.md`, `AGENTS.md`:** Module count in "Stage-0 Compliance" and the layout line.

Every doc change runs `./tools/scripts/sync-doc-links.aln --check` (zero errors, zero drift) and an em dash scan.

## 15. Non-Goals, Risks and Rejected Alternatives

**Non-goals this wave:** `dyn` for multi-parameter traits; implicit coercion into `dyn`; `dyn` equality or hashing;
a shared vtable (blocked by the absence of top-level values); old-space HAMT node reuse for `!map` (needs a
per-node ownership bit); borrows on `let` binders, returns or fields (lexical parameter borrows only); mutable
borrows; exhaustiveness for untyped matches (kept byte-identical); `alien-verify` / `alien-lean` models of `dyn`
dispatch (a closed-world bounded witness over the pack sites of a verified target is a Wave-T19 option); changing
`lib/macros.aln` `if-let` semantics.

**Risks and mitigations:**

- **The checker cannot rewrite the module, so pattern typing depends on markers surviving every pass between the expander and the strip:** The markers reuse the 4-slot `__xa_uniq` shape that ADT field reads already carry through the same passes; a harness check asserts the strip leaves none behind and that `--no-typecheck` output is unchanged by them.
- **Inexact type tests could narrow unsoundly:** Admissibility (Section 2.4 rule 2) over residual atoms; `any` admits exact tests only; fuzz family `t18a` cross-checks binder types against `alien-eval`.
- **Effect substitution in specializations diverges from the check copy:** The check copy keeps `!e` symbolic and the caps checker validates both; `t18b_eff_spec_split_ok` pins the specializations.
- **`dyn` forging through untyped code:** Unnameable tag, metadata-only struct (no constructor), static refusal of the literal, boundary guards, closure-only slots (memory safe); effect claims are static, as for every effect-parameterized struct.
- **Predicate overlap (`vecp` passes structs, `mapp` passes records):** Admissibility reads the predicate inclusion table, never class disjointness, and exactness is recursive (Section 2.3); the `t18a_type_*_vs_*` cases pin both.
- **Borrow reads that alias storage:** The read set is the audited `!T` set; `t18c_borrow_ro_alias_audit` checks every entry; anything else is an escape.
- **C2 depends on an unmerged branch:** Stated prerequisite (Section 6.2); C2 is the only workstream that waits for it.
- **C3 rejects existing heterogeneous-list reads:** Only lists with an obligation-owing element change; the compat sweep gates it.
- **Headroom in `xa_comp_traits_mono.aln` (349) and `xa_comp_types.aln` (405):** Thin arms only; logic lives in the new modules (Section 11.3 totals stay at least 300 lines under the cap).

**Rejected alternatives:**

- `(x i64)` or `(is x i64)` / `(the i64 x)` type patterns: the first already means a struct or variant pattern;
  `is`, `the` and `as` are legal struct and variant names and existing function names.
- Making `if-let` a compiler builtin: it would collide with `lib/macros.aln`'s own `defmacro if-let` (which a
  reserved name would reject) and with user definitions; the runtime test would not change anyway.
- Type-directed lowering of record patterns (choosing `map-get` alone when the checker proves a field present): the
  checker only validates and may be deferred or disabled, so lowering cannot depend on it; the `nil`-only second
  probe gets the same cost without it.
- `as-dyn` as the coercion name: taken by `tests/acr/t12_links_supervisor.aln`.
- A closure-record or shared-vtable `dyn` layout, a pair layout and a new runtime tag: Section 4.3.
- Requiring `!pure` for constraint shorthand on effect-parameterized traits: an implicit `!pure` would silently
  reject effectful impls at a distance; explicit effect arguments keep the contract visible.

## 16. Review Findings Map

Three independent reviewers, labelled R1, R2 and R3 (finding ids such as "R2 H4" are the reviewer's own
numbering). Every finding is settled; the rightmost column names where.

### 16.1 Round 1

- **1a:**
  - **Finding (reviewer ids):** Runtime-class inclusion: `vecp` passes structs, ADTs, `pvec`, `dyn`; `mapp` passes records; `symbolp` passes `t`; open and optional records overlap (R1 C1, R2 H2/H3, R3 M3)
  - **Fix:** Predicate inclusion table; admissibility over every residual atom whose values may pass the predicate
  - **Section:** 2.3, 2.4 rule 2
- **1b:**
  - **Finding (reviewer ids):** Recursive exactness; inexact types never admissible against `any` (R2 H4/H5)
  - **Fix:** Five-clause recursive definition; claim-carrying, parameterized, refined, row-variable and `dyn` types inexact
  - **Section:** 2.3
- **1c:**
  - **Finding (reviewer ids):** `bool` in unions, options and record fields; no silent `nil` guard (R2 H3, R3 M3)
  - **Fix:** `xa-mpat-type-test` over raw types with the Pre-B `stbl`, strict `bool` everywhere, compile error instead of `nil`
  - **Section:** 2.3, 2.5.3
- **1d:**
  - **Finding (reviewer ids):** Negative regressions
  - **Fix:** `t18a_type_vec_vs_struct_rej`, `t18a_type_map_vs_record_rej`, `t18b_dyn_vec_pattern_rej` and the exactness and `bool` cases
  - **Section:** 12.1
- **2a:**
  - **Finding (reviewer ids):** `:opt` sub-patterns not tested; refutable `:opt` + default ordering (R1 C2, R2 M1)
  - **Fix:** `(:k :opt p)` tests `p` over the value or `nil`; defaulted fields take a binder or `_` only; two phases per arm
  - **Section:** 2.1, 2.5.2
- **2b:**
  - **Finding (reviewer ids):** Multi-record arms, flattening, at-most-once probes and defaults (R1 C2, R3 L2)
  - **Fix:** Arm-wide flattening; all structural tests of all records before any default; no defaults inside `or`
  - **Section:** 2.1, 2.5.2
- **2c:**
  - **Finding (reviewer ids):** Plain `+` in generated code (R2 M2)
  - **Fix:** `__xa_b_fx+` / `__xa_b_fx=`
  - **Section:** 2.5.2
- **2d:**
  - **Finding (reviewer ids):** `route` example binds `t`; `t` / `nil` as binders (R2 L8)
  - **Fix:** Example uses `tmo`; puns and defaulted binders `t` / `nil` rejected
  - **Section:** 2.1, 2.6
- **3a:**
  - **Finding (reviewer ids):** Pre-B `stbl` schema; `dyn` usable at step 7 (R1 C3, R3 H2)
  - **Fix:** Section 2.5.0 schema; Pass A emits metadata-only `dyn` struct records and `" ?dyn:<t>"` seeds; object safety moves to Pass A
  - **Section:** 2.5.0, 4.2, 8
- **3b:**
  - **Finding (reviewer ids):** Default is an expression, pattern type is a type position, in every pre-expansion walker (R2 H6, R3 M6)
  - **Fix:** One stated rule and a walker table covering module flattening, alias expansion, `modscope`, the user-macro expander, `xa-ref-desugar`, `alien-fmt`, `alien-eval`, `alien-opt` (including the four binding forms)
  - **Section:** 2.5.7, 10.1
- **4a:**
  - **Finding (reviewer ids):** `if-match` synthetic `_` arm trips reachability (R1 M4)
  - **Fix:** Arms carry a `synthetic-p` flag; synthetic arms are exempt
  - **Section:** 2.4 rule 8, 2.5.1, 2.5.6
- **4b:**
  - **Finding (reviewer ids):** Typed binders in multi-binding `if-some` (R2 M3)
  - **Fix:** A typed binder appears, and is checked, at every placement
  - **Section:** 2.5.6
- **4c:**
  - **Finding (reviewer ids):** Pass B inferencer ignores the markers; template substitution into marker types (R2 M4)
  - **Fix:** `xa-tr-rw-uniq`, `xa-tr-call-ty`, `xa-tr-rw-bnds`, `xa-tr-pat-env` read them; specialization substitutes quoted marker types
  - **Section:** 2.5.1, 3.2 rule 13
- **4d:**
  - **Finding (reviewer ids):** Variant fields under `(? Sh)` / `(or Sh ...)` fall back to `any` (R2 M5)
  - **Fix:** Variant arms read fields from a gensym narrowed by `__xa_mty`
  - **Section:** 2.4 rule 4, 2.5.4
- **5a:**
  - **Finding (reviewer ids):** B8 contradicts Section 4.3 (R1 H1, R2 H1, R3 M5)
  - **Fix:** B8 now states the inline vtable `#(tag self th1 ... thN)`
  - **Section:** 0, 4.3
- **5b:**
  - **Finding (reviewer ids):** Diamond supertrait slot order (R1 H2.3, R3 L4)
  - **Fix:** Depth-first pre-order with first-visit de-duplication, with a worked diamond
  - **Section:** 4.3
- **6a:**
  - **Finding (reviewer ids):** `:where` on parameterized impls across lowering and metadata (R1 C4, R3 M2)
  - **Fix:** `xa-tr-pimpl-tps`, `xa-tr-pimpl-hps`, `xa-trmp-lower-impl`, `xa-trmp-meta2-impl` (effect arguments stripped before `pats` / `comp`), `xa-trmp-iface-ivars`, Wave-T11 records seeded all-`!pure`
  - **Section:** 3.2 rules 7, 9, 11; 9.1
- **6b:**
  - **Finding (reviewer ids):** Compound effect-clause normalization (R1 H3)
  - **Fix:** Normal form (substitute, flatten, drop `!pure`, de-duplicate, sort) before `xa-tr-eff-same-p`
  - **Section:** 3.2 rule 6
- **6c:**
  - **Finding (reviewer ids):** `meta2` arities and linker validators (R1 M3, R3 M2)
  - **Fix:** `__xa_impl_meta2` new 7th element (index 6), `__xa_trait_meta2` 9th element; `xal-t15-trait2-members` / `-trait2-p` accept 8 or 9, `xal-t15-impl2-p` 6 or 7; `xal-xif-valid-meta-p` accepts `"t18"`; `xal-xif-hdr-tparam-p` accepts list effect arguments; `xal-xif-rec-head-p` accepts `&record`
  - **Section:** 9.1
- **7a:**
  - **Finding (reviewer ids):** `pack-dyn` thunk references trip `!dyn` / `EFF_ESCAPE` (R3 H1, R2 H7)
  - **Fix:** `__xa_dynpack` arms in `xa-fncap-check-escfns` and `xa-fncap-mark-targs-clo-ok`; the pack pays no effect and needs no `!dyn`; `__xa_dynm` calls charge the method's effects and never count as pure indirect calls; regressions with an untyped `funcall` in the same module (Round 2 refines the `EFF_ESCAPE` rule, item R3 H1 in Section 16.2)
  - **Section:** 4.5, 12.1
- **7b:**
  - **Finding (reviewer ids):** Variance-directed `pack-dyn` and constraint checks (R2 H8, R1 H2)
  - **Fix:** Covariant subset, contravariant superset, invariant equality, for packs and for rule 12 constraints; `t18b_dyn_pack_invariant_rej`
  - **Section:** 3.2 rules 5, 12; 4.4
- **7c:**
  - **Finding (reviewer ids):** Associated-type equality at the pack (R2 M6)
  - **Fix:** Checked per bound associated type; `t18b_dyn_assoc_mismatch_rej`
  - **Section:** 4.4, 12.1
- **7d:**
  - **Finding (reviewer ids):** Synthesized struct generates public `make-` / `-p` and collides across units (R1 H2, R3 L4)
  - **Fix:** Metadata-only `(__xa_struct_meta " dyn:<t>" ...)`, no `defun`s, never picked by `xa-xif-pick`
  - **Section:** 4.3, 9.1
- **7e:**
  - **Finding (reviewer ids):** Thunk effect clause; `__xa_dynself` intercept; `xa-gtyp-mfld-spec` collision; `pack-dyn` reservation; Stage-0 effect arguments (R2 M7/L2, R3 L4)
  - **Fix:** Thunk clause `sigma_C(effs(m))`; `__xa_`-headed specs dispatched first and refused by `xa-gtyp-mfld-spec`; `pack-dyn` in every mirror; `s0_eval_impl_decl` skips effect arguments without counting them in `ntargets` / `ntys`
  - **Section:** 2.2, 2.5.1, 4.5, 10.3
- **8a:**
  - **Finding (reviewer ids):** `(bor . base)` leaks into `UNIQ_EXPORT`, host-call and first-class rejection (R1 C5, R3 H3)
  - **Fix:** `xa-xao-pu-mask` and `xa-uq-any-nonnull-p` test `stringp`
  - **Section:** 5.2
- **8b:**
  - **Finding (reviewer ids):** Binary XAO format and object slots (R3 H3, R2 L5)
  - **Fix:** `XAO8`: 22 sections, 100-byte header, new object slots 25 and 26, slots 18 to 24 untouched; `XAO7` still decodes
  - **Section:** 9.2
- **8c:**
  - **Finding (reviewer ids):** `xal-scan-sigs` extern masks, scanner version, unconditional checked-map iteration, COMDAT borrow masks (R3 M1, R2 L6)
  - **Fix:** ` ?xb` masks and a `bor-bin` summary slot, `"xsg8-scan-v8"`, `xal-verify-borrow-links` iterates every caller's map, `xal-check-dup-syms` compares borrow masks
  - **Section:** 9.2
- **8d:**
  - **Finding (reviewer ids):** `&` at parameter index 60 or above (R2 L7)
  - **Fix:** Checked in-unit, never published, consumed by cross-unit callers (sound)
  - **Section:** 9.2
- **8e:**
  - **Finding (reviewer ids):** Link test (d) contradiction; `xa-bor-mask` naming (R2 L10, R3 M1)
  - **Fix:** Test (d) rewritten as an object-only extern; one name, `xa-bor-mask`
  - **Section:** 9.2, 12.2
- **8f:**
  - **Finding (reviewer ids):** Callee escape completeness: capture before `'shared`, `and` / `or`, `return-val` / `values`, `__xa_setq` both sides, `ro-arg` accepting `ubor`, `&record`, impl bodies, `!` binder (R1 M1, R2 L5)
  - **Fix:** Rules 1 to 4 of Section 5.2 and the grammar notes
  - **Section:** 5.1, 5.2
- **9:**
  - **Finding (reviewer ids):** `-O2` join awareness details; 6.3 #3 example (R1 M2, R2 L1)
  - **Fix:** Join subexpressions returned in the check list, `has-reuse` only for an updating arm, `&` filtered in `xa-o2-mlin-init-flags`; example is a join of two literals
  - **Section:** 5.3, 6.3
- **10:**
  - **Finding (reviewer ids):** Heterogeneous-list slot 3 lost by rebuilders; `pos`; nested lists (R1 C6, R2 H9)
  - **Fix:** Complete rebuilder table with a source-scan self-test; slot 3 pushed with `pos`; `xa-gtyp-het-closed-p` treats obligated lists as open; `src/xa_comp_types_join.aln` in 11.3; `let`-bound, `append` and nested regressions
  - **Section:** 7.2, 11.3, 12.1
- **11:**
  - **Finding (reviewer ids):** Lean and `alien-verify` precision (R3 M4, R2 L10)
  - **Fix:** `aIsFix61` and the explicit `[-2^60, 2^60-1]` range; defaults evaluated in arm order with error propagation in Lean; Lean fails closed on `fn`, `slice`, `pid`, `future` tests; fixtures
  - **Section:** 10.1, 12.2
- **12a:**
  - **Finding (reviewer ids):** 15 native tools (R2 L3)
  - **Fix:** Section 10 covers the MVC CLI (no change)
  - **Section:** 10
- **12b:**
  - **Finding (reviewer ids):** `(: n i64)` rendering (R2 L4)
  - **Fix:** Range-checked renderings for every target
  - **Section:** 10.2
- **12c:**
  - **Finding (reviewer ids):** Stage-0 test unwired; Phase 0 token list (R1 M5, R3 L1)
  - **Fix:** `make stage0-smoke` wired into `make check`; exact borrow tokens
  - **Section:** 10.3, 11.5
- **12d:**
  - **Finding (reviewer ids):** Section 11.3 base, language-guide line, A2 vs 2.2 on `cons`, `xa-chk-user-type-name` delegation (R2 L9, R3 L3)
  - **Fix:** 11.3 uses the status-line base; the bullet is at line 952 on that base (unchanged since `5b491e922`); A2 and 2.2 agree on existing-head order; 4.3 and 5.1 note the existing delegation
  - **Section:** 0, 2.2, 4.3, 5.1, 11.3, 14

### 16.2 Round 2

- **R1 H1:**
  - **Finding:** `__xa_impl_meta2` slot 4 must stay type variables; effect parameters and constraints need their own encoding and validator
  - **Fix:** Slot 4 unchanged; slot 6 is `(:eff ("!e" ...) (E1 ... Ek) ((<trait> <arg> ... <E> ...) ...))`, validated by `xa-trmp-valid-impl2-p` and `xal-t15-impl2-p` / `xal-t18-impl-eff-p`, including the determination rule
  - **Section:** 3.2 rule 9, 9.1
- **R3 H1:**
  - **Finding:** Packing effectful thunks must still set `EFF_ESCAPE`
  - **Fix:** ` ?xe ` / `EFF_ESCAPE 1` set whenever a packed thunk has a non-empty effect mask, clear for all-pure packs; no `!dyn` at the pack; `t18b_dyn_pack_effectful_nodyn_ok` asserts the flag; `t18b_dyn_any_funcall_rej` in one and two units
  - **Section:** 4.5, 12.1
- **R2 N1:**
  - **Finding:** Record patterns over scrutinees with `(map K V)` or `any` members
  - **Fix:** `MAP` and `ANY` atoms are matchable by record patterns and contribute `V`, `(? V)` or `any` to field binders, joined with claims kept; `__xa_mfld` and Pass B follow; `t18a_rec_pattern_map_member_rej`
  - **Section:** 2.4 rules 4 to 6, 2.5.1
- **R1 M1:**
  - **Finding:** `__xa_dynpack` must type-check the receiver
  - **Fix:** Marker carries `C`; `xa-trdyn-eval-pack` evaluates the receiver with `xa-gtyp-eval` against `C`, bypassing only the struct-literal path and the thunk slots; `xa-trdyn-eval-dynm` / `-dynself` check `d` directly, bypassing only the opacity check
  - **Section:** 2.5.1, 4.5
- **R1 M2:**
  - **Finding:** Reviewer codenames and session ids in a public document
  - **Fix:** Neutral labels R1, R2, R3 throughout
  - **Section:** 16
- **R3 L1:**
  - **Finding:** Extern borrow channel from linker to compiler
  - **Fix:** `bmap` through `xal-merge-all-sigs-loop`, `xal-collect-externs-bin`, `xal-ext-sig-val` (`(arity umask cmask . bmask)`), read by `xa-xao-seed-externs` into ` ?xb`
  - **Section:** 9.2, 11.4
- **R2 L5:**
  - **Finding:** `XAO7` / `XAO8` compatibility
  - **Fix:** `XAO8` only when a borrow section is non-empty; byte-identical `XAO7` otherwise
  - **Section:** 9.2
- **R2 L2:**
  - **Finding:** Sibling borrow check for user calls
  - **Fix:** `chk-borrows` frame in `xa-uq-eval-fn-args`
  - **Section:** 5.2 rule 7, 11.3
- **R2 L1:**
  - **Finding:** `aIsFix61` already exists
  - **Fix:** Reused (`xal-emit-prelude-fix61`, `AVal -> AVal`); no new prelude declaration
  - **Section:** 10.1, 11.4
- **R2 L4, R2 L6:**
  - **Finding:** Nested-record short-circuiting; `(: v vec)` through `any`
  - **Fix:** Phase 1 is one left-to-right `and` chain; opacity through `any` stated, covered by the `EFF_ESCAPE` rule
  - **Section:** 2.4 rule 3, 2.5.2
- **R3 L4, R3 L5, R3 L6:**
  - **Finding:** Imported alias targets naming `dyn`; `xa-xif-pick` filter; `alien-verify` class-test fail-closed set
  - **Fix:** Pass A scans seeded alias targets; `xa-xif-pick` listed in 11.3; `alien-verify` fails closed on `fn`, `slice`, `pid`, `future` tests
  - **Section:** 2.5.0, 10.1, 11.3
- **other:**
  - **Finding:** Section 8 step 2; `xao-taint-push-match-clauses`, `xao-opt-pattern-clause`
  - **Fix:** Step 2 updated; both added to the walker table
  - **Section:** 2.5.7, 8
