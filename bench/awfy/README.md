# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark pinned to logical CPU 22 on x86-64 Linux (`0ea307e1e6`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays or CPU index, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.76x faster** overall geometric mean (`3.762x`), sweeping **11 of 11** benchmarks.
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.11x faster** overall geometric mean (`3.109x`), sweeping **11 of 11** benchmarks.
- **Alien (`-O2`) vs Go 1.27:** **2.15x faster** overall geometric mean (`2.155x`), sweeping **11 of 11** benchmarks (including `Richards` `3.15` vs `4.30 ms`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.78x faster** overall geometric mean (`1.780x`), sweeping **11 of 11** benchmarks (`Storage` **9.71x**, `Mandelbrot` **3.34x**, `Towers` **2.30x**, `List` **1.79x**, `Richards` **1.58x**, `DeltaBlue` **1.39x**, `Permute` **1.34x**, `Bounce` **1.13x**, `Sieve` **1.13x**, `NBody` **1.11x**, `Queens` **1.01x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.52x faster** overall geometric mean (`1.516x`) against hand-devirtualized unchecked C++, sweeping **11 of 11** benchmarks (`Storage` **5.22x**, `Mandelbrot` **3.34x**, `NBody` **1.63x**, `Permute` **1.32x**, `Richards` **1.19x**, `Towers` **1.16x**, `Queens` **1.16x**, `List` **1.14x**, `Bounce` **1.14x**, `Sieve` **1.14x**, and `DeltaBlue` **1.08x**) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better, 11/11 `#1`)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.85 ms** (**#1 overall**: **5.22x** C++ `192.38 ms`, **9.71x** Rust `357.75 ms`, **10.65x** Go `392.57 ms`, **1.89x** Node/V8 `69.59 ms`, **2.86x** Bun/JSC `105.24 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.03 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.34x** faster than C++ `46.92 ms`, **3.34x** Rust `46.92 ms`, **3.35x** Go `47.04 ms`, **3.33x** Node/V8 `46.73 ms`, **3.31x** Bun/JSC `46.48 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.94 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.63x** faster than C++ `19.48 ms`, **1.11x** Rust `13.26 ms`, **1.71x** Go `20.41 ms`, **1.94x** Node/V8 `23.14 ms`, **2.83x** Bun/JSC `33.76 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.52 ms** (**#1 overall**: **1.32x** C++ `16.58 ms`, **1.34x** Rust `16.71 ms`, **1.78x** Go `22.32 ms`, **4.81x** Node/V8 `60.19 ms`, **5.03x** Bun/JSC `62.97 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 3.15 ms** (**#1 overall**: **1.19x** faster than C++ `3.76 ms`, **1.58x** faster than Rust `4.99 ms`, **1.36x** faster than Go `4.30 ms`, **2.41x** Node/V8 `7.59 ms`, **5.85x** Bun/JSC `18.41 ms`) via AWFY R24 MIR/x86-64 passes (`add32-ri`, reloc-bridge, `xor32-setcc`, `sink-shl`, and `cmov` STLF forwarding) while keeping full bounds and 32-bit overflow safety.
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.73 ms** (**#1 overall**: **1.16x** C++ `12.49 ms`, **2.30x** Rust `24.68 ms`, **1.45x** Go `15.58 ms`, **7.01x** Node/V8 `75.22 ms`, **7.47x** Bun/JSC `80.16 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.49 ms** (**#1 overall**: **1.16x** C++ `7.54 ms`, **1.01x** Rust `6.58 ms`, **1.98x** Go `12.85 ms`, **5.79x** Node/V8 `37.56 ms`, **5.00x** Bun/JSC `32.44 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 18.76 ms** (**#1 overall**: **1.14x** C++ `21.35 ms`, **1.79x** Rust `33.61 ms`, **1.22x** Go `22.92 ms`, **2.50x** Node/V8 `46.97 ms`, **2.15x** Bun/JSC `40.27 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.32 ms** (**#1 overall**: **1.14x** C++ `14.00 ms`, **1.13x** Rust `13.98 ms`, **2.03x** Go `25.01 ms`, **2.29x** Node/V8 `28.21 ms`, **3.51x** Bun/JSC `43.28 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.49 ms** (**#1 overall**: **1.14x** C++ `20.99 ms`, **1.13x** Rust `20.85 ms`, **2.02x** Go `37.26 ms`, **3.36x** Node/V8 `62.15 ms`, **2.87x** Bun/JSC `53.13 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.20 ms** (**#1 overall**: **1.08x** matched switch-dispatched unchecked C++ `7.80 ms`, **1.39x** Rust `10.01 ms`, **2.18x** Go `15.70 ms`, **2.38x** Node/V8 `17.10 ms`, **3.36x** Bun/JSC `24.14 ms`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
