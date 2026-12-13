# Bzip2 and XZ codec benchmark

Pinned, interleaved 2 MiB file-to-file encode and decode benchmark comparing Alien (`lib/bzip2.aln`, `lib/xz.aln`) against the system `bzip2` and `xz` CLI tools, Python stdlib (`bz2`/`lzma`), and Go stdlib (`compress/bzip2` decode).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/bzip2_xz/run.aln /tmp/bz2_xz_bench 0 5 --out-json bench/bzip2_xz/results.json
```

All arms run pinned to a single logical CPU in rotated order and verify exact SHA-256 round-trip parity before recording samples. Raw per-round nanosecond samples, medians, output sizes, sanitized tool versions, and load averages are written to [`results.json`](results.json).

## Verified Results (`results.json`, CPU 140, 5 Interleaved Rounds, 2 MiB Input, 4/4 = 100% `#1` Overall)

- **Bzip2 decode (`#1`):** Alien `-O2` **`38.1 ms`** (`52 MiB/s`) beats system `bzip2` CLI (`43.8 ms`, **1.15x**), Go stdlib (`56.1 ms`, **1.47x**), and Python (`66.2 ms`, **1.74x**).
- **Bzip2 encode (`#1`):** Alien `-O2` **`140.4 ms`** (`14 MiB/s`) beats system `bzip2` CLI (`170.9 ms`, **1.22x**) and Python (`194.2 ms`, **1.38x**) (uses a single Huffman table, producing `109,470 B` vs CLI `76,096 B`).
- **XZ encode (`#1`):** Alien `-O2` **`12.2 ms`** (`164 MiB/s`) beats system `xz` CLI (`24.4 ms`, **2.00x**, smaller output `27,404` vs `27,540 B`) and Python (`44.4 ms`, **3.65x**).
- **XZ decode (`#1`):** Alien `-O2` **`13.0 ms`** (`153 MiB/s`) beats system `xz` CLI (`14.0 ms`, **1.07x**) and Python (`33.6 ms`, **2.58x**).
