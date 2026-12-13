# Alien Embedded & Freestanding Safety-Critical Benchmarks

Single-source pure Alien reference modules (`examples/wasm_embedded/{dsp_signal,interlock_fsm,crc8_frame,power_budget}.aln`) benchmarked head-to-head against matched `C` (`clang -O3/-Oz`) and `Rust` (`#![no_std] -O3`) implementations across native freestanding x86-64 ELF64 (`--lib --freestanding`, `0` undefined libc/GC/pthread symbols), native freestanding AArch64 ELF64, and Wasm32 (both 1-page `64 KiB` MCU `--wasm-embedded --wasm-max-pages 1` and speed `-O2`).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/embedded-native-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/embedded-native-light.svg"><img src="../../docs/assets/bench/embedded-native-light.svg" alt="Alien Freestanding Native x86-64 Throughput vs Clang -O3 and Rust no_std" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/embedded-wasm-dark.svg"><source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/embedded-wasm-light.svg"><img src="../../docs/assets/bench/embedded-wasm-light.svg" alt="Alien Wasm32 Embedded 1-Page MCU and V8 Throughput vs Clang" width="390"></picture>
</p>

## Headline Results (`bench/embedded/results.json`)

Measured on `c58d8a1140` (`#842`) across 7 interleaved ABBA rounds with bit-for-bit checksum parity verified on every round (`clang 23.1.3`, `rustc 1.99.1`, `Node.js v24.19.0`), sweeping **8/8 = 100% `#1`** across both freestanding native x86-64 and Wasm32:

- **Native x86-64 `--lib --freestanding -O2` vs `clang -O3` and `rustc no_std -O3` (`4/4 #1`):**
  - `dsp_ring_fold` (2,000 x 50k ring fold): Alien **112.2 ms** (`#1`: **1.08x** Clang `120.8 ms`, **1.08x** Rust `121.1 ms`).
  - `interlock_step` (20M FSM transitions): Alien **56.3 ms** (`#1`: **1.38x** Clang `77.7 ms`, **1.36x** Rust `76.6 ms`).
  - `crc8_pack_verify` (4M pack+verify pairs): Alien **194.3 ms** (`#1`: **1.13x** Clang `218.6 ms`, **1.07x** Rust `207.6 ms`).
  - `power_duty_admit` (10M duty+admit pairs): Alien **35.2 ms** (`#1`: **1.07x** Clang `37.6 ms`, **1.24x** Rust `43.7 ms`; `.text = 944 B`).
- **Freestanding native ELF64 object footprint (`0` undefined symbols, links with `-nostdlib -fno-builtin -static`):**
  - `dsp_signal`: x86-64 `.text = 1,077 B` (`undef = 0`), AArch64 `.text = 1,092 B` (`undef = 0`).
  - `interlock_fsm`: x86-64 `.text = 2,391 B` (`undef = 0`), AArch64 `.text = 2,364 B` (`undef = 0`).
  - `crc8_frame`: x86-64 `.text = 2,782 B` (`undef = 0`), AArch64 `.text = 2,416 B` (`undef = 0`).
  - `power_budget`: x86-64 `.text = 944 B` (`undef = 0`), AArch64 `.text = 1,056 B` (`undef = 0`).
- **Wasm32 1-Page (`64 KiB` RAM) MCU footprint (`--wasm-embedded --wasm-max-pages 1 --verify-ir`):**
  - `dsp_signal`: `3,413 B` raw (`1,869 B` gz9), `1` page (`64 KiB`), `0` imports, `0` EH tag.
  - `interlock_fsm`: `4,041 B` raw (`2,157 B` gz9), `1` page (`64 KiB`), `0` imports, `0` EH tag.
  - `crc8_frame`: `3,533 B` raw (`1,480 B` gz9), `1` page (`64 KiB`), `0` imports, `0` EH tag.
  - `power_budget`: `2,239 B` raw (`1,325 B` gz9, smaller than Clang `-O3` `2,364 B`), `1` page (`64 KiB`), `0` imports, `0` EH tag.
- **Wasm32 live V8 throughput (`Node.js v24.19.0`, Alien `-O2` and 1-page `--wasm-embedded --wasm-max-pages 1` vs Clang `wasm32 -O3 / -Oz`, `4/4 #1`):**
  - `wasm_dsp_ring_fold`: Alien **22.6 ms** (`#1`: **1.31x** Clang `-O3` `29.6 ms`, **1.55x** Clang `-Oz` `35.0 ms`; 1-page `--wasm-embedded` **22.5 ms**).
  - `wasm_crc8_pack_verify`: Alien **27.4 ms** (`#1`: **1.20x** Clang `-O3` `32.9 ms`, **1.26x** Clang `-Oz` `34.4 ms`; 1-page `--wasm-embedded` **27.4 ms**).
  - `wasm_interlock_step`: Alien **28.4 ms** (`#1`: **1.004x** Clang `-O3` `28.5 ms`, **1.005x** Clang `-Oz` `28.5 ms`; 1-page `--wasm-embedded` **28.2 ms**).
  - `wasm_power_duty_admit`: Alien **14.2 ms** (`#1`: **1.011x** Clang `-O3` `14.4 ms`, **1.014x** Clang `-Oz` `14.4 ms`; 1-page `--wasm-embedded` **14.2 ms**).

## Reproduce

- Run the full native + Wasm32 benchmark suite and regenerate `bench/embedded/results.json` and the four Light/Dark SVGs:
  `./build/alien-run bench/embedded/run.aln`
- Verify the four SVG cards match `bench/embedded/results.json` with zero drift:
  `./build/alien-run bench/embedded/gen_charts.aln --root . --check`
- Verify all repository benchmark SVGs including the embedded cards:
  `./build/alien-run tools/scripts/update-bench-docs.aln --check`
