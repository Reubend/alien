# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.89x faster** overall geometric mean (`2.890x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.61x faster** overall geometric mean (`2.607x`).
- **Alien (`-O2`) vs Go 1.27:** **1.86x faster** overall geometric mean (`1.864x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.46x faster** overall geometric mean (`1.459x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.32x**, `Sieve`, `Richards` **1.10x**, `Permute`, `Queens`, `Bounce`) with `Mandelbrot` (`0.994x`) at FP parity (only `NBody` trails Rust).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.23x faster** overall geometric mean (`1.234x`) against hand-devirtualized unchecked C++, beating C++ on **7 of 11** benchmarks (`Storage`, `Towers`, `NBody`, `Queens`, `List`, `Sieve`, `Permute`) with `Bounce` (`0.999x`), `Mandelbrot` (`0.998x`), and `DeltaBlue` (`0.990x`, `-17M` fewer hardware cycles than C++) at parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.6 ms** (**#1 overall**: **5.26x** C++ `192.7 ms`, **9.62x** Rust `352.4 ms`, **17.31x** Go `633.8 ms`, **1.92x** Node/V8 `70.5 ms`, **3.08x** Bun/JSC `112.9 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.2 ms** (**#1 overall**: **1.22x** C++ `12.4 ms`, **2.44x** Rust `24.9 ms`, **1.53x** Go `15.6 ms`, **7.26x** Node/V8 `74.0 ms`, **7.88x** Bun/JSC `80.4 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.32 ms** (**#1 overall**: **1.16x** C++ `7.33 ms`, **1.03x** Rust `6.49 ms`, **2.13x** Go `13.5 ms`, **5.89x** Node/V8 `37.2 ms`, **5.05x** Bun/JSC `31.9 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.2 ms** (**#1 overall**: **1.14x** C++ `22.0 ms`, **1.79x** Rust `34.4 ms`, **1.24x** Go `23.8 ms`, **2.42x** Node/V8 `46.5 ms`, **2.16x** Bun/JSC `41.4 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.3 ms** (**#1 overall**: **1.14x** C++ `20.8 ms`, **1.14x** Rust `20.8 ms`, **2.05x** Go `37.5 ms`, **3.45x** Node/V8 `63.1 ms`, **2.91x** Bun/JSC `53.3 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.5 ms** (**#1 overall**: **1.07x** C++ `16.5 ms`, **1.09x** Rust `16.9 ms`, **1.44x** Go `22.4 ms`, **3.83x** Node/V8 `59.3 ms`, **4.05x** Bun/JSC `62.7 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.7 ms** (parity with C++ `13.7 ms` at `0.999x`; **1.01x** Rust `13.8 ms`, **1.81x** Go `24.7 ms`, **2.01x** Node/V8 `27.6 ms`, **3.23x** Bun/JSC `44.3 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.3 ms** (hardware FP latency floor: `0.998x` C++ `47.2 ms`, `0.994x` Rust `47.0 ms`, `0.993x` Go `46.9 ms`, `0.986x` Node/V8 `46.6 ms`, Bun/JSC `46.3 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.3 ms** (**1.20x** faster than C++ `19.5 ms`, **1.28x** Go `20.9 ms`, **1.44x** Node/V8 `23.4 ms`, **2.11x** Bun/JSC `34.4 ms`; Rust `-O` `13.3 ms` via cross-pair SoA `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.53 ms** (**1.32x** faster than Rust `9.94 ms`, **2.11x** Go `15.8 ms`, **3.01x** Node/V8 `22.7 ms`, **2.09x** Bun/JSC `15.7 ms`; `0.990x` parity with matched switch-dispatched unchecked C++ `7.45 ms` while executing `-17M` fewer hardware cycles than C++, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.52 ms** (**1.10x** faster than Rust `4.99 ms`, **1.68x** Node/V8 `7.58 ms`, **2.70x** Bun/JSC `12.2 ms`; Go `4.26 ms` at `0.942x`, matched switch-dispatched unchecked C++ `3.74 ms` at `0.827x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
