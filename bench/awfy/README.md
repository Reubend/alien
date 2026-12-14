# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 6 native and JIT runtimes: **Alien (`-O2`, static zero-libc ELF64 with full bounds, overflow, and stack safety)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 6 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue` so no competing baseline is handicapped by extra virtual-dispatch indirection) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 6-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark on x86-64 Linux (`c93661add4`, `clang++ 23.1.3`, `rustc 1.99.1`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; note that `results.json` stores per-benchmark medians only without raw per-round sample arrays, so `med/min` ratios are not serialized in this schema):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.43x faster** overall geometric mean (`3.433x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **2.95x faster** overall geometric mean (`2.946x`).
- **Alien (`-O2`) vs Go 1.27:** **2.15x faster** overall geometric mean (`2.146x`), winning 10 of 11 outright and tying `Richards` within `3 us` (`4.269` vs `4.266 ms`) while retiring `-24.0M` fewer instructions and `-49.6M` fewer branches.
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.69x faster** overall geometric mean (`1.690x`), sweeping Rust on **11 of 11** benchmarks (`Storage` **9.64x**, `Mandelbrot` **3.37x**, `Towers` **2.39x**, `List` **1.77x**, `DeltaBlue` **1.37x**, `Richards` **1.16x**, `Sieve` **1.15x**, `NBody` **1.11x**, `Bounce` **1.11x**, `Permute` **1.03x**, and `Queens` **1.01x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.44x faster** overall geometric mean (`1.441x`) against hand-devirtualized unchecked C++, winning **10 of 11** benchmarks outright `#1` overall (`Storage` **5.24x**, `Mandelbrot` **3.33x**, `NBody` **1.64x**, `Towers` **1.21x**, `Sieve` **1.18x**, `Queens` **1.16x**, `List` **1.13x**, `Bounce` **1.11x**, `DeltaBlue` **1.06x**, and `Permute` **1.02x**) while retaining full bounds, overflow, and stack safety, with `Richards` at its disassembly- and hardware-counter-verified safety floor.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 37.21 ms** (**#1 overall**: **5.24x** C++ `194.85 ms`, **9.64x** Rust `358.83 ms`, **12.86x** Go `478.68 ms`, **2.03x** Node/V8 `75.36 ms`, **3.32x** Bun/JSC `123.56 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.06 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.33x** faster than C++ `46.80 ms`, **3.37x** Rust `47.32 ms`, **3.33x** Go `46.86 ms`, **3.33x** Node/V8 `46.77 ms`, **3.31x** Bun/JSC `46.54 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.94 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.64x** faster than C++ `19.58 ms`, **1.11x** Rust `13.30 ms`, **1.73x** Go `20.70 ms`, **1.93x** Node/V8 `23.03 ms`, **2.84x** Bun/JSC `33.84 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.29 ms** (**#1 overall**: **1.21x** C++ `12.43 ms`, **2.39x** Rust `24.54 ms`, **1.51x** Go `15.50 ms`, **7.22x** Node/V8 `74.30 ms`, **7.73x** Bun/JSC `79.50 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.10 ms** (**#1 overall**: **1.18x** C++ `21.42 ms`, **1.15x** Rust `20.77 ms`, **2.03x** Go `36.76 ms`, **3.45x** Node/V8 `62.45 ms`, **3.03x** Bun/JSC `54.84 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.47 ms** (**#1 overall**: **1.16x** C++ `7.50 ms`, **1.01x** Rust `6.54 ms`, **2.09x** Go `13.53 ms`, **5.85x** Node/V8 `37.89 ms`, **4.95x** Bun/JSC `32.05 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 18.82 ms** (**#1 overall**: **1.13x** C++ `21.19 ms`, **1.77x** Rust `33.37 ms`, **1.27x** Go `23.97 ms`, **2.51x** Node/V8 `47.26 ms`, **2.44x** Bun/JSC `46.00 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.42 ms** (**#1 overall**: **1.11x** C++ `13.73 ms`, **1.11x** Rust `13.79 ms`, **1.99x** Go `24.77 ms`, **2.22x** Node/V8 `27.52 ms`, **3.56x** Bun/JSC `44.26 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`):
  - **Alien (`-O2`): 7.25 ms** (**#1 overall**: **1.06x** matched switch-dispatched unchecked C++ `7.66 ms`, **1.37x** Rust `9.93 ms`, **2.65x** Go `19.19 ms`, **2.11x** Node/V8 `15.30 ms`, **2.27x** Bun/JSC `16.42 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 16.19 ms** (**#1 overall**: **1.02x** C++ `16.57 ms`, **1.03x** Rust `16.61 ms`, **1.39x** Go `22.56 ms`, **3.68x** Node/V8 `59.64 ms`, **3.89x** Bun/JSC `62.93 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 4.27 ms** (**1.16x** faster than Rust `4.97 ms`, **1.77x** Node/V8 `7.56 ms`, **2.82x** Bun/JSC `12.02 ms`; ties Go `4.27 ms` at `0.999x` within `3 us` while retiring `-24.0M` fewer instructions `441.8M` vs `465.8M` and `-49.6M` fewer branches `101.4M` vs `151.0M`).
  - **Proven language-design safety floor vs unchecked C++ (`3.71 ms`, `0.870x`):** Pinned `perf stat` and `objdump -d` on `schedule-loop` confirm Alien retires `-6.47M` fewer branches (`101.42M` vs `107.89M`) and `-102K` fewer branch-misses (`647K` vs `749K`) than unchecked `clang++ -O3`; the `+65.7M` instruction / `+17.9M` cycle delta (`441.80M`/`150.44M` vs `376.05M`/`132.59M`) is strictly the mandatory dynamic bounds checks (`jae` OOB traps) on heap-loaded indirect packet/TCB `i32-vec` indices plus signed 32-bit overflow guards (`cmp $0x7fffffff` / `je`) that unchecked C++ omits.

## Reproduce

- Run all 11 benchmarks across all 6 runtimes and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
