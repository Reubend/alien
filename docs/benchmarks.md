# Alien Benchmarks & Performance

Head-to-head benchmark charts and auto-updated tables comparing **7 languages**: **Alien (`-O1` / `-O2`)**, **C11 (`gcc -O0` / `-O2`)**, **Rust (`rustc -O0` / `-O`)**, **Go**, **Node.js**, **Erlang/OTP (BEAM)**, and **Python (CPython)**.

Covers the 4-workload **Mini-Alien** core, **6-Language ACR Concurrency & HTTP/1.1**, and **Alien-ML** (CPU, NVIDIA A100-80GB, 4xA100 Multi-GPU & Quantized Inference).

Also includes stack suites (**AlienDB**, **AlienWeb** + TechEmpower HTTP+DB, **AlienDW**, **AlienTouch**), **Workload 5: Lean 4 Verifiability**, and **Token Efficiency & Footprint**.

> **Related docs:** [README](../README.md) · [Docs Index](README.md) · [Language Guide](language-guide.md) · [Alien-ML Guide](ML-GUIDE.md) · [Concurrency Guide](concurrency-guide.md)
> [ACR Runtime](ACR.md) · [API Reference](api-reference.md) · [CLI & Tooling](cli-and-tooling.md) · [Verification & Security](verification-and-security.md) · [Internals & Known Issues](internals.md) · [Benchmark Methodology](../bench/BENCHMARK.md)

## Table of Contents

1. [Overview & Methodology](#1-overview--methodology)
2. [Compile Time](#2-compile-time)
3. [Runtime Comparison](#3-runtime-comparison)
4. [Concurrency Comparison (`--acr`, 6 Languages)](#4-concurrency-comparison---acr-6-languages)
5. [Alien-ML Benchmarks (vs. PyTorch & Quantized Inference)](#5-alien-ml-benchmarks-vs-pytorch--quantized-inference)
   - [5.1 NVIDIA A100-80GB 60-Cell Llama-3 Inference Scorecard](#51-nvidia-a100-80gb-60-cell-llama-3-inference-scorecard)
   - [5.2 192-vCPU AMD EPYC-Genoa Scale LLM Inference Scorecard](#52-192-vcpu-amd-epyc-genoa-scale-llm-inference-scorecard)
   - [5.3 Multi-GPU (4xA100-40GB PCIe) Collectives, TP2/TP4, DP4 FSDP & Zero-Copy DLPack Offload](#53-multi-gpu-4xa100-40gb-pcie-collectives-tp2tp4-dp4-fsdp--zero-copy-dlpack-offload)
   - [5.4 NVIDIA A100-40GB RecSys & 16-Bit Sequence-Op Benchmarks](#54-nvidia-a100-40gb-recsys--16-bit-sequence-op-benchmarks)
   - [5.5 Multi-GPU 70B Live Serving, RL, Speculative Decoding, Sparse MoE (EP=4/EP=8) & Multimodal Scorecards](#55-multi-gpu-70b-live-serving-rl-speculative-decoding-sparse-moe-ep4ep8--multimodal-scorecards)
   - [Stack Charts: NVIDIA A100 GPU, AlienDB, AlienWeb & AlienDW](#stack-charts-nvidia-a100-gpu-aliendb-alienweb--aliendw)
     - [Built-in Cryptography (`crypto`, PQC & Classical vs OpenSSL 3.5.9 & Go 1.27.3)](#built-in-cryptography-crypto-pqc--classical-vs-openssl-359--go-1273)
     - [Mobile Media Codecs (`png`, `webp_lossless` vs libpng 1.6.59, Wuffs & libwebp 1.6.0)](#mobile-media-codecs-png-webp_lossless-vs-libpng-1659-wuffs--libwebp-160)
6. [Workload 5: Lean 4 Formal Verifiability](#6-workload-5-lean-4-formal-verifiability)
7. [Token Efficiency, Code & Binary Footprint](#7-token-efficiency-code--binary-footprint)
   - [7.1 Agent Token Efficiency & Code Compactness](#71-agent-token-efficiency--code-compactness)
   - [7.2 Code & Compiled Binary Footprint](#72-code--compiled-binary-footprint)
8. [AlienBrowser Benchmarks (AML vs Legacy & 5-Engine Scorecard)](#8-alienbrowser-benchmarks-aml-vs-legacy--5-engine-scorecard)
9. [Additional A/B Harnesses](#9-additional-ab-harnesses)
10. [Reproducing & Auto-Updating](#10-reproducing--auto-updating)

---

## 1. Overview & Methodology

> **Note:** Alien's compiler, optimizer, and runtime are undergoing active, ongoing optimization, so the numbers on this page are a point-in-time snapshot and may continue to improve as optimizations land.

All combined and responsive Light/Dark charts plus auto-generated tables in Sections 2–7 (including built-in cryptography, AlienDB, AlienWeb, TechEmpower, AlienMVC, AlienDW, AlienOS, and Alien-ML A100/H100/B300 GPU) are built by [`tools/scripts/update-bench-docs.aln`](../tools/scripts/update-bench-docs.aln).

Pure Alien (zero Python) managing 230 outputs: 12 combined SVGs, 214 responsive Light/Dark per-panel SVGs, and 4 Markdown files:

- **38 source benchmark JSONs**:
  - Core, concurrency & crypto: [`bench/results.json`](../bench/results.json), [`bench/acr/conc_bench/results.json`](../bench/acr/conc_bench/results.json), [`bench/crypto/results.json`](../bench/crypto/results.json).
  - Alien-ML core & LLM: [`bench/ml/results.json`](../bench/ml/results.json), [`bench/ml/results_a100_infer.json`](../bench/ml/results_a100_infer.json), [`bench/ml/results_a100_multigpu.json`](../bench/ml/results_a100_multigpu.json), [`bench/ml/results_msl_2xh100_sm90a_oss.json`](../bench/ml/results_msl_2xh100_sm90a_oss.json), [`bench/ml/results_msl_4xgb300_blackwell_oss.json`](../bench/ml/results_msl_4xgb300_blackwell_oss.json).
  - Alien-ML RecSys & tabular: [`bench/ml/results_a100_recsys.json`](../bench/ml/results_a100_recsys.json), [`bench/ml/results_a100_tabular.json`](../bench/ml/results_a100_tabular.json), [`bench/ml/results_a100_recsys_cross.json`](../bench/ml/results_a100_recsys_cross.json), [`bench/ml/results_a100_gbdt_oblivious.json`](../bench/ml/results_a100_gbdt_oblivious.json), [`bench/ml/results_a100_gbdt_hist_leafwise.json`](../bench/ml/results_a100_gbdt_hist_leafwise.json), [`bench/ml/results_a100_gbdt_multitask.json`](../bench/ml/results_a100_gbdt_multitask.json), [`bench/ml/results_a100_recsys_loss.json`](../bench/ml/results_a100_recsys_loss.json), [`bench/ml/results_a100_listwise_attn.json`](../bench/ml/results_a100_listwise_attn.json), [`bench/ml/results_a100_recsys_hstu.json`](../bench/ml/results_a100_recsys_hstu.json), [`bench/ml/results_a100_recsys_realworld_e2e.json`](../bench/ml/results_a100_recsys_realworld_e2e.json).
  - Alien-ML pipelines & fused ops: [`bench/ml/results_a100_recsys_e2e.json`](../bench/ml/results_a100_recsys_e2e.json), [`bench/ml/results_a100_recsys_sparse_emb.json`](../bench/ml/results_a100_recsys_sparse_emb.json), [`bench/ml/results_a100_recsys_mmoe.json`](../bench/ml/results_a100_recsys_mmoe.json), [`bench/ml/results_a100_recsys_fullstack.json`](../bench/ml/results_a100_recsys_fullstack.json), [`bench/ml/results_a100_recsys_fullstack_v2.json`](../bench/ml/results_a100_recsys_fullstack_v2.json), [`bench/ml/results_a100_fp8_quant_fused.json`](../bench/ml/results_a100_fp8_quant_fused.json), [`bench/ml/results_a100_recsys_fused_ln.json`](../bench/ml/results_a100_recsys_fused_ln.json).
  - Alien-ML optimizer & transformer ops: [`bench/ml/results_a100_recsys_adamw_fused.json`](../bench/ml/results_a100_recsys_adamw_fused.json), [`bench/ml/results_a100_fused_swiglu.json`](../bench/ml/results_a100_fused_swiglu.json), [`bench/ml/results_a100_fused_qkv_rope.json`](../bench/ml/results_a100_fused_qkv_rope.json).
  - Stack suites: [`bench/db/results.json`](../bench/db/results.json), [`bench/web/results.json`](../bench/web/results.json), [`bench/web/techempower/results.json`](../bench/web/techempower/results.json), [`bench/web/mvc/results.json`](../bench/web/mvc/results.json), [`bench/dw/results.json`](../bench/dw/results.json).
  - AlienOS: [`bench/alien_os/results.json`](../bench/alien_os/results.json), [`bench/alien_os/kvm_md_results.json`](../bench/alien_os/kvm_md_results.json), [`bench/alien_os/density_results.json`](../bench/alien_os/density_results.json).
  - AlienAudio DSP: [`bench/audio_rt/results_mac_a64.json`](../bench/audio_rt/results_mac_a64.json), [`bench/audio_rt/results_w45.json`](../bench/audio_rt/results_w45.json).
  - Formal verification: [`bench/verify/verif_results.json`](../bench/verify/verif_results.json).
- **Bit-for-bit output parity**:
  - Every execution arm (`Alien -O1`, `Alien -O2`, `C -O0`, `C -O2`, `Rust -O0`, `Rust -O`, `Go`, `Node.js`, `Erlang`, `Python`) implements the exact same Mini-Alien parser, static auditor, TCO symbolic evaluator with closures and persistent maps, 4-core parallel batch parser, and dynamic codegen workload.
  - All 10 arms are asserted to emit **100% identical stdout**.
- **No artificial handicaps**:
  - **C**: chunked bump arenas, FNV-1a interning, persistent 32-way HAMT, `pthreads`, and `dlopen`.
  - **Rust**: `SymInterner`, rerootable persistent `HashMap`, `std::thread::scope`, and `cdylib` + `dlopen`.
  - **Go**: native slices, `sync.WaitGroup` + `GOMAXPROCS=4`, and `go build -buildmode=plugin`.
  - **Node.js**: persistent 32-way HAMT, `node:worker_threads`, and `new Function`.
  - **Erlang**: BEAM OTP persistent maps, `spawn_link` with `+S 4:4`, and `compile:forms` + `code:load_binary`.
  - **Python**: iterative regex parsing, `ProcessPoolExecutor`, and `exec`.
  - **Alien**: 1-token defaults with gradual type hints, 32-way HAMT, [`pmap`](api-reference.md#os-thread-actors--distributed-tcp-nodes), scoped [`with-arena`](language-guide.md#scoped-pure-bump-arenas-with-arena), and static zero-libc ELF64 emission.
- **Full methodology**: See [`bench/BENCHMARK.md`](../bench/BENCHMARK.md) for the measurement protocol and an honest trade-off analysis, and [`bench/SPEC.md`](../bench/SPEC.md) for the exact workload specification.

---

## 2. Compile Time

Cold build latency across all 7 languages for the full macro-free Mini-Alien core (see [Section 7](#7-token-efficiency-code--binary-footprint) for per-language LOC and token counts). Alien emits static, zero-libc x86-64 ELF64 binaries directly with no external assembler or linker.

> **Macros:** compile times are measured after macro expansion, which Alien caches by content hash, so the benchmark never rewards hand-unrolled or bloated code.
> No Mini-Alien implementation defines macros (Alien and every baseline; C keeps only `_POSIX_C_SOURCE` and Rust calls only standard-library macros such as `println!`).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/lang-compile-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/lang-compile-light.svg"><img src="assets/bench/lang-compile-light.svg" alt="Compile Time (ms)" width="390"></picture>
</p>

---

## 3. Runtime Comparison

Steady-state runtime across all 7 languages on the Mini-Alien workloads. The table and summary below are regenerated from the latest full `make bench` run.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/lang-parse-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/lang-parse-light.svg"><img src="assets/bench/lang-parse-light.svg" alt="Runtime: parse-audit (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/lang-eval-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/lang-eval-light.svg"><img src="assets/bench/lang-eval-light.svg" alt="Runtime: eval-symbolic (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/lang-parallel-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/lang-parallel-light.svg"><img src="assets/bench/lang-parallel-light.svg" alt="Runtime: parallel-batch (ms)" width="390"></picture>
</p>

<!-- BENCH:STEADY_SUMMARY:START -->
- **Compiled rivals (4.32M-node corpus):** Alien `-O2` beats `rustc -O` by **2.3x–3.9x** (**42.2 ms** vs 163.6 ms on `parallel-batch`), `gcc -O2` by **1.4x–1.8x**, and Go by **1.2x–2.6x**.
- **Managed & dynamic rivals:** Beats Node.js by **2.1x–9.1x**, Erlang/BEAM by **7.3x–16.5x**, and Python by **18.3x–34.5x** across steady-state workloads.
- **Cold compile speed:** Compiles **6.4x–38.3x faster** than C `-O2` / Rust `-O` and **5.2x–14.1x faster** than Erlang `erlc`.
<!-- BENCH:STEADY_SUMMARY:END -->

<details>
<summary>Full 7-language steady-state runtime table</summary>

<!-- BENCH:STEADY_TABLE:START -->
- **`parse-audit` (`4,315,269` nodes):**
  - **Alien `-O2`:** **255.98 ms**
  - **Alien `-O1`:** 505.89 ms
  - **C `-O2`:** 361.70 ms
  - **Go (`go1.27.3`):** 302.15 ms
  - **Rust `-O`:** 689.69 ms
  - **Node.js (v24):** 536.44 ms
  - **Erlang (BEAM OTP 26):** 1,871.30 ms
  - **Python (CPython 3.12):** 4,681.52 ms
  - **C `-O0` / Rust `-O0`:** 809.4 / 2,742.9 ms
- **`eval-symbolic` (`50k` TCO + HAMT):**
  - **Alien `-O2`:** **11.37 ms**
  - **Alien `-O1`:** 12.56 ms
  - **C `-O2`:** 18.70 ms
  - **Go (`go1.27.3`):** 29.52 ms
  - **Rust `-O`:** 26.63 ms
  - **Node.js (v24):** 103.82 ms
  - **Erlang (BEAM OTP 26):** 187.14 ms
  - **Python (CPython 3.12):** 392.71 ms
  - **C `-O0` / Rust `-O0`:** 44.7 / 87.0 ms
- **`parallel-batch` (`72` files, `6,126,716` nodes, 4c):**
  - **Alien `-O2`:** **42.19 ms**
  - **Alien `-O1`:** 52.19 ms
  - **C `-O2`:** 75.78 ms
  - **Go (`go1.27.3`):** 89.28 ms
  - **Rust `-O`:** 163.64 ms
  - **Node.js (v24):** 264.04 ms
  - **Erlang (BEAM OTP 26):** 486.81 ms
  - **Python (CPython 3.12):** 1,195.28 ms
  - **C `-O0` / Rust `-O0`:** 221.1 / 590.1 ms
- **`live-codegen` (`20` fns x `50k`)<sup>1</sup>:**
  - **Alien `-O1`:** **48.02 ms** *(1-shot 63.51)*
  - **C `-O2`:** 806.45 ms
  - **Go (`go1.27.3`):** 7,290.95 ms
  - **Rust `-O`:** 3,384.77 ms
  - **Node.js (v24):** 51.40 ms
  - **Erlang (BEAM OTP 26):** 343.14 ms
  - **Python (CPython 3.12):** 153.48 ms
  - **C `-O0` / Rust `-O0`:** 793.0 / 3,386.6 ms

Verified bit-for-bit identical stdout across all 10 execution arms (7 languages):
- `parse-audit`: `AUDIT defuns=29900 forms=30003 nodes=4315269 issues=74613`
- `eval-symbolic`: `EVAL (420999161 1700250 (1500 31497000) 156500)`
- `parallel-batch`: `PAR files=72 defuns=47828 forms=48888 nodes=6126716`
- `live-codegen`: `CODEGEN n=20 checksum=13525010`
<!-- BENCH:STEADY_TABLE:END -->

</details>

<sup>1</sup> *`live-codegen` methodology note: `live-codegen` measures dynamic-codegen latency rather than general compiler throughput (Node.js and Python have no separate AOT step, `n/a`).*

- *Dynamic arms*: Alien runs an in-process W^X JIT (host compile time excluded from steady-state; `1-shot` is `--jit-aln`); Erlang compiles in-VM (`compile:forms` + `code:load_binary`); Node.js uses `new Function`; Python uses `exec`.
- *AOT arms*: C, Rust, and Go fork `cc`/`rustc`/`go build -buildmode=plugin` + `dlopen` for the 20 generated functions.

---

### Fork/join result handoff

[`pmap_handoff.aln`](../bench/pmap_handoff.aln) times result construction and transfer, excluding validation and process startup. Use a fixed CPU affinity and alternate baseline and candidate runs.

- **Arguments `(kind bytes-per-task batches tasks)`**: `0` is a scalar, `1` is a string, `2`–`6` are `i64`, `f64`, `u8`, `i32`, and `f32` packed vectors, and `7` is a nested result.

```sh
build/alien -O2 --file bench/pmap_handoff.aln --bin /tmp/pmap-handoff
for bytes in 131072 262144 524288 786432 1048576 2097152 8388608; do
  taskset -c 0-7 /tmp/pmap-handoff --call main --args "(4 $bytes 32 8)"
done
build/alien -O2 --file bench/pmap_handoff_retained.aln --bin /tmp/pmap-retained
taskset -c 0-7 /tmp/pmap-retained --call main --args '(131072 400 64)'
/tmp/pmap-retained --call wire --args '(25600)'
```

The retained join keeps 25,600 results (3.125 GiB of payload) live. The `wire` case keeps the same number of distinct 8 KiB shared binaries live, isolating the hold table from the join's 1 MiB snapshot threshold.

[`pmap_alloc_scaling.aln`](../bench/pmap_alloc_scaling.aln) separates the cost of allocating inside a task from returning what it allocated, printing best and total round times in microseconds.

- **Arguments `(mode items lanes rounds)`**: `0` is pure arithmetic; `1` fills a `lanes`-lane `f64-vec` (2048 lanes = 16 KiB) and returns only its sum; `2` returns the vector itself; `3` and `4` do the same after a chain of 8 whole-vector ops.

Compare one core with eight:

```sh
build/alien -O2 --file bench/pmap_alloc_scaling.aln --bin /tmp/pmap-scale
for cpus in 0 0-7; do
  taskset -c $cpus /tmp/pmap-scale --call main --args '(2 64 2048 2000)'
done
```

Task results are packed into per-worker output arenas and the caller copies large batches back in parallel ([Zero-Copy Borrowed Fork-Join Parallelism](internals.md#zero-copy-borrowed-fork-join-parallelism)).

In steady state, returning a medium vector makes no system call and retained results scale close to transient ones.

Best round time (median of 5 runs on a 192-vCPU AMD EPYC Genoa KVM guest) reaches **4.1x–7.1x** scaling on 8 cores:

- Pure arithmetic: **6.1x**
- Transient 16 KiB vectors: **7.1x**
- Retained 16–64 KiB vectors: **4.1x–5.2x**

<details><summary>8-core pmap_alloc_scaling table</summary>

- **Pure arithmetic (`0 64 2048`):**
  - **1 core:** 135 µs
  - **8 cores:** 22 µs
  - **Speedup:** 6.1x
- **Transient 16 KiB (`1 64 2048`):**
  - **1 core:** 307 µs
  - **8 cores:** 43 µs
  - **Speedup:** 7.1x
- **Retained 16 KiB (`2 64 2048`):**
  - **1 core:** 224 µs
  - **8 cores:** 55 µs
  - **Speedup:** 4.1x
- **Retained 16 KiB (`2 126 2048`):**
  - **1 core:** 434 µs
  - **8 cores:** 103 µs
  - **Speedup:** 4.2x
- **Retained 16 KiB, chunked (`2 256 2048`):**
  - **1 core:** 1,000 µs
  - **8 cores:** 201 µs
  - **Speedup:** 5.0x
- **Retained 64 KiB (`2 64 8192`):**
  - **1 core:** 855 µs
  - **8 cores:** 166 µs
  - **Speedup:** 5.2x

</details>

## 4. Concurrency Comparison (`--acr`, 6 Languages)

Head-to-head comparison of Alien's opt-in [`--acr`](ACR.md) M:N green-actor runtime (`-O2`, 4 workers) against **Go**, **Erlang/BEAM**, **Node.js**, **C (`pthreads`/`epoll`)**, and **Rust (`std`)**, using standard libraries only with zero external packages and bit-for-bit verified checksums.

All six arms and the shared HTTP client inherit the same 16-CPU affinity mask. See the [Concurrency Guide](concurrency-guide.md), [ACR Runtime Reference](ACR.md), [methodology](../bench/acr/conc_bench/README.md), and [raw JSON results](../bench/acr/conc_bench/results.json).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/conc-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/conc-1-light.svg"><img src="assets/bench/conc-1-light.svg" alt="Actor Ping-Pong (ns/hop)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/conc-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/conc-2-light.svg"><img src="assets/bench/conc-2-light.svg" alt="HTTP/1.1 Keep-Alive (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/conc-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/conc-3-light.svg"><img src="assets/bench/conc-3-light.svg" alt="1,000-Actor Ring (ns/hop)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/conc-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/conc-4-light.svg"><img src="assets/bench/conc-4-light.svg" alt="Actor Churn (us/actor)" width="390"></picture>
</p>

<!-- BENCH:CONCURRENCY_SUMMARY:START -->
- **Ping-pong (W=4 workers, median of 5 runs, verified checksums):** Leads at **54.2 ns/hop** (**3.10x** Go, **4.27x** Node.js, **4.31x** Erlang, **167x–169x** C/Rust; **1.35 MB** VmHWM).
- **Ring & actor churn:** `ring` at **120.6 ns/hop** (**1.75x** Go, **2.98x** Node.js, **3.32x** Erlang); `churn` at **0.45 us/actor** (**8.09x** Erlang, **54.4x–73.4x** C/Rust).
- **HTTP/1.1 keep-alive:** Delivers **494.6k req/s** (**3.00x** Go `net/http`, **2.73x** Erlang, **5.88x** Node.js) with actor-per-connection isolation.
- **Fanout scale-up:** Scales to **50,000** live actors on 4 workers at **0.69 KB/actor** (vs Go 2.82, Node.js 3.65, Erlang 3.91 KB/actor; C/Rust run 1,000 OS threads each, unranked at this scale).
<!-- BENCH:CONCURRENCY_SUMMARY:END -->

<details>
<summary>Full 6-language ACR concurrency table</summary>

<!-- BENCH:CONCURRENCY_TABLE:START -->
- **`pingpong` (`100k` rounds / `200k` hops):**
  - **Metric:** ns/hop (wall ms)
  - **Alien ACR:** **54.25** (10.85 ms)
  - **Go (`go1.27.3`):** 168.29 (33.66 ms)
  - **Erlang (`OTP-26`):** 234.05 (46.81 ms)
  - **Node.js (`v24.19.0`):** 231.74 (46.35 ms)
  - **C (`pthreads`/`epoll`):** 9,175.38 (1,835.08 ms)
  - **Rust (`std`):** 9,043.81 (1,808.76 ms)
- **`ring` (`N=1,000`, `M=100` / `100k` hops):**
  - **Metric:** ns/hop (wall ms)
  - **Alien ACR:** **120.57** (12.05 ms)
  - **Go (`go1.27.3`):** 210.73 (21.07 ms)
  - **Erlang (`OTP-26`):** 400.67 (40.07 ms)
  - **Node.js (`v24.19.0`):** 358.77 (35.88 ms)
  - **C (`pthreads`/`epoll`):** 14,896.83 (1,489.68 ms)
  - **Rust (`std`):** 17,090.37 (1,709.04 ms)
- **`fanout` (live barrier + sum `1..N`):**
  - **Metric:** wall ms / VmHWM (`KB/actor`)
  - **Alien ACR:** **40.70 ms / 34,528 KB** (0.69 KB/act, N=50k)
  - **Go (`go1.27.3`):** 108.05 ms / 140,904 KB (2.82 KB/act, N=50k)
  - **Erlang (`OTP-26`):** 278.76 ms / 195,460 KB (3.91 KB/act, N=50k)
  - **Node.js (`v24.19.0`):** 124.99 ms / 182,620 KB (3.65 KB/act, N=50k)
  - **C (`pthreads`/`epoll`):** 42.24 ms / 7,972 KB (7.97 KB/act, N=1k OS-limit)
  - **Rust (`std`):** 52.94 ms / 9,336 KB (9.34 KB/act, N=1k OS-limit)
- **`churn` (`N=10,000`, `batch=64`):**
  - **Metric:** us/actor (wall ms)
  - **Alien ACR:** **0.45** (4.50 ms)
  - **Go (`go1.27.3`):** 1.06 (10.63 ms)
  - **Erlang (`OTP-26`):** 3.64 (36.42 ms)
  - **Node.js (`v24.19.0`):** 0.71 (7.07 ms)
  - **C (`pthreads`/`epoll`):** 24.51 (245.09 ms)
  - **Rust (`std`):** 33.05 (330.46 ms)
- **`http_ka` (`64x200` = `12,800` reqs):**
  - **Metric:** req/s (`p50` / `p99` us, server VmHWM)
  - **Alien ACR:** **494,551.4** (114.4 / 303.6 us, 4,936 KB)
  - **Go (`go1.27.3`):** 164,666.5 (294.2 / 1,536.0 us, 14,544 KB)
  - **Erlang (`OTP-26`):** 181,148.7 (294.6 / 564.5 us, 68,572 KB)
  - **Node.js (`v24.19.0`):** 84,123.2 (450.4 / 3,077.4 us, 351,392 KB)
  - **C (`pthreads`/`epoll`):** 418,190.1 (107.1 / 290.0 us, 2,240 KB)
  - **Rust (`std`):** 362,490.4 (56.0 / 1,366.9 us, 3,488 KB)
- **`http_ka_varied` (`64x200` = `12,800` reqs, unique `X-Request-Id`):**
  - **Metric:** req/s (`p50` / `p99` us, server VmHWM)
  - **Alien ACR:** **451,124.6** (119.9 / 339.8 us, 4,824 KB)
  - **Go (`go1.27.3`):** 166,105.7 (293.6 / 1,531.8 us, 14,596 KB)
  - **Erlang (`OTP-26`):** 170,247.4 (288.4 / 695.3 us, 69,164 KB)
  - **Node.js (`v24.19.0`):** 75,438.5 (497.5 / 3,657.5 us, 348,000 KB)
  - **C (`pthreads`/`epoll`):** 386,060.2 (120.7 / 420.2 us, 2,248 KB)
  - **Rust (`std`):** 369,325.3 (65.5 / 1,449.3 us, 3,496 KB)

Verified bit-for-bit identical checksums across all 6 languages (`W=4` workers, median of 5 runs, stdlib-only with zero external packages, commit `a3bc8eee5f`): `pingpong=100000`, `ring=100000`, `fanout=1250025000` (`N=50,000`) / `500500` (`N=1,000` OS-limit), `churn=150055000`, `http_ka=39129600`.
<!-- BENCH:CONCURRENCY_TABLE:END -->

</details>

The separate [protocol and scale scorecard](../bench/acr/proto_bench/README.md) records **155 checksum-verified samples** across ten workloads. The HTTP/3 showcase is Alien-only and has no rank.

- **HTTPS keep-alive:** **237,954.43 req/s** (**1.58x** Go).
- **Resumed TLS 1.3:** **5,816.82 req/s** (**1.50x** Go), including each language's native client.
- **Raft:** **83,076.82 commits/s** (**1.33x** Go) for three in-process replicas.
- **500,000 live actors:** **663.38 ms** total wall time (**1.57x** faster than Node.js).
- **500,000 live actors, peak memory:** **0.63 KiB/actor** (**2.21x** less than Node.js).

---

## 5. Alien-ML Benchmarks (vs. PyTorch & Quantized Inference)

Measured CPU training, fused kernel, and quantized LLM inference benchmarks for Alien-ML (`ml`) compared against PyTorch MKL and across `FP32`/`Q8_0`/`Q8_VNNI`/`Q4_G32` decode modes.

- **Memory metric note**: Alien-ML `peak_bytes` is the daemon tensor-pool peak, whereas PyTorch reports full-process RSS.
- **Docs & runners**: [Alien-ML User Guide](ML-GUIDE.md), [`bench/ml/results.json`](../bench/ml/results.json), [`bench/ml/run_bench.aln`](../bench/ml/run_bench.aln), and [`bench/ml/bench_infer.aln`](../bench/ml/bench_infer.aln).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-1-light.svg"><img src="assets/bench/ml-1-light.svg" alt="Alien-ML vs PyTorch CPU: Core Ops and Training (ms)" width="390"></picture>
</p>

<!-- BENCH:ML_BENCH_SUMMARY:START -->
- **Graph compile (AMD EPYC-Genoa Processor, 8 threads, 0 leaked handles):** Compiles graph plans **695x–14,590x faster** than PyTorch `2.15.0+cpu` (**0.031–0.117 ms** vs 52.8–1,711 ms).
- **GEMM & fused blocks:** Runs `256x256` GEMM **2.45x faster** (**1,024 GF/s** vs 417 GF/s) and fused RMSNorm+GELU **2.19x faster** (**0.014 ms** vs 0.030 ms).
- **Training & KV decode:** Runs MiniGPT training step **3.01x faster** (**1.45 ms** vs 4.37 ms) and GPT-2 KV decode **2.79x faster** (**0.098 ms/tok** vs 0.275 ms/tok).
<!-- BENCH:ML_BENCH_SUMMARY:END -->

<details>
<summary>Full Alien-ML CPU & quantized inference tables</summary>

<!-- BENCH:ML_BENCH_TABLE:START -->
#### Alien-ML vs. PyTorch (`2.15.0+cpu`) (CPU Training, Fusion & Graph Compilation)

- **`gemm_f32_256` (single):**
  - **Alien-ML:** **0.033 ms (1024 GF/s)**
  - **PyTorch (`2.15.0+cpu`):** 0.080 ms (417 GF/s)
  - **Comparison:** **2.45x faster single**
  - **Alien-ML tensor-pool peak:** 6.00 MiB
  - **PyTorch process RSS:** 240.9 MiB
- **`gemm_f32_256` (batch-8):**
  - **Alien-ML:** **0.201 ms (1338 GF/s)**
  - **PyTorch (`2.15.0+cpu`):** 0.464 ms (578 GF/s)
  - **Comparison:** **2.31x faster batch-8**
  - **Alien-ML tensor-pool peak:** 6.00 MiB
  - **PyTorch process RSS:** 240.9 MiB
- **`fused_rmsnorm_gelu_block` (eager, unfused):**
  - **Alien-ML:** **0.054 ms**
  - **PyTorch (`2.15.0+cpu`):** 0.110 ms
  - **Comparison:** **2.05x faster eager**
  - **Alien-ML tensor-pool peak:** 0.44 MiB
  - **PyTorch process RSS:** 409.0 MiB
- **`fused_rmsnorm_gelu_block` (fused):**
  - **Alien-ML:** **0.014 ms** (29 -> 1 launches)
  - **PyTorch (`2.15.0+cpu`):** 0.030 ms
  - **Comparison:** **2.19x faster fused**
  - **Alien-ML tensor-pool peak:** 0.44 MiB
  - **PyTorch process RSS:** 409.0 MiB
- **`fused_rmsnorm_gelu_block` (graph compile):**
  - **Alien-ML:** **0.117 ms**
  - **PyTorch (`2.15.0+cpu`):** 1,711 ms
  - **Comparison:** **14,590x faster**
  - **Alien-ML tensor-pool peak:** 0.44 MiB
  - **PyTorch process RSS:** 409.0 MiB
- **`cold_compile_plan` (1st):**
  - **Alien-ML:** **0.086 ms**
  - **PyTorch (`2.15.0+cpu`):** 59.6 ms
  - **Comparison:** **695x faster**
  - **Alien-ML tensor-pool peak:** 0 B
  - **PyTorch process RSS:** 414.3 MiB
- **`cold_compile_plan` (median):**
  - **Alien-ML:** **0.031 ms**
  - **PyTorch (`2.15.0+cpu`):** 52.8 ms
  - **Comparison:** **1,686x faster**
  - **Alien-ML tensor-pool peak:** 0 B
  - **PyTorch process RSS:** 414.3 MiB
- **`gpt2_kv_decode` (16 tok):**
  - **Alien-ML:** **0.098 ms/tok (10,154 tok/s)**
  - **PyTorch (`2.15.0+cpu`):** 0.275 ms/tok (3,634 tok/s)
  - **Comparison:** **2.79x faster** (1.57x vs recompute)
  - **Alien-ML tensor-pool peak:** 0.51 MiB
  - **PyTorch process RSS:** 409.0 MiB
- **`minigpt_step_small` (64 tok/step):**
  - **Alien-ML:** **1.45 ms (44,078 tok/s)**
  - **PyTorch (`2.15.0+cpu`):** 4.37 ms (14,635 tok/s)
  - **Comparison:** **3.01x faster**
  - **Alien-ML tensor-pool peak:** 2.63 MiB
  - **PyTorch process RSS:** 320.4 MiB

*Memory note: `Alien-ML tensor-pool peak` measures the daemon tensor-pool allocator peak, while `PyTorch process RSS` measures full-process `ru_maxrss`; they measure different quantities and are not a like-for-like comparison.*

#### Alien-ML Quantized Inference, Radix Prefix Cache & CoW Fork (`llama`, 2L / `d=128`)

- **FP32:**
  - **Metric:** 0.14 ms TTFT / 0.03 ms TPOT (29,215 tok/s)
  - **Storage / Speedup:** 1,152 KiB (1.00x)
  - **Notes:** Baseline weights
- **Q8_0:**
  - **Metric:** 0.16 ms TTFT / 0.03 ms TPOT (36,326 tok/s)
  - **Storage / Speedup:** 296 KiB (3.89x)
  - **Notes:** 74% smaller linear weights
- **Q8_VNNI:**
  - **Metric:** 0.11 ms TTFT / 0.02 ms TPOT (**45,320 tok/s**)
  - **Storage / Speedup:** 296 KiB (3.89x)
  - **Notes:** AVX-512 VNNI int8 path
- **Q4_G32:**
  - **Metric:** 0.15 ms TTFT / 0.03 ms TPOT (33,845 tok/s)
  - **Storage / Speedup:** **180 KiB (6.40x)**
  - **Notes:** 84% smaller linear weights
- **Radix Prefix Cache (32-tok prefix):**
  - **Metric:** 0.62 ms cold -> **0.08 ms** warm TTFT
  - **Storage / Speedup:** **8.12x faster**
  - **Notes:** 88% lower warm TTFT
- **CoW Fork Rollouts (4x8 tok, 23 shared):**
  - **Metric:** 1.51 ms indep -> **1.08 ms** fork
  - **Storage / Speedup:** **1.39x faster**
  - **Notes:** Copy-on-write KV sharing
- **Speculative Decode (Q4 draft `k=4` -> FP32):**
  - **Metric:** 1.27 ms vs **0.76 ms** FP32 ref (12 tok)
  - **Storage / Speedup:** 0.60x
  - **Notes:** Exact speculative-decode parity verified

*Host: `AMD EPYC-Genoa Processor` (`8` threads, median of `20` runs, commit `6c67009c2`); peak inference tensor pool: `6.94 MiB`; active handles after all benchmarks: `0` (0 leaks).*
<!-- BENCH:ML_BENCH_TABLE:END -->

</details>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-inf-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-inf-1-light.svg"><img src="assets/bench/ml-inf-1-light.svg" alt="Alien-ML Quantized Decode by Mode" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-inf-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-inf-2-light.svg"><img src="assets/bench/ml-inf-2-light.svg" alt="Alien-ML Quantized Weights, Prefix Cache and CoW Fork" width="390"></picture>
</p>

<!-- BENCH:ML_INFER_SUMMARY:START -->
On `AMD EPYC-Genoa Processor` (`8` threads, median of `5` trials per mode, `0` leaked handles), in quantized inference (Alien-only settings), Alien-ML shrinks linear weights by **6.4x** with `Q4_G32` (`180 KiB` vs `1,152 KiB`), accelerates warm TTFT by **8.12x** with radix prefix caching (`0.08` vs `0.62 ms`), and speeds up CoW fork rollouts by **1.39x** (`1.08` vs `1.51 ms`).
<!-- BENCH:ML_INFER_SUMMARY:END -->

### 5.1 NVIDIA A100-80GB 60-Cell Llama-3 Inference Scorecard

Measured on `NVIDIA A100-SXM4-80GB` (`sm_80`, TF32 disabled, 3 independent processes per arm, median with `[min, max]` interval overlap / `<3%` tie rule; raw JSON: [`bench/ml/results_a100_infer.json`](../bench/ml/results_a100_infer.json)).

Baseline: PyTorch `2.17.0a0` `gpt-fast` (`torch.compile` + explicit CUDA Graphs + Triton `3.8.0` + FlashAttn-2 + cuBLAS `13.5.1`).

- **Overall 60-cell scorecard:** **53 Alien wins / 7 ties / 0 PyTorch wins**.
- **By phase:**
  - Decode: **35 wins / 1 tie / 0 losses**
  - Prefill: **18 wins / 6 ties / 0 losses**
- **By precision:**
  - `W8A16`: **15 wins / 0 ties / 0 losses**
  - `W4A16`: **15 wins / 0 ties / 0 losses**
  - `BF16`: **13 wins / 2 ties / 0 losses**
  - Strict IEEE `FP32`: **10 wins / 5 ties / 0 losses**
- **Correctness & memory:** **7/7** numerical parity cases PASS (`f32`/`bf16`/`w8a16`/`w4a16` on `1B`, `f32`/`bf16` on `3B`, `bf16` on `8B`, all non-tie top-1 exact, `active_handles == 0` across all 3 runs).

<details>
<summary>Full 60-cell NVIDIA A100-80GB Llama-3 inference table</summary>

- **Llama-3 1B `BF16`:**
  - **Prefill `S=128` (ms):** 2.89 vs 3.13 (1.08x tie)
  - **Prefill `S=512` (ms):** **6.06** vs 7.13 (**1.18x**)
  - **Decode `B=1` (ms/tok):** **2.07** vs 2.66 (**1.28x**)
  - **Decode `B=8` (ms/step):** **2.62** vs 2.82 (**1.08x**)
  - **Decode `B=32` (ms/step):** **2.69** vs 3.19 (**1.19x**)
- **Llama-3 1B `W8A16`:**
  - **Prefill `S=128` (ms):** **4.70** vs 8.83 (**1.88x**)
  - **Prefill `S=512` (ms):** **11.06** vs 12.42 (**1.12x**)
  - **Decode `B=1` (ms/tok):** **1.71** vs 2.31 (**1.35x**)
  - **Decode `B=8` (ms/step):** **1.95** vs 2.37 (**1.21x**)
  - **Decode `B=32` (ms/step):** **2.71** vs 3.36 (**1.24x**)
- **Llama-3 1B `W4A16`:**
  - **Prefill `S=128` (ms):** **4.75** vs 14.80 (**3.12x**)
  - **Prefill `S=512` (ms):** **15.30** vs 55.97 (**3.66x**)
  - **Decode `B=1` (ms/tok):** **1.38** vs 1.64 (**1.19x**)
  - **Decode `B=8` (ms/step):** **2.05** vs 2.50 (**1.22x**)
  - **Decode `B=32` (ms/step):** **2.77** vs 6.10 (**2.20x**)
- **Llama-3 1B `FP32`:**
  - **Prefill `S=128` (ms):** 18.05 vs 18.16 (1.01x tie)
  - **Prefill `S=512` (ms):** **60.74** vs 62.73 (**1.03x**)
  - **Decode `B=1` (ms/tok):** **3.87** vs 4.36 (**1.13x**)
  - **Decode `B=8` (ms/step):** **6.41** vs 7.94 (**1.24x**)
  - **Decode `B=32` (ms/step):** **7.22** vs 10.49 (**1.45x**)
- **Llama-3 3B `BF16`:**
  - **Prefill `S=128` (ms):** **6.63** vs 7.32 (**1.10x**)
  - **Prefill `S=512` (ms):** **15.14** vs 15.76 (**1.04x**)
  - **Decode `B=1` (ms/tok):** **4.86** vs 5.77 (**1.19x**)
  - **Decode `B=8` (ms/step):** **5.85** vs 6.27 (**1.07x**)
  - **Decode `B=32` (ms/step):** **6.06** vs 6.95 (**1.15x**)
- **Llama-3 3B `W8A16`:**
  - **Prefill `S=128` (ms):** **10.62** vs 20.22 (**1.90x**)
  - **Prefill `S=512` (ms):** **25.98** vs 30.35 (**1.17x**)
  - **Decode `B=1` (ms/tok):** **3.56** vs 4.66 (**1.31x**)
  - **Decode `B=8` (ms/step):** **3.92** vs 4.93 (**1.26x**)
  - **Decode `B=32` (ms/step):** **5.74** vs 6.89 (**1.20x**)
- **Llama-3 3B `W4A16`:**
  - **Prefill `S=128` (ms):** **11.06** vs 41.19 (**3.72x**)
  - **Prefill `S=512` (ms):** **39.24** vs 159.17 (**4.06x**)
  - **Decode `B=1` (ms/tok):** **2.69** vs 3.32 (**1.23x**)
  - **Decode `B=8` (ms/step):** **3.99** vs 5.76 (**1.45x**)
  - **Decode `B=32` (ms/step):** **5.95** vs 12.51 (**2.10x**)
- **Llama-3 3B `FP32`:**
  - **Prefill `S=128` (ms):** 46.60 vs 47.70 (1.02x tie)
  - **Prefill `S=512` (ms):** 175.19 vs 173.77 (0.99x tie)
  - **Decode `B=1` (ms/tok):** **9.17** vs 10.08 (**1.10x**)
  - **Decode `B=8` (ms/step):** **15.51** vs 16.88 (**1.09x**)
  - **Decode `B=32` (ms/step):** **17.36** vs 23.21 (**1.34x**)
- **Llama-3 8B `BF16`:**
  - **Prefill `S=128` (ms):** **13.80** vs 15.53 (**1.12x**)
  - **Prefill `S=512` (ms):** **33.52** vs 34.62 (**1.03x**)
  - **Decode `B=1` (ms/tok):** **10.04** vs 11.24 (**1.12x**)
  - **Decode `B=8` (ms/step):** 11.05 vs 11.00 (0.99x tie)
  - **Decode `B=32` (ms/step):** **12.04** vs 13.31 (**1.10x**)
- **Llama-3 8B `W8A16`:**
  - **Prefill `S=128` (ms):** **22.11** vs 48.29 (**2.18x**)
  - **Prefill `S=512` (ms):** **59.83** vs 69.20 (**1.16x**)
  - **Decode `B=1` (ms/tok):** **6.43** vs 8.62 (**1.34x**)
  - **Decode `B=8` (ms/step):** **7.45** vs 8.88 (**1.19x**)
  - **Decode `B=32` (ms/step):** **10.09** vs 11.21 (**1.11x**)
- **Llama-3 8B `W4A16`:**
  - **Prefill `S=128` (ms):** **24.66** vs 99.94 (**4.05x**)
  - **Prefill `S=512` (ms):** **93.22** vs 389.82 (**4.18x**)
  - **Decode `B=1` (ms/tok):** **4.88** vs 6.02 (**1.24x**)
  - **Decode `B=8` (ms/step):** **7.05** vs 10.16 (**1.44x**)
  - **Decode `B=32` (ms/step):** **10.60** vs 27.63 (**2.61x**)
- **Llama-3 8B `FP32`:**
  - **Prefill `S=128` (ms):** 111.61 vs 110.92 (0.99x tie)
  - **Prefill `S=512` (ms):** 420.89 vs 417.41 (0.99x tie)
  - **Decode `B=1` (ms/tok):** **19.92** vs 20.67 (**1.04x**)
  - **Decode `B=8` (ms/step):** **32.67** vs 35.29 (**1.08x**)
  - **Decode `B=32` (ms/step):** **37.07** vs 45.75 (**1.23x**)

</details>

- **Tie band**: All 7 inference ties (`1B BF16 S=128`, `1B FP32 S=128`, `3B FP32 S=128/S=512`, `8B BF16 B=8`, `8B FP32 S=128/S=512`) fall within the 3% / overlapping-interval tie band.
- **Single-GPU A100-80GB LLM pre-training** ([`bench/ml/results_a100_train.json`](../bench/ml/results_a100_train.json), **8/8 parity-verified wins**, `24/24` fresh-process reps PASS vs PyTorch `2.15.0+cu132` `torch.compile max-autotune-no-cudagraphs` + CUDA Graph + FlashAttention-2 + fused AdamW):
  - **`gpt-f32` (strict IEEE FP32, `3/3` exact 5-step reps PASS):** **126.48 ms** (`83.1%` MFU) vs `127.64 ms` (**1.009x**, 5-step grad cosine `1.00000000`, gnorm self-consistency `<= 2.1e-7`).
  - **`gpt-bf16`:** **15.55 ms** (`42.3%` MFU) vs `16.94 ms` (**1.089x**).
  - **`350m-b4`:** **36.46 ms** (`38.2%` MFU) vs `41.75 ms` (**1.145x**).
  - **`350m-b8`:** **62.27 ms** (`44.7%` MFU) vs `68.34 ms` (**1.097x**).
  - **`1b-v32k` (ckpt):** **64.91 ms** (`32.0%` MFU) vs `81.18 ms` (**1.251x**).
  - **`1b-v128k` (ckpt):** **78.22 ms** (`31.5%` MFU) vs `97.70 ms` (**1.249x**).
  - **`8b-block`:** **44.83 ms** (`32.7%` MFU) vs `56.22 ms` (**1.254x**).
  - **`8b-4layer`:** **76.66 ms** (`36.1%` MFU) vs `96.74 ms` (**1.262x**).
  - **BF16 2-pillar 5-step parity (`21/21` reps PASS):**
    - Closed-loop 5-step relative loss diff `<= 0.085%`; step-1 FP64-gold error matches PyTorch within `2.0%` (`0.958x-1.020x` PyTorch error); closed-loop step-5 grads gated on `gpt-bf16`/`8b-block` (`1.50%-2.15%`).
    - Matched-state step-5 replay from PyTorch's step-4 state (with live unzeroed sparse-embed carry-over): relative loss diff `<= 7.1e-5`, grad cosine `0.99981-0.99999`, single-step update rel-L2 `0.84%-2.10%`.
    - Self-consistency across all 21 reps: grad-norm self-consistency `<= 2.2e-6`, exact FP64 AdamW self-consistency `<= 3.21e-8` params and `<= 6.22e-6` update.

### 5.2 192-vCPU AMD EPYC-Genoa Scale LLM Inference Scorecard

Measured on a 192-vCPU AMD EPYC-Genoa CPU host across Llama-3.2 `1B` and `3B` at `8` and `16` threads (prompt length `32`, `16` generated tokens, `5` reps, full-vocab `128,256` `FP32` and `BF16` parity PASS across all 4 presets; raw JSON: [`bench/ml/results_scale.json`](../bench/ml/results_scale.json)).

- **Overall 144-cell same-precision scorecard**: **140 / 144 Alien wins (`97.2%`)** against PyTorch oneDNN and `torch.compile`.
- **100% clean sweeps**: All `BF16` cells (`40/40`), all `Q8_VNNI` cells (`24/24`), all `Q4_G32` cells (`16/16`), and all `B=4` continuous-batching cells (`32/32`).

<details>
<summary>Full 192-vCPU AMD EPYC-Genoa scale LLM inference table</summary>

- **1B 8T:**
  - **`BF16` B=1 TTFT:** **36.24 ms** vs 66.45 ms oneDNN (**1.83x**)
  - **`BF16` B=1 TPOT:** **20.05 ms** vs 22.58 ms oneDNN (**1.13x**)
  - **`Q8_VNNI` B=1 TTFT / TPOT:** **32.31** / **21.27 ms** vs 48.20 / 24.04 ms (`int8_onednn_head`)
  - **`Q4_G32` B=1 TTFT / TPOT:** **31.04** / **16.88 ms** (59.2 tok/s)
  - **`B=4` Continuous Batch `BF16`:** **179.1 tok/s** vs 92.8 (**1.93x**)
  - **`B=4` Continuous Batch `INT8`:** **181.4 tok/s** vs 136.9 (**1.33x**)
- **1B 16T:**
  - **`BF16` B=1 TTFT:** **26.05 ms** vs 41.96 ms compile (**1.61x**)
  - **`BF16` B=1 TPOT:** **17.45 ms** vs 18.71 ms eager (**1.07x**)
  - **`Q8_VNNI` B=1 TTFT / TPOT:** **25.78** / **17.62 ms** vs 36.25 / 18.34 ms (`int8_onednn_head`)
  - **`Q4_G32` B=1 TTFT / TPOT:** **21.32** / **14.29 ms** (70.0 tok/s)
  - **`B=4` Continuous Batch `BF16`:** **242.0 tok/s** vs 123.8 (**1.95x**)
  - **`B=4` Continuous Batch `INT8`:** **244.3 tok/s** vs 182.6 (**1.34x**)
- **3B 8T:**
  - **`BF16` B=1 TTFT:** **89.84 ms** vs 165.22 ms compile (**1.84x**)
  - **`BF16` B=1 TPOT:** **38.18 ms** vs 55.29 ms oneDNN (**1.45x**)
  - **`Q8_VNNI` B=1 TTFT / TPOT:** **64.28** / **30.60 ms** vs 100.60 / 43.33 ms (`int8_onednn_head`)
  - **`Q4_G32` B=1 TTFT / TPOT:** **67.98** / **33.12 ms** (30.2 tok/s)
  - **`B=4` Continuous Batch `BF16`:** **71.1 tok/s** vs 38.9 (**1.83x**)
  - **`B=4` Continuous Batch `INT8`:** **110.6 tok/s** vs 77.3 (**1.43x**)
- **3B 16T:**
  - **`BF16` B=1 TTFT:** **58.62 ms** vs 98.67 ms compile (**1.68x**)
  - **`BF16` B=1 TPOT:** **35.89 ms** vs 41.96 ms eager (**1.17x**)
  - **`Q8_VNNI` B=1 TTFT / TPOT:** **48.23** / **29.65 ms** vs 78.77 / 36.82 ms (`int8_onednn_head`)
  - **`Q4_G32` B=1 TTFT / TPOT:** **42.44** / **22.43 ms** (44.6 tok/s)
  - **`B=4` Continuous Batch `BF16`:** **97.6 tok/s** vs 56.2 (**1.74x**)
  - **`B=4` Continuous Batch `INT8`:** **125.5 tok/s** vs 97.9 (**1.28x**)

</details>

*Honest accounting of the 4 remaining losses out of 144 cells (`q8_0` is scored against same-precision PyTorch `int8`):*

- **`3B 8T B=1 q8_0` (FP32-activation) TTFT**: `167.48` vs `139.94 ms` PyTorch `int8` (`+19.7%`); Alien `q8_vnni` runs `64.28 ms` (**2.18x** faster than PyTorch `int8` and **1.57x** faster than `int8_onednn_head`).
- **`3B 16T B=1 fp32` TPOT**: `83.46` vs `81.39 ms` `fp32_onednn` (`+2.5%`).
- **`3B 16T` continuous-batch `B=1 fp32` step**: `76.36` vs `72.17 ms` (`+5.8%`).
- **`1B 16T` continuous-batch `B=1 fp32` step**: `32.57` vs `28.87 ms` (`+12.8%` step latency / `-11.3%` throughput).

### 5.3 Multi-GPU (4xA100-40GB PCIe) Collectives, TP2/TP4, DP4 FSDP & Zero-Copy DLPack Offload

Measured on `4x NVIDIA A100-SXM4-40GB` over PCIe Gen4 x16 (`PHB`, `BF16`, 3 runs, PyTorch `2.17.0a0` with CUDA Graphs + `symm_mem` `one_shot_all_reduce` + matched `NCCL_P2P_LEVEL`, `active_handles == 0`; raw JSON: [`bench/ml/results_a100_multigpu.json`](../bench/ml/results_a100_multigpu.json)).

- **Small-message `BF16` AllReduce (`<= 512 KB`):**
  - P2P IPC (`W=2`): **1.16x–1.36x** faster than PyTorch `symm_mem` (up to **3.71x** vs NCCL).
  - Host-SHM DDIO (`W=4`): **1.15x–3.19x** faster than `symm_mem` and **2.94x–8.59x** faster than NCCL.
- **Tensor Parallel & Overlapped `DP4` FSDP:**
  - Llama-3 8B `TP2`: **1.07x–1.21x** faster across all 5 cells.
  - Llama-3 8B `TP4`: **1.05x–3.70x** faster across all 5 cells.
  - 16L 1B `DP4` FSDP: **1,081.08** vs **1,086.01 ms** (**1.005x**, full-math parity).
- **Zero-Copy DLPack CPU Offload (`8` threads, 0 copies):**
  - Reward scoring: **1.66x** vs `qint8`, **8.23x** vs `fp32`.
  - Batched TBE prep: **1.18x** (`fp32`) / **1.07x** (`int8`).
  - ANN Top-K: **1.52x** Flat / **4.02x** HNSW.
  - Fused RMSNorm+SwiGLU: **2.16x** compile / **3.01x** eager.

<details>
<summary>Full 4xA100-40GB multi-GPU collectives, TP/FSDP & DLPack offload table</summary>

- **W=2 BF16 AllReduce (P2P IPC):**
  - **Configuration:** `4 KB` / `16 KB`
  - **Alien-ML:** **17.79** / **21.73 us**
  - **PyTorch (`2.17.0a0`):** 22.51 / 29.64 us (`symm_mem`)
  - **Speedup:** **1.27x** / **1.36x**
  - **Notes:** **3.71x** / **3.64x** vs PyTorch NCCL (`65.92` / `79.05 us`)
- **W=2 BF16 AllReduce (P2P IPC):**
  - **Configuration:** `64 KB` / `256 KB`
  - **Alien-ML:** **42.22** / **109.10 us**
  - **PyTorch (`2.17.0a0`):** 53.90 / 126.95 us (`symm_mem`)
  - **Speedup:** **1.28x** / **1.16x**
  - **Notes:** **2.33x** / **1.36x** vs PyTorch NCCL (`98.44` / `147.85 us`)
- **W=4 BF16 AllReduce (SHM DDIO):**
  - **Configuration:** `4 KB` / `16 KB`
  - **Alien-ML:** **37.68** / **47.81 us**
  - **PyTorch (`2.17.0a0`):** 43.45 / 152.67 us (`symm_mem`)
  - **Speedup:** **1.15x** / **3.19x**
  - **Notes:** **8.59x** / **7.17x** vs PyTorch NCCL (`323.80` / `342.58 us`)
- **W=4 BF16 AllReduce (SHM DDIO):**
  - **Configuration:** `64 KB` / `256 KB`
  - **Alien-ML:** **84.55** / **219.66 us**
  - **PyTorch (`2.17.0a0`):** 580.27 / 644.79 us (NCCL)
  - **Speedup:** **6.86x** / **2.94x**
  - **Notes:** Zero-copy Host-SHM DDIO `<= 512 KB`
- **Llama-3 8B `TP2` (`BF16`):**
  - **Configuration:** `B=1` / `B=8` / `B=32`
  - **Alien-ML:** **8.85** / **10.22** / **15.36 ms**
  - **PyTorch (`2.17.0a0`):** 9.72 / 12.32 / 17.94 ms
  - **Speedup:** **1.10x** / **1.21x** / **1.17x**
  - **Notes:** Prefill `S=128`/`S=512`: **1.14x** / **1.07x** (`30.24` / `104.01 ms`)
- **Llama-3 8B `TP4` (`BF16`):**
  - **Configuration:** `B=1` / `B=8` / `B=32`
  - **Alien-ML:** **7.11** / **10.01** / **19.01 ms**
  - **PyTorch (`2.17.0a0`):** 10.72 / 37.04 / 43.18 ms
  - **Speedup:** **1.51x** / **3.70x** / **2.27x**
  - **Notes:** Prefill `S=128`/`S=512`: **1.08x** / **1.05x** (`60.44` / `128.96 ms`)
- **Overlapped `DP4` FSDP (16L 1B):**
  - **Configuration:** `B=2/GPU`, `S=512` (4,096 tok)
  - **Alien-ML:** **1,081.08 ms** (3,788.8 tok/s)
  - **PyTorch (`2.17.0a0`):** 1,086.01 ms (3,771.6 tok/s)
  - **Speedup:** **1.005x**
  - **Notes:** Full-math fwd+bwd parity (`1.2e-6` layer-15 grad sumsq rel diff)
- **DLPack CPU: Reward Scoring:**
  - **Configuration:** `[32,2048] x [2048,2048]^T` (`q8_vnni`)
  - **Alien-ML:** **0.233 ms**
  - **PyTorch (`2.17.0a0`):** 0.386 ms (`qint8`) / 1.917 ms (`fp32`)
  - **Speedup:** **1.66x** / **8.23x**
  - **Notes:** 0 copies, pointer-verified, `8` threads
- **DLPack CPU: Batched TBE Prep:**
  - **Configuration:** `T=28, V=16384, D=64, B=256, L=20`
  - **Alien-ML:** **0.309 ms** (`fp32`) / **0.341 ms** (`int8`)
  - **PyTorch (`2.17.0a0`):** 0.364 ms (fused `embedding_bag`)
  - **Speedup:** **1.18x** / **1.07x**
  - **Notes:** `0.0` max abs diff (`fp32`), `0.0056` rel err (`int8`)
- **DLPack CPU: ANN Top-K:**
  - **Configuration:** `N=50000, D=128, Q=32, K=10`
  - **Alien-ML:** **1.778 ms** (Flat) / **0.672 ms** (HNSW)
  - **PyTorch (`2.17.0a0`):** 2.702 ms (PyTorch exact)
  - **Speedup:** **1.52x** / **4.02x**
  - **Notes:** `0.0` score diff (Flat), `0.9875` recall@10 (HNSW)
- **DLPack CPU: RMSNorm+SwiGLU:**
  - **Configuration:** `[256,2048]` fused `BATCH_INLINE`
  - **Alien-ML:** **0.215 ms**
  - **PyTorch (`2.17.0a0`):** 0.464 ms (`compile`) / 0.649 ms (eager)
  - **Speedup:** **2.16x** / **3.01x**
  - **Notes:** `2e-6` max abs diff, `0` leaked handles

</details>

*Honest note on large NCCL buffers (`> 512 KB`: `1 MB`, `16 MB`, `64 MB`):* both Alien and PyTorch dispatch to NCCL and track closely (`0.963x-1.064x`; Alien leads 5, ties 2, PyTorch leads 11 out of 18 cells).

- PyTorch holds a `<4%` edge on several large NCCL sizes (`11/18` cells; largest delta: `W=4` `1 MB` ReduceScatter at `606.93` vs `584.49 us`, `0.963x`, and `W=4` `1 MB`/`16 MB`/`64 MB` AllReduce at `0.978x-0.984x`).

### 5.4 NVIDIA A100-40GB RecSys & 16-Bit Sequence-Op Benchmarks

Measured on `NVIDIA A100-PG509-200` (`40 GiB`, `sm_80`, TF32 disabled for strict IEEE `FP32`) via in-process direct C FFI over `libalien_ml_rt.so` (zero socket IPC, symmetric `250 ms` GPU boost-clock ramp before timed passes) using cell-wise medians across independent full passes on a quiet GPU (3 passes for the 33 fused/sequence cells, 5 passes for the 10 interleaved `PLAN_RUN` cells) on bit-identical seeded random inputs against the fastest valid PyTorch `2.17.0a0` mode per cell across six modes (`eager`, manual `CUDAGraph` on static buffers, `torch.compile(default)`, `torch.compile(max-autotune-no-cudagraphs)`, `torch.compile(reduce-overhead)`, and `torch.compile(max-autotune-no-cudagraphs)` captured in a manual static `torch.cuda.CUDAGraph`; compile modes that hit Dynamo recompile limits are rejected; multi-pass PyTorch selection takes the per-mode median across passes and then the minimum across valid modes). Sparse MoE evaluates three PyTorch arms: routed sorted dispatch (3 non-graph modes), fixed-capacity `[E, 1280, D]` batched-matmul dispatch (`1.25x` capacity factor, `0` dropped tokens, all 6 modes including `compile+cudagraph`), and dense-masked static-shape dispatch (all 6 modes), taking the fastest valid arm; DLRM sparse-Adagrad train is eager-only because `nonzero()` cannot be graph-captured. Two matched host wall-clock timing protocols are used:
- **33 high-batch fused & 16-bit sequence-op cells:** 3-run median of `15` batched steady-state windows (`K=10` synchronized GPU replays for full models and `K=50` static CUDA-Graph replays for 16-bit sequence ops, with symmetric `250 ms` single-replay GPU boost-clock ramp plus `5` batched `K`-replay warmups on both Alien and PyTorch), verified by live relative L2 parity (`3.29e-8` to `6.27e-7` on forward/single-grad `FP32`, `1.30e-7` to `5.54e-3` on forward/single-grad `BF16`/`F16`, and full-chain 5-gradient parity across `d_x`, `d_w_exp`, `d_w_gate`, `d_w_t0`, `d_w_t1` on MMoE train: `1.57e-3` `FP32`, `1.32e-2` `F16`, `3.69e-2` `BF16`).
- **10 interleaved `PLAN_RUN` cells:** `5` alternating passes of `50` exact per-call synchronized runs on both sides (DLRM sparse-Adagrad train is eager-only because `nonzero()` cannot be graph-captured), verified by max relative error `|a-b|/(1+|b|)` (`7.35e-8` to `6.83e-7`).

Overall across `43` cells (`3.0%` tie rule): **31 Alien wins, 12 ties, 0 PyTorch wins** (**10/10** clean sweep on interleaved `PLAN_RUN`; strictly faster in raw latency on all `43` of `43` cells), with **43/43 live GPU output parity PASS**. Raw JSON: [`bench/ml/results_a100_recsys.json`](../bench/ml/results_a100_recsys.json), merged via [`bench/ml/merge_a100_recsys.aln`](../bench/ml/merge_a100_recsys.aln), charts rebuilt via [`tools/scripts/gen-recsys-svgs.aln`](../tools/scripts/gen-recsys-svgs.aln).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-1-light.svg"><img src="assets/bench/ml-recsys-1-light.svg" alt="A100-40GB: RecSys Infer (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-2-light.svg"><img src="assets/bench/ml-recsys-2-light.svg" alt="A100-40GB: RecSys Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-3-light.svg"><img src="assets/bench/ml-recsys-3-light.svg" alt="A100-40GB: 16-Bit Seq Ops (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-4-light.svg"><img src="assets/bench/ml-recsys-4-light.svg" alt="A100-40GB: Interleaved PLAN_RUN" width="390"></picture>
</p>

- **Interleaved `PLAN_RUN` DLRM & HSTU (`10` Alien wins, `0` ties, `0` PyTorch wins, [`bench/ml/bench_gpu_recsys_inproc.aln`](../bench/ml/bench_gpu_recsys_inproc.aln)):**
  - **DLRM `B=32` (`26` tables x `20k` x `64`):** **62.3 us** (`FP32`, **1.17x** vs `72.9 us` `compile+cudagraph`), **64.4 us** (`INT8`, **1.13x** vs `72.9 us` `compile+cudagraph`), **265.8 us** (train step with sparse row-wise Adagrad, **12.59x** vs `3,345.8 us` PyTorch eager-only).
  - **DLRM `B=256`:** **85.9 us** (`FP32`, **1.21x** vs `104.1 us` `compile+cudagraph`), **85.6 us** (`INT8`, **1.35x** vs `115.1 us` `compile+cudagraph`), **387.6 us** (train step with sparse row-wise Adagrad, **8.69x** vs `3,369.7 us` PyTorch eager-only).
  - **Jagged HSTU (`Dm=128`, `H=2`, `Dh=64`):** **79.8 us** (`B=16 S=32` infer, **1.33x** vs `106.5 us` `compile+cudagraph`) / **230.8 us** (train, **1.42x** vs `327.1 us` `compile+cudagraph`); **318.8 us** (`B=64 S=128` infer, **1.37x** vs `437.6 us` `compile+cudagraph`) / **928.3 us** (train, **1.31x** vs `1,217.5 us` `compile+cudagraph`).
- **High-Batch (`B=4096`) Fused RecSys vs Best-of-6 PyTorch ([`bench/ml/bench_a100_recsys_inproc.aln`](../bench/ml/bench_a100_recsys_inproc.aln)):**
  - **DLRM Fused (`6` Alien wins, `0` ties, `0` PyTorch wins, `26` tables, `D=64`):** **174.5 us** `BF16` infer (**1.81x** vs `315.0 us` `compile+cudagraph`), **169.2 us** `F16` infer (**1.85x** vs `313.3 us`), **484.4 us** strict-`FP32` infer (**2.40x** vs `1,164.0 us`), **320.2 us** `BF16` train (**2.78x** vs `889.2 us`), **319.3 us** `F16` train (**1.22x** vs `389.9 us`), and **1,166.3 us** strict-`FP32` train (**1.15x** vs `1,345.7 us`).
  - **DCN-V2 Fused (`4` Alien wins, `2` ties, `0` PyTorch wins, `D=512`, `L=4`):** **563.9 us** strict-`FP32` infer (**1.05x** vs `590.8 us`), **1,734.7 us** strict-`FP32` train with `D->1` head + BCE (**1.11x** vs `1,923.8 us`), **78.6 us** `BF16` infer (**1.03x** vs `81.2 us`), **240.7 us** `BF16` train (**1.09x** vs `261.2 us`), plus two ties faster in raw latency on `F16` infer (`79.5` vs `81.0 us`, `1.02x`) and params-only `F16` train (`247.5` vs `251.7 us`, `1.02x`).
  - **MMoE Packed Fused (`4` Alien wins, `2` ties, `0` PyTorch wins, `D_in=1024`, `E=8`, `T=4`):**
    - Alien leads strict-`FP32` infer (**2,258.8** vs `2,363.0 us`, **1.05x**), `BF16` infer (**243.2** vs `251.1 us`, **1.03x**), `BF16` train (**789.5** vs `818.9 us`, **1.04x**), and `F16` train (**778.2** vs `822.4 us`, **1.06x**).
    - Faster in raw latency on the two remaining ties (`6,973.2` vs `7,133.9 us` `FP32` train `1.02x`, `248.9` vs `254.1 us` `F16` infer `1.02x`), with full-chain parity verified across all 5 output gradients (`d_x`, `d_w_exp`, `d_w_gate`, `d_w_t0`, `d_w_t1`).
  - **Jagged HSTU Stack (`2` Alien wins, `0` PyTorch wins, `B=64`, `S=128`, `L=4`, `Dm=256`):** Alien leads both `BF16` (**311.6 us**, **1.22x** vs `379.0 us` `compile+cudagraph`) and strict-`FP32` (**1,777.4 us**, **1.10x** vs `1,953.6 us` `compile+cudagraph`) using strided-QKVU Flash-HSTU and fused warp Gate-LN.
  - **Sparse MoE v2 (`3` Alien wins, `0` ties, `0` PyTorch wins, `T=4096`, `E=8`, `K=2`, `SwiGLU` infer):** Against all three PyTorch Sparse MoE arms (routed sorted dispatch, fixed-capacity `[E, 1280, D]` batched-matmul dispatch with `0` dropped tokens across all 6 modes including `compile+cudagraph`, and dense-masked static-shape dispatch) on identical seeded random router logits with symmetric 250 ms boost-clock warmup, count-skipping Sparse MoE v2 leads all three dtypes: strict-`FP32` (**1,563.9 us**, **1.22x** vs `1,908.6 us` `torch.compile(default)(cap-padded)`), `BF16` (**198.0 us**, **1.33x** vs `263.6 us` `compile+cudagraph(cap-padded)`), and `F16` (**202.6 us**, **1.29x** vs `261.4 us` `compile+cudagraph(cap-padded)`).
- **16-Bit Sequence Ops (`[65536, 384]`, `BF16` & `F16`, `2` Alien wins, `8` ties, `0` PyTorch wins):**
  - Static CUDA-Graph replays (`K=50`) vs best-of-6 PyTorch (`compile+cudagraph`): Alien leads `ln_dwdb` (**79.55 / 79.54 us**, **1.17x / 1.17x** vs `92.84 / 93.16 us`).
  - All eight `seq_*` ties sit at the verified **90%-100% A100 STREAM HBM2 physical bandwidth ceiling** while staying faster in raw latency: `colsum` (`41.67 / 41.65` vs `42.30 / 42.38 us`, `1.02x`), `ln_fwd` (`76.83 / 76.71` vs `78.10 / 78.68 us`, `1.02x-1.03x`), `bar_silu` (`114.74 / 114.61` vs `115.37 / 115.39 us`, `1.01x`), and `ams_silu` (`148.61 / 148.62` vs `149.64 / 149.55 us`, `1.01x`).
- **Correctness:** All `43/43` cells pass live GPU output parity against PyTorch on bit-identical seeded random inputs (`7.35e-8` to `6.83e-7` max relative error `|a-b|/(1+|b|)` on the `10` interleaved cells; `3.29e-8` to `6.27e-7` relative L2 on forward/single-grad fused `FP32`, `1.30e-7` to `5.54e-3` on forward/single-grad fused `BF16`/`F16`, and `1.57e-3` `FP32` / `1.32e-2` `F16` / `3.69e-2` `BF16` worst-case across all 5 full-chain MMoE training gradients).

### 5.5 Multi-GPU 70B Live Serving, RL, Speculative Decoding, Sparse MoE (EP=4/EP=8) & Multimodal Scorecards

- **2x NVIDIA H100 80GB HBM3 NV18 (`sm_90a`, Hopper 3-WG Persistent FA3, 70B TP2 & 8B FSDP2 vs PyTorch `2.11.0+cu128` + Triton `3.6.0` + NCCL `2.28.9`; [`results_msl_2xh100_sm90a_oss.json`](../bench/ml/results_msl_2xh100_sm90a_oss.json)):**
  - Persistent Hopper FA3 (`D=128`, `H=32 / H_kv=8`, shared random weights): peaks at **665.4 TFLOPS** `BF16` (**1.06x** full / **1.07x** causal at `S=16384`; **1.03x / 1.01x** at `S=8192`) and **750.5 TFLOPS** `FP8` (**1.19x** full / **1.26x** causal at `S=16384`; **1.20x-1.21x** at `S=8192`). PyTorch SDPA leads `S=2048` (`0.96x-0.97x` BF16, `0.90x-0.95x` FP8).
  - Dense GEMM, Grouped GEMM & fused ops (`sm_90a`): Persistent Grouped GEMM hits `600.2-823.2 TF` BF16 (`0.90x-0.97x`) and `1,169.2-1,381.0 TF` FP8 (`0.95x-1.01x`, leading `G1` FP8); cuBLASLt dense GEMM ranges `0.95x-1.00x` `BF16` and `0.98x-1.07x` `FP8` (peaking **1,330.5 TF**, **1.07x** at `8192^3`, PyTorch leads `8192^3` BF16 `0.95x`); decode GEMV hits **3.03 TB/s** (**1.04x**) and SwiGLU ties (`1.00x`), while PyTorch leads `residual_rmsnorm` (`0.94x`).
  - 70B TP2 NV18 decode (`BF16 cos 0.99994`, **0** PyTorch wins across all 6 configs): `BF16` **26.11 ms** `B=1` (`38.30 tok/s`, **1.25x**), **28.70 ms** `B=8` (`278.8 tok/s`, **1.15x**), and **29.43 ms** `B=32` (`1,087.3 tok/s`, **1.18x**); `FP8` **16.24 ms** `B=1` (`61.57 tok/s`, **1.29x**), **17.35 ms** `B=8` (`461.0 tok/s`, **1.23x**), and **19.03 ms** `B=32` (`1,681.8 tok/s`, **1.21x**); `W4A16` **12.92 ms** `B=1` (`77.43 tok/s`) / **16.84 ms** `B=8` (`475.1 tok/s`).
  - 70B TP2 NV18 prefill (`cos 0.99936-0.99995`, **0** PyTorch wins): `BF16` **69.47 ms** `S=512` (**1.04x**) and **255.49 ms** `S=2048` (**1.02x**, `565.9 TF/gpu`); `FP8` **43.83 ms** `S=512` (**1.07x**, `824.7 TF/gpu`) and **156.31 ms** `S=2048` (**1.03x**, **925.0 TF/gpu**).
  - 8B `32L` FSDP2 NV18 training (`fwd cos 0.99996`, `grad cos 0.99998`, **0** PyTorch wins across all 4 cells): `BF16` **226.1 ms** `S=2048` (**1.21x**, `379.4 TF/gpu`) and **406.2 ms** `S=4096` (**1.04x**, `422.3 TF/gpu`); `FP8` **216.7 ms** `S=2048` (**1.22x**, `395.9 TF/gpu`) and **384.4 ms** `S=4096` (**1.04x**, **446.2 TF/gpu**).
- **4x NVIDIA B300 277 GiB HBM3e NVLink-5 + Grace aarch64 (`sm_103`, matched random inputs, PyTorch `2.9.0.dev20250828+cu130` (Inductor + CUDA Graphs + cuDNN `9.12`) + NCCL `2.27.7`; [`results_msl_4xgb300_blackwell_oss.json`](../bench/ml/results_msl_4xgb300_blackwell_oss.json)):**
  - Overall (**1.28x** / `1.2813x` raw and fast-NCCL-normalized geomean over **38** scored cells on a fast `21.5-24.1 us` NCCL host, `3` timed trials/cell, `0` leaked Alien handles):
    - **32/38** scored median wins (+ **1/1** unscored `1.170x` 2-CTA `FP8` FA4 win) and **30/38** separated wins: **15/15** serving (`1.28x-2.81x`), **4/4** NVLink-5 all-reduce (`1.05x-1.45x` vs `21.5-24.1 us` NCCL), **6/6** FP4 GEMMs/GEMV, `BF16 8192^3`, `BF16` FA4 `S=8192`, `3/4` training.
    - **4/4** default DP4/CP4 training median wins (`1.003x-1.81x`: `3/4` separated + `128K` overlapping `1,072.9` vs `1,076.0 ms`) AND **4/4** lower peak VRAM than PyTorch by default (`-59.34 / -0.61 / -3.31 / -1.70 GiB` with zero env vars).
    - **5/38** overlapping parity cells (`0.991x-1.021x`): `BF16` `8192x28672` (`1.021x`), `128K` CP4 train (`1.003x`), `FP8` `4096^3` (`0.994x`), `FP8` `8192x28672` (`0.993x`), and `BF16` FA4 `S=32768` (`0.991x`).
    - **0** step-time/throughput or default-VRAM Active WIP across all scored serving (`15/15`), collective (`4/4`), default training (`4/4`), and unscored FP8 attention (`1.170x`) cells.
    - Active WIP (microkernels): **3** separated PyTorch leads (`BF16` `4096^3` `0.998x` / `0.15 us`, `FP8` `8192^3` `0.989x` / `3.1 us`, `BF16` FA4 `S=2048` `0.996x` / `0.5 us`) plus `3` overlapping median deficits (`0.991x-0.994x`).
  - Method:
    - Bit-identical `FILL_RAND` inputs, symmetric `2.5 s` post-capture settle before roofline GEMMs, 4 ms adaptive wall-clock SHM spin (short-circuiting on expired deadlines), native aarch64 Alien-ML vs PyTorch `2.9.0.dev20250828+cu130` (Inductor + CUDA Graphs + `CUDNN_ATTENTION`) + NCCL `2.27.7`.
    - Native Blackwell 2-CTA `cta_group::2` FA4 BF16 (`512` Q-rows/cluster, `6K/4V` TMA) & native `E4M3 FP8` `tcgen05.mma.cta_group::2.kind::f8f6f4` fwd (`8K/8V` half-K/V TMA with `64B` V swizzle, `(s - m) * scale_log2`, `165,888 B` SMEM, `0 B` spill) + 3-WG zero-stall SS-dK `128x32` DB TMA-reduce bwd (`159`/`161` regs, `0 B` spill).
    - Zero-copy Ring-CP4 with compact zero-GEMM activation retention (aliasing lifetime-disjoint scratch), budgeted `a1` layer retention via unanimous `world-pg` `seq=4999` prefix-indicator consensus + pre-allocated `seq=4998` commit votes, fail-closed quiescence + LIFO teardown, and `ALIEN_ML_CP_AC=0/1` overrides.
    - NVSwitch-5 direct PTX `multimem` (`1/4/16/32` CTAs x `1024` threads, bounded `32`-replay chunked graph pipelining with host progress watchdog, `512 KiB` threshold), and 2-layer shared-weight CP4 parity (step-0 loss `7.0258` vs `7.0257`, step-1 loss `7.0397` vs `7.0397`, step-1 grad-norm `2.5164` vs `2.5165`, `loaded_master_params=true`).
  - Roofline GEMM (`4096^3` to `8192x28672x8192`, cuBLASLt up to 64-candidate autotuning, low-TDP top-8 screen for `> 5e11` FLOPs, symmetric `2.5 s` settle):
    - `BF16` (`0.998x-1.021x`): `4096^3` `1,805 TF` (`0.998x` separated, `+0.15 us`, Active WIP), `8192^3` **1,956 TF** (`1.017x` separated win), `8192x28672` **1,853 TF** (`1.021x` parity).
    - `FP8` (`0.989x-0.994x`): `4096^3` `3,357 TF` (`0.994x` parity, Active WIP), `8192^3` `3,769 TF` (`0.989x` separated, Active WIP), `8192x28672` `3,668 TF` (`0.993x` parity, Active WIP).
    - `NVFP4` **3/3** separated wins (**1.004x-1.066x**): `4096^3` **5,122 TF** (`1.066x`), `8192^3` **7,406 TF** (`1.004x`), `8192x28672` peak **7,960 TF** (`1.023x`).
    - `MXFP4` (UE8M0 re-encoded to NVFP4) **2/2** separated wins (**1.009x-1.024x**): `8192^3` **7,274 TF** (`1.009x`), `8192x28672` peak **7,731 TF** (`1.024x`).
  - M=1 NVFP4 GEMV (`28672x8192`, tcgen05 padded to `M=16`): **0.0328 ms** (`4.03 TB/s`, **1.29x** vs PyTorch `_scaled_mm`).
  - Native `tcgen05.mma.cta_group::2` FlashAttention-4 (`D=128`, `32/8` GQA, causal, zero-dependency PTX 9.0):
    - BF16: `S=2048` (`1,073` vs `1,077 TF`, `0.996x` separated, Active WIP), `S=8192` (**1,551** vs `1,542 TF`, **1.006x** separated win), `S=32768` (`1,658` vs `1,672 TF`, `0.991x` overlapping parity, Active WIP).
    - Native `E4M3 FP8` 2-CTA CG2 (`S=8192`, unscored because PyTorch runs BF16 `CUDNN_ATTENTION`): **1,854 TF** (`0.5931` vs `0.6941 ms`, **1.170x** separated win, `+372 TF` over 1-CTA FP8).
  - 70B single GPU (full `80L`, `BF16`, `132 GiB` weights): decode `B=1/8/32` **23.27** / **23.12** / **25.91 ms** (**1.33x** / **1.41x** / **1.53x**), prefill `S=512` **49.32 ms** (**1.31x**).
  - 70B single-GPU NVFP4 (`40 GiB` peak, fused RMSNorm/SwiGLU-to-FP4): decode `B=1` **11.64 ms** (**1.69x**) and prefill `S=512` **19.92 ms** (**2.81x**, **25,704 tok/s**).
  - 405B single GPU (full `126L` NVFP4, `226 GiB` peak on one `277 GiB` GPU): decode `B=1` **43.40 ms** (**1.28x**), decode `B=8` **44.26 ms** (**1.34x**, GQA-16 TC split-K), prefill `S=512` **86.90 ms** (**2.14x**, **5,892 tok/s**).
  - TP4 over NVLink-5 (`multimem` + GQA-16 TC split-K): 70B `BF16` decode `B=1/8` **9.20** / **9.52 ms** (**1.95x** / **2.02x**), `B=32` **10.03 ms** (**2.04x**, **3,191 tok/s**), prefill `S=512` **22.87 ms** (**1.47x**); 405B `BF16` decode `B=1/8` **38.07** / **40.01 ms** (**1.37x** / **1.37x**).
  - All-reduce (`16-512 KiB`, NVSwitch-5 `multimem` + bounded `32`-replay pipelining, **4/4** separated wins): **0.0148 ms** (`1.45x`) at `16 KiB`, **0.0168 ms** (`1.35x`) at `64 KiB`, **0.0208 ms** (`1.14x`) at `256 KiB`, and **0.0229 ms** (`1.05x`) at `512 KiB` vs fast `21.5-24.1 us` NCCL `2.27.7`.
  - Training (8B Llama, fp32 master weights, BF16 compute, global-norm clip, decoupled AdamW; **4/4** default step-time median wins (`3/4` separated + `128K` overlapping) AND **4/4** lower peak VRAM than PyTorch by default):
    - DP4 `S=2048`: **151.1 ms** vs `274.2 ms` (**1.81x**, **54,210 tok/s**, peak **116.0** vs `175.4 GiB`, **-59.34 GiB** VRAM).
    - Ring-CP4 `32K` (`16L`): **299.9** vs `369.3 ms` (**1.23x**, **109,256 tok/s**, peak **69.3** vs `69.9 GiB`, **-0.61 GiB** VRAM).
    - Ring-CP4 `64K` (`16L`): **717.6** vs `780.9 ms` (**1.09x**, **91,326 tok/s**, peak **85.5** vs `88.8 GiB`, **-3.31 GiB** VRAM).
    - Ring-CP4 `128K` (`8L`): **1,072.9** vs `1,076.0 ms` (**1.003x** overlapping `[1075.0, 1072.9, 1061.3]` vs `[1078.5, 1076.0, 1065.4]`, **122,161 tok/s**, peak **64.9** vs `66.6 GiB`, **-1.70 GiB** VRAM).
    - Explicit `ALIEN_ML_CP_AC=1` selective checkpointing cuts VRAM further (`110.8/62.3/68.0/47.4 GiB`) at `166.1 ms` DP4 (`1.65x`), `318.5 ms` `32K` (`1.16x`), `761.0 ms` `64K` (`1.03x`), and `1,118.0 ms` `128K` (`0.962x`).
    - Standalone FA4 diagnostic wins (same-run diagnostic vs cuDNN `9.12`, outside committed 39-cell JSON): `S=4096/8192/16384` causal bwd (`873` vs `867 TF` `1.007x`, `1,150` vs `1,116 TF` `1.031x` at `B=2`, `1,142` vs `1,086 TF` `1.051x` at `B=1`, `1,258` vs `1,216 TF` `1.034x`) and `S=2048/4096/8192 c=1` fwd (`1.09x-1.46x`).
    - Chunk-weighted CP4 ZigZag bwd estimates (same-run diagnostic vs cuDNN `9.12`, outside committed JSON, Active WIP; CP4 training beats PyTorch): `64K` `16L` `243.99` vs `236.64 ms` (`+7.36 ms`), `128K` `8L` `475.19` vs `455.42 ms` (`+19.77 ms`).
    - Standalone FA4 diagnostic deficits (Active WIP): `B=4 S=2048 c=1` bwd (`0.943x`), `S=8192 c=0` fwd/bwd (`0.998x`/`0.955x`), `S=16384 c=1` fwd (`0.959x`), `S=16384 c=0` fwd/bwd (`0.928x`/`0.945x`), and `S=32768 c=1` fwd (`0.954x`).
  - PyTorch DP4 step breakdown (untimed probe, GPU ms): forward **32.0 ms**, backward + DDP AR **112.8 ms**, clip **19.4 ms**, AdamW **109.7 ms** (`foreach` chosen over fused: `3.85` vs `11.77 ms` on `0.252B` fp32 params; timed loops have no per-step host sync or extra loss collective).
  - Verification (3 evidence tiers; all 5 GPU/ML source SHA-256s match verbatim across Tier 2 live GPU runs):
    - Tier 1 (4xB300 benchmark JSON, `AC=1`, 2L CP4 parity): captured before the final comment, `qk_scale >= 1e-37f`, and SHM post-reply `clock_gettime` patches (not re-timed on 4xB300); the JSON M15 verifier `script_sha256` was updated post-capture when adding the `1e-40` G2c check (run live in Tier 2).
    - Tier 2 (live GPU verification, matching all 5 GPU/ML source SHA-256s, predating the host SHM deadline patch): 4xB300 (`14/14` `ptxas 13.0` 0-spill, Checks A-H incl. `1e-40`/`1e8` G2c, `DET_PARITY`, 4/4 `compute-sanitizer 13.0`) + 2xA100-80GB (0-skip Check H, `initcheck`, CP2/OOM-guard, M11 PP2, verbatim `nvcc 13.0` PTX).
    - Tier 3 (local host): Stage-2==Stage-3 fixed point, x64 & QEMU AArch64 SHM deadline regression, `gcc`/`clang -Werror`, packed `check-ml-rt-size`, and size-ratchet lint.
    - Live `sm_103` Checks A-F (`4/4` source SHA-256 matched, `active_handles=0`): NVFP4/MXFP4/GEMV/FP8, `vt_scratch` UAF, peaked GQA-16 `B=1..8`/`Hkv=1..8`, `0xFF` FP4 fusions, wide RMSNorm `D=65536`, capture-abort, and 4-GPU NVSwitch-5 `multimem` (`bf16 sum/max + f32 sum`, varied/multi-op CG, `<=64 KiB` fallback).
    - Live `sm_103` Check G (FA4 Fwd): BF16 & native `E4M3 FP8` `Br=128`/`Br=256`/2-CTA `CG2` (`B=1/2`, `Sq=521`, `Sk=528/640`, `qk_scale=1e8` equal-logits=`127`, forced `CG2=1` `256x256`, `+inf`/masked+unmasked NaN V, `CG2=0`, `fa4_fwd_fp8_cg2_launches`).
    - Live `sm_103` Check G (FA4 Bwd): 3-WG SS-dK (`S=137/256/521`, `521x640` BHSD/BSHD `accum`, `256x640` rect+causal-reject, full-tile `P=0 * dP=+inf`, `FA4_BWD=0`, `+inf` V, L-F1 NaN, CG A/B vs `FA4=0`).
    - Live Check H (`cp_train_8gpu`, 4xB300 & 2xA100-80GB strict `alien-run`): `H-neg1` missing `world-pg`, `H-neg2` tail `ERR_OOM` rollback, `H-neg-ring` mid-ring `ERR_OOM` rollback, `H-neg3` `DP=2` overlap consensus, `H-neg4` asymmetric tail OOM peer unwind + retry; live 2xA100 also verifies CP2/OOM-guard & M11 PP2.
    - Mock-driver rollback suite (`tests/ml/m15_cp_rollback_test.aln`, host & 2xA100): `24/24` partial-ring, `21/21` quiescence/single-SYNC/LIFO, `4/4` `TP=2` free, partial `0 < k-a1 < L` rollback + `world=2` consensus, pending-collective, `G3`/`G4` last-slot, `pad-free`, `double-free`, `dl-fail`, `tail+pad`.
    - Determinism & PTX: 3-process + `0->1` flip SHA-256 parity (`BF16`/`FP8`/`NVFP4` GEMM, `FA4` BF16/FP8 Fwd & Bwd; `cg2`/`fp8_cg2`/`bwd` deltas `0`, `flash_det_bwd_launches >= 1`); `ptxas 13.0` confirms `0 B` stack/spill on `sm_100a` & `sm_103a` across all `14` kernels (`3` `multimem`, `8` FA4 1-CTA, `3` FA4 CG2).
    - Sanitizers: single-GPU `compute-sanitizer 13.0` (`memcheck`/`initcheck`/`synccheck`/`racecheck`) reports `0` errors/hazards across Checks A-E + G (including BF16 & FP8 CG2; skipping multi-GPU Checks F/H, which pass unsanitized on 4 GPUs); `H-neg1`/`H-neg2`/`H-neg-ring` + retry pass `initcheck` (`0` errors) on A100 `sm_80`.
- **4xA100-SXM4-80GB (PCIe-only) Live Concurrent OpenAI HTTP/SSE Serving (`Llama-3.3-70B-Instruct` AutoAWQ W4A16 g128 vs vLLM `0.34.0` & SGLang `1.0.0`; [`results_msl_4gpu_live_serving_oss.json`](../bench/ml/results_msl_4gpu_live_serving_oss.json), `#1` on `37/38` metrics):**
  - Cold start & memory (warm JIT/compile caches across all engines): **20.57 s** cold start (**4.52x** faster than vLLM `92.88 s`, **6.03x** faster than SGLang `124.02 s`) at **49.29 GiB/GPU** peak footprint vs vLLM `71.38 GiB` (`gpu-memory-utilization=0.90` reservation, `-30.9%`) and SGLang `70.34 GiB` (`mem-fraction-static=0.85` reservation, `-29.9%`, `0` handle leaks).
  - `C=1` interactive (`~512`-tok prompt, `128` out): **56.05 tok/s** (**1.23x** vLLM `45.70`, **1.16x** SGLang `48.44`), TTFT p50 **380.3 ms** (**1.61x** vLLM `610.8`, **1.61x** SGLang `611.6`), TPOT p50 **14.99 ms** (**1.15x** vLLM, **1.07x** SGLang), ITL p99 **15.32 ms** (**1.16x** vLLM, **1.08x** SGLang).
  - `C=8` prefix cache (`~512`-tok shared system + `~64`-tok unique): **278.47 tok/s** (**1.28x** vLLM `217.70`, **1.16x** SGLang `240.42`), TTFT p50 **375.0 ms** (**2.07x** vLLM `775.7`, **1.57x** SGLang `589.7`), E2EL p50 **3,674.5 ms** (**1.28x** vLLM, **1.16x** SGLang), ITL p99 **26.52 ms** (**1.20x** vLLM `31.82`, **1.12x** SGLang `29.64 ms`), and worst-request max ITL p50 **26.61 ms** (**1.20x** vLLM `31.87`, **1.28x** SGLang `34.08 ms`; max `26.69 ms` vs `620.2` / `130.6 ms`).
  - `C=32` saturated (`128..512`-tok unique prompts, starvation-free aged-SRPF decode-first chunked prefill):
    - Throughput: **277.42 tok/s** (**1.25x** vLLM `222.31`, **1.22x** SGLang `227.60`)
    - TTFT p50 / p99: **2,752.2 ms** (**2.49x** vLLM `6,864.7`, **2.97x** SGLang `8,162.1`) / **10,115.6 ms** (**1.13x** vLLM, **1.08x** SGLang)
    - TPOT p50 / E2EL p50: **76.14 ms** (**1.19x** vLLM, **1.02x** SGLang) / **12,668.5 ms** (**1.45x** vLLM, **1.42x** SGLang)
    - Tail stall: ITL p99.9 **111.05 ms** (**63.42x** lower than SGLang `7,042.6 ms`) and worst-request max ITL p50 **110.63 ms** (**19.37x** vLLM `2,143.1 ms`, **25.53x** SGLang `2,824.5 ms`)
    - Scheduling trade-off: SGLang leads raw `C=32` ITL p99 (`77.79` vs `107.66 ms`, `0.72x`) by pushing `2,048`-token prefill stalls into the `<1%` tail (`9,153.8 ms` max) and slower median TTFT.
- **4xA100-SXM4-80GB (PCIe-only) Live Concurrent OpenAI HTTP/SSE Serving (`Qwen3-235B-A22B-GPTQ-Int4`, 94L 128E top-8 MoE vs vLLM `0.34.0` & SGLang `1.0.0` default flags; [`results_msl_4gpu_235b_live_serving_oss.json`](../bench/ml/results_msl_4gpu_235b_live_serving_oss.json), `#1` on `37/38` metrics):**
  - Cold start & memory (warm JIT/compile caches across all engines): **41.18 s** cold start (**4.62x** faster than vLLM `190.43 s`, **3.95x** faster than SGLang `162.63 s`) at **38.10 GiB/GPU** peak footprint vs vLLM `71.26 GiB` (`-46.5%`) and SGLang `71.02 GiB` (`-46.4%`, `0` handle leaks).
  - `C=1` interactive (`~512`-tok prompt, `128` out): **78.01 tok/s** (**1.52x** vLLM `51.34`, **1.37x** SGLang `56.74`), TTFT p50 **263.1 ms** (**1.46x** vLLM `383.6`, **1.47x** SGLang `386.2`), TPOT p50 **10.84 ms** (**1.53x** vLLM `16.61`, **1.36x** SGLang `14.72`), E2EL p50 **1,640.2 ms** (**1.52x** vLLM, **1.37x** SGLang).
  - `C=8` prefix cache: **313.96 tok/s** (**1.26x** vLLM `249.13`, **1.17x** SGLang `268.47`), TTFT p50 **270.9 ms** (**1.98x** vLLM `535.0`, **1.55x** SGLang `420.9`), ITL p99 **25.10 ms** (**1.18x** vLLM `29.50`, **1.12x** SGLang `28.19`), and worst-request max ITL p50 **25.48 ms** (**1.16x** vLLM, **1.28x** SGLang; max `25.63 ms` vs `400.7` / `77.6 ms`).
  - `C=32` saturated (starvation-free FCFS decode-first chunked prefill; `--pf-mode aged-srpf` remains selectable for lower median TTFT):
    - Throughput: **353.88 tok/s** (**1.15x** vLLM `307.61`, **1.14x** SGLang `310.10`)
    - TTFT p50 / p99: **2,847.9 ms** (**1.44x** vLLM `4,090.9`, **1.67x** SGLang `4,764.3`) / **6,282.3 ms** (**1.08x** vLLM, **1.02x** SGLang)
    - TPOT p50 / E2EL p50: **61.21 ms** (**1.19x** vLLM, **1.08x** SGLang) / **10,687.2 ms** (**1.24x** vLLM and SGLang)
    - Tail stall: ITL p99.9 **112.24 ms** (**36.46x** lower than SGLang `4,091.7 ms`) and worst-request max ITL p50 **112.03 ms** (**10.97x** vLLM `1,229.4 ms`, **14.93x** SGLang `1,672.6 ms`)
    - Scheduling trade-off: SGLang leads raw `C=32` ITL p99 (`75.35` vs `109.88 ms`, `0.69x`) at the cost of multi-second p99.9/max stalls (`5,304.2 ms` max).
- **8xA100-40GB TP8 `BF16` Llama-3 70B, FSDP8 Pre-Training & 16K-128K Ring Attention FA2 (`16/16` wins vs PyTorch `2.8.0+cu128` + NCCL `2.32.7` [TP8/FSDP8] / `2.27.3` [CP Ring]):**
  - 8xA100 TP8 Llama-3 70B ([`results_8gpu_70b_oss.json`](../bench/ml/results_8gpu_70b_oss.json)): **1.54x** average speedup (**0** PyTorch wins): decode `S=512` `B=1` **19.63 ms** (`51.0 tok/s`, **1.62x**), `B=8` **29.81 ms** (`268.4 tok/s`, **1.47x**), `B=32` **57.37 ms** (`557.8 tok/s`, **1.59x**, eager Host-SHM host wall-clock timed across steps + barrier; `B=1/8` and PyTorch use CUDA Graph GPU events); prefill `S=128` **118.65 ms** (**1.47x**) and `S=512` **383.82 ms** (**1.56x**).
  - 8xA100 `BF16` FSDP8 ZeRO-2 pre-training ([`results_8gpu_train_oss.json`](../bench/ml/results_8gpu_train_oss.json)): **1.42x** average speedup (**0** PyTorch FSDP2+`compile` wins): Llama-3 1B `S=512/1024` **572.2 / 569.8 ms** (**1.36x / 1.40x**), 3B **1,565.6 / 1,568.9 ms** (**1.45x / 1.41x**), and 8B-16L **1,877.9 / 1,898.9 ms** (**1.46x / 1.43x**).
  - 8xA100 Zig-Zag Ring FA2 context-parallel training ([`results_msl_8gpu_cp_ring_oss.json`](../bench/ml/results_msl_8gpu_cp_ring_oss.json), matched NCCL `2.27.3` and matched SplitMix64 `alien_pt_init` initialization): **2.40x** average speedup (**0** PyTorch wins): `CP=8` `16K` **998.1 ms** (**2.65x**), `32K` **1,577.3 ms** (**2.60x**), `64K` **2,782.6 ms** (**2.40x**), `128K` **5,790.0 ms** (**2.16x**), and `CP=4xDP=2` `32K` **2,158.4 ms** (**2.21x**; peak VRAM `14.5-20.2 GiB` vs PyTorch `13.6-15.3 GiB`, `0` handle leaks, matched loss and `grad_norm` across all 5 cells).
- **4xA100-SXM4-80GB TP4 `BF16` Llama-3 70B Inference (vs PyTorch `2.8.0+cu128`; [`results_4gpu_70b_oss.json`](../bench/ml/results_4gpu_70b_oss.json)):**
  - **1.29x** average speedup across all 5 decode/prefill configs (**0** PyTorch wins): decode `S=512` `B=1` **27.39 ms** (`36.51 tok/s`, **1.37x**), `B=8` **35.31 ms** (`226.55 tok/s`, **1.48x**), `B=32` **67.96 ms** (`470.86 tok/s`, **1.14x**); prefill `S=128` **129.51 ms** (**1.32x**) and `S=512` **506.27 ms** (**1.13x**).
- **Single-GPU A100-80GB Native FP4 Frontier Models (`Gemma-4-31B` NVFP4 & `GPT-OSS-120B` MXFP4 vs PyTorch `2.6.0+cu124` `CUDAGraph`):**
  - `Gemma-4-31B-IT` NVFP4 ([`results_msl_gemma4_31b_nvfp4_oss.json`](../bench/ml/results_msl_gemma4_31b_nvfp4_oss.json)): **1.69x** geomean speedup (**0** PyTorch wins) at **1.95x** less VRAM (`29.32` vs `57.25 GiB`): `B=1` **27.07 ms** (`36.9 tok/s`, **2.00x**), `B=8` **41.55 ms** (`192.6 tok/s`, **1.96x**), `B=32` **48.31 ms** (`662.3 tok/s`, **1.83x**), and `S=512` prefill **182.10 ms** (`2,811.6 tok/s`, **1.15x**); Alien `B=1` GEMVs/`lm_head` and `M=2..4` GU accumulate in `BF16x2` vs PyTorch `FP32` (exact greedy parity at `M=19` `cos=0.99994` and `M=96` `cos=0.998213`).
  - `GPT-OSS-120B` MXFP4 `128E top-4` (vs PyTorch + Triton `3.2.0`; [`results_msl_gpt_oss_120b_mxfp4_oss.json`](../bench/ml/results_msl_gpt_oss_120b_mxfp4_oss.json)): **2.06x** geomean speedup (**0** PyTorch+Triton wins) in `61.67 GiB` VRAM (`19.1 s` load vs `25.3 s`): `B=1` **6.41 ms** (`155.9 tok/s`, **1.97x**), `B=8` **17.43 ms** (`459.0 tok/s`, **2.24x**), `B=32` **38.47 ms** (`831.8 tok/s`, **1.93x**), and `S=512` prefill **111.83 ms** (`4,578.2 tok/s`, **2.11x**).
- **8xA100-40GB EP=8 & 4xA100-40GB EP=4 Sparse MoE training (`Qwen3-30B-A3B`, 128E Top-8 vs PyTorch `2.8.0+cu128` + NCCL `2.27.3`):**
  - 8xA100 EP=8 ([`results_msl_8gpu_ep8_moe_train_oss.json`](../bench/ml/results_msl_8gpu_ep8_moe_train_oss.json)): **1.65x-1.67x** faster across all 6 configs (`291.4 ms` vs `482.2 ms` on 8L `B=2 S=512`, up to `3,093.7 ms` vs `5,166.7 ms` on 48L `B=4 S=512`, **0** PyTorch wins).
  - 4xA100 EP=4 ([`results_msl_4gpu_ep_moe_train_oss.json`](../bench/ml/results_msl_4gpu_ep_moe_train_oss.json)): **1.46x-1.68x** faster across all 6 configs (`269.4 ms` vs `452.0 ms` on 8L `B=2 S=512`, `1,645.7 ms` vs `2,682.9 ms` on 48L `B=2 S=512`, **0** PyTorch wins).
  - Single-GPU A100-80GB pure-Alien `--caps none` Fused MoE Top-K Gate + 0-Atomic Dispatch/Combine (`BF16`, `cgraph=1` vs PyTorch `2.8.0` eager; [`results_a100_m40_moe_gate_dispatch.json`](../bench/ml/results_a100_m40_moe_gate_dispatch.json), `48/48` `ptxas` 0-spill, `compute-sanitizer` `0/0/0`): `RecSys N=4096 D=1024 E=16 K=2` **181.1 us** (**2.59x** vs `468.2 us`), `Mixtral N=4096 D=4096 E=8 K=2` **295.0 us** (**1.65x** vs `487.0 us`), and `QwenMoE N=4096 D=2048 E=64 K=4` **469.3 us** (**1.04x** vs `486.1 us`).
  - Single-GPU A100-80GB pure-Alien `--caps none` TensorCore Split-K Flash-Decoding GQA/Paged-KV Attention (`BF16`/`FP16`, `cgraph=1` vs PyTorch `2.8.0` FA2 SDPA CUDA Graph & Eager; [`results_a100_m41_flash_decode.json`](../bench/ml/results_a100_m41_flash_decode.json), `compute-sanitizer` `0/0/0`): sweeps **11/11 #1** across Llama-3 8B/70B (GQA 1..8), Paged KV-Cache (`page_size=16`), and BF16/FP16: **1.03x-1.50x** faster than PyTorch CUDA Graph (**1.39x-4.46x** vs Eager), peaking at **1,470.6 GB/s** HBM bandwidth.
- **4xA100-80GB TP4 Llama-3.3-70B Online RL (Zero-Copy DPO/GRPO & Long-CoT Reasoning RL):**
  - DPO & GRPO ([`results_msl_4gpu_70b_grpo_oss.json`](../bench/ml/results_msl_4gpu_70b_grpo_oss.json)): precision-matched BF16+LoRA vs PyTorch BF16+LoRA (no activation checkpointing, full TP4 LoRA AllReduce & full-vocab argmax) wins all 5 configs (**0** PyTorch wins) with **1.59x** avg GRPO speedup (`1.52x-1.63x`), **1.53x** 5-cell avg (**1.43x-1.47x** DPO), and **1.45x** lower peak VRAM (`52.70` vs `76.65 GiB/GPU`; model VRAM `35.59` vs `34.60 GiB`, `0.97x`); companion AWQ W4A16 QLoRA mode delivers **1.73x** avg GRPO (`1.63x-1.80x`) and **1.42x-1.46x** DPO at **2.81x** less model VRAM (`12.30 GiB/GPU`).
  - Long-CoT Reasoning RL ([`results_msl_4gpu_70b_reasoning_rl_oss.json`](../bench/ml/results_msl_4gpu_70b_reasoning_rl_oss.json)): **1.52x** avg speedup (**1.63x** peak, **1.78x** rollout) across all 4 configs at **2.79x** less VRAM (**0** PyTorch wins).
- **4xA100-80GB TP4 Llama-3.3-70B Lossless Speculative Decoding ([`results_msl_4gpu_70b_spec_oss.json`](../bench/ml/results_msl_4gpu_70b_spec_oss.json)):**
  - **1.54x** geomean speedup over PyTorch across all 4 configs (**0** PyTorch wins).
  - Peak lossless throughput **113.9 tok/s** (**1.59x** over `71.6 tok/s` autoregressive decode).
- **Single-GPU A100-80GB Real Pretrained `Llama-3.1-8B` W4A16 & 500-Step Real-Corpus `BF16` Training ([`results_msl_real_weights_convergence_oss.json`](../bench/ml/results_msl_real_weights_convergence_oss.json)):**
  - `Llama-3.1-8B` W4A16 g128 (`5.47 s` load+quant vs `6.04 s` PyTorch, `PPL 4.68` vs `4.67` PT W4 / `4.71` BF16 gold, `0.9985` logit cosine): `B=1` **4.66 ms** (**1.51x**), `B=8` **6.06 ms** (**2.13x**), and `B=32` **8.98 ms** (**3.55x**).
  - Paired 500-step `BF16`+FP32-master training (`llama-6L-105M`, `0` NaNs, final loss `7.0415` vs `7.0430` [`0.0015` diff]): **13.71 ms/step** vs `17.40 ms/step` (**1.27x** steady-state, **3.17x** cold-to-500-steps `6.90 s` vs `21.88 s`).
- **Single-GPU A100-80GB Multimodal Inference (`BF16` vs PyTorch `2.6.0+cu124` `torch.compile`; [`results_a100_multimodal_oss.json`](../bench/ml/results_a100_multimodal_oss.json)):**
  - Whisper Large v3 (`1.55B`): **22.21x** (`B=1`, `195.9` vs `4,351.7 ms`), **14.59x** (`B=4`), **11.76x** (`B=8`).
  - Qwen3-VL-8B ViT: **1.82x** (`224x224`), **1.41x** (`448x448`), **1.34x** (`768x512`), **1.13x** (`1024x1024`).
  - Flux.1-Schnell (`12B`, dual-stream fusion): **1.29x** (`512` end-to-end, `372.4` vs `480.0 ms`) and **1.07x** (`1024` end-to-end, `1,418.3` vs `1,515.4 ms`).
  - **0** PyTorch wins across all 9 multimodal configs (`active_handles == 0`).
- **Single-GPU A100-40GB Tabular `PLE` & `Flash-NODE` Oblivious Trees (CUDA Graph vs PyTorch `2.8.0+cu128` Eager; [`results_a100_tabular.json`](../bench/ml/results_a100_tabular.json), charts rebuilt via [`gen-recsys-svgs.aln`](../tools/scripts/gen-recsys-svgs.aln)):**
  - Fused `PLE` (`B=4096, D_in=128, K=8`, fwd+bwd): `FP32` **153.7 us** (`60.4` fwd / `93.3` bwd vs `516.6 us`, **3.36x**), `BF16` **115.6 us** (`36.4` fwd / `79.2` bwd vs `859.2 us`, **7.44x**), and `BF16` + zero/one atom indicators (`D_out=1280`) **125.3 us** (`44.1` fwd / `81.3` bwd vs `875.5 us`, **6.99x**).
  - `Flash-NODE` (`B=2048, D_in=259, M=160, d=6, C=3`, full step in 1 CUDA Graph): `FP32`+AdamW **1,150.9 us** (`55.6 ms` compile vs `4,342.4 us`, **3.77x**), `TF32`+AdamW **764.8 us** (`48.1 ms` compile vs `4,371.7 us`, **5.72x**), and `BF16` **622.9 us** (`33.4 ms` compile vs `3,964.0 us`, **6.36x**).
  - `NODE` (`B=4096, D_in=256, M=128, d=6, C=8`, `BF16`): **899.0 us** (`60.0 ms` compile vs `4,597.6 us`, **5.11x**; **0** PyTorch wins across all 7 tabular cells).
- **Single-GPU A100-40GB Fused GPU Oblivious GBDT (14 pure `--caps none` PTX kernels, 1 CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_oblivious.json`](../bench/ml/results_a100_gbdt_oblivious.json)):**
  - Depth-6 tree training (`F=128`, 0 host syncs): `N=100k B=32` **2.79 ms** (**3.05x** CG, **3.87x** eager), `N=500k B=32` **7.85 ms** (**11.02x** CG, **11.09x** eager), `N=1M B=32` **13.29 ms** (**19.29x** CG, **19.30x** eager), `N=1M B=64` **13.42 ms** (**22.38x** CG, **21.05x** eager), and `N=5M B=32` **61.39 ms** (**34.44x** CG, **34.45x** eager).
  - Branchless 100-tree depth-6 inference (`F=128`): `N=100k` **155.6 us** (**57.60x** CG `8.96 ms`, **417.04x** eager) and `N=1M` **1.15 ms** (`1,153.9 us`, **20.13x** CG `23.22 ms`, **55.72x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Leaf-Wise GPU GBDT (`s64` histogram subtraction, 1 CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_hist_leafwise.json`](../bench/ml/results_a100_gbdt_hist_leafwise.json)):**
  - 31-leaf (`max_depth=8`) tree training (`F=128`): `N=100k B=32` **2.70 ms** (**19.29x** CG, **21.65x** eager), `N=500k B=32` **7.50 ms** (**79.35x** CG, **79.04x** eager), `N=1M B=32` **11.93 ms** (**135.35x** CG, **135.77x** eager), `N=1M B=64` **11.56 ms** (**136.61x** CG, **136.12x** eager), and `N=5M B=32` **48.18 ms/tree** (**218.22x** CG, **218.26x** eager).
  - 100-tree 31-leaf inference (`F=128`): `N=100k` **271.0 us** (**73.60x** CG `19.95 ms`, **416.52x** eager) and `N=1M` **1,982.9 us** (**29.96x** CG `59.41 ms`, **54.46x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Multi-Task Vector-Leaf GPU GBDT (missing-value routing, 1 CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_multitask.json`](../bench/ml/results_a100_gbdt_multitask.json)):**
  - Depth-6 multi-task training (`F=64`): `100k T=4` **11.81 ms** (**20.36x** CG, **20.78x** eager), `500k T=4` **48.67 ms** (**26.77x** CG), `500k T=8` **93.65 ms** (**24.58x** CG), `1M T=4` **100.27 ms** (**39.47x** CG, **40.27x** eager), and `1M T=8` **195.57 ms** (**36.03x** CG, **36.76x** eager).
  - 100-tree 8-task single-traversal inference (`F=64`): `100k` **262.8 us** (**26.81x** CG `7.05 ms`, **160.89x** eager; `3.04B` task-preds/s) and `1M` **2,697.0 us** (**11.60x** CG `31.27 ms`, **15.74x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100 Real-World CTR & Sequential RecSys E2E Training (`CUDA` vs PyTorch `2.17.0a0`; [`results_a100_recsys_realworld_e2e.json`](../bench/ml/results_a100_recsys_realworld_e2e.json)):** DLRM-v2 CTR (3 epochs, `logloss_diff = 2.02e-09`, `auc_diff = 0.0`) runs in **40.26 ms/epoch** vs PyTorch `218.58 ms` (**5.43x** faster); jagged HSTU sequential training (8 epochs, `logloss_diff = 3.05e-09`, `ndcg10_diff = 2.22e-16`) runs in **45.86 ms/epoch** vs PyTorch `128.59 ms` (**2.80x** faster).
- **Single-GPU A100-40GB Low-Rank `DCN-V2` Cross & TensorCore `Bilinear-FM` (CUDA Graph vs PyTorch `2.17.0a0` Eager & Manual CUDAGraph, 5-run median; [`results_a100_recsys_cross.json`](../bench/ml/results_a100_recsys_cross.json)):**
  - Low-rank `DCN-V2` (`B=4096, L=2`, `BF16`): `D=1024, R=128` fwd **108.6 us** (**1.64x** vs CG `177.6 us`, **1.79x** vs eager), train **368.4 us** (**1.17x** vs CG `430.5 us`, **1.99x** vs eager), SiLU train **372.2 us** (**1.57x** vs CG `584.1 us`, **2.44x** vs eager), and `D=2048, R=256` train **657.3 us** (**1.44x** vs CG `949.2 us`, **1.50x** vs eager).
  - TensorCore `Bilinear-FM` (`B=4096, D=1024, R=128`): `BF16` fwd **27.2 us** (**1.46x** vs CG `39.7 us`, **3.18x** eager), `BF16` train **95.0 us** (**1.80x** vs CG `170.8 us`, **5.37x** eager), and `FP32` train **253.9 us** (**1.37x** vs CG `347.1 us`, **2.08x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Multi-Task Fused `BCE` & `Focal` Loss+Grad (CUDA Graph vs PyTorch `2.8.0+cu128` Eager & Manual CUDAGraph; [`results_a100_recsys_loss.json`](../bench/ml/results_a100_recsys_loss.json)):**
  - Multi-task `BCE` loss+grad: `F32 B=4096 T=7` **30.6 us** (**2.22x** vs CG `68.0 us`, **17.21x** vs eager), `BF16 B=4096 T=8` **29.3 us** (**2.94x** vs CG `86.2 us`, **19.69x** vs eager), and `F32 B=10240 T=3` **35.8 us** (**2.00x** vs CG `71.5 us`, **14.61x** vs eager).
  - Multi-task sigmoid `Focal` loss+grad: `F32 B=4096 T=7` **28.7 us** (**3.25x** vs CG `93.2 us`, **26.19x** vs eager), `BF16 B=4096 T=8` **33.4 us** (**3.35x** vs CG `112.2 us`, **28.41x** vs eager), and `F32 B=10240 T=3` **32.1 us** (**3.01x** vs CG `96.5 us`, **31.44x** vs eager; **0** PyTorch wins across all 6 cells).
- **Single-GPU A100-40GB Variable-Length Listwise Self-Attention & PMA Cross-Attention (`ALIEN_ML_PLAN_CG_PATCH=1` vs PyTorch `2.8.0+cu128`; [`results_a100_listwise_attn.json`](../bench/ml/results_a100_listwise_attn.json)):**
  - Short-list self-attention (`B=2048, H=4, D=64`): `15x15 BF16` fwd **97.2 us** (**1.86x** CG, **1.96x** eager) / train **379.7 us** (**1.54x** CG, **1.58x** eager); `20x20 BF16` fwd **112.3 us** (**1.87x** CG, **1.97x** eager) / train **449.8 us** (**1.35x** CG, **1.58x** eager); `20x20 F32` train **867.3 us** (**1.69x** CG, **1.71x** eager).
  - PMA cross-attention: `16x128 D=64 BF16` fwd **229.4 us** (**1.45x** CG, **1.48x** eager); `32x256 D=128 BF16` fwd **422.2 us** (**1.22x** CG, **1.24x** eager) / train **2,479.2 us** (**1.39x** CG, **1.40x** eager; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB End-to-End 4-Kernel Fused RecSys Ranking Pipeline (`PLE` + 2L `DCN-V2` + `Listwise Attn TC` + 8-Task Masked `BCE` in 1 CUDA Graph; [`results_a100_recsys_e2e.json`](../bench/ml/results_a100_recsys_e2e.json)):**
  - Online serving (`L=20, T=8, BF16`): `B=16` **73.3 us** (`p50 87.1` / `p99 100.7 us`, **1.63x** CG, **6.80x** eager), `B=64` **85.2 us** (`751k req/s`, **1.56x** CG, **6.03x** eager), and `B=256` **145.0 us** (**1.76M req/s** / **35.3M cands/s**, **1.45x** CG, **3.47x** eager).
  - Full training step (`L=20, T=8, BF16`): `B=256` **462.9 us** (`11.06M cands/s`, **1.18x** CG, **4.07x** eager) and `B=512` **637.6 us** (`16.06M cands/s`, **1.39x** CG `883.8 us`, **3.04x** eager; **0** PyTorch wins across all 5 cells).
- **Single-GPU A100-40GB Fused Multi-Table Jagged `EmbeddingBag` & Sparse Adagrad (CUDA Graph vs PyTorch `2.8.0+cu128` `nn.ModuleList(EmbeddingBag)`; [`results_a100_recsys_sparse_emb.json`](../bench/ml/results_a100_recsys_sparse_emb.json)):**
  - Forward: `T=26 B=512 D=64 BF16` **20.9 us** (**6.12x** CG, **36.77x** eager), `T=26 B=4096 D=64 BF16` **59.0 us** (**7.74x** CG, **12.39x** eager), `T=64 B=1024 D=64 BF16` **31.9 us** (**15.71x** CG, **58.01x** eager), and `T=26 B=2048 D=128 F32` **143.8 us** (**3.59x** CG, **5.42x** eager).
  - Training (fwd + bwd + row-sparse Adagrad): `T=26 B=4096 D=64 BF16` **1,168.7 us** (**3.46x** CG, **6.49x** eager), `T=64 B=1024 D=64 BF16` **655.7 us** (**15.10x** CG, **26.51x** eager), and `T=26 B=2048 D=128 F32` **733.6 us** (**5.54x** CG, **10.52x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Fused Multi-Task `MMoE` Softmax Gate & Combine (CUDA Graph vs PyTorch `2.8.0+cu128` `softmax + bmm`; [`results_a100_recsys_mmoe.json`](../bench/ml/results_a100_recsys_mmoe.json)):**
  - Forward (`H=512`): `B=4096 T=4 E=6 BF16` **63.2 us** (**3.51x** CG, **3.59x** eager), `B=4096 T=7 E=6 BF16` **73.7 us** (**2.65x** CG, **3.15x** eager), `B=2048 T=15 E=8 BF16` **68.5 us** (**1.26x** CG, **1.32x** eager), and `B=2048 T=7 E=6 F32` **65.2 us** (**2.41x** CG, **2.44x** eager).
  - Training (`H=512`): `B=4096 T=4 E=6 BF16` **173.5 us** (**2.84x** CG, **2.93x** eager), `B=4096 T=7 E=6 BF16` **203.5 us** (**2.08x** CG, **2.27x** eager), `B=2048 T=15 E=8 BF16` **212.0 us** (**1.18x** CG, **2.04x** eager), and `B=2048 T=7 E=6 F32` **189.9 us** (**2.60x** CG, **2.69x** eager; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB Full-Stack 6-Kernel Fused RecSys Pipeline (`T=26 EmbeddingBag` + `PLE` + 2L `DCN-V2` + `Listwise Attn` + `8x6 MMoE` + 8-Task `BCE` in 1 CUDA Graph; [`results_a100_recsys_fullstack.json`](../bench/ml/results_a100_recsys_fullstack.json)):**
  - Online serving (`L=20, T=26, BF16`): `B=16` **145.4 us** (`110k req/s`, **1.98x** CG, **11.57x** eager), `B=64` **211.5 us** (`303k req/s`, **1.73x** CG, **8.17x** eager), and `B=256` **423.0 us** (**605k req/s**, **1.97x** CG, **3.99x** eager).
  - Full training step (`L=20, T=26, BF16`): `B=128` **1,200.5 us** (`2.13M cands/s`, **4.23x** CG, **8.77x** eager) and `B=256` **1,969.7 us** (**2.60M cands/s**, **2.72x** CG, **6.07x** eager; **0** PyTorch wins across all 5 cells).
- **Single-GPU A100-40GB Fused FP8 `E4M3FN` Quantization, Transpose & Dequant (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_fp8_quant_fused.json`](../bench/ml/results_a100_fp8_quant_fused.json)):**
  - Dual quant+transpose (`BF16 -> E4M3FN`): `4096x4096` **125.5 us** (`535 GB/s`, **5.01x** CG, **5.71x** eager), `8192x4096` **205.5 us** (`653 GB/s`, **5.92x** CG, **5.98x** eager), `4096x11008` **267.7 us** (`674 GB/s`, **6.12x** CG, **6.20x** eager), and transpose-only `4096x4096` **116.0 us** (**5.41x** CG, **5.54x** eager).
  - Rowwise, tensor & dequant: rowwise `4096x4096` **70.0 us** (`719 GB/s`, **6.57x** CG, **6.79x** eager) / `16384x1024` **107.4 us** (**4.31x** CG, **4.46x** eager), tensor `4096x4096` **101.9 us** (**4.57x** CG, **4.69x** eager), and dequant `4096x4096` **53.6 us** (**939 GB/s**, **5.16x** CG, **5.24x** eager; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB Fused Residual+Bias+LayerNorm/RMSNorm+SiLU (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_recsys_fused_ln.json`](../bench/ml/results_a100_recsys_fused_ln.json)):**
  - Narrow `LN+SiLU` (`BF16`): `65536x128` fwd **75.4 us** (**3.13x** CG, **3.19x** eager) / train **240.2 us** (**3.61x** CG, **4.06x** eager), `32768x256` train **238.3 us** (**2.36x** CG, **2.40x** eager), and `16384x512` train **238.4 us** (**1.78x** CG, **1.97x** eager).
  - Wide `LN/RMSNorm+SiLU` train (`BF16`): `8192x1024` **250.2 us** (**1.42x** CG, **1.63x** eager), `4096x2048` **261.2 us** (**1.24x** CG, **1.66x** eager), and `RMSNorm+SiLU` `16384x512` **226.2 us** (**5.06x** CG, **5.24x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB TensorCore Fused HSTU Sequential Attention (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_recsys_hstu.json`](../bench/ml/results_a100_recsys_hstu.json)):**
  - Forward (`BF16`, causal `H=4, D=64`): `L=128 B=64` **35.7 us** (**4.22x** CG, **5.59x** eager), `L=256 B=64` **76.0 us** (**9.27x** CG, **9.48x** eager), `L=512 B=32` jagged+RAB **118.1 us** (**12.81x** CG, **13.24x** eager), and `L=1024 B=16` **206.3 us** (**12.25x** CG, **12.32x** eager).
  - Full training (`O, dQ, dK, dV`, `BF16`): `L=128 B=64` **139.9 us** (**2.24x** CG, **5.70x** eager), `L=256 B=32` jagged+RAB **183.2 us** (**4.45x** CG, **4.63x** eager), `L=512 D=64 B=32` **562.3 us** (**5.06x** CG, **5.11x** eager), and `L=512 D=128 B=16` **485.4 us** (**3.16x** CG, **3.22x** eager; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB Multi-Tensor Fused `AdamW` + Grad-Clip + BF16/FP8 Shadow (CUDA Graph vs PyTorch `2.8.0+cu128` `AdamW(fused=True)`; [`results_a100_recsys_adamw_fused.json`](../bench/ml/results_a100_recsys_adamw_fused.json)):**
  - `BF16` shadow (`5` configs): `4M` clip **142.7 us** (**1.41x** CG, **2.25x** eager), `16M` clip **448.1 us** (**1.72x** CG), `16M` no-clip **407.5 us** (**1.39x** CG), `16M` FP32-grad **480.9 us** (**1.57x** CG), and `40M` clip **1,036.6 us** (**1.65x** CG, `1,213.9 GB/s`).
  - Dual `BF16+FP8` shadow (`3` configs): `16M` **471.0 us** (**2.78x** CG, **2.84x** eager), `40M` **1,082.9 us** (**2.89x** CG & eager, `1,200.7 GB/s`), and `64M` **1,780.2 us** (**2.78x** CG, **2.80x** eager; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB Fused `SwiGLU`/`GeGLU` Fwd+Bwd+Bias (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_fused_swiglu.json`](../bench/ml/results_a100_fused_swiglu.json)):**
  - Forward (`BF16`): `4096x2048` **61.6 us** (**1.69x** CG), `4096x4096` **107.5 us** (**1.84x** CG), `8192x4096` + bias **181.9 us** (**3.39x** CG, **4.01x** eager, `1,106.6 GB/s`), and `GeGLU` `4096x4096` + bias **112.5 us** (**2.81x** CG).
  - Full training (`BF16`): `4096x2048` **148.8 us** (**1.82x** CG), `4096x4096` **244.9 us** (**2.14x** CG, `1,096.0 GB/s`), `8192x4096` + bias **729.5 us** (**1.98x** CG), and `GeGLU` `4096x4096` + bias **425.8 us** (**1.74x** CG; **0** PyTorch wins across all 8 cells).
- **Single-GPU A100-40GB Fused `QKV-Split` + `QK-Norm` + `RoPE` (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_fused_qkv_rope.json`](../bench/ml/results_a100_fused_qkv_rope.json)):**
  - Forward (`BF16`): `Llama3-8B N=4096` **221.6 us** (**4.13x** CG), `Qwen3-8B N=4096/8192` QK-Norm **252.3 / 470.8 us** (**6.05x / 6.57x** CG), `RecSys N=8192` QK-Norm **246.9 us** (**6.20x** CG), and `Gemma3 D=256` QK-Norm **176.7 us** (**10.73x** CG, **11.09x** eager).
  - Full training (`BF16`): `Llama3-8B N=4096` **339.1 us** (**6.52x** CG), `Qwen3-8B N=4096/8192` **755.0 / 1,213.2 us** (**6.12x / 7.58x** CG), `RecSys N=8192` **592.1 us** (**7.82x** CG), and `Gemma3 D=256` **514.9 us** (**10.92x** CG, **11.24x** eager; **0** PyTorch wins across all 10 cells).
- **Single-GPU A100-40GB 9-Module Full-Stack RecSys v2 (`HSTU` + `SwiGLU` + `AdamW` in 1 CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_recsys_fullstack_v2.json`](../bench/ml/results_a100_recsys_fullstack_v2.json)):**
  - Serving (`L=64`): `B=16` **218.0 us** (`73.4k req/s`, **1.85x** CG, **5.07x** eager), `B=64` **409.1 us** (`156.4k req/s`, **1.82x** CG, **2.68x** eager), and `B=128` **588.0 us** (`217.7k req/s`, **2.13x** CG, **2.27x** eager).
  - Full training (`L=64` + fused AdamW): `B=32` **1,235.2 us** (`1.66M cands/s`, **1.43x** CG, **4.27x** eager) and `B=64` **2,033.4 us** (`2.01M cands/s`, **1.35x** CG, **2.80x** eager; **0** PyTorch wins across all 5 cells).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-1-light.svg"><img src="assets/bench/ml-tabular-1-light.svg" alt="A100-40GB: Fused GPU PLE (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-2-light.svg"><img src="assets/bench/ml-tabular-2-light.svg" alt="A100-40GB: Flash-NODE Trees (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-3-light.svg"><img src="assets/bench/ml-tabular-3-light.svg" alt="A100-40GB: Low-Rank DCN-V2 (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-4-light.svg"><img src="assets/bench/ml-tabular-4-light.svg" alt="A100-40GB: Bilinear-FM Cross (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-5-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-5-light.svg"><img src="assets/bench/ml-tabular-5-light.svg" alt="A100-40GB: GBDT Train (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-6-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-6-light.svg"><img src="assets/bench/ml-tabular-6-light.svg" alt="A100-40GB: GBDT Infer (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-7-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-7-light.svg"><img src="assets/bench/ml-tabular-7-light.svg" alt="A100-40GB: Leaf GBDT Train (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-8-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-8-light.svg"><img src="assets/bench/ml-tabular-8-light.svg" alt="A100-40GB: Leaf GBDT Infer (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-9-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-9-light.svg"><img src="assets/bench/ml-tabular-9-light.svg" alt="A100-40GB: MT-GBDT Train (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-tabular-10-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-tabular-10-light.svg"><img src="assets/bench/ml-tabular-10-light.svg" alt="A100-40GB: MT-GBDT Infer (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-loss-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-loss-1-light.svg"><img src="assets/bench/ml-recsys-loss-1-light.svg" alt="A100-40GB: Fused BCE Loss (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-loss-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-loss-2-light.svg"><img src="assets/bench/ml-recsys-loss-2-light.svg" alt="A100-40GB: Fused Focal Loss (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-attn-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-attn-1-light.svg"><img src="assets/bench/ml-recsys-attn-1-light.svg" alt="A100-40GB: Short-List Attn (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-attn-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-attn-2-light.svg"><img src="assets/bench/ml-recsys-attn-2-light.svg" alt="A100-40GB: PMA Cross-Attn (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-e2e-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-e2e-1-light.svg"><img src="assets/bench/ml-recsys-e2e-1-light.svg" alt="A100-40GB: E2E RecSys Serve (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-e2e-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-e2e-2-light.svg"><img src="assets/bench/ml-recsys-e2e-2-light.svg" alt="A100-40GB: E2E RecSys Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-emb-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-emb-1-light.svg"><img src="assets/bench/ml-recsys-emb-1-light.svg" alt="A100-40GB: Sparse Emb Fwd (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-emb-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-emb-2-light.svg"><img src="assets/bench/ml-recsys-emb-2-light.svg" alt="A100-40GB: Sparse Emb Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-mmoe-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-mmoe-1-light.svg"><img src="assets/bench/ml-recsys-mmoe-1-light.svg" alt="A100-40GB: MMoE Gate Fwd (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-mmoe-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-mmoe-2-light.svg"><img src="assets/bench/ml-recsys-mmoe-2-light.svg" alt="A100-40GB: MMoE Gate Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-full-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-full-1-light.svg"><img src="assets/bench/ml-recsys-full-1-light.svg" alt="A100-40GB: 6-Kernel Serve (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-full-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-full-2-light.svg"><img src="assets/bench/ml-recsys-full-2-light.svg" alt="A100-40GB: 6-Kernel Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-full2-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-full2-1-light.svg"><img src="assets/bench/ml-recsys-full2-1-light.svg" alt="A100-40GB: 9-Mod Serve (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-full2-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-full2-2-light.svg"><img src="assets/bench/ml-recsys-full2-2-light.svg" alt="A100-40GB: 9-Mod Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-fp8-quant-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-fp8-quant-1-light.svg"><img src="assets/bench/ml-fp8-quant-1-light.svg" alt="A100-40GB: FP8 Dual Quant (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-fp8-quant-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-fp8-quant-2-light.svg"><img src="assets/bench/ml-fp8-quant-2-light.svg" alt="A100-40GB: FP8 Quant/Deq (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-ln-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-ln-1-light.svg"><img src="assets/bench/ml-recsys-ln-1-light.svg" alt="A100-40GB: Fused LN Narrow (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-ln-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-ln-2-light.svg"><img src="assets/bench/ml-recsys-ln-2-light.svg" alt="A100-40GB: Fused LN/RMS (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-hstu-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-hstu-1-light.svg"><img src="assets/bench/ml-recsys-hstu-1-light.svg" alt="A100-40GB: HSTU Attn Fwd (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-recsys-hstu-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-recsys-hstu-2-light.svg"><img src="assets/bench/ml-recsys-hstu-2-light.svg" alt="A100-40GB: HSTU Attn Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-adamw-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-adamw-1-light.svg"><img src="assets/bench/ml-adamw-1-light.svg" alt="A100-40GB: AdamW BF16 (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-adamw-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-adamw-2-light.svg"><img src="assets/bench/ml-adamw-2-light.svg" alt="A100-40GB: AdamW BF16+FP8 (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-swiglu-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-swiglu-1-light.svg"><img src="assets/bench/ml-swiglu-1-light.svg" alt="A100-40GB: SwiGLU Fwd (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-swiglu-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-swiglu-2-light.svg"><img src="assets/bench/ml-swiglu-2-light.svg" alt="A100-40GB: SwiGLU Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-qkv-rope-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-qkv-rope-1-light.svg"><img src="assets/bench/ml-qkv-rope-1-light.svg" alt="A100-40GB: QKV+RoPE Fwd (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-qkv-rope-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-qkv-rope-2-light.svg"><img src="assets/bench/ml-qkv-rope-2-light.svg" alt="A100-40GB: QKV+RoPE Train (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-h100-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-h100-1-light.svg"><img src="assets/bench/ml-h100-1-light.svg" alt="2xH100 NV18: 70B TP2 Decode (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-h100-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-h100-2-light.svg"><img src="assets/bench/ml-h100-2-light.svg" alt="2xH100 NV18: 8B FSDP2 Train (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-b300-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-b300-1-light.svg"><img src="assets/bench/ml-b300-1-light.svg" alt="1xB300 288GB: 70B/405B (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-b300-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-b300-2-light.svg"><img src="assets/bench/ml-b300-2-light.svg" alt="4xB300 NVLink-5: TP4/DP4 (ms)" width="390"></picture>
</p>

### Stack Charts: NVIDIA A100 GPU, AlienDB, AlienWeb & AlienDW

In addition to the core language, concurrency, and CPU ML charts above, `update-bench-docs.aln` renders four linear-scale stack charts directly from checked-in benchmark JSONs:

- **Alien-ML on NVIDIA A100-80GB & 4xA100-40GB** ([single-GPU JSON](../bench/ml/results_a100_infer.json), [multi-GPU JSON](../bench/ml/results_a100_multigpu.json), [ML Guide](ML-GUIDE.md#nvidia-a100-gpu-stack-1380-0-spill-ptx-kernels)):

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-1-light.svg"><img src="assets/bench/ml-a100-1-light.svg" alt="Alien-ML vs PyTorch A100-80GB: Decode B=1 (ms/tok)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-2-light.svg"><img src="assets/bench/ml-a100-2-light.svg" alt="Alien-ML vs PyTorch A100-80GB: Prefill S=512 (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-3-light.svg"><img src="assets/bench/ml-a100-3-light.svg" alt="Alien-ML vs PyTorch A100-80GB: Batched Decode B=8 (ms/step)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-4-light.svg"><img src="assets/bench/ml-a100-4-light.svg" alt="Alien-ML 4xA100: Multi-GPU TP and FSDP Training (ms)" width="390"></picture>
</p>

- **AlienDB vs. 6 Open-Source Databases** ([raw JSON](../bench/db/results.json), [AlienDB Guide](ALIEN-DB-GUIDE.md#11-head-to-head-benchmarks-7-databases--mobile-hardware), [AlienDB Mobile results](../bench/db_mobile/results.json), [R2 mmap JSON](../bench/db_mobile/results_r2_mmap.json), [W3/W4 JSON](../bench/db_mobile/results_w3w4.json), [W7 vector JSON](../bench/db_mobile/results_w7_vector.json), [sizes JSON](../bench/db_mobile/results_sizes.json), [seal JSON](../bench/db_mobile/results_seal.json), [AlienDB Mobile Guide](ALIEN-DB-MOBILE-GUIDE.md)):
  - **AlienDB Mobile (`-O1` profile gz9 footprints, `0` dead runtime leaks):** `local` **189.3 KiB** Wasm32 / **350.0 KiB** AArch64; `core` **254.0 KiB** Wasm32 / **455.0 KiB** AArch64; `search` **338.5 KiB** Wasm32 / **579.1 KiB** AArch64; `full` **395.4 KiB** Wasm32 / **656.4 KiB** AArch64.
  - **AlienDB Mobile vs SQLite3 `3.34.1` WAL+FTS5 (`100k` docs, `8,000` keystrokes, exact parity):**
    - Search, bulk load & batch leads: bulk load **6.21 s** (**1.66x** vs `10.32 s`), 1-2 char prefix **3.50 / 22.08 us** p50/p99 (**35.0x / 121.2x**), 3+ char prefix **2.29 / 33.13 us** p50/p99 (**40.8x / 75.2x**), static-rank 1-2 char **1.07 / 2.18 us** p50/p99 (**18,799x / 18,462x**), BM25 **9.88 / 127.10 us** p50/p99 (**48.3x / 589.5x**), 50-row range **5.57 us** (**2.42x**), 1k-row update **0.90 ms** (**59.3x**), and zero-copy reopen **3.76 ms**.
    - POSIX `mmap` zero-copy reopen, `ADMS v2` block-CRC lazy open & O(1) dirty RAM (`results_r2_mmap.json`, isolated reopen): `100k` warm full-CRC32C reopen **1.94 ms**, lazy block-CRC reopen **0.58 ms** (**676 KiB** anon RAM, **5.41 MiB** VmHWM), evicted `open+q1+q100` **7.29 ms** (**2.99x** faster than SQLite3 `mmap=0` `21.77 ms`), evicted `q100` **1.51 ms** (**13.04x** faster than SQLite3 `19.63 ms`).
    - Durable POSIX WAL, sync & encryption (`results_w3w4.json` `durability=full` `mmap=64M`, `results_seal.json`): W3 PK read **0.66 us** p50 (**5.18x** SQLite3 `3.42 us`), 50-row range **10.11 us** (**2.23x** vs `22.54 us`), single-row commit **4.10 ms** p50 (**1.11x** vs `4.55 ms`; SQLite3 leads commit ops/s `188.4` vs `159.0`), 1k-row batch commit **6.92 ms** (**2.19x** vs `15.13 ms`), `10k`-row `ADMC` W4 sync **115.00 ms** (`87.0k diff-rows/s`), and `ADME v1` **653.2 / 677.1 / 4,314.7 MB/s** seal/open/64 KiB chunk.
    - Persistent HNSW vector & hybrid RRF (`results_w7_vector.json`, `ADMH-v1`, 10k vectors, bit-identical reopen): `dim=128` **0.256 ms** p50 (**3.9k QPS**, `99.4%` Recall@10, **4.19x** Alien brute-force, **42.59 ms** reopen = **18.66x** rebuild, **0.567 ms** hybrid RRF; C11+SQLite3 exact `0.253 ms`); `dim=384` **0.427 ms** (**2.4k QPS**, `99.0%` Recall@10, **6.91x** Alien brute-force, **1.65x** C11+SQLite3 exact `0.705 ms`, **116.21 ms** reopen = **17.35x** rebuild, **0.724 ms** hybrid RRF).
    - Zero-copy POSIX `mmap` `VectorSegView` (`results_r2_vector.json`, `16.6 MB` `ADMH v1`, exact parity `35255dbef3a849b2`): warm reopen **2.14 ms** (**22.2x** faster than `47.53 ms` `admv_heap`) at **2,100 KiB** dirty anon RAM (**39.5x** lower than `82,884 KiB` heap), and certified SIMD mode (`ADM_VEC_IMPORT_CERTIFY_LANES`, 4-row AVX2+FMA / NEON `ext-bytes-f32-dot-batch` + exact scalar `f64` top-k rescore) hits **0.161 ms** p50 / **0.230 ms** p99 ANN (`99.2%` Recall@10, `2,108 KiB` anon RAM, **6.91x** faster than prior scalar `1.113 ms`, matching in-process `admv_heap` `0.141 ms` p50 / `0.212 ms` p99 across the C-host pthread RPC boundary).
    - SQLite3 leads: zero-CRC lazy open latency & total VmHWM (`0.38-0.38 ms` warm / `1.07-1.10 ms` evicted open and `3.6 MiB` VmHWM vs Alien `ADMS v2` lazy `0.58 ms` warm / `4.22 ms` evicted at `5.41 MiB` VmHWM due to static AOT `.text` + upfront CRC32C verification).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-mobile-sizes-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-mobile-sizes-light.svg"><img src="assets/bench/db-mobile-sizes-light.svg" alt="AlienDB Mobile profile binary sizes (Wasm32 vs AArch64 gzip-9 KiB)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-mobile-search-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-mobile-search-light.svg"><img src="assets/bench/db-mobile-search-light.svg" alt="AlienDB Mobile vs SQLite3 FTS5 100k matched keystroke search latency" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-mobile-open-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-mobile-open-light.svg"><img src="assets/bench/db-mobile-open-light.svg" alt="AlienDB Mobile vs SQLite3 100k load, open-view, and durable WAL OLTP" width="390"></picture>
</p>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-1-light.svg"><img src="assets/bench/db-1-light.svg" alt="AlienDB: 500k PK Lookup (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-2-light.svg"><img src="assets/bench/db-2-light.svg" alt="AlienDB: 50k Secondary Index (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-3-light.svg"><img src="assets/bench/db-3-light.svg" alt="AlienDB: 1M Columnar Agg (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/db-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/db-4-light.svg"><img src="assets/bench/db-4-light.svg" alt="AlienDB: 50k Bulk Load (ms)" width="390"></picture>
</p>

- **AlienWeb vs. C, Go & Node.js** ([raw JSON](../bench/web/results.json), [AlienWeb Guide](ALIEN-WEB-GUIDE.md#benchmarks-and-tuning)):

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-1-light.svg"><img src="assets/bench/web-1-light.svg" alt="AlienWeb W1: Dynamic JSON API (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-2-light.svg"><img src="assets/bench/web-2-light.svg" alt="AlienWeb W3: Typed Binary RPC (RPC/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-3-light.svg"><img src="assets/bench/web-3-light.svg" alt="AlienWeb W4: Escaped SSR HTML (pages/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-4-light.svg"><img src="assets/bench/web-4-light.svg" alt="AlienWeb W8a: HTTP + 10k KV (req/s)" width="390"></picture>
</p>

- **AlienDW vs. DuckDB 2.0.1, Polars 2.2.0, DataFusion 55.0.0, chdb 4.5.1 & SQLite 3.53.1** ([raw JSON](../bench/dw/results.json), [AlienDW Guide](ALIEN-DW-GUIDE.md#5-benchmarks)):
  - Leads every query across all four interleaved quiet-core CPU suites (Core 1M, TPC-H SF1, ClickBench 1M, and Direct-on-Disk Parquet 6M):
    - **TPC-H SF1 (`T=8`, 22 queries):** **331.1 ms** total (**2.46x** DuckDB `2.0.1` `815.7 ms`, **3.63x** DataFusion `55.0.0` `1,201.8 ms`, every query **1.11x-7.85x** faster)
    - **ClickBench 1M (`T=8`, 13 queries):** **4.66 ms** total (**11.6x** faster than DuckDB `2.0.1` `54.3 ms`)
    - **6M-row direct-on-disk `io_uring` Parquet ([runner](../bench/dw/bench_w8b_parquet_lake.aln)):** `PQ1` **0.28 ms**, `PQ3` **3.58 ms** (**1.17x** Polars `4.19 ms`), `PQ4` **25.81 ms** (**1.12x** DuckDB `28.80 ms`), `PQ5` **1.45 ms** (**1.55x** Polars `2.25 ms`)
    - **Edge Wasm footprint:** stripped `AlienDW-Lite` Wasm32 is **16.2 KiB** `gzip -9 -n` (`42.1 KiB` raw, **>800x** smaller than DuckDB-Wasm)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/dw-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/dw-1-light.svg"><img src="assets/bench/dw-1-light.svg" alt="AlienDW Q1: Filtered Scan and Agg (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/dw-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/dw-2-light.svg"><img src="assets/bench/dw-2-light.svg" alt="AlienDW Q3: Top-20 Group-By (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/dw-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/dw-3-light.svg"><img src="assets/bench/dw-3-light.svg" alt="AlienDW Q4: Star Hash Join (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/dw-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/dw-4-light.svg"><img src="assets/bench/dw-4-light.svg" alt="AlienDW Q5: String Filter and Group (ms)" width="390"></picture>
</p>

- **AlienTouch Live iOS 26.2 & Android 15 Iteration Suite:**
  - **1-line `AMDP v1` live push:** **5.58 ms** iOS (`176 B` delta vs `1.48 s` warm SwiftUI rebuild+install+launch / `0.77 s` warm `swiftc`, **266x**) / **1.28 ms** Android (`104 B` delta vs `5.91 s` Android SDK rebuild+install+launch, **4,613x**).
  - **10K scroll (p50 / max):** **208.6 us** p50 / **2.72 ms** max iOS (**0.00%** 120 Hz jank) / **452.5 us** p50 Android.
  - **Touch-to-frame (p50 / max):** **24.3 us** p50 / **242.8 us** max iOS / **277.0 us** p50 Android.
  - **Live app shootout (`AlienPic`):** iOS cold-start **156.0 vs 178.1 ms** SwiftUI (`119.5 ms` zero-VM AOT) with **38.1 vs 49.2 MiB** peak RAM (`19.38 MiB` AOT); Android cold-start **203 vs 738 ms** Native SDK (`3.64x`) with **56.1 vs 90.3 MiB** peak PSS.
  - **Engine W1-W5 (best Alien arm `#1` on 5/5 vs fastest V8 JIT arm, 30-run per-frame `p50`) & 120 Hz `ScrollView` fast scroll:** `alien-aot-release` **111.05 / 132.64 / 9.17 / 3.26 / 21.93 us** (`#1` on `w1`..`w4`) and pure-Alien `alien-native` **130.30 / 149.58 / 11.88 / 3.82 / 20.73 us** (`#1` overall on `w5`; beats `js-boundary-v8-jit` by `1.86x-4.83x` across `w1`..`w5`, trailing `pure-js-v8-jit` on `w3` by `1.52 us` due to `AMBP v1` wire framing); 64-row `AM_VIEW_SCROLL_VIEW` intra-frame scroll drops `43.99 -> 0.24 us` p50 C11 (**183.3x**) and `16.44 -> 0.99 us` avg pure Alien (**16.6x**, `0 B` slab growth).
  - **Direct ARM64 AOT & Web/PWA footprint:** **9.17 us** min / **9.67 us** p50 pinch on Apple Silicon M4 Pro (**1.13x** p50 vs Clang `-O2` `10.88 us`), **1.46 us** min / **1.58 us** p50 `w3_lazy10k` (**1.06x** p50 vs Clang `-O2` `1.67 us`), direct `TgtIosSimArm64` (`PLATFORM_IOSSIMULATOR=7`) + `AM_PROFILE_UI_V1=2` verified live under Apple `ld64 -Wl,-fatal_warnings` against Xcode iOS 27.1 Simulator SDK on iPhone 17 Pro / iOS 26.2 Simulator runtime, **64.80 KiB** (`66,357 B` gz9) cold Web/PWA shell (**30.23 KiB** / `30,959 B` AOT-only core, including 120 Hz `AM_VIEW_SCROLL_VIEW` fast scroll; `17.48 KiB` `core-js`; `16.80 / 18.90 KiB` pure-Wasm32 core modules with `poly_rt_hits=0`), and **475** public (**504** total) core/host + **35** compiler-extracted (**510** combined) Init-only Lean 4 proofs.
  - **Data & visuals:** [`head_to_head_report.json`](../bench/touch/head_to_head_report.json), [`app_shootout_report.json`](../bench/touch/app_shootout_report.json), [`iteration_timings_ios.json`](../bench/touch/iteration_timings_ios.json), [`iteration_timings_android.json`](../bench/touch/iteration_timings_android.json), [combined side-by-side capture GIF](assets/touch-iteration-combined.gif), [AlienTouch §10](TOUCH.md#10-live-60-fps-alienpic-showcase--high-fps-capture-pipeline).
- **AlienAudio Real-Time DSP (`Apple M4 Pro` arm64, `128` frames @ `48 kHz`, `0`-ULP parity; [`results_mac_a64.json`](../bench/audio_rt/results_mac_a64.json), [`results.json`](../bench/audio_rt/results.json), [`results_w45.json`](../bench/audio_rt/results_w45.json), [Audio DSP Guide](AUDIO-DSP.md)):**
  - **Freestanding C11 emitted DSP (`0` libc symbols, full public ABI) on Apple M4 Pro vs JUCE `8.0.6`:** `W1_biquad8` **1.28 us** (`2,081x` real-time, **2.81x** JUCE `3.59 us`, beats both bare C++ scalar `1.41 us` and `-ffast-math` `1.36 us`), `W2_svf16` **0.92 us** (`2,893x` real-time, **2.24x** JUCE `2.06 us`), `W3_synth64` **22.75 us** (`117x` real-time, beats bare C++ scalar `23.38 us`), and `W6_comp_lim` **3.20 us** (`833x` real-time, **1.48x** JUCE `4.75 us`, at parity with bare C++ scalar `3.19 us`).
  - **Direct AArch64 NEON (`a64_regalloc`, zero Clang, 5/5 sweep vs JUCE `8.0.6`, 10/10 macOS `SIGPROF` `x29` backtraces, iOS `135.1 KiB` dylib, physical Android 17 `SM-S931U1` Snapdragon 8 Elite + Android 16 `SM-S911U1` 20/20 0-ULP pass):** `W1_biquad8` **1.34 us** (`1,985x` RTF, **2.67x** JUCE, beats bare C++ scalar `1.39 us` and ties `-ffast-math` `1.34 us`), `W2_svf16` **0.89 us** (`2,994x` RTF, **2.32x** JUCE / **1.65x** C++ scalar, beats Clang C11 `0.92 us`), `W3_synth64` **16.63 us** (`160.4x` RTF, **beats BOTH bare `<arm_neon.h>` C++ SIMD `17.81 us` (`1.07x`) and JUCE `17.38 us` (`1.05x`)**, **1.37x** Clang C11), `W5_freeverb` **1.41 us** (`1,896x` RTF, **1.56x** JUCE `2.19 us`), and `W6_comp_lim` **3.44 us** (`776x` RTF, **1.38x** JUCE), plus **6/6 Opus DSP direct NEON sweep over Apple Clang `-O3` (`1.27x-1.89x`) and NDK Clang `-O3` (`1.45x-2.31x`)** (M4 Pro: `silk_resamp_{8,12,16}k` **0.44/0.67/0.56 us**, `pitch_xcorr` **0.93 us**, `celt_imdct_960` **1.71 us**, `celt_mdct_960` **2.40 us**; Galaxy S25 Android 17: direct NEON wins **14/20** vs NDK Clang including `silk_resamp` **0.48-0.50 us**, `celt_imdct_960` **1.68 us**, `W3_synth64` **16.42 us**, `zdf_ladder` **12.12 us**, and `fm4_synth` **18.91 us**).
  - **Direct x86-64 AVX2/FMA 256-bit YMM (`4/4` `#1` core sweep vs bare C++ `-O3` + `6/6` `#1` Opus DSP sweep vs `libopus 1.5.2`, zero Clang) & Direct `wasm32` SIMD128 (`results.json`):** Direct audited 256-bit YMM `alien_x64_avx2` sweeps every native x86-64 core workload, beating even bare C++ `-O3 -ffast-math` on W1/W2/W3 (`W1_biquad8` **1.04 us** = **2.17x** C++ scalar / **1.96x** `-ffast-math`; `W2_svf16` **1.22 us** = **1.28x** C++ SIMD / **1.06x** `-ffast-math`; `W3_synth64` **19.23 us** = **1.94x** C++ SIMD / **1.65x** `-ffast-math`; `W6_comp_lim` **5.85 us** = **1.02x** C++ scalar / **1.09x** C11). Direct `wasm32` SIMD128 leads 7/8 Node V8 & Bun JSC runs (`W1` **2.36 / 2.64 us** = **2.33x / 3.95x**, `W2` **1.96 / 2.12 us** = **1.13x / 1.13x**, `W3` **44.57 / 55.09 us** = **1.26x / 1.04x**, `W6` **7.46 / 7.33 us** = `0.99x` V8 / **1.16x** JSC) with compacted neural/DSP `.wasm` binaries (`w7_rnn_vad` **29.7 KB**, `-52.8%`; `ns_48k` **20.8 KB**, `-59.4%`; `pitch_shift` **23.4 KB**, `-33.0%`; `synth64` **9.8 KB**, `-23.2%`; `opus_audition.wasm` **228.7 KB**).
  - **Spectral, convolution & spatial footprint (`results_w45.json`, `48 kHz`, `0-ULP` cross-backend):** `W4` 1s stereo conv **37.54 / 34.47 us** (`71.0x / 77.4x` RT; dynamic `KTable` **37.22 / 34.33 us** in `13.6 KB` `.wasm`, 59x smaller), `W5` stereo Freeverb (`5.6 KB` `.wasm`), `binaural_hrtf` (`18.0 KB` `.wasm`), `pitch_shift` (`35.0 KB` `.wasm`, `0.00e+00` unity err, `>85 dB` purity, exact `L+R==0`), `multiband_comp3` (`12.9 KB` `.wasm`, `0.0002 dB` flat), and `W10a` music chain **38.42 / 57.31 us**.
  - **Voice DSP vs WebRTC `1.3` (`100%` 6,400-frame VAD parity, `88.1-119.0 dB` NS SNR, `105.1-106.9 dB` AGC2 SNR, `50.84 dB` AEC ERLE / `37.38 dB` SI-SDR, 248 Lean 4 theorems, [Live DSP Studio](https://alienlang.github.io/alien/audio/), [Showcase GIF](assets/alien-audio-dsp-showcase.gif)):**
    - Freestanding C11 leads every compared WebRTC `1.3` `-O3` benchmark: `W9` AEC vs WebRTC AEC3 **9.19 vs 78.85 us/10ms** (**8.58x** faster; direct x86-64 AVX2 **12.09 vs 80.54 us/10ms**, **6.66x** faster, `54.36 vs 29.51 dB` speech ERLE, `16.88 vs 10.23 dB` speech DT SI-SDR), `W7` VAD **0.98 vs 0.99 us** (16 kHz) and **3.43 vs 4.37 us** (48 kHz, **1.27x**), `W8` NS **4.39 vs 5.62 us** (16 kHz, **1.28x**) and **8.74 vs 12.91 us** (48 kHz, **1.48x**), `W10b` full voice chain **7.17 vs 9.42 us** (16 kHz, **1.31x**) and **15.95 vs 25.00 us** (48 kHz, **1.57x**), `W7` RNN-VAD **11.26-12.14 vs 29.29-31.29 us** (**2.58x-2.61x** faster across `16/24/32/48 kHz`, `F1=1.0`, `29.7 KB` `.wasm`), and `W10b_full` **19.71 / 27.21 / 28.31 vs 44.92 / 56.38 / 54.01 us** (**1.91x-2.28x** faster than WebRTC APM, `99.47%-100.0%` agreement, `+10 ms` SKBlock framing).
    - Direct Node V8 `wasm32` SIMD128 (`4.63 us` `W8` 16 kHz, `6.98 us` `W10b` 16 kHz, `24.39 us` `W10b` 48 kHz) also beats native C++ WebRTC `1.3` on those three workloads; `W9` 16 kHz dual-filter AEC runs in **8.42 us** C11 / **14.14 us** `wasm32` (`950.2x / 565.9x` RT).
  - **Neural Speech Denoiser (`W8b` vs `xiph/rnnoise v0.1.1`) & Pure-Alien RFC 6716 Opus (`vs libopus 1.5.2`):** `w8b_neural_ns` (`100.1 KB` gz `.wasm`, `83.1-85.4 dB` parity SNR, VAD `F1=1.0`) beats native C `rnnoise` across Linux x86-64, Wasm32, Apple M4 Pro, and Android C11 via 256-bit YMM & NEON GEMV emitters: **53.64 us** direct x86-64 AVX2/FMA (**2.96x** vs `158.81 us` C), **42.30 us** Linux C11 (**3.75x**), **65.31 us** Node V8 Wasm32 SIMD128 (**2.43x** native C), **76.05 us** Bun JSC Wasm32 (**2.09x**), **47.00 us** Apple M4 Pro direct NEON (**1.70x** vs `80.00 us` C) / **29.00 us** M4 Pro C11 (**2.76x**), and **44.24 us** physical Android 16 `SM-S911U1` C11 (**1.05x** vs `46.39 us` C); pure-Alien Opus passes **12/12 official RFC 8251 conformance vectors**, achieves **4/4 `100.0%` DEC `opus_compare`** plus `silk16m` ENC `2.85 < libopus 3.08`, and beats both `libopus 1.5.2` AVX2 and Clang `-O3` C11 on **6/6 audited DSP kernels in direct x86-64 AVX2** (`celt_imdct_960` **1.41x**, `celt_mdct_960` **1.26x**, `pitch_xcorr` **1.62x**, SILK resamplers **5.95x-6.29x** direct x86-64 / **3.48x-3.67x** C11) plus **6/6 direct NEON wins over Clang `-O3` on M4 Pro (`1.27x-1.89x`) and Android 17 Galaxy S25 (`1.45x-2.31x`)**, while 8-wide YMM widening drives `zdf_ladder` (`12.41 vs 14.13 us`, **1.14x** vs Clang AVX-512), `shimmer_delay` (**1.52x**), `tape_sat` (**1.07x**), `granular` (**1.01x**), and `fm4_synth` (`23.89 vs 23.79 us`).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/audio-rt-mac-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/audio-rt-mac-light.svg"><img src="assets/bench/audio-rt-mac-light.svg" alt="Alien Audio DSP: Apple M4 Pro Direct NEON vs JUCE 8.0.6" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/audio-rt-voice-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/audio-rt-voice-light.svg"><img src="assets/bench/audio-rt-voice-light.svg" alt="Alien Audio DSP: Spectral and Voice vs WebRTC 1.3" width="390"></picture>
</p>

- **AlienGames Wasm32 Runtime, Footprint & Live Hot-Reload (`G1-G4`, 4/4 #1 vs measured JS `Float64Array` & Node V8 Go Wasm; per-run exact determinism & `< 1e-4` raw cross-engine checksum agreement; [`results.json`](../bench/games/results.json), [AlienGames Guide](ALIEN-GAMES-GUIDE.md), [Live 9-Game Showcase](https://alienlang.github.io/alien/games/)):**
  - `G1` (`6,512` entities/tick x 300 ticks, checksum `6801931.0691`): #1 on both Bun JSC (**8.75 ms**, `29.18 us/tick`, **1.29x** faster than JS `11.30 ms`; `c11`/`rust` Wasm not run by this harness) and Node V8 (**8.93 ms**, `29.76 us/tick`, **1.29x** faster than JS `Float64Array` `11.51 ms` and **1.55x** faster than Node V8 Go Wasm `13.81 ms`).
  - `G2A` (`200` dynamic circles x 300 ticks, checksum `335502.0419`): #1 on both Bun JSC (**10.36 ms**, `34.52 us/tick`, **1.09x** vs JS `Float64Array` `11.29 ms`, ranges overlap `10.34-13.38` vs `10.99-15.68 ms`, `483x` under 60 Hz budget) and Node V8 (**10.61 ms**, `35.37 us/tick`, **1.34x** faster than JS `Float64Array` `14.18 ms` and **1.71x** faster than Node V8 Go Wasm `18.14 ms`, `471x` under 60 Hz budget), driven by Wasm32 SIMD128 `f64x2.gt` + `i64x2.bitmask` AIR-L distance vectorization, 2-param PTW + read-only PWF, and polymorphic `lpres`/return-range/Cousot-threshold IPA.
  - `G3` (gzip-9 footprint): benchmark kernel **21.9 KiB** (`22,463 B`) vs Go Wasm `583.2 KiB` (**26.58x** smaller); all 9 live 2D & 3D games **33.7-41.5 KiB** gz9 (*Void Sentinel 3D* `33.7 KiB`, *Plasma Rift* `37.0 KiB`, *Kepler Dash* `37.9 KiB`, *Aether Drift 3D* `38.4 KiB`, *Hyperion 3D* `39.4 KiB`, *Titan Defense* `39.6 KiB`, *Swarm of Gliese* `40.2 KiB`, *Nebula Drop* `40.3 KiB`, *Saucer Breaker* `41.5 KiB`) plus `8.5 KiB` host, `11.3 KiB` WebGL2 HDR+3D renderer, `3.7 KiB` synth64, and **29.0 KiB** `livec`.
  - `G4` (compile & live mutation): *Saucer Breaker* compiles in **592.95 ms** `-O1` (`41.4 KiB` gz9) / **1,052.32 ms** `-O2` (`50.4 KiB` gz9); headless Node `AGMP v1` compile-to-frame-generation live edits (`100/100` applied; excludes browser Worker IPC & display RAF) hit **0.241 ms** `livec` p50 and **1.573 ms** E2E p50 (`2.240 ms` p95, `2.532 ms` p99, `2.923 ms` max, `100%` within `16.67 ms`), backed by **140** public (**148** total) Lean 4 proofs (`G-P1..G-P20`, including standalone extracted guard-kernel specs `G-P19`/`G-P20`) and a 2,000-program `AGMP v2` Wasm 1.0 == reference differential oracle.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/aliengames-benchmarks-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/aliengames-benchmarks.svg"><img src="assets/aliengames-benchmarks.svg" alt="AlienGames Wasm32 Benchmarks: Speed, Footprint and Live Hot-Reload" width="390"></picture>
</p>

- **AlienWeb TechEmpower-Style 5-Endpoint HTTP + AlienDB Suite:**
  - Fastest across all 5 endpoints vs Go, Bun, Node.js, and Python + SQLite (pinned disjoint cores, non-overlapping wins on every endpoint):
    - `/json`: **454.0k req/s** (**1.55x** Bun, **2.49x** Go)
    - `/db`: **342.4k req/s** (**1.44x** Bun, **1.83x** Go)
    - `/queries?queries=20`: **299.7k req/s** (**1.55x** Bun, **2.09x** Go)
    - `/fortunes`: **346.4k req/s** (**2.51x** Bun, **6.26x** Go)
    - `/updates?queries=20`: **279.6k req/s** (**1.92x** Bun, **2.23x** Go)
  - See [`bench/web/techempower/README.md`](../bench/web/techempower/README.md) and [`docs/assets/alienweb-benchmarks.svg`](assets/alienweb-benchmarks.svg).
- **AlienOS (IPC, Layer-0, Bare-Metal `/dev/kvm`, K3 Multi-Domain MMU, K4 1,000-Domain Density & KVM Boot):**
  - **IPC & Layer-0:** Pinned IPC **142.0 ns** (vs Go `373.3 ns`, `2.63x`); 4-CPU fan-out **10.10M req/s** (vs `6.81M`, `1.48x`); supervised recovery **3.65 us**; Layer-0 controls beat GCC `-O3` (`ring` `-9.1%`, `frame` `-4.6%`).
  - **Bare-metal `/dev/kvm` Ring-3 -> Ring-0 `SYSCALL`/`SYSRET`:** **5/5** functional workloads beat bare-metal GCC `-O3` (`0.916x–0.998x` across 5 VMM procs: `cap_check` `0.916x`, `pte_map` `0.933x`, `ipc_send_recv` `0.954x`, `cap_mint_check_revoke` `0.979x`, `frame_alloc_free` `0.998x`; `null` control at `0.999x` ceiling).
  - **K3 multi-domain hardware-MMU `/dev/kvm`:** `353.6 cyc` CR3+PCID IPC (`0.99x` C / `10.1x` Linux `pipe2`), `#PF` demand paging (`4.8x` Linux / `1.00x` C), fault+respawn (`106x` Linux), polled SMP IPC (`4.3%` faster than C `-O3`).
  - **K4 1,000-domain density:** hardware KVM reaches READY in **23.7 ms** (**6.18x** Linux `146.1 ms`; fresh spot-check `25.28` vs `142.88 ms`, `5.65x`), plus 4-stage closed-loop RPC and 100-fault recovery storm.
  - **Equal-width ACR vs Go ([`acr_go_results.json`](../bench/alien_os/density/acr_go_results.json)):** Compact ACR uses **1.84x-3.37x** less READY PSS than Go and leads READY launch on all 4 workloads (`0.756-1.200 ms` vs `1.442-1.628 ms`); on sweeps, ACR leads 3 of 4 workloads (`density_1000` 1w hot `0.235` vs `0.350 ms` = `1.49x`, `density_1000` 4w default `0.201` vs `0.235 ms` = `1.17x`, `density_matched_1` 1w hot `0.321` vs `0.415 ms` = `1.29x`), while Go leads 4w matched handoff (`0.209`/`0.220 ms` vs ACR hot `0.253 ms` / default `0.311 ms`).
  - **KVM boot:**
    - Selective dirty-page warm reset: **203.5 us** to banner, **221.2 us** to `ps`, **78.3 us** restore-only.
    - Full warm reset: **761.5 us**; cold KVM boot: **1.67 ms**.
  - **SMP + `virtio-net`:** **7/7** direct-call leaves beat GCC `-O3` (`0.933x` 31-round geomean; [SMP + Net guide](ALIEN-OS-SMP-NET.md), [`smp_net_results.json`](../bench/alien_os/smp_net_results.json), [`bench-os-smp-net.svg`](assets/bench-os-smp-net.svg)).
  - **AlienNet (`-O2` + Typed Alien-S S2 leaves vs matched `gcc -O3 -march=native` and `rustc -C opt-level=3 -C target-cpu=native`, 9/9 exact unique ID + per-round checksum parity on the shared fixtures, 8/9 #1 vs Rust and 5/9 #1 vs C11 with remaining 4 S2 leaves at 0.91x-1.00x WIP [0.02-13.92 ns], x86-64 + AArch64 `--strict-unpriv` MIR PASS, 3-round pinned runs with 9/9 matched warmup counts `2000/2000/1000/1000/2000/500/500/2000/100`; single-run pure `-O2` shadow timings for the 6 S2 rows are recorded separately in `pure_o2_p50_ns`):**
    - `os-net-zone-v4` (S2 leaf): **2.96 ns** p50 (`4.81 ns` p99) vs C11 `3.06 ns` (**1.03x**) and Rust `3.17 ns` (**1.07x**; target `< 10 ns`).
    - `os-net-zone-v6` (S2 leaf): **2.88 ns** p50 (`7.07 ns` p99) vs C11 `3.06 ns` (**1.06x**) and Rust `2.73 ns` (`0.95x`, WIP; target `< 20 ns`).
    - `os-net-tx-chunk-ok` (S2 leaf): `6.61 ns` p50 (`10.98 ns` p99) vs C11 `6.48 ns` (`0.98x`, WIP) and Rust `7.16 ns` (**1.08x**; target `< 30 ns`).
    - `os-net-dial-allowed-core` (S2 leaf): `10.47 ns` p50 (`23.98 ns` p99) vs C11 `10.45 ns` (`1.00x`, WIP) and Rust `13.36 ns` (**1.28x**; target `< 60 ns`).
    - `l2l3-eth-build-pad` (50 B to 60 B caller-owned general loop, S2 leaf): `8.77 ns` p50 (`13.44 ns` p99) vs C11 `8.21 ns` (`0.94x`, WIP) and Rust `10.78 ns` (**1.23x**).
    - `os-net-url-parse` (`-O2`, alternating 2 HTTPS fixture URLs incl. fragment): **102.37 ns** p50 (`227.04 ns` p99) vs C11 `279.74 ns` (**2.73x**) and Rust `276.60 ns` (**2.70x**).
    - `os-net-policy-validate` (matched S2/C11/Rust wire validator on 364 B `t2h` host-mode `AOSN1` v3 fixture with DoH resolver `/dns-query`, `/v1/photos`, and empty interface/host-map tables; single-run pure `-O2` struct validator in `pure_o2_p50_ns`): `147.58 ns` p50 (`272.29 ns` p99) vs C11 `133.66 ns` (`0.91x`, WIP) and Rust `181.59 ns` (**1.23x**).
    - `os-net-http1-resp-feed` (200 OK 3-header head + body, `-O2`): **126.53 ns** p50 (`184.38 ns` p99) vs C11 `219.87 ns` (**1.74x**) and Rust `399.36 ns` (**3.16x**).
    - `net-broker-admit` (`S0..S1` O(1) hash-map request and name-gate admission, `-O2`): **804.91 ns** p50 (`1,047.97 ns` p99) vs C11 `849.59 ns` (**1.06x**) and structural-sharing `Rc<HashMap>` Rust `1,045.67 ns` (**1.30x**).
    - Comparative AlienNet v3 suites (fail-closed 3-round median pinned runs; [`bench/os_net/results.json`](../bench/os_net/results.json), [Suite README](../bench/os_net/README.md)):
      - IPv4/TCP userspace ring on dual-stack stacks **3.94M / 3.99M seg/s** (`0.180 / 0.200 us` p50, **4,647.8 MiB/s** at 1,220 B, live authority refresh + non-fragmented IPv4 src/dst IP + port + RFC 5961 + RX payload copy + full 40 B IPv4+TCP ACK on pre-accepted `WireRing` slot), beating custom-pbuf C11 `lwIP 2.2.0` (`3.06M / 2.80M seg/s`, matched RX copy + `tcp_ack_now`, `tx_pkts = 5301`, **1.29x / 1.43x**) and Rust `smoltcp 0.12.0` (`2.51M / 2.32M seg/s`, `set_ack_delay(None)`, `tx_pkts = 5301`, **1.57x / 1.72x**).
      - In-broker provenance loopback (`SINK=8`, identical `key56` steady-state fast path + payload copy across Alien, C11, and Rust) `8.01M / 7.98M msg/s` (`0.070 / 0.080 us` p50, **9,282.7 MiB/s** at 1,220 B), beating Rust `-O3` on 1,220 B (`7.41M`, **1.08x**) while trailing C11 `-O3` (`11.84M / 10.98M`, `0.68x / 0.73x`, WIP) and Rust `-O3` on 64 B (`10.02M`, `0.80x`, WIP).
      - Matched HTTP/1.1 12-header allocating codec **161.7k ops/s** (`5.758 us` p50, **2.93x** faster than Go `net/http` `55.2k ops/s` / `14.642 us`).
      - Matched HTTP/1.1 12-header zero-alloc response span parser `1.56M ops/s` (tighter `0.651` vs `0.812 us` p99, `0.81x` wall `ops/s` vs C11 `llhttp` `1.94M ops/s`, WIP).
      - Matched HTTP/2 12-header HPACK Huffman + 16 KiB DATA frame **158.0k ops/s** (**2,469.4 MiB/s**, `5.959 us` p50, **1.08x** faster than inline C11 `nghttp2` `146.4k ops/s` / `2,288.0 MiB/s` / `6.480 us`).
      - Standalone HTTP/3 + static non-Huffman QPACK `196.8k ops/s` (`3,074.5 MiB/s`, `4.997 us` p50; unranked reference vs C11 `ls-qpack` Huffman+history `138.3k` / `2,160.3 MiB/s` / `6.911 us`).
      - Matched 16 KiB TLS 1.3 record seal-only **4,903.2 MiB/s** (`2.904 us` p50, **1.09x** faster than OpenSSL 3.5.9 BIO `4,479.2 MiB/s` / `3.154 us`; wrapper `0.080 us`) and bidirectional 16 KiB seal+open `2,184.7 MiB/s` (faster `6.540` vs `7.301 us` p50, `0.98x` wall MiB/s vs OpenSSL 3.5.9 BIO `2,224.8 MiB/s`, WIP).
      - Matched live pure sans-I/O QUIC v1 1-RTT 1,200 B payload client-seal + advancing 4 B PN + AES-128-ECB HP apply/remove + server-open (`acr_quic_sansio` cached per-epoch `SecretSlot`, programmatic exact-token full-packet SHA-256 + RX HP unmask `--verify-vec` parity PASS vs OpenSSL `3.5.9`) `739.1k ops/s` (`845.8 MiB/s`, `1.282 us` p50 vs OpenSSL 3.5.9 EVP `871.5k ops/s` / `997.3 MiB/s` / `1.082 us`, `0.85x`, WIP); `T2-quic-h3` `13.09 MiB` stripped; `T3-Wasm` + JS bridge bundles **148.1-154.9 KiB** gzipped.
    - Footprint: `T0` **0 B** network code/data; `T1` **16 KiB A.6 static data design budget** (`16,384 B`, **0 B** crypto); full standalone `embedded_net_udp.o` `4,109.6 KiB` (`4,208,222 B`) `.text` / `620.0 KiB` (`566,576 B` `.data` + `68,256 B` `.bss`, `4,843,054 B` total; includes the full static Alien runtime, broker, FS store, and demo, which grew alongside recent runtime/broker capabilities).
    - Reproduce: `./build/alien -O2 --lib-dir lib --file bench/alien_os/aliennet_bench.aln --bin /tmp/aliennet_bench_O2 && ALIEN_BENCH_CPU=0 taskset -c 0 /tmp/aliennet_bench_O2 --write`.
    - Source & runner: [`bench/alien_os/aliennet_bench.aln`](../bench/alien_os/aliennet_bench.aln), [`bench/alien_os/aliennet_results.json`](../bench/alien_os/aliennet_results.json), [`bench/alien_os/aliennet_s2_leaves.aln`](../bench/alien_os/aliennet_s2_leaves.aln).
  - **Capstone 4-vCPU KVM vertical slice (`CAP-B1..CAP-B4`, `CAPSTONE_PQ_STAGE1=0` + interleaved `CAP-B4 PQ`, `fsync_medium = tmpfs`, pinned CPUs `72,73,74,75`, `loadavg 46.72 -> 44.62`, `quiet_window = false`, `tsc_khz = 1,198,200`, `max_vcpu_tsc_skew_us = 0 us`, `tsc_skew_rtt_us = 0 us`; [Capstone benchmarks](../bench/alien_os/capstone/README.md), [`results.json`](../bench/alien_os/capstone/results.json), [chart](assets/bench-os-capstone-light.svg)):**
    - `CAP-B1` (V1 cold boot to first dual-band frame): **58.36 ms** wall median (**46.62 ms** guest first flush; `23.19 ms` Stage-1 verify, `16.24 ms` service spawn).
    - `CAP-B2` (V1 signed app vertical slice, `--tab-delay-ms 0`): **473.46 ms** total (medians: **450.24 ms** Root-11 protected exposure, **23.18 ms** OS execution excl. exposure).
    - `CAP-B3` (4-vCPU hardware `#PF` `pf_vec=14` crash-reclaim-respawn, min-RTT offset-calibrated): **3.81 ms** median (IQR `3.75..3.87 ms`, p95 `4.01 ms`, `cap_b3_max_skew_us = 0 us`, `rtt = 0 us`; **1.31x** wall-time vs prior `5.01 ms` capture on a `1,547,672 kHz` host).
    - `CAP-B4` (V2.1 vTPM + `AOSKBLK1` CoW end-to-end feature cost): steady-state `S6` cold reboot **74.09 ms** wall median (**62.76 ms** guest first flush) and **22.76 ms** slice excl. exposure; first-boot `S0->S6` provisioning **98.98 ms** wall median and **23.75 ms** slice excl. exposure.
    - `CAP-B4` (V2.1 true Ring-3 `SYS_KEYSTORE_OP` round-trip, `v21_b4_ring3`, 15x15 serialized `lfence; rdtsc; lfence` CPL=3 ops): `Ring-3 KS_OP_COUNTER_READ` (`SYSCALL` + `8 B` pinned copyout + `SYSRETQ`) **386 cycles** (**322 ns**; min `224 cyc`), and `Ring-3 KS_OP_AOSK_SEAL_BLOCK` (`SYSCALL` + `4,056 B` copyin + bitsliced CT AES-256-GCM-SIV + SHA-256 + `4,096 B` pinned copyout + `SYSRETQ`) **150,647 cycles** (**126 us**; min `93,236 cyc`).
    - `CAP-B4` (V2.1 in-kernel Ring-0 leaf costs, `v21_w2_105`, 15x15 serialized `lfence; rdtsc; lfence` ops): `in-kernel kkeystore_syscall COUNTER_READ` (bypasses Ring-3 `SYSCALL`/copyout) **94 cycles** (**78 ns**), `in-kernel aosk_seal_sector` (`4,032 B` -> `4,096 B` `AOSKBLK1`, bitsliced constant-time GPR-only AES-256-GCM-SIV + 5-bit `mulq` POLYVAL) **59,952 cycles** (**50 us**; min `57,696 cyc`, **2.02x** wall-time vs prior `101 us` on `1,547,672 kHz` host), and `in-kernel TPM_H_FRESH 112 B NV commit` (64-bit CRB MMIO + persistent host `fsync` + `rename` + `dirsync` on `tmpfs`) **1,052,228 cycles** (**878 us** / `0.88 ms`; **1.67x** wall-time vs prior `1.47 ms` on `1,547,672 kHz` host).
    - `CAP-B4 PQ` (real in-guest Post-Quantum Stage-1 `CAPSTONE_PQ_STAGE1=1` vs `CAPSTONE_PQ_STAGE1=0`, interleaved 3-warmup + 15-timed 4-vCPU `S6` cold reboot A/B on `tmpfs`, pinned CPUs `72,73,74,75`, `tsc_khz = 1,198,200`, `max_skew = 0 us`, `rtt = 0 us`, host `loadavg 40.14 -> 44.62`, `quiet_window = false`): in-guest Ring-0 `cap_mldsa65_verify` (FIPS 204 ML-DSA-65 `ctx = "AOSTS1"`, `20/20` `--strict-unpriv` leaves, `0` SIMD/FP/x87/AMX instructions in `mldsa65-leaf.x64.o` and `.alien.leaves`, only kernel FPU save/restore `fxsave64`/`xsave64` in the outer kernel) **1,679,928 cycles** median (**1.40 ms**; IQR `1.34..1.42 ms`, p95 `1.50 ms`, min **1.28 ms** / `1,534,188 cyc`, max `1.61 ms`). Matched `S6` cold reboot medians: wall **72.67 -> 75.97 ms** (**+3.31 ms**), Stage-1 **36.66 -> 39.10 ms** (**+2.45 ms**), and first dual-band flush **62.00 -> 64.78 ms** (**+2.78 ms**).
    - **Cross-host caveat**: Raw TSC cycle counts are NOT directly comparable across different TSC frequencies (`1,547,672 kHz` vs `1,198,200 kHz`), and cross-host wall-clock E2E numbers (`52.01 ms` on quieter `1,547.7 MHz` host vs `58.36 ms` on noisy `loadavg 46.72 -> 44.62` `1,198.2 MHz` host) are NOT directly comparable across different TSC frequencies and host contention.
  - **HW-HAL Typed Alien-S leaves & freestanding `T0` ([`alienhal_results.json`](../bench/alien_os/alienhal_results.json), 4/4 `#1` S2 leaves vs. C11 `-O3`, 13/13 Section 10 targets met):**
    - TimePage seqlock read (symmetrically inlined): **1.41 ns** p50 (`1.54 ns` p99) vs inlined C11 `-O3` `1.70 ns` (**1.21x** faster, target `< 25 ns` met).
    - NVMe 4K QD1 queue/SQE/CQE leaf: **38.58 ns** p50 (`43.20 ns` p99) vs fair inlined C11 `-O3` `46.96 ns` (**1.22x** faster).
    - ACPI 8-table semantic walk leaf: **0.30 us** p50 (`0.33 us` p99) vs C11 `-O3` `0.39 us` (**1.30x** faster; pure Alien `1.03 us`).
    - FDT 64 KiB scan leaf (650 nodes, 1,947 props, `< 1%` `FDT_NOP`): **11.81 us** p50 (`12.43 us` p99) vs fair SWAR C11 `-O3` `12.79 us` (**1.08x** faster; pure Alien `177.37 us`).
    - Bare-metal freestanding `T0` ELF64 (`x86-64-none` / `aarch64-none`): **8,015 B** / **9,772 B** `.text` (`<= 24 KiB`), **504 B** / **512 B** `.rodata+.data+.bss` (`<= 8 KiB`), **136 B** / **256 B** static stack (`<= 4 KiB`), `0` undefined/forbidden/outside-allowlist symbols.
    - `T3-Wasm` unshaken stripped footprint (`--no-shake --wasm-compact --wasm-strip`): **242.9 KiB** (`248,707 B` gz9 / `772,272 B` raw, `0` forbidden symbols in `T0`/`T1`).
  - **Desktop compositor ([`desktop_results.json`](../bench/alien_os/desktop_results.json), byte-exact 1280x40 strip FNV-1a `1105983313066077` across all 4 targets, `host_load_1m = 47.49`):**
    - Native x86-64 (beats C11 `-O3` on all 3 matched-contract benchmarks): **10.65 us** 10% damage blit (**1.07x** faster than C11 `-O3` `11.37 us`, **1.98x** faster than V8 JS `21.13 us`), **160.06 us** 100% full-frame compose (`200.20 us` p99; beats C11 `-O3` `164.55 / 631.48 us`, near V8 JS `159.03 / 200.43 us`), **4.06 us** (`13.25 us` p99) safe dynamic 1-row L1 TCB strip self-check (beats matched C11 `-O3` 1-row ref `4.11 us`, **3.25x** faster than C11 full 204.8 KiB scratch `13.21 us`, **22.86x** faster than V8 JS `92.80 us`; `0` bounds checks, `0` runtime calls, `5` fused `test + cmove`, 32B-aligned zero-peel AVX2 `vpxor+vptest`), **11.21 us** `Compact48` decode, **1 ns** inlined `Root6` (`p99 2 ns`; C11 `desktop_c_ref.c` disables inlining/IPA via `noipa` -> `9 ns`, different call contract; V8 JS `15.55 ns`), **1.71 ms** still PNG encode, and **0.029 us** zero-alloc hit-test routing.
    - Wasm32 (Node v24): **11.81 us** 10% damage blit (**1.79x** faster p50, **11.85x** tighter p99 `12.26` vs V8 JS `21.13 us` / `145.32 us`), **168.05 us** 100% full-frame compose (**1.17x** tighter p99 `171.70 us` vs V8 JS `159.03 us` / `200.43 us`), **28.44 us** 1-row L1 strip self-check (**3.26x** faster p50, **8.23x** tighter p99 `31.57` vs V8 JS full 204.8 KiB scratch alloc+render `92.80 us` / `259.71 us`), **1.87 ns** inlined `Root6` (`p99 2.22 ns`), **52.43 us** `Compact48`, and **6.46 ms** still PNG encode.
    - Wasm32 footprint & live browser verification: **361.7 KiB** (`370,392 B` <= `385,000 B` ratchet; optional fixture-only `desktop_core_wasm.aln` **232.8 KiB**) gzipped interactive desktop kernel with built-in persistent AlienFS and Lean-extracted session/V2 state machines (`1,006,201 B` raw, `--wasm-no-eh` with live `AOSD1` validation, `0` imports, `0` T2 symbol delta; verified live on headless Chromium and iPhone 17 Pro iOS 26.2 Mobile Safari at [alienlang.github.io/alien/desktop/](https://alienlang.github.io/alien/desktop/)).
  - **Verified boot, packages & keystore ([`bpk_results.json`](../bench/alien_os/bpk_results.json), [Design Spec](ALIEN-OS-BOOT-PKG-KEYSTORE-DESIGN.md), [Post-v1 Spec](ALIEN-OS-BOOT-PKG-POSTV1-DESIGN.md), [Wasm32 Inspector](../examples/alien_os/bpk_lab/README.md)):**
    - **12/12 recorded software/Wasm/KVM targets green** and **5/5 matched-contract #1** vs C11 `-O3` + OpenSSL `3.5.9` (`targets_status` all `true`; physical discrete TPM/SPI-NOR and freestanding XIP targets await target hardware):
    - Native x86-64 `-O2` vs C11 `-O3` + OpenSSL `3.5.9`: `HKDF-SHA256` subkey **0.51 us** (**5.90x** faster than C11+OpenSSL `3.01 us`), hybrid `SIG-HYBRID-1` verify **178.24 us** (`416.40 us` p99, **2.32x** faster than C11+OpenSSL `414.04 us`), arena-scoped `AOSA1` decode **0.29 us** (`0.36 us` p99, **1.45x** faster than C11+OpenSSL `0.42 us`), arena-scoped single-pass 64-service Kahn plan **1.41 us** (`1.70 us` p99, **1.39x** faster than C11 `1.96 us` / `2.82 us` p99), zero-copy `bytes-sha256-slice` 1 MiB `BlobRef` verify **0.75 ms** (`745.27 us` vs C11+OpenSSL SHA-NI `0.81 ms` = `813.62 us`, **1.09x** faster), inlined 5-root check **5.21 ns** (each root `0.85-1.69 ns <= 80 ns`; different call contract from `bpk_c_ref.c`, which marks all 5 roots `noinline,noipa` -> `17.09 ns`, while inlined C with an opaque `b` barrier folds constant args to `0.76 ns`), `Stage-1` 2 MiB RAM E2E **2.45 ms**, and `os_init` launch **10.54 us**.
    - Post-v1 hot paths & live hardware legs: combined 16-root post-v1 state-machine iteration (`os_boot_m5_sm`, runtime-salted multi-state) **12.86 ns** p50, warm 1-of-1-per-role tri-signed `AOSPR1` publisher rotation verify **672.05 us** p50, bare-metal `/dev/kvm` Stage-1 + `libtpms` CRB MMIO baseline timed runs (`--bench 15`, `guest_exec_only`, where the guest unconditionally runs `TPM2_NV_ReadPublic` + `TPM2_NV_Read` over CRB MMIO against the `CTR-BOOT` `0x01400001` fixture counter; production Stage 1 also reads `BE-CTR-SVN`) **86.90 ms** p50 (`76.08 ms` min, `101.88 ms` p95) in **146.1 KiB** (`149,632 B <= 448 KiB` budget), plus separate `K8` (`MODE-RECOVERY=3`), `K9` (`AOSPV2`), `K10` (zero-libc freestanding `x86_64-none`/`aarch64-none` ELFs + `--strict-unpriv`), and `K11` (5-reboot callback-backed persistent `libtpms` `CTR-BOOT` NV power-cut soak) verification modes, live TCG `libtpms` hostile-transport (`L1..L11`), shared `AOSHF-AGG1` super-root (`LM1..LM6`), live Wasm32 `AOSKW1` OPFS/WebCrypto, loopback TLS 1.3 `AOSUPD1` OTA E2E, `qemu-aarch64` native+freestanding execution, 5-protocol BFS crash model checker, 12-decoder seeded wire fuzzer + `build/alien-pkg` CLI fuzzer (`4,056` hostile inputs incl. non-blocking FIFO check) + C11 wire parity, and core TCB MIR audit in `make verify-alienboot` (physical SPI-NOR & discrete TPM2 hardware pending).
    - `T3-Wasm` (Node `v24.19.0`, also live-verified on iPhone 17 Pro iOS 26.2 Mobile Safari): **103.7 KiB** (`106,152 B` gz9 / `251,392 B` raw) verified boot kernel, streamed `BlobRef` verify **5.14 ms/MiB** (`<= 12 ms/MiB` target **PASS**), hybrid signature verify **1.22 ms**, boot+init E2E **2.64 ms**, `AOSA1`+SHA-256 **5.95 us**, 5-root check **334.7 ns**, **0 B** defined crypto symbols in `T0`/`T1` (`0` post-v1 symbols leaked into v1 profiles), and tree-shaken native `build/alien-pkg` **1.75 MiB** (`1,833,024 B`).
  - **AlienFS (`-O2` native, Typed Alien-S S2 vs GCC `-O3`, Wasm32 & SQLite3 `3.34.1` rival bench; [`alienfs_results.json`](../bench/alien_os/alienfs_results.json)):**
    - Typed Alien-S S2 leaves vs GCC `-O3` (`noipa`, **5/5 `<= 1.00x`**, `60` probes / `39` negatives / `7/7` x64+a64 `--strict-unpriv` MIR, **40** Lean 4.36.0 proofs in `AlienFsS2Proofs.lean`): `cow_snapshot_pin` **5.64 vs 6.64 ns** (**1.18x**), `os_acc_fs_allowed` **11.56 vs 12.38 ns** (**1.07x**), `aoslog_frame_verify` **88.43 vs 93.84 ns** (**1.06x**), `hot_log_append` **9.15 vs 9.61 ns** (**1.05x**), and `hot_log_read_4k` **698.63 vs 700.58 ns** (**1.00x**, parity at the 2,048-cycle serial FNV-1a latency floor).
    - Access, reads, O(1) snapshots, replay & Wasm32 footprint (`-O2` native / Wasm32 speed; `-O1 --wasm-compact` hosted Wasm32 footprint): **10/10 Native**, **10/10 Wasm32**, and **3/3 hosted Wasm32 gz9 footprint targets met**: `op1` scalar **11.2 ns** / **9.3 ns**; `op2` wrapper **196.6 ns** / **415.4 ns**; `op3` hot 4 KiB read **72.4 ns** / **404.0 ns** (`op6` cold **3.23 us** / **37.37 us**); `op4` 128 B append **278.3 ns** / **1.67 us**; `op5` 4 KiB read **396.3 ns** / **2.29 us**; `op7` 1 KiB put **4.45 us** / **35.74 us**; O(1) `op8` snapshot **2.66 / 2.74 us** (10/100 obj) native (**16.36 / 16.71 us** Wasm32); `op9` 100x1 KiB replay **1.94 ms** / **12.28 ms**; hosted Wasm32 gz9 footprint `T0` **+11.8 KiB** (`12,046 B <= 12 KiB`), `T1` **+127.2 KiB** (`130,213 B <= 128 KiB`), `T1-Enc` **+157.9 KiB** (`161,711 B <= 384 KiB`), `T3-Wasm` `fs_wasm.aln` **236.4 KiB** (`0` imports); separate `make test-alienfs-footprint` Layer-1 T0 4-root leaf ELF audit measures `302 B` (`x86_64-none`) and `244 B` (`aarch64-none`) `.text` (`footprint.{x86_64_none,aarch64_none}` remain `"skipped"` in `alienfs_results.json` pending Layer-2 full 4-profile bare-metal TCG execution).
    - SQLite3 `3.34.1` rival bench (`alienfs_rivals_c.c`, **4/6 `speedup_vs_sqlite3` wins**): AlienFS hot 4 KiB read **72.4 ns** beats SQLite3 `:memory:` `583.0 ns` by **8.05x**, opaque O(1) metadata `ReadView` pin **98.3 ns** beats SQLite3 WAL read-mark `1.01 us` by **10.26x**, authorized `query_tag_100obj` **1.34 us** beats SQLite3 `:memory:` B-tree `1.69 us` by **1.26x**, and inline 1 KiB put **4.45 us** (with 3x SHA-256 + Radix-16 Merkle + CRC-32C + dual-mirror AOSB + Proven Access) beats SQLite3 WAL `synchronous=NORMAL` `5.03 us` by **1.13x**, while SQLite3 leads the two cross-durability ratios in `speedup_vs_sqlite3` (`0.43x` durable hashed CoW put `4.45 us` vs unhashed `:memory:` insert `1.93 us`; `0.37x` durable dual-mirror AOSB snapshot `2.74 us` vs volatile WAL read-mark `1.01 us`). Under `different_semantics_comparisons`, durable O(1) CoW snapshot **2.74 us** is **17.05x** faster than SQLite3 100-row table copy (`46.78 us`), while unhashed reopen runs `0.18 ms` vs `1.94 ms` 100x SHA-256 replay.
  - **AlienKey Credential Vault & Blind Agent Auth ([`alienvault_results.json`](../bench/alien_os/alienvault_results.json), [Design Spec](ALIEN-OS-VAULT-DESIGN.md), [chart](../bench/alien_os/alienvault_bench_light.svg)):**
    - Native x86-64 pure-Alien true interleaved ABBA vs C11 `-O3` + OpenSSL `3.5.9` (**9/9 = 100% #1**): 256 B RFC 8452 `AES-256-GCM-SIV` seal/open+wipe **1.56 us** vs OpenSSL `4.70 us` (**3.02x** faster, beating OpenSSL non-SIV `AES-256-GCM` `1.74 us`), 19.5 MiB `Argon2id` **12.28 ms** vs OpenSSL `34.82 ms` (**2.84x** faster), all-18-root pure decision check **1.02 ns/root** vs C11 `-O3` `1.90 ns/root` (**1.86x** faster via `-O2` inter-pass AIR-H fold + single-pred block-param elimination), `AOSVLTSYNC1` v2 sync frame **110.57 us** vs OpenSSL `190.22 us` (**1.72x** faster), Blind SSH Agent sign **108.65 us** vs OpenSSL `181.73 us` (**1.67x** faster), FIPS 204 `ML-DSA-65 + Ed25519` **1,187.44 us** vs OpenSSL `1,541.07 us` (**1.30x** faster), FIPS 203 `ML-KEM-768 + X25519 + GCM-SIV` **209.68 us** vs OpenSSL `242.47 us` (**1.16x** faster via cached FIPS 203 expanded NTT keys), two-phase blind auth cut **0.212 us** vs C11+OpenSSL `0.232 us` (**1.09x** faster), and Passkey assertion **47.45 us** vs OpenSSL `51.78 us` (**1.09x** faster).
    - Wasm32 & formal safety: stateful zero-import `vaultd.wasm` **122.0 KiB** gz9 (`282,274 B` raw, `320.64 us` 256 B SIV, `68.66 ms` Argon2id unlock on Node 24; Wasm-enforced 400 ms scope-bound HMAC consent tokens, Worker-pinned SHA-256 zero-plaintext import/export, prod Argon2id default + stale-slot scrub), lazy `vaultd_v2.wasm` **196.4 KiB** gz9 (`26.77 ms` WebAuthn/SSH), lazy `vaultd_pq.wasm` **141.9 KiB** gz9 (`194.33 ms` PQ ceremony), `alien_key.wasm` **6.2 KiB** gz9 (`13,663 B` raw, `0 B` delta on Stage-1/headless/cold Browser), and **184** public (**225** total) Init-only Lean 4.36.0 proofs across 15 files (`make verify-alienvault`; [v2 Design](ALIEN-OS-VAULT-V2-DESIGN.md), [PQ Design](ALIEN-OS-VAULT-V2-PQ-DESIGN.md)).
  - **AlienOS Wireless Networking (Wi-Fi WPA3/OWE/PMF, BLE 5.x, IEEE 802.15.4/6LoWPAN & WWAN LTE/5G MBIM; [`aliennet_wireless_results.json`](../bench/alien_os/aliennet_wireless_results.json), [Design Spec](ALIEN-OS-WIRELESS-DESIGN.md)):**
    - `-O2` x86-64 decision-kernel & zero-alloc affine `!u8-vec` packet-buffer codec p50 (`0` wireless modules leaked into wired closures, **#1** vs matched `gcc -O3 -march=native` and `rustc -O3` on every v3 root and codec): decision kernels **1.04-1.65 ns** (vs C11 `1.77-2.15 ns`, Rust `1.73-2.09 ns`), WPA3 EAPOL-M3 parse+classify **11.22 ns** (C11 `17.02 ns`, Rust `12.92 ns`), BLE GATT 256 B 10-frag+reasm **33.45 ns** (C11 `61.09 ns`, Rust `88.63 ns`), 6LoWPAN IPHC 1280 B 12-frag reasm **133.20 ns** (1 slot; C11 `186.58 ns`, Rust `162.06 ns`) / **135.90 ns** (4 slots; C11 `185.98 ns`, Rust `200.80 ns`), and WWAN MBIM 4x1500 B deframe **85.13 ns** (`NTB16`; C11 `107.26 ns`, Rust `99.85 ns`) / **86.53 ns** (`NTB32`; C11 `103.76 ns`, Rust `101.76 ns`), backed by **203** public (**294** total) Lean 4.36.0 proofs and a **47.6 KiB** gz9 (`127.5 KiB` raw) zero-import Wasm32 lab.
    - Multi-interface v4 failover & canonical wire codec ([`aliennet_wireless_v4_results.json`](../bench/alien_os/aliennet_wireless_v4_results.json), matched C11 `-O3` [`aliennet_wireless_v4_c_ref.c`](../bench/alien_os/aliennet_wireless_v4_c_ref.c) & Rust `-O3` [`aliennet_wireless_v4_rs_ref.rs`](../bench/alien_os/aliennet_wireless_v4_rs_ref.rs), 4/4 checksums matched, `GC_COLLECTIONS=0`, **#1** on every v4 benchmark): `wl4_r5_accept` **1.02 ns** (**4.15x faster than GCC `-O3` `noipa` `4.23 ns`, 1.70x faster than Rust `1.73 ns`**), `wl4_r5_reject` **1.02 ns** (**3.82x faster than GCC `-O3` `noipa` `3.90 ns`, 1.70x faster than Rust `1.73 ns`**), 4-slot 40-frag BLE **221.74 ns** (C11 `299.84 ns`, Rust `241.74 ns`), and canonical `AOSWL1 v2` encode+structural-validate **38.73 ns** (C11 `38.97 ns`, Rust `54.67 ns`); live CT `C-WL1..C-WL6` crypto ([`aliennet_wl_crypto_results.json`](../bench/alien_os/aliennet_wl_crypto_results.json), reproduced via [`run_wl_crypto_bench.aln`](../bench/alien_os/run_wl_crypto_bench.aln), **8/8 single-call SHA-256 byte-exact output digest parity** across all 5 ABBA rounds plus **per-batch timed weighted-accumulator verification** on every batch, **48/48** x86-64 + AArch64 `--ct-check-all` PASS via `make verify-aliennet`, **4/8 #1** vs maximally pre-bound/hoisted OpenSSL 3.5.9 where OpenSSL pre-expands key schedules and pre-validates EC keys once outside the loop while Alien's stateless `--caps none` API parses/expands keys on every call): `AES-256-KW` **3.05 us** (**2.98x faster** than OpenSSL `9.08 us`), `P-384 ECDH` **263.55 us** (**1.65x faster** than `434.63 us`), `SAE-H2E G19 PT` **45.81 us** (**1.85x faster** than hoisted-HMAC OpenSSL `84.88 us`), `SAE-H2E G20 PT` **152.83 us** (**1.37x faster** than `209.00 us`); WIP against pre-bound OpenSSL key-schedule reuse: `AES-128-CMAC` `0.17` vs `0.14 us` (`0.82x`), `AES-128-CCM*` `0.97` vs `0.69 us` (`0.71x`), `HMAC-SHA-384` `1.41` vs `0.51 us` (`0.36x`), and `P-256 ECDH` `71.42` vs `56.72 us` (`0.79x`).
  - **Formal proofs:** **215** public (`389` total) Init-only Lean 4.36.0 microkernel proofs ([Formal guide](ALIEN-OS-FORMAL.md)), plus **49** public (`80` total) `unified_x64` extracted proofs and **100** public (`120` total) Capstone bridge proofs.
  - **Reports:**
    - IPC & KVM: [`bench/alien_os/README.md`](../bench/alien_os/README.md) ([`results.json`](../bench/alien_os/results.json)), [`bench/alien_os/kvm/README.md`](../bench/alien_os/kvm/README.md) ([`results.json`](../bench/alien_os/kvm/results.json)).
    - Multi-domain & density: [`bench/alien_os/kvm_md/README.md`](../bench/alien_os/kvm_md/README.md) ([`kvm_md_results.json`](../bench/alien_os/kvm_md_results.json)), [`bench/alien_os/density/README.md`](../bench/alien_os/density/README.md) ([`density_results.json`](../bench/alien_os/density_results.json)).
    - KVM boot: [`docs/ALIEN-OS-BOOT.md`](ALIEN-OS-BOOT.md) ([`boot_results.json`](../examples/alien_os/boot_x64/boot_results.json)).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-1-light.svg"><img src="assets/bench/os-1-light.svg" alt="AlienOS: Scheduled IPC Ping-Pong" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-2-light.svg"><img src="assets/bench/os-2-light.svg" alt="AlienOS: 4-Worker Fan-Out / Fan-In" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-3-light.svg"><img src="assets/bench/os-3-light.svg" alt="AlienOS: Crash and Replacement" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-4-light.svg"><img src="assets/bench/os-4-light.svg" alt="AlienOS: Layer-0 Primitives vs C -O3" width="390"></picture>
</p>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-kvm-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-kvm-1-light.svg"><img src="assets/bench/os-kvm-1-light.svg" alt="AlienOS KVM HW-MMU: CR3+PCID IPC" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-kvm-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-kvm-2-light.svg"><img src="assets/bench/os-kvm-2-light.svg" alt="AlienOS KVM HW-MMU: Demand Page Fault" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-kvm-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-kvm-3-light.svg"><img src="assets/bench/os-kvm-3-light.svg" alt="AlienOS KVM HW-MMU: Fault and Respawn" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-kvm-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-kvm-4-light.svg"><img src="assets/bench/os-kvm-4-light.svg" alt="AlienOS KVM HW-MMU: Cross-Core Poll IPC" width="390"></picture>
</p>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-den-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-den-1-light.svg"><img src="assets/bench/os-den-1-light.svg" alt="AlienOS: 1,000 Domains Launch Time" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-den-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-den-2-light.svg"><img src="assets/bench/os-den-2-light.svg" alt="AlienOS: 1,000 Domains Live PSS Footprint" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-den-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-den-3-light.svg"><img src="assets/bench/os-den-3-light.svg" alt="AlienOS: 50k 4-Stage RPC Throughput" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-den-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-den-4-light.svg"><img src="assets/bench/os-den-4-light.svg" alt="AlienOS: 100-Domain Fault Storm Recovery" width="390"></picture>
</p>

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench-aliennet-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench-aliennet-light.svg"><img src="assets/bench-aliennet-light.svg" alt="AlienNet Native -O2 Benchmarks" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-net-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-net-1-light.svg"><img src="assets/bench/os-net-1-light.svg" alt="AlienNet v3 Suites 1-3 Throughput" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/os-net-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/os-net-2-light.svg"><img src="assets/bench/os-net-2-light.svg" alt="AlienNet v3 Suite 4 Memory and Wasm Bundles" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench-aliennet-wireless-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench-aliennet-wireless-light.svg"><img src="assets/bench-aliennet-wireless-light.svg" alt="AlienOS Wireless v3 Native -O2 Benchmarks" width="390"></picture>
</p>

#### Built-in Cryptography (`crypto`, PQC & Classical vs OpenSSL 3.5.9 & Go 1.27.3)

Measured on a single quiet pinned AMD EPYC Genoa x86-64 core (`taskset -c 163`, sibling 162 at 98.7% idle, host load about 11, 11 interleaved rounds, SHA-256 digest-matched across all 16 OpenSSL and 15 Go workloads, Go built with `GOFIPS140=off`). Alien is **faster than OpenSSL 3.5.9 on 15/16 workloads (`1.06x-3.51x`) and faster than Go 1.27.3 on 14/15 Go-supported workloads (`1.18x-4.59x`), with SHA-NI hardware-floor parity on `sha256_64k`** (`1,429` MB/s Alien vs `1,425` OpenSSL, Alien faster 11/11 rounds, and `1,432` Go, Go faster 10/11 rounds by about 0.2%). See [`bench/crypto/results.json`](../bench/crypto/results.json), [`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), [`bench/crypto/README.md`](../bench/crypto/README.md), and [`docs/CRYPTOGRAPHY.md`](CRYPTOGRAPHY.md):

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/crypto-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/crypto-1-light.svg"><img src="assets/bench/crypto-1-light.svg" alt="Alien Crypto: Post-Quantum ML-KEM-768 and ML-DSA-65 vs OpenSSL and Go (ops/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/crypto-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/crypto-2-light.svg"><img src="assets/bench/crypto-2-light.svg" alt="Alien Crypto: Classical Hashes and AEAD vs OpenSSL and Go (MB/s)" width="390"></picture>
</p>

- **Post-quantum ML-KEM-768 & ML-DSA-65 (`bench/crypto/results.json`, ops/s, expanded keys matching OpenSSL `EVP_PKEY` and Go key objects):**
  - ML-KEM-768 keygen: **33,893 ops/s** (**1.89x** OpenSSL, **2.47x** Go)
  - ML-KEM-768 encapsulation: **59,153 ops/s** (**2.44x** OpenSSL, **4.59x** Go)
  - ML-KEM-768 decapsulation: **39,120 ops/s** (**2.43x** OpenSSL, **3.16x** Go)
  - ML-DSA-65 sign: **1,628 ops/s** (**1.86x** OpenSSL, **1.44x** Go)
  - ML-DSA-65 verify: **16,924 ops/s** (**3.51x** OpenSSL, **3.91x** Go)
- **Classical hashes, AEAD & ECC (`bench/crypto/results.json`, MB/s or ops/s; AEAD rows time 16 KiB seal + open pairs with pre-expanded keys and reused buffers):**
  - AES-128-GCM / AES-256-GCM: **4,629 / 4,049 MB/s** (**1.09x / 1.10x** OpenSSL; **2.21x / 2.09x** Go)
  - ChaCha20-Poly1305 (AVX-512 IFMA): **1,606 MB/s** (**1.17x** OpenSSL)
  - SHA-256 / SHA-512 / SHA3-256: **1,429 / 743 / 502 MB/s** (SHA-256 `1.00x` OpenSSL `1,425` [Alien faster 11/11 rounds] / `1.00x` Go `1,432` [Go faster 10/11 rounds by about 0.2%], SHA-NI hardware-floor parity with `1.471e9` vs `1.480e9` / `1.476e9` core cycles against a `1.460e9` `sha256rnds2` chain floor; SHA-512 **1.08x** OpenSSL / **1.21x** Go; SHA3-256 **1.26x** OpenSSL / **1.50x** Go)
  - X25519: **14,060 ops/s** (**1.22x** OpenSSL, **1.58x** Go)
  - Ed25519: **53,955 ops/s** sign (**2.54x** OpenSSL, **1.48x** Go) and **18,386 ops/s** verify (**2.42x** OpenSSL, **1.18x** Go)
  - P-256: **41,372 ops/s** sign (**1.15x** OpenSSL, **1.39x** Go) and **14,154 ops/s** verify (**1.06x** OpenSSL, **1.26x** Go)
- **TLS 1.3 SansIO, QUIC 1-RTT, Noise & protocol suites:**
  - TLS 1.3 SansIO, QUIC 1-RTT & Noise AESGCM ([`bench/crypto/tls_results.json`](../bench/crypto/tls_results.json), **11/11 `#1`** vs OpenSSL 3.5.9, `1.02x-2.09x`, quiet core 163, 11 interleaved rounds): 1-RTT X25519 **3,378 ops/s** (**1.96x**), PQ `X25519MLKEM768` **1,940 ops/s** (**1.64x**), HRR+cookie **2,823 ops/s** (**1.77x**), mTLS PQ **1,784 ops/s** (**2.09x**), 16 KiB AES-128-GCM **4,415 MB/s** (**1.62x**), 1200 B AES-128-GCM **1,768 MB/s** (**1.96x**), 16 KiB AES-256-GCM **3,869 MB/s** (**1.55x**), 16 KiB ChaCha20-Poly1305 **1,439 MB/s** (**1.25x**), QUIC 1-RTT 1200 B **2,161 MB/s** (**1.13x**), QUIC 1-RTT 16 KiB **4,271 MB/s** (**1.02x**), and `Noise_XX_25519_AESGCM_SHA256` 10 MiB **4,231 MB/s** (**1.07x**)
  - Argon2id, Noise XX ChaChaPoly & `age` ([`bench/crypto_proto/run.aln`](../bench/crypto_proto/run.aln), **6/6 `#1`** vs C/Go/Node/Python on 4 distinct quiet cores `163,19,161,165`, 11 interleaved rounds, 6/6 SHA-256 digests matched): Argon2id 64 MiB **37.7 ms** `p=1` (**1.52x** C) / **14.5 ms** `p=4` (**1.39x** C), Noise XX **473.0 ms** 1k HS (**1.10x** C) / **6.9 ms** 10 MiB enc+dec (**10.70x** C), `age` 10 MiB **5.2 ms** enc (**7.49x** C) / **5.0 ms** dec (**7.94x** C)
- **Separate pinned head-to-head measurements (outside `bench/crypto/results.json` and `bench/crypto/tls_results.json`, SHA-256 bit-exact with OpenSSL 3.5.9):**
  - AES-256-GCM-SIV (16 KiB, RFC 8452, ZMM VAES + VPCLMULQDQ): **7,743 MB/s** (**22.6x** faster than OpenSSL 3.5.9's 342 MB/s)
  - SLH-DSA-SHA2-128f (FIPS 205, SHA-256 midstate): **2,674 ops/s** keygen (**1.89x** OpenSSL), **100.6 ops/s** sign (**1.67x** OpenSSL), **1,793 ops/s** verify (**1.85x** OpenSSL)
  - SLH-DSA-SHAKE-128f (FIPS 205, 4-lane AVX2 Keccak): **677 ops/s** keygen (**1.38x** OpenSSL), **25.6 ops/s** sign (**1.22x** OpenSSL), **433 ops/s** verify (**1.26x** OpenSSL)
- **Audit scope & internal verification:**
  - Not externally audited or FIPS 140-3 validated ([`docs/CRYPTOGRAPHY.md`](CRYPTOGRAPHY.md), [`docs/CRYPTO-AUDIT-SCOPE.md`](CRYPTO-AUDIT-SCOPE.md)).
  - Internally verified with **32** Lean 4.36.0 proof files (**1,440** public theorems with zero unproven gaps, `#print axioms` audited), `174` `--ct-leaf` machine-code checks, `2,504` CT-taint checks, `SecretSlot` non-moving key storage, and OpenSSL 3.5.9 differential parity (`make verify-crypto`).

#### Mobile Media Codecs (`png`, `webp_lossless` vs libpng 1.6.59, Wuffs & libwebp 1.6.0)

Generated by [`bench/media/gen_charts.aln`](../bench/media/gen_charts.aln) from [`bench/media/results.json`](../bench/media/results.json); reproduce with [`bench/media/run.aln`](../bench/media/run.aln) (see [`bench/media/README.md`](../bench/media/README.md)).

<!-- BENCH:MEDIA:START -->
<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/media/media-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/media/media-1-light.svg"><img src="assets/bench/media/media-1-light.svg" alt="Mobile media: PNG decode, Alien vs libpng and Wuffs (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/media/media-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/media/media-2-light.svg"><img src="assets/bench/media/media-2-light.svg" alt="Mobile media: PNG encode, Alien vs libpng (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/media/media-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/media/media-3-light.svg"><img src="assets/bench/media/media-3-light.svg" alt="Mobile media: lossless WebP decode and encode, Alien vs libwebp (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/media/media-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/media/media-4-light.svg"><img src="assets/bench/media/media-4-light.svg" alt="JPEG decode and encode, Alien vs libjpeg-turbo (ms)" width="390"></picture>
</p>

- **Scope:** the frozen 23-row scored set of the [mobile media design](ALIEN-MOBILE-MEDIA-DESIGN.md#102-waves) (W1 18-row set + W8 VP8 lossy `photo1080_q75` + W10 4 JPEG rows).
  - Alien at `-O2`, library tree `08baad991083`.
  - Pinned libpng 1.6.59 (zlib 1.3.1), Wuffs 0.4.0-alpha.12, libwebp 1.6.0, and libjpeg-turbo 3.1.0 (`jpeg_simd=true`).
  - One pinned AMD EPYC-Genoa Processor core, 5 rotated rounds.
  - Plain and sanitized parity verified before timing: 0-diff pixels and geometry on all decode and lossless encode rows; zero warnings, exact geometry, PSNR (`>= -0.25 dB`), and size-ratio (`<= 1.02x`) gates on JPEG encode rows.
- **PNG decode:** Alien takes **0.41x to 0.81x** the libpng time across 8 rows.
- **PNG encode:** Alien takes **0.43x to 0.81x** the libpng time across 4 rows.
- **Lossless WebP decode:** Alien takes **0.80x to 0.90x** the libwebp time across 3 rows.
- **Lossy WebP decode (`VP8 `):** Alien takes **0.99x** the libwebp time on `photo1080_q75` (0-diff YUV + RGBA parity vs SIMD-disabled libwebp 1.6.0).
- **Lossless WebP encode time:** Alien takes **0.77x to 0.92x** the libwebp preset 0 time (`exact = 1`).
- **Lossless WebP encode size:** Alien's files are **0.86x to 0.99x** the preset 0 size.
- **JPEG decode:** Alien takes **0.83x to 0.97x** the libjpeg-turbo 3.1.0 time across 2 rows (0-diff parity vs `JDCT_ISLOW`).
- **JPEG encode:** Alien takes **0.80x to 0.99x** the libjpeg-turbo `optimize_coding=TRUE` time and **0.70x to 1.00x** the `optimize_coding=FALSE` time at Q75 (output size **1.00x to 1.00x**, passing zero-warning, PSNR, and size gates).
- **Camera pipeline (1080p NV21 to 720p RGBA8):** `camera/w5_static_1080p_grade_to_720p` takes **24.12 ms** (1 core, serial `media_pipeline`) and **12.86 ms** (4 cores, stock `media_par`, bit-identical output SHA-256 `0777c96fd030`).
  - 1080p building blocks (1 core, R4 SIMD + pure Alien): `nv21-rgba` **4.83 ms** reused / **5.14 ms** fresh (`identical` to libyuv `MaskCpuFlags(1)` C path), `bilinear-720p` **4.20 ms**, `box-480x270` **2.16 ms**, `rgba-gray` **1.99 ms**.
  - Promoted `wasm32` parity verified on pinned Node `v24.19.0` and Bun `1.3.11` across all 21 promoted modules + H4 camera demo and 4 cells.
- **Status:** exploratory (Section 9.3), so these are exploratory measurements, not published results:
  - Host load was above 10% in 23 of 23 rows.
  - The CV was 3% or more in 18 of 23 rows.
- **Data:** raw samples, report-only rows, oracle classes, fault tests, and memory telemetry are in [`bench/media/results.json`](../bench/media/results.json).
<!-- BENCH:MEDIA:END -->

---

## 6. Workload 5: Lean 4 Formal Verifiability

**Why measure formal verifiability?** Unit tests only verify sampled inputs; formal verification in **Lean 4** mathematically proves invariants (bounds safety, algebraic laws, security rules, termination) across **every possible input**.

This benchmark measures how much friction each language adds when proving real code correct.

Pure-by-default semantics (no mutable globals, no pointer aliasing, no `unsafe` blocks, no signed-overflow UB, plus managed GC) let [`build/alien-lean`](../tools/xa_lean.aln) mechanically extract unmodified Alien source directly into kernel-checked **Lean 4** with zero unproven gaps:

- Eliminates the manual heap, aliasing, framing, and `int64_t` overflow hypotheses required to verify C11, and avoids static mutation/pointer/unsafe/FFI hazards found in Erlang, Node.js, Python, Rust, Go, and C11.
- Concrete proofs: [`bench/verify/contracts_demo.lean`](../bench/verify/contracts_demo.lean) (13 auto-proved "freebie" theorems) and [`bench/verify/alien_proofs.lean`](../bench/verify/alien_proofs.lean) (8 universal theorems over [`bench/verify/alien_extracted.lean`](../bench/verify/alien_extracted.lean)).
- Guide: [Why Formal Verification & Example Workflows](verification-and-security.md#why-formal-verification-and-why-lean-4).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/verif-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/verif-1-light.svg"><img src="assets/bench/verif-1-light.svg" alt="Formal Verifiability: Handwritten Lean 4 Proof LOC" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/verif-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/verif-2-light.svg"><img src="assets/bench/verif-2-light.svg" alt="Formal Verifiability: Manual Proof Hypotheses" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/verif-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/verif-3-light.svg"><img src="assets/bench/verif-3-light.svg" alt="Formal Verifiability: Static Verification Hazards" width="390"></picture>
</p>

- **Static audit:** **0** counted hazards in Alien vs `2` (Erlang), `106` (Python), `146` (Rust), `342` (Go), `526` (Node.js), and `968` (C11).
- **Lean 4.36.0 proof effort:**
  - **103** vs `524` handwritten Lean LOC (**5.09x** less).
  - **1** vs `53` manual hypotheses (**53.0x** fewer).
  - **512** kernel-checked theorems in `make verify` (zero unproven gaps).

<details>
<summary>Full 7-language verification-surface & Lean 4 proof tables</summary>

<!-- BENCH:VERIF_TABLE:START -->
#### Static Verification-Surface Audit (`bench/mini_alien.*`, All 7 Languages)

- **Total LOC / Functions:**
  - **Alien:** **1,318 / 79**
  - **Erlang/OTP:** 1,642 / 83
  - **Python:** 1,641 / 95
  - **Rust:** 2,458 / 44
  - **Go:** 3,182 / 73
  - **Node.js:** 1,899 / 71
  - **C11:** 2,839 / 90
- **Mutable globals:**
  - **Alien:** **0**
  - **Erlang/OTP:** 0
  - **Python:** 2
  - **Rust:** 0
  - **Go:** 6
  - **Node.js:** 2
  - **C11:** 0 *(1 atomic)*
- **Mutating bindings / `RefCell`:**
  - **Alien:** **0**
  - **Erlang/OTP:** 0
  - **Python:** 103 mut sites
  - **Rust:** 124 `mut` + 10 `RefCell`
  - **Go:** 316 mut sites
  - **Node.js:** 523 mut sites
  - **C11:** unmanaged
- **Raw ptr derefs / `malloc`+`free`:**
  - **Alien:** **0 / 0**
  - **Erlang/OTP:** 0 / 0
  - **Python:** 0 / 0
  - **Rust:** 1 / 0
  - **Go:** 17 / 0
  - **Node.js:** 0 / 0
  - **C11:** 716 / 18
- **`unsafe` blocks / FFI (`dlopen`/plugin):**
  - **Alien:** **0 / 0**
  - **Erlang/OTP:** 0 / 0
  - **Python:** 0 / 0
  - **Rust:** 2 / 9
  - **Go:** 0 / 1
  - **Node.js:** 0 / 0
  - **C11:** ALL* / 4
- **Signed `int64_t` overflow UB sites:**
  - **Alien:** **0**
  - **Erlang/OTP:** 0
  - **Python:** 0
  - **Rust:** 0
  - **Go:** 0
  - **Node.js:** 0
  - **C11:** 230
- **Dynamic `exec`/`eval`:**
  - **Alien:** **0**
  - **Erlang/OTP:** 2
  - **Python:** 1
  - **Rust:** 0
  - **Go:** 2
  - **Node.js:** 1
  - **C11:** 0
- **Total counted hazards:**
  - **Alien:** **0**
  - **Erlang/OTP:** 2
  - **Python:** 106
  - **Rust:** 146
  - **Go:** 342
  - **Node.js:** 526
  - **C11:** 968
- **GC managed:**
  - **Alien:** **YES**
  - **Erlang/OTP:** YES
  - **Python:** YES
  - **Rust:** no
  - **Go:** YES
  - **Node.js:** YES
  - **C11:** no
- **Compiler pure enforcement:**
  - **Alien:** **YES**
  - **Erlang/OTP:** no
  - **Python:** no
  - **Rust:** no
  - **Go:** no
  - **Node.js:** no
  - **C11:** no
- **Direct 1-to-1 Lean 4 extraction:**
  - **Alien:** **YES (`3.81 ms`)**
  - **Erlang/OTP:** no
  - **Python:** no
  - **Rust:** no *(Charon/Aeneas)*
  - **Go:** no
  - **Node.js:** no
  - **C11:** no *(CompCert/VST)*

*\*C11 has no safe/unsafe boundary; raw pointers and undefined behavior apply throughout.*

#### Live Lean 4.36.0 Kernel Proof Comparison (7/7 Universal Theorems)

- **Mechanical AST -> Lean 4 extraction:**
  - **Alien:** **3.81 ms** *(2,125 LOC auto)*
  - **C11 Machine Model:** manual
  - **Ratio (C11 / Alien):** automated
- **Handwritten Lean 4 proof/model LOC:**
  - **Alien:** **103 LOC** *(77 code LOC)*
  - **C11 Machine Model:** 524 LOC *(433 code LOC)*
  - **Ratio (C11 / Alien):** **5.09x** *(5.62x code)*
- **Total Lean LOC (auto + handwritten):**
  - **Alien:** 2,228 LOC
  - **C11 Machine Model:** 524 LOC
  - **Ratio (C11 / Alien):** 0.24x
- **Side-condition hypotheses (7 thms):**
  - **Alien:** **1** *(`k1 != k2` only)*
  - **C11 Machine Model:** 53 *(ptr/alias/frame/UB)*
  - **Ratio (C11 / Alien):** **53.0x**
- **Kernel result (`#print axioms`):**
  - **Alien:** **7/7 PASS (+1 cor.) (`0 sorry`)**
  - **C11 Machine Model:** 7/7 PASS (`0 sorry`)
  - **Ratio (C11 / Alien):** exact parity

In addition to the 7 benchmark theorems, `make verify` kernel-checks **512 formal theorems** across 6 compiler/security/GC/actor/macro suites (including **53/53** certified E-graph optimizer laws) with **0 `sorry`** and **0 `sorryAx`**.
<!-- BENCH:VERIF_TABLE:END -->

</details>

---

## 7. Token Efficiency, Code & Binary Footprint

### 7.1 Agent Token Efficiency & Code Compactness

Pure S-expressions, 1-token polymorphic defaults, GC (eliminating ownership/lifetime boilerplate), and hygienic macros give Alien the lowest estimated LLM token cost, non-comment LOC, code byte size, and gzip entropy across all 7 implementations ([`bench/mini_alien.aln`](../bench/mini_alien.aln)).

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/tokens-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/tokens-1-light.svg"><img src="assets/bench/tokens-1-light.svg" alt="Agent Token Efficiency: Est. LLM Tokens" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/tokens-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/tokens-2-light.svg"><img src="assets/bench/tokens-2-light.svg" alt="Agent Token Efficiency: Non-Comment Code LOC" width="390"></picture>
</p>

<details>
<summary>Full 7-language token efficiency & code compactness table</summary>

<!-- BENCH:TOKEN_TABLE:START -->
- **Alien (`mini_alien.aln`):**
  - **Code LOC:** **1,191**
  - **Code Bytes:** **48.6 KB**
  - **Est. LLM Tokens (`chars/4`):** **12,151**
  - **Lex Tokens:** 12,822
  - **Gzip Entropy:** **9.2 KB**
  - **Ratio vs Alien:** **1.00x**
- **Python (`mini_alien.py`):**
  - **Code LOC:** 1,356
  - **Code Bytes:** 49.3 KB
  - **Est. LLM Tokens (`chars/4`):** 12,326
  - **Lex Tokens:** 10,383
  - **Gzip Entropy:** 10.4 KB
  - **Ratio vs Alien:** 1.01x
- **Erlang (`mini_alien.erl`):**
  - **Code LOC:** 1,498
  - **Code Bytes:** 62.1 KB
  - **Est. LLM Tokens (`chars/4`):** 15,538
  - **Lex Tokens:** 17,412
  - **Gzip Entropy:** 11.0 KB
  - **Ratio vs Alien:** 1.28x
- **Node.js (`mini_alien.js`):**
  - **Code LOC:** 1,754
  - **Code Bytes:** 70.2 KB
  - **Est. LLM Tokens (`chars/4`):** 17,548
  - **Lex Tokens:** 18,900
  - **Gzip Entropy:** 15.6 KB
  - **Ratio vs Alien:** 1.44x
- **Go (`mini_alien.go`):**
  - **Code LOC:** 2,969
  - **Code Bytes:** 73.0 KB
  - **Est. LLM Tokens (`chars/4`):** 18,258
  - **Lex Tokens:** 20,058
  - **Gzip Entropy:** 17.5 KB
  - **Ratio vs Alien:** 1.50x
- **Rust (`mini_alien.rs`):**
  - **Code LOC:** 2,327
  - **Code Bytes:** 88.3 KB
  - **Est. LLM Tokens (`chars/4`):** 22,070
  - **Lex Tokens:** 17,546
  - **Gzip Entropy:** 15.0 KB
  - **Ratio vs Alien:** 1.82x
- **C11 (`mini_alien.c`):**
  - **Code LOC:** 2,558
  - **Code Bytes:** 90.2 KB
  - **Est. LLM Tokens (`chars/4`):** 22,546
  - **Lex Tokens:** 20,880
  - **Gzip Entropy:** 17.9 KB
  - **Ratio vs Alien:** 1.86x

*Comments are stripped before measuring `Code LOC`, `Code Bytes`, `Est. LLM Tokens`, `Lex Tokens`, and `Gzip Entropy`. Note that S-expression parentheses are counted individually in `Lex Tokens` (where Python (`mini_alien.py`) is lowest) while Alien has the fewest non-comment LOC, code bytes, estimated LLM tokens, and compressed gzip entropy across all 7 languages.*
<!-- BENCH:TOKEN_TABLE:END -->

</details>

### 7.2 Code & Compiled Binary Footprint

Alien compiles to compact, standalone static zero-libc native ELF64 executables (`325.1-341.5 KB`): `17.4x` smaller than Go (`5.65 MB`) and `33.2x` smaller than Rust (`10.78 MB`), behind only dynamically linked C (`68.9 KB`).

Erlang's `38 KB` `.beam` artifact is bytecode requiring the full BEAM VM rather than a standalone native binary.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/code-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/code-1-light.svg"><img src="assets/bench/code-1-light.svg" alt="Source Size: Total LOC and Est. Tokens" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/code-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/code-2-light.svg"><img src="assets/bench/code-2-light.svg" alt="Standalone Native Binary Size" width="390"></picture>
</p>

<details>
<summary>Full 7-language compile time, source & binary footprint table</summary>

<!-- BENCH:CODE_TABLE:START -->
- **Alien (`-O1`):**
  - **Compile (med):** **68.32 ms**
  - **Compile (min):** 66.98 ms
  - **Binary / Bytecode:** **324.5 KB**
  - **Deps / Runtime:** **static (0 libc)**
  - **Source LOC:** **1,334**
  - **Source Bytes:** **52.7 KB**
  - **Est. LLM Tokens:** **~13,184**
- **Alien (`-O2`):**
  - **Compile (med):** **186.90 ms**
  - **Compile (min):** 178.37 ms
  - **Binary / Bytecode:** **341.0 KB**
  - **Deps / Runtime:** **static (0 libc)**
  - **Source LOC:** **1,334**
  - **Source Bytes:** **52.7 KB**
  - **Est. LLM Tokens:** **~13,184**
- **Go (`go1.27.3`):**
  - **Compile (med):** 71.10 ms
  - **Compile (min):** 68.21 ms
  - **Binary / Bytecode:** 5.65 MB
  - **Deps / Runtime:** dynamic (1 libs)
  - **Source LOC:** 3,182
  - **Source Bytes:** 76.1 KB
  - **Est. LLM Tokens:** ~19,025
- **Erlang (`erlc`, BEAM OTP 26):**
  - **Compile (med):** 962.76 ms
  - **Compile (min):** 927.07 ms
  - **Binary / Bytecode:** 38.0 KB (.beam)
  - **Deps / Runtime:** BEAM OTP 26 (VM required)
  - **Source LOC:** 1,642
  - **Source Bytes:** 65.3 KB
  - **Est. LLM Tokens:** ~16,336
- **C11 (`gcc -O0`):**
  - **Compile (med):** 202.83 ms
  - **Compile (min):** 200.85 ms
  - **Binary / Bytecode:** 71.1 KB
  - **Deps / Runtime:** dynamic (1 libs)
  - **Source LOC:** 2,839
  - **Source Bytes:** 94.2 KB
  - **Est. LLM Tokens:** ~23,562
- **C11 (`gcc -O2`):**
  - **Compile (med):** 1,199.65 ms
  - **Compile (min):** 1,108.29 ms
  - **Binary / Bytecode:** 68.9 KB
  - **Deps / Runtime:** dynamic (1 libs)
  - **Source LOC:** 2,839
  - **Source Bytes:** 94.2 KB
  - **Est. LLM Tokens:** ~23,562
- **Rust (`rustc -O0`):**
  - **Compile (med):** 620.99 ms
  - **Compile (min):** 610.03 ms
  - **Binary / Bytecode:** 11.22 MB
  - **Deps / Runtime:** dynamic (2 libs)
  - **Source LOC:** 2,458
  - **Source Bytes:** 90.3 KB
  - **Est. LLM Tokens:** ~22,587
- **Rust (`rustc -O`):**
  - **Compile (med):** 2,618.49 ms
  - **Compile (min):** 2,599.34 ms
  - **Binary / Bytecode:** 10.78 MB
  - **Deps / Runtime:** dynamic (2 libs)
  - **Source LOC:** 2,458
  - **Source Bytes:** 90.3 KB
  - **Est. LLM Tokens:** ~22,587
- **Node.js (v24.19.0):**
  - **Compile (med):** n/a
  - **Compile (min):** n/a
  - **Binary / Bytecode:** n/a
  - **Deps / Runtime:** Node.js v24.19.0
  - **Source LOC:** 1,899
  - **Source Bytes:** 72.7 KB
  - **Est. LLM Tokens:** ~18,167
- **Python (CPython 3.12.15):**
  - **Compile (med):** n/a
  - **Compile (min):** n/a
  - **Binary / Bytecode:** n/a
  - **Deps / Runtime:** CPython 3.12.15
  - **Source LOC:** 1,641
  - **Source Bytes:** 52.8 KB
  - **Est. LLM Tokens:** ~13,197
<!-- BENCH:CODE_TABLE:END -->

</details>

---

## 8. AlienBrowser Benchmarks (AML vs Legacy & 5-Engine Scorecard)

Measured across 5 interleaved rounds on a 192-vCPU AMD EPYC Genoa host (200-card / ~1,000-node interactive page, `1280x720` RGBA; full tables and baselines in [`bench/browser/README.md`](../bench/browser/README.md)):

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/browser/browser-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/browser/browser-1-light.svg"><img src="assets/browser/browser-1-light.svg" alt="AlienBrowser: 720p Full-Fidelity Paint" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/browser/browser-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/browser/browser-2-light.svg"><img src="assets/browser/browser-2-light.svg" alt="AlienBrowser: AML vs Legacy Pipeline" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/browser/browser-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/browser/browser-3-light.svg"><img src="assets/browser/browser-3-light.svg" alt="AlienBrowser: Tab Isolation Recycle" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/browser/browser-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/browser/browser-4-light.svg"><img src="assets/browser/browser-4-light.svg" alt="AlienBrowser: Sandboxed Reactivity" width="390"></picture>
</p>

- **Full-Fidelity 720p Paint** (200 cards, rounded corners + glyphs):
  - **AlienBrowser (`-O2`):** **98 us** (`10,204 FPS`; fresh+tiles `223 us`)
  - **C11 (`-O3`):** 222 us | **Rust (`-O3`):** 279 us | **Bun (JSC):** 1,322 us | **Node.js (V8):** 1,623 us
  - **Result:** **#1** (**2.27x** C11, **2.85x** Rust, **13.5x** Bun, **16.6x** Node)
- **Dirty-Tile Repaint** (1/15 tile, full fidelity):
  - **AlienBrowser (`-O2`):** **9 us** (`111,111 FPS`)
  - **C11 (`-O3`):** 30 us (`11 us` flat) | **Rust (`-O3`):** 35 us (`11 us` flat) | **Bun (JSC):** 106 us | **Node.js (V8):** 213 us
  - **Result:** **#1** (**3.33x** C11, **3.89x** Rust, **11.8x** Bun, **23.7x** Node; **1.22x** faster than flat `11 us`)
- **20-Domain Tab Recycle** (AlienOS `os_ref` reference-model `DRAIN_SLOT` vs OS proc/VM ctx):
  - **AlienBrowser (`-O2`):** **7 us** idle-slot `os_ref` recycle (0 queued frames) | **91 us** loaded-queue drained recycle (2 queued outbound IPC frames on `ch-tab-0-svc` and `ch-tab-0-comp`, `2.02x` faster via cap-table identity reuse & empty-queue short-circuiting while exercising full `ipc_recv`, `mem_unmap`, and crash/recovery/respawn)
  - **Reference OS process / VM context baselines:** Bun (JSC) `124 us` (`vm`) | C11 (`-O3`) `125 us` (`fork`) | Rust (`-O3`) `378 us` (`Command`) | Node.js (V8) `509 us` (`vm`)
  - **Scope note:** C11/Rust/Bun/Node baselines measure OS process or VM teardown rather than in-process reference-kernel slots, so no cross-paradigm speedup ratio is claimed
- **Sandboxed Reactive Update** (`AMLV1` / Legacy JS `JBC`):
  - **AlienBrowser (`-O2`):** **57 ns** (`AMLV1`) / **70 ns** (`JBC`, compile+run `2 us`)
  - **C11 (`-O3`):** 42 ns (unsandboxed) | **Rust (`-O3`):** 33 ns (unsandboxed) | **Node.js (V8):** 297 ns | **Bun (JSC):** 480 ns
  - **Result:** **#1 vs VMs** (`AMLV1` **5.21x** V8 & **8.42x** JSC; `JBC` **4.24x** V8 & **6.86x** JSC; **3,000x** over `210 us` AST)
- **Cold 720p First Frame** (`.amlb` v2 vs Legacy HTML5+CSS4):
  - **AlienBrowser (`-O2`):** **191 us** (`35 us` parse, `27 us` layout, `98 us` paint) vs Legacy `323 us` (`125 us` parse, `19 us` layout, `81 us` paint); on Apple M4 Pro native ARM64 beats Apple `WKWebView` by **21.1x-23.2x** cold TTFR and **1.80x-2.24x** warm TTFR (`4.55-5.14 ms` vs `8.60-10.53 ms`, **72/72** cold + **72/72** warm paired wins across all 6 V18 pages; earlier V16 3-page macOS 27.0 shootout: **3.27x-3.34x** cold `65.6-68.3 ms` vs `215.7-223.4 ms`, **1.91x-2.13x** warm `3.99-4.20 ms` vs `7.79-8.96 ms`, **72/72** paired wins)
  - **Result:** **1.69x faster** cold frame & **3.57x faster** parse vs Legacy (after **4.14x** Legacy parse & **2.26x** Legacy E2E acceleration); **21.1x-23.2x** cold / **1.80x-2.24x** warm TTFR vs Apple `WKWebView` on M4 Pro (**0.369-0.930 ms** 720p render on physical Galaxy S23)
- **Live Loopback QUIC HTTP/3 -> First Pixel** (`.amlb` v2 5.7 KB):
  - **AlienBrowser (`-O2`):** **3.27 ms** (`3,083 us` H3 + `191 us` frame = `3,274 us`)
  - **Result:** Full fresh Ed25519 QUIC/TLS 1.3 handshake + pinned key + 720p frame
- **Live `AMLP1` Patch** (`30 B` CRC-32 diff + dirty tile):
  - **AlienBrowser (`-O2`):** **1 us** layout / **10 us** E2E (**100,000 live DOM+pixel updates/sec**)
- **6 Stripped Zero-Import Wasm32 Profiles & Native Mobile AOT:**
  - **Wasm32 Sizes (`gzip -9 -n`, `0` imports each):** **851.9 KiB** (**`308.7 KiB`** gz9, `0` polymorphic runtime fns, `-73.7%` cold gz / `-73.6%` raw vs Full, `0/42` banned cold modules, 0 cold ImgDec/JS/media/persist/AI fetches) Lean Web (+**719.4 KiB** / `268.9 KiB` gz9 dedicated 64 MiB `alien_browser_imgdec.wasm` sandbox + **998.1 KiB** / `357.4 KiB` gz9 Lazy JS + **1.68 MiB** / `617.1 KiB` gz9 Lazy Media & Tools) / **3.15 MiB** (`1.15 MiB` gz9, 53 exports) Full / **515.0 KiB** (`197.8 KiB` gz9) Slim / **240.1 KiB** (`100.9 KiB` gz9) Core
  - **Native Mobile AOT (`--release --aot-only --a11y-strict`, `lint-a11y = 0`):** Direct iOS `arm64` Mach-O **37,454 B** (`14,390 B` gz9, **-19.4%** raw / **-21.9%** gz9 smaller than `46,464 B` / `18,417 B` gz9 Apple Clang `-O2`), Android `AArch64` ELF64 **43,320 B** (`14,913 B` gz9), Wasm32 AOT **14,386 B** (`6,306 B` gz9), `app.c` **179,571 B** (`17,750 B` gz9); portable bytecode `app.ambc` (`--release --a11y-strict`) **11,659 B** (`5,740 B` gz9)
  - **Runtime:** `0` Wasm imports (`53` Full exports; `51 KiB` gz SIL OFL 1.1 TTFs; `8.5 ms` cold 3-TTF boot; `689.0 ms` hosted cold Wasm32 FCP in Apple M4 Pro `WKWebView`; iPhone 17 Pro iOS 26.2 Simulator Mobile Safari `?v=18.0`: 0 cold ImgDec, JS, media, or AI fetches across 13 total HTTP requests; `0.00 MB` soak drift, `54.00 MB` peak)


## 9. Additional A/B Harnesses

- **Freestanding Typed Alien-S (`--target x86-64-none -O2 --verify-ir` vs GCC 11.5 / Clang 23.1 / Rust 1.99 `#![no_std]` `-O3`, 15 interleaved rounds on AMD EPYC Genoa, 5/5 bit-exact parity; [`results.json`](../bench/alien_s/results.json), [`bench/alien_s/README.md`](../bench/alien_s/README.md)):**
  - `eq_bytes` (256 B): **10.17 ns** (`25.16 GB/s`; **1.37x** faster than Clang `13.95 ns`, **1.53x** faster than GCC `15.89 ns`, **2.02x** faster than Rust `20.58 ns`).
  - `find_byte` (256 B): **22.20 ns** (`11.53 GB/s`; **1.16x** faster than Clang `26.79 ns`, **1.21x** faster than GCC `26.92 ns`, **1.31x** faster than Rust `28.97 ns`).
  - `cmp_bytes` (256 B): **13.95 ns** (`18.35 GB/s`; **1.07x** faster than Clang `14.94 ns`, **1.10x** faster than GCC `16.06 ns`, **1.49x** faster than Rust `20.74 ns`).
  - `scan_dec_exp` (10 B batch): **5.94 ns** (`168.24 Mcalls/s`; **1.05x** faster than Clang `6.33 ns`, **1.14x** faster than Rust `6.75 ns`; trails GCC `5.68 ns` by `0.27 ns` / `4.7%`, Active WIP).
  - `crc32c_sw` (256 B, zero LUT): **1,271.98 ns** (`201.26 MB/s`; **1.16x** faster than Rust `1,476.73 ns`, **1.24x** faster than Clang `1,583.94 ns`, **2.35x** faster than GCC `2,994.74 ns`).
  - Compiled `.text` footprint: **1,295 B** on `x86-64-none -O2` (`0` undefined symbols, smaller than Rust `1,355 B` with `2` panic relocations) and **1,340 B** on `aarch64-none -O2` (GCC `1,243 B`, Clang `995 B`).

- **Live Multi-Pillar Wasm32 Playground ([`bench/playground/results.json`](../bench/playground/results.json), [Live Playground](https://alienlang.github.io/alien/playground/)):**
  - **Footprint:** 7 zero-import `--verify-ir` Wasm32 binaries totaling **0.98 MiB** gz9 (`2.67 MiB` raw, `10.75 MiB` init RAM; eager cold shell **515.9 KiB** gz9)
  - **In-browser OLAP & ML (Node v24 / Bun 1.3.11):** 40K star join **9.59 / 9.60 ms**, 40K CTE+Window **7.11 / 10.79 ms**, 48-row DCNv2+MLP AdamW step **2.90 / 4.38 ms**, and Mini-GPT INT8 **606.1 / 511.5 tok/s**
  - **Verification:** **34** Lean 4.36.0 proofs and iOS 27.0 Mobile Safari / Apple WebKit zero-error checks
- **Are We Fast Yet (AWFY 11-Benchmark Suite, 8 Runtimes; [`bench/awfy/results.json`](../bench/awfy/results.json), [`bench/awfy/README.md`](../bench/awfy/README.md)):**
  - **Overall 11-benchmark geometric mean (#1 across all 8 runtimes, 9 rotated CPU-102 rounds on `cee3a66e6d`, `dirty: false`, bit-exact; schema stores medians only):** **1.45x** (`1.453x`) C (`clang 23.1 -O3`), **1.53x** (`1.527x`) C++ (`clang++ 23.1 -O3`), **1.80x** (`1.799x`) Rust (`rustc 1.99 -O`), **2.18x** (`2.181x`) Go, **2.50x** (`2.496x`) OCaml (`ocamlopt 5.5.2 +flambda -O3`), **3.13x** (`3.129x`) Node V8, and **3.48x** (`3.475x`) Bun JSC (see [`bench/awfy/README.md`](../bench/awfy/README.md) for `-march=native` and `gcc -O3` disclosures).
  - **11 of 11 (100%) outright `#1` clean sweep over C++, Rust, OCaml, Go, Node V8, and Bun JSC, plus 10 of 11 wins over unchecked C (with `DeltaBlue` vs C tracked as Active WIP):**
    - `Storage`: **36.84 ms** (**2.84x** C `104.57 ms`, **5.44x** C++ `200.39 ms`, **9.69x** Rust `356.87 ms`, **4.61x** OCaml `169.95 ms`, **10.67x** Go `393.14 ms`)
    - `Mandelbrot`: **14.09 ms** (**3.33x** C `46.87 ms`, **3.33x** C++ `46.97 ms`, **3.33x** Rust `46.86 ms`, **3.32x** OCaml `46.72 ms`, **3.34x** Go `47.08 ms`)
    - `NBody`: **11.96 ms** (**1.63x** C `19.49 ms`, **1.64x** C++ `19.57 ms`, **1.12x** Rust `13.36 ms`, **1.72x** OCaml `20.60 ms`, **1.74x** Go `20.75 ms`)
    - `Sieve`: **18.03 ms** (**1.80x** C `32.43 ms`, **1.15x** C++ `20.70 ms`, **1.15x** Rust `20.80 ms`, **2.97x** OCaml `53.57 ms`, **2.09x** Go `37.60 ms`)
    - `Permute`: **12.57 ms** (**1.31x** C `16.45 ms`, **1.32x** C++ `16.64 ms`, **1.33x** Rust `16.68 ms`, **2.13x** OCaml `26.81 ms`, **1.80x** Go `22.57 ms`)
    - `Towers`: **10.59 ms** (**1.18x** C `12.47 ms`, **1.18x** C++ `12.48 ms`, **2.34x** Rust `24.73 ms`, **2.27x** OCaml `24.02 ms`, **1.48x** Go `15.68 ms`)
    - `List`: **18.65 ms** (**1.15x** C `21.43 ms`, **1.15x** C++ `21.49 ms`, **1.83x** Rust `34.15 ms`, **1.93x** OCaml `35.91 ms`, **1.21x** Go `22.65 ms`)
    - `Bounce`: **12.25 ms** (**1.13x** C `13.83 ms`, **1.13x** C++ `13.79 ms`, **1.15x** Rust `14.05 ms`, **1.90x** OCaml `23.21 ms`, **2.04x** Go `24.97 ms`)
    - `Queens`: **6.15 ms** (**1.08x** C `6.66 ms`, **1.22x** C++ `7.51 ms`, **1.06x** Rust `6.53 ms`, **2.58x** OCaml `15.87 ms`, **2.09x** Go `12.83 ms`)
    - `Richards`: **3.52 ms** (**1.04x** C `3.66 ms`, **1.06x** C++ `3.75 ms`, **1.42x** Rust `5.00 ms`, **2.15x** OCaml `7.56 ms`, **1.22x** Go `4.28 ms`)
    - `DeltaBlue`: **6.44 ms** (**1.17x** C++ `7.56 ms`, **1.57x** Rust `10.09 ms`, **3.07x** OCaml `19.76 ms`, **2.46x** Go `15.86 ms`; **Active WIP (optimization in progress)** vs unchecked C `6.32 ms`, `0.981x`)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/awfy-geomean-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/awfy-geomean-light.svg"><img src="assets/bench/awfy-geomean-light.svg" alt="Are We Fast Yet 11-Benchmark 8-Language Geomean" width="49%"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/awfy-kernels-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/awfy-kernels-light.svg"><img src="assets/bench/awfy-kernels-light.svg" alt="Are We Fast Yet Highlight Kernels" width="49%"></picture>
</p>

- **Embedded & Freestanding Safety-Critical Benchmarks ([`bench/embedded/results.json`](../bench/embedded/results.json), [`bench/embedded/README.md`](../bench/embedded/README.md)):**
  - **Native freestanding x86-64 (`--lib --freestanding -O2`, `944-2,782 B` `.text`, `0` undef syms vs Clang 23.1 `-O3` & Rust 1.99 `no_std`):**
    - `dsp_ring_fold`: **112.2 ms** (**1.08x** Clang `120.8 ms`, **1.08x** Rust `121.1 ms`)
    - `interlock_step`: **56.3 ms** (**1.38x** Clang `77.7 ms`, **1.36x** Rust `76.6 ms`)
    - `crc8_pack_verify`: **194.3 ms** (**1.13x** Clang `218.6 ms`, **1.07x** Rust `207.6 ms`)
    - `power_duty_admit`: **35.2 ms** (**1.07x** Clang `37.6 ms`, **1.24x** Rust `43.7 ms`)
  - **Wasm32 1-page (`64 KiB` RAM) MCU builds (`1,325-2,157 B` gz9, `0` imports; `power_budget` `2,239 B` raw < Clang `-O3` `2,364 B`):**
    - `wasm_dsp_ring_fold`: **22.6 ms** (**1.31x** Clang `-O3` `29.6 ms`, **1.55x** `-Oz`)
    - `wasm_crc8_pack_verify`: **27.4 ms** (**1.20x** Clang `-O3` `32.9 ms`, **1.26x** `-Oz`)
    - `wasm_interlock_step`: **28.2 ms** `Emb1p` (beats Clang `-O3`/`-Oz` `28.5 ms`)
    - `wasm_power_duty_admit`: **14.2 ms** (**1.01x** Clang `-O3`/`-Oz` `14.4 ms`)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/embedded-native-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/embedded-native-light.svg"><img src="assets/bench/embedded-native-light.svg" alt="Embedded Native Freestanding Benchmarks" width="49%"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/embedded-wasm-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/embedded-wasm-light.svg"><img src="assets/bench/embedded-wasm-light.svg" alt="Embedded Wasm32 MCU Benchmarks" width="49%"></picture>
</p>

- **Native Unboxed 64-Bit Wrapping `u64` ALU (`-O2 --verify-ir` vs GCC 15.2.1 / Clang 23.1.3 `-O3 -march=x86-64-v3`, 11 interleaved pinned-core trials on AMD EPYC Genoa, exact checksum parity, beats GCC 6/6 and Clang 5/6 + `0.4%` tie; [`results.json`](../bench/u64/results.json), [Design](ALIEN-U64-DESIGN.md)):**
  - `xxHash64` (64 MiB): **#1** at **4.70 ms** (`0.143 ms` IQR; **37.8x** vs pre-`u64`, **1.27x** faster than GCC `5.99 ms` and **1.29x** faster than Clang `6.04 ms` via CPUID-gated EVEX `vpmullq`/`vprolq`).
  - `SplitMix64` (100M iters): **#1** at **51.52 ms** (`1.236 ms` IQR; **40.7x** vs pre-`u64`, **1.27x** GCC `65.57 ms`, **1.12x** Clang `57.94 ms`).
  - Two-accumulator `pair` loop (20M iters): **#1** at **2.27 ms** (`0.101 ms` IQR; **1.52x** GCC `3.45 ms`, **1.09x** Clang `2.48 ms`).
  - `TwangMix64` (100M iters): **#1** at **486.44 ms** (`4.415 ms` IQR; **3.54x** vs pre-`u64`, **1.22x** GCC `593.44 ms`, **1.14x** Clang `555.45 ms`).
  - `128-bit mul-accumulate` (100M iters): **#1** at **69.16 ms** (`1.001 ms` IQR; **23.5x** vs pre-`u64`, **1.20x** GCC `83.02 ms`, **1.04x** Clang `72.06 ms`).
  - `MurmurHash64A` (64 MiB): **11.77 ms** (`0.099 ms` IQR; **17.1x** vs pre-`u64`, beats GCC `11.80 ms` and within `0.4%` of Clang `11.73 ms`).

Interleaved harnesses compare two compiler builds, or Alien against other languages, on focused workloads; each benchmark prints a checksum, digest prefix or certified answer so the results can be compared:

- **[`bench/audio_rt/run_bench.aln`](../bench/audio_rt/run_bench.aln)**:
  - *Measures*: Real-time audio DSP kernels (biquad, SVF, 64-voice synth, compressor/limiter) vs matched C++17 scalar/SIMD and pinned JUCE 8.0.6 across Linux x86-64, V8/JSC Wasm32 SIMD128, and Apple Silicon M4 Pro with 0-ULP parity ([`bench/audio_rt/README.md`](../bench/audio_rt/README.md)).
  - *Usage*: `bench/audio_rt/run_bench.aln --iters 15000 --warmup 2000 --rounds 3`
- **[`bench/f64_bench_run.aln`](../bench/f64_bench_run.aln)**:
  - *Measures*: Ryu `f64` printing, Eisel-Lemire parsing, and shortest round-trips ([`bench/f64_bench.aln`](../bench/f64_bench.aln)).
  - *Usage*: `bench/f64_bench_run.aln OLD_COMPILER NEW_COMPILER [RUNS=9]`
- **[`bench/hmac_bench_run.aln`](../bench/hmac_bench_run.aln)**:
  - *Measures*: SHA-256/HMAC-SHA256 on 64 MiB bulk data and 300,000 small messages ([`bench/hmac_bench.aln`](../bench/hmac_bench.aln)).
  - *Usage*: `bench/hmac_bench_run.aln OLD_COMPILER NEW_COMPILER [RUNS=9]`
- **[`bench/map_key_prepare.aln`](../bench/map_key_prepare.aln)**:
  - *Measures*: One `map-keys` call over keys that share an `n`-node graph.
  - *Usage*: compile it, then run `--call bench-deep --args '(8192)'`
- **[`bench/sat/run.aln`](../bench/sat/run.aln)**:
  - *Measures*: Pure CDCL SAT ([`sat`](../lib/README.md#sat-sataln)) vs C `-O3`, Rust, Go, Node.js and Python implementations of the same search (identical conflict, decision and propagation counts) on 21 default instances or 41 curated `--phase120` instances (40 seeded 120-variable/510-clause 3-SAT instances plus `PHP(7,6)`, recorded in `bench/sat/results.json`); `--combinatorial` runs the separate DLX exact-cover suite (12-Queens and 50 AI Escargot Sudokus).
  - Every answer is certified before timing ([`bench/sat/README.md`](../bench/sat/README.md)).
  - *Usage*: `bench/sat/run.aln [--phase120] [--combinatorial] [--reps N] [--pin CPU] [--quick] [--baseline-rev REV]`
- **[`bench/sat/differential.aln`](../bench/sat/differential.aln)**:
  - *Measures*: `sat` soundness across 1,013 instances at `-O1`, `-O2`, GC64K and AArch64 against the C comparator (optionally ASan+UBSan), the legacy API and a baseline revision, plus hostile DIMACS/DRAT fuzzing.
  - *Usage*: `bench/sat/differential.aln [--count N] [--sanitize] [--baseline-rev REV] [--fuzz N]`
- **[`bench/slp_multistore_bench.aln`](../bench/slp_multistore_bench.aln)**:
  - *Measures*: SLP loops that store two to four vectors per iteration (in-place complex multiply, a three-vector rotation, four outputs from one source, a 4x-unrolled two-vector update) and a one-store stencil whose invariant coefficient is the first operand (the commuted hoisted broadcast), over 4096-element `f64-vec`s.
  - Prints kernel time only (the copies that restore unique vectors between repetitions are not timed) and the checksum bits, so two compiler builds can be compared directly.
  - *Usage*: compile it with `build/alien -O2`, then run `--call main -- <cmul|rot3|four|unr2|bcast> [reps]`
- **[`bench/strbuf_hoist_bench_run.aln`](../bench/strbuf_hoist_bench_run.aln)**:
  - *Measures*: `strbuf-push-byte!` and `strbuf-push-u56!` masking loops into fresh builders and a bulk append, each over 64 MiB of output from 64 KiB or 1 MiB payloads, ending in the consumed-builder `strbuf-to-str` ([`bench/strbuf_hoist_bench.aln`](../bench/strbuf_hoist_bench.aln)).
  - Reports kernel time, `--gc-stats` `ALLOC_BYTES`, and (with `perf`) user-mode instructions per arm; checksums cross-checked.
  - *Usage*: `PIN=4 bench/strbuf_hoist_bench_run.aln [--reps N] [--compiler PATH] [--against PATH]`
- **[`bench/word_bench_run.aln`](../bench/word_bench_run.aln)**:
  - *Measures*: One build comparing `bytes-u56-at` word scan, `strbuf-push-u56!` word append, and `fxmulhi` multiply chain against former idioms and `gcc -O2` ([`bench/word_bench.aln`](../bench/word_bench.aln), [`bench/word_bench.c`](../bench/word_bench.c)); kernel time only, checksums cross-checked.
  - *Usage*: `PIN=4 bench/word_bench_run.aln [--reps N] [--compiler PATH]`

---

## 10. Reproducing & Auto-Updating

Running `make bench`, `./bench/acr/conc_bench/run_conc_bench.sh`, or `make verify` automatically refreshes all 230 managed outputs (12 combined SVGs, 214 responsive Light/Dark SVGs, and 4 Markdown files) whenever full results are written (unless `UPDATE_BENCH_DOCS=0`).

For Alien-ML, after `./bench/ml/run_bench.aln` successfully writes `--out-json`, if that path resolves to `<repo>/bench/ml/results.json` and `UPDATE_BENCH_DOCS` is not `0`, it runs `tools/scripts/update-bench-docs.aln --root <repo>`; otherwise it prints a skip message:

```bash
make all                                                               # Build self-hosted compiler + all 16 native tools
make bench                                                             # Workloads 1-4 across 7 languages (writes bench/results.json + updates charts/docs)
./bench/acr/conc_bench/run_conc_bench.sh                               # 6-language ACR concurrency suite (writes bench/acr/conc_bench/results.json + updates charts/docs)
./bench/ml/run_bench.aln --threads 8 --iters 20 --warmup 5 --out-json bench/ml/results.json --with-infer # Alien-ML CPU + quantized inference (matched 8-thread CPU run; updates docs if path resolves to <repo>/bench/ml/results.json)
make verify                                                            # Workload 5 Lean 4 proofs (writes verif_results.json + updates charts/docs)
make update-bench-docs                                                 # Regenerate all 230 managed outputs (12 combined SVGs + 214 responsive Light/Dark SVGs + 4 Markdown docs)
```

Check whether committed charts and tables match the latest JSON data (pure Alien, zero Python):

```bash
PATH="$PWD/build:$PATH" ./tools/scripts/update-bench-docs.aln --check
```

Pass `UPDATE_BENCH_DOCS=0` to run benchmark scripts without modifying docs:
[`./bench/run_bench.aln`](../bench/run_bench.aln), [`./bench/acr/conc_bench/run_conc_bench.sh`](../bench/acr/conc_bench/run_conc_bench.sh), [`./bench/ml/run_bench.aln`](../bench/ml/run_bench.aln), or [`./bench/verify/run_verify.aln`](../bench/verify/run_verify.aln).
