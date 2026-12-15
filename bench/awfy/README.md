# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark pinned to logical CPU 41 on x86-64 Linux (`e5f3803037`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays or CPU index, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.69x faster** overall geometric mean (`3.694x`), sweeping **11 of 11** benchmarks.
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.17x faster** overall geometric mean (`3.169x`), sweeping **11 of 11** benchmarks.
- **Alien (`-O2`) vs Go 1.27:** **2.21x faster** overall geometric mean (`2.212x`), sweeping **11 of 11** benchmarks (including `Richards` `3.16` vs `4.47 ms`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.80x faster** overall geometric mean (`1.800x`), sweeping **11 of 11** benchmarks (`Storage` **9.85x**, `Mandelbrot` **3.33x**, `Towers` **2.35x**, `List` **1.81x**, `Richards` **1.59x**, `DeltaBlue` **1.39x**, `Permute` **1.32x**, `Sieve` **1.16x**, `Bounce` **1.13x**, `NBody` **1.12x**, `Queens` **1.07x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.52x faster** overall geometric mean (`1.518x`) against hand-devirtualized unchecked C++, sweeping **11 of 11** benchmarks (`Storage` **5.23x**, `Mandelbrot` **3.33x**, `NBody` **1.64x**, `Permute` **1.32x**, `Queens` **1.22x**, `Richards` **1.21x**, `Towers` **1.19x**, `Sieve` **1.16x**, `List` **1.15x**, `Bounce` **1.08x**, and `DeltaBlue` **1.04x**) while retaining full bounds, overflow, and stack safety.

## Per-Benchmark Breakdown (Lower Is Better, 11/11 `#1`)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 37.00 ms** (**#1 overall**: **5.23x** C++ `193.41 ms`, **9.85x** Rust `364.59 ms`, **11.75x** Go `434.58 ms`, **1.93x** Node/V8 `71.40 ms`, **2.93x** Bun/JSC `108.54 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.09 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.33x** faster than C++ `46.91 ms`, **3.33x** Rust `46.93 ms`, **3.34x** Go `47.01 ms`, **3.32x** Node/V8 `46.80 ms`, **3.30x** Bun/JSC `46.54 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.97 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.64x** faster than C++ `19.64 ms`, **1.12x** Rust `13.36 ms`, **1.75x** Go `20.95 ms`, **1.96x** Node/V8 `23.41 ms`, **2.85x** Bun/JSC `34.10 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.68 ms** (**#1 overall**: **1.32x** C++ `16.73 ms`, **1.32x** Rust `16.79 ms`, **1.78x** Go `22.52 ms`, **4.79x** Node/V8 `60.76 ms`, **5.03x** Bun/JSC `63.79 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 3.16 ms** (**#1 overall**: **1.21x** faster than C++ `3.83 ms`, **1.59x** faster than Rust `5.03 ms`, **1.41x** faster than Go `4.47 ms`, **2.54x** Node/V8 `8.03 ms`, **3.91x** Bun/JSC `12.36 ms`) via AWFY R24 MIR/x86-64 passes (`add32-ri`, reloc-bridge, `xor32-setcc`, `sink-shl`, and `cmov` STLF forwarding) while keeping full bounds and 32-bit overflow safety.
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.57 ms** (**#1 overall**: **1.19x** C++ `12.56 ms`, **2.35x** Rust `24.84 ms`, **1.49x** Go `15.71 ms`, **7.10x** Node/V8 `75.06 ms`, **7.61x** Bun/JSC `80.44 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.16 ms** (**#1 overall**: **1.22x** C++ `7.55 ms`, **1.07x** Rust `6.59 ms`, **2.10x** Go `12.96 ms`, **6.13x** Node/V8 `37.76 ms`, **5.27x** Bun/JSC `32.49 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 18.68 ms** (**#1 overall**: **1.15x** C++ `21.43 ms`, **1.81x** Rust `33.80 ms`, **1.22x** Go `22.81 ms`, **2.53x** Node/V8 `47.25 ms`, **2.19x** Bun/JSC `40.89 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.33 ms** (**#1 overall**: **1.08x** C++ `13.26 ms`, **1.13x** Rust `13.98 ms`, **2.05x** Go `25.24 ms`, **2.28x** Node/V8 `28.16 ms`, **3.53x** Bun/JSC `43.52 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 17.95 ms** (**#1 overall**: **1.16x** C++ `20.77 ms`, **1.16x** Rust `20.86 ms`, **2.09x** Go `37.51 ms`, **3.45x** Node/V8 `61.87 ms`, **2.98x** Bun/JSC `53.43 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.37 ms** (**#1 overall**: **1.04x** matched switch-dispatched unchecked C++ `7.68 ms`, **1.39x** Rust `10.27 ms`, **2.20x** Go `16.22 ms`, **2.45x** Node/V8 `18.06 ms`, **3.49x** Bun/JSC `25.69 ms`).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
