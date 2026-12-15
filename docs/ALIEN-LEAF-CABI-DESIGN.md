# Expanded TC-Free Leaf C-ABI Exports and Low-Overhead Library Trampolines Design

Status: approved (v12 -- unanimous 3-provider design review: Opus, Sol, Neon, Round 12; 0 CRITICAL / 0 HIGH / 0 MEDIUM; Wave 4A-2 + Wave 4A-1b B0 addendum recorded by Neon review-outcome decision per `docs/DESIGN-REVIEW.md` Section 2 in Section 8.0a).

## 1. Motivation and Empirical Root Cause

Alien's `--lib` object mode exports Alien functions to C and C++ callers via `(export-c ...)`.
For small pure scalar exports (`i64`/`f64`/`bool` params, zero memory ops, volatile scratch regs only), the compiler emits a TC-free leaf entry (`xa-be-x64-leaf-tramp-try` in `src/xa_be_x64_leaf.aln:645` and `xa-be-a64-leaf-tramp` in `src/xa_be_a64_prog_b.aln:2343`).
A TC-free leaf runs directly on the C caller's stack frame with no thread-context (`TC`) lookup, no segment-base switch, and no catch barrier.

In practice, most real `--lib --strict-c-abi --strict-types --caps ffi` exports fail leaf qualification.
Binary packet parsers, varint codecs, checksum/hash kernels, buffer scanners, and table lookups fall back to the general trampoline (`xa-be-x64-emit-export-c-tramp-sysv-v2-err` in `src/xa_be_x64_tramp.aln:1682` or `xa-be-a64-emit-c-tramp-core-lse-err` in `src/xa_be_a64_prog_b.aln:1823`).
On x86-64 Linux with `HWCAP2_FSGSBASE = 1`, that general trampoline imposes a **`46-49 ns`** (**`132-141 cyc`**) floor per call.

### 1.1 Directional Baseline Hypotheses (Throwaway Microbenchmark Spike)

- **Status of these numbers:** they are **directional baseline hypotheses** from a throwaway spike on current `origin/main`. No leaf prototype has been measured.
- The spike's kernel sources were not preserved, and some spike kernels differ from the Section 6.1 kernels (notably `buf_diff_32`, which the spike measured as an unmasked `u32` diff loop).
- Wave 4A-1 re-measures every baseline AND every leaf arm on the exact committed sources in `bench/leaf_cabi/` (Section 6.1). Only those re-measurements feed acceptance (Section 6.3).
- The spike's `noop_alloc` body `(car (cons x nil))` folds to `(ret x)` at `-O2` (observed in the Round 4 spike dump), so that row timed a general trampoline around a trivial body. Section 6.1 replaces it with the allocating non-leaf `(len (cons x nil))`, a negative qualification fixture regenerated in the v5 spike (Sol R1-19).
- Spike setup: `AMD EPYC-Genoa Processor`, `Linux 6.16.1`, `x86_64`, pinned to an idle core, `5`-trial startup-cancelled medians `(X(2N) - X(N)) / N` via `perf stat -e cycles:u,instructions:u,branches:u,branch-misses:u`.
- Alien objects compiled with `-O2 --lib --strict-c-abi --strict-types --caps ffi` (`AT_HWCAP2 = 0x2`, `rt_has_fsgsbase = 1`); C comparators compiled with `gcc -O3 -fno-inline` and checked bit-identical outputs on every kernel.

- **TC-free leaf baseline vs C `-O3`:**
  - `c_add1` (`int64_t (int64_t)`, C `-O3` noinline): **`1.82 ns`** (`5.02 cyc`, `8.00` ins)
  - `leaf_add1_i64` (Alien TC-free leaf, in-range 61-bit): **`2.09 ns`** (`6.01 cyc`, `23.00` ins)
  - `add1_int_pure` (`--strict-c-abi` `int` param, `gs:` trampoline): **`46.22 ns`** (`132.89 cyc`, `178.00` ins, **`22.1x`** slower than leaf)
- **Minimal `c-ptr` FFI calls and allocating baseline (`gs:` trampoline):**
  - `c_read_u8` (`int64_t (const uint8_t *)`, C `-O3`): **`1.78 ns`** (`5.01 cyc`, `14.00` ins)
  - `read_u8` (`c-ptr` + `ffi-read-u8`, `gs:`): **`48.61 ns`** (`139.56 cyc`, `216.00` ins, **`27.3x`** slower than C)
  - `c_write_i32` (`int64_t (int32_t *, int64_t)`, C `-O3`): **`1.75 ns`** (`5.00 cyc`, `17.00` ins)
  - `write_i32` (`c-ptr` + `ffi-write-i32`, `gs:`): **`48.73 ns`** (`141.49 cyc`, `244.00` ins, **`27.8x`** slower than C)
  - `noop_alloc` (`(car (cons x nil))`, `gs:`): **`46.80 ns`** (`132.41 cyc`, `178.00` ins)
- **Hardware cycle decomposition of `rt_lib_enter` + exit (`gs:` vs `tc-r15`):**
  - `rdgsbase` alone: **`1.06 ns`** (`3.01 cyc`)
  - `rdgsbase` + `2x wrgsbase` round-trip: **`32.22 ns`** (**`92.09 cyc`**, **`65.1%-69.5%`** of total non-leaf cost across `write_i32`..`noop_alloc`; ~`44.5 cyc` per serializing `wrgsbase` on Zen 4)
  - `pthread_getspecific(rt_lib_tc_key)`: **`3.47 ns`** (`10.00 cyc`, `24.00` ins, `7.2%` of total)
  - Direct `%fs:` `__thread` load (reference): **`0.35 ns`** (`1.01 cyc`, `9.0 cyc` below `pthread_getspecific`)
  - `add1_int_pure` (`tc-r15`, existing 15-slot TC save + `rt_lib_attach_tc`): **`17.71 ns`** (`51.36 cyc`, `199.00` ins, **`-81.53 cyc`** vs `gs:`)
  - `read_u8` (`tc-r15`): **`18.84 ns`** (`54.14 cyc`, `237.00` ins, **`-85.42 cyc`** vs `gs:`)
  - `noop_alloc` (`tc-r15`): **`18.22 ns`** (`51.13 cyc`, `199.00` ins, **`-81.28 cyc`** vs `gs:`)
- **Synthetic general-purpose OSS kernels (`gs:` baseline vs C `-O3`; spike variants, superseded by Section 6.1 sources):**
  - `pkt_parse` (`ffi-read-u8`, `ffi-read-u32-be`, `ffi-write-i64`): **`49.54 ns`** (`142.37 cyc`) vs C **`2.39 ns`** (`6.82 cyc`)
  - `u64_mix` (`< 2^60` inputs): **`49.11 ns`** (`141.59 cyc`) vs C **`1.76 ns`** (`5.08 cyc`)
  - `u64_mix` (`>= 2^60` inputs, `+52.0 cyc` BigInt boxing tax): **`67.10 ns`** (`193.61 cyc`) vs C **`1.76 ns`** (`5.08 cyc`)
  - `u64_hash_16` (`16 B` `c-ptr` loop with `u64*`/`u64-rotl`): **`87.28 ns`** (`250.55 cyc`) vs C **`13.07 ns`** (`37.57 cyc`)
  - `buf_diff_32` (spike variant: `32` elements, unmasked read/diff/write loop): **`85.60 ns`** (`248.91 cyc`) vs C **`24.52 ns`** (`69.64 cyc`)
  - `many_regs` (`6`-arg pure ALU spilling 5 callee-saved GPRs): **`57.93 ns`** (`166.80 cyc`, `347.00` ins)
  - `div_scalar` (`(fx/ a b)`): **`52.66 ns`** (`151.40 cyc`, `224.00` ins)
- **Spike `tc-r15` long-loop register-pressure trade-off (`20,000` calls x `4,096` elements):**
  - `u64_hash_ptr` (`4,096 B`, low pressure): `gs:` **`415.9M cyc`** vs `tc-r15` **`413.0M cyc`** (`-0.7%`, tie)
  - `buf_diff_u32` (`4,096` `u32`s, 7-param loop): `gs:` **`197.0M cyc`** vs `tc-r15` **`267.4M cyc`** (**`+35.7%`** regression from reserving `r15`)

### 1.2 Nine Mechanically Verified Rejection Causes in Current `origin/main`

Inspection of `src/xa_be_x64_leaf.aln`, `src/xa_obj_coff.aln`, `src/xa_be_a64_prog_b.aln`, `src/xa_air_lower_plan.aln`, and `src/xa_air_lower_h2l_ops.aln` shows nine concrete blockers:

1. **Dead `--strict-c-abi` `int` entry guards:**
   - `--strict-c-abi` requires Alien `int` (tag `0` OR tag `6`); AIR-L reuses `l_1 = (l.and (l.val.bits x) 7)` across guard and body, so `xa-be-x64-leaf-tag-chk-p` (`src/xa_be_x64_leaf.aln:415`) misses it.
   - `xa-be-leaf-unbox-air` (`src/xa_obj_coff.aln:1459`) folds fixnum tag checks at AIR-L, but `xa-be-x64-leaf-tramp-try` (`src/xa_be_x64_leaf.aln:659-666`, outer `win64-p` vs inner `has-f64` arm) and `xa-be-a64-leaf-tramp` (`src/xa_be_a64_prog_b.aln:2353`) invoke it only when `has-f64` is true.
2. **`(l.tc.load i64 sandbox)` in inline FFI ops:**
   - `xa-air-l-emit-sb2-br` (defined at `src/xa_air_lower_plan.aln:2976`, calling `xa-air-l-emit-sb2-test` at `:2957`, invoked at `:565`) and `xa-air-h2l-emit-ffi-{f64-read,f64-write,copy}` (`src/xa_air_lower_h2l_ops.aln:352,385,427`) emit `(l.tc.load i64 sandbox)` (`TC+320`) compared against `2`.
   - Current AIR-L and MIR allowlists reject all TC loads.
3. **Missing foreign memory ops:** `l.i64.to.ptr`, `l.load`/`l.loadx`/`l.store`/`l.storex`, constant `l.memcpy` (`<= 64 B`), and their x86-64/AArch64 MIR load/store opcodes are omitted from leaf allowlists.
4. **Shared `ffcl_*` cold blocks & missing interval/prefix proofs:** Inline FFI lowering routes pre-load address guards and post-load fits checks into one shared `ffcl_*` cold block (`src/xa_air_lower_plan.aln:561-565`). Neither per-edge splitting, width-safe interval folding, nor replayable-prefix bailout exists yet.
5. **Missing 64-bit `u64`, carry/overflow, and division ops:**
   - `l.umulh`, `l.mulh`, `l.add.c`, `l.sub.c`, `l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.sdiv`, `l.srem`, `l.udiv`, and `l.urem` are absent from `xa-be-x64-leaf-air-op-ok-p` (`src/xa_be_x64_leaf.aln:52`) and `xa-be-leaf-ub-op-ok-p` (`src/xa_obj_coff.aln:831`).
   - `xa-be-leaf-ub-vt-insts` (`src/xa_obj_coff.aln:1228`) rejects 0-dst and 2-dst instructions, and `xa-be-leaf-ub-add-vtype` (`:1205`) rejects `"f32"`.
6. **`u64` > 60-bit fallback and missing `u64`/`i32`/`u32` return types:**
   - `xa-be-x64-leaf-chk-loop-td` (`src/xa_obj_coff.aln:1561`) rejects `u64` inputs `>= 2^60` (`93.75%` of uniform 64-bit values).
   - `xa-be-x64-leaf-sig-ok-td-p` (`src/xa_obj_coff.aln:1526`) and `xa-be-a64-leaf-sig-ok-2` (`src/xa_be_a64_prog_b.aln:1984`) omit `u64`, `i32`, and `u32` return types.
7. **Callee-saved registers and stack frames rejected:** `xa-be-x64-leaf-mins-ok-p-opts` (`src/xa_be_x64_leaf.aln:284`) and `xa-be-a64-leaf-mins` (`src/xa_be_a64_prog_b.aln:2125`) forbid frames and callee-saved registers.
8. **Private `def-` loop/helper `call`/`tailcall`/`call.u`/`tailcall.u` rejected:** Guarded C-ABI wrappers typically delegate to a private `def-` tail-recursive loop (`hash-loop`, `diff-loop`), which `xa-be-x64-leaf-air-blks` (`src/xa_be_x64_leaf.aln:119`) rejects.
9. **Stack-passed C arguments (`> 6` SysV, `> 4` Win64, `> 8` AArch64):** Alien's extra-parameter ABI reads `TC+512`, preventing TC-free leaves for 7..10-parameter C APIs.

## 2. Design Principles and Architectural Scope

- **Zero new AIR opcodes (`+0` AIR-H, `+0` AIR-L):**
  - Every mechanism uses existing AIR-L and target MIR opcodes (`0.00%` AIR opcode growth, well inside the `<= +20%` cumulative AIR budget).
  - Tier-2 replayable-prefix bailout uses the existing AIR-L `trap` terminator (`src/xa_air.aln:1159`) with internal trap kind `"leaf_bail"` (Section 3.5).
- **Correct-by-construction dual verification:** Every synthesized clone must pass:
  - Unprivileged AIR-L verification (`xa-air-v-verify-fn-opts` with `allow-priv-p = nil`) BEFORE attaching backend-only `("no-tc" "noguard")` attributes.
  - An independent translation validator `xa-be-leaf-ub-verify-fn (fn-pre, lfn-unpriv)` that replays an ordered two-sided rewrite from the pre-collapse spliced AIR-L `fn-pre` to the unprivileged clone `lfn-unpriv` (Section 3.4).
    - Only after exact `ref == lfn-unpriv` equality are exactly `("no-tc" "noguard")` attached to form the backend clone `lfn` (Section 3.1 Step 4; Sol R5-1, Opus R5-2).
    - Every rewrite, collapsed builtin identity, sort, interval, capability, division witness, return conversion, and replayable-prefix obligation is re-derived without trusting the unboxer or any AIR `facts`/`attr` hint.
  - Independent MIR verification on the FINAL instruction stream (after RA, ISel, peepholes, and Win64 probe expansion) confirming register discipline, frame layout, unwind grammar, and division reaching definitions.
    - It also confirms zero TC/GC/call leakage, zero instructions between the last epilogue restore and `ret`/`jmp`/`b`, and no code motion across any bailout cut.
- **Published equivalence scope (Sol R3-4):** a fast call is observationally equivalent to `xa_lf_slow_<c-sym>` (return value, every semantic trap kind and message, `alien_last_error()`, foreign memory effects) under the Section 3.3 caller contract.
  - This holds ASSUMING the reference attaches successfully and has sufficient allocator resources for the marshaling/boxing the fast path eliminates.
  - Example: a `-> u64` result `>= 2^60` makes the reference box a 32 B BigInt through `rt_w1d_alloc_big2` (`src/xa_air_rt_w1_data.aln:639-653`); its allocation failure reaches `rt_gc_oom` through `rt_alloc_slow` (`src/xa_air_rt_core.aln:667-685,431-433`), while the raw fast return succeeds.
  - Reference-only resource failures (attach failure, `rt_gc_oom`) are outside the contract; every semantic trap (`FFI: ...`, division by zero, narrow `i64` overflow, type) stays inside it. Wave 4A-1 publishes this scope in the `export-c` contract of `docs/MULTI-TARGET.md`.
  - Any verification failure declines cloning cleanly and emits the unchanged general trampoline.
- **Exact admission boundary (no `"100%"` overclaim):**
  - **Wave 4A** removes `rt_lib_enter`, `wrgsbase`, `pthread_getspecific`, and `r15` reservation strictly for **eligible non-allocating Tier-1 and Tier-2 exports**.
  - An export qualifies only if its reachable body performs zero GC allocations/calls and every surviving cold fallback or trap either folds unreachable (Tier 1) or sits strictly in `PRE` before any foreign memory or FP op (Tier 2).
  - Exports with post-effect unprovable guards (unchecked second pointers after a load, unchecked narrowing writes after a load, or `ffi-read-i64-fx` overflow traps) intentionally fail closed to the general trampoline.
  - Silent fail-closed outcomes cannot pass CI for the advertised kernels: the Section 6.3 positive qualification gate asserts each kernel's stated tier.
  - **Wave 4B** accelerates all non-leaf and declined exports across all 4 targets via zero-regression trampoline fixes (Wave 4B-0 + 4B-1) plus opt-in Linux `--lib-tc=r15` (Wave 4B-2), keeping `--lib-tc=gs` as the Linux default to avoid the `+35.7%` `r15`-reservation spill regression on long loops.

## 3. Wave 4A: Expanded TC-Free Leaf `export-c` Architecture

### 3.1 Unified AIR-L Leaf Pipeline

All `--lib` `export-c` candidates (x86-64 SysV, Android `tc-r15`, Win64 COFF, and AArch64 Linux/Apple/Android) run through one unified AIR-L leaf pipeline:

1. **Signature gate (`xa-be-x64-leaf-sig-ok-td-p`, `xa-be-a64-leaf-sig-ok-2`) and representation tags:**
   - Parameters: `i64`, `int`, `u64`, `c-ptr`, `i32`, `u32`, `bool`, `f64`.
   - The gate assigns every parameter exactly ONE verified representation tag (Section 3.4: `tagged-61-signed`, `tagged-60-unsigned`, `tagged-56-ptr`, `raw-u64-mod`, `raw-f64`, `raw-i32`, `raw-u32`, `raw-bool`). Entry range checks, register packing, stack loads, interval seeds, and slow-path equivalence all derive from that one tag.
   - Wave 4A-1 admits register-passed parameters (`<= 6` GPR and `<= 8` XMM on SysV; `<= 4` total positional slots on Win64; `<= 8` GPR and `<= 8` FPR on AArch64). Wave 4A-3 extends framed leaves up to `10` total parameters via `xa-ffi-classify-args` (Section 3.8).
   - Return types: `i64`, `int`, `u64`, `i32`, `u32`, `bool`, `void`, `f64` (exact conversion matrix in Section 3.4).
2. **Optional local helper splicing (Wave 4A-2, `xa-be-leaf-splice-helpers`):**
   - Runs before sort/interval/effect proofs when a candidate calls or tailcalls private module-local `def-` helpers (Section 3.7).
   - Its result (or the unchanged export when nothing is spliced) is `fn-pre`, the pre-collapse spliced AIR-L. `fn-pre` is verified unprivileged (`allow-leaf-bail-p = nil`) and kept unmodified as the reference input of the Step 4 translation validator.
3. **Iterative AIR-L specialization, unboxing, folding, and prefix classification (`xa-be-leaf-unbox-air`):**
   - **Phase ordering (Neon R5-2, Opus R5-2):** Steps 3c-3e are listed by concern, not run once in this order. Step 3a and Step 3b run first; Steps 3c and 3d then run inside the Step 3e rounds:
     - Step 3c fires on an `ffjn_*` join only once Step 3a or Step 3e has folded, or rewritten to `(trap "leaf_bail")`, every pre-load non-fits cold edge into it, so the join has exactly the two predecessors `ffok_*` and the fits-false cold copy and the loaded word dominates it (`wide.O2.airl:8940-8967`).
     - Step 3d's per-`ret` range checks consume Step 3e's converged, checked intervals. The validator never depends on this order: it re-proves each step of the script on its own replay state (Section 3.4).
   - **Step 3a (Sandbox folding):** Fold ONLY `(l.tc.load i64 sandbox) == 2 -> false` and `!= 2 -> true` under Invariant I1 (Section 3.2). The then-dead `l.tc.load` is deleted; any surviving `l.tc.load` declines cloning.
   - **Step 3b (Shared `ffcl_*` cold-block splitting):** Split every shared `("cold")` block that has multiple incoming edges into one private cold block per incoming edge BEFORE folding or effect classification.
   - **Step 3c (Wide-read diamond collapse):** Match `ffi-read-i64` and `ffi-read-u64-be` strictly by runtime builtin identity (`rt_ffi_read_i64` / `rt_ffi_read_u64_be`, NEVER `rt_ffi_read_i64_fx`!).
     - Collapse their post-load `fits`/`ffok_`/`b-cold` boxing diamond into the raw loaded word (sort `i64-raw`, read provenance `signed` for `rt_ffi_read_i64`, `unsigned` for `rt_ffi_read_u64_be`), strictly under the stable-storage precondition of Section 3.3.
     - It also requires the nontrapping-read proof of validator rule R3 (Section 3.4): on the fits-false edge the cold routine provably takes its direct reread path and cannot trap (Sol R4-2).
     - It removes the `fits` branch ONLY when the fits-true `ffok_` arm is exact, pure, and single-entry (R3, Section 3.4): its sole incoming edge is the `fits` true edge and it holds only the boxing of the loaded word and its `jump` (Sol R4-2, Round 6).
     - The collapsed word may flow (through pass-through block parameters) ONLY to an export `ret` or to a `rt_w1d_val_to_low_u64` unbox diamond (Section 3.4, validator rule R4); any other use declines.
     - **Tautological `-> int` return guard (Neon R4-2):** under `--strict-types`, an Alien `-> int` export re-checks its result with `t = (l.and (l.val.bits r) 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)` before `ret` (v5 spike `wide.O2.airl:8968-8980`).
       - When `r` is the collapsed join parameter, that guard is exempt and folded to `jump ok` ONLY in this exact shape: `tr` is a cold block holding only `(trap (sym type))`, reachable only from `n1`'s false edge, and `t`, its `l.val.bits`, and both `b1` values have no other use.
       - It is tautological: the inline arm yields an `l.fix.word` (tag `0`), and on the fits-false edge both routines return a fixnum (tag `0`) or a BigInt (tag `6`) through `rt_i64_to_val`/`rt_u64_to_val` (`src/xa_air_rt_pal_ffi.aln:574-593,2764-2779`).
       - Those two names resolve to the W1 routines (`src/xa_air_rt_w1_num_big.aln:170-193`), not the trapping core stub `rt_i64_to_val` (`src/xa_air_rt_core.aln:549-553`).
       - `xa-air-rt-full-merged-forms` always merges the core and W1 routine lists (`src/xa_air_rt_link.aln:84-96`) through `xa-air-rt-merge-routine-groups` (`src/xa_air_rt.aln:2735-2739`), whose indexed pass keeps the LAST routine of each name (`src/xa_air_rt_link_b.aln:1365-1388`), so the W1 group replaces the core stub (Opus R5-2).
       - A narrow `-> i64` (tag-`0`-only) return guard, or any other shape, is NEVER exempt: it keeps the use, and cloning declines.
   - **Step 3d (Closed sorts, unboxing, and per-`ret` return conversion):**
     - Assign the closed sort table of Section 3.4 (10 storage sorts plus the `i64-tagged-fx` view) to every SSA value, canonicalize `val-bool` values, and fold tag checks ONLY through the re-derived `low3-zero` bit (Section 3.3).
     - Unbox eligible `raw-u64-mod` parameters by the atomic parameter-carrier rewrite R11 (Section 3.4), which retypes the parameter, folds its proven-redundant `int` entry guard, and collapses its unbox diamonds in one step.
     - Collapse `(call.rt rt_w1d_u64_to_val r)` feeding only a C `-> u64` `ret` into raw `r`.
     - Eliminate every fresh, non-escaping `f64` box (the inline `l.alloc (i 16) (i 4312)` / `l.store f64 +8` / `l.tag 5` triple, or `call.rt rt_f64_box`) whose uses are only a C `-> f64` `ret`, a promoted `f64` `l.select` or block parameter, or an `f64` unbox read, by rule R5f
       (Section 3.4). Every FP arithmetic instruction stays, in order.
     - Lower EVERY reachable `ret`'s sort-specific C-ABI conversion in AIR-L (Section 3.4 return matrix), so `lfn` has ONE uniform AIR return type: `"i64"` for C `i64`/`int`/`u64`/`i32`/`u32`/`bool`/`void`, `"f64"` for C `f64`.
   - **Step 3e (Iterate-to-fixpoint bailout + interval folding):** Repeat rounds until no block changes (at most one round per CFG edge, because the CFG only shrinks):
     - Compute a sound post-fixpoint of the Section 3.3 domain over the current CFG, within the convergence bounds of Section 3.3 (reducible CFG, per-SSA widening budget, final post-fixpoint check).
     - Fold every `b1` value proven constant (tag checks, `l.add.ovf`/`l.sub.ovf`/`l.mul.ovf` flags, `p > 0`, `sum > 0`, write-value range, and divisor non-zero guards) and prune unreachable edges and blocks.
     - Recompute the positive replayable prefix `PRE` (`touched-effect[b]` fixpoint, Section 3.5) and rewrite every reachable `("cold")` or `trap` block strictly inside `PRE` to a single `(trap "leaf_bail")` terminator (dropping dead boxing like `l.alloc`/`l.store` inside cold `ffi-write-f64`/`f32` `fail` blocks).
     - Strip every `"u32"` attribute from `l.udiv`/`l.urem`, and attach `(attr nz t)` to `l.sdiv`/`l.srem`/`l.udiv`/`l.urem` ONLY with a MIR-checkable full-width nonzero witness (W1 immediate or W2 surviving zero test, Section 3.4).
   - **Step 3f (Fail-closed completion):** Reject if any reachable non-`PRE` block still contains `call.rt` or `trap`, if any non-cold block contains `call.rt`, or if any post-effect return conversion is not statically proven in range.
4. **Unprivileged AIR-L verification + backend compilation + MIR verification:**
   - Recompute `lfn-unpriv`'s `used-eff` mask and preserve `(xa-air-fn-caps fn)` verbatim (zero cap widening). Whenever `l.i64.to.ptr` appears, require `(xa-air-cap-allowed-p (xa-air-cap-bit "ffi") (xa-air-fn-caps fn))` (`src/xa_air.aln:458,492-496`) on `fn` and the identical caps on `lfn-unpriv`.
   - Verify `lfn-unpriv` (WITHOUT `"no-tc"` and WITHOUT `"noguard"`) through the new internal entry `xa-air-v-verify-fn-opts2` with `allow-priv-p = nil` and `allow-leaf-bail-p = t`.
   - The unchanged 5-argument `(xa-air-v-verify-fn-opts fn mod-attrs fn-map data-map allow-priv-p)` (`src/xa_air_verify.aln:2766`) delegates with `allow-leaf-bail-p = nil` (Section 5.1).
   - Run the independent translation validator `xa-be-leaf-ub-verify-fn (fn-pre, lfn-unpriv)` (Section 3.4; it replaces today's `(lfn params ret-ty ret-air-ty)` entry at `src/xa_obj_coff.aln:1418`). Its replay must end with `ref == lfn-unpriv` exactly.
   - ONLY after that equality, attach exactly `("no-tc" "noguard")` to `lfn-unpriv` to form `lfn`. The cloner checks that `lfn` differs from `lfn-unpriv` in exactly those two function attributes and nothing else (Sol R5-1, Opus R5-2).
   - The clone compile itself then hands the backend a copy carrying one more, codegen-only attribute, `leaf-nojt` (`xa-be-leaf-nojt-fn`): switches lower as compare chains instead of a jump table, so a small dense `case` needs no `cmod` data and no indirect branch. The attribute is added only while the clone's jump-table switches total at most 16 arms and none lies on a CFG cycle; otherwise they keep their jump tables and the export declines. Parsed AIR may not carry the attribute. The final-stream MIR checks are unchanged.
   - Compile via `xa-be-x64-leaf-compile-clone` (`src/xa_obj_coff.aln:1713`) or `xa-be-a64-leaf-compile-clone` (`:1745`), keeping fail-closed `(not (null (xa-cmod-xcmdata cm-out))) -> nil` in Wave 4A-1 (zero `.rodata` `cmod` label collisions).
   - Both MIR cloners run with **`ret-conv = nil`**: the x86-64 `conv` argument of `xa-be-x64-leaf-emit-insts` (`src/xa_be_x64_leaf.aln:549`, today filled by `xa-be-x64-leaf-ret-conv` at `:540-544`) is `nil`, and the AArch64 `ret` arm of `xa-be-a64-leaf-emit` (`src/xa_be_a64_prog_b.aln:2225-2229`) adds nothing for unified clones.
     - The converted `i64`/`f64` value is already in `rax`/`x0`/`xmm0`/`d0` when `xa-be-x64-emit-ret` (`src/xa_be_x64_term.aln:240-248`) or `xa-be-a64-emit-ret` (`src/xa_be_a64_term.aln:210-223`) emits the epilogue, so ZERO instructions follow `pop rbp` / `ldp x29, x30, [sp],
       #16` (canonical Win64 SEH epilogues are preserved by construction).
   - Run the independent MIR verifier on the final compiled clone; on Win64 it runs on the instruction stream AFTER `xa-obj-x64-win64-probe-expand` (`src/xa_ir_asm_enc.aln:2929`), Section 3.5.

### 3.2 Invariant I1 (`TC[320] != 2`, Counterfactual Equivalence)

**Invariant I1 (Counterfactual Sandbox-Mode Exclusion):**
For an isolated C-entry leaf clone of an `export-c` function in a supported `--lib` object, folding `(l.tc.load i64 sandbox) == 2 -> false` and `!= 2 -> true` is observationally equivalent to `xa_lf_slow_<c-sym>`, because every supported slow-trampoline execution reaches the target body with `TC[320] != 2`.

- **Strict folding scope:**
  - `xa-be-leaf-unbox-air` folds ONLY `== 2 -> false` and `!= 2 -> true`.
  - Every compiler-emitted FFI/loop sandbox check (`src/xa_air_lower_plan.aln:2957-2976`, `src/xa_air_lower_h2l_ops.aln:352,385,427`, `src/xa_air_opt_loop.aln:1896`) tests `== 2` or `!= 2`.
  - It NEVER folds `== 0`, `== 3`, or bare value uses of `(l.tc.load i64 sandbox)`.
- **Complete base-case + inductive proof (valid before AND after Wave 4B-1):**
  - **Base case:** Every newly allocated library TC initializes `TC[320] = 3` in `rt_lib_alloc_tc_raw` (`src/xa_air_rt_pal_lib.aln:311`).
  - **Runtime-owned threads (actors / par-pool):**
    - Every runtime-owned thread that registers a TC in `rt_lib_tc_key` sets `TC[70072] = 1` (`src/xa_air_rt_pal.aln:595,615`, `src/xa_air_rt_pal_lib.aln:603-610`).
    - Its slow trampoline ALWAYS takes the reentrant 15-slot path, which explicitly writes `TC[320] = 3` (`src/xa_be_x64_tramp.aln:1051,1151,1204`, `src/xa_be_a64_prog_b.aln:1604`).
  - **Inductive preservation across all runtime writers:**
    - Every `tc-store sandbox` writer lives in `src/xa_air_rt_w2_sb.aln:1945,1966`, `src/xa_air_rt_w2_sb_iso.aln:1811,1821`, `src/xa_air_rt_w2_par_pool.aln:330,758,848,2638-2640`, or `src/xa_acr_runtime_sched.aln:1940`.
    - Each writer executes strictly inside an active export or runtime frame whose normal exit (`src/xa_be_x64_tramp.aln:1259`) and catch exit (`:1314`) restore the prior `TC[320]` before returning `TC[70040]` to `0`.
  - **Tier-1 sandbox reentry exclusion:** Inside a Tier-1 sandbox (`TC[320] == 2`), the `extern-c` gate traps `cap` (`src/xa_air_lower_plan.aln:2962-2973`), so sandboxed code cannot invoke any C symbol or reenter `c-sym`.
  - **Direct Alien-ABI isolation:** Direct Alien-ABI calls from inside Alien code (including JIT or sandboxed code) continue to enter untouched `flbl` with its intact `(l.tc.load i64 sandbox)` check.
  - **No-TC host threads & policy disclaimer:** An unattached foreign thread entering `c-sym` takes the fast leaf without allocating a TC; by counterfactual equivalence, `rt_lib_alloc_tc_raw` would have initialized `TC[320] = 3 != 2` on `xa_lf_slow_<c-sym>`. A TC-free leaf entry does NOT enforce an ambient sandbox policy.
- **Explicit unsupported boundary:** Hybrid links that inject a foreign non-library Alien TC with `TC[320] == 2` into `rt_lib_tc_key` without setting `TC[70072] = 1` (or custom JIT objects calling C symbols from manually forged `TC[320] == 2` state) are outside supported `--lib` embedding (`docs/MULTI-TARGET.md`).
- **Wave 4B merge-blocking counterfactual gate (defined per arm and target):**
  - **Slow-arm witness:** a debug build records `TC[320]` at target-body entry of the FORCED-slow call (`xa_lf_slow_<c-sym>` invoked directly) and asserts `!= 2`; the fast leaf's result and observable trace must equal that forced-slow result.
  - **Fast no-TC arm:** asserts ZERO TC attachment by the fast call (`rt_lib_tc_count` unchanged and the thread's `rt_lib_tc_key` slot still empty afterwards). It never reads `TC[320]` on a caller that has no TC.
  - **Arms and scope:** (1) unattached host thread: all 4 targets; (2) runtime-owned actor thread: POSIX targets only, because Win64 `rt_pal_spawn_thread` fails closed with `-ENOSYS` (`src/xa_air_rt_pal_win.aln:513-519`); (3) nested C callbacks with outer sandbox modes `0`, `1`, `3`: all targets with callback support.

### 3.3 `c-ptr` Contract, Foreign Memory Provenance, Width-Safe Interval Domain, and MIR Allowlists

#### Ordinary Foreign-Memory Input Contract
- Every `c-ptr` dereference (`l.load`/`l.loadx`/`l.store`/`l.storex`) and `l.memcpy` in a leaf clone operates under an explicit C-ABI ordinary foreign-memory contract:
  - The caller supplies live, sufficiently sized, ordinary host memory (non-MMIO, non-volatile, non-atomic) disjoint from Alien's GC heap, TC structs, runtime globals, and the leaf's own stack/save frame.
  - The precondition covers every effective address, including addresses derived from arbitrary FFI integer arguments (`i64`/`int`/`u64` used as pointers), not only literal `c-ptr` declarations.
  - `l.i64.to.ptr` proves representation and `(caps ffi)` authorization, NOT foreign address ownership; the disjointness property above is a C-ABI caller precondition (matching C and `rt_ffi_read_*`/`rt_ffi_write_*`).
  - Non-copy ops preserve exact access width, program order, and C-legal aliasing between distinct `c-ptr` parameters (`p1 + off1` may alias `p2 + off2`).
  - `l.memcpy` (`0 <= k <= 64`) preserves `ffi-memcpy`'s documented non-overlap contract (`src/xa_air_rt_pal_ffi.aln:774-775`).
- **Stable-storage window for wide reads (precondition of Step 3c):**
  - Baseline `ffi-read-i64`/`ffi-read-u64-be` load once inline, then on a wide (`>= 2^60`) value call the runtime routine, which independently re-reads the same address (`src/xa_air_lower_plan.aln:580-598`, `src/xa_air_rt_pal_ffi.aln:574-593,2764-2779`).
  - Collapsing that reread is therefore observationally equivalent ONLY if the 8 accessed bytes are stable for the whole call window: no concurrent writer (thread, signal handler, DMA, or another process through a shared mapping) may modify them between the leaf's entry and its return.
  - This race-free stable-storage window is an explicit C-ABI caller precondition for every leaf containing a collapsed wide read. A data race on those bytes is outside the contract, matching C's data-race rules; Test #4g pins the single-threaded parity.

#### Exact Unsigned-Pointer + Signed-Offset Semantics and Android TBI Disclosure
- Per-builtin reference contract (`src/xa_air_rt_pal_ffi.aln:32-64,282-319,727-743`, `src/xa_air_lower_plan.aln:418-454,572-579`):
  - Base `p` is an unsigned 64-bit pointer (`0` is NULL; raw C pointers with bit 63 set are representable unsigned words on the slow path, which says nothing about whether they are mapped; negative Alien integers trap `FFI: integer out of range\n`).
  - A NULL base is rejected even with a positive offset (`rt_ffi_ptr_add_raw`); the inline `wp > 0` guard (`src/xa_air_lower_plan.aln:437`) preserves this base gate.
  - Offset `off` is a signed 64-bit byte displacement (`off < 0` is legal on live buffers; underflow below `0` or unsigned wrap past `2^64 - 1` traps `FFI: pointer arithmetic overflow\n`).
  - `ffi-ptr-add` checks `l.ge sum 0` (`allow-zero-sum-p = t`), so a result of `0` is valid and returns `0`.
  - Every dereference (`ffi-read-*`/`ffi-write-*`) checks `l.gt sum 0` (`allow-zero-sum-p = nil`), so a zero address traps `FFI: null pointer\n` (exact strings in `src/xa_air_rt_pal.aln:75-81`: `"FFI: null pointer\n"`, `"FFI: integer out of range\n"`, `"FFI: pointer arithmetic overflow\n"`).
- **56-bit unsigned entry check on `tagged-56-ptr` parameters:**
  - Emit `shr r, 56 != 0 -> xa_lf_slow_<c-sym>` (x86-64) or `ubfm x9, xi, #56, #63; cbnz x9, xa_lf_slow_<c-sym>` (AArch64).
  - Accepts `NULL` (`0`) so defensive `(if (> p 0) ... -1)` checks stay on the fast leaf path, and accepts untagged user-space pointers in `[0, 2^56 - 1]` (48-bit VA, 52-bit VA, and 57-bit LA57 user-half `< 2^56`).
  - High-bit pointers (`>= 2^56`, including kernel-half addresses and ARM64 TBI/MTE tagged pointers) route unmodified to `xa_lf_slow_<c-sym>`. The compiler NEVER silently strips the top byte.
- **Honest Android 11+ ARM64 TBI disclosure (settle by device test in Wave 4A-1):**
  - On Android 11+ ARM64, platform `malloc()` returns heap pointers with a non-zero top-byte tag `[63:56]` by default (ARM64 TBI).
  - Such tagged heap pointers fail the 56-bit entry check and route safely to `xa_lf_slow_<c-sym>` (where `rt_ffi_val_to_u64` + `rt_ffi_ptr_add_raw` preserve the top byte).
  - Wave 4A-1 `c-ptr` leaves on Android ARM64 therefore accelerate stack, global, and untagged pointers immediately, while tagged heap pointers remain exact on the slow path.
  - Wave 4A-1 includes a named Android 11+ device test measuring tagged vs untagged pointer hit rates and verifying parity. A future optional TBI-aware raw-`c-ptr` leaf lowering is left for a dedicated follow-up if Android device profiles warrant it.

#### Width-Safe SSA Interval Domain (Signed View, Unsigned View, and `low3-zero`)
`xa-be-leaf-unbox-air` and `xa-be-leaf-ub-verify-fn` run the identical abstract interpretation below. The validator recomputes it from scratch on `lfn-unpriv`, taking collapsed-value provenance only from the builtin identities it matches in `fn-pre` (Section 3.4); neither ever
trusts AIR `facts` or attributes (`tag0`, `fix`, `range`, `k0`, `k1`).

- **Abstract value:** every 64-bit word (an `i64` SSA value, or the word of a `val`, Section 3.4) carries a triple `(S, U, Z)`:
  - `S = [lo, hi] subset [-2^63, 2^63 - 1]`: signed view.
  - `U = [ulo, uhi] subset [0, 2^64 - 1]`: unsigned view of the SAME word.
  - `Z`: the re-derived `low3-zero` bit (low 3 bits provably `0`).
  - Defaults: `S = top_s`, `U = top_u`, `Z = false`. A `b1` value is either a proven constant or unknown.
- **Width rule (Sol R2-1):**
  - Every S/U transfer rule below applies ONLY to an instruction whose destination type is `i64` and whose integer operands are `i64` SSA values or immediates.
  - AIR admits four raw integer widths (`src/xa_air.aln:1493-1500`), and the selectors narrow results to the declared destination width (`src/xa_be_x64_isel_c.aln:1001-1005`, `src/xa_be_a64_isel_b.aln:2078-2082`).
  - Any `i8`/`i16`/`i32` destination (ALU result, `l.load`/`l.loadx`, `l.trunc`, `l.bswap`, `l.rotr32`, ...) is opaque `top` at its declared bitwidth, and a compare on narrow operands refines nothing.
  - Only `l.sext`/`l.zext` from width `w` to `i64` re-enter the domain, with `S = [-2^(w-1), 2^(w-1) - 1]` or `[0, 2^w - 1]` respectively.
- **Bridging (the ONLY cross-view inference):** if `lo >= 0` then `U := U intersect S`; if `uhi <= 2^63 - 1` then `S := S intersect U`. A signed bound alone never admits `[2^63, 2^64 - 1]` (Opus R2-4).
- **Seeds:** per representation tag (Section 3.4), applied to the word of the packed parameter:
  - `tagged-56-ptr`: `S = [0, 2^59 - 8]`, `Z = true`.
  - `tagged-61-signed`: `S = [-2^63, 2^63 - 8]`, `Z = true`.
  - `tagged-60-unsigned`: `S = [0, 2^63 - 8]`, `Z = true`.
  - `raw-i32`: `S = [-2^34, 2^34 - 8]`, `Z = true`; `raw-u32`: `S = [0, 2^35 - 8]`, `Z = true`.
  - `raw-u64-mod`: `U = [0, 2^64 - 1]`, `S = top_s`, `Z = false`.
  - `raw-bool` (sort `val-bool`): `S = U = [0, 1]`, `Z = false`.
- **Constants (Sol R2-6):**
  - **Raw `i64` immediates are normalized to their 64-bit machine word FIRST (Sol R4-1).** The AIR parser keeps any integer magnitude (`src/xa_air_fmt.aln:217-225`) and types every `imm-i` operand `"i64"` (`src/xa_air.aln:1462-1467`), so `(i 9223372036854775808)` and `(i 18446744073709551616)` are legal raw operands.
    - For a raw `(imm-i k)`, both checkers compute with exact integers `u = k mod 2^64` in `[0, 2^64 - 1]` and `s = u - 2^64` if `u >= 2^63`, else `s = u`, in `[-2^63, 2^63 - 1]`. Then `S = [s, s]`, `U = [u, u]`, and `Z = ((u & 7) == 0)`.
    - This is the word the machine sees. Known-bits wraps literals the same way (`xa-air-opt-kb-wrap`, `src/xa_air_opt_kb.aln:46-55,224-233`).
    - x86-64 encodes the low 64 bits (`src/xa_be_x64.aln:1721-1729`, `xa-push-u64-raw` at `src/xa_ir_asm.aln:1157-1168`), and AArch64 builds the low four 16-bit chunks (`src/xa_be_a64_abi.aln:1300-1308`, `src/xa_be_a64.aln:1108-1117`).
    - Every rule that reads a constant (shift counts, `l.and` masks, `l.mul` factors, compare refinements, the (f) steps `s_j`, the (g) step `c`, the W1 divisor) reads `s` (signed view) or `u` (unsigned view) of that word, NEVER the raw `k`. Example: raw `(l.lt (i 9223372036854775808) (i 0))` folds to `true` (`s = -2^63`).
    - W1 is `u != 0`: `(i 18446744073709551616)` is the zero word and is never a nonzero divisor witness. Test #4k pins both views at `2^63` and `2^64`.
    - The `h.const imm-i` boxing check below is SEPARATE: it range-checks the raw `n` (no wrapping), because an out-of-range `n` is a BigInt, not a word.
  - `h.const (imm-i n)` of type `val`: the unboxer AND the validator first range-check `n` in the signed 61-bit fixnum range `[-2^60, 2^60 - 1]`, the range of `xa-air-l-emit-int` (`src/xa_air_lower.aln:546-551`) and `xa-be-x64-fixnum-fits` (`src/xa_be_x64.aln:34-35`).
    - Only an in-range `n` is the fixnum word `8n` (`S = [8n, 8n]`, `Z = true`), matching `xa-air-h2l-fx-unbox` (`src/xa_air_lower_h2l.aln:1197-1201`), and only then is it in `PRE_OPS` (Section 3.5).
    - The AIR verifier does not range-check `h.const imm-i` (`src/xa_air_verify.aln:1328-1338`), and both selectors box an out-of-range `imm-i` through an `xbig_` data load (`src/xa_be_x64.aln:1714-1728`, `src/xa_be_a64_abi.aln:1292-1306`). Such a constant has no sort, is `top`
      with `Z = false`, is `NON_PRE`, and declines cloning unless dead.
  - `h.const imm-nil`: the exact immediate word `7`.
  - `h.const imm-t` is NOT an immediate: both selectors load the runtime global `rt_val_t` (`src/xa_be_x64.aln:1720`, `src/xa_be_a64_abi.aln:1298-1299`), which `rt_lib_init_globals_on_tc` initializes at run time (`src/xa_air_rt_pal_lib.aln:354-366`).
    - It is tracked symbolically as `sym-t` (`S = top_s`, `U = top_u`, `Z = false`, never `nil`). In a boolean position it is canonicalized to `val-bool` `1` (Section 3.4), so its load disappears before any cut.
    - Any `imm-t` that is neither canonicalized nor dead declines cloning, so no `rt_val_t` load survives in `PRE` (or anywhere in a Wave 4A clone).
  - A data-backed `h.const` (`imm-data`, `src/xa_air_lower.aln:530-535`) is `top` and never in `PRE`.
- **Shift-count normalization and bounded variable shifts (Sol R3-1, Neon R3-3, Wave 4A-1b B0):** both selectors reduce an immediate shift count modulo 64 (`src/xa_be_x64_isel_a.aln:721-735`, `cnt` at `:727`; `src/xa_be_a64_isel_a.aln:835-854`, `cnt` at `:847`), as the AIR contract states (`docs/AIR.md:339`).
  - For an immediate count, every S, U, or Z transfer for `l.shl`, `l.shr`, or `l.sar` FIRST requires the normalized word `u` to satisfy `0 <= u <= 63` (`3 <= u <= 63` for `low3-zero` `l.shl`); any out-of-range immediate count (`k < 0` or `k > 63`) yields `S = top_s`, `U = top_u`, and NO `Z` (Test #4h pins `-64`, `64`, `65`).
  - For a variable count operand `b` whose proven unsigned view satisfies `0 <= ulo(b) <= uhi(b) <= 63` (no mod-64 wrap; signed-only bounds are rejected), `xa-be-leaf-iv-shift2` applies the exact range transfer over `[klo, khi] = [ulo(b), uhi(b)]` with `plo = 2^klo`, `phi = 2^khi`:
    - `l.shl`: `slo = alo * plo` if `alo >= 0` else `alo * phi`; `shi = ahi * plo` if `ahi <= 0` else `ahi * phi` (wrap -> `top_s`); `U = [ulo_a * plo, uhi_a * phi]` (wrap -> `top_u`); `Z = (klo >= 3) || Z(a)`.
    - `l.shr`: `U = [floor(ulo_a / phi), floor(uhi_a / plo)]`; `S = [floor(lo_a / phi), floor(hi_a / plo)]` when `lo_a >= 0`, else `top_s`; `Z = false`.
    - `l.sar`: `S = [min(floor(lo_a / plo), floor(lo_a / phi)), max(floor(hi_a / plo), floor(hi_a / phi))]`; `U = top_u` (then bridged); `Z = false`.
  - Any other variable count (`uhi(b) > 63`) yields `S = top_s`, `U = top_u`, and `Z = false`, EXCEPT `l.shl` with `Z(a)` preserves `Z = true` (shifting a tag-zero word left by any masked count `0..63` keeps its low 3 bits zero).
- **(a) Identity, `l.fix.word` low-3-bit masking, and `vb-m` congruence (Sol R1-H1):**
  - `(l.val.bits v)` and `(h.refine v ...)` are identity on the word and share ONE `vb-m` key `v`, mirroring `vb-m` in `xa-air-opt-l-sbpos-prescan-u` (`src/xa_air_opt_airl_a2.aln:823-826`).
  - `(l.fix.word w)` clears the low 3 bits (`w & ~7`) on both native selectors (`src/xa_be_x64_isel_c.aln:561`, `src/xa_be_a64_isel_b.aln:2364`). It keeps its own key (never conflated with an unmasked operand) and maps `AV(w)` via Euclidean `floor8` to `S = [floor8(lo),
    floor8(hi)]`, `U = [floor8(ulo), floor8(uhi)]`, `Z = true` (exact for both signed two's-complement and unsigned 64-bit words, immediate or variable).
  - If an instruction carries an untrusted `(attr tag0 t)` while `Z(w)` is unproven, the transfer returns `join(AV(w), mask8(AV(w)))` with `Z = false`, so neither a forged `tag0` nor an unmasked operand can ever fold unsoundly or pass `val-fx`.
  - For R3/R3w address matching only (`xa-be-leaf-rw-zkey`), `(l.fix.word w)` unwraps to `w` strictly when `Z(w) = true` is proven at the load/store block.
  - A refinement of any `vb-m` class member refines key `v` in every block dominated by the refining edge, so fresh `fpw*`/`fvw*` words emitted per inline FFI op (`src/xa_air_lower_plan.aln:430,459`) and per fixnum operand (`src/xa_air_lower_h2l.aln:1197-1201`) inherit user guards on `v`.
- **(b) Non-loop block-parameter join hull:**
  - For a parameter of a block that is not a loop header: `S = [min lo_i, max hi_i]`, `U = [min ulo_i, max uhi_i]`, `Z = AND Z_i` over the incoming edges still reachable in the current round (pruned dead and folded-cold edges excluded).
  - Each incoming argument is evaluated at the end of its predecessor, including refinements that dominate that edge. The hull is recomputed every round after pruning (so `ffr_*` read joins inherit `[0, 2040]` for `u8` or `[0, 2^35 - 8]` for `u32` once their `ffcl_*` edge is gone).
  - **Constant-`b1` block parameters (Neon R6-2):** a `b1` parameter of a non-loop block is the constant `c` iff every incoming edge still reachable in the current round passes an argument proved to be `c` (by this analysis, by a dominating edge, or by a Section 3.4 (a) provenance fold); otherwise it is unknown.
    - So the unthreaded `h.check (kind f64)` join `jblk ((cvar b1))` is `true` once the tag check's false edge is folded away and its one remaining argument is the provenance-folded subtag check (Section 3.4, `raw-f64` footprint).
- **(c) Exact overflow check for `l.add.ovf`, `l.sub.ovf`, `l.mul.ovf` (destination `i64`):**
  - For `(= ((r i64) (f b1)) (l.add.ovf a b))`, compute the exact range over unbounded integers: `[lo_a + lo_b, hi_a + hi_b]` (`l.sub.ovf`: `[lo_a - hi_b, hi_a - lo_b]`; `l.mul.ovf`: min/max of the four corner products).
  - If that exact range lies inside `[-2^63, 2^63 - 1]`, set `S(r)` to it and `f := false`, folding `(br f cold ok)` to `ok`. Otherwise `S(r) = top_s` and `f` stays unknown.
  - The flag is the signed 64-bit overflow bit of the operand-level operation (`OF` after 64-bit `add`/`imul`, `src/xa_be_x64_isel_c.aln:618-620,1015-1018`), paired with `rt_add2`/`rt_sub2`/`rt_mul2` by `src/xa_air_lower_h2l.aln:1489-1493`.
- **(d) Constant or singleton multiply (Wave 4A-1b B0):** `l.mul` admits an immediate `(imm-i c)` OR any operand whose AV is a singleton in `S` or `U` (normalized to `(s, u)`), in either operand order: `S = [min(lo*s, hi*s), max(lo*s, hi*s)]` iff both products fit `[-2^63, 2^63 -
  1]` (else `top_s`), and `U = [ulo*s, uhi*s]` iff `s >= 0` and `uhi*s <= 2^64 - 1` (else `top_u`). A non-singleton variable-by-variable `l.mul` yields `top_s`/`top_u` (`Z` when either operand has `Z`).
- **Remaining signed `i64` transfer rules (exact; ANY signed 64-bit wrap gives `top_s`):**
  - `l.add [a, b] [c, d]`: `[a + c, b + d]` iff `a + c >= -2^63` and `b + d <= 2^63 - 1`.
  - `l.sub [a, b] [c, d]`: `[a - d, b - c]` iff `a - d >= -2^63` and `b - c <= 2^63 - 1`.
  - `l.neg [a, b]`: `[-b, -a]` iff `a > -2^63`.
  - `l.not [a, b]` (Wave 4A-1b B0): `[-1 - b, -1 - a]`, `U = [2^64 - 1 - uhi, 2^64 - 1 - ulo]`, `Z = false`.
  - `l.shl`, `l.sar`, `l.shr`: bounded immediate or variable counts per the shift rule above.
  - `l.and` (Wave 4A-1b B0): with an immediate OR singleton AV mask `m` (either order): `[0, min(b, ms)]` when `ms >= 0` and `a >= 0`, `[0, ms]` when `ms >= 0` and `a < 0`, else `top_s`; for non-singleton operands, `[0, min(b, d)]` when `a >= 0` and `c >= 0`, else `top_s`.
  - `l.or`/`l.xor` of `[a, b]` and `[c, d]` with `a >= 0` and `c >= 0`: `[0, bit_ceil_mask(b, d)]` (`l.or` lower bound `max(a, c)`).
  - `l.srem` (Wave 4A-1b B0, when `lo_b >= 1`): `[0 if lo_a >= 0 else max(lo_a, 1 - hi_b), 0 if hi_a <= 0 else min(hi_a, hi_b - 1)]`, `Z = false`.
  - `l.sdiv` (Wave 4A-1b B0, when `lo_a >= 0` and `lo_b >= 1`): `[floor(lo_a / hi_b), floor(hi_a / lo_b)]`, `Z = false`.
- **Unsigned `i64` transfer rules (U view; exact; ANY mod-`2^64` wrap gives `top_u`):**
  - `l.add`: `[ulo_1 + ulo_2, uhi_1 + uhi_2]` iff `uhi_1 + uhi_2 <= 2^64 - 1`.
  - `l.sub`: `[ulo_1 - uhi_2, uhi_1 - ulo_2]` iff `ulo_1 >= uhi_2`.
  - `l.mul`: constant or singleton factor `c >= 0` gives `[ulo * c, uhi * c]` iff `uhi * c <= 2^64 - 1`.
  - `l.shl` / `l.shr`: bounded immediate or variable counts per the shift rule above.
  - `l.and`: with constant or singleton `mu`, `[0, min(uhi, mu)]`; for non-singleton operands, `[0, min(uhi_1, uhi_2)]` (`Z = Z(a) || Z(b)`).
  - `l.or`: `[max(ulo_1, ulo_2), bit_ceil_mask(uhi_1, uhi_2)]`.
  - `l.urem` (Wave 4A-1b B0, when `ulo_2 >= 1`): `[0, min(uhi_1, uhi_2 - 1)]` (then bridged), `Z = false`.
  - `l.udiv` (Wave 4A-1b B0, when `ulo_2 >= 1`): `[floor(ulo_1 / uhi_2), floor(uhi_1 / ulo_2)]` (then bridged), `Z = false`.
  - `l.umulh x y`: `[0, floor(uhi_1 * uhi_2 / 2^64)]`. `l.zext` from width `w`: `[0, 2^w - 1]` (for `b1` proven `'true` -> `[1, 1]`, `'false` -> `[0, 0]`).
  - `l.ctz` / `l.clz` / `l.popcnt` on `i64`: `[0, 64]` on both views (`{64}` / `{64}` / `{0}` when proven zero, `[0, 63]` / `[0, 63]` / `[1, 64]` when proven nonzero; `top` for narrow source widths).
  - **Verified Granlund-Montgomery constant-divisor `u64-rem` (`xa-be-leaf-iv-gm-rem`, Wave 4A-1b B0):** on `l.sub x (l.mul q d)` with immediate `d >= 2` (or its strength-reduced forms `(l.add (l.shl q k) q)`, either order, for `d = 2^k + 1` and `(l.sub (l.shl q k) q)` for `d = 2^k - 1`, `1 <= k <= 62`; every matched product and quotient instruction must have a single `i64` destination), verify `q` computes exact `floor(x / d)` for every unsigned `x <= xhi` (`xhi = min(uhi(x), 2^64 - 1)`, this analysis's own bound on `x`, so the fixup-free bounded-dividend magics `xa-air-opt-kd-div-rw` emits for range-proven dividends also qualify) via either `(l.umulh x m) >> sh` (`M = m`,
    `P = 2^(64 + sh)`) or `(t1 + ((x - t1) >> 1)) >> sh` with `t1 = (l.umulh x m)` (`M = 2^64 + m`, `P = 2^(65 + sh)`), checking the exact arbitrary-precision sufficient inequality `M * d >= P` and `floor(xhi / d) * (M * d - P) + (d - 1) * M < P` (which guarantees
    `0 <= x * M / P - floor(x / d) < 1` for all `x in [0, xhi]`). When verified, meet with `U = [0, min(uhi(x), d - 1)]`.
- **(e) Re-derived `low3-zero` (`Z`):**
  - `Z = true` for: tagged parameter seeds above; `l.shl x (imm-i k)` with `3 <= k <= 63` (never for a count outside `0..63`); `l.and x y` when `Z(x)`, `Z(y)`, or a constant operand `m` has `m & 7 == 0` (including `-8`); `l.add`, `l.sub`, `l.or`, `l.xor`, and the `r` result of `l.add.ovf`/`l.sub.ovf` when both operands have `Z`.
  - Also `Z = true` for `l.mul`/`l.mul.ovf` when either operand has `Z`, `l.neg x` when `Z(x)`, `l.val.bits` of a `Z` word, `l.fix.word` of any operand via exact Euclidean `floor8` masking (`xa-be-leaf-iv-mask8`, except an untrusted `(attr tag0 t)` without proven `Z`, which
    conservatively joins `(a, mask8(a))` with `Z = false`), and block parameters whose every reachable incoming argument has `Z` (joins after pruning; loop headers by fixpoint over the finite lattice).
  - **Use:** `Z(x)` with a constant `0 <= m <= 7` gives `S(l.and x m) = [0, 0]`, so `(l.eq (l.and (l.val.bits v) 7) 0) -> true` and `(l.eq ... 6) -> false` fold on ANY such `v`: parameters, read joins (`ffr_*`), arithmetic joins, and computed sums. `Z(x)` also rounds `S(x)` inward to multiples of `8`.
- **(f) Counted loops through `val` and `i64` loop parameters (extended in Wave 4A-2 / Wave 4A-1b B0):**
  - **Shape:** loop header `H` (a block with at least one predecessor dominated by `H`) with non-pass-through loop parameter `phi` of type `val` or `i64`; `X` is the word of `phi` (its `vb-m` class for `val`). `H` ends in `(br (c U B) ...)` OR symmetric `(br (c B U) ...)`
    (flipping `l.lt <-> l.gt`, `l.le <-> l.ge`), where `U` is `X`, OR for an `i64` `phi` the `-O2` unboxed-IV scaled form `(l.shl X (imm-i 3))` (`csh = true`), continuing on true for `c in {l.lt, l.le}` or on false for `c in {l.ge, l.gt}` (symmetric for decreasing loops).
  - `B` is loop-invariant (an immediate, a pass-through parameter of `H`, or an instruction/block/function parameter whose defining block tracked in `pblk` is not dominated by `H`, covering spliced outer parameters) with proven `S(B) = [blo, bhi]`.
  - **EVERY predecessor of `H` is classified (Sol R2-1):** an entry-side predecessor (not dominated by `H`) contributes an initial interval.
  - A backedge predecessor (dominated by `H`) MUST be dominated by `H`'s continuation edge and pass for `phi` one of three exact step shapes (`X'` congruent to `X`, destination `i64`, `s_j != 0`, all `s_j` same sign):
    - for `val`: `(l.fix.word (l.add|l.sub X' (imm-i s_j)))` (negating the immediate for `l.sub`; `imm - X'` never matches), strictly requiring `s_j mod 8 == 0` AND every entry-side contribution to have `Z = true` so the `l.fix.word` low-3-bit mask is proved redundant on every iteration (Sol R1-H1);
    - for `i64`: `(l.add|l.sub X' (imm-i s_j))`, OR the `-O2` `uiv2` unboxed-IV step `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s_j)) 3)` (`shl3 = true`).
  - Any other predecessor (another step form, an `l.add.ovf` step with a cold join, an unaligned `val` step or non-`Z` `val` entry, a value not derived from `X`, mixed step signs, or a backedge not dominated by the continuation edge) leaves the rule unmatched, so `phi` widens to `top_s` and dependent guards fail closed.
  - **Derivation (increasing; the decreasing case is symmetric):** let `[ilo, ihi]` be the hull of the entry-side contributions, `smax = max s_j`, and `xmax` the largest `X` that can take the continuation edge:
    - When `csh = true`, first require the entry-side shift-no-wrap precondition `8 * ilo >= -2^63` and `8 * ihi <= 2^63 - 1` (BEFORE the zero-trip test, so a wrapping entry like `2^60` cannot fake zero-trip); then `xmax = floor((bhi - 1) / 8)` (strict) or `floor(bhi / 8)`
      (non-strict), symmetrically `xmin = floor((blo + 8) / 8)` (strict) or `floor((blo + 7) / 8)` (non-strict) for decreasing loops.
    - When `csh = false`, `xmax = bhi - 1` for the strict forms (`l.lt` continuing on true, `l.ge` continuing on false), tightened to `bhi - 8` when `Z(X)` and `Z(B)`; `xmax = bhi` for the non-strict forms (`l.le` true, `l.gt` false).
    - All bounds are evaluated with exact arbitrary-precision integers, never in 64-bit arithmetic.
  - **Zero-trip guard (Opus R4-1, Neon R4-1):** if `xmax < ilo`, no reaching `X` can satisfy the continuation test (every `X` at `H` is `>= ilo`, because entries are `>= ilo` and steps are positive).
    - The continuation edge is then marked `bottom` (unreachable in this round: its successors receive nothing from it, and every backedge it dominates contributes nothing), and `S(X) = [ilo, ihi]` at `H`.
    - An inverted interval `[lo, hi]` with `lo > hi` is NEVER formed: an empty fact is represented only by `bottom` on an unreachable edge, never stored at a reachable block.
  - **Otherwise (`xmax >= ilo`):** require `xmax + smax <= 2^63 - 1`, AND when `csh = true` require `8 * ilo >= -2^63` and `8 * max(ihi, xmax + smax) <= 2^63 - 1` (decreasing: `8 * min(ilo, xmin + smin) >= -2^63` and `8 * ihi <= 2^63 - 1`), OR when `shl3 = true` (`uiv2` step)
    require `8 * ilo >= -2^63` and `8 * (xmax + smax) <= 2^63 - 1` (decreasing: `8 * (xmin + smin) >= -2^63` and `8 * ihi <= 2^63 - 1`) so `(l.shl X' 3)` and its stepped sum never wrap. Then `S(X) = [ilo, max(ihi, xmax + smax)]` at `H`, and `S(X) = [ilo, xmax]` strictly on the
    continuation edge. The exit edge only receives the ordinary compare refinement. If any overflow precondition fails, the rule is unmatched.
  - `Z(X)` holds iff every entry-side contribution has `Z` and every `s_j & 7 == 0` (fixnum steps are `8`).
- **(g) Lockstep derived induction variables (Opus R3-1), mirrored in `xa-be-leaf-ub-verify-fn`:**
  - **Shape:** a loop header `H` matched by rule (f) in which EVERY backedge steps `X` by the same `s > 0`, and an `i64` header parameter `q` that EVERY backedge passes exactly as `(l.add q (imm-i c))` (the header parameter itself, destination `i64`, one common `c >= 0`).
  - This is the shape `-O2` strength reduction emits: fresh `lv_q_*` header parameters with `lv_qn_* = (l.add lv_q_* c)` latch increments (step `c`, e.g. `32`; `s` is `X`'s step) (`xa-air-opt-loop-sr-names`, `src/xa_air_opt_loop.aln:2126-2136`; `xa-air-opt-loop-lsr`, `:2146-2156`).
  - **Derivation:** let `[qlo, qhi]` be the hull of the entry-side `S(q)` contributions (including the synthetic entry edge when `H` is the function entry), `ilo` the entry-side lower bound of `X`, and `xmax` the upper bound of `S(X)` on `H`'s continuation edge from rule (f).
    - **Zero-trip guard (Opus R4-1, Neon R4-1, Sol R3-5 note):** rule (g) requires `xmax >= ilo` BEFORE computing `T`. When `xmax < ilo`, rule (f) has marked the continuation edge `bottom`, so `S(q) = bottom` on that edge and `S(q) = [qlo, qhi]` (the entry-side hull) at `H`. No negative `T` is ever formed.
    - Otherwise `X` and `q` step in lockstep from each entry pair, so an iteration `t` that reaches the continuation edge has `ilo + t*s <= X <= xmax`, hence `0 <= t <= T = floor((xmax - ilo) / s)`, with `T >= 0`.
    - Then `S(q) = [qlo, qhi + c*T]` strictly on the continuation edge and `[qlo, qhi + c*(T + 1)]` at `H`, provided `qhi + c*(T + 1) <= 2^63 - 1`; otherwise `S(q) = top_s`.
    - `xmax - ilo`, `T`, and `qhi + c*(T + 1)` are computed with exact arbitrary-precision integers (no 64-bit wrap can fake the overflow test).
    - `U(q)` follows by bridging. `Z(q)` holds iff every entry-side contribution has `Z` and `c & 7 == 0`.
  - Any other backedge form for `q` (a non-immediate step, two different `c`, a step on an alias of `q`, or `c < 0`) leaves `q` to the ordinary widening below, so dependent guards fail closed.
  - **`buf_diff_32` at `-O2`:** `lv_q_0`, `lv_q_1`, and `lv_q_3` enter at `0` and step `c = 32` in lockstep with `X` (`s = 8`, `ilo = 0`, `xmax = 524280`), so `T = 65535` and each lies in `[0, 2097120]` on the continuation edge (Section 6.1).
- **Edge-sensitive dominated refinement:**
  - A branch `(br (l.gt x c) bt bf)` refines `x` to `[max(lo, c + 1), hi]` strictly inside blocks dominated by edge `b -> bt` (never across merge joins where another predecessor lacks the fact).
  - Analogous exact refinements apply for `l.ge`, `l.lt`, `l.le`, `l.eq`, `l.ne` (signed view) and `l.ult`/`l.ule`/`l.ugt`/`l.uge` (unsigned view). A compare of two SSA values refines each operand against the other's bound (`x < y` gives `hi(x) <= hi(y) - 1` and `lo(y) >= lo(x) + 1`). When a refined operand is `(l.sar|l.shr w 3)` (directly or through single-predecessor non-entry block parameters) and `Z(w) = true`, the exact `8x` scaled bound also refines `ckey(w)`.
- **Round structure, bounded convergence, and soundness (Sol R3-5):**
  - **Reducibility gate:** before each round, compute Tarjan SCCs of the reachable CFG. Every cyclic SCC MUST have a single header `H` that dominates every node of the SCC, or cloning declines.
    - The check recurses into each SCC with `H`'s incoming backedges removed, so a nested irreducible region is also caught (equivalently, every RPO-retreating edge must target a dominator of its source).
    - This is a new obligation: the AIR verifier builds CFG/dominance and finds back edges by RPO (`src/xa_air_verify.aln:2724-2759,2798-2811`) but does not imply reducibility.
  - **Synthetic entry edge:** when a real backedge targets the function entry block (self-tail loops jump to `entry`, `src/xa_air_lower.aln:149-151`), the entry block's parameter joins include ONE synthetic incoming edge carrying the packed-parameter seeds (Section 3.4 tags).
    - This mirrors the Theorem 2 OR fixpoint (Section 3.5). Rules (f) and (g) treat the synthetic edge as an entry-side contribution.
  - **Worklist and per-SSA widening budget:** block parameters start at bottom (unreached); non-loop joins use (b); matched counted loops use the (f)/(g) closed forms; pass-through parameters take the entry-side hull; other loop-header parameters widen still-growing `(S, U)`
    bounds to `(top_s, top_u)` after `2` visits while preserving `Z` from the old/new join (still checked by the post-fixpoint).
    - Independently, each SSA block parameter's `(S, U)` may grow at most `4` times per round. A 5th required growth sets it to absorbing full `top` (`top_s`, `top_u`, `Z = false`).
    - Each parameter's stored value therefore changes at most `7` times (Neon R4-3): `1` initial arrival from bottom, at most `4` further `(S, U)` growths, `1` widening to top, and `1` independent `Z` flip (`true -> false`).
    - The worklist is deduplicated (a block is queued at most once at a time) and always pops the queued block that is earliest in reverse postorder, so a diamond chain is visited once per change, not once per path.
    - It is hard-capped at `#blocks * (7 * #block-params + 1)` block visits. Reaching the cap (an implementation fault) declines cloning.
  - **Checked post-fixpoint (Opus R4-1, Neon R4-1, Sol R3-5 note):** after the worklist empties, one final pass declines cloning unless ALL of the following hold, independently of how the worklist reached its state:
    - **Reachable (Opus R5-2, Neon R5-2):** in a round, a block is reachable iff it is `entry`, or it has an incoming edge from a reachable block whose branch predicate is not proven constant toward the other successor in that round, and which rule (f) has not marked `bottom`.
      Every other block is unreachable in that round, and its parameters may hold `bottom`.
    - Every reachable block parameter has a non-empty value: `lo <= hi` and `ulo <= uhi` (`bottom` is legal only on an edge the round marks unreachable).
    - Every reachable block parameter's stored value CONTAINS the value of each of its reachable incoming edges, each evaluated at the end of its predecessor from stored facts: every entry-side contribution, the synthetic entry edge, and every seed and latch (backedge) argument.
    - For every matched (f)/(g) header, the closed forms are re-applied from the recomputed entry hull and `S(B)`: the stored continuation-edge facts must equal them (including the `xmax < ilo` bottom case), and the latch arguments evaluated from those continuation-edge facts must lie inside the stored header value.
    - Re-evaluating every other transfer, join, and refinement yields a value contained in the stored one.
  - Folding uses only facts of that checked post-fixpoint, and pruning removes only edges proven never taken in that CFG. The CFG strictly shrinks between rounds, so the iteration terminates within `#edges` rounds.
- **Address and write-value guard folding:**
  - Along `wp in [8, 2^59 - 8]` and `wo in [0, 2^58]` (including counted loop offsets such as `(l.shl (l.sar X 3) 5)` for `(fx* i 4)` and rule (g) offsets such as `-O2` `lv_q_*`), `sum = wp + wo` lies in `[8, 2^59 + 2^58 - 8] < 2^63`, folding `(l.gt sum 0) -> true`.
  - For `ffi-write-u8` (`l.ule wv 2040`), any `wv` with proven `S` in `[0, 2040]` folds `true`.
  - For `ffi-write-i32` (`l.ule (l.add iv 2147483648) 6442450943`, `src/xa_air_lower_plan.aln:498`), any `iv` with proven `S` in `[-2^31, 2^32 - 1]` folds `true`.
  - For `ffi-write-u32-be` (`l.ule iv 4294967295`, `src/xa_air_lower_plan.aln:496`), any `iv` with proven `S` in `[0, 2^32 - 1]` folds `true`.

#### Complete Audited Foreign-Memory AIR-L and MIR Allowlists
Every unlisted opcode, width, addressing mode, or register class **fails closed** (declines cloning to general trampoline):

- **AIR-L (`xa-be-leaf-ub-op-ok-p`):**
  - `l.i64.to.ptr` (MUST carry `("cap" "ffi")`; `fn` MUST satisfy `(xa-air-cap-allowed-p (xa-air-cap-bit "ffi") (xa-air-fn-caps fn))` and `lfn-unpriv` carries identical caps).
  - `l.load`, `l.loadx`, `l.store`, `l.storex` on types `i8`, `i16`, `i32`, `i64`, `f32`, `f64` strictly when the base operand has sort `ptr-raw` (derived from `l.i64.to.ptr`). Never `l.load.vol`/`l.store.vol`/`l.load.acq`/`l.store.rel`/`l.load.sc`/`l.store.sc`/`l.store.wb`.
  - `l.memcpy` strictly when length is `(imm-i k)` with `0 <= k <= 64` (inline unrolled load/store in `src/xa_be_x64_isel_c.aln:629` and `src/xa_be_a64_isel_b.aln:1747,2443`, zero `libc` call; both `dst` and `src` have sort `ptr-raw`; on Win64 permitted ONLY in framed leaves forcing `rdi`/`rsi` into `<cs>`).
  - `l.cvt.f64.f32` and `l.cvt.f32.f64` (`src/xa_air_lower_h2l_ops.aln:365,396`).
  - Update `xa-be-leaf-ub-add-vtype` (`src/xa_obj_coff.aln:1205`) to accept `"f32"` and `"ptr"`; update `xa-be-leaf-ub-vt-insts` (`:1228`) and `xa-be-leaf-ub-v-inst-p` (`:1301`) to accept 0-destination (`l.store`, `l.storex`, `l.memcpy`) and 2-destination instructions.
- **x86-64 MIR (`xa-be-x64-leaf-mins-ok-p-opts`, verified against `src/xa_ir_asm.aln`, `src/xa_be_x64_isel_a.aln:901-1525`, `src/xa_be_x64_isel_a2.aln:8-79`):**
  - Base+disp GPR loads/stores: `mov-rm` (2), `mov-mr` (3), `movzx-rm8` (38), `mov-mr8` (39), `mov-rm32` (135), `mov-mr32` (136), `mov-mi64` (142, `mov qword [b+d], imm32`), `movsx-rm16` (143), `mov-mr16` (144), `movzx-rm16` (245).
  - Indexed SIB GPR loads/stores: `movzx-rx8` (40), `mov-xr8` (41), `mov-rx32` (42), `mov-xr32` (43), `mov-rx64` (44), `mov-xr64` (45), `movsxd-rx32` (120), scale-1 qword load (187), scale-1 qword store (188), `movzx-rx16` (246), `mov-rx32-1` (247), `mov-xr32-1` (248).
  - Scalar SSE loads/stores/converts: `movsd-xm` (95), `movsd-mx` (96), `movss-xm` (114), `movss-mx` (115), `cvtss2sd-xx` (116), `cvtsd2ss-xx` (117), indexed `movsd` (196), indexed `movss` (197).
  - Opcodes `187`/`188`/`196`/`197` are matched by numeric selector form (their descriptive names above are not textual aliases); any out-of-catalogue variant declines.
  - **Operand & addressing constraints:**
    - Base/index/value GPRs must be in the leaf's permitted GPR set (`r11` scratch allowed; index reg never `rsp`, i.e., `reg != 4`; `r12` with `REX.X = 1` is a valid SIB index).
    - `rsp`/`rbp` permitted strictly for verified prologue/epilogue, private spill/arg-save slots, and read-only Wave 4A-3 C-stack parameter loads.
    - Displacements fit `int32`; scales match `{1, 2, 4, 8}` per opcode; zero `gs:`/`fs:` ops (`70`/`71`/`150` forbidden) and zero RIP-relative writes.
    - **XMM operands (Neon R9-1):** every XMM operand of every admitted SSE form, register forms and the memory forms `95`, `96`, `114`-`117`, `196`, `197` alike, must pass `xa-be-x64-leaf-xmm-ok-p` (`src/xa_be_x64_leaf.aln:277-279`):
      `xmm0..xmm15` on SysV and Android, `xmm0..xmm5` ONLY on Win64. A Win64 leaf whose MIR reads or writes any of `xmm6..xmm15` declines, so a 64-bit `movsd` save or restore of a Win64 nonvolatile XMM register can never ship (Section 3.6).
- **AArch64 MIR (`xa-be-a64-leaf-mins`, verified against `src/xa_be_a64.aln:1359-1455` & `src/xa_be_a64_isel_b.aln:1747`):**
  - Scaled unsigned-offset loads/stores: `ldr-x`, `str-x`, `ldr-w`, `str-w`, `ldrsw-x`, `ldr-h`, `str-h`, `ldrsh-x`, `ldr-b`, `str-b`, `ldrsb-x`, `ldr-d`, `str-d`, `ldr-s`, `str-s`.
  - Unscaled `simm9` (`[-256, 255]`) loads/stores: `ldur-x`, `stur-x`, `ldur-w`, `stur-w`, `ldursw-x`, `ldur-h`, `stur-h`, `ldursh-x`, `ldur-b`, `stur-b`, `ldursb-x`, `ldur-d`, `stur-d`, `ldur-s`, `stur-s`.
  - Register-offset loads/stores: `ldr-rx`, `str-rx`, `ldr-rw`, `str-rw`, `ldr-rh`, `str-rh`, `ldr-rb`, `str-rb`, `ldrsw-rx`, `ldrsh-rx`, `ldrsb-rx`, `ldr-rd`, `str-rd`, `ldr-rs`, `str-rs`.
  - Paired copy / FP convert: `ldp-off`, `stp-off` (for `16 <= k <= 64` inline `l.memcpy` and `[x29, #-off]` frame saves), `fcvt-ds`, `fcvt-sd`.
  - **Operand & bitmask constraints:**
    - Split `xa-be-a64-leaf-mir-ok-p` (`src/xa_be_a64_prog_b.aln:2181`) `defs` state into three separate masks (`gpr-defs` 32-bit, `fpr-defs` 32-bit, `nzcv-defs` 4-bit) so callee-saved `x19..x27` never collide with NZCV/FPR bits (`:2105-2114`).
    - Strictly forbid `x18`, `x28`, and `d8..d15`; base/index GPRs must be definitely initialized (never `xzr` as base). The six logical-immediate bitmask ops (`and-bm`, `orr-bm`, `eor-bm`, `and-bm0`, `orr-bm0`, `eor-bm0`) allow `Rn = 31` (`XZR`/`WZR`, zero register) as a
      read-only source operand while still rejecting register `31` as a leaf destination (`Rd = SP`).
    - `sp`/`x29` permitted strictly for verified prologue/epilogue, private spill/arg-save slots, and read-only Wave 4A-3 C-stack parameter loads; verify exact alignment/range on `simm9` and scaled `imm12`; zero stores below the current `sp`.

### 3.4 Closed Representation Sorts, Representation Tags, Per-`ret` Return Conversion, Translation Validator, and Division `#DE` Proof

#### Closed Sort Table (10 Storage Sorts Plus One View; Signedness Only at Boundaries)
Every SSA value, block parameter, spliced join, and `ret` operand in `lfn` carries exactly one storage sort, assigned by `xa-be-leaf-unbox-air` and independently re-derived by the translation validator `xa-be-leaf-ub-verify-fn (fn-pre, lfn-unpriv)`:

- `val-fx`: AIR `val` holding a tagged 61-bit fixnum word (`n << 3`, `Z = true`, value domain `[-2^60, 2^60 - 1]`).
- `val-bool` (Sol R1-4, extended in Wave 4A-1b B0 by R7b / R11bj): an Alien boolean carried in canonical form as an AIR `i64` word in `{0, 1}` (`S = U = [0, 1]`, `Z = false`), `0` iff the Alien value is `nil`.
  - Producers: `raw-bool` parameters (below), `h.const imm-nil` (`0`), `h.const imm-t` (`1`, Section 3.3), `l.select` of two `val-bool` operands, and non-entry block parameters whose every incoming reference passes a `val-bool` operand (R7b).
  - Admitted consumers, each rewritten against `fn-pre`: truthiness tests `(l.ne (l.val.bits v) 7)` -> `(l.ne vb 0)` and `(l.eq (l.val.bits v) 7)` -> `(l.eq vb 0)`, boolean equality/inequality `(l.eq|l.ne (l.val.bits v1) (l.val.bits v2))` where BOTH operands belong to the closed
    `val-bool` network or `h.const t`/`nil` -> `(l.eq|l.ne vb1 vb2)`, pass-through/promoted `val-bool` block parameters and selects, and a `ret` of a `-> bool` or `-> void` export (return matrix below).
  - Any other use of the original boolean `val` (equality against a non-boolean `val` or immediate other than `7`, `call.rt`, a store, arithmetic on its bits, or returning a boolean under a non-`bool`/`void` C return type) declines promotion/cloning.
- `i64-tagged-fx` is a VIEW, not a storage sort (Opus R4-2, Neon R4-3): it names an `i64-raw` word whose `Z = true` is proven, e.g. `(l.val.bits v)` of a `val-fx` or `-O2` `buf_diff_32`'s `l_14 = (l.shl (l.sar X 3) 5)` and `lv_q_*` (`diff.O2.airl:8987`, `:8918`).
  - `l.fix.word` accepts ANY `i64-raw` operand via exact Euclidean `floor8` masking (`xa-be-leaf-iv-mask8`, setting `Z = true`) and yields `val-fx`; only an untrusted `(attr tag0 t)` without proven `Z` stays unmasked (`join(a, mask8(a))`, `Z = false`) and declines in the
    validator. Every `i64`-destination ALU result or immediate is `i64-raw`, so each SSA value still has exactly one storage sort.
- `i64-raw` (Opus R3-2, Neon R3-3): AIR `i64` untagged 64-bit word for every intermediate and join, with BOTH `S` and `U` tracked. It merges v3's `i64-signed` and `i64-unsigned`.
  - Examples: `(l.sar w 3)` of a tagged word, `raw-u64-mod` parameters, collapsed wide reads, `u64` ALU results (`l.add`/`l.shl`/`l.shr`/`l.or`/`l.sub`/`l.mul`), and loop accumulators such as `u64_hash_16`'s `l_0`.
  - Signedness is never a storage property. It attaches only at boundaries: at a `ret`, by the return provenance below; at every range check, by naming the `S` or `U` view explicitly.
- `i32-raw`, `i16-raw`, `i8-raw`: AIR `i32`/`i16`/`i8` opaque narrow bits (signedness supplied only by the consuming `l.sext`/`l.zext`/`l.trunc`), e.g. the `ffi-read-u8` load result (`i8-raw`) and the `ffi-write-i32` store value (`i32-raw`, from `l.trunc`).
- `f64-raw`, `f32-raw`: AIR `f64`/`f32`.
- `ptr-raw`: AIR `ptr` produced by `l.i64.to.ptr`.
- `b1-raw`: AIR `b1` (compare results and branch conditions).
- **Join rule:** every incoming edge to a block parameter MUST have the exact same storage sort; mixing `i64-raw`, `val-fx`, or `val-bool` without an explicit verified conversion fails closed. A join of `i64-raw` words is `i64-raw`, and it has the `i64-tagged-fx` view iff every reachable incoming word has `Z`.
- **Return provenance `rp` (computed by the validator from `fn-pre`, never taken from the unboxer):** for an `i64-raw` value that reaches a `ret`:
  - `rp = unsigned` when `fn-pre` boxed it with `(call.rt (sym rt_w1d_u64_to_val) r)` (the word read in `[0, 2^64 - 1]`) or it is a collapsed `rt_ffi_read_u64_be`;
  - `rp = signed` when it is a collapsed `rt_ffi_read_i64` (the word read in `[-2^63, 2^63 - 1]`);
  - no other integer boxing builtin is collapsed at a `ret` in Wave 4A: `rt_w1d_i64_to_val` stays hot for returns and declines in Step 3f (Test #5 `hot_rt=0`);
  - two Wave 4A-1b (B0) checked rewrites remove non-return integer boxes strictly under interval/domain proofs: R5u lowers `(call.rt (sym rt_w1d_u64_to_val) x)` to `(l.fix.word (l.shl x 3))` strictly when `U(x) <= 2^60 - 1` (never `rt_w1d_i64_to_val`), and R3w deletes a
    dead-after-collapse `rt_w1d_u64_to_val` or `rt_w1d_i64_to_val` box consumed solely by a collapsed wide FFI write (`rt_ffi_write_i64` / `rt_ffi_write_u64_be`) within the write's non-trapping value domain;
  - the only other boxes ever removed are fresh, non-escaping `f64` boxes (`call.rt rt_f64_box` and the inline `l.alloc`/`l.store f64`/`l.tag 5` triple), by R5f, whose value is `f64-raw`, never `i64-raw` (Neon R6-2, Opus R6-1);
  - `i64-raw` values of different provenance may join only if the join never reaches a `ret`; otherwise cloning declines.
- **Non-fixnum, non-boolean `val`:** a `val` that is neither `val-fx` nor `val-bool` (`nil` write results, BigInt, heap) has no sort. It may only be dead after pruning; any other use fails closed.
  - The two exceptions are boxed `f64` values: a `raw-f64` parameter's `val` (removed by its R11 transaction) and an R5f box (replaced by its `f64-raw` payload). Each is admitted only with the exact use closure of its rule; any other use of it fails closed.

#### Per-Parameter Representation Tags (One Source for Entry, Packing, Stack Loads, Seeds, and Slow-Path Equivalence)
Each tag fixes the `c-sym` entry check, the register packing, the Wave 4A-3 stack load (Section 3.8), the Section 3.3 seed, and the resulting body sort:

- **`tagged-61-signed`** (C `i64`/`int`; `int` normalizes to C `i64` in `xa-ffi-type-tok` at `src/xa_ffi_abi.aln:110-116`): entry check `x in [-2^60, 2^60 - 1]` else `xa_lf_slow_<c-sym>`; pack `shl 3`; stack: 8-byte load, same check, `shl 3`; sort `val-fx`.
- **`tagged-60-unsigned`** (C `u64` not unboxed): entry check unsigned `x < 2^60` (today's fallback, `src/xa_obj_coff.aln:1583-1588`); pack `shl 3`; stack: 8-byte load, unsigned `< 2^60` check, `shl 3` (the explicit 60-bit-tagged `u64` stack arm); sort `val-fx`.
- **`tagged-56-ptr`** (C `c-ptr`): entry check `x >> 56 == 0`; pack `shl 3`; stack: 8-byte load, same check, `shl 3`; sort `val-fx`.
- **`raw-u64-mod`** (C `u64`, OR C `i64`/`int`, when the rule below holds): ZERO range check (the signed 61-bit check is skipped for BOTH C `u64` and C `i64`/`int`), raw 64-bit register, raw 8-byte stack load; sort `i64-raw` with `U = [0, 2^64 - 1]` (a modular word).
- **`raw-f64`** (C `f64`): no check; raw `xmm`/`d` register; stack 8-byte `movsd`/`ldr d` (x86-64: or the 8-byte `r11` copy of a spilled parameter, Sections 3.5 and 3.8); sort `f64-raw`.
- **`raw-i32`** (C `i32`): no check; sign-extend the low 32 bits (register `movsxd`, MIR `movsx-rr` op `145` width `32`, / `sxtw`), then `shl 3`; sort `val-fx`.
  - Stack, AArch64: one 4-byte sign-extending `ldrsw`, then `shl 3`.
  - Stack, x86-64 (Sol R5-3, Opus R5-3): MIR has no base+disp sign-extending 4-byte load (`movsxd-rx32` op `120` is indexed only), so the arm is EXACTLY two instructions, then `shl 3`:
    - base+disp `mov-rm32` (op `135`, `mov r32, [rbp + 16 + slot]`, zero-extending into a 64-bit scratch GPR `t`);
    - immediately followed by register `movsx-rr` (op `145`, width `32`, `movsxd p, t32`) into the parameter's destination `p` (`src/xa_ir_asm.aln:161-172,2868-2874`; encoders `src/xa_ir_asm_enc.aln:367,387,1170-1180`; `src/xa_be_x64_leaf.aln:300-302`).
    - The rejected indexed op `120` is encoded at `src/xa_ir_asm_enc.aln:351` (Opus R6-4, Sol R5-3 erratum).
- **`raw-u32`** (C `u32`): no check; zero-extend the low 32 bits (`mov r32, r32`/`uxtw`), then `shl 3`; stack 4-byte zero-extending load (`mov r32, [m]`/`ldr w`), `shl 3`; sort `val-fx`.
- **`raw-bool`** (C `bool`): no check; `vb = zext(low8 != 0)` (`test dil, dil; setne al; movzx eax, al` / `tst w0, #0xff; cset w0, ne`), exactly the slow path's low-byte test; stack: 1-byte load (Apple packs it naturally), same test; sort `val-bool`. No `t` symbol is ever materialized.

#### Exact `raw-u64-mod` Admission Rule (Zero Narrow-Guard Divergence)
- **Legal pairings first:** `xa-ffi-alien-type-compat-p` (`src/xa_ffi_abi.aln:183-204`) accepts C `u64`/`c-ptr` ONLY with Alien `int` or unannotated/`any` params and returns. C `u64` with a narrow Alien `i64`/`fixnum` is rejected at compile time (`:678-683` for params, `:744-753` for returns), so no leaf ever sees it.
- C `i64` with a narrow Alien `(a i64)` is rejected under `--strict-c-abi` by `xa-ffi-strict-i64-narrow-p` (`src/xa_ffi_abi.aln:652-656`, applied at `:678-679`) and legal without it; such a parameter keeps the narrow fixnum guard and is never `raw-u64-mod`.
- A C `u64` or C `i64`/`int` parameter takes `raw-u64-mod` ONLY when BOTH hold:
  1. Its Alien parameter is `int` or unannotated (entry guard accepts tag `0` AND tag `6`, or no guard), never a narrow `(a i64)`/`fixnum` guard.
  2. Every reachable use (including after Wave 4A-2 helper splicing) is a mod-`2^64` `u64` consumer or a pass-through block parameter feeding only such consumers, with the ONE exemption below.
     - The consumer is the `rt_w1d_val_to_low_u64` unbox diamond emitted by `xa-word-u64-unbox-op` (`src/xa_comp_word.aln:2328-2361`; runtime at `src/xa_air_rt_w1_data.aln:694-708`).
- **Entry type-guard exemption (Sol R3-2):** the parameter's `int` entry guard is excluded from the use closure ONLY when it folds away cleanly:
  - Exact shape: `t = (l.and (l.val.bits a) 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`, where `tr` is a cold block containing only `(trap (sym type))` and reachable only from `n1`, and no other use of the guard's `b1` values exists. The diamond's own tag test may
    reuse `t` (`-O2` CSE does this in `u64_mix`, v5 spike `small.O2.airl`).
  - It is redundant because the slow path boxes every C `u64`/`i64`/`int` argument as a fixnum (tag `0`) or BigInt (tag `6`), so its trap never fires in the reference. It is rewritten to `jump ok` inside the R11 transaction, and the validator re-checks the exact shape in `fn-pre`.
  - Any other shape (a narrow guard, a failure block that does more than trap, another use of `t` outside the guard and the diamond) keeps the use, so the parameter falls back as below.
- **Why both C types are sound:** the slow path boxes C `u64` `2^64 - 1` as a BigInt and C `i64` `-1` as fixnum `-1`; `rt_w1d_val_to_low_u64` yields the identical 64-bit word for both, which is exactly the raw register.
- **No false fixnum folding:** `(fixnump a)` is NEVER folded to `true` on a `raw-u64-mod` value, and `Z` is `false` for it.
- **Clean fallback:** any parameter failing (1) or (2) takes `tagged-60-unsigned` (C `u64`) or `tagged-61-signed` (C `i64`/`int`), so in-range exports retain leaf speed.
- **Return-boxing collapse:** a `(call.rt rt_w1d_u64_to_val r)` (`src/xa_comp_word.aln:2371-2373`) whose ONLY use is the `ret` of an export with C return `u64` is replaced by returning `r` (sort `i64-raw`, `rp = unsigned`).
  - This is sound because `rt_ffi_val_to_u64` inverts it exactly (within the Section 2 equivalence scope). Any other use keeps the hot `call.rt` and fails closed in Step 3f.

#### Per-`ret` AIR-L Return Conversion (One Uniform Final C-ABI Return Type)
`xa-be-leaf-unbox-air` lowers the C-ABI return conversion of EVERY reachable `ret` directly in AIR-L, in that `ret`'s own block (Opus R3-1, Sol R3-2).
After Step 3d, `(xa-air-fn-rets lfn)` is ONE type and every `ret` operand has exactly that type, as `xa-air-v-check-ret-types` (`src/xa_air_verify.aln:1958-1975`) and `xa-be-leaf-ub-verify-blks` (`src/xa_obj_coff.aln:1379-1404`) both require:

- **Uniform return type:** `"i64"` for C `i64`, `int`, `u64`, `i32`, `u32`, `bool`, and `void`; `"f64"` for C `f64`.
  - `void` returns `(imm-i 0)`; `xa-be-leaf-ub-verify-blks` is extended to accept an `imm-i` `ret` operand for the `"i64"` return type.
  - Today `xa-be-leaf-unbox-air` chooses only `"f64"` or `"val"` (`src/xa_obj_coff.aln:1492-1494`); the `"val"` arm disappears for unified clones.
- **Failable conversions:** every conversion is a short `PRE_OPS` sequence. A conversion whose range is not statically proven inserts a range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block. Step 3e keeps it only in `PRE` (`touched-effect == false`); post-effect, the export is disqualified (Step 3f).
- **No MIR conversion:** both MIR cloners run with `ret-conv = nil` (Section 3.1 Step 4), so the frame teardown `[add rsp, N;] pop <cs>; pop rbp` / `mov sp, x29; ldp x29, x30, [sp], #16` is IMMEDIATELY followed by `ret`/`jmp`/`b`. The MIR verifier rejects any instruction between them, which keeps Win64 epilogues in canonical SEH form.
- **Exact conversions,** by C return type and the sort and provenance of the `fn-pre` `ret` operand `v`. For `val-fx`, checks are on the decoded number `d = S >>_s 3`, equivalently on the scaled tagged bounds given in parentheses (Sol R1-4, Neon R3-3):
  - **`-> i64` / `-> int`:**
    - `val-fx`: `(l.sar (l.val.bits v) 3)` (always inside `[-2^60, 2^60 - 1]`).
    - `i64-raw`, `rp = signed` (collapsed `ffi-read-i64` with no narrow `-> i64` guard): the raw word.
    - `i64-raw`, `rp = unsigned`: the raw word iff `uhi <= 2^63 - 1` (or bridged `lo >= 0 && hi <= 2^63 - 1`); else a `PRE` check `(l.ult w (imm-i 2^63))` bails to the slow path, whose `rt_err_i64raw_ovf` (`src/xa_air_rt_core.aln:67,465-467`) traps; post-effect it disqualifies. NEVER silently wrap `[2^63, 2^64 - 1]` to negative.
  - **`-> u64`:**
    - `i64-raw`, `rp = unsigned` (collapsed `rt_w1d_u64_to_val` or `rt_ffi_read_u64_be`): the raw word; every word is legal.
    - `i64-raw`, `rp = signed`: legal iff `lo >= 0` (else `PRE` bail -> `FFI: integer out of range\n`, or disqualify post-effect).
    - `val-fx`: legal iff `d >= 0` (tagged `lo >= 0`); `(l.sar (l.val.bits v) 3)`.
  - **`-> i32`:** `val-fx` legal iff `d` in `[-2^31, 2^31 - 1]` (tagged word in `[-2^34, 2^34 - 8]`), converted by `(l.sar (l.val.bits v) 3)`, which is already sign-extended.
    - `i64-raw` needs `S` in `[-2^31, 2^31 - 1]` (`rp = signed`) or `uhi <= 2^31 - 1` (`rp = unsigned`). Otherwise `PRE` bail -> `FFI: integer out of range\n`, or disqualify post-effect.
  - **`-> u32`:** `val-fx` legal iff `d` in `[0, 2^32 - 1]` (tagged word in `[0, 2^35 - 8]`), converted by `(l.sar (l.val.bits v) 3)`, which is already zero-extended. `i64-raw` needs `S` in `[0, 2^32 - 1]` (`rp = signed`) or `uhi <= 2^32 - 1` (`rp = unsigned`). Otherwise `PRE` bail or disqualify post-effect.
  - **`-> bool`:** the conversion of `fn-pre`'s `val` is `(l.zext i64 (l.ne (l.val.bits v) 7))`, matching the slow path's `!= 7` test. For `val-bool` `vb` this IS `vb`; for `val-fx` it folds to `(imm-i 1)` (a `Z` word is never `7`); any other sort declines.
  - **`-> void`:** `(imm-i 0)`; the original operand becomes dead (any failable conversion it needed must already be proven or in `PRE`).
  - **`-> f64`:** `f64-raw` returned directly: a `raw-f64` parameter (R11), the payload of an R5f box, or a promoted `f64` `l.select` or block parameter (R5f). Integer-to-`f64` return widening declines in Wave 4A-1.
- A return value produced by `rt_w1d_u64_to_val` (`src/xa_air_rt_w1_data.aln:649-653`) MUST NOT be unboxed past an intervening narrow `-> i64` fixnum return guard (which traps `rt_d_msg_i64ovf` on `>= 2^60`).
- **Worked examples (every exit):**
  - `u64_hash_16` at `-O2` (v5 spike `hash.O2.airl`), after splicing:
    - wrapper `els_6` `(ret v16)` with `v16 = (h.const (i 0))`: `(imm-i 0)`;
    - `_li0_thn_0` `(ret acc)` with `acc = (h.const (i 7))` (word `56`): `(l.sar (l.val.bits acc) 3)`, folded to `(imm-i 7)`;
    - `_li0_thn_0_u0` and `_li0_thn_0_u0_lf0` `(ret (call.rt rt_w1d_u64_to_val l_0))`: raw `l_0` / `l_0_lc1` (`rp = unsigned`);
    - all four `ret`s return AIR `i64`. The default-level dump has the first three exits with the same conversions.
  - `bool identity(bool)`: `fn-pre`'s `(ret v)` on the `raw-bool` parameter becomes `(ret vb)`, the canonical form of `(l.zext i64 (l.ne (l.val.bits v) 7))`.
  - Mixed-sort `-> i64` `(if (> p 0) (ffi-read-i64 p 0) -1)` with Alien `-> int`: one `ret` returns the collapsed signed word (its tautological `-> int` return guard folded per Step 3c), the other `(imm-i -1)`; both are `i64`.

#### Translation Validator `xa-be-leaf-ub-verify-fn (fn-pre, lfn-unpriv)` (Neon R3-2)
`lfn-unpriv` alone cannot distinguish a collapsed `rt_ffi_read_i64` from `rt_ffi_read_u64_be` or a forbidden `rt_ffi_read_i64_fx` (all become a plain `l.load`/`l.loadx`, plus `l.bswap` for `_be`).
Step 3d also deletes the `rt_w1d_u64_to_val` that is `u64_hash_16`'s only unsigned provenance. The validator therefore checks `lfn-unpriv` against `fn-pre`.

It is an **ordered two-sided rewrite replay** from `fn-pre` to `lfn-unpriv` (Sol R4-2, Sol R5-1), not a match of surviving instructions:

- **Inputs:** `fn-pre` (Section 3.1 Step 2, unmodified, already verified unprivileged), `lfn-unpriv` (Section 3.1 Step 4, before any backend attribute), the C parameter list, the C return type, and an UNTRUSTED ordered rewrite script from the unboxer (one `(round, rule,
  location)` entry per applied step). It derives the uniform return type itself.
- **Replay state:** a working copy `ref := fn-pre`. Each script step is re-proved against the CURRENT `ref` (its CFG, dominators, and a Section 3.3 post-fixpoint recomputed on `ref` round by round, as in Step 3e) and only then applied to `ref`.
  - An intermediate `ref` need not be AIR-well-typed (an R3 or R11 transaction retypes a value and its uses together); the validator tracks the Section 3.4 sorts on `ref` at every step and verifies AIR typing only on the final `ref`.
- **Exact final equality with `lfn-unpriv` (Sol R5-1, Opus R5-2):** after the last step, `ref` must equal `lfn-unpriv` EXACTLY in name, parameters, return types, function attributes, `used-eff`, caps, and every block: labels, block parameters, instruction sequences in the same
  order, operands, instruction attributes (except R9), and terminators.
  - The ONLY function-header deltas from `fn-pre` are produced inside the replay, each by its own derivation: parameter and entry-block parameter types by R11; the return type by R6 once every reachable `ret` is converted (Step 3d); and `used-eff`, which the validator recomputes
    from the final `ref` body and checks as in Section 5.1 step 2.
  - Caps stay verbatim. `"no-tc"` and `"noguard"` are NOT a replay delta: `lfn-unpriv` must carry neither, and Step 4 attaches exactly those two to form `lfn` only after this equality holds.
  - A missing, extra, or reordered step therefore rejects; the script only chooses the order of proofs and is never trusted.
- **(a) Prove before prune:** a fold (R1, R2) and every edge or block it removes are proved on the current `ref` BEFORE the removal: the `b1` is constant in the post-fixpoint of that `ref`, and each removed block is unreachable in `ref` after the fold. No fact that holds only after a deletion is ever used to justify that deletion.
  - A provenance fold (the two type-guard exemptions below, and the `raw-f64` R11 and R5f tag and header checks) is proved instead by its exact shape in the current `ref` and the provenance of the checked value, under the same rule.
- **(b) Complete, ordered accounting of effects and exits:** the effect trace of a block is the in-order list of its instructions that allocate, read or write memory or the TC, call, trap, divide, or execute an FP op, followed by its terminator (Sol R5-1, Neon R6-2, Opus R6-1).
  - The traced opcodes are `l.alloc`, `l.load*`, `l.store*`, `l.memcpy`, `l.tc.load`, `call.rt`, `l.sdiv`/`l.srem`/`l.udiv`/`l.urem`, and every FP op.
  - Every rule has a fixed footprint. NO rule moves an instruction to another block or changes the relative order of the instructions it keeps:
    - R1, R6, R7, R7b, R9, and R10 delete or insert only pure instructions; R2 and R2z delete exactly the one `l.tc.load` whose only use is the folded sandbox compare.
    - R3, R3w, R4, R5, R5u, and the `raw-u64-mod` R11 transaction delete exactly their matched `call.rt` (R3, R3w, R4, and R11 with their whole cold block(s); R5u replaces one `rt_w1d_u64_to_val` in place with `(l.shl x 3)` + `l.fix.word`); R3's deleted reread is unobservable
      under the stable-storage precondition of Section 3.3 and its nontrapping-read proof, and R3w preserves the single inline 8-byte store at the exact same program point.
    - The `raw-f64` R11 transaction (or joint batch, R11 below) deletes, at each matched site of a parameter `v`, exactly the instructions of one of the two lowered shapes below, each re-checked in its `fn-pre` form (Neon R6-2, Opus R7-1):
      - **Typed entry guard `h.check (kind f64)`:** every typed `(a f64)` parameter gets `(h.check (imm-kind "f64") a)` from `xa-air-l-emit-param-guards-loop` (`src/xa_air_lower_expr.aln:2077-2091`, run when the entry block is built, `:2221`) (Opus R8-1).
        The self-tail-call re-guard `xa-air-l-apply-pguards-loop` (`src/xa_air_lower.aln:2368-2371`) emits the same form, and h2l aliases the `h.check` result to its operand (`src/xa_air_lower_h2l.aln:2452-2453`).
        `xa-air-h2l-inst-h` lowers it (`src/xa_air_lower_h2l_ops.aln:2062-2083`) through the `'subtags` arm of `xa-air-h2l-emit-is` (`src/xa_air_lower_h2l.aln:1073-1091`), NOT through `xa-air-h2l-unbox-f64-chk`. The footprint is:
        - the pure tag check `(l.eq (l.and (l.val.bits v) (imm-i 7)) (imm-i 5))` and its branch `(br is_t5 hblk () jblk (is_t5))`, folded to the true edge;
        - in `hblk`, the pure refinement `rf = (h.refine v (fact (tag 5)))` (`xa-air-h2l-refine-tag5`, `src/xa_air_lower_h2l.aln:993-998`), the header load THROUGH it, `(l.load (type i64) rf (imm-i -5))`, and the pure subtag check `(l.eq (l.and h (imm-i 248)) (imm-i 216))`, passed by `(jump jblk (c))` (`:1002-1008`);
        - the join `jblk ((cvar b1))`, whose parameter is then the constant `true` (Section 3.3 (b)) and is pruned by R10, and the guard's `(br cvar oblk tblk)`, folded by R1 so that its cold `(trap (sym type))` block `tblk` (`src/xa_air_lower_h2l_ops.aln:2075,2081-2082`) is removed under (a);
        - at `-O2`, where jump threading has removed `jblk`, the same two checks branch straight into Step 3b's private copies of the shared `(trap (sym type))`, and each false-edge copy is removed under (a) (observed for p7's `f64-add` at `-O2`: `(h.refine a (fact (tag 5)))`, then `(l.load (type i64) l_3 (i -5))`, Opus R7-1);
        - the known-`f64` payload loads `(l.load (type f64) v (imm-i 3))` that follow the guard (`src/xa_air_lower_h2l_ops.aln:1703-1704`), every use of each replaced by the raw `f64` parameter.
      - **Untyped checked unbox** (`xa-air-h2l-unbox-f64-chk`, `src/xa_air_lower_h2l_ops.aln:1699-1722`): the same tag check, the header load `(l.load (type i64) v (imm-i -5))` directly on `v`, and its subtag check, each branch folded to the true edge; and the payload load `(l.load (type f64) v (imm-i 3))`.
        - Every use of the payload is replaced by the raw `f64` parameter (`xa-be-leaf-ub-rw-insts`, `src/xa_obj_coff.aln:1139-1166`). Each check's false edge enters a private copy of a cold `rt_b_f64_*` fallback (`xa-air-h2l-emit-f64-bin`, `src/xa_air_lower_h2l_ops.aln:1816-1824`), removed under (a).
      - These are exactly the arms today's unboxer accepts (`xa-be-leaf-ub-scan-inst`, `src/xa_obj_coff.aln:883-941`): its `h.refine` alias (`:894-899`) and its header and payload loads on `v` or on any such alias (`:910-919`).
      - The `h.refine` alias is pure and has no use outside the footprint, so it is deleted with its header load; an alias with any other use leaves the closure non-empty, and the transaction rejects.
      - Each fold is proved by provenance, never by an interval: the slow trampoline boxes every C `f64` argument through `rt_ffi_box_f64` (`src/xa_air_rt_pal_ffi.aln:100-102`) into `rt_f64_box` (`src/xa_air_rt_core_str.aln:989-1009`).
        That is a tag-`5` object whose header `4312` satisfies `4312 & 248 == 216` and whose payload sits at `[v + 3]`. Each false edge's block is then removed under (a).
    - R5f deletes exactly one matched fresh box, either the triple `l.alloc (i 16) (i 4312)`, `l.store (type f64) p (i 8) r`, and the pure `l.tag p (i 5)`, or one `call.rt (sym rt_f64_box) r`, together with that box's own unbox reads (the `raw-f64` check and payload shapes above, on the box).
      It never deletes, moves, or reorders an FP instruction: the instructions computing `r` stay where they are.
    - R8 replaces a cold block's whole body (dead boxing plus its terminal `call.rt`/`trap`) by `(trap "leaf_bail")`, whose bailout re-runs the whole call on `xa_lf_slow_<c-sym>` from unchanged inputs (Theorem 2).
    - The two type-guard exemptions (the R11 entry `int` guard and the R3 `-> int` return guard) each remove exactly one cold `(trap (sym type))` block.
      - Each is proved unreachable in the reference by the exact guard shape and the tag-`0`/tag-`6` provenance of the guarded value, never by an interval.
    - Likewise the `raw-f64` R11 and R5f tag and header folds remove exactly the false-edge blocks of their checks: the cold `(trap (sym type))` copies (or the unthreaded `tblk`) of a typed `h.check (kind f64)`, and the cold `rt_b_f64_*` copies of an untyped unbox.
      A use of any old `val` inside such a block disappears with it, and every other use must be in the rule's closure.
  - For every block that survives, the `fn-pre` instructions map monotonically (same relative order) onto the `lfn-unpriv` instructions. Each `fn-pre` effect either keeps its position in the effect order or is deleted by exactly one footprint above; each `lfn-unpriv` instruction is either mapped or an R6/R7 insertion.
  - Every reachable `ret` and `trap` exit of `fn-pre` appears in `lfn-unpriv` in the same block, as itself (after its R6 conversion) or as an R8 bailout, unless (a) or a type-guard exemption above proved its block unreachable.
  - A deleted, duplicated, or reordered reachable effect (for example two aliasing stores swapped, or a dropped store) has no footprint and rejects.
- **Enumerated rewrites** (instruction attributes may change only by a stripped `u32` or an added `nz`), each re-proved by the validator's own Section 3.3 analysis:
  - (R0) the Step 3b split of a shared cold block into one private copy per incoming edge (each copy repeats the original body exactly), and the fresh cold bail block of an R6 range check.
  - (R1) a branch folded to `jump` on a `b1` the validator proves constant; (R2) the Invariant I1 sandbox fold on `(br (l.eq|l.ne (l.tc.load i64 sandbox) 2) ...)`, INCLUDING deletion of the then-dead `l.tc.load` inside its surviving block (Step 3a, Opus R4-2).
  - (R2z, Wave 4A-1b B0) Invariant I1 sandbox fold on the loop-versioning zext form `z = (l.zext (type i64) (l.eq|l.ne (l.tc.load (type i64) (sym sandbox)) (imm-i 2)))` where the compare has single use `z`: substitutes `z` with `(imm-i 0)` (`l.eq`) or `(imm-i 1)` (`l.ne`),
    deletes `z` and the compare, and deletes the `l.tc.load` once dead. Sound by Invariant I1 (`TC[320] != 2` inside every leaf).
  - (R3) wide-read collapse, an atomic transaction verified on the exact address and value flow of `fn-pre`, never on the cold symbol alone (`src/xa_air_lower_plan.aln:544-556,580-598`):
    - Load: `(l.load (type i64) ptr (imm-i d))` or `(l.loadx (type i64) ptr off (imm-i 1) (imm-i 0))`, width exactly `i64`, with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`.
    - Address: `wp` is `vb-m`-congruent to the cold call's first argument `pv`, and the offset is `(l.sar wo 3)` with `wo` congruent to its second argument `offv`, or the displacement `d` equals `n` for `offv = (h.const (imm-i n))` (`-O2` folds a constant offset, v5 spike `wide.O2.airl:8954-8956`).
    - **Nontrapping-read proof (Sol R4-2, Opus R5-2):** at the load, in the current `ref`, each fact below holds by the post-fixpoint of `ref` or by the true edge of a surviving dominating guard of exactly that predicate on a `vb-m`-congruent word (`xa-air-l-emit-ffi-addr-guard`, `src/xa_air_lower_plan.aln:418-454`):
      - (N0) Invariant I1, so the routine's `(tc-load sandbox) == 2` capability exit is never taken;
      - (N1) the base and offset are tag-`0` words: `Z(wp)` and `Z(wo)` (for a constant offset, `wo = 8n` with in-range `n`);
      - (N2) the base is positive: `S(wp)` has `lo >= 8` (`(l.gt wp 0)`), which rules out a negative fixnum base such as `-2^60 + A`;
      - (N3) the 64-bit `sum = wp + wo` is positive: exact `S(sum)` inside `[8, 2^63 - 8]`, or a dominating `(l.gt sum 0)` true edge. With `wp > 0`, a 64-bit `sum > 0` implies the exact sum did not wrap (a wrap past `2^63 - 1` yields a negative word).
    - Under (N0)-(N3) the effective address `(wp >> 3) + (wo >> 3) = sum >> 3` is exact, nonzero, and nonwrapping, and it is exactly the address the cold routine's direct path rereads after its own tag, base, sum, and no-wrap tests (`src/xa_air_rt_pal_ffi.aln:574-593,2764-2779`).
      - So the matched cold `rt_ffi_read_i64` / `rt_ffi_read_u64_be` cannot reach its trapping `rt_ffi_val_to_u64` path (`src/xa_air_rt_pal_ffi.aln:43-65`, traps at `:50,53,58`; Opus R6-4) or `rt_ffi_ptr_add_raw` path (`:282-299`) before rereading. Its only results are a fixnum or a W1 BigInt (Step 3c), whose low 64 bits are the word `w`.
      - Stable bytes alone are never a substitute for (N0)-(N3); a missing fact rejects.
    - Endian: exactly one `l.bswap` of the loaded word for `rt_ffi_read_u64_be`, and none for `rt_ffi_read_i64`; the word `w` is the `l.bswap` result or the load result respectively.
    - Fits: `(l.eq (l.sar h 3) w)` with `h = (l.shl w (imm-i 3))` in the load block for `rt_ffi_read_i64`, `(l.ult w (imm-i 2^60))` for `rt_ffi_read_u64_be` (`src/xa_air_lower_plan.aln:544-556,580-598`).
    - **Exact, pure, single-entry `ffok_` arm (Sol R4-2, Round 6):** the `fits` branch is removed ONLY when its true edge enters a block `ffok_` such that ALL of the following hold in the current `ref`:
      - `ffok_` has no block parameters, and its ONLY incoming CFG reference is that true edge (the validator enumerates every predecessor reference as in R10; a second edge from anywhere rejects);
      - its body is EXACTLY `(= x (l.fix.word h))` for `rt_ffi_read_i64`, or EXACTLY `(= h' (l.shl w (imm-i 3)))` then `(= x (l.fix.word h'))` for `rt_ffi_read_u64_be` (the two lowered shapes; the `tag0` attribute on `l.fix.word` is never trusted), and its terminator is EXACTLY `(jump J x)` to the join;
      - so it holds ZERO stores, loads, calls, traps, divisions, FP ops, allocations, or other instructions. Any other `ffok_` (for example one with a conditional or unconditional store to disjoint foreign storage) keeps its `fits` predicate, and the transaction rejects.
      - Removing the branch then deletes only pure instructions on the fits-true path, and no effect ever changes the predicate under which it executes.
    - Its false edge enters the split cold copy, whose ONLY incoming CFG reference is that false edge (Step 3b gives each edge a private copy).
      Its ONLY instructions are `(call.rt (sym rt_ffi_read_i64) pv offv)` (`rp = signed`, `S` view) or `(call.rt (sym rt_ffi_read_u64_be) pv offv)` (`rp = unsigned`, `U` view) and `jump` to the join with that result.
    - The join has exactly those two predecessors (Section 3.1 phase ordering). Its parameter is replaced by `w`, and in the same transaction every use of that parameter is consumed, by one of:
      - an export `ret` (converted later by R6), or a pass-through block parameter retyped to `i64` on every incoming edge;
      - the exact `-> int` return-guard exemption of Step 3c, rewritten to `jump ok` after re-checking its shape in `fn-pre` (Neon R4-2);
      - an R4 diamond applied in the same transaction. Any other use rejects.
    - Any other symbol (`rt_ffi_read_i64_fx` in particular), width, offset, base, endian sequence, or fits test rejects.
  - (R3w, Wave 4A-1b B0) wide-write collapse for `rt_ffi_write_i64` and `rt_ffi_write_u64_be` (`src/xa_be_leaf_rw3.aln`):
    - **Footprint:** at join `J` (0 block params, or 1 unused param) fed by exactly one non-cold store block `sb` and 1 (`rt_ffi_write_i64`) or 2 (`rt_ffi_write_u64_be`) single-entry `("cold")` blocks. Each cold block holds only `(call.rt (sym
      rt_ffi_write_i64|rt_ffi_write_u64_be) pv ov val_v)` (plus an optional single-use cold-sunk in-range fixnum `h.const` for `ov`) and `(jump J ...)`.
    - `ffo` branches `(br (l.eq (l.and (l.val.bits val_v) 7) 0) ...)` with checked polarity: directly to `sb` (and cold copy `c0`) for `rt_ffi_write_i64`, or to a single-entry sign check `ffv: (br (l.ge (l.val.bits val_v) 0) sb c1)` (and cold copy `c0`) for `rt_ffi_write_u64_be`.
    - `sb` has exactly ONE effect instruction, an `i64` `l.store` or `l.storex` through `(l.i64.to.ptr (l.shr wp 3))` (`cap ffi`), with all other instructions pure; its address satisfies the identical (N0)-(N3) nontrapping proof (`xa-be-leaf-rw-addr-safe-p`) against every cold
      call's `(pv, ov)` (constant offset equal to displacement `d`), and its stored value is decoded by `(l.sar (l.val.bits val_v) 3)` (`rt_ffi_write_i64`) or `(l.bswap (l.shr (l.val.bits val_v) 3))` (`rt_ffi_write_u64_be`).
    - `val_v` is produced by `(= val_v (call.rt (sym rt_w1d_u64_to_val|rt_w1d_i64_to_val) raw_w))` (`raw_w` of type `i64`), and at `ffo` the value domain matches the write builtin's non-trapping domain:
      - `rt_ffi_write_i64`: any `rt_w1d_i64_to_val` (all signed `i64` words accepted), or `rt_w1d_u64_to_val` strictly when `uhi(raw_w) <= 2^63 - 1`;
      - `rt_ffi_write_u64_be`: any `rt_w1d_u64_to_val` (all unsigned `u64` words accepted), or `rt_w1d_i64_to_val` strictly when `lo(raw_w) >= 0`.
    - **Rewrite & effect accounting:** feeds `raw_w` directly into `sb`'s store (or its single `l.bswap` for `_be`), folds `ffo` to `(jump sb)`, prunes the cold block(s) (and `ffv`), sweeps the dead decode/tag checks, and deletes `val_v`'s `call.rt` box if now dead (logged in the effect trace as `R3w`).
    - **Soundness:** under (N0)-(N3) and the value domain proof, both arms write the exact same 8 bytes to the exact same non-null, non-wrapping address at the same program point with zero traps; the deleted box is dead and outside the Section 2 allocator-resource scope. Any later cold path remains post-effect and fails Step 3f.
  - (R4) full-diamond `rt_w1d_val_to_low_u64` collapse (`src/xa_comp_word.aln:2328-2361`; Sol R4-2, Opus R5-2). It matches BOTH arms and ALL join predecessors exactly:
    - Head: `(br (l.eq (l.and W (imm-i 7)) (imm-i 0)) F C)`, where `W` is `vb-m`-congruent to `(l.val.bits v)`; the TRUE edge enters `F` (branch polarity checked). The tag computation may be shared with an exempt entry guard (`-O2` CSE in `u64_mix`, `small.O2.airl:9071-9101`).
    - Fast arm `F`: exactly `(= x (l.sar W' (imm-i 3)))` with `W'` congruent to `W`, then `(jump J x)`. An `l.shr` (or any other) decode rejects: it differs from `sar 3` on a negative fixnum.
    - Cold arm `C`: a `("cold")` block holding exactly `(= y (call.rt (sym rt_w1d_val_to_low_u64) v))`, then `(jump J y)`.
    - **Single-entry arms (Sol R4-2, Round 6):** `F` and `C` have no block parameters, and each has EXACTLY ONE incoming CFG reference: `F` the head's true edge, `C` the head's false edge.
      - The validator enumerates every predecessor reference of `F` and `C` (every `jump`, both `br` targets, every `switch` target, as in R10), because AIR verification types terminators and builds the CFG but never makes a rewrite region single-entry (`src/xa_air_verify.aln:2395-2433,2799-2811`).
      - A side entrance into either arm from any other block rejects, so deleting both arms can never drop a path that bypasses the head.
    - Join `J`: exactly one block parameter and exactly the two predecessors `F` and `C`; ZERO extra predecessors.
    - `v` is an R11 parameter, a pass-through block parameter carrying one on every incoming edge, or an R3-collapsed wide-read word (Step 3c; Neon R4-2, Opus R4-2). `J`'s parameter is replaced by the raw word, `F` and `C` are deleted, and the head becomes `(jump J)`.
    - Sound for all three, because the routine returns the exact two's-complement word `x mod 2^64` of a fixnum or BigInt (`src/xa_air_rt_w1_data.aln:694-708`), which is the raw word itself.
  - (R5) return-boxing collapse: `(call.rt (sym rt_w1d_u64_to_val) r)` (`src/xa_air_rt_w1_data.aln:649-653`) whose only use is a `ret` of a C `-> u64` export (`rp = unsigned`, checked on `U`).
  - (R5u, Wave 4A-1b B0) interval-proved fixnum lowering of `(= (d val) (call.rt (sym rt_w1d_u64_to_val) x))` (`x` of type `i64`): strictly when the validator's Section 3.3 post-fixpoint proves `uhi(x) <= 2^60 - 1` at `d`'s block, replaces the `call.rt` in place with `(= (d_fx
    i64) (l.shl x (imm-i 3)))` followed by `(= (d val) (l.fix.word d_fx))` and logs deletion of `call.rt` in the effect trace.
    - **Soundness:** `rt_w1d_u64_to_val` (`src/xa_air_rt_w1_data.aln:649-655`) checks `(u >> 60) == 0` (equivalently `u <= 2^60 - 1`) and returns `(l.fix.word (l.shl u 3))` without allocating on that exact domain. `2^60` does not match; `rt_w1d_i64_to_val` is never admitted by R5u.
  - (R5f) **non-escaping `f64` box elimination with `f64` `l.select` and block-parameter promotion (Sol R5-1, Neon R6-2, Opus R6-1):** one atomic transaction, re-proved on `fn-pre`.
    - It matches today's unboxer: the `xa-be-leaf-ub-scan-inst` alloc, store, tag, `rt_f64_box`, and select arms (`src/xa_obj_coff.aln:937-966`), block parameters (`xa-be-leaf-ub-bparams`, `:1063-1074`), and the `ret` rewrite (`:1111-1127`).
    - **Box shapes,** the two that `-> f64` lowering emits (`xa-air-h2l-box-f64-to`, `src/xa_air_lower_h2l_ops.aln:1724-1741`; `xa-air-h2l-emit-f64-bin`, `:1816-1824`):
      - inline, in ONE block and in this order: `(= p (l.alloc (imm-i 16) (imm-i 4312)))`, `(l.store (type f64) p (imm-i 8) r)`, `(= b (l.tag p (imm-i 5)))`, where `r` is `f64-raw` and `p` has EXACTLY those two uses (fresh and non-escaping: `p` reaches no other instruction, edge, or `ret`);
      - or `(= b (call.rt (sym rt_f64_box) r))`, with `r` `f64-raw`.
    - **Use closure of `b`:** every use of `b` (and, transitively, of every value promoted below) is one of:
      - the operand of a `ret` of an export whose C return is `f64`, rewritten to `(ret r)`;
      - a value operand of `(l.select c b b2)` or `(l.select c b2 b)` whose other value operand `b2` is also admitted (another R5f box, a `raw-f64` R11 parameter, or a promoted value), rewritten to an `f64` `l.select`;
      - an edge argument to a block parameter that receives an admitted value on EVERY reachable incoming reference (R10's enumeration), which is promoted to an `f64` block parameter;
      - an `f64` unbox read of `b`: the payload load `(l.load (type f64) b (imm-i 3))` (replaced by `r`), and the tag check, `h.refine` alias, header load (on `b` or through the alias), and subtag check of either `raw-f64` shape of (b), folded true because the box was just written with tag `5` and header `4312`.
    - Any other use (a store of `b`, a `call.rt` argument, an `l.eq` against another `val`, an `l.val.bits` that feeds anything but the tag check, a narrower return) rejects the WHOLE transaction, so nothing is half-applied.
      The p7 controls `e_s9`, `e_s8`, `e_s8_mix`, `e_s3`, and `e_s3_nil` (`tests/multi_target/p7_leaf_export_parity_test.aln:84-88,97-99`) therefore keep declining.
    - **Footprint:** exactly the box (`l.alloc` + `l.store` + `l.tag`, or the `call.rt`) and its matched unbox reads; every FP instruction that computes `r` or any other value stays in place and in order.
    - **Soundness:** the box is fresh and no instruction other than its matched reads observes it, and those reads return exactly `r` (`rt_f64_unbox` reads the payload of a tag-`5`, header-`216` object, `src/xa_air_rt_w1_num.aln:848-857`).
      - The slow path returns a C `f64` through `rt_ffi_val_to_f64` (`src/xa_air_rt_pal_ffi.aln:84-86`), that same unbox, so the raw `r` is the C result bit for bit.
      - Its only other effect is allocator resource use (or a collection), which is outside the Section 2 equivalence scope exactly like R5's BigInt box.
  - (R6) the per-`ret` conversion sequence of the return matrix, including any `PRE` range check; once every reachable `ret` is converted, the function return type becomes the uniform type. (R7) single-select `val-bool` canonicalization.
  - (R7b, Wave 4A-1b B0) closed `val-bool` network promotion (`src/xa_be_leaf_rw3.aln`): grows the candidate set `C` of `val` `l.select` instructions (both value operands in `C`, existing `vb`, or `h.const t`/`nil`) and non-entry `val` block parameters with `>= 1` use whose every
    incoming edge passes a `val-bool` operand, then prunes `C` to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers (edges into `C`, selects in `C`, `ret` of a `-> bool`/`-> void` export, or `(l.val.bits v)` used solely in
    `(l.eq|l.ne w 7)` or `(l.eq|l.ne w w2)` against another member of `C` or `h.const t`/`nil`). Atomically rewrites `t`/`nil` edge/select operands to `1`/`0`, retypes every member of `C` to `i64`, rewrites every truthiness/bool-eq comparison to canonical `{0, 1}`, deletes the
    dead `l.val.bits`, and verifies the old `val` closure is empty. Sound because `{nil -> 0, t -> 1}` is injective and preserves both truthiness (`!= 7` <-> `!= 0`) and boolean equality (`==`/`!=`) without loading `rt_val_t`.
  - (R8) a cold/trap block rewritten to `(trap "leaf_bail")` at `touched-effect == false`; (R9) a `u32` strip, or an `nz` attach with a re-derived witness (below).
  - (R10) deletion of a pure dead instruction, and pruning of an unused block parameter together with the matching argument of EVERY incoming CFG reference (Neon R4-3, Sol R5-1):
    - every `jump` argument list, BOTH target argument lists of every conditional `br` (which carry block arguments, `hash.O2.airl:9000-9004`), and every `switch` target; the validator enumerates all predecessor references, never only `jump` syntax.
    - Example: the dead `h.const nil` write result feeding `ffjn_28`/`ffjn_11` (`pkt.O2.airl:9045-9051`, `small.O2.airl:9059-9066`).
    - R10 never deletes an allocation, load, store, `l.memcpy`, `call.rt`, division, or trap; such an instruction disappears only with a block proved unreachable under (a), or by the R2/R3/R4/R5/R5f/R8/R11 footprints above.
  - (R11) **atomic parameter-carrier rewrite (Sol R5-1, Opus R5-2):** one verified transaction that moves a boxed `val` parameter of `fn-pre` (today every `fn-pre` parameter is `val`, `src/xa_obj_coff.aln:1466-1470`) onto its tag's raw carrier. It simultaneously:
    - changes the function parameter type and the entry-block parameter type from `val` to the carrier type, and sets the parameter's entry seed from its tag (Section 3.3);
    - retypes every pass-through block parameter that carries the parameter on EVERY incoming CFG reference (R10's enumeration), together with all those edge arguments;
    - folds the proven-redundant entry `int` guard (the exact exemption shape of the admission rule) to `jump ok`, removing its cold `(trap (sym type))` block;
    - collapses every R4 diamond on the parameter or on such a pass-through parameter.
    - After the transaction, the use closure must be empty: no `l.val.bits`, `call.rt`, compare, store, or other use of the old `val` survives, or the whole transaction rejects (nothing is half-applied).
    - Carriers per tag:
      - `raw-u64-mod` -> `i64` (sort `i64-raw`): the closure is the exempt `int` guard, R4 diamonds, and pass-through parameters, as above.
      - `raw-bool` -> `i64` (sort `val-bool`): single-parameter R11b OR joint batch **R11bj (Wave 4A-1b B0)** over all pending `bool` parameters (`src/xa_be_leaf_rw2.aln`). R11bj computes the pass-through block-parameter closure `P` across all pending `bool` parameters together
        and admits both truthiness tests `(l.eq|l.ne (l.val.bits v) 7)` and cross-parameter boolean equality `(l.eq|l.ne (l.val.bits v1) (l.val.bits v2))` among members of `P` and `h.const t`/`nil`, atomically rewriting all comparisons to canonical `{0, 1}` and retyping `P` to
        `i64`, rejecting the whole batch if any other use survives.
      - `raw-f64` -> `f64` (sort `f64-raw`; seeds and parameter retyping as `xa-be-leaf-ub-seed` and `xa-be-leaf-ub-rw-params`, `src/xa_obj_coff.aln:860-870,1130-1136`): the closure is exactly the uses today's `xa-be-leaf-ub-scan-inst` removes (`src/xa_obj_coff.aln:883-973`), each re-checked in its `fn-pre` shape (Neon R6-2, Opus R6-1):
        - the typed `h.check (kind f64)` entry guard (tag check, `h.refine` alias, header load through it, subtag check, the constant-`b1` join or its threaded `-O2` form, and the cold `(trap (sym type))` false edges), the untyped checked unbox, or the known-`f64` payload load alone, with exactly the `raw-f64` footprint of (b);
        - a C `-> f64` `ret` of the parameter, rewritten to return the raw parameter;
        - a value operand of an `f64` `l.select`, or an edge argument to an `f64`-promoted block parameter, admitted and rewritten exactly as in R5f (one R11 transaction and the R5f transactions it shares a promoted value with are applied together).
        - **Joint batch (Opus R7-1c):** the `raw-f64` R11 transactions of any set `P` of `raw-f64` parameters of `fn-pre` may be applied as ONE transaction: the validator folds every check of every parameter in `P`, removes every false-edge block under (a), and only then requires EVERY parameter's use closure to be empty.
          - It is needed when checks share a cold fallback: untyped `(def f (a b) (f64+ a b))` exported `((a f64) (b f64)) -> f64` has four check edges into one `(call.rt (sym rt_b_f64_add) a b)`.
            After the Step 3b split every copy uses both `a` and `b`, so neither single-parameter transaction can empty its closure; the batch over `{a, b}` removes all four copies.
          - This matches today's unboxer, which folds all `f64` parameters in one pass (`src/xa_obj_coff.aln:983-1036`). A batch is all-or-nothing: one surviving use of any parameter in `P` rejects the whole batch, and the R5f transactions it shares a promoted value with join it.
        - Any other use (the p7 `e_s*` controls above) leaves the closure non-empty, so the whole transaction rejects.
      - `tagged-61-signed`, `tagged-60-unsigned`, `tagged-56-ptr`, `raw-i32`, and `raw-u32` keep a `val-fx` carrier (the entry check and `shl 3` packing run at MIR entry), so R11 is the identity on their type; their seeds still come from the tag, and their `int` guards fold by R1 through `Z`.
    - Example: `u64_mix` (`small.O2.airl:9068-9121`) replays by two R11 transactions on `a` and `b`, R5 and R6 on its `rt_w1d_u64_to_val` return, and R10 deletions to exactly `lfn-unpriv`'s raw `(a i64) (b i64) -> (i64)` signature.
- **Re-derived obligations on `lfn-unpriv`:** the closed sorts and return provenance, width-safe `S`/`U`/`Z` intervals with mod-64 shift normalization, rules (f) and (g), reducibility and the convergence bounds, `u32` absence, division witnesses, the uniform return type, and the `PRE` obligations of Section 3.5.
- Any instruction, block, edge, or effect that this replay does not explain rejects, and the export keeps its general trampoline.

#### Carry/Overflow Ops and Division `#DE` Proof (`u32` Stripped, `(attr nz t)` Witnessed)
- **Newly permitted AIR-L ops:** `l.umulh`, `l.mulh`, `l.add.c`, `l.sub.c`, `l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.sdiv`, `l.srem`, `l.udiv`, `l.urem` (destination `i64` only).
  - Any `l.add.ovf`/`l.sub.ovf`/`l.mul.ovf` overflow edge feeding a cold runtime fallback (`rt_add2`, `rt_sub2`, `rt_mul2`) must fold unreachable via Section 3.3 (c) or sit strictly in `PRE`; post-effect overflow edges disqualify the leaf.
- **`u32` stripping (Sol R1-7, Sol R5-4):**
  - Today both selectors take a 32-bit unsigned path when `(attr u32 t)` is present, and only for unsigned `i64` QUOTIENTS: their `u32-p` predicate excludes `l.urem` and every signed op (`xa-be-x64-emit-divrem`, `src/xa_be_x64_isel_a.aln:823-828`, `div-r32` at `:847`; `xa-be-a64-emit-divrem`, `src/xa_be_a64_isel_a.aln:887-892`).
  - `xa-be-leaf-unbox-air` nevertheless STRIPS every `"u32"` attribute from BOTH `l.udiv` and `l.urem` in leaf clones, so a stale attribute can never truncate a leaf division even if a future selector extends `u32-p` to remainders; every leaf division lowers at full 64-bit width.
  - The validator rejects any residual `"u32"` attribute on a leaf division op, and the MIR verifier rejects `div-r32` (238) and `udiv32` in leaf clones.
- **`(attr nz t)` witnesses:**
  - Neither `xa-air-h2l-emit-floored-divmod-body` (`src/xa_air_lower_h2l.aln:1301-1313`) nor `xa-word-u64-emit-udiv` (`src/xa_comp_word.aln:2415-2423`) attaches `(attr nz t)`; without it both selectors emit `call rt_div_zero` / `bl rt_div_zero`.
  - `xa-be-leaf-unbox-air` attaches `(attr nz t)` only with one of two witnesses:
    - (W1) the divisor is an immediate whose normalized 64-bit word (Section 3.3) is `u != 0` (so `(i 18446744073709551616)` is NOT a witness);
    - (W2) the division is dominated by the nonzero edge of a SURVIVING zero test on the divisor `d` itself (`u64-div`'s `(l.ne ob 0)`), or on a word `w` with `Z(w)` and `d = (l.sar w 3)` (`fx/`'s `(l.ne wb 0)`), where `w` may be any `vb-m`-congruent word of the same `val`.
  - A divisor proven nonzero only by intervals (its zero test folded away or never existed) gets no `nz`; the selector emits `call rt_div_zero`, and the MIR verifier declines the export. Every accepted division proof is therefore MIR-checkable; no Section 6.1 kernel or Test #9 arm needs an interval-only proof.
  - The validator NEVER trusts inherited `"nz"`. It re-derives the witness at full 64-bit width and passes the MIR verifier, per division, the witness kind and the expected copy-chain shape (no shift, or exactly one `sar 3`).
- **MIR allowlist and flags for multiply/divide:**
  - **x86-64 MIR:** `cqo` (52), `mul-r` (63), `imul-r` (64), `div-r` (65), `idiv-r` (66). `div-r32` (238) is forbidden in leaves.
  - Model implicit `rax`/`rdx` reads and writes in `xa-be-x64-leaf-reads-reg-p` (`src/xa_be_x64_leaf.aln:387`) and `xa-be-x64-leaf-pure-def-p` (`src/xa_obj_coff.aln:1665`).
  - For the existing flag-dead walk ONLY, extend `xa-be-x64-leaf-flags-def` (`src/xa_be_x64_leaf.aln:326`) and `xa-be-x64-leaf-flags-dead-p` (`:365`): `mul-r`/`imul-r` define `'("cf" "of")`; `cqo` touches no flags; `div-r`/`idiv-r` define none.
    - `xa-be-x64-leaf-flags-def` reports flags an op is GUARANTEED to define, which is the right notion for proving a dropped check's flags dead.
    - It returns `nil` for ops that may still change flags, e.g. `shl-rcl`, `shr-rcl`, and `sar-rcl` (57, 58, 67), which change `ZF` for a nonzero masked count (`src/xa_be_x64_leaf.aln:284-294,323-344`; `src/xa_ir_asm_enc.aln:286-291,616-620`).
    - It is therefore NEVER used to bind a witness branch to its compare; check (d) below uses the separate may-write classifier.
  - **AArch64 MIR:** `sdiv`, `udiv` (native `INT64_MIN / -1 -> INT64_MIN`; `umulh`/`smulh` are already whitelisted at `src/xa_be_a64_prog_b.aln:2141`), with ZERO `bl rt_div_zero` and zero `udiv32`.
- **Complete fail-closed may-write flag classifiers (Sol R1-7, Neon R5-1, Opus R5-1):** two new predicates, `xa-be-x64-leaf-flags-may-write-p` and `xa-be-a64-leaf-nzcv-may-write-p`, answer "may this instruction write OR leave undefined ANY flag?". Each is an explicit allowlist of non-writers; every other opcode answers `t`.
  - **x86-64 non-writers (the ONLY ops answering `nil`):** `mov-rr` (1), `mov-rm` (2), `mov-mr` (3), `mov-ri` (4), `lea-rm` (14), `mov-rrip` (16), `movzx-rm8` (38), `mov-mr8` (39), the indexed moves 40-45, `align16` (51), `cqo` (52), `mov-rr32` (56), `not-r` (62), `cmovcc` (76), `movq-xr`/`movq-rx` (79, 80),
    `movsd-xx` (94), `movsd-xm`/`movsd-mx` (95, 96), `movss-xm`/`movss-mx` (114, 115), `movsxd-rx32` (120), `mov-rm32`/`mov-mr32` (135, 136), `bswap32` (138), `setcc` (140), `movzx-rb` (141), `mov-mi64` (142), `movsx-rm16` (143), `mov-mr16` (144), `movsx-rr` (145), `lea-sib`
    (148), the numeric forms 187, 188, 196, 197, `bswap64` (207), and 245-248.
  - **x86-64 may-writers (answer `t`):** EVERY shift and rotate with ANY count form, immediate or `cl` (34-36, 57, 58, 67, 137, 183); every ALU, compare, and test op (10-13, 22-33, 61, 163); every multiply and divide (37, 63-66, 77, 238);
    `bsf`/`bsr`/`popcnt`/`tzcnt` (78, 139, 69, 189); `ucomisd` (91); every call and `syscall`; and ANY opcode not in the non-writer list, including unknown or future ones.
  - **AArch64 non-writers:** `nop`, `movz`, `movn`, `movk`, `mov-rr`, `neg-r`, `mvn-r`, `clz`, `rbit`, `rev`, `rev32`, `add-i`, `sub-i`, `add-i12`, `sub-i12`, `ror-i32`, `ubfm`, `sbfm`, EXACTLY the six logical-immediate forms `and-bm`, `orr-bm`, `eor-bm`, `and-bm0`, `orr-bm0`, `eor-bm0` (literal opcode names, never a suffix match),
    `add-r`, `sub-r`, `and-r`, `bic-r`, `orr-r`, `orn-r`, `eor-r` and their shifted forms,
    `lslv`, `lsrv`, `asrv`, `rorv`, `rorv32`, `csel`, `csinc`, `csinv`, `csneg`, `cset`, and the Section 3.3 load/store catalogue (operand forms as in `xa-be-a64-leaf-mins`, `src/xa_be_a64_prog_b.aln:2125-2167`).
  - **AArch64 may-writers:** `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*`, `ccmp-i`, `fcmp-d` (`src/xa_be_a64_prog_b.aln:2148-2156,2165`), every multiply and divide (`mul`, `madd`, `msub`, `smulh`, `umulh`, `sdiv`, `udiv`; counted conservatively), every call, and ANY op not in the non-writer list.
    - `tst-*` includes `tst-bm` and `tst-bm0`: they share the `-bm`/`-bm0` suffix with the non-writers but encode `ANDS` with the `S` bit set (`src/xa_be_a64.aln:695-702`), and the leaf allowlist already marks them as `NZCV` writers.
  - Overclassification only makes a clone decline; it never admits one. Labels are not classified: check (d) forbids them outright as CFG merges.
- **MIR reaching-definition and dominating-edge division check (Sol R1-7),** run on the FINAL stream with reaching definitions computed over the clone's MIR CFG (every label a join; ZERO reachable `call rt_div_zero` / `bl rt_div_zero`):
  - **Real post-peephole x86-64 MIR (Neon R5-1):** `xa-be-x64-leaf-compile-clone` compiles through `xa-be-x64-compile-fn-ra-sv-td-nhr` (`src/xa_obj_coff.aln:1716`, `src/xa_be_x64_api_b.aln:573`) into `xa-be-x64-emit-fn-body-sv-td` (`src/xa_be_x64_api.aln:1313`).
    - That body always runs `xa-be-x64-peephole-sv-ex` (`src/xa_be_x64_api.aln:1354`, `src/xa_be_x64_opts_b.aln:194-228`) and `xa-be-x64-drop-dead-blks` (`src/xa_be_x64_api.aln:1363`) before the MIR verifier sees the stream.
    - Copy propagation (`xa-be-x64-peep-subst-ins`, `src/xa_be_x64_peep.aln:254-273`) rewrites the selector's `cmp r11, -1` and `cmp rax, rdx` to `cmp r_div, -1` and `cmp r_num, rdx` (in the v5 spike's `div9.o`, `cmp $-1, %rsi` and `cmp %rdx, %rdi`). Checks (a)-(d) are therefore
      stated on reaching definitions, never on literal register names.
  - **(a) Divisor:** walk back from the divisor register `rd` at each `div-r`/`idiv-r`/`sdiv`/`udiv` through copy links only (`mov r, r'`, or a private-slot spill store and reload with no intervening store to that slot) and at most the one `sar 3` the witness names.
    - EVERY path must reach the same source definition `D`, or (W1) a constant materialization whose 64-bit value equals the validator's normalized AIR word `u`, with `u != 0` (Sol R1-7):
      - x86-64: one `mov rd, imm` whose encoded 64-bit value is `u`.
      - AArch64 (Neon R4-3): the exact `movz`/`movn` plus optional `movk` chain, or the single `orr rd, xzr, #bitmask`, that `xa-be-a64-emit-imm64-onto` selects (`src/xa_be_a64.aln:1141-1162`, staged by `xa-be-a64-emit-divrem` at `src/xa_be_a64_isel_a.aln:915-931`), evaluated to one 64-bit value with no other write to `rd` in between.
    - For W2, a zero witness (x86-64 `test r, r` / `cmp r, 0`, or a ZF-producing instruction admitted by (d); AArch64 `cbz`/`cbnz` or `cmp xN, #0; b.cond`) whose nonzero edge dominates the division must test a register whose copy chain also reaches `D`.
      - The MIR witness need not be the instruction lowered from the AIR witness: any qualifying test does. Example: `div_g`'s `body_0` test survives, while the peephole folds its redundant `els_1` test (Test #9).
      - An edge-copy stub on the nonzero edge (`.Lbte_`/`.Lbfe_`/`.Lbrf_` from `xa-be-x64-emit-cc-br`, `src/xa_be_x64_term.aln:704-767`, labels at `:734,746,757`) belongs to that edge: its label has the branch as its only predecessor, and its moves count as copy links in (a) (Opus R5-1).
    - Zero intervening clobbers: no instruction on any path from that test to the division writes a register or slot on either chain after the chain link that reads it.
    - The tested register is used at full 64-bit width (`test r64, r64` / `cmp r64, 0`; AArch64 `x` registers, never `w`), and the edge polarity is checked: the division lies on the edge taken when the register is nonzero.
  - **(b) Unsigned `div-r`:** `xor edx, edx` or `mov rdx, 0` dominates the `div-r` with zero intervening writes to `rdx`, and the dividend's `rax` chain reaches the validated AIR dividend.
  - **(c) Signed `idiv-r`:** `cqo` dominates `idiv-r` with ZERO intervening writes to `rax` or `rdx`, AND one of:
    - the selector's `INT64_MIN / -1` guard (`xa-be-x64-emit-divrem-signed`, `src/xa_be_x64_isel_c.aln:793-820`; emitted as `cmp r11, -1; jne ok; mov rdx, INT64_MIN; cmp rax, rdx; jne ok; ...; ok: cqo; idiv r11`, then renamed by the peephole) dominates `idiv-r`, in the operand-generic form of (d),
      and `ok` is entered only through the guard's two `jne` edges;
    - or the dividend's reaching definition is `mov rax, imm` whose normalized word is `s != INT64_MIN` (the selector's `no-min-ovf` arm, which already normalizes with `xa-air-opt-kb-wrap`, `src/xa_be_x64_isel_c.aln:795-798`);
    - or, for the constant dividend `0` only, the reaching definition of `rax` is `xor eax, eax` (`(163 0 0)`) or `xor rax, rax` (`(27 0 0)`): the peephole rewrites `mov rax, 0` to `xor eax, eax` when RFLAGS is dead (`src/xa_be_x64_opts_a.aln:1041-1042`), and `0 != INT64_MIN` (Neon R5-1).
  - **Operand binding (Sol R2-H1, Sol R3-H1, Neon R4-H1):** `rax` and the divisor register are bound to the AIR operand locations of the division's identity tag. For a location `rdx`, the binding exempts only this division's own `rdx` writes, by exact instruction index:
    the reaching `xor edx, edx` / `mov rdx, 0` of (b), or the `cqo` and the proved guard's `mov rdx, INT64_MIN` of (c). It refuses to bind `rdx` wherever `rdx` may still hold one of them (its shadow).
    So any other `rdx` write (whatever its shape) between the read and the division, or a read of `rdx` while it may still hold a clobber's output, fails:
    - The shadow of the `xor` and of the `cqo` is the label-free, branch-free straight-line run up to the division.
    - The shadow of the guard's `mov rdx, INT64_MIN` is the exact set of points that value reaches in the clone CFG (Neon R4-H1). The walk follows every successor of every instruction, both edges of each conditional branch included, since the guard's own `jne ok` falls through with `rdx` still `INT64_MIN`.
    - That walk stops at the division and at an instruction that overwrites all of `rdx` without reading it (a move, load, `lea` or zero idiom into `rdx`, `cqo`, `mul`). A read-modify-write, conditional or partial write of `rdx` does not end it.
  - **(d) Exact reaching flag definition at every witness branch (Sol R1-7, Neon R4-3, Neon R5-1):** a GPR chain alone does not prove which compare a branch reads. For the W2 zero test AND for each `jne` of the signed overflow guard:
    - The branch's reaching flag definition (`EFLAGS` on x86-64, `NZCV` on AArch64 `b.cond`) is EXACTLY the witness instruction on EVERY incoming path, with the exact condition (`je`/`jne`, `b.eq`/`b.ne`) and the exact edge polarity. The admitted witnesses, stated on reaching definitions:
      - Overflow guard, first compare: `cmp r_div, -1`, where `r_div`'s reaching definition at the compare is the source definition that reaches `r11` (the `idiv-r` operand) at `idiv-r` through copy links.
      - Overflow guard, second compare: `cmp r_num, r_min`, where `r_num` reaches the same source definition as `rax` at `idiv-r`, and `r_min`'s reaching definition is `mov r_min, INT64_MIN` (word `0x8000000000000000`) with zero intervening writes to `r_min`. The pre-peephole
        spelling `r_div = r11`, `r_num = rax`, `r_min = rdx` is one instance.
      - W2: `test r, r` or `cmp r, 0` on a 64-bit `r` whose chain reaches `D`; or, on x86-64 `je`/`jne` only, an instruction P in `xa-be-x64-lv-zs-src-p` (`src/xa_be_x64_opts_a.aln:944-950`), whose following zero test `xa-be-x64-lv-rw-test-elide` deletes (`:972-985`).
        P is a 64-bit `add`/`sub`/`and`/`or`/`xor`/`neg` (register form, or immediate form with a nonzero immediate) or an immediate `shl`/`shr`/`sar` whose count is nonzero mod 64, writing `r` and setting `ZF` iff the 64-bit result in `r` is `0`.
        The value P leaves in `r` must be the tested value of (a): P is `D` itself, or P is the chain's single `sar 3` link (so `ZF` tests the divisor value directly), and only copy links follow P on the chain (v5 spike `div9.o`: `sar $0x3, %rsi; je`).
    - Zero may-write instructions (by the classifiers above) lie between the witness instruction and the branch, and ZERO CFG edges enter the straight-line run between them: no label, no jump target, no fallthrough merge.
    - The W2 pair comes from the AIR zero test `(br (l.ne d 0) ...)`, lowered by `xa-be-x64-lower-fused-br` (`src/xa_be_x64_term.aln:1308-1326`, selected at `:2289-2290`) through `xa-be-x64-emit-cmp-flags-cc` (`src/xa_be_x64_isel_a.aln:648-690`, the `test` forms at `:670-671,680-683`) and `xa-be-x64-emit-cc-br`.
      - It is NOT the selector's own `test r11, r11; je .Ldivz_` at `src/xa_be_x64_isel_a.aln:834-841`: that check is skipped whenever `(attr nz t)` is present, so it never exists in an accepted clone (Opus R5-1).
      - Each overflow compare is followed by its `jne` back to back (`src/xa_be_x64_isel_c.aln:804-817`).
    - The existing flag-dead walk (`src/xa_be_x64_leaf.aln:317-344,362-383`) proves flags dead after a dropped check; it is not this compare-to-branch binding.
    - AArch64 `cbz`/`cbnz` read no flags; for them the same rule binds the tested `x` register to the chain of (a).
    - A witness that the selector and peephole did not emit as a fused compare-and-branch or an admitted ZF producer (for example a `setcc` result tested later) does not match, so the clone declines; Test #9's positive arms pin the real post-peephole forms.
  - **Negative synthetic MIR fixtures** in `xa-be-{x64,a64}-leaf-selftest` are fed directly to the MIR verifier, which must REJECT each one statically before anything executes:
    - a divisor register rewritten between the witness and the division; a write to `rax` or `rdx` after `cqo`;
    - an extra jump into `ok` that bypasses the overflow guard; an extra edge into the division block that bypasses the zero test; and, on AArch64, a divisor rewritten after its `cbnz`;
    - a flag-clobbering ALU op (`add`, `and`, `imul`) between a W2 `test` and its `je`, and between each overflow `cmp` and its `jne`; an AArch64 `adds`/`cmp`, and separately a `tst-bm` and a `tst-bm0` on an unrelated register, between the witness `cmp xN, #0` and its `b.ne` (Sol R6-1, Neon R6-3, Opus R6-2);
    - a variable-count shift (`shl-rcl`, `shr-rcl`, or `sar-rcl`, ops 57/58/67) on an UNRELATED GPR between a W2 `test` and its `je`, and between each overflow `cmp` and its `jne`, with the divisor's reaching definition left intact (Sol R1-7); and an unknown opcode in the same positions;
    - an overflow compare whose `r_div` or `r_num` reaches a different definition than `r11` or `rax` at `idiv-r`, and an `r_min` rewritten between `mov r_min, INT64_MIN` and its compare;
    - a ZF producer that is not in `xa-be-x64-lv-zs-src-p` (an `imul`, or a shift by a count that is `0` mod 64) feeding a W2 `je`, and an admitted producer whose result is not the divisor's chain value;
    - a label (merge edge) placed between a witness compare and its branch, with a second predecessor that sets the flags differently; a W2 test on the `w` half of the divisor; and a W1 constant whose materialized word is `0` (for example the AIR literal `2^64`).
- **Tier from the final MIR, after an unreachable-MIR sweep (Neon R5-1, Opus R6-3):** the leaf tier is a property of the final stream, decided in this fixed order:
  1. The clone body runs the ordinary final passes: `xa-be-x64-peephole-sv-ex` and `xa-be-x64-drop-dead-blks` (`src/xa_be_x64_api.aln:1354,1363`), or the AArch64 equivalents. A fold such as `xa-be-x64-peep-arm-5` (`src/xa_be_x64_peep.aln:378-384,1423-1437`) may remove a branch to
  a cold bailout block without those passes deleting the block itself.
  2. **Unreachable-MIR sweep:** the clone path builds the MIR CFG that the MIR verifier uses and DROPS every block that is unreachable from the clone entry, so no dead bailout jump survives into the tier choice.
     In that CFG every label is a join, every block whose last instruction is not an unconditional `ret` or `jmp`/`b` has a fallthrough edge, and every conditional branch has both its taken and its fallthrough edge.
  3. **Tier choice:** Tier 2 iff at least one `jmp`/`b .Lleaf_bail_<c-sym>` remains in the swept stream (each one is reachable, by step 2); Tier 1 iff none remains.
  4. **Stub emission follows the tier:** the bailout stub (`.Lleaf_bail_<c-sym>`: raw-argument restores, epilogue, `jmp`/`b xa_lf_slow_<c-sym>`) is appended ONLY for Tier 2. A Tier-1 clone has neither the stub nor any reference to its label, so no label dangles; the MIR verifier rejects any branch to an undefined label.
  - A Tier-1 clone whose `lfn` held a `(trap "leaf_bail")` keeps the raw-argument entry convention already chosen for `c-sym` and its now-unused `arg_save` stores (both legal in a Tier-1 leaf: private-slot moves with no bailout reader), and the Tier-1 rules apply, including Win64 Tier-1 acceptance.
  - Section 6.3 uses the same definition on the object: Tier 2 iff the fast range contains a reachable `jmp`/`b` to `slow_off` (the stub's last instruction), Tier 1 iff no instruction in it targets `slow_off`.

### 3.5 Positive Replayable-Prefix Theorem (Theorem 2 v3) and `(trap "leaf_bail")`

Zero foreign loads/stores is necessary, NOT sufficient, for replay equivalence: FP ops can mutate MXCSR/FPSR status flags or raise host-enabled FP traps, and stack probes/atomics/calls cannot be undone on replay.
We therefore use a **positive replayable-prefix whitelist** over real `src/xa_air.aln` spellings and a **valid `+0`-opcode AIR-L bailout terminator**:

**Theorem 2 (Positive Replayable-Prefix Bailout):**
- **Positive whitelist `PRE_OPS` (every other opcode is `NON_PRE`):**
  - Constants and refinements: `h.const` (`src/xa_air.aln:892`) strictly when its single operand is `imm-i` inside `[-2^60, 2^60 - 1]` or `imm-nil` (a subset of the forms accepted at `src/xa_be_x64_leaf.aln:102-104`; NEVER `imm-data` string/symbol/BigInt constants, Section 3.3), and `h.refine` (`src/xa_air.aln:935`).
  - `h.const imm-t` is in `PRE` only in its canonical `val-bool` form `(imm-i 1)`; an uncanonicalized `imm-t` loads `rt_val_t` and declines (Section 3.3).
  - Tag/bit/ALU: `l.val.bits`, `l.fix.word`, `l.add`, `l.sub`, `l.mul`, `l.and`, `l.or`, `l.xor`, `l.not`, `l.neg`, `l.shl`, `l.shr`, `l.sar`, `l.rotr32` (`src/xa_air.aln:1047`), `l.bswap`, `l.clz`, `l.ctz`.
  - Widening/carry/ovf: `l.umulh`, `l.mulh`, `l.add.c`, `l.sub.c`, `l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`.
  - Compare/width/select: `l.eq`, `l.ne`, `l.lt`, `l.le`, `l.gt`, `l.ge`, `l.ult`, `l.ule`, `l.ugt`, `l.uge`, `l.sext`, `l.zext`, `l.trunc`, `l.select`, `l.i64.to.ptr`.
  - CFG edges: `jump`, `br`, `switch`.
  - 64-bit rotates need no opcode: they lower to `l.shl`/`l.shr`/`l.or` (`src/xa_comp_word.aln:2391-2412`). The spellings `l.rotl`, `l.rotr`, `l.const.*`, `l.nil`, `l.bool`, `l.fneg`, `l.fabs`, and `l.f64.*` do not exist and appear nowhere in this design.
  - `l.popcnt` is NOT in `PRE_OPS`: AArch64 lowers it through SIMD registers (`fmov`/`cnt`/`addv`, `src/xa_be_a64_isel_b.aln:2180-2196`) and x86-64 selects feature-gated `popcnt` unconditionally (`src/xa_be_x64_isel_c.aln:830-850`).
- **Forbidden in `PRE` (`NON_PRE`), including:**
  - ALL floating-point ops: `l.fadd`, `l.fsub`, `l.fmul`, `l.fdiv`, `l.fsqrt`, `l.fma`, `l.fmsub`, `l.fmin`, `l.fmax`, `l.fcmp`, `l.f16.widen`, `l.f16.narrow`, `l.cvt.*`, `l.bitcast` (`src/xa_air.aln:975,983-986,993-1004`).
  - ALL foreign memory ops (`l.load*`, `l.store*`, `l.memcpy`), ALL division ops (`l.sdiv`, `l.srem`, `l.udiv`, `l.urem`), `l.popcnt`, ALL atomics/volatiles/fences, ALL allocations, ALL TC ops, and ALL calls/tailcalls.
- **MIR-level classification (Sol R2-6):** AIR membership is necessary, not sufficient. The MIR verifier re-classifies the selected instructions of every prefix range by real effects: only GPR ALU/move/flag/shift, `bswap`, `bsf`/`bsr`, and `mul`/`imul` (x86-64) or GPR ALU, `rbit`, `clz`, `rev`, `umulh`/`smulh` (AArch64) may appear.
  - Any FPR/SIMD-register use or CPU-feature-gated opcode (x86-64 `popcnt` op 69, `tzcnt` op 189, `lzcnt`) inside a prefix range fails closed.
  - In Tier 1 and after the last bailout cut, those instructions stay legal under the module's existing target CPU-feature requirements (unchanged), and the AArch64 `d8..d15` ban still applies.
  - **Exact frame/arg-move exception (Sol R2-6):** the blanket FPR/memory ban in prefix ranges has ONE whitelisted class: bit-exact register-to-private-slot moves of the verified frame-layout descriptor (Section 3.6) inside the leaf's own frame. Nothing else that touches an FPR or memory is legal in a prefix range.
    - Tier-2 `arg_save` stores of incoming GPR/XMM/FPR arguments to their descriptor slots, and the bailout restores from those slots, with base `rbp`/`x29` (x86-64 `mov-mr` (3) / `mov-rm` (2), `movsd-mx` (96) / `movsd-xm` (95); AArch64 `str`/`ldr`/`stp-off`/`ldp-off` on `x`/`d` registers via `[x29, #-off]`).
    - `<cs>` saves and restores (`push`/`pop`, AArch64 `stp-off`/`ldp-off` via `[x29, #-off]`).
    - Private register-allocator spills and reloads of GPRs to descriptor-recorded slots inside `N` (including x86-64 `mov-mi64` op `142`, `mov qword [rbp+off], imm32`; AArch64 uses the framed `"leaf-c-abi"` plan on callee-saved/spill fallbacks so RA spills stay in canonical un-paired `ldur-x`/`stur-x` form).
    - Each whitelisted move is checked against the descriptor: exact register, exact slot offset, `int32`/`imm` range, and slot disjointness. These moves change no MXCSR/FPSR state and touch no foreign memory, so they replay exactly.
  - **Second exception: Wave 4A-3 caller-stack argument loads (Sol R2-6).** A Tier-2 stack-arg leaf (Tests #10/#11) reads its `7..10`th arguments from the caller's ABI slots above the frame. Those reads are legal in a prefix range ONLY when ALL of the following hold:
    - Each is a read-only load at exactly `[rbp + 16 + slot]` (x86-64 SysV/Android and Win64) or `[x29 + 16 + slot]` (AArch64), where `slot` and width `sz` are the parameter's `xa-ffi-classify-args` / `xa-be-a64-classify-args` tuple (Section 3.8), and the frameless `c-sym` entry check reads `[rsp + 8 + slot]` / `[sp + slot]` likewise.
    - The opcode is the exact-width load of the parameter's representation-tag stack arm (8 B GPR, 4 B sign- or zero-extending, 1 B zero-extending, or 8 B `movsd`/`ldr d` into the argument's own FPR, or the spilled units below),
      with no other effect (no MXCSR/FPSR change, no store other than a spilled unit's exact private-slot store, no write-back addressing; Neon R11-L1).
    - **Pairwise-disjoint exact homes and non-clobbering entry prefix:** every live descriptor entry carries an exact typed home (`(gpr . r)`, `(fpr . f)`, or `(mem . off)`; `'reg` wildcards are rejected), and all GPR, FPR, and private-slot homes are pairwise disjoint.
      No subsequent caller-stack load unit in the entry prefix may overwrite any GPR home already initialized by an earlier caller-stack load unit (including a promoted scratch home).
    - **x86-64 signed 4 B pair (Sol R5-3, Opus R5-3):** for a `raw-i32` slot the admitted unit is EXACTLY base+disp `mov-rm32` (op `135`) into scratch `t`, immediately followed by register `movsx-rr` (op `145`, width `32`) whose source is `t32` and whose destination is the parameter's descriptor register `p` (or `r11` when spilled).
      - The verifier checks the load's slot and width against the classified ABI slot, the pair's adjacency (no instruction between them), `p` against the descriptor, and (when `t != p`) that `t` has no other reader. A lone `mov-rm32` for `raw-i32`, a `movsxd` from another register, or an indexed `movsxd-rx32` (op `120`) is rejected.
    - **Spilled `raw-f64` pair on x86-64 and AArch64 (Sol R10-2, Sol R2-M1):** for a `raw-f64` parameter whose allocated home is a spill slot (a later linear-scan eviction spills a parameter's whole interval, entry included, `src/xa_air_ra_alloc.aln:762-784`),
      the admitted unit is EXACTLY the indivisible 8-byte copy pair through the reserved scratch (`r11` on x86-64, `x16` on AArch64):
      x86-64 `mov-rm` (op `2`, `mov r11, [rbp + 16 + slot]`) immediately followed by `mov-mr` (op `3`, `mov [rbp - s], r11`), or AArch64 `ldr x16, [x29, #16 + slot]` immediately followed by `stur x16, [x29, #-s]`.
      - The verifier checks the load's slot and width against the classified ABI slot, and that `[rbp - s]` / `[x29 - s]` is exactly that argument's descriptor spill slot with the whole 8-byte store strictly inside the private spill region `[frame-lo, frame-hi)` (disjoint from `<cs>` and `arg_save`; Sol R10-2, Neon R11-1, Opus R11-1).
      - The pair is checked as one single-entry MIR unit: the store immediately follows the load, no jump or label lands on the store, and the scratch register (`r11` or `x16`) is proved dead on every reachable path after the store (`xa-be-x64-leaf-r11-dead-p` / `xa-be-a64-leaf-reg-dead-p`).
      - A store to any other slot (another argument's spill slot, a temporary slot, a `<cs>` save slot, or any bytes leaving `[frame-lo, frame-hi)`), a load or store of another width, any scratch other than `r11`/`x16`, a separated pair, or a later read of `r11`/`x16` is rejected.
    - **Spilled non-`raw-f64` units on x86-64 and AArch64 (Opus R2-M1):** for a non-`raw-f64` parameter whose descriptor home is `(mem . off)`, the admitted unit is ONE single-entry straight-line sequence through the reserved scratch (`r11` on x86-64, `x16` on AArch64):
      the exact-width caller-stack load into scratch (`raw-i32` uses the `mov-rm32`+`movsx-rr` pair into `r11` on x86-64), followed by `0..4` (x86-64) or `0..3` (AArch64) straight-line in-place scratch tag-conversion ops (`shl 3`, bool test/set/movzx, `ubfm`/`sbfm`, `tst-bm`/`cmp-i`/`cset`),
      immediately followed by the exact private-slot store `(3 5 off 11)` / `(stur-x 16 29 off)`.
      - After the store, the verifier runs the identical `r11`/`x16` scratch-dead walk over all reachable paths; any later read of `r11`/`x16` before a pure redefinition (or any foreign op, missing store, wrong slot, or exceeded conversion bound) is rejected.
    - **Promoted peephole-forwarded scratch homes (Sol R2-H1, Opus R2-M1, Sol R3-H1, Opus R3-L1):** when post-RA store-to-load forwarding eliminates a non-`raw-f64` parameter's RA spill slot completely from the clone body (never permitted for `raw-f64`),
      `xa-be-leaf-remap-stk-desc-body-ex` promotes that home to `(gpr . 11)` / `(gpr . 16)` ONLY when ALL of the following hold:
      at most ONE parameter is promoted per scratch register (and no other descriptor entry already uses that register), its exact caller-stack load into scratch sits in the entry straight-line prefix,
      a complete forward CFG walk from after its in-place conversions (continuing across scratch kills and failing closed on any unknown opcode or invalid branch) proves NO private stack store of any kind
      (GPR, FPR, vector, narrow, wide, pair, immediate, indexed, push, RMW, or any non-load `rbp`/`rsp`/`x29`/`x30`/`sp` access) is reachable after the promoted load (closing every copy/identity/FPR/ALU redirect without copy-tracking heuristics),
      and scratch is actually read before kill on at least one path (rejecting omitted/dead stores).
      The verifier then enforces pairwise-disjoint GPR homes and rejects any subsequent caller-stack load unit that writes the promoted scratch register.
    - Every such load executes strictly BEFORE the first body memory effect and the first `NON_PRE` instruction (it is part of the parameter unpacking, not the body), and nothing in the leaf ever writes those slots (Section 3.8).
    - These bytes are part of the ABI-guaranteed caller frame, not foreign memory, and the leaf never changes them, so a bailout replay on `xa_lf_slow_<c-sym>` reads identical values. Any other stack-relative load above the frame is outside both exceptions and fails closed.
- **Closed CFG OR fixpoint over a synthetic entry edge:**
  - `touched-effect[b]` = OR over ALL incoming edges of `b` of `touched-effect-out[pred]`, where `entry` additionally receives ONE synthetic incoming edge carrying `false` (the C call).
  - Real backedges to `entry` (self-tail loops jump to `entry` or `body_0`, `src/xa_air_lower.aln:149-151`) are ordinary incoming edges, so a store in the loop body DOES propagate `true` into `entry` and every guard there becomes post-effect.
  - `touched-effect-out[b]` is `true` iff `touched-effect[b]` is `true` or `b` contains any `NON_PRE` instruction (tracking per-instruction order within `b` for the cut position).
- **Tier 1 (Zero-Bailout Static-Proof Leaf):** Zero reachable blocks contain `call.rt`, `call`, `tailcall`, or `trap`. Full FP, foreign memory, and proven division ops are legal anywhere in the body; no raw-arg save area is needed.
  - A candidate whose `lfn` still holds a `(trap "leaf_bail")` is also recorded Tier 1 when no `.Lleaf_bail_<c-sym>` jump remains after the unreachable-MIR sweep (Section 3.4, tier from the final MIR); its stub is then not emitted.
- **Tier 2 (Positive Replayable-Prefix Bailout Leaf):**
  - Only blocks carrying `("cold")` (`src/xa_air_lower_plan.aln:479`) or ending in `trap` may be rewritten to bail; ANY reachable non-cold block containing `call.rt` (such as hot `rt_w1d_u64_to_val` at `src/xa_comp_word.aln:2371`, unless collapsed by the Section 3.4 return rule) **fails closed**.
  - Every such cold/trap block `b` MUST satisfy `touched-effect[b] == false`.
  - **Dead cold-boxing exception:** a `("cold")` block `b` with `touched-effect[b] == false` whose entire body is dead boxing feeding its terminal `call.rt` is rewritten from its entry to `(trap "leaf_bail")`, so none of the boxing executes.
    - Example: `l.alloc 16 4312; l.store f64; l.tag 5; call.rt rt_ffi_write_f64` in `xa-air-h2l-emit-ffi-f64-write` (`src/xa_air_lower_h2l_ops.aln:406-408`).
  - Otherwise, if any `NON_PRE` instruction precedes `call.rt`/`trap` inside `b`, or if `touched-effect[b] == true`, cloning **fails closed** to the general trampoline.
  - FP ops remain legal in Tier 2 strictly AFTER the last reachable bailout cut.
  - **Win64 Tier-2 frame cap:** a Win64 Tier-2 framed leaf requires `N <= 3968 B` (`< 4096 B`); larger frames decline Tier 2. Wave 4F-3 lowers this cap to `N <= 1024 B` (Section 7.7).
    - `xa-obj-x64-win64-probe-expand` (`src/xa_ir_asm_enc.aln:2913-2919`) fires only on `sub rsp, N` with `N >= 4096`, so it can NEVER insert an `op 182` probe ahead of a Tier-2 bailout.
    - With at most `8` pushes (`64 B`), the whole leaf frame stays below one 4 KiB page.

#### Valid `+0`-Opcode AIR-L Bailout Representation: `(trap "leaf_bail")`
- Use the existing AIR-L terminator `(trap "leaf_bail")` (`src/xa_air.aln:1159`, `+0` new AIR opcodes, `0` CFG successors, `eff-mask = 288 = trap | noreturn`).
- `xa-air-trap-valid-p` (`src/xa_air.aln:610`) is NOT changed. Instead `xa-air-v-check-trap-term` (`src/xa_air_verify.aln:1978-1992`) gains an explicit `allow-leaf-bail-p` parameter.
  - The flag is carried from `xa-air-v-verify-fn-opts2` through the block walker: the `xa-air-v-check-blks-struct` call (`src/xa_air_verify.aln:2799-2802`), the walker itself (`:2447-2478`), `xa-air-v-check-term-struct` (`:2362`, call site `:2440`), and `xa-air-v-check-trap-term`.
  - **Normalized deny rule (Sol R3-3):** the trap kind is first normalized exactly as `xa-air-v-check-trap-term` already does for every accepted spelling (`imm-kind`, `imm-sym`, `imm-str`, or a bare string/symbol, `src/xa_air_verify.aln:1984-1988`); a normalized `"leaf_bail"` is accepted ONLY when `allow-leaf-bail-p` is `t`.
- Standalone `alien-ir-verify` does not call the compiler's trap checker (`xav-air-check-term-types`, `tools/ir_verify/xa_irv_air.aln:1976-1999`), so it gains its OWN unconditional rejection of trap kind `"leaf_bail"` under the same spelling normalization.
- `xa-be-leaf-ub-verify-fn` independently verifies that every `(trap "leaf_bail")` has `0` extra operands and sits strictly at `touched-effect == false`.
- `xa-be-x64-lower-term-trap` (`src/xa_be_x64_term.aln:1549`) and `xa-be-a64-lower-term-g2` (`src/xa_be_a64_term.aln:1435,1492`) lower `(trap "leaf_bail")` to an unconditional jump `(7 ".Lleaf_bail_<c-sym>")` / `(b ".Lleaf_bail_<c-sym>")` ONLY under an explicit internal clone context.
  - That context (the `c-sym`, the bailout label, and the checked frame descriptor) is passed only by `xa-be-x64-leaf-compile-clone` / `xa-be-a64-leaf-compile-clone`. The `no-tc` attribute alone is NEVER sufficient, because privileged runtime routines carry it too.
  - Encountering `"leaf_bail"` without that context is a hard compiler error.
- **Final-stream MIR prefix verification:** after RA, ISel, peepholes, AND (on Win64) `xa-obj-x64-win64-probe-expand` (hooked on `ncode` at `src/xa_ir_asm_enc.aln:2929`), BOTH MIR verifiers walk the final instruction stream of each leaf symbol and verify:
  - NO foreign load/store, FP op, division, feature-gated or SIMD instruction, or probe is hoisted or moved across a `.Lleaf_bail_<c-sym>` cut.
  - ZERO `op 182` inside any Tier-2 `xa_lf_fast_<c-sym>`; `op 182` is permitted ONLY in Tier-1 zero-bailout Win64 leaves (`N <= 4096 B`), immediately before their `sub rsp, N`.

### 3.6 Canonical Framed Leaf Layout, Win64 SEH, DWARF CFI, Mach-O, and Tier-2 Save Plan

When volatile-only register allocation spills or declines (or for Tier-2 leaves and Wave 4A-3 stack-arg leaves), the backend emits **ONE canonical frame-pointer-first leaf template per ISA**.
This template bypasses BOTH `xa-be-x64-nhr-hdr-tag` (`src/xa_be_x64.aln:844`, avoiding the `0x5a5a5a56` GC header and `xa-be-x64-nhr-hdr-scan` `q <= 6` crash at `:823-835`) AND SysV-only `xa-be-x64-compact-raw-frame` (`src/xa_be_x64_opts_b.aln:2603`, which omits Win64 `rdi`/`rsi` at `:2032`).

#### Unified Three-Symbol Layout Across All 4 Targets
Every leaf export emits three non-overlapping symbols (retaining the `xa_` internal prefix already reserved by `xa-ffi-internal-prefix` at `src/xa_ffi_abi.aln:520-555`):
1. **`c-sym` (`STB_GLOBAL`, frameless entry guard):**
   - Checks `rt_lib_init_state == 1`, `rt_lib_err_active == 0`, `rt_lib_init_errbuf[0] == 0`, and the per-parameter entry check of each representation tag (Section 3.4; `raw-u64-mod` has none, for C `u64` and C `i64`/`int` alike), reading stack args from entry `rsp`/`sp`.
   - Branches `jne xa_lf_slow_<c-sym>` before modifying any C arg register or `rsp`/`sp`.
   - Tier-1 packs/tags args per tag and enters `xa_lf_fast_<c-sym>`; Tier-2 enters `xa_lf_fast_<c-sym>` with RAW C args intact. A clone recorded Tier 1 only because no bailout jump survived the unreachable-MIR sweep keeps the raw-argument convention (Section 3.4).
2. **`xa_lf_fast_<c-sym>` (local non-dot `STT_FUNC` symbol on ALL 4 targets):** Unifies naming across all targets (replacing SysV `.Ltramp_slow_` at `src/xa_obj_coff.aln:1643` and AArch64 `.Ltramp_slow_a64_` at `src/xa_be_a64_prog_b.aln:2315`).
3. **`xa_lf_slow_<c-sym>` (local non-dot `STT_FUNC` symbol on ALL 4 targets):** The general trampoline, unchanged except for the Wave 4A-1 AArch64 `--lib` catch-depth branch (Mach-O subsection below), preserving its existing Win64 `.pdata`/`.xdata` and DWARF FDE.

- **Layout rule (Wave 4A-1), relied on by the Section 6.3 gate:** the three bodies are emitted contiguously in the order `c-sym`, `xa_lf_fast_<c-sym>`, `xa_lf_slow_<c-sym>`, with nothing but alignment directives between them, and every other label inside them is a dot (private)
  label. A declined export emits only `c-sym`, its general trampoline.
  - No extent symbol, end label, or pseudo-instruction is ever added to any text section (Section 6.3); extents travel in a separate non-allocated metadata section.

#### Single Checked Frame-Layout Descriptor and Tier-2 Raw-Arg Save Plan
- One checked descriptor governs incoming ABI locations (from `xa-ffi-classify-args`), callee-saved slots `<cs_1..k>`, disjoint `arg_save` slots, RA spill and lowering-temporary slots, total frame allocation `N` (`<= 4096 B`; Win64 Tier 2 `<= 3968 B`, 1024 B since Wave 4F-3), restore sequences, AND the per-PC CFI rows below.
- **Stack capacity (Sol R1-11):** the caller must provide enough host C stack for the chosen fast frame (`16 B + 8k + N` on x86-64, `16 B + N` on AArch64) AND for the slow path.
  - A Tier-2 bailout tears the leaf frame down before jumping to `xa_lf_slow_<c-sym>`, so peak usage is `max(leaf frame, slow frame)`, never their sum.
  - `4096 B` is a bound, not a claim of being smaller than every slow frame: the AArch64 general trampoline already uses `gc-bytes + 416 B` (`src/xa_be_a64_prog_b.aln:1826-1829`). Sufficient remaining host stack is an explicit caller assumption.
- **Tier-2 raw-arg save/restore:** Before packing/tagging ANY argument, `xa_lf_fast_<c-sym>` saves ALL incoming register-passed GPR AND XMM/FPR arguments in their original ABI positions into disjoint `arg_save` slots inside `N`:
  - SysV x86-64 & Android `tc-r15`: used subset of `rdi, rsi, rdx, rcx, r8, r9` and `xmm0..xmm7`.
  - Win64 COFF: used positional slots of `rcx, rdx, r8, r9` and `xmm0..xmm3` (preserving exact Win64 slot position, e.g., slot 2 FP in `xmm2`).
  - AArch64: used subset of `x0..x7` and `d0..d7`.
  - Incoming caller C stack argument bytes are NEVER modified in place.
  - `.Lleaf_bail_<c-sym>` restores all saved raw GPR and XMM/FPR args AND all `<cs>` strictly BEFORE the stack pointer is raised above their slots, leaving architectural regs, SP, nonvolatiles, and caller return address identical to C-caller entry before jumping to `xa_lf_slow_<c-sym>`.

#### Per-ISA Canonical Framed Leaf Templates
- **x86-64 SysV & Android `tc-r15`:**
  - Prologue: `push rbp; mov rbp, rsp; push <cs_1>; ...; push <cs_k>; sub rsp, N` (`<cs>` from `{rbx, r12..r15}`; `(8 + 8*k + N) % 16 == 8` so post-prologue `rsp % 16 == 0`; zero `0x5a5a5a56`; zero `mov [rbp-off], <cs>`).
  - Guarantees `[rbp + 16]` == caller `entry_rsp + 8` at every PC in the body.
  - Normal epilogue: `[add rsp, N;] pop <cs_k>; ...; pop <cs_1>; pop rbp; ret`.
  - Bailout epilogue (`.Lleaf_bail_<c-sym>`): restore raw args from `arg_save`; `[add rsp, N;] pop <cs_k>; ...; pop <cs_1>; pop rbp; jmp xa_lf_slow_<c-sym>`.
- **x86-64 Win64 COFF:**
  - Prologue: `push rbp; mov rbp, rsp; push <cs_1>; ...; push <cs_k>; [op 182 only for Tier-1 N == 4096]; sub rsp, N` (pushes strictly BEFORE `sub rsp`; `<cs>` from `{rbx, rdi, rsi, r12..r15}`; `xmm6..15` forbidden in Wave 4A-1; `rdi` and `rsi` forced into `<cs>` whenever `l.memcpy` is present in `lfn`).
  - Guarantees `[rbp + 48]` == caller `entry_rsp + 40` (first Win64 stack arg above 32 B shadow space + 8 B return address).
  - Epilogues: same shapes as SysV (`ret` or `jmp xa_lf_slow_<c-sym>`).
  - **Volatile-only XMM lowering temporaries (Neon R9-1, Wave 4A-1):** `xa-be-x64-pick-xmm-temp` always tries `(15 14 0 1 2 3)` (`src/xa_be_x64.aln:1439-1441`), and only a target-reserved `xmm15` skips the save and restore (`xa-be-x64-xmm-free-p`, `:1502-1505`).
    The Win64 leaf RA target reserves no XMM register (`xa-be-x64-leaf-ra-tgt-win64`, `src/xa_obj_coff.aln:1514-1523`), so a Win64 leaf lowering that needs an XMM temporary would write `xmm15` with a 64-bit `movsd` save and restore, clearing the upper 64 bits of a nonvolatile register.
    The temporaries come from a spilled operand in `xa-be-x64-emit-xmm-binop-ex` or `xa-be-x64-emit-fcmp-flags` (`src/xa_be_x64_isel_b.aln:215-239,276-277`), a non-register `f64`/`f32` store (`src/xa_be_x64_isel_a.aln:1131-1152`), or an `l.cvt.*` (`src/xa_be_x64_isel_c.aln:477-521`).
    - Today that MIR fails the register-only leaf check and the export declines. Wave 4A-1 makes the candidate list a property of the frame, which already records the RA target's reserved scratch (`xa-be-x64-fr-with-scratch`, `src/xa_be_x64.aln:1523-1530`):
      every existing frame keeps `(15 14 0 1 2 3)` byte for byte, and every Win64 leaf frame uses `(5 4 3 2 1 0)` (Section 7), whether it is compiled with the volatile-only `xa-be-x64-leaf-ra-tgt-win64` or with a framed Win64 leaf target that also allocates `<cs>`. Every picker call site reads the list from its frame.
    - A Win64 leaf has no free XMM scratch, so each pick is saved and restored by the existing `xa-be-x64-emit-xmm-tmp-save`/`-rest` (`src/xa_be_x64.aln:1507-1521`) through the descriptor's private temporary slots.
      That is exact for a volatile register holding an `f64`, whose low 64 bits are its whole value. The allocatable set stays `xmm0..xmm5`, so register-only Win64 leaves keep their allocation.
    - Backstop: the Win64 leaf MIR check rejects any instruction naming `xmm6..xmm15` (Section 3.3), so a missed call site declines instead of corrupting a caller register. Test #11 checks all 128 bits of `xmm6..xmm15` across Win64 leaves.
- **AArch64 (Linux, Apple macOS/iOS, Android), canonical order (Neon R2-1, Sol R1-9):**
  - Prologue: `stp x29, x30, [sp, #-16]!; mov x29, sp; sub sp, sp, #N; stp <cs_0>, <cs_1>, [x29, #-16]; stp <cs_2>, <cs_3>, [x29, #-32]; ...`.
  - **Odd callee-save count (Sol R5-2):** the trailing register is ALWAYS paired with `xzr`: `stp <cs_last>, xzr, [x29, #-off]` (MIR `(stp-off <cs_last> 31 29 -off/8)`).
    - The existing prologue instead pairs the FIRST odd save (the slot at `-16`) with register `31` (`src/xa_be_a64_isel_a.aln:314-320`); pairing the trailing save is equally valid (`Rt2 = 31` is `XZR` and `Rt != Rt2`), and the leaf template fixes the trailing form so the descriptor, CFI rows, and MIR check name one layout (Opus R6-4).
    - Both epilogues restore it with the matching `ldp <cs_last>, xzr, [x29, #-off]` (MIR `(ldp-off <cs_last> 31 29 -off/8)`; the `xzr` lane is discarded). There is NO unpaired `stur`/`ldur` save or restore path in the leaf template.
    - The leaf template does not use the backend's scalar restore fallback in `xa-be-a64-restore-raw-pairs` (`src/xa_be_a64_isel_a.aln:116-134`, reached from `xa-be-a64-emit-epilogue` at `:327-340`); the MIR verifier rejects a scalar `<cs>` save or restore in a leaf.
  - `N` is the full 16-byte-aligned frame holding the `<cs>` slots, `arg_save`, and RA spills, allocated FIRST; every save is a non-writeback store via `[x29, #-off]` above the new `sp`, so ZERO writes ever land below `sp` (no red zone on any AArch64 target).
  - This matches the existing ABI-safe prologue `xa-be-a64-emit-prologue-opts` (`stp-pre 29 30 31 -2; mov-rr 29 31; sub sp; stp-off <cs> 29 -off`, `src/xa_be_a64_isel_a.aln:304-345`) and the non-writeback `[x29]` branch of `xa-dwa-cs-store` (`src/xa_dwarf_a64.aln:233-251`).
  - Normal epilogue: `ldp <cs>, [x29, #-off]; ...; mov sp, x29; ldp x29, x30, [sp], #16; ret` (each `ldp` a pair of `<cs>` or `<cs_last>, xzr`).
  - Bailout epilogue (`.Lleaf_bail_<c-sym>`): restore raw args from `arg_save` via `[x29, #-off]`; `ldp <cs>, [x29, #-off]; ...; mov sp, x29; ldp x29, x30, [sp], #16; b xa_lf_slow_<c-sym>`. All restores read strictly above `sp` before `mov sp, x29`.
  - Allowed callee-saved set in Wave 4A-1: **`x19..x27` ONLY**. Strictly forbid `x18` (platform reg), `x28` (Alien TC reg), and `d8..d15` (`src/xa_dwarf_a64.aln:178`).
  - Guarantees `[x29 + 16]` == caller `entry_sp`. Apple ARM64 always preserves `[x29, #0]`/`[x29, #8]` frame records even without `-g`.
  - `<cs>` stores use only the `[x29]` branch of `xa-dwa-cs-store` (`src/xa_dwarf_a64.aln:237-239`), never its `[sp]` branch (`:244-246`). The reported `[sp]` mask quirk at `:245` does not reproduce at the reviewed HEAD (`:244` already masks `2835350496` = `0xA90003E0`, `Rn = sp`), and the template is independent of it either way.

#### Per-PC DWARF CFI From the Verified Descriptor (Both ISAs, Both Epilogues)
- `xa_lf_fast_<c-sym>` CFI is emitted from the checked frame-layout descriptor, NOT by the pattern scanners: `xa-dwc-cs-scan`/`xa-dwc-cs-mark` mark the whole saved set only at the LAST push (`src/xa_dwarf_cfi.aln:860-897`), which is wrong for every earlier prologue PC.
- **Initial rows at the entry PC (Sol R5-2):** the CIEs give the tracked nonvolatiles NO initial rule (`src/xa_dwarf_cfi.aln:1024-1034`, `src/xa_dwarf.aln:1820-1828`). So each leaf FDE's instructions BEGIN, before its first `DW_CFA_advance_loc`, with an explicit `DW_CFA_same_value` for every nonvolatile register its descriptor tracks:
  - x86-64: `rbp` and every `<cs_i>`; AArch64: `x29`, `x30`, and every `<cs_i>` (for an odd count, `<cs_last>` only, never `xzr`).
  - These rows hold at the entry PC and at every PC before that register's own save row, independent of any CIE default. The frameless `c-sym` FDE carries the same initial rows for the same set (it writes none of those registers).
- **x86-64:** `DW_CFA_def_cfa_offset 16` + `DW_CFA_offset rbp, -16` after `push rbp`; `DW_CFA_def_cfa_register rbp` after `mov rbp, rsp`; `DW_CFA_offset <cs_i>, -(16 + 8i)` at the PC right after EACH individual `push <cs_i>`.
  - Each epilogue gets `DW_CFA_remember_state` before it and an explicit `DW_CFA_same_value <cs_i>` (`0x08`, ULEB128 register) row after EACH individual `pop`.
  - The row after `pop rbp` carries BOTH `DW_CFA_def_cfa rsp, 8` AND an explicit `DW_CFA_same_value rbp` (`0x08 0x06`), so at the `ret`/`jmp xa_lf_slow_<c-sym>` PC the CFA is `rsp + 8` and `rbp` is live (Sol R1-9, Neon R3-3).
    - **Why not `DW_CFA_restore` (Sol R1-9):** `DW_CFA_restore` (`0xC6` for `rbp`) reinstates the CIE's initial rule, and the existing x86-64 CIEs give `rbp` and the `<cs>` registers NO initial rule (CFA `rsp + 8`, return address at `CFA - 8` only: `src/xa_dwarf_cfi.aln:1024-1034`, `.eh_frame` `src/xa_dwarf.aln:1820-1828`).
    - The old emitter's same-value shorthand `198` (`src/xa_dwarf_cfi.aln:963-967`, in `xa-dwc-emit-rule`, `:973-991`) therefore proves nothing about the live register. The leaf FDEs emit `DW_CFA_same_value` explicitly, so the rule is the same in `.debug_frame` and `.eh_frame` whatever CIE they share.
  - `DW_CFA_restore_state` takes effect at the PC after the `ret`/`jmp`, so the out-of-line `.Lleaf_bail_<c-sym>` block sees body-state rows.
- **AArch64:** `DW_CFA_def_cfa_offset 16` + `DW_CFA_offset x29, -16` + `DW_CFA_offset x30, -8` after the `stp-pre`; `DW_CFA_def_cfa_register x29` after `mov x29, sp`; `DW_CFA_offset <cs_i>` at the PC after EACH `stp` of that register (for `stp <cs_last>, xzr`, a row for `<cs_last>` only).
  - Normal AND bailout epilogues: `DW_CFA_remember_state`, explicit `DW_CFA_same_value <cs_i>` for both registers after each `ldp` (after `ldp <cs_last>, xzr`, for `<cs_last>` ONLY), and `DW_CFA_def_cfa sp, 16` after `mov sp, x29`.
    - The row after the `ldp-post` (the row covering the `ret`/`b` PC) carries `DW_CFA_def_cfa_offset 0` + `DW_CFA_same_value x29` (`0x08 0x1d`) + `DW_CFA_same_value x30` (`0x08 0x1e`).
    - The AArch64 CIE supplies `same_value` only for `x30` and no rule for `x29` or `x19..x27` (`src/xa_dwarf_cfi.aln:1029`, `src/xa_dwarf.aln:1823`), so `DW_CFA_restore` would not yield a live-register rule for them; the explicit rows do (Sol R1-9).
  - `DW_CFA_restore_state` is emitted strictly AFTER the `ret`/`b`: an advance past that 4-byte instruction precedes it, so it takes effect at the following PC and never shares a PC with the post-`ldp` row (Sol R1-9, Neon R3-3).
- **No post-epilogue instructions:** with MIR `ret-conv = nil` (Section 3.1 Step 4), the last epilogue restore is immediately followed by `ret`/`jmp`/`b` on every target, so these rows describe every PC exactly and Win64 epilogues stay canonical.
- **Honest `-g` CFI scope:** `.debug_frame` (`xa-dw-frames-loop`, `src/xa_dwarf.aln:1801`) and ELF `.eh_frame` (`xa-dw-eh-frames-loop`, `:1840`) are emitted strictly under `-g` (`src/xa_dwarf_obj.aln:547-579`, `src/xa_comp_mod_obj.aln:1019-1027`); non-`-g` ELF `.o` files carry no DWARF unwind sections (matching all other Alien functions).
- Settled by Test #12 (`readelf --debug-dump=frames` row-by-row check against the descriptor at every prologue/epilogue PC, plus live `gdb bt` with a breakpoint at each PC) in Wave 4A-1.

#### Win64 SEH: `'fppush` Extension Gated to `xa_lf_fast_` Leaves
- `xa-obj-x64-collect-unwind` (`src/xa_ir_asm_enc.aln:2817,2864-2875`) today closes every `'fppush` function at its first non-push op via `xa-obj-x64-unw-fp-close` (emitting `SET_FPREG`).
- **Discriminator (Neon R2-4):** the RSP-relative extension activates STRICTLY for symbols named `xa_lf_fast_*` whose prologue contains zero `op 20` (`push imm`) instructions.
  - Regular Alien non-leaf frames (`push rbp; mov rbp, rsp; push <n-tot|nhr-hdr-tag>` = `op 20`, then `sub rsp`, `src/xa_be_x64_isel_a.aln:201-221`) keep their unchanged `SET_FPREG` records.
- **Leaf records when `N > 0`:** exact `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` (`PrologSize` through `sub rsp, N`, a Tier-1 `op 182` inside the prolog, fixed RSP-relative `FrameRegister = 0`, NO `SET_FPREG`, zero synthetic pad), valid because RSP never moves between the end of the prolog and the epilogue.
  `mov rbp, rsp` carries no code in this record.
- **Leaf records when `N == 0` (`k` even):** exact `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `SET_FPREG (rbp, 8*k/16)` (the existing `xa-obj-x64-unw-fp-close` math).
  - **Where `SET_FPREG` sits (Sol R8-3, Neon R9-2, Opus R9-1):** after `push rbp; mov rbp, rsp`, the collector records no code for the `mov` and closes the frame at the first non-push (`src/xa_ir_asm_enc.aln:2860-2874`).
    `xa-obj-x64-unw-fp-close` (`src/xa_ir_asm_enc.aln:2738-2745`) puts `SET_FPREG` at the end of the LAST push, where `rbp = rsp + 8k` first holds, and `SizeOfProlog` is that offset; with `k = 0` it is the end of the `mov`.
    For `k = 2` (`push rbp; mov rbp, rsp; push <cs_1>; push <cs_2>`) the record is `PUSH_NONVOL rbp` at the end of the first push, the two `PUSH_NONVOL <cs_i>` at the ends of their pushes, and `SET_FPREG (rbp, 1)` at the end of the second, never at the `mov`.
    Placing it at the `mov` would let the unwinder take `rsp = rbp - 16` at the PCs between the `mov` and the last push, a real mis-unwind. The 30-push window test shows the same placement (`tests/multi_target/win64_coff_test.aln:1051-1064`).
- **Wording fix:** `xa-obj-coff-has-post-fp-rsp-p` (`src/xa_obj_coff.aln:120-128`) does not forbid `ALLOC`.
  - When any `PUSH_NONVOL` or `ALLOC` follows a `SET_FPREG`, it makes `xa-obj-coff-pick-fpreg` return `(0 . 0)`, which suppresses `SET_FPREG` emission (`src/xa_obj_coff.aln:140-143,153-156`).
  - Leaf records never emit `SET_FPREG` before an `ALLOC`, so this safety net is never relied on.
- **Tier-1 vs Tier-2 Win64 gate:**
  - Wave 4A-1 ships Tier-1 framed Win64 leaves with canonical Microsoft x64 epilogue `[add rsp, N;] pop <cs_k>; ...; pop <cs_1>; pop rbp; ret`.
  - Win64 Tier-2 framed bailout (`jmp xa_lf_slow_<c-sym>`) is **gated on live Windows `RtlVirtualUnwind` verification** at EVERY prologue and epilogue PC, plus the `N <= 3968 B` cap (Section 3.5; lowered to 1024 B by Wave 4F-3). The gate has PASSED on the qualified baseline (Wave 4F-3, Section 7.7). The leaf driver therefore accepts Win64 Tier-2 outcomes under the `--win64-leaf-tier2` opt-in, and keeps declining them without it.
    - Why the bailout stub unwinds: the Windows x64 unwinder recognizes an epilogue at the current PC by its code bytes: an optional `add rsp, imm`, then `pop` of 64-bit registers, then `ret` or a `jmp rel8/rel32` whose target lies outside the function's `[BeginAddress, EndAddress)`.
      The stub is `[add rsp, N;] pop <cs_k>; ...; pop rbp; jmp xa_lf_slow_<c-sym>` (MIR `ret-conv = nil`, nothing in between), and `xa_lf_slow_<c-sym>` is the next non-dot label, so the fast record's `EndAddress` is exactly the jump target (the Section 6.3 `.pdata` rule bounds `EndAddress` by the next owner).
      Between the end of the prologue and an epilogue rsp never moves, so every body PC unwinds through the prologue codes.
    - A Win64 candidate is Tier 2 only if a `.Lleaf_bail_<c-sym>` jump remains after the unreachable-MIR sweep; one with none left is a Tier-1 leaf under the Tier-1 Win64 rules, with no stub emitted (Section 3.4, tier from the final MIR).

#### Mach-O and `-g` Invariance
- **Mach-O atom safety:** under `MH_SUBSECTIONS_VIA_SYMBOLS` (`src/xa_obj_macho.aln:542-560,608`), the global `_<c-sym>` is the export's atom root (`n_desc = 0`), and `xa_lf_fast_<c-sym>`, `xa_lf_slow_<c-sym>`, and the local alias of `c-sym` at `c_off` are `N_ALT_ENTRY`.
  This is verified by a named `ld64` dead-strip / link-execute test and by the Section 6.3 role check.
  - The local alias exists because the AArch64 bundle records every string label, `c-sym` included, as a local (`src/xa_be_a64.aln:1821-1833,2291`).
    The writer gives each root offset to ONE symbol, a global before any local, so that local is `N_ALT_ENTRY` (`src/xa_obj_macho.aln:621-625,651-654`; Opus R8-2, Sol R1-19).
  - The writer's existing span rule already yields the body roles: the guard's unrelocated in-text `b.ne`/`cbnz` to `xa_lf_slow_<c-sym>` spans `fast_off` and reaches `slow_off`, so neither starts an atom (`src/xa_obj_macho.aln:389-454`; Sol R1-19).
  - **No span from an earlier export may cross a later `c_off` (Sol R8-1).** Export wrappers precede callback thunks, runtime trampolines, and runtime routines (`src/xa_comp_mod_obj.aln:1452-1455`).
    The AArch64 general trampoline's catch-depth overflow check is `bcond cs rt_err_catch_depth` (`src/xa_be_a64_prog_b.aln:1897-1903`; routine `src/xa_air_rt_core.aln:526-528`), encoded unrelocated when in range (`src/xa_be_a64.aln:1581-1588,1994-1997`).
    A `b.cond` span merges every candidate it crosses even when its target is a candidate (`src/xa_obj_macho.aln:397-403,445-454`). So in a two-export Apple object today the first trampoline's span covers the second `c_off`, whose global becomes `N_ALT_ENTRY` (`:651-653`).
    - **Wave 4A-1 fix, exact sequence:** the form at `src/xa_be_a64_prog_b.aln:1901` becomes `(bcond-far "cs" "rt_err_catch_depth")`, which the existing encoder emits as `b.cc .Lskip_depth; b rt_err_catch_depth; .Lskip_depth:` with `.Lskip_depth` = `.+8`
      (`xa-be-a64-bcond-far-words`, `src/xa_be_a64.aln:549-560`; 8 bytes, `:1541`; object path `:1979-1983`). `.Lskip_depth` is the existing `b .Ltramp_cbp_<c-sym>` of the same wrapper, so the inverted short branch and its skip target both stay inside the wrapper.
      `cc` is the inverse of `cs`, so the overflow condition and the tail transfer to `rt_err_catch_depth` are unchanged; no label or local symbol is added, and the trampoline grows by 4 bytes.
      The short `b.cc` span `[pc, pc + 8]` crosses no other export. The unconditional `b` targets a candidate, so it adds no span (`src/xa_obj_macho.aln:392-396`), and when it crosses atoms the writer synthesizes its `ARM64_RELOC_BRANCH26` (`:506-527`).
    - Every other conditional branch, `cbz`, and `cbnz` of the trampoline and its helpers targets a `.Ltramp_*` label of the same wrapper (`src/xa_be_a64_prog_b.aln:1780-1819,1855,1889,1894`); every call is a `bl` to a candidate; every address is an `adr-lbl` relocation pair (`src/xa_be_a64.aln:1926-1937`).
      The `--lib` lifecycle wrappers emitted before every export (`src/xa_comp_mod_obj.aln:1390-1391`) branch only within themselves or by `b`/`bl` to candidates and end with `ret` (`src/xa_be_a64_prog_b.aln:2551-2627`), so nothing earlier spans the first `c_off` either.
    - The fix is made once in the shared emitter `xa-be-a64-emit-c-tramp-core-lse-err` (`src/xa_be_a64_prog_b.aln:1823`) when `lib-p` is set, so it covers every AArch64 `--lib` export and callback trampoline (behavior-neutral on ELF), and non-`--lib` executables keep today's bytes (Section 6.3 size budget).
      The runtime's own `bcond cs rt_err_catch_depth` checks (`src/xa_be_a64_prog_a.aln:2080,2466`) lie after every wrapper and stay.
    - The word before each later `c_off` is then the previous wrapper's final `ret` (`src/xa_be_a64_prog_b.aln:1971`), a terminator (`src/xa_obj_macho.aln:317-322`), and the layout emits no alignment form before `c-sym`, so no fallthrough span reaches it.
      Test #12's two-export Apple arm checks the roots, actual `ld64 -dead_strip`, and execution; the Section 6.3 role check requires every record's global at `c_off` to be primary.
  - Mach-O local names are NOT preserved: `xa-macho-build-locals` writes every local as `l_xa_<index>` whatever its input name, and `N_ALT_ENTRY` changes only `n_desc` (`src/xa_obj_macho.aln:609-635`, called at `:935-941`).
    - Extents therefore come from the dedicated leaf metadata section (`__ALIEN,__leaf`, Section 6.3), which adds NO text symbol, so the writer's atom roots (`xa-macho-collect-text-cands` and `xa-macho-sweep-roots`, `src/xa_obj_macho.aln:368-377,445-455`)
      and `N_ALT_ENTRY` choices are exactly those of the same object written without the section (Sol R1-19, Neon R6-1, Opus R6-4).
    - Each extent is verified independently by decoding and by format-exact branch resolution, and names come from a twin ELF serialization of the identical bundle (Section 6.3), never from the Mach-O names or from an anonymous local at a record-chosen offset.
      The gate also matches the Mach-O symbol inventory, explicit relocation targets, and atom roles two ways against the twin through a bundle symbol manifest (Section 6.3, Sol R1-19).
- **`-g` code and canonical-relocation invariance (Sol R2-4):**
  - Both `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` emit unconditionally in `-O2` and `-O2 -g`; `xa-dwo-split-xdbg-bundle` (`src/xa_dwarf_obj.aln:114`) and `xa-be-{x64,a64}-leaf-strip-dbg` (`src/xa_be_x64_leaf.aln:452`, `src/xa_be_a64_prog_b.aln:2246`) strip all `xdbg_*` markers before cloning.
  - The `-g` post-pass renumbers symbol indices inside existing `.rela.text`/`.rela.data` and adds `.rela.debug_*`/`.rela.eh_frame` (`src/xa_dwarf_obj.aln:421-429,476-499`), so raw relocation tables legitimately differ.
  - The invariance check therefore compares exact executable-section bytes AND the canonical tuple list `(offset, use class, canonical target)` of every relocation against an executable section (Section 6.3 (c): a defined target is `(section, section-relative offset)`, an undefined one `(symbol, addend)`; Sol R1-19).
    It ignores symbol-table renumbering, Mach-O local names (including `-g` renames), `-g` BSS address shifts (both cancel in the canonical form), and the added debug/unwind-only relocation sections (whose correctness Test #12 checks separately).
  - **Cross-build relocation identity on Mach-O (Sol R10-1):** for each Apple artifact the check also compares the two builds' bundle symbol manifests (Section 6.3). Their explicit text relocations must match one to one in bundle order with equal offset, kind, target symbol (section kind and manifest name), and addend,
    and every synthesized `BRANCH26` must have the same predicted target symbol. Names come from the manifests, written before any `-g` post-pass, so the `-g` index renumbering and `xfn*` renames (`src/xa_dwarf_obj.aln:782-802,823-830,1013-1018`) never enter this comparison; each
    build's own Section 6.3 check binds the names to its object.
  - **Cross-build atom partition on Mach-O (Sol R11-1):** the two builds' verified atom partitions (Section 6.3 atom roles) must also be equal: the same sorted set of section-relative text root offsets, and for every defined text symbol of the manifests the same
    `(section-relative offset, owning root, primary or N_ALT_ENTRY role, binding and manifest name)`, the owning root being the greatest root `<= offset` (`src/xa_obj_macho.aln:445-460`). Only `-g` spellings and symbol-table indices are ignored, so a symbol-only change that moves a target into another atom fails.
  - It also requires the leaf metadata section bytes (Section 6.3) to be identical between `-O2` and `-O2 -g`: its offsets are `.text` offsets, which `-g` never changes, and every `-g` post-pass copies the section verbatim (Section 6.3).
  - Artifacts are named per target/format: ELF x86-64 (SysV and Android), ELF AArch64 (Linux/Android), COFF x86-64, and Mach-O arm64.

### 3.7 Continuation-Aware Wave 4A-2 Module-Local `def-` Helper Splicing

When an `export-c` wrapper invokes module-local `def-` helpers via `call`, `tailcall`, `call.u`, or `tailcall.u` (`src/xa_be_leaf_splice.aln`, `src/xa_air_lower_dual.aln:1122,1290,1314`, `src/xa_air_opt_ipa.aln:1688,1730`):

- **Eligibility, demand-driven reachability, and safety caps (Sol R1-M1):**
  - Demand-driven entry-reachability DFS over the call graph (`xa-be-leaf-sp-dag`, O(V+E), zero upfront DAG expansion) discovers reachable functions bottom-up and computes per-function `may-ret` summaries and per-block reachability (`'full` vs `('cut . inst-idx)` when a non-returning callee cuts off the remainder of a block).
  - Unreachable helper blocks (such as dead `ret` blocks behind traps) and unreachable call sites/suffixes (such as dead calls after a non-returning call) are ignored by BOTH the O(V+E) transitive size DP (`<= 96` blocks, `<= 640` AIR-L instructions) and splice construction,
    preventing both unreachable join creation and false cap declines.
  - Acyclic reachable helper call graph (a helper may self-loop via block `jump` to `entry` or `body_0`, `src/xa_air_lower.aln:149`, never `call` itself or mutually recurse).
  - Exact AIR parameter and return type matching (including unboxed `call.u`/`tailcall.u` signatures); reject multi-value returns (`len(rets) != 1`), privileged/`no-tc`/`noguard`/`entry` callees, and any `(ret-guard ...)` (`src/xa_air_verify.aln:2296-2349`).
  - Capability and effect containment: `caps(callee) subset caps(fn)` and `effects(callee) subset effects(fn)` (zero cap or effect widening).
- **Continuation-aware bottom-up splicing algorithm:**
  - Splice strictly **bottom-up in reverse topological order** of the acyclic helper DAG, pruning unreachable blocks of leaf helpers before callers clone them.
  - Every transitive `call -> tailcall` chain inherits the enclosing non-tail call's join block, so a tail-spliced helper B called by non-tail helper A jumps to A's `_lj<k>_join` rather than returning from the export.
  - Verify both prefixes `_li<k>_` (cloned callee blocks/SSAs) and `_lj<k>_` (join block `_lj<k>_join`) are globally disjoint from all existing block and SSA names in `fn` and all callees before renaming; strip AIR facts on cloned params/insts.
  - Preserve self-tail-call back-edges targeting `callee`'s `entry` or `body_0` as block-parameterized jumps to `_li<k>_entry` / `_li<k>_body_0`.
  - Non-returning callees (`may-ret == false`) omit their join block and truncate the dead suffix of the calling block before scanning.
- **Complete independent post-splice correspondence verification (Sol R1-H2, Opus R1-I2):**
  - `xa-be-leaf-sp-verify (caller, f, recs)` independently verifies: exact caller header preservation (name, params, rets, effects, caps, attrs), size caps, zero remaining calls/tailcalls, well-formed all-reachable reducible CFG (`#rpo == #blocks`), unique splice
    prefixes/call-site blocks, exact presence and renamed params/instructions/terminators of EVERY cloned callee block (zero silently skipped missing blocks), and an independent entry-reachability walk of `caller` establishing an exact bijection between reachable
    caller/join/clone blocks (pruning ONLY blocks provably unreachable from `caller` entry or after verified zero-`ret` calls) and `f`.
  - Then run the full Section 3.1 Step 3 sort/interval/prefix proofs AFTER splicing (the spliced header becomes a counted-loop header under Section 3.3 (f), with the call-site jump as its entry-side predecessor and `pblk` tracking outer spliced parameters), and run unprivileged AIR + MIR verification.

### 3.8 Classifier-Driven Wave 4A-3 Stack-Passed C Arguments (`7..10`)

Wave 4A-3 eliminates all hardcoded `(i - 6)*8` / `(i - 4)*8` / `(i - 8)*8` offset formulas:

- **Single source of truth:** derive every parameter's class, byte offset `slot`, and load width `sz` (`1`/`4`/`8` B) from the `(index class slot size)` tuples of `xa-ffi-classify-args` (`src/xa_ffi_abi.aln:1775-1838`) and `xa-be-a64-classify-args` (`src/xa_be_a64_isel_b.aln:59-66`).
  - Take signedness and conversion ONLY from the parameter's representation tag (Section 3.4), never from a classifier field.
  - Correctly handles independent GPR vs FPR overflow counters on SysV and Linux/Android AAPCS64 (`xa-ffi-classify-indep8-loop`, `src/xa_ffi_abi.aln:1786-1801`), including a 9th `f64` spilling with 0 GPRs.
  - Correctly handles positional Win64 slot `>= 4`: `xa-ffi-classify-win64-loop` (`src/xa_ffi_abi.aln:1782`) ALREADY includes the 32 B shadow space (`slot = 32 + (idx - 4)*8`), so arg 4 has `slot = 32`.
  - Correctly handles Apple ARM64 (macOS/iOS) naturally aligned packed `1`-byte (`bool`) and `4`-byte (`i32`/`u32`) stack slots, defined by `xa-ffi-classify-apple-a64-loop` (`src/xa_ffi_abi.aln:1804-1827`) and consumed by `xa-be-a64-stack-arg-bytes-loop` (`src/xa_be_a64_isel_b.aln:69-76`).
- **Mandatory `fp`-first framed template:** Stack-arg leaves MUST use Section 3.6's canonical `rbp`/`x29`-first framed template (explicitly declining frameless leaves).
- **Entry guard vs body loads (zero double-counting of Win64 shadow space):**
  - In frameless `c-sym` (before `rbp`/`x29` is set up), apply the tag's entry check read-only via a scratch register on `[rsp + 8 + slot]` (x86-64 SysV/Android AND Win64, giving `[rsp + 40]` for Win64 arg 4) or `[sp + slot]` (AArch64).
  - In `xa_lf_fast_<c-sym>` under mode `"leaf-c-abi"` (`xa-be-x64-emit-entry-params-v2` at `src/xa_be_x64_leaf.aln:1796`, `xa-be-a64-emit-entry-params-v2` at `src/xa_be_a64_isel_a.aln:2583`), load read-only from `[rbp + 16 + slot]` (SysV/Android AND Win64, giving `[rbp + 48]` for
    Win64 arg 4) or `[x29 + 16 + slot]` (AArch64) with exact width `sz`.
  - **Per-tag stack arms:**
    - `tagged-61-signed`: 8 B load, 61-bit check, `shl 3`.
    - `tagged-60-unsigned`: 8 B load, unsigned `< 2^60` check, `shl 3` (the stack arm used whenever a C `u64` is NOT unboxed).
    - `tagged-56-ptr`: 8 B load, `>> 56 == 0` check, `shl 3`.
    - `raw-u64-mod`: 8 B raw load. `raw-f64`: 8 B `movsd`/`ldr d` into its allocated register; on x86-64 a parameter the allocator spilled is copied by the existing 8 B `mov` into `r11` and its store to the private spill slot (`xa-be-x64-load-tier2-params`,
      `src/xa_be_x64_leaf.aln:1781-1793`), bit-exact, admitted only as the Section 3.5 pair.
    - `raw-i32`: 4 B signed load, then `shl 3`: AArch64 `ldrsw`; x86-64 the exact pair `mov-rm32` (op `135`) then register `movsx-rr` (op `145`, width `32`) of Section 3.4 (Sol R5-3, Opus R5-3).
    - `raw-u32`: 4 B zero-extending load (`mov-rm32` / `ldr w`), `shl 3`. `raw-bool`: 1 B zero-extending load (`movzx-rm8` / `ldr-b`) and test.
  - Caller stack argument bytes are NEVER overwritten, so Tier-2 bailouts to `xa_lf_slow_<c-sym>` observe unmodified C arguments.
  - **Win64 `leaf_f64_sum8` spills, so its frame has `N > 0` (Neon R9-1):** all eight `f64` parameters are live at entry (`tests/multi_target/p7_leaf_export_parity_test.aln:55-56`), and the entry copies load each into its allocated location (`xa-be-x64-emit-entry-params-v2`, `src/xa_be_x64_leaf.aln:1795-1812`).
    The Win64 leaf target allocates only `xmm0..xmm5`, so the linear-scan allocator, which the leaf compile selects (`fast-ra-p = nil`, `src/xa_obj_coff.aln:1716`), gives at least two parameters raw spill homes (`xa-air-ra-pack-spill-slots`, `src/xa_air_ra_alloc.aln:767-784`).
    The fast body is `push rbp; mov rbp, rsp; sub rsp, N; ...; add rsp, N; pop rbp; ret` with `k = 0` and `N % 16 == 0`.
    It holds private spill and temporary slots in `[rbp - N, rbp)`, exactly the four caller-stack loads, no write at or above `rbp`, and no use of `xmm6..xmm15` (Section 3.6 temporaries). Its record is the `N > 0` form of Section 3.6 (`PUSH_NONVOL rbp`, `ALLOC N`).
  - In a Tier-2 leaf these loads sit in the replayable prefix, and the MIR verifier admits them ONLY through the Section 3.5 caller-stack load exception (exact classified slot and width, read-only, before any body memory effect; Sol R2-6).

## 4. Wave 4B: General Non-Leaf Trampoline Speedups and Opt-In `--lib-tc=r15`

### 4.1 Wave 4B-0 (Prerequisite) and Wave 4B-1 (All 4 Targets)

#### Wave 4B-0 Prerequisite: Balanced Android `tc-r15` Error Accounting
- **Status: landed.** `xa-be-x64-tramp-sysv-entry-onto-opt` and `xa-be-x64-tramp-sysv-exit-onto-opt` (`src/xa_be_x64_tramp.aln`) emit `xa-be-x64-tramp-clear-err-onto` in their `tc-r15` arms.
  - Every Android x86-64 export, leaf slow arm, and static callback (`--lib`, `--acr --lib`, `--out-obj`) clears `TC[70048]` with a balanced `rt_lib_err_active` decrement.
  - `xa-be-x64-leaf-patch-r15-err` and both call sites are deleted. Export-only objects stay byte-identical on every target, and only Android x86-64 callback trampolines change.
  - Test #2 lives in `tests/multi_target/leaf_cabi_test.aln` (emitter IR audit, removal pin, address-checked disassembly audit, and live C host arms).
    It runs directly through `./build/alien-run tests/multi_target/leaf_cabi_test.aln` and as the `leaf-cabi` job of `./build/alien-runner` multi-target Wave 1, and it exits 1 on any `[FAIL]` or `[SKIP]`.
- **Pre-fix state (corrected, Opus R2-2 / Neon R2-5 / Sol R2-5):**
  - The generic `tc-r15` trampoline (`xa-be-x64-emit-export-c-tramp-sysv-v2-err` with `tc-r15-p = t`, dispatched at `src/xa_be_x64_tramp.aln:1471-1472`) clears `TC+70048` by direct store `(150 70048 0)` at entry (`:1154`) and exit (`:1230`) without decrementing `rt_lib_err_active`.
  - Exports are ALREADY patched: `xa-be-x64-emit-export-c-tramps-loop` applies `xa-be-x64-leaf-patch-r15-err` (`src/xa_obj_coff.aln:1629`) to every declined non-Win64 `tc-r15` export (`r15-gen`, `src/xa_be_x64_leaf.aln:681-684`), and accepted clones' slow arms are patched in
    `xa-be-x64-leaf-emit-tramp-td` (`src/xa_obj_coff.aln:1644-1649`).
  - The live unpatched leak is the static C callback path: `xa-be-x64-emit-callback-tramps-loop` emits each callback through `xa-be-x64-emit-export-c-tramp-lbl-td` at `src/xa_be_x64_leaf.aln:1188` with NO patch.
  - Failure scenario: a caught trap sets `TC[70048] = 1` and increments `rt_lib_err_active` (`src/xa_air_rt_pal_ffi.aln:251-254`); a later callback entered on the same thread clears the flag directly, leaving `rt_lib_err_active > 0` permanently, so every later leaf entry (`rt_lib_err_active == 0` check) routes slow.
- **Fix (Wave 4B-0, before Wave 4A-1 Android rollout):** emit balanced `xa-be-x64-tramp-clear-err-onto` (`src/xa_be_x64_tramp.aln:1757`) directly inside the generic `tc-r15` trampoline for ALL exports AND callbacks.
  - It performs the `rt_ffi_clear_last_err` 1 -> 0 decrement (`src/xa_air_rt_pal_ffi.aln:256-262`); then delete `xa-be-x64-leaf-patch-r15-err` and both of its call sites.
- **Regression test:** Test #2 (Section 5.2), whose primary reproducer is the callback path.

#### Wave 4B-1 Universal Trampoline Speedups (Landed)
- **Skip redundant `wrgsbase` AND `ARCH_SET_GS` when `old_gs == tc` (`src/xa_be_x64_tramp.aln:276-341`):**
  - On the frameless FSGSBASE path (`xa-be-x64-emit-lib-lifecycle-wrappers-opt`), `rt_lib_enter` compares `old_gs` (`rdx`) against `tc` (`rax`) and branches to `.Lrt_lib_enter_gs_done` before `wrgsbase %rax`, skipping the serializing write whenever `old_gs == tc` (exit skips restore symmetrically).
  - On the non-FSGSBASE `.Lrt_lib_enter_prctl` path, `rt_lib_enter` loads `rdx` directly from the `ARCH_GET_GS` output stack word (`[rsp+0]`) and skips `ARCH_SET_GS` when `old_gs == tc`.
  - Preserves the exact return contract `rax = tc`, `rdx = old_gs`, and `TC+70032` bookkeeping. Not every reentrant call is an equality case (`src/xa_be_x64_isel_a2.aln:1274-1302` installs host GS around an outer `extern-c` call); the skip optimizes the equal case without altering unequal restores.
- **Split POSIX vs Win64 `rt_lib_enter` (`src/xa_be_x64_tramp.aln:615-652`, `src/xa_be_x64_leaf.aln:941-965`):**
  - Split `rt_lib_attach_tc` into its unlocked fast check plus shared post-miss continuation `rt_lib_attach_tc_slow` (`src/xa_air_rt_pal_lib.aln:529`, `src/xa_air_rt_pal_win.aln:1136`), so ready-state TLS misses do not repeat `pthread_getspecific` or `TlsGetValue`.
  - **POSIX `tc-r15` (Android & Linux `--lib-tc=r15`):** `xa-be-x64-emit-posix-r15-lib-helpers` inlines `rt_lib_init_state == 1 -> pthread_getspecific(rt_lib_tc_key)` with `sub rsp, 8` and tail-jumps `rt_lib_attach_tc_slow` on miss, never touching `%gs`, returning `rax = tc`.
  - **Win64 COFF:** `xa-be-x64-emit-win64-lib-helpers` inlines `rt_lib_init_state == 1 -> TlsGetValue(rcx)` in an SEH-described 40-byte frame (`ALLOC_SMALL size=40`, 32 B shadow space + 8 B alignment) strictly inside the `GetLastError`/`SetLastError` bracket, reusing `[r10+256]` for the fast/reentrant flag strictly after `SetLastError` finishes.
- **Fast-catch `r15` guard (`src/xa_be_x64_tramp.aln:1523-1540`):** `xa-be-x64-tramp-sysv-catch-onto-opt` guards `(list 4 15 7)` (`mov r15, 7`) on `(not tc-r15-p)` in both fast and reentrant catch arms so `r15 = tc` is never clobbered.
- **Exact 4-slot vs 15-slot TC state transitions (normal + caught-trap exit, all 4 targets):**
  - **Fast path admission:** `TC[70040] == 0 && TC[70072] == 0 && TC[70064] == 0` (non-reentrant foreign host thread with an empty cleanup head; checked dynamically on every target).
  - **Async-signal reentry:** Wave 4B explicitly EXCLUDES async-signal reentry (a signal handler calling an export on a thread already inside the library); documented in `docs/MULTI-TARGET.md` under the thread-safety and reentrancy contract.
  - **Fast path entry/exit (4 saved slots):** saves/restores `TC[320]`, `TC[504]`, `TC[65496]`, and `TC[216]`; installs the fixed catch barrier at `TC+8704` (`TC[208] = tc+8704`, cleared on exit), catch frame `TC[344/352/360]`, `TC[70016/70024]`, and `TC[70040]: 0 -> 1 -> 0`.
    Clears `TC[224]`, `TC[200]`, and `TC[63392]`, updating `rt_lib_err_active` via balanced helpers.
  - **Reentrant / actor path (15 saved slots):** saves/restores all 15 `tc-offs` slots, writes `TC[320] = 3`, and restores all 15 slots on normal and caught-trap exit.
  - **Inline `TC[70064]` cleanup guards:** active across SysV `gs:`, POSIX `tc-r15`, Win64 (`xa-be-x64-tramp-win64-exit-onto`, `src/xa_be_x64_tramp.aln:1162`), and AArch64 (`src/xa_be_a64_prog_b.aln`): compares `TC[70064] == 0` on the fast path and `TC[70064] == saved_head` on the reentrant path.
- **AArch64 classified-lane staging (`src/xa_be_a64_prog_b.aln:1852`):** `xa-be-a64-tramp-lane-masks` and `xa-be-a64-tramp-mask-pairs` stage only the incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes classified by `xa-be-a64-classify-args` (including `cbytes` sub-slots).
  Staged volatile lanes are never restored on ordinary or caught exits, while nonvolatile saves (`x29`, `x30`, `x19..x28`, `d8..d15`) stay separate and unchanged.
- **Section 3.2 counterfactual body-entry witness (Test #13g):** test-only hosts (`host_w4b_x64.c`, `host_w4b_win64_emu.c`, `host_w4b_a64.c`) interpose the single `call`/`bl` targeting the forced-slow leaf body `xfn_1` inside `xa_lf_slow_*`.
  The witness reads live `TC[320]` directly from `%gs:320`, `320(%r15)`, or `[x28, #320]` at actual slow-body entry, asserting `TC[320] == 3 != 2` alongside fast/slow parity with zero TC dependency in regular fast leaves.
- **Isolated measurements:** per-target Before (`8085444fe3`) vs After measurements covering warm, forced-slow, cold-TLS, nested-callback, caught-trap, and `old_gs == tc` arms are recorded in Section 7.2.

### 4.2 Wave 4B-2: Opt-In `--lib-tc=r15` Closed Bundle for `x86-64-linux --lib` (Landed)

Exposing `tc-r15` on `x86-64-linux --lib` via `--lib-tc=r15` (default remains `--lib-tc=gs`) treats TC mode as a closed object/runtime bundle property across every Linux `gs:` dependency:

- **Decoupled target descriptor (`src/xa_air.aln:609`, `src/xa_comp_mod_obj.aln:2129`):** `xa-tgt-tc-r15-p` checks full `impl-chain` membership for `"tc-r15"` (decoupled from `xa-tgt-android-p`).
  `xa-tgt-with-tc-r15` sets the `jit` deny bit via bitwise OR (`fxor`), preserves `os = "linux"` and trailing descriptor slots `8+`, and isolates `--mod-cache` via `"lib-tc"` in `xac-mc-hashed-opt-keys`.
- **Correct ELF OS metadata (`src/xa_ir_asm_enc.aln:2938`):** `xa-emit-x64-obj-bundle-opts` derives `os-name` directly from `(nth 2 td)` (keeping `src/xa_ir_asm_enc.aln` self-contained without a cross-module dependency on `src/xa_air.aln`).
- **Linux `tc-r15` thread startup (`src/xa_be_x64_tramp.aln:532`, `src/xa_comp_mod_obj.aln:1141`):** `xa-obj-x64-pthr-ir` emits `xa-be-x64-emit-pthread-start-tramp-r15` for Linux `--lib-tc=r15` runtime threads (pins `r15 = tc`, zero `%gs` touches, never scrubs `r15 = 7`).
- **Complete `gs:` helper audit:** `rt_lib_enter`, `rt_lib_run_init_on_tc`, callback trampolines, `xa-obj-x64-android-pthread-swap`, and `xa-ffi-cstr-leaf-target-p` route through `xa-tgt-tc-r15-p`.
  Linux `--lib-tc=r15` bypasses the precompiled `gs:` runtime templates to compile runtime helpers live; `--lib-prefix` symbol localization stays intact.
- **Fail-closed build-mode admission (`src/xa_comp_mod_obj.aln:1159`, `src/xa_acr_compile.aln`, `src/xa_acr_compile_a64.aln`, `tools/alien_cli/xa_cli_*.aln`):**
  - Rejects `--lib-tc=r15` with `!jit` at compile time via both target `caps-deny` (`"capability not supported on target: jit"`) and backend `_jchk` (`"Target error: --lib-tc=r15 cannot be combined with !jit"`).
  - Rejects `--acr --lib` combined with ANY explicit `--lib-tc` value (`gs` or `r15`) at both CLI and direct compiler entrypoints.
  - Rejects `--lib-tc` with `--freestanding`, `--check-only`, non-`--lib`, non-`x86-64-linux`, non-compile modes, XAO (`--auto-xao` / `--xao-cache`), and daemon (`--fast` / `--compile-daemon`) modes rather than sharing `gs:` caches.
- **Mandatory Wave 4B-2 verification gates (`tests/multi_target/leaf_cabi_w4b.aln`):**
  - **Strictly fail-closed static syscall & GS-op audit (Sol R1-16, Sol-R2-H1, Opus-R2-M1/L1/L2):** disassembles BOTH `libB.o` and linked `libB.so` (`llvm-objdump -d -r --no-show-raw-insn`) and audits 100% of functions in both artifacts with ZERO CRT or `@plt` symbol-name skips.
    Folds inline and standalone x86-64 prefixes (rejecting `gs` prefix) and bans `%gs` operands, `rdgsbase*`/`wrgsbase*`/`swapgs`, implicit-memory GS-invisible `xlat*`/`*maskmov*`, unmodeled control-transfer mnemonics (`sysenter`/`int*`/far transfers/`iret*`/`sysret*`/`sysexit*`/`xabort`), and `arch_prctl`/`syscall` calls, headers, or relocs.
    - Uses an allowlist-only forward CFG transfer function over `rax`/`eax` (everything outside explicit zero-dst and strictly single-dst non-`rax` allowlists transitions to `'top`), modeling `jmp*`/`j<cc>` (`cur` edge) AND `call*`/`jrcxz`/`jecxz`/`jcxz`/`loop*`/`xbegin` (`'top` taken edge and fallthrough).
    - Resolves `R_X86_64_PLT32`/`R_X86_64_PC32` relocations to defined symbols/sections (catching symbol+offset calls such as `call m2+5` in `.o`) and unrelocated RIP-relative `lea*` targets into `.text` as `'top` joins, rejecting mid-instruction intra- or cross-function targets.
    - Masks Linux 32-bit syscall dispatch width plus `__X32_SYSCALL_BIT` (`0x40000000`), rejecting any constant with `(val & 0xffffffff & ~0x40000000) == 158` or bit 30 set, and failing closed on `'top` or `'undef` at every `syscall`.
    - Verified by 30 synthetic negatives plus 27 real ELF `.o` and linked `libB+.so` `llvm-objdump` mutation negatives:
      `wrgsbaseq/l`, `rdgsbaseq/l`, `xaddl`, `lock xaddq`, `0x10000009e`, `0x4000009e`, `cwtl`, cross-fn `jmp`/`call`/`call m2+5`, intra-fn `call`, `jrcxz`/`jecxz`/`loop`/`loopne`/`xbegin`, `leaq+jmp*`/`leaq+push+ret`, `frame_dummy`/`register_tm_clones`, `gs xlatb`/`maskmovq`/`vmaskmovdqu`, `arch_prctl@PLT`, and `syscall@PLT`.
  - **Dynamic `strace` audit on dedicated `r15`-only process:** links ONLY `libB` (`--lib-tc=r15 --lib-prefix b_`), exercises 8 host threads, actor spawn via `rt_thr_pthread_start`, caught traps, and callbacks under `strace -f -e trace=arch_prctl`.
    Asserts `rt_has_fsgsbase == 0` and zero `ARCH_GET_GS`/`ARCH_SET_GS`, paired with a `gs:` positive control verifying `ARCH_GET_GS`/`ARCH_SET_GS` capture and `old_gs == tc` skip.
    - On the Linux CI host, `AT_HWCAP2` bit 1 is masked via `getauxval` interposition (complemented by the fail-closed static `rdgsbase*`/`wrgsbase*` scan); a booted `nofsgsbase` kernel VM receipt is recorded as pending in Section 7.2.
  - **Independent mixed coexistence test:** 8-thread C test linking `libA` (`--lib-tc=gs --lib-prefix a_`) and `libB` (`--lib-tc=r15 --lib-prefix b_`) as both `.a` and `.so`, with FSGSBASE on and off, asserting cross-library callbacks, actors, traps, and strict TLS/TC/error isolation.
  - **Discriminating CLI & direct compiler rejection tests:** positive controls plus diagnostic assertions for real `xa-jit-call`, direct `xa-obj-finish-x64` `_jchk`, `--acr --lib` with both `gs` and `r15`, clean `--freestanding`, clean `--check-only`, invalid/non-`--lib`/non-`x86-64-linux`, and `--mod-cache` isolation.

### 4.3 Wave 4B-3: Evaluated and Deferred (ELF Initial-Exec TLS Cache)

- Replacing `pthread_getspecific(rt_lib_tc_key)` (`10.00 cyc`, `3.47 ns`) with an ELF Initial-Exec (`R_X86_64_GOTTPOFF`) `%fs:` thread-local cache (`1.01 cyc`, `0.35 ns`) saves at most **`9.0 cyc`** (`3.1 ns`).
- ELF Initial-Exec TLS is **not portably safe for arbitrary `dlopen()`** (it consumes finite glibc/musl static-TLS surplus and fails to load when static-TLS slots are exhausted), and still requires `pthread_key_create` for automatic thread-exit TC cleanup (`rt_lib_tc_destroy`).
- **Disposition:** Deferred; keep `pthread_getspecific` as the portable default.

## 5. Safety Argument, Verifier Contracts, and Adversarial Test Matrix

### 5.1 Verifier Scope, Memory Safety, and Capability Enforcement

- **Clear three-tier verifier boundary:**
  - **Unprivileged function-attribute rejection, scheduled in BOTH verifiers (Sol R3-3):** today neither verifier rejects both attributes. Wave 4A-1 adds the missing checks, each tested independently of the other and of any trap:
    - Compiler: `xa-air-v-verify-fn-opts` rejects unprivileged `"noguard"` (`src/xa_air_verify.aln:2779-2781`) but not `"no-tc"`; Wave 4A-1 adds the parallel `"no-tc"` check to the same function-attribute block (`:2773-2788`), so both `xa-air-v-verify-fn-opts` and `xa-air-v-verify-fn-opts2` reject either attribute when `priv-p` is `nil`.
    - Standalone: the parser accepts function `attrs` (`tools/ir_verify/xa_irv_air.aln:2114-2117`) and only reads `var-results` and the `ffi` cap from them (`:2144-2156`); Wave 4A-1 adds rejection of `"noguard"` and of `"no-tc"` there for every non-privileged module.
  - **Standalone `alien-ir-verify` (`tools/ir_verify/`):** verifies standard user/module AIR and MIR, rejects unprivileged `"noguard"`/`"no-tc"` (added above), and gains `--self-test` fixtures for leaf verification helpers.
    - It unconditionally REJECTS trap kind `"leaf_bail"` in every accepted spelling through its OWN check added to `xav-air-check-term-types` (`tools/ir_verify/xa_irv_air.aln:1976-1999`), because that function never calls the compiler's trap checker.
  - **`--verify-ir` during `--lib --out-obj` builds:** verifies all module AIR functions BEFORE backend leaf cloning through the 5-argument `xa-air-v-verify-fn-opts` (`allow-leaf-bail-p = nil`), so any `"leaf_bail"` in module IR is rejected.
  - **Always-on clone verification (unconditional on every `--lib` build, even without `--verify-ir`):**
    1. Verify `fn-pre` unprivileged with `allow-leaf-bail-p = nil` and keep it unmodified for the validator.
    2. Build `lfn-unpriv` with `caps = (xa-air-fn-caps fn)`, recomputed `used-eff` checked against `(fxor (xa-air-fn-effects fn) (if has-leaf-bail-p 288 0))`, and NO `"no-tc"`/`"noguard"`.
    3. Require `(xa-air-cap-allowed-p (xa-air-cap-bit "ffi") (xa-air-fn-caps fn))` (`src/xa_air.aln:458,492-496`, numeric bitmasks) whenever `lfn-unpriv` contains `l.i64.to.ptr`.
    4. Call `(xa-air-v-verify-fn-opts2 lfn-unpriv mod-attrs fn-map data-map nil t)` (`allow-priv-p = nil`, `allow-leaf-bail-p = t`).
       - It enforces `("cap" "ffi")` on every `l.i64.to.ptr` and rejects unannotated privileged ops (`src/xa_air_verify.aln:2635-2647`).
       - It carries `allow-leaf-bail-p` through the block walker (`src/xa_air_verify.aln:2447-2478,2799-2802`) and `xa-air-v-check-term-struct` (`:2362`) into `xa-air-v-check-trap-term` (`:1978`, call site `:2440`), where the normalized kind is checked.
    5. Run the translation validator `xa-be-leaf-ub-verify-fn (fn-pre, lfn-unpriv)` (Section 3.4), and ONLY after its exact `ref == lfn-unpriv` equality attach exactly `("no-tc" "noguard")` to form `lfn` (Sol R5-1, Opus R5-2).
       - It replays the ordered two-sided rewrite script (prove-before-prune, complete in-order effect and exit accounting including `l.alloc`, exact R3 address/width/endian/fits/value flow with the nontrapping-read proof and a pure single-entry `ffok_`,
         single-entry full-diamond R4, R5f `f64` box elimination, all-edge R10, and atomic R11 with the `raw-f64` footprint).
       - It checks collapsed builtin identities, the closed sorts and return provenance, representation tags, width-safe intervals, convergence bounds, `u32` absence, division witnesses, the uniform return type, and the positive `PRE` whitelist for every `(trap "leaf_bail")`.
    6. Compile with an explicit internal clone context and MIR `ret-conv = nil`.
    7. Run the independent MIR verifier on the final instruction stream: opcode/operand allowlist, prefix-range MIR classification with the exact frame/arg-move exception and the Wave 4A-3 caller-stack load exception (including the x86-64 `raw-i32` pair), split AArch64 GPR/FPR/NZCV `defs`,
       the division reaching-definition and reaching-flag check with the fail-closed may-write classifiers, and the frame/unwind template with per-PC CFI rows (initial and epilogue `same_value` rows, `xzr`-paired odd AArch64 saves).
       - It also checks raw-arg save/restore, zero TC/GC/call leakage, zero `op 182` in Tier-2 Win64 leaves, zero instructions between the last epilogue restore and `ret`/`jmp`/`b`, and no `NON_PRE` op hoisted across `.Lleaf_bail_<c-sym>`.
- **GC & memory safety:** under Section 3.3's ordinary foreign-memory and stable-storage C-ABI contract, every leaf executes zero GC allocations, zero safepoints, zero TC accesses, and zero mutable global writes; raw `i64`/`f64`/`ptr` values never enter GC-scanned slots.
- **Negative verifier fixtures (mandatory in `xa-be-{x64,a64}-leaf-selftest`):**
  - Reject missing `(caps ffi)` on `fn` or `lfn-unpriv` and unannotated `l.i64.to.ptr`.
  - In BOTH the compiler verifier and standalone `alien-ir-verify`, as SEPARATE fixtures: an unprivileged function carrying only `"noguard"`; one carrying only `"no-tc"`; and a function with neither attribute whose trap kind is `leaf_bail` in each accepted spelling (`imm-kind`,
    `imm-sym`, `imm-str`, bare string, bare symbol). Each must be rejected.
  - Reject `(trap "leaf_bail")` lowering without the internal clone context (a `no-tc` function alone hard-errors).
  - Each verifier fixture runs through the public parse path AND, where the public parser cannot express the representation, is injected directly at the relevant checker (Sol R3-3 note).
  - Reject malformed MIR operands/scales/displacements, `x18`/`x28`/`d8..d15` on AArch64, residual `"u32"` on leaf division, `div-r32`/`udiv32`, and `NON_PRE` or feature-gated ops in prefix ranges.
  - Reject an FPR or memory op in a prefix range outside the frame/arg-move whitelist, any instruction between the last epilogue restore and `ret`/`jmp`/`b`, and the Section 3.4 negative division fixtures.
  - Translation-validator rejections:
    - an `lfn-unpriv` collapse whose `fn-pre` cold call is `rt_ffi_read_i64_fx`; a `-> u64` `ret` of a collapsed `rt_ffi_read_i64` word without a `lo >= 0` proof or `PRE` check;
    - an `lfn-unpriv` `ret` whose operand type differs from the uniform return type; an instruction with no `fn-pre` counterpart or enumerated rewrite; and an out-of-range `h.const imm-i` treated as `8n`;
    - ordered-replay negatives (Sol R4-2): a reachable store deleted from `lfn-unpriv`; two reachable stores to possibly aliasing addresses swapped; a reachable `call.rt` or trap dropped without an R8 bailout; and an edge pruned using a fact that holds only after its own deletion;
    - R3 negatives: the right `rt_ffi_read_i64`/`rt_ffi_read_u64_be` symbol with a wrong offset (inline displacement `8` while the cold call reads offset `0`), a wrong base, a 32-bit load, a missing or extra `l.bswap`, and a fits test of the other builtin;
    - R3 missing address proof (Sol R4-2): otherwise well-typed reference IR whose base-positive guard `(l.gt wp 0)` is absent and unproven (so a negative fixnum base `-2^60 + A` with offset `-2^60` would give inline address `A`), and variants missing the offset tag fact or the `sum > 0` fact;
    - R4 shape negatives (Sol R4-2): an `l.shr 3` fast arm in place of `l.sar 3`, swapped branch polarity, a tag predicate other than `(l.eq (l.and W 7) 0)`, and a join `J` with an extra (third) predecessor;
    - single-entry and purity negatives (Sol R4-2, Round 6): a well-typed `fn-pre` whose `ffok_` arm also performs a store to disjoint foreign storage under its own `(br c st skip)` (a fits-true conditional store), the same with an unconditional store, and an `ffok_` with a second incoming edge;
      and an R4 diamond whose fast arm `F`, and separately whose cold arm `C`, is also entered by a `jump` from another block (a side entrance), with `J` still having exactly two predecessors;
    - R5f and `raw-f64` negatives (Neon R6-2, Opus R6-1): an `f64` box whose pointer `p` is also stored (escaping), a box used by a `call.rt` or an `l.eq` against another `val`, an `l.select` mixing an `f64` box with a fixnum,
      a promoted block parameter with one non-`f64` incoming edge, an FP instruction deleted or moved by a forged script, and an `f64` tag test on a parameter that is not `raw-f64`;
      a typed-guard header load through an `h.refine` of a different value, an `h.refine` alias with a second use outside the footprint, a `jblk` join with a second reachable incoming edge whose argument is not proved `true`, and a joint R11 batch in which one parameter keeps a use (Neon R6-2, Opus R7-1);
    - R10/R11 negatives (Sol R5-1): a block parameter pruned while a conditional `br` target still passes its argument; an R11 transaction that leaves one use of the old `val` (for example a second `l.val.bits` feeding a store); and an `lfn-unpriv` that already carries `"no-tc"` or `"noguard"`;
    - a narrow `-> i64` (tag-`0`-only) return guard on a collapsed word treated as the exempt `-> int` guard, and an R4 diamond on a value that is neither an R11 parameter, a pass-through parameter of one, nor an R3-collapsed word;
    - a forged header value with `lo > hi`, or one missing an entry-side or latch contribution, which the checked post-fixpoint must reject.

### 5.2 Adversarial Negative Test Matrix (Mandatory Fail-Closed Verification)

Each group carries its owning wave and target scope. "All 4 targets" means x86-64 SysV Linux (`gs:`), Android x86-64 `tc-r15`, Win64 COFF, and AArch64 (Linux, Android, Apple). Win64 asserted an explicit DECLINE (general trampoline, identical
observable result) for every expected Tier-2 leaf until the live `RtlVirtualUnwind` gate passed (Wave 4F-3, Section 7.7). It still does by default; with the `--win64-leaf-tier2` opt-in, Win64 expects the same Tier 2 as the other targets.

Tier detection everywhere in this matrix uses the Section 6.3 method (the object's leaf metadata record plus the decoded branch targets inside its independently verified fast range), never a private `.L*` label, which ELF drops from `.symtab` (`src/xa_obj_elf.aln:679-695`).

1. **NULL `c-ptr` without user guard** `[Wave 4A-1; all 4 targets; Win64 Tier 2 with --win64-leaf-tier2 (Wave 4F-3)]`:
   - `(ffi-read-u8 p 0)` and `(ffi-write-i32 p 0 1)` with `p = NULL` MUST NOT `SIGSEGV`, trap `"FFI: null pointer\n"`, populate `alien_last_error()`, increment `rt_lib_err_active`, and return `:on-error`. Two DIFFERENT mechanisms produce that result, and the test asserts which one ran (Sol R2-2):
     - **SysV, Android, AArch64: a SELECTED fast clone taking a runtime bailout.** The leaf record says Tier 2, `xa_lf_fast_<c-sym>` exists and contains a branch to `xa_lf_slow_<c-sym>`, and a debug counter shows the call entered `xa_lf_fast_<c-sym>` and then left through its bailout.
     - **Win64: the same selected Tier-2 clone with `--win64-leaf-tier2`** (Wave 4F-3). Without the opt-in, as before the live unwind gate passed, it is an ordinary slow rejection (record declined, no `xa_lf_fast_<c-sym>`, zero fast-clone entries); now the record says Tier 2 and `xa_lf_fast_<c-sym>` exists, and the live gate single-steps the bailout on Windows (Section 7.7).
   - Positive selection assertion: the unguarded `read_u8`/`write_i32` fixtures ARE selected as Tier 2 on SysV, Android, AArch64, and Win64 (leaf record plus branch-target check).
   - Negative selection: the same fixture with a data-backed `h.const` (string or BigInt) in the prefix MUST decline.
2. **Post-trap `rt_lib_err_active` recovery** `[Wave 4B-0; Android x86-64 tc-r15; other targets regression-only]`:
   - **Primary reproducer (callback path):** a caught trap leaves an outstanding error on the thread; the host then invokes a static `ffi-callback` trampoline on the same thread, which returns successfully; assert `TC[70048] == 0` AND `rt_lib_err_active == 0` afterwards, and that the next eligible leaf call runs fast.
   - Also assert that an outstanding error on ANOTHER thread is NOT cleared by that callback.
   - **Extra coverage:** trap an ineligible export, then call an eligible leaf on the same thread (routes slow once, decrements to `0`, then resumes fast).
3. **High-bit / tagged `c-ptr`** `[Wave 4A-1; all 4 targets; Android 11+ TBI device arm on AArch64 Android]`: `>= 2^56`, `0x8000...`, `0xffff...`, and TBI-tagged pointers must fail the 56-bit entry check and route unmodified to `xa_lf_slow_<c-sym>` (never stripping the top byte).
Dereferencing arms use only platform-valid addresses (Section 6.3).
4. **Exact pointer + offset arithmetic and interval boundaries** `[Wave 4A-1; all 4 targets; Win64 bail arms Tier 2 with --win64-leaf-tier2]`:
   - **4a (Negative underflow):** `p = 16, off = -32` (tagged `sum = -128 < 0`) -> Tier-2 bailout -> `"FFI: pointer arithmetic overflow\n"`.
   - **4b (Exact zero sum):** `p = 16, off = -16` (`sum == 0`) -> dereference traps `"FFI: null pointer\n"`, while `(ffi-ptr-add p off)` returns valid `0`.
   - **4c (64-bit unsigned wrap):** `p = 0xfffffffffffffff0, off = 32` -> 56-bit fallback -> `"FFI: pointer arithmetic overflow\n"`.
   - **4d (Non-deref tagged wrap):** `(ffi-ptr-add (2^56 - 1) (2^60 - 1))` -> tagged signed wrap -> Tier-2 bailout -> exact BigInt promotion.
   - **4e (Accepted negative offset):** valid live buffer `p + 8, off = -4` reads/writes the exact element without faulting.
   - **4f (`ffi-read-i64-fx` overflow trap):** reading the stored value `2^60` via `ffi-read-i64-fx` MUST NOT collapse to raw `i64`; it must trap exactly `"FFI: integer out of range\n"` (`rt_d_ffi_int_ovf`, `src/xa_air_rt_pal_ffi.aln:484-485,495-496`, `src/xa_air_rt_pal.aln:76`), matching baseline.
   - **4g (Wide-read collapse parity):** single-threaded `ffi-read-i64`/`ffi-read-u64-be` of `2^60`, `2^63 - 1`, `-2^63`, and `2^64 - 1` byte patterns returns bit-identical results to the general trampoline (the stable-storage precondition of Section 3.3 makes the reread unobservable).
   - **Interval fixtures (must NOT fold):**
     - A pre-loop-only guard on a loop-carried offset, and chained `ffi-ptr-add` crossing `2^63` tagged.
     - An `i32` `l.add` of `2147483647 + 1` feeding a range check (the narrow destination stays `top`, so the failure edge survives).
     - A loop with two backedges whose steps are `+8` and `-8` (mixed steps, rule unmatched), and a loop whose guard bounds the opposite side of its step (lower-exit test with positive step).
     - A `raw-u64-mod` value in `[2^63, 2^64 - 1]` returned as `-> i64` (must bail or disqualify, never wrap).
   - **Interval fixtures (MUST fold):** `ffr_*` read joins after cold-edge pruning, `l.add.ovf` of two `u8`/`u32` reads, write-value tag checks on computed in-body sums (`low3-zero`), and the Section 6.1 loop guards through `vb-m`.
   - **4h (Shift-count normalization, Sol R3-1):** synthetic AIR-L fixtures fed to BOTH the unboxer and the validator, plus fast/slow executable parity wherever a source builtin admits the constant count:
     - Must NOT fold: `(l.and (l.shl w (imm-i k)) 7) == 0` with `w = 1`, and `(l.shr w (imm-i k)) == 0` with `w = 8`, for each of `k = -64`, `64`, and `65` (results `1`, `1`, `2` and `8`, `8`, `4` by the mod-64 selectors).
     - Parity: each fixture's fast and slow results are bit-identical, and the guard's failure edge survives in `lfn`.
   - **4i (`-O2` lockstep induction variables, Opus R3-1)** `[Wave 4A-2; all 4 targets]` (this arm overrides the group tag: it needs helper splicing, Opus R4-3): the `-O2` `buf_diff_32` clone MUST fold every `lv_q_*` address guard (`fsu12 = (l.add fpw5 lv_q_0)` and its `entry_lf1` copies) by rule (g) and qualify as Tier 1.
     - Must decline: the same loop with one backedge stepping `lv_q_0` by `32` and another by `40`, with `lv_q_0` stepped by a non-immediate, or with `X` stepped by `8` on one backedge and `16` on another; each leaves the post-effect guard unfolded, so cloning declines.
     - **Zero-trip `xmax < ilo` (Opus R4-1, Neon R4-1):** a lockstep loop entered with `X = 160` (`i = 20`), `S(B) = [-800, 0]`, `s = 8`, `c = 32`, and `q` entering from `(if cond 0 300)` as words `0` or `2400`, whose exit block writes `(ffi-write-u8 p 0 (l.fix.word q))`.
       - Rule (f) gives `xmax = -8 < ilo = 160`: the continuation edge MUST be `bottom`, `S(X)` at `H` MUST equal `[160, 160]`, and `S(q)` at `H` MUST equal the entry hull `[0, 2400]` in both the unboxer and the validator.
       - The `u8` range guard MUST NOT fold (`2400 > 2040`); at `q = 2400` the fast and forced-slow paths both trap `"FFI: integer out of range\n"`.
       - The loop body is entered only through the `bottom` continuation edge, so it is unreachable in that round (Section 3.3 definition) and its `bottom` parameters do not decline cloning (Opus R5-2).
       - A second fixture pins the strict form (Opus R5-3): `(br (l.lt X B) body exit)` continuing on true, `s = 8`, `c = 32`, `q` entering at `0`, `ilo = 16`, and `bhi = 8`.
         Rule (g) must store `[0, 0]` at `H` (v4's negative `T = -2` would have stored `[0, -32]`), and its exit's `(l.lt q 0)` folds only to the correct `false`.
   - **4j (Bounded convergence, Sol R3-5):**
     - Irreducible-cycle decline: two blocks `A` and `B` that each receive `0` from `entry` and an incremented argument from the other (a two-entry cyclic SCC with no dominating header) MUST decline cloning, in both the unboxer and the validator.
     - Bounded iteration: a reducible loop whose unmatched join parameter grows by `8` per visit MUST reach `top` after at most `4` growths, finish within the `#blocks * (7 * #block-params + 1)` visit cap (asserted by an instrumented visit counter), and leave its dependent guard unfolded.
     - Entry-loop join: a self-tail loop targeting `entry` whose guard bound holds only for the packed parameter seed MUST include the synthetic entry edge in its join (the guard folds only when the seed bound and the backedge bound both hold).
     - Diamond chain: `16` sequential diamonds feeding one join parameter finish well inside the cap with the deduplicated reverse-postorder worklist (Neon R4-3).
   - **4k (Raw literal normalization, Sol R4-1)** `[Wave 4A-1; all 4 targets]`: synthetic AIR-L fixtures fed to BOTH the unboxer and the validator, plus fast/slow parity.
     - Every 4k fixture is injected directly as the leaf pass input `fn-pre` (Section 3.1 Step 2), after the module optimizer, so upstream constant transforms cannot rewrite it first (for example `xa-air-opt-l-emit-udivrem-sr`, `src/xa_air_opt_airl_a.aln:429-438`, strength-reduces `l.udiv` by a constant; Sol R5-4).
     - Signed view at `2^63`: `(l.lt (i 9223372036854775808) (i 0))` folds to `true`, and `(l.ge (i 9223372036854775808) (i 0))` folds to `false`.
     - Unsigned view at `2^63`: `(l.ugt (i 9223372036854775808) (i 9223372036854775807))` folds to `true`; `(i -1)` and `(i 18446744073709551615)` get identical `(S, U, Z)`.
     - The zero word at `2^64`: `(l.eq (i 18446744073709551616) (i 0))` and `(l.ult (i 18446744073709551616) (i 1))` fold to `true`, and `(i 18446744073709551616)` has `Z = true`.
     - W1 rejection: `(l.udiv x (i 18446744073709551616))` gets NO `nz` attribute in either checker (normalized divisor `0`), so its selector `rt_div_zero` call survives and the MIR verifier declines the clone.
     - W1 acceptance on AArch64, one positive per materialization path of `xa-be-a64-emit-imm64-onto` (`src/xa_be_a64.aln:1141-1162`): a divisor such as `0x123456789` (a `movz` plus `movk` chain) and a bitmask divisor such as `0x00ff00ff00ff00ff` (single `orr rd, xzr, #bitmask`).
     - Negative-normalized `movn` positives (Sol R6-2), each fed as a signed `l.sdiv`/`l.srem` divisor: `-1` (single `movn rd, #0`, the `val >= -65536` arm at `src/xa_be_a64.aln:1144-1145`) and `~0x1234` (word `-4661`, single `movn rd, #0x1234`);
       and `0xffffffff12345678` (two `0xffff` chunks and no bitmask, so a `movn` plus `movk` chain through the inverted loop at `src/xa_be_a64.aln:1159`).
       Each gets `nz`, passes MIR check (a) with the evaluated 64-bit value equal to `u`, and returns slow-path-identical quotients and remainders.
     - Boxing stays separate: `(h.const (i 1152921504606846976))` (`2^60`) is out of fixnum range and is never treated as the word `2^63`.
5. **Theorem 2 rejection and prefix rules** `[Wave 4A-1; all 4 targets]`:
   - `(ffi-write-i32 out 0 1)` followed by unguarded `(ffi-read-u8 p2 0)` MUST decline cloning (`touched-effect == true`).
   - `(ffi-read-u8 p1 0)` followed by unguarded `(ffi-write-i32 out 0 v)` MUST decline cloning.
   - FP op (`l.fdiv`/`l.fcmp` on NaN) followed by an unguarded `ffi-read-u8` MUST decline cloning (MXCSR/FPSR safety).
   - A self-tail loop whose body stores and whose `entry`-block guard is unguarded on the next iteration MUST decline (the real backedge propagates `true` into `entry` past the synthetic `false` edge).
   - `l.popcnt` in a prefix, a feature-gated or SIMD MIR instruction in a prefix range, and a Win64 Tier-2 frame with `N > 3968 B` (`N > 1024 B` since Wave 4F-3) MUST decline Tier 2.
   - Hot non-cold `call.rt` (`(u64->int x) -> int`) MUST decline cloning (zero hot-bail regression).
6. **Out-of-range write values** `[Wave 4A-1; all 4 targets; Win64 bail arms Tier 2 with --win64-leaf-tier2]`: `ffi-write-u8` with `-1`/`256` and `ffi-write-i32` with `-2^31 - 1`/`2^32` MUST bail out cleanly and trap `"FFI: integer out of range\n"`.
7. **Signed/unsigned 64-bit & 32-bit boundaries, split by legality (Sol R1-4):**
   - **7a (compile-time rejection)** `[Wave 4A-1; target-independent, run on x86-64 SysV]`:
     - An `export-c` pairing C `u64` with a narrow Alien `(a i64)` parameter, and C `u64` with a narrow Alien `-> i64` return, MUST fail compilation (`xa-ffi-alien-type-compat-p`, `src/xa_ffi_abi.aln:183-204`, applied at `:678-683` and `:744-753`).
     - Under `--strict-c-abi`, C `i64` with Alien `(a i64)` MUST also fail (`src/xa_ffi_abi.aln:652-656`).
   - **7b (runtime overflow at `2^60`)** `[Wave 4A-1; all 4 targets]`:
     - WITHOUT `--strict-c-abi`, the legal pairing C `i64` <-> Alien `(a i64)` called with signed input `2^60` MUST fail the `tagged-61-signed` entry gate in `c-sym` and decline to `xa_lf_slow_<c-sym>` (zero fast-clone entries, asserted by the debug counter).
       It must produce exactly the trap of a direct forced-slow call (`rt_d_msg_i64ovf` from the narrow guard), never a fast-body overflow and never `raw-u64-mod` (Sol R2-2).
     - A legal C `i64` return paired with an Alien `-> i64` narrow return guard, whose body produces BigInt `2^60` from an in-range input (e.g. `(+ x 1)` at `x = 2^60 - 1`): the fast clone takes its pre-effect `l.add.ovf` bailout (Tier 2 on every target, Win64 with `--win64-leaf-tier2`), and the result equals the forced-slow trap.
   - **7c (raw boundaries)** `[Wave 4A-1; all 4 targets]`:
     - `ffi-read-u64-be` reading `0x8000000000000000` into `-> i64`/`-> int` MUST trap `rt_err_i64raw_ovf` (`src/xa_air_rt_core.aln:67`), while `-> u64` returns `0x8000000000000000ULL` on the fast path.
     - Mixed-signedness joins and `i32`/`u32` boundary values (`-2^31 - 1`, `-2^31`, `2^31 - 1`, `2^31`, `2^32 - 1`, `2^32`) are differentially tested against the general trampoline.
8. **Full-range `raw-u64-mod` parity** `[Wave 4A-1; all 4 targets]`:
   - `{0, 1, 2^60 - 1, 2^60, 2^63 - 1, 2^63, 2^64 - 1}` through C `u64`, AND the bit-equal C `i64` patterns (`-1`, `-2^63`, ...) through C `i64`/`int` with Alien `int`, produce bit-identical results with zero BigInt allocations on the fast path.
   - Fallback `tagged-60-unsigned`/`tagged-61-signed` params with fixnum uses retain fast leaf speed.
9. **Division & overflow edge cases (Sol R1-7)** `[Wave 4A-1; all 4 targets]`, each a separate case:
   - Numerator truncation: `0x100000000 / 1` via `u64-div` returns `0x100000000` (a stale `u32` would return `0`).
   - Low-word-zero divisor: `x / 0x100000000` returns `x >> 32` and MUST NOT trap or raise `#DE`.
   - **Signed-overflow selector fixture (Sol R4-3, Opus R4-3, Sol R5-4):** it is not a source export: `fx/` unpacks 61-bit operands (`src/xa_air_lower_h2l.aln:1301-1318`), so no source arm can produce a raw `INT64_MIN` dividend. It runs at two levels:
     - **Selector hook (Sol R6-2):** a bare raw `l.sdiv`/`l.srem` whose two `i64` operands `a` and `b` are function parameters, i.e. dynamic runtime inputs and never immediates, with the division behind a surviving `(br (l.ne b (imm-i 0)) div zero)` W2 test, is fed straight to
       both selectors and the MIR verifier in `xa-be-{x64,a64}-leaf-selftest`.
       So the selected MIR keeps a real conditional branch on the dynamic divisor, and the MIR W2 check binds that branch, not a constant.
       The selftest then runs the selected code with the runtime inputs `a = INT64_MIN`, `b = -1` (quotient `INT64_MIN`, remainder `0`) and `b = 0` (the zero edge). It has no `ret` provenance and is never a leaf candidate.
     - **Full replay:** a synthetic `fn-pre` with two C `u64` (`raw-u64-mod`, R11) parameters `a` and `b` first routes EACH through its own `rt_w1d_val_to_low_u64` unbox diamond (the `xa-word-u64-unbox-op` shape, `src/xa_comp_word.aln:2328-2361`), giving join words `wa` and `wb` (Sol R6-2).
       Only those words are tested and divided: a surviving `(br (l.ne wb (imm-i 0)) ok z)` W2 test whose cold arm `z` is a pre-effect `(trap (sym div0))`, then `(l.sdiv wa wb)`/`(l.srem wa wb)`, boxed with `rt_w1d_u64_to_val` for a C `-> u64` return (R5).
       Each R11 transaction collapses its parameter's diamond (R4), so the replay exercises R11, R4, R1, R9, R5, and R6 together.
       It replays to exact `ref == lfn-unpriv`, passes the MIR verifier, and returns `0x8000000000000000` for the quotient and `0` for the remainder of `0x8000000000000000` by `0xffffffffffffffff`.
       Its expected tier follows the final MIR (Tier 2 while the `div0` bailout jump survives, on Win64 with `--win64-leaf-tier2`), and `b = 0` bails to the forced-slow trap.
   - **Pre-effect `div0` through two-argument C exports (Opus R3-3, Sol R4-3):** the divisor `0` is passed at RUN TIME, never as a source literal.
     - `div_scalar` is `(def div-scalar ((a i64) (b i64)) -> i64 (fx/ a b))` exported as `((a i32) (b i32)) -> i64` under the full Section 6.1 flags, or as `((a i64) (b i64)) -> i64` WITHOUT `--strict-c-abi`; both build in the v5 spike (`div9.aln`, `div9_ns.aln`).
     - C `i64` (and C `int`, which normalizes to C `i64`) with Alien `(a i64)` is rejected under `--strict-c-abi` (`src/xa_ffi_abi.aln:652-656`), so neither is used there.
     - `udiv` is `(def udiv ((a int) (b int)) -> int (u64-div a b))` exported as `((a u64) (b u64)) -> u64`.
     - Called with `b = 0`, both ARE selected as Tier 2 on SysV, Android, AArch64, and Win64 (Win64 with the Wave 4F-3 `--win64-leaf-tier2` opt-in). Their zero check lowers to a cold `(trap (sym div0))` before the division with no `NON_PRE` op ahead of it (`div.O2.airl:8932-8941,9042-9051`).
     - Theorem 2 rewrites it to `(trap "leaf_bail")`; at run time they bail and trap `"Division by zero\n"` (`src/xa_air_rt_core.aln:36`), never `SIGFPE`.
   - **Guarded `div_g`, tier from the final MIR (Opus R4-3, Neon R5-1):** `(if (fx= b 0) -1 (fx/ a b))`, exported like `div_scalar`, keeps a redundant `(l.ne l_3 (i 0))` on the false edge of `(l.eq l_3 (i 0))` (`div.O2.airl:8970-8981`).
     - An interval cannot exclude an interior `0`, so in AIR-L its cold `div0` trap stays as a pre-effect `(trap "leaf_bail")`, and the surviving `els_1` test is the AIR W2 witness. It returns `-1` for `b = 0`.
     - On x86-64, `xa-be-x64-peep-arm-5` knows `l_3`'s register is nonzero from `body_0`'s `test; je thn_0` and folds `els_1`'s branch.
       The v5 spike `div9.o` `xfn_2` is evidence only that the redundant branch is ABSENT: after `body_0`'s zero test (`0x2836`, `je 28a2`, whose target is the normal `-1` return), the next zero test is the division's own (`0x2849`, `je 2914`), and no branch tests the folded condition (Opus R6-3, Sol R7-2).
       It shows no block to be unreachable: no branch targets the `div0` block at `0x28f7-0x2912`, but it directly follows the cold type-error path entered from `0x2830` (`call rt_err_i64_val` at `0x28f0`, `pause` at `0x28f5`), so the sweep's fallthrough rule gives it an edge unless that call is separately known not to return.
       Block removal is therefore tested on the final clone MIR (whose stream differs: a clone holds no `call`): the unreachable-MIR sweep of Section 3.4 must drop every block unreachable from the clone entry BEFORE the tier choice, so no dead bailout jump can survive into it.
     - Expected outcome per target: Tier 1 when no `.Lleaf_bail_div_g` jump remains after the sweep (the stub is not emitted; the MIR W2 witness is `body_0`'s surviving `test; je`), on Win64 too; Tier 2 only if such a jump remains (on Win64 with `--win64-leaf-tier2`).
     - The gate asserts that the leaf record matches that final-stream fact, so the expected tier is never hard-coded from AIR-L.
   - Post-effect `div0`: a divisor read from memory and used unguarded DECLINES cloning (its zero-check trap follows a foreign load) and traps identically on the general trampoline.
   - MIR division negatives: the Section 3.4 synthetic MIR fixtures (changed divisor register, changed `rax`/`rdx` after `cqo`, a branch bypassing the overflow guard, an edge bypassing the zero test, an AArch64 divisor rewritten after `cbnz`) are rejected by the MIR verifier before execution.
   - **Static reaching-flag negatives (Sol R1-7, Neon R5-1):** the Section 3.4 (d) fixtures are rejected statically BEFORE execution: a flag-clobbering op between each witness compare and its branch (x86-64 `EFLAGS`, AArch64 `NZCV`), a merge edge entering between them, a `w`-width W2 test, and a W1 constant whose word is `0`.
     - A variable-count shift (`shl-rcl`, `shr-rcl`, or `sar-rcl`) on an unrelated GPR between a W2 `test` and its `je` (the divisor's reaching definition intact), the same between each overflow `cmp` and its `jne`, and an unknown opcode there.
     - On AArch64, a `tst-bm` and, separately, a `tst-bm0` on an unrelated register between the witness `cmp xN, #0` and its `b.ne`: both write `NZCV`, so the literal non-writer list of Section 3.4 rejects them (Sol R6-1, Neon R6-3, Opus R6-2).
   - **Post-peephole positives (Neon R5-1):** the final x86-64 MIR of `div_scalar` and `div_g` must be ACCEPTED with the renamed guard `cmp r_div, -1` / `cmp r_num, r_min` (the v5 `div9.o` shows `cmp $-1, %rsi` and `cmp %rdx, %rdi`).
     - Also accepted: a W2 zero test elided after a `xa-be-x64-lv-zs-src-p` producer (`sar $0x3, %rsi; je`, as in `div9.o` `xfn_3`), and a constant dividend `0` materialized as `xor eax, eax`.
   - **`u32` strip:** a `u64-div` and a `u64-rem` fixture each carrying an inherited `(attr u32 t)` lower at full width with the attribute stripped (today's selectors honor it only for unsigned quotients, Section 3.4).
   - `fx/` floor rounding (`-7 / 3 == -3`) and pre-/post-effect `add/sub/mul` overflow match baseline exactly.
10. **Wave 4A-2 & Wave 4A-3 edge cases:**
    - **Splicing** `[Wave 4A-2; all 4 targets]`: transitive `call -> tailcall` (verifying post-call code in the wrapper runs), self-loop to `entry`/`body_0`, `call.u`/`tailcall.u`, zero-`ret` helper pruning, multi-value and `(ret-guard ...)` rejection, cap-widening rejection, and edge-argument preservation on backedges.
    - **Stack args `7..10`** `[Wave 4A-3; SysV, Android, AArch64; Win64 (Tier 2 with --win64-leaf-tier2)]`:
      - Mixed GPR/FPR overflow, Win64 positional slots `>= 4` above shadow space, and Apple ARM64 packed `i32`/`bool` stack pairs.
      - A C `u64` stack argument on the `tagged-60-unsigned` arm (`2^60 - 1` fast, `2^60` slow), and bailout preserving unmodified stack args.
      - The Tier-2 bailout arms pass the MIR verifier only through the Section 3.5 caller-stack load exception; synthetic MIR negatives with a stack-argument load after the first body store, at an unclassified slot, at a wrong width, or with a store to a caller slot are rejected (Sol R2-6).
      - **x86-64 signed stack `i32` (Sol R5-3, Opus R5-3):** a SELECTED SysV/Android leaf whose 7th C argument is `i32`, called with `-1`, `-5`, `INT32_MIN`, and `INT32_MAX`, returns slow-path-identical results through the `mov-rm32` + `movsx-rr` pair.
        Its Tier-2 variant takes a pre-effect bailout after that load and returns the same value from `xa_lf_slow_<c-sym>`. MIR negatives: a lone `mov-rm32`, a `movsxd` from a different register, and an instruction between the pair are each rejected.
      - **x86-64 spilled `raw-f64` pair (Sol R10-2):** positive: a Tier-2 MIR prefix whose stack `raw-f64` argument has a spill home, with its entry copy produced by calling `xa-be-x64-load-tier2-params` itself, passes the Section 3.5 caller-stack exception through the exact `r11` pair ahead of a pre-effect bailout.
        A SysV `k = 2`, `N = 96` variant with two spilled `raw-f64` arguments (two back-to-back `r11` pairs), one homed at the bottom of the allocation (`[rbp - 112]`), also passes (Sol R10-2, Neon R11-1, Opus R11-1).
        MIR negatives: the same pair storing to a different argument's spill slot, to a temporary slot, to a `<cs>` save slot of that `k = 2` frame (`[rbp - 8]` or `[rbp - 16]`), or to `[rbp - 120]` below the allocation,
        and the pair with an instruction between its halves or a jump landing on its store, are each rejected. The Wave 4A-3 Win64 `leaf_f64_sum8` audit admits the same pair (Test #15a).
11. **Callee-saved, XMM/FPR, and bailout canary stress** `[Wave 4A-1 frameless/framed, Wave 4A-3 stack args; all 4 targets; Win64 bailing arms only after the gate]`:
    - C harness checking ALL callee-saved GPR/FPRs (`rbx, rbp, r12..r15` SysV; `rbx, rbp, rdi, rsi, r12..r15, xmm6..15` Win64; `x19..x30, d8..d15` AArch64).
    - Mixed GPR/XMM/stack raw-arg restoration across frameless, framed, `l.memcpy` (Win64 `rdi`/`rsi`), and Tier-2 bailing leaves.
    - AArch64 additionally asserts zero stores below `sp`, with a signal delivered at every prologue/epilogue PC.
    - **Win64 128-bit XMM preservation (Neon R9-1):** the Win64 harness fills BOTH 64-bit halves of each of `xmm6..xmm15` with distinct patterns before every leaf call and compares all 128 bits after it, on framed leaves whose MIR uses XMM lowering temporaries and, in Wave 4A-3, on `leaf_f64_sum8`.
      A Win64 negative compiles a spilling `f64` leaf with the picker forced back to `(15 14 0 1 2 3)`; its MIR names `xmm15`, so the Section 3.3 check rejects it and the export keeps its general trampoline.
12. **Unwind, Mach-O, and `-g` invariance** `[Wave 4A-1; per format]`:
    - Exact executable-section bytes AND canonical relocation tuples `(offset, use class, canonical target)` (Section 6.3 (c)) identical between `-O2` and `-O2 -g`, per artifact: ELF x86-64 (SysV, Android), ELF AArch64, COFF x86-64, Mach-O arm64 (Sol R1-19).
      On Mach-O arm64 the two builds' manifest relocation identities and predicted `BRANCH26` target symbols are also equal (Section 3.6, Sol R10-1), and so are their verified atom partitions: root offsets, and each defined text symbol's offset, owning root, role, and binding-aware manifest identity (Sol R11-1).
    - **COFF `-g` positive (Sol R7-1, Neon R7-1):** on the Win64 `-O2 -g --lib` object of a selected kernel, `.alienlf` is the LAST section (number `15`), sections `7..14` are `.debug_abbrev`..`.debug_str` in order, and their section symbols are symbol indices `12..26`.
      - Every `IMAGE_REL_AMD64_SECREL` relocation names the section symbol of its intended target, checked with `llvm-readobj --relocations --symbols` against the field it patches: in `.debug_info`, the CU abbrev offset names `.debug_abbrev`, `DW_AT_stmt_list` `.debug_line`, `DW_FORM_strp` `.debug_str`,
        `DW_AT_ranges` `.debug_ranges`, and location-list offsets `.debug_loc`; `.debug_aranges` CU offsets name `.debug_info`; `.debug_frame` CIE pointers name `.debug_frame`. Every `IMAGE_REL_AMD64_ADDR64` names `.text` (symbol `0`).
      - `llvm-dwarfdump --verify` reports no errors, and the text, metadata, and SEH assertions of this test still hold. A writer that placed `.alienlf` ahead of the DWARF sections would fail this arm (symbol `12` would name `.alienlf`).
    - The leaf metadata section (`.note.alien.leaf`, `.alienlf`, `__ALIEN,__leaf`; Section 6.3) is byte-identical between `-O2` and `-O2 -g`, and each `-g` post-pass keeps it; the gate passes on both objects.
    - ELF `-g` (x86-64 and AArch64): `readelf --debug-dump=frames` rows checked against the frame-layout descriptor at EVERY prologue and epilogue PC (normal AND bailout), plus live `gdb bt` register recovery with breakpoints at each of those PCs across `c-sym`, `xa_lf_fast_<c-sym>`, and `xa_lf_slow_<c-sym>`.
    - Per-PC epilogue rows: on x86-64 the row at the `ret`/`jmp` PC has CFA `rsp + 8` AND an explicit `DW_CFA_same_value rbp`, so `gdb` recovers the caller's `rbp` there; on AArch64 the `ret`/`b` PC still uses the post-`ldp` row, and `DW_CFA_restore_state` first applies at the next PC.
    - **Resolved register rules, not opcode presence (Sol R1-9):** for BOTH `.debug_frame` and `.eh_frame`, the test resolves the full CFI table (`readelf --debug-dump=frames-interp`, cross-checked by `llvm-dwarfdump --debug-frame`) at the normal `ret` PC AND the bailout `jmp`/`b` PC.
      - At each, `rbp` and every `<cs_i>` (x86-64) or `x29`, `x30`, and every `<cs_i>` (AArch64) must resolve to `same_value` (`s`), never undefined, unspecified, or a stale `CFA - n` offset; a `gdb` breakpoint there must read the caller's register values.
    - **Pre-save and odd-save PCs (Sol R5-2):** the same resolved-rule check runs at the entry PC of `c-sym` and of `xa_lf_fast_<c-sym>` and at every PC before each register's first save: every tracked register resolves to `same_value` from the initial FDE rows, not from a CIE default.
      - An AArch64 fixture with an odd callee-save count (for example `x19`, `x20`, `x21`) is checked at every prologue PC, at the PC after `stp x21, xzr`, after `ldp x21, xzr`, and at BOTH the normal `ret` and the bailout `b` exits.
      - `x21` has an offset rule exactly while saved and `same_value` elsewhere; no rule ever names `xzr`; and the MIR shows no `stur`/`ldur` `<cs>` save or restore.
    - **Metadata-gate self-tests per format (Sol R1-19, Neon R6-1, Opus R6-4):** on ELF, COFF (including a frameless leaf with no `.pdata`), and Mach-O, the Section 6.3 gate MUST FAIL on each synthesized object below, built by doctoring the metadata section or the text bytes of a real selected or declined kernel:
      - a truncated `fast_len`, and separately a truncated `slow_len` and `c_len`, ending on an interior instruction boundary so that a bailout `jmp`/`b` or an ordinary instruction falls into the following gap;
      - an end that splits an instruction (`c_off + c_len`, `fast_off + fast_len`, or `slow_off + slow_len` inside an instruction);
      - an interior offset substituted as an end, including one placed exactly at an interior local symbol injected into the trampoline (the dropped tail is reached from the kept prefix by fallthrough or a branch, so the gap, terminator, or ownership check fails);
      - a disconnected fast body: `c-sym` always jumps to `slow_off` while a valid but unreachable fast body sits at `fast_off`;
      - an erroneously emitted private body on a declined record: a `noop_alloc` object whose record says tier `0` but whose text also holds an `xa_lf_fast_noop_alloc` body (found by name on ELF and COFF, and through the twin ELF serialization on Mach-O), placed both unreachable and reachable from `c-sym`;
      - non-fill bytes in a gap (an `int3`/`brk`, a `ret`, a hidden `jmp`, or a zero-byte gap that `c-sym` falls through on x86-64), an orphan record, a missing record, two records with the same name, a record whose `c_off` differs from the global symbol, and a malformed header.
      - Positive controls: the same kernels undoctored, with real nonzero alignment fill between the bodies (x86-64 `align16` NOPs, AArch64 `align32` `nop` words), MUST pass, and the existing Mach-O `ld64` dead-strip / link-execute test still runs on the same objects.
      - A selected single-export x86-64 object (a standalone `leaf_f64_id`), whose slow range is followed directly by the local helper `__xa_x64_tramp_tc_save` that it calls, MUST pass the slow-range ownership rule (Opus R7-3).
    - **Mach-O canonical relocations, inventory, and atom roles (Sol R1-19):** both `-O2` and `-O2 -g` Apple objects.
      - Positive: a selected kernel's real Apple guard (its three `adr-lbl` `ADRP`+`ADD` page pairs against local data and BSS symbols) yields the same canonical targets on the twin and on Mach-O, including under `-g`, which shifts the BSS symbol values.
      - Positive: the `-O2 -g` `noop_alloc` object passes, although its trampoline calls the local body `xfn_1`, which `-g` renames to `_<source-name>` (a referenced renamed local).
      - Negatives, each leaving every `__text` byte and relocation unchanged: an extra Mach-O-only local at an existing text offset (relocation symbol indices renumbered so the object stays well formed), a deleted Mach-O local,
        a local moved to another section, `N_ALT_ENTRY` cleared on the `xa_lf_fast_<c-sym>` symbol, and `N_ALT_ENTRY` set on the global `_<c-sym>`. Each MUST fail.
      - **Role-predictor positives (Opus R8-2, Neon R8-1, Sol R1-19):** the predictor run on the hand-built bundle of `tests/multi_target/ws4_macho_test.aln:313-320` must reproduce every assertion at `:326-340`:
        roots `0`, `16`, and `20`; the `bl` at offset `4` to the candidate at `16` left unmerged, with one `BRANCH26` at `r_address` `4` against `_fn_helper`; `N_ALT_ENTRY` on `L_intra` and `d_off8`; and the `__data` anchor at `n_desc` `0`.
        A real Apple export object must pass with the co-located pair at each `c_off`: the global `_<c-sym>` at `n_desc` `0` and its local alias `l_xa_<i>` at `N_ALT_ENTRY`. Swapping those two `n_desc` values, with text and relocations unchanged, MUST fail.
      - **Backward-span and global-only `BRANCH26` positives (Opus R9-2, Sol R1-19):** two hand-built bundles in the style of `ws4_macho_test.aln`, each predicted exactly and written by `xa-obj-macho-emit` with the predicted roles and relocations:
        - a backward `b.cond` from `pc` to an earlier `t` that crosses a candidate in `(t, pc]` merges it, so that candidate is `N_ALT_ENTRY` (the span is `[min(pc, t), max(pc, t)]`);
        - a global `_g` at an offset with no anchor or local, merged by a span (so `_g` is `N_ALT_ENTRY`), reached by a `bl` from another atom: the writer's `BRANCH26` names `_g`, the first global there (`src/xa_obj_macho.aln:655`).
          Compiler-built AArch64 bundles never reach this case, because every text global is also recorded as a local (`src/xa_be_a64.aln:1821-1833`).
      - **Inventory negatives (Sol R1-19, Opus R8-2):** each MUST fail, with `__text` and `.text` unchanged and every relocation unchanged in canonical form (symbol indices renumbered where an entry is added or dropped):
        - renaming the twin's `xa_lf_fast_<c-sym>` in its `.strtab` (same length, same symbol position, manifest unchanged), and separately dropping or adding a twin `STT_SECTION` entry;
        - changing the twin's `xa_lf_slow_<c-sym>` (and separately `c-sym`) from `STT_FUNC` to `STT_NOTYPE` in `st_info`, with name, binding, section, and value unchanged (Sol R1-19);
        - spelling a Mach-O local `_<name>` when it is not an `xfn*` text function, or is one with no matching user `DW_TAG_subprogram`, or when `_<name>` collides; and leaving a renamable `xfn*` slot of a `-g` object as `l_xa_<j>`;
        - **flag-only (Sol R10-3, Sol R11-2):** `N_WEAK_REF` (`0x0040`) set in the `n_desc` of one undefined Mach-O symbol, separately `N_PEXT` set in the `n_type` of a defined `_<c-sym>` (`0x0f` to `0x1f`), and separately `MH_SUBSECTIONS_VIA_SYMBOLS` cleared in the Mach-O header `flags`, every other byte unchanged.
      - **Relocation-field negatives (Sol R8-2), text, symbols, and inline addends untouched:** each MUST fail.
        - COFF: one guard RIP-relative relocation's type changed by one (`REL32` to `REL32_1`, or `REL32_1` to `REL32`), which would move the linked target by one byte;
        - Mach-O: `r_pcrel`, `r_length`, or `r_extern` flipped on a guard `PAGE21` or `PAGEOFF12` or on a synthesized `BRANCH26`; an `ADDEND` with no partner; and a nonzero `ARM64_RELOC_ADDEND` inserted before a guard `PAGE21`;
        - **Redundant zero `ADDEND` (Sol R8-2):** an `ARM64_RELOC_ADDEND` with payload `0` inserted directly before a guard `PAGE21`, and separately before its `PAGEOFF12`, at the same `r_address`. It obeys every field rule and leaves the canonical target unchanged, and fails
          only because the writer emits an `ADDEND` iff the addend is nonzero;
        - **Misaligned scaled `PAGEOFF12` (Sol R8-2):** on the 8-byte `adr-ldr-x` load of `rt_val_t` that a slow range emits for a `bool` parameter (`src/xa_be_a64_prog_b.aln:1682`; `a64-ldst64-lo12`, `src/xa_be_a64.aln:1814`), as in Test #15b's `bool identity(bool)`, both
          addends raised by `4` in the Mach-O object, the twin, and the manifest,
          so all three agree on a canonical target `4 mod 8`; it fails the access-width alignment rule that both writers enforce (`tests/multi_target/ws4_macho_test.aln:256-260`).
        - **Shifted `ADD` (Sol R8-2):** on the real Apple guard's `adr-lbl` pair, the `ADD` word's `sh` bit set (`0x91000000` to `0x91400000`) in BOTH the Mach-O `__text` and the twin `.text`, manifest unchanged, so the twins still agree outside the relocated field; it fails the 64-bit unshifted `ADD` rule of Section 6.3 (c).
      - **One-byte `PAGEOFF12` positive (Sol R8-2, Neon R10-L3):** a hand-built bundle in the style of `ws4_macho_test.aln` holding its 8-byte load at addend `16` and its `ldrb` pair at addend `1` against one data label (`tests/multi_target/ws4_macho_test.aln:466,469`), written as Mach-O, twin, and manifest,
        MUST pass field validation, the alignment rule, and explicit relocation identity: the `ldrb` target is odd, because the 8-byte load forces the label to be 8-aligned, and access size `1` has no alignment requirement.
      - **Relocation target identity (Sol R1-19):** with the manifest and the twin unchanged, both Mach-O page relocations of a slow wrapper's catch-label `adr-lbl` (`src/xa_be_a64_prog_b.aln:1884`) are rebased onto the local of a text symbol in a different atom (the previous export's `c_off` alias)
        with a compensating `ADDEND`, so the effective offset and use class are unchanged; it MUST fail, because `r_symbolnum` no longer projects the manifest's target symbol.
      - **Cross-build identity negative (Sol R10-1):** the `-O2 -g` build of the same object is regenerated with that rebinding and compensating addend made in its bundle before writing (a harness-only edit), so its Mach-O object, twin, and manifest agree and its own per-build checks pass, as do the `-O2` build's;
        both builds keep identical executable bytes and canonical tuples, and the cross-build `-g` comparison (Section 3.6) MUST fail on the changed manifest target symbol.
      - **Cross-build atom-partition negative (Sol R11-1):** outside every export's recorded ranges, both builds hold a helper root `R`, a `ret`, a `nop`, and a local `T` reached by a `bl` from an earlier atom, so the `nop`'s fallthrough span keeps `T` `N_ALT_ENTRY` in `R`'s atom.
        The `-O2 -g` bundle alone adds an unreferenced local at the `nop`, a new root behind the `ret`, so `T` moves to that atom while staying `N_ALT_ENTRY`, with identical bytes, canonical tuples, and relocations (the synthesized `BRANCH26` still names `T`).
        Both builds' per-build checks pass, and the cross-build atom-partition comparison (Section 3.6) MUST fail.
      - **Two-export Apple arm (Sol R8-1):** a small `--lib` object with two distinct selected exports, `E1` emitted before `E2` (for example `add1_int_pure` and `read_u8`), at `-O2` and `-O2 -g`:
        - the decoded `xa_lf_slow_E1` holds `b.lo` (`b.cc`) to `.+8` followed by `b rt_err_catch_depth` carrying a synthesized `BRANCH26`, and both `_E1` and `_E2` are primary (`n_desc` `0`) in the written object and in the prediction;
        - a C host referencing ONLY `E2` links with `clang -Wl,-dead_strip` (`ld64`): the image keeps `_E2` and the exact relocation-masked bytes of `E2`'s three ranges, and drops `_E1` and the bytes of `E1`'s guard;
          the host's FIRST call of `E2`, before `alien_lib_init()`, takes the slow arm through lazy initialization (Test #14), and its later calls take the fast arm, so no second symbol is referenced or rooted (Sol R9-1);
        - **Negative control, re-emitted (Sol R9-1):** the Test #12 harness compiles the same source with the form at `src/xa_be_a64_prog_b.aln:1901` left as today's `(bcond "cs" "rt_err_catch_depth")` (a harness-only emitter parameter, unreachable from the CLI),
          and writes the Mach-O object, the twin, the manifest, and the metadata afresh, so every relocation and extent is regenerated rather than two words patched over a stale `BRANCH26`.
          The predictor and the writer MUST both give `_E2` `N_ALT_ENTRY`, and the gate MUST fail on exactly the rule that every record's global at `c_off` is primary.
    - Win64 COFF: `llvm-readobj --unwind` showing `FrameRegister = 0` and no `SET_FPREG` for `N > 0` leaves, unchanged `SET_FPREG` records for regular Alien functions, AND the live Windows `RtlVirtualUnwind` check at EVERY prologue and epilogue PC (the Win64 Tier-2 gate, passed in Wave 4F-3 by `bench/leaf_cabi/win64_unwind_live.py`, Section 7.7).
      - **`N == 0`, `k == 2` positive (Sol R8-3, Neon R9-2, Opus R9-1):** a Win64 Tier-1 framed leaf with no allocation and two saves (for example an `l.memcpy` fixture with no spill, pushing `rdi` and `rsi`, Section 3.6) passes the `.pdata` rule.
        Its `llvm-readobj --unwind` shows `PUSH_NONVOL reg=RBP` at offset `1`, the two `PUSH_NONVOL` at `5` and `6`, `SET_FPREG reg=RBP` at `6`, `SizeOfProlog` `6`, and header `FrameRegister` `RBP` and `FrameOffset` `1`,
        and the live `RtlVirtualUnwind` check recovers the caller frame at every prologue PC (`0`, `1`, `4`, `5`, `6`) and every epilogue PC.
      - **COFF `.pdata` negatives (Sol R8-3):** each MUST fail the Section 6.3 `.pdata` rule, and the undoctored objects pass:
        deleting the `RUNTIME_FUNCTION` of a selected kernel's `xa_lf_slow_<c-sym>`, and of the `xa_lf_fast_<c-sym>` of a framed Tier-1 Win64 leaf of Test #11; advancing either record's `BeginAddress` by one byte (its `.pdata` inline value `+ 1`);
        adding a record over a frameless `c-sym` range; and moving one `UNWIND_CODE` offset by one.
        - **Operands and targets (Sol R8-3):** on the `k == 2` positive, moving `SET_FPREG` to offset `4` (the end of the `mov`); changing the header `FrameRegister` or `FrameOffset`; setting a nonzero reserved `OpInfo` on the `SET_FPREG` code slot (`src/xa_obj_coff.aln:140-156,232-249`); changing a `PUSH_NONVOL` register;
          on an `N > 0` leaf, changing the `ALLOC` size by `8`; retargeting a `BeginAddress` or `EndAddress` relocation to the `.xdata` section symbol; and pointing an `UnwindData` relocation at `.text`, past the end of `.xdata`, or inside another `UNWIND_INFO`.
    - Mach-O ARM64: `N_ALT_ENTRY` / `ld64` dead-strip test under `MH_SUBSECTIONS_VIA_SYMBOLS`, `x18`/`x28`/`d8..d15` non-use, and 16 B `sp` alignment check.
      - The same link checks that the leaf metadata section changes no atom: the object's text symbols, their `n_desc` values, and the synthesized `BRANCH26` relocations equal those of the same object written without the section, and the linked image's `__TEXT,__text` is unchanged and carries no `__ALIEN,__leaf` bytes.
13. **Multi-threaded error isolation & Wave 4B reentrancy stress**, applicability stated PER ARM (Sol R2-2):
    - **13a (8-thread isolation)** `[Wave 4B-1; all 4 targets]`: 8 concurrent C threads (implicit per-thread attach) mixing framed `c-ptr`/`u64` leaves, intentional `NULL` traps, and intentionally outstanding per-thread errors (verifying per-thread isolation). Assert
      `rt_lib_err_active == 0` strictly AFTER all threads explicitly clear or detach.
    - **13b (nested callbacks)** `[Wave 4B-1; all targets with callback support]`: nested C callbacks with live catch frames and temp FFI cleanup buffers, with outer sandbox modes `0`, `1`, `3`.
    - **13c (actor arms)** `[Wave 4B-1; POSIX targets only: x86-64 SysV, Android, AArch64 Linux/Android/Apple]`: runtime-owned actor threads calling exports (Win64 `rt_pal_spawn_thread` returns `-ENOSYS`, `src/xa_air_rt_pal_win.aln:513-519`).
    - **13d (FSGSBASE on/off)** `[Wave 4B-1; x86-64 Linux gs: only]`: the same 8-thread run with FSGSBASE enabled and disabled.
    - **13e (mixed `gs` + `r15` coexistence)** `[Wave 4B-2; x86-64 Linux only]`: the Section 4.2 two-library process, FSGSBASE on and off; correctness and isolation only.
    - **13f (`r15`-only syscall audit)** `[Wave 4B-2; x86-64 Linux only]`: the Section 4.2 dedicated `r15`-only process with FSGSBASE off under `strace`, asserting zero `ARCH_GET_GS`/`ARCH_SET_GS`.
    - **13g (counterfactual gate)** `[Wave 4B-1; arm (1) all 4 targets, arm (2) POSIX only, arm (3) all callback targets]`: the Section 3.2 gate arms (forced-slow body-entry witness, fast no-TC zero-attachment).
    - **13h (AArch64 staging, Sol R2-3)** `[Wave 4B-1; AArch64 Linux, Android, Apple]`: input GPR/FPR values that differ from the result registers, `x0`/`d0` results and error sentinels surviving ordinary and caught exits, and a mixed-bank overflow signature (9+ FP args with few GPR args, and the reverse).
14. **Exact lifecycle contract (`docs/MULTI-TARGET.md:417-423`)** `[Wave 4A-1; all 4 targets; stopping state POSIX only]`:
    - First eligible call before explicit `alien_lib_init()` routes via `xa_lf_slow_<c-sym>`, performs documented lazy initialization, and SUCCEEDS (subsequent calls hit the fast leaf).
    - Separately test (a) failed initialization -> `:on-error`.
    - (b) Busy shutdown (`EBUSY` `-1` with attached threads) on all targets, plus the intermediate stopping state `3` on POSIX targets only (Win64 `rt_lib_shutdown` has no such state, `src/xa_air_rt_pal_win.aln:1205-1227`).
    - (c) Post-terminal-shutdown rejection (`rt_lib_init_state != 1` -> `xa_lf_slow_<c-sym>` -> `:on-error`), under the documented host-quiescence contract (`docs/MULTI-TARGET.md:425-427`).
15. **Translation validator, per-`ret` return conversion, and post-splice qualification** `[Wave 4A-1 for 15a-15c (15a re-run in 4A-2), Wave 4A-2 for 15d; all 4 targets; Win64 Tier-2 arms Tier 2 with --win64-leaf-tier2]`:
    - **Full replay in 15a, 15b, and 15d (Sol R5-1):** each positive arm below runs the complete validator replay from `fn-pre` and asserts exact final `ref == lfn-unpriv` equality (signature, attributes, `used-eff`, and every block), then that `lfn` adds exactly `("no-tc" "noguard")`; a shape check alone never passes.
    - **15a (uniform return type):** for every POSITIVE Section 6.1 clone applicable to the current wave and target, `lfn-unpriv` has one AIR return type and passes `xa-air-v-verify-fn-opts2` and the validator (Sol R1-19). `u64_mix` replays through its two R11 transactions.
      - Wave 4A-1 runs it on `add1_int_pure`, `read_u8`, `write_i32`, `pkt_parse`, and `u64_mix`; Wave 4A-2 re-runs it adding `u64_hash_16` and `buf_diff_32`.
      - **`f64` arms, full replay plus selected fast/slow parity (Sol R5-1, Neon R6-2, Opus R6-1, Opus R7-1):** Wave 4A-1 also runs it on four `f64` exports. Each must be SELECTED (Tier 1) on all 8 native targets and replay to exact `ref == lfn-unpriv`.
        Each must also return bit-identical results on the fast call and on a direct forced-slow call of `xa_lf_slow_<c-sym>`:
        - `leaf_f64_id`, the new fixture `(def f64-id ((a f64)) -> f64 a)` exported `((a f64)) -> f64`: one R11 `raw-f64` transaction whose closure is the typed `h.check (kind f64)` entry guard
          (tag check, `h.refine` alias, header load through it, subtag check, and the join or threaded false edges into the cold `(trap (sym type))`) plus the `-> f64` `ret` (Neon R6-2, Opus R7-1);
        - `leaf_f64_add` (`f64+`, from `tests/multi_target/p7_leaf_export_parity_test.aln:40,65`): two R11 closures, each the parameter's `h.check (kind f64)` entry guard plus its payload read, the retained `l.fadd`, and one R5f box feeding the `ret`;
        - `leaf_f64_add_raw`, the new untyped fixture `(def f64-add-raw (a b) (f64+ a b))` exported `((a f64) (b f64)) -> f64`: one joint R11 batch over `{a, b}`, whose four checked-unbox false edges share the split `rt_b_f64_add` copies, the retained `l.fadd`, and one R5f box (Opus R7-1c);
        - `leaf_mix_4` (`(if c (f64+ a (f64 n)) b)`, `tests/multi_target/p7_leaf_export_parity_test.aln:52,76`): R11 on `a` (entry guard and payload read) and on `b` (entry guard and the `ret b` of `els_1`), the retained `l.cvt.f64.i64` and `l.fadd`, R7 on the `bool` `c`, and one R5f box feeding the separate `ret` of `thn_0`.
          At `-O2` the two arms return separately (`thn_0 (ret r9)`, `els_1 (ret b)`), not through a join, so no `f64` block parameter or `l.select` is promoted (Opus R7-1b). Each arm's expected script is checked against the actual `-O2` `fn-pre`, never hard-coded.
        - Inputs include `+0.0`, `-0.0`, `+/-inf`, the smallest subnormal, `1.5`, and a quiet NaN with a nonzero payload; results compare as 64-bit patterns, never by `==`.
      - **Mandatory p7 regression gate with exactly two wave-scoped audit updates (Sol R5-1, Neon R7-2, Opus R7-2, Sol R8-4, Neon R8-1):** `tests/multi_target/p7_leaf_export_parity_test.aln` cannot pass UNCHANGED under the three-symbol layout of Section 3.6.
        Its prefix collectors also cannot prove whole-body framelessness, so Wave 4A-1 replaces them with audits over the exact metadata extents.
        - Why: its x86-64 leaf audit reads only the `<c-sym>:` block (`p7-sym-body`, `tests/multi_target/p7_leaf_export_parity_test.aln:108-113`), and `p7-x64-fast-prefix` stops at the first blank line, at a `push %rbx`, or when its fuel runs out (`:124-133`).
          `llvm-objdump` prints a blank line before the new `<xa_lf_fast_<c-sym>>:` header, so that slice is the entry guard alone: no `ret` (`tests/multi_target/p7_leaf_export_parity_test.aln:171`) and, for a `raw-f64` argument, no `xmm` use (`:329-334`).
          Both collectors also END SUCCESSFULLY at a prohibited instruction: a fast body with an early `ret` and a later reachable arm starting `push %rbx` (x86-64) or `sub sp, sp` (AArch64, `p7-a64-prefix`, `tests/multi_target/p7_leaf_export_parity_test.aln:202-207`) passes,
          because that instruction and everything after it are discarded (`tests/multi_target/p7_leaf_export_parity_test.aln:157-175,202-227`; Sol R5-1).
        - **Wave 4A-1 update: whole-range audits driven by the decoded metadata extents, on BOTH ISAs.** p7 reads each object's leaf metadata section by name (`.note.alien.leaf`, `.alienlf`, or `__ALIEN,__leaf`, hex-dumped with `llvm-objdump -s`; on ELF the descriptor after the 12-byte note header and padded name).
          It checks the magic, version, exact size, and the export's one record (Section 6.3); a missing section or record, or any malformed field, fails the check and never skips it.
          - The record's tier is `1` (or as stated below), `c_off` equals the export symbol's address (`p7-sym-addr`, `tests/multi_target/p7_leaf_export_parity_test.aln:102-106`), and on ELF and COFF `fast_off` and `slow_off` equal the `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` addresses.
          - `G = [c_off, c_off + c_len)` and `F = [fast_off, fast_off + fast_len)` are each disassembled with `llvm-objdump -d --start-address --stop-address`, raw bytes shown, and the decoded instructions must tile the range exactly:
            the first starts at the range start, each next one at the previous one's end, and the last ends exactly at the range end.
            Blank lines, symbol headers, and relocation rows inside a range are skipped, never taken as its end; an undecodable row fails; no prohibited instruction ends a range; and no fuel cap succeeds (a range longer than the cap fails).
          - The gaps `[c_off + c_len, fast_off)` and `[fast_off + fast_len, slow_off)` must decode to alignment fill only (x86-64 NOP forms; AArch64 `nop` or zero words).
          - **x86-64, over all of `G` and all of `F`:** both non-empty; `G`'s first instruction references `(%rip)` (the lifecycle load, `tests/multi_target/p7_leaf_export_parity_test.aln:170`); at least one `ret`/`retq` in `F` and none in `G`;
            zero `call`, `push`, and `pop`, and no forbidden canonical register (below; it replaces the spelling list of `tests/multi_target/p7_leaf_export_parity_test.aln:161-164,172-175`), in `G` and in `F` separately.
            The Win64 positional checks (`tests/multi_target/p7_leaf_export_parity_test.aln:329-334`) run on `G` followed by `F`, since each register may first appear in `G` (the `%rdx`/`%rcx` integer entry check, the guard's positional FP move) or in `F`.
          - **AArch64, over all of `G` and all of `F`:** `G`'s first instruction is `adrp`; `G` holds exactly two `ldar` and one `ldarb` (the three lifecycle loads, `src/xa_be_a64_prog_b.aln:2314-2326`) and `F` none; at least one `ret` in `F` and none in `G`;
            `p7-a64-clean` (`tests/multi_target/p7_leaf_export_parity_test.aln:196-199`) with today's mnemonic list (`:225-226`) passes on `G` and on `F`, and neither range uses a forbidden canonical register (below; it replaces the spelling list at `:214-215`), so any `sp` use anywhere fails.
          - **Canonical register identities, explicit and implicit (Sol R5-1):** the register audit never matches spellings or substrings. It decodes every instruction of `G` and `F` into its explicit register operands (memory base and index included)
            and its implicit register effects from a fixed per-mnemonic table, maps each to its canonical architectural register, and fails on any mnemonic missing from the table.
            - x86-64: every width of a GPR names one register (`%ebx`, `%bx`, `%bl`, and `%bh` are `rbx`; `%esp`, `%sp`, and `%spl` are `rsp`; `%r12d`, `%r12w`, and `%r12b` are `r12`), and `%xmmN`, `%ymmN`, and `%zmmN` are `xmmN`.
              Implicit effects include the `rsp` read and write of `push`, `pop`, `call`, `ret`, `enter`, `leave`, `pushf`, and `popf`, `rbp` for `enter` and `leave`, `rdi`, `rsi`, and `rcx` for string instructions, and `rbx` for `cpuid`.
            - AArch64: `wN` and `xN` are `xN`, `wsp` and `sp` are `sp`, and `bN`, `hN`, `sN`, `dN`, `qN`, and `vN` are `vN`; implicit effects include the `x30` write of `bl` and `blr`, the `x30` read of `ret`, and the base writeback of pre- and post-indexed forms.
            - Forbidden, read or written: x86-64 SysV and Android `rsp`, `rbp`, `rbx`, `r12..r15`, and any `%gs`/`%fs` operand; Win64 also `rdi`, `rsi`, and `xmm6..xmm15`; AArch64 `sp`, `x18..x30`, and `v8..v15`.
              The one exemption is the standard ABI return effect at EVERY decoded return exit in `F`, and nothing else (Sol R5-1, Opus R10-1): on x86-64 a plain near `ret` with no immediate (`0xC3`, op `21`, `src/xa_ir_asm_enc.aln:264`) is exempt for its implicit `rsp` read and increment only;
              on AArch64 `ret x30`, which `llvm-objdump` prints as operandless `ret` (`0xD65F03C0`, `src/xa_be_a64.aln:882`), is exempt for its implicit `x30` read only. A `ret imm16` (`0xC2`) or a `ret xN` with `N != 30` fails the audit; the mnemonic itself is never exempt.
          - **Extent-audit negatives (Test #15a fixture, Sol R5-1):** p7 runs both range audits on synthetic `llvm-objdump` rows and extents, and each of these MUST fail while the undoctored rows pass:
            an `F` of `je L; ret; L: push %rbx; ...; ret` (x86-64) and of `cbz x0, L; ret; L: sub sp, sp, #16; ...; ret` (AArch64), each extent covering the whole body;
            the same two bodies with a blank line and a symbol header inserted before `L`; an extent ending inside an instruction; and a range longer than the audit cap.
            - **Clean two-exit controls first (Sol R5-1, Opus R10-1):** before any alias or implicit-effect mutation is applied, both audits MUST pass on the undoctored two-exit bodies `je L; ret; L: <allowed>; ret` and `cbz x0, L; ret; L: <allowed>; ret`,
              and on the real `F` of `leaf_mix_4` on both ISAs, whose two arms return separately (above); on AArch64 each arm keeps its own `ret`, since a return with nonempty `fp-items` does not share the epilogue (`src/xa_be_a64_term.aln:190-204`). A failing control fails the test.
            - **Alias and implicit-effect negatives (Sol R5-1):** the same early-`ret` body with the arm at `L` starting, in turn, x86-64 `movl %eax, %ebx`, `subl $16, %esp`, `pushfq`, or `leave`, Win64 `rep stosb` (implicit `rdi`) or `vmovaps %ymm0, %ymm6`,
              and AArch64 `mov w19, w0`, `add wsp, wsp, #16`, `fmov s8, s0`, or `blr x9` (implicit `x30`), the second exit replaced by `ret $8` or by `ret x1`, plus one instruction missing from the effect table; none matches today's spelling lists, and each MUST fail.
        - Everything else in it stays as is: the library source (`tests/multi_target/p7_leaf_export_parity_test.aln:38-88`), the leaf and slow lists (`:90-99`), and every per-target positive and negative classification (`:320-328,339-340,358-359`);
          the slow audits (`tests/multi_target/p7_leaf_export_parity_test.aln:166-168,218-220`), the Win64 SEH audits (`:285-304`), the `-g` drift and DWARF checks (`:242-259`),
          and the live C hosts and expected values (x86-64 `tests/multi_target/p7_leaf_export_parity_test.aln:398-455`, AArch64 `:501-547`; Neon R8-1).
        - **Live prerequisites (Sol R8-4):** the merge gate runs p7 with `llvm-objdump`, `llvm-readobj`, `llvm-dwarfdump`, `gcc`, `timeout`, `clang`, `ld.lld`, and `qemu-aarch64` present, so none of its `[SKIP]` branches is taken:
          the static audits (`tests/multi_target/p7_leaf_export_parity_test.aln:249-254,314-315,335-336,353-354`), the x86-64 host (`:457-469`), and the AArch64 host (`:548-567`).
          The qualification runner installs all eight tools, and any `[SKIP]` line in the gate's p7 output fails the gate; the hosts themselves are unchanged. No listed leaf may decline or, except as below, gain a frame.
        - **Wave 4A-3 update:** with four stack `f64` arguments on Win64, `leaf_f64_sum8` becomes a selected framed Tier-1 stack-arg leaf there (Section 3.8) and leaves the two Win64 slow lists (`tests/multi_target/p7_leaf_export_parity_test.aln:328,340`).
          Its new Win64 framed-leaf audit runs on the same metadata extents and keeps the fast/slow unwind split. It requires:
          - `G` as for every leaf. `F` starts `push %rbp; mov %rsp, %rbp; sub $N, %rsp` and ends `add $N, %rsp; pop %rbp; ret` with one `N > 0`, `N % 16 == 0` (Section 3.8; Neon R9-1),
            with no other `push`, `pop`, call, or write of canonical `rsp` or `rbp`, and no canonical `rbx`, `rdi`, `rsi`, `r12..r15`, or `xmm6..xmm15` anywhere in `F`;
          - EXACTLY four stack-argument loads in `F`, one 8-byte load from each of `[rbp + 48]`, `[rbp + 56]`, `[rbp + 64]`, and `[rbp + 72]` (AT&T `0x30(%rbp)`, `0x38(%rbp)`, `0x40(%rbp)`, `0x48(%rbp)`), i.e. Win64 argument slots 5 to 8 at entry `rsp + 40` to `rsp + 64`:
            each a `movsd` into one of `xmm0..xmm5`, or, for a spilled parameter, a `mov` into `%r11` whose next instruction stores `%r11` to a private slot (Section 3.8);
          - every other memory operand of `F` is an 8-byte private spill or temporary slot at a `%rbp` displacement in `[-N, -8]`, those slots take the only stores, and no operand is `%rsp`-relative or at a nonnegative `%rbp` displacement other than the four loads (Sol R5-1);
          - no `RUNTIME_FUNCTION` intersecting `G`, and exactly one, beginning at `fast_off`, for `xa_lf_fast_leaf_f64_sum8`, holding exactly the Section 3.6 `N > 0` record under the Section 6.3 `.pdata` rule:
            `PUSH_NONVOL reg=RBP` at offset `1`, `ALLOC` of `N` at the end of the `sub`, `SizeOfProlog` there, `FrameRegister` `0`, and no `SET_FPREG`, `SAVE_XMM128`, or other code;
          - the live Win64 arm of Test #11: bit-identical results from the fast and forced-slow paths, with all 128 bits of `xmm6..xmm15` preserved;
          - the full prolog for `xa_lf_slow_leaf_f64_sum8` (`p7-win64-rf-full-p`, `tests/multi_target/p7_leaf_export_parity_test.aln:279-282`).
          - Its SysV, Android, and AArch64 leaf audits (`tests/multi_target/p7_leaf_export_parity_test.aln:320,324,358`), where all eight arguments are in registers, are unchanged apart from the Wave 4A-1 extent audit.
      - Excluded: `noop_alloc` (a negative fixture checked by the Section 6.3 negative expectation), the 4A-2 splice kernels during 4A-1, and, without `--win64-leaf-tier2`, every Win64 Tier-2 kernel (the Section 6.3 gate checks those as expected declines in its default-Win64 arm, and as Tier 2 in its opt-in matrix).
      - The final MIR has ZERO instructions between the last epilogue restore and `ret`/`jmp`/`b` on every target, and Win64 `llvm-readobj --unwind` plus live `RtlVirtualUnwind` accept every prologue, epilogue, and bailout-stub PC (Tier 1 and Tier 2, Section 7.7).
    - **15b (`bool` and mixed sorts):** `bool identity(bool)` qualifies and returns `0`/`1` for C inputs `0`, `1`, and the noncanonical bytes `0x02` and `0xFF`, matching the forced-slow path's low-byte test.
      - A typed C `_Bool` call supplies only `0` or `1`, so the noncanonical arms use an ABI stub (Sol R1-4): an assembly caller that sets only the argument register's low byte (`mov dil, 0x02` / `mov w0, #0xff`, with garbage in the upper bits), or a C stub declaring that parameter `uint8_t`.
      - `(if (> p 0) (ffi-read-i64 p 0) -1)` and `(if (> p 0) (ffi-read-u64-be p 0) 0)` with Alien `-> int` under `--strict-types` qualify, exempting their tautological `-> int` return guard (v5 spike `wide.O2.airl:8968-8980,9038-9050`, Neon R4-2), and return the raw word and the constant without double-untagging.
      - `(u64+ (ffi-read-i64 p 0) 1)` exported `-> u64` qualifies through the R4 diamond on the collapsed word (`wide.O2.airl:9108-9123`).
      - A `-> u32` `val-fx` return at `2^32 - 1` and `2^32` and a `-> i32` return at `-2^31` and `-2^31 - 1` match the slow path.
    - **15c (validator rejections):** the Section 5.1 translation-validator fixtures are rejected, including a forged `rt_ffi_read_i64_fx` collapse and a forged `-> u64` return of a signed collapsed word.
      - Ordered-replay negatives (Sol R4-2): a deleted reachable store, two reachable possibly-aliasing stores swapped, and the right `rt_ffi_read_i64` symbol collapsed onto an inline load at the wrong offset are each rejected.
      - Local-proof negatives (Sol R4-2, Sol R5-1): an R3 collapse missing its address proof (the base-positive guard absent), an R4 diamond whose fast arm is `l.shr 3`, an R4 join with an extra predecessor, an R10 prune that leaves a conditional-`br` argument, and an incomplete R11 use closure are each rejected.
      - Single-entry and purity negatives (Sol R4-2, Round 6): (a) a fits-true conditional store inside `ffok_` (a store to disjoint foreign storage under its own branch, with stable wide-read bytes), and an unconditional one;
        (b) a side entrance into the R4 fast arm `F`, and separately into the cold arm `C`. Each is rejected, and each export keeps its general trampoline with identical results.
      - R5f negatives (Neon R6-2, Opus R6-1): an escaping `f64` box, a box passed to a `call.rt`, an `f64`/fixnum `l.select`, and a forged script that moves an FP instruction are rejected; the p7 `e_s*` controls stay declined.
    - **15d (`u64_hash_16` post-splice, post-unprivileged-verifier qualification, Sol R3-2):** after Wave 4A-2 splicing at `-O2` and after both the unprivileged AIR verifier and the validator accept `lfn-unpriv`, the export is Tier 1.
      It returns bit-identical results to the forced-slow path for `n = 0` (returns `7`), `n = 1` (one step), invalid input (`p = NULL` or `n = -1`, returns `0`), and `n = 16` (multi-step, including results `>= 2^60` that the slow path boxes as BigInts).

## 6. Benchmark Methodology, Preconditions, and Acceptance Criteria

We strictly separate **(A) directional baseline hypotheses** (Section 1.1), **(B) analytical targets** (hypotheses verified by the Wave 4A-1/4A-2/4B prototypes in `bench/leaf_cabi/`), and **(C) merge-blocking acceptance criteria** (Section 6.3).

### 6.1 Exact Kernel Sources, Preconditions, and Qualifying Tiers
The sources below are committed verbatim to `bench/leaf_cabi/`; each compiles with `-O2 --lib --strict-c-abi --strict-types --caps ffi --out-obj` on current `origin/main`. Baselines AND leaf arms are measured on exactly these sources.

- **v5 throwaway spike (`-O2` shapes):** `--emit-air-l` rejects `--lib`/`--strict-c-abi` and requires `--out-obj` for `export-c`, so the AIR-L dumps (`pkt`, `hash`, `diff`, `small`, `div`, `noop`, and `wide` `.O2.airl`) come from copies with the `export-c` lines removed, compiled with `-O2 --strict-types --caps ffi`.
  - The `pkt`, `hash`, `diff`, `small`, and `div` files are unchanged from v4. `noop.aln`, `noop.O2.airl`, and `noop.o` were REGENERATED together from the `(len (cons x nil))` source (Sol R1-19, Opus R4-3); `wide.*` (Neon R4-2) and `div9*` (Test #9 signatures) are new.
  - Every kernel function in those dumps carries the `loop-opt` attribute that only `-O2` sets (`src/xa_air_lower_expr.aln:2267-2276`), and the objects build with the full flag set.
  - The shapes below (and the rules (f)/(g), I1, and return-conversion walk-throughs in Sections 3.3-3.4) are checked against these `-O2` dumps, not default-level ones.

- **`pkt_parse`** (Tier 1; generic `>` on `int` because `fx>` rejects `int` under `--strict-types`; the cold `rt_b_gt` arms fold through `low3-zero`, the `ffr_*` joins take their hulls, `(+ a b)`'s `l.add.ovf` flag folds, and every `out`/`p` guard folds through `vb-m`):

```lisp
(def pkt-parse ((p int) (out int)) -> int (!ffi)
  (if (and (> p 0) (> out 0))
    (let ((a (ffi-read-u8 p 0))
          (b (ffi-read-u32-be p 1)))
      (progn (ffi-write-i64 out 0 (+ a b)) 1))
    -1))
(export-c "pkt_parse" pkt-parse ((p c-ptr) (out c-ptr)) -> int)
```

- **`u64_hash_16`** (Wave 4A-2, Tier 1 framed; `n` is C `i32` so the narrow Alien `i64` parameter is legal under `--strict-c-abi`; invalid input returns `0` so no `-> u64` conversion can fail). Its real `-O2` shape (`hash.O2.airl:8914-9148`):
  - `thn_0` returns the boxed `acc` (`h.const 7`) when `n <= 0` (`hash.O2.airl:8921`); a peeled first iteration reads offset `0` behind an I1 sandbox test `(l.eq sbm3 2)` (`:8925`, folded false).
  - The guarded loop `entry_u0` (`hash.O2.airl:8957`) carries the raw accumulator `l_0` (sort `i64-raw`) and indexes with `X` itself (`fsu12_u0 = (l.add fpw5_u0 l_18)`, `:8974`), so rule (f) folds its guard; its exit returns `(call.rt rt_w1d_u64_to_val l_0)` (`:8964`).
  - Loop versioning adds a guard-free version `entry_u0_lf0` (`hash.O2.airl:9040`) with a 2x-unrolled inner loop (`entry_u0_lf0_lu0`, step `16`, `:9072-9091`) and a second collapsed exit (`:9063`).
  - After splicing, all four exits are converted per `ret` to AIR `i64` (Section 3.4 worked example), and the `int` guard on `p` folds through `Z`.

```lisp
(def- hash-loop ((p int) (i i64) (n i64) (acc int)) -> int (!ffi)
  (if (fx>= i n)
    acc
    (hash-loop p (fx+ i 1) n (u64* (u64-rotl (u64+ acc (ffi-read-u8 p i)) 5) 31))))
(def u64-hash-16 ((p int) (n i64)) -> int (!ffi)
  (if (and (> p 0) (fx>= n 0) (fx<= n 65536))
    (hash-loop p 0 n 7)
    0))
(export-c "u64_hash_16" u64-hash-16 ((p c-ptr) (n i32)) -> u64)
```

- **`buf_diff_32`** (Wave 4A-2, Tier 1 framed; each element is masked to `[0, 2^30 - 1]`, so `va - vb` lies in `[-(2^30 - 1), 2^30 - 1]`, inside both `[-2^31, 2^31 - 1]` and the `ffi-write-i32` domain). Its real `-O2` shape (`diff.O2.airl:8914-9295`, Opus R3-1):
  - Strength reduction replaces the `(fx* i 4)` read offsets by fresh `i64` header parameters `lv_q_0`/`lv_q_1` stepping `+32` (`diff.O2.airl:8918`, `lv_qn_0 = (l.add lv_q_0 (i 32))` at `:9019`, latch `:9021`). The write offset stays `l_14 = (l.shl (l.sar X 3) 5)` (`:8987`), bounded by rule (f) to `[0, 2097120]`.
  - Loop versioning (`'bce`, `src/xa_air_opt_loop.aln:2389-2393`) makes three versions:
    - `entry`, taken for fewer than `8` elements (`lv_sm_lv1`, `diff.O2.airl:9170`) or when the versioning test fails (`:9225`);
    - guard-free `entry_lf0` (`diff.O2.airl:9114`), behind a versioning test whose `(l.ne lv_sb_lv0 2)` (`:9041`) I1 folds;
    - `entry_lf1` (`diff.O2.airl:9226`), whose read guards use `lv_q_0_lc1`/`lv_q_1_lc1` and whose store uses `lv_q_3` (store offset `ffo73_lc0 = (l.sar lv_q_3 (i 3))` at `:9283`, `l.storex` at `:9285`; latch `lv_qn_3` at `:9290`).
  - The post-effect read guards `fsu12 = (l.add fpw5 lv_q_0)` (`diff.O2.airl:8936`), `fsu37` (`:8965`), and their `entry_lf1` copies (`:9235`, `:9257`) fold ONLY through rule (g): every `lv_q_*` lies in `[0, 2097120]` on its continuation edge, so `sum = wp + lv_q` is in `[8, 2^59 + 2097112]`.
  - `-O2` has already removed the `ffi-write-i32` value-range check in every version; the remaining tag, `p > 0`, `__sbpre_40` I1 (`diff.O2.airl:9149`), and wrapper guards fold as in Section 3.3.

```lisp
(def- diff-loop ((a int) (b int) (out int) (i i64) (n i64)) -> i64 (!ffi)
  (if (fx>= i n)
    n
    (let ((va (fxand (ffi-read-u32-be a (fx* i 4)) 1073741823))
          (vb (fxand (ffi-read-u32-be b (fx* i 4)) 1073741823)))
      (progn (ffi-write-i32 out (fx* i 4) (fx- va vb))
             (diff-loop a b out (fx+ i 1) n)))))
(def buf-diff-32 ((a int) (b int) (out int) (n i64)) -> i64 (!ffi)
  (if (and (> a 0) (> b 0) (> out 0) (fx>= n 0) (fx<= n 65536))
    (diff-loop a b out 0 n)
    -1))
(export-c "buf_diff_32" buf-diff-32 ((a c-ptr) (b c-ptr) (out c-ptr) (n i32)) -> i64)
```

- **Single-operation kernels (also committed verbatim):**
  - `add1_int_pure`: `(def add1-int-pure ((x int)) -> int (+ x 1))`, C `((x i64)) -> i64`. **Tier 2 framed:** the pre-effect `l.add.ovf` flag cannot fold at `x = 2^60 - 1`, whose BigInt result `2^60` the slow path returns exactly; Tier 2 on Win64 too with `--win64-leaf-tier2`.
  - `read_u8`: `(def read-u8 ((p int)) -> int (!ffi) (if (> p 0) (ffi-read-u8 p 0) -1))`, C `((p c-ptr)) -> i64`. **Tier 1** (all address guards fold).
  - `write_i32`: `(def write-i32 ((p int) (v int)) -> int (!ffi) (progn (ffi-write-i32 p 0 v) 1))`, C `((p c-ptr) (v i64)) -> i64`. **Tier 2** (pre-effect `p > 0` and `v` range guards bail), on Win64 too with `--win64-leaf-tier2`.
  - `u64_mix`: `(def u64-mix ((a int) (b int)) -> int (u64* (u64-rotl (u64+ a b) 13) 11400714819323198485))`, C `((a u64) (b u64)) -> u64`. **Tier 1**, `raw-u64-mod` params and collapsed return, all `2^64` values on the fast path.
  - `noop_alloc`: `(def noop-alloc ((x int)) -> int (len (cons x nil)))`, C `(export-c "noop_alloc" noop-alloc ((x i64)) -> i64)`. **Negative fixture: never a leaf** (Sol R1-19).
    - At `-O2` its body keeps `l.alloc (i 24) (i 6152)` and a hot `call.rt (sym rt_b_len)` (regenerated v5 spike `noop.O2.airl:8929,8933`), so Steps 3f/Theorem 2 decline it. The spike's `(car (cons x nil))` folds to `(ret x)` at `-O2` and would be leaf-eligible, so it is NOT used.
    - In the regenerated v5 `noop.o` (SysV), `noop_alloc` calls `rt_lib_enter` and then the target body `xfn_1`, which is the real `len` body: an inline 24-byte bump allocation with header `0x1808` (`6152`), a slow `rt_alloc` arm, and `call rt_b_len`. No `car` appears in the source, dump, or object.
    - It is accelerated only by Wave 4B-1 + Wave 4B-2 `--lib-tc=r15`.

### 6.2 Analytical Targets (Hypotheses, Verified by Wave 4A-1/4A-2/4B Prototypes)
Ratios below compare against the Section 1.1 spike baselines and are hypotheses only; Wave 4A-1 replaces both sides with re-measurements of the Section 6.1 sources.

- `add1_int_pure` (Tier 2 framed): `46.22 ns` (`132.89 cyc`) -> **`~2.8-3.2 ns`** (`~8-9 cyc`, **`~15x`**)
- `read_u8` (Tier 1): `48.61 ns` (`139.56 cyc`) -> **`~2.6 ns`** (`~7-8 cyc`, **`~18x`**)
- `write_i32` (Tier 2): `48.73 ns` (`141.49 cyc`) -> **`~2.8 ns`** (`~8-9 cyc`, **`~17x`**)
- `pkt_parse` (Tier 1): `49.54 ns` (`142.37 cyc`) -> **`~3.5 ns`** (`~10-12 cyc`, **`~14x`**)
- `u64_mix` (`>= 2^60` inputs): `67.10 ns` (`193.61 cyc`) -> **`~2.5 ns`** (`~7-8 cyc`, **`~26x`**)
- `u64_hash_16` (Wave 4A-2): `87.28 ns` (`250.55 cyc`) -> **`~15-18 ns`** (`~45-55 cyc`, **`~5x`**)
- `buf_diff_32` (Wave 4A-2, narrowed source): hypothesis **`~2.5-3.0x`** versus its own re-measured general-trampoline baseline (the Section 1.1 `85.60 ns` spike kernel is not like-for-like).
- `noop_alloc` (Wave 4B-1 + 4B-2 `--lib-tc=r15`, allocating source): hypothesis **`~81 cyc`** saved per call (the spike's `gs:` to `tc-r15` delta) versus its own re-measured general-trampoline baseline. The Section 1.1 `46.80 ns` row timed a trivial body (`(car (cons x nil))` folds away at `-O2`) and is not like-for-like.

### 6.3 Merge-Blocking Acceptance Criteria and Budget
- **Positive qualification gate (Sol R1-19, Opus R2-1, Opus R3-3):** `bench/leaf_cabi/qualify.aln` runs on every target for every Section 6.1 kernel and FAILS the wave unless each kernel is emitted at its stated per-target tier.
  - **Compiler leaf record (diagnostic only):** every `--lib` build emits one machine-readable record per `export-c` on the existing `--json` diagnostic channel: `c-sym`, the selected tier (`1`, `2`, or `declined`), and the decline reason. Its tier must equal the object metadata record's tier; it carries no extents.
  - **Dedicated read-only, non-allocated leaf metadata section (Sol R1-19, Neon R6-1, Opus R6-4):** v6's `.text` end-marker symbols are REMOVED. No extent symbol, end label, or pseudo-instruction ever enters a text section, so leaf extents cannot perturb any existing text-symbol consumer:
    - AArch64 label binding, which defers a pending label across `align8`/`align16`/`align32` to the next instruction (`xa-be-a64-layout-loop`, `src/xa_be_a64.aln:1546-1571`);
    - ELF function sizing, which sizes zero-size `STT_FUNC` code entries to the next code entry and ignores `STT_NOTYPE` (`src/xa_obj_elf.aln:698-707,750-759`);
    - x86-64 symbol sizes and Win64 unwind function starts, both cut at every non-dot label (`xa-obj-x64-mk-sec-syms`, `src/xa_ir_asm_enc.aln:2364-2388`; `xa-obj-x64-collect-unwind`, `:2817,2833-2835`);
    - Mach-O atom roots and `N_ALT_ENTRY` choices (`src/xa_obj_macho.aln:368-377,445-455,609-637`) and Mach-O `-g` function records (`xa-dwo-m-bundle-syms`, `src/xa_dwarf_obj.aln:635-645`).
  - **Section per format,** written by each object writer from a new optional ObjBundle field (index `16`, after the Win64 unwind field `15`); emitted only for `--lib` objects with at least one `export-c`, so every other object stays byte-identical.
    It holds NO code, data, or user symbol and NO relocation payload: no symbol is defined in it and no relocation applies to or from its bytes (Neon R7-3).
    The only symbol-table entries tied to it are COFF's standard `STATIC` section symbol and auxiliary record, which `xa-obj-coff-push-dw-syms` emits for every extra section (`src/xa_obj_coff.aln:445-462,732-745`); ELF and Mach-O add none:
    - ELF: `.note.alien.leaf`, `SHT_NOTE`, flags `0` (no `SHF_ALLOC`, never loaded), alignment `4`, one note with owner `"Alien"` and type `1` whose descriptor is the table below.
      It is appended after `.note.GNU-stack`, the writer's existing non-allocated section (`xa-obj-elf-emit`, `src/xa_obj_elf.aln:879-1000`, section names `:932-943`, section headers `:963-983`).
    - COFF: `.alienlf` (an inline 8-byte name), characteristics `IMAGE_SCN_CNT_INITIALIZED_DATA | IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_ALIGN_4BYTES | IMAGE_SCN_MEM_DISCARDABLE | IMAGE_SCN_MEM_READ` (`0x42300840`), so the linker drops it from the image.
      It is appended as the LAST entry of the extra-section list `dsecs` that `xa-obj-coff-emit-with-dsecs` numbers and lays out generically (`src/xa_obj_coff.aln:418-529`): the sole entry from `xa-obj-coff-emit` (`:532-533`), and the entry after `.debug_str` from `xa-obj-coff-emit-dbg` (`:786-791`) (Sol R7-1, Neon R7-1).
      - Order matters: `xa-obj-coff-build-dwarf` returns `.debug_abbrev`..`.debug_str` in that order (`src/xa_obj_coff.aln:721-728`) and builds their relocations first, with `xa-obj-coff-dw-target-sym` hard-coding sections `7..14` as section symbols `12..26` (`:638-649`, used by `xa-obj-coff-proc-dw-rels`, `:653-669`, from `:713-716`).
      - Appending keeps every DWARF section number and those indices exact. `.alienlf` becomes section `15` (symbols `28..29`) under `-g` and section `7` (symbols `12..13`) without it.
        Defined and external symbols shift by the `+2` that `(fx+ 13 (fx* 2 ndw))` already counts (`src/xa_obj_coff.aln:461`), and `xa-obj-coff-layout-dw` gives the section 4-byte alignment (`src/xa_obj_coff.aln:748-762`).
      - Prepending it would make symbol `12` name `.alienlf` and point every DWARF section reference one section too low; Test #12's COFF `-g` positive fails on that layout.
    - Mach-O: `__ALIEN,__leaf`, `S_REGULAR | S_ATTR_DEBUG` (`0x02000000`, the attribute the `-g` pass gives its `__DWARF` sections, `src/xa_dwarf_obj.aln:955-962`), placed after `__bss` in the one `MH_OBJECT` segment (`xa-macho-build-header`, `src/xa_obj_macho.aln:845-899`, sections `:870-872`).
      It is not `__DATA`: a `__DATA` section would be loaded, writable, and atomized. Test #12's `ld64` arm checks that it changes no atom and does not reach the linked image.
    - `-g` post-passes copy it verbatim: the ELF pass accepts the 11-section layout (`xa-dwo-layout-ok-p`, `src/xa_dwarf_obj.aln:48-56`) and re-appends the note after `.rela.eh_frame` (`xa-dwo-sections`, `:472-501`), leaving every hard-coded debug section index unchanged.
      The Mach-O pass accepts the fourth section (`xa-dwo-m-layout-ok-p`, `src/xa_dwarf_obj.aln:602-616`) and keeps it (`xa-dwo-m-assemble`, `:886-970`). The gate finds the section by name, never by index.
  - **Fixed schema, little-endian:** a 16-byte header (magic `ALNLEAF1`, `u32` version `1`, `u32` record count `n`), then `n` 40-byte records sorted by `c_off`, then a NUL-terminated string table. Each record holds ten `u32` fields:
    - `name_off` (the `export-c` C symbol name in the string table, as written in the symbol table without Mach-O's leading `_`), `tier` (`0` declined, `1`, `2`), `text_sec_idx` (the format's text section index: `1` on all three writers), and a reserved `0`;
    - `c_off`, `c_len`, `fast_off`, `fast_len`, `slow_off`, `slow_len`: byte offsets and lengths in that text section. Tier `0` requires the four `fast_*`/`slow_*` fields to be `0`; tiers `1` and `2` require all three lengths `> 0`.
  - **Population from the exact pre-padding instruction stream:** each backend fills the records in its final layout pass, after branch widening, from the bound start label of each body and the position immediately after that body's LAST non-alignment form, i.e. before any following alignment directive:
    - x86-64: label offsets and form sizes from the final pass 1 of the path that builds the object, where op `51` (`align16`) and op `50` (`align8`) are the alignment forms (Neon R7-3):
      - default Linux x86-64 ELF bundles: `xa-obj-x64-pass1` with `xa-inst-size` on the relaxed stream, in `xa-obj-x64-emit-bundle-with-tmpl` (`src/xa_comp_mod_obj.aln:905-954`, relaxed by `xa-relax-code-chunk` at `:906`)
        and in `xa-emit-x64-obj-bundle-format` (`src/xa_ir_asm_enc.aln:2558-2603`, relaxed at `:2561` when `flat-p`; `xa-obj-x64-pass1` at `:2353-2363`);
      - the `tc-r15` and Win64 paths (`xa-emit-x64-obj-bundle-opts`, `src/xa_ir_asm_enc.aln:2922-2931`): `xa-obj-x64-pass1-opts` with `xa-inst-size-opts` (`:2652-2662,2625`), after the Win64 probe expansion;
    - AArch64: label offsets from `xa-be-a64-layout-code-fixpoint` and form sizes from `xa-be-a64-form-size` (`src/xa_be_a64.aln:1614-1627,1528-1543`), where `align8`/`align16`/`align32` are the alignment forms. Branch widening rewrites one form into one form, so a body's form span survives it.
  - **The gate trusts no metadata field.** It checks the metadata's own shape first (magic, version, exact size `16 + 40n + strtab`, in-range NUL-terminated unique names, sorted disjoint ranges inside the text section, tier and zero-field rules, `text_sec_idx`), then runs (a)-(c) per record.
  - **(a) Export coverage, both directions:** the module's `export-c` list (from the kernel source) and the records match one to one by name: every export has exactly one record and no record names a non-export (no orphan records). Each record's `c_off` equals the value of that export's global symbol in the object.
  - **(b) Decoded boundaries and fill-only gaps:** the gate decodes the raw text bytes itself (`llvm-objdump --disassemble` over each exact range, with every decoded instruction's length re-checked against the bytes; any undecodable byte fails).
    The ranges hold only code (clone `cmod` data stays empty, Section 3.1 Step 4), so a linear decode from each start is exact.
    - Each range `[off, off + len)` must decode as whole instructions ending EXACTLY at `off + len`: an end inside an instruction fails.
    - Every byte between adjacent recorded ranges of one export (`[c_off + c_len, fast_off)` and `[fast_off + fast_len, slow_off)`), and from the export's last range to the next non-dot symbol (on Mach-O, taken from the twin) or record start (or the section end),
      must be EXACTLY the emitters' alignment fill for that position, so a hidden instruction or bailout in any gap fails:
      - x86-64: the `xa-push-nops-raw` NOP sequence of that length (`align16`, op `51`, `src/xa_ir_asm.aln:1172`, `src/xa_ir_asm_enc.aln:281`) or zero bytes (`align8`, op `50`, `:280`);
      - AArch64: `nop` words `0xd503201f` (`align32`) or zero words (`align8`/`align16`) (`xa-be-a64-encode-loop-ex`, `src/xa_be_a64.aln:1630-1643`). A gap of length `0` is legal.
    - The Section 3.6 layout rule is checked on ELF, COFF, and the Mach-O twin: no non-dot symbol starts strictly inside a recorded range (today's bodies have none: the v5 spike's `div9.o` `xfn_1`-`xfn_3` and `small.o`'s 1509-byte `read_u8` trampoline carry no interior symbol).
  - **(c) Control flow with canonical, format-exact relocation semantics (Sol R1-19):** every relocation and every PC-relative field in a range is first reduced to ONE canonical target, then classified by use.
    - **Canonical target:** a defined target is `(section, section-relative byte offset)`, the offset being the symbol's value minus its own section's base in that object, plus the addend; an undefined target is `(symbol name, addend)`, with Mach-O's leading `_` stripped.
      - Neither a raw symbol value nor a local name is an identity: ELF resolves locals through section symbols plus offsets (`src/xa_obj_elf.aln:554-557,564-566`), COFF likewise (`src/xa_obj_coff.aln:288-295`), and Mach-O through `l_xa_<index>` symbols whose `n_value` is a section address (`src/xa_obj_macho.aln:609-635`).
      - Mach-O `-g` also shifts every BSS `n_value` and renames referenced local `xfn_*` functions (`src/xa_dwarf_obj.aln:788-815,922-924,948`); both cancel in the canonical form.
    - Per encoding and format (`P` the patched field's offset, `S` the symbol or section-symbol value, `A` the addend), each relocation or field yields its canonical target as follows:
    - an unrelocated PC-relative field: `(text, next_pc + disp)` for x86-64 `rel8`/`rel32` (branch, call, or RIP-relative operand); `(text, pc + 4 * imm)` for AArch64 `b`, `bl`, `b.cond`, `cbz`/`cbnz`, `tbz`/`tbnz`;
      AArch64 `adr`: `(text, pc + sext(immhi:immlo))`, a BYTE displacement, not `4 * imm` (`src/xa_obj_macho.aln:409-413`); an unrelocated `adrp` is position-dependent in an object and fails closed;
    - x86-64 ELF `R_X86_64_PC32`/`PLT32` at field offset `P`: `S + A + (next_pc - P)`. The writer stores `A = addend - delta` with `delta` the field-to-next-PC distance, `4` for a trailing `rel32` (`xa-obj-elf-decode-x64-treloc`, `src/xa_obj_elf.aln:498-529`), so the target is `S + addend`;
    - COFF `IMAGE_REL_AMD64_REL32_k` (type `4 + k`, `k` in `0..5`) with the inline addend `I` patched into the field: the linker writes `S + I - (P + 4 + k)` and execution adds `next_pc`, so the effective target is `S + I + (next_pc - P) - (4 + k)` (`xa-obj-coff-proc-trelocs`, `src/xa_obj_coff.aln:331-363`).
      The gate first requires `next_pc - P == 4 + k` against the decoded instruction, the distance from which the writer chooses `k` (`src/xa_obj_coff.aln:339-348`); a mismatch fails closed (Sol R8-2). Only then is the target `S + I`.
      A local target uses the `.text` section symbol (value `0`) with its offset in `I` (`src/xa_obj_coff.aln:288-295`);
    - Mach-O `ARM64_RELOC_BRANCH26` against symbol `S`, including those the writer synthesizes across atoms with a zero immediate (`xa-macho-stream-b26-back`, `src/xa_obj_macho.aln:483-532`; explicit ones `xa-macho-encode-trelocs`, `:712-765`): `n_value(S) + 4 * imm26`;
    - AArch64 ELF `R_AARCH64_CALL26`/`JUMP26` (`src/xa_obj_elf.aln:547-557`) and the page pair `R_AARCH64_ADR_PREL_PG_HI21` (`275`) plus `ADD_ABS_LO12_NC` (`277`) or an `LDST*_ABS_LO12_NC` (`278`, `284`-`286`) (`:558-584`): `S + A`;
    - Mach-O `ARM64_RELOC_PAGE21` (`3`) and `ARM64_RELOC_PAGEOFF12` (`4`) against `S`, each optionally preceded by an `ARM64_RELOC_ADDEND` (`10`) holding a signed 24-bit addend (`src/xa_obj_macho.aln:733-762`): `n_value(S) + addend`.
    - **Field validation before any canonical target or text masking (Sol R8-2):** every relocation must sit on the decoded instruction's own patch field and agree with it in every encoded attribute; a mismatch fails closed and is never normalized away.
      - x86-64 (ELF and COFF): `P` is the start of the instruction's 4-byte `rel32` or `disp32` field, which ends at or before `next_pc`; for COFF also `next_pc - P == 4 + k` (above).
      - Mach-O (`src/xa_obj_macho.aln:679-684,712-763`): `r_address` is 4-aligned inside `__text`, at most one non-`ADDEND` relocation sits at an address, and each carries exactly the writer's fields for its type and instruction:
        `BRANCH26` (`2`): `r_pcrel = 1`, `r_length = 2`, `r_extern = 1`, on a `b`/`bl` with zero `imm26`; `PAGE21` (`3`): `1`, `2`, `1`, on an `adrp` with zero `immhi:immlo`;
        `PAGEOFF12` (`4`): `0`, `2`, `1`, on a 64-bit unshifted `add` immediate (below) or an unsigned-offset load/store with zero `imm12`; `ARM64_RELOC_ADDEND` (`10`): `0`, `2`, `0`, its 24-bit `r_symbolnum` sign-extended, only directly before a `PAGE21` or `PAGEOFF12` at the same `r_address`, at most one there.
        An `ADDEND` alone, before another type, or at another address fails, as does any other `r_pcrel`, `r_length`, or `r_extern` value.
        An `ADDEND` whose payload is `0` also fails: the writer emits an `ADDEND` iff the addend is nonzero (`src/xa_obj_macho.aln:735-738,757-760`), and its presence and value must match the manifest relocation (twin text below; Sol R8-2).
      - **Low-12 access sizes and alignment (Sol R8-2, Neon R10-L3):** a Mach-O `PAGEOFF12` or twin `278`/`284`-`286` relocation on a load or store accepts exactly access sizes `1`, `2`, `4`, and `8` bytes (`src/xa_obj_macho.aln:739-762`, `src/xa_obj_elf.aln:558-584`); any other access size fails closed.
        The target's section-relative offset plus the addend must be a multiple of the access size, which is vacuous at size `1`; an undefined Mach-O target has base offset `0` (`xa-macho-resolve-target`, `src/xa_obj_macho.aln:696-700,744`).
        This is the check both writers make (`src/xa_obj_macho.aln:744-755`, `src/xa_obj_elf.aln:566-581`; `tests/multi_target/ws4_macho_test.aln:256-260`). The one-byte form is the `ldrb` of `tests/multi_target/ws4_macho_test.aln:469` (addend `1`).
        The twin writer resolves every page-pair target as a defined local (`src/xa_obj_elf.aln:564-566`), so an undefined page-pair target has no twin and fails closed under the twin rule below.
      - **Low-12 `ADD` form (Sol R8-2):** a Mach-O `PAGEOFF12` or twin `277` on an `add` requires the 64-bit unshifted `ADD` immediate (`sf = 1`, `sh = 0`: the word masked by `0xFFC00000` is `0x91000000`), the `add-i` form that `adr-lbl` emits (`src/xa_be_a64.aln:657-658,1926-1937`).
        A shifted (`sh = 1`, `add-i12`) or 32-bit `ADD` fails closed, even when both twins carry the same bits.
      - ELF AArch64 (the twin): `R_AARCH64_CALL26` only on a `bl`, `JUMP26` only on a `b`, `275` only on an `adrp`, `277` only on that 64-bit unshifted `add` immediate, and `278`/`284`-`286` only on an unsigned-offset load/store of the matching access size (`1`, `2`, `4`, or `8`).
    - The guard's three lifecycle loads are such page pairs: `adr-lbl` (`xa-be-a64-leaf-entry`, `src/xa_be_a64_prog_b.aln:2314-2326`) encodes `ADRP` plus `ADD` with one `a64-adrp` and one `a64-add-lo12` relocation (`src/xa_be_a64.aln:1926-1937`).
      Both relocations of a pair must yield the same canonical target, and the `ADD`'s base register must be the `ADRP`'s destination.
    - **Use classes:** a **control edge** is a branch, call, or tail jump (x86-64 `jmp`/`jcc`/`call`, AArch64 `b`/`bl`/`b.cond`/`cbz`/`cbnz`/`tbz`/`tbnz`). Every other PC-relative or relocated field (x86-64 RIP-relative operands, AArch64 `adr`, page pairs) is a **data/address reference**.
      - A control edge's target must be an undefined symbol, or `(text, o)` with `o` a decoded instruction start: inside a recorded range per the gate's own decode, or the start of a text symbol outside the export's ranges. Any other control target fails.
      - A data/address reference never creates a CFG edge, and it cannot transfer control: both MIR leaf allowlists admit only direct branches, so no indirect jump or call exists in a `c-sym` or fast range.
        In those two ranges it must not target any recorded range of any export (the guard's lifecycle globals are data); in the slow range any target is allowed, and it counts for end ownership below.
    - The `Selected` and `Declined` rules below use only canonical targets and use classes, never raw symbol values or local names.
    - **Selected (tier `1` or `2`):**
      - Both the `c-sym` and fast ranges show ZERO calls of any kind (in particular to `rt_lib_enter`, `rt_lib_attach_tc`, or any other `rt_*` symbol) and zero `gs:`/`x28` use; this assertion applies ONLY to selected records (Sol R7-3), since a declined `c-sym` must call (below).
      - `c-sym` range: no call; following both edges of every conditional branch from `c_off`, every non-fill instruction is reached, `fast_off` is reached (by a branch whose target is `fast_off`, or by fallthrough across a gap that is pure NOP fill, never zero fill), and every
        edge leaving the range goes to exactly `fast_off` or `slow_off`.
        A `c-sym` that always jumps to `slow_off` (a disconnected fast body) fails, however valid the fast body is.
      - fast range: no call; every non-fill instruction is reachable from `fast_off` (`q-all-seen-fill` admits an unreached interior contiguous run ONLY when it ends at a reached instruction AND its bytes are exact canonical NOP-only alignment fill: `xa-push-nops-raw` ending on a
        16- or 32-byte boundary on x86-64, or `0xd503201f` `nop` words ending on a 32-byte boundary on AArch64; trailing unreachable runs, non-NOP bytes, and misaligned runs are rejected and pinned by `qualify.aln --self-test` on both ISAs); the last instruction is an
        unconditional `ret` or `jmp`/`b`; every branch targets inside `[fast_off, fast_off + fast_len)`, or, for Tier 2 only, is a `jmp`/`b` to exactly `slow_off`; no fallthrough leaves the range.
      - slow range: starts at the `xa_lf_slow_<c-sym>` symbol (checked by name on ELF, COFF, and the twin), ends with an unconditional `ret` or `jmp`/`b`, and every non-call branch inside it targets inside the range or the start of a symbol outside the export's ranges (a tail jump to a runtime routine).
        Ownership of its end: the first non-dot symbol at or after `slow_off + slow_len` must be an independent entry: another record's `c_off`, a global, a symbol referenced from outside this export's ranges, or a callee, i.e. a symbol that this export's ranges reach ONLY by `call`/`bl` (Opus R7-3).
        - The callee case admits shared local trampoline helpers. The v5 spike's `noop.o` places the local `__xa_x64_tramp_tc_save` directly after its only trampoline, which calls it (`noop_alloc` at `0x246`, size `1509`; the helper at `0x82b`; the one call at `0x3ed`), so a selected single-export x86-64 object passes.
        - A symbol that any of this export's ranges reaches by fallthrough, a non-call branch, or an address materialization belongs to the export, whatever else also references it, so a truncated `slow_len` still fails (the gap check above also rejects any non-fill byte before that symbol).
      - Cross-checks where the format records them: ELF `st_value` of `c-sym`, `xa_lf_fast_<c-sym>`, and `xa_lf_slow_<c-sym>` equal `c_off`, `fast_off`, `slow_off`, each `st_info` type is `STT_FUNC` (Section 3.6),
        and each `st_size` is at least the recorded length with only fill in the excess (writers size up to the next code entry, which includes trailing fill);
        COFF unwind records are checked exactly by the `.pdata` rule below; ELF and Mach-O carry no per-range unwind table.
    - **Declined (tier `0`, for example `noop_alloc`):** the `c-sym` range is the general trampoline: its decoded flow calls `rt_lib_enter` (x86-64 SysV, Android, Win64, `src/xa_be_x64_tramp.aln:1025,1376`) or `rt_lib_attach_tc` (AArch64, `src/xa_be_a64_prog_b.aln:1852`) and then the target body.
      - No private body is recorded or reachable from `c-sym`: every non-call edge from the range stays inside it or is a tail jump as above, and no call from it targets a range of this export or any `xa_lf_*` symbol.
      - No orphan leaf body exists anywhere in the text section: on ELF, COFF, and the Mach-O twin, every `xa_lf_fast_*` and `xa_lf_slow_*` symbol is the `fast_off` or `slow_off` of a selected record of that name, so no such symbol exists for `noop_alloc`; and the gap after its range is fill only.
    - **COFF `.pdata` coverage, every record (Sol R8-3):** each 12-byte `RUNTIME_FUNCTION` carries exactly three `IMAGE_REL_AMD64_ADDR32NB` relocations, at `+0`, `+4`, and `+8` (`xa-obj-coff-build-unwind-loop`, `src/xa_obj_coff.aln:226-258`):
      - `BeginAddress` and `EndAddress` are against the `.text` section symbol (index `0`), with inline values the range start and the record end in `.text`;
      - `UnwindData` is against the `.xdata` section symbol (index `8`). `.xdata` must parse from offset `0` as whole `UNWIND_INFO` records (a 4-byte header, then `CountOfCodes` codes padded to an even count, `src/xa_obj_coff.aln:243-249`) ending exactly at its size, and each `UnwindData` inline value is the start of one of them.
      - Any other target, type, or relocation count fails; records are sorted by `BeginAddress`, and no two overlap.
      - A range is **framed** when it is every Tier-2 fast body, a Tier-1 fast body whose first instruction is the Section 3.6 `push rbp`, or a general trampoline (a selected record's slow range, a declined record's `c-sym` range). Every other guard or fast range is **frameless**.
      - Each framed range has EXACTLY one record, with `BeginAddress == range start`, `EndAddress >= range end`, and only alignment fill in `[range end, EndAddress)`; `EndAddress` is at most the next non-dot symbol, where the collector ends each record (`src/xa_ir_asm_enc.aln:2792-2797,2833-2835`).
        A missing record, a second record, or a `BeginAddress` past the range start (which leaves the first prologue PC uncovered and shifts every unwind code's origin) fails.
      - **Its `UNWIND_INFO` equals the record that the collector's rules predict from the decoded prologue, operands included (`xa-obj-x64-collect-unwind`, `src/xa_ir_asm_enc.aln:2817-2903`; Sol R8-3, Neon R9-2, Opus R9-1):** Version `1` and Flags `0`.
        - Each `push r` gives `PUSH_NONVOL r` (`ALLOC 8` for a volatile `r`, `xa-obj-x64-unw-push-op`, `src/xa_ir_asm_enc.aln:2807-2809`), `sub rsp, n` gives `ALLOC n`, and an aligned XMM save gives `SAVE_XMM128` with its register and scaled offset, each at its own end offset from `BeginAddress`.
        - In an rsp-first prologue (collector mode `nofp`, the general trampolines), `mov rbp, rsp` gives `SET_FPREG (rbp, 0)` at its own end, and `lea rbp, [rsp + d]` gives `SET_FPREG (rbp, d/16)` (`src/xa_ir_asm_enc.aln:2885-2894`).
        - After `push rbp; mov rbp, rsp` (mode `fppush`), the `mov` gives no code: `xa-obj-x64-unw-fp-close` (`src/xa_ir_asm_enc.aln:2738-2745`, called at `:2872-2874`) emits `SET_FPREG (rbp, (8k + pad)/16)`, with a pad `ALLOC 8` when `k` is odd,
          at the end of the LAST push that follows the `mov`, or at the end of the `mov` when `k = 0`. The Section 3.6 `N == 0` leaf record with `k = 2` therefore has `SET_FPREG (rbp, 1)` at the end of its second push, never at the `mov`.
        - The Section 3.6 `N > 0` leaf record has `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, and `ALLOC N` only; its `mov rbp, rsp` gives no code.
        - `SizeOfProlog` is the offset of the newest code (`xa-obj-x64-unw-emit`, `src/xa_ir_asm_enc.aln:2794-2797`). `CountOfCodes`, and each code's offset, operation, register, and size or scaled offset, must equal the prediction,
          as must the header's `FrameRegister` and `FrameOffset`, which are `0` when a `PUSH_NONVOL` or `ALLOC` follows the `SET_FPREG` (`xa-obj-coff-pick-fpreg`, `src/xa_obj_coff.aln:121-143`). Matching kinds and offsets alone is not enough.
          The `SET_FPREG` code slot holds only its offset and opcode, with reserved `OpInfo` `0` (`src/xa_obj_coff.aln:153-155`); its frame register and scaled offset exist only in the header (`:248`).
      - No record intersects a frameless range: frameless guard and fast code is Win64 leaf code without a record (`src/xa_ir_asm_enc.aln:2848-2859`).
  - **Mach-O names, symbol inventory, and atom roles through a twin and a manifest (Sol R1-19):** Mach-O renames every local to `l_xa_<index>`. So the qualification build for each Apple target also writes, through `xa-obj-elf-emit`, the identical pruned ObjBundle `pb` that `xa-obj-finish-a64` passes to `xa-obj-macho-emit`
    (`src/xa_comp_mod_obj.aln:1490-1507`; the ELF writer accepts AArch64 bundles), and a **bundle symbol manifest** of `pb` on the existing `--json` diagnostic channel.
      The manifest lists every local, global, and external symbol in bundle order with its name, kind (`func`, `obj`, or none), section, and offset,
      and every explicit text relocation in bundle order with its offset, kind, target symbol (section kind and name), and addend (Sol R1-19).
    - Both are gate inputs only, and neither is trusted alone: each is checked against the objects in both directions.
    - **Text:** the twin's `.text` equals the Mach-O `__text` in every instruction bit outside a relocated field (for example the `ADRP` opcode and `Rd`, the `ADD` `Rn`, `Rd`, and shift, and `BL` bits `31:26`).
      At every relocated field (either format's explicit relocations, and the Mach-O writer's synthesized `BRANCH26` against the twin's unrelocated `bl`/`b`), after both formats' relocations pass the (c) field validation, so only a validated field's bits are masked,
      both sides must yield the same canonical target AND use class under (c).
    - **Explicit relocation identity (Sol R1-19, Sol R8-2):** the manifest relocations match each object's explicit text relocations one to one by offset through that writer's exact projection; an extra, missing, or differently projected relocation fails.
      - Twin ELF (`xa-obj-elf-decode-a64-treloc`, `src/xa_obj_elf.aln:538-584`): the type is the kind's (`283`, `282`, `275`, `277`, `278`, `284`-`286`). A defined target (section kind text, data, or bss) folds to its section's `STT_SECTION` symbol (index `1..3`) with `r_addend` equal to the symbol's offset plus the addend
        (`xa-obj-elf-resolve-local`, `src/xa_obj_elf.aln:482-489`); an external keeps its undefined symbol and the addend.
      - Mach-O (`xa-macho-encode-trelocs`, `src/xa_obj_macho.aln:712-763`): `r_symbolnum` is the slot of the SAME manifest symbol: for a defined target the projected `l_xa_<j>` (or `-g` spelling) of the manifest local of that name, for an external `_<name>` (`xa-macho-resolve-target`, `:694-708`).
        An `ARM64_RELOC_ADDEND` is present iff the addend is nonzero and then equals it (`src/xa_obj_macho.aln:735-738,757-760`), and a `BRANCH26` has addend `0`.
      - Mach-O binds the named local symbol, so the target symbol fixes the atom that `ld64` keeps and moves. A relocation rebased onto a symbol in another atom with a compensating addend therefore fails here, although its canonical target and use class are unchanged.
    - **Metadata (Neon R7-3):** the twin's `.note.alien.leaf` note must carry `namesz` `6`, name `"Alien\0"` padded to 8 bytes, and type `1`. Its descriptor (the `descsz` bytes after the 12-byte note header and the padded name) must equal the Mach-O `__ALIEN,__leaf` raw payload byte for byte; note padding is zero.
    - **Two-way normalized symbol inventory:** every symbol of each object is normalized to `(binding, type, section, section-relative offset, name)`: binding local, global, or undefined; offset = value minus its own section's base in that object, so `-g`'s BSS shift cancels (`src/xa_dwarf_obj.aln:805-815,922,948`).
      - **Type (Sol R1-19):** on the twin, the ELF `st_info` type must be the projection of the manifest kind, `STT_FUNC` for `func`, `STT_OBJECT` for `obj`, else `STT_NOTYPE` (`xa-obj-elf-sym-type`, `src/xa_obj_elf.aln:279-283`, written at `:413,437`).
        `c-sym`, `xa_lf_fast_<c-sym>`, and `xa_lf_slow_<c-sym>` must be `STT_FUNC` (Section 3.6). A Mach-O `nlist` has no symbol type, so this field is compared on the ELF side only.
      - **ELF fixed entries (Opus R8-2, Neon R8-1):** the twin is written only by `xa-obj-elf-emit`, never by a `-g` post-pass, so its `.symtab` begins with exactly four writer-fixed entries: `STN_UNDEF` at index `0` and the `STT_SECTION` symbols of `.text`, `.data`, and `.bss` at `1..3` (`src/xa_obj_elf.aln:907-921`).
        The gate checks those four exactly (an all-zero null entry, then three `STB_LOCAL` `STT_SECTION` entries with empty names and value `0` on sections `1`, `2`, `3`) and excludes them before comparing; a missing, extra, or altered section symbol fails. Mach-O's offset-0 anchors are predicted separately (below).
      - **ELF names are literal (Sol R1-19):** the manifest must predict the remaining twin `.symtab` exactly, in order, under the ELF writer's filter (private `.L*` labels other than `.Lxa_blk_*`, and locals that duplicate a global, are omitted: `xa-obj-elf-filter-locals`, `src/xa_obj_elf.aln:681-695`).
        Every local, global, and undefined NAME is compared byte for byte, with binding, section, and offset. A local is never identified by its manifest position alone, so a twin whose `xa_lf_fast_<c-sym>` is renamed in `.strtab`, with `.text` and every symbol position unchanged, fails.
      - **Mach-O exact projected spelling:** the manifest must predict the Mach-O symbol table exactly, slot by slot, in the writer's order (`xa-obj-macho-emit`, `src/xa_obj_macho.aln:935-958`): an offset-0 anchor per non-empty section whose symbols all lie above offset `0` (`xa-macho-add-anchors`, `:586-598`);
        then every manifest local in order (`xa-macho-build-locals`, `src/xa_obj_macho.aln:609-635`); then the globals; then the sorted, deduplicated undefined externals (`:667-676`). The spelling at slot `j` is exactly `l_xa_<j>` for an anchor or local and `_<name>` for a global or external.
      - **The one `-g` rename (Sol R1-19):** under `-g`, the slot `n_anc + i` of manifest local `i` (`n_anc` anchors first) must instead be spelled exactly `_<N>` iff all of the following hold, mirroring `xa-dwo-m-rename-map` (`src/xa_dwarf_obj.aln:782-802`, called at `:1013-1018`), which renames without moving any index (`:823-830`):
        - the local is in text, its manifest name starts with `xfn`, and its Mach-O `n_sect` is `1` with `n_value` equal to its offset;
        - the `-g` object's user compile unit has a `DW_TAG_subprogram` whose `DW_AT_low_pc` is that offset and whose `DW_AT_name` is `N` (the kind-`t` function record of that offset, `src/xa_dwarf.aln:491-494`); and
        - `_<N>` is neither the projected spelling of any slot of the object nor the rename of an earlier slot (the writer's collision rule, seeded from every existing name).
        Every other slot keeps its projected spelling. A slot meeting all three that keeps `l_xa_<j>` fails, as does any other spelling, including `_<name>` on a local merely because its name starts with `xfn`. The rename never applies to `xa_lf_*` or `export-c` symbols.
      - Equality is exact both ways (count, order, binding, section, offset, name or spelling), so an extra, missing, moved, renamed, or rebound symbol on either side fails even when every text byte matches. This replaces v7's one-way offset-only check.
      - **Raw defined `n_type` (Sol R11-2):** every defined Mach-O `nlist_64` must have raw `n_type` exactly `0x0e` (`N_SECT`) for an anchor or local and exactly `0x0f` (`N_SECT | N_EXT`) for a global (`src/xa_obj_macho.aln:586-598,609-635,637-663`),
        as `tests/multi_target/ws4_macho_test.aln:87-107` asserts, so `N_PEXT` (`0x1f`), which `N_TYPE` and `N_EXT` alone would not reveal, or any `N_STAB` bit fails.
      - **Raw undefined entries and header flag (Sol R10-3):** every undefined Mach-O `nlist_64` must be exactly `(n_type, n_sect, n_desc, n_value) == (1, 0, 0, 0)` (`N_EXT | N_UNDF`, `xa-macho-build-exts`, `src/xa_obj_macho.aln:667-676`), so `N_WEAK_REF` or any other nonzero `n_desc`, `n_sect`, or `n_value` fails.
        The header `flags` word must be exactly `0x2000` (`MH_SUBSECTIONS_VIA_SYMBOLS`, `src/xa_obj_macho.aln:844-856`), as `tests/multi_target/ws4_macho_test.aln:122,326` asserts. The `-g` post-pass copies all three (raw `n_type` included, `src/xa_dwarf_obj.aln:823-830,963,1019`).
    - **Atom roles, an exact twin of the writer (Sol R1-19, Opus R8-2, Neon R8-1):** the gate re-derives every defined Mach-O symbol's `n_desc` from the decoded twin text, the twin's relocation offsets, and the manifest, and requires equality; each is `0` (primary, atom root) or `N_ALT_ENTRY` (`0x0200`).
      - **Fail-closed alignment:** if the text size or any text symbol offset is not a multiple of 4, the only text root is offset `0` and no `BRANCH26` is synthesized (`xa-macho-analyze-text`, `src/xa_obj_macho.aln:542-550`).
      - **Candidates** are offset `0` and every manifest local and global text offset in `[0, text size)`, sorted and deduplicated (`src/xa_obj_macho.aln:273-275,368-377,552-555`). Every 4-byte word is scanned; a word at an explicit relocation offset makes no span (`:428-434`).
      - **Spans** (`xa-macho-scan-word-span`, `src/xa_obj_macho.aln:389-416`): an unrelocated `b` or `bl` at `pc` with in-text target `t` makes the span `[min(pc, t), max(pc, t)]` only when `t` is NOT a candidate (`:392-396`), so a `b`/`bl` to a candidate never merges anything;
        `b.cond`, `cbz`/`cbnz`, `ldr` (literal), `tbz`/`tbnz`, and `adr` (byte displacement) make `[min(pc, t), max(pc, t)]` for any in-text target, candidate or not (`src/xa_obj_macho.aln:397-414`).
        Every span is normalized this way (`xa-macho-add-span`, `src/xa_obj_macho.aln:378-386`), so a backward branch merges the candidates in `(t, pc]` (Opus R9-2).
      - **Terminators:** a candidate `c > 0` whose preceding word is not a zero word, `ret`, `b`, `br`, or `brk` gets the fallthrough span `[c - 4, c]` (`xa-macho-a64-term-p`, `src/xa_obj_macho.aln:317-322`; `:421-424`).
      - **Span boundary and sweep:** a candidate `c` is a root iff `c = 0` or no span has `lo < c <= hi` (`xa-macho-sweep-roots`, `src/xa_obj_macho.aln:437-454`). The writer's per-interval filter (`xa-macho-add-span`, `:378-386`) only drops spans that cross no candidate, so the prediction is the same.
      - **Cross-atom `BRANCH26`:** for each unrelocated `b`/`bl` at `pc` whose target `t` is a candidate, when the root owning `pc` differs from the greatest root `<= t`, the writer zeroes `imm26` and emits `BRANCH26` at `pc` (`src/xa_obj_macho.aln:483-532`).
        Its symbol is the primary global at `t` if one exists, else the first anchor or local at `t`, else the first global at `t` even when that global is `N_ALT_ENTRY` (Opus R9-2, Sol R1-19).
        That is the writer's offset map: an anchor sets it (`src/xa_obj_macho.aln:594`), a local only while it is unset (`:626`), and a global when primary or while unset (`:655`). The Mach-O text relocations must equal the explicit ones plus exactly these predicted ones.
        Example: in `tests/multi_target/ws4_macho_test.aln:312-340` the `bl` at offset `4` targets the candidate at `16`, which stays a root and receives `BRANCH26`.
      - **Per-symbol primary/alternate pass (`src/xa_obj_macho.aln:568-583,609-665`):** roles are assigned per symbol, not per offset, in symbol-table order. Anchors take their section's offset `0`.
        A local is primary (`n_desc = 0`) iff its offset is a root (in data or BSS: offset `0`), no global shares its `(section, offset)`, and no earlier anchor or local took it; a global is primary iff its offset is a root (data or BSS: `0`) and no earlier symbol took it.
        Every other defined symbol is `N_ALT_ENTRY`. So exactly one symbol owns each root, and the AArch64 local alias of each `c-sym` (Section 3.6) is `N_ALT_ENTRY` beside the primary global `_<c-sym>` at `c_off`.
      - For each selected record it also requires the Section 3.6 roles: the global `_<c-sym>` at `c_off` is primary, its co-located local alias is `N_ALT_ENTRY`, and every symbol at `fast_off` and `slow_off` is `N_ALT_ENTRY`, so `ld64` can neither split an export's bodies into separate atoms nor dead-strip one of them.
        For every record, selected or declined, the global at `c_off` must be primary, so no earlier export's span may absorb a later export (Sol R8-1).
    - All name-based checks above then run on the twin, offset-based checks on both. A bundle whose relocations the twin writer cannot express, or a manifest that disagrees with either object, fails the Mach-O gate closed.
  - **Tier 1:** record says tier `1` AND no instruction in the fast range targets `slow_off`. Entry-guard branches inside the `c-sym` range are allowed. This includes a clone whose bailout stub was not emitted because no bailout jump survived the unreachable-MIR sweep (Section 3.4).
  - **Tier 2:** record says tier `2` AND at least one reachable `jmp`/`b` inside the fast range targets `slow_off` (the stub's final jump). Private `.Lleaf_bail_*` labels are never checked: ELF drops `.L*` names from `.symtab` (`src/xa_obj_elf.aln:679-695`).
  - **Gate self-tests per format (Test #12):** each of these MUST fail on ELF, COFF (frameless, no `.pdata`), and Mach-O: truncated lengths hiding a bailout or instruction in a gap, an interior offset substituted as an end, an end splitting an instruction, a disconnected fast body,
    a private body emitted for a declined record, non-fill gap bytes, and orphan, missing, or duplicate records; on Mach-O also each inventory-only or role-only mutation of Test #12, with `__text` unchanged;
    on COFF and Mach-O each relocation-field-only mutation, and on COFF each `.pdata` mutation, of Test #12 (Sol R8-2, Sol R8-3);
    and on Mach-O the redundant zero `ADDEND`, the misaligned scaled `PAGEOFF12`, the shifted `ADD`, the flag-only mutations, the rebased relocation target, and the cross-build identity and atom-partition negatives of Test #12.
    The positive controls of Test #12 (real fill, a single-export object followed by a called helper, the real Apple guard's page pairs, a `-g` renamed referenced local, the `ws4_macho_test.aln` role shape, the co-located `c_off` pair, the two-export Apple object,
    the backward-span and global-only `BRANCH26` bundles, the one-byte `PAGEOFF12` bundle, and the Win64 `N == 0`, `k == 2` record) MUST pass.
  - **Negative expectation `noop_alloc`:** its record says tier `0` with zero `fast_*`/`slow_*` fields, and the declined checks of (c) pass.
    The trampoline calls `rt_lib_enter` (checked in the regenerated v5 spike for SysV) or `rt_lib_attach_tc`, and no `xa_lf_fast_noop_alloc` or `xa_lf_slow_noop_alloc` symbol exists (by name on ELF and COFF, through the twin on Mach-O).
    - The gate also follows the trampoline's call to the target body (resolved like a branch target) and checks that body, not only the trampoline: it must contain the allocation and the `rt_b_len` call (the v5 spike's `xfn_1`), so a stale or folded fixture cannot pass as the negative.
  - Expected tiers are explicit per target (Win64 Tier-2 kernels are expected declines by default, and Tier 2 under `--win64-leaf-tier2`), so a silent fail-closed outcome can never pass CI.
- **Permanent benchmark suite (`bench/leaf_cabi/`):** records raw trials, exact commands and compiler flags, disassembly, C `-O3` comparators, AND four mandatory negative/fallback arms per target:
  - (1) **Forced-slow without dereferencing a noncanonical address:**
    - `add1_int_pure` with `x = 2^60` (61-bit entry check fails; comparator: C `x + 1`).
    - A non-dereferencing `(ffi-ptr-add p o)` export with `p = 2^56` (56-bit check fails). Its C comparator uses checked integer address arithmetic on `uintptr_t`, never C pointer arithmetic outside an object:
      `uintptr_t uo = (uintptr_t)o; ok = (o >= 0) ? (p <= UINTPTR_MAX - uo) : (p >= (uintptr_t)0 - uo); r = p + uo;` (unsigned wraparound is defined, and `ok` mirrors `ffi-ptr-add`'s overflow trap).
    - On Linux/Android AArch64, an optional dereferencing arm uses a TBI-tagged pointer to a live buffer (a valid address there).
  - (2) Cold-TLS first call on a fresh thread; (3) nested reentrant C callback; (4) trapped error path.
- **Single no-regression rule:** on every target, each declined/non-leaf export and forced-slow arm must satisfy `median_new - median_base <= max(0.02 * median_base, 3 cycles)` against the re-measured baseline; any violation blocks the wave until root-caused and fixed.
- **AIR & binary size budget:**
  - AIR-H / AIR-L opcodes (`src/xa_air.aln`): **`+0` / `+0`** (`+0.00%`; `"leaf_bail"` is accepted only by the threaded verifier flag, not added to `xa-air-trap-valid-p`).
  - Estimated hand-authored compiler LOC delta: `~1,300-1,900` net LOC (`< +1.0%` of baseline `src/xa_air*.aln` + backend LOC, well within `<= +20%`).
  - Binary size: `+0 B` on non-`--lib` executables; pre-unbox admission and helper-splice DP accept up to `<= 768` blocks / `<= 4096` AIR-L insts, while emitted leaf clones (`lfn-unpriv`) stay capped post-unbox at `<= 384` blocks / `<= 3072` AIR-L insts / `<= 2048` MIR insts per export.

## 7. Phased Implementation Wave Plan and Merge-Blocking Gates

- **Wave 4B-0 (Prerequisite, Android `tc-r15` Error Accounting), landed:**
  - Emit balanced `xa-be-x64-tramp-clear-err-onto` inside the generic `tc-r15` trampoline for all exports AND static callbacks (closing the `src/xa_be_x64_leaf.aln:1188` leak) and delete `xa-be-x64-leaf-patch-r15-err`; land Test #2.
- **Wave 4A-1 (Core Unified `c-ptr` / `!ffi` / `u64` / Division / Theorem 2 v3 / Canonical Framed Leaves):**
  - Unify `xa-be-leaf-unbox-air` with Invariant I1 (`== 2`/`!= 2`), per-edge `ffcl_*` splitting, stable-storage wide-read collapse (with the exact `-> int` return-guard exemption), the closed sort table (`i64-raw`, `val-bool`, the `i64-tagged-fx` view) + representation tags,
    the `int` entry-guard exemption, return-boxing collapse, and per-`ret` AIR-L return conversion to one uniform return type.
  - Implement the width-safe signed/unsigned/`low3-zero` interval domain with mod-`2^64` raw-literal normalization, mod-64 shift-count normalization, range-checked `h.const imm-i`, symbolic `imm-t`, counted loops (f) and lockstep derived induction variables (g) with the zero-trip `xmax < ilo` guard,
    the reducibility gate, the 7-transition per-SSA budget with a deduplicated RPO worklist, the containment-checked post-fixpoint, and the synthetic entry edge.
  - Replace `xa-be-leaf-ub-verify-fn` with the `(fn-pre, lfn-unpriv)` ordered two-sided rewrite replay validator; run both MIR cloners with `ret-conv = nil`.
    The validator has exact final equality before backend attributes, `l.alloc` in the effect trace, nontrapping R3 with a pure single-entry `ffok_`, single-entry full-diamond R4, R5f `f64` box elimination, all-edge R10, and atomic R11 with the `raw-f64` footprint.
  - Add iterate-to-fixpoint `(trap "leaf_bail")` rewriting with the synthetic-entry OR fixpoint, `u32` stripping + witnessed `(attr nz t)`, and `xa-air-v-verify-fn-opts2` (`allow-priv-p = nil`, `allow-leaf-bail-p` carried through the block walker, normalized trap spellings).
  - Add unprivileged `"noguard"` AND `"no-tc"` rejection in BOTH verifiers, standalone `"leaf_bail"` rejection, clone-context-only `"leaf_bail"` lowering, and audited MIR allowlists with prefix-range classification, the exact frame/arg-move exception,
    and the division reaching-definition and reaching-flag check (x86-64 `EFLAGS`, AArch64 `NZCV`, W1 on the normalized word) on the real post-peephole stream, with the fail-closed may-write classifiers (the literal AArch64 logical-immediate list) and the tier taken from the final MIR after the unreachable-MIR sweep.
  - Publish the Section 2 equivalence scope in `docs/MULTI-TARGET.md`.
  - Emit canonical `fp`-first framed `xa_lf_fast_<c-sym>` / `xa_lf_slow_<c-sym>` across all 4 targets (AArch64 allocate-then-save order) and Mach-O `N_ALT_ENTRY`,
    with the AArch64 `--lib` general trampoline's catch-depth check emitted as `(bcond-far "cs" "rt_err_catch_depth")` (`b.cc .+8; b rt_err_catch_depth`), so no export's span crosses a later `c_off` (Section 3.6, Sol R8-1).
  - Emit descriptor-driven per-PC DWARF CFI (initial `DW_CFA_same_value` rows at the entry PC, explicit `DW_CFA_same_value` for every restored register on post-pop/post-`ldp` rows, `xzr`-paired odd AArch64 saves; AArch64 `restore_state` after `ret`/`b`)
    and the `xa_lf_fast_`-gated Win64 SEH extension (Tier 2 gated on live `RtlVirtualUnwind`, passed in Wave 4F-3 for the `--win64-leaf-tier2` opt-in, and `N <= 3968 B`, 1024 B since Wave 4F-3).
  - Make the x86-64 XMM temporary candidate list a property of the frame (`(5 4 3 2 1 0)` for Win64 leaf frames, every other frame unchanged) and apply `xa-be-x64-leaf-xmm-ok-p` to every XMM operand of the Win64 leaf MIR, so no Win64 leaf touches `xmm6..xmm15` (Section 3.6, Neon R9-1).
  - Emit the leaf metadata section from all three object writers (ObjBundle field `16`; `.note.alien.leaf`, `.alienlf` appended LAST in COFF `dsecs`, `__ALIEN,__leaf`), teach both `-g` post-passes to keep it, and add the Apple twin ELF serialization and bundle symbol manifest used only by the gate.
  - Apply the Wave 4A-1 p7 audit update of Test #15a (whole-range `c-sym` guard and `xa_lf_fast_<c-sym>` audits driven by the decoded metadata extents on x86-64 and AArch64, with their synthetic negatives) in the same change that introduces the three-symbol layout.
  - Land `bench/leaf_cabi/` (sources including the negative `noop_alloc`, the metadata-driven qualification gate with decoded boundaries, fill-only gaps, canonical relocation targets with control/data use classes,
    `c-sym -> fast` reachability, callee-aware slow-end ownership, the declined/orphan checks for ELF, COFF, and Mach-O, relocation-field validation, exact COFF `.pdata` coverage, the two-way Mach-O inventory (literal twin names, exact Mach-O spellings, the `-g` rename rule), the
    exact role predictor, the `uintptr_t` comparator, and the arms)
    and every Wave 4A-1-tagged test group (`tests/multi_target/leaf_cabi_test.aln`).
  - Settle DWARF `gdb bt` (Opus R1-8), Android 11+ TBI measurement (Opus R1-9), and division leaf tests (Opus R1-10) in Wave 4A-1.
- **Wave 4A-2 (Continuation-Aware Local `def-` Helper Splicing):** land bottom-up topological `xa-be-leaf-splice-helpers` supporting `call`/`tailcall`/`call.u`/`tailcall.u`, self-loops, cap containment, edge-argument-preserving post-splice verification, and the `-O2` `u64_hash_16`/`buf_diff_32` qualification (Tests #4i and #15d).
- **Wave 4A-3 (Classifier-Driven C-Stack Extra Arguments `7..10`):** drive `"leaf-c-abi"` entry guards and read-only per-tag stack loads from `xa-ffi-classify-args` / `xa-be-a64-classify-args` on framed leaves across SysV, Win64, and Linux/Apple/Android AArch64.
  - The stack arms include the `tagged-60-unsigned` arm, the x86-64 `raw-i32` `mov-rm32` + `movsx-rr` pair, and the x86-64 spilled `raw-f64` `r11` pair (Section 3.5, Sol R10-2).
  - Apply the Wave 4A-3 p7 update of Test #15a: Win64 `leaf_f64_sum8` moves from the slow lists (`tests/multi_target/p7_leaf_export_parity_test.aln:328,340`) to the Win64 framed-leaf audit,
    as a spilling `N > 0` leaf with private slots in `[rbp - N, rbp)`, its four exact `[rbp + 48]`, `[rbp + 56]`, `[rbp + 64]`, and `[rbp + 72]` loads, the `PUSH_NONVOL rbp` plus `ALLOC N` record, and no `xmm6..xmm15` (Section 3.8, Neon R9-1).
  - Tier-2 stack-arg exports use the Section 3.5 caller-stack load MIR prefix exception.
- **Wave 4B-1 & 4B-2 (Non-Leaf Trampoline Speedups & Opt-In Linux `--lib-tc=r15`), landed on Linux x86-64 host (see Section 7.2 for verified scope & pending external native runners):**
  - Skip `wrgsbase` AND `ARCH_SET_GS` when `old_gs == tc`; split POSIX vs Win64 `rt_lib_enter` (with shared `rt_lib_attach_tc_slow` continuation); guard `xa-be-x64-tramp-sysv-catch-onto-opt` (`src/xa_be_x64_tramp.aln`) on `(not tc-r15-p)`.
  - Port the 4-slot fast path (with `TC[70064] == 0` admission), exact `TC[70064]` guards, AArch64 classified-lane staging, and the Section 3.2 counterfactual gate (live forced-slow `xfn_1` body-entry witness).
  - Add the async-signal exclusion and `--lib-tc=gs|r15` reference to `docs/MULTI-TARGET.md` and `docs/cli-and-tooling.md`.
    Run host-executable Tests #13a-#13h across Linux x86-64 (`gs` & `r15`), Android x86-64 (`tc-r15`), Win64 COFF (`ms_abi` loader), and threaded Linux AArch64 (`qemu-aarch64`), with pending native OS/hardware runners recorded in Section 7.2.
  - Land closed-bundle Linux `--lib-tc=r15` (decoupled `td` with full `impl-chain` membership, `os-name`, `tc-r15` `rt_thr_pthread_start`, fail-closed `!jit` and `--acr --lib` with each explicit `--lib-tc` value).
    Enforce the fail-closed allowlist static syscall & GS-op verifier (with real ELF `.o`/`.so` mutation negatives), dedicated `r15`-only FSGSBASE-off `strace` arm, and 8-thread mixed `gs` + `r15` `.a`/`.so` test.
- **Mandatory merge-blocking gates for every wave:**
  - Stage-2 == Stage-3 self-host fixed point (`make -B assemble && make NO_CACHE=1 build/alien-compiler`) and `make templates-check`.
  - `./build/alien-test --only 0` (Phase 0 size ratchet & Stage-0 lint) and `./build/alien-test --only 2` (Stage-2 == Stage-3 RAW == HEX self-host fixed point; it does not run the Section 5.2 groups).
  - `tests/multi_target/leaf_cabi_test.aln` (the Section 5.2 groups) runs directly through `./build/alien-run tests/multi_target/leaf_cabi_test.aln` and through `./build/alien-runner` multi-target Wave 1 (job `leaf-cabi`); it exits 1 on any `[FAIL]` or `[SKIP]`.
  - `./build/alien-ir-verify --self-test` AND `--verify-ir` on every non-`--acr` `--lib` test object across all 4 targets (Test #2 builds each one under `--verify-ir`).
    `--verify-ir` cannot be combined with `--acr` (`tools/xa_cli.aln:744-752`), so each `--acr --lib` test object is verified by the Section 5.2 disassembly audit and live host accounting instead.
  - Live execution of every Section 5.2 test group tagged for the wave, on each target in its stated scope (`x86-64` Linux native, Android `tc-r15`, AArch64 `qemu-aarch64` / native ARM64, Win64 CI), with explicit expected declines where stated.
  - For Wave 4A-1 and every later wave: `tests/multi_target/p7_leaf_export_parity_test.aln` passes with exactly the wave-scoped audit updates of Test #15a and no other change (Wave 4A-1: the extent-driven guard and fast audits on both ISAs; Wave 4A-3: Win64 `leaf_f64_sum8`), with every disassembly audit and live host run and no `[SKIP]`.
    So no shipping `f64` or mixed leaf export falls back to the general trampoline, and no per-target classification, framelessness check, or C host result is weakened (Opus R6-1, Sol R5-1, Neon R7-2, Opus R7-2).
    The runner provides `llvm-objdump`, `llvm-readobj`, `llvm-dwarfdump`, `gcc`, `timeout`, `clang`, `ld.lld`, and `qemu-aarch64`, and a `[SKIP]` line fails the gate (Sol R8-4).
  - The Section 6.3 positive qualification gate and the single no-regression rule for every kernel landed by the wave.
  - `./build/alien --file <f> --fmt-check` on all modified modular `.aln` files under `src/`, `tests/`, `bench/`, and `tools/`.
    The generated aggregate `src/xa_compiler_all.aln` is excluded, matching `xrt-fmt-check-files` (`tools/xa_run_tests.aln:1748-1751`); `make -B assemble` must still reproduce it byte for byte.
  - **Reproducible OSS provenance & hygiene gate (`AGENTS.md` Rule 7), exact commands and scope:**

```bash
FILES=$(git diff --name-only --diff-filter=AM origin/main...HEAD -- docs src tests bench tools | grep -v '^src/xa_compiler_all\.aln$')
git diff --stat origin/main...HEAD
./tools/scripts/sync-doc-links.aln --check
! grep -nE '/(home|Users)/[A-Za-z0-9_.-]+' $FILES
! LC_ALL=C grep -nP '\xe2\x80[\x93\x94]' $FILES
```

  - The scope is every added or modified tracked file under `docs/`, `src/`, `tests/`, `bench/`, and `tools/`, except the generated aggregate `src/xa_compiler_all.aln` (it inherits text from the modular `src/*.aln` sources the scan already covers); `sync-doc-links.aln --check` covers `[CODE-HOME-LEAK]`, `[NO-TABLE]`, and `[ORPHAN-DOC]`.
  - `IP_HITS=0` is a SEPARATE, recorded manual reviewer attestation over the same `$FILES` (no internal hostnames, URLs, codenames, or handles); it is not an automated repository command.

### 7.1 Wave 4A-1 Linux x86-64 Verification Scope and Pending Native-Host Sign-offs

- **Recorded disposition (Sol R2-M3, Sol R2-M4, Sol R3-M1, Sol R3-M2):** the Wave 4A-1 CI host is Linux x86-64. Every requirement above stays in force; this list records only where each one has run, so no unrun native item can pass silently.
- **Ran on the Linux x86-64 host:**
  - x86-64 SysV, live `gdb` unwinding (Test #12): from the `c-sym` entry, a stop at every executed PC of the guard, the framed Tier-2 fast body, and its bailout jump, then of the whole `xa_lf_slow_<c-sym>` back into the caller.
    That covers the slow prologue (six pushes, then the stack allocation), the slow body (`nexti` over each call, so every stop stays in the slow frame), and the slow epilogue (stack release, six pops, `ret`), on `add_ovf` and the odd-save `odd_cs`, plus each normal path.
    At every stop `bt` reaches `main` and the caller's frame recovers `rbx`, `rbp`, and `r12..r15`; back in the caller its own registers hold them. The same stepping on a host linked without the object's `.eh_frame` and `.debug_frame` fails.
  - Android x86-64 `tc-r15` objects executed natively (parity, callee-saved stress, lifecycle, and `gdb` breakpoint entry counters); the per-PC live `gdb` unwinding above runs on SysV only.
  - AArch64 Linux and Android: a static per-PC frame simulation of the decoded fast range checked against `.debug_frame` and `.eh_frame`, and execution under `qemu-aarch64` (signal probes, live parity); no live `gdb` unwinding runs on AArch64.
  - The Section 6.3 benchmark for x86-64 SysV with paired PMU core cycles on every blocking arm, both cold-TLS arms included. `run_bench.aln --build-base-rev` builds the pre-Wave-4A-1 baseline and the new side itself, each from a clean commit in a disposable worktree (a Stage-2 == Stage-3 fixed point).
    It records both commits, their build-input tree ids, and all four binary hashes; a caller-supplied `--base-alien` binary is recorded as unverified external provenance.
    A cancelled run leaves no build or copied binary behind (Sol R4-L1): a detached watchdog that outlives the runner stops the process group of any worktree build still running, then removes the worktrees and the temporary directory.
  - The Win64 fast bodies executed with the Win64 convention on the Linux host; every ELF, COFF, and Mach-O object, twin, and manifest passed the Section 6.3 gate.
- **Pending native runners:** macOS `ld64 -dead_strip` link-and-execute (the Test #12 Apple arm), physical Android 11+ TBI devices, and native AArch64 PMU timings for the no-regression rule. The Windows `RtlVirtualUnwind` run at every prologue and epilogue PC passed in Wave 4F-3 (Section 7.7).
- **Fail-closed until then:** Win64 Tier 2 stays declined by default. The leaf driver accepts a Win64 Tier-2 outcome only under the `--win64-leaf-tier2` opt-in, whose live `RtlVirtualUnwind` gate passed in Wave 4F-3; the other pending runs add evidence on their hosts and change no emitted code.

### 7.2 Wave 4B Scope, Per-Target Before/After Measurements, and Pending Native-Runner Dispositions

- **Recorded disposition (Opus R1-M2, Sol R1-M2, Sol R1-M3, Sol R1-M4, Opus R1-L2):** the Wave 4B CI host is Linux x86-64. Every Section 5.2 and Section 6.3 requirement remains in force; this section records exactly what ran live on the Linux x86-64 host versus what awaits external native CI runners, so no unrun platform arm is overstated.
- **Ran live on the Linux x86-64 host (`tests/multi_target/leaf_cabi_w4b.aln`, 0 FAIL, 0 SKIP):**
  - **Linux x86-64 `gs:` (FSGSBASE ON & `getauxval` OFF), Linux x86-64 `--lib-tc=r15`, and Android x86-64 `tc-r15`:**
    - 8-thread Test #13a, nested callbacks Test #13b (outer modes `0`, `1`, `2`, `3`), actor Test #13c, FSGSBASE on/off Test #13d, and 8-thread mixed `gs` + `r15` `.a`/`.so` Test #13e.
    - Fail-closed static verifier (100% function coverage with zero CRT/PLT skip; 30 synthetic + 27 real ELF `.o`/linked `.so` `llvm-objdump` mutation negatives) + dedicated `r15`-only `strace` + `gs` positive control Test #13f, plus counterfactual Test #13g with live forced-slow `xfn_1` entry witness (`%gs:320` / `320(%r15)`).
  - **Win64 COFF (`x86-64-pc-windows-msvc`, `--verify-ir`):**
    - SEH unwind audit (`ALLOC_SMALL size=40` on `rt_lib_enter`, 4-slot + `TC[70064]` guard on exports) plus live `ms_abi` COFF loader execution (`host_w4b_win64_emu.c`, where `TlsGetValue` clears `LastError` like real Windows).
    - Exercises lazy init + `LastError` preservation, 100 fast-path `LastError` calls, counterfactual arm (1) with live `320(%r15)` `xfn_1` witness, poisoned `TC[70064]` decline, and nested callbacks across outer modes `0`, `1`, `2`, `3` + callback trap sentinel.
    - Runs 8-thread x 300-iteration concurrent stress asserting `TC[70040] == TC[208] == TC[70064] == 0` and `rt_lib_err_active == 0`.
  - **Linux AArch64 (`aarch64-linux`, `--verify-ir`) under `qemu-aarch64`:**
    - Freestanding `clone(2)` + `futex(2)` + `TPIDR_EL0` pthread host (`host_w4b_a64.c`) executing 8-thread Test #13a, nested callbacks Test #13b (modes `0`, `1`, `2`, `3`), and real runtime-owned actor Test #13c.
    - Runs counterfactual Test #13g arms (1)+(2)+(3) with live `[x28, #320]` `xfn_1` entry witness, poisoned `TC[70064]` decline, and classified-lane staging Test #13h.
- **Per-target Before (`8085444fe3`, Stage-2 == Stage-3 `05fc428a...`) vs After (`f439dbd5...`) paired interleaved measurements (Sol-R2-M1):**
  - All native x86-64 rows use 9 alternating interleaved pairs (`base`, `head` / `head`, `base`) pinned via `taskset` to an SMT-sibling-verified `>=95%` idle CPU: `perf stat -x, -e cycles,instructions` minus `"none"` init-only for warm/fallback arms, and 9 interleaved `COLD_T=2000` per-thread `perf_event_open` PMU trials for both cold-TLS arms.
  - Every Linux x86-64 PMU row reports exact `delta = after - before`, exact Section 6.3 threshold `limit = max(0.02 * base, 3.00 cyc)`, and honest `PASS`/`FAIL` outcome (0 violations across all 29 native Linux/Android PMU rows).
  - **Linux x86-64 `gs:` (pinned CPU 133, `min_sib_idle = 0.9666`, 13/13 PASS):**
    - `read_u8/leaf`: `2.48 -> 2.45 ns`, `7.12 -> 7.13 cyc` (`delta +0.01`, `limit +3.00`, `26.0 -> 26.0 ins`, **PASS**).
    - `add1_int_pure/leaf`: `2.48 -> 2.14 ns`, `7.25 -> 6.21 cyc` (`delta -1.04`, `limit +3.00`, `33.0 -> 33.0 ins`, **PASS**).
    - `noop_alloc/cs`: `50.34 -> 50.46 ns`, `145.79 -> 146.72 cyc` (`delta +0.93`, `limit +3.00`, `233.6 -> 233.6 ins`, **PASS**).
    - `arm1_add1_2p60/cs`: `75.08 -> 75.83 ns`, `216.75 -> 219.50 cyc` (`delta +2.75`, `limit +4.33`, `615.8 -> 615.8 ins`, **PASS**).
    - `arm1_ptr_add_2p56/cs`: `47.90 -> 48.24 ns`, `138.18 -> 139.37 cyc` (`delta +1.19`, `limit +3.00`, `214.3 -> 214.3 ins`, **PASS**).
    - `read_u8/slow`: `46.96 -> 47.05 ns`, `135.65 -> 136.02 cyc` (`delta +0.37`, `limit +3.00`, `192.3 -> 192.3 ins`, **PASS**).
    - `add1_int_pure/slow`: `45.72 -> 45.95 ns`, `131.94 -> 132.65 cyc` (`delta +0.71`, `limit +3.00`, `187.3 -> 187.3 ins`, **PASS**).
    - `arm2_cold_tls_read_u8/cs`: `40.0 -> 40.0 ns`, `34.00 -> 35.00 PMU cyc` (`delta +1.00`, `limit +3.00`, **PASS**; `read_u8`/`xa_lf_fast_read_u8` opcodes unchanged).
    - `arm2_cold_tls_noop_alloc/cs`: `6510 -> 6510 ns`, `22931.00 -> 22700.00 PMU cyc` (`delta -231.00`, `limit +458.62`, **PASS**).
    - `arm3_nested_noop_alloc/cs`: `55.74 -> 56.17 ns`, `162.03 -> 162.81 cyc` (`delta +0.78`, `limit +3.24`, `299.6 -> 297.6 ins`, **PASS**).
    - `arm3_nested_read_u8/slow`: `54.05 -> 54.26 ns`, `156.34 -> 156.79 cyc` (`delta +0.45`, `limit +3.13`, `252.4 -> 250.4 ins`, **PASS**).
    - `arm4_trap_null_write/cs`: `91.67 -> 92.12 ns`, `264.49 -> 266.43 cyc` (`delta +1.94`, `limit +5.29`, `661.7 -> 660.7 ins`, **PASS**).
    - `equal_gs_noop_alloc` (`old_gs == tc` skip): `33.26 -> 19.62 ns`, `97.71 -> 57.91 cyc` (`delta -39.80` / `-40.7%` / `1.69x` faster, `limit +3.00`, **PASS**).
  - **Android x86-64 `tc-r15` (native Linux execution, pinned CPU 15, `min_sib_idle = 0.9599`, 8/8 PASS):**
    - `noop_alloc/cs`: `21.83 -> 16.06 ns`, `63.05 -> 46.80 cyc` (`delta -16.25` / `-25.8%`, `limit +3.00`, `258.4 -> 205.4 ins`, **PASS**).
    - `arm1_add1_2p60/cs`: `48.75 -> 48.86 ns`, `141.16 -> 141.07 cyc` (`delta -0.09`, `limit +3.00`, `634.6 -> 587.6 ins`, **PASS**).
    - `arm1_ptr_add_2p56/cs`: `19.08 -> 14.24 ns`, `55.13 -> 40.99 cyc` (`delta -14.14` / `-25.6%`, `limit +3.00`, `235.1 -> 188.1 ins`, **PASS**).
    - `arm2_cold_tls_read_u8/cs`: `40.0 -> 40.0 ns`, `41.00 -> 28.00 PMU cyc` (`delta -13.00`, `limit +3.00`, **PASS**).
    - `arm2_cold_tls_noop_alloc/cs`: `6670 -> 6520 ns`, `23391.00 -> 23006.00 PMU cyc` (`delta -385.00`, `limit +467.82`, **PASS**).
    - `arm3_nested_noop_alloc/cs`: `22.52 -> 22.41 ns`, `65.06 -> 65.12 cyc` (`delta +0.06`, `limit +3.00`, `266.4 -> 270.4 ins`, **PASS**).
    - `arm3_nested_read_u8/slow`: `18.46 -> 19.47 ns`, `53.21 -> 56.02 cyc` (`delta +2.81`, `limit +3.00`, `221.1 -> 225.1 ins`, **PASS**).
    - `arm4_trap_null_write/cs`: `66.04 -> 63.38 ns`, `190.86 -> 182.99 cyc` (`delta -7.87` / `-4.1%`, `limit +3.82`, `683.5 -> 633.5 ins`, **PASS**).
  - **Linux x86-64 `--lib-tc=r15` (Wave 4B-2 paired vs `base` Linux `gs:`, pinned CPU 3, `min_sib_idle = 0.9833`, 8/8 PASS):**
    - `noop_alloc/cs`: `54.42 -> 18.67 ns`, `156.72 -> 53.84 cyc` (`delta -102.88` / `2.91x` faster, `limit +3.13`, `233.7 -> 205.4 ins`, **PASS**).
    - `arm1_add1_2p60/cs`: `85.12 -> 56.60 ns`, `243.50 -> 162.55 cyc` (`delta -80.95` / `1.50x`, `limit +4.87`, `615.9 -> 587.7 ins`, **PASS**).
    - `arm1_ptr_add_2p56/cs`: `51.58 -> 16.35 ns`, `147.18 -> 47.11 cyc` (`delta -100.07` / `3.12x`, `limit +3.00`, `214.4 -> 188.1 ins`, **PASS**).
    - `arm2_cold_tls_read_u8/cs`: `40.0 -> 40.0 ns`, `34.00 -> 31.00 PMU cyc` (`delta -3.00`, `limit +3.00`, **PASS**).
    - `arm2_cold_tls_noop_alloc/cs`: `6931 -> 6961 ns`, `25239.00 -> 25080.00 PMU cyc` (`delta -159.00`, `limit +504.78`, **PASS**).
    - `arm3_nested_noop_alloc/cs`: `60.82 -> 25.03 ns`, `174.74 -> 71.91 cyc` (`delta -102.83` / `2.43x`, `limit +3.49`, `299.7 -> 270.4 ins`, **PASS**).
    - `arm3_nested_read_u8/slow`: `57.95 -> 21.90 ns`, `166.58 -> 62.66 cyc` (`delta -103.92` / `2.66x`, `limit +3.33`, `252.4 -> 225.2 ins`, **PASS**).
    - `arm4_trap_null_write/cs`: `100.34 -> 71.55 ns`, `291.08 -> 200.69 cyc` (`delta -90.39` / `1.45x`, `limit +5.82`, `661.8 -> 633.5 ins`, **PASS**).
  - **Win64 COFF `ms_abi` live loader on Linux x86-64 (emulated Win32 TLS shims, paired `base` vs `head` COFF objects, pinned CPU 137, `min_sib_idle = 0.9764`, 8/8 PASS on Linux host; native Windows OS hardware PMU cycle admission awaits an external native Windows CI runner):**
    - `read_u8/leaf`: `3.54 -> 3.86 ns`, `10.22 -> 11.23 cyc` (`delta +1.01`, `limit +3.00`, `28.0 -> 28.0 ins`, **PASS**).
    - `noop_alloc/cs`: `38.19 -> 33.92 ns`, `110.80 -> 98.15 cyc` (`delta -12.65` / `-11.4%`, `limit +3.00`, `378.7 -> 315.7 ins`, **PASS**).
    - `arm1_add1_2p60/cs` (overflowing `add1` / Tier-2-declined fallback): `61.90 -> 58.26 ns`, `177.57 -> 168.24 cyc` (`delta -9.33` / `-5.3%`, `limit +3.55`, `728.9 -> 665.9 ins`, **PASS**).
    - `arm1_ptr_add_2p56/cs` (`ptr_add(2^56)` / Tier-2-declined fallback): `39.81 -> 31.90 ns`, `115.36 -> 92.64 cyc` (`delta -22.72` / `-19.7%`, `limit +3.00`, `370.3 -> 307.2 ins`, **PASS**).
    - `arm2_cold_tls_read_u8/cs`: `40.0 -> 40.0 ns`, `34.00 -> 28.00 PMU cyc` (`delta -6.00`, `limit +3.00`, **PASS**).
    - `arm2_cold_tls_noop_alloc/cs` (cold-TLS attach): `8463 -> 8463 ns`, `29061.00 -> 28571.00 PMU cyc` (`delta -490.00`, `limit +581.22`, **PASS**).
    - `arm3_nested_noop_alloc/cs`: `40.17 -> 36.19 ns`, `116.65 -> 105.24 cyc` (`delta -11.41` / `-9.8%`, `limit +3.00`, `384.8 -> 372.8 ins`, **PASS**).
    - `arm4_trap_null_write/cs`: `86.15 -> 83.27 ns`, `249.56 -> 242.01 cyc` (`delta -7.55` / `-3.0%`, `limit +4.99`, `810.7 -> 757.6 ins`, **PASS**).
  - **AArch64 Linux static prologue-store counts & `qemu-aarch64` emulated host observations (9 paired interleaved trials on pinned CPU 111; NOT native ARM64 PMU cycles, as native ARM64 hardware PMU cycle admission awaits external bare-metal ARM64 CI runners):**
    - Static pre-attach prologue stores before `bl rt_lib_attach_tc` (`llvm-objdump` verified): `a64_zero_i64` `18 -> 10` (`-8`), `a64_one_gpr` / `noop_alloc` `18 -> 11` (`-7`), `a64_mix_1g_10f` `18 -> 15` (`-3`), `a64_mix_10g_1f` `18 -> 15` (`-3`).
    - `qemu-aarch64` emulated wall time: `noop_alloc/cs` `415.41 -> 309.18 ns` (`-25.6%`), `arm1_add1_2p60/cs` `806.92 -> 661.85 ns` (`-18.0%`), `arm1_ptr_add_2p56/cs` `365.00 -> 277.20 ns` (`-24.1%`), `arm3_nested_noop_alloc/cs` `406.75 -> 385.45 ns` (`-5.2%`), `arm4_trap_null_write/cs` `899.79 -> 786.89 ns` (`-12.5%`).
- **Pending external native CI runners (not runnable on this Linux x86-64 host):**
  - Native Windows OS CI runner for hardware PMU cycle admission. The `RtlVirtualUnwind` gate and real-kernel `TlsGetValue`/`GetLastError` execution ran live on Windows 11 in Wave 4F-3 (Section 7.7), qualifying the `--win64-leaf-tier2` opt-in.
  - Bare-metal ARM64 Linux, Apple Silicon (`aarch64-apple-darwin` / `ios` / `ios-sim`), and Android ARM64 (`aarch64-linux-android`) hardware runners for native ARM64 hardware PMU cycle admission and Darwin/Bionic live sign-off.
  - A host or VM booted with kernel `nofsgsbase` (`CR4.FSGSBASE = 0`) for hardware `#UD` enforcement of the Test #13f `r15`-only `strace` arm (the Linux host masks `AT_HWCAP2` bit 1 via `getauxval` interposition and pairs it with the fail-closed static `rdgsbase*`/`wrgsbase*` verifier).

### 7.3 Wave 4C: Leaf C-ABI Coverage Unlocks (Landed)

- **Post-unbox block-budget admission & jump-chain merging (`src/xa_be_leaf_unify.aln`, `src/xa_be_leaf_splice.aln`, `src/xa_be_leaf_rw.aln`, `src/xa_be_leaf_rw2.aln`, `src/xa_be_leaf_rw3.aln`):**
  - Separates pre-unbox admission and helper-splice DP caps (`xa-be-leaf-ub-pre-max-blks = 512`, `xa-be-leaf-ub-pre-max-insts = 2560`) from the emitted post-unbox clone cap (`xa-be-leaf-ub-max-blks = 96`, `xa-be-leaf-ub-max-insts = 640`), enforced on `lfn-unpriv` in both the unboxer and the independent replay validator (`xa-be-leaf-ub-verify-fn`).
  - Adds rewrite rule `R10m` (non-cold single-predecessor jump-chain merge, guarding against R6-converted `conv` blocks) invoked after round 1 and post-search when block count exceeds `96`.
  - Upgrades replay effect verification (`xa-be-leaf-ub-eff-replay`, chronological `O((|log| + total_split_copies) * max_blk_eff)` plus constant work on empty traces,
    accounting for `R0` split-copy fanout; the 2560-inst cap bounds input instructions, not copied trace volume) and exit accounting (`xa-be-leaf-ub-exit-maps`,
    path-compressed memoized `xa-be-leaf-ub-owner-memo`, `O(N + |log|)` skipping non-exits) over `R0` splits and `R10m` merges.
  - Maintains incremental `O(1)` lookup indexes (`defm`/`uc`/`useb`/`pc`/`preds`) on `ref`; `R10` (`xa-be-leaf-rw-del-def`/`rm-inst`) still scans and rebuilds the
    instruction-list prefix (`O(I)` per deletion, up to `O(I^2)` for `I` dead defs in one block), while `R10p` touches only predecessor blocks (scaling with target
    parameter width plus total inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG).
  - Separates `touched` and `keep-w2` costs into `iv-analyze`, W2 candidate index construction (`refs-to` avoids an `order` scan for 0 or 1 distinct predecessor while
    still inspecting scanned terminators and returned edges, and scans `order` on multi-pred joins), per-division classification (`alias-src`, `idom` chain walks in
    `xa-be-leaf-iv-dom-p`, and cold-arm checks), and `O(V + E)` worklist reachability propagation from NON_PRE seed blocks.
  - Caches `tch` as a conservative over-approximation (not exact): an `R10` deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only conservatively declines a later `R8` (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
  - Pre-filters `R3`/`R3w`/`R5`/`R5u`/`R7b`/`R5f` candidates, caps applier attempts at `1024 + 12 * (blks + insts)` (bounding attempts, not per-attempt work; `R1`/`R8`
    still prune via a CFG walk per successful step), and applies a batch-end `>= 96` bailout cutoff heuristic (not a proof of permanence, since later CFG pruning can
    drop a bailout) plus early non-convergence bailout so measured 500-block Tier-0 stress fixtures (arithmetic and string-data) compile in `< 0.5 s` on quiet runs.
  - Admits `fn-pre` against the full module `data-map` (no early non-BigInt data rejection) while keeping the final empty-`data-map` verification on `lfn-unpriv` as the soundness backstop, so dead `h.const` string/byte data removed by `R10` and cold `(error "...")` or out-of-fixnum string arms pruned by `R1`/`R8` unlock Tier 1 / Tier 2 cleanly.
- **Tier-2 arithmetic bailout & verified non-trapping divisions in `PRE` (`src/xa_be_leaf_rw3.aln`, `src/xa_be_leaf_unify.aln`, `src/xa_be_leaf_mir.aln`, `src/xa_be_leaf_a64.aln`, `src/xa_be_leaf_frame.aln`):**
  - Preserves exact BigInt overflow, divide-by-zero, `MIN_FIXNUM / -1`, `INT64_MIN / -1`, and floored negative-modulo semantics for `rt_mul2`, `rt_div2`, `rt_mod2`, `rt_add2`, and `rt_sub2` on x86-64, AArch64, and Win64 (Win64 Tier 2 stayed fail-closed to Tier 0 until Wave 4F-3).
  - Reorders clone verification so MIR division proof (`xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p`) runs before `xa-be-leaf-prefix-ok-ex2-p`; only when MIR division verification succeeds are `div`/`idiv`/`sdiv`/`udiv` admitted as pure replayable ops inside `PRE`.
  - Precomputes `xa-be-leaf-ub-keep-w2-map` once per round (separating `iv-analyze`, W2 indexing via `xa-be-leaf-rw-w2-index`, and per-division `alias-src`/`idom`/cold-arm classification) so `R1` never folds away a witness marked as the sole surviving W2 division witness at round start when its cold arm can be converted to an `R8` bailout.
- **Bucket B0/B1 false-rejection unlocks (`src/xa_be_leaf_rw.aln`, `src/xa_be_leaf_iv.aln`, `src/xa_be_leaf_mir.aln`, `src/xa_be_leaf_a64.aln`, `src/xa_be_x64_leaf.aln`, `src/xa_comp_mod_obj.aln`):**
  - **Ordered W2 division witnesses & copy-alias / peephole support:** extends AIR and MIR W2 verification to ordered nonzero compares against signed 32-bit immediates
    (`x > 0`, `x >= 1`, `x < 0`, `x <= -1` and negated edges), straight-line copy aliases (`same-val-p`, excluding AArch64 reg 31 `SP`/`XZR`), AArch64 `tbz`/`tbnz`
    bit 63, AArch64 peephole-fused `ccmp-i` chains (strictly allowlisted condition codes, operand bounds, and `eq`-edge rejection), and `cmov`/`csel` (including `xzr=31`) in `zwalk`.
  - **Constant-BigInt comparison collapse (`R1b`):** plumbs immutable out-of-fixnum-range module BigInt constants (`xa-be-leaf-mod-data-pack`) into the unboxer and replay
    validator so comparisons between proven 61-bit fixnums and out-of-range BigInt bounds (e.g. `INT64_MIN`, `INT64_MAX`, `2^64`) fold deterministically while `lfn-unpriv`
    is still verified against an empty `data-map`.
  - **Loop-header constant-offset IVs (rule (f)):** extends `xa-be-leaf-iv-hdr-phi` / `xa-be-leaf-iv-closed-f` to recognize `(l.add|l.sub X (imm-i c))` in loop-header bounds
    with wrap-safe overflow guards and raises `xa-be-leaf-iv-idom-fix` from `256` to `1024` for 512-block pre-unbox graphs.
- **Wave 4C verification (`tests/multi_target/fixtures/leaf_cabi/pc_w4c.aln`, `tests/multi_target/leaf_cabi_w4c.aln`, `bench/leaf_cabi/qualify.aln`, `tests/compiler/selftest/xa_be_leaf_tests*.aln`):**
  - Unit & adversarial negatives in `xa-be-leaf-selftest-all` (pre/post caps, dead/live non-BigInt static-data acceptance/rejection, `R10m` cold/conv/double-merge negatives,
    `R1b` data/in-range negatives, loop-header offset wrap/non-8 negatives, x86-64 & AArch64 ordered W2 / unknown-cc `ccmp-i` / reg-31 / `cmov` / `csel` / `PRE` division negatives).
  - Full 8-target Section 6.3 qualification matrix in `bench/leaf_cabi/qualify.aln` (`q-w4c-matrix`, CWD-independent via `ALIEN_SCRIPT_PATH`), including `w4c_checked_div_t1`
    (inlined `(error "...")` helper under caller `(> b 0)` guard) and `w4c_cold_str_t1` (cold-arm string comparison below `-2^60`), both pinned at Tier 1 on all 8 targets.
  - Live parity execution and 500-block Tier-0 `< 1.0 s` compile-time guard in `tests/multi_target/leaf_cabi_test.aln` across Linux x86-64 `gs:`, Linux x86-64 `--lib-tc=r15`,
    Android x86-64 `tc-r15`, freestanding AArch64 under `qemu-aarch64` (zero TC reads on fast calls + verified bailouts on `add`/`sub`/`mul`/`div`/`mod` overflow/underflow/div0),
    and Win64 COFF `ms_abi` (`host_w4c_win64.c`: zero `TlsGetValue` calls and `LastError` preservation on all 8 Win64 Tier-1 leaves + bit-exact `add`/`sub`/`mul`/`div`/`mod`/cold-string parity).

### 7.4 Wave 4D: Zero-Alloc `u64`/`i64` Conversion & Helper-Loop Leaf Unlocks (Landed)

- **Multi-value exact-arity helper splicing (`src/xa_be_leaf_splice.aln`):**
  - Generalizes `xa-be-leaf-sp-callee-ok-p`, `xa-be-leaf-sp-dag`, `xa-be-leaf-sp-mk-frame`, `xa-be-leaf-sp-scan-blks`, and the independent post-splice correspondence verifier
    (`xa-be-leaf-sp-verify`) to splice module-local helpers returning `k >= 1` values `(values ...)`: ordinary `call` sites must match ordered destination arity and types
    against the callee's return signature, while `tailcall` sites must match the caller's ordered return-type list, and the root C-ABI export still requires a single return.
  - Fixes `xa-be-x64-leaf-index` (`src/xa_be_x64_leaf.aln`) and `xa-be-a64-leaf-index` (`src/xa_be_a64_prog_b.aln`) to skip leading alignment directives (`50`/`51`/`191` on
    x86-64; `'align8`/`'align16`/`'align32` on AArch64) so loop-aligned module-local `def-` helpers are never dropped from the leaf function index, and omits unreferenced
    shared `xa-be-x64-tramp-shared-helpers` when every export in an object selects a leaf trampoline.
  - Stages constant divisors for 64-bit `l.urem`/`l.srem` in scratch `x17` inside `xa-be-a64-emit-divrem` (`src/xa_be_a64_isel_a.aln`) so frameless AArch64 W1 leaves never
    spill a live GPR to `tmp1`.
- **Closed-network `u64` box/unbox & modulo cancellation (`R5u` immediate + `R5u64`, `src/xa_be_leaf_rw3.aln`, `src/xa_be_leaf_unify.aln`):**
  - Extends `R5u` to both `rt_w1d_u64_to_val` and `rt_u64_to_val`, including immediate `(imm-i k)` arguments whose unsigned 64-bit value lies in `[0, 2^60 - 1]` (declining
    `>= 2^60` and negative two's-complement bit patterns).
  - Adds rewrite rule `R5u64` (`xa-be-leaf-rw-r5u64`): computes the closed forward network of `rt_w1d_u64_to_val` / `rt_u64_to_val` boxed values flowing through block-parameter
    loops, verifies every consumer is an R4 `rt_w1d_val_to_low_u64` unbox (2-arm diamond or bare call), an `int` type guard, an unsigned `< 0` test (folded to false), or a
    `rt_mod2` diamond with a proven positive fixnum divisor carrying a re-derived W1/W2 nonzero witness (2-arm, 3-arm `keep-w2`, and up to 4 single-entry pure jump hops).
  - Strictly validates fast-arm def-use equivalence (`xa-be-leaf-rw-u64-mod-fast-eq`: exact `(v, d)` unboxed `l.srem`, `dk == 1` zero, power-of-two mask/shift, or verified
    signed Granlund-Montgomery strength-reduced `l.srem` including `-O2` `(q << k) - q` for `dk = 2^k - 1`, `(q << k) + q` for `dk = 2^k + 1`, and `_c64_` materialized
    wide-constant divisors `(l.add (i dk) (i 0))`, with optional floored-mod sign adjustment and zero stray `l.srem`), validates 3-arm inner `(l.ne wd 0)` polarity,
    requires every `l.sar`/`l.lt`/`l.and` word use to belong to a matched consumer rewrite, and checks `xa-be-leaf-rw-closure-empty-p` on all keys BEFORE deleting boxes.
  - Retypes the closed network to raw `i64` (rewriting `rt_mod2` to `l.urem` with a 5-tuple `'R5u64add` replay record verified by `xa-be-leaf-ub-eff-replay`), and removes the
    now-dead boxing calls with zero BigInt allocation even on full 64-bit unsigned values `>= 2^60`.
  - Cost model: repeated-scan `grow` and `prune` fixpoint loops plus candidate-key consumer checks and multi-predecessor `order` scans, bounded by the pre-unbox size caps
    (`<= 512` blocks / `<= 4096` instructions), while maintaining exact incremental `defm`/`uc`/`useb`/`pc`/`preds` indexes.
- **Interval-domain precision & checked relational implication (`src/xa_be_leaf_iv.aln`):**
  - **Checked relational implication `imp` (`n > 0 => p >= 8`):** tracks per-block entry implications from non-negative `n` to `tagged-56-ptr` parameters `p` seeded by
    `(or (= p 0) (= n 0))` entry guards, strictly restricting admitted `n`, `p`, and derived sub-count chain parents to values **live-in** at the block (a block parameter or
    a value whose defining block strictly dominates the block; never loop-local or backedge-only definitions), applied by Modus Ponens on outgoing edges where `lo(n) > 0`, and
    independently re-verified (including live-in domination) post-fixpoint by `xa-be-leaf-iv-imp-sound-p` inside `xa-be-leaf-iv-chk-blk`.
  - **Non-negative mask remainder (`xa-be-leaf-iv-mask-rem`):** bounds `x - (x & m)` (following single-source block parameters and `l.fix.word` with effective `floor8(m)`) to
    `[0, min(hi(x), (-m) - 1)]` when `lo(x) >= 0` and `m = -2^k`.
  - **Binary-search midpoint convexity (`xa-be-leaf-iv-mid`) & directional Cousot-Cousot widening:** bounds `a + (((b - a) >>_arith k) & -8)`, `a + (((b - a) >>_arith k0) << 3)`
    (`sh-s == 3`, `k0 > 3`, declining `sh-s >= 4`), and unmasked `a + ((b - a) >>_arith k)` under wrap-free `b - a`, and widens unmatched `Z`-proven loop-header parameters
    directionally on `gn > 1` while tracking published outgoing edge-envs (`eenv`) and indirect `br`/`l.select`/`mid`/`imp` reader edges so fresh replay reaches a verified
    post-fixpoint on every step.
  - **Path-sensitive `l.select` refinement (`xa-be-leaf-iv-select-eval`):** refines `env` under the true and false compare arms of `(l.select c x y)` with bounded 3-hop pure
    local re-evaluation (`l.sar`/`l.shr`/`l.shl`/`l.add`/`l.sub`/`l.fix.word`), tightening `u32 -> i32` wraps and upper-clamped selects to exact ranges.
- **Constant-BigInt tag-6 fold, framed C-stack cap, & x86-64 leaf-clone frame preservation (`src/xa_be_leaf_rw.aln`, `src/xa_be_leaf_frame.aln`, `src/xa_be_leaf_a64.aln`, `src/xa_be_leaf_unify.aln`, `src/xa_be_x64_api.aln`):**
  - Adds `R1bt` to fold tag-0 fixnum tests on immutable `bigs` BigInt constants `(h.const (data sym))` (tag 6) to the false arm and treats `bigs` `h.const` as side-effect-free
    during `touched` propagation while keeping empty-`data-map` verification on `lfn-unpriv` as the soundness backstop.
  - Raises the framed C-stack parameter limit from `10` to `16` on x86-64 (SysV and Win64) and AArch64, raises post-unbox clone caps to `384` blocks / `3072` instructions (with pre-unbox caps `768` blocks / `4096` instructions, changed-key worklist wakeups in `xa-be-leaf-iv-dependents-ck`, `R6` reuse of the interval analysis and touched-effect map (`"r6-an"` / `"r6-tch"`, seeded once before the `R6` pass, kept across in-place conversions, successful checked splits and rejected attempts, cleared on a new round or any applied non-`R6` rule), an `R6` pass that stops once the clone exceeds the block cap, the `96`-bailout early-cutoff heuristic anchored at `96`, `stalled` cutoff triggered above `max-blks`, and `R10m` merge pass cap at `16`, keeping 500-block Tier-0 stress compiles under `1.0 s`), and skips
    `remap-callee-saved` / `cold-call-wrap` / `shrink-wrap` / `compact-raw-frame` for all x86-64 leaf clones (`xa-be-leaf-ctx-of`) so spilling register-arg leaves with
    early-exit guards preserve their canonical entry frame for `xa-be-x64-leaf-ra-unframe`.
- **Wave 4D verification (`tests/multi_target/fixtures/leaf_cabi/pc_w4d.aln`, `tests/multi_target/leaf_cabi_w4d.aln`, `bench/leaf_cabi/qualify.aln`, `tests/compiler/selftest/xa_be_leaf_tests*.aln`):**
  - Adds 57 positive and adversarial negative unit self-tests in `xa-be-leaf-selftest-all` (`xa-be-leaf-stc-w4d-{air,iv,r2-iv,r2-rw}-cases`), full 8-target Section 6.3
    qualification in `bench/leaf_cabi/qualify.aln` (`q-w4d-matrix`, including `w4d_u64_mod7`, `w4d_u64_mod9`, and `w4d_u64_mod_max` at Tier 1), and live parity hosts (including
    fresh-process first-call `st2(buf, NULL, 3) == -77` NULL-pointer safety) across Linux x86-64 `gs:`, Linux x86-64 `--lib-tc=r15`, Android x86-64 `tc-r15`, freestanding AArch64
    under `qemu-aarch64`, and Win64 COFF `ms_abi` (`host_w4d_win64.c`).

### 7.5 Wave 4E: Residual Zero-Alloc Unlocks, 64-Bit `u64` Div/Rem Fast-Path, & Leaf Fast-Entry Alignment (Landed)

- **Interval-domain precision & generalized rule `(g)` (`src/xa_be_leaf_iv.aln`):**
  - **Exact 4-corner `l.mul` (`xa-be-leaf-iv-mul`):** computes all four signed corner products (`lo*lo`, `lo*hi`, `hi*lo`, `hi*hi`) with exact BigInt arithmetic and checks signed
    64-bit wrap freedom before collapsing to `[min, max]`, preserving tight bounds on variable-by-variable products such as `width * depth`.
  - **Strength-reduced linear combinations (`xa-be-leaf-iv-sr-lin`):** recognizes `(l.add (l.shl x k) x)` and its commuted form on a common base `x` as exact `(2^k + 1) * x`
    (for example `3 * width` and `5 * width`) without over-widening the sum of correlated operands.
  - **Exact 64-bit bitwise AND folding (`xa-be-leaf-iv-uand`):** folds singleton 64-bit unsigned constants `(l.and c1 c2)` bit-exact in `[0, 2^64 - 1]`, enabling constant-folded
    struct-header tag checks (`(10344 & 248) == 104`) after scalar replacement.
  - **Generalized lockstep rule `(g)` (`xa-be-leaf-iv-gparams`, `xa-be-leaf-iv-closed-g`):** extends rule `(g)` to both `i64` and `val` lockstep parameters carrying either
    loop-invariant `('var . k)` steps (such as `row_base += width`) or bounded non-negative latch-body `('latches . pairs)` increments (`acc += elem`), preserving checked
    post-fixpoint containment across nested and single-level scan loops.
- **Zero-alloc AIR-L rewrite unlocks (`src/xa_be_leaf_rw.aln`, `src/xa_be_leaf_rw2.aln`, `src/xa_be_leaf_rw3.aln`, `src/xa_be_leaf_unify.aln`, `+0` AIR opcodes):**
  - **Fresh non-escaping immutable pair & struct SRA (`R5s`):** eliminates fresh non-escaping `l.alloc` of tag-1 cons pairs (`hdr = 6152`) and tag-5 immutable structs/ADTs
    (`hdr & 248 == 104`) when every load is dominated by the initializing stores, forwarding field values, header word, interned symbol `l.eq`, and `nil` (`(l.eq w 7)`) checks
    directly and deleting the dead `l.tag`/`l.store`/`l.alloc` chain once `xa-be-leaf-rw-closure-empty-p` holds.
  - **Closed-network 64-bit unsigned `u64` & signed-bias `i64` arithmetic (`R5u64a`):** generalizes static BigInt lowering to closed networks of unsigned `U` (`[0, 2^64 - 1]`)
    and signed-bias `S` (`[-2^63, 2^63 - 1]`) values flowing through `rt_div2`, `rt_sub2`, `rt_mul2`, `rt_add2`, and `rt_b_{lt,le,gt,ge,num_eq}` diamonds plus post-`R1bt`
    straight-line calls. Lowers to native `l.udiv` (guarded by W2 `l.ne`/`l.gt 0`), `l.sub`, `l.umulh` + `l.mul` (guarded by `umulh == 0` and `>= 0` bailout), `l.add`,
    `l.sub.ovf` (`-1` with overflow bailout), `l.u*`/`l.*` compares, and bounded `< fx` fixnum reboxing, verified by fresh replay (`xa-be-leaf-ub-eff-replay`).
  - **Fixnum-constant equality `R3`-eq & multi-level `R7b` boolean select:** extends `R3` to fold fixnum-constant equality diamonds returning `(l.fix.word (l.shl (l.select ...) 3))`
    in both `"jump"` and `"ret"` arms, and extends `R7b` to canonicalize multi-level nested `i64` `l.select` chains over `val-bool` words (`7`/`15`).
  - **Single-predecessor phi elimination (`R10s`), guarded division W2 injection (`R9g`), & profitable late non-cold bailout (`R8nc`):** adds `R10s` (gated on `bigs`/`l.alloc`
    presence) to collapse dead single-predecessor joins exposed by branch pruning, `R9g` to inject explicit W2 `(l.ne d 0)` bail guards before un-witnessed divisions at
    `touched == false`, and `R8nc` to bail non-entry `touched == false` irreducible slow/error blocks (strictly preserving Theorem 2 `NON_PRE` on `l.load` and deferring fast
    `l.alloc`/`R5u64a` blocks ahead of non-deferred slow arms), gated by `xa-be-leaf-ub-r8nc-profitable-p` (`hi(av) >= 0` on `ret (var v)`) so error-only negative-return stubs
    never emit fake Tier-2 leaves. Pre-unbox admission caps rise to `768` blocks / `4096` insts (`R10m` owner-walk cap `1024`) while post-unbox clone caps remain `192` / `1536` (later raised to `384` / `3072`, Section 6.3).
- **MIR division verifier upgrades, private spill admission, & 16-byte x86-64 leaf alignment (`src/xa_be_leaf_mir.aln`, `src/xa_be_leaf_a64.aln`, `src/xa_be_leaf_frame.aln`, `src/xa_be_x64_opts_a.aln`, `src/xa_be_x64_peep.aln`):**
  - Extends `xa-be-x64-leaf-wwalk`/`zwalk` and `xa-be-a64-leaf-wwalk`/`zwalk` with private spill-slot `(cur < 0)` tracking and coinductive loop-invariant backedge closure, fixes
    `xa-be-x64-leaf-div-scan` when the divisor RA home is `rax` (`(gpr . 0)`) via straight-line `'rax` shadow tracking on `b1`, and admits peephole-inverted `je ovf` fallthrough
    in `xa-be-x64-leaf-sdiv-ex`.
  - Guards `xa-be-x64-lv-try-mov-next` against copy-retargeting across leaf `(xa-div ...)` tags, skips `slot-m` caching of `r11` right after a positive caller-stack load
    (`[rbp + >=16]`) so Wave 4A-3 spilled-home `r11`-dead invariants stay strict, and admits private immediate spill opcode `142` (`mov qword [rbp-off], imm32`, `off < 0`).
  - Emits 16-byte alignment (`(list 51)`) before both `c-sym` and `xa_lf_fast_<c-sym>` in `xa-be-x64-leaf-emit-tramp3`, eliminating misaligned fast-entry op-cache/BTB aliasing on
    hot x86-64 leaf kernels.
- **Wave 4E verification (`tests/multi_target/fixtures/leaf_cabi/pc_w4e.aln`, `tests/multi_target/leaf_cabi_w4e.aln`, `bench/leaf_cabi/qualify.aln`, `tests/compiler/selftest/xa_be_leaf_tests*.aln`):**
  - Adds 28 positive and adversarial negative unit self-tests in `xa-be-leaf-selftest-all` (`xa-be-leaf-stc-w4e-{iv,rw,mir}-cases` plus updated `768`/`769`-block and
    `4096`/`4097`-inst pre-cap checks), full 8-target Section 6.3 qualification in `bench/leaf_cabi/qualify.aln` (`q-w4e-matrix`, including `w4e_neg_err_stub` at Tier 0), and
    live parity hosts (`host_w4e.c`, `host_w4e_win64.c`) across Linux x86-64 `gs:`, Linux x86-64 `--lib-tc=r15`, Android x86-64 `tc-r15`, freestanding AArch64 under
    `qemu-aarch64` (verifying zero TC lookups on `w4e_u64_range_partition`, `w4e_struct_encode`, `w4e_sketch_query`, `w4e_guarded_div`, and `w4e_r8nc_fast_write` fast paths plus
    real Tier-2 bailouts), and Win64 COFF `ms_abi` (zero `TlsGetValue`, `LastError` preserved, 16-byte entry alignment).

### 7.7 Wave 4F-3: Win64 Tier-2 Leaf Bailout via the Live `RtlVirtualUnwind` Gate (Landed)

- **Section ordering note:** Wave 4E is Section 7.5 and the Wave 4F design is planned as Section 7.6. This section records the landed 4F-3 implementation and its gate results.
- **Opt-in (`--win64-leaf-tier2`, `src/xa_be_leaf_frame.aln`, `src/xa_comp_mod_obj.aln`):** `xa-be-x64-leaf-u-try` accepts a Win64 clone whose final MIR is Tier 2 only when the target descriptor's implementation chain carries `"win64-leaf-tier2"`.
  - The object CLI adds that tag for `--win64-leaf-tier2`, which requires `--lib` on `x86-64-pc-windows-msvc`. The `alien` CLI forwards the flag, and the flag is part of the `--mod-cache` key.
  - Without the flag, Win64 Tier-2 outcomes keep declining exactly as before. The default is fail-closed, as Section 7.6.3 requires while the supported-version matrix is limited to the qualified baseline.
  - Every other Win64 rule is unchanged and still applies:
    - the Tier-2 frame cap in `xa-be-leaf-desc-ok-p`, lowered from the design's 3968 B to 1024 B (the live gate sweeps frames up to 1016 B, and a 1024 B frame uses the same `UWOP_ALLOC_LARGE` encoding with no probe);
    - the final-stream checks of `xa-be-x64-leaf-final-ok-p` (exact epilogue immediately before every `ret` and the bailout `jmp`);
    - the cap's consequence that `xa-obj-x64-win64-probe-expand`, which fires only at `N >= 4096` and runs after that check, never puts an `op 182` probe in a Tier-2 body;
    - the Section 3.5 prefix and caller-stack load rules, and the `xmm6..xmm15` ban.
  - SysV, Android, and AArch64 objects are byte-identical, and so are Win64 objects built without the flag. With the flag, a Win64 export whose final MIR is Tier 1 keeps its tier and its fast-body bytes. Its frameless guard's branch displacements can still shift, because the objects around it changed layout.
- **Bailout jump encoding (amends the Section 7.6.3 plan):** the bailout keeps the existing direct `jmp rel32` (`E9`) to `xa_lf_slow_<c-sym>`.
  - The Windows x64 unwinder recognizes an epilogue at the current PC by its code bytes: an optional `add rsp, imm`, then `pop`s, then `ret`, a `jmp rel8/rel32` whose target lies outside the function's `[BeginAddress, EndAddress)`, or a `jmp [mem]` with ModRM `mod = 00`.
  - Microsoft's documented v1 epilogue grammar names only the memory-indirect `jmp`. The direct form is unwinder behavior that Microsoft's own compiler output relies on.
    - The Windows 11 system DLLs contain MSVC tail-call epilogues of exactly this shape: 141 functions in `ntdll.dll`, 88 in `kernelbase.dll`, 19 in `kernel32.dll`, and 650 in `ucrtbase.dll`.
    - For example, `RtlSetBits` in `ntdll.dll` ends `add rsp, 0x20; pop rdi; jmp RtlReleaseSRWLockExclusive`, a jump outside its own `.pdata` range.
    - Every exception unwound through those functions depends on the same recognition.
  - `xa_lf_slow_<c-sym>` is the next non-dot label, so the fast record's `EndAddress` is exactly the jump target. The Section 6.3 `.pdata` rule bounds `EndAddress` by the next owner, so CI rejects an `EndAddress` that would pull the target inside the range.
  - The live gate below also qualified both memory-indirect forms the plan named, `FF 25 rel32` and `48 FF 25 rel32`, by re-encoding at load time every bailout jump with enough alignment fill after it: 43 of 45 for `FF 25` and 41 of 45 for `48 FF 25`. The remaining stubs keep `E9`. All three encodings pass. The direct form needs no `.rdata` slot, no `ADDR64`/`DIR64` relocation, and no indirect branch in the MIR allowlist.
  - Some Tier-2 stubs have no fill byte after the jump, so the 6- or 7-byte indirect forms would also grow the code.
- **Live gate (`bench/leaf_cabi/win64_unwind_live.py`):** an optional runner; the build and CI never need it.
  - `plan` (any host) reads the `.alienlf` records and decodes each fast body. It classifies the prologue, the raw-argument saves, every epilogue, and the bailout stub, including its raw-argument reloads.
  - It writes a call spec that sweeps each export's C prototype: edge integers, NULL, valid, and wild pointers, and floats that differ by position.
  - The prototypes come from the header the compiler emitted with the object (`--emit-header`), never from re-parsing Alien source: exactly one prototype per leaf export, and only types the runner can marshal.
  - The spec keeps the declared C widths, which the runner passes through matching `ctypes` types.
  - Only calls with a `c-ptr` parameter and a wild pointer or out-of-buffer offset are marked as possibly faulting.
  - `run` (64-bit Windows, Python standard library only) has two image modes. It either maps the COFF object itself (imports resolved against the system DLLs, `.pdata` registered with `RtlAddFunctionTable`), or loads a DLL linked from the same object with the real Windows loader (`--dll`, ASLR base relocation, loader-registered `.pdata`). Either way `alien_lib_init` runs on the real Windows runtime.
  - Every export is called through a stub that loads sentinels into the eight Win64 nonvolatile GPRs and sets `EFLAGS.TF`. A vectored handler single-steps every executed instruction of the frameless `c-sym` entry and the fast body.
  - At EVERY executed PC it unwinds a copy of the live `CONTEXT` with the real `RtlLookupFunctionEntry` + `RtlVirtualUnwind`, using the documented leaf rule for frameless PCs. It requires the caller's Rip and Rsp, all eight sentinels, and unchanged `xmm6..xmm15`.
  - On every return from a fast body it checks the live registers: Rsp, the sentinels, all 128 bits of `xmm6..xmm15`, the 32-byte shadow space and stack arguments byte for byte, the caller's `LastError` (read from the TEB), and zero `TlsGetValue` calls. `TlsGetValue` is counted through an import thunk in the COFF mode.
  - On entry to `xa_lf_slow_<c-sym>` it checks that the PC starts the slow trampoline's own `.pdata` record and unwinds to the same caller.
  - After a bailout it also checks Rsp and the sentinels, that each raw register argument is back in its Win64 position (`rcx`/`rdx`/`r8`/`r9` or `xmm<pos>`), that the shadow space and stack arguments are untouched, and that `LastError` and the `TlsGetValue` count are unchanged.
  - A second phase re-enters every epilogue and bailout stub of every framed body from the live state just after the raw-argument saves. Rsp is constant from there to every epilogue, and every save slot is filled. The stub, reloads included, is then single-stepped for real, so stubs that no input reaches are covered too.
    - Every other decoded PC of a framed fast body that no call executed (body arms no input reaches, alignment fill) is then unwound from that same live state without being executed.
    - Both re-entry and probing depend on rsp being constant there. So `plan` refuses a framed body that has any of the following outside the prologue, the epilogues and the stub:
      - an instruction naming `%rsp`/`%esp`/`%sp`/`%spl`;
      - a push, pop, `pushf`, `popf`, call, `enter`, `leave` or `ret`;
      - an indirect jump.
    - It counts a `jmp` as an epilogue terminator only when its target lies outside the body, and it refuses a `ret` or outgoing `jmp` with no epilogue in front of it. Legacy prefixes (`rep`, `bnd` and so on) are stripped before any check.
    - Frameless fast bodies have no `.pdata` record. The leaf rule is checked at every PC a call executes, but full PC coverage is required only for framed bodies.
  - A third phase replays inputs that faulted inside a framed fast body without the sentinel stub, up to three per export. The OS dispatches each access violation from the exact faulting context through the leaf's `.pdata` to the host's `__try`/`__except`, and `RtlUnwindEx` unwinds the leaf frame.
    - Each replay must reproduce the original exception code and fast-body PC.
    - Divide and overflow faults, `NULL`-page accesses, and any fault on an input not marked as possibly faulting are failures.
  - Untraced native parity then calls every export for real and calls `xa_lf_slow_<c-sym>` directly, requiring equal return values and equal bytes over the 64 KiB argument buffer. Every input whose fast path faulted must also fault on the slow path.
  - In DLL mode the runner binds the DLL to the planned object.
    - Every fast body's bytes, outside relocation fields, must equal the object's.
    - Every loader `.pdata` record of a framed fast body and of each slow trampoline must match the object's record: same start, same end, identical `UNWIND_INFO`.
    - The DLL digest and `.text` RVA are recorded. Bailouts run the slow path through `rt_lib_enter`, `TlsGetValue`, `GetLastError`/`SetLastError`, and `:on-error`.
  - `check` requires:
    - a result produced from this exact object and plan (both digests recorded by `run`);
    - one traced result per planned call;
    - zero failures;
    - every decoded PC of every framed fast body unwound;
    - per-input native parity and fault parity with zero mismatches;
    - exactly the scheduled replays, each reproducing its traced fault;
    - in DLL mode, a binding of every fast and slow `.pdata`/`UNWIND_INFO` record and every fast body's bytes to the object;
    - at least one re-encoded jump in an alternate-encoding mode that has bailout jumps.
  - `mutate` builds the negative controls. A control passes only when its own object ran with full coverage and the gate reported failures.
  - `receipt` writes the committed receipt layout directly: modes, per-mode totals, and the host, compiler, and flag metadata from a `--meta` file.
- **Scope of the live evidence:** Windows 11 23H2 (build 22631) is the only build the available hosts run.
  - The Win64 Tier-2 cap is 1024 B; the largest frame swept live is 1016 B. Self-tests pin the cap at its boundary: 1024 is admitted, and 1040 (and 1032 with one callee-saved push) are refused.
  - `tests/multi_target/fixtures/leaf_cabi/pc_w4f3_cap.aln` exercises it end to end.
    - `w4f3_cap_in` needs a 1016 B `UWOP_ALLOC_LARGE` frame. It is Win64 Tier 2 and is run live.
    - `w4f3_cap_out` needs 1032 B. It declines on Win64 even with the opt-in, while staying Tier 2 on the other x86-64 targets.
  - The leaf clone size caps in effect for that evidence (192 blocks, 1536 AIR-L and 2048 MIR instructions; the AIR-L caps are now 384 / 3072, Section 6.3) kept frames far below the design's former 3968 B bound in practice.
  - Other Windows releases are covered by the shared unwinder behavior shown above, not by a live run.
- **Support policy (per Section 7.6.3):** Win64 Tier 2 stays disabled by default.
  - The `--win64-leaf-tier2` opt-in is qualified for the baseline the live gate covered, Windows 11 23H2 (build 22631).
  - The one version-sensitive behavior is the unwinder's recognition of a direct `jmp` that leaves the function, and MSVC output in the Windows system DLLs depends on it.
  - Static gates pin the layout the unwinder relies on: the Section 6.3 `.pdata` `EndAddress` rule and the final-stream exact-epilogue check.
  - Default enablement needs a named Windows support matrix with passing native linked-DLL sweeps on each supported release line, including the oldest supported baseline and any Windows Server line claimed, with near-cap frames and the negative controls, plus an enforced CI gate for the rerun triggers below.
  - The live gate MUST be rerun with the opt-in, and its receipt refreshed, whenever a change touches:
    - the Win64 leaf emitters (`xa-be-x64-leaf-*`: prologue, epilogue, bailout stub, raw-argument save plan);
    - the Win64 unwind collector (`xa-obj-x64-collect-unwind`, `xa-obj-x64-leaf-unw-close`);
    - the COFF `.pdata`/`.xdata` writer;
    - the leaf layout (fast/slow symbol order and alignment fill).
  - A native Windows CI host can run the same runner unchanged to add other Windows builds.
- **Result on Windows 11 x64 (build 22631)** (receipt `bench/leaf_cabi/win64_unwind_results.json`). Three Windows hosts across two device pools were checked, and all run this build.
  - 16 objects (every x86-64 leaf fixture plus the Section 6.1 kernels, built with `--win64-leaf-tier2`): 83 framed fast bodies, 53 of them Tier 2.
  - Every check passes in each of four modes: the COFF object with the direct `jmp rel32` bailout, the same object with the bailout jumps re-encoded as `FF 25 rel32` (47 of 53) or `48 FF 25 rel32` (45 of 53), and a DLL linked from the object and loaded by the Windows loader.
  - Per mode: 7,183 calls with 0 failures, and all 7,694 decoded PCs of the framed fast bodies unwound (1,074 of them probed).
  - 50 of the 53 Tier-2 stubs are reached by a natural bailout. `w4c_div_chain`, `w4d_mv_tri_split`, and `w4e_u64_range_partition` have no reachable bailout input, so re-entry covers them.
  - 5,800 fast returns pass the register, shadow-space, `LastError`, and `TlsGetValue` checks.
  - All 66 scheduled structured-exception replays unwind to the host handler. Each export replays its first three faulting inputs, which is 66 of the 96 in total.
  - All 129 fast-path faults fault on the slow path too.
  - Native parity is 6,523 / 6,523. In 8 of those calls both the export and `xa_lf_slow_<c-sym>` raise the same exception on a wild input.
  - All seven negative controls are rejected:
    - `add1_int_pure` `EndAddress + 1`: 4 failures, at the stub's `pop rbp` and `jmp`;
    - `add1_int_pure` `ALLOC_SMALL + 8`;
    - `w4f3_big_frame` `ALLOC_LARGE + 8`;
    - a compiler that maps Win64 f64 argument position `p` to `xmm(3 - p)`: the slow-entry register check and native parity both fail on `w4f3_fm2`;
    - in DLL mode, the unmodified DLL run against each of the three metadata-mutated objects: the DLL binding rejects all three.
- **Win64 Tier-2 exports the opt-in unlocks in the repository fixtures:** 53, across the Section 6.1 kernels and every leaf fixture (`pc`, `pc_odd`, `pc_ns`, `pc_w4a2`, `pc_w4a3`, `pc_w4c`, `pc_w4d`, `pc_w4e`, `pc_w4f3`, `pc_w4f3_cap`, and the `w4b_*` libraries).
- **Gates:**
  - `bench/leaf_cabi/qualify.aln` and `tests/multi_target/leaf_cabi_{test,c}.aln` build Win64 objects with `--win64-leaf-tier2`, and expect the same tiers there as on the other targets.
  - Dedicated default arms (`q-w64-default-off`, `lc-pb-target-default`) check that without the flag the Tier-2 kernels keep the general trampoline.
  - The Win64 `ms_abi` hosts of the Wave 4B/4C/4D suites keep running the default build.
  - The new `tests/multi_target/fixtures/leaf_cabi/pc_w4f3.aln` (`q-w4f3-matrix`, all 8 targets) covers f64 register arguments at Win64 positions unlike their FP count, an f64 stack argument, and an `UWOP_ALLOC_LARGE` frame (`N = 264 B`).
  - Driver-level self-tests in `xa-be-leaf-stc-t9-cases` run `xa-be-x64-leaf-u-try` on a Win64 target. With the opt-in tag they expect Tier 2 for `sdivu`, `sremu`, `add1`, and `write_i32`, and Tier 1 for `read_u8`. Without it they expect `sdivu` and `add1` to decline. Positional-register self-tests pin the Win64 and SysV raw-argument plans.
  - Refusing Win64 Tier 2 unconditionally fails the opt-in driver self-tests, and accepting it without the tag fails the default ones. Mapping f64 arguments to `xmm<3 - pos>` fails the positional self-tests, and the live gate's slow-entry check fails on that mutant's objects too.

### 7.8 Untagged Tier-1 Leaves: Raw `c-ptr` Carriers (R11p), Shift-Pair Cancellation (R12), and Induction Descale (R13) (Landed)

- **Problem:** before this change every `c-ptr` parameter entered the fast body as the tagged word `x << 3` (`tagged-56-ptr`): the `c-sym` entry paid one `shl` per pointer and the body paid a `shr 3` before every foreign access. Loop offsets derived from fixnum indices stayed scaled by 8 and paid a `sar 3` per load. On a u32 checksum loop with 16-bit and 32-bit masks (`w4g_chase`, the Section 7.8 reproducer), the x86-64 SysV `c-sym` plus fast body was 171 instructions.
- **Design rule:** all three rewrites are checked appliers in `src/xa_be_leaf_rw2.aln`, logged in the untrusted script and replayed by the translation validator exactly like R0..R11 (Section 3.4). Nothing in the safety model changes: the replay must still end in `ref == lfn-unpriv`, the unprivileged verifier, the Step 3f obligations, the effect and exit accounting, the MIR verifier, and the per-division witnesses all run unchanged on the result.
  - **Ordering:** they run in the final round after R6 and R6final and before R9g / R9, so division witnesses are computed (or guarded by R9g) on the untagged IR.
  - **Budget and fallback:** they draw on their own attempt counter (the global budget is restored afterwards), and `xa-be-leaf-ub-finish-pick` keeps the untagged completion only when it passes every completion check (budget left, block cap, final obligations, size cap); otherwise it completes from the pre-untag state. When the untagged completion is Tier 2 through an R9g bailout (untagging cancelled a divisor whose guard it could not descale), the completion without untagging is kept if it has no bailout at all, on every target. Untagging therefore never turns a qualifying AIR-L clone into a decline or a Tier-1 clone into Tier 2 through R9g. The x86-64 and AArch64 drivers (`xa-be-x64-leaf-u-try`, `xa-be-a64-leaf-u-try-td`) also retry the whole clone without the untagging passes whenever an untagged clone declines in the backend (for example when the x86-64 peephole elides the zero test a division witness needs), on the Win64 default that refuses Tier 2 only when untagging also added an R9g bailout (otherwise the clone without untagging is Tier 2 as well), and an untagged search whose clone the verifier or replay rejects is redone without them. A clone that qualifies is never compiled twice by a driver. The completion fallback mirrors every search check, R8nc profitability included.
  - **Compile time:** R12's in-place rewrites (shift cancellation, compare descale) preserve every surviving value and create no name, so they keep the cached interval analysis instead of dirtying it; the distribution rewrite creates a name and dirties it, and `xa-be-leaf-rw-fresh` never reuses a name the cached analysis still knows (a name deleted since the last analysis keeps its stale interval there). The untagging passes warm the analysis before each attempt so a failed attempt never discards it, and search and replay compute it at the same program states. `--lib -O2` compiles of the Section 6.1 kernels, `pc_w4a3` and `pc_w4e` stay within +1% of the instruction count without untagging on x86-64, AArch64 and Win64 (most are 2 to 3% lower, because the untagged bodies are smaller to compile).
  - **Immediates and widths:** every immediate is first reduced to its 64-bit machine word (`xa-be-leaf-iv-word`, Sol R4-1) and the signed word is used; every matched shift has exactly two operands, an `i64` destination and an `i64` source, and every compare operand is `i64` (a narrow shift wraps at its own width and never matches).
- **R11p (`raw-ptr56` carrier):** a `c-ptr` parameter whose remaining reads are only `(l.val.bits q)` words and pass-through edges (q the parameter or a pass-through block parameter carrying it) is retyped to `i64`, and every word becomes `(l.shl q (i 3))`.
  - The entry check is unchanged (`x >> 56 == 0`, else `xa_lf_slow_<c-sym>`), so `q < 2^56` and `q << 3` is bit-identical to the word the tagged entry passed. Every downstream value is unchanged.
  - The new tag `raw-ptr56` packs as `leaf-rawptr56`: the 56-bit check of `leaf-ptr56` with the raw register of `leaf-raw64` (x86-64 SysV and Win64 `c-sym` entries, AArch64 entries, framed Wave 4A-3 caller-stack loads `mov r, [rbp + 16 + slot]` / `ldr x, [x29, #16 + slot]`). Its interval seed is `[0, 2^56 - 1]` with `Z = false`, and it is excluded from the tagged fixnum register set (`fixr`), so no MIR head tag check is ever stripped on its account.
  - Tier-2 bailouts are unaffected: `c-sym` still enters with the raw C arguments, the save plan stores them before packing, and packing is the identity for this tag.
  - Any other read of the old `val` (a surviving `call.rt`, a store, a `ret`, an `h.refine`) fails the transaction.
  - Profitability filter: R11p applies when some word is read by a right shift by 3 (an address untag), or when every read of every word is a right shift by 3 or a compare with an immediate (both cancelled by R12; an unused pointer qualifies). A pointer used only in tagged arithmetic keeps `tagged-56-ptr` and its exact code.
- **R12 (exact shift-pair cancellation on `i64` words):**
  - `(l.sar (l.shl x a) b)` with x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr (l.shl x a) b)` with x in `[0, 2^(63-a) - 1]`, never drops a bit of x: it becomes x, `(l.shl x (a-b))`, or a right shift of x by `b-a`.
  - `(l.shl (l.sar x a) b)` with `a <= 3` and x proven `Z` becomes x, `(l.shl x (b-a))`, or `(l.sar x (a-b))`.
  - A compare of `(l.shl x a)` words (one shared a) against each other or immediates becomes the compare of the sources and the immediate words divided by `2^a` when every source is in the signed range above (unsigned compares: `[0, 2^(63-a) - 1]` and non-negative immediate words), because `x -> x * 2^a` is exact and strictly monotonic there. `l.eq` / `l.ne` need an exact multiple; ordered compares round toward the side that keeps the order (`x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff `x <= floor(k/2^a)`, and symmetrically with the immediate on the left), so a guard like `p > 0` on the tagged word stays a nonzero witness on the raw pointer.
  - `(l.add|l.sub w0 w1)` over single-use `(l.shl x a)` words and immediate words that are multiples of `2^a`, read by at least one and only by right shifts by a, becomes `t = (op x0 x1)` and `(l.shl t a)`, which is the same value modulo `2^64`.
  - Every range is read from the validator-recomputed interval analysis at the rewritten instruction's block.
- **R13 (scaled induction-variable descale):** a network of non-entry `i64` block parameters and `l.add`/`l.sub` steps by multiples of 8 whose entering values are immediate multiples of 8, members, or `(l.shl x (i 3))` words with x in the signed 61-bit range, and whose only other reads are `(l.sar m (i 3))`, is replaced in place by `sar(m, 3)`.
  - Every old step must be proven free of signed overflow from the interval of its operand. Members are then exact multiples of 8 on every execution, so the new step `m/8 +/- c/8` cannot overflow and equals `sar(m +/- c, 3)`, and each `(l.sar m (i 3))` read takes the descaled member directly.
  - A member read by anything else (an `l.and`, a store, a `ret`, a compare) fails the transaction.
- **Targets:** the rewrites are AIR-L only and target-independent. The ABI-visible change is the `leaf-rawptr56` entry packing, implemented for x86-64 SysV, Android `tc-r15`, `--lib-tc=r15`, Win64 (register and stack positions), and AArch64 Linux, Android, and Apple (register and stack positions).
- **Measured** (`-O2 --lib --strict-c-abi --strict-types --caps ffi`, instructions of `c-sym` plus `xa_lf_fast_<c-sym>` excluding NOP fill, before and after):
  - `w4g_chase` x86-64 SysV: 171 to 138 instructions, `fast_len` 587 to 511 B; the 2x unrolled hot loop drops from 26 to 22 instructions per two elements and the remainder loop from 18 to 14 per element (each counted from the loop top through its back branch).
  - `w4g_chase` AArch64: 120 to 112 instructions, `fast_len` 408 to 380 B. Win64: 183 to 157 instructions, `fast_len` 627 to 585 B.
  - Section 6.1 kernels, x86-64 SysV: `pkt_parse` 35 to 29, `u64_hash_16` 160 to 151, `buf_diff_32` 200 to 186, `read_u8` 21 to 19, `write_i32` 42 to 40.
  - AArch64: `pkt_parse` 41 to 36, `u64_hash_16` 111 to 108, `buf_diff_32` 130 to 125, `read_u8` 23 to 21, `write_i32` 46 to 44. Win64: `pkt_parse` 35 to 29, `u64_hash_16` 172 to 163, `buf_diff_32` 213 to 200, `read_u8` 21 to 19, `write_i32` 42 to 40. `add1_int_pure` and `u64_mix` (no `c-ptr`) are unchanged everywhere, and no tier changes.
  - The C reference (`clang -O2`, same loop) is 59 instructions on x86-64 SysV (SSE2 vectorized, 23 scalar with `-fno-vectorize -fno-unroll-loops`), 49 on AArch64, and 69 on Win64. The tagged loop-carried accumulator and loaded word are closed by Section 7.9; the second induction variable for the tagged loop counter remains (Active WIP).
- **Gates:** the unit and replay self-tests of `xa-be-leaf-stc-w4g-{rw,unify,edge,budget,forge,r2,r3}-cases` (exact rewrites and R13 exact output; range edges `2^(63-a) - 1` accepted and `2^(63-a)` refused; negative sources under `shr` refused; shl-of-sar in both directions; immediates `2^63`, `2^64 - 8` and `2^64 + 8` for R12 and R13; `i32` shifts refused; distribution refused for a non-shift read or no read; profitability, cold-call, step-overflow and unbounded-induction refusals; a `c-ptr` divisor guarded by `w > 5` still Tier 1; the untag attempt counter and the completion fallback; forged scripts that drop R11p, R12 or R13 or add an R12 / R13 on a pointer, an extra R12 step that applies but changes the clone (rejected by the final equality), and a hand-mutated final clone, all rejected; stale-analysis name reuse refused and the distribution followed by its cancellation; untag-off searches; the driver retry without untagging and the strictly-better-tier choice on the R9g probe, Tier 1 on x86-64 SysV, Win64 and AArch64), the new fixture `tests/multi_target/fixtures/leaf_cabi/pc_w4g.aln` gated on all 8 targets by `q-w4g-matrix` with untagging pins (`c-sym` without a tagging shift for pointer-only exports and with one for `w4g_ptr_diff`, fast bodies without a logical right shift by 3, at most one right shift by 3 per return in the R13 loops), and the live suite `tests/multi_target/leaf_cabi_w4g.aln` (fast == forced-slow == C reference on x86-64 SysV, `--lib-tc=r15`, Android, AArch64 under `qemu-aarch64` with zero TC lookups, and Win64 `ms_abi` with zero `TlsGetValue` calls and stack-passed pointers, on pointers straddling the `2^56` entry bound, including a stack-passed `raw-ptr56` pointer `>= 2^56` in `w4g_pick` / `w4g_many` that must take the entry check to the slow path: counted TC lookups on AArch64 and `TlsGetValue` calls on Win64 prove the bailout; the glibc x86-64 hosts have no TC hook, so there the exact slow-path value is checked).

### 7.9 Raw Loop-Carried Fixnum Carriers (R14) and Generalized Shift Distribution (R12g) (Landed)

- **Problem:** after Section 7.8, a loop-carried fixnum accumulator still travelled as a tagged `val` block parameter. In `w4g_chase` every iteration re-tagged the loaded u32 (`shl 3`, `and 0x7fff8`), added into the tagged sum and re-applied the tagged 32-bit mask with a 10-byte `movabs 0x7fffffff8`.
- **R14 (raw loop-carried carriers, `src/xa_be_leaf_rw2.aln`):** a closed network of non-entry `val` block parameters (members pass only into members, at least one member's block lies on a CFG cycle) whose only reads are `(l.val.bits m)` words and member edges becomes `i64` parameters holding `w >> 3`.
  - Every word becomes `(l.shl m (i 3))`. Every entering non-member argument becomes the immediate n for the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` for `(l.fix.word w)`, or `(l.sar (l.val.bits y) (i 3))`, computed at the end of the predecessor; a now-unread pure argument definition is deleted.
  - Exactness: a fix.word's bits are `w` with the low 3 bits cleared, so `shl (sar w 3) 3` reproduces them. A fix.word marked `(attr tag0 t)` is emitted as a plain move (its bits are `w` itself), and the unboxer does not trust that mark (Section 3.2), so R14 unwraps it only when `Z(w)` is proven, structurally (w is a mask by a multiple of 8 or a left shift by 3 or more) or by the interval analysis of the ref before R14 (computed only when some entering `tag0` fix.word needs it); otherwise it uses the third form, which keeps the fix.word live for the final `Z` re-check (`xa-be-leaf-ub-vals-fx-p`), and the export declines when `Z` stays unproven; every other `val` left in the clone is re-checked `Z` (low 3 bits zero) by the final obligations, so `shl (sar (val.bits y) 3) 3 = val.bits y` there too. Wraparound is preserved because the shift-pair cancellation only fires on a range proof, so a sum that can wrap keeps its `shl 3` / `sar 3` normalization.
  - A member whose word is compared is a loop counter or bound, which the interval analysis models as a counted-loop closed form over the tagged word; R14 refuses it (otherwise the checked post-fixpoint of the analysis fails closed). A straight-line join refuses too (no cycle), as does any other read (calls, stores, `ret`, refinements, entry parameters).
  - Profitability filter: every value entering a member from a block on a CFG cycle must be `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value). An unmasked loop-carried sum would keep a `shl 3` / `sar 3` wrap normalization per iteration in raw form, so it stays tagged.
  - Edge rewriting: each entering reference is rewritten at its `xa-be-leaf-iv-term-refs` slot (0 for `jump`, 1 and 2 for `br`, 3 onward over the arms and the default of a `switch`, where an arm wraps its reference in `sw-arm`), and only when the reference at that slot targets the member's block and has the argument; anything else fails the whole step (`xa-be-leaf-rw-r14-set-arg`). So a `switch` predecessor gets exactly its arms into the loop rewritten and its other arms and default untouched.
  - R14 dirties the analysis and draws names from `xa-be-leaf-rw-fresh`.
- **R12g (generalized distribution, a separate script rule):** the R12 distribution over `l.and`, `l.or` and `l.xor` as well as `l.add` / `l.sub`, results read by right shifts or by further distribution candidates (so a scaled chain unwinds producer first), and a mask arm `(l.and y (i m * 2^a))` with y a right shift folded into `(l.sar x (i min(k + a, 63)))` or `(l.shr x (i k + a))` (`k >= 1`, `k + a <= 63`) and `0 <= m < 2^(64-a)` (the sign bits the shift brings in are masked off). Every form is exact modulo 2^64; immediates are word-normalized; matchers are `i64`-only. R12g distributions keep the cached analysis within a pass (the rewritten name keeps its value, and fresh names, never known to the cached analysis, read as top), and every R12g pass starts with an explicit `R12w` refresh step, so the replay refreshes the analysis at exactly the same points as the search.
- **R12g matchers and refreshes:** the mask arm matches its right shift through `xa-be-leaf-rw-shift-src` (exactly two operands, `i64` destination and source, shift 1 to 63). A g-mode R12 fixpoint whose script holds an R12g step after its last `R12w` (it stopped on fuel, on budget, or on a pass with no candidates) closes with one more `R12w`, recorded even at zero budget through the shared step dispatcher, so R13, R9g, R9 and the final checks never read an analysis older than the last R12g step.
- **Variant selection, AIR level (`xa-be-leaf-ub-finish-loopraw`):** the final round completes the Section 7.8 variant (R11p, R12, R13) exactly as before, then carries the loop-raw variant (R11p, R14, R12g, R13) past R14 only when R14 applied, and completes it only when its live cost can still win. The loop-raw completion is kept only when it passes every completion check with no more bailout blocks and a loop-weighted cost (`xa-be-leaf-ub-cost`: code-emitting instructions, 16x inside a block on a CFG cycle) lower by at least one loop instruction. Otherwise the Section 7.8 result stands byte for byte; for example `w4g_stride`'s unmasked sum cannot drop its wrap normalization and keeps the Section 7.8 code.
- **Variant selection, machine level (`xa-be-leaf-pick-loopraw`):** the AIR cost cannot see target folding (x86-64 `lea` absorbs a tagged `shl 3` into an add or a scale-8 index; AArch64 has shifted operands), so a clone whose replayed script holds an R14 step is a candidate only. The x86-64 and AArch64 drivers then also compile the base variant: the final round already completed it, so the search returns that base state alongside the loop-raw one, verified and replayed on its own (a fresh search with `"no-loopraw"` is the fallback when that base result is rejected), and its backend attempt is retried exactly as before on a decline. The drivers keep the loop-raw clone only when it has no higher tier and also a strictly lower loop-weighted machine cost of its fast body (a lower tier alone is not enough) (`xa-be-leaf-mc-cost`: each instruction 1, or 16 inside a span from a label to a later branch back to it). Ties and declines keep the base clone, so by this measure the loop-raw variant never makes an export worse on the target being compiled. A loop-raw search that the verifier or the replay rejects is redone with the base variant first. The single-clone f64 entries (`xa-be-leaf-unbox-air-tags`) use the base variant. The two results share their replay up to the first differing step (`xa-be-leaf-ub-shared-pre`; replay is a pure function of the steps, so replaying the rest of each script from that point is its full replay). The extra work happens only for exports where R14 fired and passed the AIR gate. On the `pc_w4g` fixture, whose loop kernels do, an object compile costs 17% to 24% more instructions than with the Section 7.8 compiler. Almost all of that is the R12g fixpoint (5 to 6 passes on `w4g_chase`, each opened by an `R12w` interval analysis; fewer passes lose the `w4g_chase` gain), and the second backend compile is under 1%. The `--lib` guard fixtures are unchanged within noise.
- **Compile-time shortcuts (no output change):** both variants share one R11p pass (`xa-be-leaf-ub-untag-r11p`); the loop-raw variant stops right after R14 when R14 applied nothing; when R11p applied nothing and there are no R12, R13 or R14 candidates (R14 also needs a block reference at or before its source in block order, which every CFG cycle has), the final round completes the tail directly (`xa-be-leaf-ub-untag-idle-p`). These gate only the search; the replay replays the recorded steps. R14 keeps the ref carrying the analysis it computes, and one matcher (`xa-be-leaf-rw-r14-fixw`, one `i64` operand) serves both the raw form and the analysis-need check. Measured on `pc.aln --lib`, the whole untagging stage (both variants, every pass) costs about 0.9% of the `-O1` compile; most of it is R11p (whose raw pointer entries change the emitted object) and the fresh interval analysis its rewrite requires.
- **Forced loop-raw (test only):** the object CLI's harness flag `--leaf-force-loopraw` (not a user CLI option) tags the target descriptor so the drivers keep any loop-raw clone that survives the AIR gate. The live suite builds `pc_w4g` with it, checks that the forced objects differ from the default ones on x86-64 SysV and Win64 (where the machine-level choice drops the `w4g_mix` loop-raw clone), and runs the forced objects through the same SysV and Win64 parity checks.
- **Measured** (same flags; base = Section 7.8):
  - `w4g_chase` x86-64 SysV: 138 to 133 instructions, `fast_len` 511 to 469 B; loops: unrolled 22 to 19 per two elements, remainder 14 to 12, small-n loop 15 to 13 (each counted from the loop top through its back branch). The hot loop is now `movl`, `and 0xffff`, `sar 16`, `and 0xfff`, `xor`, `add`, a 32-bit `movl` mask, and the index and counter updates.
  - `w4g_chase` AArch64: 112 to 105 instructions, `fast_len` 380 to 352 B (loops 19 to 16, 12 to 10, 12 to 10). Win64: 157 to 153, `fast_len` 585 to 511 B (loops 22 to 19, 14 to 12, 15 to 13).
  - `w4g_mix` (new): AArch64 picks the loop-raw clone, 101 to 98 instructions (unrolled loop 23 to 20). On x86-64 SysV and Win64 the loop-raw clone is larger (its unrolled loop is 23 instructions against 22, because the tagged form folds its shift into `lea`), so the machine-level choice keeps the base clone: 120 and 139 instructions, byte-identical to Section 7.8.
  - The Section 6.1 kernels and every other repository leaf fixture are byte-identical (the loop-raw variant is not selected there). The clang `-O2` scalar loop is 9 instructions per element; the remaining gap is the second induction variable (the tagged counter next to the raw byte offset), Active WIP. Admitting compared counters to R14 as is does not close it: the counted-loop closed form of the interval analysis is built over the tagged counter word, so on `w4g_chase` the raw-counter clone fails the analysis' checked post-fixpoint (`xa-be-leaf-iv-chk-params`) and the variant selection falls back to the Section 7.8 code on all three targets (measured). Closing it needs the analysis to model raw `i64` counters and a linear-function test replacement that rewrites the counter compare against the byte offset.
- **Gates:** `xa-be-leaf-st-loopraw-cases` (R14 exact output, constant and fix.word entries, dead fix.word removal, compared-counter, entry-parameter, forward-join, unmasked-loop-sum and cold-call refusals; R12g `and` / `xor` distributions and the mask arm with sar folding, the 63 cap, shr past 63, negative and wrapped-negative masks, non-shift reads, and base R12 refusing the generalized forms; the chase kernel through the full pipeline with R14, R12g and R12w refreshes, no tagged mask left, validated, Tier 1 on x86-64 and AArch64, and forged scripts dropping R14 or adding R14 on a pointer rejected; the stride kernel keeping the base variant), `xa-be-leaf-st-mc-cases` (machine cost on x86-64 and AArch64 item lists, forward branches not counted as loops, and the pick order: loop-raw only at no higher tier and strictly lower cost, ties and declines to the base clone), the memoized base result (present on `w4g_chase`, free of R14, and compiling to the same clone as a fresh base search), the driver comparisons (`w4g_chase` loop-raw chosen and strictly cheaper on x86-64 SysV, Win64 and AArch64; `w4g_stride` equal to the base clone), the qualify size pin that the `w4g_mix` fast body stays within the base variant's static instruction count on all 8 targets (111 SysV, 112 Android x86-64, 129 Win64, 84 AArch64; a size pin, not the loop-weighted cost the selector compares), the untrusted `tag0` cases (an entry edge and a cyclic back edge carrying a `tag0` fix.word whose low bits are unproven keep the fix.word, the structurally proven twins and analysis-proven entry and back edges are unwrapped, and the full pipeline and both drivers decline the unproven ones), an end-to-end `switch`-predecessor loop (`lse`: R14 selected, translation-validated, the unrelated arm's edge intact, and the loop-raw clone chosen by the x86-64 and AArch64 drivers), the R12w cases (some `R12w` in the `w4g_chase` script is load-bearing and dropping it is rejected, a trailing inserted `R12w` replays to the same clone, and R12g scripts close with `R12w`), the `switch`-predecessor cases (two arms plus default and three arms plus default, with and without a store through the unrelated target: the arms into the loop carry raw values, the unrelated arm and the default keep their argument, and the R14 clone passes the AIR verifier), the third raw form (an entry parameter entering as `(l.sar (l.val.bits n) (i 3))`), R12g `l.or`, a mask on the left, a valid `l.shr` fold, `i32` and three-operand shift refusals, a forged script relabelling every R12g step as R12 (rejected), the shared-prefix helpers, the strict pick order (a lower tier that is not also cheaper keeps the base clone), the qualify pin that the `w4g_chase` fast body never applies `0x7fffffff8` on all 8 targets, and the new live export `w4g_mix` (an accumulator whose tagged form wraps past 64 bits) checked fast == slow == C reference on x86-64 SysV, `--lib-tc=r15`, Android, AArch64 under `qemu-aarch64` and Win64.


## 8. Review Closure Index

### 8.0a Wave 4A-2 + Wave 4A-1b (B0) Addendum & Round 1/2 Audit Closure (Neon Decision)

- **Recorded Neon review-outcome decision (`docs/DESIGN-REVIEW.md` Section 2, Opus R1-M1):** Neon (workstream lead) approves folding the Wave 4A-2 helper-splicing specification updates and the Wave 4A-1b (B0) checked rewrite and interval extensions (`R2z`, `R3w`, `R5u`,
  `R7b`, `R11bj`, bounded variable shifts `[0, 63]`, singleton/general `l.mul`/`l.and`, `l.not`/`l.urem`/`l.udiv`/`l.srem`/`l.sdiv`, Granlund-Montgomery constant-divisor `u64-rem`, symmetric headers / `l.sub` / `-O2` `uiv2` IV steps, `pblk` invariance, `Z`-preserving 2-visit
  widening, AArch64 `XZR` logical-immediate reads, and verified interior NOP-only alignment fill) directly into Sections 3.3, 3.4, 3.7, and 6.3 above, grounded in Opus's independent verification (48.5M concrete transfer checks, 18M live fast-vs-slow calls, 35
  adversarial AIR fixtures, 0 soundness bugs in B0) and Round 2 re-verification across all gates.
- **Sol-H1 (`l.fix.word` low-3-bit mask soundness):** `src/xa_be_leaf_iv.aln` now evaluates both immediate and variable `l.fix.word` via exact Euclidean `floor8` masking (`xa-be-leaf-iv-mask8`), keeps `l.fix.word` separate from unmasked `vb-m` keys (unwrapping only in
  `xa-be-leaf-rw-zkey` when `Z` is proven), conservatively joins `(a, mask8(a))` if an untrusted `(attr tag0 t)` lacks proven `Z`, and requires `s mod 8 == 0` plus entry `Z` for `val` counted-loop IVs. Pinned by 13 unit regressions and live x86-64 / `qemu-aarch64` parity
  (`host_fixw.c`).
- **Sol-H2 & Opus-I2 (complete post-splice correspondence verification):** `xa-be-leaf-sp-verify (caller, f, recs)` removes all `(or (null cb|sb) ...)` silent skips and independently checks header equality, all-reachable reducible CFG, exact renamed
  params/instructions/terminators of every cloned callee block, and an entry-reachability walk of `caller` proving an exact bijection of reachable caller/join/clone blocks. Pinned by deleted-call-path and mutated-clone-instruction negative self-tests.
- **Sol-M1 (reachability-aware splicing & cap DP):** `xa-be-leaf-sp-dag` uses a tail-recursive O(V+E) demand-driven entry-reachability DFS with bottom-up callee `may-ret` summaries and per-block `'full`/`('cut . k)` maps for both transitive size accounting and construction
  without expanding the DAG up front. Pinned by dead-`ret` callee and 50-unreachable-calls-after-nonreturning-call self-tests.
- **Sol-M2 & Opus-L1 (interior NOP-fill qualification self-tests):** `bench/leaf_cabi/qualify.aln --self-test` adds live x86-64 `u64_hash_16` `int3` (`0xcc`) and plain non-NOP (`xor eax, eax`) interior-fill negatives, plus x86-64 and AArch64 aligned positives, AArch64 `brk #0`
  (`0xd4200000`) and plain non-NOP (`mov x0, #0`) negatives, misaligned interior-fill negatives, and trailing unreachable-run negatives (confirmed to kill the `q-fill-p`-bypassed mutant on both ISAs).
- **Opus-M1, Opus-L2, Sol-L1, Opus-L3 & Opus R2-L1/L2:** Sections 3.3, 3.4, 3.7, 6.3 synced with all B0 & Wave 4A-2 rules (including exact `l.fix.word` `xa-be-leaf-iv-mask8` wording, unbroken Granlund-Montgomery code spans, and `-O2` post-R733 `(l.shl phi 3)` header compares
  with strict no-wrap entry/header bounds pinned by 8 unit regressions); `src/xa_be_leaf_frame.aln:332` stale docstring fixed (`index never rsp (r12 allowed via REX.X=1)`); `src/xa_be_leaf_splice.aln` verified single-LF EOF (the 9 `git diff --check` notices on newly created
  `docs/rendered/*/src/xa_be_leaf_splice.*` stem strictly from `alien-render`'s standard `\n\n` EOF convention across all existing rendered files).

### 8.0 Round 11 Closure Index (Draft v12)

- **Spilled `raw-f64` `r11` pair bounded by the framed private allocation `[rbp - 8*k - N, rbp - 8*k)` (`<cs>` slots excluded), checked as one single-entry unit with pair-scoped `r11`, `k = 2` positive and `<cs>`-slot negative (Sol R10-2, Neon R11-1, Neon R11-L1, Opus R11-1):** Section 3.5; Test #10.
- **Cross-build `-g` parity of the verified Mach-O atom partition (root offsets; each defined text symbol's offset, owning root, role, and manifest identity), symbol-only drift negative (Sol R11-1):** Sections 3.6 and 6.3; Test #12.
- **Defined Mach-O `nlist_64` raw `n_type` exactly `0x0e` (anchor, local) or `0x0f` (global), `N_PEXT` negative (Sol R11-2):** Section 6.3; Test #12.
- **Design-gate record:** Round 11 verdicts were Opus `APPROVE` (`0C/0H/0M/1L`), Neon `REQUEST_CHANGES` (`0C/0H/1M/1L`), and Sol `REQUEST_CHANGES` (`0C/0H/3M/0L`). Every Round 11 finding, including each LOW, is closed in v12 as indexed above; no deferral is added.

### 8.1 Round 10 Closure Index (Draft v11)

- **Standard ABI return effect exempt at every decoded return exit (plain `ret` `0xC3`; `ret x30`), `ret imm16` and `ret xN` rejected, clean two-exit controls (including `leaf_mix_4`) before mutations (Sol R5-1, Opus R10-1):** Test #15a.
- **Low-12 access sizes `1`, `2`, `4`, `8` with vacuous size-`1` alignment on target offset plus addend; 64-bit unshifted `ADD` for `PAGEOFF12`/`277`; one-byte positive and shifted-`ADD` negative (Sol R8-2, Neon R10-L3):** Section 6.3 (c); Test #12.
- **Cross-build `-g` parity of Mach-O manifest relocation identity and predicted `BRANCH26` targets, with a cross-build negative that passes both per-build checks (Sol R10-1):** Section 3.6; Test #12.
- **Spilled `raw-f64` entry copy as an exact indivisible `r11` pair in the Section 3.5 caller-stack exception, positive and wrong-destination negatives (Sol R10-2):** Sections 3.4, 3.5, 3.8, and 7; Test #10.
- **Undefined Mach-O `nlist_64` exactly `(1, 0, 0, 0)` and header `flags` exactly `MH_SUBSECTIONS_VIA_SYMBOLS` in the gate, flag-only negatives (Sol R10-3):** Section 6.3; Test #12.
- **`SET_FPREG` header-only `FrameOffset`, reserved `OpInfo` negative (Sol R10-4, Neon R10-L2); every Win64 leaf frame uses `(5 4 3 2 1 0)` (Neon R10-L1):** Sections 3.6 and 6.3 (c); Test #12.
- **Design-gate record:** Round 10 verdicts were Opus `APPROVE` (`0C/0H/0M/1L`), Neon `APPROVE` (`0C/0H/0M/3L`), and Sol `REQUEST_CHANGES` (`0C/0H/5M/1L`). Every Round 10 finding, including each LOW, is closed in v11 as indexed above; no deferral is added.

### 8.2 Round 9 Closure Index (Draft v10)

- **Win64 XMM temporaries volatile-only (`(5 4 3 2 1 0)` per Win64 leaf frame), every XMM operand of Win64 leaf MIR in `xmm0..xmm5`, 128-bit `xmm6..xmm15` preservation and forced-old-picker negative (Neon R9-1):** Sections 3.3 and 3.6; Test #11; Section 7.
- **Win64 `leaf_f64_sum8` as a spilling `N > 0` framed leaf: exact prologue and epilogue, private slots in `[rbp - N, rbp)`, four exact caller-stack loads (`movsd` or spilled `r11` copy), `ALLOC` record, zero `xmm6..xmm15` (Neon R9-1):** Sections 3.8 and 7; Tests #11 and #15a.
- **`SET_FPREG` at the end of the last push for `N == 0` (`k = 0`: the `mov`), collector-predicted unwind codes with operands and header fields, three distinct `ADDR32NB` targets with a bounded `.xdata` record, `k == 2` positive and operand/target negatives (Sol R8-3, Neon R9-2, Opus R9-1):** Sections 3.6 and 6.3 (c); Test #12.
- **Manifest relocation identity `(target symbol, addend)` projected exactly into the twin (section symbol plus offset) and Mach-O (named symbol, `ADDEND` iff nonzero), rebased-target negative (Sol R1-19):** Section 6.3; Test #12.
- **Spans `[min(pc, t), max(pc, t)]`, `BRANCH26` fallback to the first global at `t`, backward-span and global-only positives; ELF `STT_FUNC` in the inventory tuple with a type negative (Opus R9-2, Sol R1-19):** Section 6.3; Test #12.
- **Canonical register identities with explicit and implicit effects in the p7 range audits, alias and implicit-effect negatives (Sol R5-1):** Test #15a.
- **Zero-payload `ADDEND` rejected, scaled low-12 alignment checked, both negatives named (Sol R8-2):** Section 6.3 (c); Test #12.
- **Two-export Apple negative re-emitted with regenerated relocations and metadata, `_E2` asserted `N_ALT_ENTRY`, slow arm through the first pre-init call (Sol R9-1):** Test #12.
- **Design-gate record:** Round 9 verdicts were Opus `APPROVE` (`0C/0H/0M/2L`), Neon `REQUEST_CHANGES` (`0C/1H/1M/0L`), and Sol `REQUEST_CHANGES` (`0C/1H/3M/1L`). Every Round 9 finding, including each LOW, is closed in v10 as indexed above; no deferral is added.

### 8.3 Round 8 Closure Index (Draft v9)

- **Apple AArch64 cross-export span: the `--lib` trampoline's catch-depth check emitted as `bcond-far` (`b.cc .+8; b rt_err_catch_depth`), every record's global at `c_off` primary, two-export Apple dead-strip and execution arm (Sol R8-1):** Sections 3.6 and 6.3; Test #12; Section 7.
- **Exact Mach-O role predictor (a `b`/`bl` to a candidate makes no span, terminators, span boundary, predicted cross-atom `BRANCH26`) and per-symbol primary/alternate pass with the co-located `c-sym` local alias; `ws4_macho_test.aln` and co-located positives (Sol R1-19, Opus R8-2, Neon R8-1):** Sections 3.6 and 6.3; Test #12.
- **Two-way inventory: ELF `STN_UNDEF` and the three `STT_SECTION` entries excluded, literal ELF local names with an inventory-only rename negative, exact Mach-O spellings with the debug-record-backed `-g` rename and its collision rule (Sol R1-19, Opus R8-2, Neon R8-1):** Section 6.3; Test #12.
- **Extent-driven whole-range p7 audits on x86-64 and AArch64, early-`ret` negatives, Win64 `leaf_f64_sum8` four exact slot loads with the fast/slow unwind split, live p7 prerequisites, AArch64 host citation (Sol R5-1, Sol R8-4, Neon R8-1):** Test #15a; Section 7.
- **COFF `REL32_k` checked against `next_pc - P == 4 + k`, Mach-O and ELF relocation field validation before canonicalization or masking, relocation-only negatives (Sol R8-2):** Section 6.3 (c) and twin text; Test #12.
- **Exact COFF `.pdata` coverage: one record at the exact start of every framed range, none over frameless ranges, prologue code offsets, fill-only tail; missing-entry and shifted-`BeginAddress` negatives (Sol R8-3):** Section 6.3 (c); Tests #12 and #15a.
- **Entry `h.check` emitter citation `xa-air-l-emit-param-guards-loop` (Opus R8-1):** Section 3.4 (b).
- **Design-gate record:** Round 8 verdicts were Opus `APPROVE` (`0C/0H/0M/2L`), Neon `APPROVE` (`0C/0H/0M/1L`), and Sol `REQUEST_CHANGES` (`0C/2H/3M/1L`). Every Round 8 finding, including each LOW, is closed in v9 as indexed above; no deferral is added.

### 8.4 Round 7 Closure Index (Draft v8)

- **COFF `.alienlf` appended LAST in `dsecs`, keeping the hard-coded DWARF section symbols `12..26`; no code/user symbol or relocation payload in the metadata section; COFF `-g` SECREL positive (Sol R7-1, Neon R7-1, Neon R7-3 item 1):** Section 6.3; Test #12; Section 7.
- **p7 regression gate with exactly two wave-scoped audit updates (separate x86-64 guard and fast slices in Wave 4A-1, Win64 `leaf_f64_sum8` in Wave 4A-3), no `[SKIP]` (Sol R5-1, Neon R7-2, Opus R7-2):** Test #15a; Section 7.
- **Typed `h.check (kind f64)` footprint (`h.refine` alias, header load through it, constant-`b1` join, cold `(trap (sym type))`), joint R11 `raw-f64` batch, Test #15a `f64` wording and the untyped two-parameter arm (Neon R6-2, Opus R7-1):** Sections 3.3 (b) and 3.4; Section 5.1 fixtures; Test #15a.
- **Canonical relocation targets with control/data use classes, byte-displacement `adr`, Mach-O page pairs, two-way Mach-O inventory and atom-role checks through a bundle symbol manifest, positive and inventory-only negative controls (Sol R1-19):** Sections 3.6 and 6.3; Test #12; Section 7.
- **Callee-aware slow-range end ownership (`__xa_x64_tramp_tc_save`) (Opus R7-3):** Section 6.3 (c); Test #12.
- **`div9.o` `xfn_2` described as branch-absence evidence only; block removal tested on the final clone (Sol R7-2):** Test #9.
- **No-call and no-TC assertion scoped to selected records (Sol R7-3):** Section 6.3 (c).
- **Section 6.3 citations: x86-64 default ELF pass-1 builders, `__DWARF` flags at `src/xa_dwarf_obj.aln:955-962`, note descriptor versus raw Mach-O payload (Neon R7-3 items 2-4):** Section 6.3.
- **Design-gate record:** Round 7 verdicts were Opus `APPROVE` (`0C/0H/0M/3L`), Neon `REQUEST_CHANGES` (`0C/0H/3M/1L`), and Sol `REQUEST_CHANGES` (`0C/3H/0M/2L`). Every Round 7 finding, including each LOW, is closed in v8 as indexed above; no deferral is added.

### 8.5 Round 6 Closure Index (Draft v7)

- **Leaf metadata section replaces `.text` end markers; metadata-blind gate with decoded boundaries, fill-only gaps, format-exact relocation resolution, declined and orphan checks, Mach-O twin (Sol R1-19, Neon R6-1, Opus R6-4a):** Sections 3.6 and 6.3; Test #12; Section 7.
- **`l.alloc` in the effect trace, `raw-f64` R11 footprint, R5f `f64` box elimination with `f64` select and block-parameter promotion, `f64` Test #15a arms, p7 regression gate (Sol R5-1, Neon R6-2, Opus R6-1):** Sections 3.1 and 3.4; Section 5.1 fixtures; Tests #15a and #15c; Section 7.
- **Pure single-entry R3 `ffok_` arm and single-entry R4 arms (Sol R4-2):** Sections 3.1 and 3.4 (R3, R4); Section 5.1 fixtures; Test #15c.
- **Literal AArch64 logical-immediate non-writers with `tst-bm`/`tst-bm0` negatives (Sol R6-1, Neon R6-3, Opus R6-2):** Section 3.4 classifiers and negatives; Test #9.
- **Unreachable-MIR sweep before the tier choice, uniform Tier-2 definition, stub emitted only for Tier 2, accurate `div9.o` `xfn_2` claim (Opus R6-3):** Sections 3.4, 3.5, 3.6, and 6.3; Test #9.
- **Dynamic selector inputs and R4-routed full replay in Test #9, AArch64 `movn` W1 positives in Test #4k (Sol R6-2):** Tests #4k and #9.
- **Citation and wording errata: `raw-i32` encoders, odd AArch64 save pairing, R3 trap path (Sol R5-3 erratum, Opus R6-4b-d):** Sections 3.4 and 3.6.
- **Design-gate record:** Round 6 verdicts were Opus `APPROVE` (`0C/0H/0M/4L`), Neon `REQUEST_CHANGES` (`0C/0H/2M/1L`), and Sol `REQUEST_CHANGES` (`1C/2H/0M/2L`, the C and H being carryovers `R4-2`, `R1-19`, `R5-1`). Every Round 6 finding, including each LOW, is closed in v7 as indexed above; no deferral is added.

### 8.6 Round 5 Closure Index (Draft v6)

- **Complete fail-closed may-write flag classifiers, operand-generic check (d) on post-peephole MIR, `lv-zs-src-p` W2 producers, `xor` zero dividend, fused-branch W2 citation, tier from the final MIR (Sol R1-7, Neon R5-1, Opus R5-1):** Section 3.4 division proof; Sections 3.5 and 6.3 tier rules; Test #9.
- **Replay to `lfn-unpriv` before backend attributes, atomic R11, nontrapping R3, full-diamond R4, all-edge R10, phase ordering, `reachable` (Sol R4-2, Sol R5-1, Opus R5-2, Neon R5-2):** Sections 2, 3.1, 3.3, 3.4, and 5.1; Tests #4i, #15a-15d.
- **Emitted end markers, tiling, `c-sym -> fast` reachability, accounted fast exits on ELF, COFF, and Mach-O (Sol R1-19):** Sections 3.6 and 6.3; Test #12. The end markers are superseded in v7 by the leaf metadata section (Section 8.5).
- **Initial `DW_CFA_same_value` rows, `xzr`-paired odd AArch64 callee-saves (Sol R5-2):** Section 3.6; Test #12.
- **x86-64 `raw-i32` stack pair `mov-rm32` + `movsx-rr` (Sol R5-3, Opus R5-3):** Sections 3.4, 3.5, and 3.8; Test #10.
- **Division fixture levels, #4k injection and AArch64 W1 positives, `u32` predicate wording, #4i strict form (Sol R5-4, Opus R5-3):** Section 3.4; Tests #4i, #4k, and #9.

### 8.7 Round 4 Closure Index (Draft v5)

- **Zero-trip guard in rules (f) and (g), exact-integer `T >= 0`, containment-checked post-fixpoint, `c` latch step (Opus R4-1, Neon R4-1, Sol R3-5 note, Opus R4-2 item d):** Section 3.3 rules (f)/(g) and round structure; Test #4i (Wave 4A-2) and the Section 5.1 forged-header fixture.
- **Raw `i64` literal mod-`2^64` normalization, W1 on the normalized word (Sol R4-1):** Section 3.3 constants and shift counts; Section 3.4 W1 and MIR check (a); Test #4k.
- **Tautological `-> int` return-guard exemption, R4 on collapsed wide reads, `i64-tagged-fx` as a view, R2/R10 wording, unused block parameters, 7-transition cap (Neon R4-2, Neon R4-3, Opus R4-2):** Section 3.1 Step 3c; Section 3.4 sort table and validator R2/R3/R4/R10; Section 3.3 round structure; Tests #4j and #15b.
- **Ordered two-sided rewrite replay validator, exact R3 address/width/endian/fits flow (Sol R4-2):** Section 3.4 validator; Section 5.1 fixtures; Test #15c.
- **Reaching `EFLAGS`/`NZCV` binding, AArch64 W1 materialization, Test #9 precision (Sol R1-7, Neon R4-3, Sol R4-3, Opus R4-3):** Section 3.4 MIR check (a) and (d); Test #9.
- **Explicit `DW_CFA_same_value` epilogue rows, resolved-rule test (Sol R1-9):** Section 3.6 per-PC CFI; Test #12.
- **Wave 4A-3 caller-stack argument load MIR exception (Sol R2-6):** Sections 3.5 and 3.8; Test #10.
- **Regenerated `noop_alloc` spike, exact-extent leaf record for ELF/COFF/Mach-O, wave/target-scoped #15a, `bool` ABI stub (Sol R1-19, Opus R4-3, Sol R1-4 note):** Sections 1.1, 3.6, 6.1, and 6.3; Tests #15a and #15b.
- **Citation and attribution fixes (Opus R4-3):** Section 6.1 `buf_diff_32` store citation; Section 3.3 and Section 8.8 shift-count credit (Neon R3-3).

### 8.8 Round 3 Closure Index (Draft v4)

- **Shift-count mod-64 normalization (Sol R3-1, Neon R3-3 item 2):** Section 3.3 (shift-count normalization, signed/unsigned shift rules, `low3-zero`); Test #4h.
- **Bounded inner dataflow (Sol R3-5):** Section 3.3 (reducibility gate, synthetic entry edge, per-SSA widening budget, checked post-fixpoint); Test #4j.
- **`-O2` lockstep derived induction variables and real `-O2` shapes (Opus R3-1):** Section 3.3 rule (g); Section 6.1 spike note, `u64_hash_16`, and `buf_diff_32`; Test #4i.
- **`i64-raw`, `val-bool`, `(fn-pre, lfn)` translation validator, per-`ret` AIR-L return conversion with MIR `ret-conv = nil`, entry-guard exemption, decoded `val-fx` bounds (Neon R3-1, Neon R3-2, Neon R3-3, Opus R3-2, Sol R3-2, Sol R1-4):** Sections 3.1 and 3.4; Tests #15a-15d.
- **Equivalence scope (Sol R3-4):** Section 2; Section 3.4 return-boxing collapse.
- **MIR division reaching-definition and dominating-edge check (Sol R1-7):** Section 3.4; Test #9 and Section 5.1 fixtures.
- **`h.const imm-i` range check, symbolic `imm-t`, MIR frame/arg-move exception (Sol R2-6):** Sections 3.3 and 3.5.
- **Per-PC CFI (Sol R1-9, Neon R3-3 item 1):** Section 3.6; Test #12.
- **`noguard` + `no-tc` in both verifiers, normalized trap spellings, clone-context lowering (Sol R3-3):** Sections 3.5 and 5.1.
- **`r15`-only `strace` arm, propagating syscall scan, both `--lib-tc` values under `--acr --lib` (Sol R1-16):** Section 4.2; Tests #13e-13f.
- **Executable qualification gate, negative `noop_alloc`, `uintptr_t` comparator (Sol R1-19, Opus R3-3):** Sections 1.1, 6.1, 6.2, and 6.3.
- **Per-arm applicability and Test #1, #7b, #9 fixes (Sol R2-2, Opus R3-3):** Section 5.2 preamble and Tests #1, #7b, #9, #13a-13h.
