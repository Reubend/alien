# Raft Replicated Log Benchmark

Run from the repository root on Linux after building the compiler and tools (`make compiler tools`):

```sh
PATH="$PWD/build:$PATH" ./bench/raft/run.aln --cpu 72 --rounds 5 --reps 3 --out bench/raft/results.json
```

The runner pins every arm to the chosen CPU (`--cpu`), rotates arm order across rounds, verifies identical committed index, term, hash chain (`h1`, `h2`), and serialized log SHA-256 across all six arms (Alien, C, Rust, Go, Node, Python), and writes `results.json`. Set `ALIEN_CC` to select the C compiler.

## Workload

- **`commit100k`:** Append, replicate, CRC32-checksum, serialize, and commit 100,000 Raft log entries through a 3-node state machine.

## Verified Results (`results.json`, CPU 144, 7 Rounds, GCC 15.2.1 `-O3`, Python 3.14.10, Clang 21.1.0 C ASan+UBSan+LSan Pass, 6/6 Exact Log SHA-256 Parity)

- **`commit100k` (throughput & latency):** Alien `-O2` **`84.18 ms`** (`1,187,982` entries/s, `38.9 MiB` RSS) beats GCC 15.2.1 C `-O3` `87.63 ms` (**1.04x** faster), Rust `-O` `104.12 ms` (**1.24x** faster), Node V8 `518.34 ms` (**6.16x** faster), and Python 3.14.10 `1,327.78 ms` (**15.77x** faster), and uses less RAM than Go (`38.9` vs `45.3 MiB`).
- **`Active WIP (optimization in progress)` vs Go on AMD EPYC Genoa:** Go `81.65 ms` (`1.03x`, `1,224,699` entries/s) currently leads Genoa kernel time by `2.5 ms` and C `-O3` leads peak RSS (`12.2 MiB`), after columnar chunked log, inline 11-field `RaftNode`, and seeded CRC-32 wire codec in `lib/raft*.aln` cut Alien runtime `2.2x` (`186.56 ms -> 84.18 ms`) and RSS `2.7x` (`104.6 -> 38.9 MiB`).
