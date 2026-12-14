# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`a4da4594dd`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.19x faster** overall geometric mean (`3.194x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.85x faster** overall geometric mean (`2.848x`).
- **Alien (`-O2`) vs Go 1.27:** **2.08x faster** overall geometric mean (`2.082x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.73x faster** overall geometric mean (`1.725x`), sweeping Rust on **11 of 11** benchmarks (`Storage` **7.66x**, `Mandelbrot` **3.34x**, `Towers` **2.36x**, `DeltaBlue` **1.87x**, `List` **1.78x**, `Queens` **1.26x**, `Bounce` **1.24x**, `Sieve` **1.11x**, `Richards` **1.10x**, `Permute` **1.03x**, and `NBody` **1.02x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.37x faster** overall geometric mean (`1.367x`) against hand-devirtualized unchecked C++, winning **9 of 11** benchmarks outright `#1` overall (`Storage` **4.13x**, `Mandelbrot` **3.34x**, `NBody` **1.67x**, `Towers` **1.19x**, `List` **1.12x**, `Queens` **1.11x**, `Sieve` **1.08x**, `Permute` **1.04x**, and `DeltaBlue` **1.01x**) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 46.45 ms** (**#1 overall**: **4.13x** C++ `191.67 ms`, **7.66x** Rust `355.85 ms`, **13.62x** Go `632.78 ms`, **1.60x** Node/V8 `74.45 ms`, **2.42x** Bun/JSC `112.28 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.08 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.34x** faster than C++ `47.02 ms`, **3.34x** Rust `47.02 ms`, **3.32x** Go `46.75 ms`, **3.31x** Node/V8 `46.65 ms`, **3.32x** Bun/JSC `46.68 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 13.01 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.67x** faster than C++ `21.71 ms`, **1.02x** Rust `13.30 ms`, **1.66x** Go `21.63 ms`, **1.80x** Node/V8 `23.46 ms`, **2.60x** Bun/JSC `33.80 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.49 ms** (**#1 overall**: **1.19x** C++ `12.48 ms`, **2.36x** Rust `24.75 ms`, **1.48x** Go `15.51 ms`, **7.11x** Node/V8 `74.62 ms`, **7.63x** Bun/JSC `80.07 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.03 ms** (**#1 overall**: **1.12x** C++ `21.36 ms`, **1.78x** Rust `33.87 ms`, **1.27x** Go `24.07 ms`, **2.47x** Node/V8 `46.97 ms`, **2.37x** Bun/JSC `45.19 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.70 ms** (**#1 overall**: **1.11x** C++ `7.41 ms`, **1.26x** Rust `8.41 ms`, **2.01x** Go `13.46 ms`, **5.60x** Node/V8 `37.49 ms`, **4.77x** Bun/JSC `31.96 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 19.15 ms** (**#1 overall**: **1.08x** C++ `20.73 ms`, **1.11x** Rust `21.18 ms`, **1.95x** Go `37.26 ms`, **3.64x** Node/V8 `69.63 ms`, **2.84x** Bun/JSC `54.28 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.09 ms** (**#1 overall**: **1.04x** C++ `16.71 ms`, **1.03x** Rust `16.59 ms`, **1.41x** Go `22.69 ms`, **3.72x** Node/V8 `59.91 ms`, **3.93x** Bun/JSC `63.29 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.42 ms** (**#1 overall**: **1.01x** matched switch-dispatched unchecked C++ `7.46 ms`, **1.87x** Rust `13.90 ms`, **2.37x** Go `17.59 ms`, **2.36x** Node/V8 `17.50 ms`, **2.15x** Bun/JSC `15.95 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.90 ms** (**1.24x** Rust `17.18 ms`, **1.81x** Go `25.10 ms`, **1.98x** Node/V8 `27.58 ms`, **3.09x** Bun/JSC `42.96 ms`; C++ `13.68 ms` at `0.984x`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.49 ms** (**1.10x** faster than Rust `4.95 ms`, **1.68x** Node/V8 `7.54 ms`, **2.65x** Bun/JSC `11.87 ms`; Go `4.30 ms` at `0.958x`, matched switch-dispatched unchecked C++ `3.70 ms` at `0.824x`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
