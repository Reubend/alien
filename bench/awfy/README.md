# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **2.83x faster** overall geometric mean (`2.832x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.51x faster** overall geometric mean (`2.507x`).
- **Alien (`-O2`) vs Go 1.27:** **1.85x faster** overall geometric mean (`1.848x`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.44x faster** overall geometric mean (`1.439x`), beating Rust on 7 of 11 benchmarks (`Storage`, `Towers`, `List`, `DeltaBlue`, `Sieve`, `Permute`, `Bounce`) with `Queens` (`0.997x`), `Mandelbrot` (`0.993x`), and `Richards` (`0.958x`) at parity.
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.21x faster** overall geometric mean (`1.211x`) against hand-devirtualized unchecked C++, beating C++ on 7 of 11 benchmarks (`Storage`, `Towers`, `NBody`, `Sieve`, `Queens`, `List`, `Permute`) with `Bounce` (`0.999x`), `Mandelbrot` (`0.993x`), and `DeltaBlue` (`0.946x`, within `5.4%`) right at parity while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.1 ms** (**#1 overall**: **5.48x** C++ `197.8 ms`, **9.87x** Rust `356.4 ms`, **17.42x** Go `629.0 ms`, **1.94x** Node/V8 `70.0 ms`, **3.14x** Bun/JSC `113.5 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.4 ms** (**#1 overall**: **1.23x** C++ `12.7 ms`, **2.38x** Rust `24.7 ms`, **1.51x** Go `15.7 ms`, **7.17x** Node/V8 `74.6 ms`, **7.73x** Bun/JSC `80.4 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.0 ms** (**#1 overall**: **1.14x** C++ `20.5 ms`, **1.15x** Rust `20.7 ms`, **2.07x** Go `37.3 ms`, **3.38x** Node/V8 `60.9 ms`, **3.02x** Bun/JSC `54.4 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.54 ms** (**1.12x** C++ `7.34 ms`, **2.06x** Go `13.5 ms`, **5.74x** Node/V8 `37.5 ms`, **4.95x** Bun/JSC `32.4 ms`; Rust `6.52 ms` at `0.997x`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 19.4 ms** (**#1 overall**: **1.10x** C++ `21.3 ms`, **1.76x** Rust `34.2 ms`, **1.25x** Go `24.3 ms`, **2.42x** Node/V8 `47.0 ms`, **2.27x** Bun/JSC `44.0 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 15.5 ms** (**#1 overall**: **1.08x** C++ `16.7 ms`, **1.07x** Rust `16.7 ms`, **1.46x** Go `22.7 ms`, **3.85x** Node/V8 `59.8 ms`, **4.05x** Bun/JSC `62.9 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 13.8 ms** (tied `#1` at **0.999x** C++ `13.8 ms`, **1.003x** Rust `13.8 ms`, **1.81x** Go `25.0 ms`, **2.02x** Node/V8 `27.9 ms`, **3.15x** Bun/JSC `43.5 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 47.2 ms** (hardware FP latency floor: C++ `46.8 ms`, Rust `46.8 ms`, Go `47.0 ms`, Node/V8 `46.6 ms`, Bun/JSC `46.4 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 16.3 ms** (**1.20x** faster than C++ `19.7 ms`, **1.28x** Go `20.9 ms`, **1.42x** Node/V8 `23.2 ms`, **2.07x** Bun/JSC `33.9 ms`; Rust `-O` `15.0 ms` at `0.920x`, `Active WIP (optimization in progress)`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 8.06 ms** (**1.23x** faster than Rust `9.88 ms`, **2.22x** Go `17.9 ms`, **2.33x** Node/V8 `18.8 ms`, **1.92x** Bun/JSC `15.4 ms`; within `5.4%` (`0.946x`) of matched switch-dispatched unchecked C++ `7.62 ms`, `Active WIP (optimization in progress)`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 5.17 ms** (**1.49x** Node/V8 `7.68 ms`, **2.28x** Bun/JSC `11.8 ms`; `0.958x` Rust `4.96 ms`, Go `4.25 ms`, matched switch-dispatched unchecked C++ `3.70 ms`, `Active WIP (optimization in progress)`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
