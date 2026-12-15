# Alien FFT and Dense Linear Algebra Benchmark

Checksum-verified comparison of pure `fft` and `linalg` on x86-64. The Alien arm uses `-O2 --strict-types`
with the native compiler; library tests separately enforce `--caps none`, while the timer and report driver use `!io`.
The C (`gcc -O3 -mavx2 -mfma`), Rust (`rustc -O -C target-feature=+avx2,+fma`), Go, Node.js, and NumPy arms are unchanged.

## Results

Seven interleaved rounds on an AMD EPYC Genoa host (`29ce4a3056`), pinned to CPU 112 (1c) or CPUs 112-119 (8c), with GCC 15.2.1 `-O3 -mavx2 -mfma` (Clang 21.1.0 C ASan+UBSan+LSan PASS), Rust 1.99.1 `-O`, Go 1.27.3, Node v24.19.0, and Python 3.12.15 / NumPy 2.5.5.
Times are medians in milliseconds. Exact median timings, tool versions, sanitizer status, and uptime lines are recorded in [results.json](results.json).

```text
start: 16:39:09 up 9 days, 22:43,  4 users,  load average: 21.71, 21.66, 25.47
end:   16:40:12 up 9 days, 22:44,  4 users,  load average: 21.29, 21.58, 25.20
```

- **`fft_64k`:**
  - **Alien -O2:** 2.71
  - **C -O3 AVX2:** 2.54
  - **Rust -O AVX2:** 2.53
  - **Go:** 2.70
  - **Node:** 3.63
  - **NumPy:** 1.58
- **`fft_1m`:**
  - **Alien -O2:** 41.71
  - **C -O3 AVX2:** 96.15
  - **Rust -O AVX2:** 96.49
  - **Go:** 103.40
  - **Node:** 127.25
  - **NumPy:** 40.77
- **`rfft_1m`:**
  - **Alien -O2:** 30.27
  - **C -O3 AVX2:** 34.56
  - **Rust -O AVX2:** 36.39
  - **Go:** 39.41
  - **Node:** 49.64
  - **NumPy:** 20.71
- **`fft2_512`:**
  - **Alien -O2:** 7.26
  - **C -O3 AVX2:** 10.49
  - **Rust -O AVX2:** 10.82
  - **Go:** 15.55
  - **Node:** 20.47
  - **NumPy:** 5.33
- **`fft2_512_8c`:**
  - **Alien -O2:** 5.64
- **`gemm_256_1c`:**
  - **Alien -O2:** 2.94
  - **C -O3 AVX2:** 4.60
  - **Rust -O AVX2:** 7.69
  - **Go:** 10.08
  - **Node:** 25.44
  - **NumPy:** 0.98
- **`gemm_256_8c`:**
  - **Alien -O2:** 0.95
  - **C -O3 AVX2:** 1.14
  - **Rust -O AVX2:** 1.94
  - **Go:** 2.66
  - **NumPy:** 0.35
- **`gemm_512_1c`:**
  - **Alien -O2:** 17.07
  - **C -O3 AVX2:** 42.36
  - **Rust -O AVX2:** 62.91
  - **Go:** 81.51
  - **Node:** 197.99
  - **NumPy:** 7.59
- **`gemm_512_8c`:**
  - **Alien -O2:** 5.00
  - **C -O3 AVX2:** 8.50
  - **Rust -O AVX2:** 14.01
  - **Go:** 20.14
  - **NumPy:** 2.20
- **`lu_solve_256`:**
  - **Alien -O2:** 1.58
  - **C -O3 AVX2:** 1.06
  - **Rust -O AVX2:** 1.60
  - **Go:** 4.25
  - **Node:** 11.79
  - **NumPy:** 0.78
- **`chol_256`:**
  - **Alien -O2:** 0.71
  - **C -O3 AVX2:** 1.96
  - **Rust -O AVX2:** 2.43
  - **Go:** 2.60
  - **Node:** 3.68
  - **NumPy:** 0.82
- **`qr_256`:**
  - **Alien -O2:** 4.53
  - **C -O3 AVX2:** 11.19
  - **Rust -O AVX2:** 13.86
  - **Go:** 22.43
  - **Node:** 34.21
  - **NumPy:** 4.65
