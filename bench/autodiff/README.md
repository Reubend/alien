# Automatic differentiation and nonlinear least squares benchmark

From the repository root, run `PATH="$PWD/build:$PATH" ./bench/autodiff/run.aln 22`, replacing `22` with a quiet, available logical CPU. The runner uses `taskset`, caps BLAS and Go threading, prints host load at both ends, rotates the six arms, and takes the median of five in-process times per workload. Build and interpreter startup are outside the reported intervals. Optional overrides are `ALIEN_BIN`, `ALIEN_CC`, `ALIEN_RUSTC`, `ALIEN_GO_BIN`, `ALIEN_NODE_BIN`, and `ALIEN_PYTHON_BIN`.

- **Gradient:** 500 different 1,000-variable Rosenbrock-plus-sine chains. Alien records and sweeps its general-purpose tape for each pass. The references use the same reverse recurrence but specialize its topology rather than recording it.
- **Hessian:** all entries of the 50×50 Hessian of the same objective, using hyper-dual mixed seeds and mirroring the upper triangle.
- **Fit:** 100 four-parameter curve fits with 200 data points each, alternating exponential decay and Gaussian peaks, both with an affine baseline. Alien uses forward-mode Jacobians; the references pass closed-form Jacobians into equivalent diagonally damped LM loops. Every fit has final cost below `1e-15`.

Each arm must match the same signed integer checksum for every timed run. The checksum quantizes every output coordinate at `1e-5` and weights it by `1 + (index % 17)`. This checks numerical results, not equivalence of allocation, dispatch or Jacobian construction costs.

## Latest Results (`results.json`)

Pinned logical CPU `140` on an x86-64 Linux host (five interleaved rounds; `c_sanitizers: false` in this snapshot; Node arms had elevated variance `med/min = 1.19-1.25`, without affecting rankings). C used GCC 11.5.0 `-O3 -march=native -ffp-contract=off`; Rust used `rustc 1.99.1 -O -C target-cpu=native`; the remaining arms used Go 1.27.3, Node v24.19.0, and Python 3.9.25 / NumPy 2.0.2.

- **Reverse gradient:**
  - **Alien `-O2` (ms):** 39.18 (ranks 6th of 6, behind Rust, Go, C, NumPy, and Node; reusable flat SoA Wengert tape `ad-tbuf-*` recording all 10,989 Rosenbrock-plus-sine DAG nodes per pass with strict DAG/bounds validation, 0 GC collections; Active WIP)
  - **C (ms):** 8.47
  - **Rust (ms):** 7.59
  - **Go (ms):** 8.14
  - **Node (ms):** 24.33
  - **NumPy (ms):** 23.81
  - **Checksum:** `-650304968720`
- **Hyper-dual Hessian:**
  - **Alien `-O2` (ms):** **0.91** (`#1` overall: **1.46x** C, **1.63x** Rust, **1.88x** Go; unboxed 4-f64 `ad-hessian-u`, 0 GC collections)
  - **C (ms):** 1.32
  - **Rust (ms):** 1.48
  - **Go (ms):** 1.71
  - **Node (ms):** 43.17
  - **NumPy (ms):** 57.26
  - **Checksum:** `1158122900`
- **LM fits:**
  - **Alien `-O2` (ms):** 17.85 (vector-mode forward AD `ad-jet4-*`, beats Go by **1.66x**, Node by **5.89x**, NumPy by **5.42x**; Active WIP vs C/Rust)
  - **C (ms):** 10.98
  - **Rust (ms):** 7.79
  - **Go (ms):** 29.68
  - **Node (ms):** 105.17
  - **NumPy (ms):** 96.68
  - **Checksum:** `40455000`

## Open Compiler Optimization Opportunities (Active WIP)

- **Reverse gradient (`39.18 ms`, 6th of 6 vs Rust `7.59 ms` / Go `8.14 ms` / C `8.47 ms` / NumPy `23.81 ms` / Node `24.33 ms`):** Alien genuinely records all 10,989 arithmetic and transcendental DAG nodes per pass into a reusable flat SoA Wengert tape (`lib/autodiff_rev.aln`) with full bounds/DAG operand validation and sweeps from the final output node (zero GC collections), while C/Rust/Go hand-specialize the Rosenbrock recurrence without a tape. Disassembly shows per-node bounds/length checks across recording and `tbuf-sweep-loop` plus `!f64-vec` writability checks (`test %r10`); loop-invariant bounds-check hoisting and reverse-sweep BCE are Active WIP.
- **LM fits (`17.85 ms` vs Rust `7.79 ms` / C `10.98 ms`):** Vector-mode forward AD (`ad-jet4-*`) computes all 4 Jacobian columns with one `exp` per point (~7.5 ms across 100 fits); the remaining ~10 ms is spent inside general-purpose `lib/nlsq*.aln` linear algebra allocations, which is Active WIP.
