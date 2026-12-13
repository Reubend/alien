# Text formats benchmark (YAML, TOML, XML, Markdown)

Pinned, SHA-256-verified 6-language benchmark comparing Alien `-O2` against C, Rust, Go, Node V8, and Python 3 on ~1.5-1.8 MiB YAML, TOML, XML, and CommonMark Markdown corpora using process-level `wait4` wall/CPU/RSS timing plus in-process op timing.

## Run

```sh
taskset -c 0 ./bench/textfmt/run.aln --out bench/textfmt/results.json --reps 7
```

All tool version banners, per-run samples, medians, and host load averages are recorded directly into [`results.json`](results.json).

## Latest Verified Results (`bench/textfmt/results.json`, CPU 152, 7 Reps, GCC 15.2.1, `clang 21.1.0` C ASan+UBSan CLEAN, Exact SHA-256 Parity)

- **`xml` (`#2` overall, beats Rust by 1.35x op / 1.62x wall; Active WIP vs C):** Alien **9.24 ms op / 11.41 ms wall** (down from 13.17 ms op / 15.80 ms wall via fused single-pass `xml-parse-ns` with full `xmlnselem-source` attribute preservation and exact two-step error parity, 4x-unrolled colon-tracking `name-tail-col`, direct `read-ns-attrs-fast`, and `i64`-packed `ref-fast`; beats Rust 12.49 / 18.49 ms, Python 27.56 / 58.32 ms, Go 52.26 / 55.06 ms, Node 74.66 / 127.88 ms; trails C 7.92 / 9.87 ms).
- **`toml` (`#2` overall, beats Rust on both op and wall; Active WIP vs C):** Alien **10.32 ms op / 12.24 ms wall** (down from 16.83 ms op / 20.18 ms wall and 24.44 MB -> 15.48 MB allocs via 32-key flat `NTab` threshold, single-key `[[aot]]` caching, and compact `DocEnv`; beats Rust 10.78 / 14.47 ms, Go 20.55 / 23.84 ms, Node 79.73 / 133.81 ms, Python 175.30 / 201.94 ms; trails C 8.14 / 9.95 ms).
- **`markdown` (3.04x faster, 6.3x less allocation, lowest RSS of all 5 arms; Active WIP vs Rust/C):** Alien **7.37 ms op / 8.91 ms wall / 4.72 MB alloc (`GC=0`) / 5.19 MiB RSS** (down from 22.4 ms op / 29.9 MB alloc via single-pass zero-AST `stream-md-to-html` + single-pass `render-flat-direct` supporting `~~...~~`, link titles, ref links, flat images, and bulk contiguous fenced-code escaping, with exact fallback on spaced thematic breaks and block-opening list items; beats Go 11.94 / 14.72 ms and Node 117.95 / 190.18 ms; trails Rust 5.42 / 7.05 ms and C 5.71 / 7.13 ms).
- **`yaml` (Active WIP vs C/Rust):** Alien **12.91 ms op / 15.00 ms wall** (down from 17.49 ms op / 19.94 ms wall and 29.22 MB -> 20.91 MB allocs via inline `scan-map-val-fast` handling quoted and block scalars directly inside `step-block-map-plain-loop` plus compact `BlkCfg`; beats Go 15.85 / 18.94 ms and Node 76.83 / 140.14 ms; trails C 6.42 / 8.11 ms and Rust 6.99 / 10.29 ms).

## Open Compiler Optimization Opportunities (Active WIP)

- **Zero-copy `strbuf-to-str` freeze (`markdown`):** `markdown` now runs with `GC_COLLECTIONS=0` and only 4.72 MiB total allocation (2.7 MiB `strbuf` + 2.38 MiB `strbuf-to-str` copy); consuming a unique `!strbuf` into an immutable `str` without copying would eliminate ~1.4 ms of LOS `mmap`/`memcpy`, closing the gap to C (5.71 ms) and Rust (5.42 ms).
- **Nursery/LOS page-fault reuse and flat AST arenas (`xml`, `toml`, `yaml`):** Reference C and Rust parsers build flat arena/slice ASTs with zero GC copy overhead (`xml`, `toml`, and `yaml` each still trigger one ~2.2-2.6 MiB minor GC collection); borrowed string views (`sub` without copying slices) and arena-backed AST nodes remain open compiler/runtime opportunities.
