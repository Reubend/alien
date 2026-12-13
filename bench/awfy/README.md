# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.95x faster** overall geometric mean (`2.950x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.47x faster** overall geometric mean (`2.474x`).
- **Alien (`-O2`) vs Go 1.27:** **1.79x faster** overall geometric mean (`1.792x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.42x faster** overall geometric mean (`1.417x`), beating Rust on 8 of 11 benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue`, `Sieve`, `Queens`, `Permute`, `Bounce`) with `Richards` at `0.96x` and `Mandelbrot` at `0.99x`.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.20x faster** overall geometric mean (`1.202x`) against hand-devirtualized unchecked C++, beating C++ on 7 of 11 benchmarks (`Storage`, `Towers`, `NBody`, `Sieve`, `List`, `Queens`, `Permute`) with `Mandelbrot` (`0.99x`) and `Bounce` (`0.97x`) at parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.0 ms** (**#1 overall**: **5.29x** C++ `190.5 ms`, **9.85x** Rust `355.2 ms`, **17.47x** Go `629.7 ms`, **2.01x** Node/V8 `72.5 ms`, **3.06x** Bun/JSC `110.5 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.5 ms** (**#1 overall**: **1.44x** C++ `15.2 ms`, **2.32x** Rust `24.5 ms`, **1.48x** Go `15.6 ms`, **7.30x** Node/V8 `77.0 ms`, **7.56x** Bun/JSC `79.7 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.2 ms** (**#1 overall**: **1.13x** C++ `20.6 ms`, **1.14x** Rust `20.8 ms`, **2.04x** Go `37.2 ms`, **3.61x** Node/V8 `65.7 ms`, **2.98x** Bun/JSC `54.3 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.84 ms** (**#1 overall**: **1.09x** C++ `7.42 ms`, **1.11x** Rust `7.60 ms`, **1.97x** Go `13.4 ms`, **5.44x** Node/V8 `37.2 ms`, **4.68x** Bun/JSC `32.0 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.4 ms** (**#1 overall**: **1.10x** C++ `21.3 ms`, **1.72x** Rust `33.4 ms`, **1.23x** Go `23.9 ms`, **2.39x** Node/V8 `46.3 ms`, **2.28x** Bun/JSC `44.2 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.4 ms** (**#1 overall**: **1.06x** C++ `17.4 ms`, **1.04x** Rust `17.1 ms`, **1.38x** Go `22.5 ms`, **3.66x** Node/V8 `59.9 ms`, **3.94x** Bun/JSC `64.5 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.6 ms** (**1.02x** Rust `13.9 ms`, **1.82x** Go `24.8 ms`, **2.03x** Node/V8 `27.7 ms`, **4.24x** Bun/JSC `57.6 ms`; C++ `13.1 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.5 ms** (hardware FP latency floor: C++ `46.8 ms`, Rust `46.9 ms`, Go `46.9 ms`, Node/V8 `46.6 ms`, Bun/JSC `46.4 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 17.2 ms** (**1.15x** faster than C++ `19.7 ms`, **1.22x** Go `20.9 ms`, **1.36x** Node/V8 `23.4 ms`, **2.25x** Bun/JSC `38.6 ms`; Rust `-O` `13.3 ms` via cross-iteration 2-way `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 8.42 ms** (**1.18x** faster than Rust `9.94 ms`, **1.93x** Go `16.2 ms`, **2.12x** Node/V8 `17.8 ms`, **2.34x** Bun/JSC `19.7 ms`; matched switch-dispatched unchecked C++ `7.47 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 5.19 ms** (**1.46x** Node/V8 `7.60 ms`, **2.34x** Bun/JSC `12.1 ms`; Rust `4.98 ms` at `0.96x`, Go `4.30 ms`, matched switch-dispatched unchecked C++ `3.71 ms`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
