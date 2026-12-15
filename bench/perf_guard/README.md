# Perf & Compile-Time Guard (`make check-perf-guard`)

Performance is a correctness property. The perf guard measures the compiler's own speed and memory, the size of what it builds on every target, the speed and memory of what it builds, and a set of zero-tolerance binary and source invariants, and fails the build when any of them regresses past a fixed budget. Budgets only move down, one ratchet at a time.

## Commands

- **Pre-push check:** `make check-perf-guard-quick`: one repetition of the core x86-64 and Wasm32 set in parallel on pinned cores. It takes about 10 s on a 166-CPU host.
- **Full check (CI):** `make check-perf-guard` runs `--full --heavy`.
  - `--full` adds the AArch64 and `-Os` size matrix, the media decode bundle, the lean browser Wasm32 build, the AlienPic AArch64 AOT object, the domain kernels, the actor workloads, compiler peak RSS and 3 repetitions with medians. It takes about 70 s.
  - `--heavy` adds the Stage-2 self-compile and the Stage-2 == Stage-3 fixed-point invariant. It needs `--full`.
- **Commit watchdog:** runs `--full` on every `main` commit, plus `--heavy` when `src/` changed.
- **Lock in an improvement:** `make check-perf-guard RATCHET=1`, then commit `bench/perf_guard/budgets.json` together with the change that earned it.
- **Extra flags:** for example `make check-perf-guard PERF_GUARD_ARGS="--only richards --json-out /tmp/pg.json"`.
  - `--cpus <list>`: keeps one CPU per physical core; an explicit list is treated as quiet.
  - `--jobs <n>`, `--no-perf`, `--keep-work`.
  - `--require-profile`: exit 2 when any of these hold (the commit watchdog uses it):
    - the host has no budget profile
    - a measured metric other than the once-measured walls has no budget
    - a measurement was skipped
    - perf is unavailable without an explicit `--no-perf`
  - `--self-test`: checks the guard's parsing, verdict, validation, ELF and ratchet logic without compiling anything.
- **Exit status** of the script (`make` reports any failure with its own status):
  - `0`: pass (warnings allowed).
  - `1`: a regression or an invariant violation.
  - `2`: a harness or configuration error, namely one of:
    - a compile, build or program failed or wrote no output
    - a selected metric produced no measurement, or an invalid count (not counted, scaled from a partial window, zero, or spreading more than 10% across repetitions)
    - `--only` matched nothing
    - the budgets file is malformed (every budget must be a non-negative integer under a known metric id)
    - a report or ratchet write failed
    - the self-test failed

## What It Measures

Every compile runs cold: `--no-macro-cache` plus `NO_CACHE=1`, `ALIEN_NO_MACRO_CACHE=1`, `ALIEN_NO_MOD_CACHE=1`, `ALIEN_NO_DERIVED_CACHE=1` and `ALIEN_SCRIPT_NO_CACHE=1`.

- **Compile time** (`compile.<id>.insns` and `compile.<id>.wall_us`):
  - Both modes: `hello_o1_x64`, `mini_o1_x64`, `mini_o2_x64`, `richards_o2_x64`, `deltablue_o2_x64`, `pc_lib_o2`, `hello_o1_wasm32` and `queens_o1_wasm32`.
  - `--full`, every repetition: `mini_o1_a64`, `mini_o2_a64`, `deltablue_o2_a64`, `deltablue_o2_wasm32`, `pc_lib_o1` and `pc_lib_os`.
  - `--full`, first repetition only (exact counts, no need to repeat): `pc_lib_o1_a64`, `pc_lib_o2_a64`, `pc_lib_os_a64`, `mini_os_a64`, `deltablue_o1_a64`, `deltablue_os_a64`, `media_os_a64` (the `lib/media_ffi_decode_native.aln` JPEG/PNG/WebP/YUV decode bundle) and `browser_web_wasm32` (`examples/alien_browser/browser_wasm_web.aln` with its release flags).
  - `--heavy`: `stage2_self` (the built compiler compiling `src/xa_compiler_all.aln`).
- **Size** (`size.*`, host independent, `+2%`):
  - `size.compiler.bytes`, plus the compiler's PT_LOAD segments:
    - `size.compiler.text`: executable file bytes.
    - `size.compiler.data`: writable file bytes.
    - `size.compiler.bss`: zero-filled memory.
  - Alien ELFs carry no section headers or symbols, so the segments are the code/data breakdown, and the file size is already the stripped size.
  - `size.src.loc`: hand-written `src/*.aln` lines, excluding the generated `src/xa_compiler_all.aln` and `src/xa_air_rt_x64_tmpl_*.aln`.
  - `size.<id>.bytes` for every output of the size matrix:
    - x86-64 `hello`, `mini`, `richards`, `deltablue`, and `pc_lib` at `-O1/-O2/-Os`.
    - AArch64 `mini`, `deltablue` and `pc_lib` at `-O1/-O2/-Os` each, and the media bundle at `-Os`.
    - Wasm32 `hello`, `queens`, `deltablue` and the browser bundle.
  - `size.<id>.text/.data/.bss` for the x86-64 `hello`, `mini` and `deltablue` ELFs.
  - `size.<id>.gz9` (`gzip -9 -n`) for the Wasm32 outputs. These live in the host profile (keyed by CPU, not by gzip build), because the compressed size follows the gzip build.
  - `size.alienpic_a64_aot.bytes`: the AlienPic AArch64 object from the mobile AOT path (`examples/touch/emit_arm64.aln`).
- **Memory** (`mem.*`, per host, `+5%`):
  - `mem.<id>.max_rss_kb`: the compiler's peak resident set, from `ru_maxrss` via [`maxrss.c`](maxrss.c), for `deltablue_o2_x64`, `pc_lib_os`, `media_os_a64` and `stage2_self`.
    - The helper runs inside `perf stat`, so those four compile instruction counts include its roughly 250k instructions.
    - A helper that fails to build is a harness error; a host without a C compiler skips these metrics with a note.
    - Peak RSS of the same compiler is bimodal by up to about 6% between runs (GC heap-growth timing), so these metrics get a 10% tolerance and a 10% ratchet floor; the other memory metrics use 5% and 3%.
  - `mem.<id>.alloc_bytes`, `.gc_count` and `.peak_live_bytes` for `awfy_deltablue`, `hot_json`, `dom_png` and `dom_jpeg`.
    - `.peak_live_bytes` is the largest survivor set the runtime saw at a collection. It is sampled only at collections, so a change that retains more data and collects less often can lower it.
    - Read it together with `.alloc_bytes` and `.gc_count`; it is a regression signal, not a working-set measure.
    - All three come from `ALIEN_GC_STATS=1`, which must print exactly one well-formed statistics line.
    - A collection count may always grow by one collection and a peak live heap by 4 KiB, so small values do not fail on a sub-percent allocation change.
  - Runtime programs report GC statistics rather than RSS, because `ru_maxrss` measured 0 KiB for a static Alien program that clearly allocates.
- **Startup** (`startup.<id>.insns` and `.wall_us`): the `hello -O1` binary end to end, and `alien-eval --eval "(+ 1 2)"` cold. The make targets rebuild `build/alien-eval` first; a direct script run times whatever is there.
  - Startup wall times only warn: the programs finish in about a millisecond, so without perf the timing shim's own cost would decide the verdict.
  - Every runtime and startup program runs under `env -i` with a fixed environment, outside `perf`. It runs inside the work directory under a short relative name (tools through a symlink), because the runtime also processes `argv[0]` (about 4 instructions per byte).
  - This is needed because the Alien runtime scans every environment variable at startup (about 180 instructions each), so small programs would otherwise count the caller's environment.
- **Runtime** (`runtime.<id>.insns` and `runtime.<id>.median_us`, programs built `-O2` for x86-64):
  - AWFY `Permute`, `Queens`, `Richards`, `DeltaBlue`, `NBody` and `Sieve` (`bench/awfy/aln/`, 5 measured rounds).
  - Stdlib hot paths in [`hot.aln`](hot.aln):
    - `json`: parse, stringify, re-parse.
    - `hpack`: encode and decode through one dynamic table.
    - `sha256`: 64 KiB chained digests with a FIPS 180-4 known answer.
  - Domain kernels in [`domain.aln`](domain.aln) (`--full`):
    - `dom_fft`: a 4096-point f64 FFT, the vectorizable numeric path that scalar AWFY misses.
    - `dom_html5`: HTML5 parse plus serialize.
    - `dom_png` and `dom_jpeg`: encode plus decode round trips through the mobile media codecs. PNG must decode bit-exactly; JPEG must keep its geometry, and its check includes a fingerprint of the decoded pixels.
    - Every workload checks a known value.
  - Actor workloads in [`actors.aln`](actors.aln) (`--full`): `acr_pingpong` (message send and receive) and `acr_spawn` (spawn, reply, exit).
    - They are built with `--acr` and run with `ALIEN_ACR_WORKERS=1`, which makes the green-thread scheduler nearly deterministic: about ±0.3% run to run.
  - Leaf C-ABI calls: [`leaf_call.aln`](leaf_call.aln) linked with [`leaf_call.c`](leaf_call.c) (`$CC`, else `cc`).
    - `runtime.leaf_cabi.insns`: the instructions of 2 x 10,000,000 calls into the two Alien exports, minus the same loop calling C functions with identical signatures. The C loop, the indirect call and library init cancel.
    - On x86-64 and AArch64 the C callees are fixed machine code, so the result does not depend on the C compiler or its flags.
    - `runtime.leaf_cabi.ps_per_call`: the mean time per Alien call.
- **Invariants** (`invariant.*`, violation counts with budget 0; any violation fails):
  - `elf_wx_segments`: writable and executable PT_LOAD segments, counted in the compiler, every selected x86-64/AArch64 output ELF, the runtime builds and the `build/` tools the startup set runs.
  - `elf_exec_stack`: executable PT_GNU_STACK segments.
  - `elf_dynamic`: PT_INTERP or PT_DYNAMIC segments, since outputs must be fully static with no `DT_NEEDED` dependency.
  - `elf_unreadable`: files that are not readable ELF64. This covers 64-bit fields that do not fit, program headers or segments that run past the end of the file, and PT_LOADs with more file than memory bytes, an offset not congruent to the address modulo 4 KiB, or an invalid alignment.
  - `disasm_bad`: `(bad)` lines when objdump disassembles the executable segment of the x86-64 `hello` and `mini` outputs, from the entry point, as raw x86-64.
    - `objdump -d` sees nothing in section-less Alien ELFs, which is why the raw form is used.
    - Fewer than 100 decoded instructions is a harness error.
  - A missing PT_GNU_STACK is not an invariant violation. Linux 5.8+ on x86-64 and AArch64 kernels give such a binary a non-executable stack, but older x86-64 kernels make it executable, so the count is tracked as `info.elf_missing_gnu_stack`. Today's Alien ELFs carry none.
  - Embedded data inside the executable segment is disassembled too. A data change that happens to decode as `(bad)` needs inspection. If it is data, fix it with a reviewed change to the guard's disassembly range, because invariant budgets must be 0.
  - `src_files_over_cap`: hand-written `src/*.aln` files over 3,000 lines. The three largest files within 50 lines of the cap are printed as `[INFO]`.
  - `browser_web_over_1mib`: the browser Wasm32 bundle at or above 1,048,576 B.
  - `stage2_fixed_point` (`--heavy`): the Stage-2 self-compile output differs from `build/alien-compiler`.
- **Info** (`info.*`, tracked in the report, never budgeted): `info.src.max_file_loc`, `info.elf_missing_gnu_stack`, and in `--full` `info.lib.loc` (all `lib/**/*.aln` lines).

## Rules

- **Instruction counts** come from `perf stat -e instructions:u`. It counts user-space instructions of the process tree and does not move with host load.
  - A compile fails above `+5%`.
  - A runtime, domain, actor or startup program fails above `+3%`.
- **Sizes** fail above `+2%`. **Memory** fails above `+5%`. **Invariants** fail on any violation.
- **Wall time** is recorded for every metric.
  - It fails above `+10%` only when perf instruction counts are unavailable and the pinned cores were quiet, and then only on a median of 3 or more samples. A quick run re-measures just the regressed jobs twice before deciding. Startup walls never fail (see Startup), and a time under 50 µs is never recorded.
  - Otherwise a wall regression prints `[WARN]`.
  - Every task runs with `LC_ALL=C`, so perf output parses the same under any host locale.
- **Host profiles:** instruction, wall and memory budgets are stored per host profile.
  - A profile is keyed by architecture, CPU model and the ISA features that change instruction counts (`avx2`, `avx512f`, `avx512vl`, `bmi2`, `sha_ni`, `vaes`).
  - A host without a profile reports those metrics as `[NEW]` and still enforces every size budget and invariant.
  - Profiles never contain host names.
- **Pinning:**
  - Jobs run longest first in waves, one job per physical core, pinned with `taskset`.
  - The guard samples `/proc/stat` for 1 s and takes the least busy cores allowed by the process CPU set (CPU 0's core excluded, at most one CPU per core).
  - The run counts as quiet only when every picked core is at least 90% idle.
- **Ratchet:**
  - `--ratchet` lowers a budget only when the measurement beats it by more than the ratchet floor: `1%` for instructions, `3%` for memory, `10%` for wall time, any drop for sizes.
  - It only sets or moves wall budgets on a 3-run median and adds budgets that are missing.
  - It records invariant budgets only as 0, never ratchets info metrics, and never raises a budget.
  - An invariant is always judged against 0, with or without a budget; a nonzero invariant budget is rejected as malformed.
  - It writes as a compare-and-swap under a `flock` on the budgets file's directory, so concurrent ratchets cannot overwrite each other with looser values, and a crashed run never strands a lock.
  - `--ratchet` needs `flock(1)`, `sha256sum` and `cut`, and read access to the budgets file's directory.
- **Raising a budget** is a hand edit of `budgets.json` in a reviewed commit whose message states the reason and the measured cost. Never widen `tolerance_bp`, delete a metric, or edit a guard workload (`hot.aln`, `domain.aln`, `actors.aln`, `leaf_call.*`) without re-baselining it in the same commit.

## Files

- [`budgets.json`](budgets.json): schema `alien-perf-guard/v2` (v1 files still load), with these sections:
  - `tolerance_bp` and `ratchet_floor_bp` per category.
  - informational `goals`: the pre-regression reference points.
  - host-independent `sizes` (sizes and invariants).
  - per-host `profiles`.
- [`../../tools/scripts/check_perf_guard.aln`](../../tools/scripts/check_perf_guard.aln): the guard (catalog, measurement, comparison, ratchet, `--json-out` report).
- [`../../tools/ci/perf-guard.yml`](../../tools/ci/perf-guard.yml): a ready-to-copy GitHub Actions workflow running `make check-perf-guard`.
  - Copy it to `.github/workflows/` with a token that has the `workflow` scope.
  - Hosted runners without hardware counters or a budget profile enforce the size budgets and invariants, and fail on any harness error.
