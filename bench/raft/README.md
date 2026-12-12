# Raft Replicated Log Benchmark

Run from the repository root on Linux after building the compiler and tools (`make compiler tools`):

```sh
PATH="$PWD/build:$PATH" ./bench/raft/run.aln --cpu 72 --rounds 5 --reps 3 --out bench/raft/results.json
```

The runner pins every arm to the chosen CPU (`--cpu`), rotates arm order across rounds, verifies identical committed index, term, hash chain (`h1`, `h2`), and serialized log SHA-256 across all six arms (Alien, C, Rust, Go, Node, Python), and writes `results.json`. Set `ALIEN_CC` to select the C compiler.

## Workload

- **`commit100k`:** Append, replicate, CRC32-checksum, serialize, and commit 100,000 Raft log entries through a 3-node state machine.

## Verified Results (`results.json`, CPU 140, 7 Rounds, 6/6 Exact Log SHA-256 Parity)

- **`commit100k` (throughput & latency):** Alien `-O2` **`85.67 ms`** (`1,167,321` entries/s, `38.9 MiB` RSS) beats Rust `-O` `119.16 ms` (**1.39x** faster), Node V8 `548.98 ms` (**6.41x** faster), and Python 3 `1941.26 ms` (**22.66x** faster), and uses less RAM than Go (`38.9` vs `42.8 MiB`).
- **`Active WIP (optimization in progress)` vs Go and C `-O3` on AMD EPYC Genoa:** Go `83.10 ms` (`1.03x`) and C `-O3` `73.69 ms` (`1.16x`; `12.2 MiB` RSS) currently lead Genoa kernel time and peak RSS (`2.18x` faster and `2.69x` lower RSS than prior `186.56 ms` / `104.6 MiB` baseline via columnar chunked log, inline 11-field `RaftNode`, and seeded CRC-32 wire codec in `lib/raft*.aln`).
