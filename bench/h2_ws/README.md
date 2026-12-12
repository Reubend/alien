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

## Current Results and Open Compiler Optimization Opportunities

Latest CPU-16 GCC 15.2.1 medians (`results.json`, 7 interleaved rounds, `clang 21.1.0` C ASan+UBSan pass, exact SHA-256 parity across all 6 languages):

- **`h2frames` (Active WIP vs C/Rust):** Alien **5.44 ms codec / 14.74 ms wall** (down from 8.19 ms codec / 18.75 ms wall; beats Go 6.29 / 16.15 ms, Node 48.17 / 93.17 ms, Python 63.87 / 91.20 ms; trails C 4.55 / 14.14 ms and Rust 4.86 / 14.44 ms). Zero-copy inline `with-h2-frame-span`, branchless DATA/HEADERS padding and WINDOW_UPDATE indexing, 6-GPR leaf `h2-loop` with interleaved `(recv, pend)` slots, and streaming `!strbuf` encoders (`lib/http2_frame.aln`) cut `h2frames` codec time by `1.50x` and brought total wall time within `4.2%` of C.
- **`hpack` (Active WIP vs C/Rust/Go):** Alien **119.49 ms** (down from 136.31 ms; beats Node 368.11 ms, Python 1,507.76 ms; vs C 66.98 ms, Rust 78.21 ms, Go 114.26 ms)
- **`ws` (Active WIP vs Rust/C/Go/Node):** Alien **99.16 ms** (beats Python 456.43 ms; vs Rust 51.68 ms, C 52.93 ms, Go 69.37 ms, Node 82.37 ms)

Open compiler optimization opportunities on trailing rows:

- **256-bit AVX2 `bytes-xor` intrinsic and large-object (`>= 1 MiB`) slab reuse (`ws`):** Profiling shows ~47.5% of `ws` in scalar `websocket/mask-28` XOR loops and ~42.6% in `rt_w1s_los_try_promote` plus kernel `mmap`/page-fault churn for large frame buffers. A SIMD `bytes-xor-mask4` builtin and a reusable LOS slab cache would cut both costs sharply.
- **Zero-copy `str` slices, jump-table lowering, and compact lookup-table dispatch (`hpack`, `h2frames`):** Header-name/value slicing allocates fresh heap strings per header field, HPACK Huffman decode still checks bounds per byte, and `h2frames` retains ~0.89 ms of codec overhead from `case`-chain branch mispredictions and `i32-vec-set` range checks.
