# Bzip2 and XZ codec benchmark

Pinned, interleaved 2 MiB file-to-file encode and decode benchmark comparing Alien (`lib/bzip2.aln`, `lib/xz.aln`) against the system `bzip2` and `xz` CLI tools, Python stdlib (`bz2`/`lzma`), and Go stdlib (`compress/bzip2` decode).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/bzip2_xz/run.aln /tmp/bz2_xz_bench 0 5 --out-json bench/bzip2_xz/results.json
```

All arms run pinned to a single logical CPU in rotated order and verify exact SHA-256 round-trip parity before recording samples. Raw per-round nanosecond samples, medians, output sizes, sanitized tool versions, and load averages are written to [`results.json`](results.json).

## Verified Results & Transparency Notes (`results.json`, CPU 140, 5 Rounds, Exact SHA-256 Parity)

- **`xz` encode (`#1`, `2.01x` faster than `xz -0` CLI!):** Alien **`12.49 ms`** (`160 MiB/s`, `27,376 B`) beats `xz -0` CLI `25.08 ms` (`79 MiB/s`, `27,512 B`) and Python `48.71 ms` (**3.90x** faster), while emitting a smaller stream.
- **`xz` decode (`#1`, `1.08x` faster than `xz` CLI!):** Alien **`13.55 ms`** (`147 MiB/s`) beats `xz` CLI `14.66 ms` (`136 MiB/s`) and Python `35.36 ms` (**2.61x** faster).
- **`bzip2` encode (`#1` on wall time; output size note):** Alien **`160.1 ms`** beats `bzip2 -9` CLI `176.6 ms` (**1.10x**) and Python `197.6 ms` (**1.23x**) while emitting a larger stream (`109,395 B` vs `76,572 B`, `+43%`) because it uses a single fixed Huffman table per block rather than `bzip2 -9`'s iterative 6-table block optimization. Both streams pass `bzip2 -t` and decode identically.
- **`bzip2` decode (`Active WIP` vs `bzip2` CLI):** Alien **`56.80 ms`** (`35 MiB/s`) beats Python `66.80 ms` (**1.18x**) and matches Go stdlib `56.23 ms`, while trailing `bzip2 -d` CLI `45.97 ms` (`1.24x`, `Active WIP (optimization in progress)`).
