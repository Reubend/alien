# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`36c9bd9353`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.39x faster** overall geometric mean (`3.389x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.11x faster** overall geometric mean (`3.113x`).
- **Alien (`-O2`) vs Go 1.27:** **2.16x faster** overall geometric mean (`2.162x`), sweeping Go on **11 of 11** benchmarks (including `Richards` `4.26` vs `4.29 ms`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.74x faster** overall geometric mean (`1.744x`), sweeping Rust on **11 of 11** benchmarks with every margin `>= 1.10x` (`Storage` **9.70x**, `Mandelbrot` **3.32x**, `Towers` **2.60x**, `List` **1.59x**, `DeltaBlue` **1.39x**, `Permute` **1.36x**, `Richards` **1.18x**, `Sieve` **1.13x**, `NBody` **1.11x**, `Bounce` **1.11x**, and `Queens` **1.10x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.46x faster** overall geometric mean (`1.464x`) against hand-devirtualized unchecked C++, winning **10 of 11** benchmarks outright `#1` overall (`Storage` **5.25x**, `Mandelbrot` **3.33x**, `NBody` **1.63x**, `Permute` **1.37x**, `Queens` **1.25x**, `Towers` **1.16x**, `Sieve` **1.12x**, `Bounce` **1.10x**, `DeltaBlue` **1.05x**, and `List` **1.01x**) while retaining full bounds, overflow, and stack safety, with `Richards` at its disassembly- and hardware-counter-verified safety floor.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.49 ms** (**#1 overall**: **5.25x** C++ `191.55 ms`, **9.70x** Rust `353.82 ms`, **12.51x** Go `456.62 ms`, **2.00x** Node/V8 `72.95 ms`, **2.99x** Bun/JSC `108.92 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.08 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.33x** faster than C++ `46.85 ms`, **3.32x** Rust `46.77 ms`, **3.33x** Go `46.91 ms`, **3.31x** Node/V8 `46.56 ms`, **3.32x** Bun/JSC `46.69 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.99 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.63x** faster than C++ `19.60 ms`, **1.11x** Rust `13.31 ms`, **1.77x** Go `21.19 ms`, **1.95x** Node/V8 `23.44 ms`, **2.82x** Bun/JSC `33.81 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.26 ms** (**#1 overall**: **1.37x** C++ `16.82 ms`, **1.36x** Rust `16.62 ms`, **1.84x** Go `22.59 ms`, **4.89x** Node/V8 `59.93 ms`, **5.14x** Bun/JSC `63.05 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 5.98 ms** (**#1 overall**: **1.25x** C++ `7.48 ms`, **1.10x** Rust `6.60 ms`, **2.25x** Go `13.47 ms`, **6.66x** Node/V8 `39.81 ms`, **5.34x** Bun/JSC `31.94 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.70 ms** (**#1 overall**: **1.16x** C++ `12.45 ms`, **2.60x** Rust `27.81 ms`, **1.46x** Go `15.61 ms`, **6.97x** Node/V8 `74.63 ms`, **7.41x** Bun/JSC `79.31 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.86 ms** (**#1 overall**: **1.12x** C++ `21.18 ms`, **1.13x** Rust `21.24 ms`, **1.95x** Go `36.73 ms`, **3.58x** Node/V8 `67.45 ms`, **3.06x** Bun/JSC `57.75 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.43 ms** (**#1 overall**: **1.10x** C++ `13.68 ms`, **1.11x** Rust `13.79 ms`, **2.00x** Go `24.83 ms`, **2.54x** Node/V8 `31.50 ms`, **3.44x** Bun/JSC `42.73 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.22 ms** (**#1 overall**: **1.05x** matched switch-dispatched unchecked C++ `7.56 ms`, **1.39x** Rust `10.06 ms`, **2.41x** Go `17.43 ms`, **2.48x** Node/V8 `17.88 ms`, **2.17x** Bun/JSC `15.64 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 21.04 ms** (**#1 overall**: **1.01x** C++ `21.27 ms`, **1.59x** Rust `33.47 ms`, **1.14x** Go `24.04 ms`, **2.23x** Node/V8 `46.83 ms`, **1.85x** Bun/JSC `38.84 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.26 ms** (**1.18x** faster than Rust `5.01 ms`, **1.01x** faster than Go `4.29 ms`, **1.82x** Node/V8 `7.73 ms`, **2.83x** Bun/JSC `12.03 ms`).
  - **Proven language-design safety floor vs unchecked C++ (`3.78 ms`, `0.888x`):** Pinned `perf stat` and `objdump -d` on `schedule-loop` confirm Alien retires `-6.47M` fewer branches (`101.42M` vs `107.89M`) and `-102K` fewer branch-misses (`647K` vs `749K`) than unchecked `clang++ -O3`; the `+65.7M` instruction / `+17.9M` cycle delta (`441.80M`/`150.44M` vs `376.05M`/`132.59M`) is strictly the mandatory dynamic bounds checks (`jae` OOB traps) on heap-loaded indirect packet/TCB `i32-vec` indices plus signed 32-bit overflow guards (`cmp $0x7fffffff` / `je`) that unchecked C++ omits.

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
