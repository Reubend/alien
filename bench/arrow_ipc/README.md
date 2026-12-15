# Arrow IPC Benchmark (`bench/arrow_ipc/`)

Pinned, interleaved head-to-head benchmark comparing Alien's pure-stdlib Arrow IPC reader and writer (`lib/arrow_ipc*.aln`, `-O2`) against PyArrow (Arrow C++ 26.0.1) over 3,000,000-row (~100 MiB) UNCOMPRESSED, LZ4_FRAME, and ZSTD IPC files.

## Reproducing

Run from the repository root with `build/` on `PATH`:

```sh
export PATH="$PWD/build:$PATH"
ALIEN_PYTHON_BIN=/path/to/venv/bin/python3 \
  ./bench/arrow_ipc/run_bench.aln --out-json bench/arrow_ipc/results.json /tmp/alien_arrow_ipc_bench 3 5 80-87
```

Optional overrides: `ALIEN_PYTHON_BIN`, `ALIEN_OUT_JSON`.

## Latest Verified Results (`bench/arrow_ipc/results.json`, measured on `29ce4a3056`, 8-core pin `40-47`, 3 rounds x 5 iters, Python 3.12.15 / PyArrow 26.0.1, all arms `med/min <= 1.134`)

- **Write in-memory (plain):** Alien **11.60 ms** vs PyArrow 19.99 ms (**1.72x faster**, 199.5 vs 376.6 MiB RSS).
- **Write in-memory (LZ4_FRAME):** Alien **58.00 ms** vs PyArrow 104.41 ms (**1.80x faster**, 455.2 vs 481.2 MiB RSS).
- **Read in-memory bytes + full validation (plain):** Alien **2.40 ms** vs PyArrow 28.88 ms (**12.03x faster**, 100.5 vs 155.0 MiB RSS).
- **Read file via OSFile (plain):** Alien **20.80 ms** (100.1 MiB RSS) vs PyArrow 17.00 ms (256.8 MiB RSS, 2.57x lower RSS).
- **Read compressed (`LZ4_FRAME` / `ZSTD`):** Alien in-memory bytes **46.40 ms** (`LZ4_FRAME`, vs PyArrow 19.68 ms) and **67.30 ms** (`ZSTD`, vs PyArrow 38.59 ms); file reads **103.60 ms** (`LZ4_FRAME`, vs 27.38 ms) and **115.60 ms** (`ZSTD`, vs 42.55 ms).

## Open Compiler Optimization Opportunities (Active WIP)

- **Zero-copy `mmap-file` and lazy buffer views (`read file (plain)` 21.30 ms vs PyArrow `pa.memory_map` 0.38 ms; `read in-memory bytes (plain)` 2.30 ms vs PyArrow unvalidated 0.05 ms):** Alien's `mmap-file` copies the file into a GC-managed string and eagerly validates FlatBuffers/UTF-8 offsets. True zero-copy foreign-memory views are Active WIP.
- **Compressed IPC decode (`LZ4_FRAME`, `ZSTD`):** Pure-Alien LZ4/Zstd frame decompression (`lib/lz4.aln`, `lib/zstd.aln`) and multi-batch decompression scheduling are Active WIP.
