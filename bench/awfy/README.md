# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`0915a3d089`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.46x faster** overall geometric mean (`3.458x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.02x faster** overall geometric mean (`3.022x`).
- **Alien (`-O2`) vs Go 1.27:** **2.03x faster** overall geometric mean (`2.032x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.69x faster** overall geometric mean (`1.685x`), sweeping Rust on **11 of 11** benchmarks (`Storage` **8.15x**, `Mandelbrot` **3.27x**, `Towers` **2.35x**, `List` **1.90x**, `DeltaBlue` **1.43x**, `Queens` **1.14x**, `Richards` **1.13x**, `Permute` **1.13x**, `Sieve` **1.12x**, `Bounce` **1.10x**, and `NBody` **1.03x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.41x faster** overall geometric mean (`1.414x`) against hand-devirtualized unchecked C++, winning **10 of 11** benchmarks outright `#1` overall (`Storage` **4.42x**, `Mandelbrot` **3.30x**, `NBody` **1.54x**, `Queens` **1.22x**, `Towers` **1.17x**, `Permute` **1.17x**, `List` **1.12x**, `Sieve` **1.12x**, `DeltaBlue` **1.08x**, and `Bounce` **1.05x**) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 45.03 ms** (**#1 overall**: **4.42x** C++ `199.14 ms`, **8.15x** Rust `367.21 ms`, **9.27x** Go `417.22 ms`, **1.73x** Node/V8 `77.80 ms`, **2.90x** Bun/JSC `130.54 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.38 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.30x** faster than C++ `47.37 ms`, **3.27x** Rust `46.95 ms`, **3.28x** Go `47.13 ms`, **3.26x** Node/V8 `46.87 ms`, **3.25x** Bun/JSC `46.68 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 13.27 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.54x** faster than C++ `20.44 ms`, **1.03x** Rust `13.66 ms`, **1.61x** Go `21.39 ms`, **1.87x** Node/V8 `24.80 ms`, **2.64x** Bun/JSC `35.07 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.54 ms** (**#1 overall**: **1.22x** C++ `7.98 ms`, **1.14x** Rust `7.43 ms`, **2.33x** Go `15.23 ms`, **6.27x** Node/V8 `40.96 ms`, **5.76x** Bun/JSC `37.62 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.78 ms** (**#1 overall**: **1.17x** C++ `12.61 ms`, **2.35x** Rust `25.31 ms`, **1.46x** Go `15.77 ms`, **6.99x** Node/V8 `75.36 ms`, **7.91x** Bun/JSC `85.23 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.89 ms** (**#1 overall**: **1.17x** C++ `18.60 ms`, **1.13x** Rust `17.97 ms`, **1.45x** Go `23.07 ms`, **4.00x** Node/V8 `63.64 ms`, **4.04x** Bun/JSC `64.24 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.67 ms** (**#1 overall**: **1.12x** C++ `22.11 ms`, **1.90x** Rust `37.33 ms`, **1.18x** Go `23.17 ms`, **2.53x** Node/V8 `49.76 ms`, **2.44x** Bun/JSC `47.99 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.84 ms** (**#1 overall**: **1.12x** C++ `21.04 ms`, **1.12x** Rust `21.07 ms`, **2.01x** Go `37.82 ms`, **3.50x** Node/V8 `65.98 ms`, **3.24x** Bun/JSC `61.05 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.58 ms** (**#1 overall**: **1.08x** matched switch-dispatched unchecked C++ `8.22 ms`, **1.43x** Rust `10.81 ms`, **2.20x** Go `16.69 ms`, **3.05x** Node/V8 `23.11 ms`, **3.69x** Bun/JSC `27.95 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.95 ms** (**#1 overall**: **1.05x** C++ `13.65 ms`, **1.10x** Rust `14.22 ms`, **1.97x** Go `25.55 ms`, **2.24x** Node/V8 `29.06 ms`, **3.59x** Bun/JSC `46.53 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.60 ms** (**1.13x** faster than Rust `5.21 ms`, **1.72x** Node/V8 `7.91 ms`, **1.76x** Bun/JSC `8.11 ms`; Go `4.51 ms` at `0.980x`, matched switch-dispatched unchecked C++ `3.88 ms` at `0.842x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
