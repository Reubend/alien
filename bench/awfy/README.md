# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.83x faster** overall geometric mean (`2.830x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.55x faster** overall geometric mean (`2.545x`).
- **Alien (`-O2`) vs Go 1.27:** **1.83x faster** overall geometric mean (`1.827x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.42x faster** overall geometric mean (`1.421x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.24x**, `Sieve`, `Richards` **1.06x**, `Permute`, `Bounce`, `Mandelbrot`) with `Queens` (`0.972x`) right at parity.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.21x faster** overall geometric mean (`1.209x`) against hand-devirtualized unchecked C++, beating C++ on **8 of 11** benchmarks (`Storage`, `Towers`, `NBody`, `Sieve`, `Queens`, `List`, `Permute`, `Mandelbrot`) with `Bounce` (`0.997x`) and `DeltaBlue` (`0.954x`, within `4.6%` at `7.98 ms`) right at parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 35.9 ms** (**#1 overall**: **5.38x** C++ `193.4 ms`, **9.92x** Rust `356.6 ms`, **17.34x** Go `623.4 ms`, **2.02x** Node/V8 `72.5 ms`, **3.02x** Bun/JSC `108.4 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.4 ms** (**#1 overall**: **1.20x** C++ `12.5 ms`, **2.38x** Rust `24.6 ms`, **1.50x** Go `15.5 ms`, **7.17x** Node/V8 `74.2 ms`, **7.70x** Bun/JSC `79.7 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.4 ms** (**#1 overall**: **1.13x** C++ `20.7 ms`, **1.14x** Rust `21.0 ms`, **2.03x** Go `37.4 ms`, **3.67x** Node/V8 `67.7 ms`, **2.98x** Bun/JSC `55.0 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.71 ms** (**1.10x** C++ `7.40 ms`, **2.01x** Go `13.5 ms`, **5.56x** Node/V8 `37.3 ms`, **4.98x** Bun/JSC `33.4 ms`; Rust `6.52 ms` at `0.972x`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 20.1 ms** (**#1 overall**: **1.10x** C++ `22.1 ms`, **1.67x** Rust `33.5 ms`, **1.20x** Go `24.1 ms`, **2.52x** Node/V8 `50.6 ms`, **1.96x** Bun/JSC `39.4 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.2 ms** (**#1 overall**: **1.03x** C++ `16.6 ms`, **1.03x** Rust `16.6 ms`, **1.40x** Go `22.7 ms`, **3.68x** Node/V8 `59.6 ms`, **4.06x** Bun/JSC `65.7 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.8 ms** (tied `#1` at **0.997x** C++ `13.7 ms`, **1.002x** Rust `13.8 ms`, **1.80x** Go `24.8 ms`, **2.18x** Node/V8 `30.0 ms`, **3.10x** Bun/JSC `42.7 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 46.9 ms** (hardware FP latency floor: **1.001x** C++ `46.9 ms`, **1.001x** Rust `46.9 ms`, **1.000x** Go `46.9 ms`, Node/V8 `46.7 ms`, Bun/JSC `46.6 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.3 ms** (**1.19x** faster than C++ `19.4 ms`, **1.24x** Go `20.3 ms`, **1.59x** Node/V8 `26.0 ms`, **2.07x** Bun/JSC `33.8 ms`; Rust `-O` `13.3 ms` via cross-pair SoA `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.98 ms** (**1.24x** faster than Rust `9.90 ms`, **2.08x** Go `16.6 ms`, **1.91x** Node/V8 `15.2 ms`, **2.12x** Bun/JSC `16.9 ms`; within `4.6%` (`0.954x`) of matched switch-dispatched unchecked C++ `7.61 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.72 ms** (**1.06x** faster than Rust `4.98 ms`, **1.61x** Node/V8 `7.57 ms`, **2.52x** Bun/JSC `11.9 ms`; Go `4.32 ms` at `0.914x`, matched switch-dispatched unchecked C++ `3.72 ms` at `0.789x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
