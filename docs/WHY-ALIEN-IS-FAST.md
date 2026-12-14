<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-lang-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-lang-banner-light.svg">
    <img src="assets/alien-lang-banner-light.svg" alt="Why Alien Is Fast: Architecture, Techniques, Philosophies, and Methodologies" width="440">
  </picture>
</p>

# Why Alien Is Fast: Architecture, Techniques, Philosophies, and Methodologies

[Docs Index](README.md) · [Language Guide](language-guide.md) · [All Benchmarks](benchmarks.md) · [Compiler Internals](internals.md) · [AIR Reference](AIR.md) · [Verification & Security](verification-and-security.md)

> **Living Snapshot Disclaimer:** Any number or statement on this page may already be obsolete by the time you read it, because Alien is constantly undergoing compiler, runtime, and full-stack optimization. Check [`benchmarks.md`](benchmarks.md) and the checked-in `bench/**/results*.json` snapshots for the latest live measurements.

> **Core Thesis:** Alien is fast because three compounding multipliers reinforce one another across every layer of the stack:
>
> 1. **Language, type system, and compiler co-design:** Strict purity, immutability, affine uniqueness (`!T`), type-directed guard elision/unboxing/monomorphization, and a self-hosted direct-to-machine-code compiler eliminate the classic managed-runtime tax.
> 2. **Full-stack vertical integration:** Eliminating serialization, FFI, GC, and process-boundary overhead from GPU ML kernels down to bare-metal OS leaves and zero-import Wasm32 apps.
> 3. **Continuous AI-driven performance engineering:** Frontier AI models excelling at low-level compiler optimization and bottleneck hunting, persistent parallel performance swarms, a Benchmark-#1 ceiling-or-win discipline, proof-backed velocity, and independent cross-model adversarial review.

Every technical mechanism, file path, symbol name, and benchmark result below is grounded directly in the live repository and its checked-in `bench/**/results*.json` snapshots (see [`benchmarks.md`](benchmarks.md) for full methodology and reproduction commands).

---

## 1. First-Principles Philosophies

### Purity and Strict Immutability Turn Safety Into Speed

Most managed runtimes pay a permanent tax for mutability: concurrent GC write barriers on every pointer store, conservative alias analysis that blocks optimization, and locks or defensive copies across threads. Alien eliminates those taxes at the language boundary:

- **Direct SSA without `mem2reg` ([`AIR.md`](AIR.md)):** Without mutable globals or `setq`/`while` loops, `let` bindings are already SSA values, `if`/`match` joins map straight to block parameters, and self-tail recursion lowers directly to loop jumps.
- **Zero heap write barriers in user code:** Lowered user code emits zero GC write barriers (`l.store.wb` appears only inside FBIP in-place mutations and runtime helpers).
- **Alias-free immutable loads (`l.load.imm`):** Immutable field loads omit AIR's implicit memory-order token, unlocking aggressive GVN, CSE, and hoisting across ordinary operations without fragile C-style alias analysis.
- **Lock-free, zero-copy parallelism (`--caps none`):** Statically enforced purity lets `pmap`, `par-let`, `pmap-vec`, and `pfold` share immutable inputs across threads with zero locks, zero mutexes, and zero defensive copies.

### Affine Uniqueness (`!T`) and Borrows (`&T`): Value Semantics With In-Place Machine Code

Immutability alone would still pay copy overhead on container updates. Alien closes that gap through **Functional-But-In-Place (FBIP)** linear ownership ([`xa_comp_o2_fbip.aln`](../src/xa_comp_o2_fbip.aln), [`xa_comp_borrow.aln`](../src/xa_comp_borrow.aln)):

- **Compile-time single ownership:** Affine containers (`!vec`, `!map`, `!strbuf`, `!u8-vec`, `!i32-vec`, `!i64-vec`, `!f32-vec`, `!f64-vec`) lower updates to destructive in-place reuse ops (`h.vec.set.reuse`, `h.map.put.reuse`, `h.rev.reuse`, `rt_fbip_strbuf_to_str`).
- **Zero GC tracing on packed scalars:** Homogeneous packed vectors store raw unboxed scalars with zero GC scanning and zero write barriers even in old space.
- **Concurrent read-only borrows (`&T`):** Carried across separate compilation units (`UNIQ_BORROW`), `&T` lets `par-let` branches read an outer `!T` concurrently without cloning while preserving in-place FBIP ownership after the join.

### One Compact Self-Hosted Compiler, Direct Machine Code, Zero External Toolchain

Alien compiles itself and user programs through a single modular self-hosted compiler (assembled into [`xa_compiler_all.aln`](../src/xa_compiler_all.aln); see [`internals.md`](internals.md) for the live module inventory) with **zero LLVM, GCC, `as`, `ld`, or `libc` dependencies**:

- **Direct multi-target emission ([`MULTI-TARGET.md`](MULTI-TARGET.md)):** One pipeline (`AST -> AIR-H -> AIR-L -> target MIR -> raw machine bytes`) emits static Linux ELF64, relocatable ELF64, Apple Mach-O 64, Win64 COFF64, WebAssembly (`wasm32`), authenticated `XAO7`/`XAO8` objects, and in-process W^X JIT buffers directly.
- **Preassembled x86-64 runtime template shards ([`xa_air_rt_x64_tmpl.aln`](../src/xa_air_rt_x64_tmpl.aln)):** Runtime routines link directly as preassembled machine-code shards instead of being re-lowered on every compile.
- **Cold compile speed ([`bench/results.json`](../bench/results.json), `mini_alien.aln`):**
  - Alien `-O1`: **70.69 ms** (parity with Go `70.95 ms`, **2.75x** faster than `gcc -O0`, **15.45x** faster than `gcc -O2`, **36.78x** faster than `rustc -O`).
  - Alien `-O2`: **187.75 ms** (**5.82x** faster than `gcc -O2`, **13.85x** faster than `rustc -O`).

### Pay Only for What You Use (Zero Ambient Runtime Tax)

- **Default whole-program tree-shaking (`--shake`):** Prunes unreachable user functions, runtime routines, `.data` records, closures, and trampolines before code emission (`xa-shake-mod-opts`, `xa-air-rt-shake-scan-mod-fns`, [`xa_be_wasm_diet.aln`](../src/xa_be_wasm_diet.aln)).
- **Mechanically enforced zero-bloat closures:**
  - Hello World carries **0** crypto symbols (`HELLO_WORLD_CRYPTO_SYMS=0`).
  - Wired AlienOS builds carry **0** wireless modules.
  - Cold AlienBrowser Wasm32 (**308.7 KiB** gz9) carries **0/42** banned JS, media, PDF, or studio modules.
  - Default binaries pay **0** ACR scheduler or preemption poll overhead unless `--acr` is requested.
- **No runtime interop bridges:**
  - Alien-ML executes natively in compiled Alien plus C11/CUDA with zero Python, GIL, or PyTorch runtime bridge.
  - AlienTouch compiles straight to ARM64 and Wasm32 with zero JS bridge.
  - AlienWeb and AlienMVC talk to AlienDB in-process over ACR actors with zero TCP, SQL, or ORM serialization boundary.

### Static Semantics and Formal Verification Unlock Speed

In Alien, verification does not compete with optimization; it makes aggressive optimization safe:

- **Static types eliminate runtime checks:** Length-indexed vectors (`(vec T N)`, `(vec T (+ M N))`), closed-world `def-` helpers, and compile-time `trait`/`impl` monomorphization remove bounds checks, type guards, and vtable calls.
- **Verifiers unlock low-level compiler wins ([`verification-and-security.md`](verification-and-security.md)):**
  - `alien-ir-verify` enforces MIR and GC-rooting soundness so call-free leaves can safely unlock pinned GC heap registers (`r12`/`r13`).
  - [`gpu_bank_check.aln`](../lib/ml/gpu_bank_check.aln) statically catches and eliminates 32-way GPU shared-memory bank conflicts.
  - `alien-opt` ([`xa_opt.aln`](../tools/xa_opt.aln)) applies **53** Lean-4-proved algebraic and stream-fusion rewrite laws in parallel.
  - Thousands of machine-checked Lean 4.36.0 theorems (`0 sorry`, `0 axiom`; live public/total inventory in [`verification-and-security.md`](verification-and-security.md#complete-lean-4-verification-inventory)) certify compiler, ACR, OS, crypto, DB, DW, ML, browser, touch, games, audio, and media invariants.
- **Architectural precision note:** Arbitrary Lean 4 `requires`/`ensures` contracts are erased before AIR lowering ([`xa_air_lower.aln`](../src/xa_air_lower.aln)) so they carry zero runtime cost in release builds (checked only under `--check-contracts`). Machine-code bounds-check elimination comes from length-indexed vector types, pinned AIR `h.refine` facts, and `-O2` counted-loop versioning.

---

## 2. Language, Compiler, Optimizer, and Direct Backends

### Compact Tagged Representation and Unboxed Data

- **61-bit tagged words with tag-folded addressing ([`xa_air.aln`](../src/xa_air.aln)):**
  - 3-bit low tags: `0` fixnum (`n<<3`), `1` pair, `2` string, `3` symbol, `4` closure, `5` boxed-other, `6` BigInt, `7` immediate.
  - Tags fold directly into x86-64 ModRM/SIB displacements (`[p+7]`, `[p+15]`, `[v+11+8i]`) and AArch64 unscaled `ldur`/`stur` offsets with zero untag instructions.
- **Unboxed structs and vectors:** `SUBTAG_RAW_F64_STRUCT` (header kind `120`), `SUBTAG_RAW_I64_STRUCT` (kind `152`), and packed vectors (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, `u8-vec`) keep raw scalars contiguous with zero per-element boxing.
- **Native unboxed 64-bit wrapping `u64` ALU ([`ALIEN-U64-DESIGN.md`](ALIEN-U64-DESIGN.md), [`bench/u64/results.json`](../bench/u64/results.json)):** Keeps full 64-bit wrapping hash/PRNG accumulators unboxed in machine GPRs across x86-64, AArch64, and Wasm32, taking **#1** over both GCC 15.2.1 and Clang 23.1.3 `-O3 -march=x86-64-v3` on `SplitMix64` (**51.01 ms**, **1.28x** GCC / **1.13x** Clang), two-accumulator `pair` (**2.21 ms**, **1.54x** GCC / **1.09x** Clang), `128-bit mul-accumulate` (**69.37 ms**, **1.19x** GCC / **1.04x** Clang), and `TwangMix64` (**485.07 ms**, **1.21x** GCC / **1.14x** Clang), while pure-Alien `xxh64` (**5.92 ms**) and built-in `bytes-xxh64` (**5.91 ms**) match GCC (`5.91 ms`) and Clang (`5.91 ms`).
- **Closed-world `def-` functions:** Enable parameter/return guard elision, interprocedural BCE, dead-code elimination, and raw unboxed `f64` calls.

### Type System and Compiler Interplay

Alien's type system is not a separate linter bolted onto a dynamic runtime; it directly feeds facts into AIR lowering and optimization so stronger types translate straight into faster machine code ([`xa_comp_types.aln`](../src/xa_comp_types.aln), [`xa_air_lower.aln`](../src/xa_air_lower.aln)):

- **Zero-cost nominal `newtype` and effect-parameter erasure ([`xa_comp_newtype.aln`](../src/xa_comp_newtype.aln)):**
  - `newtype` wrappers are checked nominally by the typechecker and erased inside `xa-infer-types-mod-core` before codegen type tables and unboxed `f64` lowering, emitting byte-identical AIR-L to their raw underlying types.
  - Effect parameters on `struct`, `data`, and `type` (such as `(Router !io)` vs `(Router !pure)`) erase completely before lowering, preserving static effect variance at zero runtime cost.
- **Type-directed unboxed `f64` calling convention ([`xa_comp_o2_rewrite.aln`](../src/xa_comp_o2_rewrite.aln), [`xa_air_lower_dual.aln`](../src/xa_air_lower_dual.aln)):**
  - Static `f64` parameter and return types feed `xa-o2-attach-f64abi` so internal `def-` callers jump directly to raw XMM/D-register workers (`__air_lam_<name>_f64`) while exported functions expose a dual entry (raw worker plus guarded boxed wrapper).
  - Running with `--no-typecheck` explicitly turns off both closed-world guard elision and the unboxed `f64` ABI while retaining safety via runtime guards, illustrating how directly typechecking drives codegen speed.
- **Static monomorphization of traits and constrained generics ([`xa_comp_traits_mono.aln`](../src/xa_comp_traits_mono.aln)):**
  - `trait` and `impl` calls, multi-parameter traits, associated types, and constrained generic headers (`(a Ord)`) monomorphize statically into direct calls with zero runtime dictionaries and zero vtables (dynamic dispatch is strictly opt-in via `(dyn Trait)`).
- **Closed-world guard elision, self-tail bypass, and parameter-kind inference ([`xa_comp_rec.aln`](../src/xa_comp_rec.aln), [`internals.md`](internals.md)):**
  - Public entry guards enforce safety once at module boundaries, while closed-world `def-` helpers drop parameter and return guards that every call site provably satisfies.
  - Self-recursive guarded functions compile a second loop header (`xa-air-l-s1-*`) entered by self-tail calls that forward guarded struct, record, or length-indexed vector parameters unchanged, running entry checks once per outer call instead of once per iteration.
  - Closed-world hypothesis solving (`xa-cwh-solve`) infers canonical record and plain-vector kinds even for unannotated `def-` loops from their typed call sites:
    - An untyped 8-field record loop calling a typed helper drops from **164M** to **35M** instructions (**4.69x** fewer, matching the fully typed loop's `33M`).
    - A `(vec i64 N)` dot-product loop (`N = 1024`, 50k reps) drops from **1,488M** to **771M** instructions (**1.93x** fewer) by hoisting the `__xa_plain_vec_p` check out of the loop.
- **Length-indexed vectors and shared length variables driving BCE ([`xa_air_lower_tvec.aln`](../src/xa_air_lower_tvec.aln), [`xa_air_lower_h2l_flow.aln`](../src/xa_air_lower_h2l_flow.aln)):**
  - Literal lengths (`(f64-vec N)`) and shared generic length variables (`(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64 ...)`) erase to one entry guard whose `len == K` or `len b == len a` edge feeds AIR facts (`(len-is K)`, `(len-class ID)`, `(range 0 MAX)` via `bcetbl`), folding `len` to constants and eliminating inner-loop bounds checks across equal-length vectors.
  - Compound linear-length guards like `(vec T (+ M N))` qualify for self-tail bypass, cutting a `(+ M N)` read loop from **2.99** to **1.21 ns/elem** (**2.47x** faster, matching raw `i64-vec`).
  - Certified `len-lin` and `shape` relations (`xa-air-wproof-certify-fns`, re-verified on AIR-L by `xa-air-wproof-l-check`) clone guard-free verified twins (`__air_u_<name>`) entered strictly from certified direct call sites.
- **Guard-to-fact handshake for unboxed structs and singleton unions:**
  - Even when a public `struct` parameter guard stays, its success edge pins a known-struct fact onto the refined SSA value so every subsequent `SUBTAG_RAW_F64_STRUCT` and `SUBTAG_RAW_I64_STRUCT` field read compiles to an unchecked, unboxed scalar load; statically rejecting `vec-set` on declared `struct`/`data` types prevents raw-struct forgery without extra runtime tags.
  - Singleton symbol unions (`(or 'get 'post 'put 'delete)`) check `case` exhaustiveness statically before lowering to O(1) multiplicative perfect-hash jump tables, and each membership check reduces to one tag test plus one interned-pointer compare.
- **Affine `!T`, borrows `&T`, and capability types steering optimization ([`xa_comp_borrow.aln`](../src/xa_comp_borrow.aln), [`xa_comp_caps_check.aln`](../src/xa_comp_caps_check.aln)):**
  - Uniqueness and borrow types directly emit FBIP destructive reuse ops (`h.vec.set.reuse`, `rt_fbip_strbuf_to_str`) and zero-copy concurrent `par-let` borrows.
  - Static capability/effect types (`--caps none`, cross-unit `XIF1` effect stubs) populate compiler purity and totality tables (`totaltbl`) for safe CSE, dead-call elimination, and lock-free parallelization.

### Two-Tier, Parallel, and Cached Compilation Pipeline

- **Two-tier compilation ([`xa_comp_o2.aln`](../src/xa_comp_o2.aln), [`xa_comp_mod_m4b.aln`](../src/xa_comp_mod_m4b.aln)):**
  - `-O1` delivers sub-40 ms cold builds while still running guard elision, unboxed `f64`, GVN, LICM, and hole-aware linear-scan RA.
  - `-O2` adds single-pass cached AST analysis, 4/8/16-worker parallel AST rewriting, and full loop, SROA, and SIMD passes.
- **Deterministic parallel per-chunk codegen ([`xa_comp_mod.aln`](../src/xa_comp_mod.aln)):** Modules with `>= 64` functions split into 4 `pmap-vec` chunks (`8` at `>= 160` functions) with disjoint label ranges, preserving the exact byte-identical **Stage-2 == Stage-3** fixed point (the compiler compiles itself twice into byte-identical binaries).
- **Two-tier Macro Expansion Cache ([`xa_comp_mod_macro.aln`](../src/xa_comp_mod_macro.aln)):** Content-hash caches Tier-1 private-macro modules and Tier-2 whole-program expansions with native SHA-256 checks and zero sandbox subprocess forks on hit.
- **Incremental `XAO7`/`XAO8` linker & `--mod-cache` ([`xa_comp_mod_xao.aln`](../src/xa_comp_mod_xao.aln), [`xa_xao_linker.aln`](../tools/xa_xao_linker.aln)):** HMAC-SHA256-authenticated per-module objects link in parallel (`alien-link`) with verified cross-unit guard-eliding entries; `--mod-cache` caches frontend and single-output builds across Linux ELF, Apple Mach-O, and Wasm32.
- **Warm `AF_UNIX` daemon (`--fast`, `--eval-fast`) & parallel E-graph optimizer ([`xa_opt.aln`](../tools/xa_opt.aln)):** Eliminates startup latency on iterative loops and accelerates equality saturation **1.88x-2.39x** via `!map`, `with-arena`, and 4-chunk `pmap-vec`.

### AIR-H and AIR-L Optimization Passes

- **Pinned `h.refine` / `vtag` facts & verified twins ([`xa_air_opt_airh.aln`](../src/xa_air_opt_airh.aln), [`xa_air_lower_h2l_flow.aln`](../src/xa_air_lower_h2l_flow.aln)):**
  - Flow-sensitive facts (`kind`, `tag`, `fix`, `range`, `len-of`, `len-lin`, `shape`, `nonzero`, `unique`, `young`) attach via pinned `h.refine` instructions that cannot float above their justifying check edge.
  - Certified `len-lin` and `shape` relations emit guard-free twin functions (`__air_u_<name>`) and drive length-indexed BCE (`xa-air-h2l-bce-eqlen`).
- **Known-bits abstract interpretation ([`xa_air_opt_kb.aln`](../src/xa_air_opt_kb.aln)):** Tracks `(src, shift, mask, lo, hi)` and literal string lengths (`slen`), eliminating constant-table bounds checks (e.g., `(byte tbl (fxand x 255))`) and collapsing redundant tagged-fixnum shift-mask chains.
- **Unboxed `f64` everywhere ([`xa_air_lower_dual.aln`](../src/xa_air_lower_dual.aln), [`xa_air_opt_licm.aln`](../src/xa_air_opt_licm.aln)):**
  - Loop-carried and join `f64` values stay in FP registers; exported `f64` functions emit dual entries (`__air_lam_<name>_f64` raw worker plus boxed wrapper).
  - Closed-world `raw-f64-v2` passes up to 32 raw `f64` args; `raw-mv` returns `2..8` typed values in GPR+FP registers.
  - `xa-air-opt-licm-sink-fn` sinks cold `f64` boxes off hot paths; `xa-air-opt-l-fminmax-fn` fuses branchless `l.fmin`/`l.fmax`.
- **Multi-round SROA, HOF specialization & IPA ([`xa_air_opt_sroa.aln`](../src/xa_air_opt_sroa.aln), [`xa_air_opt_ipa.aln`](../src/xa_air_opt_ipa.aln), [`xa_air_opt_ipa_ret.aln`](../src/xa_air_opt_ipa_ret.aln)):**
  - Up to 4 nested rounds of SROA scalarize non-escaping pairs, structs, tuples, ADTs, and phi-groups.
  - Return-value SROA (`xa-air-ipa-ret-sroa`) returns fresh pairs, structs, and `Result` values in registers.
  - Escape-free closures devirtualize, HOFs specialize per callee (`xa-air-ipa-spec-hof`), and leaf loops inline directly.
- **Availability GVN & register-pressure-budgeted LICM ([`xa_air_opt_airl_b.aln`](../src/xa_air_opt_airl_b.aln), [`xa_air_opt_licm.aln`](../src/xa_air_opt_licm.aln)):** Cold-block-aware GVN eliminates duplicate `vtag` checks, fixnum compares, and immutable byte loads; LICM hoists invariant ALU, float, length loads, and constants under an explicit `<= 8` live register budget.
- **Counted-loop BCE, writable versioning & window BCE ([`xa_air_opt_loop.aln`](../src/xa_air_opt_loop.aln), [`xa_air_opt_loop_bw.aln`](../src/xa_air_opt_loop_bw.aln), [`xa_air_opt_pwf.aln`](../src/xa_air_opt_pwf.aln)):**
  - Versions innermost counted loops behind one non-trapping range dispatch for affine indices, hoisting bounds checks, IV overflow checks, and FBIP `rt_w1d_vec_writable` probes.
  - Coalesces straight-line offset runs (`v[3i]..v[3i+2]`) into one min/max guard and threads 1-bit loop-carried writability flags across `!vec`/`!strbuf` chains.
- **Cross-target SIMD auto-vectorization & 5-type SLP ([`xa_air_opt_loop_vec.aln`](../src/xa_air_opt_loop_vec.aln), [`xa_air_opt_loop_slp.aln`](../src/xa_air_opt_loop_slp.aln)):**
  - Auto-vectorizes reductions (`v16i8`, `v2i64`, `v4i32` dot), elementwise maps (`f64`/`f32`/`i64`/`i32`/`u8`), clamp trees, and unrolled multi-store loops.
  - Emits 256-bit AVX2+FMA3 on x86-64, unconditionally legalized to 2x128-bit NEON (`ldp`/`stp q` pairing) on AArch64 and 2x128-bit SIMD128 (paired `offset=16` bounds-check fusion) on Wasm32.
- **O(1) `case` dispatch ([`xa_air_lower_plan.aln`](../src/xa_air_lower_plan.aln)):** Compiles symbol `case` into multiplicative perfect-hash tables (up to 256 slots) and fixnum `case` into dense jump tables or balanced BSTs.

### Shared Register Allocator and Multi-Target Direct Backends

- **Hole-aware linear-scan MIR RA ([`xa_air_ra.aln`](../src/xa_air_ra.aln), [`xa_air_ra_alloc.aln`](../src/xa_air_ra_alloc.aln)):** Exact lifetime holes, loop-depth-weighted spill costs, relocation before eviction, edge-weighted coalescing, lookahead chain hints, constant rematerialization, and cold-safepoint save plans that keep hot caller-saved registers live across `l.alloc` slow paths.
- **x86-64 direct encoder ([`xa_ir_asm.aln`](../src/xa_ir_asm.aln), [`xa_be_x64_peep.aln`](../src/xa_be_x64_peep.aln)):**
  - Encodes x86-64 scalar, AVX2, FMA3, F16C, SHA-NI, VAES, AVX-512 crypto leaves, and SIMD byte-lane media leaves directly to ELF64, `XAO7`/`XAO8`, or W^X JIT.
  - Applies streaming peepholes, SIB FP loads, read-modify-write ops, `tzcnt`/`ror`/`bt-rr` idioms, leaf-CFG shrink-wrapping, CPUID-gated SSE4.1 `roundsd` hardware `f64-floor`/`ceil`/`trunc` (`1.03 ns/elem` matching GCC 15.2, alongside AArch64 `frint*` and Wasm32 `f64.floor`/`ceil`/`trunc`), CPUID/XGETBV-gated AVX-512VL EVEX `vpmullq`/`vprolq` (`u64` hash loops), `align32` hot leaves, `r12`/`r13` NHR register unlocking, IPRA clobber masks for Typed Alien-S leaves, and dynamic `-O2` running GC-slot counts (`xa-gcd-run`).
- **AArch64 & Apple Mach-O ([`xa_be_a64_peep.aln`](../src/xa_be_a64_peep.aln), [`xa_obj_macho.aln`](../src/xa_obj_macho.aln)):** Direct ARMv8-A encoder, `ldp`/`stp q` NEON pairing, NHR frameless call-graph fixpoint, `cbz`/`cbnz`/`csel` fusion, and ARMv8.1-A LSE atomics (`--a64-lse`).
- **WebAssembly ([`xa_be_wasm_cfg.aln`](../src/xa_be_wasm_cfg.aln), [`xa_be_wasm_diet.aln`](../src/xa_be_wasm_diet.aln), [`xa_be_wasm_vec.aln`](../src/xa_be_wasm_vec.aln), [`xa_obj_wasm.aln`](../src/xa_obj_wasm.aln)):**
  - Structured CFG lowering eliminates `$pc` `br_table` dispatchers on reducible loops and applies forward-meet bounds-check elimination.
  - `--wasm-compact` plus `--wasm-strip` diet shrinks `hello.wasm` to **3,568 B** raw (**1,962 B** gzipped).
  - Globally hash-consed 8B/cell static-quote DAGs unpack lazily into `.bss` with zero nursery churn.
  - Native `0xFD` `v128` SIMD128 lowering covers auto-vectorized loops and SIMD byte-lane media leaves.

### Runtime, Typed Alien-S, Zero-Stack-Map GC, Arenas, and SWAR Symtab

- **Typed Alien-S portable leaves ([`xa_air_rt_expand.aln`](../src/xa_air_rt_expand.aln), [`ALIEN-S.md`](ALIEN-S.md)):** No-GC raw `i64` plus borrowed `(slice u8 [mut])` leaf dialect with automatic difference-constraint BCE, loop versioning, and zero MIR safepoints, powering hot byte/string kernels (`rt_w1d_cmp_bytes`, `rt_w1d_find_byte_raw`) and bare-metal OS/HAL/FS leaves.
- **Counted-slot precise GC with pinned `hp`/`hl` registers ([`xa_air_rt_w1_sys_gc.aln`](../src/xa_air_rt_w1_sys_gc.aln)):**
  - Inline bump allocation takes 3-5 instructions using pinned registers (`r12`/`r13` x86-64, `x27`/`x26` AArch64).
  - Precise collection needs zero stack maps (each GC frame records slot count `N` at `[fp-8]`; pure leaves stay frameless `N=0`).
  - Per-thread private heaps eliminate global stop-the-world pauses.
  - Post-init globals freeze into immortal read-only memory (`0` static roots scanned); objects `>= 256 KiB` promote into non-moving Large-Object Space, backed by a bounded process-wide `>= 1 MiB` slab reuse pool (`rt_slab_pool`, `<= 32 MiB`) and zero-copy warm worker leaf handoff (`-35%` wall time on 8-core Morlet CWT and `~1.8x` faster large-object churn).
- **Scoped pure bump arenas `(with-arena ...)`:** 64-deep thread-local bump stack with `MAP_NORESERVE` nursery expansion; normal exit runs Cheney evacuation on only the live return value and rewinds `hp` in O(1), reclaiming all temporaries without running GC.
- **16,384-bucket lock-free SWAR symbol table ([`xa_air_rt_core_str.aln`](../src/xa_air_rt_core_str.aln)):** Lock-free reads with 8-byte SWAR ASCII-lowercase compares, `getrandom`-keyed `wymix` hashing, and a young-symbol bitmap so minor GC sweeps only dirty buckets.

### Verified Core Benchmark Evidence ([`bench/results.json`](../bench/results.json))

- **Compile time (`mini_alien.aln`):**
  - Alien `-O1`: **70.69 ms** (parity with Go `70.95 ms`, **2.75x** `gcc -O0` `194.49 ms`, **15.45x** `gcc -O2` `1,091.84 ms`, **36.78x** `rustc -O` `2,599.91 ms`).
  - Alien `-O2`: **187.75 ms** (**5.82x** `gcc -O2`, **13.85x** `rustc -O`).
- **Steady-state runtime (`mini_alien.*`, bit-identical output, 4/4 `#1`):**
  - `parse-audit` (4.35M AST nodes): **237.00 ms** (**#1**: **1.24x** Go `294.41 ms`, **1.41x** C `-O2` `333.75 ms`, **2.33x** Node `551.08 ms`, **2.94x** Rust `-O` `697.43 ms`, **17.14x** Python `4,061.56 ms`).
  - `eval-symbolic` (50k TCO + closures + HAMT): **10.49 ms** (**#1**: **1.86x** C `-O2` `19.51 ms`, **2.25x** Rust `-O` `23.63 ms`, **2.74x** Go `28.72 ms`, **36.80x** Python `386.05 ms`).
  - `parallel-batch` (72 files, 6.13M nodes, 4 workers): **31.20 ms** (**#1**: **2.42x** C `-O2` `75.39 ms`, **2.89x** Go `90.29 ms`, **5.29x** Rust `-O` `164.94 ms`, **40.11x** Python `1,251.34 ms`).
  - `live-codegen`: **46.70 ms** (**#1**: **1.16x** Node `54.25 ms`, **3.44x** Python `160.47 ms`, **7.05x** Erlang `329.36 ms`, **17.58x** C `-O2` `820.89 ms`, **79.21x** Rust `-O` `3,699.00 ms`).
- **Static zero-libc binary size:**
  - `mini_alien`: **325.1 KB** (`-O1`) / **341.5 KB** (`-O2`) (**17.4x** smaller than Go `5.65 MB`, **33.2x** smaller than Rust `10.78 MB`).
  - Bare static zero-libc CLI binary: **13.8 KB** (`x86-64`) and **9.2 KB** (`aarch64`).
- **Token compactness & formal surface (`mini_alien.*`):**
  - **12,151** code est. LLM tokens (**1.00x**), smaller than Python (`1.01x`), Erlang (`1.28x`), Node (`1.44x`), Go (`1.50x`), Rust (`1.82x`), and C11 (`1.86x`).
  - **0** static safety hazards; **3.81 ms** Lean 4 extraction requiring **5.09x** less handwritten proof LOC and **53x** fewer hypotheses than C11.

---

- **Freestanding bare-metal `x86-64-none` leaves ([`bench/alien_s/results.json`](../bench/alien_s/results.json)):** 5 checked byte-slice kernels beat GCC 11.5 `-O3`, Clang 23.1 `-O3`, and Rust 1.99 `#![no_std]` `-O3` across **14/15** matched pairs (`1.05x-2.35x` faster: `eq_bytes` **10.17 ns** / `25.16 GB/s`, `cmp_bytes` **13.95 ns** / `18.35 GB/s`, `find_byte` **22.20 ns** / `11.53 GB/s`, `scan_dec_exp` **5.94 ns** beating Clang `6.33 ns` and Rust `6.75 ns`, `Active WIP` vs GCC `5.68 ns` / `0.955x`, zero-LUT `crc32c_sw` **1,271.98 ns** at **1,295 B** `.text` with `0` undefined symbols, `60 B` smaller than Rust `no_std` `1,355 B`).

## 3. Concurrency (`--acr`), Zero-GC Stdlib, and Built-In Cryptography

### M:N Preemptive Green Actors (`--acr`) and Zero-Copy Fork-Join

- **Zero-syscall context switches ([`xa_acr_x64_switch.aln`](../src/xa_acr_x64_switch.aln), [`xa_acr_a64_switch.aln`](../src/xa_acr_a64_switch.aln)):** Saves a 56-byte callee-saved frame and switches Thread Context via a single 5-byte `wrgsbase` (`HWCAP2_FSGSBASE`) on x86-64 or pinned `x28` on AArch64.
- **3-instruction reduction polls ([`xa_acr_pass.aln`](../src/xa_acr_pass.aln)):** Post-RA CFG verification (`PreemptSafe.lean`) guarantees bounded preemption with zero poll-free cycles.
- **256-slot Split Chase-Lev work-stealing deque ([`xa_acr_compile.aln`](../src/xa_acr_compile.aln), [`xa_acr_runtime_sched.aln`](../src/xa_acr_runtime_sched.aln)):** Cache-line-separated `CL_TOP`/`CL_SPLIT`/`CL_BOT` keep up to 8 items private for fence-free local pops and zero-atomic empty checks while publishing immediately whenever any peer sleeps.
- **Direct actor-to-actor handoff & sub-KiB template-delta parking:** `runnext` LIFO direct handoff skips the scheduler stack on untimed `recv`, lock-free Treiber lanes handle fan-in, and parked actors detach their 128 KiB TC into compact template-delta images (`0.69 KiB/actor` at 50k and `0.63 KiB/actor` at 500k live actors in the separate fan-out and scale benchmarks).
- **Zero-copy messaging & `mremap` page transfers ([`acr_linear.aln`](../lib/acr_linear.aln)):** Immutable binaries `>= 4 KiB` share atomically ref-counted `SHARED_BIN` buffers; sending affine `!i64-vec`/`!f64-vec` `>= 64 KiB` transfers whole 4 KiB pages via Linux `mremap(MREMAP_MAYMOVE | MREMAP_DONTUNMAP)`.
- **Per-worker `epoll` shards & opt-in `io_uring` ([`xa_acr_uring_pbuf.aln`](../src/xa_acr_uring_pbuf.aln), [`ACR.md`](ACR.md)):**
  - Generational socket tables use asymmetric `sys_membarrier` hazard pins (zero atomic RMW on hot borrows).
  - Opt-in `SINGLE_ISSUER | DEFER_TASKRUN` `io_uring` with 256-entry provided buffer rings reaches **481.6k req/s** keep-alive HTTP (**1.087x** over `epoll`).
- **Verified concurrency results ([`conc_bench/results.json`](../bench/acr/conc_bench/results.json), [`proto_bench/results.json`](../bench/acr/proto_bench/results.json)):**
  - `pingpong`: **54.25 ns/hop** (**3.10x** Go).
  - `ring` (1,000 actors): **120.57 ns/hop** (**1.75x** Go).
  - `fanout` (50k live actors): **40.70 ms** (**2.65x** faster than Go).
  - `fanout` peak RSS: **0.69 KiB/actor** (**4.08x** less than Go).
  - `scale-500k` (500k live actors): **663.38 ms** total wall time (**1.57x** faster than Node.js).
  - `scale-500k` peak RSS: **0.63 KiB/actor** (**2.21x** less than Node.js).
  - `https` (TLS 1.3): **237,954.43 req/s** (**1.58x** Go).
  - `https-psk` (TLS 1.3 resumption): **5,816.82 req/s** (**1.50x** Go), including native client overhead.
  - `grpc-tls`: **113,420.00 calls/s** (**1.91x** Go).
  - `grpc-h2c`: **162,094.98 calls/s** (**2.55x** Go).
  - `raft` (3 replicas): **83,076.82 commits/s** (**1.33x** Go).
  - Stock 8-core `pmap` scaling: **4.1x-7.1x**.

### Pure Zero-GC Stdlib Codecs ([`lib/`](../lib/README.md))

All core codecs compile under `--caps none --strict-types` using one zero-GC toolkit: affine `!strbuf` with inline word pushes and zero-copy freeze, inline unboxed `bytes-u16/32/56-at` reads, AVX2/SSE2/NEON byte scanners, unboxed `(values ...)` multi-value register returns, flat `!i32-vec`/`!i64-vec` arenas, and scoped `(with-arena ...)`:

- **JSON ([`json.aln`](../lib/json.aln), [`json_scan.aln`](../lib/json_scan.aln)):** AVX2/SSE2 `bytes-find-json-special` returns direct `sub` slices for unescaped UTF-8 strings, allocating a `!strbuf` only on backslash escapes.
- **WebSocket ([`websocket.aln`](../lib/websocket.aln)):** `mask-28` masks 28 octets/iteration via four 7-byte SWAR `u56` XORs in 5 registers.
- **ASN.1/DER ([`asn1.aln`](../lib/asn1.aln)):** Two-pass `Plan` computes exact lengths and DER SET sort order before emitting into one pre-sized `!strbuf`.
- **Cron ([`cron.aln`](../lib/cron.aln)):** Compiles schedules into 5 raw 6-field `i64` bitmask structs for O(1) `fxand`/`fxshl` matching.
- **CDCL SAT ([`sat.aln`](../lib/sat.aln), [`sat_arena.aln`](../lib/sat_arena.aln)):** Packs the entire solver state (watch lists, trail, EVSIDS heap, clauses, DRAT log) into one flat affine `!i32-vec` with zero bytes allocated between conflicts.
- **TSDB, Protobuf, DNS, HTTP/2, Raft & SQLite ([`tsdb.aln`](../lib/tsdb.aln), [`protobuf.aln`](../lib/protobuf.aln), [`dns.aln`](../lib/dns.aln), [`http2.aln`](../lib/http2.aln), [`raft.aln`](../lib/raft.aln), [`sqlite.aln`](../lib/sqlite.aln)):** 56-bit word-packed Gorilla bitstreams, bounded 16-entry `FieldOrder` spines, 61-bit wire fixnums, streaming zero-materialization B-tree cursor folds, and O(1) `!i64-vec` visited-page bitmaps.

### Built-In Constant-Time SIMD Cryptography ([`CRYPTOGRAPHY.md`](CRYPTOGRAPHY.md))

- **Zero OpenSSL/EVP indirection:** Eliminates OpenSSL's `EVP_*` provider dispatch, heap-allocated context structs, `OSSL_PARAM` lookups, and PLT calls by invoking CPUID-gated, tree-shaken machine-code SIMD leaves directly ([`xa_comp_aead_x64.aln`](../src/xa_comp_aead_x64.aln), [`xa_comp_aead_simd_x64.aln`](../src/xa_comp_aead_simd_x64.aln), [`xa_comp_aead_a64.aln`](../src/xa_comp_aead_a64.aln)).
- **Non-moving `SecretSlot` slabs + zero-alloc FBIP AEAD ([`xa_air_rt_w1_data_siv.aln`](../src/xa_air_rt_w1_data_siv.aln)):** Lock-free 16-shard pre-expanded AES-GCM, TLS 1.3, and zero-frame AES-128-ECB HP key caches live in `MADV_DONTDUMP`/`MADV_WIPEONFORK` slabs with zero GC tracing, zero per-call key expansion, linear multi-core scaling, and Linux x86-64 `--lib` HW parity, feeding affine `AeadStream` into TLS 1.3, gRPC, QUIC, and Noise.
- **Hand-emitted SIMD leaves audited by `--ct-leaf` (174 machine-code ELF checks), alongside `--ct-check` (2,484 IR/MIR checks):**
  - 16-block ZMM VAES + Karatsuba GHASH (with fused 11/8/4-block AVX-512 tails and stitched seal flush) and Montgomery POLYVAL: **7,743 MB/s** `AES-256-GCM-SIV` (**22.6x** OpenSSL `342 MB/s`, separate pinned measurement).
  - Stitched 16-block ZMM ChaCha20 + 8-way AVX-512 IFMA Poly1305: **1,606 MB/s** (**1.17x** OpenSSL).
  - Pure 128-bit EVEX AVX-512VL Keccak in `xmm0..xmm24` (zero 512-bit downclocking, zero stack frame) + 4-lane AVX2 SHAKE + 4-lane AVX2 PQC NTT: **59.2k ops/s** ML-KEM-768 encap (**2.44x** OpenSSL, **4.59x** Go).
  - ML-DSA-65 verify: **16.9k ops/s** (**3.51x** OpenSSL, **3.91x** Go).
  - BMI2 (`mulx`) + ADX (`adcx`/`adox`) ECC field leaves: **54.0k ops/s** Ed25519 sign (**2.54x** OpenSSL) and **1.06x-1.22x** P-256 & X25519.
  - Register-resident AVX-512F Argon2id keeping the full 1,024-byte block in `zmm0..zmm15` via in-register `vshufi64x2` transposes: **2.84x** faster than OpenSSL 3.5.9 in AlienKey (`12.28` vs `34.82 ms`, part of **9/9 #1** across AlienKey) and **68.66 ms** Wasm32 unlock on Node 24.
- **Scorecard & audit scope ([`bench/crypto/results.json`](../bench/crypto/results.json), [`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), [`CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md)):**
  - Faster than OpenSSL 3.5.9 on **15/16** core crypto workloads (**1.06x-3.51x**) with SHA-NI hardware-floor parity on SHA-256 (**1,429** vs `1,425 MB/s`, `1.00x`, Alien faster 11/11 rounds), faster on all **11/11** TLS 1.3 SansIO, QUIC 1-RTT, and Noise AESGCM protocol workloads (**1.02x-2.09x**: `2,161 MB/s` QUIC 1-RTT 1200B `1.13x`, `4,271 MB/s` QUIC 1-RTT 16KiB `1.02x`, `4,231 MB/s` Noise AESGCM `1.07x`, `1,784 ops/s` PQ mTLS `2.09x`), and faster on all **6/6** `bench/crypto_proto` workloads (**1.10x-10.70x** vs C across 4 distinct quiet cores).
  - Faster than Go 1.27.3 on **14/15** Go-supported workloads (**1.18x-4.59x**) and at SHA-NI hardware-floor parity on SHA-256 (**1,429** vs `1,432 MB/s`, `1.00x`, Go faster 10/11 rounds by about 0.2%; `1.471e9` vs `1.476e9` core cycles against a `1.460e9` `sha256rnds2` chain floor, OpenSSL `1.480e9`).
  - Verified against 86,781+ OpenSSL differential checks, **32** Lean 4.36.0 proof files (**1,440** public theorems, `0 sorry` / `0 axiom`), and **7/7** live OpenSSL 3.5.9 `libssl` interop cases; built-in cryptography is new, still hardening, and not yet externally audited or FIPS 140-3 validated.

---

## 4. Full-Stack Vertical Wins Across Every Pillar

### Alien-ML (GPU, CPU, and Mobile; [`ML-GUIDE.md`](ML-GUIDE.md))

- **Zero Python/GIL/PyTorch runtime overhead:**
  - Static memory planning and op fusion finish in **0.031-0.117 ms** (**695x-14,590x** faster than `torch.compile`, **2,438x-2,500x** faster than `jax.jit`).
  - Cold-to-500-step A100 BF16 training runs **3.17x** faster than PyTorch.
- **Direct PTX 7.x / `sm_80` / `sm_90a` / `sm_103` & `deftile` 0-spill kernels:**
  - **161** PTX modules (**1,380** kernel entries) audited at **0 B** stack and **0 B** spills across `ptxas 12.8`, `13.0`, and `nvJitLink`.
  - `deftile` auto-pads shared memory to eliminate 32-way bank conflicts ([`gpu_bank_check.aln`](../lib/ml/gpu_bank_check.aln)).
  - Hopper `sm_90a` WGMMA+TMA persistent FA3 reaches **665.4 TF** BF16 and **750.5 TF** FP8.
  - Blackwell `sm_103` native 2-CTA `cta_group::2` FA4 fwd (**1,547 TF** `S=8192` `1.017x` parity; **1,642 TF** `S=32768` `1.014x` parity) + zero-stall SS-dK 3-WG FA4 bwd (beats cuDNN `9.12` on `S=4096/8192/16384` causal chunks `1.016x-1.053x`; chunk-weighted ZigZag bwd estimates trail `+2.2%`/`+2.9%`, Active WIP).
  - Pairs with NVSwitch-5 `multimem` (`15.1-18.8 us`, **1.87x-2.33x** vs `35.2-36.6 us` NCCL in this snapshot; **1.29x-1.44x** vs fast `21.7-24.3 us` NCCL), cuBLASLt FP4 (**7,835 TF** NVFP4, **3,139 tok/s** TP4 70B decode **2.01x**), and post-alloc CP4 retention + overlapped AR sweeping **4/4** default DP4/CP4 training (**1.022x-1.83x**).
- **Zero-IPC FFI, static CUDA Graphs & full-duplex SHM DMA AllReduce:**
  - In-process `libalien_ml_rt.so` removes socket IPC; [`rt_dist_shm_dma.h`](../ext/ml/rt_dist_shm_dma.h) overlaps FSDP AllGather and ReduceScatter across 6 non-blocking PCIe streams with zero SM contention.
  - DDIO/P2P one-shot AllReduce (`<= 512 KB`) beats NCCL by **3.71x-8.59x**.
  - Zero-repack `tcmoe` W4A16/NVFP4/MXFP4 kernels avoid small-batch tile padding.
- **Verified GPU & CPU results ([`benchmarks.md`](benchmarks.md#5-alien-ml-benchmarks-vs-pytorch--quantized-inference)):**
  - A100-80GB Llama-3 inference vs PyTorch `gpt-fast`: up to **4.18x** faster across all 60 cells (0 PyTorch wins).
  - A100-80GB single-GPU LLM pre-training vs PyTorch (`torch.compile` + CUDA Graph + FA2 + fused AdamW): **1.009x** FP32 (`83.1%` MFU) and **1.089x-1.262x** BF16 across all 8 cells (`24/24` strict 5-step parity reps PASS, 0 PyTorch wins).
  - Cross-framework A100 GPU (111 cells): **1.16x-2.04x** geomean over JAX, ONNX Runtime, `llama.cpp`, and vLLM (0 framework wins).
  - A100-40GB 43-cell RecSys suite: up to **12.59x** faster (all 43 cells faster in raw latency, 0 PyTorch wins).
  - 4xA100 live 70B & 235B MoE serving vs vLLM 0.34.0 & SGLang 1.0.0 (**#1** on 37/38 metrics per model): **3.95x-6.03x** faster cold start, **1.14x-1.52x** higher throughput, **11.0x-25.5x** lower worst-request ITL stall, and **30-46% less VRAM**.
  - 8xA100 scale-out: **1.54x** TP8 70B, **1.42x** FSDP8, **2.40x** Ring FA2, and **1.67x** EP8 MoE; 4xA100 70B GRPO RL reaches **1.59x** BF16 and **1.73x** QLoRA.
  - 192-vCPU Genoa CPU: up to **1.95x** faster continuous-batch Llama-3 than PyTorch and **1.08x-4.27x** faster GGUF decode/prefill than `llama.cpp` at half the RAM.

### AlienDW (Columnar Lakehouse; [`ALIEN-DW-GUIDE.md`](ALIEN-DW-GUIDE.md))

- **L1-sized columnar chunks & direct `io_uring` Parquet pushdown ([`format.aln`](../lib/dw/format.aln), [`parquet_scan.aln`](../lib/dw/parquet_scan.aln)):**
  - Immutable CRC32C `ALNDW1` stripes split into 2,048-row packed vectors with zone maps and 256-bit Split-Block Bloom Filters.
  - Pure zero-C `io_uring` Parquet scanning parses `63,550 B` of logical footer metadata (`65,540 B` physical `pread`: `4 B` header + `64 KiB` tail read) on the 60-RG 6M fixture (**0.28 ms**) and streams projected multi-page V1 PLAIN columns with zero extra `bytes-to-vec` copies on unfiltered Q1 (`sp <= 8`) / Q6 payload columns and `<= 384 KiB/worker` bounded accumulator storage (**5/5 `#1`** on 6M-row Parquet vs DuckDB 2.0.1, Polars 2.2.0, DataFusion 55.0.0, and `chdb` 4.5.1).
- **Staged compilation, 150 public (159 total) Lean-proved rewrites & GPU VRAM -> ML bridge:**
  - **53/53 `#1`** across Core 1M (`13/13`), TPC-H SF1 (`22/22`), ClickBench 1M (`13/13`), and Parquet 6M (`5/5`): 22-query Dynamic AlienQL TPC-H SF1 (`T=8`) completes in **331.1 ms** (**2.46x** DuckDB 2.0.1 `815.7 ms`, **3.63x** DataFusion 55.0.0 `1,201.8 ms`), and ClickBench 1M totals **4.66 ms** (**11.6x** DuckDB 2.0.1).
  - Streaming disk spill (8M rows / 3M groups): **850.0 ms** at **107.7 MB** RSS where DuckDB 1.4.5 OOMs at `48-128 MB`.
  - 26 PTX GPU SQL kernels (8xA100): **1.86 ms** for 1B-row Q6 (**537B rows/s**).
  - Out-of-VRAM 10B-row GPU scan (8xA100): **1.98 s** with zero OOM.
  - Zero-copy DLPack VRAM -> Alien-ML bridge: **11.7x** faster than PCIe host bounce.
  - `AlienDW-Lite` Wasm: **16.2 KiB** gzipped (`42.1 KiB` raw, **>800x** smaller than ~35 MiB DuckDB-Wasm).

### AlienDB and AlienDB Mobile ([`ALIEN-DB-GUIDE.md`](ALIEN-DB-GUIDE.md), [`ALIEN-DB-MOBILE-GUIDE.md`](ALIEN-DB-MOBILE-GUIDE.md))

- **AlienDB:**
  - Pure immutable MVCC/SI with cache-line B+Trees, snapshot-keyed SIMD `ColSegment`, **7.4 ns** O(1) CoW branching, 4 KiB inline-leaf verified `mmap` pager ([`pager_inline.aln`](../lib/db/pager_inline.aln), [`pager_mmap.aln`](../lib/db/pager_mmap.aln)), binary `ALNR` v1 group commit, and **434** public proofs.
  - `500k` PK lookup: **55.01 ms** (**2.9x** LMDB, **4.5x** SQLite 3.54.1, **5.7x** LevelDB, **9.1x** RocksDB).
  - `1M` columnar agg: **1.38 ms** (**5.8x** DuckDB, **6.9x** LMDB, **29.7x** SQLite).
  - `ALNR` v1 TCP `fsync` (16 clients): **14,323 TPS** (**1.59x-1.71x** PostgreSQL 17).
  - `embed_lite_wasm`: **32.6 KiB** gz (**10.09x** smaller than `sql.js`, **52.7x-149.0x** faster 50k PK batch on Node).
- **AlienDB Mobile:**
  - Zero-copy `ADRS v2` `RowSegView`/`SearchSegView` over POSIX `mmap` + `ext-bytes`: constant **O(1) 940 KiB** dirty anon RAM across 10k-100k rows (**23.5x** lower than heap-backed).
  - 100k warm reopen: **4.16 ms** full-CRC32C (**6.28x** faster than heap-backed, powered by 256-bit VPCLMULQDQ at 22 GB/s) and **0.58 ms** with `ADMS v2` 64 KiB block-CRC lazy reopen (**5.41 MiB** VmHWM, **676 KiB** anon RAM; **4.22 ms** evicted open, **7.29 ms** evicted `open+q1+q100` = **2.99x** faster than SQLite3 `mmap=0`, and **13.04x** faster evicted `q100` `1.51` vs `19.63 ms`).
  - Unboxed CSR `CompactSeg` prefix + MaxScore BM25: **35x-18,799x** faster than SQLite3 FTS5 on 100k keystrokes.
  - Direct C-API durable POSIX OLTP vs SQLite3 WAL: PK read **0.66** vs `3.42 us` (**5.18x**), 50-row range **10.11** vs `22.54 us` (**2.23x**), and 1k-row batch commit **6.92** vs `15.13 ms` (**2.19x**).
  - Persistent `ADMH-v1` HNSW: **17.4x-18.7x** faster reopen than rebuild; zero-copy `mmap` `VectorSegView` reopens in **2.14 ms** (**22.2x** faster than `admv_heap` `47.53 ms`) at **2,100 KiB** anon RAM (**39.5x** lower), and certified SIMD mode (`ext-bytes-f32-dot-batch` 4-row AVX2+FMA / NEON + exact top-k `f64` rescore) runs 10k x 384D ANN in **0.161 ms** p50 / **0.230 ms** p99 (**6.91x** faster than uncertified serial `f64`, `99.2%` Recall@10, `2,108 KiB` anon RAM).
  - Wasm32 `-O1` profiles: **189.3-395.4 KiB** gz9.

### AlienWeb and AlienMVC ([`ALIEN-WEB-GUIDE.md`](ALIEN-WEB-GUIDE.md), [`ALIEN-MVC-GUIDE.md`](ALIEN-MVC-GUIDE.md))

- **Zero-alloc HTTP/TLS/RPC/SSR:**
  - 4 `SO_REUSEPORT` ACR acceptors, direct runtime TCP hooks, unpacked exact-URL and dynamic keep-alive loops, O(1) first-byte compiled GET routing, SWAR target/header/URL validation, zero-copy `sendfile`, and compiled flat `DxPlan` HTML streaming into one `!strbuf`.
  - Dynamic JSON API & HTTP + 10k KV: **444.5k / 457.2k req/s** in short bursts (**1.05x / 1.01x** C `-O3`) and **486.0k / 489.5k req/s** sustained (**1.07x / 1.07x** C `-O3`).
  - Escaped SSR: **89.1k pages/s** default nursery (**1.25x** C `-O3`) and **104.3k pages/s** at `64 KiB` nursery (**1.47x** C `-O3`, **17.9x** Go).
  - Binary `ALNR` RPC: **454.9k RPC/s** (**1.03x** C `-O3`).
  - Pure-Alien TLS 1.3 + HTTP/2: **38.5k req/s** (**1.50x** Go); HTTP/3 + QUIC: **29.2k req/s**; Live CDC fan-out: **1.36M deliv/s** at 1k subscribers (**1.65x** Go).
- **Compile-time MVC + in-process AlienDB:**
  - `defroutes`, `defview`, `defcontroller`, and `defschema` eliminate runtime reflection, hook tables, and ORM serialization; one Writer Actor broadcasts data-only `RepoWriteOp` deltas to local Reader Actors using `AmortizedLease`.
  - TechEmpower `/json`: **454.0k req/s** (**1.55x** Bun, **2.49x** Go); `/db`: **342.4k req/s**; `/fortunes`: **346.4k req/s** (**2.51x** Bun, **6.26x** Go); `/queries?queries=20`: **299.7k req/s**; `/updates?queries=20`: **279.6k req/s** (**1.92x** Bun, **2.23x** Go).
  - Multi-user board (`M1-M4`): **Raw AlienWeb** leads every workload at **45.8k-257.1k req/s** (`1.26x-13.18x` Go, Bun, Node, and Python) via `web.view`, `web.data/DataPool`, `db.rowpack/defrowpack`, and `web.mw`, while **AlienMVC** hits **42.2k-203.3k req/s** (`92-97%` of Raw AlienWeb on `M1-M3`) in **211 LOC**.

### AlienOS ([`ALIEN-OS-DESIGN.md`](ALIEN-OS-DESIGN.md), [`ALIEN-OS-DESKTOP-GUIDE.md`](ALIEN-OS-DESKTOP-GUIDE.md))

- **Layer-0 freestanding Typed Alien-S Ring-0 KVM:**
  - Beats bare-metal GCC `-O3` on all 5 Ring-0 syscalls (**55.7 cyc** null, **62.7 ns** IPC).
  - Hardware-isolated CR3+PCID IPC: **228.5 ns** (**10.1x** Linux `pipe2`).
  - Hardware MMU fault + clean domain respawn: **763.8 ns** (**106.5x** Linux).
  - Warm KVM dirty-page reset: **8.98 us**; 1,000-domain KVM boot: **23.7 ms** (**6.18x** Linux).
- **Zero-syscall decision kernels & Typed Alien-S subsystem leaves:**
  - HW-HAL leaves (**4/4 `#1`** vs fair C11 `-O3`, **13/13** Section 10 targets met): TimePage seqlock (**1.41 ns**, **1.21x** vs inlined C11 `1.70 ns`), NVMe 4K QD1 (**38.58 ns**, **1.22x**), ACPI walk (**0.30 us**, **1.30x**), and 64 KiB FDT scan (**11.81 us**, **1.08x**), plus bare-metal freestanding `T0` ELF64 (`x86-64-none` **8,015 B** / `aarch64-none` **9,772 B** `.text`, `504`/`512 B` data, `136`/`256 B` stack).
  - AlienFS: **5/5** Typed Alien-S S2 leaves `<= 1.00x` vs GCC `-O3` (`cow_snapshot_pin` **5.64 vs 6.64 ns**, `os_acc_fs_allowed` **11.56 vs 12.38 ns**, `aoslog_frame_verify` **88.43 vs 93.84 ns**, `hot_log_append` **9.15 vs 9.61 ns**, `hot_log_read_4k` **698.63 vs 700.58 ns** parity; **40** Lean 4.36.0 proofs in `AlienFsS2Proofs.lean`), **3/3 hosted Wasm32 gz9 footprint targets met** (`T0 +11.8 KiB <= 12 KiB`, `T1 +127.2 KiB <= 128 KiB`, `T1-Enc +157.9 KiB <= 384 KiB`; `T3-Wasm 236.4 KiB`), and **4/6** `speedup_vs_sqlite3` wins on hot 4 KiB reads (**72.4 ns**, **8.05x** SQLite3 `:memory:`), opaque O(1) `ReadView` pins (**98.3 ns**, **10.26x** SQLite3 WAL), authorized tag queries (**1.34 us**, **1.26x** SQLite3), and inline 1 KiB puts (**4.45 us**, **1.13x** SQLite3 WAL with 3x SHA-256 + Merkle + CRC-32C + dual AOSB), while SQLite3 leads unhashed `:memory:` insert (`1.93` vs `4.45 us`, `0.43x`) and volatile WAL read-mark vs durable AOSB snapshot (`1.01` vs `2.74 us`, `0.37x`); durable O(1) CoW snapshots (**2.74 us**, **17.05x** vs `different_semantics_comparisons` SQLite3 100-row copy `46.78 us`).
  - AlienKey (**9/9 = 100% #1**): **3.02x** faster GCM-SIV (`1.56 us`), **2.84x** faster Argon2id (`12.28 ms`), **1.86x** faster all-18-root decision kernel (`1.02 ns/root`), **1.72x** faster v2 sync (`110.57 us`), **1.67x** faster Blind SSH Agent (`108.65 us`), **1.30x** faster hybrid `ML-DSA-65 + Ed25519` (`1.19 ms`), **1.16x** faster hybrid `ML-KEM-768 + X25519` PQ wrap (`209.68 us`), **1.09x** faster two-phase blind cut (`0.212 us`), and **1.09x** faster Passkeys (`47.45 us`) vs C11 `-O3` + OpenSSL `3.5.9`; **122.0 KiB** gz9 zero-import `vaultd.wasm` (**6.2 KiB** `alien_key.wasm`).
  - Verified Boot & Packages (**5/5 matched-contract #1** vs C11 `-O3` + OpenSSL `3.5.9`): **4.71x** faster `HKDF-SHA256` subkey (`0.51` vs `2.39 us`), **1.97x** faster hybrid `SIG-HYBRID-1` verify (`174.43` vs `343.28 us`), **1.46x** faster arena-scoped `AOSA1` decode (`0.27` vs `0.39 us`), **1.03x** faster 64-service Kahn plan (`1.37` vs `1.41 us`), and **0.74 ms** 1 MiB `BlobRef` verify (`740.99` vs `743.41 us`); **107.8 KiB** gz9 zero-import `T3-Wasm` boot kernel (**5.12 ms/MiB** streamed blob verify, 12/12 targets green).
  - AlienOS Wireless (**22/22 = 100% #1** vs matched C11 `-O3` and Rust `-O3` across v3+v4 decision kernels and zero-alloc affine codecs): decision kernels **0.68-1.65 ns** (vs C11 `1.77-4.16 ns`, Rust `1.70-2.09 ns`), WPA3 EAPOL-M3 **11.22** vs `17.02 / 12.92 ns`, BLE GATT **33.45** vs `61.09 / 88.63 ns`, 6LoWPAN **133.20** vs `186.58 / 162.06 ns` (1-slot) and **135.90** vs `185.98 / 200.80 ns` (4-slot), WWAN NTB16/32 **85.13 / 86.53** vs `107.26 / 103.76 ns`, v4 4-slot BLE **209.62** vs `294.85 / 238.48 ns`, and `AOSWL1 v2` **38.13** vs `38.55 / 53.99 ns`, plus a **47.6 KiB** gz9 zero-import Wasm32 lab and **203 public / 294 total** Lean 4.36.0 proofs.
  - AlienNet v3 (4/4 ranked pairs **100% #1**): **2.04M seg/s** (**2,377.0 MiB/s**) userspace dual-stack TCP/IPv6 ring, **366.6k ops/s** HTTP/1.1 12-header codec (**4.52x** faster than Go `net/http`), **250.0k ops/s** (**3,905.7 MiB/s**, `3.666 us` p50) matched RFC 7541 Huffman HTTP/2 + 16 KiB DATA (**1.50x** faster than inline C11 `nghttp2`), **463.8k ops/s** (**7,246.8 MiB/s**) pure HTTP/3 + QPACK (**1.61x** faster than C11 `ls-qpack`), **6,420.8 MiB/s** 16 KiB TLS 1.3 record seal (**1.33x** faster than OpenSSL 3.5 BIO) and **3,154.7 MiB/s** bidirectional 16 KiB seal+open (**1.25x** faster than OpenSSL 3.5 BIO), **309.0k ops/s** (**353.6 MiB/s**) live QUIC v1 1-RTT 1,200 B payload client-seal + server-open, and **189.2-202.7 KiB** gz `T3-Wasm` + JS bundles.
  - Desktop (beats C11 `-O3` on all 3 matched-contract native compositor and strip checks): 100% full-frame composition **160.06 us** native p50 (`200.20 us` p99; beats C11 `-O3` `164.55 / 631.48 us`, near V8 JS `159.03 / 200.43 us`); 10% damage blit **10.65 us** native p50 (**1.07x** faster than C11 `-O3` `11.37 us`, **1.98x** faster than V8 JS `21.13 us`) / **11.81 us** Wasm32 p50 (**1.79x** faster p50, **11.85x** tighter p99 vs V8 JS `21.13 / 145.32 us`).
  - Desktop commit, strip verify & footprint: inlined `Root6` **1 ns** native / **1.87 ns** Wasm32 (C11 `desktop_c_ref.c` disables inlining/IPA via `noipa` -> `9 ns`, different call contract), zero-alloc `Compact48` **11.21 us**, safe dynamic 1-row L1 TCB strip self-check **4.06 us** (beats matched C11 `-O3` 1-row ref `4.11 us`, **3.25x** faster than C11 full 204.8 KiB scratch `13.21 us`, **22.86x** faster than V8 JS `92.80 us`; `0` bounds checks, `0` runtime calls, `5` fused `test + cmove`, 32B-aligned zero-peel AVX2 `vpxor+vptest`), and **361.7 KiB** gz9 (`370,392 B`, `232.8 KiB` gz9 core fixture build) zero-import Wasm32 kernel verified live on headless Chromium and iPhone 17 Pro iOS 26.2 Mobile Safari.

### AlienBrowser ([`ALIEN-BROWSER-GUIDE.md`](ALIEN-BROWSER-GUIDE.md))

- **3-tier lazy zero-import Wasm32 & zero-overdraw rendering:**
  - Cold boot fetches only `alien_browser_web.wasm` (**308.7 KiB** gz9 / `851.9 KiB` raw, `0` imports, `0` polymorphic runtime fns, `0` JS/media/PDF bloat; dedicated 64 MiB zero-HTML5 `imgdec` sandbox **268.9 KiB** gz9).
  - Fused `.amlb` decode+audit (**35 us**) with macro-generated slicing-by-16 CRC-32; deterministic Q4 (`1/16 px`) layout with **1 us** incremental `AMLP1` patches.
  - `BandTemplate` zero-overdraw compositor + lazy `GlyphAtlas`; strip-scroll back-buffer blitting in 1 MiB scoped-arena strips + `quiesce-nursery` (**0.00 MB** soak drift); flat-register `JBC` JS loop fusion (**70 ns**).
- **Verified results ([`bench/browser/results.json`](../bench/browser/results.json)):**
  - Full-fidelity 720p paint: **98 us** (**2.27x** C11 `-O3`, **2.85x** Rust `-O3`, **16.6x** Node V8).
  - Dirty-tile repaint: **9 us** (**3.33x** C11).
  - Apple M4 Pro 72-pair ABBA shootout vs `WKWebView` (all 6/6 pages): **72/72** cold wins (**21.1x-23.2x** faster) and **72/72** warm wins (**1.80x-2.24x** faster, `4.55-5.14 ms` vs `8.60-10.53 ms`); physical Samsung Galaxy S23 (Snapdragon 8 Gen 2, Android 17 `arm64-v8a` 16 KiB-aligned Bionic PIE) renders all 6/6 720p pages in **0.369-0.930 ms** median, backed by **850 public / 871 total** Lean 4.36.0 proofs, **1,686** security assertions, **86** WPT/html5lib/Acid2/layout-snapshot checks (**25/25** unified gates), and `25.0M` fuzz trials.

### AlienTouch and AlienGames ([`TOUCH.md`](TOUCH.md), [`ALIEN-GAMES-GUIDE.md`](ALIEN-GAMES-GUIDE.md))

- **AlienTouch:**
  - Zero-VM direct ARM64 & Wasm32 AOT with register-ABI leaf stubs: **89.8 KB** Android core, **83.7 KiB** iOS AlienPic Mach-O, and **37.5 KB** iOS AlienBrowser-on-AlienTouch Mach-O (**-19.4%** smaller than Apple Clang `-O2`).
  - Apple M4 Pro pinch turn: **9.67 us** p50 (**1.13x** faster than Clang `-O2` `10.88 us`).
  - Cold start & memory vs native SDKs: **119.5 ms** iOS (**1.49x** SwiftUI, **-60.6%** RAM) and **203 ms** Android (**3.64x** Android SDK, **-37.9%** RAM).
  - Engine W1-W5 (best Alien arm `#1` on 5/5 vs fastest V8 JIT arm, 30-run per-frame `p50`): `alien-aot-release` leads `w1`..`w4` (**111.05 / 132.64 / 9.17 / 3.26 us**) while pure-Alien `alien-native` (flat `!i64-vec` hash-table dryrun/matching, deferred leaf `VSTACK` placement, O(N) nid bucket sort, counted `AMBP` encoding) hits **130.30 us** `w1`, **149.58 us** `w2`, and **20.73 us** `w5` (`#1` overall, beating C11 AOT `21.93 us`); 120 Hz `AM_VIEW_SCROLL_VIEW` intra-frame fast scroll drops `43.99 -> 0.24 us` p50 C11 (**183.3x**) and `16.44 -> 0.99 us` avg pure Alien (**16.6x**, `0 B` slab growth).
  - Live frames & PWA footprint: **24 us** iOS / **277 us** Android gesture p50 (**0.00%** 120 Hz jank, `2.72 ms` max scroll), **64.80 KiB** (`66,357 B` gz9) cold PWA shell (**30.23 KiB** AOT-only core, including 120 Hz `AM_VIEW_SCROLL_VIEW` fast scroll; `17.48 KiB` consolidated `core-js`; `16.80 / 18.90 KiB` pure-Wasm32 core modules), and **475 public / 504 total** core/host + **35** compiler-extracted (**510** combined) Lean 4 proofs.
  - Function-level `AMBC v1`/`AMDP v1` hot reload: **0.46 ms** incremental compile at 25k LOC; **1.28 ms** Android (**4,613x** native SDK) and **8.42 ms** iOS (**287x** SwiftUI) state-preserving live edits.
- **AlienGames (4/4 = 100% #1):**
  - Two-pass branch-free + Wasm32 SIMD128 `f64x2.gt` + `i64x2.bitmask` AIR-L distance vectorization over `!f64-vec` SoA simulation, 2-param PTW + read-only PWF zero-alloc frameless twins, and polymorphic `lpres`/return-range/Cousot-threshold IPA.
  - `G1` (6,512 entities x 300 ticks): **8.75 ms** on Bun JSC (**1.29x** JS) and **8.93 ms** on Node V8 (**1.29x** JS, **1.55x** Node Go; `c11`/`rust` Wasm not run by this harness).
  - `G2A` (200 circles): **10.36 ms** on Bun JSC (**1.09x** JS, ranges overlap) and **10.61 ms** on Node V8 (**1.34x** JS, **1.71x** Node Go).
  - Footprint & live coding: **21.9 KiB** gz9 kernel (**26.58x** smaller than Go), 9 live 2D/3D games in **33.7-41.5 KiB** gz9, **29.0 KiB** gz9 zero-import `livec` Wasm compiler (**1.57 ms** p50 / `2.92 ms` max headless Node compile-to-frame hot reload), and **140 public / 148 total** Lean 4 proofs.

### AlienAudio (`audio_rt`) and Mobile Media ([`AUDIO-DSP.md`](AUDIO-DSP.md), [`MEDIA-GUIDE.md`](MEDIA-GUIDE.md))

- **AlienAudio:**
  - Bounded ADSP IR over one 128-byte cache-line-aligned prefaulted slab (0 allocs, 0 GC, 0 locks, 0 syscalls; **248 public / 248 total** Lean 4 proofs) lowered across 5 zero-ULP-parity backends (direct x86-64 AVX2/FMA, direct AArch64 NEON, direct Wasm32 SIMD128, freestanding `nm -u == 0` C11, exact reference oracle).
  - Direct x86-64 AVX2/FMA 256-bit YMM (`zero Clang`) sweeps all 4 native workloads vs bare C++ `-O3`, beating even bare C++ `-ffast-math` on `W1_biquad8` (**1.04 us**, **2.17x** C++ scalar / **1.95x** `-ffast-math`), `W2_svf16` (**1.22 us**, **1.45x** C++ scalar / **1.16x** `-ffast-math`), and `W3_synth64` (**18.71 us**, **2.01x** C++ SIMD / **1.72x** `-ffast-math`), plus `W6_comp_lim` (**5.76 us**, **1.03x** C++ scalar); direct Wasm32 SIMD128 leads all 4 Node V8 workloads (**1.17x-2.34x** vs bare C++ Wasm, including `W6_comp_lim` `7.27` vs `8.51 us`).
  - Apple M4 Pro vs JUCE 8.0.6: direct AArch64 NEON sweeps all 5 workloads (**1.05x-2.67x** JUCE), hitting **16.63 us** on `W3_synth64` (**1.07x** faster than bare `<arm_neon.h>` C++ SIMD `17.81 us`, **1.05x** JUCE `17.38 us`, **1.37x** Clang C11 `22.75 us`), with physical Android 17 (`SM-S931U1`, Snapdragon 8 Elite, **14/20** direct NEON wins vs NDK Clang) and Android 16 (`SM-S911U1`, Snapdragon 8 Gen 2) **20/20** 0-ULP pass.
  - Voice vs WebRTC 1.3: **8.58x** C11 (`9.19` vs `78.85 us/10ms`) / **6.66x** direct x86-64 (`12.09` vs `80.54 us/10ms`, `54.36` vs `29.51 dB` speech ERLE) faster AEC, **2.58x-2.61x** RNN-VAD (`F1=1.000`), and **1.91x-2.28x** full APM.
  - Neural speech denoiser & pure-Alien RFC 6716 Opus: `w8b_neural_ns` beats native C `xiph/rnnoise v0.1.1` across Linux x86-64, Wasm32, Apple M4 Pro, and Android C11 (**1.05x-3.75x**: vs `158.81 us` Linux C, **3.75x** C11 `42.30 us`, **2.96x** direct x86-64 AVX2 `53.64 us`, **2.43x** Node V8 Wasm32 SIMD128 `65.31 us`, **2.09x** Bun JSC `76.05 us`; Apple M4 Pro **1.70x** direct NEON / **2.76x** C11 vs `80.00 us` C; Android C11 **1.05x** `44.24` vs `46.39 us` C); pure-Alien Opus passes **12/12 RFC 8251** vectors, **4/4 `100.0%`** `opus_compare` DEC, and sweeps **all 6/6 audited DSP kernels #1** vs `libopus 1.5.2` AVX2 (**1.26x-6.29x** direct x86-64 AVX2: `celt_imdct_960` `2.61` vs `3.69 us` **1.41x**, `celt_mdct_960` `3.11` vs `3.91 us` **1.26x**, `pitch_xcorr` `1.22` vs `1.98 us` **1.62x**, `silk_resamp_{8,12,16}k` `0.58-0.65` vs `3.45-3.99 us` **5.95x-6.29x**; plus **6/6** direct NEON wins over Clang `-O3` on M4 Pro **1.27x-1.89x** and Android 17 Galaxy S25 **1.45x-2.31x**).
- **Mobile Media:**
  - Pure-Alien 61-bit SWAR PNG unfiltering + hand-assembled SIMD byte-lane media leaves across x86-64 AVX2 ([`xa_be_x64_media_leaf.aln`](../src/xa_be_x64_media_leaf.aln)), AArch64 NEON ([`xa_be_a64_media_leaf.aln`](../src/xa_be_a64_media_leaf.aln)), and Wasm32 `v128` ([`xa_be_wasm_media_leaf.aln`](../src/xa_be_wasm_media_leaf.aln)).
  - Exploratory 23-row codec suite vs C libraries (`publishable: false`, CV >= 3% in 18/23 rows; **22/23** strict `#1` across all matched arms including both optimized and fast JPEG encode arms, **23/23** beating at least one matched C baseline, and `ui840_pal8` within `1.3 us` / `0.14%` of `Wuffs` even with `58 us` of safe zero-init): **1.24x-2.32x** faster PNG encode vs `libpng 1.6.59` across all 4 rows (`28.19` vs `34.93 ms` up to `117.33` vs `272.68 ms`, `0.98x-0.99x` file size), **#1** on **7/8** PNG decode rows beating both `Wuffs` and `libpng` (`ui840_rgba8` `2.94` vs `4.71 ms` **1.60x**, `ui840_rgb8` `2.87` vs `4.32 ms` **1.51x**, `gray1080_g8` `15.94` vs `21.72 ms` **1.36x** `libpng` / **1.48x** `Wuffs`, `sticker1024_rgba8` `15.18` vs `20.43 ms` **1.35x**, `photo1080_rgb8_adam7` `41.68` vs `50.48 ms` **1.21x**, `photo1080_rgb8` `29.37` vs `35.31 ms` **1.20x**, `photo12mp_rgb8` `186.54` vs `212.40 ms` **1.14x**) and **8/8** beating `libpng` (`0.41x-0.81x` of `libpng` time, with `ui840_pal8` at `0.911` vs `0.910 ms` `Wuffs` `1.001x` and **2.43x** faster than `libpng` `2.21 ms`), **3/3 sweep** on lossless WebP (`VP8L`) decode (**1.11x-1.25x** faster than `libwebp 1.6.0`: `photo1080_ll` `33.39` vs `41.80 ms`, `sticker1024_ll` `20.70` vs `23.01 ms`, `ui840_ll` `2.58` vs `3.18 ms`), **1/1 `#1`** on lossy `VP8` decode (`photo1080_q75` **`17.77` vs `18.03 ms`**, **1.01x** faster than SIMD `libwebp 1.6.0`, `0`-diff YUV + RGBA parity), **3/3 sweep** on `VP8L` encode over both `libwebp -m 0` (**1.09x-1.29x**, `0.86x-0.99x` file size: `ui_840x630.rgba` `13.29` vs `17.19 ms`, `sticker_1024x1024.rgba` `48.22` vs `52.68 ms`, `photo_1920x1080.rgba` `95.80` vs `104.23 ms`) and `libwebp -m 6` (**1.47x-2.12x**), and **4/4 JPEG sweep** over `libjpeg-turbo 3.1.0` AVX2 (`photo1080_q75` decode **6.49** vs `6.66 ms` **1.03x** and **2.46x** portable-C `15.97 ms`; `photo12mp_prog_q85` decode **111.62** vs `134.65 ms` **1.21x** and **1.69x** portable-C `189.07 ms`; `photo_1920x1080_q75` encode opt **12.31** vs `12.50 ms` **1.01x** and fast **5.921** vs `5.922 ms` **1.00x**; `gray_1920x1080_q75` encode opt **7.36** vs `9.24 ms` **1.25x** and fast **3.28** vs `4.66 ms` **1.42x**).
  - Zero-import decode-only Wasm32 SDK: **189.9 KiB** gz9 (`194,505 B`, shrunk from `486.0 KiB`), backed by **82 public / 169 total** Lean 4 proofs.

---

## 5. Development Methodologies: How Alien Gets Fast and Stays Fast

Architecture sets the performance ceiling; **development methodology determines whether you actually reach it**. Alien's speed is built and protected by five engineering methodologies woven directly into the repository.

### 1. Frontier AI Low-Level Compiler Optimization and Bottleneck Hunting

A decisive force behind Alien's speed is pairing its compact, self-hosted S-expression compiler architecture with frontier AI models that excel at low-level compiler optimization and systems bottleneck hunting:

- **End-to-end diagnosis across IR, machine code, and hardware counters:** Optimization agents read raw AIR-H/AIR-L/MIR dumps, emitted x86-64/AArch64/Wasm32 disassembly, `ptxas`/SASS register and spill reports, and `perf` / [`alien-flamegraph.aln`](../tools/scripts/alien-flamegraph.aln) profiles directly to pinpoint exact instruction-count, allocation, cache-miss, branch, and register-spill bottlenecks.
- **General-purpose compiler and runtime fixes over narrow benchmark hacks:** When profiling exposes a slowdown, agents fix the underlying compiler pass or runtime mechanism so entire classes of workloads accelerate together:
  - AIR-L GVN over `vtag`/`h.refine` facts and `fit61` `cmp`-only `shl3` strength reduction.
  - Zero-duplication GC demand-init and `-O2` dynamic GC-slot counting (`xa-gcd-run`).
  - Wasm32 structured-CFG lowering, `--wasm-compact` diet, and 8B/cell static-quote DAGs.
  - Dual-width 256-bit AVX2 -> 2x128-bit NEON and Wasm32 SIMD128 legalization.
  - Pure zero-GC stdlib codec modernization eliminating hot `rt_tail_guard` frames and boxing.
- **Compounding velocity:** Hundreds of verified compiler, runtime, PTX kernel, and stdlib optimization merges land continuously while keeping `-O1` compile speed flat, shrinking native and Wasm32 binary footprints, and preserving exact `-O1 == -O2 == GC64K` parity.

### 2. Persistent Parallel Performance and Hardening Swarms

Performance in Alien is not a one-time pre-release polish phase; it is an **ongoing, always-on swarm workflow**:

- **Continuous per-workstream optimization loops:** Dedicated long-running workstreams continuously optimize the core compiler/runtime/stdlib, ML/RecSys GPU PTX kernels, and every vertical pillar (AlienOS, AlienBrowser, AlienTouch, AlienGames, AlienDB/Mobile, AlienAudio, Cryptography, Mobile Media) alongside a continuous adversarial bug-hunting swarm and automated benchmark/docs synchronization.
- **Isolated parallel execution:** Workers run in disjoint git worktrees with explicit file ownership, push verified topic branches before merging, and coordinate cross-cutting interface changes directly so parallel progress never clobbers in-flight work.
- **Automated perf-to-scorecard feedback:** Every landed win triggers matched quiet-window re-benchmarking (`bench/**/results*.json`) and mechanical regeneration of responsive Light/Dark SVGs and Markdown scorecards (`make update-bench-docs`), keeping live ground truth visible across the entire swarm.

### 3. The "Benchmark #1 or Hit a Proven Physical Ceiling" Discipline

Alien treats performance ambition as an explicit engineering contract ([`AGENTS.md`](../AGENTS.md)):

- **Head-to-head against the fastest production baselines:** Every pillar benchmarks directly against `C/C++ -O3`, `Rust`, `Go`, `PyTorch 2.x/torch.compile/vLLM/SGLang`, `DuckDB`, `SQLite3`, `PostgreSQL`, `OpenSSL 3.5.9`, `JUCE 8.0.6`, `WebRTC 1.3`, `SwiftUI`, `Android SDK`, and `Apple WebKit` with **mandatory bit-exact or strict numerical parity checks**.
- **Every trailing cell is an optimization trigger:** No gap is excused as "fast enough for a managed language." Trailing cells trigger profiling, root-cause fixes, and Before-vs-After verification until Alien either takes `#1` or documents a concrete physical, OS, or architectural ceiling.
- **Zero gaming of baselines:** Weakening rival flags, skipping parity checks, dropping losing cases, or publishing noisy loaded-host runs is prohibited; every remaining rival lead is disclosed transparently.

### 4. Verification-Backed Velocity and Built-In Performance Tooling

Low-level compiler and kernel tuning normally stalls when subtle miscompilations or GC-rooting bugs appear. Alien keeps optimization velocity high with fast, deterministic, zero-dependency verification and profiling built directly into the repo:

- **Exact Stage-2 == Stage-3 fixed-point bootstrapping** on every compiler edit.
- **3-way differential parity (`-O1 == -O2 == GC64K`) and [`xa_fuzz.aln`](../tools/xa_fuzz.aln)** randomized allocation-heavy fuzzing.
- **Native profiling and low-level auditors:**
  - [`alien-flamegraph.aln`](../tools/scripts/alien-flamegraph.aln) for hotspot profiling.
  - [`xa_ir_verify.aln`](../tools/xa_ir_verify.aln) (`--verify-ir`) for post-RA MIR and GC-rooting soundness.
  - [`audit-all-ptx-sass.aln`](../tools/scripts/audit-all-ptx-sass.aln) enforcing `0 B` PTX register spills and [`verify-ptx-repro.aln`](../tools/scripts/verify-ptx-repro.aln).
  - `--ct-check` and `--ct-leaf` ELF constant-time cryptographic auditors.
  - `make test-sanitizers` (ASan/UBSan/TSan/Valgrind on C11 host adapters) and [`check-test-hygiene.aln`](../tools/scripts/check-test-hygiene.aln) (forbidding orphan tests and unwired Lean proofs).
- **Regression ratchets:** File/function modularity caps ([`size_ratchet.sexp`](../tools/size_ratchet.sexp)), Wasm32/mobile binary-size ratchets, macro-expansion caching (ensuring compile benchmarks never reward source bloat), and automated `--check` gates on benchmark SVGs, showcase GIFs, and documentation links ([`sync-doc-links.aln`](../tools/scripts/sync-doc-links.aln)).

### 5. Design-Doc-First Governance and Independent Cross-Model Adversarial Review

- **Multi-way adversarial design review before coding ([`DESIGN-REVIEW.md`](DESIGN-REVIEW.md)):** Every new subsystem or major redesign starts with a design doc iterated across multiple independent frontier model families until architecture, safety invariants, proof plans, and fair benchmark methodology converge.
- **Mandatory independent read-only adversarial code review ([`AGENTS.md`](../AGENTS.md)):** Every authored change and every merge to `main` is red-teamed by an independent read-only reviewer hunting for register clobbers, ABI/stack misalignment, GC rooting or write-barrier bugs, overflow/bounds edge cases, FBIP aliasing hazards, proof gaps, and unfair benchmark setups. Every valid CRITICAL, HIGH, and MEDIUM finding must be fixed and regression-tested before landing.

---

## 6. Honest Ceilings and Where Rivals Still Lead

A rigorous performance survey distinguishes deliberate safety/determinism or vendor-library ceilings from active optimization gaps currently being worked on (**WIP**):

- **Are We Fast Yet (11 kernels, [`bench/awfy/results.json`](../bench/awfy/results.json)):** **#1 overall 11-kernel geomean across all 6 runtimes**, beating C++ `clang++ 23.1.3 -O3` (**1.48x**, `1.476x`, **10/11** with every win `>= 1.08x`), Rust `rustc 1.99.1 -O` (**1.73x**, `1.732x`, **11/11** sweep with every margin `>= 1.11x`), Go (**2.22x**, `2.216x`, **11/11** sweep), Node V8 (**3.07x**), and Bun JSC (**3.54x**), winning **10/11** outright `#1` across all 6 runtimes (`Storage` `41.85 ms` = `4.76x` C++ / `8.59x` Rust, `Mandelbrot` `14.12 ms` = `3.34x` C++ / `3.36x` Rust, `NBody` `11.99 ms` = `1.64x` C++ / `1.11x` Rust, `Permute` `12.59 ms` = `1.34x` C++ / `1.34x` Rust, `Queens` `5.91 ms` = `1.27x` C++ / `1.12x` Rust, `Towers` `10.85 ms` = `1.17x` C++, `List` `19.38 ms` = `1.13x` C++ / `1.76x` Rust, `Sieve` `18.43 ms` = `1.12x` C++, `Bounce` `12.37 ms` = `1.12x` C++ / `1.14x` Rust, and `DeltaBlue` `7.19 ms` = `1.08x` C++ / `1.37x` Rust). The lone non-`#1` row vs unchecked C++ is `Richards` (`4.11 ms`, `1.22x` Rust, `1.04x` Go `4.27 ms`, `0.91x` unchecked C++ `3.75 ms`), at its disassembly- and `perf stat`-verified language-design safety floor: Alien retires `-7.64M` fewer branches (`100.87M` vs `108.51M`) and `-160K` fewer branch-misses (`603K` vs `763K`) than unchecked C++, while the remaining `+40.77M` instruction / `+7.68M` cycle delta consists strictly of mandatory dynamic bounds checks (`jae` OOB traps) on heap-loaded indirect packet/TCB indices plus signed 32-bit overflow guards (`cmp $0x7fffffff` / `je`).
- **Irregular pointer-chasing and data-dependent indirect indices:**
  - **Core & Unicode codecs (`bench/xlang`, 11 interleaved pinned reps, system `cc` GCC 11.5.0):** **14/14 (100%) #1 clean sweep** across all 8 core codecs (`json` **112.16 ms** = **1.70x** vs Node / **1.82x** vs C, `regex` **3.07 ms** = **3.09x** vs Go, `sha256` **3.43 ms** = **1.20x** vs Go, `hmac` **3.42 ms** = **1.23x** vs Go, `base64` **5.57 ms** = **1.20x** vs C, `deflate` **37.05 ms** = **1.97x** vs Go, `csv` **2.83 ms** = **1.01x** vs C, `url` **7.06 ms** = **1.39x** vs C) and **6/6 (100%) #1** across Unicode vs C `libicu` (`nfc` **1.93x**, `nfc-from-nfd` **1.68x**, `nfd` **1.50x**, `casefold` **1.46x**, `upper` **1.75x**, `graphemes` **6.81x**).
  - **Certified CDCL SAT (`bench/sat`) & `bench/u64`:** Identical-search 41-instance CDCL SAT (`a1ef5781cc`, `#846`) leads all 6 languages at **98.70 ms** and `1.3 MiB` RSS (**1.02x** faster than C `-O3` `101.02 ms` at `6.33` vs `6.18 Mprops/s`, **1.16x** faster than Rust `-O3` `114.12 ms`, **1.42x** faster than Go `139.89 ms`), and on AMD EPYC Genoa `bench/u64` (GCC 15.2.1 / Clang 23.1.3 `-O3 -march=x86-64-v3`, 11 unimodal interleaved trials) Alien beats GCC 6/6 and wins 5/6 outright `#1` + a `0.4%` dead heat: `xxh64` **4.70 ms** (**1.27x** GCC `5.99` / **1.29x** Clang `6.04` via EVEX `vpmullq`/`vprolq`; note Clang `-march=native` AVX-512 runs ~`4.43 ms`), `sm64` **51.52** vs `65.57` / `57.94 ms`, `twang` **486.44** vs `593.44` / `555.45 ms`, `mul128` **69.16** vs `83.02` / `72.06 ms`, `pair` **2.27** vs `3.45` / `2.48 ms`, and `murmur` **11.77** vs `11.80` GCC / `11.73 ms` Clang.
  - **WIP (optimization in progress): SciComp & stdlib domain suites (`bench/*/results.json`):** Across all **149** checked-in non-pillar SciComp and stdlib benchmark suites (GCC verified across checked-in runners, with live C sanitizers in runners that link a sanitizer arm; note 16 checked-in suites including `ann`, `search`, `textfmt`, `raytrace`, `spatial`, `spice`, `rope_crdt`, `jsonschema`, `linalg_fft`, and `regcsv` currently record GCC 11.5.0 and/or skipped C sanitizers, and `wavelet` recorded `[SKIP]` on its latest run), **138/149 (92.6%)** hold `#1` on at least one matched-core, matched-algorithm workload (**140/149 (94.0%)** including disclosed multi-core wins `audio` 16c and `tsdb/query` 8c, and **143/149 (96.0%)** across all workloads including disclosed algorithmic wins), and **106** suites have closed every row cleanly on matched algorithms in their checked-in JSONs (including 6 newly verified pinned-CPU GCC 15.2.1 + Clang 21.1.0 C ASan+UBSan+LSan clean sweeps on `turbo_cycle` 3/3 `#1` [`turbofan` `1.97` vs `4.27 ms` C = `2.17x`, `axial_stack` `1.51` vs `1.70 ms` Rust = `1.13x`, `nozzle_map` `18.15` vs `40.54 ms` C = `2.23x`], `orbital` 4/4 `#1` [`kepler` `37.97` vs `48.00 ms` Rust = `1.26x`, `lambert` `9.90` vs `12.64 ms` Rust = `1.28x`, `dop853` `58.38` vs `68.46 ms` C = `1.17x`, `yoshida8` `238.60` vs `320.04 ms` C = `1.34x`], `mplan` 3/3 `#1` [`reeds_shepp` `48.98` vs `52.92 ms` Rust = `1.08x`, `informed_rrt_star` `2.49` vs `2.65 ms` Rust = `1.07x`, `min_snap_3d` `34.15` vs `44.42 us` C = `1.30x`], `ocean_wave` 3/3 `#1` [`rays` `11.20` vs `12.85 ms` C = `1.15x`, `seas` `115.29` vs `153.08 ms` Rust = `1.33x`, `pile` `1.24` vs `2.53 ms` Rust = `2.03x`], `semi_tcad` 3/3 `#1` [`w0` `3.96` vs `5.18 ms` Rust = `1.31x`, `w1` `114.61` vs `169.22 ms` C = `1.48x`, `w2` `149.21` vs `181.68 ms` C = `1.22x`], and `pelec_motor` 3/3 `#1` [`w0` `94.96` vs `123.35 ms` Rust = `1.30x`, `w1` `3.05` vs `3.55 ms` C = `1.17x`, `w2` `56.32` vs `64.60 ms` C = `1.15x`], plus 7 earlier quiet-window GCC 15.2.1 + Clang 21 C ASan+UBSan+LSan clean sweeps on `sig_stats` 3/3 `#1` [`spectral` `5.58` vs `8.55 ms` C = `1.53x`, `ar` `8.88` vs `10.52 ms` Rust / `11.43 ms` C, `ica` `8.08` vs `15.72 ms` NumPy / `50.74 ms` C = `1.95x`/`6.28x`], `survival` 3/3 `#1` [`km_logrank` `34.14` vs `61.76 ms` Rust / `64.65 ms` C = `1.81x`, `cox_efron` `40.75` vs `103.13 ms` C = `2.53x`, `weibull_aft_cindex` `28.11` vs `45.61 ms` C = `1.62x`], `gnss_nav` 3/3 `#1` [`ephemeris` `4.12` vs `6.38 ms` C = `1.55x`, `spp_raim` `40.78` vs `54.07 ms` Go / `56.97 ms` Rust = `1.33x`, `eskf` `7.39` vs `11.43 ms` Rust / `11.47 ms` C = `1.55x`], `sonar_ray` 3/3 `#1` [`1.49` vs `1.86 ms` C = `1.24x`, `0.255` vs `0.314 ms` C = `1.23x`, `2.98` vs `3.85 ms` Rust = `1.29x`], `rf_network` 3/3 `#1` [`0.93` vs `1.68 ms` Rust = `1.80x`, `1.96` vs `2.65 ms` Rust = `1.35x`, `3.38` vs `4.05 ms` C = `1.20x`], `robo` 3/3 `#1` [`w0` `43.11` vs `60.54 ms` C = `1.40x`, `w1` `55.83` vs `92.38 ms` C = `1.65x`, `w2` `0.515` vs `0.633 ms` Rust / `0.776 ms` C = `1.23x`], and `geodesy` 3/3 `#1` [`inverse` `39.41` vs `57.61 ms` Rust / `57.91 ms` C = `1.46x`, `utm` `115.07` vs `199.45 ms` C = `1.73x`, `ecef` `33.35` vs `54.61 ms` Rust / `54.62 ms` C = `1.64x`], alongside previously verified GCC 15.2.1 sweeps such as `geo` 5/5 `#1`, `seis_ray` 3/3 `#1`, `nlp_opt` 3/3 `#1`, `bvp_colloc` 3/3 `#1`, `interp_rbf` 3/3 `#1`, `sdp` 3/3 `#1`, `wire` 4/4 `#1`, `pathfind` 4/4 `#1`, `cas_poly` 3/3 `#1`, `sysid` 3/3 `#1`, `raft` 1/1 `#1`, `ot`, `plasma_mhd`, and `raster`, plus older GCC 11.5.0 sweeps such as `ann` 5/5 `#1`, `search` 4/4 `#1`, `textfmt` 4/4 `#1`, `raytrace` 3/3 `#1`, `spatial` 3/3 `#1`, and `rope_crdt` 2/2 `#1`), while **43** suites still carry individual trailing rows, pending GCC 15.2.1 + sanitizer re-verification (`spice` 3/3 `#1` on GCC 11.5.0 without sanitizers, `jsonschema`, `linalg_fft`, `regcsv`), or disclosed application-level / Alien-specific algorithmic differences (**WIP (optimization in progress)** vs fair GCC / Rust / Go / NumPy-OpenBLAS rivals) even where Alien leads major matched workloads (for example `automata` sweeps 4/4 `#1` under GCC 15.2.1 + Clang 21 C ASan+UBSan+LSan [`ac` `10.45` vs `15.73 ms` C = `1.51x`, `fm` `1.18` vs `4.70 ms` C = `3.98x`, `fst` `189.12` vs `1,232.32 ms` C = `6.52x`, `sa` `43.45` vs `82.16 ms` C = `1.89x`], counted here as an application-level comparison with a disclosed C `fst` comparator and no Rust arm; `cheb` leads 2/3 `#1` [`real` `4.70` vs `5.00 ms` C, `bvp` `5.84` vs `10.52 ms` C] with `complex` `8.52` vs `8.32 ms` Rust [`2.4%`, `Active WIP`]; `stoch` leads 3/5 `#1` [`ssa200` `19.20` vs `26.69 ms` Go / `26.82 ms` C = `1.39x`, `oufpt` 1c `94.13` vs `124.40 ms` Rust / `140.32 ms` C = `1.32x`, `sde4d` 8c `21.19` vs `23.88 ms` Rust / `42.29 ms` C = `1.13x`] leaving `sde4d` 1c `91.40` vs `89.59 ms` Rust [`2.0%`, `Active WIP`] and `oufpt` 8c `21.14` vs `17.81 ms` Rust [`Active WIP`]; `physics3d` leads 2/3 `#1` over Rust and 3/3 over C [`chain` `9.90` vs `10.15 ms` Rust / `30.88 ms` C, `grains` `36.44` vs `59.57 ms` Rust / `138.06 ms` C = `1.63x` Rust / `3.79x` C], leaving `pyramid` `33.58` vs `30.00 ms` Rust [`Active WIP`]; `physics2d` beats C `-O3` (`17.39` vs `20.35 ms` C), leaving `lane_500` vs Rust `14.30 ms` [`Active WIP`]; `gopt` leads 2/3 `#1` [`cmaes` `15.49` vs `17.68 ms` Rust, `direct` `2.11` vs `2.64 ms` C], leaving `shade` `19.17` vs `17.46 ms` Rust / `18.21 ms` C [`Active WIP`]; `mat_constit` leads 2/3 `#1` [`w0` Ogden `1.97` vs `3.23 ms` C = `1.64x`, `w2` Prony `7.69` vs `9.29 ms` C = `1.21x`], leaving `w1` J2 `2.42` vs `2.17 ms` C / `2.37 ms` Rust [`Active WIP`]; `cryst_xrd` leads `w0` Powder XRD `9.32` vs `212.61 ms` Go / `256.59 ms` C [disclosed windowed recurrence] and `w2` bands/Debye `3.95` vs `7.72 ms` Rust = `1.96x`, leaving `w1` lattice `1.45` vs `1.19 ms` Rust [beats C `1.50 ms`, `Active WIP`]; `comp_lam` leads `w1` Plate `1.51` vs `2.33 ms` Rust / `2.34 ms` C and `w2` Fracture `4.87` vs `5.79 ms` C [disclosed `[6/6]` Padé `<= 3.3 ULP`], while `w0` Laminate (`5.10` vs `2.78 ms` Rust / `3.91 ms` C) is `Active WIP`; `dist_copula` leads `copula_mle` `#1` (`485.64` vs `532.31 ms` Rust / `552.31 ms` C), leaving `evt_mle` (`404.91` vs `319.56 ms` Rust) and `mvn` (`543.84` vs `525.48 ms` Go) as `Active WIP`; `netflow` leads 3/6 matched rows `#1` (`dinic`, `mincost`, `jv`) plus `hk`/`blossom`/`match` via disclosed warm-start/2-hop lookahead heuristics; `netarch` leads 5/6 `#1` leaving `tar` (`25.03` vs `22.90 ms` C); `sparse_direct` leads `eig10k` (`166.5` vs `190.7 ms` C) and `svds2k` (`18.67` vs `22.15 ms` C) `#1` leaving `chol64` (`8.86` vs `6.86 ms` C); `control` beats Rust and Go on `dare` (`6.81` vs `9.12 ms` Rust) and `mpc` (`7.89` vs `8.06 ms` Rust) leaving C `-O3` [`Active WIP`]; `bem_hmatrix` leads 2/3 `#1` (`matvec`, `solve`), leaving `build` (`7.23` vs `5.68 ms` C, `Active WIP`); `slam` leads `graph` `#1` (`43.64` vs `46.70 ms` C), leaving `ukf` (`4.57` vs `4.18 ms` C) and `pf` (`20.94` vs `20.07 ms` Rust, `Active WIP`); `bio` leads `myers` and `fastq_minimizers` `#1` leaving `sw` vs Rust (`Active WIP`); `prob` leads `hmm` `#1` and ties `bn` leaving `hmc1`/`hmc4` (`Active WIP`); `nfilt` leads `pf` `#1` leaving `ukf` and `imm` (`Active WIP`); `heat_transfer` leads `adi` (`4.55` vs `5.88 ms` C) and `rating` (`10.50` vs `20.39 ms` Rust) `#1` with `radiosity` at near-parity (`0.552` vs `0.540 ms` C, `1.02x`, `Active WIP`); `autodiff` (`fit`, `gradient`), `arrow_ipc`, `hash_sketch`, and `parquet` are `Active WIP`; `h2_ws` leads 2/3 codec rows `#1` (`h2frames` `3.58` vs `5.67 ms` Rust / `5.76 ms` C, `ws` `39.37` vs `54.00 ms` C codec with wall `132.43` vs `97.17 ms` C disclosed) with `hpack` cut to `80.31` vs `78.33 ms` Rust / `62.78 ms` C (`Active WIP`); `html5` leads 2/3 `#1` (`query` `77.38` vs `98.09 ms` C = `1.27x` [elevated host variance `med/min 1.248`], `sanitize` `8.52` vs `13.44 ms` C = `1.58x`), leaving `parse` `6.42` vs `5.87 ms` C (`Active WIP`); `peg` (`2/2` via memo-free FastPlan VM), `power_grid` (`3/3`, `DC` matched + `AC`/`Fault` sparse AMD-LU), `specfn`, `milp`, `mvg`, `quad_nd`, `rheo_poly`, `wavelet` (`3/5` matched + `cwt_morlet` 1c disclosed, leaving `cwt_morlet_8c`), and `bzip2_xz` (`4/4` over CLI) carry disclosed algorithmic differences or pending refreshes; and `jsonschema`, `linalg_fft`, and `regcsv` await quiet-window GCC 15.2.1 + sanitizer refresh) and are actively tracked by the SciComp and performance workstreams.
  - **Freestanding embedded & 1-page Wasm32 benchmarks ([`bench/embedded/results.json`](../bench/embedded/results.json), `c58d8a1140`):** Sweeps **8/8 (100%) `#1`** across both freestanding native x86-64 (`dsp_ring_fold` `112.2` vs `120.8`/`121.1 ms`, `interlock_step` `56.3` vs `77.7`/`76.6 ms`, `crc8_pack_verify` `194.3` vs `218.6`/`207.6 ms`, `power_duty_admit` `35.2` vs Clang `37.6` / Rust `43.7 ms`, `944-2,782 B` `.text`, `0` undefined symbols) and 1-page (`64 KiB` RAM) Wasm32 V8 (`wasm_dsp` `22.5` vs `29.6 ms`, `wasm_crc8` `27.4` vs `32.9 ms`, `wasm_interlock` `28.2` vs `28.5 ms`, `wasm_power` `14.2` vs `14.4 ms`, with `power_budget.wasm` `2,239 B` raw smaller than Clang `-O3` `2,364 B`).
- **Scalar bit-level codecs and hand-tuned assembly libraries:**
  - **Verified zero-init memory-safety floor (`bench/media/results.json`):** In `bench/media/results.json` (`publishable: false` exploratory snapshot, CV >= 3% in 18/23 rows), Alien sweeps **22/23** strict `#1` across every matched C/assembly rival (4/4 PNG encode, 3/3 `VP8L` decode, 3/3 `VP8L` encode over both `libwebp -m 0` and `-m 6`, 1/1 lossy `VP8` decode `17.77` vs `18.03 ms` `libwebp`, 4/4 JPEG decode/encode vs `libjpeg-turbo` AVX2, and 7/8 PNG decode over both `Wuffs` and `libpng`, 8/8 over `libpng`). The lone non-#1 row (`ui840_pal8`, `0.911` vs `0.910 ms` `Wuffs`, `1.001x` / `+1.3 us`, beating `libpng` `2.21 ms` by `2.43x`) already runs in fewer user CPU cycles than `Wuffs` (`524.9M` vs `526.9M` over 200 reps) while paying `58 us` (`6.2%`, `perf record` verified) in `rt_w1x_fill64` to safely zero-initialize each freshly allocated `1.59 MiB` output `u8-vec` (`Wuffs` writes into a caller-reused unzeroed buffer; `1080p` camera `libyuv` rows in `results.json` are reference-only without matched Alien comparator rows).
- **Extreme register pressure and strict IEEE-754 determinism:**
  - On 64-voice `W3_synth64` (Apple M4 Pro), direct AArch64 NEON (`16.63 us`) beats bare `<arm_neon.h>` C++ SIMD (`17.81 us`) and JUCE (`17.38 us`) and trails only `-ffast-math` C++ (`14.50 us`), where Alien strictly compiles with `-fno-fast-math` 0-ULP semantics and inline NaN/denormal guards.
  - **WIP (optimization in progress):** On Apple M4 Pro `W6_comp_lim`, direct AArch64 NEON (`3.44 us`, timing the full public `_process` ABI) trails strict `-fno-fast-math` bit-exact scalar C++ (`3.22 us`, `1.07x`), whereas Alien freestanding C11 (`3.20 us`) matches it; on `W2_svf16`, direct NEON (`0.89 us`) trails bit-exact `cpp_simd` (`0.86 us`, `1.04x`).
- **Raw unsandboxed OS threads, tiny dynamic libc binaries, and subsystem gaps:**
  - **HTTP/1.1, shared 16-CPU mask:** ACR leads keep-alive throughput at **494.6k req/s** (**1.18x** C `epoll`, **1.36x** Rust `std`).
  - **Varied HTTP/1.1:** ACR leads throughput at **451.1k req/s** (**1.17x** C `epoll`, **1.22x** Rust `std`).
  - **Active WIP (HTTPS memory):** Go leads peak server RSS at **16,044 KiB** vs ACR's **24,136 KiB**.
  - **Active WIP (`density_matched_4`, 4-vCPU):** Go leads matched handoff at **209.5 µs** (`GOGC=off`) vs ACR hot **253.1 µs**. See [the separate density results](../bench/alien_os/density/acr_go_results.json).
  - **4-vCPU `density_1000`:** ACR default leads at **200.6 µs** vs Go **234.8 µs** (**1.17x**).
  - **Compact ACR launch:** **0.756–1.200 ms** vs Go **1.442–1.628 ms** across all four density workloads.
  - **Compact ACR launch memory:** **1.84x–3.37x** less PSS than Go across those workloads.
  - **CRC-verified static AOT binary floor (architectural ceiling):** SQLite3's dynamically linked zero-CRC `sqlite3_open_v2` opens a 100k-row file in `0.38-0.38 ms` warm / `1.07-1.10 ms` evicted at `3.6 MiB` VmHWM, whereas AlienDB Mobile's `ADMS v2` block-CRC lazy reopen takes `0.58 ms` warm / `4.22 ms` evicted at `5.41 MiB` VmHWM (`676 KiB` anon RSS at open, with `~4.8 MiB` static AOT `.text` + libc/libm/libz plus upfront manifest/footer CRC32C verification; on cold `open+q1+q100` Alien beats SQLite3 `mmap=0` by **2.99x**, `7.29` vs `21.77 ms`). On `ADMH v1` vector reopen (`bench/db_mobile/results_r2_vector.json`), certified SIMD mode (`ext-bytes-f32-dot-batch`, `0.161 ms` p50 / `0.230 ms` p99, `2.14 ms` warm open) clears both `<= 0.40 ms` / `<= 0.55 ms` targets by >2.3x at **39.3x** lower anon RAM than `admv_heap` (`2.1` vs `82.9 MiB`), with the remaining `~20 us` gap vs in-process `admv_heap` (`0.141 ms`) coming from the C-host pthread RPC boundary (uncertified strict serial `f64` mode stays at `0.814 ms` p50 by design).
  - **Resolved:** AlienOS HW-HAL now meets **13/13** Section 10 targets in `bench/alien_os/alienhal_results.json`, including **4/4 `#1` Typed Alien-S S2 leaves** vs fair C11 `-O3` (`timepage_seqlock_ns` **1.41 vs 1.70 ns** symmetrically inlined, `nvme_4k_qd1_ns` **38.58 vs 46.96 ns**, `fdt_64k_us` **11.81 vs 12.79 us**, `acpi_walk_us` **0.30 vs 0.39 us**), native `-O2` `root14_ns` (**2.30 vs 2.43 ns** C11, varying timestamp range evaluated every iteration; `root5_ns`/`root24_ns` report `0.09 ns` under `-O2` loop folding while C11 disables inlining via `noipa` at `11.20`/`2.38 ns`, different call contracts), and bare-metal freestanding `T0` ELF64 footprints on both `x86-64-none` (`8,015 B` `.text`, `504 B` data, `136 B` stack) and `aarch64-none` (`9,772 B` `.text`, `512 B` data, `256 B` stack). (AlienFS meets **3/3 hosted Wasm32 gz9 footprint targets** in `bench/alien_os/alienfs_results.json`: `T0 +11.8 KiB <= 12 KiB`, `T1 +127.2 KiB <= 128 KiB`, `T1-Enc +157.9 KiB <= 384 KiB`, alongside `302 B` / `244 B` Layer-1 4-root leaf ELFs in `make test-alienfs-footprint`, **5/5 S2 leaves `<= 1.00x` vs GCC `-O3`** with **40** Lean 4.36.0 proofs in `AlienFsS2Proofs.lean`, **10/10 Native & 10/10 Wasm32** latency targets, and **4/6** `speedup_vs_sqlite3` wins while trailing only cross-durability unhashed `:memory:` insert `1.93` vs `4.45 us` and volatile WAL read-mark `1.01` vs durable AOSB snapshot `2.74 us`.)
  - **V8 linear-memory bandwidth & call-contract boundaries on AlienOS Desktop (`bench/alien_os/desktop_results.json`):** All native compositor and strip-verification benchmarks beat C11 `-O3` (`comp10_us` **10.65** vs `11.37 us`, `comp100_us` **160.06** vs `164.55 us`, `strip_us` **4.06** vs `4.11 us` via 32B-aligned `u8-vec` payloads, zero-peel AVX2 `vpxor+vptest`, `and-shl3` + `cmp-select` fusion, and branchless `draw-row-ow-str!__pwf`), and `alien_os_desktop.wasm` is **361.7 KiB** gz9 (`370,392 B`); in Wasm32 `comp100_us`, V8 `TypedArray.fill/set` (`159.03 us` p50 / `200.43 us` p99) and Wasm32 `memory.fill/copy` (`168.05 us` p50 / `171.70 us` p99) sit at the V8 linear-memory bandwidth boundary. (AlienOS Wireless **22/22 #1** and Verified Boot & Packages **5/5 matched-contract #1** are closed; inlined `bpk` `roots_5` runs **3.99 ns** after 1-const-diamond `br -> l.select` if-conversion vs `noinline,noipa` C `14.13 ns` / inlined constant-folded C `0.76 ns`.)
  - **Resolved (wireless cryptography):** In `bench/alien_os/aliennet_wl_crypto_results.json` (`lib/crypto_wl.aln` + `lib/crypto_wl_ecc.aln`, **48/48** `--ct-check-all` PASS on `lib/crypto_wl.aln` [24 per target across x86-64 and AArch64], **6/6** OpenSSL 3.5.9 checksums matched), hardware-accelerated CT `AES-128-CMAC` (**4.14x**, `0.22` vs `0.91 us`), `AES-128-CCM*` (**1.21x**, `1.31` vs `1.59 us`), `AES-256-KW` (**3.21x**, `3.10` vs `9.95 us`), `HMAC-SHA-384` (**1.40x**, `1.38` vs `1.93 us`), `P-256 ECDH` (**1.20x**, `65.99` vs `79.24 us`), and `P-384 ECDH` (**1.86x**, `256.41` vs `477.04 us`) all beat OpenSSL `3.5.9` (`SAE-H2E G19 PT` **44.16 us**, `SAE-H2E G20 PT` **152.02 us**).
  - **Static zero-libc floor (architectural ceiling):** Dynamically linked C (`68.9 KB`) remains smaller than static zero-libc `mini_alien` (`325.1 KB`).
- **Closed-source GPU libraries and separate-compilation boundaries:**
  - **Active WIP (Blackwell `sm_103`, [`results_msl_4xgb300_blackwell_oss.json`](../bench/ml/results_msl_4xgb300_blackwell_oss.json)):**
    - **1.28x** (`1.2813x`) raw and fast-NCCL-normalized geomean (`32/38` scored median wins, `30/38` separated wins, **0** step-time/throughput or default-VRAM Active WIP across scored serving `15/15`, collective `4/4`, default training `4/4` (`3/4` separated + `128K` overlapping), and unscored 2-CTA `E4M3 FP8` FA4 `1,854 TF` / `1.170x`).
    - Default-retain CP4 VRAM now beats PyTorch on all `4/4` training cells (`116.0/69.3/85.5/64.9` vs `175.4/69.9/88.8/66.6 GiB`) via compact zero-GEMM retention, lifetime-disjoint scratch aliasing, and budgeted `a1` layer consensus; explicit `ALIEN_ML_CP_AC=1` lowers VRAM further (`110.8/62.3/68.0/47.4 GiB`).
    - Microkernel tuning Active WIP: **3** separated PyTorch leads (`BF16` `4096^3` `0.998x` / `0.15 us`, `FP8` `8192^3` `0.989x` / `3.1 us`, `BF16` FA4 `S=2048` `0.996x` / `0.5 us`) plus `3` overlapping median deficits (`FP8 4096^3` `0.994x`, `FP8 8192x28672` `0.993x`, `BF16` FA4 `S=32768` `0.991x`).
    - FA4 diagnostic Active WIP (same-run log, outside committed JSON): ZigZag bwd estimates trail cuDNN by `+7.36 ms` (`243.99` vs `236.64 ms`) at `64K` and `+19.77 ms` (`475.19` vs `455.42 ms`) at `128K` (CP4 training wins); deficits on `2048` bwd, `8192 c=0`, `16384` fwd/`c=0` bwd, `32768` fwd.
  - **Active WIP (Hopper `sm_90a` & 4xA100 live serving):**
    - Hopper `sm_90a` trailing cells in `bench/ml/results_msl_2xh100_sm90a_oss.json` (`0.898x-0.967x` FA3/grouped-GEMM/RMSNorm) remain open optimization targets.
    - 4xA100 `http_c32_saturated` ITL p99 (`107.66` vs SGLang `77.79 ms` `0.72x` on 70B; `109.88` vs `75.35 ms` `0.69x` on 235B) trades higher ITL p99 for `25.5x`/`14.9x` better `req_max_itl_p50` and `63x`/`36x` lower p99.9.
    - A100 standalone pure-Alien Split-K Flash-Decoding (`bench/ml/results_a100_m41_flash_decode.json`) sweeps **11/11 #1** vs PyTorch 2.8 FA2 SDPA CUDA Graph (**1.03x-1.50x** CG / **1.39x-4.46x** Eager, up to `1,470.6 GB/s`).
  - **Vendor & boundary ceilings:** Large `> 512 KB` collectives dispatch to NCCL on both stacks (`0.96x-1.06x`), `.xao` separate-compilation boundaries disable whole-program `raw-f64-v2`/`raw-mv` specialization, and preemptive `--acr` loop polls disable writable-versioned in-place SIMD map loops.
- **Hardware and audit milestones still pending:**
  - Physical SPI-NOR, discrete hardware TPM 2.0, Cortex-M33, physical-device mobile ML (`ml_mobile` AMPK) comparisons against `llama.cpp`/MLX, multi-node IB RDMA, and independent external cryptographic/FIPS audits remain open workstreams.
