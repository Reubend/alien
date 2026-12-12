# Raft Replicated Log Benchmark

Run from the repository root on Linux after building the compiler and tools (`make compiler tools`):

```sh
PATH="$PWD/build:$PATH" ./bench/raft/run.aln --cpu 72 --rounds 5 --reps 3 --out bench/raft/results.json
```

The runner pins every arm to the chosen CPU (`--cpu`), rotates arm order across rounds, verifies identical committed index, term, hash chain (`h1`, `h2`), and serialized log SHA-256 across all six arms (Alien, C, Rust, Go, Node, Python), and writes `results.json`. Set `ALIEN_CC` to select the C compiler.

## Workload

- **`commit100k`:** Append, replicate, CRC32-checksum, serialize, and commit 100,000 Raft log entries through a 3-node state machine.

## Verified Results (`results.json`, CPU 130, 7 Rounds, GCC 15.2.1 `-O3`, Rust 1.100.1, Go 1.27.3, Node v24.19.0, Python 3.14.10, Clang 21.1.0 C ASan+UBSan+LSan Pass, 6/6 Exact Log SHA-256 Parity)

- **`commit100k` (`#1` overall on throughput, kernel latency, and wall time):** Alien `-O2` **`79.98 ms`** (best `79.55 ms`, `1,250,264` entries/s, `242.14 ms` wall, `37 MiB` RSS) beats Go `82.33 ms` (**1.03x** faster, `254.27 ms` wall, `43 MiB` RSS), GCC 15.2.1 C `-O3` `87.43 ms` (**1.09x** faster, `263.33 ms` wall), Rust `-O` `104.10 ms` (**1.30x** faster), Node V8 `517.29 ms` (**6.47x** faster), and Python 3.14.10 `1,340.95 ms` (**16.77x** faster).
- **Key pure-Alien wins:** Unboxed `bytes-u32-at` `read-u64-raw` (zero `bytes-u64-at` BigInt checks), inline `rfrp-hdr-crc` hot-kind seeds, fused 8-byte `w3+0` `strbuf-push-u64!` trailer in `lib/raft_log.aln`, and linear 3-push `make-cmd` + direct 2-peer RPC unpack in `bench/raft/driver.aln`, building on the columnar chunked log, inline 11-field `RaftNode`, and seeded CRC-32 wire codec (`186.56 ms -> 79.98 ms`, `104.6 -> 37 MiB` RSS). C `-O3` still leads peak RSS (`12 MiB`).
