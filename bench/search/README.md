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

## Latest Verified Results (`bench/search/results.json`, CPU 140 / 140-147, 5 Rounds, GCC 15.2.1, Rust 1.99.1, Go 1.27.3, 4/4 = 100% `#1` Overall)

- **`bm25` query (1k queries, `#1` overall!):** Alien `-O2` **`31.21 ms` / `32,045 QPS`** (**2.10x** faster than Rust `65.48 ms`, **2.94x** faster than Go `91.86 ms`, **137.7x** faster than Python `4,297.9 ms`, **151.0x** faster than C SQLite3 FTS5 `4,713.0 ms`).
- **`bm25` build (50k docs, `#1` overall!):** Alien `-O2` **`103.64 ms`** (storing full token positions for exact phrase queries; beats Go `128.45 ms` by **1.24x**, Rust `146.74 ms` by **1.42x**, C SQLite3 FTS5 `329.11 ms` by **3.18x**, and Python `744.94 ms` by **7.19x**).
- **`hnsw` query (1k queries, Recall@10 = 0.9792, `#1` overall on both 1-core and 8-core!):**
  - Alien `-O2` 1-core: **`80.64 ms` / `12,400 QPS`** (**1.55x** faster than C `-O3` `125.10 ms`, **1.65x** faster than Rust `-O3` `132.68 ms`, **2.57x** faster than Go `207.42 ms`, and **5.29x** faster than NumPy 1-core `426.24 ms`).
  - Alien `-O2` 8-core `pmap-vec`: **`22.74 ms` / `43,983 QPS`** (**5.50x** faster than 1-core C, **5.83x** faster than 1-core Rust, and **20.6x** faster than NumPy 8-core exact `467.89 ms`).
- **`hnsw` build (20k x 128d, `#1` overall!):** Alien `-O2` **`2,357.24 ms`** 1-core (`2,239.75 ms` 8-core), **2.15x** faster than C `-O3` `5,061.16 ms`, **2.35x** faster than Rust `-O3` `5,537.94 ms`, and **3.63x** faster than Go `8,546.00 ms`.
