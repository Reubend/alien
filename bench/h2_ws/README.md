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

Latest CPU-129 GCC 15.2.1 medians ([`results.json`](results.json), 7 interleaved rounds, Python 3.14.10, `clang 21.1.0` C ASan+UBSan pass, exact SHA-256 parity across all 6 languages):

- **`ws`:** Alien **45.20 ms codec (`#1` overall)** (down from 99.16 ms, `2.19x` speedup; beats Rust 49.71 ms, C `-O3 -march=native` 51.11 ms, Go 64.12 ms, Node 79.25 ms, Python 438.78 ms). Direct contiguous `!u8-vec` framing and unmasking (`ws-frame-write-u8`, `ws-frame-parse-header-u8`, `ws-mask-u8` 8x56-byte SWAR in `lib/websocket.aln`) plus AVX2 `u8-vec-eq-range` verification eliminated 128 MiB of intermediate `strbuf-to-str` copies.
- **`h2frames` (Active WIP vs C/Rust):** Alien **6.13 ms codec / 15.74 ms wall** (beats Rust 16.29 ms wall and Go 7.24 / 17.44 ms; within 0.06 ms of C 15.68 ms wall and 1.05x of C 5.82 ms / Rust 5.83 ms codec). Call-free leaf `with-h2-frame-leaf` (`lib/http2_frame.aln`), single-slot `pend[k]` flow-control state (`recv[k] = 65535 - pend[k]`), and 2-store `u56` HEADERS / 4-store PING emission match C instruction counts (`30.2M vs 29.5M`) with fewer total branches (`5.38M vs 5.65M`).
- **`hpack` (Active WIP vs C/Rust):** Alien **94.14 ms** (down from 119.49 ms; beats Go 114.83 ms by `1.22x`, Node 365.24 ms, Python 1,526.8 ms; trails C 66.98 ms, Rust 78.80 ms).

Open compiler optimization opportunities on trailing rows:

- **Jump-table lowering for dense integer `case`/`cond` dispatch (`h2frames`):** Hardware counter profiling (`perf stat`) shows `h2frames` executes essentially identical instructions (`30.2M vs 29.5M`) and fewer branches (`5.38M vs 5.65M`) than C `-O3`, with the remaining ~0.33 ms codec gap coming from ~28k extra branch mispredictions on binary-tree frame-type dispatch vs C's 10-entry jump table.
- **Zero-copy `str` slices and compact Huffman lookup-table dispatch (`hpack`):** Header-name/value slicing still allocates fresh heap strings per header field, and HPACK Huffman decode checks bounds per byte.
- **256-bit AVX2 `bytes-xor-mask4` intrinsic and zero-copy `read-file-u8` (`ws` wall time):** Codec time already ranks `#1` (`44.89 ms`); eliminating the pre-timer `read-file` `str -> u8-vec` copy and adding AVX2 4-byte XOR masking will lower process wall time and peak RSS further.
