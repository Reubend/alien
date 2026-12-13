# Bzip2 and XZ codec benchmark

Pinned, interleaved 2 MiB file-to-file encode and decode benchmark comparing Alien (`lib/bzip2.aln`, `lib/xz.aln`) against the system `bzip2` and `xz` CLI tools, Python stdlib (`bz2`/`lzma`), and Go stdlib (`compress/bzip2` decode).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/bzip2_xz/run.aln /tmp/bz2_xz_bench 0 5 --out-json bench/bzip2_xz/results.json
```

All arms run pinned to a single logical CPU in rotated order and verify exact SHA-256 round-trip parity before recording samples. Raw per-round nanosecond samples, medians, output sizes, sanitized tool versions, and load averages are written to [`results.json`](results.json).

## Verified Results & Transparency Notes (`results.json`, CPU 140, 5 Rounds, Load 33.15 -> 31.70, Exact SHA-256 Parity)

Tooling recorded in [`results.json`](results.json): Alien `-O2 --strict-types`, `bzip2 1.0.8`, `xz 5.2.5`, Go `go1.27.3`, Python `3.9.25` stdlib (`bz2`/`lzma`). Alien holds **2/4 `#1` on matched-work `xz`** (encode and decode), leads `bzip2` encode on wall time via a simpler single-table block encoder (`+43%` larger output), and beats Go/Python on `bzip2` decode while trailing `bzip2 -d` CLI (`Active WIP`):

- **`xz` encode (`#1`, `2.04x` faster than `xz -0` CLI):** Alien **`12.81 ms`** (`156 MiB/s`, `27,388 B`) beats `xz -0` CLI `26.11 ms` (`76 MiB/s`, `27,520 B`) and Python `48.35 ms` (**3.77x** faster), while emitting a smaller stream.
- **`xz` decode (`#1`, `1.14x` faster than `xz -d` CLI):** Alien **`12.95 ms`** (`154 MiB/s`) beats `xz -d` CLI `14.79 ms` (`135 MiB/s`) and Python `35.33 ms` (**2.73x** faster).
- **`bzip2` encode (`#1` on wall time; output size note):** Alien **`144.84 ms`** (`13 MiB/s`) beats `bzip2 -9` CLI `173.52 ms` (**1.20x**, `11 MiB/s`) and Python `214.62 ms` (**1.48x**, `9 MiB/s`) while emitting a larger stream (`109,469 B` vs `76,502 B`, `+43%`) because it uses a single fixed Huffman table per block rather than `bzip2 -9`'s iterative 6-table block optimization. Both streams pass `bzip2 -t` and decode identically.
- **`bzip2` decode (`Active WIP` vs `bzip2 -d` CLI; beats Go & Python):** Alien **`68.17 ms`** (`29 MiB/s`) beats Go stdlib `73.17 ms` (**1.07x**, `27 MiB/s`) and Python `94.89 ms` (**1.39x**, `21 MiB/s`), trailing `bzip2 -d` CLI `46.82 ms` (`42 MiB/s`, `Active WIP (optimization in progress)`).
