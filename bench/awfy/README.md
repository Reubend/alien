# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.84x faster** overall geometric mean (`2.837x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.73x faster** overall geometric mean (`2.725x`).
- **Alien (`-O2`) vs Go 1.27:** **1.88x faster** overall geometric mean (`1.875x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.47x faster** overall geometric mean (`1.471x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.35x**, `Sieve`, `Richards` **1.11x**, `Permute`, **`NBody` 1.01x**, `Mandelbrot` **1.01x**), with `Queens` (`0.971x`) and `Bounce` (`0.978x`) within 3%.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.25x faster** overall geometric mean (`1.254x`) against hand-devirtualized unchecked C++, beating C++ on **8 of 11** benchmarks (`Storage`, **`NBody` 1.49x**, `Towers`, `Queens`, `Sieve`, `List`, `Permute`, **`DeltaBlue` 1.03x**) with `Mandelbrot` (`0.997x`) at FP parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.7 ms** (**#1 overall**: **5.22x** C++ `191.5 ms`, **9.68x** Rust `355.3 ms`, **17.19x** Go `630.8 ms`, **1.89x** Node/V8 `69.5 ms`, **2.99x** Bun/JSC `109.8 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 13.07 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.49x** faster than C++ `19.48 ms`, **1.01x** Rust `13.25 ms`, **1.57x** Go `20.49 ms`, **1.78x** Node/V8 `23.31 ms`, **2.58x** Bun/JSC `33.70 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.2 ms** (**#1 overall**: **1.25x** C++ `12.8 ms`, **2.42x** Rust `24.8 ms`, **1.58x** Go `16.2 ms`, **7.23x** Node/V8 `74.1 ms`, **7.81x** Bun/JSC `79.9 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.6 ms** (**#1 overall**: **1.11x** C++ `20.7 ms`, **1.11x** Rust `20.8 ms`, **1.98x** Go `36.9 ms`, **3.29x** Node/V8 `61.2 ms`, **2.88x** Bun/JSC `53.6 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.7 ms** (**#1 overall**: **1.10x** C++ `21.6 ms`, **1.71x** Rust `33.7 ms`, **1.22x** Go `24.0 ms`, **2.35x** Node/V8 `46.2 ms`, **1.96x** Bun/JSC `38.5 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.4 ms** (**#1 overall**: **1.07x** C++ `16.5 ms`, **1.08x** Rust `16.6 ms`, **1.45x** Go `22.3 ms`, **3.84x** Node/V8 `59.1 ms`, **4.09x** Bun/JSC `63.0 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.60 ms** (**#1 overall**: **1.03x** matched switch-dispatched unchecked C++ `7.84 ms`, **1.35x** Rust `10.2 ms`, **2.05x** Go `15.6 ms`, **2.21x** Node/V8 `16.8 ms`, **2.68x** Bun/JSC `20.3 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.80 ms** (**1.14x** C++ `7.75 ms`, **1.98x** Go `13.5 ms`, **6.76x** Node/V8 `46.0 ms`, **4.68x** Bun/JSC `31.8 ms`; Rust `6.60 ms` at `0.971x`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 14.3 ms** (**1.74x** Go `24.8 ms`, **1.93x** Node/V8 `27.7 ms`, **3.09x** Bun/JSC `44.2 ms`; C++ `13.9 ms` at `0.971x`, Rust `14.0 ms` at `0.978x`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 46.9 ms** (hardware FP latency floor: **1.01x** Rust `47.2 ms`, `0.997x` C++ `46.8 ms`, `0.998x` Go `46.9 ms`, `0.997x` Node/V8 `46.8 ms`, **1.002x** Bun/JSC `47.0 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.49 ms** (**1.11x** faster than Rust `4.99 ms`, **2.95x** Node/V8 `13.3 ms`, **1.78x** Bun/JSC `7.98 ms`; Go `4.30 ms` at `0.958x`, matched switch-dispatched unchecked C++ `3.71 ms` at `0.825x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
