# TSDB Gorilla Time-Series Benchmark (`bench/tsdb/`)

Pinned, rotated, interleaved six-language benchmark comparing Alien (`lib/tsdb*.aln`, `-O2`) against C11 (`-O3`, verified clean under ASan + UBSan + LSan), Rust (`-O`), Go, Node.js, and Python across three workloads with full canonical SHA-256 parity:

- **`compress`:** Gorilla delta-of-delta timestamp and XOR float64 compression of 1,000,000 telemetry samples (6.12x ratio, 2.61 B/sample).
- **`decompress`:** Full decompression of 1,000,000 samples plus range aggregate.
- **`query`:** 1,000-series label query, rate calculation, and 1-minute rollup (single-core `alien` and 8-core `pmap-vec` `alien-par`).

## Reproducing

Run from the repository root with `build/` on `PATH`:

```sh
export PATH="$PWD/build:$PATH"
./bench/tsdb/run.aln --rounds 9 --reps 5 --cpu 80 --par-cpus 80-87 --out-json bench/tsdb/results.json
```

Optional overrides: `ALIEN_CC` / `ALIEN_GCC`, `ALIEN_SANITIZER_CC`, `ALIEN_PYTHON_BIN`, `ALIEN_OUT_JSON`.

## Latest Verified Results (`bench/tsdb/results.json`, CPU 152 / 152-159, 9 Rounds x 5 Reps, `clang 21.1.0` ASan+UBSan+LSan CLEAN)

- **`query`:** Alien 8-core (`alien-par`) **2.95 ms (#1 overall, 1.97x faster than C 5.80 ms)**; Alien 1-core **13.06 ms** (down from 17.16 ms via fixnum `steps-vec-fx` with packed `(a | b<<20 | rk<<40)` cursor, zero-list single-pass `bucket-avg-max` supporting arbitrary timestamp order and `+0.0` signed-zero parity, hardware `raw-f64-bits` FNV hashing, and fixnum `dec-tail-fx`; beats Node 32.64 ms and Python 841.38 ms; Active WIP vs C 5.80 ms, Rust 7.53 ms, Go 9.54 ms).
- **`decompress`:** Alien **11.68 ms (1,369 MB/s)** (down from 15.14 ms via branch-first `dd==0` fast path, single-shift range guard, `xmm0`-carried `pv`, and 4x-unrolled `summary-loop4`; beats Go 11.97 ms, Node 44.78 ms, Python 900.68 ms; Active WIP vs C 9.14 ms and Rust 10.01 ms).
- **`compress`:** Alien **9.28 ms (1,724 MB/s, 42 MiB RSS)** (down from 15.09 ms via fused single-pass fixnum check eliminating the 1M-sample `ts-small-p` pre-scan, zero materialized booleans in `bw-put`/`enc-xor-step`, and compact L1-resident single-copy XOR emitter; beats Go 10.11 ms, Node 51.86 ms, Python 458.47 ms; Active WIP vs C 5.20 ms and Rust 7.27 ms).

## Open Compiler Optimization Opportunities (Active WIP)

- **Reusable large-object (`>= 1 MiB`) slab cache & `strbuf` writable hoisting (`decompress`, `compress`):** Profiling shows ~4.0 ms of `decompress` (35%) is spent in kernel `mmap`/`clear_page_erms` page faults when `i64-vec-make` and `f64-vec-make` allocate fresh 8 MiB LOS buffers on every rep (actual Gorilla decode + summary is ~7.7 ms vs C 9.3 ms). On `compress`, `strbuf-push-u56!` still performs per-flush capacity/writable checks and tagged fixnum shifts (`shl/sar $3`) because Alien lacks unboxed `u64` function parameters.
- **Zero-copy chunk decoding & multi-return scalar unboxing (`query` 1c):** Eliminating intermediate chunk copy in `concat-parts` and unboxed `f64`/`i64` multi-value returns in `tsdb_query` remain Active WIP.
