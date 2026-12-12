# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.84x faster** overall geometric mean (`2.843x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.41x faster** overall geometric mean (`2.413x`).
- **Alien (`-O2`) vs Go 1.27:** **1.82x faster** overall geometric mean (`1.816x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.40x faster** overall geometric mean (`1.397x`), beating Rust on 8 of 11 benchmarks (`Storage`, `Towers`, `List`, `Permute`, `Sieve`, `Bounce`, `DeltaBlue`, `Queens`) and tying `Mandelbrot`.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.16x faster** overall geometric mean (`1.164x`) against hand-devirtualized unchecked C++, beating C++ on 9 of 11 benchmarks (`Storage`, `NBody`, `Queens`, `Sieve`, `Towers`, `List`, `Permute`, `Bounce`, `Mandelbrot`) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 37.4 ms** (**#1 overall**: **5.23x** C++ `195.6 ms`, **9.58x** Rust `358.3 ms`, **16.76x** Go `627.0 ms`, **1.85x** Node/V8 `69.1 ms`, **3.07x** Bun/JSC `114.8 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 11.1 ms** (**#1 overall**: **1.12x** C++ `12.4 ms`, **2.23x** Rust `24.8 ms`, **1.40x** Go `15.6 ms`, **6.72x** Node/V8 `74.7 ms`, **7.19x** Bun/JSC `79.9 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.4 ms** (**#1 overall**: **1.12x** C++ `20.6 ms`, **1.14x** Rust `21.0 ms`, **2.06x** Go `37.9 ms`, **3.83x** Node/V8 `70.4 ms`, **3.11x** Bun/JSC `57.2 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.70 ms** (**#1 overall**: **1.14x** C++ `7.65 ms`, **1.01x** Rust `6.79 ms`, **2.04x** Go `13.7 ms`, **6.08x** Node/V8 `40.7 ms`, **5.35x** Bun/JSC `35.8 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.7 ms** (**#1 overall**: **1.09x** C++ `21.4 ms`, **1.73x** Rust `34.0 ms`, **1.24x** Go `24.3 ms`, **2.40x** Node/V8 `47.2 ms`, **2.40x** Bun/JSC `47.2 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.1 ms** (**#1 overall**: **1.07x** C++ `17.3 ms`, **1.21x** Rust `19.4 ms`, **1.91x** Go `30.7 ms`, **3.81x** Node/V8 `61.3 ms`, **3.95x** Bun/JSC `63.4 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.7 ms** (**#1 overall**: **1.01x** C++ `13.7 ms`, **1.03x** Rust `14.0 ms`, **1.83x** Go `25.0 ms`, **2.02x** Node/V8 `27.6 ms`, **3.28x** Bun/JSC `44.8 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.0 ms** (tied at the hardware FP latency floor with C++ `47.1 ms`, Rust `46.9 ms`, Go `47.0 ms`, Node/V8 `46.6 ms`, Bun/JSC `46.4 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.3 ms** (**1.19x** faster than C++ `19.4 ms`, **1.34x** Go `21.8 ms`, **1.44x** Node/V8 `23.5 ms`, **2.08x** Bun/JSC `33.9 ms`; Rust `-O` `13.4 ms` via packed 2-way `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 9.85 ms** (**1.02x** faster than Rust `10.00 ms`, **1.61x** Go `15.9 ms`, **1.56x** Node/V8 `15.4 ms`, **1.95x** Bun/JSC `19.2 ms`; matched switch-dispatched unchecked C++ `7.42 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 5.55 ms** (**1.35x** Node/V8 `7.49 ms`, **2.14x** Bun/JSC `11.9 ms`; Rust `4.97 ms`, Go `4.26 ms`, matched switch-dispatched unchecked C++ `3.73 ms`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
