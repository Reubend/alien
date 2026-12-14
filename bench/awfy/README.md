# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`547aba3f39`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.54x faster** overall geometric mean (`3.540x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.07x faster** overall geometric mean (`3.066x`).
- **Alien (`-O2`) vs Go 1.27:** **2.22x faster** overall geometric mean (`2.216x`), sweeping Go on **11 of 11** benchmarks (including `Richards` `4.11` vs `4.27 ms`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.73x faster** overall geometric mean (`1.732x`), sweeping Rust on **11 of 11** benchmarks with every margin `>= 1.11x` (`Storage` **8.59x**, `Mandelbrot` **3.36x**, `Towers` **2.31x**, `List` **1.76x**, `DeltaBlue` **1.37x**, `Permute` **1.34x**, `Richards` **1.22x**, `Bounce` **1.14x**, `Sieve` **1.13x**, `Queens` **1.12x**, and `NBody` **1.11x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.48x faster** overall geometric mean (`1.476x`) against hand-devirtualized unchecked C++, winning **10 of 11** benchmarks outright `#1` overall with every win `>= 1.08x` (`Storage` **4.76x**, `Mandelbrot` **3.34x**, `NBody` **1.64x**, `Permute` **1.34x**, `Queens` **1.27x**, `Towers` **1.17x**, `List` **1.13x**, `Sieve` **1.12x**, `Bounce` **1.12x**, and `DeltaBlue` **1.08x**) while retaining full bounds, overflow, and stack safety, with `Richards` at its disassembly- and hardware-counter-verified safety floor.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 41.85 ms** (**#1 overall**: **4.76x** C++ `199.14 ms`, **8.59x** Rust `359.67 ms`, **10.69x** Go `447.38 ms`, **1.78x** Node/V8 `74.61 ms`, **3.05x** Bun/JSC `127.58 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.12 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.34x** faster than C++ `47.12 ms`, **3.36x** Rust `47.47 ms`, **3.34x** Go `47.14 ms`, **3.31x** Node/V8 `46.77 ms`, **3.30x** Bun/JSC `46.54 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.99 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.64x** faster than C++ `19.72 ms`, **1.11x** Rust `13.37 ms`, **1.74x** Go `20.88 ms`, **1.94x** Node/V8 `23.20 ms`, **2.82x** Bun/JSC `33.78 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.59 ms** (**#1 overall**: **1.34x** C++ `16.84 ms`, **1.34x** Rust `16.91 ms`, **1.81x** Go `22.75 ms`, **4.82x** Node/V8 `60.74 ms`, **5.06x** Bun/JSC `63.67 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 5.91 ms** (**#1 overall**: **1.27x** C++ `7.50 ms`, **1.12x** Rust `6.62 ms`, **2.32x** Go `13.73 ms`, **6.40x** Node/V8 `37.80 ms`, **5.64x** Bun/JSC `33.32 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.85 ms** (**#1 overall**: **1.17x** C++ `12.71 ms`, **2.31x** Rust `25.05 ms`, **1.50x** Go `16.32 ms`, **6.96x** Node/V8 `75.54 ms`, **7.44x** Bun/JSC `80.70 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.38 ms** (**#1 overall**: **1.13x** C++ `21.96 ms`, **1.76x** Rust `34.07 ms`, **1.72x** Go `33.24 ms`, **2.48x** Node/V8 `48.07 ms`, **2.42x** Bun/JSC `46.95 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.43 ms** (**#1 overall**: **1.12x** C++ `20.67 ms`, **1.13x** Rust `20.75 ms`, **2.01x** Go `37.00 ms`, **3.61x** Node/V8 `66.44 ms`, **3.12x** Bun/JSC `57.42 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.37 ms** (**#1 overall**: **1.12x** C++ `13.82 ms`, **1.14x** Rust `14.07 ms`, **2.04x** Go `25.19 ms`, **2.27x** Node/V8 `28.14 ms`, **3.61x** Bun/JSC `44.66 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.19 ms** (**#1 overall**: **1.08x** matched switch-dispatched unchecked C++ `7.73 ms`, **1.37x** Rust `9.82 ms`, **2.21x** Go `15.90 ms`, **2.44x** Node/V8 `17.51 ms`, **2.27x** Bun/JSC `16.34 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.11 ms** (**1.22x** faster than Rust `5.00 ms`, **1.04x** faster than Go `4.27 ms`, **1.85x** Node/V8 `7.59 ms`, **2.93x** Bun/JSC `12.06 ms`).
  - **Proven language-design safety floor vs unchecked C++ (`3.75 ms`, `0.912x`):** Pinned `perf stat` and `objdump -d` on `schedule-loop` confirm Alien retires `-7.64M` fewer branches (`100.87M` vs `108.51M`) and `-160K` fewer branch-misses (`603K` vs `763K`) than unchecked `clang++ -O3`; the remaining `+40.77M` instruction / `+7.68M` cycle delta (`420.07M`/`143.89M` vs `379.30M`/`136.21M`) is strictly the mandatory dynamic bounds checks (`jae` OOB traps) on heap-loaded indirect packet/TCB `i32-vec` indices plus signed 32-bit overflow guards (`cmp $0x7fffffff` / `je`) that unchecked C++ omits.

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
