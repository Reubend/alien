# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`d45d0d10c9`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.88x faster** overall geometric mean (`2.875x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.60x faster** overall geometric mean (`2.597x`).
- **Alien (`-O2`) vs Go 1.27:** **1.90x faster** overall geometric mean (`1.904x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.47x faster** overall geometric mean (`1.469x`), beating Rust on **10 of 11** benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue` **1.38x**, `Sieve`, `Richards` **1.11x**, `Permute`, `NBody` **1.03x**, `Mandelbrot` **1.002x**, and `Queens` **1.001x**), with `Bounce` (`0.990x`) within 1%.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.23x faster** overall geometric mean (`1.234x`) against hand-devirtualized unchecked C++, beating C++ on **9 of 11** benchmarks (`Storage`, `NBody` **1.50x**, `Towers`, `Sieve`, `Queens` **1.12x**, `List`, `Permute`, `DeltaBlue` **1.01x**, and `Mandelbrot` **1.005x**) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 41.78 ms** (**#1 overall**: **4.59x** C++ `191.73 ms`, **8.53x** Rust `356.43 ms`, **15.28x** Go `638.15 ms`, **1.73x** Node/V8 `72.27 ms`, **2.63x** Bun/JSC `109.98 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 13.01 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.50x** faster than C++ `19.46 ms`, **1.03x** Rust `13.43 ms`, **1.83x** Go `23.74 ms`, **2.17x** Node/V8 `28.18 ms`, **2.61x** Bun/JSC `33.93 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.36 ms** (**#1 overall**: **1.21x** C++ `12.52 ms`, **2.40x** Rust `24.89 ms`, **1.52x** Go `15.73 ms`, **7.17x** Node/V8 `74.22 ms`, **7.78x** Bun/JSC `80.56 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 17.72 ms** (**#1 overall**: **1.18x** C++ `20.82 ms`, **1.18x** Rust `20.95 ms`, **2.08x** Go `36.80 ms`, **3.61x** Node/V8 `64.05 ms`, **3.08x** Bun/JSC `54.50 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.66 ms** (**#1 overall**: **1.12x** C++ `7.46 ms`, **1.001x** Rust `6.67 ms`, **2.06x** Go `13.70 ms`, **5.62x** Node/V8 `37.44 ms`, **4.82x** Bun/JSC `32.12 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.34 ms** (**#1 overall**: **1.09x** C++ `21.12 ms`, **1.73x** Rust `33.49 ms`, **1.25x** Go `24.20 ms`, **2.44x** Node/V8 `47.21 ms`, **2.02x** Bun/JSC `39.03 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.95 ms** (**#1 overall**: **1.04x** C++ `16.59 ms`, **1.05x** Rust `16.73 ms`, **1.42x** Go `22.67 ms`, **3.85x** Node/V8 `61.43 ms`, **4.01x** Bun/JSC `63.91 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.51 ms** (**#1 overall**: **1.01x** matched switch-dispatched unchecked C++ `7.61 ms`, **1.38x** Rust `10.34 ms`, **2.18x** Go `16.38 ms`, **2.04x** Node/V8 `15.32 ms`, **2.12x** Bun/JSC `15.91 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 46.89 ms** (hardware FP latency floor: **1.005x** C++ `47.10 ms`, **1.002x** Rust `46.99 ms`, **1.003x** Go `47.04 ms`; Node/V8 `46.54 ms`, Bun/JSC `46.46 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.96 ms** (**1.77x** Go `24.72 ms`, **1.98x** Node/V8 `27.64 ms`, **3.06x** Bun/JSC `42.75 ms`; C++ `13.64 ms` at `0.977x`, Rust `13.83 ms` at `0.990x`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.52 ms** (**1.11x** faster than Rust `5.00 ms`, **1.76x** Node/V8 `7.95 ms`, **2.69x** Bun/JSC `12.16 ms`; Go `4.32 ms` at `0.957x`, matched switch-dispatched unchecked C++ `3.70 ms` at `0.820x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
