# Alien Sparse, ODE and Interpolation Benchmark

Checksum-verified comparison of pure `sparse`, `ode` and `interp` (`-O2 --strict-types`, the library
modules themselves compile with `--caps none`) against C (`gcc -O3 -march=native`, OpenMP for the 8-core SpMV),
Rust (`rustc -O -C target-cpu=native`), Go and Python/SciPy. Every native arm implements the same algorithm as the
Alien library on the same inputs (Jacobi PCG, row-sequential CSR SpMV, RODAS3 with the same step controller, scipy's
RK45 controller, the not-a-knot spline with a Thomas solve and hinted search, and the same max-error-heap GK15
adaptive quadrature), so the checksums agree across arms. SciPy uses its own library routines: `cg` with a Jacobi
preconditioner, `A @ x`, `solve_ivp(method='Radau')` for the stiff problem, `solve_ivp(method='RK45')`,
`CubicSpline` and QUADPACK `quad`.

## Workloads

- **`pcg_poisson200`:** 2D Poisson 200x200 (40,000 unknowns, 199,200 nonzeros), Jacobi PCG to relative residual 1e-10
- **`spmv_1c` / `spmv_8c`:** 100 CSR SpMVs of the same matrix on 1 core and on 8 cores
- **`vdp_rodas3`:** Van der Pol mu = 1000 on [0, 3000], rtol 1e-6, atol 1e-9, analytic Jacobian (RODAS3; SciPy Radau)
- **`lorenz_rk45`:** 20 Lorenz trajectories on [0, 20], Dormand-Prince RK45 at rtol 1e-9, atol 1e-12
- **`spline_100k`:** not-a-knot cubic spline build on 100,000 knots plus 500,000 sorted evaluations
- **`quad_1000`:** 1,000 adaptive integrals of 1/(1 + c x^2) + sqrt(x) to 1e-10 (limit 200 subintervals)

## Results

Five interleaved rounds (arm order reversed on odd rounds), pinned with `taskset` to CPU 140 (1c) or CPUs 140-147 (8c) on AMD EPYC Genoa (`0a546d08d5`).
Times are medians in milliseconds per repetition. Versions: GCC 11.5.0 `-O3 -march=native`, Rust 1.99.1 `-O`, Go 1.27.3, Python 3.9.25 / SciPy 1.13.1. Raw medians are in [results.json](results.json).

```text
start: 18:29:40 up 9 days, 34 min,  3 users,  load average: 24.71, 26.53, 26.03
end:   18:31:07 up 9 days, 35 min,  3 users,  load average: 22.40, 25.42, 25.69
```

- **`pcg_poisson200` (#1 overall):**
  - **Alien -O2:** 67.59
  - **C -O3:** 137.07
  - **Rust -O:** 149.15
  - **Go:** 243.88
  - **Python/SciPy:** 111.79
- **`spline_100k` (#1 overall):**
  - **Alien -O2:** 2.70
  - **C -O3:** 5.09
  - **Rust -O:** 5.65
  - **Go:** 6.86
  - **Python/SciPy:** 12.57
- **`vdp_rodas3` (#1 overall):**
  - **Alien -O2:** 0.93
  - **C -O3:** 1.03
  - **Rust -O:** 1.09
  - **Go:** 1.63
  - **Python/SciPy:** 176.13
- **`quad_1000` (beats C -O3, Go, SciPy):**
  - **Alien -O2:** 2.95
  - **C -O3:** 3.70
  - **Rust -O:** 2.70
  - **Go:** 5.10
  - **Python/SciPy:** 53.57
- **`lorenz_rk45` (beats C -O3, Go, SciPy):**
  - **Alien -O2:** 7.21
  - **C -O3:** 7.95
  - **Rust -O:** 6.75
  - **Go:** 16.33
  - **Python/SciPy:** 2535.69
- **`spmv_1c` (beats Go; Active WIP vs C/Rust):**
  - **Alien -O2:** 19.69
  - **C -O3:** 12.59
  - **Rust -O:** 18.78
  - **Go:** 33.70
  - **Python/SciPy:** 14.04
- **`spmv_8c` (beats Rust; Active WIP vs C OpenMP/Go):**
  - **Alien -O2:** 20.57
  - **C -O3:** 4.30
  - **Rust -O:** 27.10
  - **Go:** 14.67
