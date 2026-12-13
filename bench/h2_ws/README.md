# HTTP/2 Framing, HPACK, and WebSocket Codec Benchmark

Run from the repository root on Linux after building the compiler and tools (`make compiler tools`):

```sh
PATH="$PWD/build:$PATH" ./bench/h2_ws/run.aln 72 /tmp/h2_ws_scratch 7
```

The runner checks the C comparator under ASan and UBSan on every workload, verifies byte-exact output SHA-256 across all six arms (Alien, C, Rust, Go, Node, Python), pins every timed run to the chosen CPU with rotating arm order, and writes `results.json` inside the scratch directory. Set `ALIEN_CC` to select the C compiler.

## Workloads

- **`hpack`:** Encode and decode HTTP/2 header blocks exercising static/dynamic table indexing and Huffman coding.
- **`h2frames`:** Parse and serialize HTTP/2 binary frame streams (HEADERS, DATA, SETTINGS, WINDOW_UPDATE, PING, RST_STREAM).
- **`ws`:** Mask, frame, unframe, and unmask WebSocket payload streams including large frames.

## Current Results and Open Compiler Optimization Opportunities (Active WIP)

Latest CPU-159 GCC 15.2.1 medians ([`results.json`](results.json), 7 interleaved rounds, codec `med/min <= 1.15` across all native arms; Alien `ws` wall-time `med/min = 1.228`, Python 3.12.15, `clang 21.1.0` C ASan+UBSan clean, exact SHA-256 parity across all 6 languages):

- **`h2frames` (`#1` overall, codec and wall):** Alien **3.78 ms codec / 9.99 ms wall** (beats Rust `5.84 ms` codec / `16.47 ms` wall by `1.55x` / `1.65x`, C `5.94 ms` / `16.71 ms` by `1.57x` / `1.67x`, Go `7.33 ms` / `18.17 ms`, Node `50.21 ms`, Python `76.78 ms`).
- **`ws` (`#1` overall codec; wall time Active WIP):** Alien **41.03 ms codec** (beats Rust `58.56 ms` by `1.43x`, C `61.83 ms` by `1.51x`, Go `72.06 ms`, Node `87.02 ms`, Python `493.90 ms`; process wall time `156.06 ms` trails Rust `100.56 ms`, C `104.78 ms`, and Go `114.13 ms` due to pre-codec file load). Direct contiguous `!u8-vec` framing and unmasking (`ws-frame-write-u8`, `ws-frame-parse-header-u8`, `ws-mask-u8` 8x56-byte SWAR in `lib/websocket.aln`) plus AVX2 `u8-vec-eq-range` verification eliminated 128 MiB of intermediate `strbuf-to-str` copies.
- **`hpack` (Active WIP vs C/Rust):** Alien **90.59 ms codec / 91.57 ms wall** (beats Go `117.79 ms` codec by `1.30x`, Node `373.61 ms`, Python `1,556.31 ms`; trails C `68.04 ms` and Rust `79.14 ms`).

Open compiler optimization opportunities on trailing rows:

- **Jump-table lowering for dense integer `case`/`cond` dispatch (`h2frames`):** Hardware counter profiling (`perf stat`) shows `h2frames` executes essentially identical instructions (`30.2M vs 29.5M`) and fewer branches (`5.38M vs 5.65M`) than C `-O3`, with the remaining ~0.33 ms codec gap coming from ~28k extra branch mispredictions on binary-tree frame-type dispatch vs C's 10-entry jump table.
- **Zero-copy `str` slices and compact Huffman lookup-table dispatch (`hpack`):** Header-name/value slicing still allocates fresh heap strings per header field, and HPACK Huffman decode checks bounds per byte.
- **256-bit AVX2 `bytes-xor-mask4` intrinsic and zero-copy `read-file-u8` (`ws` wall time):** Codec time already ranks `#1` (`44.89 ms`); eliminating the pre-timer `read-file` `str -> u8-vec` copy and adding AVX2 4-byte XOR masking will lower process wall time and peak RSS further.
