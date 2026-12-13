# Hybrid Search (BM25 + HNSW Vector ANN) Benchmark (`bench/search/`)

Pinned, interleaved cross-language benchmark comparing Alien (`lib/bm25*.aln` and `lib/hnsw*.aln`, `-O2 --strict-types`) against C (`-O3 -march=native`, verified clean under ASan + UBSan + LSan, plus SQLite3 FTS5), Rust (`-C opt-level=3 -C target-cpu=native`), Go, and Python/NumPy:

- **`bm25`:** 50,000 documents and 1,000 multi-term top-10 queries using Block-Max WAND, with exact top-10 checksum parity across Alien, Rust, Go, and Python.
- **`hnsw`:** 20,000 x 128d `f32` vectors (`M=16`, `ef_c=128`, `ef_s=64`, 1,000 top-10 queries, Recall@10 = 0.9792) with exact checksum parity across Alien 1-core, Alien 8-core `pmap-vec`, C, Rust, and Go.

## Reproducing

Run from the repository root with `build/` on `PATH`:

```sh
export PATH="$PWD/build:$PATH"
./bench/search/run.aln --out-json bench/search/results.json /tmp/alien_search_bench 5 80 80-87
```

Optional overrides: `ALIEN_CC` / `ALIEN_GCC`, `ALIEN_SANITIZER_CC`, `ALIEN_PYTHON_BIN`, `ALIEN_OUT_JSON`.

## Latest Verified Results (`bench/search/results.json`, CPU 144 / 144-151, 5 Rounds, GCC 15.2.1, Rust 1.100.1, Go 1.27.3, Python 3.14.10, Clang 21.1.0 C ASan+UBSan+LSan Clean)

- **`bm25` query (1k queries, `#1` overall!):** Alien `-O2` **`31.74 ms` / `31,508 QPS`** (**2.02x** faster than Rust `63.97 ms`, **2.83x** faster than Go `89.69 ms`, **86.4x** faster than Python `2,740.8 ms`, **142.9x** faster than C SQLite3 FTS5 `4,534.7 ms`).
- **`bm25` build (50k docs, `#1` overall!):** Alien `-O2` **`91.71 ms`** (even while storing full token positions for exact phrase queries; beats Go `115.73 ms` by **1.26x**, Rust `132.28 ms` by **1.44x**, C SQLite3 FTS5 `305.57 ms` by **3.33x**, and Python `502.75 ms` by **5.48x**).
- **`hnsw` query (1k queries, Recall@10 = 0.9792):**
  - Alien `-O2` 8-core `pmap-vec`: **`21.48 ms` / `46,560 QPS`** (`#1` overall: **4.09x** faster than Rust `87.76 ms`, **6.82x** faster than C `146.45 ms`, **18.1x** faster than NumPy 8-core `389.33 ms`).
  - Alien `-O2` 1-core (`Active WIP` vs Rust): **`122.78 ms` / `8,144 QPS`** (beats C `146.45 ms`, Go `150.20 ms`, and NumPy 1-core `409.81 ms`; trails Rust `87.76 ms`).
- **`hnsw` build (20k x 128d, `Active WIP` vs Rust):** Alien `-O2` **`4,050.83 ms`** (beats C `6,932.35 ms` by **1.71x** and Go `7,719.74 ms` by **1.91x**; trails Rust `3,351.14 ms`).

## Open Compiler Optimization Opportunities (Active WIP)

- **`hnsw` 1-core build & query (vs Rust `-O3`):** `bm25` now leads all 5 languages on both build and query; AVX2/FMA SIMD distance-kernel auto-vectorization and unboxed min-heap priority queues in `lib/hnsw*.aln` remain Active WIP.
