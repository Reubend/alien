# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`e20c4baf66`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays or CPU index, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.52x faster** overall geometric mean (`3.521x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.12x faster** overall geometric mean (`3.117x`).
- **Alien (`-O2`) vs Go 1.27:** **2.13x faster** overall geometric mean (`2.125x`), sweeping Go on **11 of 11** benchmarks (including `Richards` `3.24` vs `4.27 ms`).
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.77x faster** overall geometric mean (`1.765x`), beating Rust on **9 of 11** benchmarks (`Storage` **10.43x**, `Mandelbrot` **3.34x**, `Towers` **2.36x**, `List` **1.83x**, `Richards` **1.54x**, `DeltaBlue` **1.39x**, `Permute` **1.34x**, `NBody` **1.12x**, `Sieve` **1.10x**), sitting `0.4%` behind Rust on `Queens` (`6.56` vs `6.54 ms`, `0.996x`, Active WIP) and `Bounce` trailing by `2.0%` (`14.09` vs `13.82 ms`, Active WIP).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.49x faster** overall geometric mean (`1.488x`) against hand-devirtualized unchecked C++, beating C++ on **10 of 11** benchmarks (`Storage` **5.19x**, `Mandelbrot` **3.33x**, `NBody` **1.63x**, `Permute` **1.33x**, `Towers` **1.20x**, `List` **1.16x**, `Richards` **1.15x**, `Queens` **1.15x**, `Sieve` **1.09x**, and `DeltaBlue` **1.07x**) while retaining full bounds, overflow, and stack safety (`Bounce` trails C++ `13.85 ms` by `1.7%`, Active WIP).

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.96 ms** (**#1 overall**: **5.19x** C++ `191.78 ms`, **10.43x** Rust `385.37 ms`, **11.01x** Go `406.85 ms`, **1.89x** Node/V8 `69.71 ms`, **3.09x** Bun/JSC `114.36 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.05 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.33x** faster than C++ `46.84 ms`, **3.34x** Rust `46.92 ms`, **3.36x** Go `47.25 ms`, **3.34x** Node/V8 `46.90 ms`, **3.33x** Bun/JSC `46.84 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 12.01 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.63x** faster than C++ `19.56 ms`, **1.12x** Rust `13.39 ms`, **1.67x** Go `20.02 ms`, **1.95x** Node/V8 `23.47 ms`, **2.81x** Bun/JSC `33.72 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.60 ms** (**#1 overall**: **1.33x** C++ `16.74 ms`, **1.34x** Rust `16.89 ms`, **1.80x** Go `22.73 ms`, **4.80x** Node/V8 `60.41 ms`, **5.17x** Bun/JSC `65.07 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.49 ms** (**#1 overall**: **1.20x** C++ `12.57 ms`, **2.36x** Rust `24.75 ms`, **1.51x** Go `15.80 ms`, **7.14x** Node/V8 `74.85 ms`, **7.64x** Bun/JSC `80.13 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 18.62 ms** (**#1 overall**: **1.16x** C++ `21.61 ms`, **1.83x** Rust `34.03 ms`, **1.22x** Go `22.67 ms`, **2.53x** Node/V8 `47.20 ms`, **2.11x** Bun/JSC `39.22 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 3.24 ms** (**#1 overall**, newly closed: **1.15x** faster than C++ `3.74 ms`, **1.54x** faster than Rust `5.00 ms`, **1.32x** faster than Go `4.27 ms`, **2.12x** Node/V8 `6.87 ms`, **3.88x** Bun/JSC `12.59 ms`), closed by AWFY R24 MIR/x86-64 passes (`add32-ri`, reloc-bridge, `xor32-setcc`, `sink-shl`, and `cmov` STLF forwarding) while keeping full bounds and 32-bit overflow safety.
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.96 ms** (**#1 overall**: **1.09x** C++ `20.73 ms`, **1.10x** Rust `20.92 ms`, **1.98x** Go `37.53 ms`, **3.28x** Node/V8 `62.11 ms`, **2.78x** Bun/JSC `52.64 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.13 ms** (**#1 overall**: **1.07x** matched switch-dispatched unchecked C++ `7.60 ms`, **1.39x** Rust `9.90 ms`, **2.12x** Go `15.16 ms`, **2.78x** Node/V8 `19.85 ms`, **2.64x** Bun/JSC `18.83 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.56 ms** (**1.15x** C++ `7.57 ms`, **1.97x** Go `12.96 ms`, **5.74x** Node/V8 `37.69 ms`, **4.96x** Bun/JSC `32.58 ms`; `0.4%` behind Rust `6.54 ms` at `0.996x`, regressed from `5.91 ms` in `547aba3f39`, Active WIP).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 14.09 ms** (**1.79x** Go `25.16 ms`, **2.28x** Node/V8 `32.10 ms`, **3.03x** Bun/JSC `42.71 ms`; trails Rust `13.82 ms` [`0.98x`] and C++ `13.85 ms` [`0.98x`], regressed from `12.37 ms` in `547aba3f39`, Active WIP).

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
