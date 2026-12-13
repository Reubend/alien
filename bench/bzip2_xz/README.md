# Bzip2 and XZ codec benchmark

Pinned, interleaved 2 MiB file-to-file encode and decode benchmark comparing Alien (`lib/bzip2.aln`, `lib/xz.aln`) against the system `bzip2` and `xz` CLI tools, Python stdlib (`bz2`/`lzma`), and Go stdlib (`compress/bzip2` decode).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/bzip2_xz/run.aln /tmp/bz2_xz_bench 0 5 --out-json bench/bzip2_xz/results.json
```

All arms run pinned to a single logical CPU in rotated order and verify exact SHA-256 round-trip parity before recording samples. Raw per-round nanosecond samples, medians, output sizes, sanitized tool versions, and load averages are written to [`results.json`](results.json).

## Verified Results & Transparency Notes (`results.json`, CPU 128, 5 Rounds, GCC 15.2.1, Python 3.14.10, Exact SHA-256 Parity)

- **`xz` encode (`#1`, `1.85x` faster than `xz -0` CLI):** Alien **`14.40 ms`** (`138 MiB/s`, `27,376 B`) beats `xz -0` CLI `26.58 ms` (`75 MiB/s`, `27,512 B`) and Python `50.24 ms` (**3.49x** faster), while emitting a smaller stream.
- **`bzip2` encode (`#1` on wall time; output size note):** Alien **`178.11 ms`** beats `bzip2 -9` CLI `182.32 ms` (**1.02x**) and Python `229.70 ms` (**1.29x**) while emitting a larger stream (`109,395 B` vs `76,572 B`, `+43%`) because it uses a single fixed Huffman table per block rather than `bzip2 -9`'s iterative 6-table block optimization. Both streams pass `bzip2 -t` and decode identically.
- **`xz` decode (`Active WIP` vs `xz` CLI):** Alien **`16.18 ms`** (`123 MiB/s`) beats Python `38.34 ms` (**2.37x** faster), within `4.6%` of `xz` CLI `15.47 ms` (`129 MiB/s`).
- **`bzip2` decode (`Active WIP` vs `bzip2` CLI/Go/Python):** Alien **`105.86 ms`** (`18 MiB/s`) trails `bzip2 -d` CLI `54.54 ms`, Go stdlib `72.14 ms`, and Python `75.04 ms` (`Active WIP (optimization in progress)`).
