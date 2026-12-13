# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.82x faster** overall geometric mean (`2.815x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.45x faster** overall geometric mean (`2.449x`).
- **Alien (`-O2`) vs Go 1.27:** **1.82x faster** overall geometric mean (`1.815x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.41x faster** overall geometric mean (`1.410x`), beating Rust on 8 of 11 benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue`, `Sieve`, `Permute`, `Bounce`, `Mandelbrot`) with `Richards` (`0.963x`) and `Queens` (`0.964x`) right at parity.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.19x faster** overall geometric mean (`1.194x`) against hand-devirtualized unchecked C++, beating or tying C++ on 9 of 11 benchmarks (`Storage`, `NBody`, `Towers`, `Sieve`, `List`, `Queens`, `Permute`, `Mandelbrot`, `Bounce`) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.0 ms** (**#1 overall**: **5.33x** C++ `192.2 ms`, **9.96x** Rust `359.0 ms`, **17.75x** Go `639.7 ms`, **1.94x** Node/V8 `69.8 ms`, **3.08x** Bun/JSC `111.0 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.6 ms** (**#1 overall**: **1.18x** C++ `12.5 ms`, **2.35x** Rust `24.8 ms`, **1.48x** Go `15.6 ms`, **7.10x** Node/V8 `74.9 ms`, **7.55x** Bun/JSC `79.7 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.5 ms** (**#1 overall**: **1.12x** C++ `20.7 ms`, **1.12x** Rust `20.7 ms`, **1.99x** Go `36.9 ms`, **3.63x** Node/V8 `67.2 ms`, **2.97x** Bun/JSC `55.1 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.79 ms** (**1.10x** C++ `7.45 ms`, **1.99x** Go `13.5 ms`, **5.43x** Node/V8 `36.9 ms`, **4.67x** Bun/JSC `31.7 ms`; Rust `6.55 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.6 ms** (**#1 overall**: **1.11x** C++ `21.8 ms`, **1.71x** Rust `33.6 ms`, **1.22x** Go `24.0 ms`, **2.38x** Node/V8 `46.8 ms`, **2.08x** Bun/JSC `40.9 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.1 ms** (**#1 overall**: **1.03x** C++ `16.5 ms`, **1.05x** Rust `16.8 ms`, **1.41x** Go `22.7 ms`, **3.81x** Node/V8 `61.2 ms`, **3.94x** Bun/JSC `63.3 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.7 ms** (tied `#1` at **1.00x** C++ `13.7 ms`, **1.02x** Rust `14.0 ms`, **1.81x** Go `24.9 ms`, **2.06x** Node/V8 `28.3 ms`, **3.36x** Bun/JSC `46.0 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 46.8 ms** (**#1 overall** at hardware FP latency floor: **1.01x** C++ `47.3 ms`, **1.00x** Rust `46.8 ms`, **1.01x** Go `47.1 ms`, **1.005x** Node/V8 `47.0 ms`, **1.003x** Bun/JSC `46.9 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.3 ms** (**1.19x** faster than C++ `19.5 ms`, **1.26x** Go `20.6 ms`, **1.41x** Node/V8 `23.1 ms`, **2.09x** Bun/JSC `34.1 ms`; Rust `-O` `13.3 ms` via cross-pair SoA-transposed `sqrtpd`/`divpd`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 8.25 ms** (**1.21x** faster than Rust `9.98 ms`, **2.07x** Go `17.0 ms`, **1.80x** Node/V8 `14.9 ms`, **2.02x** Bun/JSC `16.7 ms`; within `9.1%` of matched switch-dispatched unchecked C++ `7.50 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 5.18 ms** (**1.46x** Node/V8 `7.58 ms`, **2.34x** Bun/JSC `12.1 ms`; `0.963x` Rust `4.99 ms`, Go `4.28 ms`, matched switch-dispatched unchecked C++ `3.78 ms`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
