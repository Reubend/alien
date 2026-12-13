# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.97x faster** overall geometric mean (`2.969x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.56x faster** overall geometric mean (`2.560x`).
- **Alien (`-O2`) vs Go 1.27:** **1.86x faster** overall geometric mean (`1.863x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.44x faster** overall geometric mean (`1.444x`), beating Rust on **9 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.22x**, `Sieve`, `Permute`, `Richards` **1.07x**, `Queens` **1.04x**, `Bounce`) with `Mandelbrot` (`0.997x`) at FP parity (only `NBody` trails Rust).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.22x faster** overall geometric mean (`1.224x`) against hand-devirtualized unchecked C++, beating C++ on **8 of 11** benchmarks (`Storage`, `Towers`, `NBody`, `Queens`, `Sieve`, `List`, `Permute`, `Bounce`) with `Mandelbrot` (`0.996x`) at parity and `DeltaBlue` (`0.938x`) right behind while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 35.9 ms** (**#1 overall**: **5.29x** C++ `190.0 ms`, **9.94x** Rust `356.8 ms`, **17.58x** Go `631.2 ms`, **1.94x** Node/V8 `69.7 ms`, **3.06x** Bun/JSC `109.9 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.4 ms** (**#1 overall**: **1.22x** C++ `12.6 ms`, **2.39x** Rust `24.7 ms`, **1.50x** Go `15.5 ms`, **7.16x** Node/V8 `74.2 ms`, **7.66x** Bun/JSC `79.4 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.26 ms** (**#1 overall**: **1.17x** C++ `7.35 ms`, **1.04x** Rust `6.53 ms`, **2.15x** Go `13.4 ms`, **5.89x** Node/V8 `36.9 ms`, **5.07x** Bun/JSC `31.7 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.0 ms** (**#1 overall**: **1.15x** C++ `20.8 ms`, **1.16x** Rust `20.9 ms`, **2.04x** Go `36.7 ms`, **3.76x** Node/V8 `67.7 ms`, **3.00x** Bun/JSC `54.0 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.8 ms** (**#1 overall**: **1.10x** C++ `21.7 ms`, **1.71x** Rust `33.9 ms`, **1.24x** Go `24.5 ms`, **2.41x** Node/V8 `47.7 ms`, **2.27x** Bun/JSC `44.9 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.4 ms** (**#1 overall**: **1.09x** C++ `16.8 ms`, **1.08x** Rust `16.6 ms`, **1.45x** Go `22.4 ms`, **4.41x** Node/V8 `68.1 ms`, **4.08x** Bun/JSC `63.0 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.6 ms** (**#1 overall**: **1.01x** C++ `13.7 ms`, **1.02x** Rust `13.9 ms`, **1.84x** Go `25.0 ms`, **2.04x** Node/V8 `27.8 ms`, **3.27x** Bun/JSC `44.4 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.0 ms** (hardware FP latency floor: `0.996x` C++ `46.8 ms`, `0.997x` Rust `46.8 ms`, `1.000x` Go `47.0 ms`, `1.001x` Node/V8 `47.0 ms`, Bun/JSC `46.5 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.4 ms** (**1.19x** faster than C++ `19.5 ms`, **1.27x** Go `20.8 ms`, **1.44x** Node/V8 `23.5 ms`, **2.36x** Bun/JSC `38.5 ms`; Rust `-O` `13.3 ms` via cross-pair SoA `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 8.10 ms** (**1.22x** faster than Rust `9.85 ms`, **2.14x** Go `17.3 ms`, **2.04x** Node/V8 `16.5 ms`, **2.53x** Bun/JSC `20.5 ms`; `0.938x` of matched switch-dispatched unchecked C++ `7.59 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.75 ms** (**1.07x** faster than Rust `5.10 ms`, **1.59x** Node/V8 `7.53 ms`, **2.50x** Bun/JSC `11.9 ms`; Go `4.30 ms` at `0.905x`, matched switch-dispatched unchecked C++ `3.76 ms` at `0.791x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
