# ML-INFER (M9): Alien-ML Full-Stack Inference, Formally Verified PagedAttention, Quantized Decode, and Closed-Loop Online RLVR

- **Status**: Approved v2.2 (Unanimous 3/3 APPROVE: Opus, Neon, Codex; 0 CRITICAL, 0 HIGH)
- **Implemented surface**: The acceptance criteria below describe the design, not release status. Run `PATH="$PWD/build:$PATH" ./tests/ml/run_ml_tests.aln m9` from the repository root to exercise the landed RecSys, paging/proofs, quantization, sampling/speculative decoding, Round 4 and Round 5 regressions, serving, and closed-loop RLVR suites, plus the `train_dlrm.aln` and `rlvr_loop_demo.aln` examples. The paging/proof suite checks 35 theorems (18 in `verify_paged_kv.aln` and 17 in `verify_infer.aln`) with native verification and real Lean 4. The standalone `verify` JSON certificate now covers all **10 pure formal ML modules** (`209` extracted Lean 4 `0 sorry` theorems: the five M8 modules, `verify_paged_kv.aln`, `verify_infer.aln`, plus `verify_mem_plan.aln`, `verify_checkpoint.aln`, and `verify_tbe_hstu.aln`), alongside `391` hand-modeled Lean 4 theorems in `bench/verify/ml/*.lean` (**600 total, `0 sorry`**) and **80 built-in PTX modules / 372 0-spill kernels** verified by `tools/scripts/audit-all-ptx-sass.aln`; `bench/ml/bench_infer.aln` is the measured inference benchmark.
- **Target Repo**: `alienlang/alien` (strictly scoped to `lib/ml/`, `ext/ml/`, `tests/ml/`, `examples/ml/`, `bench/ml/`, `docs/`)
- **Prerequisites (Already Landed on `origin/main`)**:
  - `M0-M7` + Perf R1 (`7f1fd30`..`9e480be`): Pure numeric/shape substrate, Alien-S-GPU / PTX 7.x / SIMT race sim, C11/CUDA/cuBLAS/NCCL runtime (`ext/ml/alien_ml_rt.c` with AVX-512F microkernels up to 233 GF/s, inline RPC, TSan/ASan hardened, `DT_U8` support), reverse-mode AD, fusion, GPT-2 (`hf_gpt2.aln`), Llama-3/Qwen (`hf_llama.aln`), BPE (`bpe.aln`), LoRA (`lora.aln`), `pytree_uniq.aln`, `defkernel.aln`, `triton.aln` (`deftile` certifying tile GPU DSL), and `M8` Full-Stack Verifiability (`0690563`, 123 Lean 4 `0 sorry` theorems, 1,066 VCs, 811 kernel certs, turnkey JSON proof certificate).
  - Core Alien stdlib already on `main`: `lib/acr_http.aln` (green-actor HTTP/1.1 + chunked SSE streaming `acr-http-stream-start/chunk/end`), `lib/sse.aln` (WHATWG SSE + OpenAI stream parser), `lib/sjson.aln` (JSON encoder/decoder), `lib/ml/philox.aln` (deterministic counter RNG).

---

## 1. Executive Summary & Core Thesis

Modern LLM serving is fragmented across five incompatible runtimes: a Python control plane (GIL contention, dispatch jitter, ~250 MB baseline RSS), C++/CUDA kernels (`vLLM`/`FlashInfer`), Python-traced GPU compilers (`Triton`/`torch.compile`), Rust/Go tokenizers and HTTP routers, and external orchestration (`Ray`/gRPC) to shuttle weights between trainers and rollout engines.

**Alien-ML M9 (`ml.infer`)** collapses the entire inference and post-training loop into **one compiled, pure-by-default, formally verifiable native binary**:

1. **Primary Focus -- Native Alien-Trained Full-Stack Synergy**:
   - **Zero-Serialization Shared-Slot Live Train <-> Serve**: Trainer (`autograd`/`optim`/`lora`) and inference engine (`infer_engine`) share immutable, root-epoch-pinned runtime tensor handles (`SlotId`) inside `RtSession` via generation-stamped `WeightSnapshot` and `AdapterSnapshot` descriptors -- avoiding `.safetensors` serialization, disk writes, and HTTP/NCCL weight-sync stalls while guaranteeing zero use-after-free and zero mid-stream weight tearing.
   - **Multi-Tenant Zero-Copy LoRA Hot-Swapping**: Serve concurrent requests with distinct `(adapter_id, adapter_version)` overlays on one shared base model and atomically publish newly trained LoRA or full weights with deferred retirement once active requests drain.
   - **Closed-Loop Online RLVR / GRPO in One Process**: A single binary prefill-evaluates each prompt once, forks its KV state across all $G$ completions via first-class `pager-fork-seq` (sharing partial tail blocks copy-on-write), grades completions inside a bounded `--caps none` deterministic verifier, computes GRPO group-relative advantages + Schulman `k3` KL against the frozen base policy (`adapter = nil`, zero duplicate weights), updates FP32 LoRA parameters via `autograd` + `optim`, and publishes the updated adapter directly into the live engine.
   - **Formal Verifiability Across Serving (`0 sorry` Lean 4 + `--verify-native` + Translation Validation)**: Mechanize 35 new Lean 4 `0 sorry` theorems across `verify_paged_kv.aln` (18 theorems: slot/physical/byte bounds, GQA mapping, CoW exclusivity, conservation, prefix-match remainder `>= 1`, fork/truncation deltas) and `verify_infer.aln` (17 theorems: Q8/Q4 byte-index & scale-group bounds, VNNI chunk overflow safety, speculative cursor conservation, grammar mask non-deadlock, top-k/top-p survival), integrated directly into `./tests/ml/run_ml_tests.aln verify` alongside C11 invariant checks, differential tests, and ASan/UBSan/TSan fuzzing.
2. **Zero-Pain HuggingFace / PyTorch `.safetensors` Drop-In**:
   - Reuses already-landed `hf_gpt2.aln`, `hf_llama.aln`, `ckpt.aln`, and `bpe.aln` with an explicit weight-normalization layer (GPT-2 `Conv1D` `[in, out] -> [out, in]` transpose + fused `c_attn` split, tied `embed_tokens`/`lm_head` handling, `config.json` parsing via `sjson` for `rope_theta`, `rms_norm_eps`, `bos_token_id`, plural `eos_token_ids`, and `bf16`/`f16` -> `f32` upcast). Zero Python and zero `pickle`.

### Explicit Scope Boundaries & Non-Goals for M9
- **No core compiler/VM changes**: Strictly ML-scoped (`lib/ml/`, `ext/ml/`, `tests/ml/`, `examples/ml/`, `bench/ml/`, `docs/`). Every module in `lib/ml/` has `0 !dyn`, docstrings on every `def`/`def-`, zero em dashes, and passes `./build/alien-fmt --check`.
- **Execution backend scoping (updated post-M9 for M14 / GAP-1..6)**:
  - CPU runtime inference verbs (`EPOCH_KEEP`, `QUANT_PACK_*`, `QGEMM`, `KV_POOL_ALLOC`, `KV_POOL_APPLY`, `PAGED_ATTN`) execute natively on CPU (`RtPool` + AVX-512 BF16/VNNI/F / AVX2 / scalar) and score **140 / 144 wins (`97.2%`)** on 192-vCPU AMD EPYC-Genoa Llama-3.2 `1B`/`3B` (`8T`/`16T`, [`bench/ml/results_scale.json`](../bench/ml/results_scale.json)), sweeping `100%` of `BF16`, `Q8_VNNI`, `Q4_G32`, and `B=4` continuous-batching cells (4 remaining losses: `3B 8T q8_0` FP32-act TTFT where `Q8_VNNI` wins `2.18x`, and 3 `FP32` `B=1` decode cells within `2.5%-12.8%`).
  - End-to-end NVIDIA A100-SXM4-80GB CUDA inference (`GAP-1` W8A16/W4A16 tensor-core MMA + W4T GEMV, `GAP-2`/`GAP-2b` native-BSHD `FLASH_ATTN_FWD` + bounded cached cuBLASLt + 64-row FP32 FlashAttention, `GAP-3` fused `ROPE_PAGED_KV_WRITE` + 128-bit BF16 GEMV + fused residual RMSNorm/SwiGLU) is now landed and certified at **53 Alien wins / 7 ties / 0 PyTorch wins** across the 60-cell Llama-3 (`1B`/`3B`/`8B`) matrix ([`bench/ml/results_a100_infer.json`](../bench/ml/results_a100_infer.json); Decode **35/1/0**, Prefill **18/6/0**, `W8A16` **15/0/0**, `W4A16` **15/0/0**, `BF16` **13/2/0**, strict IEEE `FP32` **10/5/0**, `7/7` parity PASS, `active_handles == 0`).
  - Single-node multi-GPU TP2/TP4 Llama-3 8B BF16 inference (`GAP-6`, [`bench/ml/results_a100_multigpu.json`](../bench/ml/results_a100_multigpu.json)) sweeps `10/10` cells on 4xA100-40GB PCIe (**1.07x-1.21x** TP2, **1.05x-3.70x** TP4) via direct P2P IPC (`W=2`) and Host-SHM DDIO (`W=4`) small-message AllReduce (`1.15x-3.19x` vs PyTorch `symm_mem`, while PyTorch holds a `<4%` edge on several large NCCL sizes, `11/18` cells), alongside `4/4` zero-copy DLPack host CPU offload wins (`1.07x-4.02x` vs matched/strongest PyTorch arms).
  - Regression coverage for `GAP-1..6` runs via `./tests/ml/run_ml_tests.aln m14` (`m14_gap1..6` + `m14_r62_wpack_release_test`). Single-GPU A100-80GB LLM training ([`bench/ml/results_a100_train.json`](../bench/ml/results_a100_train.json)) is certified at **8/8 parity-verified wins** (`24/24` reps PASS vs PyTorch `2.15.0+cu132` `max-autotune-no-cudagraphs` + CUDA Graph: `gpt-f32` `1.009x`, BF16 `1.089x-1.262x`); multi-node TP/PP over InfiniBand RDMA remains open work.
- **Training vs Quantized Serving scoping**:
  - Online RLVR/LoRA training runs with **FP32 base weights + trainable FP32 LoRA adapters** (avoiding unimplemented `QGEMM` backward VJP in `autograd.aln`).
  - Quantized serving (`q8_0`, `q8_vnni`, `q4_g32/g64/g128`) operates on frozen/post-trained base weights (with optional FP32 inference-only LoRA overlays `y = qgemm(x, W_q) + scale * ((x @ A^T) @ B^T)`).
- **Honest Formal Refinement Boundary**:
  - Lean 4 (`verify_paged_kv.aln`, `verify_infer.aln`) proves algebraic, bounds, CoW state-machine, conservation, and cursor invariants over the pure logical model (including checked machine-integer bounds).
  - The boundary between pure logical plans (`KvApplyPlan`) and physical C11 pool mutations (`KV_POOL_APPLY`, `PAGED_ATTN`) is verified operationally via fail-closed C11 pre-validation, runtime `pager-check-invariants(st)` checks, dense-attention numerical differential parity, and ASan/UBSan/TSan fuzzing -- NOT claimed to be a mechanized Coq/CompCert refinement proof of C11.

---

## 2. Architectural Overview

```
                    +---------------------------------------------------+
                    |  examples/ml/serve_llm.aln  (--acr, acr_http)     |
                    |  OpenAI-subset HTTP/1.1 + SSE:                    |
                    |  /v1/chat/completions, /v1/completions,           |
                    |  /v1/models, /v1/adapters (gated), /health        |
                    +-------------------------+-------------------------+
                                              |
                             Coordinator Actor (Submit/Cancel/Publish)
                                              v
+-------------------------------+   +-----------------------------------+
| examples/ml/rlvr_loop_demo.aln|   | lib/ml/infer_openai.aln       |
|  - Prefill Once + pager-fork  |   |  (--caps none, 0 !dyn)            |
|  - Bounded --caps none Verify |   |  Request validation, SSE delta,   |
|  - GRPO + k3 KL (base pi_ref) |   |  stop-string buffer, usage stats  |
|  - Zero-Ser LoRA Publish      |   +-----------------+-----------------+
+---------------+---------------+                     |
                |  IMMUTABLE PINNED WeightSnapshot    v
                +-----------------> +-----------------------------------+
                                    | lib/ml/infer_engine.aln       |
                                    |  - Revision-Grouped Scheduler     |
                                    |  - Ragged Prefill + Decode Step   |
                                    |  - Unified ModelAdapter (Llama/   |
                                    |    GPT-2, HF normalize + quant)   |
                                    |  - WeightSnapshot / AdapterSnap   |
                                    +----+-----------+------------+-----+
                                         |           |            |
            +----------------------------+           |            +------------------------+
            v                                        v                                     v
+------------------------+           +-------------------------------+       +-----------------------------+
| lib/ml/kv_pager.aln|           | lib/ml/sampling.aln       |       | lib/ml/spec_decode.aln  |
|  (--caps none, 0 !dyn) |           |  (--caps none, 0 !dyn)        |       |  Decoupled Callback Draft+  |
|  - 2-Phase Reserve/    |           |  - Canonical 9-Stage Pipeline |       |  Target Rejection Sampling  |
|    Commit Block Table  |           |  - Philox Deterministic RNG   |       |  - Pending-Token Invariant  |
|  - Leaf-Only LRU Radix |           |  - Bounded-Depth Cached JSON  |       |  - Draft Bonus Sync + Roll- |
|  - pager-fork-seq CoW  |           |    PDA + Budget-Aware Close   |       |    back (KV + Grammar)      |
+-----------+------------+           +-------------------------------+       +-----------------------------+
            | 35 Lean 4 0-sorry theorems:
            |   lib/ml/verify_paged_kv.aln (18)
            |   lib/ml/verify_infer.aln    (17)
            v
+----------------------------------------------------------------------------------------------------------+
| lib/ml/quant.aln  +  lib/ml/triton.aln (deftile Q4/Q8/Paged PTX) + ext/ml/rt_ops.h / alien_ml_rt |
|  - EPOCH_KEEP (root-epoch handle pinning)                                                                |
|  - QUANT_PACK_W/S (shared deterministic RNE helper, non-finite fail-closed, q8_0 & q4_g32/64/128)        |
|  - QGEMM (q8_0 exact, q8_vnni u8*i8 vpdpbusd + -128*w_sum + 16k chunking, q4_g AVX-512F/AVX2/scalar)     |
|  - KV_POOL_ALLOC + atomic KV_POOL_APPLY + ragged PAGED_ATTN (q_lens, GQA, FlashAttn-2 online softmax)    |
+----------------------------------------------------------------------------------------------------------+
```

---

## 3. Core Subsystem Designs

### 3.1 Runtime Wire Protocol Extensions & Memory Safety (`ext/ml/alien_ml_rt.c`, `ext/ml/rt_ops.h`, `lib/ml/runtime.aln`)

All new runtime operations preserve `alien_ml_rt.c`'s existing invariants: zero warnings under `-Wall -Wextra -Werror`, checked `size_t`/`u64` multiplication against `RT_MAX_SLOT_BYTES` (16 GiB), `DT_U8` (already present in `rt_common.h`), `RtPool` read-only shared inputs + disjoint output partitions (0 TSan races), and strict error categories (`ERR <id> <CODE> <detail>` with codes `BAD_ARGS`, `BAD_HANDLE`, `BAD_DTYPE`, `BAD_SHAPE`, `OVERFLOW`, `NON_FINITE`, `ALIAS_ERR`, `OOM`, `UNSUPPORTED_BACKEND`, `EPOCH_ERR`, `BATCH_FORBIDDEN`).

#### 3.1.1 Root-Epoch Handle Pinning: `EPOCH_KEEP`
- **Wire**: `EPOCH_KEEP <h>` (top-level session verb, rejected inside `BATCH_RUN`/`BATCH_INLINE`).
- **Semantics**: Promotes valid live slot `h` to `slot->epoch = 0` (root/persistent epoch). `EPOCH_POP` only frees slots with `slot->epoch == popped_epoch` (never epoch 0); promoted slots are freed exclusively by explicit `FREE` or `SHUTDOWN`.
- **Response**: `OK`.
- **Why**: Training code runs inside `with-ml-epoch` (`EPOCH_PUSH`/`EPOCH_POP`). Before publishing trained weights or registering KV pools/LoRA adapters into `InferEngine`, the caller runs `EPOCH_KEEP` on every persistent handle so `EPOCH_POP` can NEVER destroy a live weight, adapter, or KV pool.

#### 3.1.2 Quantization Packing: `QUANT_PACK_W` & `QUANT_PACK_S`
Both are pure single-output compute verbs (compatible with `BATCH_RUN` / `BATCH_INLINE` and atomic rollback), operating on a contiguous little-endian IEEE `f32` source tensor `src_ref` of shape `[N, K]` (row-major output-channel first, `N >= 1`, `K >= 1`).

- **Shared Deterministic C11 Helper (`rt_quant_compute_scale_f32`)**:
  - Both `QUANT_PACK_W` and `QUANT_PACK_S` invoke the exact same static inline scale helper so 1-ULP scale drift between weight packing and scale extraction is impossible.
  - **Non-finite fail-closed**: Every element in `src_ref` is checked with `isfinite(x)`; any `NaN` or `+/-Inf` immediately fails with `ERR NON_FINITE` (preventing UB in float-to-int casts under UBSan). `-0.0f` is canonicalized to `+0.0f`.
  - **Minimum positive scale**: If `amax` is nonzero but division by `qmax` rounds to zero, use the smallest positive f32 subnormal as the scale. Only all-zero blocks use the `1.0f` sentinel.
  - **Portable Round-to-Nearest-Even (RNE)**: Implemented via explicit IEEE-754 integer-bit RNE helper `rt_rne_i32(float x)` (independent of ambient `fesetround()` and `roundf` half-away-from-zero), guaranteeing bit-exact agreement with AVX-512 `_mm512_cvtps_epi32` and PTX `cvt.rni.s32.f32`.
- **Schemes & Canonical `group_size`**:
  1. **`q8_0`** (per-channel symmetric INT8, canonical wire `group_size = 0`):
     - For row `n in [0, N)`: `amax = max_k |W[n, k]|`; `scale[n] = (amax == 0.0f) ? 1.0f : (amax / 127.0f)`.
     - `q = clamp(rt_rne_i32(W[n, k] / scale[n]), -127, 127)` stored as two's-complement `uint8_t` (reinterpreted as `int8_t`). Using symmetric `[-127, 127]` gives zero-point `0` and symmetric saturation around zero.
     - `QUANT_PACK_W q8_0 <src_ref> <n> <k> 0` -> `DT_U8` slot of `N * K` bytes.
     - `QUANT_PACK_S q8_0 <src_ref> <n> <k> 0` -> `DT_F32` slot of `N` elements.
  2. **`q4_g32` | `q4_g64` | `q4_g128`** (groupwise symmetric INT4, group size `G in {32, 64, 128}` encoded in the scheme name AND validated against `K % G == 0`):
     - For row `n in [0, N)` and group `g in [0, K/G)`: `amax = max_{j in [0, G)} |W[n, g*G + j]|`; `scale[n, g] = (amax == 0.0f) ? 1.0f : (amax / 7.0f)`.
     - `q = clamp(rt_rne_i32(W[n, g*G + j] / scale[n, g]), -7, 7)`, stored as biased unsigned 4-bit nibble `nib = (uint8_t)(q + 8)` in `[1, 15]` (dequant: `(float)((int)nib - 8) * scale`).
     - Host-endianness-independent byte packing into `uint8_t`: for pair `(2i, 2i+1)`, **even K-index goes in low nibble `[3:0]`**, **odd K-index goes in high nibble `[7:4]`**: `byte = (lo & 0x0Fu) | ((hi & 0x0Fu) << 4)`. Note: nibble value `0` (signed `-8`) is valid in decode (`-8 * scale`) so hostile/corrupt packed buffers never cause UB, though `QUANT_PACK_W` only emits `[1, 15]`.
     - `QUANT_PACK_W <q4_g32|q4_g64|q4_g128> <src_ref> <n> <k> <G>` -> `DT_U8` slot of `N * (K / 2)` bytes.
     - `QUANT_PACK_S <q4_g32|q4_g64|q4_g128> <src_ref> <n> <k> <G>` -> `DT_F32` slot of `N * (K / G)` elements.
- **Note on Double Scan**: `QUANT_PACK_W` and `QUANT_PACK_S` each scan `src_ref` once during offline/post-train weight packing (one-time cost, amortized over thousands of decode tokens). In `lib/ml/quant.aln`, `QuantWeight(scheme, n, k, group_size, w_handle, s_handle, source_rev)` binds the pair immutably so mismatched weight/scale handles cannot be passed to `QGEMM`.

#### 3.1.3 Quantized Matrix Multiply / GEMV: `QGEMM`
- **Wire**: `QGEMM <mode:q8_0|q8_vnni|q4_g32|q4_g64|q4_g128> <a_ref> <qw_ref> <s_ref> <m> <n> <k>` (pure compute verb, `BATCH_RUN`-compatible).
- **Layouts & Validation**:
  - `a_ref`: contiguous `DT_F32`, exact element count `M * K` (`M >= 1, N >= 1, K >= 1`, checked overflow).
  - `qw_ref`: contiguous `DT_U8`, exact count `N * K` (`q8_*`) or `N * (K / 2)` (`q4_g*`, requiring `K % G == 0`).
  - `s_ref`: contiguous `DT_F32`, exact count `N` (`q8_*`) or `N * (K / G)` (`q4_g*`).
  - Output: newly allocated contiguous `DT_F32` slot of shape `[M, N]` computing `C[m, n] = sum_{k=0}^{K-1} A[m, k] * dequant(QW, S)[n, k]`.
- **Three Exact Execution Modes & SIMD Tiers (all respecting `-ffp-contract=off -fno-fast-math`)**:
  1. **`q8_0` (Exact `W8A32` Dequant-GEMM/GEMV)**:
     - Upcasts `int8_t` weights to `f32`, multiplies by `A[m, k]`, accumulates in `f32` per row `n`, then multiplies by `scale[n]` once per output element. Retries non-finite results with a wide dot and scale product so intermediate overflow does not hide a finite result.
     - SIMD tiers: AVX-512F (16-wide signed weight conversion, 4x4 prefill and 1x4 decode tiles), AVX2 (8-wide), and portable scalar C11.
  2. **`q8_vnni` (`W8A8` AVX-512 VNNI `vpdpbusd` over identical `q8_0` packed weights!)**:
     - **Correct `u8 * i8` Hardware Math**: On x86 AVX-512 VNNI, `_mm512_dpbusd_epi32(acc, a_u8, w_i8)` computes unsigned `u8` times signed `i8`.
     - For each activation row `m in [0, M)`:
       - Validate all `A[m, k]` finite (fail closed `ERR NON_FINITE` otherwise).
       - Compute `a_amax = max_k |A[m, k]|`; if `a_amax == 0.0f`, row `m` output is identically `0.0f`.
       - Else `a_scale = a_amax / 127.0f`; quantize `a_i8[k] = clamp(rt_rne_i32(A[m, k] / a_scale), -127, 127)` and bias into unsigned `uint8_t`: `a_u8[k] = (uint8_t)(a_i8[k] + 128)` (range `[1, 255]`).
     - For each output row `n`, process `K` in **overflow-safe chunks of at most `16,384` elements** (`16,384 * 255 * 127 = 530,595,840 < INT32_MAX = 2,147,483,647`, and even for hostile `-128` bytes `16,384 * 255 * 128 = 534,724,608 < INT32_MAX`, provably overflow-free for arbitrarily large `K`!):
       - Within each chunk, compute BOTH:
         - `raw_dot = sum_{k in chunk} (int32_t)a_u8[k] * (int32_t)w_i8[n, k]` via `_mm512_dpbusd_epi32(dot_acc, va_u8, vw_i8)` (with scalar tail for `K % 64 != 0`), AND
         - `w_sum = sum_{k in chunk} (int32_t)w_i8[n, k]` via `_mm512_dpbusd_epi32(wsum_acc, ones_u8, vw_i8)` (zero extra memory buffers!).
       - Subtract exact bias correction per chunk: `signed_dot = (int64_t)raw_dot - 128LL * (int64_t)w_sum`, accumulate into `int64_t total_dot += signed_dot`.
     - Final output: `C[m, n] = (float)((double)total_dot * (double)a_scale * (double)s_w[n])`.
     - When `__AVX512VNNI__` is unavailable (or forced via `ALIEN_ML_QGEMM_IMPL=scalar|avx2` test override), runs the exact same chunked `u8 * i8 - 128 * w_sum` integer reference loop so `q8_vnni` is bit-identical across scalar/AVX2/AVX-512 VNNI!
  3. **`q4_g32 | q4_g64 | q4_g128` (`W4A32` Groupwise Dequant-GEMM/GEMV)**:
     - Each group unpacks `G/2` bytes into `G` signed weights (`nib - 8`). AVX-512F uses `f32` accumulation in the 4x2 prefill and 1x4 decode tiles; the untiled AVX-512F, AVX2, and scalar paths also use `f32`.
     - A non-finite output is recomputed from the packed weights with `f64` dot products, group scaling, and summation before rounding to `f32`.
- **Forced Backend Testing**: Support env override `ALIEN_ML_QGEMM_IMPL=auto|avx512|avx2|scalar` in `rt_ops.h` so `m9_quant_paged_test.aln` explicitly tests ALL SIMD paths on the same host and verifies cross-tier equivalence!

#### 3.1.4 Typed KV Pool Allocation, Atomic Transaction & Ragged `PAGED_ATTN`
1. **`KV_POOL_ALLOC <dtype:f32> <num_blocks> <n_kv_heads> <block_size> <head_dim>`** (top-level verb, rejected inside `BATCH_RUN`):
   - Validates `num_blocks >= 1`, `n_kv_heads >= 1`, `block_size in {1, 2, 4, 8, 16, 32, 64}` (power of 2), `head_dim >= 1`, checked byte size `<= RT_MAX_SLOT_BYTES`.
   - Allocates zero-initialized contiguous `DT_F32` slot in **root epoch 0** (`is_kv_pool = true`, immune to `EPOCH_POP`), storing immutable `KvPoolMeta(num_blocks, n_kv_heads, block_size, head_dim)` directly on `RtSlot`!
   - Returns `OK <handle>`.

2. **`KV_POOL_APPLY <k_pool_h> <v_pool_h> <copy_ops_h> <num_copies> <k_new_h> <v_new_h> <slot_map_h> <num_tokens>`** (top-level atomic transaction verb, rejected inside `BATCH_RUN`):
   - **Canonical Layouts**:
     - `k_pool_h`, `v_pool_h`: distinct `KV_POOL_ALLOC` handles (`k_pool_h != v_pool_h`) with identical `KvPoolMeta(num_blocks, n_kv_heads, block_size, head_dim)` and CPU residence.
     - `copy_ops_h`: `h:0` if `num_copies == 0`; else contiguous `DT_I32` of `num_copies * 3` elements: `(src_blk, dst_blk, valid_tokens)`.
     - `k_new_h`, `v_new_h`: `h:0` if `num_tokens == 0`; else contiguous `DT_F32` of flat ragged shape `[num_tokens, n_kv_heads, head_dim]` (neither may alias `k_pool_h` or `v_pool_h`).
     - `slot_map_h`: `h:0` if `num_tokens == 0`; else contiguous `DT_I32` of `num_tokens * 2` elements: `(phys_blk, slot_off)`.
   - **Phase 1 (100% Read-Only Pre-Validation -- Zero Mutations Before Passing All Checks)**:
     - Verify `k_pool_h` and `v_pool_h` are distinct valid `is_kv_pool` slots with equal `KvPoolMeta` and not aliased by `k_new_h` / `v_new_h`.
     - Verify every copy op `c in [0, num_copies)`: `0 <= src_blk < num_blocks`, `0 <= dst_blk < num_blocks`, `src_blk != dst_blk`, `0 <= valid_tokens <= block_size`, **all `dst_blk` values are mutually distinct**, AND **`dst_set ∩ src_set == ∅`** (no `dst_blk` equals ANY `src_blk` across the entire batch, checked with two O(`num_copies` + `num_blocks`) bitsets, guaranteeing true order-independent parallel execution with zero overlap UB or TSan races!).
     - Verify every write `t in [0, num_tokens)`: `0 <= phys_blk < num_blocks`, `0 <= slot_off < block_size`, and **all flat slot keys `phys_blk * block_size + slot_off` are strictly unique** (checked via O(num_tokens) bitset -> zero TSan data race when parallelizing writes!).
     - On ANY validation failure: return `ERR <CODE> ...` with **0 bytes modified** in `k_pool` or `v_pool`!
   - **Phase 2 (Atomic Commit)**:
     - Execute all CoW block copies (`memcpy` for `[0 .. valid_tokens)` across all `n_kv_heads`, `memset` zero for `[valid_tokens .. block_size)` for determinism).
     - Execute all token scatter writes into `pool[phys_blk, h, slot_off, 0..head_dim)` across `RtPool`.
     - Return `OK`.

3. **`PAGED_ATTN <q_ref> <k_pool_ref> <v_pool_ref> <block_table_ref> <q_lens_ref> <seq_lens_ref> <batch> <n_heads> <n_kv_heads> <max_blocks_per_seq> <causal_0_or_1> <scale_f32>`** (pure compute verb, `BATCH_RUN`-compatible):
   - **Ordering Precondition**: `KV_POOL_APPLY` MUST have already written the current step's K/V tokens into `k_pool`/`v_pool`, and `seq_lens[b]` reflects the **post-write total KV length** for sequence `b`.
   - **Canonical Shapes, Dtypes & Validation**:
     - `k_pool_ref`, `v_pool_ref`: valid `is_kv_pool` slots with matching `KvPoolMeta(num_blocks, n_kv_heads_meta, block_size, head_dim)` and `n_kv_heads == n_kv_heads_meta`.
     - `batch >= 1`, `n_heads >= 1`, `n_kv_heads >= 1`, **`n_heads % n_kv_heads == 0`**, `max_blocks_per_seq >= 1`, `causal in {0, 1}`, finite `scale_f32 > 0.0f`.
     - `q_lens_ref`: contiguous `DT_I32[batch]`. Every `q_lens[b] >= 1`; `total_tokens = sum_b q_lens[b]`.
     - `seq_lens_ref`: contiguous `DT_I32[batch]`. Every `seq_lens[b] >= q_lens[b] >= 1` AND `seq_lens[b] <= max_blocks_per_seq * block_size`.
     - `q_ref`: contiguous `DT_F32` of flat ragged shape **`[total_tokens, n_heads, head_dim]`**.
     - `block_table_ref`: contiguous `DT_I32[batch, max_blocks_per_seq]`, unused tail entries padded with **`-1`**. Pre-validation inspects **ONLY `blk_idx in [0, ceil(seq_lens[b] / block_size))`** and enforces `0 <= block_table[b, blk_idx] < num_blocks` (never reading `-1` padding!).
     - Output: newly allocated contiguous `DT_F32` of shape **`[total_tokens, n_heads, head_dim]`**.
   - Scores at negative infinity have zero mass and do not read `V` in the fallback, even when the masked values are non-finite. A fully masked row produces zeros; a NaN score propagates NaN to that query head.
   - The `f32` block-online softmax is the fast path, with register-tiled AVX-512F kernels at `D=64` and `D=128` and fused four-query-head GQA kernels at both dimensions. Any non-finite block score, invalid normalizer, or non-finite output retries the affected head with `f64` scaling, normalization, and value accumulation. An overflowed `f32` dot is recomputed in `f64` before applying the scale.
   - **Indexing and Online Softmax Recurrence**:
     - Compute `q_offsets[b] = sum_{i < b} q_lens[i]`.
     - GQA head map: `kv_head = q_head / (n_heads / n_kv_heads)` (integer division).
     - `RtPool` partitions work by `(token_idx, q_head)` or `(token_idx, kv_head)` when it groups query heads. Workers read shared inputs and write disjoint outputs:
       - For sequence `b`, local query index `q_local in [0, q_lens[b])`, absolute query position `q_abs = seq_lens[b] - q_lens[b] + q_local`:
       - Key window: `k_limit = causal ? (q_abs + 1) : seq_lens[b]` (guaranteed `k_limit >= 1`).
       - FlashAttention-2 online softmax recurrence (`m = -inf`, `l = 0`, `acc[0..D-1] = 0`):
         - For `k_pos = 0 .. k_limit - 1`:
           - `phys = block_table[b, k_pos / block_size]`, `off = k_pos % block_size`.
           - `s = dot(q[tok, q_head], k_pool[phys, kv_head, off]) * scale_f32` (AVX-512F/AVX2 dot product).
           - Skip `s == -inf`; initialize the accumulator from the first remaining score and value.
           - For later scores, `m_new = max(m, s)`, `alpha = exp(m - m_new)`, and `p = exp(s - m_new)`. Equal scores use weight 1, including equal positive infinities.
           - `l = l * alpha + p`; `acc[d] = acc[d] * alpha + p * v_pool[phys, kv_head, off, d]`; `m = m_new`.
         - Final write: `out[tok, q_head, d] = acc[d] / l` for nonzero `l`, or zero for a fully masked row.

---

### 3.2 Formally Verified PagedKV, `pager-fork-seq`, Leaf-Only Radix Cache & Formal Proofs (`kv_pager.aln`, `verify_paged_kv.aln`, `verify_infer.aln`)

#### Logical State (`KvPagerState` in `lib/ml/kv_pager.aln`, `--caps none`, `0 !dyn`)
- `cfg`: `PagedKvConfig(num_blocks, block_size, max_blocks_per_seq)`
- `free_list`: `(list i64)` strictly distinct block IDs in `[0, num_blocks - 1]` with `seq_refs == 0 && radix_ref == 0`.
- `seq_refs`: `(map i64 i64)` physical block ID -> count of active/preempted sequence table entries referencing it (`>= 0`).
- `radix_ref`: `(map i64 bool)` physical block ID -> `t` iff owned by a live `RadixNode`.
  - **Clean Ownership Split**: Total owners of block `p` = `seq_refs[p] + (radix_ref[p] ? 1 : 0)`. Block `p` is writable exclusively when `seq_refs[p] == 1 && not radix_ref[p]`. Block `p` returns to `free_list` iff `seq_refs[p] == 0 && not radix_ref[p]`.
- `seq_tables`: `(map i64 SeqKvEntry)` where `SeqKvEntry` holds:
  - `ns`: `CacheNamespace(weight_version, adapter_id, adapter_version, quant_scheme)`
  - `blocks`: `(list i64)` of length `ceil(written_len / block_size)` (no empty pre-allocated tail blocks; new blocks are allocated lazily only when writing into a new block boundary!).
  - `written_len`: `i64` exact count of KV tokens written in physical pools (`0 <= written_len <= len(blocks) * block_size`).
  - `block_entry_ids`: `(list i64)` unambiguous `RadixEntry.entry_id` values for completed full blocks `[0 .. floor(written_len / block_size) - 1]` (`-1` if not registered).
  - `radix_eligible`: `bool` (`t` while the sequence's namespace is active; if set to `nil` by namespace invalidation, `pager-commit-writes` skips further Radix registration for this sequence so dangling `parent_id` links can never occur).
- `radix_nodes`: `(map str (list i64))` keyed by **120-bit structural path hash string** (`num/hash120` over `(ns, parent_entry_id, block_tokens)`), mapping to a **collision bucket list of `entry_id`s** where each `RadixEntry` in `radix_by_id` stores:
  - `entry_id: i64`, `parent_id: i64` (`-1` for root), `child_count: i64` (`>= 0`),
  - `ns: CacheNamespace`, `exact_tokens: (list i64)` (exact block tokens verified on EVERY lookup),
  - `phys_block: i64`, `last_tick: i64`.
- `radix_by_id`: `(map i64 RadixEntry)` for O(1) parent `child_count` updates, unambiguous ancestry matching, and leaf-only LRU eviction (`child_count == 0 && seq_refs[phys] == 0`).
- `tick`: `i64` monotonic LRU clock.

#### Core Pure Operations (All Returning `(pair sym any)` = `('ok . ...) | ('err . msg)`, Zero Partial Mutations on OOM!)
1. `pager-match-prefix(st, ns, prompt_ids) -> (pair KvPagerState (tuple (list i64) (list i64) i64))`:
   - Walks full `block_size`-aligned chunks starting at `cur_parent_id = -1`, up to **`max_match_blocks = (prompt_len <= 1) ? 0 : (prompt_len - 1) / block_size`**!
   - At each step, hashes `(ns, cur_parent_id, chunk_tokens)` into `radix_nodes` and scans the bucket for the unique `entry` satisfying ALL THREE exact predicates: **`entry.parent_id == cur_parent_id` AND `equal(entry.ns, ns)` AND `equal(entry.exact_tokens, chunk_tokens)`** (guaranteeing zero hash-collision aliasing even when two distinct parent paths share a 120-bit hash and have identical next block tokens!).
   - Updates `last_tick` on matched nodes and advances `cur_parent_id = entry.entry_id` (does NOT mutate `seq_refs` yet; `pager-alloc-seq` atomically increments `seq_refs` only after verifying sufficient free/evictable blocks for the remaining uncached tokens!).
   - Guarantees **`matched_tokens == k * block_size <= prompt_len - 1`** (leaving `>= 1` prompt token uncached so logits for the last prompt token are always computed!).
2. `pager-alloc-seq(st, seq_id, ns, prompt_ids) -> (pair sym any)`:
   - Fails closed with `('err . "empty prompt")` if `len(prompt_ids) < 1` (aligning with `PAGED_ATTN`'s `q_lens[b] >= 1` precondition).
   - Checks prefix match, computes exact fresh blocks needed for the first write chunk (or returns `('err . "OOM")` **atomically with zero state change** if `len(free_list) + evictable_leaf_count < needed`).
   - Evicts **only leaf Radix nodes** (`child_count == 0 && seq_refs[phys] == 0`), decrementing `parent.child_count`, clearing `radix_ref[phys]`, and pushing `phys` to `free_list` (note: evicting a leaf may expose its parent as a new leaf in the next eviction step!).
   - Attaches matched blocks (incrementing `seq_refs`), registers `SeqKvEntry(ns, matched_blocks, written_len = matched_tokens, matched_entry_ids)`.
3. **`pager-fork-seq(st, src_seq_id, dst_seq_id) -> (pair sym any)`** (First-Class RLVR / Beam Prompt Sharing!):
   - Clones `src_seq_id`'s `SeqKvEntry` (including any partially-filled tail block!) into `dst_seq_id`, incrementing `seq_refs` on EVERY physical block in `src.blocks`.
   - Zero physical bytes copied at fork time! When either `src` or `dst` later appends into the shared partial tail (`seq_refs[tail] > 1` or `radix_ref[tail]`), `pager-prepare-writes` automatically triggers a CoW split (`valid_tokens = written_len % block_size`)!
4. **2-Phase Write Contract (`pager-prepare-writes` -> `KV_POOL_APPLY` -> `pager-commit-writes`)**:
   - `pager-prepare-writes(st, write_reqs)` where each req is `(seq_id, num_new_tokens)`:
     - For each token slot in `written_len .. written_len + num_new_tokens - 1`:
       - If writing into an existing partial tail whose `seq_refs[blk] > 1 || radix_ref[blk]`, allocates a fresh exclusive block `new_blk` (`seq_refs == 1, radix_ref == 0`), decrements `seq_refs[old_blk]`, emits `CopyBlockOp(old_blk, new_blk, valid_tokens = written_len % block_size)`, and binds `new_blk`.
       - If crossing a `block_size` boundary, allocates a fresh exclusive block (`seq_refs == 1, radix_ref == 0`).
     - Returns `('ok . (pair st_prepared KvApplyPlan(copy_ops, write_slots)))`, OR `('err . "OOM")` with `st` untouched!
   - Runtime executes atomic `KV_POOL_APPLY(k_pool, v_pool, plan)`.
   - ONLY on `'ok` does the engine call `pager-commit-writes(st_prepared, committed_tokens_per_seq)`:
     - Advances `written_len`. If `seq.radix_eligible` is `t` (and any non-root parent entry still exists in `radix_by_id`), registers newly completed full blocks into `radix_nodes` (deduplicating against an existing identical entry under the same `(parent_id, ns, exact_tokens)`: if a matching node already exists, switches `seq.blocks[b]` to `existing.phys_block`, increments `seq_refs[existing.phys_block]`, decrements `seq_refs[dup_phys]`, and returns `dup_phys` to `free_list` since `seq_refs == 0 && not radix_ref`!). If `radix_eligible` is `nil` or parent is absent, records `-1` in `block_entry_ids` without touching `radix_nodes`.
5. `pager-truncate-seq(st, seq_id, new_len) -> (pair sym any)`:
   - For `0 <= new_len <= seq.written_len`: computes `keep_blocks = ceil(new_len / block_size)`, decrements `seq_refs` on dropped tail blocks `[keep_blocks .. len(blocks) - 1]` (returning blocks with `seq_refs == 0 && not radix_ref` to `free_list`), truncates `block_entry_ids` to `floor(new_len / block_size)`. Note: if `new_len` lands mid-block on a block with `radix_ref == t` or `seq_refs > 1`, the next `pager-prepare-writes` automatically performs CoW with `valid_tokens = new_len % block_size`!
6. `pager-free-seq(st, seq_id)` & `pager-invalidate-namespace(st, ns_pred)`:
   - `pager-free-seq` decrements `seq_refs` on all sequence blocks; non-radix blocks with `seq_refs == 0` return immediately to `free_list`, radix blocks remain warm evictable leaves.
   - `pager-invalidate-namespace` removes matching Radix nodes bottom-up (clearing `radix_ref`), immediately returning unreferenced (`seq_refs == 0`) blocks to `free_list` while keeping blocks still held by active sequences (`seq_refs > 0`) alive until those sequences finish; AND defensively marks any still-active matching sequence with `radix_eligible = nil` and `block_entry_ids = [-1, ...]` so no dangling `parent_id` can ever exist even if invoked before drain!
7. **Runtime Invariant Checker (`pager-check-invariants(st)`)**:
   - Verifies on concrete `KvPagerState`: (a) `free_list` has no duplicates and all IDs in `[0, num_blocks)`, (b) no free block has `seq_refs > 0` or `radix_ref == t`, (c) exact `seq_refs[p]` equals total occurrences across `seq_tables` (with no aliased physical blocks within one sequence), (d) exact `radix_ref[p]` matches `radix_by_id` with every `entry_id` in `(0, next_entry_id)`, (e) exact `child_count` matches live children in `radix_by_id` with acyclic `parent_id < entry_id` and valid LRU ticks, (f) `len(free_list) + unique_owned_blocks == num_blocks`, and (g) `len(seq.blocks) == ceil((seq.written_len + pending) / block_size)`, token history length `== written_len`, and every non-sentinel `block_entry_id` extends its predecessor (`parent_id` chain, no entry after `-1`), shares the sequence namespace, and caches exactly that block's committed tokens. Asserted after EVERY operation in `m9_formal_infer_test.aln`!

#### Concrete Mechanized Lean 4 `0 sorry` Theorem Inventory (35 New Theorems Total!)
Both modules are standalone (`--caps none`, `0 !dyn`), verified by `./build/alien --verify-native` AND `./build/alien --verify` (repo Lean 4 toolchain, `0 sorry`):

**Module 1: `lib/ml/verify_paged_kv.aln` (18 theorems)**
1. `kv-slot-block-idx-in-bounds`: `0 <= pos < nblk * bsz => pos / bsz < nblk`.
2. `kv-slot-offset-in-bounds`: `0 <= pos`, `bsz > 0 => 0 <= pos % bsz < bsz`.
3. `kv-slot-reconstruct`: `0 <= pos`, `bsz > 0 => (pos / bsz) * bsz + (pos % bsz) == pos`.
4. `kv-phys-offset-in-bounds`: `0 <= p < B, 0 <= h < H, 0 <= s < S, 0 <= d < D => (((p*H + h)*S + s)*D + d) < B*H*S*D`.
5. `kv-phys-byte-offset-checked`: valid 4-byte `f32` byte offset `off * 4 + 4 <= B*H*S*D * 4`.
6. `kv-gqa-head-in-bounds`: `0 <= qh < nh, nkv > 0, nh > 0, nh % nkv == 0 => 0 <= qh / (nh / nkv) < nkv`.
7. `kv-ceil-blocks-nonneg`: `len >= 0, bsz > 0 => ceil_div(len, bsz) >= 0`.
8. `kv-ceil-blocks-covers`: `len >= 0, bsz > 0 => ceil_div(len, bsz) * bsz >= len`.
9. `kv-ceil-blocks-tight`: `len > 0, bsz > 0 => (ceil_div(len, bsz) - 1) * bsz < len`.
10. `kv-prefix-match-leaves-one`: `prompt_len >= 1, bsz > 0, k <= (prompt_len - 1) / bsz => k * bsz <= prompt_len - 1`.
11. `kv-causal-window-nonempty`: `seq_len >= q_len, q_len >= 1, 0 <= q_off < q_len => seq_len - q_len + q_off + 1 >= 1`.
12. `kv-causal-window-in-bounds`: `seq_len >= q_len, 0 <= q_off < q_len => seq_len - q_len + q_off + 1 <= seq_len`.
13. `kv-cow-exclusivity`: `seq_refs >= 1 && (seq_refs > 1 || radix_ref) => after cow_split(old_seq_refs), new_seq_refs == 1 && old_seq_refs_next == old_seq_refs - 1 >= 0`.
14. `kv-alloc-conserves-blocks`: `free > 0, free + owned == total => (free - 1) + (owned + 1) == total`.
15. `kv-free-conserves-blocks`: `owned > 0, free + owned == total => (free + 1) + (owned - 1) == total`.
16. `kv-evict-leaf-conserves-blocks`: evicting a leaf (`child_count == 0, seq_refs == 0, radix_ref == 1`) preserves `free + owned == total` and decrements `parent_children` safely (`>= 0`).
17. `kv-truncate-blocks-monotone`: `0 <= new_len <= old_len, bsz > 0 => ceil_div(new_len, bsz) <= ceil_div(old_len, bsz)` and freed delta `>= 0`.
18. `kv-fork-refcount-pos`: `src_refs >= 1 => after fork, src_refs + 1 >= 2` (forcing CoW on next partial-tail write!).

**Module 2: `lib/ml/verify_infer.aln` (17 theorems: 16 contracts + 1 law)**
1. `q8-packed-index-in-bounds`: `0 <= n < N, 0 <= k < K => n * K + k < N * K`.
2. `q4-packed-byte-in-bounds`: `0 <= n < N, 0 <= k < K, K % 2 == 0 => n * (K / 2) + (k / 2) < N * (K / 2)`.
3. `q4-group-index-in-bounds`: `0 <= n < N, 0 <= k < K, G > 0, K % G == 0 => n * (K / G) + (k / G) < N * (K / G)`.
4. `q4-nibble-range-valid`: `-7 <= q <= 7 => 1 <= q + 8 <= 15`.
5. `q4-nibble-roundtrip`: `0 <= lo <= 15, 0 <= hi <= 15 => pack_lo(pack(lo, hi)) == lo && pack_hi(pack(lo, hi)) == hi`.
6. `q8-clamp-symmetric`: `clamp(x, -127, 127)` satisfies `-127 <= res <= 127`.
7. `q8-vnni-chunk-no-i32-overflow`: `chunk_k <= 16384 => chunk_k * 255 * 128 <= 2147483647`.
8. `q8-vnni-bias-identity`: `(a + 128) * w - 128 * w == a * w` (exact algebraic identity of VNNI bias subtraction!).
9. `spec-accepted-bounds`: `0 <= accepted <= K => 1 <= emitted(accepted, K) <= K + 1`.
10. `spec-kv-len-after-reject`: `N >= 0, 0 <= reject_idx < K => N + reject_idx + 1 <= N + K`.
11. `spec-kv-len-after-all-accept`: `N >= 0, K >= 1 => N + K + 1 == (N + K) + 1` (target vs draft+1 sync length!).
12. `spec-rollback-nonneg`: `0 <= reject_idx < K => (N + K + 1) - (N + reject_idx + 1) == K - reject_idx >= 1`.
13. `grammar-nonempty-mask-progress`: `0 <= witness < rem <= len(mask), grammar-mask-bit(mask, witness) == 1 => grammar-mask-bit(mask, selected_idx) == 1 && witness <= selected_idx < rem` (immediate non-deadlock progress to a grammar-allowed token).
14. `grammar-depth-bound-preserved`: `0 <= depth < max_depth => push_depth <= max_depth` and `depth > 0 => pop_depth >= 0`.
15. `sampling-topk-effective-pos`: `vocab >= 1, top_k >= 0 => effective_k(vocab, top_k) >= 1 && effective_k <= vocab`.
16. `sampling-topp-keeps-top1`: `vocab >= 1 => surviving_count >= 1` (top-p/min-p always retain at least the highest-probability valid token!).
17. `q8-vnni-bias-chunk-step`: `raw_dot - 128 * w_sum == signed_dot => next_raw - 128 * next_w_sum == signed_dot + term` (one VNNI chunk accumulator step preserves the bias-correction identity).

---

### 3.3 Pure Sampling & Bounded-Depth Cached JSON PDA (`sampling.aln`)

All logic lives in **`lib/ml/sampling.aln`** (`--caps none`, `0 !dyn`).

#### Canonical 9-Stage Sampling Pipeline (Deterministic Tie-Breaking by Lowest `token_id`)
1. **Input validation**: Reject `vocab_size < 1`, non-finite (`NaN`/`+/-Inf`) sampling hyperparameters, `temperature < 0.0`, `top_k < 0`, `top_p <= 0.0 || top_p > 1.0`, `min_p < 0.0 || min_p > 1.0`, `repetition_penalty < 1.0`, or any `NaN` or `+Inf` in logits (`ERR NON_FINITE`; `-Inf` is allowed as an explicit mask sentinel).
2. **Repetition / Frequency / Presence Penalties**: Applied to raw logits using `seen_counts: (map i64 i64)`:
   - For seen token `t` with count `c > 0`: if `rep_penalty > 1.0`, `logit = (logit > 0) ? (logit / rep_penalty) : (logit * rep_penalty)`; then `logit = logit - freq_penalty * c - pres_penalty`.
3. **Grammar Mask (Applied BEFORE Top-k / Top-p / Min-p!)**:
   - Sets `logits[v] = -inf` for every `v` where `valid_mask[v] == nil`.
   - Fails closed with `('err . "grammar mask empty")` if all logits are `-inf` (unreachable for valid PDA states by invariant).
4. **Greedy Path (`temperature == 0.0`)**: Return lowest `token_id` maximizing finite `logits[v]` (plus probability vector with `1.0` at argmax for speculative decoding).
5. **Temperature Scaling**: `logits[v] = logits[v] / temperature` for finite entries.
6. **Top-k Filtering (`top_k > 0`)**: Sort finite `(logit, -token_id)` descending (deterministic lowest-ID tie-break!), keep top `min(top_k, finite_count)` tokens (`>= 1`).
7. **Numerically Stable Softmax**: `m = max_v logits[v]`; `w[v] = exp(logits[v] - m)`; `p[v] = w[v] / sum(w)`.
8. **Min-p (`min_p > 0.0`) & Top-p (`top_p < 1.0`)**:
   - `min_p`: retain token `0` (highest prob) plus any token with `p[i] >= min_p * p[0]`.
   - `top_p`: accumulate `cum_p` in descending probability order; always retain token `0`, stop once `cum_p >= top_p` (keeping the crossing token).
9. **Renormalize & Philox Sample**: Renormalize surviving probabilities to sum to `1.0`, draw `u ~ Uniform[0, 1)` from `philox.aln` using domain-separated counter `(seed, stream_id, step)`, and select first token with `cum_p > u` (fallback to last surviving token).
- **Determinism Scope**: Bit-exact deterministic on a given compiler build/host (`-O1`, `-O2`, `GC64K` on x86-64 with `-ffp-contract=off` and pure `math_pure` / standard `exp`).

#### Bounded-Depth Cached JSON PDA (`GrammarSpec`)
Two pure grammar modes:
1. **`GrammarAllowSet(allowed_token_ids)`**: Permits exactly the specified non-empty set of token IDs (e.g., enum / classification / multiple-choice).
2. **`GrammarJsonObject(max_depth=4, max_fields=8, max_str_len=24, max_num_len=12)`**:
   - **Exact Scope**: Strict RFC 8259 / `sjson` JSON objects `{ "key": val, ... }` supporting nested objects & arrays up to `max_depth`, strings (ASCII printable `0x20..0x7E` + valid `\"`, `\\`, `\n`, `\t`), valid JSON numbers (no leading zeros like `01`, no bare `-`, no trailing `.`), booleans (`true`/`false`), and `null`.
   - **Byte-by-Byte Multi-Character BPE Transition**: For any PDA state `s` and vocabulary token `tid` (whose decoded byte string is `bytes`), `pda-step-bytes(s, bytes)` simulates EVERY byte sequentially; `tid` is valid iff all bytes transition legally without exceeding `max_depth`/`max_fields`/`max_str_len`/`max_num_len`. `eos_token_id` is valid **exclusively** in the `ACCEPT` state!
   - **Lazy Per-State Mask Cache & Token-Level Reverse-BFS Viability (`min_tokens_to_accept`)**:
     - At `grammar-json-init(vocab, eos_id, max_depth, max_fields, max_str_len, max_num_len)`, precompute the reachable PDA transition graph over the **actual vocabulary tokens** (simulating `pda-step-bytes(s, vocab[t])` for every token `t`, including multi-byte BPE tokens, plus `eos_id` transitioning `ACCEPT -> DONE`), and run **reverse BFS from `DONE`** to compute exact shortest-path token distance **`min_tokens_to_accept(s)`** for every reachable state `s`!
     - If the start state `s_0` has no finite accepting path (`min_tokens_to_accept(s_0) == +inf`), `grammar-json-init` fails closed immediately with `('err . "grammar unreachable for supplied vocab")`!
     - On EVERY decode step with budget `remaining_tokens >= 1`, the mask allows token `t` **iff**:
       `pda-step-bytes(s, vocab[t]) = s'` **AND** `min_tokens_to_accept(s') <= remaining_tokens - 1` (for `t != eos_id`, or `s == ACCEPT` for `t == eos_id`)!
     - Because `min_tokens_to_accept` is exact over actual vocabulary token transitions (covering `-`, `1e+`, partial `tru`/`nul`, `\`, multi-byte closing tokens like `"}}`, etc.), every legal transition is guaranteed by induction to stay strictly within remaining budget and reach `ACCEPT -> EOS` within `max_tokens` (providing BOTH immediate non-deadlock AND 100% completion to valid `sjson` JSON whenever `max_tokens >= min_tokens_to_accept(s_0)`!).
     - Transition lists per state are cached lazily (or computed once in `grammar-json-init`), making per-step budget-filtered mask generation O(|valid_transitions(s)|)!

---

### 3.4 Lossless Speculative Decoding (`spec_decode.aln`)

Decoupled from `infer_engine.aln` via a pure step-callback interface `ModelStepper` so M9-C can be implemented and verified independently in Wave 1 and plugged straight into `infer_engine.aln` in Wave 2!

- **Precondition**: `draft.vocab_size == target.vocab_size` (and identical tokenizer/special-token IDs), enforced on init (fail closed on mismatch).
- **Shared Sampling Config**: Draft and target use the **exact same `SamplingConfig`**, computing full post-pipeline probability vectors `q_i` and `p_i` under the **exact same incremental** `(seen_counts, grammar_state)`!
- **Canonical Pending-Token KV Invariant** (zero off-by-one ambiguity!):
  - At the start of round `r`:
    - BOTH draft and target KV caches contain exact prefix `[t_0 .. t_{N-1}]` (`draft_kv_len == target_kv_len == N`).
    - `cur_tok = t_N` is the single **pending token** not yet written to either KV cache (initially after prefilling `prompt[0 .. L-2]`, `cur_tok = prompt[L-1]`; for `L == 1`, `N = 0, cur_tok = prompt[0]`).
  - **Step 1 -- Draft Proposal (`j = 0 .. K-1`)**:
    - Initialize tentative `(t_seen, t_gram) = (seen_counts, grammar_state)` and `x_0 = cur_tok`.
    - For `j = 0 .. K-1`:
      - Run 1-token draft forward on `x_j` at pos `N + j` (writes draft KV pos `N + j`, so after loop `draft_kv_len == N + K`).
      - Apply canonical sampling pipeline with `(t_seen, t_gram)` to obtain full distribution `q_{j+1}` and sample `x_{j+1}` using domain-separated Philox key `(seed, r, 1, j)`.
      - Advance `(t_seen, t_gram)` with `x_{j+1}`. (Stop drafting early if `x_{j+1}` hits `EOS` or `grammar ACCEPT` or `remaining_budget`!).
  - **Step 2 -- Target Batched Verification (1 forward pass of length `d + 1`, where `d <= K` is actual drafted count)**:
    - Run 1 batched target forward on `[x_0, x_1, ..., x_d]` at positions `[N .. N + d]` (writes target KV pos `N .. N + d`, so `target_kv_len == N + d + 1`), returning raw logits `[L_1 .. L_{d+1}]`.
  - **Step 3 -- Exact Rejection Sampling (`i = 1 .. d`)**:
    - Replay from committed `(seen_counts, grammar_state)`:
      - Apply canonical sampling pipeline to `L_i` under current `(seen_counts, grammar_state)` -> full target distribution `p_i`.
      - Draw `u_i ~ Philox(seed, r, 2, i)`.
      - Accept `x_i` iff `(temp == 0.0) ? (x_i == argmax(p_i)) : (u_i <= min(1.0, p_i[x_i] / max(q_i[x_i], 1e-30)))`.
      - If **ACCEPTED**: commit `x_i` to `(emitted, seen_counts, grammar_state)`. If `x_i` terminates (`EOS`, stop string, `grammar ACCEPT`, or `max_tokens`): truncate BOTH draft and target KV to `N + i` and STOP!
      - If **REJECTED**:
        - Compute residual `res[v] = max(0.0, p_i[v] - q_i[v])`; `Z = sum(res)`.
        - If `Z > 1e-12 && isfinite(Z)`: sample `x'_i ~ res / Z` via `Philox(seed, r, 3, i)`.
        - Else (FP-rounding degenerate residual when `p_i == q_i` in float): sample `x'_i ~ p_i` directly via `Philox(seed, r, 3, i)` (documented finite-precision fallback).
        - Commit `x'_i` to `(emitted, seen_counts, grammar_state)`.
        - Truncate BOTH draft and target KV to `N + i` (retaining `x_0 .. x_{i-1}` in both!) and set `cur_tok = x'_i` (pending for BOTH models -> **exact invariant restored at `N' = N + i`!**). Break out of round.
  - **Step 4 -- All-`d` Accepted Bonus Token + Draft KV Re-Sync**:
    - Apply canonical sampling pipeline to `L_{d+1}` under updated `(seen_counts, grammar_state)` -> `p_{d+1}`.
    - Sample bonus `x_{d+1} ~ p_{d+1}` via `Philox(seed, r, 4, 0)`. Commit `x_{d+1}`.
    - Unless terminated: run **1 single-token draft sync forward on `x_d` at pos `N + d`** (so `draft_kv_len == target_kv_len == N + d + 1`!) and set `cur_tok = x_{d+1}` (pending for BOTH models -> **exact invariant restored at `N' = N + d + 1`!**).

---

### 3.5 Continuous Batching Engine, Live Snapshot Lifetime, HF Normalization & ACR HTTP/SSE Server (`infer_engine.aln`, `infer_openai.aln`, `examples/ml/serve_llm.aln`)

#### 3.5.1 Immutable Generation-Stamped Snapshots (`WeightSnapshot` & `AdapterSnapshot`)
- **Zero UAF / Zero ABA / Zero Mid-Stream Weight Tearing**:
  - `WeightSnapshot(weight_version, arch, cfg, quant_mode, base_params, quant_params, active_reqs, retired, owns_handles)`.
  - `AdapterSnapshot(adapter_id, adapter_version, lora_cfg, adapter_params, active_reqs, retired, owns_handles)`.
  - All handles inside a snapshot are promoted to root epoch 0 via `EPOCH_KEEP` at snapshot creation.
  - Every request pins `(weight_version, adapter_id, adapter_version)` at admission (`active_reqs += 1`) and holds that exact pin across prefill, decode, preemption, and recompute until completion, error, or cancel (`active_reqs -= 1`).
  - `infer-publish-weights!` / `infer-publish-lora!`:
    - Validates shapes, dtypes, and non-aliasing (explicitly allowing legal tied `embed_tokens`/`lm_head` aliases!).
    - Adapter tensors use the canonical `ml.lora` layout (`<weight_key>.lora_A` `[out, r]`, `<weight_key>.lora_B` `[r, in]`, `W_eff = W + (alpha / r) * (A @ B)`) or the PEFT layout (`<module>.lora_A` `[r, in]`, `<module>.lora_B` `[out, r]`, where `weight_key = <module>.weight`). Every tensor must pair with its partner for a real per-layer projection that matches the adapter's target suffixes, and one projection may not mix the two layouts.
    - Creates immutable `version + 1` and marks the old snapshot `retired = true`. Because `CacheNamespace` already includes `(weight_version, adapter_id, adapter_version, quant_mode)`, new requests automatically use `version + 1` and never match old-version Radix entries.
    - **Drain-Ordered Invalidation & Teardown**: `pager-invalidate-namespace` for the retired namespace AND freeing the retired snapshot's handles (deduplicating into a unique set before calling `FREE` so legal tied `embed_tokens`/`lm_head` aliases are never double-freed) execute **immediately if `active_reqs == 0`**, or are **deferred until the last active request pinned to the retired snapshot completes/cancels (`active_reqs` transitions `1 -> 0`)**! This preserves intact Radix ancestry for mid-stream pinned requests and guarantees zero dangling `parent_id`s (and adds retired caller-owned handles to `retired_handles` once drained).
- **Revision- & Adapter-Grouped Continuous Batching**:
  - Each `sched-step` selects a compatible revision group `(weight_version, quant_mode)` (FCFS by oldest waiting/running request so no revision starves).
  - Packs active decode sequences (`q_len = 1`) AND chunked prefill slices (`q_len = min(rem, prefill_chunk_size)`) together into ONE ragged `[total_tokens, ...]` batch with per-token `pos_ids[total_tokens]` and `q_lens[batch]`, running `KV_POOL_APPLY` -> `PAGED_ATTN` in a single unified pass!
  - **Multi-Tenant LoRA Packing**: Orders sequences in the batch by `(adapter_id, adapter_version)` so base projections run ONCE across all `total_tokens`, and each distinct active LoRA adapter runs on its contiguous slice `[start_a .. end_a]`!
- **Safe Preemption & Admission Control**:
  - Reject requests whose `prompt_len + 1 > max_blocks_per_seq * block_size` or exceeds total pool capacity with `400 Bad Request` at admission.
  - If `pager-prepare-writes` returns `OOM` (after leaf-only Radix eviction), preempt the newest non-pinned running sequence: free its KV blocks via `pager-free-seq`, return it to the front of `waiting_queue` keeping its **full `prompt_ids ++ generated_ids_so_far`, pinned `(weight_version, adapter_version)`, `seen_counts`, `grammar_state`, `philox_step`, and `emitted_count`** (so recompute restores exact KV without re-emitting already-streamed tokens!). The re-queued request keeps the cached-prefix count of its first admission, since a re-admission hit on blocks it computed itself is not prefix reuse.

#### 3.5.2 HuggingFace Weight Normalization (`infer-load-hf!`)
- Parses real HuggingFace `config.json` via `sjson` using explicit architecture-specific schema mappings into internal `InferModelConfig`:
  - **Llama / Qwen (`model_type` in `{"llama", "qwen2", "qwen3"}`)**:
    - `num_attention_heads` -> `n_heads`
    - `num_key_value_heads` (default `= num_attention_heads`) -> `n_kv_heads` (validated `n_heads % n_kv_heads == 0`)
    - `hidden_size` -> `d_model`; `head_dim` (if present, else derived `hidden_size / num_attention_heads` after validating `hidden_size % num_attention_heads == 0`)
    - `num_hidden_layers` -> `n_layers`, `intermediate_size` -> `d_ff`, `vocab_size` -> `vocab_size`, `max_position_embeddings` -> `max_seq_len`
    - `rms_norm_eps` (default `1e-5`), `rope_theta` (default `10000.0`), `bos_token_id` (default `1`), `tie_word_embeddings` (default `false`)
    - **`eos_token_id`**: accepts EITHER a scalar JSON integer (e.g. `2`) OR a JSON array of integers (e.g. `[128001, 128009]` for Llama-3) and normalizes internally to `eos_ids: (list i64)`!
  - **GPT-2 (`model_type == "gpt2"`)**:
    - `n_head` -> `n_heads` & `n_kv_heads`, `n_embd` -> `d_model`, `n_layer` -> `n_layers`, `n_positions` (fallback `n_ctx`, default `1024`) -> `max_seq_len`, `vocab_size` -> `vocab_size`, `layer_norm_epsilon` (default `1e-5`) -> `norm_eps`
    - Derived `head_dim = n_embd / n_head` (validating `n_embd % n_head == 0`), `d_ff = n_inner` (fallback `4 * n_embd`)
    - `bos_token_id` / `eos_token_id` (scalar or array -> `eos_ids`, default `[50256]`).
- Validates all derived dimensions and divisibility before loading a single tensor.
- Upcasts `bf16`/`f16` `.safetensors` weights cleanly to `f32` before optional quantization.
- **GPT-2 normalization**: Transposes `Conv1D` weights (`c_attn`, `c_proj`, `mlp.c_fc`, `mlp.c_proj`) from `[in, out]` to `[out, in]`, splits fused `c_attn` (and its bias) into `q_proj`, `k_proj`, `v_proj` (preserving additive biases), and uses learned position embedding gather `EMBEDDING(wpe, pos_ids)`.
- **Tied weights & Quantization exclusions**: `embed_tokens`/`wte`/`wpe`, `lm_head`, and norm weights stay `f32` (never quantized, avoiding tied-embedding corruption and logit collapse!). Any projection with `K % G != 0` under `q4_g*` falls back cleanly to `q8_0` (or `f32` if specified).

#### 3.5.3 OpenAI-Subset Codec (`infer_openai.aln`) & ACR Coordinator Server (`examples/ml/serve_llm.aln`)
- **`lib/ml/infer_openai.aln`** (`--caps none`, `0 !dyn`):
  - Supported subset (explicitly rejecting unsupported fields like `n > 1` or `logprobs` with structured `400` JSON error):
    - `POST /v1/chat/completions` (`model`, `messages`, `max_tokens`, `temperature`, `top_p`, `top_k`, `min_p`, `stop`, `seed`, `stream`, `stream_options.include_usage`, `response_format: {type: "json_object"}`, optional `adapter_id`).
    - `POST /v1/completions` (`model`, `prompt`, same sampling/stream fields).
    - `GET /v1/models`, `GET /health`.
    - `POST /v1/adapters` (disabled by default; enabled ONLY with `--allow-adapter-api --adapter-dir <dir>`, strictly rejecting `..`, symlinks/absolute escapes outside `<dir>`, and validating all tensor shapes before publishing!).
  - **Stop-String Trailing Byte Buffer**: Buffers up to `max_stop_bytes - 1` trailing UTF-8 bytes (never splitting a multi-byte UTF-8 sequence across chunks!) before emitting SSE deltas so multi-token stop strings are never partially leaked; matched stop text is stripped from output while `completion_tokens` counts all generated tokens consistently.
  - Emits standard `finish_reason` (`"stop"` | `"length"`), optional final usage chunk when `stream_options.include_usage == true`, and terminal `data: [DONE]\n\n` verified round-trip with `lib/sse.aln`'s `parse-openai-stream`.
- **`examples/ml/serve_llm.aln`** (`--acr`, `lib/acr_http.aln`): The runnable example runs a real Coordinator Actor (bounded FCFS waiting queue with HTTP 429, per-token SSE through the UTF-8 stop-string buffer, acknowledged cancel on client disconnect, monitor-based cleanup of dead handler actors, and live `/health` counters) over a deterministic byte-level generator. It does not wire `infer_engine` into HTTP or expose `/v1/adapters`. The intended integration is:
  - **Coordinator Actor Protocol**:
    - Messages: `(:submit req_id params reply_pid)`, `(:cancel req_id)`, `(:publish_weights ...)`, `(:register_adapter ...)`, `(:shutdown reply_pid)`.
    - Idle -> blocking `receive`; active -> non-blocking mailbox drain before each `sched-step`.
    - Bounded `waiting_queue` (default `max_waiting = 64`) returns HTTP `429 Too Many Requests` when full.
    - Bounded per-request token queue; HTTP handler actor streams via `acr-http-stream-start` / `acr-http-stream-chunk` / `acr-http-stream-end`. If `acr-http-stream-chunk` returns `nil` (client disconnect / TCP RST), the HTTP handler immediately sends idempotent `(:cancel req_id)` to the Coordinator, which frees KV blocks and decrements snapshot `active_reqs`! If an internal error occurs after SSE headers are sent, emits an SSE `data: {"error": ...}\n\n` event and cleanly terminates the chunked stream.

---

### 3.6 Closed-Loop Online RLVR / GRPO Demo (`examples/ml/rlvr_loop_demo.aln`)

- **Model**: Compact Alien Llama model (FP32 base weights pinned in root epoch 0) + trainable FP32 LoRA adapters (`lora.aln`, pinned in root epoch 0).
- **Exact Reference Policy (`pi_ref`)**: The frozen base model with `adapter = nil` (zero duplicate base weights!). Computed once per rollout group under `no_grad`, caching per-token `log_p_ref[i, t]`.
- **Exact GRPO Iteration (`step = 1 .. N`)**:
  1. **Prefill Once + Fork**: Prefill each prompt once into `KvPagerState`, then call `pager-fork-seq` to spawn $G = 4$ rollout children sharing the prompt KV (including partial tail via CoW!). Record `fork_shared_tokens > 0`.
  2. **Batched Rollout Decode**: Generate $G$ completions in one continuous batch via `infer_engine` (Philox-seeded, `temperature > 0`).
  3. **Bounded `--caps none` Deterministic Verifier**: Grades each completion on a deterministic learnable structured-output task (e.g., exact target token-pattern / bounded arithmetic / valid JSON object format) with shaped partial-credit reward `r_i in {0.0, 0.25, 0.5, 1.0}` (bounded input length & O(len) work).
  4. **GRPO Advantage & Schulman `k3` KL Objective**:
     - `mean_G = mean(r)`, `std_G = std(r)`. If `std_G < 1e-8`: set `A_i = 0.0` and skip backward cleanly!
     - Else `A_i = (r_i - mean_G) / (std_G + 1e-8)`.
     - Microbatched per-trajectory teacher-forced forward pass with `autograd.aln` over active LoRA adapters (accumulating gradients across $i = 1..G$ to keep peak CPU memory bounded!):
       - Per generated token `t`: `log_p_theta = log_softmax(logits_t)[y_{i,t}]`, `delta = clamp(log_p_ref_t - log_p_theta, -20.0, 20.0)` (preventing `exp(delta)` overflow!), non-negative Schulman `k3` KL `kl_t = exp(delta) - delta - 1.0`.
       - `loss_i = -(A_i * mean_t(log_p_theta)) + beta * mean_t(kl_t)` (with `beta = 0.04`).
     - Step `optim/adamw-step` on LoRA adapter parameters, promote BOTH the new LoRA parameter handles AND persistent AdamW `m`/`v` moment handles via `EPOCH_KEEP`, and free old step temps via `EPOCH_POP` (plus explicit `FREE` of previous step's superseded moments!).
  5. **Zero-Serialization Live Publish**: Call `infer-publish-lora!` (`weight_sync_bytes == 0`, old adapter snapshot retired & freed once `active_reqs == 0`, Radix cache invalidated for old `adapter_version`), then evaluate held-out seeded prompts!
- **Deterministic Non-Flaky Acceptance Test (`tests/ml/m9_rlvr_e2e_test.aln`)**: Uses a fixed Philox seed and learnable structured synthetic task; asserts mean post-RLVR reward strictly exceeds initial baseline by `>= +0.20`, `fork_shared_tokens > 0`, `weight_sync_bytes == 0`, and net leaked runtime handles `== 0` (and `active_handles == 0` after full engine teardown!).

---

## 4. Parallel Swarm Execution Plan & Frozen Interface Contracts

### 3-Wave Launch Schedule (Disjoint Files + Zero Unfrozen Dependencies!)

- **Wave 1 (3 Parallel Agents -- Strictly Zero Cross-Dependencies)**:
  - **M9-A (`wt-m9-rt-quant`)**: `ext/ml/rt_common.h`, `ext/ml/rt_ops.h`, `ext/ml/alien_ml_rt.c`, `lib/ml/runtime.aln`, `lib/ml/quant.aln`, `lib/ml/triton.aln` (add `tile-q4-gemv`, `tile-q8-gemv`, `tile-paged-attn-decode`), `tests/ml/m9_quant_paged_test.aln`.
  - **M9-B (`wt-m9-pager-formal`)**: `lib/ml/kv_pager.aln`, `lib/ml/verify_paged_kv.aln` (18 Lean 4 `0 sorry` theorems), `lib/ml/verify_infer.aln` (16 Lean 4 `0 sorry` theorems), `tests/ml/m9_formal_infer_test.aln`.
  - **M9-C (`wt-m9-sampling-spec`)**: `lib/ml/sampling.aln`, `lib/ml/spec_decode.aln` (decoupled `ModelStepper` callback!), `tests/ml/m9_sampling_spec_test.aln`.
- **Wave 2 (Immediately After Wave 1 Merges to `origin/main`)**:
  - **M9-D (`wt-m9-engine-serve`)**: `lib/ml/infer_engine.aln`, `lib/ml/infer_openai.aln`, `examples/ml/serve_llm.aln`, `tests/ml/m9_serve_e2e_test.aln`.
- **Wave 3 (Immediately After M9-D Merges to `origin/main`)**:
  - **M9-E (`wt-m9-rlvr-bench`)**: `examples/ml/rlvr_loop_demo.aln`, `bench/ml/bench_infer.aln`, `tests/ml/m9_rlvr_e2e_test.aln`, `tests/ml/run_ml_tests.aln` (wire `m9` + extend `verify` JSON cert to 7 formal modules, `>= 157` Lean 4 `0 sorry` theorems).

---

## 5. Verification Gates & Measurable Acceptance Criteria

1. **Formal Verification (`0 sorry`, `./tests/ml/run_ml_tests.aln verify`)**:
   - `verify_paged_kv.aln` (18 theorems) + `verify_infer.aln` (17 theorems) both pass `--verify-native` AND real Lean 4 `--verify` with **0 sorry**.
   - Full turnkey `./tests/ml/run_ml_tests.aln verify` emits valid JSON certificate covering all **10 pure modules (`209` extracted theorems, `0 sorry`; plus `391` hand-modeled theorems in `bench/verify/ml/*.lean` = `600` total)**, `status: PASS`.
2. **Runtime Quantization, PagedAttention & Sanitizer Hardening (`m9_quant_paged_test.aln`)**:
   - Zero compiler warnings (`gcc -Wall -Wextra -Werror` across `-O3 -march=native`, `-O2`, `-mavx2`, plus `clang` ASan/UBSan & TSan).
   - **Cross-SIMD forced-backend parity** (`ALIEN_ML_QGEMM_IMPL=scalar|avx2|avx512`):
     - `q8_0` vs `f32 @ dequant(q8)^T`: max rel/abs err `< 1e-4` (bounded Gaussian `N(0,1)`, `K <= 1024`).
     - `q8_vnni` vs exact chunked integer `u8*i8 - 128*w_sum` reference: **bit-exact** across scalar/AVX2/VNNI, and `< 2.5e-2` relative L2 error vs FP32!
     - `q4_g32/g64/g128` vs `f32 @ dequant(q4)^T`: max abs err `< 1e-4`.
     - Model-level logit cosine similarity on Llama/GPT-2: FP32 vs `q8_0` `> 0.999`, FP32 vs `q4_g32` `> 0.98`.
   - `PAGED_ATTN` vs dense causal attention (`hf_llama.aln`/`hf_gpt2.aln`): max abs err `< 1e-5` across ragged mixed prefill+decode batches, GQA (`n_heads != n_kv_heads`), long contexts, and CoW-copied blocks.
   - **Hostile ASan/UBSan fuzzing**: `>= 40` adversarial cases (OOB `block_table`, `-1` padding skip vs invalid in-range `-1`, duplicate `slot_map`, aliasing `k_pool == v_pool`, `src_blk == dst_blk`, `NaN`/`Inf` in `QUANT_PACK` & `q8_vnni`, `seq_len < q_len`, `K % G != 0`, `EPOCH_POP` on `EPOCH_KEEP` pools, `KV_POOL_APPLY` inside `BATCH_RUN`) all fail closed with 0 ASan/UBSan errors; concurrent `QGEMM` + `PAGED_ATTN` passes **TSan** with 0 races!
3. **Certifying GPU PTX Kernels**:
   - `tile-q4-gemv`, `tile-q8-gemv`, and `tile-paged-attn-decode` pass `simt_sim == ptx_interp == cpu_emit` TV AND real CUDA `ptxas -v` on `sm_80` and `sm_90` with **0 errors and 0 register spills**.
4. **PagedKV, Radix Cache, Sampling, Grammar & Speculative Decoding (`m9_formal_infer_test.aln`, `m9_sampling_spec_test.aln`)**:
   - `pager-check-invariants` passes after EVERY step across fuzz sequences covering: exact-multiple prompt lengths, two distinct colliding parent paths followed by identical next block tokens, leaf-only eviction cascading to parents, `pager-fork-seq` + partial-tail CoW, rollback truncation into radix blocks, namespace invalidation with live sequences, and OOM rollback atomicity!
   - **Speculative Decoding**:
     - Greedy (`temp=0`, `K=4`): **100% token-for-token identical** to standalone target across 10 prompts (aligned AND adversarial/random draft models), testing rejection at every index `i=1..K`, all-`K` bonus token + draft sync, mid-draft `EOS`, and zero-sum residual fallback!
     - Stochastic (`temp=0.8`): repeated Philox-seeded trials match target marginal distribution (TV distance `< 0.05` over 2,000 samples)!
   - **Constrained JSON PDA**: 50/50 random-seeded generations parse cleanly via `sjson/decode` (including multi-char BPE tokens, nested objects/arrays, and budget-aware closure!).
5. **End-to-End Serving, Concurrency & Closed-Loop RLVR (`m9_serve_e2e_test.aln`, `m9_rlvr_e2e_test.aln`)**:
   - Live `serve_llm.aln` (`--acr`, ephemeral port `0`) serves concurrent `/v1/chat/completions` (streaming SSE + non-streaming), `/v1/completions`, `/v1/models`, `/health`, multi-tenant LoRA isolation (distinct adapter outputs, zero cross-tenant Radix sharing), live weight/adapter hot-swap mid-stream (zero tearing, zero UAF), preemption + recompute (exact non-duplicated output), client mid-stream disconnect cancellation (zero KV block leak!), and hostile HTTP `400`/`429` error handling; all SSE streams parse cleanly via `sse/parse-openai-stream` and byte-match non-streaming text!
   - `rlvr_loop_demo.aln` runs full closed-loop RLVR/GRPO showing deterministic reward gain `>= +0.20`, `fork_shared_tokens > 0`, `weight_sync_bytes == 0`, `std==0` group skip test, and `active_handles == 0` after teardown!
6. **Measured Inference Benchmarks (`bench/ml/bench_infer.aln`)**:
   - Measures median + p95 TTFT (ms), TPOT (ms/tok), throughput (tok/s), and peak runtime memory across FP32 vs `q8_0` vs `q8_vnni` vs `q4_g32` vs PagedAttention+Radix vs Speculative Decoding on an AMD EPYC Genoa AVX-512F host (correctness-gated + verifying memory footprint reduction `q4_g32 < 0.35 * fp32` and `q8_0 < 0.40 * fp32` on linear weight storage!).

---

## Appendix A: Frozen Cross-Workstream Interface Contracts

### A.1 `lib/ml/runtime.aln` (M9-A -> M9-D, M9-E)
```lisp
(def rt-epoch-keep! ((sess RtSession) (h i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-quant-pack-w! ((sess RtSession) (scheme sym) (src-h i64) (n i64) (k i64) (group-size i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-quant-pack-s! ((sess RtSession) (scheme sym) (src-h i64) (n i64) (k i64) (group-size i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-qgemm! ((sess RtSession) (mode sym) (a-h i64) (qw-h i64) (s-h i64) (m i64) (n i64) (k i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-kv-pool-alloc! ((sess RtSession) (dtype sym) (num-blocks i64) (n-kv-heads i64) (block-size i64) (head-dim i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-kv-pool-apply! ((sess RtSession) (k-pool-h i64) (v-pool-h i64) (copy-ops-h i64) (num-copies i64) (k-new-h i64) (v-new-h i64) (slot-map-h i64) (num-tokens i64)) -> (pair sym any) (!io !fs !net !try))
(def rt-paged-attn! ((sess RtSession) (q-h i64) (k-pool-h i64) (v-pool-h i64) (bt-h i64) (qlens-h i64) (seqlens-h i64) (batch i64) (n-heads i64) (n-kv-heads i64) (max-blocks i64) (causal-p bool) (scale f64)) -> (pair sym any) (!io !fs !net !try))
```

### A.2 `lib/ml/quant.aln` (M9-A -> M9-D, M9-E)
```lisp
(struct QuantWeight (scheme sym) (n i64) (k i64) (group-size i64) (w-handle i64) (s-handle i64) (weight-bytes i64))
(def quantize-weight! ((sess RtSession) (scheme sym) (w-handle i64) (n i64) (k i64)) -> (pair sym any) (!io !fs !net !try))
(def quant-linear! ((sess RtSession) (mode sym) (x-h i64) (m i64) (qw QuantWeight) (bias-h i64)) -> (pair sym any) (!io !fs !net !try))
(def quant-free-weight! ((sess RtSession) (qw QuantWeight)) -> (pair sym any) (!io !fs !net !try))
```

### A.3 `lib/ml/kv_pager.aln` (M9-B -> M9-D, M9-E)
```lisp
(struct CacheNamespace (weight-ver i64) (adapter-id str) (adapter-ver i64) (quant-mode sym))
(struct CopyBlockOp (src-blk i64) (dst-blk i64) (valid-tokens i64))
(struct WriteSlotOp (phys-blk i64) (slot-off i64))
(struct KvApplyPlan (copy-ops (list CopyBlockOp)) (write-slots (list WriteSlotOp)))
(def pager-init ((num-blocks i64) (block-size i64) (max-blocks-per-seq i64)) -> KvPagerState)
(def pager-alloc-seq ((st KvPagerState) (seq-id i64) (ns CacheNamespace) (prompt-ids (list i64))) -> (pair sym any))
(def pager-fork-seq ((st KvPagerState) (src-seq-id i64) (dst-seq-id i64)) -> (pair sym any))
(def pager-prepare-writes ((st KvPagerState) (reqs (list (pair i64 i64)))) -> (pair sym any))
(def pager-commit-writes ((st KvPagerState) (tokens-by-seq (list (pair i64 (list i64))))) -> (pair sym any))
(def pager-truncate-seq ((st KvPagerState) (seq-id i64) (new-len i64)) -> (pair sym any))
(def pager-free-seq ((st KvPagerState) (seq-id i64)) -> KvPagerState)
(def (pager-invalidate-namespace !e) ((st KvPagerState) (ns-pred (fn (CacheNamespace) bool !e))) -> KvPagerState !e)
(def pager-seq-block-table ((st KvPagerState) (seq-id i64) (max-blocks i64)) -> (list i64))
(def pager-seq-len ((st KvPagerState) (seq-id i64)) -> i64)
(def pager-check-invariants ((st KvPagerState)) -> (pair sym any))
```

### A.4 `lib/ml/sampling.aln` & `lib/ml/spec_decode.aln` (M9-C -> M9-D, M9-E)
```lisp
(struct SamplingConfig (temperature f64) (top-k i64) (top-p f64) (min-p f64) (rep-penalty f64) (freq-penalty f64) (pres-penalty f64) (seed i64) (eos-ids (list i64)) (stop-strings (list str)))
(struct (ModelStepperOf !e) (vocab-size i64) (state any)
  (step-fn (fn (any (list i64) (list i64)) (pair sym any) !e))  ;; (state tokens pos-ids) -> ('ok . (pair next-state (list (list f64))))
  (trunc-fn (fn (any i64) (pair sym any) !e)))                  ;; (state new-kv-len) -> ('ok . next-state)
(type ModelStepper (ModelStepperOf !pure))
(struct SpecDecodeResult (tokens (list i64)) (accepted-count i64) (drafted-count i64) (rounds i64) (finish-reason sym) (draft-state any) (target-state any))
(def sample-probs ((logits (list f64)) (cfg SamplingConfig) (seen (map i64 i64)) (valid-mask (? (list bool)))) -> (pair sym any))
(def sample-token ((logits (list f64)) (cfg SamplingConfig) (seen (map i64 i64)) (valid-mask (? (list bool))) (stream-id i64) (step i64)) -> (pair sym any))
(def grammar-json-init ((vocab (list str)) (eos-id i64) (max-depth i64) (max-fields i64) (max-str-len i64) (max-num-len i64)) -> (pair sym any))
(def grammar-valid-mask ((gs GrammarState) (remaining-tokens i64)) -> (pair GrammarState (list bool)))
(def grammar-advance ((gs GrammarState) (tok-id i64)) -> (pair sym any))
(def (spec-decode-generate !e) ((draft (ModelStepperOf !e)) (target (ModelStepperOf !e))
                                (prompt-ids (list i64)) (cfg SamplingConfig)
                                (gram (? GrammarState)) (k-draft i64) (max-new i64)) -> (pair sym any) !e)
```

### A.5 `lib/ml/infer_model.aln` & `lib/ml/infer_engine.aln` (M9-D -> M9-E)
```lisp
(struct InferModelConfig (arch sym) (n-layers i64) (n-heads i64) (n-kv-heads i64) (d-model i64) (head-dim i64) (d-ff i64) (vocab-size i64) (max-seq-len i64) (norm-eps f64) (rope-theta f64) (bos-id i64) (eos-ids (list i64)) (tie-embeddings bool))
(struct RolloutResult (prompt-ids (list i64)) (gen-ids (list i64)) (finish-reason sym) (cached-prefix-tokens i64) (fork-shared-tokens i64) (weight-ver i64) (adapter-ver i64))
(def infer-engine-init-live! ((sess RtSession) (cfg InferModelConfig) (params (map str ten/Tensor)) (quant-mode sym) (num-blocks i64) (block-size i64) (owns-handles bool)) -> (pair sym any) (!io !fs !net !try))
(def infer-load-hf! ((sess RtSession) (config-json-path str) (safetensors-path str) (quant-mode sym) (num-blocks i64) (block-size i64)) -> (pair sym any) (!io !fs !net !try))
(def infer-publish-weights! ((eng InferEngine) (new-params (map str ten/Tensor)) (owns-handles bool)) -> (pair sym any) (!io !fs !net !try))
(def infer-publish-lora! ((eng InferEngine) (adapter-id str) (lora-cfg lora/LoraConfig) (adapter-params (map str ten/Tensor)) (owns-handles bool)) -> (pair sym any) (!io !fs !net !try))
(def infer-generate-batch! ((eng InferEngine) (prompts (list (list i64))) (adapter-id str) (cfg SamplingConfig) (gram (? GrammarState)) (max-new i64)) -> (pair sym any) (!io !fs !net !try))
(def infer-fork-rollouts! ((eng InferEngine) (prompt-ids (list i64)) (group-size i64) (adapter-id str) (cfg SamplingConfig) (max-new i64)) -> (pair sym any) (!io !fs !net !try))
(def infer-step-scheduler! ((eng InferEngine)) -> (pair sym any) (!io !fs !net !try))
(def infer-submit-request! ((eng InferEngine) (prompt-ids (list i64)) (adapter-id str) (cfg SamplingConfig) (gram (? GrammarState)) (max-new i64)) -> (pair sym any) (!io !fs !net !try))
(def infer-poll-request ((eng InferEngine) (req-id i64)) -> (pair sym any))
(def infer-cancel-request! ((eng InferEngine) (req-id i64)) -> (pair sym any) (!io !fs !net !try))
(def infer-forget-request ((eng InferEngine) (req-id i64)) -> (pair sym any))   ;; drop a finished result once read
(def infer-engine-teardown! ((eng InferEngine)) -> (pair sym any) (!io !fs !net !try))
```

Daemon-resident weights and adapters: only a whole f32 buffer (an `(const)` runtime tensor at offset 0
with contiguous strides) is bound as-is, and `owns-handles` decides whether the engine frees it. A
resident view (`t-slice`, `t-transpose`, `t-reshape`), a non-f32 resident buffer (`bf16`, `i64`, ...)
or a lazy op over resident inputs is copied on the daemon into a fresh f32 buffer of exactly its
elements. The engine always owns and frees those copies, and the parent buffer stays with the caller.
