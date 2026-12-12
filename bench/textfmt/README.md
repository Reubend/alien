# Text formats benchmark (YAML, TOML, XML, Markdown)

Pinned, SHA-256-verified 6-language benchmark comparing Alien `-O2` against C, Rust, Go, Node V8, and Python 3 on ~1.5-1.8 MiB YAML, TOML, XML, and CommonMark Markdown corpora using process-level `wait4` wall/CPU/RSS timing plus in-process op timing.

## Run

```sh
taskset -c 0 ./bench/textfmt/run.aln --out bench/textfmt/results.json --reps 7
```

All tool version banners, per-run samples, medians, and host load averages are recorded directly into [`results.json`](results.json).

## Latest Verified Results (`bench/textfmt/results.json`, CPU 155, 7 Reps, GCC 15.2.1, `clang 21.1.0` C ASan+UBSan CLEAN, Exact SHA-256 Parity)

- **`xml` (`#2` overall, beats Rust by 1.50x op / 1.80x wall; Active WIP vs C):** Alien **8.39 ms op / 10.54 ms wall** (down from 13.17 ms op / 15.80 ms wall via fused single-pass `xml-parse-ns`, 4x-unrolled colon-tracking `name-tail-col`, direct `read-ns-attrs-fast`, and `i64`-packed `ref-fast`; beats Rust 12.55 / 18.95 ms, Python 28.21 / 60.14 ms, Go 52.75 / 55.75 ms, Node 73.88 / 131.16 ms; within 0.39 ms of C 8.00 / 10.01 ms).
- **`toml` (`#2` overall, beats Rust on both op and wall; Active WIP vs C):** Alien **10.69 ms op / 12.67 ms wall** (down from 16.83 ms op / 20.18 ms wall and 24.44 MB -> 15.48 MB allocs via 32-key flat `NTab` threshold, single-key `[[aot]]` caching, and compact `DocEnv`; beats Rust 10.76 / 14.81 ms, Go 20.21 / 23.43 ms, Node 77.58 / 134.98 ms, Python 175.76 / 202.73 ms; trails C 8.18 / 9.97 ms).
- **`markdown` (3.03x faster, 6.3x less allocation, lowest RSS of all 5 arms; Active WIP vs Rust/C):** Alien **7.39 ms op / 8.88 ms wall / 4.72 MB alloc (`GC=0`) / 5.19 MiB RSS** (down from 22.4 ms op / 29.9 MB alloc via single-pass zero-AST `stream-md-to-html` + single-pass `render-flat-direct` supporting `~~...~~`, titles, ref links, images, and bulk contiguous fenced-code escaping; beats Go 11.95 / 14.79 ms and Node 122.44 / 192.20 ms; trails Rust 5.43 / 7.11 ms and C 5.73 / 7.18 ms).
- **`yaml` (Active WIP vs C/Rust):** Alien **13.43 ms op / 15.60 ms wall** (down from 17.49 ms op / 19.94 ms wall and 29.22 MB -> 20.91 MB allocs via inline `scan-map-val-fast` handling quoted and block scalars directly inside `step-block-map-plain-loop` plus compact `BlkCfg`; beats Go 15.67 / 18.81 ms and Node 79.70 / 141.87 ms; trails C 6.52 / 8.17 ms and Rust 7.09 / 10.62 ms).

## Open Compiler Optimization Opportunities (Active WIP)

- **Zero-copy `strbuf-to-str` freeze (`markdown`):** `markdown` now runs with `GC_COLLECTIONS=0` and only 4.72 MiB total allocation (2.7 MiB `strbuf` + 2.38 MiB `strbuf-to-str` copy); consuming a unique `!strbuf` into an immutable `str` without copying would eliminate ~1.4 ms of LOS `mmap`/`memcpy`, closing the gap to C (5.73 ms) and Rust (5.43 ms).
- **Nursery/LOS page-fault reuse and flat AST arenas (`xml`, `toml`, `yaml`):** Reference C and Rust parsers build flat arena/slice ASTs with zero GC copy overhead (`xml`, `toml`, and `yaml` each still trigger one ~2.2-2.6 MiB minor GC collection); borrowed string views (`sub` without copying slices) and arena-backed AST nodes remain open compiler/runtime opportunities.
