# Text formats benchmark (YAML, TOML, XML, Markdown)

Pinned, SHA-256-verified 6-language benchmark comparing Alien `-O2` against C, Rust, Go, Node V8, and Python 3 on ~1.5-1.8 MiB YAML, TOML, XML, and CommonMark Markdown corpora using process-level `wait4` wall/CPU/RSS timing plus in-process op timing.

## Run

```sh
taskset -c 0 ./bench/textfmt/run.aln --out bench/textfmt/results.json --reps 7
```

All tool version banners, per-run samples, medians, and host load averages are recorded directly into [`results.json`](results.json).

## Latest Verified Results (`bench/textfmt/results.json`, CPU 135, 7 Reps, GCC 15.2.1, Rust 1.100.1, Go 1.27.3, Node v24.19.0, Python 3.14.10, `clang 21.1.0` C ASan+UBSan CLEAN, Exact SHA-256 Parity)

- **`yaml` (`#1` overall on op, CPU, wall, and RSS!):** Alien **`6.35 ms` op / `8.05 ms` wall / `7.79 MiB` RSS** beats GCC 15.2.1 C `-O3` `6.45 / 8.42 ms` (`10.42 MiB`), Rust `7.21 / 11.75 ms` (**1.14x** op / **1.46x** wall), Go `16.71 / 20.27 ms` (**2.63x**), and Node `83.88 / 149.90 ms` (**13.2x**).
- **`toml` (`#1` overall on op, CPU, wall, and RSS!):** Alien **`6.46 ms` op / `8.30 ms` wall / `9.09 MiB` RSS** beats GCC 15.2.1 C `-O3` `8.29 / 10.17 ms` (**1.28x** faster op, `13.02 MiB`), Rust `10.89 / 15.81 ms` (**1.69x** op / **1.90x** wall), Go `23.25 / 26.64 ms` (**3.60x**), Node `79.18 / 145.59 ms` (**12.3x**), and Python `175.70 / 204.53 ms` (**27.2x**).
- **`markdown` (`#1` overall on op, CPU, wall, and RSS!):** Alien **`5.32 ms` op / `6.84 ms` wall / `5.20 MiB` RSS (`GC=0`)** beats Rust `5.40 / 7.04 ms` (`5.21 MiB`), GCC 15.2.1 C `-O3` `5.67 / 7.13 ms` (`5.24 MiB`), Go `11.88 / 14.89 ms` (**2.23x**), and Node `122.13 / 195.41 ms` (**23.0x**).
- **`xml` (`#2` overall, beats Rust by 1.37x op / 1.64x wall; Active WIP vs C):** Alien **`9.03 ms` op / `11.27 ms` wall** beats Rust `12.38 / 18.51 ms`, Python `28.20 / 59.92 ms`, Go `54.02 / 56.96 ms`, and Node `78.26 / 131.08 ms`, while trailing C `7.88 / 9.87 ms` (`Active WIP`).

## Open Compiler Optimization Opportunities (Active WIP)

- **Flat AST arenas & borrowed string views (`xml`):** `yaml`, `toml`, and `markdown` now lead all 6 languages on op time, wall time, and RSS; closing the final `1.15 ms` gap on `xml` vs C (`7.88 ms` op) requires borrowed string views (`sub` without copying slices) and arena-backed XML DOM nodes (`Active WIP`).
