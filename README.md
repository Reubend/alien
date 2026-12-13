<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-lockup-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-lockup-light.svg">
    <img alt="Alien (Agent Language: Immutable, Effect-safe, Native)" src="docs/assets/alien-lockup-light.svg" width="520">
  </picture>
</p>

# The Alien Stack

**Our mission is to unlock extreme performance and efficiency across the software ecosystem while improving verifiability and trust.**

Alien is one pure, native, formally verifiable language across systems, databases, web, mobile, browser, ML, analytics, and operating systems.
Its simple syntax lets AI agents write succinct, fast-compiling code without sacrificing readability for human reviewers, who can read Alien code rendered in their favorite syntax (see [examples](docs/rendered)).
Its immutable defaults enable automatic extraction of [Lean](https://lean-lang.org/)-style contracts to machine-check memory safety, races, overflow, injection, and invariants across **every input** with zero unproven gaps.

> Learn **[Why Formal Verification?](docs/verification-and-security.md#why-formal-verification-and-why-lean-4)** and inspect **[real bugs caught in this repo](docs/verification-and-security.md#empirical-proof-real-bugs-caught-by-verification)**.

For updates follow [@yarivs](http://x.com/yarivs).

### The 9 Pillars at a Glance

Explore the Alien Stack at a glance: click any pillar icon or link below to jump straight to its code sample, benchmarks, and docs.

<!-- README-ICON-TABLE:START -->
<table>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#1-language"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-logo-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-logo.svg"><img src="docs/assets/alien-logo.svg" alt="1. Language" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#1-language">1. Language</a></strong> (<a href="docs/language-intro.md">Intro</a> · <a href="docs/language-guide.md">Guide</a> · <a href="docs/WHY-ALIEN-IS-FAST.md">Why It's Fast</a> · <a href="https://alienlang.github.io/alien/playground/">Live Playground</a>)<br>
      • A pure, zero-libc native language for fast, provably correct code across 10 targets.<br>
      • <strong>5.2x-37.7x</strong> faster compiles (~68 ms), <strong>1.4x-5.3x</strong> faster than C/Rust, <strong>494.6k req/s</strong> HTTP/1.1 (1.18x C), <strong>0</strong> static hazards.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#2-machine-learning-alien-ml"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-ml-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-ml-icon.svg"><img src="docs/assets/alien-ml-icon.svg" alt="2. Machine Learning (Alien-ML)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#2-machine-learning-alien-ml">2. Machine Learning (Alien-ML)</a></strong> (<a href="docs/ML-GUIDE.md">Guide</a> · <a href="docs/RECSYS.md">RecSys</a> · <a href="https://alienlang.github.io/alien/playground/">Live Playground</a>)<br>
      • A unified ML stack with pure autodiff, direct PTX GPU kernels, and LLM serving.<br>
      • Up to <strong>4.18x</strong> PyTorch on A100 Llama-3, <strong>1.54x</strong> 8xA100 70B TP8, <strong>4.52x-6.03x</strong> faster live 70B cold start vs vLLM/SGLang, <strong>600</strong> Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#3-mobile-alientouch"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-touch-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-touch-icon.svg"><img src="docs/assets/alien-touch-icon.svg" alt="3. Mobile (AlienTouch)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#3-mobile-alientouch">3. Mobile (AlienTouch)</a></strong> (<a href="docs/TOUCH.md">Guide</a> · <a href="docs/MEDIA-GUIDE.md">Media</a> · <a href="https://alienlang.github.io/alien/alienpic/">AlienPic Demo</a> · <a href="https://alienlang.github.io/alien/media/">Media Studio</a> · <a href="https://alienlang.github.io/alien/touch/">Wasm Demo</a> · <a href="docs/assets/touch-iteration-combined.gif">Touch GIF</a> · <a href="docs/assets/alien-media-showcase.gif">Media GIF</a>)<br>
      • A cross-platform native UI engine for 120 Hz iOS, Android, and Web apps.<br>
      • <strong>0.024 ms</strong> iOS / <strong>0.28 ms</strong> Android frames (343x/30x under 120 Hz), <strong>266x-4,613x</strong> faster live edits, <strong>475</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#4-games-aliengames"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-games-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-games-icon.svg"><img src="docs/assets/alien-games-icon.svg" alt="4. Games (AlienGames)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#4-games-aliengames">4. Games (AlienGames)</a></strong> (<a href="docs/ALIEN-GAMES-GUIDE.md">Guide</a> · <a href="https://alienlang.github.io/alien/games/">Live Arcade</a> · <a href="docs/assets/alien-games-showcase.gif">Live GIF</a>)<br>
      • A pure, deterministic 2D &amp; 3D Wasm32 &amp; mobile game SDK with sub-frame live coding.<br>
      • <strong>4/4 #1</strong> vs JS (Node/Bun) &amp; Go Wasm on Node (<strong>1.29x</strong> JS / <strong>1.55x</strong> Go on 6.5k-entity; <strong>1.09x</strong> Bun &amp; <strong>1.34x</strong> Node on 200-circle), <strong>26.6x</strong> smaller Wasm than Go, <strong>1.57 ms</strong> headless live hot-reload, <strong>140</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#5-web-alienweb"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-web-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-web-icon.svg"><img src="docs/assets/alien-web-icon.svg" alt="5. Web (AlienWeb)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#5-web-alienweb">5. Web (AlienWeb)</a></strong> (<a href="docs/ALIEN-WEB-GUIDE.md">Web</a> · <a href="docs/ALIEN-MVC-GUIDE.md">MVC</a> · <a href="https://alienlang.github.io/alien/playground/">Live Playground</a>)<br>
      • A zero-C, green-actor web stack and compile-time full-stack MVC framework.<br>
      • <strong>43.2k req/s</strong> full-stack SSR (10.1x Go, 1.56x Bun), <strong>1.44x-6.26x</strong> TechEmpower vs Bun/Go, <strong>454.9k RPC/s</strong> (1.03x C), <strong>925</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#6-database-aliendb"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-db-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-db-icon.svg"><img src="docs/assets/alien-db-icon.svg" alt="6. Database (AlienDB)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#6-database-aliendb">6. Database (AlienDB)</a></strong> (<a href="docs/ALIEN-DB-GUIDE.md">Guide</a> · <a href="docs/ALIEN-DB-MOBILE-GUIDE.md">Mobile</a> · <a href="https://alienlang.github.io/alien/playground/">Live Playground</a> · <a href="docs/assets/alien-db-mobile-showcase.gif">Mobile GIF</a>)<br>
      • An embedded-to-distributed AlienQL database scaling from mobile apps to Raft clusters.<br>
      • <strong>14,323 TPS</strong> durable TPCB (1.6x-1.7x Postgres), <strong>32.6 KiB</strong> lite Wasm (10.08x smaller than sql.js), <strong>1.62x</strong> LMDB 10M mmap load, <strong>434</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#7-data-warehouse-aliendw"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-warehouse-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-warehouse-icon.svg"><img src="docs/assets/alien-warehouse-icon.svg" alt="7. Data Warehouse (AlienDW)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#7-data-warehouse-aliendw">7. Data Warehouse (AlienDW)</a></strong> (<a href="docs/ALIEN-DW-GUIDE.md">Guide</a> · <a href="https://alienlang.github.io/alien/playground/">Live Playground</a>)<br>
      • A columnar lakehouse and GPU OLAP engine with zero-C Parquet and edge Wasm.<br>
      • <strong>53/53 #1</strong> across Core, TPC-H, ClickBench &amp; Parquet: 22-query TPC-H in <strong>331.1 ms</strong> vs DuckDB 2.0.1 815.7 ms (<strong>2.46x</strong>), ClickBench 1M in <strong>4.66 ms</strong> (<strong>11.6x</strong> DuckDB), <strong>10B-row</strong> 8xA100 GPU in 1.98 s, <strong>150</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#8-operating-system-alienos"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-os-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-os-icon.svg"><img src="docs/assets/alien-os-icon.svg" alt="8. Operating System (AlienOS)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#8-operating-system-alienos">8. Operating System (AlienOS)</a></strong> (<a href="docs/ALIEN-OS-DESKTOP-GUIDE.md">Desktop Guide</a> · <a href="docs/ALIEN-OS-WIRELESS-GUIDE.md">Wireless Guide</a> · <a href="docs/ALIEN-OS-API.md">API</a> · <a href="docs/ALIEN-OS-FORMAL.md">Formal</a> · <a href="https://alienlang.github.io/alien/desktop/">Live Desktop Demo</a> · <a href="https://alienlang.github.io/alien/os/">Live Microkernel</a> · <a href="docs/assets/alien-os-desktop-showcase.gif">Desktop GIF</a> · <a href="docs/assets/alien-os-wireless-showcase.gif">Wireless GIF</a> · <a href="docs/assets/alien-os-bpk-showcase.gif">Boot/Pkg GIF</a>)<br>
      • An early-stage capability OS spanning microkernels, mobile, and desktop, aiming to be the fastest, most secure OS.<br>
      • <strong>1,000</strong> KVM domains in 23.7 ms (6.18x Linux), <strong>10.1x</strong> faster IPC than Linux, <strong>1.21x</strong> C11 NVMe HAL leaf, <strong>3,235</strong> public Lean proofs.
    </td>
  </tr>
  <tr>
    <td align="center" valign="middle" width="64">
      <a href="#9-browser-alienbrowser"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-browser-icon-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-browser-icon.svg"><img src="docs/assets/alien-browser-icon.svg" alt="9. Browser (AlienBrowser)" width="48" height="48"></picture></a>
    </td>
    <td valign="middle">
      <strong><a href="#9-browser-alienbrowser">9. Browser (AlienBrowser)</a></strong> (<a href="docs/ALIEN-BROWSER-GUIDE.md">Guide</a> · <a href="https://alienlang.github.io/alien/browser/">Live Wasm Demo</a> · <a href="docs/assets/alien-browser-showcase.gif">Live GIF</a>)<br>
      • An early-stage capability-isolated browser aiming to be the fastest, most secure browser.<br>
      • <strong>98 us</strong> 720p render (2.27x C11, 16.6x V8), <strong>72/72</strong> cold &amp; <strong>72/72</strong> warm wins vs Apple WebKit on M4 Pro (<strong>0.37-0.93 ms</strong> 720p on Galaxy S23), <strong>308.7 KiB</strong> cold Wasm32 (73.7% smaller than Full), <strong>850</strong> public Lean proofs.
    </td>
  </tr>
</table>
<!-- README-ICON-TABLE:END -->


---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-lang-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-lang-banner-light.svg">
    <img src="docs/assets/alien-lang-banner-light.svg" alt="Alien Language: Pure, Native, Self-Hosted and Verifiable" width="440">
  </picture>
</p>

## 1. Language

Alien is a pure, zero-libc native language compiling S-expression ASTs through **AIR** to **[10 targets](docs/MULTI-TARGET.md#1-supported-targets--default-static-invariant)** (x86-64, AArch64, `wasm32`).
Green actors, gradual-to-strict types, machine-checked proofs, and 9-language rendering come built in.

- **Fast Compilation & Native Speed:**
  - Compiles **#1 overall** (**63.0 ms** `-O1` cold: **1.07x** faster than Go `67.4 ms`, **2.8x** faster than C `-O0`, **13.7x** faster than C `-O2`, **40.5x** faster than Rust `-O`; **175.9 ms** `-O2`: **4.9x** faster than C `-O2` / **14.5x** faster than Rust `-O`)
  - Sweeps **4/4 #1** on [Mini-Alien](docs/benchmarks.md#3-runtime-comparison) steady-state workloads across C `-O2` (**1.42x-2.33x**), Rust `-O` (**2.20x-5.41x**), Go (**1.24x-2.88x**: `parse-audit` `238.0` vs `294.9 ms`, `eval-symbolic` **2.48x**, `parallel-batch` **2.88x**), Node, Erlang, and Python
  - Leads `live-codegen` dynamic JIT execution (**1.13x** Node, **3.49x** Python, **6.72x** Erlang, **15.9x** C `-O2`, **75.8x** Rust `-O`, **159.5x** Go)
  - **1.23x faster overall geomean** than hand-devirtualized C++ (`clang++ 23.1 -O3`) and **1.48x** faster than Rust (`rustc 1.99 -O`) across all 11 [Are We Fast Yet](bench/awfy/README.md) benchmarks (**1.87x** Go, **2.65x** V8, **2.93x** Bun) with full bounds, overflow, and stack safety
  - Leads AWFY on `Storage` (**5.21x** C++ / **9.89x** Rust), `Queens` (**1.20x** C++), `Towers` (**1.19x** C++ / **2.40x** Rust), `Sieve` (**1.14x** C++), `Permute` (**1.13x** C++), `List` (**1.07x** C++), and `DeltaBlue` (**1.02x** C++ / **1.35x** Rust); *Active WIP (optimization in progress):* `Richards` vs C++/Go (beats Rust **1.11x**), `NBody` vs Rust (beats C++ **1.20x**), and `Bounce` vs C++ (`0.96x`, beats Rust **1.04x**)
- **Zero Syntax Overhead & Lowest Token Cost:**
  - **1.5x–1.8x fewer LLM tokens** (**12.2k** vs 18.3k–22.5k) than Go, Rust, and C
  - **2.0x–2.5x fewer LOC** than Go, Rust, and C
- **Lock-Free Parallelism & Green Actors (`--acr` · [ACR](docs/ACR.md) · [Concurrency](bench/acr/conc_bench/README.md) · [Protocols](bench/acr/proto_bench/README.md)):**
  - **494.6k req/s** HTTP/1.1 keep-alive in a shared 16-CPU benchmark (**1.18x** C `epoll`, **1.36x** Rust `std`)
  - **0.69 KiB/actor** at 50k concurrent actors (**4.08x** less peak RAM than Go)
  - **40.70 ms** 50k-actor fan-out (**2.65x** faster than Go)
- **Compact Standalone Native Binaries:**
  - Emits **324.5-336.9 KB** static zero-libc ELF64 executables with no VM or runtime dependencies ([binary footprint](docs/benchmarks.md#72-code--compiled-binary-footprint)).
  - **17.4x** smaller than Go (`5.65 MB`)
  - **33.2x** smaller than Rust (`10.78 MB`), second only to dynamic C (`65.7 KB`)
- **Machine-Checked Safety & Self-Hosting:**
  - **0** static hazards (vs **146** Rust, **968** C11) via `--verify-native` and automatic proofs ([bugs caught](docs/verification-and-security.md#empirical-proof-real-bugs-caught-by-verification)).
  - **242-module** compiler (**222** core + **20** ACR) targeting **[10 platforms](docs/MULTI-TARGET.md#1-supported-targets--default-static-invariant)** at a [Stage-2 == Stage-3 fixed point](docs/language-intro.md#quickstart) (compiles itself twice into byte-identical binaries).
- **Fast, Zero-Dependency Standard Library ([`lib/`](lib/README.md), 2,149 modules across 176 benchmark suites):**
  - **Cryptography ([Guide](docs/CRYPTOGRAPHY.md) · [Benchmarks](bench/crypto/README.md)):**
    - **1.06x-3.51x** faster than OpenSSL `3.5.9` across 15 of 16 PQC, ECC, AEAD, and hash benchmarks (**22.6x** faster `AES-256-GCM-SIV` at `7,743` vs `342 MB/s`) and **1.18x-4.59x** faster than Go `1.27.3` across 14 of 15, covering FIPS 203/204/205 (ML-KEM, ML-DSA, SLH-DSA) and TLS 1.3
    - **1,339** public (**1,667** total) machine-checked Lean 4 proofs (`make verify-crypto`), non-moving `SecretSlot` slabs, and constant-time IR/MIR/machine-code checking via `alien-ir-verify --ct-check-all` ([example](examples/crypto_ct_verified.aln))
    - *Still hardening; not yet externally audited or FIPS 140-3 validated ([Audit Scope](docs/CRYPTO-AUDIT-SCOPE.md)).*
  - **Media & Image Codecs ([Guide](docs/MEDIA-GUIDE.md) · [Live Media Studio](https://alienlang.github.io/alien/media/)):**
    - Pure PNG, WebP (VP8/VP8L/ANIM), Baseline/Progressive JPEG, GIF, BMP, EXIF D4 auto-orient, and NV21 3D LUT camera grading with zero external C codec libraries
    - Beats `libjpeg-turbo 3.1` AVX2 (**1.05x-1.32x**), `libpng 1.6` (**1.22x-2.39x**), `libwebp 1.6` lossless (**1.06x-1.84x**), and `Wuffs` (**1.12x-1.40x**; *Active WIP* on 3 rows including VP8 lossy decode `1.17x` vs `libwebp`) in a **205.0 KiB** gzipped zero-import Wasm32 decoder
    - **82** public (**169** total) machine-checked Lean 4 geometry and predictor proofs (`make verify-media`)
  - **Real-Time Audio DSP ([Guide](docs/AUDIO-DSP.md) · [Live DSP Studio](https://alienlang.github.io/alien/audio/)):**
    - Zero-allocation, zero-GC DSP graph compiler emitting freestanding x86-64 AVX2/FMA, AArch64 NEON, and zero-import Wasm32 SIMD128 modules (64-voice synths, FX, MIDI 2.0, RNNoise, voice AEC3, and RFC 6716 Opus)
    - Beats bare C++ `-O3` (**1.03x-2.17x** across core DSP graphs), `xiph/rnnoise` (**1.05x-3.75x** across x86-64, Apple M4 Pro, Android, and Wasm32), and `libopus 1.5.2` AVX2 (**1.26x-6.29x**) with 0-ULP bit-exact parity
    - **248** machine-checked Lean 4 slab, bounds, and callback work-ceiling proofs (`make verify-audio-rt`)
  - **Core Codecs, Compression, Text & Search ([`bench/xlang/`](bench/xlang/README.md) · [`bench/search/`](bench/search/README.md)):**
    - **1.07x-3.22x** faster than C `-O3`, Go, and Node across JSON, Regex, CSV, Base64, URL, SHA-256, HMAC, and DEFLATE, plus **1.15x-5.71x** faster than C `libicu` across all 6 Unicode 16.0 operations
    - Beats C `-O3` and Go across YAML/TOML/XML/Markdown (**1.03x-1.37x** C, [`bench/textfmt/`](bench/textfmt/README.md)), Protobuf/MsgPack/CBOR ([`bench/wire/`](bench/wire/README.md)), and Bzip2/XZ (**1.14x-2.04x** system CLIs on matched-work `xz` dec/enc; `bzip2` enc **1.20x** CLI using a single Huffman table with `+43%` larger output; *Active WIP* on `bzip2` dec vs CLI, beating Go/Python, [`bench/bzip2_xz/`](bench/bzip2_xz/README.md))
    - Hybrid BM25 + HNSW vector search beats C `-O3` (**1.55x-2.15x**), Rust `-O3` (**1.65x-2.35x**), Go (**1.24x-3.63x**), and SQLite3 FTS5 (**151x** query QPS) on both build and query
  - **Scientific Computing, Physics, Solvers & Graphics ([`lib/`](lib/README.md) · [`bench/`](bench/)):**
    - Over 100 pure numerical, simulation, and optimization packages covering linear algebra, FFT, sparse direct, wavelets, ODE/PDE/FEM/BVP, autodiff, global/NLP/SDP/MILP solvers, 2D/3D physics, robotics, bioinformatics, raytracing, geometry, Datalog, and CDCL SAT
    - Beats C `-O3 -march=native`, Rust `-O`, and Go across Datalog (**2.5x-10.5x** C/Rust), 3D physics (**2.0x-2.5x** C), exact/HNSW ANN (**1.01x-1.44x** C/Rust), spatial R-tree/booleans (**1.09x-1.96x** C), and BVH path tracing (**1.01x-1.28x** C/Rust)
    - Certified CDCL SAT beats Rust `-O3` (**1.10x**) and Go (**1.34x**) at `1.3 MiB` RSS (*Active WIP* at `1.02x` vs C `-O3`)
  - **Networking, Consensus & Data Structures ([`bench/netarch/`](bench/netarch/README.md) · [`bench/h2_ws/`](bench/h2_ws/README.md) · [`bench/raft/`](bench/raft/README.md)):**
    - Pure DNS, ASN.1, HTTP/1.1, HTTP/2 + HPACK, WebSocket, QUIC, TLS 1.3, Raft replicated logs, persistent UTF-8 ropes, and RGA CRDTs
    - Beats suite C `-O3` and Rust on DNS (**1.15x** C / **3.07x** Go), HTTP/1.1 (**1.22x** C / **9.80x** Go), HTTP/2 frames (**1.42x** C / **1.41x** Rust), WebSocket (**1.30x** C / **1.45x** Rust), and persistent ropes (**1.76x** C), with Raft `commit100k` **1.39x** faster than Rust (*Active WIP* vs C/Go)
    - **1,722** public (**1,888** total) machine-checked Lean 4 ACR and protocol proofs (`make verify-acr`)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/lang-compile-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/lang-compile-light.svg"><img src="docs/assets/bench/lang-compile-light.svg" alt="Compile Time (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/lang-parse-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/lang-parse-light.svg"><img src="docs/assets/bench/lang-parse-light.svg" alt="Runtime: parse-audit (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/conc-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/conc-2-light.svg"><img src="docs/assets/bench/conc-2-light.svg" alt="Concurrency: HTTP/1.1 Keep-Alive (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/crypto-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/crypto-1-light.svg"><img src="docs/assets/bench/crypto-1-light.svg" alt="Crypto: Post-Quantum ML-KEM-768 and ML-DSA-65 vs OpenSSL and Go (ops/s)" width="390"></picture>
</p>

> **Macros:** Compile times are measured post-expansion (cached by content hash), so benchmarks never reward hand-unrolled code; no Mini-Alien baseline defines custom macros.

<details>
<summary>Full 7-language headline breakdown</summary>

<!-- BENCH:HEADLINE_TABLE:START -->
- **Cold Compile:** **Alien -O1 / -O2 63.0 / 175.9 ms**
  - C -O0 / -O2: 178.8 / 862.8 ms · Rust -O0 / -O: 594.4 / 2,556.5 ms · Go (go1.27.3): 67.4 ms · Erlang (BEAM OTP 26): 967.2 ms
- **Runtime: parse-audit (4.36M nodes):** **Alien -O1 / -O2 485.7 / 238.0 ms**
  - C: 810.0 / 337.9 ms · Rust: 2,779.1 / 675.7 ms · Go: 294.9 ms · Node.js (v24): 547.4 ms · Erlang: 1,857.5 ms · Python (CPython 3.14): 4,019.2 ms
- **Runtime: eval-symbolic (50k TCO + HAMT):** **Alien -O1 / -O2 11.5 / 10.7 ms**
  - C: 28.7 / 16.8 ms · Rust: 84.3 / 23.5 ms · Go: 26.4 ms · Node.js: 95.8 ms · Erlang: 173.8 ms · Python: 376.6 ms
- **Runtime: parallel-batch (72 files, 6.13M nodes):** **Alien -O1 / -O2 39.8 / 31.6 ms**
  - C: 233.7 / 73.7 ms · Rust: 591.3 / 170.9 ms · Go: 91.0 ms · Node.js: 254.3 ms · Erlang: 485.9 ms · Python: 1,201.0 ms
- **Runtime: live-codegen (20 fns x 50k)<sup>1</sup>:** **Alien 44.7 ms** *(1-shot 57.8 ms)*
  - C: 707.6 / 709.9 ms · Rust: 3,359.2 / 3,390.4 ms · Go: 7,131.9 ms · Node.js: 50.6 ms · Erlang: 300.3 ms · Python: 156.1 ms
- **Lean 4 Verify (7 thms / hyps / hazards):** **Alien 103 LOC / 1 / 0**
  - C: 524 LOC / 53 / 968 · Rust: manual / 146 · Go: no verifier / 342 · Node.js: no verifier / 526 · Erlang: no verifier / 2 · Python: no verifier / 106
- **Code Tokens / LOC / Binary:** **Alien 12.2k tok / 1,191 LOC / 325–337 KB static ELF64** *(compact native vs Go/Rust; 2nd only to C+libc)*
  - C: 22.5k tok / 2,558 LOC / 66 KB (dynamic libc) · Rust: 22.1k tok / 2,327 LOC / 10.78 MB · Go: 18.3k tok / 2,969 LOC / 5.65 MB · Node.js: 17.5k tok / 1,754 LOC · Erlang: 15.5k tok / 1,498 LOC / 38 KB (.beam + BEAM VM) · Python: 12.3k tok / 1,356 LOC
<!-- BENCH:HEADLINE_TABLE:END -->

<sup>1</sup> *`live-codegen` measures dynamic-codegen latency rather than AOT compiler throughput: Alien uses its W^X JIT, Erlang `compile:forms`, Node `new Function`, Python `exec`, and C/Rust/Go fork external compilers.*

</details>

**Start here:** **[Language Intro & Walkthroughs](docs/language-intro.md)** (full examples, execution/checking continuum, compiler architecture, and Quickstart).

**Alien** (verified with `build/alien --verify-native --caps none`):

```lisp
(data (Option a)
  (None)
  (Some (val a)))

;; Extracts a positive payload, falling back to a non-negative default.
(def unwrap-positive ((opt (Option i64)) (fallback i64 (>= fallback 0))) -> (i64 (>= result 0))
  (match opt
    (None fallback)
    ((Some v) :when (> v 0) v)
    ((Some _) fallback)))

;; Debits an account without ever going negative or exceeding the starting balance.
(def debit-safe ((balance i64 (>= balance 0)) (spend i64 (>= spend 0)))
    -> (i64 (and (>= result 0) (<= result balance)))
  (if (> spend balance) 0 (- balance spend)))
```

**Rendered TypeScript** (live output of `build/alien-render --lang ts`):

```ts
// [Alien pure view (ts) | 2 fns, 1 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.

export type Option<A> = { tag: "None" } | { tag: "Some"; val: A };
export function None<A>(): Option<A> { return { tag: "None" }; }
export function Some<A>(val: A): Option<A> { return { tag: "Some", val }; }

/** Extracts a positive payload, falling back to a non-negative default. */
/** @requires (fallback >= 0n) @ensures (result >= 0n) */
export function unwrapPositive(opt: Option<bigint>, fallback: bigint): bigint {
  const __xar_m = opt;
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "None")) {
    return fallback;
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "Some")) {
    const v = __xar_m.val;
    if ((v > 0n)) {
      return v;
    }
  }
  if ((__xar_m !== null && typeof __xar_m === "object" && __xar_m.tag === "Some")) {
    return fallback;
  }
  return null;
}

/** Debits an account without ever going negative or exceeding the starting balance. */
/** @requires (balance >= 0n) @requires (spend >= 0n) @ensures ((result >= 0n) && (result <= balance)) */
export function debitSafe(balance: bigint, spend: bigint): bigint {
  if ((spend > balance)) {
    return 0n;
  } else {
    return (balance - spend);
  }
}
```

**Deep links:** [Language Intro](docs/language-intro.md) · [Language Guide](docs/language-guide.md) · [Why Alien Is Fast](docs/WHY-ALIEN-IS-FAST.md) · [10 Targets & FFI](docs/MULTI-TARGET.md#1-supported-targets--default-static-invariant) · [Concurrency & ACR](docs/concurrency-guide.md) ·
[Cryptography & Benchmarks](docs/CRYPTOGRAPHY.md) · [Why Verification & Caught Bugs](docs/verification-and-security.md#empirical-proof-real-bugs-caught-by-verification) · [All Benchmarks](docs/benchmarks.md) · [Compiler Internals](docs/internals.md)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-ml-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-ml-banner-light.svg">
    <img src="docs/assets/alien-ml-banner-light.svg" alt="Alien-ML: Pure Autodiff, Direct PTX GPU and LLM Serving" width="440">
  </picture>
</p>

## 2. Machine Learning (Alien-ML)

**Alien-ML (`lib/ml/`, 318 modules; `ext/ml/`)** unifies pure models, higher-order autodiff, direct PTX 7.x GPU kernels (zero LLVM/CUDA SDK), Metal/Vulkan compute, distributed training, and LLM serving with zero core bloat.

- **Single-GPU LLM & frontier FP4 inference (A100-80GB, full numerical parity):**
  - **1.03x-4.18x** faster Llama-3 1B/3B/8B than PyTorch `gpt-fast` across BF16, FP32, W8A16, and W4A16
  - **1.69x** faster real-weight `Gemma-4-31B` NVFP4 than PyTorch `CUDAGraph` at **1.95x** less VRAM ([results](bench/ml/results_msl_gemma4_31b_nvfp4_oss.json))
  - **2.06x** faster real-weight `GPT-OSS-120B` MXFP4 (`155.9 tok/s` `B=1`) than PyTorch + Triton ([results](bench/ml/results_msl_gpt_oss_120b_mxfp4_oss.json))
- **Multi-GPU LLM serving, training & RL (4x/8xA100, 2xH100 NV18 & 4xB300):**
  - **2xH100 NV18 (`sm_90a`, vs PyTorch `2.11` · [results](bench/ml/results_msl_2xh100_sm90a_oss.json)):**
    - **1.15x-1.29x** faster 70B TP2 decode (**1,682 tok/s** FP8 `B=32`)
    - **1.04x-1.22x** faster 8B FSDP2 training
    - **665 TFLOP/s** BF16 FlashAttention-3 (**1.06x-1.07x** PyTorch SDPA at `S=16384`; PyTorch leads `S=2048` at `0.96x-0.97x`)
    - **751 TFLOP/s** FP8 FlashAttention-3 (**1.19x-1.26x** PyTorch SDPA at `S=16384`)
  - **4xB300 Blackwell (`sm_103` + Grace, vs PyTorch `2.9` Inductor + cuDNN `9.12` · [results](bench/ml/results_msl_4xgb300_blackwell_oss.json)):**
    - **1.36x** raw geomean (`1.3576x`; **1.30x** / `1.2962x` vs fast `21.7-24.3 us` NCCL) over **38** scored cells (**34/38** median wins, **29/38** separated wins, **7/38** parity `0.994x-1.041x`, **2/38** separated PyTorch leads: `BF16` `4096^3` `0.991x` / `0.73 us`, `FP8` `4096^3` `0.967x` / `1.42 us`).
    - **0** step-time/throughput Active WIP across all scored serving (`15/15`), collective (`4/4`), and default training (`4/4`) cells.
    - Active WIP remains on microkernel tuning (`2` separated `4096^3` leads, `2` overlapping median deficits `0.994x-0.999x`, unscored FP8 attention, chunk-weighted CP4 FA4 bwd estimates) and default-retain CP4 VRAM (`+10.2/+14.7/+17.7 GiB` vs PyTorch).
    - **1.95x-2.01x** faster TP4 70B `BF16` decode (**3,139 tok/s** `B=32`) and **1.37x** faster TP4 405B `BF16` decode.
    - **1.87x-2.33x** faster NVLink-5 `16-512 KiB` `multimem` all-reduce (**15.1-18.8 us** vs `35.2-36.6 us` NCCL `2.27.7` in this snapshot; **1.29x-1.44x** vs fast `21.7-24.3 us` NCCL runs on the same stack, **4/4** separated wins).
    - Overlapping parity for native 2-CTA `cta_group::2` `BF16` FlashAttention-4 across `S=2048/8192/32768` (`1,071` vs `1,073 TF` `0.999x`, **1,547** vs `1,520 TF` `1.017x`, **1,642** vs `1,619 TF` `1.014x`).
    - **4/4** separated 8B training wins (zero-stall SS-dK FA4 bwd + post-alloc retention w/ cross-rank consensus + overlapped async AR; CP4 SVG `±3%` tie band shows `2W / 1T / 0L` while 3-trial intervals separate `4/4`):
      - **1.83x** DP4 (**149.9** vs `274.9 ms`, **54,650 tok/s**, `119.5` vs `175.4 GiB`, `-55.9 GiB` VRAM).
      - **1.28x** `32K` ring-CP4 (**290.2** vs `372.6 ms`, **112,901 tok/s**, `80.1` vs `69.9 GiB`).
      - **1.11x** `64K` ring-CP4 (**710.1** vs `791.5 ms`, **92,292 tok/s**, `103.5` vs `88.8 GiB`).
      - **1.022x** `128K` ring-CP4 (**1,066.4** vs `1,090.2 ms`, **122,908 tok/s**, `84.3` vs `66.6 GiB`).
      - Explicit `ALIEN_ML_CP_AC=1` selective checkpointing (single-trial verification vs 3-trial PyTorch median) cuts VRAM below PyTorch (`111.0/63.0/69.4/50.1 GiB`) at `1.65x` DP4, `1.16x` `32K`, `1.03x` `64K`, and `0.967x` `128K`.
    - **1.68x-2.79x** faster 70B and **1.27x-2.12x** faster 405B single-GPU NVFP4 serving (`405B` resident on one GPU).
    - **6/6** separated NVFP4/MXFP4 GEMM & GEMV wins up to **7,835 TFLOP/s** NVFP4 and **7,573 TFLOP/s** MXFP4 ([full scorecard](docs/benchmarks.md#55-multi-gpu-70b-live-serving-rl-speculative-decoding-sparse-moe-ep4ep8--multimodal-scorecards)).
  - **4xA100 live HTTP/SSE serving vs vLLM & SGLang ([70B AWQ](bench/ml/results_msl_4gpu_live_serving_oss.json) · [235B MoE](bench/ml/results_msl_4gpu_235b_live_serving_oss.json)):**
    - **4.52x-6.03x** faster 70B cold start (**20.6 s**, `49.3 GiB/GPU` vs `70.3-71.4 GiB`)
    - **3.95x-4.62x** faster 235B MoE cold start (**41.2 s**, `38.1 GiB/GPU` vs `71.0-71.3 GiB`)
    - **1.14x-1.52x** higher live HTTP/SSE throughput across `C=1/8/32` (up to **353.9 tok/s** on 235B and **278.5 tok/s** on 70B)
    - **1.44x-2.97x** faster `C=32` time-to-first-token p50 (**2,848 ms** 235B; **2,752 ms** 70B)
    - **1.24x-1.45x** lower `C=32` end-to-end request latency
    - **11.0x-25.5x** lower `C=32` worst-request max stall (**36.5x-63.4x** lower p99.9 vs SGLang; SGLang leads raw `C=32` ITL p99 at `75.4/77.8 ms` vs `109.9/107.7 ms` due to chunked-prefill trade-offs)
  - **4x/8xA100 training, serving & RL (vs PyTorch + NCCL):**
    - **1.54x** faster 8xA100 TP8 `BF16` Llama-3 70B (**557.8 tok/s** `B=32`; [results](bench/ml/results_8gpu_70b_oss.json))
    - **1.54x** faster 4xA100 70B lossless speculative decoding (**113.9 tok/s**; [results](bench/ml/results_msl_4gpu_70b_spec_oss.json))
    - **1.42x** faster 8xA100 FSDP8 pre-training ([results](bench/ml/results_8gpu_train_oss.json))
    - **1.27x** faster 500-step real-corpus `BF16` training (**3.17x** faster from cold start: **6.90 s** vs PyTorch `21.88 s`; [results](bench/ml/results_msl_real_weights_convergence_oss.json))
    - **2.40x** faster 8xA100 16K-128K Ring Attention context-parallel training ([results](bench/ml/results_msl_8gpu_cp_ring_oss.json))
    - **1.65x-1.67x** faster 8xA100 EP=8 Sparse MoE training ([results](bench/ml/results_msl_8gpu_ep8_moe_train_oss.json))
    - **1.59x** faster 4xA100 70B GRPO RL (**1.43x-1.47x** DPO) at **1.45x** less peak VRAM ([results](bench/ml/results_msl_4gpu_70b_grpo_oss.json))
    - **1.52x** faster 4xA100 70B Long-CoT Reasoning RL at **2.79x** less VRAM ([results](bench/ml/results_msl_4gpu_70b_reasoning_rl_oss.json))
- **End-to-end RecSys, tabular/GBDT & multimodal ([full 88-chart scorecard](docs/benchmarks.md#54-nvidia-a100-40gb-recsys--16-bit-sequence-op-benchmarks)):**
  - **145.4 us** 6-kernel RecSys pipeline (**605k req/s**, **1.73x-1.98x** serve / **2.72x-4.23x** train vs PyTorch; [results](bench/ml/results_a100_recsys_fullstack.json))
  - **218.0 us** 9-module HSTU+SwiGLU+AdamW pipeline (**1.82x-2.13x** serve / **1.35x-1.43x** train; [results](bench/ml/results_a100_recsys_fullstack_v2.json))
  - **8.69x-12.59x** faster sparse-Adagrad DLRM training vs PyTorch ([results](bench/ml/results_a100_recsys.json))
  - **1.10x-2.78x** faster fused DLRM, Jagged HSTU, and Sparse MoE vs best-of-6 PyTorch `torch.compile+CUDAGraph`
  - **3.05x-218.22x** faster GPU GBDT training than CatBoost/LightGBM/XGBoost (`48.2 ms/tree` at 5M rows; [oblivious](bench/ml/results_a100_gbdt_oblivious.json) · [leaf-wise](bench/ml/results_a100_gbdt_hist_leafwise.json) · [multi-task](bench/ml/results_a100_gbdt_multitask.json))
  - **11.60x-73.60x** faster 100-tree GPU GBDT inference than XGBoost/LightGBM/CatBoost
  - **11.8x-22.2x** faster Whisper Large v3 than PyTorch ([multimodal results](bench/ml/results_a100_multimodal_oss.json))
  - **1.13x-1.82x** faster Qwen3-VL ViT than PyTorch
  - **1.07x-1.29x** faster Flux.1-Schnell than PyTorch
  - Sub-millisecond graph planning with zero `torch.compile` warmup overhead ([graph & kernel benchmarks](docs/benchmarks.md#55-multi-gpu-70b-live-serving-rl-speculative-decoding-sparse-moe-ep4ep8--multimodal-scorecards))
- **CPU LLM serving & training:**
  - **1.07x-2.70x** faster single-stream Llama-3 serving than PyTorch (**70.0 tok/s** `Q4_G32`)
  - **1.08x-4.27x** faster GGUF inference than `llama.cpp` at roughly half the RAM
  - **3.01x** faster MiniGPT training on CPU than PyTorch
  - **2.79x** faster GPT-2 decode on CPU than PyTorch
- **Pure models to PTX, Metal & Vulkan + machine-checked safety:**
  - Pure `nn`, higher-order `autograd`, `.safetensors`, LoRA/QLoRA, DDP/FSDP/TP, Metal/Vulkan, and **1,380** direct zero-spill PTX kernels
  - **600** machine-checked Lean 4 GPU/ML proofs (**209** extracted + **391** hand-modeled, zero unproven gaps; [Verification](docs/ML-GUIDE.md#full-stack-verifiability-and-turnkey-proof-certificates))

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/ml-a100-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/ml-a100-1-light.svg"><img src="docs/assets/bench/ml-a100-1-light.svg" alt="Alien-ML A100-80GB: Decode B=1 (ms/tok)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/ml-a100-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/ml-a100-2-light.svg"><img src="docs/assets/bench/ml-a100-2-light.svg" alt="Alien-ML A100-80GB: Prefill S=512 (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/ml-a100-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/ml-a100-3-light.svg"><img src="docs/assets/bench/ml-a100-3-light.svg" alt="Alien-ML A100-80GB: Batched Decode B=8 (ms/step)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/ml-a100-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/ml-a100-4-light.svg"><img src="docs/assets/bench/ml-a100-4-light.svg" alt="Alien-ML 4xA100: Multi-GPU TP and FSDP Training (ms)" width="390"></picture>
</p>

**Start here:** **[Alien-ML User Guide](docs/ML-GUIDE.md)** · **[Alien-ML RecSys Guide](docs/RECSYS.md)**

**Alien** (pure `--caps none` model block & reverse-mode AD from [`examples/ml/guide/guide_02_autograd.aln`](examples/ml/guide/guide_02_autograd.aln)):

```lisp
(import ml.ops :as F)
(import ml.nn :as nn)
(import ml.autograd :as ag)

;; Pure forward pass: RMSNorm -> SwiGLU -> residual -> MSE loss (immutable PyTrees).
(def block-loss (params x target)
  (let* ((mlp (get params "mlp"))
         (h (nn/rmsnorm-fwd (get params "norm") 1e-5 x))
         (out (F/t-add x (nn/swiglu-fwd (get mlp "w_gate") (get mlp "w_up") (get mlp "w_down") h)))
         (diff (F/t-sub out target)))
    (F/t-mean (F/t-mul diff diff) nil nil)))

;; Pure reverse-mode autodiff over nested PyTrees (zero .grad mutation).
(def loss-and-grads (params x target)
  (ag/value-and-grad (lambda (p) (block-loss p x target)) params))
```

**Rendered Python** (live output of `build/alien-render --lang py`):

```python
# [Alien pure view (python) | 2 fns, 0 structs | 0 effectful]

import ml.ops as f

import ml.nn as nn

import ml.autograd as ag

# Pure forward pass: RMSNorm -> SwiGLU -> residual -> MSE loss (immutable PyTrees).
def block_loss(params, x, target):
    mlp = params.get("mlp")
    h = nn.rmsnorm_fwd(params.get("norm"), 1.0e-5, x)
    out = f.t_add(x, nn.swiglu_fwd(mlp.get("w_gate"), mlp.get("w_up"), mlp.get("w_down"), h))
    diff = f.t_sub(out, target)
    return f.t_mean(f.t_mul(diff, diff), None, None)

# Pure reverse-mode autodiff over nested PyTrees (zero .grad mutation).
def loss_and_grads(params, x, target):
    return ag.value_and_grad((lambda p: block_loss(p, x, target)), params)
```

**Deep links:** [60-Second Quickstart](docs/ML-GUIDE.md#60-second-quickstart) · [PyTorch Developers](docs/ML-GUIDE.md#track-1-for-pytorch-developers) · [GPU Kernel Hackers](docs/ML-GUIDE.md#track-2-for-gpu-kernel-hackers) ·
[Distributed Training](docs/ML-GUIDE.md#track-3-for-distributed-systems-engineers) · [Verification & Caught Bugs](docs/ML-GUIDE.md#full-stack-verifiability-and-turnkey-proof-certificates) ·
[Quantized Inference](docs/ML-GUIDE.md#measured-cpu-benchmarks-amd-epyc-genoa-avx-512f) · [RecSys Guide](docs/RECSYS.md) · [CPU ANN](docs/ML-ANN.md)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-touch-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-touch-banner-light.svg">
    <img src="docs/assets/alien-touch-banner-light.svg" alt="AlienTouch: Native iOS UIKit, Android Views and Web/PWA" width="440">
  </picture>
</p>

## 3. Mobile (AlienTouch)

**AlienTouch (`lib/touch/`, `ext/touch/`)** is a cross-platform native UI engine compiling one pure, statically checked Alien app to native iOS UIKit, Android Views, and Web/PWA with sub-millisecond 120 Hz frames and instant stateful hot reload.

- **iOS 26 (`AlienPic` 10K-photo app on iPhone 17 Pro, vs Apple SwiftUI):**
  - **119.5 ms** zero-VM AOT cold start (**1.49x** faster than SwiftUI `178.1 ms`)
  - **19.4 MiB** peak RAM (**60.6%** less than SwiftUI `49.2 MiB`)
  - **0.024 ms** gesture p50 (`24.3 us`, `0.24 ms` max, **343x** under the **8.33 ms** 120 Hz budget) with **0.00%** jank (vs `0.83%` SwiftUI)
  - **0.21 ms** 10K scroll frame time (**40x** under the **8.33 ms** 120 Hz budget, `2.72 ms` max, **0.00%** jank)
  - **5.58 ms** live stateful edits (**266x** faster than `1.48 s` warm SwiftUI rebuild + install + launch, preserving zoom and likes)
- **Android 15 (`AlienPic` 10K-photo app on SDK 35, vs Android SDK):**
  - **203 ms** cold start (**3.64x** faster than native Android `738 ms`)
  - **56.1 MiB** peak RAM (**37.9%** less than native Android `90.3 MiB`)
  - **0.28 ms** gesture p50 (**30x** under the **8.33 ms** 120 Hz budget)
  - **0.45 ms** 10K scroll frame time (**18.5x** under the **8.33 ms** 120 Hz budget)
  - **1.3 ms** live stateful edits (**4,613x** faster than Android SDK at `5.91 s`, preserving zoom and likes)
  - **89.8 KB** zero-VM ARM64 native core (`171.3 KB` with all `AlienPic` AOT code)
- **Scale, tooling & formal safety:**
  - **64.80 KiB** (`66,357 B` gz9) cold Web/PWA UI shell (`30.23 KiB` AOT-only core, zero JS framework or bridge)
  - **0.46 ms** incremental edits even at **25,000 LOC** (**186.5x** faster than cold) with automatic state migration
  - One pure `--strict-types --caps none` codebase across iOS UIKit, Android Views, and Web/PWA (`wasm32`)
  - Built-in 120 Hz animations, flexbox/RTL, 10K `LazyList`, gestures, embedded `AlienDB Mobile` search/sync, and live DevTools with deterministic gesture replay
  - Opt-in on-device LLM (`ml_mobile`), vector search (`db_mobile`), and real-time audio DSP (`audio_rt`) with **0 B** core UI bloat
  - Pure zero-dependency Mobile Media codecs & 3D LUT camera pipeline ([Mobile Media Guide](docs/MEDIA-GUIDE.md) · [Live Media Studio](https://alienlang.github.io/alien/media/)) backed by **82** public (**169** total) machine-checked Lean 4 proofs
  - **510** public machine-checked Lean 4 UI proofs (**475** core/host + **35** compiler-extracted, verified via `make verify-touch`) with zero unproven gaps ([Quickstart](docs/TOUCH-QUICKSTART.md) · [Guide](docs/TOUCH.md) · [Direct ARM64 AOT](docs/TOUCH-WAVE3.md))

![AlienPic vs Native iOS & Android: Combined 1:1 Real-Time Capture](docs/assets/touch-iteration-combined.gif)

<p align="center">
  <img src="docs/assets/alien-media-showcase.gif" alt="Alien Mobile Media Studio: live EXIF-6 decode, D4 auto-orient, 3D LUT grading, and multi-format re-encode" width="640"><br>
  <em><strong>Alien Mobile Media:</strong> zero-dependency PNG, WebP, JPEG, GIF, BMP, EXIF auto-orient, and 3D LUT pipeline (<a href="docs/MEDIA-GUIDE.md">Guide</a> · <a href="https://alienlang.github.io/alien/media/">Live Media Studio</a>).</em>
</p>

**Start here:** **[AlienTouch Mobile FAQ](docs/TOUCH-FAQ.md)** · **[AlienTouch Guide & Architecture](docs/TOUCH.md)** · **[Mobile Media Guide](docs/MEDIA-GUIDE.md)** · **[AlienPic Live Demo](https://alienlang.github.io/alien/alienpic/)** · **[Wasm Showcase](https://alienlang.github.io/alien/touch/)** · **[Examples & CLI](examples/touch/README.md)**

**Alien** ([`examples/touch/counter.aln`](examples/touch/counter.aln), verbatim):

```lisp
;;; Run through touch's checked frontend, not the general Alien CLI.
(struct State (count i64))

;; Start the counter at zero on a fresh app instance.
(def init () -> State (make-State 0))

;; Increment only on the counter button's committed tap binding.
(def update ((s State) (ev Event))
  (cons (if (= (ev-handler-id ev) 1)
          (make-State (+ (State-count s) 1))
          s)
        nil))

;; Keep widget identities stable so a tap updates the label without remounting.
(def view ((s State))
  (let ((st (make-style -1 -1 0 536870911 0 536870911 16 16 16 16 16 0 1 -1 3 0 255))
        (button-style (make-style 1536 704 0 536870911 0 536870911 0 0 0 0 0 0 0 -1 0 0 255)))
    (v-vstack 1 st
      (vec (v-text 2 (default-style) (str-cat "Count: " (int->str (State-count s))))
           (v-button 3 button-style "Increment" 1)))))
```

**Rendered Swift** (live output of `build/alien-render --lang swift examples/touch/counter.aln`):

```swift
// Generated by alien-render --lang swift
// [Alien pure view (swift) | 3 fns, 1 structs | 0 effectful]

/// Run through touch's checked frontend, not the general Alien CLI.
struct State {
    let count: Int64
}

/// Start the counter at zero on a fresh app instance.
func `init`() -> State {
    return State(count: 0)
}

/// Increment only on the counter button's committed tap binding.
func update(_ s: State, _ ev: Event) -> Any? {
    return ((evHandlerId(ev) == 1 ? State(count: s.count + 1) : s), nil)
}

/// Keep widget identities stable so a tap updates the label without remounting.
func view(_ s: State) -> Any? {
    let st = makeStyle(-1, -1, 0, 536870911, 0, 536870911, 16, 16, 16, 16, 16, 0, 1, -1, 3, 0, 255)
    let buttonStyle = makeStyle(1536, 704, 0, 536870911, 0, 536870911, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 255)
    return vVstack(
        1,
        st,
        [vText(2, defaultStyle(), "Count: " + String(s.count)), vButton(3, buttonStyle, "Increment", 1)]
    )
}
```

**Rendered Kotlin** (live output of `build/alien-render --lang kotlin examples/touch/counter.aln`):

```kotlin
// Generated by alien-render --lang kotlin
// [Alien pure view (kotlin) | 3 fns, 1 structs | 0 effectful]

// Run through touch's checked frontend, not the general Alien CLI.
data class State(val count: Long)

// Start the counter at zero on a fresh app instance.
fun init(): State {
    return State(0L)
}

// Increment only on the counter button's committed tap binding.
fun update(s: State, ev: Event): Any? {
    return Pair(if (evHandlerId(ev) == 1L) State(s.count + 1L) else s, null)
}

// Keep widget identities stable so a tap updates the label without remounting.
fun view(s: State): Any? {
    val st = makeStyle(
        -1L, -1L, 0L, 536870911L, 0L, 536870911L, 16L, 16L, 16L, 16L, 16L, 0L, 1L,
        -1L, 3L, 0L, 255L
    )
    val buttonStyle = makeStyle(
        1536L, 704L, 0L, 536870911L, 0L, 536870911L, 0L, 0L, 0L, 0L, 0L, 0L, 0L,
        -1L, 0L, 0L, 255L
    )
    return vVstack(
        1L,
        st,
        listOf(
            vText(2L, defaultStyle(), "Count: " + s.count.toString()),
            vButton(3L, buttonStyle, "Increment", 1L)
        )
    )
}
```

**Deep links:** [Architecture & Protocols](docs/TOUCH.md) · [Direct ARM64 AOT](docs/TOUCH-WAVE3.md) · [Examples & `touch_cli.aln`](examples/touch/README.md) · [AlienPic 10K-Photo App](examples/alienpic/README.md) · [Mobile Benchmarks](bench/touch/)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-games-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-games-banner.svg">
    <img src="docs/assets/alien-games-banner.svg" alt="AlienGames: Mobile-First WebAssembly SDK and Live-Code Arcade" width="440">
  </picture>
</p>

## 4. Games (AlienGames)

**AlienGames (`lib/game/`, 39 modules; `ext/game/`)** is a pure, deterministic 2D & 3D game SDK targeting WebAssembly (installable offline PWA), iOS (Metal Z32 HDR + `AVAudioEngine`), and Android (`GLES3` + `AudioTrack`).
It ships with zero external toolchains, off-thread `AudioWorklet` synthesis, zero-server rollback P2P netcode, and sub-2 ms headless reactive live coding.

- **Zero-import Wasm32 performance & footprint ([benchmarks](docs/benchmarks.md#stack-charts-nvidia-a100-gpu-aliendb-alienweb--aliendw), [raw JSON](bench/games/results.json)):**
  - **8.75 ms** Bun JSC (`29.18 us/tick`, **1.29x** faster than JS `11.30 ms`) across 6,512 entities x 300 ticks (`c11`/`rust` Wasm not run by this harness)
  - **8.93 ms** Node V8 (`29.76 us/tick`, **1.29x** faster than JS `11.51 ms`, **1.55x** faster than Node Go Wasm `13.81 ms`) on the same 6,512-entity simulation
  - **10.36 ms** Bun JSC (`34.52 us/tick`, **1.09x** JS `11.29 ms`, ranges overlap `10.34-13.38` vs `10.99-15.68 ms`) on 200-circle pairwise collision (`483x` under 60 Hz budget)
  - **10.61 ms** Node V8 (`35.37 us/tick`, **1.34x** faster than JS `14.18 ms`, **1.71x** faster than Node Go Wasm `18.14 ms`) on the same 200-circle collision kernel (`471x` under 60 Hz budget)
  - **21.9 KiB** gz9 benchmark kernel (**26.58x** smaller than Go Wasm `583.2 KiB`) and **8.5 KiB** gz9 web host
  - **33.7-41.5 KiB** gz9 across all 9 live 2D & 3D arcade titles (**14x-17x** smaller than Go Wasm's `583.2 KiB` benchmark kernel alone)
- **Live coding, 3D graphics, rollback netcode & verification:**
  - **1.57 ms** p50 (`2.92 ms` max, **10.6x** under one **16.67 ms** 60 Hz frame) headless Node live `.aln` compile-to-frame-generation hot-reload via a **29.0 KiB** gz9 zero-import compiler
  - Unified WebGL2 16-bit Z-buffer + dynamic point-light + HDR-bloom renderer (`11.3 KiB` gz9) and off-thread 64-voice `AudioWorklet` synth (`3.7 KiB` gz9)
  - Native `arm64` Apple Metal Z32 HDR iOS `.app` and Android `GLES3`/`AudioTrack` JNI hosts, Gamepad API, offline PWA, and bit-exact cross-ISA rollback P2P netcode
  - **140** public (**148** total) machine-checked Lean 4 proofs over 21 extracted guard kernels (`G-P1..G-P20`; [proofs](bench/verify/game/GameProofs.lean))
  - **20,000-case** reactive fuzzer and **2,000-program** Wasm 1.0 differential oracle

![AlienGames: Live 60 Hz Zero-Import Wasm32 2D & 3D Showcase](docs/assets/alien-games-showcase.gif)

*Live 60 Hz Wasm32 capture (`640x400`) running **Plasma Rift** and **Hyperion 3D** with a `1.8 ms` mid-gameplay `.aln` hot-reload ([Aether Drift 3D GIF](docs/assets/alien-games-3d-aether-drift.gif) · [Void Sentinel 3D GIF](docs/assets/alien-games-3d-void-sentinel.gif)).*

**Start here:** **[AlienGames Guide](docs/ALIEN-GAMES-GUIDE.md)** · **[Play 9 Live Games](https://alienlang.github.io/alien/games/)** · **[Live .aln Studio](https://alienlang.github.io/alien/games/studio/)** · **[Rollback P2P Lab](https://alienlang.github.io/alien/games/rollback-lab/)** · **[Examples](examples/games/)**

**Alien** (pure fixed-timestep accumulator from [`lib/game/core_step.aln`](lib/game/core_step.aln), extracted into Lean 4):

```lisp
(def ag-step-count ((accum i64) (dt-us i64) (fixed-dt i64) (max-sub i64)) -> i64
  (if (or (fx< accum 0) (fx< dt-us 0) (fx<= fixed-dt 0) (fx<= max-sub 0))
    0
    (let ((raw (fx/ (fx+ accum dt-us) fixed-dt)))
      (if (fx> raw max-sub) max-sub raw))))

(def ag-next-accum ((accum i64) (dt-us i64) (fixed-dt i64) (max-sub i64)) -> i64
  (if (or (fx< accum 0) (fx< dt-us 0) (fx<= fixed-dt 0) (fx<= max-sub 0))
    0
    (let* ((total (fx+ accum dt-us))
           (steps (ag-step-count accum dt-us fixed-dt max-sub))
           (rem (fx- total (fx* steps fixed-dt))))
      (if (fx>= rem fixed-dt) (fx- fixed-dt 1) rem))))
```

**Rendered TypeScript** (live output of `build/alien-render --lang typescript`, semantics helpers elided):

```ts
export function agStepCount(accum: bigint, dtUs: bigint, fixedDt: bigint, maxSub: bigint): bigint {
  if (((accum < 0n) || (dtUs < 0n) || (fixedDt <= 0n) || (maxSub <= 0n))) {
    return 0n;
  } else {
    const raw = al_wrap(al_div(al_wrap((accum + dtUs)), fixedDt));
    if ((raw > maxSub)) {
      return maxSub;
    } else {
      return raw;
    }
  }
}

export function agNextAccum(accum: bigint, dtUs: bigint, fixedDt: bigint, maxSub: bigint): bigint {
  if (((accum < 0n) || (dtUs < 0n) || (fixedDt <= 0n) || (maxSub <= 0n))) {
    return 0n;
  } else {
    const total = al_wrap((accum + dtUs));
    const steps = agStepCount(accum, dtUs, fixedDt, maxSub);
    const rem = al_wrap((total - al_wrap((steps * fixedDt))));
    if ((rem >= fixedDt)) {
      return al_wrap((fixedDt - 1n));
    } else {
      return rem;
    }
  }
}
```

**Deep links:** [User Guide](docs/ALIEN-GAMES-GUIDE.md) · [Architecture & Design](docs/ALIEN-GAMES-DESIGN.md) · [Live 9-Game 2D & 3D Showcase](https://alienlang.github.io/alien/games/) · [Benchmarks (`G1`-`G4`)](bench/games/results.json) · [Lean 4 Proofs](bench/verify/game/GameProofs.lean)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-web-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-web-banner-light.svg">
    <img src="docs/assets/alien-web-banner-light.svg" alt="AlienWeb: Native HTTP/1.1, HTTP/2, HTTP/3 and Typed RPC" width="440">
  </picture>
</p>

## 5. Web (AlienWeb)

**AlienWeb (`lib/web/`)** is a zero-C, green-actor web stack combining HTTP/1.1, native TLS 1.3 + HTTP/2/3, typed binary RPC (`ALNR` v1 + `wasm32`), live CDC views, and XSS-immune `SafeHtml`.

- **Full-stack with AlienDB & [AlienMVC](docs/ALIEN-MVC-GUIDE.md) ([MVC benchmarks](bench/web/mvc/README.md)):**
  - **58** AlienMVC modules with SSE/WebSocket live views and `wasm32` browser RPC
  - **143** public Lean 4 MVC proofs ([`AlienMvcSafety.lean`](bench/verify/mvc/AlienMvcSafety.lean))
  - Full-stack board app in **211 LOC** (**2.4x-2.5x** smaller than Go/Raw)
  - **43.2k req/s** full-stack SSR (**10.1x** Go, **1.56x** Bun; **2.8x** lower RAM & **2.7x** lower p99 than Bun at `48.1 MB`)
  - **115.7k req/s** Bearer JSON (**1.18x** Bun, **2.28x** Go; `682 us` p99 at `28.9 MB`)
  - **138.8k req/s** MVCC writes (**1.20x** Go at **1.77x** lower p99, `653 us`)
  - **202.6k req/s** `422` SSR re-renders (**2.08x** Bun, **2.52x** Go; `388 us` p99 at `23.2 MB`)
- **TechEmpower-style 5-endpoint HTTP + AlienDB suite ([benchmarks](bench/web/techempower/README.md)):**
  - **454.0k req/s** `/json` (**1.55x** Bun, **2.49x** Go)
  - **342.4k req/s** `/db` (**1.44x** Bun, **1.83x** Go)
  - **346.4k req/s** `/fortunes` (**2.51x** Bun, **6.26x** Go)
  - **299.7k req/s** `/queries` (**1.55x** Bun, **2.09x** Go)
  - **279.6k req/s** `/updates` (**1.92x** Bun, **2.23x** Go)
- **Core API, RPC, SSR, CDC & TLS 1.3 throughput ([benchmarks](bench/web/README.md)):**
  - **444.5k req/s** JSON API (**1.05x** C, **2.65x** Go, **3.82x** Node; **486.0k** vs C `455.2k` sustained, **1.07x** C)
  - **454.9k RPC/s** typed binary RPC (**1.03x** C, **1.29x** Go)
  - **89.1k / 104.3k pages/s** escaped SSR default / 64 KiB nursery (**1.25x / 1.47x** C, **15.3x / 17.9x** Go)
  - **457.2k req/s** HTTP + 10k KV (**1.01x** C in burst; **489.5k** vs C `455.6k` sustained, **1.07x** C)
  - **1.36M / 983.1k deliv/s** live CDC at 1k / 5k subscribers (**1.65x / 1.24x** Go, **2.1x-2.3x** lower p99)
  - **38.5k req/s** pure-Alien TLS 1.3 + HTTP/2 (**1.50x** Go) and **29.2k req/s** pure-Alien HTTP/3 + QUIC
  - Native TLS 1.3 + HTTP/2 (**1.28x** Go at **2.64x** less RAM)
- **Injection-proof & verified:**
  - Closed `SafeHtml` tree with zero raw-HTML escape hatch and strict URL allowlists.
  - **925 public Lean 4 proofs** machine-checking escaping, smuggling, TLS 1.3, HTTP/2, RPC, CDC, caching, rate limits, and auth ([Proof Inventory](docs/verification-and-security.md#complete-lean-4-verification-inventory)).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/mvc-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/mvc-1-light.svg"><img src="docs/assets/bench/mvc-1-light.svg" alt="AlienMVC M1: Full-Stack SSR Index (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/mvc-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/mvc-3-light.svg"><img src="docs/assets/bench/mvc-3-light.svg" alt="AlienMVC M3: Form POST MVCC Create (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/te-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/te-1-light.svg"><img src="docs/assets/bench/te-1-light.svg" alt="TechEmpower: /json (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/te-5-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/te-5-light.svg"><img src="docs/assets/bench/te-5-light.svg" alt="TechEmpower: /updates (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/web-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/web-2-light.svg"><img src="docs/assets/bench/web-2-light.svg" alt="AlienWeb W3: Typed Binary RPC (RPC/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/web-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/web-3-light.svg"><img src="docs/assets/bench/web-3-light.svg" alt="AlienWeb W4: Escaped SSR HTML (pages/s)" width="390"></picture>
</p>

**Start here:** **[Alien App Builder Guide](docs/ALIEN-APP-BUILDER-GUIDE.md)** · **[Verified Privacy Guide](docs/ALIEN-PRIVACY-GUIDE.md)** · **[AlienMVC User Guide](docs/ALIEN-MVC-GUIDE.md)** · **[AlienWeb User Guide](docs/ALIEN-WEB-GUIDE.md)** · **[4-Platform AlienPic MVC Sample](examples/alienpic/mvc/README.md)**

**Alien** (checked with `--strict-types --caps none`):

```lisp
(import result :as res)
(import web.types :as web)
(import web.router :as route)
(import web.html :as html)

;; Renders an XSS-safe HTML greeting (all dynamic text is escaped by construction).
(def greet-page ((name str)) -> web/WebResp
  (web/resp-html-safe 200 nil
    (html/html-render-safe
      (html/h-el 'h1 nil (list (html/h-text (cat "Hello, " name)))))))

;; Dispatches matched routes to escaped HTML or a digit-checked JSON API.
(def handle-hit ((m route/RouteMatch)) -> web/WebResp
  (if (fx= (route/routematch-id m) 1)
    (greet-page "<AlienWeb>")
    (web/resp-json 200 (cat "{\"id\":\"" (cdr (at (route/routematch-params m) 0)) "\"}"))))

;; Compiles static and typed-parameter routes once at startup.
(def app-routes () -> (res/Result route/Router web/WebErr)
  (route/router-build
    (list (route/make-routespec "GET" "/" 1)
          (route/make-routespec "GET" "/api/users/:id<i64>" 2))))
```

**Rendered Python** (live output of `build/alien-render --lang py`, semantics helpers elided):

```python
# [Alien pure view (python) | 3 fns, 0 structs | 0 effectful]
import result as res
import web.types as web
import web.router as route
import web.html as html

# Renders an XSS-safe HTML greeting (all dynamic text is escaped by construction).
def greet_page(name: str) -> web.Webresp:
    return web.resp_html_safe(
        200,
        None,
        html.html_render_safe(html.h_el(sym("h1"), None, [html.h_text(("Hello, " + name))]))
    )

# Dispatches matched routes to escaped HTML or a digit-checked JSON API.
def handle_hit(m: route.Routematch) -> web.Webresp:
    if al_num_eq(route.routematch_id(m), 1):
        return greet_page("<AlienWeb>")
    else:
        return web.resp_json(200, ("{\"id\":\"" + tail(al_at(route.routematch_params(m), 0)) + "\"}"))

# Compiles static and typed-parameter routes once at startup.
def app_routes() -> res.Result[route.Router, web.Weberr]:
    return route.router_build([route.make_routespec("GET", "/", 1), route.make_routespec("GET", "/api/users/:id<i64>", 2)])
```

**Deep links:** [Quickstart](docs/ALIEN-WEB-GUIDE.md#quick-start-http11-json-and-html) · [Typed Routing](docs/ALIEN-WEB-GUIDE.md#typed-routing-and-canonical-paths) · [Safe HTML](docs/ALIEN-WEB-GUIDE.md#safe-server-rendered-html) ·
[TLS 1.3 & HTTP/2](docs/ALIEN-WEB-GUIDE.md#native-tls-13-and-http2) · [Typed RPC & `wasm32`](docs/ALIEN-WEB-GUIDE.md#pure-alien-typed-rpc) · [AlienMVC Guide](docs/ALIEN-MVC-GUIDE.md) ·
[MVC Benchmarks](bench/web/mvc/README.md) · [14-Stack & Core Benchmarks](bench/web/README.md) · [TechEmpower-Style Suite](bench/web/techempower/README.md)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-db-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-db-banner-light.svg">
    <img src="docs/assets/alien-db-banner-light.svg" alt="AlienDB: Embedded and Distributed Verified Database" width="440">
  </picture>
</p>

## 6. Database (AlienDB)

**AlienDB (`lib/db/`, 63 modules: 27 core/lite + 36 opt-in)** scales from a **32.6 KiB** gzipped embedded Wasm library (`10.08x` smaller than `sql.js`; `82.3 KiB` full multimodal) to multi-process `ALNR` TCP/mTLS clusters with 2PC, quorum replication, rolling membership, and HA Raft.
It executes **AlienQL (AQL)** natively over B+Tree, 4 KiB pager, columnar, HNSW, BM25, and `JSONB`/GIN storage (SQL is render-only for export).

- **Transactional, cluster & bulk-ingest throughput ([full tables](docs/ALIEN-DB-GUIDE.md#11-head-to-head-benchmarks-7-databases--mobile-hardware)):**
  - **14,323 TPS** durable TPCB with `fsync` (**1.6x-1.7x** PostgreSQL 17.2)
  - **262.9k** async point ops/s on an 8-shard cluster (quiet-window ALNR; **95.3k** point / **23.2k** 2PC ops/s under shared-host load)
  - **6,330** `fsync` 2PC transfers/s on an 8-shard cluster (**4,604** ops/s on 2x3 quorum)
  - **2.80x** faster 10M-row WAL-logged pool load than RocksDB (**5,197** vs `14,569 ms`)
  - **1.62x** faster 10M-row no-WAL `mmap` load than LMDB (**2,792** vs `4,526 ms`, `1.24x` faster 1M gets, `574` vs `646 MiB` VmHWM)
  - **2.9x-9.1x** faster embedded PK lookups than LMDB/SQLite 3.54.1/LevelDB/RocksDB (**55.01 ms** vs `161.59`-`501.83 ms`)
  - **5.8x** faster 1M columnar aggregation than DuckDB (**1.38** vs `7.96 ms`, `6.9x` faster than LMDB)
  - **55x** faster BM25 full-text search than FTS5
  - **1.39x** faster vector search than `hnswlib`
  - **1.04x-3.54x** faster `JSONB` GIN queries than SQLite `3.54.1` (`595` vs `616 ns` nested, `1,172` vs `4,150 ns` array, `465` vs `616 ns` composite)
  - **1.41x** faster `SIGKILL`-safe unbuffered KV WAL (`1.847` vs `2.612 ms`) and **1.09x** faster `fdatasync` WAL (`5,242.6` vs `5,729.8 ms`) than LevelDB `1.23` (opt-in `FastBuffered` `0.295 ms` = `8.85x`)
  - **3.38x-3.56x** faster 100-row Wasm WAL commit persist than a `sql.js` export (`4.24` / `1.84 ms`), with **4x** faster single-buffer `ADBW` v3 checkpoint codec (`4.89 ms`)
- **Machine-checked safety & crash resilience:**
  - **434 public machine-checked proofs** (zero unproven gaps):
    - **356** sealed Lean 4.36.0 model theorems ([`AlienDbSafety.lean`](bench/verify/db/AlienDbSafety.lean))
    - **68** theorems over real `alien-lean`-extracted library code across 11 shipped modules, with a zero-drift extraction gate ([`AlienDbExtractedProof.lean`](bench/verify/db/AlienDbExtractedProof.lean))
    - **10** `--verify` contracts
  - Covers MVCC/SI, WAL, 2PC, Cahill SSI, PITR, shard splits, group commit, quorum, optimizer, branch merges, Wasm WAL, live HTAP deltas, online vacuum, distributed joins, change streams, and encrypted backups.
  - **12,100** chaos-swarm trials (zero lingering processes, real `strace` `EIO`/`ENOSPC`/`kill` faults, plus live `kill -9` Raft/2PC/Jepsen runs)
  - **4,000+** fuzz seeds
  - **63** passing CI test suites (`make test-db`)
- **Engine capabilities:**
  - Cost-based `aql_opt` query optimizer, copy-on-write `branch` forks with time travel, and online vacuum (**78.7%** smaller after 80% deletes)
  - Live Zero-ETL HTAP into AlienDW (**1.46 ms** E2E for 100 mutations, **202.8x** faster than full stock rebuild / **85.5x** faster than dict rebuild)
  - Encrypted backups via ChaCha20-Poly1305 or AES-256-GCM-SIV (**~150 MB/s**)
  - HNSW/SQ8 vector search, BM25 full-text, `JSONB`/GIN indexing, and exactly-once change streams (**51.7k events/s**)
- **Built for anything from mobile apps to web-scale services:**
  - **Mobile & browser core (27-module lite profile, crash-safe Wasm WAL):**
    - **32.6 KiB** gzipped `wasm32` (`33,387 B`, `10.08x` smaller than `sql.js`, `1.0 MiB` startup, zero JS glue; **82.3 KiB** full multimodal)
    - **177.5 KiB** gzipped arm64 Darwin / **181.5 KiB** AArch64 Linux C-ABI
  - **Opt-in extensions:** **36** modular extensions (Wasm WAL, online vacuum, HTAP deltas, encrypted backups, distributed joins, change streams, and AI memory)
  - **Web-scale clusters:** Sharded `ALNR` TCP/mTLS with 2PC, Raft, rolling membership, online split/merge, and distributed AQL (**2.8k-3.4k q/s** on 8 shards; **52.5k TPS** keep-alive mTLS async pool)
  - **Dogfooded apps:** [`examples/db/`](examples/db/README.md) ships an AlienWeb notes service and an offline-first Wasm ledger for Node and Bun, both run in CI.

<p align="center">
  <img src="docs/assets/alien-db-mobile-showcase.gif" alt="AlienDB Mobile live interactive showcase: BM25 prefix search, certified SIMD HNSW vector search, SQL INNER JOIN + multi-column GROUP BY, ADME v1 online DEK rotation, and verified benchmark summary" width="640"><br>
  <sub><em>AlienDB Mobile live showcase: BM25 prefix search, certified <code>ADMH v1</code> SIMD HNSW vector search, opt-in SQL join + <code>GROUP BY</code>, <code>ADME v1</code> online DEK rotation, and 50 public Lean 4 proofs (<a href="docs/ALIEN-DB-MOBILE-GUIDE.md">Mobile Guide</a>).</em></sub>
</p>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/db-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/db-1-light.svg"><img src="docs/assets/bench/db-1-light.svg" alt="AlienDB: 500k PK Lookup (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/db-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/db-2-light.svg"><img src="docs/assets/bench/db-2-light.svg" alt="AlienDB: 50k Secondary Index (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/db-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/db-3-light.svg"><img src="docs/assets/bench/db-3-light.svg" alt="AlienDB: 1M Columnar Agg (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/db-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/db-4-light.svg"><img src="docs/assets/bench/db-4-light.svg" alt="AlienDB: 50k Bulk Load (ms)" width="390"></picture>
</p>

<details>
<summary>Full 12-workload AlienQL vs open-source engines breakdown</summary>

- **Core Embedded & Columnar (W1-W4a)**
  - **W1 (500k PK lookups):** AlienDB **55.01 ms** vs LMDB `161.59 ms`, SQLite3 3.54.1 `247.41 ms`, Valkey `283.45 ms`, LevelDB `311.12 ms`, RocksDB `501.83 ms`
  - **W2 (50k secondary lookups):** AlienDB **11.66 ms** vs LMDB `46.62 ms`, SQLite3 `50.00 ms`, LevelDB `104.78 ms`, RocksDB `113.38 ms`
  - **W3 (1M-row filtered aggregation):** AlienDB **1.38 ms** vs DuckDB `7.96 ms`, LMDB `9.56 ms`, LevelDB `38.95 ms`, SQLite3 `41.01 ms`, RocksDB `79.74 ms`
  - **W4a (50k bulk load):** AlienDB **21.16 ms** vs DuckDB `26.15 ms`, Valkey `38.78 ms`, LMDB `39.28 ms`, LevelDB `49.20 ms`, SQLite3 `51.35 ms`, RocksDB `108.62 ms`
- **Bounded 16 MiB Pager (1M & 10M Rows)**
  - **Pager 1M rows / 16 MiB (single-row load):** AlienDB **1,062.4 ms** (write buffer) / **1,052.0 ms** (`mmap`) vs RocksDB `1,334.8 ms`, SQLite3 `2,917.6 ms`, LMDB `3,328.8 ms`
  - **Pager 1M rows / 16 MiB (1M gets):** AlienDB **542.0 ms** (`mmap`) / **626.9 ms** (batch) vs LMDB `1,098.4 ms`, SQLite3 `2,058.2 ms`, RocksDB `5,629.4 ms`
  - **Pager 1M (200k random updates):** AlienDB **308.0 ms** (write buffer) vs RocksDB `309.3 ms`, LMDB `1,906.4 ms`, SQLite3 `2,306.3 ms`
  - **Pager 10M rows / 16 MiB (WAL-logged pool load):** AlienDB **5,196.8 ms** vs RocksDB `14,568.8 ms` (`2.80x`)
  - **Pager 10M rows / 16 MiB (no-WAL `mmap` load):** AlienDB **2,791.6 ms** (opt-in no-WAL) vs LMDB `4,526.1 ms` (`1.62x`, `1,379.6` vs `1,714.3 ms` 1M gets, `574` vs `646 MiB` VmHWM)
- **Vector, Full-Text & JSONB**
  - **HNSW (10k x 128-d top-10):** AlienDB **23,528 QPS** vs `hnswlib` `16,866 QPS`
  - **BM25 (1-term top-10, 20k docs):** AlienDB **312,379 QPS** vs SQLite3 FTS5 `5,682 QPS`
  - **JSONB GIN `@>` (10k docs, nested):** AlienDB **595 ns** vs SQLite3 3.54.1 `616 ns` (covering expr index) / `2,106 ns` (`json_tree`)
  - **JSONB GIN `@>` (10k docs, array):** AlienDB **1,172 ns** vs SQLite3 3.54.1 `4,150 ns` (`json_tree`)
  - **JSONB GIN `@>` (10k docs, composite):** AlienDB **465 ns** (`48 ns` prepared key) vs SQLite3 3.54.1 `616 ns`
- **Distributed RPC & Edge `wasm32`**
  - **`ALNR` RPC TPCB (16 clients, `fdatasync`):** AlienDB **14,323 TPS** vs PostgreSQL 17.2 `8,992` (PL/pgSQL) / `8,358` (SQL)
  - **`wasm32` 10k packed load (16 MiB nursery):** AlienDB lite **9.40 ms** (Node) / **8.54 ms** (Bun), `32.6 KiB` gzipped (`10.08x` smaller than `sql.js`)

*Identical datasets, 3- to 9-run medians. Documented losses & verified ceilings: unbuffered single-row 1M load is a documented loss (`1,712.4` vs RocksDB `1,334.8 ms`; `wb_single`, `mmap`, `batch`, and `wb_batch` all win `#1` at `1,052-1,307 ms`), single-txn relational `t2_sync` on shared btrfs is dominated by 2,000 individual `fdatasync` calls (`5,847.2` vs RocksDB `4,830.1` / LevelDB `5,126.2 ms`; 50-txn group commit `gc50` takes `101.7 ms`, while dedicated `db.wal_fast` `FastSync` beats LevelDB `5,242.6` vs `5,729.8 ms`), 10M pool VmHWM reflects Alien's 2-space copying GC (`158` vs RocksDB `47 MiB` for `27.9 MB` live state), Wasm `single_row` runs 10k separate persistent immutable MVCC transactions vs 1 mutable SQLite transaction, and Wasm WAL reload validates full CRC32C eagerly vs SQLite deferred page open (see the User Guide).*

</details>

**Start here:** **[AlienDB User Guide](docs/ALIEN-DB-GUIDE.md)**

**Alien** (pure `--caps none` typed schema, SIMD query, and verified transaction):

```lisp
(import db.dsl :as dsl)
(import db.sql_render :as sr)

;; Typed table: emits struct Account, schema, row codec, and index metadata.
(dsl/deftable Account
  (:id 1) (:version 1) (:sync raft)
  (:pk id i64)
  (:col owner str)
  (:col balance i64 (>= balance 0))
  (:index idx_owner owner))

;; Compiles a 4x-unrolled SIMD filtered-SUM scan + parameterized SQL AST.
(dsl/defquery-sum-ge q-sum-rich Account "balance")

;; Pure transaction with machine-checked conservation (zero overdrafts or overflow).
(dsl/deftxn transfer-balance
    ((src i64 (and (>= src 0) (<= src 500000000000000000)))
     (dst i64 (and (>= dst 0) (<= dst 500000000000000000)))
     (amt i64 (and (>= amt 0) (<= amt src))))
    -> (i64 (= result (+ src dst)))
  (+ (- src amt) (+ dst amt)))
```

**Rendered PostgreSQL SQL** (live output of `sr/db-render-ddl` + `sr/db-render-query` with `DialectPostgres`, plus equivalent checked `transfer_balance` function):

```sql
-- AlienDB: table account v1
CREATE TABLE account (
  id BIGINT PRIMARY KEY NOT NULL,
  owner TEXT NOT NULL,
  balance BIGINT NOT NULL CHECK (balance >= 0)
);
CREATE INDEX idx_owner ON account USING hash (owner);

-- AlienDB: q-sum-rich
SELECT SUM(balance) FROM account WHERE balance >= $1;

-- AlienDB: transfer-balance (equivalent checked PostgreSQL function)
CREATE FUNCTION transfer_balance(src BIGINT, dst BIGINT, amt BIGINT)
RETURNS BIGINT LANGUAGE plpgsql AS $$
DECLARE
  result BIGINT;
BEGIN
  IF src IS NULL OR NOT (src BETWEEN 0 AND 500000000000000000) THEN
    RAISE EXCEPTION 'precondition failed: src';
  END IF;
  IF dst IS NULL OR NOT (dst BETWEEN 0 AND 500000000000000000) THEN
    RAISE EXCEPTION 'precondition failed: dst';
  END IF;
  IF amt IS NULL OR NOT (amt BETWEEN 0 AND src) THEN
    RAISE EXCEPTION 'precondition failed: amt';
  END IF;
  result := (src - amt) + (dst + amt);
  IF NOT (result = src + dst) THEN
    RAISE EXCEPTION 'postcondition failed: conservation';
  END IF;
  RETURN result;
END;
$$;
```

**Deep links:** [60-Second Quickstart](docs/ALIEN-DB-GUIDE.md#1-60-second-quickstart) · [Schema & Query DSL](docs/ALIEN-DB-GUIDE.md#3-schema--query-dsl-dbdsl) ·
[MVCC & Durability](docs/ALIEN-DB-GUIDE.md#5-durability-tiers-wal-checkpoints--crash-recovery-dbstorage-dbwal) ·
[Distributed Clusters](docs/ALIEN-DB-GUIDE.md#7-distributed-clusters-multi-process-alnr-tcp-raft--change-streams-dbacr_dist_alnr-dbacr_raft_tcp) ·
[AlienQL Engine](docs/ALIEN-DB-GUIDE.md#8-alienql-aql-query-engine-distributed-aql--sql-rendering) · [Embedded Mobile C-ABI](docs/ALIEN-DB-GUIDE.md#9-embedded-mobile--c-abi---lib-for-ios-macos-android-linux) ·
[Full DB Benchmarks](docs/ALIEN-DB-GUIDE.md#11-head-to-head-benchmarks-7-databases--mobile-hardware)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-dw-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-dw-banner-light.svg">
    <img src="docs/assets/alien-dw-banner-light.svg" alt="AlienDW: Columnar Lakehouse, AlienQL and GPU OLAP" width="440">
  </picture>
</p>

## 7. Data Warehouse (AlienDW)

**AlienDW (`lib/dw/`)** is an **AlienQL (`AQL`)-only** columnar lakehouse with staged vectorized queries, disk-spilling external operators, and verified PTX/CUDA kernels for GPU OLAP.
It integrates natively with zero-C `io_uring` Parquet pushdown, Arrow/Iceberg v2, live AlienDB HTAP deltas, and zero-copy 8xA100 VRAM handoff into Alien-ML.

- **End-to-end CPU & 8xA100 GPU analytics ([full results](docs/ALIEN-DW-GUIDE.md#scale-out-alienql-direct-on-parquet-io_uring-streaming-spill--8x-a100-gpu-benchmarks)):**
  - Leads every query across all four matched CPU suites against **DuckDB 2.0.1**, **Polars 2.2.0**, **DataFusion 55.0.0**, **ClickHouse (`chdb` 4.5.1)**, and **SQLite 3.53.1**
  - **2.46x** faster 22-query TPC-H SF1 Dynamic AQL (**331.1 ms** vs DuckDB `815.7 ms`, **3.63x** DataFusion `1,201.8 ms`, every query **1.11x-7.85x** faster)
  - **11.6x** faster ClickBench 1M (**4.66 ms** total vs DuckDB `54.3 ms`, up to **22.6x** faster per query)
  - **1.29x-9.45x** faster Core 1M OLAP than the closest rival on every query (**9.45x** faster ASOF join than Polars `2.2.0`)
  - Direct-on-disk `io_uring` Parquet 6M pushdown: **3.58 ms** Q6 (**1.17x** Polars `2.2.0`), **25.81 ms** Q1 group-by (**1.12x** DuckDB `2.0.1`), and **0.28 ms** footer scan
  - Out-of-core disk-spilling HashAgg at **107.7 MB** peak RSS (where DuckDB 1.4.5 OOMs at `48-128 MB` `memory_limit` and runs at `256 MB`)
  - **10B-row (480 GB)** 8xA100 GPU analytics in **1.98 s** (**5.06B rows/s**) with zero-copy GPU VRAM handoff into Alien-ML
- **Verified optimizer & lakehouse:**
  - **150** public (**159** total) [Lean 4 optimizer proofs](bench/verify/dw/DwOptProofs.lean) covering query rewrites, pruning, storage, and GPU slab/CSR safety
  - **2,500** 4-oracle DuckDB fuzz trials across **34** core test suites
- **Clean AQL perimeter, `<17 KiB` edge Wasm & open-format interop:**
  - `alien-dw` CLI/REPL, `ALNR`/HTTP AQL server, SQL export-only rendering, W^X UDF JIT, and multimodal BM25 + HNSW + TSDB
  - **Compact stripped deployment profiles:**
    - **16.2 KiB** gz (`42.1 KiB` raw) `AlienDW-Lite` Wasm (**>800x** smaller than ~35 MiB DuckDB-Wasm)
    - **565.5 KiB** gz (`1.85 MiB` raw) full Wasm binary (**>19x** smaller than ~11 MiB gz DuckDB-Wasm)
    - **103.8 KiB** (`38.9 KiB` gz) AArch64 C-ABI library
    - **2.74 MiB** gz (`9.33 MiB` raw) standalone `alien-dw` CLI
  - Parquet, Arrow IPC, Iceberg v2, and Nimble-compatible columnar codecs (bidirectional PyArrow Parquet/Arrow interop, DuckDB/`chdb` Parquet read parity), plus **26** verified PTX kernels

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/dw-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/dw-1-light.svg"><img src="docs/assets/bench/dw-1-light.svg" alt="AlienDW Q1: Filtered Scan and Agg (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/dw-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/dw-2-light.svg"><img src="docs/assets/bench/dw-2-light.svg" alt="AlienDW Q3: Top-20 Group-By (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/dw-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/dw-3-light.svg"><img src="docs/assets/bench/dw-3-light.svg" alt="AlienDW Q4: Star Hash Join (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/dw-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/dw-4-light.svg"><img src="docs/assets/bench/dw-4-light.svg" alt="AlienDW Q5: String Filter and Group (ms)" width="390"></picture>
</p>

**Start here:** **[AlienDW User Guide](docs/ALIEN-DW-GUIDE.md)**

**Alien** (pure `-O2 --strict-types --caps none` staged table & grouped aggregation from [`docs/ALIEN-DW-GUIDE.md`](docs/ALIEN-DW-GUIDE.md#2-quick-example-typed-table-staged-aggregation--alienql-on-one-table)):

```lisp
(import dw.schema :as s)
(import dw.query_dsl :as dsl)

;; Compile-time typed columnar table + staged grouped aggregation (-O2 packed loops, 0 SQL parse).
(dsl/deftable sales-schema "sales"
  (("id" (s/DwI64) nil)
   ("region" (s/DwI32) nil)
   ("amount" (s/DwF64) nil))
  (0))

(dsl/defquery-direct-group rev-by-region sales-schema 1 2 4)
```

**Dynamic AlienQL (`AQL`)** (executed bit-for-bit identically on the same `sales` `DwTable` via `dw.aql/dw-aql-query`):

```lisp
(query :from sales
       :group (region)
       :select ((as (count *) cnt) (as (sum amount) total))
       :order ((asc region)))
```

**Rendered SQL export** (strictly for external export via `dw.sql_render/dw-render-query`):

```sql
SELECT region, COUNT(*) AS cnt, SUM(amount) AS total
FROM sales
GROUP BY region
ORDER BY region ASC;
```

**Deep links:** [AlienDW User Guide](docs/ALIEN-DW-GUIDE.md) · [Architecture](docs/ALIEN-DW-DESIGN.md#1-executive-summary--core-philosophy) · [`ALNDW1` Storage & MVCC](docs/ALIEN-DW-DESIGN.md#4-storage-format-alndw1--crash-safe-mvcc-catalog-alndwc1) ·
[Staged Query Engine](docs/ALIEN-DW-DESIGN.md#5-query-compilation-execution-engine--verified-optimizer) · [Optimizer Proofs](bench/verify/dw/DwOptProofs.lean) · [1M-Row Benchmark Suite](bench/dw/bench_dw.aln)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-os-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-os-banner-light.svg">
    <img src="docs/assets/alien-os-banner-light.svg" alt="AlienOS: Three-Layer Capability Microkernel and SDK" width="440">
  </picture>
</p>

## 8. Operating System (AlienOS)

**AlienOS (`lib/os*.aln`, 269 modules)** is an early-stage, three-layer capability operating system and SDK spanning microkernels, mobile, and desktop, aiming to become the world's fastest, most secure OS.
It pairs freestanding **Layer-0** `Alien-S` with **Layer-1** hardware MMU/IOMMU domains and **Layer-2** MIR-verified SIPs under `--strict-unpriv`.

- **End-to-end KVM density, IPC & Ring-0 kernel speed ([Ring-0 KVM](bench/alien_os/kvm/README.md) · [density](bench/alien_os/density/README.md)):**
  - Launches **1,000** isolated KVM domains in **23.7 ms** (**6.18x** faster than Linux `146.1 ms`)
  - **203.5 us** warm KVM reset (**1.96x** `posix_spawn`, **7.40x** `unshare`)
  - Hardware-isolated CR3+PCID IPC **10.1x** faster than Linux
  - Ring-0 `/dev/kvm` syscalls and SMP/`virtio-net` paths up to **8.4%** faster than bare-metal GCC `-O3`
  - **Typed Alien-S HW-HAL leaves & bare-metal `T0` ([HAL results](bench/alien_os/alienhal_results.json)):**
    - **1.21x** faster `TimePage` seqlock read than inlined C11 `-O3` (**1.41 ns** vs `1.70 ns`)
    - **1.22x** faster NVMe 4K QD1 queue leaf than C11 `-O3` (**38.58 ns**)
    - **1.30x** faster ACPI table walk (**0.30 us**) and **1.08x** faster 64 KiB FDT scan (**11.81 us**)
    - Bare-metal freestanding `T0` ELF64: **7.8 KiB** (`x86-64-none`) / **9.5 KiB** (`aarch64-none`) `.text`, **512 B** data, **256 B** static stack (13/13 Section 10 targets met)
  - Compact ACR domains use **1.84x-3.37x** less memory than Go and lead READY launch on all 4 workloads (ACR leads 3 of 4 sweeps including 4-worker full-batch; Go leads 4-worker matched handoff)
- **Zero ambient authority, desktop shell, vault & wireless stack:**
  - Apps compile under `--caps none` with explicit typed capabilities (`DirCap`, `FileCap`, linear IPC frames)
  - Runs identically across the reference kernel, scoped POSIX adapter, and a **96.2 KiB** gz (`244.7 KiB` raw, `1 MiB` initial RAM) zero-import Wasm32 kernel
  - **Interactive Desktop Shell ([Live Desktop Demo](https://alienlang.github.io/alien/desktop/) · [Desktop Guide](docs/ALIEN-OS-DESKTOP-GUIDE.md)):**
    - Zero-import Wasm32 desktop kernel hosting compiled app Workers (`AlienFiles`, `AlienPic`, `AlienBrowser`, `Inspector`) with TCB Launcher, Consent, and SAK overlays
    - Live `1280x800` bare-metal `/dev/kvm` target with Ring-3 CR3 isolation, LAPIC preemption, VirtIO-Blk persistence, and TPM 2.0 CRB NV anti-rollback
  - **AlienKey Credential Vault & Blind Agent Auth ([v1](docs/ALIEN-OS-VAULT-DESIGN.md) · [v2](docs/ALIEN-OS-VAULT-V2-DESIGN.md) · [PQ](docs/ALIEN-OS-VAULT-V2-PQ-DESIGN.md) · [results](bench/alien_os/alienvault_results.json)):**
    - Split zero-import Wasm32 (`vaultd.wasm` **122.0 KiB**, `alien_key.wasm` **6.2 KiB** gz9) exposing zero secret bytes to agents over live `X25519MLKEM768` TLS 1.3
    - **3.02x** faster `AES-256-GCM-SIV` (**1.56 us** vs OpenSSL `3.5.9` `4.70 us`, beating OpenSSL `AES-256-GCM` `1.74 us`)
    - **2.84x** faster 19.5 MiB `Argon2id` (**12.28 ms** vs OpenSSL `3.5.9` `34.82 ms`; `68.66 ms` Wasm32)
    - **1.86x** faster all-18-root pure decision kernel (**1.02 ns/root** vs C11 `-O3` `1.90 ns/root`)
    - **1.72x** faster vault sync (**110.57 us** vs OpenSSL `190.22 us`)
    - **1.67x** faster Blind SSH Agent (**108.65 us** vs OpenSSL `181.73 us`)
    - **1.30x** faster hybrid `ML-DSA-65 + Ed25519` (**1.19 ms** vs OpenSSL `1.54 ms`)
    - **1.16x** faster FIPS 203 `ML-KEM-768 + X25519` hybrid PQ wrap (**209.68 us** vs OpenSSL `242.47 us`)
    - **1.09x** faster two-phase blind auth cut (**0.212 us** vs C11+OpenSSL `0.232 us`)
    - **1.09x** faster WebAuthn Passkeys (**47.45 us** vs OpenSSL `51.78 us`)
    - **184** public (**225** total) machine-checked Lean 4 proofs across 15 files
  - **AlienOS Wireless Networking ([Guide](docs/ALIEN-OS-WIRELESS-GUIDE.md) · [v3 Spec](docs/ALIEN-OS-WIRELESS-DESIGN.md) · [v4 Spec](docs/ALIEN-OS-WIRELESS-V4-DESIGN.md) · [Wasm32 Lab](examples/alien_os/wireless_lab/wireless_lab_wasm.aln) · [Bridge](examples/alien_os/desktop/web/desktop_wireless_bridge.mjs) · [results](bench/alien_os/aliennet_wireless_results.json)):**
    - Modern-only FullMAC Wi-Fi (WPA3-SAE-H2E, AKM 24 GCMP-256, 802.11r FT-SAE, OWE, PMF), BLE 5.x, 802.15.4/6LoWPAN, and LTE/5G WWAN MBIM with sticky one-way RFKILL
    - **#1** across every v3+v4 decision kernel (**1.02-1.65 ns** vs GCC `-O3` `1.77-4.23 ns`, Rust `-O3` `1.73-2.09 ns`)
    - **11.22 ns** WPA3 EAPOL-M3 parse+classify (beating C11 `17.02 ns` and Rust `12.92 ns`) and **38.73 ns** canonical `AOSWL1 v2` encode+validate (C11 `38.97 ns`, Rust `54.67 ns`)
    - **33.45 ns** BLE 10-frag (**1.83x** faster than C11 `61.09 ns`, **2.65x** Rust `88.63 ns`) and **221.74 ns** v4 4-slot 40-frag BLE (C11 `299.84 ns`, Rust `241.74 ns`)
    - **133.20 / 135.90 ns** 6LoWPAN 12-frag reassembly (C11 `186.58 / 185.98 ns`, Rust `162.06 / 200.80 ns`) and **85.13 / 86.53 ns** 4x1500 B WWAN NTB16/32 (C11 `107.26 / 103.76 ns`, Rust `99.85 / 101.76 ns`)
    - **1.52x** faster constant-time `HMAC-SHA-384` (**1.29 us** vs OpenSSL `3.5.9` `1.96 us`, **48/48** x86-64 + AArch64 `--ct-check-all` PASS)
    - **47.6 KiB** gz9 (`127.5 KiB` raw) zero-import lazy Wasm32 wireless lab
    - **203** public (**294** total) machine-checked Lean 4 wireless proofs
- **Formally verified & hardened:**
  - **3,235 public (4,002 total)** machine-checked Lean 4.36.0 AlienOS proofs with zero unproven gaps (plus **201** public / **387** total composed Whole-OS proofs)
  - **215** public (**389** total) Layer-0 microkernel proofs ([Formal Proofs](docs/ALIEN-OS-FORMAL.md))
  - **227** public (**258** total) extracted S1, unified_x64, and SMP proofs ([Extracted & SMP Proofs](docs/ALIEN-OS-FORMAL-EXTRACT.md))
  - **100** public (**120** total) Capstone bridge proofs
  - **573** public (**750** total) end-to-end Desktop proofs
  - **106** extracted Layer-0 declarations
  - **1,932** negative MIR exploit tests (`1,058` x86-64 + `874` AArch64)
  - **200k-step** differential fuzzer

![AlienOS Desktop Shell: Interactive T3-Wasm Capture](docs/assets/alien-os-desktop-showcase.gif)

*Live compiled `T3-Wasm` desktop capture (`640x400`, [`render_showcase_gif.aln`](examples/alien_os/desktop/render_showcase_gif.aln)) showing TCB Launcher, snap-tiled apps, Camera/Mic Consent overlays, `SecInspector`, and SAK lock teardown.*

![AlienOS Wireless v3+v4 Lab: Zero-Import Wasm32 Showcase](docs/assets/alien-os-wireless-showcase.gif)

*Pure-Alien Wasm32 capture (`640x400`, [`render_showcase_gif.aln`](examples/alien_os/wireless_lab/render_showcase_gif.aln)) exercising Wi-Fi WPA3/OWE, BLE 5.x, 6LoWPAN, WWAN MBIM failover, and sticky one-way RFKILL.*

![AlienOS Verified Boot, Packages & Keystore: Live Showcase](docs/assets/alien-os-bpk-showcase.gif)

*Pure-Alien capture (`640x400`, [`render_showcase_gif.aln`](examples/alien_os/bpk_lab/render_showcase_gif.aln)) exercising hybrid Ed25519 + ML-DSA-65 Stage-1 boot, zero-copy `BlobRef` Merkle verification, `os_init` 64-service Kahn DAG planning, `KeystoreCap` `AOSUF1`/`AOSKW1`, `/dev/kvm` + `libtpms` CRB MMIO, and the zero-import Wasm32 inspector ([`examples/alien_os/bpk_lab/`](examples/alien_os/bpk_lab/README.md)).*

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/os-kvm-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/os-kvm-1-light.svg"><img src="docs/assets/bench/os-kvm-1-light.svg" alt="AlienOS KVM HW-MMU: CR3+PCID IPC" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/os-kvm-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/os-kvm-3-light.svg"><img src="docs/assets/bench/os-kvm-3-light.svg" alt="AlienOS KVM HW-MMU: Fault and Respawn" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/os-den-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/os-den-1-light.svg"><img src="docs/assets/bench/os-den-1-light.svg" alt="AlienOS: 1,000 Domains Launch Time" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench/os-den-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/bench/os-den-3-light.svg"><img src="docs/assets/bench/os-den-3-light.svg" alt="AlienOS: 50k 4-Stage RPC Throughput" width="390"></picture>
</p>

**Start here:** **[Live Desktop](https://alienlang.github.io/alien/desktop/)** · **[Desktop Guide](docs/ALIEN-OS-DESKTOP-GUIDE.md)** · **[Live Microkernel](https://alienlang.github.io/alien/os/)** · **[App API](docs/ALIEN-OS-API.md)** · **[KVM Boot](docs/ALIEN-OS-BOOT.md)** · **[Lean 4 Proofs](docs/ALIEN-OS-FORMAL.md)**

**Alien** (pure `--caps none` capability-injected app: attenuates `root` to read-only, prints `etc/motd`, and verifies the kernel rejects writes):

```lisp
(import os :as os)

;; Pure capability-injected AlienOS app (--caps none, zero ambient authority).
(def read-motd ((ctx os/AppCtx)) -> os/OsProg
  (let ((root (os/os-bag-dir ctx "root"))
        (con  (os/os-bag-console ctx "console")))
    (cond
      ((null root) (os/os-exit 1 "missing root DirCap"))
      ((null con)  (os/os-exit 1 "missing ConsoleCap"))
      (t
       (os/os-let ((ro  (os/os-attenuate-ro root))
                   (f   (os/os-open-at ro "etc/motd" 1))
                   (txt (os/os-read f))
                   (_p  (os/os-println con txt)))
         (os/os-try (w (os/os-write f "tamper"))
           (if (os/osres-ok w)
             (os/os-exit 2 "unexpected write on RO handle")
             (os/os-exit 0 (cat "RO write denied: " (os/osres-err w))))))))))
```

**Rendered Rust** (`build/alien-render --lang rust`, semantics helper prelude elided):

```rust
use os as os;

/// Pure capability-injected AlienOS app (--caps none, zero ambient authority).
pub fn read_motd(ctx: os::Appctx) -> os::Osprog {
    let root = os::os_bag_dir(ctx, "root");
    let con = os::os_bag_console(ctx, "console");
    if root.is_none() {
        os::os_exit(1, "missing root DirCap")
    } else if con.is_none() {
        os::os_exit(1, "missing ConsoleCap")
    } else {
        // os-let: sequential kernel requests (exits 1 on capability denial)
        let ro = os::os_step(os::os_attenuate_ro(root));
        let f = os::os_step(os::os_open_at(ro, "etc/motd", 1));
        let txt = os::os_step(os::os_read(f));
        let _p = os::os_step(os::os_println(con, txt));
        let w = os::os_try(os::os_write(f, "tamper"));
        if al_truthy(&(os::osres_ok(w))) {
            os::os_exit(2, "unexpected write on RO handle")
        } else {
            os::os_exit(0, concat("RO write denied: ", os::osres_err(w)))
        }
    }
}
```

**Deep links:** [AlienOS App API & SDK](docs/ALIEN-OS-API.md) · [Bare-Metal x86-64 Boot](docs/ALIEN-OS-BOOT.md) · [Three-Layer Architecture](docs/ALIEN-OS-DESIGN.md#2-three-layer-alienos-architecture) ·
[Typed Alien-S Layer-0 Primitives](docs/ALIEN-S.md) · [Stateful Wasm32 Kernel](examples/alien_os/os_wasm_live.aln) · [IPC & Scheduler Benchmarks](bench/alien_os/README.md) ·
[Ring-0 `/dev/kvm`](bench/alien_os/kvm/README.md) · [Multi-Domain MMU `/dev/kvm`](bench/alien_os/kvm_md/README.md) · [SMP + VirtIO-Net](docs/ALIEN-OS-SMP-NET.md) · [Lean 4 Proofs](docs/ALIEN-OS-FORMAL.md) · [1,000-Domain Density Benchmarks](bench/alien_os/density/README.md)

---

<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/alien-browser-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="docs/assets/alien-browser-banner-light.svg">
    <img src="docs/assets/alien-browser-banner-light.svg" alt="AlienBrowser: Capability-Isolated Browser and Pure AML" width="440">
  </picture>
</p>

## 9. Browser (AlienBrowser)

**AlienBrowser (`lib/browser/`)** is an early-stage, pure-Alien, capability-isolated web and **AML (Alien Markup Language)** browser platform aiming to become the world's fastest, most secure browser.
It runs across **AlienOS**, native CLI/desktop hosts, **AlienTouch** shared UI, and zero-server `wasm32-web` embedding with zero ambient authority.

- **End-to-end rendering, cold load & tab isolation ([full benchmarks](bench/browser/README.md)):**
  - **98 us** full-fidelity 720p page render (**2.27x** C11 `-O3`, **2.85x** Rust `-O3`, **13.5x** Bun JSC, **16.6x** Node V8)
  - **9 us** dirty-tile repaint (**1.22x** faster than flat C11/Rust, **3.33x-23.7x** full-fidelity rivals)
  - **191 us** cold `.amlb` first frame (**1.69x** faster than HTML5+CSS4)
  - **1 us** incremental relayout (**19x** faster than `19 us` full Legacy HTML5+CSS4 relayout)
  - **21.1x-23.2x** faster cold TTFR and **1.80x-2.24x** faster warm load than Apple `WKWebView` across all 6 test pages on Apple M4 Pro
  - **0.37-0.93 ms** native 720p rendering on physical Galaxy S23 (Android 17 `arm64-v8a`, **9x-22x** under `8.33 ms` 120 Hz budget)
  - **3.27 ms** live QUIC HTTP/3 fetch-to-pixel (**5.1x** under one **16.67 ms** 60 Hz frame)
  - **7 us** idle tab recycle (**91 us** loaded, vs `124-509 us` OS process/VM teardown)
  - **57 ns** sandboxed `AMLV1` execution (**5.21x** V8, **8.42x** JSC)
  - **70 ns** Legacy JS `JBC` execution (**4.24x** V8, **6.86x** JSC)
- **Real-world web engine, HiDPI typography & zero-WebView apps:**
  - Forgiving HTML5 + CSS4 (2D Grid, Flexbox, `position: sticky`, 2D transforms, filters, `@media`/`@supports`, `var()`, gradients, shadows), inline SVG, forms, async Promise/rAF JS-DOM, and taint-isolated `CAP_CANVAS` 2D
  - Retina HiDPI TrueType typography, Unicode 16.0.0 BiDi, live Web Audio PCM playback, and pure-Alien PNG/JPEG/GIF/WebP/SVG/PDF + Brotli/Zstd/gzip codecs
  - Crash-atomic AlienFS OPFS storage, 4-peer Merkle sync, BM25 Omnibox, CORS/SRI/CSP3, and IP-pinned TLS 1.3 / HTTP/2 / HTTP/3
  - Zero-import in-tab Wasm32 sandbox (`CAP_WASM`) and native zero-WebView iOS/Android app (`14.1 KiB` gz9 ARM64 Mach-O, **20%** smaller than Clang `-O2`)
- **Formally verified, fuzz-hardened & live zero-import Wasm32 browser:**
  - **850** public (**871** total) machine-checked Lean 4.36.0 security proofs with zero unproven gaps ([security proofs](lib/browser/verify_sec_theorems.lean))
  - **25.0M** differential fuzz trials across a **180-page** corpus plus **86** WPT, html5lib, Acid2, and layout-snapshot checks
  - **1,683** adversarial security assertions
  - **308.7 KiB** gz9 (`851.9 KiB` raw, **0** polymorphic runtime fns) cold boot for the [Live Retina Wasm32 Browser](https://alienlang.github.io/alien/browser/) (**73.7%** smaller than Full)
  - **268.9 KiB** gz9 dedicated 64 MiB image-decode sandbox
  - **100.9 KiB** gz9 Ultra-Slim Core profile ([demos](examples/alien_browser/README.md))

<p align="center">
  <img src="docs/assets/alien-browser-showcase.gif" alt="AlienBrowser Obsidian Bioluminescence and Glacial Porcelain live-rendered showcase GIF" width="640"><br>
  <em>Live-rendered AlienBrowser showcase (Obsidian Bioluminescence dark &amp; Glacial Porcelain light themes, smooth scrolling, real JS-DOM click execution, and Shield Inspector; rendered natively via <code>examples/alien_browser/render_showcase_gif.aln</code>).</em>
</p>
<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/browser/browser-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/browser/browser-1-light.svg"><img src="docs/assets/browser/browser-1-light.svg" alt="AlienBrowser: 720p Full-Fidelity Paint" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/browser/browser-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/browser/browser-2-light.svg"><img src="docs/assets/browser/browser-2-light.svg" alt="AlienBrowser: AML vs Legacy Pipeline" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/browser/browser-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/browser/browser-3-light.svg"><img src="docs/assets/browser/browser-3-light.svg" alt="AlienBrowser: Tab Isolation Recycle" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/browser/browser-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="docs/assets/browser/browser-4-light.svg"><img src="docs/assets/browser/browser-4-light.svg" alt="AlienBrowser: Sandboxed Reactivity" width="390"></picture>
</p>

**Start here:** **[Live Wasm Browser](https://alienlang.github.io/alien/browser/)** · **[AlienBrowser User Guide](docs/ALIEN-BROWSER-GUIDE.md)** · **[Demos & Source](examples/alien_browser/README.md)**

**AML Page** (zero ambient authority, from [`examples/alien_browser/os_shell_browser_demo.aln`](examples/alien_browser/os_shell_browser_demo.aln)):

```lisp
(aml 1
  (head
    (title "AlienOS Shell Page")
    (caps none)
    (theme (style r (bg #0e1116) (fg #e6edf3) (pad 12px))))
  (view
    (page :style r
      (h1 "Launched from AlienOS")
      (p "Zero ambient authority."))))
```

Dual-serve `.amlb` / `.aml` / safe HTML5 from one **AlienWeb** or **AlienMVC** handler via `(waml/aml-dual-serve-response req-headers aml-doc html-fallback 1)` ([`docs/ALIEN-BROWSER-GUIDE.md`](docs/ALIEN-BROWSER-GUIDE.md#dual-serve-with-alienweb--alienmvc)).

**Deep links:** [AlienBrowser User Guide](docs/ALIEN-BROWSER-GUIDE.md) · [Architecture Spec](docs/ALIEN-BROWSER-DESIGN.md) · [AML vs Legacy & 5-Engine Benchmarks](bench/browser/README.md) ·
[Interactive Wasm32 & AlienMVC Demos](examples/alien_browser/README.md) · [Lean 4 Security Proofs](lib/browser/verify_sec_theorems.lean)

---

## Quickstart

On a machine with a prebuilt `build/alien-compiler` (or run `make bootstrap` once on a fresh Linux x86-64 or macOS Apple Silicon host):

```bash
make all          # Build self-hosted alien-compiler (Stage-2 == Stage-3 fixed point) + all 16 native tools
make examples     # Compile & run the 6 core examples
make test         # Run all 24 test phases + tool self-tests (zero Python)
make check        # Full gate: test + examples + formal proof verification
```

---

## Documentation

**Core Language**
- **[Language Intro](docs/language-intro.md):** Walkthroughs, execution/checking continuum, AIR overview, and full Quickstart.
- **[Language Guide](docs/language-guide.md):** Syntax, static typing, ADTs, traits, records, affine `!T`, arenas, macros, and best practices.
- **[Why Alien Is Fast](docs/WHY-ALIEN-IS-FAST.md):** End-to-end survey of Alien's speed across language philosophies, the zero-dependency AIR/MIR compiler & direct backends, ACR concurrency, zero-GC stdlib, all 9 vertical pillars, and AI-driven performance-engineering methodologies.
- **[API & Builtins Reference](docs/api-reference.md):** Canonical builtins, stdlib helpers, collections, SIMD vectors, actors, and `lib/`.
- **[CLI & Tooling](docs/cli-and-tooling.md):** CLI flags, warm daemon, `.xao` linker, 9-language `alien-render`, `alien-fmt`, LSP, flamegraph, and property tester.
- **[Concurrency & ACR](docs/concurrency-guide.md):** Pure fork-join (`par-let`, `pmap`, `pfold`), OS-thread actors, and `--acr` green actors ([ACR Reference](docs/ACR.md)).

**Stack Pillars**
- **[AlienDB User Guide](docs/ALIEN-DB-GUIDE.md):** Embedded & distributed AlienQL database (`lib/db/`), MVCC/SI, WAL, Raft, mobile `--lib`, and benchmarks.
- **[AlienDB Mobile User Guide](docs/ALIEN-DB-MOBILE-GUIDE.md):** Local-first mobile & Web OPFS database (`lib/db_mobile/`, 55 modules) with `0.58 ms` `mmap` reopen, SIMD HNSW (`0.161 ms`), Merkle sync, [Showcase GIF](docs/assets/alien-db-mobile-showcase.gif), and 50 public Lean proofs.
- **[AlienWeb User Guide](docs/ALIEN-WEB-GUIDE.md):** Native HTTP/1.1, TLS 1.3 + HTTP/2, `ALNR` v1 RPC, `SafeHtml`, WebSockets/SSE, `wasm32` RPC, and live CDC.
- **[AlienMVC User Guide](docs/ALIEN-MVC-GUIDE.md):** Compile-time MVC (`lib/mvc/`, 58 modules) across Web, AlienTouch, Desktop, and AlienOS (143 Lean proofs).
- **[AlienTouch Guide](docs/TOUCH.md)** & **[Mobile FAQ](docs/TOUCH-FAQ.md):** Native iOS UIKit, Android View, and Web/PWA UI (`lib/touch/`), `AMBC v1` hot reload, zero-VM AOT release builds, and [`AlienPic`](examples/alienpic/README.md).
- **[Alien Mobile Media Guide](docs/MEDIA-GUIDE.md):** Zero-dependency PNG, WebP, JPEG, GIF, BMP, EXIF auto-orient & 3D LUT SDK (`ext/media_mobile/`), `82` public (`169` total) Lean 4 proofs, [Live Media Studio](https://alienlang.github.io/alien/media/), and [Showcase GIF](docs/assets/alien-media-showcase.gif).
- **[AlienAudio DSP Guide](docs/AUDIO-DSP.md):** Zero-alloc real-time audio DSP (`lib/audio_rt/`, AVX2/NEON/Wasm32 SIMD128), **8.58x** WebRTC AEC3 voice stack, **1.26x-6.29x** `libopus` DSP, `248` Lean proofs, [Live DSP Studio](https://alienlang.github.io/alien/audio/), and [Showcase GIF](docs/assets/alien-audio-dsp-showcase.gif).
- **[AlienGames User Guide](docs/ALIEN-GAMES-GUIDE.md):** Deterministic 2D & 3D Wasm32 & iOS/Android game SDK (`lib/game/`), zero-import `29.0 KiB` gz9 live compiler (`1.57 ms` headless p50 hot-reload), `26.6x` smaller Wasm than Go, `140` public Lean proofs, and [Live 9-Game Showcase](https://alienlang.github.io/alien/games/).
- **[AlienBrowser User Guide](docs/ALIEN-BROWSER-GUIDE.md):** Capability-isolated AML & HTML5/CSS4 browser (`lib/browser/`, 99 modules; [Design](docs/ALIEN-BROWSER-DESIGN.md)) with `308.7 KiB` cold Wasm32, **21.1x-23.2x** faster cold TTFR than Apple `WKWebView`, and `850` public Lean proofs.
- **[Alien-ML User Guide](docs/ML-GUIDE.md):** Pure `nn`/`autograd`, direct PTX 7.x & `deftile` GPU kernels, DDP/FSDP/TP training, quantized serving, and 600 proofs ([RecSys Guide](docs/RECSYS.md)).
- **[AlienDW User Guide](docs/ALIEN-DW-GUIDE.md):** AlienQL lakehouse (`lib/dw/`), `io_uring` Parquet, `AlienDW-Lite` Wasm, GPU kernels, and Lean proofs.
- **[AlienOS App API & SDK](docs/ALIEN-OS-API.md):** Capability OS SDK (`--caps none`), [KVM boot](docs/ALIEN-OS-BOOT.md), [SMP + VirtIO-Net](docs/ALIEN-OS-SMP-NET.md), [215 Layer-0 microkernel Lean proofs](docs/ALIEN-OS-FORMAL.md) (3,235 public OS total), [Design](docs/ALIEN-OS-DESIGN.md).

**Verification, Security & Internals**
- **[Verified Privacy Guide](docs/ALIEN-PRIVACY-GUIDE.md):** Progressive L0-L4 privacy policies, durable erasure, consent withdrawal, and extracted Lean 4 certificates.
- **[Verification & Security](docs/verification-and-security.md):** Plain-English formal verification, caught bugs, `--verify-native`, Lean 4 extraction, capabilities, and sandboxes.
- **[Cryptography](docs/CRYPTOGRAPHY.md):** Zero-dependency `crypto` (FIPS 203 ML-KEM, FIPS 204 ML-DSA, FIPS 205 SLH-DSA, TLS 1.3, X.509, `SecretSlot`) and misuse-resistant [`crypto_safe`](docs/CRYPTOGRAPHY.md#misuse-resistant-by-construction-crypto_safe).
  - Verified with Lean 4 proofs, OpenSSL differential checks, and CT-taint analysis; not yet externally audited or FIPS 140-3 validated ([Audit Scope](docs/CRYPTO-AUDIT-SCOPE.md)).
- **[Multi-Target & C-ABI](docs/MULTI-TARGET.md):** All 10 native & Wasm targets (`ELF64`, `Mach-O 64`, `COFF64`, `.wasm`/WASI), FFI v2, C99 headers, XCFrameworks, and AARs.
- **[Benchmarks & Charts](docs/benchmarks.md):** Auto-updated 7-language, 6-language concurrency, Alien-ML, stack, verification, token, and binary-footprint benchmarks.
- **[Debug Info (`-g`)](docs/DEBUG-INFO.md):** DWARF 4 line tables, statement lines, CFI unwind tables, formal parameters, and `.symtab` for `gdb`/`perf`.
- **[Compiler Internals](docs/internals.md):** 242-module compiler (`222` core + `20` ACR), [AIR Spec](docs/AIR.md), `-O1`/`-O2` passes, adaptive GC, Alien-S runtime, and known issues.

---

## Repository Layout

- [`src/`](src/): 242 Stage-0 compiler sources (`222` core + `20` ACR `xa_acr_*.aln`) + assembled [`xa_compiler_all.aln`](src/xa_compiler_all.aln).
  - Frontend, AIR, Alien-S runtime/PAL, object writers, x86-64/AArch64/`wasm32` backends, and stdlib.
- [`tools/`](tools/): 16 self-hosted native tools (`alien`, `alien-link`, `alien-opt`, `alien-lean`, `alien-verify`, `alien-fmt`, `alien-ir-verify`, `alien-render`).
  - Plus `alien-eval`, `alien-air-eval`, `alien-fuzz`, `alien-test`, `alien-run`, `alien-runner`, `alien-mvc`, `alien-pkg`.
  - Also holds [`tools/scripts/`](tools/scripts/), [`tools/aln/`](tools/aln/README.md), sharded tool sources, [`tools/ci/`](tools/ci/), and the C11 bootstrapper ([`tools/bootstrap/`](tools/bootstrap/)).
- [`lib/`](lib/): Core libraries ([`macros.aln`](lib/macros.aln), [`result.aln`](lib/result.aln), [`result_io.aln`](lib/result_io.aln)) and 60 ACR modules (`lib/acr_*.aln`).
  - [`lib/`](lib/README.md) (`2,000+` `.aln` modules): [`db/`](lib/db/), [`db_mobile/`](lib/db_mobile/), [`web/`](lib/web/), [`mvc/`](lib/mvc/), [`touch/`](lib/touch/), [`ml/`](lib/ml/), [`ml_mobile/`](lib/ml_mobile/), [`audio_rt/`](lib/audio_rt/), [`game/`](lib/game/), [`dw/`](lib/dw/), [`browser/`](lib/browser/), [`privacy/`](lib/privacy/).
- [`ext/`](ext/): Native and web host runtime adapters for Alien-ML (`ext/ml/`, `ext/ml_mobile/`), AlienTouch (`ext/touch/`), AlienDB Mobile (`ext/db_mobile/`), Mobile Media (`ext/media_mobile/`), real-time audio (`ext/audio_rt/`, [`ext/audio_rt/web/`](ext/audio_rt/web/README.md)), and AlienGames (`ext/game/`).
- [`examples/`](examples/): 6 core demos (`make examples`), 18 Alien-ML, 11 AlienTouch, AlienWeb, AlienOS (`examples/alien_os/`), real-time audio ([`examples/audio_rt/`](examples/audio_rt/README.md)), and AlienGames (`examples/games/`).
  - Plus AlienBrowser ([`examples/alien_browser/`](examples/alien_browser/README.md)) and [`AlienPic`](examples/alienpic/README.md) (`examples/alienpic/`).
- [`docs/`](docs/): Stack guides, references, architecture specs, benchmark SVG/GIF assets ([`docs/assets/`](docs/assets/)), and rendered views ([`docs/rendered/`](docs/rendered/)).
- [`bench/`](bench/): 7-language Mini-Alien (`make bench`), 6-language ACR concurrency (`bench/acr/`), and proof suites (`bench/verify/`).
  - Stack suites: `bench/db/`, `bench/db_mobile/`, `bench/web/`, `bench/touch/`, `bench/media/`, `bench/ml/`, `bench/ml_mobile/`, `bench/dw/`, `bench/alien_os/`, [`bench/browser/`](bench/browser/README.md), [`bench/audio_rt/`](bench/audio_rt/README.md), `bench/games/`.
- [`tests/`](tests/): 24-phase compiler/runtime suite (`tests/regress/`) and per-pillar test, fuzz, and chaos suites.
  - Subsystem suites including `tests/{acr,audio_rt,browser,compiler,crypto,db,db_mobile,dw,game,media,ml,ml_mobile,multi_target,mvc,touch,web}/`.
- [`AGENTS.md`](AGENTS.md): Compiler invariants, coding best practices, file/function size caps, documentation routing, and review policy.
