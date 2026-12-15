# AlienOS Networking v3 Comparative Benchmarks (`bench/os_net/`)

Reproducible, apples-to-apples benchmark suite for AlienOS Networking v3 (`lib/os_net_*.aln`), implementing Sections 8.1 and 8.2 of [`docs/ALIEN-OS-NETWORKING-V3-DESIGN.md`](../../docs/ALIEN-OS-NETWORKING-V3-DESIGN.md).

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/os-net-1-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/os-net-1-light.svg">
    <img alt="AlienNet v3 Suites 1-3 Throughput" src="../../docs/assets/bench/os-net-1-light.svg" width="390">
  </picture>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="../../docs/assets/bench/os-net-2-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="../../docs/assets/bench/os-net-2-light.svg">
    <img alt="AlienNet v3 Suite 4 Memory and Wasm Bundles" src="../../docs/assets/bench/os-net-2-light.svg" width="390">
  </picture>
</p>

## Reproducing

- Run the pure-Alien harness end-to-end (compiles Alien `-O2` binaries, Wasm32 + JS bridge bundles, and C/Rust/Go baselines, pins execution via `taskset -c ${ALIEN_BENCH_CPU:-0}`, runs fail-closed 3-round median measurements validating `ok_iters == iters` on every round, asserts `tx_pkts == 5301` on `lwIP` and `smoltcp` and exact full-packet SHA-256 + `wire_hdr` + `tag` `--verify-vec` parity on QUIC without overwriting outputs on any comparator error, probes every native binary uniformly via `smaps_probe`, writes [`results.json`](results.json) atomically, and renders the four responsive Light/Dark SVGs):
  - `build/alien-run --lib-dir lib bench/os_net/run_bench.aln`
  - Or via Make: `make bench-aliennet`
- Verify freshness of checked-in SVGs and README numbers against [`results.json`](results.json):
  - `build/alien-run --lib-dir lib bench/os_net/run_bench.aln --check`
- All Alien binaries compile with `build/alien -O2` keeping every `os_net_access`, `K17`, RFC 5961, HPACK, QPACK, TLS 1.3, and QUIC v1 check active. Alien ELFs are already emitted stripped (`strip_noop: true`, so `unstripped_bytes == stripped_bytes`).
- C baselines (including zero-alloc custom-pbuf `lwIP 2.2.0` with matched RX payload copy + immediate `tcp_ack_now`, `llhttp v9.2.1`, `nghttp2 v1.64.0`, `ls-qpack v2.6.1`, `c_loopback_ring.c`, and OpenSSL `c_openssl_bio.c` / `c_openssl_quic_1rtt.c`) compile directly from source with `gcc -O3 -march=native -DNDEBUG`, Rust baselines (`smoltcp v0.12.0` with `set_ack_delay(None)` and `rust_loopback_ring.rs`) compile with `rustc -C opt-level=3 -C target-cpu=native`, and Go baselines compile with `go build -ldflags="-s -w"`.
- Optional unfetched external comparators (`httparse`, `h2`, `x/net/http2`, `h3`, `mbedTLS`, `rustls`, `libcurl+OpenSSL`, `reqwest+rustls`) probe local install paths, print `[SKIP]`, and record `"status": "unavailable"` in [`results.json`](results.json) (never fabricated). See `tools/scripts/setup-deps.sh` for SHA-256 pinned optional versions.

## Pairing Matrix Discipline (Sections 8.1 and 8.2)

Every row in [`results.json`](results.json) declares `id`, `status`, `role`, `io_boundary`, `exercised_features`, `included_artifacts`, and `metrics`:

- **Matched ranked pairs across Suites 1-3:** Only workloads performing equivalent operations are ranked head-to-head:
  - Suite 1a IPv4/TCP userspace ring on dual-stack stacks (`alien_os_net_dualstack_ring` vs `c_lwip_ring` [`lwIP 2.2.0` `NO_SYS=1` custom `pbuf` + RX payload copy + `tcp_ack_now`, `tx_pkts = 5301` asserted] and `rust_smoltcp_ring` [`smoltcp 0.12.0` with `set_ack_delay(None)`, `tx_pkts = 5301` asserted]): all three execute 40+payload B IPv4+TCP RX delivery, non-fragmented IPv4 + src/dst IP + port + sequence/window validation, RX payload copy/consume, and exact 1-ACK-per-segment wire emission (`5301` TX packets = 1 SYN-ACK + 5,300 segments; Alien refreshes live authority per segment on a pre-accepted `WireRing` slot while lwIP/smoltcp also perform PCB/socket lookup inside `ip4_input`/`iface.poll`).
  - Suite 1b in-broker provenance loopback ring (`alien_os_net_loopback` vs matched `c_loopback_ring` and `rust_loopback_ring`): all three time the identical steady-state `key56` fast path (verifying steady-state provenance fixed point, 64 KiB queue bound, 56-bit identity key, timestamp range, and 64 B / 1,220 B payload copy, with cold fallback to full lease/NS7/NS8/`os_acc_hwm_recv` admission; timed fixtures use zero leases and fixed-point provenance).
  - Suite 2 HTTP/1.1 12-header allocating codec (`alien_os_net_http1_codec` vs `go_net_http`).
  - Suite 2 HTTP/1.1 12-header zero-alloc response span parser (`alien_os_net_http1_span_parse` vs `c_llhttp`, compact `<= 8,449 B` / `vl <= 4,095 B` packed spans with exact fallback to the unpacked RFC 9110 reference parser on special headers).
  - Suite 2 HTTP/2 12-header HPACK Huffman + 16 KiB DATA codec (`alien_os_net_h2` vs `c_nghttp2`, poisoning and verifying decoded output bytes every iteration plus full 16 KiB comparison).
  - Suite 3 TLS 1.3 16 KiB record seal-only (`alien_os_net_tls_native_record_16k_seal` vs `c_openssl3_bio_record_16k_seal_only`).
  - Suite 3 TLS 1.3 16 KiB bidirectional seal+open (`alien_os_net_tls_native_record_16k_seal_open` vs `c_openssl3_bio_record_16k_write_read`).
  - Suite 3 QUIC v1 1-RTT 1,200 B payload packet protection (`alien_os_net_quic_1rtt_1200b_seal_open` vs `c_openssl3_quic_1rtt`, live `--verify-vec` exact token parity asserted by `run_bench.aln` directly through the timed epoch-key seal + TX/RX HP unmask + open path on full 1,229 B protected packet SHA-256 `181222408e9e15679334a858d9abad121a32e1ac01bc554e103f7cec39ed41bd`, wire header `4353525633534349440cea148c`, and GCM tag `3b0d9d9a19d0f8be21ed45712b4b491c`, OpenSSL `3.5.9` verified via `pkg-config`).
- **Standalone unmatched scopes (`role = "standalone-*"`, unranked reference comparisons):**
  - Suite 2 HTTP/3 (`alien_os_net_h3` vs `c_ls_qpack`, both `standalone-codec`): Alien emits static non-Huffman QPACK literals (`h3_qpack_static_non_huffman`) while `ls-qpack` uses Huffman + encoder history (`h3_qpack_huffman_history`).
  - Suite 3 TLS 1.3 handshakes (`standalone-tls-handshake`): Alien's PQ PIN-verified handshakes are reported separately from OpenSSL's two-sided `SSL_VERIFY_PEER` pair.
  - Suite 4 OS-kernel-socket processes (`T2-host-v2`, `go_net_http_proc`, `c_openssl3_bio_proc`, `c_loopback_v6_proc`) are uniformly probed via `smaps_probe` at `PTRACE_EVENT_EXIT`.
- **Userspace-ring profiles & stub diagnostic:** `T1-TLS-Live` is qualified via `tls-sans-io-port-v2-live-p`. Stub-only `T1-TLS` is isolated as `"role": "stub_overhead_only"`.
- **Wasm32 + JS bridge bundles (`io_boundary = "wasm-fetch-bridge"`):** `T3-Wasm-prod` and `T3-Wasm-browser-v2` report exact matched totals (`stripped .wasm + web_net_bridge.mjs`, raw and gzipped).

## Latest Measured Results (`bench/os_net/results.json`)

### Suite 1: L2/L3 + TCP/IP Packet Throughput & Loopback

- **1a. IPv4/TCP Userspace Ring on Dual-Stack Stacks (`userspace-ring`, `ranked-userspace`, `ok_iters = 2000/2000`, 3-round median):**
  - **Alien `os_net_native_dualstack` + `os_net_tcp_srv` (zero-alloc affine wire-packet ring, live authority refresh, non-fragmented IPv4 src/dst IP + ports + RFC 5961 + RX payload copy + full 40 B IPv4+TCP ACK):**
    - 64 B segment: **3.94M seg/s** (p50 `0.180 us`, p95 `0.220 us`, p99 `0.231 us`, `240.4 MiB/s`)
    - 1,220 B segment: **3.99M seg/s** (p50 `0.200 us`, p95 `0.240 us`, p99 `0.251 us`, **`4,647.8 MiB/s`**)
  - **C11 `lwIP 2.2.0` (`NO_SYS=1`, custom `pbuf` + RX payload copy + immediate `tcp_ack_now`, `tx_pkts = 5301`, `-O3 -march=native -DNDEBUG`, stripped `134.8 KiB`):**
    - 64 B segment: `3.06M seg/s` (p50 `0.271 us`, p99 `0.361 us`, `186.8 MiB/s`)
    - 1,220 B segment: `2.80M seg/s` (p50 `0.321 us`, p99 `0.451 us`, `3,253.0 MiB/s`)
  - **Rust `smoltcp 0.12.0` (`set_ack_delay(None)`, `tx_pkts = 5301`, `-C opt-level=3 -C target-cpu=native`, stripped `414.4 KiB`):**
    - 64 B segment: `2.51M seg/s` (p50 `0.321 us`, p99 `0.511 us`, `153.2 MiB/s`)
    - 1,220 B segment: `2.32M seg/s` (p50 `0.371 us`, p99 `0.441 us`, `2,695.8 MiB/s`)
  - **Ratio (#1 vs `lwIP 2.2.0` and `smoltcp 0.12.0`):** Alien beats `lwIP 2.2.0` by **1.29x / 1.43x** and beats `smoltcp 0.12.0` by **1.57x / 1.72x**.
- **1b. Provenance Loopback Ring (`in-broker-loopback`, `ranked-loopback`, identical `key56` steady-state fast path + payload copy, `ok_iters = 2000/2000`):**
  - **Alien `os_net_loopback` (`loopback-ring-step-fast!` + payload copy):**
    - 64 B payload: `8.01M msg/s` (p50 `0.070 us`, p95 `0.081 us`, p99 `0.090 us`, `489.0 MiB/s`)
    - 1,220 B payload: **7.98M msg/s** (p50 `0.080 us`, p95 `0.090 us`, p99 `0.110 us`, **`9,282.7 MiB/s`**)
  - **C11 `-O3 -march=native` (`c_loopback_ring.c`, matched `key56` fast path, stripped `14.7 KiB`):**
    - 64 B payload: `11.84M msg/s` (p50 `0.040 us`, p99 `0.051 us`, `722.7 MiB/s`)
    - 1,220 B payload: `10.98M msg/s` (p50 `0.050 us`, p99 `0.051 us`, `12,775.4 MiB/s`)
  - **Rust `-O3 -C target-cpu=native` (`rust_loopback_ring.rs`, matched `key56` fast path, stripped `367.0 KiB`):**
    - 64 B payload: `10.02M msg/s` (p50 `0.050 us`, p99 `0.061 us`, `611.8 MiB/s`)
    - 1,220 B payload: `7.41M msg/s` (p50 `0.070 us`, p99 `0.110 us`, `8,619.4 MiB/s`)
  - **Comparison (WIP vs C11):** Alien beats Rust `-O3` on 1,220 B (**1.08x**) and trails C11 `-O3` (`0.68x / 0.73x`, WIP) and Rust `-O3` on 64 B (`0.80x`, WIP).
- **1c. OS-Kernel IPv6 `::1` Socket Reference (`os-kernel-socket`, `standalone-process-only`, C `-O3 -march=native`):**
  - 64 B round-trip: `96.4k ops/s` (p50 `9.505 us`, p99 `27.942 us`, `11.8 MiB/s`)
  - 1,220 B round-trip: `91.9k ops/s` (p50 `10.065 us`, p99 `27.942 us`, `213.9 MiB/s`)

### Suite 2: Pure HTTP/1.1, HTTP/2 & HTTP/3/QPACK Codecs (`in-memory-codec`)

- **HTTP/1.1 12-Header Request Build + Response Parse (`ranked-codec`, matched 1-to-1 allocating codec, pre-parsed URL):**
  - **Alien `os_net_http1_codec`:** **161.7k ops/s** (p50 `5.758 us`, p95 `7.211 us`, p99 `21.071 us`, `ok_iters = 2000/2000`)
  - **Go `net/http` (`-ldflags="-s -w"`):** `55.2k ops/s` (p50 `14.642 us`, p95 `30.897 us`, p99 `63.236 us`)
  - **Ratio (#1 vs Go `net/http`):** Alien is **2.93x faster** than Go `net/http`.
- **HTTP/1.1 12-Header Zero-Alloc Response Span Parser (`ranked-codec`, matched 1-to-1 response parse + 12-header span extraction):**
  - **Alien `os_net_http1_codec` (`os-net-http1-codec-parse-spans-packed!`, `-O2`, `zero_alloc_swar_simd_spans`, `rfc9110_strict`):** `1.56M ops/s` (p50 `0.571 us`, p95 `0.621 us`, p99 `0.651 us`, `ok_iters = 2000/2000`)
  - **C11 `llhttp` v9.2.1 (`-O3 -march=native -DNDEBUG`, `llhttp_execute`):** `1.94M ops/s` (p50 `0.421 us`, p95 `0.771 us`, p99 `0.812 us`, stripped `66.7 KiB`)
  - **Comparison (WIP):** Tighter tail latency (`0.651` vs `0.812 us` p99); wall `ops/s` is `0.81x` of C11 `llhttp` (WIP).
- **HTTP/2 12-Header HPACK Huffman + 16 KiB DATA Frame (`ranked-codec`, matched RFC 7541 Appendix B Huffman encode + decode + poisoned payload verify):**
  - **Alien `os_net_h2` + `os_net_h2_huff` (`-O2`, `h2_hpack_huffman`, `rfc9113_strict`):** **`158.0k ops/s`** (p50 `5.959 us`, p95 `6.520 us`, p99 `20.851 us`, **`2,469.4 MiB/s`**, `ok_iters = 2000/2000`)
  - **C11 `nghttp2` v1.64.0 (`-O3 -march=native -DNDEBUG`, compiled directly from HPACK C sources, `h2_hpack_huffman`):** `146.4k ops/s` (p50 `6.480 us`, p95 `7.391 us`, p99 `22.113 us`, `2,288.0 MiB/s`, stripped `75.5 KiB`)
  - **Ratio (#1 vs inline C11 `nghttp2`):** Alien is **1.08x faster** in throughput (`1.09x` faster p50, `5.959` vs `6.480 us`) than inline C11 `nghttp2`.
- **HTTP/3 Static QPACK + 16 KiB DATA Frame (`standalone-codec`, unranked reference comparison: static non-Huffman vs Huffman + encoder history):**
  - **Alien `os_net_h3` (`-O2`, `h3_qpack_static_non_huffman`):** `196.8k ops/s` (p50 `4.997 us`, p95 `6.470 us`, p99 `17.666 us`, `3,074.5 MiB/s`)
  - **C11 `ls-qpack` v2.6.1 (`-O3 -march=native -DNDEBUG`, `h3_qpack_huffman_history`):** `138.3k ops/s` (p50 `6.911 us`, p95 `7.300 us`, p99 `22.664 us`, `2,160.3 MiB/s`, stripped `854.8 KiB`)
- Optional unfetched Rust/Go comparators `rust_httparse`, `rust_h2`, `go_x_net_http2`, and `rust_h3`: `[SKIP]` (`unavailable`)

### Suite 3: Live Native TLS 1.3 & QUIC v1 (`in-memory-bio`, Transparent Attribution)

- **Matched 16 KiB Record Seal-Only (`ranked-tls-record-seal`, unidirectional encrypt-only, `TLS_AES_128_GCM_SHA256`):**
  - **Alien `os_net_tls_native` + `acr_tls_sansio` (`tls-v2-seal-tx-checked`):** **`4903.2 MiB/s`** (`313.8k ops/s`, p50 `2.904 us`, p95 `3.836 us`, p99 `5.058 us`, `ok_iters = 2000/2000`)
  - **C OpenSSL 3.5.9 BIO `record_16k_seal_only` (`SSL_write` only; raw BIO drain outside timer):** `4479.2 MiB/s` (`286.7k ops/s`, p50 `3.154 us`, p95 `3.886 us`, p99 `4.437 us`)
  - **Ratio (#1 vs OpenSSL 3.5.9):** Alien is **1.09x faster (+9.5%)** than OpenSSL 3.5.9 BIO.
  - **`tls-v2-seal-tx-checked` wrapper overhead (no-op AEAD provider):** p50 `0.080 us` (`10.79M ops/s`, `168,646.4 MiB/s`)
- **Matched 16 KiB Bidirectional Record Seal+Open (`ranked-tls-record-rw`, encrypt + decrypt, bit-exact plaintext verified outside timer):**
  - **Alien `os_net_tls_native` + `acr_tls_sansio` (`seal-app` + `open-app`):** `2184.7 MiB/s` (`139.8k ops/s`, p50 **`6.540 us`**, p95 `8.324 us`, p99 `24.718 us`, `ok_iters = 2000/2000`)
  - **C OpenSSL 3.5.9 BIO `record_16k_write_read` (`SSL_write` + `SSL_read` + `memcmp` verify):** `2224.8 MiB/s` (`142.4k ops/s`, p50 `7.301 us`, p95 `7.782 us`, p99 `18.407 us`)
  - **Comparison (WIP):** Faster p50 (`6.540` vs `7.301 us`); summed-operation throughput is `0.98x` of OpenSSL 3.5.9 BIO (WIP).
- **Matched Live QUIC v1 1-RTT 1,200 B Payload Seal + Advancing PN + AES-128-ECB HP Apply/Remove + Open (`ranked-quic-1rtt`, live exact-token full-packet SHA-256 + RX HP unmask `--verify-vec` parity asserted):**
  - **Alien `os_net_quic_v1` + `acr_quic_sansio` (`qso-epoch-seal-1rtt-into` + `qso-epoch-hp-mask!` + `qso-epoch-open-1rtt-into!`):** `739.1k ops/s` (`845.8 MiB/s`, p50 `1.282 us`, p95 `1.983 us`, p99 `2.313 us`, `ok_iters = 2000/2000`)
  - **C11 + OpenSSL 3.5.9 EVP (`c_openssl_quic_1rtt.c`, hoisted `EVP_CIPHER_CTX`, `-O3 -march=native`, stripped `18.8 KiB`):** `871.5k ops/s` (`997.3 MiB/s`, p50 `1.082 us`, p95 `1.242 us`, p99 `1.342 us`)
  - **Comparison (WIP):** `0.85x` of OpenSSL 3.5.9 EVP (`1.282` vs `1.082 us` p50; WIP awaiting zero-alloc fused 1-RTT seal/open `SecretSlot` builtin) with programmatic full-packet SHA-256 byte-exact parity verified.
- **Standalone Alien TLS 1.3 Handshakes (`standalone-tls-handshake`, PIN-verified, unranked):**
  - **Alien `client_full_plus_server_flight_build_pin` (`X25519MLKEM768`):** `802 ops/s` (p50 `1.2091 ms` / `1,209.1 us`, p95 `1.6863 ms`, p99 `1.8664 ms`, `ok_iters = 200/200`)
  - **Alien `client_only_pin_verified` (`X25519MLKEM768`):** `1,074 ops/s` (p50 `0.9241 ms` / `924.1 us`, p95 `1.0798 ms`, p99 `1.1694 ms`, `ok_iters = 1000/1000`)
- **Standalone OpenSSL 3.5.9 BIO Two-Sided Handshakes (`standalone-tls-handshake`, Ed25519 X.509 `SSL_VERIFY_PEER`, unranked):**
  - Classical `X25519`: `1,246 ops/s` (p50 `0.6902 ms`, p95 `1.0764 ms`, p99 `1.1033 ms`)
  - Hybrid PQ `X25519MLKEM768`: `876 ops/s` (p50 `1.0269 ms`, p95 `1.6652 ms`, p99 `1.8652 ms`)
- Optional comparators `c_mbedtls_bio` (`mbedTLS`) and `rust_rustls_bio` (`rustls`): `[SKIP]` (`unavailable`)

### Suite 4: Whole-Process Memory (Uniform `smaps_probe` `Rss`/`Pss`) & Stripped Sizes

- **Userspace-Ring Native Profiles (`io_boundary = "userspace-ring"`, all `exit_code = 0`, `strip_noop = true`):**
  - **`T1-TLS-Live`** (`ranked-userspace-pin-tls`, qualified via `tls-sans-io-port-v2-live-p`): stripped `10.23 MiB`, `Rss = 9,696 KiB`, `Pss = 9,696 KiB`, `GC AnonRw = 1,264 KiB`
  - **`T1-TLS`** (`stub_overhead_only`, non-ranked diagnostic): stripped `7.42 MiB`, `Rss = 5,104 KiB`, `Pss = 5,104 KiB`, `GC AnonRw = 264 KiB`
  - **`T1-TLS-CA`** (`standalone-userspace-ca-interval`, CA + Roughtime whole-interval): stripped `10.64 MiB`, `Rss = 9,784 KiB`, `Pss = 9,784 KiB`, `GC AnonRw = 1,220 KiB`
  - **`T2-native-dualstack`** (`ranked-userspace-plain`, IPv4/IPv6 + TCP server + loopback): stripped `6.66 MiB`, `Rss = 5,416 KiB`, `Pss = 5,412 KiB`, `GC AnonRw = 192 KiB`
  - **`T2-native-tls-http`** (`ranked-userspace-tls-http`, TLS 1.3 + HTTP/1.1 + HTTP/2 without DoH/WS): stripped `8.32 MiB`, `Rss = 8,720 KiB`, `Pss = 8,720 KiB`, `GC AnonRw = 1,124 KiB`
  - **`T2-native-tls`** (`standalone-userspace-full`, TLS 1.3 + H1/H2 + DoH/DoT + WS/ALNR): stripped `12.26 MiB`, `Rss = 10,628 KiB`, `Pss = 10,628 KiB`, `GC AnonRw = 724 KiB`
  - **`T2-quic-h3`** (`standalone-userspace-quic-h3`, QUIC v1 + HTTP/3 + live `acr_quic_sansio` `QuicCryptoPort` + AOSN1 v6): stripped `13.09 MiB`, `Rss = 12,152 KiB`, `Pss = 12,148 KiB`, `GC AnonRw = 776 KiB`
  - Optional comparators `c_lwip_mbedtls_pin` and `rust_smoltcp_rustls_pin`: `[SKIP]` (`unavailable`)
- **OS-Kernel-Socket Processes (`io_boundary = "os-kernel-socket"`, `role = "standalone-process-only"`, uniform `smaps_probe`):**
  - **`T2-host-v2`** (`boot_selftest_exit`): stripped `12.98 MiB`, `Rss = 9,000 KiB`, `Pss = 9,000 KiB`, `GC AnonRw = 260 KiB`
  - **Go `net/http` codec** (`post_benchmark_exit`, no TLS/sockets): stripped `3.82 MiB`, `Rss = 11,344 KiB`, `Pss = 9,742 KiB`
  - **C OpenSSL 3.5.9 BIO** (`post_benchmark_exit`, dynamic `libssl`/`libcrypto`): stripped `23.0 KiB`, `Rss = 8,656 KiB`, `Pss = 4,413 KiB`
  - **C Linux IPv6 loopback socket** (`post_benchmark_exit`): stripped `14.9 KiB`, `Rss = 1,944 KiB`, `Pss = 196 KiB`
  - Optional comparators `c_libcurl_openssl` and `rust_reqwest_rustls`: `[SKIP]` (`unavailable`)
- **Wasm32 + JS Bridge Bundles (`io_boundary = "wasm-fetch-bridge"`, `--wasm-strip --wasm-compact --wasm-no-eh`):**
  - **`T3-Wasm-prod`:** `396,578 B` (`149,248 B` gz) `.wasm` + `38,563 B` (`9,348 B` gz) `web_net_bridge.mjs` = **`435,141 B` raw / `158,596 B` (`154.9 KiB`) gzip**
  - **`T3-Wasm-browser-v2`:** `384,381 B` (`142,322 B` gz) `.wasm` + `38,563 B` (`9,348 B` gz) `web_net_bridge.mjs` = **`422,944 B` raw / `151,670 B` (`148.1 KiB`) gzip**
