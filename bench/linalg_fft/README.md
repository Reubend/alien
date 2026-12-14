# Alien FFT and Dense Linear Algebra Benchmark

Checksum-verified comparison of pure `fft` and `linalg` on x86-64. The Alien arm uses `-O2 --strict-types`
with the native compiler; library tests separately enforce `--caps none`, while the timer and report driver use `!io`.
The C (`gcc -O3 -mavx2 -mfma`), Rust (`rustc -O -C target-feature=+avx2,+fma`), Go, Node.js, and NumPy arms are unchanged.

## Results

Five interleaved rounds on an AMD EPYC Genoa host (`522a81f4a5`), pinned to CPU 0 (1c) or CPUs 0-7 (8c), with GCC 11.5.0 `-O3 -mavx2 -mfma`, Rust 1.99.1 `-O`, Go 1.27.3, Node v24.19.0, and Python 3.9.25 / NumPy 2.0.2.
Times are medians in milliseconds. Exact raw timings, tool versions, sanitizer status, and uptime lines are recorded in [results.json](results.json).

```text
start: 16:47:39 up 8 days, 22:51,  3 users,  load average: 23.60, 21.17, 23.54
end:   16:48:32 up 8 days, 22:52,  3 users,  load average: 27.49, 22.87, 24.00
```

- **`fft_64k`:**
  - **Alien -O2:** 2.35
  - **C -O3 AVX2:** 2.46
  - **Rust -O AVX2:** 2.72
  - **Go:** 2.86
  - **Node:** 4.05
  - **NumPy:** 1.96
- **`fft_1m`:**
  - **Alien -O2:** 60.93
  - **C -O3 AVX2:** 111.28
  - **Rust -O AVX2:** 116.12
  - **Go:** 116.27
  - **Node:** 143.11
  - **NumPy:** 46.75
- **`rfft_1m`:**
  - **Alien -O2:** 35.74
  - **C -O3 AVX2:** 39.29
  - **Rust -O AVX2:** 42.80
  - **Go:** 45.32
  - **Node:** 59.45
  - **NumPy:** 23.59
- **`fft2_512`:**
  - **Alien -O2:** 11.29
  - **C -O3 AVX2:** 9.05
  - **Rust -O AVX2:** 11.78
  - **Go:** 16.68
  - **Node:** 23.55
  - **NumPy:** 5.86
- **`fft2_512_8c`:**
  - **Alien -O2:** 8.08
- **`gemm_256_1c`:**
  - **Alien -O2:** 3.20
  - **C -O3 AVX2:** 5.22
  - **Rust -O AVX2:** 9.09
  - **Go:** 11.90
  - **Node:** 30.00
  - **NumPy:** 0.96
- **`gemm_256_8c`:**
  - **Alien -O2:** 1.09
  - **C -O3 AVX2:** 1.66
  - **Rust -O AVX2:** 2.83
  - **Go:** 3.88
  - **NumPy:** 11.99
- **`gemm_512_1c`:**
  - **Alien -O2:** 18.05
  - **C -O3 AVX2:** 47.35
  - **Rust -O AVX2:** 79.11
  - **Go:** 99.58
  - **Node:** 240.87
  - **NumPy:** 7.88
- **`gemm_512_8c`:**
  - **Alien -O2:** 5.61
  - **C -O3 AVX2:** 8.66
  - **Rust -O AVX2:** 14.09
  - **Go:** 20.15
  - **NumPy:** 2.47
- **`lu_solve_256`:**
  - **Alien -O2:** 1.33
  - **C -O3 AVX2:** 1.63
  - **Rust -O AVX2:** 1.99
  - **Go:** 5.89
  - **Node:** 14.76
  - **NumPy:** 1.02
- **`chol_256`:**
  - **Alien -O2:** 0.89
  - **C -O3 AVX2:** 2.15
  - **Rust -O AVX2:** 2.65
  - **Go:** 2.94
  - **Node:** 4.43
  - **NumPy:** 0.89
- **`qr_256`:**
  - **Alien -O2:** 8.60
  - **C -O3 AVX2:** 11.75
  - **Rust -O AVX2:** 15.78
  - **Go:** 27.57
  - **Node:** 45.81
  - **NumPy:** 4.84
