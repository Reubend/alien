# Perf & Compile-Time Guard (`make check-perf-guard`)

Performance is a correctness property. The perf guard measures the compiler's own speed, the size of what it builds, and the speed of what it builds on every run, and fails the build when any of them regresses past a fixed budget. Budgets only move down, one ratchet at a time.

## Commands

- **Pre-push check:** `make check-perf-guard-quick` (one repetition of the core set in parallel on quiet pinned cores, about 18 s on a 166-CPU host; the slowest compile, `richards_o2_x64`, bounds it).
- **Full check (CI and the commit watchdog):** `make check-perf-guard` (adds AArch64 and Wasm32 compiles, the `--lib` matrix, the Stage-2 self-compile once, and 3 repetitions with medians; about 2 minutes on the same host).
- **Lock in an improvement:** `make check-perf-guard RATCHET=1`, then commit `bench/perf_guard/budgets.json` together with the change that earned it.
- **Extra flags:** `make check-perf-guard PERF_GUARD_ARGS="--only richards --json-out /tmp/pg.json"`. The script also accepts `--cpus <list>` (one CPU per physical core is kept; an explicit list is treated as quiet), `--jobs <n>`, `--no-perf`, `--keep-work` and `--require-profile` (exit 2 when the host has no budget profile, a measured metric other than the once-measured Stage-2 wall has no budget, a measurement was skipped, or perf is unavailable without an explicit `--no-perf`; the commit watchdog uses it), and `--self-test` checks its own parsing, verdict, validation and ratchet logic without compiling anything.
- **Exit status** (of the script; `make` reports any failure with its own status): `0` pass (warnings allowed), `1` regression, `2` harness or configuration error: a compile, build or program failed or wrote no output, a selected metric produced no measurement or an invalid count (not counted, scaled from a partial window, zero, or spreading more than 10% across repetitions), `--only` matched nothing, the budgets file is malformed (every budget must be a non-negative integer under a known metric id), a report or ratchet write failed, or the self-test failed.

## What It Measures

Every compile runs cold: `--no-macro-cache` plus `NO_CACHE=1`, `ALIEN_NO_MACRO_CACHE=1`, `ALIEN_NO_MOD_CACHE=1`, `ALIEN_NO_DERIVED_CACHE=1` and `ALIEN_SCRIPT_NO_CACHE=1`.

- **Compile time** (`compile.<id>.insns` and `compile.<id>.wall_us`):
  - `hello_o1_x64`, `mini_o1_x64`, `mini_o2_x64`, `richards_o2_x64`, `deltablue_o2_x64`, `pc_lib_o2`, `hello_o1_wasm32` and `queens_o1_wasm32` in both modes.
  - `mini_o1_a64`, `mini_o2_a64`, `deltablue_o2_a64`, `deltablue_o2_wasm32`, `pc_lib_o1`, `pc_lib_os` and `stage2_self` (the built compiler compiling `src/xa_compiler_all.aln`) in `--full`.
- **Size** (`size.*`, host independent):
  - `size.compiler.bytes`: `build/alien-compiler`.
  - `size.src.loc`: hand-written `src/*.aln` lines, excluding the generated `src/xa_compiler_all.aln` and `src/xa_air_rt_x64_tmpl_*.aln`.
  - `size.<id>.bytes` for the `hello_o1_x64`, `mini_o1_x64`, `hello_o1_wasm32`, `queens_o1_wasm32` and (`--full`) `deltablue_o2_wasm32` outputs.
- **Runtime** (`runtime.<id>.insns` and `runtime.<id>.median_us`, programs built `-O2` for x86-64):
  - AWFY `Permute`, `Queens`, `Richards`, `DeltaBlue`, `NBody` and `Sieve` (`bench/awfy/aln/`, 5 measured rounds).
  - Stdlib hot paths in [`hot.aln`](hot.aln): `json` (parse, stringify, re-parse), `hpack` (encode and decode through one dynamic table) and `sha256` (64 KiB chained digests with a FIPS 180-4 known answer).
  - Leaf C-ABI calls: [`leaf_call.aln`](leaf_call.aln) linked with [`leaf_call.c`](leaf_call.c) (`$CC`, else `cc`). `runtime.leaf_cabi.insns` is the instruction count of 2 x 10,000,000 calls into the two Alien exports minus the same loop calling C functions with identical signatures, so the C loop, the indirect call and library init cancel. On x86-64 and AArch64 the C callees are fixed assembly, so the result does not depend on the C compiler or its flags (`-fcf-protection`, stack protectors). `runtime.leaf_cabi.ps_per_call` is the mean time per Alien call.

## Rules

- **Instruction counts** come from `perf stat -e instructions:u`, which counts user-space instructions of the process tree and does not move with host load. A compile fails above `+5%`, a runtime program above `+3%`.
- **Sizes** fail above `+2%`.
- **Wall time** is recorded for every metric. It fails above `+10%` only when `perf` instruction counts are unavailable, and then only on a median of 3 or more samples (a quick run re-measures just the regressed jobs twice before deciding; the single-sample Stage-2 self-compile only warns). With `perf` available, or when no quiet cores were found, a wall regression prints `[WARN]`. Every task runs with `LC_ALL=C`, so `perf` output parses the same under any host locale.
- **Host profiles:** instruction and wall budgets are stored per host profile, keyed by architecture, CPU model and the ISA features that change instruction counts (`avx2`, `avx512f`, `avx512vl`, `bmi2`, `sha_ni`, `vaes`). A host without a profile reports those metrics as `[NEW]` and still enforces every size budget. Profiles never contain host names.
- **Pinning:** jobs run in waves, one job per physical core, pinned with `taskset`. The guard samples `/proc/stat` for 1 s and picks the most idle cores (CPU 0's core excluded, every SMT sibling idle); on a loaded host it falls back to the least busy cores and says so, which leaves instruction counts exact and wall times noisier.
- **Ratchet:** `--ratchet` lowers a budget only when the measurement beats it by more than the ratchet floor (`1%` for instructions, `10%` for wall time, any drop for sizes), only moves wall budgets on a 3-run median, adds budgets that are missing, and never raises one. It writes as a compare-and-swap under a `flock` on the budgets file's directory (the file is replaced only if it still has the content the new budgets were computed from, else the ratchet re-reads and retries), so concurrent ratchets cannot overwrite each other with looser values and a crashed run never strands a lock. `--ratchet` needs `flock(1)`, `sha256sum` and `cut`, and read access to the budgets file's directory.
- **Raising a budget** is a hand edit of `budgets.json` in a reviewed commit whose message states the reason and the measured cost. Never widen `tolerance_bp`, delete a metric, or edit a workload in `hot.aln` or `leaf_call.*` without re-baselining it in the same commit.

## Files

- [`budgets.json`](budgets.json): `tolerance_bp` and `ratchet_floor_bp` per category, informational `goals` (the pre-regression reference points), host-independent `sizes`, and per-host `profiles`.
- [`../../tools/scripts/check_perf_guard.aln`](../../tools/scripts/check_perf_guard.aln): the guard (catalog, measurement, comparison, ratchet, `--json-out` report).
- [`../../tools/ci/perf-guard.yml`](../../tools/ci/perf-guard.yml): ready-to-copy GitHub Actions workflow running `make check-perf-guard` (copy it to `.github/workflows/` with a token that has the `workflow` scope). Hosted runners without hardware counters or a budget profile enforce the size budgets and fail on any harness error.
