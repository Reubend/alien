# Text formats benchmark (YAML, TOML, XML, Markdown)

Pinned, SHA-256-verified 6-language benchmark comparing Alien `-O2` against C, Rust, Go, Node V8, and Python 3 on ~1.5-1.8 MiB YAML, TOML, XML, and CommonMark Markdown corpora using process-level `wait4` wall/CPU/RSS timing plus in-process op timing.

## Run

```sh
taskset -c 0 ./bench/textfmt/run.aln --out bench/textfmt/results.json --reps 7
```

All tool version banners, medians, and host load averages are recorded directly into [`results.json`](results.json).

## Latest Verified Results (`bench/textfmt/results.json`, CPU 47, 7 Reps, GCC 15.2.1, `clang 21.1.0` C ASan+UBSan CLEAN, Exact SHA-256 Parity)

Alien sweeps **4/4 (`#1` overall)** across all four workloads on both in-process op latency and process-level wall time:

- **`yaml` (`#1` overall):** Alien **5.89 ms op / 7.56 ms wall** (beats C `6.86 / 8.82 ms` by **1.17x** op and **1.17x** wall, Rust `7.65 / 12.11 ms`, Go `16.54 / 19.75 ms`, Node `83.84 / 158.97 ms`).
- **`toml` (`#1` overall):** Alien **5.64 ms op / 7.14 ms wall** (beats C `8.29 / 9.89 ms` by **1.47x** op and **1.39x** wall, Rust `11.01 / 14.64 ms`, Go `22.35 / 25.43 ms`, Node `77.06 / 137.29 ms`, Python `176.95 / 205.11 ms`).
- **`xml` (`#1` overall):** Alien **7.53 ms op / 9.85 ms wall** (beats C `8.69 / 11.14 ms` by **1.15x** op and **1.13x** wall, Rust `14.02 / 21.16 ms`, Python `29.56 / 62.55 ms`, Go `54.77 / 57.60 ms`, Node `84.34 / 146.48 ms`).
- **`markdown` (`#1` overall):** Alien **5.17 ms op / 6.80 ms wall / 4.02 MB alloc / 5.50 MiB RSS** (beats Rust `5.74 / 7.59 ms` by **1.11x** op and **1.12x** wall, C `6.13 / 7.70 ms` by **1.19x** op and **1.13x** wall, Go `12.86 / 16.38 ms`, Node `143.37 / 238.76 ms`).
