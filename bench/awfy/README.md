# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.99x faster** overall geometric mean (`2.985x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.56x faster** overall geometric mean (`2.556x`).
- **Alien (`-O2`) vs Go 1.27:** **1.88x faster** overall geometric mean (`1.883x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.44x faster** overall geometric mean (`1.444x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.27x**, `Sieve`, `Richards` **1.09x**, `Permute`, `Queens` **1.04x**, `Bounce`) with `Mandelbrot` (`0.998x`) at FP parity (only `NBody` trails Rust).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.23x faster** overall geometric mean (`1.231x`) against hand-devirtualized unchecked C++, beating C++ on **8 of 11** benchmarks (`Storage`, `Towers`, `NBody`, `Queens`, `Sieve`, `Permute`, `List`, `Bounce`) with `Mandelbrot` (`0.997x`) at parity and `DeltaBlue` (`0.965x`, fewer raw CPU cycles than C++) right behind while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.0 ms** (**#1 overall**: **5.35x** C++ `192.4 ms`, **9.86x** Rust `354.7 ms`, **17.45x** Go `627.6 ms`, **1.95x** Node/V8 `70.0 ms`, **3.13x** Bun/JSC `112.4 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.4 ms** (**#1 overall**: **1.20x** C++ `12.5 ms`, **2.40x** Rust `24.9 ms`, **1.52x** Go `15.8 ms`, **7.37x** Node/V8 `76.4 ms`, **7.68x** Bun/JSC `79.7 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.34 ms** (**#1 overall**: **1.19x** C++ `7.53 ms`, **1.04x** Rust `6.62 ms`, **2.13x** Go `13.5 ms`, **5.87x** Node/V8 `37.3 ms`, **5.13x** Bun/JSC `32.5 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.2 ms** (**#1 overall**: **1.13x** C++ `20.6 ms`, **1.14x** Rust `20.8 ms`, **2.07x** Go `37.8 ms`, **3.61x** Node/V8 `65.7 ms`, **3.03x** Bun/JSC `55.2 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.6 ms** (**#1 overall**: **1.09x** C++ `16.9 ms`, **1.08x** Rust `16.9 ms`, **1.47x** Go `23.0 ms`, **3.85x** Node/V8 `60.0 ms`, **4.08x** Bun/JSC `63.6 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 20.1 ms** (**#1 overall**: **1.08x** C++ `21.8 ms`, **1.66x** Rust `33.3 ms`, **1.21x** Go `24.2 ms`, **2.33x** Node/V8 `46.7 ms`, **2.02x** Bun/JSC `40.6 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.7 ms** (**#1 overall**: **1.02x** C++ `13.9 ms`, **1.01x** Rust `13.8 ms`, **1.81x** Go `24.7 ms`, **2.01x** Node/V8 `27.4 ms`, **4.92x** Bun/JSC `67.2 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.2 ms** (hardware FP latency floor: `0.997x` C++ `47.0 ms`, `0.998x` Rust `47.1 ms`, `0.993x` Go `46.8 ms`, `0.990x` Node/V8 `46.7 ms`, Bun/JSC `47.0 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.4 ms** (**1.19x** faster than C++ `19.5 ms`, **1.26x** Go `20.6 ms`, **1.44x** Node/V8 `23.6 ms`, **2.06x** Bun/JSC `33.7 ms`; Rust `-O` `13.3 ms` via cross-pair SoA `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.83 ms** (**1.27x** faster than Rust `9.92 ms`, **1.95x** Go `15.2 ms`, **1.89x** Node/V8 `14.8 ms`, **2.10x** Bun/JSC `16.5 ms`; `0.965x` of matched switch-dispatched unchecked C++ `7.56 ms` while executing fewer hardware cycles than C++, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.64 ms** (**#2 overall**: **1.09x** faster than Rust `5.04 ms`, **1.15x** Go `5.32 ms`, **2.06x** Node/V8 `9.55 ms`, **2.56x** Bun/JSC `11.9 ms`; matched switch-dispatched unchecked C++ `3.83 ms` at `0.826x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
