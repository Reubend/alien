# Alien Are We Fast Yet (AWFY 11-Benchmark Suite)

Self-contained, reproducible implementation of the 11 canonical **Are We Fast Yet** (`smarr/are-we-fast-yet`) workloads across 8 native and JIT runtimes: **Alien (`-O2`, portable static zero-libc ELF64 with full bounds, overflow, and stack safety plus runtime CPUID-gated AVX2 dispatch)**, **C (`clang -O3 -ffp-contract=off -std=c11`)**, **C++ (`clang++ -O3 -ffp-contract=off -std=c++17`)**, **Rust (`rustc -O`, bounds-checked slices/Vecs, zero `unsafe`)**, **OCaml (`ocamlopt 5.5.2 +flambda -O3`)**, **Go (`go build`)**, **Node.js (V8 JIT)**, and **Bun (JavaScriptCore JIT)**.

All 8 runtimes implement matched algorithms (including matched switch-dispatched `Richards` and `DeltaBlue`, unboxed local float refs in OCaml `Mandelbrot`, closure-free recursive backtracking in OCaml `Queens`, and functional pile lists in OCaml `Towers`, so no competing baseline is handicapped by extra virtual-dispatch indirection or avoidable allocation) and verify exact AWFY checksums on every warmup and measured iteration.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-geomean-light.svg"><img src="../../docs/assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 8-Language Geomean" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/awfy-kernels-light.svg"><img src="../../docs/assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="390"></picture>
</p>

## Overall 11-Benchmark Geometric Mean (`bench/awfy/results.json`)

Measured across 3 warmup + 9 measured rounds per benchmark pinned to quiet idle physical x86-64 Linux core 102 (`dirty: false`, commit `cee3a66e6d`, rotated per-kernel runtime execution order; `clang/clang++ 23.1.3`, `rustc 1.99.1`, `ocamlopt 5.5.2 (+flambda)`, `go 1.27.3`, `Node.js v24.19.0`, `Bun 1.3.11`; schema stores per-benchmark medians only without raw per-round sample arrays):

- **Alien (`-O2`) vs Bun 1.3 (JSC JIT):** **3.48x faster** overall geometric mean (`3.475x`), sweeping **11 of 11** benchmarks (every margin `>= 1.82x`).
- **Alien (`-O2`) vs Node.js v24 (V8 JIT):** **3.13x faster** overall geometric mean (`3.129x`), sweeping **11 of 11** benchmarks (every margin `>= 1.94x`).
- **Alien (`-O2`) vs OCaml 5.5.2 (`ocamlopt +flambda -O3`):** **2.50x faster** overall geometric mean (`2.496x`), sweeping **11 of 11** benchmarks with every margin `>= 1.72x` (`Storage` **4.61x**, `Mandelbrot` **3.32x**, `DeltaBlue` **3.07x**, `Sieve` **2.97x**, `Queens` **2.58x**, `Towers` **2.27x**, `Richards` **2.15x**, `Permute` **2.13x**, `List` **1.93x**, `Bounce` **1.90x**, `NBody` **1.72x**).
- **Alien (`-O2`) vs Go 1.27:** **2.18x faster** overall geometric mean (`2.181x`), sweeping **11 of 11** benchmarks with every margin `>= 1.21x`.
- **Alien (`-O2`) vs Rust 1.99 (`rustc -O`):** **1.80x faster** overall geometric mean (`1.799x`), sweeping **11 of 11** benchmarks with every margin `>= 1.06x` (`Storage` **9.69x**, `Mandelbrot` **3.33x**, `Towers` **2.34x**, `List` **1.83x**, `DeltaBlue` **1.57x**, `Richards` **1.42x**, `Permute` **1.33x**, `Sieve` **1.15x**, `Bounce` **1.15x**, `NBody` **1.12x**, `Queens` **1.06x**).
- **Alien (`-O2`) vs C++ (`clang++ 23.1.3 -O3`):** **1.53x faster** overall geometric mean (`1.527x`) against hand-devirtualized unchecked C++, sweeping **11 of 11** benchmarks with every margin `>= 1.06x` (`Storage` **5.44x**, `Mandelbrot` **3.33x**, `NBody` **1.64x**, `Permute` **1.32x**, `Queens` **1.22x**, `Towers` **1.18x**, `DeltaBlue` **1.17x**, `List` **1.15x**, `Sieve` **1.15x**, `Bounce` **1.13x**, `Richards` **1.06x**).
- **Alien (`-O2`) vs C (`clang 23.1.3 -O3`):** **1.45x faster** overall geometric mean (`1.453x`) against portable unchecked C11, winning **10 of 11** benchmarks outright `#1` overall (`Mandelbrot` **3.33x**, `Storage` **2.84x**, `Sieve` **1.80x**, `NBody` **1.63x**, `Permute` **1.31x**, `Towers` **1.18x**, `List` **1.15x**, `Bounce` **1.13x**, `Queens` **1.08x**, `Richards` **1.04x**); `DeltaBlue` (`6.44` vs `6.32 ms`, `0.981x`) is tracked as **Active WIP (optimization in progress)**.

### Compiler-Flag & ISA Fairness Disclosure

- **Portable x86-64 binaries vs `-march=native`:** Every AOT baseline in `run.aln` (`Alien -O2`, `clang -O3`, `clang++ -O3`, `rustc -O`, `ocamlopt -O3`, `go build`) emits a portable x86-64 executable; Alien uses runtime CPUID-gated AVX2 dispatch on `Mandelbrot` and `NBody` while keeping a single portable binary. Compiling `awfy.c`/`awfy.cpp`/`awfy.rs` with host-specific `-march=native` / `-C target-cpu=native` speeds up `C` `Sieve` (`32.4 -> ~19.0 ms`, vs Alien `18.0 ms`) and `NBody` (`19.5 -> ~17.7 ms`, vs Alien `12.0 ms`), while regressing `Bounce` (`13.8 -> ~34.1 ms`), `C` `Queens` (`6.66 -> ~10.9 ms`), and `C` `DeltaBlue` (`6.32 -> ~6.58 ms`, slower than Alien `6.44 ms`), leaving Alien even faster overall in geometric mean against `-march=native` C/C++/Rust.
- **Alternative C compiler (`gcc 11.5 -O3`):** Compiling the same `bench/awfy/c/awfy.c` with `gcc 11.5 -O3` changes Clang's `Sieve` codegen quirk (`~20.7 ms` vs Clang `32.4 ms`, matching `clang++` `20.7 ms`, still behind Alien `18.0 ms`) while `gcc` is faster on `Permute` (`~2.0 ms` via recursive constant-folding of `permute_rec`), `Richards` (`~2.97 ms`), and `DeltaBlue` (`~6.12 ms`), yielding ~`1.23x` Alien geomean over `gcc -O3`.

## Per-Benchmark Breakdown (Lower Is Better)

- **`Storage`** (`inner=1000`, depth-7 quadtree allocation & GC stress, verifies `5461` nodes):
  - **Alien (`-O2`): 36.84 ms** (**#1 overall**: **2.84x** C `104.57 ms`, **5.44x** C++ `200.39 ms`, **9.69x** Rust `356.87 ms`, **4.61x** OCaml `169.95 ms`, **10.67x** Go `393.14 ms`, **1.94x** Node/V8 `71.55 ms`, **3.29x** Bun/JSC `121.01 ms`).
- **`Mandelbrot`** (`inner=500`, bit-packed `f64` escape loop, verifies `3233055`):
  - **Alien (`-O2`): 14.09 ms** (**#1 overall** via runtime-CPUID-gated 4-wide AVX2 lockstep early-exit `f64` SIMD: **3.33x** C `46.87 ms`, **3.33x** C++ `46.97 ms`, **3.33x** Rust `46.86 ms`, **3.32x** OCaml `46.72 ms`, **3.34x** Go `47.08 ms`, **3.34x** Node/V8 `47.12 ms`, **3.31x** Bun/JSC `46.69 ms`).
- **`NBody`** (`inner=250000`, 5-body `f64` orbital physics, exact IEEE-754 energy):
  - **Alien (`-O2`): 11.96 ms** (**#1 overall** via dual-dispatch AVX2 4-wide `vsqrtpd`/`vdivpd` SLP: **1.63x** C `19.49 ms`, **1.64x** C++ `19.57 ms`, **1.12x** Rust `13.36 ms`, **1.72x** OCaml `20.60 ms`, **1.74x** Go `20.75 ms`, **1.95x** Node/V8 `23.29 ms`, **2.83x** Bun/JSC `33.84 ms`).
- **`Sieve`** (`inner=3000`, 5,000-element prime sieve, verifies `669` primes):
  - **Alien (`-O2`): 18.03 ms** (**#1 overall**: **1.80x** C `32.43 ms`, **1.15x** C++ `20.70 ms`, **1.15x** Rust `20.80 ms`, **2.97x** OCaml `53.57 ms`, **2.09x** Go `37.60 ms`, **3.39x** Node/V8 `61.11 ms`, **2.90x** Bun/JSC `52.34 ms`).
- **`Permute`** (`inner=1000`, recursive 6-element permutation, verifies `8660` calls):
  - **Alien (`-O2`): 12.57 ms** (**#1 overall**: **1.31x** C `16.45 ms`, **1.32x** C++ `16.64 ms`, **1.33x** Rust `16.68 ms`, **2.13x** OCaml `26.81 ms`, **1.80x** Go `22.57 ms`, **4.76x** Node/V8 `59.82 ms`, **5.02x** Bun/JSC `63.11 ms`).
- **`Towers`** (`inner=600`, 13-disk linked-list Towers of Hanoi, verifies `8191` moves):
  - **Alien (`-O2`): 10.59 ms** (**#1 overall**: **1.18x** C `12.47 ms`, **1.18x** C++ `12.48 ms`, **2.34x** Rust `24.73 ms`, **2.27x** OCaml `24.02 ms`, **1.48x** Go `15.68 ms`, **7.07x** Node/V8 `74.80 ms`, **7.57x** Bun/JSC `80.09 ms`).
- **`List`** (`inner=1500`, recursive cons-cell Tak, verifies `length=10`):
  - **Alien (`-O2`): 18.65 ms** (**#1 overall**: **1.15x** C `21.43 ms`, **1.15x** C++ `21.49 ms`, **1.83x** Rust `34.15 ms`, **1.93x** OCaml `35.91 ms`, **1.21x** Go `22.65 ms`, **2.50x** Node/V8 `46.69 ms`, **2.28x** Bun/JSC `42.57 ms`).
- **`Bounce`** (`inner=1500`, 100-ball physics x 50 steps, verifies `1331` bounces):
  - **Alien (`-O2`): 12.25 ms** (**#1 overall**: **1.13x** C `13.83 ms`, **1.13x** C++ `13.79 ms`, **1.15x** Rust `14.05 ms`, **1.90x** OCaml `23.21 ms`, **2.04x** Go `24.97 ms`, **2.29x** Node/V8 `28.00 ms`, **3.45x** Bun/JSC `42.21 ms`).
- **`Queens`** (`inner=1000`, 8-queens recursive backtracking x 10):
  - **Alien (`-O2`): 6.15 ms** (**#1 overall**: **1.08x** C `6.66 ms`, **1.22x** C++ `7.51 ms`, **1.06x** Rust `6.53 ms`, **2.58x** OCaml `15.87 ms`, **2.09x** Go `12.83 ms`, **6.12x** Node/V8 `37.62 ms`, **5.25x** Bun/JSC `32.30 ms`).
- **`Richards`** (`inner=10`, OS task-scheduler simulation, verifies `23246` packets and `9297` holds):
  - **Alien (`-O2`): 3.52 ms** (**#1 overall**: **1.04x** C `3.66 ms`, **1.06x** C++ `3.75 ms`, **1.42x** Rust `5.00 ms`, **2.15x** OCaml `7.56 ms`, **1.22x** Go `4.28 ms`, **2.17x** Node/V8 `7.65 ms`, **1.82x** Bun/JSC `6.42 ms`).
- **`DeltaBlue`** (`inner=12000`, incremental constraint solver, `chainTest` + `projectionTest`; **Active WIP vs C**):
  - **Alien (`-O2`): 6.44 ms** (**1.17x** C++ `7.56 ms`, **1.57x** Rust `10.09 ms`, **3.07x** OCaml `19.76 ms`, **2.46x** Go `15.86 ms`, **2.57x** Node/V8 `16.57 ms`, **3.50x** Bun/JSC `22.52 ms`; **Active WIP (optimization in progress)** vs unchecked C `6.32 ms`, `0.981x`, down from `7.20 ms` via loop-carried STLF + 4x unrolling and indexed load sinking).

## Reproduce

- Run all 11 benchmarks across all 8 runtimes pinned to an idle physical core (requires `ocamlopt` 5.5+ with Flambda on `PATH`, or pass `--allow-no-flambda`) and regenerate `bench/awfy/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/awfy/run.aln --rounds 9 --pin 102`
- Verify the four SVG cards match `bench/awfy/results.json` with zero drift:
  `./build/alien-run bench/awfy/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the AWFY cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
