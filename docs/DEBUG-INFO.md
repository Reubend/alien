# Debug Info (`alien -g`): DWARF Lines, CFI, Parameters & Symbols

`alien -g` (long form `--debug-info`) makes all 10 Alien targets debuggable and profilable with standard tools:
x86-64 Linux, AArch64 Linux (static ELF, `--out-obj` objects and `--link-*` builds), Android ELF64
(`aarch64-linux-android`, `x86-64-linux-android` `--out-obj` objects and `--link-staticlib` archives), Apple Silicon
Mach-O 64 (`aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim` `--out-obj` objects and
`--link-staticlib` archives), Windows x64 PE/COFF (`x86-64-pc-windows-msvc` `--out-obj` objects and `--link-staticlib`
archives), and WebAssembly (`wasm32-web`, `wasm32-wasi`, `wasm32-unknown-unknown` `--out-obj` `.wasm` modules). On
native Linux, Android, Apple Silicon, and Windows x64 targets, `gdb` and `lldb` break on functions and lines, step a
function statement by statement with `next`/`step`, inspect parameters, locals, compound struct/ADT types, and inlined
frames, and unwind through Alien frames; `addr2line` maps addresses to functions and source lines; and
`perf report --sort srcline` attributes hot-loop samples to exact source lines. On WebAssembly targets, `-g` appends
DWARF 4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`) with 32-bit `Code`-section-relative
instruction-boundary PCs, formal parameters and locals via `DW_OP_WASM_location`, inlined subroutines, and compound
struct/ADT type DIEs, consumed by `llvm-dwarfdump` and WebAssembly DWARF debuggers (browser DevTools, `wasmtime`, `lldb`).
Without `-g` nothing changes: the compiler output is byte-identical to a build that never heard of `-g`, and a `-g`
build loads exactly the bytes of the plain build.

```sh
build/alien --file prog.aln --bin prog -g
gdb -batch -ex 'break sum-steps' -ex run -ex 'info args' -ex next -ex next ./prog
addr2line -f -e prog 0x429dfb
perf record ./prog && perf report --sort srcline
build/alien --file prog.aln --bin prog-a64 -g --target aarch64-linux
build/alien --file prog.aln --out-obj prog-mac.o -g --target aarch64-apple-darwin
build/alien --file prog.aln --out-obj prog-win64.obj -g --target x86_64-pc-windows-msvc
build/alien --file prog.aln --out-obj prog.wasm -g --target wasm32-web
```

## Table of Contents

1. [What `-g` Adds](#1-what--g-adds)
2. [Statement-Level Lines](#2-statement-level-lines)
3. [Design: Post-Layout Debug Info](#3-design-post-layout-debug-info)
4. [CFI Model for Alien Frames](#4-cfi-model-for-alien-frames)
5. [Formal Parameters](#5-formal-parameters)
6. [Relocatable Objects (`--out-obj -g`, `--link-* -g`)](#6-relocatable-objects---out-obj--g---link---g)
7. [Paths & Reproducible Builds (`--debug-prefix-map`)](#7-paths--reproducible-builds---debug-prefix-map)
8. [Zero Cost Without `-g`](#8-zero-cost-without--g)
9. [Tool Results](#9-tool-results)
10. [Scope, Limits & Next Steps](#10-scope-limits--next-steps)

## 1. What `-g` Adds

The loaded image is left exactly as an ordinary build produces it. Only four ELF header fields change (`e_shoff`,
`e_shentsize`, `e_shnum`, `e_shstrndx`), and non-allocated sections are appended after the last loaded byte:

- **`.text`, `.data`, `.bss`:** Headers over the existing code, data and zero-fill regions (no bytes added; on AArch64 `.data` sits at the data segment's 64 KiB-congruent address).
- **`.debug_info`, `.debug_abbrev`, `.debug_str`:** DWARF 4, two compile units: the program (named after its main source) and `<alien-runtime>`, sharing a deduplicated `.debug_str` table via `DW_FORM_strp`. Each holds one `DW_TAG_subprogram` per function (name, `low_pc`/`high_pc`, and `decl_file`/`decl_line` when known) and covers exactly its functions through `DW_AT_ranges`. Program CUs emit base types (`aln_value`, `i64`, `f64`, `b1`), compound `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for declared `defstruct`/`struct` and `data` ADT types matching Alien's exact heap layout, formal parameters, local variables, lexical blocks, and nested inlined subroutines ([section 5](#5-formal-parameters)).
- **`.debug_line`:** One DWARF 4 line program per compile unit: a row at every function entry (its definition line) and, on x86-64 and AArch64 static ELFs, a row wherever the code moves to another source line inside a function ([section 2](#2-statement-level-lines)); one sequence per contiguous run of functions.
- **`.debug_loc`:** Location lists of the parameters (x86-64 and AArch64 static ELFs).
- **`.debug_ranges`, `.debug_aranges`:** Address ranges of each compile unit.
- **`.debug_frame`:** One CIE and one FDE per function with instruction-exact CFA rules, including callee-saved registers on both x86-64 (`rbx`, `r14`, `r15`) and AArch64 (`x19`..`x28`, `x29`, `x30`) ([section 4](#4-cfi-model-for-alien-frames)).
- **`.symtab`, `.strtab`:** A local `STT_FUNC` symbol with its size for every code label (user functions, lifted lambdas, runtime routines and trampolines).

Names follow the source: `main`, `geo/area` for a function of `(module geo ...)`, `make-point` / `point-x` for
`struct` functions, `circle` / `circle-p` / `circle-r` / `shape-p` for `(data shape (circle (r i64)))`, the compiler's
`__xat_impl_<trait>_<type>_<method>` helper for a trait impl method, `helper.lambda0` for the first lambda lifted out of
`helper` (like the `foo.part.0` suffixes C compilers give generated pieces of a function), `__air_top_init` for the
top-level init code, and the label names for runtime code (`rt_alloc`, `_start`, `xa_init_program`).

Every user function gets the line of its definition: a `def`, `struct`, `data` or impl method `def` it names
directly, the generic function for a trait specialization (`<fn>__xat_<type>`), the owner for a lifted lambda (only a
trailing `.lambda<n>` marks one, so `build.lambdas` and its `build.lambdas.lambda0` are lined at `build.lambdas`, not
at `build`), and the last definition when a name is defined twice (the compiler keeps the later one). A function no
form names (a `def` written by a macro, an impl method on a structured type) takes the line of the form that produced
it: function ids follow the order of the expanded top-level definitions, so it lies between its named neighbors, and
the first top-level form between their definitions that is not itself a declaration (the macro call) is its origin
(with no named successor, the first such form after its named predecessor).
Runtime routines are lined to their definitions in `src/xa_air_rt*.aln` and `src/xa_comp_mod*.aln`
(`(routine "rt_alloc" ...)`, `(label "_start")`, Typed Alien-S `(def rt_... )`) when the compiler runs from a source
checkout (`<checkout>/build/`), and so are the embedded standard library functions a program pulls in (`pvec-push`,
`get-or`, `xa-std-*`, ...): the runtime compile unit lines them at their `(defun` in `src/xa_stdlib_embed.aln`, under
their source names. A dozen routines built by generator helpers, and all runtime code when the sources are
absent, map to the pseudo file `<alien-runtime>` line 1. Every code byte therefore has a line: `perf` gives up on
source lines for a whole binary after a run of addresses without one.

The compile unit language is `DW_LANG_lo_user` (`0x8000`), so consumers treat Alien as an unknown language (gdb
reports `source language minimal`) instead of applying C or assembler rules. Breakpoints work by `file:line` and by
name: `break c-level`, `break a-level.lambda0`, and `break 'geo/area'` (quote names that contain `/`).

## 2. Statement-Level Lines

The shared reader (`xa-std-parse-lisp`, [`src/xa_stdlib.aln`](../src/xa_stdlib.aln)) attaches no positions to the
forms it builds, and macro expansion, module qualification and `struct` expansion rebuild forms, so cons identity is
gone long before code generation. `-g` therefore carries positions by *structure* and by the AIR instructions'
optional `src` field, and only under `-g`:

1. **Position tables** ([`src/xa_dwarf_stmt.aln`](../src/xa_dwarf_stmt.aln)): the `-g` entry reads every program
   source once more with the compiler's own reader and walks the text beside the forms, so each list form gets the
   line of its opening parenthesis (or quote prefix). Dotted pairs are followed whatever the reader folded them
   into (`(a . nil)` reads as `(a)`, `(a . ,x)` as `(a unquote x)`), and a top-level form the walk cannot follow is
   skipped on its own without costing the rest of the file its positions. Forms are grouped by the function they occur
   in, named as the compiler names it (`m/name` inside a module, the `__xat_impl_*` helper inside an `impl`), and
   bucketed by head symbol, length and a short signature of their first arguments. A source position packs
   `file * 2^24 + line`.
2. **AST lowering**: the function's table rides on its definition record. Lowering a list form looks it up
   structurally (the candidate nearest at or after the current line wins; the comparison is iterative, level by level,
   and gives up after 4,096 nodes, so arbitrarily deep expressions compile) and, when it starts another line, moves the
   current position there behind a `dbg-src` continuation frame that restores the enclosing position once the form's
   value or terminator is delivered; branch conditions get the same treatment. Every instruction and terminator
   emitted while a position is current is stamped with it. Forms the expander synthesized (a `->>` thread's steps,
   guards, macro templates) match nothing and keep the enclosing form's line.
3. **AIR to AIR-L**: the inliner (an inlined instruction keeps its own `src`), H-to-L legalization, the AIR-L
   optimizers and the register allocator already carry `src` unchanged. No optimization decision reads it.
4. **x86-64 and AArch64 code**: both instruction lowerings record a checkpoint before each AIR-L instruction (and
   branch-fused or standalone terminator) that has a position; every machine IR instruction pushed after it comes from
   that position. After the function's IR passes (peephole, callee-save remapping, frame trimming, cold-call wrapping,
   shrink wrapping, compact raw frame), each final instruction is found again by identity (content bucket, then `eq`),
   and a zero-size label `xdbg_<fn>_<k>_<pos>` goes before each instruction whose position differs from the one in
   effect.
5. **Keeping the code identical**: on x86-64, labels are barriers to the production peephole (a jump to the next label
   is dropped; dead code after a jump runs to the next label) and to the encoder's tail-call store fusion, so a marker
   label tells `xa-peephole-o2` / `xa-peephole` to take the statement labels out, anchored to the instructions they
   precede, run unchanged, and put them back, and no label is placed directly before a tail-call store. On AArch64,
   `xdbg_*` labels are inserted only after all function IR passes finish and flow straight into the streaming encoder,
   where `(lbl "xdbg_...")` encodes zero bytes and changes no alignment or branch widening. The image stays
   byte-identical on both architectures (checked for every compilable program of the corpus,
   [section 8](#8-zero-cost-without--g)).
6. **Line rows**: `xa-dwarf-elf-from-capture` reads the `xdbg_*` labels from the final label table (they never become
   function boundaries or symbols) and emits a row wherever the line changes inside a function; the function's entry
   row keeps its definition line. Lambdas lifted by the parallel lowering workers of programs with 64 or more
   definitions (labels `_c<k>_xfn_lam_<idx>`) are named and lined like the others (`<owner>.lambda<idx>`).

`gdb next` then steps through `if`, `let`, call and argument lines on both x86-64 and AArch64, and
`perf report --sort srcline` splits a hot function by line ([section 9](#9-tool-results)). Relocatable ELF and Apple
Silicon Mach-O 64 objects carry statement-level lines, parameters, locals, and inlined frames as well; Windows x64
COFF objects carry function-level lines and formal parameters ([section 10](#10-scope-limits--next-steps)).

## 3. Design: Post-Layout Debug Info

`-g` computes everything after layout from the finished image instead of instrumenting code generation:

1. The CLI calls `xa-compile-air-m4b-elf-dbg` (x86-64) or `xa-compile-air-a64-elf-dbg` (AArch64), the twins of the
   `*-full-prof` entries, with the same flag arguments plus a source description: the compilation directory, the
   program sources (the original entry file and its imports, or the manifest's files) and the runtime sources.
2. The entry flags the module (`:dbg`, slot 23 of the compiler module metadata, holding the position tables) and
   compiles exactly as the full-prof entry does. Every M4b x86-64 finisher call site goes through
   `xa-dwarf-finish-elf`, and the AArch64 linker through `xa-dwarf-a64-link`: for a flagged module they return the
   packed image together with the final label table and layout instead of the image alone.
3. `xa-dwarf-elf-from-capture` flattens the image, groups code labels by address into functions (skipping dot
   labels, the `xjta_`/`xjtb_`/`xjtd_` jump-table landing labels and the `xdbg_*` statement labels, which sit inside
   their function), names and lines them, computes CFI by decoding the final code ([section 4](#4-cfi-model-for-alien-frames))
   and parameter/local locations ([section 5](#5-formal-parameters)), and appends the sections.

This keeps the code bytes untouched, so the ordinary output cannot drift, and makes the debug info describe the
bytes that actually run (peephole rewrites, shrink-wrapped prologues, tail calls and runtime templates included).

## 4. CFI Model for Alien Frames

Alien x86-64 code (user functions and the runtime alike: both come out of AIR-L, the shared register allocator and
the x86-64 kit) uses `rbp` frames, but not uniformly at instruction granularity:

- **Entry (before any push):** `rsp+8`, return address at `cfa-8`.
- **Stack-limit check `mov %gs:0x1f8,%r11; cmp %r11,%rsp; jbe rt_sb_stack_err`, then `push %rbp; mov %rsp,%rbp`:** `rsp+16` after the push (`rbp` saved at `cfa-16`), then `rbp+16`.
- **GC slot pushes (`push $n`, callee-saved pushes, `sub $k,%rsp`):** Unchanged while the CFA is `rbp`-based.
- **Epilogue `mov %rbp,%rsp; pop %rbp` or `leave`, then `ret` or a tail `jmp`:** Back to `rsp+8`, `rbp` restored; code after a `ret` or `jmp` resumes with the state of the edges that reach it.
- **Frameless leaves and shrink-wrapped fast paths that compute before building a frame:** `rsp+8` throughout the frameless part.
- **Cold trap blocks at a function end that build a frame and call a non-returning error routine, then `pause; jmp back`:** The jump back is unreachable; its state never overrides the real one.
- **`rt_tail_guard_ret`, `rt_try_catch` (trampoline continuations entered inside an established frame):** `rbp+16` from the first byte.
- **`export-c` / `ffi-callback` wrappers (`alien_*`, `__alien_cb_*`) and `rt_lib_run_init_on_tc`: C callee-saved pushes, `sub $k,%rsp`, `call rt_lib_enter`, then `mov %rsp,%r10; push $0; mov %rsp,%rbp` with `r10` saved in the frame:** `rsp`-based through the prologue, then `rbp+N` (for example `rbp+216`, caller `rbp` at `cfa-24`). Catch handlers entered only through the unwinder take that frame state.
- **Their epilogues `mov -X(%rbp),%r10; mov %r10,%rsp; add $k,%rsp; pop` ... `ret`:** The restored depth is recovered from the stack arithmetic on the way to the `ret` (where it must be 8), so the rule stays exact across every `pop`.
- **`_start`:** Return address undefined: the outermost frame.
- **Stack switches: `rt_unwind_return` (`and $-16,%rsp`), `rt_clone_thread` (child stack), `rt_sb_longjmp`, `rt_sb_catch`:** CFA undefined from the switch on: these frames cannot be unwound through, by design.

[`src/xa_dwarf_cfi.aln`](../src/xa_dwarf_cfi.aln) derives these rules from the code itself: a table-driven x86-64
length decoder classifies each instruction (push, pop, `rsp`/`rbp` arithmetic and moves, `leave`, `ret`, jumps, calls,
traps), then a forward CFA dataflow per function merges branch states and emits DWARF CFA instructions at every
change. States reached only through a call's fallthrough are weak and never override a real edge. Blocks no edge
reaches (catch handlers entered by the unwinder) take the function's frame state, a weak one when all code after the
first call is weak. When `rsp` is reloaded from another register, a bounded walk over the following paths (internal
jumps followed, both arms of a conditional, calls keeping the depth) recovers the depth from the `ret` or tail jump
each path ends in. Over the whole compiler image (17,005 functions, 3.87 M instructions)
the decoder agrees with `objdump` on every instruction boundary and branch target, the analysis takes about 0.6 s,
and the only functions with an undefined region are `_start` and the four stack-switching routines above.
gdb unwinds from inside an `ffi-callback`'s error handler through the C function that called it, the `export-c`
entry and the C host up to its `main`.

### Callee-saved registers (x86-64)

A framed function saves the root registers it uses (`rbx`, `r14`, `r15`; `r12`/`r13` are pinned) as GC-root slots
right after building its frame: `push %rbp; mov %rsp,%rbp; push $n; push %rbx; push %r14; push %r15`, contiguous, with
only conditional branches out of the function (the stack check) before it. A raw (uncounted) frame instead stores
them after its `sub $k,%rsp` (`push %rbp; mov %rsp,%rbp; push $hdr; sub $k,%rsp; mov %rbx,-0x10(%rbp); ...`), including
`r12`/`r13` and, on `tc-r15` targets, an `r15` the function borrows from the thread context. The epilogue reloads them
from those slots before `mov %rbp,%rsp; pop %rbp`, so the saved values are the caller's. The scan of the leading events finds
this prologue, marks the push (or raw store) that completes the set, and the dataflow carries a *saved* bit from it until the
frame is torn down (`mov %rbp,%rsp`, `leave`, `pop %rbp` or any other write to `rbp`), so the bit follows control flow,
not address order. While it is set each register is `DW_CFA_offset` at its slot (for example `rbx` at `cfa-32`,
`r14` at `cfa-40`, `r15` at `cfa-48`), and `DW_CFA_restore` follows the teardown (and any region whose CFA is
unknown). Blocks reached from inside the frame (cold error paths) get the rules again, and so do blocks entered only
by an indirect jump (`case` jump-table arms): their fallback frame state is never taken from an epilogue that has
already restored the registers. The C callee-saved registers saved by `export-c` and `ffi-callback` wrappers (`rbx`, `rbp`, `r12`..`r15` at `cfa-16`,
`cfa-24`, `cfa-32`, `cfa-40`, `cfa-48`, `cfa-56`) are also tracked instruction-by-instruction: each prologue push emits
`DW_CFA_offset`, the saved set is preserved across the wrapper body, `mov %r10,%rsp`, and catch handlers, and each
epilogue pop emits `DW_CFA_restore`, so `gdb` and `lldb` restore exact C caller variables across FFI boundaries.

### AArch64

[`src/xa_dwarf_a64.aln`](../src/xa_dwarf_a64.aln) classifies each 32-bit instruction into the same event kinds the
x86-64 decoder produces, plus the frame-record pair: `stp x29, x30, [sp, #-N]!` (the pair saved at the new top) and
`ldp x29, x30, [sp], #N`; `mov x29, sp`, `mov sp, x29`, `sub`/`add sp, sp, #imm`, any other write to `sp` or `x29`,
`b`, `b.cond`, `cbz`/`cbnz`, `tbz`/`tbnz`, `br`, `bl`/`blr`, `ret` and `brk`/`udf`. The shared dataflow runs unchanged
with an entry state of CFA = `sp` (the return address is in `x30`); a call made while `x30` still holds the return
address marks it lost, and an internal `bl` (a non-tail self-recursive call) feeds its target the AArch64 entry
state. The CIE has code alignment 4, data alignment -8 and return address column 30 (`x30`), with
CFA = `sp` and `x30` unchanged at entry; inside a frame the rules are CFA = `x29+16`, `x29` at `cfa-16` and `x30` at
`cfa-8`, which follows shrink-wrapped prologues that start after a function's fast-path checks:

```
pc=004240cc...004241a4
  DW_CFA_advance_loc: 48 to 0x4240fc
  DW_CFA_def_cfa: WSP +16
  DW_CFA_offset: W29 -16
  DW_CFA_offset: W30 -8
  DW_CFA_advance_loc: 4 to 0x424100
  DW_CFA_def_cfa: W29 +16
  DW_CFA_advance_loc: 120 to 0x424178
  DW_CFA_def_cfa: WSP +0
  DW_CFA_restore: W29
  DW_CFA_restore: W30
```

[`src/xa_dwarf_a64.aln`](../src/xa_dwarf_a64.aln) also scans each framed AArch64 prologue after
`stp x29, x30, [sp, #-N]!` and `mov x29, sp` (verifying that no fast-path instruction before the frame record clobbers
`x19`..`x28` or makes a call) for `stp`/`stur`/`str` saves of callee-saved GPRs (`x19`..`x28`) into `[x29, #off]` or
`[sp, #off]` slots. The shared dataflow carries the saved state from the completing store until frame teardown
(`mov sp, x29` or `ldp x29, x30, [sp], #N`), emitting `DW_CFA_offset` for each saved register (`r19`..`r28`),
`DW_CFA_restore` at teardown, and re-establishing the rules inside cold error blocks. For AArch64 `export-c` and
`ffi-callback` wrappers, the C-ABI trampoline prologue (`sub sp, sp, #N` followed by `stp`/`str` saves of `x29`, `x30`,
`x19`..`x28`, and `d8`..`d15`) and epilogue (`ldp`/`ldr` restores and `add sp, sp, #N`) emit exact `DW_CFA_def_cfa_offset`,
`DW_CFA_offset` / `DW_CFA_restore` (`x19`..`x30`), and `DW_CFA_offset_extended` / `DW_CFA_restore_extended`
(DWARF registers `72`..`79` for `d8`..`d15`).

## 5. Formal Parameters

[`src/xa_dwarf_loc.aln`](../src/xa_dwarf_loc.aln) gives every program function of an x86-64 or AArch64 static ELF its
parameters, named from the compiler's own function table (so arity and names match the code), as
`DW_TAG_formal_parameter` children typed `aln_value` (a signed 64-bit word). On x86-64, parameter k (k < 6) arrives in
the k-th argument register (`rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9`); on AArch64, parameter k (k < 8) arrives in
`x0`..`x7` (DWARF registers `0`..`7`, callee-saved `x19`..`x28` map to `19`..`28`, `fp/x29` to `29`, `lr/x30` to `30`,
and `sp` to `31`). A function with an `f64`/`f32`/SIMD parameter gets none: a `def-` may take it unboxed in an `xmm`
or `v` register and shift the others, so the type table is checked (aliases and refinements included); destructuring
parameters get none either.

Locations are what the final code proves. From the function entry, each argument is followed across all basic blocks
by a monotone forward dataflow over the decoded instructions (register-to-register moves copy a parameter's home,
frame-pointer stores `mov %reg, disp(%rbp)` / `str`/`stur`/`stp` record frame spill slots while the frame pointer is
active, loads `mov disp(%rbp), %reg` / `ldr`/`ldur`/`ldp` reload them, writes end overwritten registers or overlapping
slots, calls end caller-saved registers while preserving callee-saved registers and frame slots, frame teardown clears
frame slots, and any unrecognized instruction clears all homes). At every branch join, loop header, and back-edge,
incoming edges meet by intersection of `(reg-mask, mem-slots)`, so loop-invariant and post-branch parameters keep their
exact register or frame-slot home across loops and joins while clobbered or reassigned parameters end cleanly without
fabricating stale locations. A caller-saved copy ends at the call instruction itself, not after it: a debugger looks a
caller frame up at its return address - 1, inside the call, where those registers already hold the callee's values, so
a surviving callee-saved register or frame slot takes over from there or the parameter shows `<optimized out>`. Each
parameter's `.debug_loc` list covers every proven PC interval across x86-64 ELF, AArch64 ELF, Android ELF64, Apple
Silicon Mach-O 64, and Windows x64 COFF. The location expression shows fixnums untagged (`DW_OP_breg<r> 0` for GPRs, or
`DW_OP_breg6 <off>; deref` / `DW_OP_breg29 <off>; deref` for frame slots, followed by `dup; lit7; and; bra +2; lit3;
shra; stack_value`), so a word whose low three bits are clear prints as `word >> 3` and any other value as the raw
tagged word. Parameters typed as a declared `defstruct`/`struct` or `data` ADT receive a `DW_TAG_pointer_type` pointing
to the corresponding `DW_TAG_structure_type`, with a pointer-untagging location expression (`lit7; not; and; stack_value`)
that strips the 3-bit low heap tag so `gdb` `p *p` dereferences the live heap object directly:

- **Unboxed all-`i64` and all-`f64` structs:** Non-generic structs with 1 to 6 fields where every field is `i64`/`fixnum` (subtag 152) or every field is `f64`/`float` (subtag 120) store raw unboxed fields starting at byte offset 16 (stride 8, `byte_size = 16 + 8 * nf`, after the 8-byte GC header and 8-byte tag symbol).
- **Boxed and mixed structs:** All other structs (mixed field types, generic structs, empty structs, or structs with more than 6 fields) use `vec` layout with 8-byte tagged `aln_value` fields starting at byte offset 24 (`byte_size = 24 + 8 * nf`, after the GC header, length word, and slot-0 tag symbol).
- **ADT `data` types and variants:** Backed by `vec` layout with `_tag` (`aln_value`) at byte offset 16 and `aln_value` payload fields starting at byte offset 24 (`byte_size = 24 + 8 * nf`). On Wasm32, compound struct/ADT DIEs are emitted in the CU while formal parameters stay typed `aln_value` (or `f64`) to match the 64-bit Wasm local width.

gdb stops at a function's first instruction (it does no prologue skipping for an unknown producer), so
`break f` then `info args` or `print x` shows the arguments; outside the proven region gdb says `<optimized out>`
rather than show a stale register.

### Local Variables & Inlined Subroutines

Under `-g`, named lexical bindings (`let`, `let*`, `cond-let`, `cond-let*`, `mv-let`) record their source name,
declaration file/line, and SSA value without altering optimization or register allocation. After register allocation
and frame layout on x86-64 and AArch64 (including Apple Silicon Mach-O 64), each live local resolves to its GPR,
XMM/FPR, or frame-slot (`DW_OP_fbreg` against `DW_AT_frame_base = DW_OP_call_frame_cfa`) home, typed with the
program CU's `aln_value`, `i64`, `f64`, or `b1` base types (unboxing `f64`/`i64` locals via H2L's `f64map` and AIR-L
box/tag recovery). A zero-size `xdbg_vs_*` start label marks the post-definition address after fall-through
instructions. Before emitting a register-homed local, the post-layout pass verifies against the final machine bytes
that the immediately preceding instruction actually writes that register (falling back to the boxed `aln_value`
location when an unboxed candidate was fused or elided, or dropping the range otherwise). The final machine-code walk
then ends each `.debug_loc` range at the first GPR/FPR overwrite (including AArch64 `fmov`/`fneg`/`fabs`/`fsqrt`
writes and excluding only `fcmp`/`fccmp`), overlapping frame-slot store (including AArch64 large-frame stores through
`x16`/`x17`, failing closed on untracked `x16`/`x17` base stores), caller-saved call clobber, frame teardown,
terminator, unknown instruction, or internal/jump-table branch target across the full function symbol (failing closed
when instruction decoding fails), clipped strictly to `[low_pc, high_pc)`. Shadowed inner bindings clip the outer
binding's range and emit `DW_TAG_lexical_block` when disjoint from sibling scopes.

When AIR-H inlining clones a callee into a caller under `-g`, the cloned instructions carry the caller's per-call-site
inline chain transparently through AIR-L, RA, and codegen. Contiguous inlined address spans emit distinct
`DW_TAG_inlined_subroutine` children (including nested inlining and multiple calls to the same callee on one line)
referencing compact abstract `DW_TAG_subprogram` (`DW_AT_inline = DW_INL_inlined`) DIEs with `DW_AT_abstract_origin`,
`DW_AT_low_pc`/`DW_AT_high_pc`, `DW_AT_call_file`, and `DW_AT_call_line`, so `gdb`/`lldb` `bt` unwinds through
inlined frames and `info locals` / `frame variable` prints live local values.

## 6. Relocatable Objects (`--out-obj -g`, `--link-* -g`)

[`src/xa_dwarf_obj.aln`](../src/xa_dwarf_obj.aln) is a post-pass over the finished object that the Alien object
writer produced, dispatching automatically on the magic bytes (`0x7F "ELF"` for x86-64/AArch64 ELF64 or `0xFEEDFACF`
for Apple Silicon ARM64 Mach-O 64), so object code generation is untouched as well:

- **ELF64 relocatable objects (`x86-64-linux`, `aarch64-linux`, `x86-64-linux-android`, `aarch64-linux-android`)**:
  - **Function model from the object itself**: function symbols of `.text` give the boundaries; `xfn_<fid>` labels are
    named through the `xen_<fid>` name strings in `.data`, lifted lambdas through their `xclo_lam_*` closure labels,
    and the source scanner supplies the lines exactly as for static ELF.
  - **Relocations & `.eh_frame`**: the same DWARF sections are emitted with `.text` offsets, plus
    `.rela.debug_info`, `.rela.debug_line`, `.rela.debug_aranges`, `.rela.debug_frame`, and an `SHF_ALLOC` `.eh_frame`
    (`SHT_X86_64_UNWIND` on x86-64, `SHT_PROGBITS` on AArch64, CIE augmentation `"zR"` with `DW_EH_PE_pcrel |
    DW_EH_PE_sdata4` = `0x1b`) with `.rela.eh_frame` (`R_X86_64_PC32` / `R_AARCH64_PREL32` against `.text`) on both
    Linux and Android ELF64 objects. `.debug_*` relocations use `R_X86_64_64` against the `.text` section symbol for
    every address (CU bases, subprogram `low_pc`, line-program `set_address`, aranges tuples, FDE initial locations)
    and `R_X86_64_32` against the debug section symbols for cross-section offsets (the abbreviation table, `stmt_list`,
    `DW_AT_ranges`, the aranges CU offset and each FDE's CIE pointer); AArch64 objects use `R_AARCH64_ABS64` and
    `R_AARCH64_ABS32` and the AArch64 CFI of [section 4](#4-cfi-model-for-alien-frames). Range lists stay relative to
    their CU's relocated base. Relocated fields hold zero and the value lives in the RELA addend, as assemblers write
    it: a linker that adds the field's contents to the addend agrees with one that does not.
  - **Symbols**: an `STT_FILE` symbol naming the program source comes first (a linker otherwise synthesizes one from
    the temporary object's path), section symbols for the five referenced debug sections follow the
    `.text`/`.data`/`.bss` ones, every existing relocation is renumbered to match, and local `xfn_*` function symbols
    are renamed to their source names so profilers that read `.symtab` show `c-level` rather than `xfn_3`.
  - **Symbol sizes**: the object writer ([`xa-obj-elf-size-funcs`](../src/xa_obj_elf.aln#L819)) gives every code
    `STT_FUNC` symbol the backend left unsized (all AArch64 ones, on Linux and Android, with or without `-g`) the
    extent up to the next code symbol or the end of `.text`, the same extent as its `DW_AT_high_pc`, so `nm -S`, `perf`
    and `objdump` see real function sizes; x86-64 symbols already carry exact sizes and `.L*` block labels stay unsized.
- **Apple Silicon Mach-O 64 relocatable objects (`aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim`)**:
  - **Single `LC_SEGMENT_64` layout**: keeps `__TEXT,__text`, `__DATA,__data`, `LC_BUILD_VERSION`, `LC_DYSYMTAB`,
    `MH_SUBSECTIONS_VIA_SYMBOLS`, and all existing `__text`/`__data` bytes and relocations untouched, appending eight
    `S_ATTR_DEBUG` (`0x02000000`) sections inside the single `MH_OBJECT` `LC_SEGMENT_64` (`__DWARF,__debug_abbrev`,
    `__DWARF,__debug_info`, `__DWARF,__debug_line`, `__DWARF,__debug_ranges`, `__DWARF,__debug_aranges`,
    `__DWARF,__debug_frame` with AArch64 callee-saved `x19`..`x28` CFI, `__DWARF,__debug_loc`, and
    `__DWARF,__debug_str`) and placing zerofill `__DATA,__bss` last in `vmaddr` (matching `llvm-mc`, with `__bss`
    symbol `n_value` entries shifted accordingly).
  - **Mach-O ARM64 relocations**: emits descending section-relative `ARM64_RELOC_UNSIGNED` (type `0`, `r_length=3`
    8-byte, `r_extern=0`, `r_pcrel=0`, `r_symbolnum=1` targeting `__TEXT,__text`, matching `llvm-mc`) with
    `__text`-relative addresses in place on `__debug_info` (subprogram and `DW_TAG_inlined_subroutine` `low_pc`),
    `__debug_line`, `__debug_ranges`, `__debug_aranges`, `__debug_frame`, and `__debug_loc`, so `llvm-dwarfdump --verify`,
    `dwarfdump`, `dsymutil`, `lldb`, and GNU `objdump` all map every atom address accurately.
  - **Darwin `LC_SYMTAB` renaming**: renames local `xfn_*` user function symbols in place to `_<source-name>` (leading
    `_` per Darwin ABI) whenever that name does not collide with any existing symbol (skipping collisions with `_main`,
    `export-c` globals, libc undefs, or earlier renames) without altering `nsyms`, `LC_DYSYMTAB` partitions, or any
    exported or relocated symbol index.
- **Windows x64 PE/COFF relocatable objects (`x86-64-pc-windows-msvc`)**:
  - **Discardable DWARF 4 sections**: keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes
    bit-for-bit identical to non-`-g` builds (with zero `xdbg_*` debug labels leaked into the COFF symbol table),
    appending eight `IMAGE_SCN_MEM_DISCARDABLE` DWARF 4 sections (`.debug_abbrev`, `.debug_info`, `.debug_line`,
    `.debug_ranges`, `.debug_aranges`, `.debug_frame`, `.debug_loc`, and `.debug_str`) named via COFF `/offset`
    string-table references.
  - **COFF AMD64 relocations, locals & inlined frames**: emits `IMAGE_REL_AMD64_ADDR64` (type `1`) against `.text` for
    code addresses and `IMAGE_REL_AMD64_SECREL` (type `11`) against target `.debug_*` section symbols for cross-section
    offsets, with in-place addends, statement-level lines, formal parameters, local variables (`.debug_loc`), lexical
    blocks (`DW_TAG_lexical_block`), nested `DW_TAG_inlined_subroutine` DIEs, compound struct/ADT types, and full
    `llvm-dwarfdump --verify` conformance on `--out-obj -g` and `--link-staticlib -g` builds.

On Linux ELF, `--link-exe`, `--link-shared` and `--link-staticlib` compile through the same object, so the host linker
carries the debug info into the final binary; gdb, lldb, addr2line and perf work on it as on a static `-g` build. On
Apple Silicon Mach-O, DWARF debug info lives in the `.o` (or inside a `.a` archive created by `--link-staticlib -g`)
for `clang`/`ld64`/`dsymutil`/`lldb`. On macOS hosts, `--link-exe -g`, `--link-shared -g`, and Darwin `--out-elf -g`
compile the temporary `.o` with `-g`, link the output with `clang`, and run `dsymutil <out> -o <out>.dSYM` before
removing the temporary `.o` (failing closed if `dsymutil` is unavailable or fails). On Linux cross-compilation hosts,
Apple `--link-exe -g` and `--link-shared -g` fail closed with a clear message pointing to `--out-obj <path.o> -g` or
`--link-staticlib <path.a> -g`. Similarly, Windows x64 COFF `--link-exe` and
`--link-shared` reject `-g` with a clear diagnostic instead of silently stripping discardable `.debug_*` sections
(compile with `--out-obj <path.obj> -g` and link with `lld-link /debug:dwarf`, or use `--link-staticlib <path.lib> -g`).
Relocatable ELF (Linux and Android), Apple Silicon Mach-O 64, and Windows x64 COFF objects all carry statement-level
lines, formal parameters, local variables, lexical blocks, compound struct/ADT types, and nested inlined subroutines
([section 10](#10-scope-limits--next-steps)).

## 7. Paths & Reproducible Builds (`--debug-prefix-map`)

Sources are read through their real paths, and the names written into the debug info are:

- **Program compile unit: `DW_AT_comp_dir`:** The compiler's working directory.
- **Program compile unit: `DW_AT_name` and line-table files:** The absolute path of the entry file (not its bundled or macro-expanded temporary copy), its imports, or the manifest's files.
- **Runtime compile unit: files:** `src/xa_air_rt*.aln`, `src/xa_comp_mod*.aln` and `src/xa_stdlib_embed.aln`, relative to the checkout.
- **Runtime compile unit: `DW_AT_comp_dir`:** `.`, or the mapped checkout root when a `--debug-prefix-map` covers it.
- **Object `STT_FILE` symbol:** The program's entry file.

`--debug-prefix-map OLD=NEW` (repeatable, like `-fdebug-prefix-map`) rewrites every written path that is `OLD` or
starts with `OLD/`; the first matching map wins. Because the debug info holds absolute paths, a relative `OLD`
(`build/app`, `.`, `../lib`) is taken relative to the working directory of the build, and `OLD` and the written paths
are compared in lexically normalized form (`.` and `..` segments resolved, no trailing `/`), so
`--debug-prefix-map build/app=.` and `--debug-prefix-map "$PWD/build/app=."` are equivalent. Without a map the
program paths are absolute, as with C compilers, so two checkouts produce different `-g` binaries; with
`--debug-prefix-map "$PWD=."` (or its relative form `.=.`) the same source built in different directories gives
byte-identical binaries, objects and `--link-*` outputs (a regression test checks this). Each value splits at its
first `=`, so `NEW` may contain `=` but `OLD` cannot: when the build directory's path may hold an `=`, write `.=.`,
because `"$PWD=."` would split inside the directory name and match nothing.
Runtime file names never depend on the checkout location: run the debugger from the checkout root, or point it there
(`directory /path/to/alien` in gdb), or map the root to a fixed location (`--debug-prefix-map /path/to/alien=/usr/src/alien`).

The temporary build directory of `--link-*` builds is never written: the debug info names the entry file and the
object's `STT_FILE` symbol replaces the one a linker would derive from the temporary object (an ordinary
`--link-exe` build without `-g` still gets that linker-derived name).

## 8. Zero Cost Without `-g`

Without `-g` the AIR carries no positions, no checkpoint is recorded, no label is inserted and no parameter or CFI
analysis runs; the ordinary path pays a nil check per lowered list form and per emitted AIR instruction, one per
AIR-L instruction in the x86-64 lowering, one per function at the peephole entry, a function call at the ELF
finishers and the AArch64 linker, and one option check after an object is written. The output is byte-identical with
and without the `-g` support compiled in:

- Every source under `examples/`, `bench/` and `tests/regress/` (2,426 files) was compiled by `origin/main`'s
  compiler and by this one at `-O1`, at `-O2` and for `--target aarch64-linux`: all 1,295 programs that compile
  produce identical binaries in all three builds (`cmp`), and the 1,131 intentional compile-error tests fail under
  both.
- For each of those 1,295 programs and builds, the `-g` image equals the plain image in every loaded byte (only the
  four ELF header fields above differ).
- The Stage-2 == Stage-3 fixed point holds, and
  [`tests/dwarf_debuginfo_test.aln`](../tests/dwarf_debuginfo_test.aln) checks image identity at `-O1`, `-O2` and on
  AArch64, and that a `-g` object keeps the plain object's `.text` and `.data` on both targets.

## 9. Tool Results

Sample output (absolute paths shortened). gdb on a two-function loop program (`collatz-steps` called from
`sum-steps`), breaking on a function, showing its arguments and stepping it line by line:

```
Breakpoint 1, sum-steps (i=1, lim=300000, total=0) at prog.aln:9
9	(def sum-steps (i lim total)
(gdb) info args
i = 1
lim = 300000
total = 0
(gdb) next
10	  (if (fx> i lim)
(gdb) next
12	    (sum-steps (fx+ i 1) lim
(gdb) bt 3
#0  collatz-steps () at prog.aln:4
#1  0x0000000000429e3f in sum-steps () at prog.aln:13
#2  0x0000000000429eb9 in main () at prog.aln:16
```

`perf report --sort srcline` on the same program with a larger bound splits `collatz-steps` by line: the halving
step, the tail call and the `3n+1` step take the samples, not the function's `def` line:

```
    37.68%  prog.aln:5
    25.72%  prog.aln:7
    23.29%  prog.aln:6
     6.11%  prog.aln:2
     2.99%  prog.aln:4
```

The FDE of `sum-steps`, with its callee-saved registers:

```
  DW_CFA_def_cfa: RBP +16
  DW_CFA_advance_loc: 7 to 0x429e18
  DW_CFA_offset: RBX -32
  DW_CFA_offset: R14 -40
  DW_CFA_offset: R15 -48
  DW_CFA_advance_loc1: 104 to 0x429e80
  DW_CFA_restore: RBX
  DW_CFA_restore: R14
  DW_CFA_restore: R15
```

AArch64 (`--target aarch64-linux -g`): `llvm-dwarfdump --verify` reports no errors, `addr2line -f -e prog-a64 0x4240cc`
prints `sum-steps` and `prog.aln:9`, and `qemu-aarch64` runs the `-g` binary with the plain binary's output.

The M0 function-level views are unchanged: Sample output (absolute paths shortened). gdb, breaking on a `def` line and unwinding through three distinct
Alien functions (`set backtrace past-main on` shows the frames below `main` too):

```
Breakpoint 1, c-level () at prog.aln:2
2	(def c-level (n)
#0  c-level () at prog.aln:2
#1  0x000000000042a196 in b-level () at prog.aln:7
#2  0x000000000042a196 in b-level () at prog.aln:7
#3  0x000000000042a255 in a-level () at prog.aln:12
#4  0x000000000042a255 in a-level () at prog.aln:12
#5  0x000000000042a2f5 in main () at prog.aln:17
#6  0x000000000042a343 in xa_init_program () at src/xa_comp_mod_obj.aln:12791
#7  0x000000000040037f in _start () at src/xa_comp_mod.aln:10247
```

A breakpoint in the runtime shows the Alien-S source of the routine:

```
Breakpoint 1, rt_alloc () at src/xa_air_rt_core.aln:535
535	    (routine "rt_alloc" ((nbytes i64)) -> (i64)
#1  0x000000000042500c in rt_intern_buf_miss () at src/xa_air_rt_w2_par_lock.aln:279
```

addr2line:

```
$ addr2line -f -e prog 0x42a080 0x42a1b0
fib
prog.aln:1
main
prog.aln:6
```

perf on `bench/mini_alien.aln parse-audit` with `--call-graph=dwarf`: chains are symbolized through Alien frames
(`bm-count-list` recursion -> `bm-audit-scan-top` -> `bm-cmd-parse-audit` -> `_start`), and `perf report --sort
srcline` (default addr2line style) attributes samples to source lines:

```
    22.25%  mini_alien.aln:298
    11.83%  mini_alien.aln:518
     9.30%  mini_alien.aln:174
     8.59%  mini_alien.aln:446
     6.90%  xa_air_rt_w1_data_bytes.aln:516
     5.49%  xa_air_rt_w1_data_hamt_a.aln:1823
```


gdb stopped in the error path of an `ffi-callback` inside a `--lib --link-shared -g` library loaded by a C host:

```
#0  rt_ffi_set_last_err_val () at src/xa_air_rt_pal_ffi.aln:265
#1  __alien_cb_0_cb_body () at <alien-runtime>:1
#2  c_apply (f=0x7ffff7f84c2d <__alien_cb_0_cb_body>, x=0) at cb_host.c:4
#3  run-cb () at cb.aln:4
#4  alien_run_cb () at <alien-runtime>:1
#5  mid (v=0) at cb_host.c:5
#6  main () at cb_host.c:9
```

`readelf --debug-dump=info,line,frames,aranges` decodes every section without warnings, and `llvm-dwarfdump --verify`
reports no errors on static `-g` binaries (x86-64 and AArch64, the compiler itself included), objects of both targets,
`--link-exe` executables and `--link-shared` libraries; the regression test runs both when they are installed.

## 10. Scope, Limits & Next Steps

- **Covered (all 10 targets)**: x86-64 and AArch64 Linux static ELF (`-O1`, `-O2`, `--caps`, `--check-contracts`,
  `--trace`, `--no-shake`, `--profile`, `--run`), x86-64 and AArch64 Linux ELF objects and `--link-*` builds, Android
  ELF64 `--out-obj` objects and `--link-staticlib` archives (`aarch64-linux-android`, `x86-64-linux-android`), Apple
  Silicon Mach-O 64 `--out-obj` objects, `--link-staticlib` archives, and macOS-host `--link-exe` / `--link-shared` /
  Darwin `--out-elf` builds (emitting `<out>.dSYM` via `dsymutil` before temporary `.o` cleanup) (`aarch64-apple-darwin`,
  `aarch64-apple-ios`, `aarch64-apple-ios-sim`), Windows x64 PE/COFF `--out-obj` objects and `--link-staticlib` archives
  (`x86-64-pc-windows-msvc`), WebAssembly (`wasm32-web`, `wasm32-wasi`, `wasm32-unknown-unknown` `--out-obj` `.wasm`
  modules, including `--wasm-compact`, emitting `.debug_abbrev`, `.debug_info`, `.debug_line`, and `.debug_str`
  custom sections for user functions with 32-bit `Code`-section-relative instruction-boundary PCs, statement-level
  lines, formal parameters, PC-scoped shadowed locals (`DW_TAG_lexical_block` + `DW_TAG_variable` via
  `DW_OP_WASM_location`), inlined subroutines, compound struct/ADT types, and zero `Code`-section byte drift; combining
  `-g --wasm-strip` omits the Wasm `name` section while still writing user function names into
  `.debug_str`/`.debug_info`), single files with imports, and manifests.
- **`--acr` green-actor builds** (x86-64 and AArch64 Linux static ELF, with `-O2`, `--acr-coop`, `--acr-rt-qos`,
  `--caps`, `--check-contracts`): the same sections over the unchanged ACR image. The ACR runtime routines are
  lined to their `src/xa_acr_*.aln` sources, and the green-stack entry trampolines (`rt_acr_ctx_trampoline`,
  `rt_acr_a64_ctx_trampoline`) are outermost CFI frames like `_start`, so `bt` inside an actor ends there:
  `worker-sum (lo=1, hi=50, acc=0)`, `worker-loop (parent=..., scale=2)`, `rt_acr_apply_list_entry`,
  `rt_acr_actor_entry`, `rt_acr_ctx_trampoline` ([`tests/acr/t64_acr_dwarf_caps.aln`](../tests/acr/t64_acr_dwarf_caps.aln)).
  `--acr --lib` and Apple / Android ACR objects reject `-g`.
- **Statement-level lines, parameters, locals, compound struct/ADT types, and inlined frames** across all 10 targets
  (x86-64 and AArch64 Linux/Android ELF, Apple Silicon Mach-O 64, Windows x64 COFF, and Wasm32):
  `DW_TAG_formal_parameter`, `DW_TAG_variable`, `DW_TAG_lexical_block`, `DW_TAG_structure_type` + `DW_TAG_member` +
  `DW_TAG_pointer_type`, nested `DW_TAG_inlined_subroutine` with abstract `DW_TAG_subprogram` DIEs, and deduplicated
  `.debug_str` strings across compile units.
- **Callee-saved CFI & `.eh_frame`** for x86-64 root registers (`rbx`, `r14`, `r15`), AArch64 callee-saved GPRs
  (`x19`..`x28`, `x29`, `x30`), and C callee-saved registers in `export-c` and `ffi-callback` wrappers (`rbx`, `rbp`,
  `r12`..`r15` on x86-64; `x19`..`x28`, `x29`, `x30`, `d8`..`d15` on AArch64), emitted in `.debug_frame` and
  `SHF_ALLOC` `.eh_frame` + `.rela.eh_frame` across Linux and Android ELF64 objects ([section 4](#4-cfi-model-for-alien-frames)).
- **`alien-link` and `--xao-cache` / `--auto-xao` with `-g`**:
  - `alien-link` supports `-g` / `--debug-info` and repeatable `--debug-prefix-map OLD=NEW` across all six targets
    with isolated content-addressed cache keys (covering `-g`, exact ordered `--debug-prefix-map` lists, working
    directory, source paths, and compiler flags) and zero `.text`/`__TEXT,__text` byte drift vs non-`-g` builds:
    - **Linux ELF64 (`x86_64-linux`, `aarch64-linux`)**: whole-program content-addressed cached `-g` ELF64 builds
      (including `--acr` and `--acr-coop`) preserving full DWARF sections across all manifest modules;
      `--bss-size >= 180224` updates both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` in sync.
    - **Apple Silicon (`aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim`)**: caches the whole-program
      `-g` Mach-O 64 object with all eight `__DWARF` sections intact; emits an 8-byte aligned BSD `__.SYMDEF SORTED`
      `.a` archive plus a link plan with `"debug": true` on Linux cross-hosts, `.a` outputs, iOS, and iOS-Sim, and on
      macOS hosts links directly inside a private `mkdtemp` staging directory followed by automatic `dsymutil`
      `<out>.dSYM` generation before publishing both outputs (failing closed without disturbing an existing `<out>` if
      `dsymutil` is unavailable or fails).
    - **Windows x64 COFF (`x86_64-pc-windows-msvc`)**: caches the whole-program `-g` COFF `.obj` with all eight
      discardable `.debug_*` sections intact and archives it into a standard COFF `.lib` alongside
      `<out>.win64-link.json` (`"debug": true`, `lld-link /debug:dwarf`).
  - `alien --xao-cache -g` / `--auto-xao -g` routes Linux ELF64 (`x86_64-linux` including `--acr` and `--acr-coop`,
    and `aarch64-linux`), Apple Silicon (`aarch64-apple-darwin`, `aarch64-apple-ios`, `aarch64-apple-ios-sim`), and
    Windows x64 COFF (`x86_64-pc-windows-msvc`) builds through `alien-link` and rejects Android/Wasm32 targets with a
    clear diagnostic.
- **Rejected with a clear message**: Linux cross-host Apple `--link-exe` / `--link-shared` builds (use `--out-obj -g`
  or `--link-staticlib -g`), Windows `--link-exe` / `--link-shared` builds, `--acr` / `--acr-coop` on Apple Silicon,
  Android, or Windows targets (including `alien-link`), `alien --xao-cache` / `--auto-xao` with `-g` on Android or
  Wasm32 targets, and `-g` in any mode that builds nothing (`--render`, `--lean`, `--verify`, `--verify-native`,
  `--emit-air`, `--fmt`, `--expand-macros`, `--jit-aln`, `--compile-daemon`, `--daemon-*`, `--eval-fast`). The `--fast`
  daemon is skipped (a cold compile serves `-g`).
- In a `--link-exe` build whose program defines `main`, both that function and the C entry the link adds are named
  `main` (in `.symtab` and in the debug info), so `break main` stops at both.
