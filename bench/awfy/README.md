# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.93x faster** overall geometric mean (`2.932x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.65x faster** overall geometric mean (`2.647x`).
- **Alien (`-O2`) vs Go 1.27:** **1.87x faster** overall geometric mean (`1.873x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.48x faster** overall geometric mean (`1.480x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.35x**, `Sieve`, `Richards` **1.11x**, `Permute`, `Bounce`, `Queens`) with `Mandelbrot` (`0.995x`) at FP parity (only `NBody` trails Rust).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.23x faster** overall geometric mean (`1.233x`) against hand-devirtualized unchecked C++, beating C++ on **8 of 11** benchmarks (`Storage`, `Queens`, `NBody`, `Towers`, `Sieve`, `Permute`, `List`, **`DeltaBlue`**) with `Mandelbrot` (`0.996x`) at parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.9 ms** (**#1 overall**: **5.21x** C++ `192.1 ms`, **9.89x** Rust `365.0 ms`, **17.19x** Go `634.4 ms`, **1.90x** Node/V8 `70.3 ms`, **3.35x** Bun/JSC `123.7 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.36 ms** (**#1 overall**: **1.20x** C++ `7.62 ms`, **1.03x** Rust `6.57 ms`, **2.44x** Go `15.5 ms`, **7.50x** Node/V8 `47.7 ms`, **5.17x** Bun/JSC `32.8 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.5 ms** (**#1 overall**: **1.19x** C++ `12.5 ms`, **2.40x** Rust `25.2 ms`, **1.53x** Go `16.1 ms`, **8.70x** Node/V8 `91.2 ms`, **7.70x** Bun/JSC `80.7 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.4 ms** (**#1 overall**: **1.14x** C++ `21.0 ms`, **1.13x** Rust `20.8 ms`, **2.02x** Go `37.2 ms`, **3.59x** Node/V8 `66.1 ms`, **2.97x** Bun/JSC `54.7 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.7 ms** (**#1 overall**: **1.13x** C++ `17.7 ms`, **1.07x** Rust `16.9 ms`, **1.42x** Go `22.4 ms`, **4.38x** Node/V8 `68.9 ms`, **3.99x** Bun/JSC `62.7 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 20.2 ms** (**#1 overall**: **1.07x** C++ `21.7 ms`, **2.02x** Rust `40.7 ms`, **1.21x** Go `24.4 ms`, **2.32x** Node/V8 `46.8 ms`, **2.23x** Bun/JSC `45.0 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.46 ms** (**#1 overall**: **1.02x** matched switch-dispatched unchecked C++ `7.60 ms`, **1.35x** Rust `10.0 ms`, **2.07x** Go `15.5 ms`, **2.11x** Node/V8 `15.8 ms`, **2.22x** Bun/JSC `16.5 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.8 ms** (**1.04x** Rust `14.4 ms`, **1.79x** Go `24.8 ms`, **1.99x** Node/V8 `27.6 ms`, **3.25x** Bun/JSC `44.9 ms`; C++ `13.3 ms` at `0.962x`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.0 ms** (hardware FP latency floor: `0.996x` C++ `46.8 ms`, `0.995x` Rust `46.8 ms`, `0.998x` Go `46.9 ms`, `0.992x` Node/V8 `46.6 ms`, Bun/JSC `46.6 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.4 ms** (**1.20x** faster than C++ `19.6 ms`, **1.25x** Go `20.5 ms`, **1.40x** Node/V8 `23.0 ms`, **2.05x** Bun/JSC `33.7 ms`; Rust `-O` `13.3 ms` via cross-pair SoA `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.49 ms** (**1.11x** faster than Rust `4.97 ms`, **1.68x** Node/V8 `7.54 ms`, **2.68x** Bun/JSC `12.0 ms`; Go `4.29 ms` at `0.958x`, matched switch-dispatched unchecked C++ `3.76 ms` at `0.838x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
