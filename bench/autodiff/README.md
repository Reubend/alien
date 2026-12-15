# Automatic differentiation and nonlinear least squares benchmark

From the repository root, run `PATH="$PWD/build:$PATH" ./bench/autodiff/run.aln 22`, replacing `22` with a quiet, available logical CPU. The runner uses `taskset`, caps BLAS and Go threading, prints host load at both ends, rotates the six arms, and takes the median of five in-process times per workload. Build and interpreter startup are outside the reported intervals. Optional overrides are `ALIEN_BIN`, `ALIEN_CC`, `ALIEN_RUSTC`, `ALIEN_GO_BIN`, `ALIEN_NODE_BIN`, and `ALIEN_PYTHON_BIN`.

- **Gradient:** 500 different 1,000-variable Rosenbrock-plus-sine chains. Alien records and sweeps its general-purpose tape for each pass. The references use the same reverse recurrence but specialize its topology rather than recording it.
- **Hessian:** all entries of the 50×50 Hessian of the same objective, using hyper-dual mixed seeds and mirroring the upper triangle.
- **Fit:** 100 four-parameter curve fits with 200 data points each, alternating exponential decay and Gaussian peaks, both with an affine baseline. Alien uses forward-mode Jacobians; the references pass closed-form Jacobians into equivalent diagonally damped LM loops. Every fit has final cost below `1e-15`.

Each arm must match the same signed integer checksum for every timed run. The checksum quantizes every output coordinate at `1e-5` and weights it by `1 + (index % 17)`. This checks numerical results, not equivalence of allocation, dispatch or Jacobian construction costs.

## Latest Results (`results.json`)

Pinned logical CPU `41` on an x86-64 Linux host (`e5f3803037`, five interleaved rounds; Clang 21.1.0 C ASan+UBSan+LSan PASS [`c_sanitizers: true`]; all arms have `med/min <= 1.137`, with all compiled and NumPy arms `<= 1.059`). C used GCC 15.2.1 `-O3 -march=native -ffp-contract=off`; Rust used `rustc 1.99.1 -O -C target-cpu=native`; the remaining arms used Go 1.27.3, Node v24.19.0, and Python 3.12.15 / NumPy 2.5.5.

- **Reverse gradient:**
  - **Alien `-O2` (ms):** 37.29 (ranks 6th of 6, behind Rust, Go, C, NumPy, and Node; reusable flat SoA Wengert tape `ad-tbuf-*` recording all 10,989 Rosenbrock-plus-sine DAG nodes per pass with strict DAG/bounds validation, 0 GC collections; Active WIP)
  - **C (ms):** 8.38
  - **Rust (ms):** 7.48
  - **Go (ms):** 7.94
  - **Node (ms):** 24.14
  - **NumPy (ms):** 23.40
  - **Checksum:** `-650304968720`
- **Hyper-dual Hessian:**
  - **Alien `-O2` (ms):** **0.90** (`#1` overall: **1.34x** C, **1.63x** Rust, **1.87x** Go; unboxed 4-f64 `ad-hessian-u`, 0 GC collections)
  - **C (ms):** 1.21
  - **Rust (ms):** 1.47
  - **Go (ms):** 1.69
  - **Node (ms):** 39.12
  - **NumPy (ms):** 57.07
  - **Checksum:** `1158122900`
- **LM fits:**
  - **Alien `-O2` (ms):** 13.58 (workspace-reusing 4-col LM + vector-mode forward AD `ad-jet4-*`, beats Go by **2.17x**, NumPy by **6.84x**, Node by **7.92x**; Active WIP vs C/Rust)
  - **C (ms):** 9.53
  - **Rust (ms):** 7.80
  - **Go (ms):** 29.52
  - **Node (ms):** 107.58
  - **NumPy (ms):** 92.94
  - **Checksum:** `40455000`

## Open Compiler Optimization Opportunities (Active WIP)

- **Reverse gradient (`37.29 ms`, 6th of 6 vs Rust `7.48 ms` / Go `7.94 ms` / C `8.38 ms` / NumPy `23.40 ms` / Node `24.14 ms`):** Alien genuinely records all 10,989 arithmetic and transcendental DAG nodes per pass into a reusable flat SoA Wengert tape (`lib/autodiff_rev.aln`) with full bounds/DAG operand validation and sweeps from the final output node (zero GC collections), while C/Rust/Go hand-specialize the Rosenbrock recurrence without a tape. Disassembly shows per-node bounds/length checks across recording and `tbuf-sweep-loop` plus `!f64-vec` writability checks (`test %r10`); loop-invariant bounds-check hoisting and reverse-sweep BCE are Active WIP.
- **LM fits (`13.58 ms` vs Rust `7.80 ms` / C `9.53 ms`):** Workspace-reusing 4-col `lib/nlsq*.aln` (`grad4-loop!`/`gram4-loop!` + register-resident 4x4 Cholesky) and vector-mode forward AD (`ad-jet4-*`) cut LM fits from `17.60` to `13.58 ms`; closing the remaining gap to C/Rust is Active WIP.
