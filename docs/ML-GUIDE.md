<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-ml-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-ml-banner-light.svg">
    <img src="assets/alien-ml-banner-light.svg" alt="Alien-ML: Unified Verified Machine Learning Stack" width="440">
  </picture>
</p>

# Machine Learning with Alien (`ml`): Developer Guide

Modern ML engineering splits one problem across four incompatible worlds: Python for model authoring, C++ for tensor runtimes and allocators, CUDA C++ or Triton for GPU kernels, and C++/NCCL for distributed training.

That split produces hidden `.grad` mutation bugs, fragile graph-capture breaks, multi-minute kernel rebuilds, and silent collective deadlocks.

**Alien-ML (`ml`)** is an opt-in ML stack written in Alien that spans every tier in one pure, immutable S-expression language:

- **Live human code-review views**: renders high-level models, autograd, and distributed code as Python (`alien-render --lang py`), and low-level GPU kernels, PTX/FlashAttention-2, `deftile` DSL, and static GPU verifiers as C++20 (`alien-render --lang cpp`).
- **Zero core compiler bloat**: All ML code lives under `lib/ml/` and `ext/ml/`. Core Alien (`src/xa_*.aln`), static ELF64 defaults, the Stage-2 == Stage-3 fixed point (the compiler compiling itself twice to byte-identical outputs), and core Lean 4 proofs stay untouched.
- **Zero LLVM, zero compile-time CUDA/NCCL SDK**:
  - Alien-S-GPU and `ml.triton` (`deftile`) compile kernels directly to NVIDIA PTX 7.x (`sm_80` / `sm_90`, including `cp.async` and `mma.sync.aligned.m16n8k16`) or headerless C11.
  - The local runtime daemon loads `libcuda.so.1`, `libcublas.so.*`, and `libnccl.so.2` via `dlopen` at runtime.
- **One AST from Transformer blocks down to PTX**:
  - Pure graph construction (`--caps none`), higher-order reverse-mode autodiff, mixed precision (`bf16`/`f16`), automatic kernel fusion, and static SIMT barrier and 32-bank SMEM verification share one representation.
  - Backed by **600 Lean 4 `0 sorry` theorems** (`209` extracted across `10` pure modules + `391` hand-modeled in `bench/verify/ml/*.lean`), full-stack LLM serving & closed-loop online RLVR, and deadlock-safe multi-GPU collectives.

---

## Choose Your Track

- **PyTorch Developers** -> [Track 1: PyTorch Developers](#track-1-for-pytorch-developers) & [GPT-2, Llama-3 & LoRA](#huggingface-gpt-2-llama-3qwen-bpe-kv-cache-and-lora)
  - `nn` / `ops` (`F`) / `AdamW`, pure functional `value-and-grad` & `grad(grad(f))` on arbitrary PyTrees, HuggingFace GPT-2 & Llama-3/Qwen + BPE + KV-cache + LoRA, strict `.safetensors` interchange, and Python views via `alien-render --lang py`.
- **GPU Kernel Hackers**:
  - *Jump to*: [Track 2: GPU Kernel Hackers](#track-2-for-gpu-kernel-hackers), [Mixed Precision & FlashAttention-2](#mixed-precision-bf16f16-cublasgemmex-and-flashattention-2).
  - *More GPU sections*: [Certifying Tile GPU DSL](#certifying-triton-like-tile-gpu-dsl-mltriton--deftile), [NVIDIA A100 GPU Stack](#nvidia-a100-gpu-stack-1380-0-spill-ptx-kernels).
  - *Kernels & DSL*: Custom SIMT kernels (`Alien-S-GPU` / `defkernel`), FlashAttention-2 & `mma.sync`/`cp.async`, certifying `deftile` DSL + `ptxas`/`nvdisasm` auto-tuner, and C++20 views (`alien-render --lang cpp`).
  - *CUDA Runtime*: 161 PTX modules/variants (1,380 0-spill kernels via `audit-all-ptx-sass.aln` & `m10_ptx_hygiene_test.aln`), cuBLASLt, CUDA Graphs, and multi-stream overlap.
- **Distributed Systems Engineers** -> [Track 3: Distributed Systems Engineers](#track-3-for-distributed-systems-engineers)
  - Effect-typed collectives (`!ml-dist`), preflight schedule agreement (`ERR_DIST_SCHEDULE_MISMATCH`), bounded fail-closed timeouts, authenticated TCP ring & `libnccl.so.2` (P2P, 1F1B, AllToAll, uneven collectives).
  - Transactional `BATCH_RUN` + `:donate`, DDP, ZeRO-1, FSDP (**2.16x lower `peak_bytes`**), 1D TP, `2x2` DPxTP, and 4-GPU sharded RecSys.
- **Verification & Performance Engineers**:
  - *Jump to*: [Full-Stack Verifiability](#full-stack-verifiability-and-turnkey-proof-certificates), [Performance & Benchmarks](#performance-engineering-and-measured-benchmarks), [Full-Stack Inference & Closed-Loop RLVR](#full-stack-inference-and-closed-loop-online-rlvr).
  - *Verification*: 600 Lean 4 `0 sorry` theorems (`209` extracted across `10` pure modules + `391` hand-modeled in `bench/verify/ml/*.lean`).
  - *Testing & hardening*: 4-way GPU/PTX/C11 fuzzer, 20-DAG fusion TV, 33-op gradcheck, and TSan/ASan/UBSan/DST suites.
  - *Performance*: AVX-512F CPU microkernels, SHM-IPC quantized inference, and closed-loop online RLVR.
- **GPU Infrastructure / Ops** -> [Turnkey NVIDIA GPU Runbook](#turnkey-nvidia-gpu-runbook-sm_80)
  - Turnkey `sm_80+` silicon runbook, NCCL multi-GPU launch commands, runtime `INFO` telemetry, and honest certification boundary.

---

## 60-Second Quickstart

The examples in this guide come from six runnable scripts in [`examples/ml/guide/`](../examples/ml/guide/) plus five end-to-end showcases in [`examples/ml/`](../examples/ml/). Run them from the repository root with the Alien toolchain already built:

- **Typing & host requirements**: Use default gradual typing (`lib/ml/` is not yet `--strict-types` compatible). Daemon-backed examples need a C11 compiler (`cc`, `gcc`, or `clang`); the CPU path needs no CUDA SDK or GPU.
- **Excerpts & views**: Python and C++20 renderings are code-review views, not standalone programs. Excerpts below omit imports and helpers; run the linked scripts directly.
- **PTX check**: The separate [DDP training showcase](../examples/ml/train_ddp_minigpt.aln) always parses its generated PTX with Alien and runs NVIDIA `ptxas` only when the assembler is available.

```bash
# Run any guide example directly (compiles to native ELF64 and runs)
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_01_minigpt.aln --run main
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_02_autograd.aln --run main
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_03_custom_kernel.aln --run main
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_04_fusion.aln --run main
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_05_distributed.aln --run main
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_06_cuda_gpu.aln --run main

# Render high-level ML files as idiomatic Python
./build/alien-render --lang py --file examples/ml/guide/guide_01_minigpt.aln

# Render low-level GPU kernels & verifiers as idiomatic C++20
./build/alien-render --lang cpp --file examples/ml/guide/guide_03_custom_kernel.aln
./build/alien-render --lang cpp --file lib/ml/flash_attn.aln
```

`auto` keeps this quickstart usable on a CPU-only host. In the example outputs below, the compiler's build line and the native runner's printed return value (`0` for the daemon-backed scripts) are omitted.

Pure modules (autograd, layers, optimizer math, kernel parser/verifier, SIMT simulator, PTX emitter) compile with zero capabilities (`--caps none`):

```bash
./build/alien -O1 --caps none --lib-dir lib --file examples/ml/guide/guide_02_autograd.aln --run main
# -> "loss=0.7584502100944519 d2(x^3)=15.0 nested_tag=2.0 GUIDE_02_OK"
```

---

## Streaming Parquet and Arrow IPC on CPU

Use [`ml.parquet_rt`](../lib/ml/parquet_rt.aln) to open an immutable,
regular file with `columnar-open!`. Build a plan with
[`ml.parquet`](../lib/ml/parquet.aln)'s `columnar-plan` against the
returned schema. A plan can combine raw numeric tensors, a packed f32 dense
matrix with optional FeatPrep transforms, and i64 CSR bags with optional
modulo or hashing. Outputs are daemon-backed and require no Python or
intermediate export.

Call `columnar-read-batch!` with an absolute row cursor. Advance by the returned
row count, not the requested size: physical groups and Parquet's 65,536-row
ceiling can produce a short batch. A zero-row batch is EOF. Release
batches with `columnar-free-batch!` or in a daemon epoch, then close the reader
with `columnar-close!`. [`ml.trainer`](../lib/ml/trainer.aln)'s
`columnar-dataloader-open` wraps this sequence for train/eval and resumes from
the checkpoint's absolute row cursor without converting to ALNDATA1.

Supported inputs are Parquet PLAIN or dictionary pages (uncompressed or
Snappy) and uncompressed Arrow IPC V4/V5 files or streams without dictionaries.
Supported projections use signed numeric or byte/string leaves, including
one-level lists for CSR. Unsigned leaves and null scalar values or list items
are not projectable. Null lists with empty spans produce empty bags. Large
Parquet row groups are read in windows, with byte-limited prefetch for lists
and strings. See the runtime client module for page, batch, and memory limits.
Do not modify input files while a reader is open.

## Architecture at a Glance: PyTorch + Triton + NCCL vs. Alien-ML

```text
  Tier 4: Distributed Training (dist.aln)
    DDP | ZeRO-1 | Layer-Level FSDP | 1D Tensor Parallel | 2x2 DPxTP
    Effect-ordered collectives (!ml-dist) + preflight schedule agreement
         |
  Tier 3: Model & Optimizer Layer (nn.aln, optim.aln, ckpt.aln)
    Pure PyTrees | MiniGPT, RMSNorm, SwiGLU, RoPE, CausalSDPA | AdamW | .safetensors
         |
  Tier 2: Pure Tensor Graph, Reverse-Mode AD & Auto-Fusion (tensor, ops, autograd, graph, fuse)
    120-bit node IDs | TagLeaf higher-order AD | Pointwise + Row-Reduction Fusion
         |
  Tier 1: Host-Device Runtime Bridge (runtime.aln + ext/ml/alien_ml_rt.c)
    0600 AF_UNIX daemon | Generation-tagged handles | Transactional BATCH_RUN & :donate
    Runtime dlopen: libcuda.so.1 (PrimaryCtx + async stream), libcublas, libnccl.so.2
         |
  Tier 0: Alien-S-GPU Kernel Compiler & Verifier (gpu_fe, gpu_verify, simt_sim, ptx_emit, ptx_interp, cpu_emit)
    Static uniformity & :alias checks -> SIMT Race Simulator | Direct PTX 7.x | C11 CPU
```

### Honest Comparison

- **Language Surface**:
  - *PyTorch + Triton + NCCL*: Python + C++/ATen + Triton/CUDA C++ + NCCL.
  - *Alien-ML (`ml`)*: One language (Alien S-expr), with live `alien-render --lang py` (high-level ML) and `alien-render --lang cpp` (low-level GPU) views for code review.
- **Graph Capture & Autodiff**:
  - *PyTorch + Triton + NCCL*: Eager mutation (`.grad`, `zero_grad()`); `torch.compile` traces Python bytecode and can hit graph breaks.
  - *Alien-ML (`ml`)*: Pure immutable DAGs (`--caps none`), a single explicit `ml-run!` boundary, and invocation-scoped `TagLeaf` AD handling higher-order `grad(grad(f))` and nested closures without perturbation confusion.
- **Custom GPU Kernels**:
  - *PyTorch + Triton + NCCL*: Triton (Python DSL -> MLIR -> LLVM -> PTX) or CUDA C++ (`nvcc`).
  - *Alien-ML (`ml`)*: `Alien-S-GPU` (`defkernel`), `air_ptx`, and certifying Triton-like `deftile` DSL -> structured GPU-IR -> direct PTX 7.0/7.8 (`cp.async` + `mma.sync.aligned.m16n8k16`, zero LLVM, zero `nvcc`), plus deterministic SIMT race sim and C11 CPU backend.
- **Static Kernel Safety**:
  - *PyTorch + Triton + NCCL*: Runtime illegal-memory-access / silent warp deadlock on divergent `bar.sync`.
  - *Alien-ML (`ml`)*: Compile-time control-dependence uniformity verifier, 32-bank static SMEM analyzer (`gpu_bank_check.aln`), `cp.async` drain checks, `:alias` RMW checks, and non-trapping `_err_flag` fault model.
  - *Formal Proofs*: Backed by **600 Lean 4 `0 sorry` theorems** (`209` extracted across `10` pure modules + `391` hand-modeled).
- **Distributed Safety**:
  - *PyTorch + Triton + NCCL*: Collective mismatch or rank drop commonly hangs until NCCL watchdog timeout.
  - *Alien-ML (`ml`)*: Preflight schedule digest rejects mismatches immediately (`ERR_DIST_SCHEDULE_MISMATCH`); bounded `poll()` deadlines; auth-token TCP ring; fail-closed `ERR_DIST_GROUP_ABORTED`.
- **Buffer Reuse & Memory Safety**:
  - *PyTorch + Triton + NCCL*: Caching allocator + manual `del`/in-place ops (aliasing hazards).
  - *Alien-ML (`ml`)*: Whole-graph `:donate` liveness analysis + `pytree_uniq` static/dynamic linear ownership (`ERR_DOUBLE_DONATE`, `ERR_ALIAS_LIVE_INPUT`, `ERR_USE_AFTER_DONATE`) + generation-tagged handles (`ERR_STALE_HANDLE`) + `with-ml-epoch` deterministic cleanup + transactional rollback.
- **Weight Interchange**:
  - *PyTorch + Triton + NCCL*: Native `.safetensors`, HuggingFace Hub, massive pretrained ecosystem.
  - *Alien-ML (`ml`)*: Strict `.safetensors` read/write (duplicate-key & overlap rejecting, `"__metadata__"` compatible with PyTorch/HF), HuggingFace GPT-2 & Llama-3/Qwen loaders, byte-level BPE, KV-cache, and LoRA.
- **Ecosystem & Maturity (Honest Trade-off)**:
  - *PyTorch + Triton + NCCL*: Production-hardened across thousands of models, FlashAttention-3, FP8/FP4 Tensor Cores, multi-node RDMA/InfiniBand.
  - *Alien-ML (`ml`)*:
    - Active GPU stack: `f32`/`f64` + `bf16`/`f16` mixed precision (`cublasGemmEx`/`cuBLASLt` + `mma.sync.aligned.m16n8k16`), native-BSHD FlashAttention-2, Hopper `sm_90a` WGMMA+TMA FA3, Blackwell `sm_100`/`sm_103` native `tcgen05` FlashAttention-4 (BF16 fwd/bwd + E4M3 FP8 fwd, disable via `ALIEN_ML_FA4_SM100=0`), cuBLASLt FP4/FP8, NVSwitch-5 `multimem` one-shot collectives, GPU PagedAttention & W4A16/W8A16 MMA / Turbo GEMV, fused `ROPE_PAGED_KV_WRITE`, CUDA Graphs, 4xA100 P2P IPC / Host-SHM DDIO + NCCL TP/FSDP, and DLPack CPU offload.
    - AVX-512F/BF16/VNNI CPU microkernels (`140/144` Genoa scale CPU wins, `53/7/0` A100-80GB Llama-3 inference), plus full LLM serving and closed-loop online RLVR.
    - Single-GPU A100-80GB LLM pre-training (`bench/ml/results_a100_train.json`) is a parity-verified **8/8 win** against PyTorch `2.15.0+cu132` (`torch.compile max-autotune-no-cudagraphs` + CUDA Graph + FlashAttention-2 + fused AdamW): `gpt-f32` wins at `126.48 ms` (`1.009x`, `83.1%` MFU, `3/3` exact FP32 reps PASS) and all 7 BF16 cells win at **`1.089x-1.262x`** (`21/21` BF16 reps passing closed-loop, FP64-gold, matched-state step-5, grad-norm self-consistency, and FP64 AdamW self-consistency parity).
    - 4xB300 shared-weight CP=4 + DP=4 BF16 training passes strict loss (`<= 1%`) and grad-norm (`<= 5%`) parity.
    - Multi-node IB RDMA remains open work (Hopper `sm_90a` WGMMA+TMA, Blackwell `sm_100`/`sm_103` `tcgen05` FA4 + FP4 + `multimem`, 4-stage SW128 RecSys pipeline, and cuBLASLt FP8 are landed in `lib/ml/cuda_sm90a_wgmma.aln`, `ext/ml/rt_cuda_flash_fa4_sm100.h`, `lib/ml/cuda_recsys_sm90a_pipe.aln`, and `lib/ml/cuda_fp8_lt.aln`).

---

## Design Philosophy: How an Integrated, Typed Stack Helps Model Optimization

This section states a **design philosophy borne from experience** iterating on production machine learning models (including ranking, recommendation, and multi-task systems), not a proven or benchmarked claim of model-quality gains.

The bet behind Alien-ML is practical: removing stack boundaries and catching structural errors early frees engineers and coding agents to spend more compute and attention on actual modeling hypotheses.

### Why Separate Stacks Slow Down Model-Quality Iteration

- **Silent train/serve and warehouse-to-model skew**:
  - In production ML, many failed quality experiments come from pipeline drift rather than weak modeling ideas.
  - Common culprits include schema renames, missing-value sentinel drift (`0.0` vs. null), offline/online feature divergence, timestamp or label leakage, and rounding mismatches between training and serving.
  - Sharing one language and schema across columnar extraction (`ml.parquet`, `ml.featprep`, and AlienDW), tensor graphs (`lib/ml/`), and native serving (`ml.recsys_serve`, `ml.infer_engine`) lets teams define feature transforms and policies once.
- **Slow runtime feedback loops**:
  - Architecture edits (sequence towers, jagged inputs, interaction layers, multi-task losses, or fused ops) often fail minutes into distributed startup or silently corrupt gradients through mutated `.grad` state or aliasing.
  - Static typing, shape and finiteness contracts, pure functional autodiff (`value-and-grad`), `:donate` linearity checks, and explicit effect boundaries (`!pure` vs. `ml-run!`) surface structural bugs locally before spending GPU cycles.
- **Disconnected quality and systems budgets**:
  - Production models are **quality-per-millisecond** and **quality-per-gigabyte** problems (reducing log-loss, normalized entropy, or perplexity inside fixed serving latency and memory limits).
  - Keeping feature prep, model topology, quantization (`ml.fp8`, `ml.quant`), and GPU kernels (`defkernel`, `deftile`) in one inspectable AST supports joint co-optimization.
  - Teams can trade an expensive dense block for a cheaper fused interaction, quantized table, or sequence kernel while measuring model quality and serving latency in the same codebase.
- **Noisy attribution for small quality deltas**:
  - Improving mature models often hinges on reliably detecting small shifts (fractions of a percent in log-loss, normalized entropy, or calibration error).
  - Deterministic streaming readers, explicit PRNG streams (`ml.philox`), pure optimizer updates, and low-overhead native runs aim to cut run-to-run variance and raise clean ablations per GPU-hour.

### Honest Boundaries: What Typing and Integration Do Not Solve

- **Signal discovery remains empirical**:
  - Types and verified pipelines can guarantee that a feature is well-typed, finite, policy-compliant, and identical across training and serving.
  - They cannot discover which latent interaction, recency signal, or loss formulation actually lowers test loss on real data.
- **Statistical and online gaps remain real**:
  - Clean plumbing does not eliminate label noise, delayed feedback, exposure or selection bias, distribution shift, or divergence between offline metrics and live online outcomes.
- **Exploratory ergonomics still matter**:
  - Strict verification pays off most when paired with complete native training primitives, fast slice-level evaluation and calibration diagnostics, and concise high-level APIs so strictness helps early prototyping rather than slowing it down.
- **The core thesis**:
  - Integrating data extraction, typed model authoring, kernel generation, and native serving does not replace scientific modeling judgment.
  - It aims to remove the plumbing tax, silent skew, and avoidable runtime failures that dominate real-world model optimization loops.

---

## Track 1: For PyTorch Developers

### 1.1 Familiar `nn` + `optim` + `AdamW`, Zero Hidden Mutation

If you know PyTorch's `torch.nn.functional` (`F`) and `AdamW`, Alien-ML's model layer feels immediately familiar, with one structural upgrade: **tensors, parameters, and optimizer states are immutable values**. There is no `optimizer.zero_grad()`, no in-place `.grad` accumulation hazard, and no hidden tape state.

Instead, a training step is a pure functional DAG transformation (`loss -> value-and-grad -> clip-grad-norm -> adamw-step`) followed by a single effectful realization call `ml-run!` that passes the previous step's parameter and moment handles in `donated` for safe in-place buffer reuse.

Here is the core training step from [`examples/ml/guide/guide_01_minigpt.aln`](../examples/ml/guide/guide_01_minigpt.aln), first in compact Alien S-expressions and then verbatim as rendered by `alien-render --lang py`:

```lisp
;; Compact Alien S-expr (from examples/ml/guide/guide_01_minigpt.aln)
(def loss-fn (cfg params x-ids y-ids)
  (nn/minigpt-loss cfg params x-ids y-ids -100))

(def train-step! (sess cfg ks params opt-state x-ids y-ids step total) (!io !fs !fs-ro !net !try !dyn)
  (let* ((lr (optim/cosine-warmup-lr (- step 1) 4 total 0.04 0.005))
         (vg (ag/value-and-grad (lambda (p) (loss-fn cfg p x-ids y-ids)) params))
         (grads (car (optim/clip-grad-norm (cdr vg) 1.0)))
         (upd (optim/adamw-step params grads opt-state lr 0.9 0.999 1e-8 0.01))
         (new-p (car upd))
         (new-opt (cdr upd))
         (outs (cons (car vg)
                     (append (map-vals new-p ks)
                             (append (map-vals (optim/adamstate-m new-opt) ks)
                                     (map-vals (optim/adamstate-v new-opt) ks)))))
         (donated (append (map-vals params ks)
                          (append (map-vals (optim/adamstate-m opt-state) ks)
                                  (map-vals (optim/adamstate-v opt-state) ks))))
         (realized (unwrap "ml-run!" (xrt/ml-run! sess outs donated)))
         (n (length ks))
         (loss-val (car (unwrap "dl-loss" (xrt/ml-to-host-list! sess (car realized)))))
         (_free (unwrap "free-loss" (rt/rt-free sess (ten/tensor-rt-handle (car realized)))))
         (rest1 (cdr realized))
         (p1 (zip-map ks (take n rest1) (make-map)))
         (rest2 (drop n rest1))
         (m1 (zip-map ks (take n rest2) (make-map)))
         (v1 (zip-map ks (drop n rest2) (make-map))))
    (list loss-val p1 (optim/make-adamstate (optim/adamstate-step new-opt) m1 v1))))
```

Now look at the exact Python view rendered directly by Alien's toolchain:

```python
# Rendered directly via: ./build/alien-render --lang py examples/ml/guide/guide_01_minigpt.aln
# (top boilerplate Alien runtime helper defs omitted; functions below are verbatim)

import sh as sh
import ml.philox as philox
import ml.tensor as ten
import ml.nn as nn
import ml.optim as optim
import ml.autograd as ag
import ml.ckpt as ckpt
import ml.runtime as rt
import ml.exec_rt as xrt

# Pure language-modeling cross-entropy loss for MiniGPT.
def loss_fn(cfg, params, x_ids, y_ids):
    return nn.minigpt_loss(cfg, params, x_ids, y_ids, -100)

# Executes one AdamW training step with whole-graph :donate buffer reuse.
# !caps: (!io !fs !fs-ro !net !try !dyn)
def train_step_bang(sess, cfg, ks, params, opt_state, x_ids, y_ids, step, total):
    lr = optim.cosine_warmup_lr((step - 1), 4, total, 0.04, 0.005)
    vg = ag.value_and_grad((lambda p: loss_fn(cfg, p, x_ids, y_ids)), params)
    grads = head(optim.clip_grad_norm(tail(vg), 1.0))
    upd = optim.adamw_step(params, grads, opt_state, lr, 0.9, 0.999, 1.0e-8, 0.01)
    new_p = head(upd)
    new_opt = tail(upd)
    outs = cons(
        head(vg),
        append(
            map_vals(new_p, ks),
            append(map_vals(optim.adamstate_m(new_opt), ks), map_vals(optim.adamstate_v(new_opt), ks))
        )
    )
    donated = append(
        map_vals(params, ks),
        append(map_vals(optim.adamstate_m(opt_state), ks), map_vals(optim.adamstate_v(opt_state), ks))
    )
    realized = unwrap("ml-run!", xrt.ml_run_bang(sess, outs, donated))
    n = al_len(ks)
    loss_val = head(unwrap("dl-loss", xrt.ml_to_host_list_bang(sess, head(realized))))
    _free = unwrap("free-loss", rt.rt_free(sess, ten.tensor_rt_handle(head(realized))))
    rest1 = tail(realized)
    p1 = zip_map(ks, take(n, rest1), {})
    rest2 = drop(n, rest1)
    m1 = zip_map(ks, take(n, rest2), {})
    v1 = zip_map(ks, drop(n, rest2), {})
    return [loss_val, p1, optim.make_adamstate(optim.adamstate_step(new_opt), m1, v1)]

# Trains a 2-layer MiniGPT, verifies loss drops, and round-trips .safetensors weights.
# !caps: (!io !fs !fs-ro !net !exec !try !dyn)
def main() -> int:
    rt_bin = unwrap("build-rt", rt.rt_build_daemon(".", None))
    sess = unwrap("rt-start", rt.rt_start(rt_bin, "auto"))
    tmpdir = sh.mktemp_dir("guide-01")
    cfg = nn.make_minigptcfg(16, 16, 2, 2, 32, 8, 10000.0, 1.0e-5)
    init_p = nn.init_minigpt(cfg, philox.rng_key(42, 7))
    ks = map_keys(init_p)
    init_opt = optim.adamw_init(init_p)
    p0 = upload_params_bang(sess, init_p, ks)
    opt0 = optim.make_adamstate(
        0,
        upload_params_bang(sess, optim.adamstate_m(init_opt), ks),
        upload_params_bang(sess, optim.adamstate_v(init_opt), ks)
    )
    x_ids = unwrap("up-x", xrt.ml_upload_tensor_bang(
        sess,
        ten.tensor_from_i64_list([2, 8], [1, 2, 3, 4, 5, 6, 7, 8, 2, 3, 4, 5, 6, 7, 8, 9])
    ))
    y_ids = unwrap("up-y", xrt.ml_upload_tensor_bang(
        sess,
        ten.tensor_from_i64_list([2, 8], [2, 3, 4, 5, 6, 7, 8, 9, 3, 4, 5, 6, 7, 8, 9, 10])
    ))
    res = train_loop_bang(sess, cfg, ks, p0, opt0, x_ids, y_ids, 1, 20, 0.0, 0.0)
    host_p = download_params_bang(sess, nth(2, res), ks)
    ckpt_path = (tmpdir + "/minigpt.safetensors")
    meta = map_put(map_put({}, "arch", "MiniGPT"), "steps", "20")
    _save = unwrap("save", ckpt.safetensors_save(ckpt_path, host_p, meta))
    loaded = unwrap("load", ckpt.safetensors_load(ckpt_path))
    _rm = sh.rm_rf(tmpdir)
    _stop = rt.rt_stop(sess)
    if ((nth(1, res) < (0.5 * nth(0, res))) and
        al_equal(ten.tensor_to_list(host_p.get("tok_emb")), ten.tensor_to_list(head(loaded).get("tok_emb")))):
        print("GUIDE_01_OK")
        return 0
    else:
        raise RuntimeError("GUIDE_01_FAILED")
```

#### Real Observed Output (`guide_01_minigpt.aln`)

```text
step 1/20 loss=3.2805025577545166
step 5/20 loss=0.965681254863739
step 10/20 loss=0.26751136779785156
step 15/20 loss=0.0385507307946682
step 20/20 loss=0.014188561588525772
GUIDE_01_OK
```

#### Verified 5-Step PyTorch `f32` Parity (`tests/ml/m4_model_train_test.aln`)

Starting from identical shared `.safetensors` weights (`tests/ml/fixtures/m4_init.safetensors`, 2-layer MiniGPT with RoPE, RMSNorm, SwiGLU, CausalSDPA, and AdamW `lr=0.01, wd=0.01`):

- Alien-ML matches single-threaded deterministic PyTorch `f32` (`tests/ml/fixtures/m4_golden.json`) within **1 `f32` ULP (`2.38e-7`)**, with Step 1 exact (`0.00e+00`) and Steps 2-5 at `2.38e-07`:

<details><summary>5-step PyTorch vs Alien-ML f32 loss parity table</summary>

- **Step 1:**
  - **PyTorch `f32` Loss:** `2.740647315979004`
  - **Alien-ML Loss:** `2.740647315979004`
  - **Absolute Delta:** `0.00e+00`
- **Step 2:**
  - **PyTorch `f32` Loss:** `3.0036325454711914`
  - **Alien-ML Loss:** `3.0036323070526123`
  - **Absolute Delta:** `2.38e-07`
- **Step 3:**
  - **PyTorch `f32` Loss:** `2.885014295578003`
  - **Alien-ML Loss:** `2.885014057159424`
  - **Absolute Delta:** `2.38e-07`
- **Step 4:**
  - **PyTorch `f32` Loss:** `2.8071537017822266`
  - **Alien-ML Loss:** `2.8071539402008057`
  - **Absolute Delta:** `2.38e-07`
- **Step 5:**
  - **PyTorch `f32` Loss:** `2.765260696411133`
  - **Alien-ML Loss:** `2.765260934829712`
  - **Absolute Delta:** `2.38e-07`

</details>

**Why strict `.safetensors` matters:**

- `ckpt/safetensors-save` and `ckpt/safetensors-load` use a duplicate-key-rejecting JSON header parser (64 MiB cap, rank <= 8), validate checked shape products and non-overlapping exact byte offsets, preserve `"__metadata__"`, and publish atomically via temp file + `fsync` + `rename`.
- `m4_model_train_test.aln` verifies Python/PyTorch round-trips plus 11 adversarial malformed-checkpoint rejection cases.

---

### 1.2 Pure Functional Autodiff & Higher-Order `grad(grad(f))`

In Alien-ML, `autograd` operates on **immutable 120-bit content-addressed DAGs** with zero global tape state. Every `value-and-grad` invocation wraps parameter leaves in a transparent `TagLeaf(primal, canonical-path, trace-tag)`. This design eliminates three classic autodiff bugs in one stroke:

1. **Equal-valued distinct parameters** (e.g., two zero-initialized biases): distinct `canonical-path` -> distinct `leaf-id` -> independent gradients.
2. **Explicitly tied weights**: reusing the same `TagLeaf` in multiple sites shares the same `leaf-id` -> cotangents accumulate automatically.
3. **Higher-order AD & Siskind-Pearlmutter perturbation confusion**:
   - Nested traces with distinct tags (`ag.grad_tagged(..., "inner")` inside `ag.grad_tagged(..., "outer")`) isolate inner differentiation from outer variables.
   - Outer `backward` treats inner `TagLeaf` nodes as transparent identity ops so `grad(grad(f))` flows cleanly back to `x`.

Look at [`examples/ml/guide/guide_02_autograd.aln`](../examples/ml/guide/guide_02_autograd.aln) rendered verbatim as Python. Notice the renderer header: **`0 effectful`** (it compiles cleanly with `--caps none`):

```python
# Rendered directly via: ./build/alien-render --lang py examples/ml/guide/guide_02_autograd.aln
# [Alien pure view (python) | 5 fns, 0 structs | 0 effectful]
# (top boilerplate Alien runtime helper defs omitted; functions below are verbatim)

import ml.philox as philox
import ml.tensor as ten
import ml.ops as f
import ml.nn as nn
import ml.autograd as ag

# Builds a nested PyTree for a custom RMSNorm + SwiGLU MLP block.
def init_block(d_model, d_ff):
    return map_put(map_put({}, "norm", nn.init_rmsnorm(d_model)), "mlp", nn.init_swiglu(philox.rng_key(7, 1), d_model, d_ff))

# Pure forward pass: RMSNorm -> SwiGLU -> residual -> MSE loss.
def block_loss(params, x, target):
    mlp = params.get("mlp")
    h = nn.rmsnorm_fwd(params.get("norm"), 1.0e-5, x)
    out = f.t_add(x, nn.swiglu_fwd(mlp.get("w_gate"), mlp.get("w_up"), mlp.get("w_down"), h))
    diff = f.t_sub(out, target)
    return f.t_mean(f.t_mul(diff, diff), None, None)

# Evaluates a scalar Tensor purely in-process with zero runtime side effects.
def eval_scalar(t):
    return head(ten.tensor_to_list(ten.ml_eval_pure(t)))

# Verifies 1st-order PyTree AD, 2nd-order grad(grad(f)), tied weights, and nested TagLeaf isolation.
def main() -> str:
    params = init_block(4, 8)
    x = ten.tensor_from_f32_list([2, 4], [0.5, -0.2, 0.3, 0.8, -0.4, 0.6, -0.1, 0.2])
    target = ten.tensor_from_f32_list([2, 4], [0.2, 0.1, -0.3, 0.5, 0.1, 0.3, 0.2, -0.2])
    vg = ag.value_and_grad((lambda p: block_loss(p, x, target)), params)
    loss_val = eval_scalar(head(vg))
    g_norm = ten.tensor_to_list(ten.ml_eval_pure(tail(vg).get("norm")))
    g_down = ten.tensor_to_list(ten.ml_eval_pure(tail(vg).get("mlp").get("w_down")))
    w0 = ten.tensor_from_f64_list([2], [2.0, -1.0])
    three = ten.tensor_full([2], sym("f64"), 3.0)
    g_tied = ten.tensor_to_list(ten.ml_eval_pure(ag.grad((lambda w: f.t_sum(f.t_add(f.t_mul(w, w), f.t_mul(three, w)), None, None)), w0)))
    x0 = ten.tensor_full(None, sym("f64"), 2.5)
    d2x = eval_scalar(ag.grad_tagged((lambda z: ag.grad_tagged((lambda u: f.t_mul(f.t_mul(u, u), u)), z, "d1")), x0, "d2"))
    one = ten.tensor_full(None, sym("f64"), 1.0)
    sp = eval_scalar(ag.grad_tagged(
        (lambda a: f.t_mul(a, ag.grad_tagged((lambda b: f.t_mul(a, b)), one, "inner"))),
        one,
        "outer"
    ))
    if ((loss_val > 0.0) and
        al_num_eq(al_len(g_norm), 4) and
        al_num_eq(al_len(g_down), 32) and
        al_truthy(approx_eq(nth(0, g_tied), 7.0, 1.0e-9)) and
        al_truthy(approx_eq(nth(1, g_tied), 1.0, 1.0e-9)) and
        al_truthy(approx_eq(d2x, 15.0, 1.0e-9)) and
        al_truthy(approx_eq(sp, 2.0, 1.0e-9))):
        return ("loss=" + str(loss_val) + " d2(x^3)=" + str(d2x) + " nested_tag=" + str(sp) + " GUIDE_02_OK")
    else:
        raise RuntimeError("GUIDE_02_FAILED")
```

#### Real Observed Output (`guide_02_autograd.aln`)

```text
"loss=0.7584502100944519 d2(x^3)=15.0 nested_tag=2.0 GUIDE_02_OK"
```

---

## Track 2: For GPU Kernel Hackers

### 2.1 Custom Structured SIMT Kernels (`Alien-S-GPU`) Directly Next to Your Model

When you need a fused kernel that does not exist in `ops`, you do not switch to C++ or invoke an LLVM/MLIR toolchain. You write an **Alien-S-GPU** kernel as plain structured data right inside your Alien module:

- **Explicit memory & precision semantics**:
  - Global slices carry `(ptr u64, len i64)` with mandatory `i64` global indexing (no 32-bit overflow on large embeddings) and explicit `:smem` declarations.
  - Float ops use explicit `.rn` rounding (no silent `mul+add` contraction) and explicit approximate intrinsics (`rsqrt-approx`, `exp2-approx`, `log2-approx`).
- **Warp & block primitives**: `(tid-x/y/z)`, `(bid-x/y/z)`, `(bdim-x/y/z)`, `(warp-shfl-down val delta)` / `(warp-shfl-xor val mask)` (exact `0x1f` clamp semantics matched identically across PTX, SIMT, and C11), `(sync-threads)`, and `(atomic-add ...)`.
- **Non-poisoning fault model**:
  - In checked mode (default), out-of-bounds loads/stores or `INT_MIN / -1` atomically set `_err_flag = 1` (`red.global.or.b32`), suppress invalid writes, and return `0`/`0.0`.
  - Threads **continue to subsequent barriers** instead of emitting PTX `trap;`, which permanently poisons the CUDA primary context.

Here is a fused row `RMSNorm + Swish gate` kernel from [`examples/ml/guide/guide_03_custom_kernel.aln`](../examples/ml/guide/guide_03_custom_kernel.aln). Because Alien-S-GPU kernels are S-expression ASTs, they are concise to write and easy for `fuse.aln` to synthesize programmatically:

```lisp
;; Compact Alien-S-GPU kernel AST (from examples/ml/guide/guide_03_custom_kernel.aln)
(def swish-gate-row-kernel () -> any
  '(def-kernel swish-gate-row
     ((x (slice f32 global))
      (gate (slice f32 global))
      (out (slice f32 global mut))
      (rows i32)
      (cols i32)
      (eps f32))
     (:block (32 1 1)
      :smem ((ssq f32 32)))
     (let ((row i32 (bid-x)))
       (if (< row rows)
         (if (> cols 0)
           (let* ((tid i32 (tid-x))
                  (stride i64 (cast i64 (bdim-x)))
                  (cols64 i64 (cast i64 cols))
                  (base i64 (* (cast i64 row) cols64))
                  (log2e f32 1.4426950408889634)
                  (acc f32 0.0)
                  (c i64 (cast i64 tid)))
             (while (< c cols64)
               (let ((v f32 (at x (+ base c))))
                 (set! acc (fma v v acc)))
               (set! c (+ c stride)))
             (set! acc (+ acc (warp-shfl-down acc 16)))
             (set! acc (+ acc (warp-shfl-down acc 8)))
             (set! acc (+ acc (warp-shfl-down acc 4)))
             (set! acc (+ acc (warp-shfl-down acc 2)))
             (set! acc (+ acc (warp-shfl-down acc 1)))
             (shared-put! ssq tid acc)
             (sync-threads)
             (let ((inv-rms f32 (rsqrt-approx (+ (/ (shared-at ssq 0) (cast f32 cols)) eps)))
                   (j i64 (cast i64 tid)))
               (while (< j cols64)
                 (let* ((idx i64 (+ base j))
                        (xn f32 (* (at x idx) inv-rms))
                        (g f32 (at gate idx))
                        (sig f32 (/ 1.0 (+ 1.0 (exp2-approx (* (neg g) log2e))))))
                   (put! out idx (* xn (* g sig))))
                 (set! j (+ j stride))))))))))
```

And here is the driver pipeline in `guide_03_custom_kernel.aln` rendered verbatim as C++20 via `./build/alien-render --lang cpp --file examples/ml/guide/guide_03_custom_kernel.aln`:

- It parses the kernel, runs static uniformity verification, executes the deterministic race-checking SIMT simulator, emits PTX 7.0 (`sm_80`), parses & executes the exact emitted PTX in `ptx_interp`, and asserts **bit-for-bit IEEE-754 `f32` equality** between `ptx_interp` and `simt_sim`:

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file examples/ml/guide/guide_03_custom_kernel.aln
// [Alien pure view (cpp) | 4 fns, 0 structs | 0 effectful]
// (C++20 runtime header preamble & swish_gate_row_kernel AST omitted; functions below are verbatim)

// namespace bc = exp::ml::bin_codec  (import ml.bin_codec)
// namespace gpu = exp::ml::gpu_fe  (import ml.gpu_fe)
// namespace gv = exp::ml::gpu_verify  (import ml.gpu_verify)
// namespace sim = exp::ml::simt_sim  (import ml.simt_sim)
// namespace ptx = exp::ml::ptx_emit  (import ml.ptx_emit)
// namespace pi = exp::ml::ptx_interp  (import ml.ptx_interp)

/// Checks bit-for-bit IEEE-754 f32 equality between two output lists.
[[nodiscard]] AlVal f32_bits_equal(auto xs, auto ys) {
  if ((al_is_null(xs) && al_is_null(ys))) {
    return true;
  } else if ((al_is_null(xs) || al_is_null(ys))) {
    return nullptr;
  } else if ((bc::f32_to_bits(al_head(xs)) == bc::f32_to_bits(al_head(ys)))) {
    return f32_bits_equal(al_tail(xs), al_tail(ys));
  } else {
    return nullptr;
  }
}

/// Parses, verifies, SIMT-simulates, emits PTX 7.0 (sm_80), and checks bit-exact PTX == SIMT parity.
[[nodiscard]] std::string main_() {
  const auto k = unwrap("parse-kernel", gpu::parse_kernel(swish_gate_row_kernel()));
  const auto _verified = unwrap("verify-kernel", gv::verify_kernel(k));
  const auto x_buf = sim::buf_f32_from_list(sexp(1.0, -2.0, 3.0, 0.5, 0.25, 0.5, -1.0, 2.0));
  const auto g_buf = sim::buf_f32_from_list(sexp(0.5, 1.0, -0.5, 2.0, 1.5, -1.0, 0.0, 0.8));
  const auto out_buf = sim::buf_f32_make(8, 0.0);
  const auto grid = sexp(2, 1, 1);
  const auto args = al_list(
    sim::sim_arg_slice(al_sym("f32"), x_buf),
    sim::sim_arg_slice(al_sym("f32"), g_buf),
    sim::sim_arg_slice(al_sym("f32"), out_buf),
    sim::sim_arg_scalar(al_sym("i32"), 2),
    sim::sim_arg_scalar(al_sym("i32"), 4),
    sim::sim_arg_scalar(al_sym("f32"), 1.0e-5)
  );
  const auto sim_res = unwrap("sim-launch", sim::sim_launch(k, grid, args, 200000));
  const auto ptx_src = unwrap("emit-ptx", ptx::emit_ptx(k, al_sym("sm_80")));
  const auto _parsed = unwrap("ptx-parse", pi::ptx_parse(ptx_src));
  const auto ptx_res = unwrap("ptx-launch", pi::ptx_launch_for_kernel(ptx_src, k, grid, args, 200000));
  const auto sim_out = sim::buf_f32_to_list(al_get(al_head(al_tail(sim_res)), "out"));
  const auto ptx_out = sim::buf_f32_to_list(al_get(al_head(al_tail(ptx_res)), "out"));
  if (((al_head(sim_res) == 0) &&
    (al_head(ptx_res) == 0) &&
    al_truthy(f32_bits_equal(sim_out, ptx_out)))) {
    return al_cat("ptx_bytes=", al_str(al_len(ptx_src)), " out0=", al_str(al_head(sim_out)), " GUIDE_03_OK");
  } else {
    throw std::runtime_error(al_str("GUIDE_03_FAILED"));
  }
}
```

#### Real Observed Output & Genuine Generated PTX 7.0 (`swish_gate_row`)

Running `guide_03_custom_kernel.aln` produces:

```text
"ptx_bytes=6208 out0=0.1648932844400406 GUIDE_03_OK"
```

Here are verbatim excerpts of the **real PTX 7.0 (`sm_80`)** emitted by `ptx/emit-ptx` for `swish-gate-row` (showing the frozen `(ptr, len)` launch ABI, `.shared` array, non-trapping OOB `red.global.or.b32`, explicit `fma.rn.f32`, `shfl.sync.down.b32`, `bar.sync 0`, `rsqrt.approx.f32`, and `ex2.approx.f32`):

```ptx
.version 7.0
.target sm_80
.address_size 64

.visible .entry swish_gate_row(
    .param .u64 p_x_ptr,
    .param .u64 p_x_len,
    .param .u64 p_gate_ptr,
    .param .u64 p_gate_len,
    .param .u64 p_out_ptr,
    .param .u64 p_out_len,
    .param .s32 p_rows,
    .param .s32 p_cols,
    .param .f32 p_eps,
    .param .u64 p__err_flag
)
.maxntid 32, 1, 1
{
    .shared .align 8 .b8 smem_ssq[128];
    ...
L_2:
    setp.lt.s64 %p2, %rd8, %rd3;
    @!%p2 bra L_3;
    add.s64 %rd9, %rd6, %rd8;
    cvt.u64.s64 %rdu11, %rd9;
    setp.lt.s64 %p3, %rd9, 0;
    setp.ge.u64 %p4, %rdu11, %rdu2;
    or.pred %p5, %p3, %p4;
    @%p5 bra L_4;
    ...
    ld.global.f32 %f5, [%rdu13];
    bra L_5;
L_4:
    red.global.or.b32 [%rdu10], 1;
    mov.f32 %f5, 0f00000000;
L_5:
    mov.f32 %f6, %f5;
    fma.rn.f32 %f7, %f6, %f6, %f4;
    mov.f32 %f4, %f7;
    add.s64 %rd10, %rd8, %rd1;
    mov.s64 %rd8, %rd10;
    bra L_2;
L_3:
    mov.s32 %r8, 16;
    mov.b32 %rb0, %f4;
    cvt.u32.s32 %ru3, %r8;
    shfl.sync.down.b32 %rb1, %rb0, %ru3, 31, 0xffffffff;
    mov.b32 %f8, %rb1;
    add.rn.f32 %f9, %f4, %f8;
    ...
    st.shared.f32 [%ru11], %f4;
    bra L_7;
L_6:
    red.global.or.b32 [%rdu10], 1;
L_7:
    bar.sync 0;
    ...
    ld.shared.f32 %f18, [%ru15];
    ...
    cvt.rn.f32.s32 %f19, %r1;
    div.rn.f32 %f20, %f18, %f19;
    add.rn.f32 %f21, %f20, %f0;
    rsqrt.approx.f32 %f22, %f21;
    ...
    neg.f32 %f31, %f28;
    mul.rn.f32 %f32, %f31, %f2;
    ex2.approx.f32 %f33, %f32;
    add.rn.f32 %f34, %f30, %f33;
    div.rn.f32 %f35, %f29, %f34;
    ...
    st.global.f32 [%rdu22], %f38;
```

---

### 2.2 Static Uniformity Verification, `:alias` RMW Rules & Race Detection

Every kernel passes a 4-stage verification pipeline before it ever touches a GPU driver:

1. **Static Verifier & Bank Check** (`lib/ml/gpu_verify.aln`, `lib/ml/gpu_bank_check.aln`):
   - Control-dependence uniformity analysis rejects `sync-threads` or `warp-shfl-*` inside any divergent `if`/`while` or after a divergent exit.
   - Checks `cp.async` drain invariants, `block_size % 32 != 0` with warp shuffles, `.shared > 49152 B`, `i32` global indices, RO slice writes, cross-lane indexing on `:alias` in-place slices, and 32-bank shared-memory bounds + conflict degree.
2. **SIMT Race Simulator** (`lib/ml/simt_sim.aln`):
   - Tracks per-element `(write_epoch, writer, read_epoch, readers, atomic_used)` across barrier epochs on `.shared` and global buffers to catch intra-block and cross-block **`RAW`**, **`WAR`**, **`WAW`**, and **mixed atomic/non-atomic races**.
   - Dropping either `sync-threads` in `tiled_matmul_f32` fails immediately; also catches OOB faults and step-budget limits.
3. **PTX Semantic Parity** (`lib/ml/ptx_interp.aln`):
   - Parses and executes the exact emitted PTX text and checks **`ptx_interp(ptx_emit(ir)) == simt_sim(ir)` bit-for-bit**, certifying emitter faithfulness on NaNs, signed zeros, `.rn` rounding, and `0x1f` shuffle clamping.
4. **Real NVIDIA `ptxas` / `nvdisasm`** (`ptxas --gpu-name=sm_80` / `sm_90`):
   - Compiles emitted `.version 7.0` (`sm_80`) and `.version 7.8` (`sm_90`) PTX to real SASS with **0 errors and 0 bytes stack/register spills** (`FFMA`/`LDG`/`LDS`/`BAR`/`SHFL` verified via `nvdisasm`).

**In-place kernels and `:alias`:**

- By default, `KERNEL_LAUNCH` enforces strict byte-range non-overlap between every mutable slice and every other slice in a launch.
- Kernels that intentionally perform in-place updates (such as fused `AdamW`) declare `:alias ((ro-param mut-param) ...)`; `gpu_verify` then bars `ro-param` as a uniform source and statically enforces **same-index RMW** (every load from `ro-param` and store to `mut-param` must use the identical SSA index value).

---

### 2.3 Automatic Graph Fusion: 13x Launch Reduction, Up to 4.73x Speedup

Because Alien-ML models are pure computation DAGs and Alien-S-GPU kernels are plain S-expression data, `fuse.aln` automatically lowers static-shape subgraphs into verified Alien-S-GPU kernels with zero external compiler dependencies:

1. **Maximal pointwise + broadcast chains**: collapses elementwise/broadcast/cast graphs into a single 1D kernel.
2. **1-pass and 2-pass innermost-row reductions + prologue/epilogue**: synthesizes shared-memory + warp-shuffle kernels for `RMSNorm`, `LayerNorm`, `Softmax`, and `CrossEntropy` across arbitrary row widths (`D < 32` and `D > block_size`).
3. **GEMM boundaries & collective barriers**: routes `matmul`/`bmm` to `cuBLAS` (on CUDA) or blocked C11 (on CPU), and **never** fuses or reorders across distributed collective token edges.

Look at [`examples/ml/guide/guide_04_fusion.aln`](../examples/ml/guide/guide_04_fusion.aln) rendered verbatim as C++20 via `./build/alien-render --lang cpp --file examples/ml/guide/guide_04_fusion.aln`:

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file examples/ml/guide/guide_04_fusion.aln
// (C++20 runtime header preamble & sequence helpers omitted; functions below are verbatim)

// namespace strx = exp::str  (import str)
// namespace ten = exp::ml::tensor  (import ml.tensor)
// namespace f = exp::ml::ops  (import ml.ops)
// namespace fuse = exp::ml::fuse  (import ml.fuse)
// namespace fuse_rt = exp::ml::fuse_rt  (import ml.fuse_rt)
// namespace ptx = exp::ml::ptx_emit  (import ml.ptx_emit)
// namespace rt = exp::ml::runtime  (import ml.runtime)
// namespace xrt = exp::ml::exec_rt  (import ml.exec_rt)

/// Transformer residual block: RMSNorm(x, w) + bias -> GELU -> + residual.
[[nodiscard]] AlVal residual_block(auto ins) {
  const auto x = al_nth(0, ins);
  const auto w = al_nth(1, ins);
  const auto bias = al_nth(2, ins);
  const auto h = f::t_rmsnorm(x, w, 1.0e-5);
  const auto act = f::t_gelu(f::t_add(h, bias));
  return f::t_add(act, x);
}

/// Compiles the residual block, compares fused vs eager outputs, and prints generated PTX.
/* effects: (!io !fs !fs-ro !net !exec !try !dyn) */
[[nodiscard]] int64_t main_() {
  const auto rt_bin = unwrap("build-rt", rt::rt_build_daemon(".", nullptr));
  const auto sess = unwrap("rt-start", rt::rt_start(rt_bin, "auto"));
  const auto specs = al_list(
    al_list("x", al_sym("f32"), sexp(4, 16)),
    al_list("w", al_sym("f32"), sexp(16)),
    al_list("bias", al_sym("f32"), sexp(16))
  );
  const auto cg = unwrap(
    "ml-compile-plan",
    fuse_rt::ml_compile_plan(sess, "transformer_block", 1, residual_block, specs, nullptr)
  );
  const auto plan = fuse_rt::compiled_graph_plan(cg);
  const auto unfused = fuse::fusedplan_unfused_ops(plan);
  const auto launches = fuse::fusedplan_fused_launches(plan);
  const auto kernels = fuse::fusedplan_fused_kernels(plan);
  const auto _log1 = al_print(al_cat("unfused_ops=", al_str(unfused), " fused_launches=", al_str(launches), " fused_kernels=", al_str(al_len(kernels))));
  const auto x = unwrap(
    "up-x",
    xrt::ml_upload_tensor_bang(
      sess,
      ten::tensor_from_f32_list(sexp(4, 16), make_seq(0, 64, -0.5, 0.02, nullptr))
    )
  );
  const auto w = unwrap(
    "up-w",
    xrt::ml_upload_tensor_bang(
      sess,
      ten::tensor_from_f32_list(sexp(16), make_seq(0, 16, 0.8, 0.03, nullptr))
    )
  );
  const auto b = unwrap(
    "up-b",
    xrt::ml_upload_tensor_bang(
      sess,
      ten::tensor_from_f32_list(sexp(16), make_seq(0, 16, -0.1, 0.01, nullptr))
    )
  );
  const auto inputs = al_list(x, w, b);
  const auto fused_out = al_head(unwrap("ml-exec-compiled!", fuse_rt::ml_exec_compiled_bang(sess, cg, inputs, nullptr)));
  const auto eager_out = al_head(unwrap("ml-run!", xrt::ml_run_bang(sess, al_list(residual_block(inputs)), nullptr)));
  const auto fused_vals = unwrap("dl-fused", xrt::ml_to_host_list_bang(sess, fused_out));
  const auto eager_vals = unwrap("dl-eager", xrt::ml_to_host_list_bang(sess, eager_out));
  const auto first_gir = al_head(al_tail(al_head(kernels)));
  const auto ptx_src = unwrap("emit-ptx", ptx::emit_ptx(first_gir, al_sym("sm_80")));
  const auto _log2 = al_print(al_cat("--- PTX snippet (sm_80) ---\n", head_lines(ptx_src, 12)));
  const auto _fc = fuse_rt::ml_free_compiled_bang(sess, cg);
  const auto _f1 = rt::rt_free(sess, ten::tensor_rt_handle(fused_out));
  const auto _f2 = rt::rt_free(sess, ten::tensor_rt_handle(eager_out));
  const auto _f3 = rt::rt_free(sess, ten::tensor_rt_handle(x));
  const auto _f4 = rt::rt_free(sess, ten::tensor_rt_handle(w));
  const auto _f5 = rt::rt_free(sess, ten::tensor_rt_handle(b));
  const auto _stop = rt::rt_stop(sess);
  if (((launches < unfused) &&
    (al_len(kernels) >= 1) &&
    al_truthy(allclose(fused_vals, eager_vals, 0.0001)))) {
    (void)(al_print("GUIDE_04_OK"));
    return 0;
  } else {
    throw std::runtime_error(al_str("GUIDE_04_FAILED"));
  }
}
```

#### Real Observed Output (`guide_04_fusion.aln`) & Fusion Benchmark (`m3b_fuse_test.aln`)

```text
unfused_ops=17 fused_launches=2 fused_kernels=2
--- PTX snippet (sm_80) ---
.version 7.0
.target sm_80
.address_size 64

.visible .entry fused_rmsnorm_0(
    .param .u64 p_x_ptr,
    .param .u64 p_x_len,
    .param .u64 p_w_ptr,
    .param .u64 p_w_len,
    .param .u64 p_out_ptr,
    .param .u64 p_out_len,
    .param .s32 p_rows,
GUIDE_04_OK
```

Measured fusion results (`cpu-rt`):

- **`bias + gelu + residual` (`tests/ml/m3b_fuse_test.aln`)**:
  - `13` unfused ops -> `1` fused launch (**13.0x** launch reduction).
  - Wall-time speedup: **3.66x - 4.73x** (up to **4.73x** peak; `3.66x` under load).
- **`RMSNorm(x, w) + bias -> GELU -> + residual` (`guide_04_fusion.aln`)**:
  - `17` unfused ops -> `2` fused launches (**8.5x** launch reduction).
  - Matches eager within `1e-4` and emits 2 verified PTX 7.0 kernels.

---

### 2.4 Portable CPU/CUDA Execution, `cuBLAS` Fast Path & `with-ml-epoch`

The exact same Alien-S-GPU kernel compiles seamlessly to either:

- **CUDA (`sm_80` / `sm_90`)**:
  - `rt/rt-kernel-load` selects the PTX target for the session and loads the module via `cuModuleLoadDataEx`; kernel launches and `cuBLAS` GEMM/BMM run on the session's CUDA stream.
  - The daemon enables `cuBLAS` only if `cublasSetMathMode` is present and sets `CUBLAS_PEDANTIC_MATH`; otherwise it destroys the handle, unloads `libcublas`, and uses generated PTX for supported GEMM/BMM.
- **Compiled C11 CPU**: `cpu_emit.aln` lowers uniform regions outside work-item loops, splits at every `sync-threads` and `warp-shfl-*`, compiles with `-std=c11 -O3 -ffp-contract=off -fno-fast-math`, caches `.so` artifacts under a SHA-256-verified `0700` directory, and parallelizes blocks across a fixed pthread pool.

Look at [`examples/ml/guide/guide_06_cuda_gpu.aln`](../examples/ml/guide/guide_06_cuda_gpu.aln) (`scaled-residual` in compact Alien S-expr).

Below it is the verbatim C++20 rendering (`./build/alien-render --lang cpp --file examples/ml/guide/guide_06_cuda_gpu.aln`) showing portable launch and `with-ml-epoch` leak-free scoping:

```lisp
;; Compact Alien-S-GPU kernel (from examples/ml/guide/guide_06_cuda_gpu.aln)
(def axpy-kernel () -> any
  '(def-kernel scaled-residual
     ((alpha f32)
      (x (slice f32 global))
      (y (slice f32 global))
      (out (slice f32 global mut))
      (n i32))
     (:block (32 1 1))
     (let* ((idx i64 (+ (* (cast i64 (bid-x)) (cast i64 (bdim-x))) (cast i64 (tid-x))))
            (n64 i64 (cast i64 n)))
       (if (< idx n64)
         (put! out idx (fma alpha (at x idx) (at y idx)))))))
```

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file examples/ml/guide/guide_06_cuda_gpu.aln
// (C++20 runtime header preamble & axpy_kernel AST omitted; functions below are verbatim)

// namespace strx = exp::str  (import str)
// namespace ten = exp::ml::tensor  (import ml.tensor)
// namespace gpu = exp::ml::gpu_fe  (import ml.gpu_fe)
// namespace gv = exp::ml::gpu_verify  (import ml.gpu_verify)
// namespace sim = exp::ml::simt_sim  (import ml.simt_sim)
// namespace rt = exp::ml::runtime  (import ml.runtime)
// namespace xrt = exp::ml::exec_rt  (import ml.exec_rt)

/// Uploads inputs, launches the compiled kernel on sess, and downloads outputs.
/* effects: (!io !fs !fs-ro !net !try) */
[[nodiscard]] AlVal run_axpy_step_bang(auto sess, auto kid, auto alpha, auto x_vals, auto y_vals, auto n) {
  const auto tx = unwrap(
    "up-x",
    xrt::ml_upload_tensor_bang(sess, ten::tensor_from_f32_list(sexp(8), x_vals))
  );
  const auto ty = unwrap(
    "up-y",
    xrt::ml_upload_tensor_bang(sess, ten::tensor_from_f32_list(sexp(8), y_vals))
  );
  const auto ho = unwrap("fill-o", rt::rt_fill(sess, "f32", n, 0.0));
  const auto args = al_list(
    al_list(al_sym("s"), al_sym("f32"), alpha),
    al_list(al_sym("r"), al_sym("f32"), ten::tensor_rt_handle(tx)),
    al_list(al_sym("r"), al_sym("f32"), ten::tensor_rt_handle(ty)),
    al_list(al_sym("w"), al_sym("f32"), ho),
    al_list(al_sym("s"), al_sym("i32"), n)
  );
  const auto ef = unwrap(
    "launch",
    rt::rt_kernel_launch(sess, kid, sexp(1, 1, 1), sexp(32, 1, 1), true, args)
  );
  const auto to = ten::tensor_from_rt_handle(ho, al_sym("f32"), sexp(8));
  const auto vals = unwrap("dl-o", xrt::ml_to_host_list_bang(sess, to));
  if ((ef == 0)) {
    return vals;
  } else {
    throw std::runtime_error(al_str("kernel fault"));
  }
}

/// Launches a verified custom kernel on CPU or CUDA inside with-ml-epoch and verifies parity.
/* effects: (!io !fs !fs-ro !net !exec !try !dyn) */
[[nodiscard]] int64_t main_() {
  const auto backend_req = pick_backend(al_tail(sys_argv()));
  const auto rt_bin = unwrap("build-rt", rt::rt_build_daemon(".", nullptr));
  const auto sess = unwrap("rt-start", rt::rt_start(rt_bin, backend_req));
  const auto k = unwrap("parse-kernel", gpu::parse_kernel(axpy_kernel()));
  const auto _verified = unwrap("verify-kernel", gv::verify_kernel(k));
  const auto kid = unwrap("rt-kernel-load", rt::rt_kernel_load(sess, k));
  const auto x_vals = sexp(1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0);
  const auto y_vals = sexp(0.5, -1.0, 1.5, -2.0, 2.5, -3.0, 3.5, -4.0);
  const auto n = 8;
  const auto alpha = 2.5;
  const auto rt_out = unwrap(
    "with-ml-epoch",
    rt::with_ml_epoch(
      sess,
      [&]() -> AlVal {
        return run_axpy_step_bang(sess, kid, alpha, x_vals, y_vals, n);
      },
      [&](auto _res) -> AlVal {
        return nullptr;
      }
    )
  );
  const auto info = unwrap("rt-info", rt::rt_info(sess));
  const auto active = strx::parse_int_strict(al_get(info, "active_handles"));
  const auto _log = al_print(al_cat("backend=", al_get(info, "backend"), " active_handles=", al_get(info, "active_handles"), " cuda_reuses=", al_get(info, "cuda_reuses")));
  const auto sim_args = al_list(
    sim::sim_arg_scalar(al_sym("f32"), alpha),
    sim::sim_arg_slice(al_sym("f32"), sim::buf_f32_from_list(x_vals)),
    sim::sim_arg_slice(al_sym("f32"), sim::buf_f32_from_list(y_vals)),
    sim::sim_arg_slice(al_sym("f32"), sim::buf_f32_make(n, 0.0)),
    sim::sim_arg_scalar(al_sym("i32"), n)
  );
  const auto sim_res = unwrap("sim-launch", sim::sim_launch(k, sexp(1, 1, 1), sim_args, 100000));
  const auto sim_out = sim::buf_f32_to_list(al_get(al_head(al_tail(sim_res)), "out"));
  const auto _stop = rt::rt_stop(sess);
  if (((active == 0) && al_truthy(allclose(rt_out, sim_out, 1.0e-6)))) {
    (void)(al_print("GUIDE_06_OK"));
    return 0;
  } else {
    throw std::runtime_error(al_str("GUIDE_06_FAILED"));
  }
}
```

#### Real Observed Output (`guide_06_cuda_gpu.aln`)

```text
backend=cpu active_handles=0 cuda_reuses=0
GUIDE_06_OK
```

Notice `active_handles=0`: no handles existed before the example entered the epoch, and it exports none. `rt/with-ml-epoch` retires non-exported handles created by its body; it does not retire handles from outer epochs. On CUDA, reusable buffers go back to the session's stream-ordered pool.

### 2.5 CUDA Graph Capture and Replay (`ml.cuda_graph`)

`cg-begin!` / `cg-end!` / `cg-run!` / `cg-free!` wrap the daemon's `CGRAPH_*` verbs: work issued between `cg-begin!` and `cg-end!` is recorded (not executed) and replayed by each `cg-run!`. The capture contract:

- **Pool & mid-capture allocation**: an allocation that misses the session pool may `cuMemAlloc` mid-capture (the daemon switches its thread to relaxed capture mode). `cg-end!` returns an opaque, non-reused graph ID and transfers the scratch pool plus buffers freed mid-capture to the graph until `cg-free!`.
- **Lifetime safety**: keep every tensor live at `cg-end!` alive until the last replay; freeing one causes `cg-run!` to refuse with `ERR_STALE_HANDLE`, so replays never overwrite reused memory.
- **Forbidden mid-capture calls (abort capture & leave session usable)**:
  - Failing mid-capture appends `(CUDA Graph capture aborted)` and causes the next `cg-end!` to report `no active CUDA Graph capture`.
  - Rejected ops (`ERR_INVALID_ARG` / `ERR_UNSUPPORTED`): `SYNC`, `DIST_*`, and `UNIQUE_CONSECUTIVE`.
  - Rejected ops (`ERR_CAPTURE`): checked kernel launches, `DOWNLOAD`/`DOWNLOAD_INLINE`, bulk transfers (`UPLOAD_MULTI`, `UPLOAD_MULTI_INTO`, `DOWNLOAD_MULTI` and shared variants), host-copy `FILL` patterns, `PLAN_FREE` of a graph-owning plan, and uploads too large for memset nodes (`> 1 KiB`, or `> 256 B` unaligned).
  - Binary SHM upload/download frames follow the same rules, and malformed text requests (oversized, NUL, CR, or embedded LF) also abort capture. Upload such data before `cg-begin!`; `CGRAPH_FREE` of another graph is allowed mid-capture.
- **Bulk host/device transfers (`ml.runtime_bulk`)**:
  - Build `BulkTensor`s via `(make-bulktensor dtype numel raw-bytes)`; `rt-upload-multi-bytes` returns handles in input order, `rt-upload-multi-into` updates distinct matching handles, and `rt-download-multi-bytes` returns immutable `BulkView` slices that outlive the next RPC.
  - On Linux, `rt-with-download-multi-arena` passes read-only `ArenaView`s to a callback without copying into the Alien heap (`arena-read-bytes` copies windows; finish reads before returning and issue no bulk call from the callback).
  - Use the owned API to retain bytes or on hosts without the arena; see the [bulk wire protocol](ML.md#52-complete-frozen-v1-wire-protocol-ascii-line-control--private-blob-data-plane).
- **Batches & plans**: `BATCH_RUN` and `PLAN_RUN` are recorded without their commit synchronization.
- **CUDA RecSys kernels & graph recording**:
  - Direct verbs and plans run and record `TBE_FWD` (`f32`/`bf16`/`f16`), `TBE_BWD_ADAGRAD` (in-place, round-to-nearest), `TBE_QUANT_FWD` (`INT8`/`INT4`, packed on host via `TBE_QUANT_PACK`), `INTERACT_DOT_FWD` / `INTERACT_DOT_BWD`, `GEMM_EPI`, `HSTU_ATTN_FWD` / `HSTU_ATTN_BWD` (`D <= 256`), and device-side `PADDED_TO_JAGGED`.
  - Kernels never read offsets or indices on the host, so malformed bags, sequences, or out-of-range indices contribute nothing instead of raising CPU `ERR_RANGE`.
  - `TBE_BWD_ADAGRAD` sizes row scratch for at most `min(numel(indices), rows)` distinct rows (overlapping bags cap updates and active-row output at that bound). Plans updating plan inputs (`p:`) or using stochastic rounding stay eager; persistent scratch re-zeroes if `numel(indices)` shifts gradient rows.
  - CUDA `ml-run!` and `ml-plan-compile!` lower RecSys tensor ops (`t-embedding-bag`/backward, `t-rowwise-adagrad-state`/`-param`, `t-jagged-to-padded`, `t-padded-to-jagged`, `t-argsort`, `t-bucketize`, `t-tbe-fwd`, `t-dot-interact`/backward, `t-hstu-attn-bwd`) to device verbs.
  - `t-hstu-attn` uses cuBLAS for uniform known offsets and `HSTU_ATTN_FWD` for jagged or plan-input offsets. Unsupported dtypes (e.g., `f64` table, non-innermost argsort) fail at lowering with the requirement (`tests/ml/m12_recsys_bug_c5_test.aln`).
  - Coverage: `tests/ml/m12_gpu_plan_recsys_test.aln`, `tests/ml/m12_gpu_plan_tbe_scratch_test.aln`, and `bench/ml/bench_gpu_recsys_plan.aln`.
- **Plan auto-capture (`ALIEN_ML_PLAN_CGRAPH=1`)**:
  - `PLAN_RUN` captures a static plan into its own graph on first use and replays it afterwards; inside a `cg-begin!` capture it runs eagerly and records into the caller's graph.
  - A failed capture reruns eagerly and keeps the plan eager; a failure after capture succeeds (launch or output copy) is reported directly so the plan never runs twice.

The mock driver in `ext/ml/mock_libcuda.c` models these rules (recorded nodes, replay, capture modes, and capture invalidation on forbidden calls), and `tests/ml/m9_cgraph_ptx_audit_test.aln` exercises them.

### Compiled sparse updates (`ml-compile-fast-tbe!`)

On CUDA, [`ml.fuse_rt`](../lib/ml/fuse_rt.aln) exposes `ml-compile-fast-tbe!` to compile a graph and append one in-place, round-to-nearest `TBE_BWD_ADAGRAD` update:

- A `TbeUpdate` from [`ml.cuda_fuse_recsys`](../lib/ml/cuda_fuse_recsys.aln) names the pooled-gradient output and sparse metadata inputs by zero-based position, plus optimizer scalars and pooling mode.
- Pass the resident table and `f32` accumulator handles at compile time, and pass resident inputs (including the original table tensor in its input position) on each `ml-exec-compiled!` call; neither state handle may be aliased, replaced, or donated.
- Each successful run returns the pre-update graph outputs; free the compiled plan before releasing its persistent state handles.

### Weight-only FP8 for RecSys (`ml.fp8`)

[`ml.fp8`](../lib/ml/fp8.aln) packs an FP32 table or projection into E4M3FN bytes `[rows, cols]` plus one FP32 scale per row (`rows * (cols + 4)` bytes, approaching 4× smaller than FP32 and 2× smaller than BF16):

- **APIs & wire token**: call `fp8/rt-pack` once, then `fp8/rt-tbe-fwd` (sum or mean pooling) or `fp8/rt-qgemm` (`A[M,K] @ W[N,K]^T`, FP32/BF16 activations -> FP32 output); `fp8/qgemm-plan-line` and `fp8/tbe-plan-line` emit `PLAN_CREATE` ops. Wire token: `fp8` (aliases `e4m3`, `e4m3fn`).
- **Numerics**: rounds ties to even, preserves signed zero and NaN, and saturates to ±448 (including infinities). By default, all devices dequantize weights and accumulate in FP32 without converting activations to FP8 (CPU and portable CUDA can differ in reduction order).
- **Opt-in `sm_89+` native FP8 tensor cores (`ALIEN_ML_FP8_NATIVE=1`)**:
  - Uses native PTX or a workspace-free cuBLASLt algorithm for aligned QGEMM shapes; requires activations to round-trip exactly and excludes subnormals, non-finites, and extreme scales.
  - Failed guards fall back to weight-only FP32 accumulation without a host readback during graph replay (though Lt qualification/speculative matmul can still cost time). Tensor cores may use reduced internal accumulation precision even with FP32 output, so keep the default path for strict FP32 accumulation.
  - `ALIEN_ML_FP8_LT=0` or `ALIEN_ML_NO_CUBLASLT_GEMM=1` disables FP8 Lt (not native PTX); drivers unable to load the native module use portable PTX.
- **Verification & benchmarking**:
  - Run the `fp8` section of [`tests/ml/run_ml_tests.aln`](../tests/ml/run_ml_tests.aln) (set `ALIEN_ML_FP8_GPU=1` on an exclusive GPU for live CUDA with graph capture; the `cuda` section always requires live FP8).
  - Add `ALIEN_ML_FP8_NATIVE=1` on `sm_89+` to certify tensor-core arithmetic against a binary64 reference on 16×32×1024 dots (`< 0.1%` native, `< 0.001%` portable; physical hardware required). Set `ALIEN_ML_FP8_LT=1` (Lt opt-out unset) to require cuBLASLt; `INFO` reports `fp8_qgemm=portable|native`.
  - [`bench/ml/bench_fp8_recsys.aln`](../bench/ml/bench_fp8_recsys.aln) measures weight bytes, eager RPC latency (median/p95 of 100 calls per fresh daemon + `FP32/recheck` drift check), and error vs FP32 (`ALIEN_ML_FP8_GPU=1` includes CUDA).

### 2.6 Apple Silicon Metal GPU Sessions (`ml.metal_rt`)

`alien_ml_rt --device metal` (also `metal:0` or `--backend metal`) opens the Metal backend in [`ext/ml/rt_metal_ops.m`](../ext/ml/rt_metal_ops.m), wired into the daemon by [`ext/ml/rt_metal_dispatch.h`](../ext/ml/rt_metal_dispatch.h):

- Every tensor of a Metal session is a shared-storage `MTLBuffer` whose CPU view backs the slot, so uploads, downloads, `FILL` and all host verbs work in place, and the generic `GEMM` / `CAST` (f32, f16) verbs run on the GPU.
- Destination-passing `MTL_*` verbs run on Metal and on `--device cpu` via an FP32 host reference so one client can compare both backends:
  - `GEMM`, `GEMV`, `Q8_0_GEMV`, `Q4_G32_GEMV`, `RMSNORM`, `ROPE` (position offset), `SOFTMAX`, `SWIGLU`, `SDPA` (strided `[Hkv, Skcap, D]` KV cache), `ADD`, `EMBED`, `CAST`, `COPY`, `SIMDGROUP`, `INFO`.
- FP32 and FP16 GEMM use 64x64 `simdgroup_matrix` tiles (FP32 accumulators) when `M`, `N` and `K` are at least 16 on Apple7+ or Mac2 GPUs, and the 16x16 kernels otherwise (`ALIEN_METAL_NO_SIMDGROUP=1` or `MTL_SIMDGROUP 0` forces the fallback).
- Without Metal, the daemon prints `ERR_NO_METAL <reason>` and exits with status 3 before creating a session; `mtl-open` returns `(err . "ERR_NO_METAL: ...")`.

[`lib/ml/metal_rt.aln`](../lib/ml/metal_rt.aln) wraps the verbs and runs a Llama-style decoder (`llama-load!`, `llama-forward!`, `llama-generate!`) with FP32, FP16, Q8_0 or Q4_G32 weights:

- **Upload & failure safety**: only token ids are uploaded and only final logits are downloaded per step; `make-llamaweights` / `make-llamalayerw` build custom models.
  - `llama-load!` validates config/tensor lengths first and uploads inside a runtime epoch so partial failures (OOM, full slot table, NaN/Inf weights) return `(err . msg)` and free everything.
- **Cross-platform builds**: [`ext/ml/rt_common.h`](../ext/ml/rt_common.h) guards Linux-only APIs (`futex`, `prctl(PR_SET_PDEATHSIG)`, `accept4`/`SOCK_CLOEXEC`, `posix_fallocate`) behind `__linux__`.
  - Darwin uses POSIX equivalents (mutex/condvar pool, polling SHM ring, `getppid()` watchdog, `fcntl(FD_CLOEXEC)` + `SO_NOSIGPIPE`).
  - `ml.runtime` compiles `rt_metal_ops.m` with sanitizer flags on Darwin and fails loudly on errors.
- **Test suites**:
  - [`tests/ml/m13_metal_ml_rt_test.aln`](../tests/ml/m13_metal_ml_rt_test.aln) checks a 2-layer model (16-tok prefill + 8 decode steps) against pure Alien (plus Metal vs CPU on macOS and simulated Darwin compiles on Linux).
  - [`tests/ml/m13_metal_msl_emu_test.aln`](../tests/ml/m13_metal_msl_emu_test.aln) runs all 18 MSL kernels (including `simdgroup_matrix` GEMMs, denormals and FTZ) on a CPU emulator against FP64 or bit-exact references.

---

### 2.7 Vulkan Compute Sessions

`make ml-runtime` builds `ext/ml/build/alien-ml-rt` and `ext/ml/build/libalien_ml_rt.so` with no SDK or link-time Vulkan library (only a runtime Vulkan 1.1 loader and compute-capable device, including software ICDs like Lavapipe for explicit requests):

- **Selection & fallback**: start with `--device vulkan` (`vulkan:0`), `rt-start` with `"vulkan"` in `ml.runtime`, or `rtf-start` with `"vulkan"` in `ml.runtime_ffi` (missing backend returns `ERR_NO_VULKAN UNAVAILABLE`; `READY`/`INFO` report backend).
  - `auto` prefers CUDA, then (outside macOS, without an explicit CUDA ordinal or deterministic mode) tries integrated/discrete Vulkan GPUs before CPU; macOS `auto` skips Vulkan (`vulkan` or Metal must be explicit); automatic Vulkan can fall back to CPU on generic GEMM staging failure.
- **Accelerated ops & SPIR-V**: the [Vulkan adapter](../ext/ml/rt_vulkan_dispatch.h) stages active slices per synchronous dispatch across **15** SDK-free SPIR-V 1.0 compute kernels (pure Vulkan 1.1 core with GLSL.std.450 `PackHalf2x16`/`UnpackHalf2x16`, zero optional extensions):
  - **Daemon-wired verbs (`--device vulkan`, 14 kernels)**:
    - Core ops: `ADD`, `SWIGLU`, `RMSNORM`, `SOFTMAX`, `ROPE`, `GEMM`, `GEMV`, `Q8_0_GEMV`, `Q4_G32_GEMV`, `SDPA` causal GQA, and bounds-checked `EMBED`.
    - Cast & copy ops: `MTL_CAST` (`rt_vulkan_cast_f32_to_f16`, `rt_vulkan_cast_f16_to_f32` with odd-`n` sentinel safety; `PackHalf2x16` follows IEEE-754 RNE on conforming drivers while mobile drivers may flush subnormals) and `MTL_COPY` 3D strided FP32 copy (`rt_vulkan_copy_strided_f32`, 1-to-1 `RtMetalCopy3D` parity for KV-cache scatter/gather).
  - **Direct C API (`rt_vulkan_ops.h` / `rt_vulkan_dispatch.h`, 15th kernel)**: batched quantized prefill GEMM (`rt_vulkan_q4_g32_gemm`, `RT_VK_Q4_GEMM`), bit-for-bit identical to `rt_vulkan_q4_g32_gemv` at `M = 1`.
  - **SPIR-V emission & validation**: all 15 kernels are emitted in C by [`rt_vulkan_spirv.h`](../ext/ml/rt_vulkan_spirv.h) and verified by `spirv-val --target-env vulkan1.1`, the SPIR-V reference interpreter, and live ICDs.
  - **Test suites**: [`tests/ml/m13_vulkan_ml_test.aln`](../tests/ml/m13_vulkan_ml_test.aln), [`tests/multi_target/p10_mt_apple_android_ml_test.aln`](../tests/multi_target/p10_mt_apple_android_ml_test.aln), and [`tests/multi_target/p11_mt_gpu_fp16_wasm_test.aln`](../tests/multi_target/p11_mt_gpu_fp16_wasm_test.aln).
  - DLPack exports reference CPU memory (not Vulkan handles) and can outlive the session; inspect `vulkan_dispatches`, `vulkan_active_handles`, and `vulkan_live_bytes` in `INFO`.
- **Verification**: run `make test-ml-vulkan` on Linux (strict builds, no-ICD behavior, FP64 reference parity); set `ALIEN_ML_AARCH64_SYSROOT` to also cross-compile Linux AArch64 runtime objects.

### 2.8 Native Alien-ML Bindings

Build with `make ml-runtime` and link Alien programs against `libalien_ml_rt`.

- [In-process plans](../lib/ml/runtime_ffi.aln) and [batched transfers](../lib/ml/rt_ffi_gpu.aln)
  accept up to 4,096 handles per input, donation, or output array.
- [Jagged Tensor Core calls](../lib/ml/cuda_jagged_attn.aln) expose full and causal softmax and
  HSTU SiLU attention, forward and backward, plus jagged-dense BMM. In-process callers use
  `rtf-jagged-attn-fwd!`, `rtf-jagged-attn-bwd!`, and `rtf-jagged-bmm!`. FP8 tensors carry
  `u8` storage and an explicit format tag; the calls complete eagerly and reject graph capture.
- [NCCL overlap](../lib/ml/rt_ffi_gpu.aln) uses `ffi-gpu-event-record!` after a gradient bucket is
  ready, `ffi-gpu-nccl-allreduce-async!` on the communication stream, and
  `ffi-gpu-stream-wait-event!` before the optimizer reads the reduced bucket. Submit in the same
  order on every rank; keep input and output handles live through completion. The RPC transport
  conservatively joins pending `RT_FFI_PLAN_ASYNC` replays on entry.
- [Native optimizers](../lib/ml/cuda_optim_ffi.aln) expose AdamClippy V3, distributed Shampoo,
  and indexed RowwiseAdagrad with session tensor handles. These bindings finish CUDA updates
  on the active stream before returning. Create Shampoo state for the local
  rank and destroy it when finished; the runtime also releases it on session teardown.
- [Checkpoint conversion](../tools/aln/aln_ckpt_tool.aln) accepts legacy tight split manifests
  and 256-byte-aligned `byte_offset` / `nbytes` manifests with lowercase dtype names.
  `to-safetensors` writes only the specified tensor bytes, not the padding.

---

## Track 3: For Distributed Systems Engineers

### 3.1 Why Distributed ML Fails in Practice (and How Alien-ML Fixes It)

Distributed training failures rarely look like clean exceptions; they look like 64 GPUs idling at 100% power until a 30-minute NCCL watchdog fires, silent parameter divergence across ranks, or corrupted optimizer states after a partial failure. Alien-ML addresses each failure mode structurally:

- **Silent collective deadlock** *(e.g. rank 0 calls `allreduce([4])` while rank 1 calls `allreduce([5])` or skips an op)*:
  - **Preflight schedule agreement**: peers exchange `(pg-id, seq-num, op, shape, dtype)` on the control ring before transferring data and abort immediately with `ERR_DIST_SCHEDULE_MISMATCH`.
- **Unbounded hang on dead peer**:
  - Every socket `poll()` and collective wait carries a bounded `timeout-ms`; peer drops or timeouts fail closed (`ERR_DIST_TIMEOUT` / `ERR_DIST_PEER_CLOSED`) and invalidate the process group (`ERR_DIST_GROUP_ABORTED`) for clean checkpoint restart.
- **Non-deterministic reduction order across ranks**:
  - PyTree maps traverse keys in **canonical lexicographic order**, unused parameters contribute deterministic zero tensors, and effect-typed collectives (`!ml-dist`) thread explicit `(pg-id, seq-num, dist-token, phase)` edges that `graph.aln` and `fuse.aln` never CSE, reorder, or dead-code prune.
- **Local-user traffic injection on shared hosts**:
  - Daemon-owned TCP rings verify `(pg-id, rank, auth-token)` on every peer connection (`ERR_DIST_AUTH` on mismatch); local RPC runs over a `0600` `AF_UNIX` socket inside a `0700` `flock`-guarded session directory.
- **Memory leaks or half-updated state on partial failure**:
  - Inside `BATCH_RUN`, ops write to provisional allocations or validated `:donate` slots; pre-overwrite errors roll back cleanly, while post-overwrite or async CUDA errors poison the session (`ERR_SESSION_POISONED`) to prevent double-stepping an optimizer.

---

### 3.2 DDP, ZeRO-1, 1D Tensor Parallel & Deadlock Safety (`guide_05_distributed.aln`)

[`examples/ml/guide/guide_05_distributed.aln`](../examples/ml/guide/guide_05_distributed.aln) spawns two real worker OS processes over the authenticated TCP ring and runs four distributed workloads back-to-back in one script:

1. **DDP token-weighted gradient sync** (`dist.ddp_sync_grads_bang`): sums gradients and valid tokens across ranks and divides once by the global valid-token count.
2. **ZeRO-1 sharded AdamW** (`dist.zero1_init_bang` + `dist.zero1_step_bang`): shards optimizer moments `1/W` per rank, updates locally, and all-gathers updated weights.
3. **1D Tensor Parallel MLP + sharded grad clipping** (`dist.tp_mlp_fwd_bwd_bang` + `dist.tp_clip_grad_norm_bang`):
   - `ColParallelLinear -> SiLU -> RowParallelLinear` with bias added strictly after the forward all-reduce.
   - Global grad-norm clipping counts replicated parameter norms once while all-reducing sharded parameter norms.
4. **Deliberate shape mismatch** (rank 0 passes length `4`, rank 1 passes length `5`): immediately rejected by preflight agreement with `ERR_DIST_SCHEDULE_MISMATCH`.

```python
# Rendered directly via: ./build/alien-render --lang py examples/ml/guide/guide_05_distributed.aln
# (top boilerplate & coordinator spawn plumbing omitted; run_worker_bang below is verbatim)

import str as strx
import sh as sh
import ml.tensor as ten
import ml.runtime as rt
import ml.exec_rt as xrt
import ml.dist as dist

# Runs rank's 2-process DDP + ZeRO-1 + 1D Tensor Parallel + schedule-mismatch check.
# !caps: (!io !fs !fs-ro !net !exec !try !dyn)
def run_worker_bang(rank, port, rt_bin, out_path):
    sess = unwrap("rt-start", rt.rt_start(rt_bin, "cpu"))
    pg = unwrap("dist-init!", dist.dist_init_bang(sess, 0, rank, 2, "tcp", "127.0.0.1", port, "guide05_tok", 15000))
    w0 = unwrap("up-w", xrt.ml_upload_tensor_bang(sess, ten.tensor_from_f32_list([4], [1.0, 2.0, 3.0, 4.0])))
    g_vals = ([0.2, 0.4, 0.6, 0.8] if al_num_eq(rank, 0) else [0.6, 0.8, 1.0, 1.2])
    g0 = unwrap("up-g", xrt.ml_upload_tensor_bang(sess, ten.tensor_from_f32_list([4], g_vals)))
    ddp_res = unwrap("ddp-sync-grads!", dist.ddp_sync_grads_bang(pg, 1, ["w"], map_put({}, "w", g0), 2))
    ddp_g = head(ddp_res).get("w")
    ddp_vals = unwrap("dl-ddp", xrt.ml_to_host_list_bang(sess, ddp_g))
    p_map = map_put({}, "w", w0)
    zstate = unwrap("zero1-init!", dist.zero1_init_bang(pg, p_map, ["w"]))
    zres = unwrap("zero1-step!", dist.zero1_step_bang(
        pg,
        tail(ddp_res),
        p_map,
        head(ddp_res),
        zstate,
        ["w"],
        0.05,
        0.9,
        0.999,
        1.0e-8,
        0.01
    ))
    zero_vals = unwrap("dl-zero1", xrt.ml_to_host_list_bang(sess, (nth(0, zres)).get("w")))
    w1_full = ten.tensor_from_f32_list([8, 4], make_seq(0, 32, -0.3, 0.02, None))
    b1_full = ten.tensor_from_f32_list([8], make_seq(0, 8, 0.1, 0.01, None))
    w2_full = ten.tensor_from_f32_list([4, 8], make_seq(0, 32, -0.2, 0.015, None))
    b2_rep = unwrap("up-b2", xrt.ml_upload_tensor_bang(sess, ten.tensor_from_f32_list([4], [0.05, 0.06, 0.07, 0.08])))
    col = unwrap("tp-shard-col!", dist.tp_shard_col_bang(pg, w1_full, b1_full))
    w2_row = unwrap("tp-shard-row!", dist.tp_shard_row_bang(pg, w2_full))
    x = unwrap("up-x", xrt.ml_upload_tensor_bang(sess, ten.tensor_from_f32_list([2, 4], make_seq(0, 8, 0.2, 0.05, None))))
    dy = unwrap("up-dy", xrt.ml_upload_tensor_bang(sess, ten.tensor_from_f32_list([2, 4], make_seq(0, 8, -0.1, 0.02, None))))
    tp = unwrap("tp-mlp-fwd-bwd!", dist.tp_mlp_fwd_bwd_bang(pg, nth(2, zres), x, head(col), tail(col), w2_row, b2_rep, dy))
    clip = unwrap("tp-clip-grad-norm!", dist.tp_clip_grad_norm_bang(pg, nth(6, tp), [nth(5, tp)], [nth(2, tp), nth(3, tp), nth(4, tp)], 0.5))
    tp_y = unwrap("dl-tp-y", xrt.ml_to_host_list_bang(sess, nth(0, tp)))
    tp_norm = nth(2, clip)
    bad_n = (4 if al_num_eq(rank, 0) else 5)
    bad_t = unwrap("up-bad", xrt.ml_upload_tensor_bang(
        sess,
        ten.tensor_from_f32_list([bad_n], make_seq(0, bad_n, 1.0, 0.0, None))
    ))
    sched_res = dist.dist_all_reduce_bang(pg, nth(3, clip), bad_t, sym("sum"))
    sched_msg = (tail(sched_res) if al_eq(head(sched_res), sym("err")) else "unexpected-ok")
    _destroy = dist.dist_destroy_bang(pg)
    _stop = rt.rt_stop(sess)
    write_file(out_path, format_sexp([ddp_vals, zero_vals, tp_y, tp_norm, sched_msg]))
    return 0
```

#### Real Observed Output (`guide_05_distributed.aln`)

```text
DDP synced grad=(0.20000000298023224 0.30000001192092896 0.4000000059604645 0.5)
ZeRO-1 weights=(0.9494999647140503 1.9490000009536743 2.948499917984009 3.947999954223633) TP grad_norm=0.16906987314937852
Preflight safety=ERR <request-id> 0 ERR_DIST_SCHEDULE_MISMATCH collective schedule mismatch (seq=8 vs 8, op=1 vs 1)
GUIDE_05_OK
```

Both ranks produce bit-identical DDP gradients, ZeRO-1 weights, and 1D TP outputs, then abort cleanly on the mismatched `allreduce` in milliseconds instead of hanging.

---

### 3.3 Layer-Level FSDP (2.16x Lower `peak_bytes`) & `2x2` DPxTP Composition

Beyond DDP, ZeRO-1, and 1D TP, `lib/ml/dist.aln` provides two higher-scale strategies verified in [`tests/ml/m5_dist_test.aln`](../tests/ml/m5_dist_test.aln):

1. **Layer-level FSDP (ZeRO-3) via `fsdp-apply`**:
   - Forward gathers `W_full` (`:phase 'fwd`), runs the layer, immediately releases `W_full` back to the allocator, and retains only `(shard-params, x)` for backward.
   - Its custom backward VJP re-gathers `W_full` (`:phase 'bwd`, never CSE'd with `:phase 'fwd`!), computes `(dW_full, dx)`, releases `W_full` immediately, and `reduce-scatter`s `dW_full` onto each rank's shard.
   - **Measured peak resident memory** (`tests/ml/m5_dist_test.aln`, 2-rank 4-layer MLP):
     - *Replicated DDP baseline*: `129,316 B` per rank (`1.00x`, reference).
     - *Layer-level FSDP (ZeRO-3)*: **`59,648 B`** per rank (**2.16x lower**).
     - *Numerical parity*: matches single-rank reference within `1e-4` (or `4` `f32` ULPs), with rank 0 == rank 1 bit-identical.

2. **Orthogonal `2x2` DPxTP Process Groups**:
   - Four worker processes split cleanly into orthogonal `dp-pg` (data-parallel replicas) and `tp-pg` (tensor-parallel shards) groups with independent `(pg-id, seq-num)` schedules.
   - Matches the single-rank training trajectory within `1e-4` absolute, widened to relative `2^-21` (4 to 8 f32 ulps) for outputs above ~210 because sharded and single-rank f32 reductions may round an ulp apart.
   - Transport selection (`"tcp"` vs. `"nccl"`) is orthogonal to parallelism strategy: switching a multi-GPU host from daemon TCP to `libnccl.so.2` requires changing only the transport flag (`--transport nccl`).

---

## Mixed Precision (`bf16`/`f16`), `cublasGemmEx` and FlashAttention-2

Alien-ML extends its pure `--caps none` graph and kernel stack with end-to-end mixed-precision training, Tensor Core GEMM, FlashAttention-2, staged kernel macros, and static PyTree linear donation verification:

- **Pure Mixed Precision (`lib/ml/mixed_precision.aln`)**:
  - `make-bf16-policy` and `make-f16-policy` wrap linear and attention projections (`autocast-linear`, `autocast-causal-sdpa`, `autocast-causal-mha`, `autocast-swiglu`, `autocast-transformer-block`, `autocast-minigpt-forward`, `autocast-minigpt-loss`) in `bf16` or `f16`.
  - Keeps `RMSNorm`, `Softmax`, residual accumulations, `CrossEntropy`, and optimizer master weights in `f32`.
  - Dynamic loss scaling (`grad-scaler-init`, `grad-scaler-scale-loss`, `grad-scaler-unscale-grads`, `grad-scaler-has-nonfinite-p`, `grad-scaler-update`) and `mp-adamw-step` handle underflow/overflow purely without global state.
  - On CUDA, mixed-precision GEMMs dispatch through `cublasGemmEx` (`CUDA_R_16BF` / `CUDA_R_16F` inputs with `CUBLAS_COMPUTE_32F` accumulation).
- **Native 16-bit `CAST`, paired-`u32` fused PTX kernels, and full-model BF16 RecSys graphs (`ext/ml/rt_cuda_cast.h`, `lib/ml/bf16_lower.aln`, `lib/ml/bf16_fuse.aln`)**:
  - `CAST` between `f32`, `bf16` and `f16` runs vectorized 128-bit PTX kernels on CUDA in eager batches, `PLAN_RUN` and CUDA Graph replays, bit-identical to the CPU runtime (round to nearest even, subnormals, overflow to Inf, NaN quieted with its payload kept). `ALIEN_ML_CUDA_CAST=0` restores the scalar fallback kernels for A/B checks.
  - `ml-plan-compile!` and `ml-compile-fast` lower standalone graph casts (`t-to-bf16`, `t-to-f16`, `t-to-f32`) to that verb, fold 16-bit transposes into cuBLAS GEMM / BMM flags, and differentiate every cast (`d cast(x) = cast(dy)`).
  - **Paired-`u32` native 16-bit fused PTX (`lib/ml/bf16_fuse.aln`)**:
    - When a fused elementwise group produces any `bf16` or `f16` output, `cuda_fuse_lower` emits a paired-`u32` Alien-S-GPU kernel processing two elements per thread on a `ceil(N / 2)` launch grid.
    - Uses one coalesced `u32` load/store for contiguous 16-bit buffers, `f32` register compute with `cvt.rn.{bf16,f16}.f32` rounding, safe odd-length tails, and `plan-half-view` for 16-bit strided transposes/slices inside `PLAN_RUN` and CUDA Graphs. Standalone `t-cast` stays unfused on native `CAST` to preserve exact NaN payloads.
  - **Quad kernels and wired RecSys kernels (`lib/ml/cuda_fuse_vec.aln`, `lib/ml/plan_recsys_wire.aln`)**:
    - When a fused group's buffers are all `f32` / `bf16` / `f16` (at least one 16-bit) and both element count and innermost dim are multiples of 4, a quad kernel replaces the paired-`u32` kernel (one `u64` word per 4 halves, bit-identical results).
    - CUDA lowering also runs concats, single-tensor tiled graph outputs, and `f32` LayerNorm as one launch each; see [ML.md section 6.3](ML.md#63-static-graph-capture--sound-kernel-fusion-graphaln-fusealn).
  - **Precision modes (`lib/ml/bf16_lower.aln`)**: `dlrm-forward` (16-bit TBE table), `mtml-forward` (MMoE), and `session-forward` (self-attention session ranker) accept a precision switch for inference and training:
    - `'f32`: plain FP32 graph.
    - `'bf16` / `'f16` (aliases of `'bf16-pure` / `'f16-pure`): pure 16-bit hidden activations with fused paired-`u32` bias/activation epilogues (accepting either `f32` or 16-bit biases), batched stacked-weight MMoE (`mtml-forward-batched`), and fast f32 LayerNorm plus transpose-folded 16-bit attention.
    - `'bf16-legacy` / `'f16-legacy`: per-layer `f32` autocast round-trip policy (kept for A/B comparison).
  - **Helpers & packed MMoE weights**:
    - Helpers: `prec-half-dt`, `prec-pure-p`, `prec-legacy-p`, `prec-linear-keep`, and `prec-mlp-fwd-keep`.
    - `mtml-pack-params` packs per-expert, per-gate, and per-tower tensors from `init-mtml` into `bottom.{0,1}.{w,b}`, `experts.{w,b}`, `gates.{w,b}`, and `towers.{0,1}.{w,b}` (re-packing whenever per-component keys exist, reusing pre-stacked keys when absent).
    - `mtml-pack-params-dt` packs and casts weight matrices to `bf16`/`f16`/`f32` while keeping biases `f32`.
  - **Fused MTML MMoE PTX kernels & CUDA-Graph plans (`lib/ml/cuda_mmoe_fused.aln`)**:
    - Pure (`--caps none`, zero `!dyn`) `sm_80+` PTX kernels for fused gate-softmax + weighted expert combine fwd/bwd (`dE` with optional ReLU + `d_b_exp`, `dG` with optional `d_b_gate`), compiled into CUDA-Graph-capturable plans via `mtml-fused-plan-compile!`.
    - Also fuses single-launch multi-task BCE fwd+bwd, 3D bias+ReLU, tower-1 GEMV fwd/bwd, and 2D dReLU+colsum.
    - For 16-bit inference (`train = nil`), pass pre-cast 16-bit weight matrices, `a.x`, and `LT_GEMM` biases (`bottom.{0,1}.b`, `experts.b`, `gates.b`) plus `f32` tower biases (`towers.0.b`, `towers.1.b`).
    - For training (`train = t`), pass `f32` master inputs and pair unscaled `f16` runs with dynamic loss scaling (`grad-scaler-*` in `lib/ml/mixed_precision.aln`) to avoid subnormal underflow on intermediate gradients.
  - **Fused TensorCore DCN-V2 cross-layer GEMMs (`lib/ml/cuda_dcn_tc_gemm.aln`)**:
    - Pure (`--caps none`, zero `!dyn`) `sm_80` `mma.sync.m16n8k16` + 3-stage `cp.async.cg` + `ldmatrix` 128x128x32 GEMMs with fused DCN-V2 cross epilogues, backward prep, odd-shape scalar fallbacks, and CUDA-Graph plan compilation via `dcn-tc-plan-compile!`.
    - See [ML.md section 6.3](ML.md#63-static-graph-capture--sound-kernel-fusion-graphaln-fusealn).
  - **Test & benchmark coverage**:
    - Verification: `tests/ml/m13_cr9_bf16_fullmodel_test.aln`, `tests/ml/m13_cr10_bf16_pure_fusion_test.aln`, `tests/ml/m13_cr13_mmoe_fused_test.aln`, and `tests/ml/m13_cr14_dcn_tc_gemm_test.aln` verify bit-exact CAST, paired-`u32` fused kernels, fused MMoE and TensorCore DCN-V2 PTX kernels, and full-model parity.
    - Benchmarks: `bench/ml/bench_cr9_bf16_fullmodel.aln` and `bench/ml/bench_cr10_bf16_pure_fusion.aln` compare BF16 against FP32 and legacy autocast.
- **FlashAttention-2 and Tensor Core `mma.sync` / `cp.async` (`lib/ml/flash_attn.aln`)**:
  - `flash-attn-fwd-kernel` emits a tiled online-softmax FlashAttention-2 forward kernel (`O` and log-sum-exp `L` in `O(N)` memory, supporting causal and non-causal masks).
  - `flash-attn-bwd-kernel` emits the matching tiled recomputation backward kernel (`dQ`, `dK`, `dV` in `O(N)` memory).
  - `mma-bf16-gemm-kernel` emits a `16x8x16` BF16 Tensor Core GEMM (`D = A * B + C`) using `cp.async` global-to-shared staging and `mma.sync.aligned.m16n8k16.row.col.f32.bf16.bf16.f32`.
- **Staged Kernel Macros & AIR-to-PTX Bridge (`lib/ml/defkernel.aln`, `lib/ml/air_ptx.aln`)**:
  - `defkernel`, `defkernel-checked`, and `defkernel-ptx` eliminate quoted AST boilerplate by validating kernel headers at macro-expansion time and compiling directly through `gpu_fe`, `gpu_verify`, and `ptx_emit`.
  - `air-routine->gir` and `air-routine->ptx` lower Typed Alien-S / AIR-L `(routine ...)` forms with `(par-for (i start end) ...)` grid-stride loops directly into verified `GirKernel` IR and PTX 7.0/7.8 (`sm_80`/`sm_90`).
- **Static Nested-PyTree Donation Verification (`lib/ml/pytree_uniq.aln`)**:
  - Deterministic `pytree-flatten` / `pytree-unflatten` plus `plan-pytree-donation` and the staged `(with-donated-pytree ...)` macro statically and dynamically reject `ERR_DOUBLE_DONATE`, `ERR_ALIAS_LIVE_INPUT`, and `ERR_USE_AFTER_DONATE` before any buffer is overwritten.

Here are verbatim C++20 functions from [`lib/ml/flash_attn.aln`](../lib/ml/flash_attn.aln) rendered via `./build/alien-render --lang cpp --file lib/ml/flash_attn.aln` (the entire 1,335-line rendered file passes `g++ -std=c++20 -fsyntax-only` cleanly):

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file lib/ml/flash_attn.aln
// (C++20 runtime header preamble & full kernel bodies omitted; functions below are verbatim)

/// Computes ceiling division ceil(a / b) for positive integers a, b.
// local
[[nodiscard]] int64_t ceil_div(int64_t a, int64_t b) {
  if ((a <= 0)) {
    return 1;
  } else {
    return ((a + (b - 1)) / b);
  }
}

/// Computes the 3D launch grid (grid-x grid-y grid-z) for flash-attn-fwd-kernel.
[[nodiscard]] std::vector<int64_t> flash_attn_fwd_grid(int64_t bh, int64_t seq_len, int64_t br) {
  return std::vector<int64_t>{ceil_div(seq_len, br), ((bh <= 0) ? 1 : bh), 1};
}

/// Computes the 3D launch grid (grid-x grid-y grid-z) for flash-attn-bwd-kernel.
[[nodiscard]] std::vector<int64_t> flash_attn_bwd_grid(int64_t bh, int64_t seq_len, int64_t bc) {
  return std::vector<int64_t>{ceil_div(seq_len, bc), ((bh <= 0) ? 1 : bh), 1};
}
```

---

## HuggingFace GPT-2, Llama-3/Qwen, BPE, KV-Cache and LoRA

Alien-ML provides zero-Python HuggingFace model loading, tokenization, incremental KV-cached decoding, and LoRA fine-tuning, all using strict `.safetensors` serialization:

- **Byte-Level BPE (`lib/ml/bpe.aln`)**:
  - 100% pure (`--caps none`) GPT-2-style byte-level BPE with 256 raw byte tokens and reserved special-token IDs (callers insert them: `bpe-encode` encodes special spellings as ordinary bytes).
  - Includes an incremental `O(N log N)` heap trainer that never merges across `<|endoftext|>` (`bpe-train`), an `O(N log N)` rank-bucket encoder matching the reference loop exactly (`bpe-encode`), and lossless UTF-8 decoding (`bpe-decode`).
- **HuggingFace GPT-2 (`lib/ml/hf_gpt2.aln`, `examples/ml/gpt2_lora_demo.aln`)**:
  - Canonical HF `.safetensors` load/save with automatic `Conv1D [in, out]` vs `Linear [out, in]` weight handling, full-sequence causal forward/loss (`gpt2-forward`, `gpt2-loss`), and incremental KV-cached generation (`gpt2-prefill`, `gpt2-decode-step`, `gpt2-generate`).
- **HuggingFace Llama-3 / Qwen (`lib/ml/hf_llama.aln`, `tests/ml/m8_llama_test.aln`)**:
  - Pre-norm `RMSNorm`, Rotary Position Embeddings (RoPE) with `pos_offset`, Grouped-Query Attention (`llama-repeat-kv` + causal mask), SwiGLU MLP (`llama-swiglu`), and `llama-default-lora-config`.
  - Pre-allocated incremental KV-cache (`llama-kvcache-init`, `llama-prefill`, `llama-decode-step`, `llama-generate`) verified to **`0.0` parity** against full-sequence recompute.
- **Pure LoRA Adapters (`lib/ml/lora.aln`)**:
  - Zero-perturbation initialization (scaled Gaussian `A`, exact zero `B`) and lazy effective-parameter construction (`lora-apply-params`) so `autograd` differentiates only adapters while base weights stay frozen.
  - Zero-overhead merging (`lora-merge-into-base`) verified to **`0.0` merge diff** against unmerged adapter forward passes.
- **Pure Alien Benchmark Runner (`bench/ml/run_bench.aln`)**: Executable Alien (`#!/usr/bin/env alien-run`) orchestrator for the ML benchmark suite (`gemm_f32_256`, `minigpt_step_small`, `fused_rmsnorm_gelu_block`, `gpt2_kv_decode`, `cold_compile_plan`), replacing legacy shell orchestration.

Here is the LoRA training step from [`examples/ml/gpt2_lora_demo.aln`](../examples/ml/gpt2_lora_demo.aln) rendered verbatim as Python via `./build/alien-render --lang py --file examples/ml/gpt2_lora_demo.aln`:

```python
# Rendered directly via: ./build/alien-render --lang py --file examples/ml/gpt2_lora_demo.aln
# (top boilerplate & helper defs omitted; lora_train_step_bang below is verbatim)

def lora_train_step_bang(sess, cfg, lora_cfg, rt_base, ad_ks, adapters, opt_state, x_ids, y_ids):
    vg = ag.value_and_grad(
        (lambda ad: (
            lambda eff:
                gpt2.gpt2_loss(cfg, eff, x_ids, y_ids, -100)
        )(lora.lora_apply_params(rt_base, ad, lora_cfg))),
        adapters
    )
    loss_expr = head(vg)
    grads = tail(vg)
    upd = opt.adamw_step(adapters, grads, opt_state, 0.05, 0.9, 0.999, 1.0e-8, 0.0)
    new_ad = head(upd)
    new_opt = tail(upd)
    n = al_len(ad_ks)
    out_exprs = cons(
        loss_expr,
        append(
            map_vals_by_keys(new_ad, ad_ks),
            append(
                map_vals_by_keys(opt.adamstate_m(new_opt), ad_ks),
                map_vals_by_keys(opt.adamstate_v(new_opt), ad_ks)
            )
        )
    )
    donate_ts = append(
        map_vals_by_keys(adapters, ad_ks),
        append(
            map_vals_by_keys(opt.adamstate_m(opt_state), ad_ks),
            map_vals_by_keys(opt.adamstate_v(opt_state), ad_ks)
        )
    )
    realized = assert_ok("ml-run! lora step", xrt.ml_run_bang(sess, out_exprs, donate_ts))
    loss_t = head(realized)
    rest1 = tail(realized)
    ad_ts = list_take(n, rest1)
    rest2 = list_drop(n, rest1)
    m_ts = list_take(n, rest2)
    v_ts = list_drop(n, rest2)
    loss_val = head(assert_ok("dl loss", xrt.ml_to_host_list_bang(sess, loss_t)))
    _fl = assert_ok("free loss", rt.rt_free(sess, ten.tensor_rt_handle(loss_t)))
    ad1 = map_from_keys_vals(ad_ks, ad_ts)
    opt1 = opt.make_adamstate(
        opt.adamstate_step(new_opt),
        map_from_keys_vals(ad_ks, m_ts),
        map_from_keys_vals(ad_ks, v_ts)
    )
    return [loss_val, ad1, opt1]
```

### GGUF `Q8_0` / `Q4_0` Llama Inference (Head-to-Head with llama.cpp)

Alien-ML loads llama.cpp's GGUF files directly and keeps their exact block-quantized weights:

- **Formats and numerics (`ext/ml/rt_qdecode.h`)**:
  - `ggml_q8_0` and `ggml_q4_0` weights use 32-element GGUF blocks along K with an fp16 scale (`w = d * q`, Q4 nibbles offset by 8).
  - `QGEMM` quantizes activation rows to Q8_0 like llama.cpp's x86 path, runs exact int32 block dots (AVX-512F+VNNI `vpdpbusd`, AVX2, or scalar), and sums `isum * (d_w * d_a)` in order.
  - All ISA tiers, thread counts, and M sizes are bit-identical ([`tests/ml/m14_qdecode_ggml_test.aln`](../tests/ml/m14_qdecode_ggml_test.aln), [`tests/ml/m14_qdecode_isa_subset_test.aln`](../tests/ml/m14_qdecode_isa_subset_test.aln) across 5 ISA-subset builds plus GCC/Clang `-ffp-contract=fast`).
  - Zero-rounding fp16 scales quantize to exact zero; overflow scales and NaN/Inf inputs reject without FP traps; [`tests/ml/m14_qdecode_hardening_test.aln`](../tests/ml/m14_qdecode_hardening_test.aln) checks `INT64_MAX` extents, QGEMM scratch under ASan/UBSan/LSan/FP traps, and 50,000 hostile GGUF mutations.
- **Loader (`lib/ml/gguf.aln`)**:
  - `gguf-open-rt` parses headers via daemon `FILE_READ`, and `gguf-load-llama!` streams tensors directly into daemon slots (`Q8_0`/`Q4_0` stay quantized, including tied embeddings via `QGATHER`; `F32`/`F16`/`BF16` become f32).
  - Undoes llama.cpp's Q/K RoPE row permutation at pack time and applies Llama 3 `rope_freqs.weight` scaling.
- **Generation (`lib/ml/static_gen.aln`)**: `static-gen-init!` captures a static decode plan, `static-gen-prefill!` runs the prompt as one ragged batch, and `static-gen-generate!` decodes inside the daemon with `PLAN_DECODE_GREEDY` (no client round trip between tokens).

```lisp
(import ml.gguf :as gg)
(import ml.static_gen :as sg)
;; sess is a CPU rt/RtSession; ids are the prompt's token ids (BOS first).
(let* ((g (cdr (gg/gguf-open-rt sess "llama32-1b-q4_0.gguf")))
       (mw (cdr (gg/gguf-load-llama! sess g)))
       (gen (cdr (sg/static-gen-init! sess mw 512 16)))
       (r (sg/static-gen-generate! gen ids 64)))   ; (ok . (tokens prefill-ns decode-ns))
  (car (cdr r)))
```

[`bench/ml/bench_qdecode_llamacpp.aln`](../bench/ml/bench_qdecode_llamacpp.aln) runs interleaved rep-by-rep comparisons on identical GGUF files (`Llama-3.2-1B-Instruct`, `llama-quantize --pure`, 128-tok prefill, 128-tok decode, median of 5 reps on 16 idle CPUs of a 192-vCPU AMD EPYC Genoa host):

- **`Q8_0` vs llama.cpp**:
  - Decode: **1.13x-1.50x** faster (`130.0` vs `114.9 tok/s` at 16T).
  - Prefill: **3.08x-4.27x** faster (`2,012` vs `653 tok/s` at 16T).
- **`Q4_0` vs llama.cpp**:
  - Decode: **1.08x-1.42x** faster (`192.9` vs `178.8 tok/s` at 16T).
  - Prefill: **1.93x-2.11x** faster (`2,170` vs `1,117 tok/s` at 16T).
  - Memory: **~half the RSS** (`736` vs `1,419 MiB`, reading packed buffers instead of mmap'ing the whole file).
- **Greedy parity ("The capital of France is")**:
  - `Q4_0` agrees on 32/32 tokens.
  - `Q8_0` agrees teacher-forced on 30/32 steps, with both differences near-ties (llama.cpp top-2 logit gap `0.071`/`0.014`, Alien `0.011`/`0.030`, matching the shift from changing Alien's KV page size).

<details>
<summary>Full GGUF Q8_0 / Q4_0 vs. llama.cpp benchmark table (1, 8, 16 threads)</summary>

- **Q8_0:**
  - **Threads:** 1
  - **Alien decode tok/s:** 26.2
  - **llama.cpp decode tok/s:** 17.5
  - **Decode:** 1.50x
  - **Alien prefill tok/s:** 210
  - **llama.cpp prefill tok/s:** 49.2
  - **Prefill:** 4.27x
  - **Alien RSS MiB:** 1,335
  - **llama.cpp RSS MiB:** 1,353
- **Q8_0:**
  - **Threads:** 8
  - **Alien decode tok/s:** 104.7
  - **llama.cpp decode tok/s:** 89.4
  - **Decode:** 1.17x
  - **Alien prefill tok/s:** 1,119
  - **llama.cpp prefill tok/s:** 354
  - **Prefill:** 3.16x
  - **Alien RSS MiB:** 1,330
  - **llama.cpp RSS MiB:** 1,349
- **Q8_0:**
  - **Threads:** 16
  - **Alien decode tok/s:** 130.0
  - **llama.cpp decode tok/s:** 114.9
  - **Decode:** 1.13x
  - **Alien prefill tok/s:** 2,012
  - **llama.cpp prefill tok/s:** 653
  - **Prefill:** 3.08x
  - **Alien RSS MiB:** 1,330
  - **llama.cpp RSS MiB:** 1,346
- **Q4_0:**
  - **Threads:** 1
  - **Alien decode tok/s:** 42.8
  - **llama.cpp decode tok/s:** 30.1
  - **Decode:** 1.42x
  - **Alien prefill tok/s:** 219
  - **llama.cpp prefill tok/s:** 104
  - **Prefill:** 2.11x
  - **Alien RSS MiB:** 740
  - **llama.cpp RSS MiB:** 1,419
- **Q4_0:**
  - **Threads:** 8
  - **Alien decode tok/s:** 157.7
  - **llama.cpp decode tok/s:** 134.1
  - **Decode:** 1.18x
  - **Alien prefill tok/s:** 1,236
  - **llama.cpp prefill tok/s:** 639
  - **Prefill:** 1.93x
  - **Alien RSS MiB:** 736
  - **llama.cpp RSS MiB:** 1,419
- **Q4_0:**
  - **Threads:** 16
  - **Alien decode tok/s:** 192.9
  - **llama.cpp decode tok/s:** 178.8
  - **Decode:** 1.08x
  - **Alien prefill tok/s:** 2,170
  - **llama.cpp prefill tok/s:** 1,117
  - **Prefill:** 1.94x
  - **Alien RSS MiB:** 736
  - **llama.cpp RSS MiB:** 1,419

</details>

Per-rep rates, loads, CPU lists and token ids of this run: [`bench/ml/results_qdecode_llamacpp.json`](../bench/ml/results_qdecode_llamacpp.json). Reproduce (weights and llama.cpp are downloaded and built outside the repository):

```bash
./bench/ml/bench_qdecode_llamacpp.aln --model /m/llama32-1b-q8_0.gguf,/m/llama32-1b-q4_0.gguf \
  --llama-cpp /path/to/llama.cpp --threads 1,8,16 --prompt-len 128 --gen 128 --reps 5 --json /tmp/qd.json
```

---

## Certifying Triton-Like Tile GPU DSL (`ml.triton` / `deftile`)

For developers who want Triton's tile-level productivity without LLVM, Python tracing, or silent miscompilations, [`lib/ml/triton.aln`](../lib/ml/triton.aln) provides a pure (`--caps none`) certifying tile-level GPU DSL (`deftile` / `TileSpec`).

It pairs with [`lib/ml/triton_autotune.aln`](../lib/ml/triton_autotune.aln):

### Five Pure Automatic GPU Optimization Passes

`compile-tile-kernel` lowers high-level tile programs (`tl-program-id`, `tl-arange`, masked `tl-load`/`tl-store`, `tl-dot`, `tl-sum`, `tl-max`) into verified `GirKernel` IR and PTX 7.0/7.8 through five pure passes and emits a structured `TileOptReport`:

1. **Coalesced lane mapping & masked load/store lowering**: eliminates uncoalesced global accesses and enforces `:mask` / `:other` bounds semantics.
2. **Shared-memory bank-conflict elimination (`smem-optimal-pad`)**: automatically pads/swizzles `.shared` row strides, collapsing **`16x` / `32x` bank conflicts down to `1x`**.
3. **2-stage `cp.async` double-buffered loads**: stages each next tile into the alternate buffer with `LDGSTS`; copies finish before compute resumes, because `gpu_verify` forbids shared-memory access while a `cp.async` is pending.
4. **Tensor Core `mma.sync.aligned.m16n8k16` & warp `shfl.sync` lowering**: emits real `HMMA` Tensor Core instructions and warp-shuffle reductions.
5. **Register epilogue fusion**: fuses bias, GELU, SiLU, ReLU, and residual adds directly in registers (zero extra HBM round-trips).

The specialized families (matmul epilogue, RMSNorm, softmax, FlashAttention-2, Q8/Q4 GEMV, paged decode) lower only bodies matching their canonical templates (local names may differ); non-matching bodies (e.g., Q8 GEMV with an extra epilogue) return an error. Generic 1D bodies support i64 arithmetic and explicit masks.

Here are the bank-conflict padding logic and the built-in `tile_fused_rmsnorm_silu` kernel from [`lib/ml/triton.aln`](../lib/ml/triton.aln), rendered verbatim as C++20 via `./build/alien-render --lang cpp --file lib/ml/triton.aln`:

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file lib/ml/triton.aln
// (C++20 runtime header preamble & helper defs omitted; functions below are verbatim)

/// Returns the static 32-bank conflict degree gcd(stride * words_per_elem, 32).
[[nodiscard]] int64_t smem_bank_conflict_degree(int64_t stride, AlSym elem_ty) {
  const auto bytes = max_i64(4, ir::ty_bytes(elem_ty));
  const auto words = max_i64(1, (bytes / 4));
  const auto word_stride = (max_i64(1, stride) * words);
  return gcd_i64(word_stride, 32);
}

/// Computes the swizzle/+1 padding applied to a shared-memory row stride.
[[nodiscard]] int64_t smem_optimal_pad(int64_t stride, AlSym elem_ty, int64_t requested_pad) {
  const auto min_gcd = smem_min_bank_degree(elem_ty);
  if ((requested_pad <= 0)) {
    return 0;
  } else if ((smem_bank_conflict_degree(stride, elem_ty) <= min_gcd)) {
    return 0;
  } else {
    return find_conflict_free_pad(stride, elem_ty, requested_pad, 32, min_gcd);
  }
}

/// Built-in TileSpec for fused row-wise RMSNorm + SwiGLU/SiLU gate using tl-sum warp reduction.
[[nodiscard]] TileSpec tile_fused_rmsnorm_silu() {
  return make_tile_spec_from_ast(
    al_sym("tile-fused-rmsnorm-silu"),
    sexp(
      sexp(al_sym("x"), sexp(al_sym("slice"), al_sym("f32"), al_sym("global"))),
      sexp(al_sym("w"), sexp(al_sym("slice"), al_sym("f32"), al_sym("global"))),
      sexp(al_sym("gate"), sexp(al_sym("slice"), al_sym("f32"), al_sym("global"))),
      sexp(
        al_sym("out"),
        sexp(al_sym("slice"), al_sym("f32"), al_sym("global"), al_sym("mut"))
      ),
      sexp(al_sym("rows"), al_sym("i32")),
      sexp(al_sym("cols"), al_sym("i32")),
      sexp(al_sym("eps"), al_sym("f32"))
    ),
    sexp(al_sym("block_n")),
    sexp(
      sexp(
        al_sym("tl-let"),
        sexp(
          sexp(al_sym("row"), sexp(al_sym("tl-program-id"), 0)),
          sexp(al_sym("offs"), sexp(al_sym("tl-arange"), 0, al_sym("block_n"))),
          sexp(
            al_sym("x-tile"),
            sexp(
              al_sym("tl-load"),
              al_sym("x"),
              sexp(al_sym("row"), al_sym("offs")),
              al_sym(":mask"),
              sexp(al_sym("<"), al_sym("offs"), al_sym("cols")),
              al_sym(":other"),
              0.0
            )
          ),
          sexp(
            al_sym("w-tile"),
            sexp(
              al_sym("tl-load"),
              al_sym("w"),
              sexp(al_sym("offs")),
              al_sym(":mask"),
              sexp(al_sym("<"), al_sym("offs"), al_sym("cols")),
              al_sym(":other"),
              0.0
            )
          ),
          sexp(
            al_sym("g-tile"),
            sexp(
              al_sym("tl-load"),
              al_sym("gate"),
              sexp(al_sym("row"), al_sym("offs")),
              al_sym(":mask"),
              sexp(al_sym("<"), al_sym("offs"), al_sym("cols")),
              al_sym(":other"),
              0.0
            )
          ),
          sexp(al_sym("sq"), sexp(al_sym("tl-mul"), al_sym("x-tile"), al_sym("x-tile"))),
          sexp(al_sym("sum-sq"), sexp(al_sym("tl-sum"), al_sym("sq"), al_sym(":axis"), 0)),
          sexp(al_sym("mean-sq"), sexp(al_sym("tl-div"), al_sym("sum-sq"), al_sym("cols"))),
          sexp(
            al_sym("inv-rms"),
            sexp(al_sym("tl-rsqrt"), sexp(al_sym("tl-add"), al_sym("mean-sq"), al_sym("eps")))
          ),
          sexp(
            al_sym("normed"),
            sexp(
              al_sym("tl-mul"),
              sexp(al_sym("tl-mul"), al_sym("x-tile"), al_sym("inv-rms")),
              al_sym("w-tile")
            )
          ),
          sexp(
            al_sym("gated"),
            sexp(al_sym("tl-mul"), sexp(al_sym("tl-silu"), al_sym("normed")), al_sym("g-tile"))
          )
        ),
        sexp(
          al_sym("tl-store"),
          al_sym("out"),
          sexp(al_sym("row"), al_sym("offs")),
          al_sym("gated"),
          al_sym(":mask"),
          sexp(al_sym("<"), al_sym("offs"), al_sym("cols"))
        )
      )
    )
  );
}
```

### Built-In 3-Way Translation Validation & Real `ptxas`/`nvdisasm` Auto-Tuning

- **3-Way Translation Validation (`verify-tile-opt-equiv`)**:
  - Checks every optimized `TileSpec` against its unoptimized baseline across **`simt_sim == ptx_interp == cpu_emit`**.
  - Verified in [`tests/ml/m8_triton_dsl_test.aln`](../tests/ml/m8_triton_dsl_test.aln) on `tile-fused-matmul-epilogue` (aligned, non-aligned `13x11x20`, and BF16 Tensor Core MMA configs), `tile-fused-rmsnorm-silu`, `tile-softmax-online`, and causal/non-causal `tile-flash-attn-fwd`.
- **Real CUDA 13.3 `ptxas -v` / `nvdisasm` Occupancy Auto-Tuner (`lib/ml/triton_autotune.aln`)**:
  - Compiles candidate `TileOptConfig` grids to real `sm_80` (A100) and `sm_90` (H100) cubins, parses `ptxas --verbose` register/smem/spill counts and `nvdisasm` SASS histograms, filters out register spills and bank conflicts, and ranks by analytical SM occupancy and arithmetic intensity.
  - On `sm_80` and `sm_90`, the winning Tensor Core matmul candidate achieves **100% occupancy, 0 register spills, `HMMA=1`, and `LDGSTS=4`**.

---

<a id="m8-full-stack-verifiability-and-turnkey-proof-certificates"></a>
## Full-Stack Verifiability and Turnkey Proof Certificates

Alien-ML pairs runtime test suites with **end-to-end machine-checked verification**, combining Lean 4 kernel proofs, static 32-bank SMEM analysis, 4-way differential fuzzing, fusion translation validation, exhaustive finite-difference gradchecks, and sanitizer/DST runtime hardening.

### Lean 4 `0 sorry` Proof Corpus (600 Theorems)

- **Extracted Pure `--caps none` Modules (`209` theorems, `0 sorry`; checked via `./tests/ml/run_ml_tests.aln verify` (`--verify-native` + Lean 4 `--verify`))**:
  - [`lib/ml/shape.aln`](../lib/ml/shape.aln) (`21`): Broadcast compatibility, checked element counts, strided offset bounds, FlashAttention tile counts, KV-cache position bounds.
  - [`lib/ml/verify_num.aln`](../lib/ml/verify_num.aln) (`40`): IEEE-754 `f32`/`f16`/`bf16` pack/unpack round-trips, Philox counter advance, dynamic `GradScaler` clamp/grow/backoff bounds.
  - [`lib/ml/verify_pytree.aln`](../lib/ml/verify_pytree.aln) (`20`): Linear donation ownership, duplicate-donate rejection, live-input aliasing rejection, post-consume use rejection.
  - [`lib/ml/verify_gpu.aln`](../lib/ml/verify_gpu.aln) (`17`): Uniform barrier depth (`div-depth == 0`), `cp.async` commit/wait-group accounting, shared-memory bounds, exact 32-bank conflict degree.
  - [`lib/ml/verify_fusion_laws.aln`](../lib/ml/verify_fusion_laws.aln) (`25`): Algebraic fusion rewrite soundness laws certified both in Lean 4 and by `./build/alien-verify --equiv-orig`.
  - [`lib/ml/verify_paged_kv.aln`](../lib/ml/verify_paged_kv.aln) (`18`): Paged KV block/slot bounds, GQA head mapping, CoW exclusivity, block conservation, and fork/truncation refcount deltas.
  - [`lib/ml/verify_infer.aln`](../lib/ml/verify_infer.aln) (`17`): Q8/Q4 group packing bounds, VNNI chunk overflow safety, speculative decoding cursor conservation, and sampling invariants.
  - [`lib/ml/verify_mem_plan.aln`](../lib/ml/verify_mem_plan.aln) (`16`): CUDA memory planning, liveness disjointness, in-place buffer reuse, dying-input handoff, and dtype slot sizing.
  - [`lib/ml/verify_checkpoint.aln`](../lib/ml/verify_checkpoint.aln) (`16`): GPU activation checkpointing, segment ownership, microbatch accumulation, and peak memory bounds.
  - [`lib/ml/verify_tbe_hstu.aln`](../lib/ml/verify_tbe_hstu.aln) (`19`): TBE sharding adjacency/coverage, INT8/INT4 quantization bounds, and jagged Flash-HSTU tile/sequence invariants.
- **Hand-Modeled Standalone Init-Only Lean 4 Suites (`416` theorems, `0 sorry`, `0 sorryAx`)**:
  - [`bench/verify/ml/ArenaPlanProofs.lean`](../bench/verify/ml/ArenaPlanProofs.lean) (`42`): Static arena planning, interval non-overlap, and slot reuse safety.
  - [`bench/verify/ml/QuantBoundProofs.lean`](../bench/verify/ml/QuantBoundProofs.lean) (`55`): Quantized packing/unpacking bounds and scale invariants.
  - [`bench/verify/ml/SpecDecodeProofs.lean`](../bench/verify/ml/SpecDecodeProofs.lean) (`46`): Lossless speculative decoding acceptance, rollback, and cursor invariants.
  - [`bench/verify/ml/ServingSafetyProofs.lean`](../bench/verify/ml/ServingSafetyProofs.lean) (`139`): TP4 OpenAI server safety: aged-SRPF and FCFS post-admission starvation bounds with 61-bit wrap freedom, radix KV block conservation with zero-leak drain, LIFO KV-pressure victim preemption leak-freedom/retry-termination/token-conservation proofs, padded `SHM_DMA_AR_ASYNC` bounds and tail isolation, and exact `tp4-ceil-bucket` coverage.
  - [`bench/verify/ml/RecSysProofs.lean`](../bench/verify/ml/RecSysProofs.lean) (`134`): Sections 1-6 covering TBE/Jagged-HSTU CSR offsets and bucket routing, PTX 64-bit overflow and pointer-disjointness guards, 4-GPU AllToAllV partition conservation, two-phase hot-reload FSM with step-by-step multi-worker commit-barrier fencing (including worker exclusion) and retired-victim LRU pool tracking, ideal and parameterized rounded-arithmetic (`O(ulp)` f32 slack) quantization bounds, and Fisher-Yates shuffle plus `floor(N/B)` dropped-tail checkpoint resume conservation.
- **Grand Total**: **`625` Lean 4 proofs (`0 sorry`)** = **`209` mechanically extracted + `416` hand-modeled**.

### 32-Bank Static Shared-Memory Analyzer (`gpu_bank_check.aln` & `verify_gpu.aln`)

[`lib/ml/gpu_bank_check.aln`](../lib/ml/gpu_bank_check.aln) evaluates `GirKernel` shared-memory index expressions over sound integer intervals (static OOB detection) and 32-lane warp traces (exact 32-bank conflict degree).

It also verifies `cp.async` drain and uniform barrier invariants backed by [`lib/ml/verify_gpu.aln`](../lib/ml/verify_gpu.aln):

- **Exact BigInt-safe interval arithmetic**: checked against each IR type (`i32`/`u32`/`i64`/`u64`, zero 61-bit `fx` ops). Potentially wrapping values or float-to-int casts become unknown (reported as possibly OOB).
- **Clamps & bit-ops**: one-sided `min`/`max` keeps its known side; non-negative `bit-or`/`bit-xor` uses exact smallest all-ones masks (64-bit safe).
- **Control flow & loops**: `if` guards like `(< i n)` only narrow `i`; branch assignments join after `if`; loop induction variables keep entry lower bounds only for a single positive non-wrapping end-of-body step.
- **Warp-lane & `cp.async` tracking**: `div`/`rem` truncate toward zero like PTX, negative indices keep their own banks, and min/max lane indices must be in bounds.
  - Loop-assigned locals reset to unknown inside and after loops (except qualifying induction variables); `cp.async` counts join by max across branches and cover 0/1/+ loop trips.
- **Counterexamples**: [`tests/ml/m8_formal_proofs_test.aln`](../tests/ml/m8_formal_proofs_test.aln) runs wrapping, 64-bit literal, bit-mask, branch-join, `cp.async`, and loop-lane counterexamples through both the analyzer and `simt_sim`.

Here are the core barrier, `cp.async`, and 32-bank conflict contracts from [`lib/ml/verify_gpu.aln`](../lib/ml/verify_gpu.aln) rendered verbatim as C++20 via `./build/alien-render --lang cpp --file lib/ml/verify_gpu.aln`:

```cpp
// Rendered directly via: ./build/alien-render --lang cpp --file lib/ml/verify_gpu.aln
// (C++20 runtime header preamble omitted; functions below are verbatim)

/// Verify that sync-threads occurs at uniform control-flow depth (div-depth == 0).
[[nodiscard]] int64_t bar_uniform_depth_safe(int64_t div_depth) {
  al_assert((div_depth >= 0), "requires");
  const auto result = [&]() -> int64_t {
    if ((div_depth == 0)) {
      return 1;
    } else {
      return 0;
    }
  }();
  al_assert(((result >= 0) &&
  (result <= 1) &&
  ((result == 0) || (div_depth == 0)) &&
  ((result == 1) || (div_depth > 0))), "ensures");
  return result;
}

/// Model cp.async.wait_group wait-n, bounding remaining committed groups to min(committed, wait-n).
[[nodiscard]] int64_t cp_async_wait(int64_t committed, int64_t wait_n) {
  al_assert(((committed >= 0) && (wait_n >= 0)), "requires");
  const auto result = [&]() -> int64_t {
    if ((committed < wait_n)) {
      return committed;
    } else {
      return wait_n;
    }
  }();
  al_assert(((result >= 0) &&
  (result <= committed) &&
  (result <= wait_n)), "ensures");
  return result;
}

/// Map any non-negative shared-memory byte address to its 32-bank index ((byte-addr / 4) mod 32) in [0, 31].
[[nodiscard]] int64_t warp_bank_index(int64_t byte_addr) {
  al_assert((byte_addr >= 0), "requires");
  const auto result = ((byte_addr / 4) % 32);
  al_assert(((result >= 0) && (result <= 31)), "ensures");
  return result;
}

/// Compute exact 32-bank conflict degree in [1, 32] for a constant 32-bit word stride across a 32-lane warp.
[[nodiscard]] int64_t bank_stride_degree(int64_t stride) {
  al_assert((stride >= 0), "requires");
  const auto result = [&]() -> int64_t {
    if (((stride % 32) == 0)) {
      return 32;
    } else if (((stride % 16) == 0)) {
      return 16;
    } else if (((stride % 8) == 0)) {
      return 8;
    } else if (((stride % 4) == 0)) {
      return 4;
    } else if (((stride % 2) == 0)) {
      return 2;
    } else {
      return 1;
    }
  }();
  al_assert(((result >= 1) && (result <= 32)), "ensures");
  return result;
}
```

### Differential Fuzzing, Fusion TV, Autograd Gradcheck & Runtime Hardening

- **Formal Proofs & Exhaustive Bit-Exact Formats** ([`tests/ml/m8_formal_proofs_test.aln`](../tests/ml/m8_formal_proofs_test.aln), [`tests/ml/m9_formal_infer_test.aln`](../tests/ml/m9_formal_infer_test.aln), [`tests/ml/m10_formal_gpu_proofs_test.aln`](../tests/ml/m10_formal_gpu_proofs_test.aln)):
  - All 10 extracted Lean 4 modules (`209` theorems) + 5 hand-modeled Lean 4 suites (`391` theorems in `bench/verify/ml/*.lean`) = **`600` theorems, `0 sorry`**, plus `gpu_bank_check` on real kernels and PagedKV/Radix/quant/sampling/mem-plan/checkpoint/TBE/HSTU proofs.
  - Exhaustive **`65,536` `f16` + `65,536` `bf16`** bit-for-bit parity against C11 `ext/ml/rt_common.h`.
- **4-Way GPU-IR Differential Fuzzer** ([`tests/ml/m8_diff_verify_test.aln`](../tests/ml/m8_diff_verify_test.aln)): **26 diverse `GirKernel`s** verified 4 ways (`simt_sim == ptx_interp == cpu_emit == ptxas`).
- **Certified Fusion Translation Validation** ([`tests/ml/m8_diff_verify_test.aln`](../tests/ml/m8_diff_verify_test.aln)): **20 fusion DAGs** checked fused vs eager + `./build/alien-verify --equiv-orig` kernel-certified rewrite pairs.
- **Exhaustive Autograd Gradcheck** ([`tests/ml/m8_diff_verify_test.aln`](../tests/ml/m8_diff_verify_test.aln)): **33-op** central finite-difference gradcheck spanning `ops`, `nn`, `flash_attn` backward, `lora`, and `mixed_precision`.
- **Runtime & Distributed Hardening** ([`tests/ml/m8_rt_hardening_test.aln`](../tests/ml/m8_rt_hardening_test.aln)): **TSan** + **ASan/UBSan**, **65 hostile wire-protocol** rejection tests, **36 malformed `.safetensors`** rejection tests, and distributed deterministic simulation testing (**DST**).
- **Inference & Closed-Loop RLVR E2E**:
  - Suites: [`tests/ml/m9_quant_paged_test.aln`](../tests/ml/m9_quant_paged_test.aln), [`tests/ml/m9_sampling_spec_test.aln`](../tests/ml/m9_sampling_spec_test.aln), [`tests/ml/m9_serve_e2e_test.aln`](../tests/ml/m9_serve_e2e_test.aln), [`tests/ml/m9_rlvr_e2e_test.aln`](../tests/ml/m9_rlvr_e2e_test.aln).
  - Quantized Q8/Q4 GEMM + PagedAttention, Philox Top-K/Top-P + speculative decode parity, ACR HTTP/SSE OpenAI serving, continuous batching, and closed-loop online GRPO/RLVR with strict `active_handles == 0`.

Generate a signed, machine-readable JSON verification certificate in one command:

```bash
./tests/ml/run_ml_tests.aln verify --cert /tmp/ml_verify_cert.json
```

---

## Performance Engineering and Measured Benchmarks

Alien-ML's C11 CPU runtime (`ext/ml/rt_ops.h`, `ext/ml/alien_ml_rt.c`) and compiler passes (`lib/ml/{cpu_emit,bpe,flash_attn,fuse,runtime}.aln`) pair AVX-512F and AVX2/F16C microkernels with inline batched RPC, fast strided copies, vectorized fusion codegen, and byte-preserving `CONCAT2` KV-cache updates.

### Measured CPU Benchmarks (AMD EPYC Genoa AVX-512F)

Memory columns below report two different metrics: Alien-ML `peak_bytes` is the daemon tensor-pool peak, whereas PyTorch reports full-process RSS.

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-1-light.svg"><img src="assets/bench/ml-1-light.svg" alt="Alien-ML vs PyTorch CPU: Core Ops and Training (ms)" width="390"></picture>
</p>

<!-- BENCH:ML_BENCH_SUMMARY:START -->
- **Graph compile (AMD EPYC-Genoa Processor, 8 threads, 0 leaked handles):** Compiles graph plans **695x–14,590x faster** than PyTorch `2.15.0+cpu` (**0.031–0.117 ms** vs 52.8–1,711 ms).
- **GEMM & fused blocks:** Runs `256x256` GEMM **2.45x faster** (**1,024 GF/s** vs 417 GF/s) and fused RMSNorm+GELU **2.19x faster** (**0.014 ms** vs 0.030 ms).
- **Training & KV decode:** Runs MiniGPT training step **3.01x faster** (**1.45 ms** vs 4.37 ms) and GPT-2 KV decode **2.79x faster** (**0.098 ms/tok** vs 0.275 ms/tok).
<!-- BENCH:ML_BENCH_SUMMARY:END -->

<details>
<summary>Full Alien-ML CPU & quantized inference benchmark tables</summary>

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

### Scale CPU LLM Inference Scorecard (192-vCPU AMD EPYC-Genoa)

Across Llama-3.2 `1B` and `3B` at `8` and `16` threads (`prompt_len=32`, `max_new=16`, `5` reps, full-vocab `128,256` `FP32` and `BF16` parity PASS; raw JSON: [`bench/ml/results_scale.json`](../bench/ml/results_scale.json)):

- **Overall scorecard**: **140 / 144 same-precision wins (`97.2%`)** vs PyTorch oneDNN and `torch.compile`, sweeping `BF16` (`40/40`), `Q8_VNNI` (`24/24`), `Q4_G32` (`16/16`), and `B=4` continuous batching (`32/32`).
- **`BF16` B=1 (vs strongest PyTorch arm: `bf16` eager, `bf16_onednn`, or `compile_bf16`)**:
  - `1B 8T`: `36.24 ms` TTFT (**1.83x** vs `66.45 ms` `bf16_onednn`), `20.05 ms` TPOT (**1.13x** vs `22.58 ms` `bf16_onednn`).
  - `1B 16T`: `26.05 ms` TTFT (**1.61x** vs `41.96 ms` `compile_bf16`), `17.45 ms` TPOT (**1.07x** vs `18.71 ms` `bf16` eager).
  - `3B 8T`: `89.84 ms` TTFT (**1.84x** vs `165.22 ms` `compile_bf16`), `38.18 ms` TPOT (**1.45x** vs `55.29 ms` `bf16_onednn`).
  - `3B 16T`: `58.62 ms` TTFT (**1.68x** vs `98.67 ms` `compile_bf16`), `35.89 ms` TPOT (**1.17x** vs `41.96 ms` `bf16` eager).
- **`Q8_VNNI` & `Q4_G32` B=1**:
  - `3B 8T Q8_VNNI`: `64.28 ms` TTFT / `30.60 ms` TPOT (**2.18x** / **2.70x** vs PyTorch `int8`; **1.57x** / **1.42x** vs `int8_onednn_head`).
  - `1B 16T Q4_G32`: `70.0 tok/s` (`21.32 ms` TTFT / `14.29 ms` TPOT).
  - `3B 16T Q4_G32`: `44.6 tok/s` (`42.44 ms` TTFT / `22.43 ms` TPOT).
- **`B=4` continuous batching (32/32 sweep)**:
  - `1B 16T`: `BF16` `242.0` vs `123.8 tok/s` compile (**1.95x**); `INT8` `244.3` vs `182.6 tok/s` (**1.34x**).
  - `3B 16T`: `BF16` `97.6` vs `56.2 tok/s` (**1.74x**); `INT8` `125.5` vs `97.9 tok/s` (**1.28x**).
- **4 remaining losses (honest breakdown)**:
  - `3B 8T B=1 q8_0` (FP32-act) TTFT vs PyTorch `int8`: `167.48` vs `139.94 ms` (`+19.7%`; `Q8_VNNI` wins `2.18x` at `64.28 ms`).
  - `3B 16T B=1 fp32` TPOT: `83.46` vs `81.39 ms` `fp32_onednn` (`+2.5%`).
  - `3B 16T` continuous-batch `B=1 fp32` step: `76.36` vs `72.17 ms` (`+5.8%`).
  - `1B 16T` continuous-batch `B=1 fp32` step: `32.57` vs `28.87 ms` (`+12.8%` step latency / `-11.3%` throughput).

Additional verified CPU microkernel, compiler, and RecSys capabilities:

- **AVX2/F16C Mixed-Precision & Decode Kernels (`ext/ml/rt_ops.h`)**:
  - Cuts latency by `-88.3%` on FP16 GEMM, `-74.3%` on BF16 GEMM, `-76.6%` on FP32 decode projection, and `-93.9%` on scalar broadcast while preserving exhaustive bit-exact `f16`/`bf16` parity.
- **Compiler & Tokenizer Optimizations**: `-57.4%` BPE encoding latency via merge-rank edge caching (`lib/ml/bpe.aln`) and `-21.5%` FlashAttention-2 forward time via clipped tile bounds (`lib/ml/flash_attn.aln`).
- **RecSys & DLRM Stack (`lib/ml/recsys.aln`, `examples/ml/train_dlrm.aln`, `tests/ml/m9_recsys_dlrm_test.aln`)**:
  - Variable-length jagged `EmbeddingBag` / `EmbeddingBagCollection` with reverse-mode AD, numerically stable `BCEWithLogitsLoss`, Normalized Entropy (NE), and Low-Rank DCN.
  - `RowWiseAdagrad`, `Adagrad`, coupled-L2 `Adam`, DLRM, Two-Tower ESR, and a verified Alien-S-GPU `EmbeddingBag` PTX kernel.

Reproduce the full CPU/GPU benchmark comparison directly via the pure Alien runner (writing [`bench/ml/results.json`](../bench/ml/results.json) with quantized inference results):

```bash
./build/alien-run bench/ml/run_bench.aln --backend auto --threads 8 --iters 20 --warmup 5 --out-json bench/ml/results.json --with-infer
```

---

## Full-Stack Inference and Closed-Loop Online RLVR

**`ml.infer`** unifies formally verified LLM serving and online post-training in a single binary with zero Python and zero serialization between training and serving (full design spec: [`docs/ML-INFER.md`](ML-INFER.md)):

- **Zero-Serialization Shared-Slot Live Train <-> Serve**:
  - Trainer (`autograd`/`optim`/`lora`) and inference engine ([`lib/ml/infer_engine.aln`](../lib/ml/infer_engine.aln), [`lib/ml/infer_model.aln`](../lib/ml/infer_model.aln)) share root-epoch-pinned (`EPOCH_KEEP`) tensor handles via generation-stamped `WeightSnapshot` and `AdapterSnapshot` descriptors.
  - Runs over POSIX SHM SPSC Ring IPC (`ext/ml/rt_shm.h`), eliminating `.safetensors` disk round-trips and mid-stream weight tearing.
- **Formally Verified PagedAttention & Quantized Decode**:
  - Pure `--caps none` 2-phase block table + leaf-only LRU radix prefix cache ([`lib/ml/kv_pager.aln`](../lib/ml/kv_pager.aln)) and `q8_0` / `q8_vnni` (`vpdpbusd`) / `q4_g32/64/128` quantized GEMM ([`lib/ml/quant.aln`](../lib/ml/quant.aln)).
  - Ragged `PAGED_ATTN`, lossless speculative decoding ([`lib/ml/spec_decode.aln`](../lib/ml/spec_decode.aln)), and certified `deftile` PTX kernels (`tile-q4-gemv`, `tile-q8-gemv`, `tile-paged-attn-decode`).
- **Multi-Tenant Zero-Copy LoRA Hot-Swapping & Closed-Loop Online RLVR/GRPO**:
  - Single-binary prefill-once + `infer-fork-rollouts!` copy-on-write rollouts, pure `--caps none` deterministic grading, and GRPO with differentiable Schulman `k3` KL against the frozen base policy (`adapter = nil`).
  - Live in-memory `infer-publish-lora!` and OpenAI-compatible SSE serving ([`lib/ml/infer_openai.aln`](../lib/ml/infer_openai.aln), [`examples/ml/serve_llm.aln`](../examples/ml/serve_llm.aln)).
- **35 Lean 4 `0 sorry` Serving Theorems**:
  - [`lib/ml/verify_paged_kv.aln`](../lib/ml/verify_paged_kv.aln) (18 theorems) and [`lib/ml/verify_infer.aln`](../lib/ml/verify_infer.aln) (17 theorems).
  - Part of the **600 Lean 4 `0 sorry` theorem** corpus (`209` extracted across `10` pure modules + `391` hand-modeled in `bench/verify/ml/*.lean`).

### Measured Inference & RLVR Benchmarks (AMD EPYC Genoa AVX-512F, POSIX SHM SPSC Ring IPC)

- **Quantized Inference, Radix Prefix Cache, CoW Fork & Speculative Decode (`bench/ml/bench_infer.aln`)**:
  - See the auto-generated breakdown in [Measured CPU Benchmarks](#measured-cpu-benchmarks-amd-epyc-genoa-avx-512f) for current FP32 / `Q8_0` / `Q8_VNNI` / `Q4_G32` decode latencies, weight footprint, radix prefix cache speedup, CoW fork rollouts, and speculative decode (greedy token parity against FP32 verified).
- **Closed-Loop Online RLVR (`examples/ml/rlvr_loop_demo.aln`)**:
  - Raises reward from `0.563` baseline to **`0.875` (`+0.313` gain)** over 12 online GRPO + Schulman `k3` KL steps (`fork_shared = 3`, `adapter_ver = 1..13`).
  - Serializes **0 bytes to disk**, with exact live train-serve LoRA parity (`0` skew) and `active_handles = 0`.

```bash
# Run closed-loop online RLVR/GRPO demo, inference benchmark, or serving/RLVR E2E suites
./build/alien-run examples/ml/rlvr_loop_demo.aln
./build/alien-run -O2 bench/ml/bench_infer.aln
./tests/ml/run_ml_tests.aln m9
```

---

<a id="phase-2-nvidia-a100-gpu-stack-445-0-spill-ptx-kernels"></a>
## NVIDIA A100 GPU Stack (1,380 0-Spill PTX Kernels)

The NVIDIA GPU stack integrates **161 self-contained built-in and generated CUDA PTX modules/variants** (`1,380` kernel entries).

All modules are audited by [`tools/scripts/audit-all-ptx-sass.aln`](../tools/scripts/audit-all-ptx-sass.aln) and [`tests/ml/m10_ptx_hygiene_test.aln`](../tests/ml/m10_ptx_hygiene_test.aln) at `0` B spill and `0` B stack on `sm_80`, `sm_89`, and `sm_90`.

These sit alongside the CUDA/Metal/Vulkan Alien modules under `lib/ml/` and GPU certification, fuzz, and stress suites under `tests/ml/`:

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-1-light.svg"><img src="assets/bench/ml-a100-1-light.svg" alt="Alien-ML vs PyTorch A100-80GB: Decode B=1 (ms/tok)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/ml-a100-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/ml-a100-2-light.svg"><img src="assets/bench/ml-a100-2-light.svg" alt="Alien-ML vs PyTorch A100-80GB: Prefill S=512 (ms)" width="390"></picture>
</p>

- **cuBLASLt Tensor Core Epilogues**:
  - *C11 header (`ext/ml/`)*: `rt_cublaslt.h` · *Alien (`lib/ml/`)*: [`cuda_cublaslt.aln`](../lib/ml/cuda_cublaslt.aln)
  - *Capabilities*: Heuristic-cached BF16/F16/F32 GEMM + bias/GELU/ReLU epilogue fusion.
- **FlashAttention-2 Fwd/Bwd/Train/Decode**:
  - *C11 header*: `rt_cuda_flash_attn.h` (37 kernels) · *Alien*: [`cuda_flash_attn.aln`](../lib/ml/cuda_flash_attn.aln)
  - *Capabilities*: Built-in `sm_80`/`sm_90` causal/non-causal FlashAttention-2 (`FLASH_ATTN_FWD`, `FLASH_ATTN_IEEE_FWD/BWD`, and BF16 `FLASH_ATTN_TRAIN_FWD/BWD` with optional token-major `bshd` layout) with CUDA Graph slot validation.
- **Fused Transformer & Skinny-GEMM Ops**:
  - *C11 headers*: `rt_cuda_xform_ops.h` (30 kernels), `rt_cuda_skinny_gemm.h` (5 kernels) · *Alien*: [`cuda_xform_ops.aln`](../lib/ml/cuda_xform_ops.aln)
  - *Capabilities*: Fused RMSNorm/LayerNorm, Softmax/XEnt, SwiGLU, RoPE, KV-append, DecodeAttn, Embed, AdamW, two-pass argmax, skinny-M GEMM, and `ALIEN_ML_STATIC_WEIGHTS=1` FP32 K-major prefill tuning.
- **GPU PagedAttention & W4A16/W8A16 Quant**:
  - *C11 headers*: `rt_cuda_paged_attn.h`, `rt_cuda_quant.h`, `rt_cuda_quant_w4_turbo.h` · *Alien*: [`cuda_paged_attn.aln`](../lib/ml/cuda_paged_attn.aln), [`cuda_quant.aln`](../lib/ml/cuda_quant.aln), [`cuda_quant_w4_turbo.aln`](../lib/ml/cuda_quant_w4_turbo.aln)
  - *Capabilities*: Paged KV decode + W8A16/W4A16 Turbo GEMV kernels.
- **On-GPU Sampling & Training Span Optim**:
  - *C11 headers*: `rt_cuda_sampling.h` (23 kernels), `rt_cuda_optim.h` (12 kernels) · *Alien*: [`cuda_sampling.aln`](../lib/ml/cuda_sampling.aln), [`cuda_optim.aln`](../lib/ml/cuda_optim.aln)
  - *Capabilities*: Device-resident Philox Top-K/Top-P sampling, multi-tensor AdamW/grad-clip, and flat-layout training spans (`OPTIM_TRAIN_SPANS_*`, `OPTIM_TRAIN_SPAN_SUMSQ/ADAMW`, `OPTIM_TRAIN_EMBED_BWD/SUMSQ`, `OPTIM_TRAIN_SPLITK_REDUCE`).
- **Fused Vision Transformer (`ViT-B/16`)**:
  - *C11 header*: `rt_cuda_vit_fused.h` (30 kernels) · *Test*: [`tests/ml/m14_vit_parity_test.aln`](../tests/ml/m14_vit_parity_test.aln)
  - *Capabilities*: Graph-capturable `VIT_PREPARE`, `VIT_PATCHIFY`, `VIT_LN`/`VIT_LN_BWD`, `VIT_ATTN_FWD`/`VIT_ATTN_BWD`, `VIT_COLSUM`, `VIT_EMBED_BWD`, `VIT_TRANSPOSE`, `VIT_ADAMW`, and shape-tuned `VIT_GEMM` ([wire spec](ML.md#52-complete-frozen-v1-wire-protocol-ascii-line-control--private-blob-data-plane)).
- **CUDA Fusion, Memory Planning & Checkpointing**:
  - *Pure slot planner*: `ml.cuda_mem_slots/mem-plan-reuse-slots` (`--caps none`, also re-exported by `ml.cuda_mem_plan`) plans a fixed workspace from tensor byte sizes and inclusive operation lifetimes, returning slot IDs and capacities (or `nil` on invalid inputs) with strict non-overlapping reuse.
  - *Allocation behavior*: uses an expiry heap to minimize slot count (not necessarily total reserved bytes); peak reserved bytes compare preallocated workspaces, and callers supply alignment-adjusted sizes and lifetimes covering all async uses.
  - *C11 headers*: `rt_cuda_graph.h`, `rt_cuda_streams.h`, `rt_cuda_kernels.h` (S15 HBM2e)
  - *Alien*: [`cuda_fuse_lower.aln`](../lib/ml/cuda_fuse_lower.aln), [`cuda_mem_plan.aln`](../lib/ml/cuda_mem_plan.aln), [`cuda_checkpoint.aln`](../lib/ml/cuda_checkpoint.aln), [`cuda_streams.aln`](../lib/ml/cuda_streams.aln)
  - *Capabilities*: Automatic CUDA pointwise/view fusion, in-place buffer aliasing, activation checkpointing, multi-stream overlap, monotonic/safe CUDA Graph lifecycle, 64-bit grid-stride HBM2e kernels, 32k handle slots, and 4 GiB chunked streaming upload/download.
- **RecSys v2, Flash-HSTU, CPU TBE & 4-GPU NCCL**:
  - *C11 headers*: `rt_cuda_recsys.h`, `rt_cuda_recsys_v2.h` (25 kernels), `rt_nccl_p2p.h`, `rt_tbe_ops.h`, `rt_hstu_ops.h`
  - *Alien*: [`cuda_recsys_v2.aln`](../lib/ml/cuda_recsys_v2.aln), [`dist_4gpu.aln`](../lib/ml/dist_4gpu.aln), [`recsys_sharded_4gpu.aln`](../lib/ml/recsys_sharded_4gpu.aln), [`tbe.aln`](../lib/ml/tbe.aln), [`flash_hstu.aln`](../lib/ml/flash_hstu.aln)
  - *Capabilities*: Mixed-precision BF16/F16 RecSys v2, deterministic TBE backward (`SET_DETERMINISTIC`), 4-GPU NCCL P2P / 1F1B / AllToAll sharded DLRM, jagged Flash-HSTU, and CPU INT8/INT4 quantized TBE + bucketed DDP.

### Measured NVIDIA A100-80GB 60-Cell Llama-3 Inference Scorecard

On `NVIDIA A100-SXM4-80GB` (`sm_80`, TF32 disabled, 3 independent processes per arm, interval-overlap / `<3%` tie rule; raw JSON: [`bench/ml/results_a100_infer.json`](../bench/ml/results_a100_infer.json)):

- **Headline result**: Alien-ML (`alien-ml-cuda`) scores **53 wins / 7 ties / 0 PyTorch wins** across the 60-cell Llama-3 (`1B`, `3B`, `8B`) matrix against PyTorch `2.17.0a0` `gpt-fast` (`torch.compile` + CUDA Graphs + Triton `3.8.0` + FlashAttn-2 + cuBLAS `13.5.1`).
- **By stage**:
  - Decode: **35 wins / 1 tie / 0 losses**.
  - Prefill: **18 wins / 6 ties / 0 losses**.
- **By precision**:
  - `W8A16`: **15 / 0 / 0** clean sweep (up to **2.18x** prefill and **1.35x** decode).
  - `W4A16`: **15 / 0 / 0** clean sweep (up to **4.18x** prefill and **2.61x** `B=32` decode).
  - `BF16`: **13 / 2 / 0** (`8B` `S=512` at `33.52` vs `34.62 ms`; `B=1` at `10.04` vs `11.24 ms`, `73.4%` HBM2e peak; ties at `1B S=128` and `8B B=8`).
  - Strict IEEE `FP32`: **10 / 5 / 0** (`9/9` decode wins, `1/6` prefill win, and `5` prefill ties within `0.6%-2.3%`).
- **Key kernel optimizations**:
  - Quantized MMA & GEMV: W8A16/W4A16 tensor-core MMA GEMM (`M > 8`) and batched 4-bit Turbo GEMV.
  - Prefill & attention: native-BSHD `FLASH_ATTN_FWD`, bounded cached cuBLASLt on cuBLAS `13.5.1`, stream-drained cuBLASLt tuning budget, and 64-row CTA FP32 FlashAttention forward.
  - Fused decode: `ROPE_PAGED_KV_WRITE`, 128-bit BF16 GEMV, and fused residual RMSNorm + SwiGLU.
- **Parity & leak gate**: **7/7** parity cases PASS (`f32`/`bf16`/`w8a16`/`w4a16` on `1B`, `f32`/`bf16` on `3B`, `bf16` on `8B`), `active_handles == 0` on every run. See the full 60-cell breakdown in [`docs/benchmarks.md`](benchmarks.md#51-nvidia-a100-80gb-60-cell-llama-3-inference-scorecard).
- **Single-GPU A100-80GB LLM pre-training scorecard ([`bench/ml/results_a100_train.json`](../bench/ml/results_a100_train.json), `8/8` parity-verified wins, `24/24` fresh-process reps PASS vs PyTorch `2.15.0+cu132` `max-autotune-no-cudagraphs` + CUDA Graph + FlashAttention-2 + fused AdamW)**:
  - **`gpt-f32` (strict IEEE FP32, `3/3` exact 5-step reps PASS):** **126.48 ms** (`83.1%` MFU) vs `127.64 ms` (**1.009x**, 5-step grad cosine `1.00000000`, gnorm self-consistency `<= 2.1e-7`, update rel-L2 `<= 5.3e-4`).
  - **`gpt-bf16`:** **15.55 ms** (`42.3%` MFU) vs `16.94 ms` (**1.089x**).
  - **`350m-b4`:** **36.46 ms** (`38.2%` MFU) vs `41.75 ms` (**1.145x**).
  - **`350m-b8`:** **62.27 ms** (`44.7%` MFU) vs `68.34 ms` (**1.097x**).
  - **`1b-v32k` (ckpt):** **64.91 ms** (`32.0%` MFU) vs `81.18 ms` (**1.251x**).
  - **`1b-v128k` (ckpt):** **78.22 ms** (`31.5%` MFU) vs `97.70 ms` (**1.249x**).
  - **`8b-block`:** **44.83 ms** (`32.7%` MFU) vs `56.22 ms` (**1.254x**).
  - **`8b-4layer`:** **76.66 ms** (`36.1%` MFU) vs `96.74 ms` (**1.262x**).
  - **BF16 2-pillar 5-step parity (`21/21` reps PASS):**
    - Closed-loop 5-step relative loss diff: `<= 0.085%` (step-1 gnorm relative diff `<= 0.035%`).
    - Step-1 FP64-gold error: matches PyTorch within `2.0%` (`0.958x-1.020x` PyTorch error).
    - Stable-cell closed-loop step-5 grads (`gpt-bf16`, `8b-block`, `6/6` gated reps PASS): `1.50%-2.15%` rel-L2, cosine `0.99977-0.99989`.
    - Matched-state step-5 replay from PyTorch's step-4 state (with live unzeroed sparse-embed carry-over): relative loss diff `<= 7.1e-5`, grad cosine `0.99981-0.99999`, single-step update rel-L2 `0.84%-2.10%`, weight rel-L2 `<= 0.013%`.
    - Self-consistency checks across all 21 reps: grad-norm self-consistency `<= 2.2e-6`, exact FP64 AdamW self-consistency `<= 3.21e-8` params and `<= 6.22e-6` update.

### Measured 4xA100-40GB Multi-GPU Collectives, TP2/TP4, DP4 FSDP & Zero-Copy DLPack Offload

On `4x NVIDIA A100-SXM4-40GB` PCIe Gen4 x16 (`PHB`, `BF16`, 3 runs, PyTorch `2.17.0a0` with CUDA Graphs + `symm_mem` `one_shot_all_reduce` + matched `NCCL_P2P_LEVEL`, `active_handles == 0`; raw JSON: [`bench/ml/results_a100_multigpu.json`](../bench/ml/results_a100_multigpu.json)):

- **Small-message `BF16` AllReduce (`<= 512 KB`)**:
  - Direct P2P IPC (`W=2`): `4 KB` in `17.79 us` (**1.27x** vs `symm_mem`, **3.71x** vs NCCL); `16 KB` in `21.73 us` (**1.36x** vs `symm_mem`, **3.64x** vs NCCL).
  - Zero-copy Host-SHM DDIO (`W=4`): `4 KB` in `37.68 us` (**1.15x** vs `symm_mem`, **8.59x** vs NCCL); `16 KB` in `47.81 us` (**3.19x** vs `symm_mem`, **7.17x** vs NCCL).
  - Medium messages (`W=4`): `64 KB` (**6.86x** vs NCCL) and `256 KB` (**2.94x** vs NCCL).
  - Large NCCL sizes (`1 MB` / `16 MB` / `64 MB`): both route through NCCL (`0.963x-1.064x`; Alien leads 5, ties 2, PyTorch leads 11 with a `<4%` edge on `W=4` `1 MB` ReduceScatter `0.963x` and `W=4` AllReduce `0.978x-0.984x`).
- **Llama-3 8B `BF16` Tensor Parallel (`10/10` wins)**:
  - `TP2` (`1.07x-1.21x` across all 5 cells): `B=1` `8.85` vs `9.72 ms`, `B=8` `10.22` vs `12.32 ms`, `B=32` `15.36` vs `17.94 ms`, `S=128` `30.24` vs `34.43 ms`, `S=512` `104.01` vs `111.41 ms`.
  - `TP4` decode: `B=1` `7.11` vs `10.72 ms` (**1.51x**), `B=8` `10.01` vs `37.04 ms` (**3.70x**), `B=32` `19.01` vs `43.18 ms` (**2.27x**).
  - `TP4` prefill: `S=128` `60.44` vs `65.22 ms` (**1.08x**), `S=512` `128.96` vs `135.03 ms` (**1.05x**).
- **Overlapped `DP4` FSDP (16-layer Llama-3 1B `BF16`, full-math parity)**:
  - Runs in `1,081.08 ms` (`3,788.8 tok/s`) vs PyTorch `1,086.01 ms` (`3,771.6 tok/s`, **1.005x**).
  - Layer-15 grad sumsq relative diff `1.2e-6` with exact `go0`/`ggu0` match.
- **Zero-Copy DLPack Host CPU Offload (`8` threads, 0 copies, pointer-verified)**:
  - Quantized reward scoring (`q8_vnni`): `0.233 ms` (**1.66x** vs PyTorch `qint8`, **8.23x** vs `fp32`).
  - Batched TBE prep: `0.309 ms` `fp32` (**1.18x**) and `0.341 ms` `int8` (**1.07x**).
  - ANN top-k retrieval: `1.778 ms` Flat (**1.52x**) and `0.672 ms` HNSW (**4.02x**, `0.9875` recall@10).
  - Fused RMSNorm+SwiGLU: `0.215 ms` (**2.16x** vs `torch.compile`, **3.01x** vs eager).

### Measured Multi-GPU 70B Live Serving, RL, Speculative Decoding, Sparse MoE (EP=4/EP=8) & Multimodal Benchmarks

- **4xA100-SXM4-80GB Live OpenAI HTTP/SSE Serving (`Llama-3.3-70B-Instruct` AWQ vs vLLM `0.34.0` & SGLang `1.0.0`; [`results_msl_4gpu_live_serving_oss.json`](../bench/ml/results_msl_4gpu_live_serving_oss.json), `#1` on `37/38` metrics):**
  - **20.57 s** cold start (**4.52x** vLLM `92.88 s`, **6.03x** SGLang `124.02 s`, warm JIT/compile caches across all engines) at **49.29 GiB/GPU** peak footprint vs `71.38 / 70.34 GiB` baseline reservations (`-30.9%` / `-29.9%`).
  - Leads both vLLM and SGLang on throughput, TTFT p50/p99, TPOT p50, E2EL, ITL p50/p99.9, and worst-request stall across all 3 concurrency tiers (`C=1` **56.05 tok/s** [`1.23x`/`1.16x`] with **1.61x / 1.61x** faster TTFT p50 [`380.3 ms`], `C=8` prefix cache **278.47 tok/s** [`1.28x`/`1.16x`] with **2.07x / 1.57x** faster TTFT p50 [`375.0 ms`] and **26.52 ms** ITL p99, `C=32` **277.42 tok/s** [`1.25x`/`1.22x`] with **2,752 ms** TTFT p50 [`2.49x`/`2.97x`], **10,116 ms** TTFT p99 [`1.13x`/`1.08x`], **76.14 ms** TPOT p50 [`1.19x`/`1.02x`], **12,669 ms** E2EL [`1.45x`/`1.42x`], **45.96 ms** ITL p50 [`1.22x`/`1.21x`], **107.66 ms** ITL p99 [`19.87x` vLLM], **111.05 ms** ITL p99.9 [`63.42x` lower than SGLang `7,043 ms`], and **110.63 ms** worst-request max ITL [`19.37x`/`25.53x` lower stall]; SGLang leads only `C=32` raw ITL p99 at `77.79 ms` [`0.72x`], a chunked-prefill mixed-step scheduling trade-off vs SGLang's `<1%` multi-second stalls).
- **4xA100-SXM4-80GB Live OpenAI HTTP/SSE Serving (`Qwen3-235B-A22B-GPTQ-Int4` MoE vs vLLM `0.34.0` & SGLang `1.0.0`; [`results_msl_4gpu_235b_live_serving_oss.json`](../bench/ml/results_msl_4gpu_235b_live_serving_oss.json), `#1` on `37/38` metrics):**
  - **41.18 s** cold start (**4.62x** vLLM `190.43 s`, **3.95x** SGLang `162.63 s`, warm JIT/compile caches across all engines) at **38.10 GiB/GPU** peak footprint vs `71.26 / 71.02 GiB` baseline reservations (`-46.5%` / `-46.4%`).
  - Leads both vLLM and SGLang on throughput, TTFT p50/p99, TPOT p50, E2EL, ITL p50/p99.9, and worst-request stall across all 3 concurrency tiers (`C=1` **78.01 tok/s** [`1.52x`/`1.37x`] with **1.46x / 1.47x** faster TTFT p50 [`263.1 ms`] and **10.84 ms** TPOT, `C=8` **313.96 tok/s** [`1.26x`/`1.17x`] with **1.98x / 1.55x** faster TTFT p50 [`270.9 ms`] and **25.10 ms** ITL p99, `C=32` `fcfs`/`mix-budget=192` **353.88 tok/s** [`1.15x`/`1.14x`] with **2,848 ms** TTFT p50 [`1.44x`/`1.67x`], **6,282 ms** TTFT p99 [`1.08x`/`1.02x`], **61.21 ms** TPOT p50 [`1.19x`/`1.08x`], **10,687 ms** E2EL [`1.24x`/`1.24x`], **47.11 ms** ITL p50 [`1.11x`/`1.14x`], **109.88 ms** ITL p99 [`11.17x` vLLM], **112.24 ms** ITL p99.9 [`36.46x` lower than SGLang `4,092 ms`], and **112.03 ms** worst-request max ITL [`10.97x`/`14.93x` lower stall]; switching default 235B policy from `aged-srpf`/`160` to `fcfs`/`192` traded higher TTFT p50 [`1,869 -> 2,848 ms`], ITL p99/p99.9 [`97.3/97.8 -> 109.9/112.2 ms`], and E2EL [`10,421 -> 10,687 ms`] to win TTFT p99 and TPOT p50, with `--pf-mode aged-srpf` still selectable; SGLang leads only `C=32` raw ITL p99 at `75.35 ms` [`0.69x`]).
- **TP4 OpenAI server API & launcher ([`lib/ml/tp4_oai_server.aln`](../lib/ml/tp4_oai_server.aln), [`tools/scripts/alien-ml-serve.aln`](../tools/scripts/alien-ml-serve.aln)):**
  - `stop` strings (up to `64`) are enforced on the host for streaming and non-streaming requests: nothing after the stop is emitted, the request finishes with `finish_reason: "stop"`, and its KV blocks are released at once.
  - `max_completion_tokens` is accepted and preferred over `max_tokens`, and chat `message.content` accepts OpenAI text-part arrays (non-text parts are rejected with HTTP `400`).
  - Under KV pressure the scheduler preempts the newest running request (LIFO, recompute on requeue with its generated tokens kept), so `max-seqs * max-ctx > nblocks * 16` deployments never stall; a single request larger than the whole pool finishes with `"length"`.
  - `tools/scripts/alien-ml-serve.aln --model <dir>` detects the checkpoint, prints the launch plan, and starts the server ([CLI reference](cli-and-tooling.md#alien-ml-serving-launcher-toolsscriptsalien-ml-servealn)).
- **8xA100-40GB TP8 70B, FSDP8 Pre-Training & 16K-128K Ring FA2 (`16/16` wins vs PyTorch `2.8.0+cu128` + NCCL `2.32.7` [TP8/FSDP8] / `2.27.3` [CP Ring]):**
  - TP8 Llama-3 70B ([`results_8gpu_70b_oss.json`](../bench/ml/results_8gpu_70b_oss.json)): **1.54x** average speedup (**1.47x-1.62x**, `51.0 tok/s` `B=1` / `557.8 tok/s` `B=32`, **0** PyTorch wins across all 5 configs; `B=32` uses eager Host-SHM host wall-clock timing across steps + barrier, `B=1/8` and PyTorch use CUDA Graph GPU events).
  - `BF16` FSDP8 pre-training ([`results_8gpu_train_oss.json`](../bench/ml/results_8gpu_train_oss.json)): **1.42x** average speedup (**1.36x-1.46x**, **0** PyTorch FSDP2 wins across all 6 Llama-3 1B/3B/8B configs).
  - 16K-128K Ring FA2 context-parallel training ([`results_msl_8gpu_cp_ring_oss.json`](../bench/ml/results_msl_8gpu_cp_ring_oss.json), matched NCCL `2.27.3` and matched SplitMix64 `alien_pt_init` initialization): **2.40x** average speedup (**2.16x-2.65x**, **0** PyTorch wins across all 5 `CP=8` and `CP=4xDP=2` configs; peak VRAM `14.5-20.2 GiB` vs PyTorch `13.6-15.3 GiB`, matched loss and `grad_norm` across all 5 cells).
- **2x NVIDIA H100 80GB HBM3 NV18 (`sm_90a`, Hopper Persistent FA3, 70B TP2 & 8B FSDP2 vs PyTorch `2.11.0+cu128`; [`results_msl_2xh100_sm90a_oss.json`](../bench/ml/results_msl_2xh100_sm90a_oss.json)):**
  - Persistent FA3 (`D=128`): **665.4 TF** `BF16` (**1.06x-1.07x** at `S=16384`) and **750.5 TF** `FP8` (**1.19x-1.26x** at `S=16384`; PyTorch SDPA leads `S=2048` at `0.90x-0.97x`); Grouped GEMM (`0.90x-1.01x`), dense GEMM (`0.95x-1.07x`), and fused elementwise (`0.94x-1.04x`) are disclosed in [`docs/benchmarks.md`](benchmarks.md#55-multi-gpu-70b-live-serving-rl-speculative-decoding-sparse-moe-ep4ep8--multimodal-scorecards).
  - 70B TP2 NV18 decode & prefill (**0** PyTorch wins across all 10 configs): **1.15x-1.25x** `BF16` (`1,087.3 tok/s` `B=32`) and **1.21x-1.29x** `FP8` (`1,681.8 tok/s` `B=32`) decode (`77.4` / `475.1 tok/s` W4A16), plus **1.02x-1.07x** prefill (`925.0 TF/gpu` FP8).
  - 8B FSDP2 NV18 training (**0** PyTorch wins across all 4 configs, `grad cos 0.99998`): **1.04x-1.21x** `BF16` (`422.3 TF/gpu`) and **1.04x-1.22x** `FP8` (`446.2 TF/gpu`).
- **4x NVIDIA B300 277 GiB HBM3e NVLink-5 + Grace aarch64 (`sm_103`, vs PyTorch `2.9.0.dev20250828+cu130` Inductor + CUDA Graphs + cuDNN `9.12` + NCCL `2.27.7`; [`results_msl_4xgb300_blackwell_oss.json`](../bench/ml/results_msl_4xgb300_blackwell_oss.json)):**
  - Overall (**1.28x** / `1.2813x` raw and fast-NCCL-normalized geomean over **38** scored cells on a fast `21.5-24.1 us` NCCL host, `0` leaked handles):
    - **32/38** Alien scored median wins (+ **1/1** unscored `1.170x` native 2-CTA `E4M3 FP8` FA4 win) and **30/38** separated non-overlapping wins: **15/15** serving, **4/4** NVLink-5 `16-512 KiB` `multimem` all-reduce, **6/6** NVFP4/MXFP4 GEMMs & GEMV, `BF16 8192^3`, `BF16` FA4 `S=8192`, and `3/4` training cells.
    - **4/4** default DP4/CP4 training median wins (`3/4` separated + `128K` overlapping `1,072.9` vs `1,076.0 ms`) AND **4/4** peak VRAM below PyTorch by default; **5/38** overlapping parity cells (`0.991x-1.021x`).
    - Active WIP (microkernels): **3** separated PyTorch leads (`BF16` `4096^3` `0.998x`, `FP8` `8192^3` `0.989x`, `BF16` FA4 `S=2048` `0.996x`) + `3` overlapping median deficits (`0.991x-0.994x`).
  - Serving, collective, and training wins:
    - **4/4** default 8B training median & VRAM wins (`3/4` sep. + `128K` overlap): **1.81x** DP4 (`151.1` vs `274.2 ms`, `-59.3 GiB`), **1.23x** `32K` (`299.9` vs `369.3 ms`, `69.3` vs `69.9 GiB`), **1.09x** `64K` (`717.6` vs `780.9 ms`, `85.5` vs `88.8 GiB`), **1.003x** `128K` (`1,072.9` vs `1,076.0 ms`, `64.9` vs `66.6 GiB`).
    - Explicit `ALIEN_ML_CP_AC=1` selective checkpointing cuts VRAM further (`110.8/62.3/68.0/47.4 GiB`) at `1.65x` DP4, `1.16x` `32K`, `1.03x` `64K`, and `0.962x` `128K`.
    - **1.69x-2.81x** 70B NVFP4 and **1.28x-2.14x** 405B NVFP4 single-GPU serving; **1.95x-2.04x** TP4 70B `BF16` decode (**3,191 tok/s** `B=32`); **1.37x** TP4 405B `BF16` decode; **4/4** `16-512 KiB` NVLink-5 `multimem` AR (`14.8-22.9 us`, **1.05x-1.45x** vs fast `21.5-24.1 us` NCCL `2.27.7`).
  - GEMM and GEMV results (64-candidate cuBLASLt autotuning, low-TDP top-8 screen for `> 5e11` FLOPs, symmetric `2.5 s` settle):
    - **6/6** separated FP4 wins: `NVFP4` `4096^3` **5,122 TF** (`1.066x`), `8192^3` **7,406 TF** (`1.004x`), `8192x28672` **7,960 TF** (`1.023x`); `MXFP4` `8192^3`/`8192x28672` **7,274 TF** (`1.009x`) / **7,731 TF** (`1.024x`); M=1 `NVFP4` GEMV **1.29x** (`4.03 TB/s`).
    - `BF16` `8192^3`/`8192x28672` (**1,956** / **1,853 TF**, `1.017x` separated / `1.021x` parity); Active WIP on `BF16 4096^3` (`0.998x`), `FP8 8192^3` (`0.989x`), and overlapping `FP8 4096^3` / `8192x28672` (`0.994x` / `0.993x`).
  - Native 2-CTA `cta_group::2` FA4 BF16 & `E4M3 FP8` fwd + zero-stall SS-dK 3-WG `128x32` DB TMA-reduce bwd (`ALIEN_ML_FA4_{SM100,CG2,B256,BWD}=0` toggles):
    - BF16 `S=2048/8192/32768`: `1,073` vs `1,077 TF` (`0.996x` Active WIP), **1,551** vs `1,542 TF` (`1.006x` separated win), `1,658` vs `1,672 TF` (`0.991x` parity, Active WIP); native 2-CTA `E4M3 FP8` (`S=8192`, unscored): **1,854 TF** (`0.5931` vs `0.6941 ms`, **1.170x** separated win).
    - Standalone FA4 diagnostic wins (same-run diagnostic vs cuDNN `9.12`, outside committed 39-cell JSON): `S=4096/8192/16384` CP4 causal bwd (`873` vs `867 TF` `1.007x`, `1,142` vs `1,086 TF` `1.051x`, `1,150` vs `1,116 TF` `1.031x`, `1,258` vs `1,216 TF` `1.034x`) and `S=2048/4096/8192 c=1` fwd (`1.09x-1.46x`).
    - Chunk-weighted CP4 ZigZag bwd estimates (same-run diagnostic, outside committed JSON, Active WIP; CP4 training beats PyTorch): `64K` `16L` `243.99` vs `236.64 ms` (`+7.36 ms`), `128K` `8L` `475.19` vs `455.42 ms` (`+19.77 ms`); standalone deficits: `B=4 S=2048 c=1` bwd, `S=8192 c=0` fwd/bwd, `S=16384` fwd & `c=0` bwd, `S=32768 c=1` fwd.
  - Verification (3 evidence tiers; all 5 GPU/ML source SHA-256s match verbatim across Tier 2 live GPU runs):
    - Tier 1 (4xB300 benchmark JSON, `AC=1`, 2L CP4 parity): captured before the final comment, `qk_scale >= 1e-37f`, and SHM post-reply `clock_gettime` patches (not re-timed on 4xB300); the JSON M15 verifier `script_sha256` was updated post-capture when adding the `1e-40` G2c check (run live in Tier 2).
    - Tier 2 (live GPU verification, matching all 5 GPU/ML source SHA-256s, predating the host SHM deadline patch): 4xB300 (`14/14` `ptxas 13.0` 0-spill, Checks A-H incl. `1e-40`/`1e8` G2c, `DET_PARITY`, 4/4 `compute-sanitizer 13.0`) + 2xA100-80GB (0-skip Check H, `initcheck`, CP2/OOM-guard, M11 PP2, verbatim `nvcc 13.0` PTX).
    - Tier 3 (local host): Stage-2==Stage-3 fixed point, x64 & QEMU AArch64 SHM deadline regression, `gcc`/`clang -Werror`, packed `check-ml-rt-size`, and size-ratchet lint.
    - Checks A-F (`active_handles=0`) cover NVFP4/MXFP4/FP8, `vt_scratch` UAF, peaked GQA-16, `0xFF` FP4 fusions, wide RMSNorm `D=65536`, capture-abort, and 4-GPU NVSwitch-5 `multimem` CG + `<=64 KiB` fallback.
    - Check G (FA4 Fwd): BF16 & native `E4M3 FP8` `Br=128`/`Br=256`/2-CTA `CG2` (`B=1/2`, `Sq=521`, `Sk=528/640`, `qk_scale=1e8` equal-logits=`127`, forced `CG2=1` `256x256`, masked/unmasked NaN V, `CG2=0`, `fa4_fwd_fp8_cg2_launches`).
    - Check G (FA4 Bwd): 3-WG SS-dK (`S=137/256/521`, `521x640` BHSD/BSHD `accum`, `256x640` rect+causal-reject, full-tile `P=0 * dP=+inf`, `FA4_BWD=0`, `+inf` V, L-F1 NaN, CG A/B vs `FA4=0`).
    - Check H (`cp_train_8gpu`, live 4xB300 & 2xA100-80GB strict `alien-run`) covers `H-neg1` missing `world-pg`, `H-neg2` tail `ERR_OOM` rollback, `H-neg-ring` mid-ring `ERR_OOM` rollback, `H-neg3` `DP=2` overlap consensus, and `H-neg4` asymmetric tail OOM peer unwind + retry; live 2xA100 also verifies CP2/OOM-guard & M11 PP2.
    - Mock-driver rollback suite (`tests/ml/m15_cp_rollback_test.aln`, host & 2xA100): `24/24` partial-ring, `21/21` quiescence/single-SYNC/LIFO, `4/4` `TP=2` free, partial `0 < k-a1 < L` rollback + `world=2` consensus, pending-collective, `G3`/`G4` last-slot, `pad-free`, `double-free`, `dl-fail`, `tail+pad`.
    - Determinism & PTX: 3-process + `0->1` flip SHA-256 parity (`BF16`/`FP8`/`NVFP4` GEMM, `FA4` BF16/FP8 Fwd & Bwd), 2-layer shared-weight CP4 parity (`7.0258` vs `7.0257`, `7.0397` vs `7.0397`, grad-norm `2.5164` vs `2.5165`), and `ptxas 13.0` `0 B` stack/spill on `sm_100a` & `sm_103a` across all `14` kernels.
    - Sanitizers: single-GPU `compute-sanitizer 13.0` (`memcheck`/`initcheck`/`synccheck`/`racecheck`) reports `0` errors/hazards across Checks A-E + G (including BF16 & FP8 CG2; skipping multi-GPU Checks F/H, which pass unsanitized on 4 GPUs); `H-neg1`/`H-neg2`/`H-neg-ring` + retry pass `initcheck` (`0` errors) on A100 `sm_80`.
- **4xA100-SXM4-80GB TP4 `BF16` Llama-3 70B Inference ([`results_4gpu_70b_oss.json`](../bench/ml/results_4gpu_70b_oss.json)):**
  - **1.29x** average speedup (**1.13x-1.48x**, **0** PyTorch wins across all 5 `B=1/8/32` decode and `S=128/512` prefill configs vs PyTorch `2.8.0+cu128`).
- **Single-GPU A100-80GB Native FP4 Frontier Models (`Gemma-4-31B` NVFP4 & `GPT-OSS-120B` MXFP4):**
  - `Gemma-4-31B-IT` NVFP4 ([`results_msl_gemma4_31b_nvfp4_oss.json`](../bench/ml/results_msl_gemma4_31b_nvfp4_oss.json)): **1.69x** geomean faster (**1.15x-2.00x**, **0** PyTorch wins) than PyTorch `CUDAGraph` at **1.95x** less VRAM (`29.32` vs `57.25 GiB`, exact `M=19` and `M=96` greedy parity).
  - `GPT-OSS-120B` MXFP4 `128E top-4` ([`results_msl_gpt_oss_120b_mxfp4_oss.json`](../bench/ml/results_msl_gpt_oss_120b_mxfp4_oss.json)): **2.06x** geomean faster (**1.93x-2.24x**, **0** PyTorch+Triton wins; `155.9 tok/s` `B=1` / `831.8 tok/s` `B=32` / `4,578.2 tok/s` prefill in `61.67 GiB` VRAM).
- **8xA100-40GB EP=8 & 4xA100-40GB EP=4 Sparse MoE training (`Qwen3-30B-A3B`, 128E Top-8):**
  - 8xA100 EP=8 ([`results_msl_8gpu_ep8_moe_train_oss.json`](../bench/ml/results_msl_8gpu_ep8_moe_train_oss.json)): **1.65x-1.67x** faster than PyTorch `2.8.0+cu128` across all 6 configs (`291.4` to `3,093.7 ms` vs `482.2` to `5,166.7 ms`, **0** PyTorch wins).
  - 4xA100 EP=4 ([`results_msl_4gpu_ep_moe_train_oss.json`](../bench/ml/results_msl_4gpu_ep_moe_train_oss.json)): **1.46x-1.68x** faster than PyTorch across all 6 configs (**0** PyTorch wins).
- **4xA100-80GB TP4 Llama-3.3-70B Online RL & Lossless Speculative Decoding:**
  - Zero-copy DPO & GRPO ([`results_msl_4gpu_70b_grpo_oss.json`](../bench/ml/results_msl_4gpu_70b_grpo_oss.json)): precision-matched BF16+LoRA vs PyTorch BF16+LoRA (no activation checkpointing) wins all 5 configs (**1.59x** GRPO avg, **1.53x** 5-cell avg, **1.43x-1.47x** DPO, **1.45x** lower peak VRAM `52.70` vs `76.65 GiB/GPU`; model VRAM `0.97x`); companion AWQ W4A16 QLoRA mode delivers **1.73x** GRPO avg and **1.42x-1.46x** DPO at **2.81x** less model VRAM (**0** PyTorch wins).
  - Long-CoT Reasoning RL ([`results_msl_4gpu_70b_reasoning_rl_oss.json`](../bench/ml/results_msl_4gpu_70b_reasoning_rl_oss.json)): **1.52x** avg (**1.63x** peak, **1.78x** rollout) across all 4 configs at **2.79x** less VRAM (**0** PyTorch wins).
  - Lossless speculative decoding ([`results_msl_4gpu_70b_spec_oss.json`](../bench/ml/results_msl_4gpu_70b_spec_oss.json)): **1.54x** geomean faster than PyTorch (**113.9 tok/s** peak, **1.59x** over AR, **0** PyTorch wins).
- **Single-GPU A100-80GB Real Pretrained `Llama-3.1-8B` W4A16 & 500-Step Real-Corpus `BF16` Training ([`results_msl_real_weights_convergence_oss.json`](../bench/ml/results_msl_real_weights_convergence_oss.json)):**
  - `Llama-3.1-8B` W4A16 g128 (`PPL 4.68` vs `4.67` PT W4 / `4.71` BF16 gold, `0.9985` logit cosine): **1.51x** (`B=1`), **2.13x** (`B=8`), and **3.55x** (`B=32`).
  - Paired 500-step real-corpus `BF16`+FP32-master training (`llama-6L-105M`, `0` NaNs, `0.0015` final loss diff): **1.27x** steady-state (`13.71` vs `17.40 ms/step`, **3.17x** cold-to-500-steps).
- **Single-GPU A100-80GB Multimodal Inference (`BF16` vs PyTorch `torch.compile`; [`results_a100_multimodal_oss.json`](../bench/ml/results_a100_multimodal_oss.json)):**
  - Whisper Large v3 (`1.55B`): **11.76x-22.21x** faster (`195.9` vs `4,351.7 ms` at `B=1`).
  - Qwen3-VL-8B ViT: **1.13x-1.82x** faster (`224x224` through `1024x1024`).
  - Flux.1-Schnell (`12B`, dual-stream fusion): **1.29x** (`512` end-to-end) and **1.07x** (`1024` end-to-end), with **0** PyTorch wins across all 9 cells.
- **Single-GPU A100-40GB Tabular `PLE` & `Flash-NODE` Oblivious Trees (CUDA Graph vs PyTorch `2.8.0+cu128` Eager; [`results_a100_tabular.json`](../bench/ml/results_a100_tabular.json)):**
  - Fused `PLE` (`B=4096, D_in=128, K=8`): **3.36x** (`FP32`, `153.7 us`), **7.44x** (`BF16`, `115.6 us`), and **6.99x** (`BF16` + atoms, `125.3 us`).
  - `Flash-NODE` & `NODE` oblivious trees (`d=6`, full step in 1 CUDA Graph): **3.77x** (`FP32`+AdamW `1,150.9 us`), **5.72x** (`TF32`+AdamW `764.8 us`), **6.36x** (`BF16` `622.9 us`), and **5.11x** (`B=4096` `NODE BF16` `899.0 us`, **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Fused GPU Oblivious GBDT (14 pure `--caps none` PTX kernels vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_oblivious.json`](../bench/ml/results_a100_gbdt_oblivious.json)):**
  - Depth-6 tree training (`2.79-61.39 ms`): **3.05x-34.44x** faster than PyTorch Manual CUDAGraph (**3.87x-34.45x** vs eager) across `100k-5M` rows (`61.39 ms/tree` at `5M x 128`).
  - Branchless 100-tree depth-6 inference (`155.6 us` at `100k`, `1.15 ms` at `1M`): **20.13x-57.60x** faster than PyTorch Manual CUDAGraph (**55.72x-417.04x** vs eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Leaf-Wise GPU GBDT (`s64` histogram subtraction, pure `--caps none` PTX vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_hist_leafwise.json`](../bench/ml/results_a100_gbdt_hist_leafwise.json)):**
  - 31-leaf tree training (`2.70-48.18 ms`): **19.29x-218.22x** faster than PyTorch Manual CUDAGraph (**21.65x-218.26x** vs eager) across `100k-5M` rows (`48.18 ms/tree` at `5M x 128`).
  - 100-tree 31-leaf inference (`271.0 us` at `100k`, `1,982.9 us` at `1M`): **29.96x-73.60x** faster than PyTorch Manual CUDAGraph (**54.46x-416.52x** vs eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Multi-Task Vector-Leaf GPU GBDT (pure `--caps none` PTX vs PyTorch `2.8.0+cu128`; [`results_a100_gbdt_multitask.json`](../bench/ml/results_a100_gbdt_multitask.json)):**
  - Depth-6 `T=4/8` multi-task training (`11.81-195.57 ms`): **20.36x-39.47x** faster than PyTorch Manual CUDAGraph (**20.78x-40.27x** vs eager) across `100k-1M` rows.
  - 100-tree 8-task single-traversal inference (`262.8 us` at `100k` = `3.04B` task-preds/s, `2,697.0 us` at `1M`): **11.60x-26.81x** faster than PyTorch Manual CUDAGraph (**15.74x-160.89x** vs eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Low-Rank `DCN-V2` Cross & TensorCore `Bilinear-FM` (CUDA Graph vs PyTorch `2.17.0a0` Eager & Manual CUDAGraph, 5-run median; [`results_a100_recsys_cross.json`](../bench/ml/results_a100_recsys_cross.json)):**
  - Low-rank `DCN-V2` (`B=4096, L=2`, `BF16`): **1.64x** vs CG on `D=1024` fwd (`108.6 us`, **1.79x** eager), **1.17x** vs CG on `D=1024` train (`368.4 us`, **1.99x** eager), **1.57x** vs CG on `D=1024` SiLU train (`372.2 us`, **2.44x** eager), and **1.44x** vs CG on `D=2048, R=256` train (`657.3 us`, **1.50x** eager).
  - TensorCore `Bilinear-FM` (`B=4096, D=1024, R=128`): `BF16` fwd **27.2 us** (**1.46x** vs CG, **3.18x** eager), `BF16` train **95.0 us** (**1.80x** vs CG, **5.37x** eager), and `FP32` train **253.9 us** (**1.37x** vs CG, **2.08x** eager; **0** PyTorch wins across all 7 cells).
- **Single-GPU A100-40GB Multi-Task Fused `BCE` & `Focal` Loss+Grad (CUDA Graph vs PyTorch `2.8.0+cu128`; [`results_a100_recsys_loss.json`](../bench/ml/results_a100_recsys_loss.json)):**
  - Multi-task `BCE` (`29.3-35.8 us`): **2.00x-2.94x** faster than PyTorch Manual CUDAGraph (**14.61x-19.69x** vs eager) across `F32`/`BF16`.
  - Multi-task sigmoid `Focal` (`28.7-33.4 us`): **3.01x-3.35x** faster than PyTorch Manual CUDAGraph (**26.19x-31.44x** vs eager; **0** PyTorch wins across all 6 cells).
- **Single-GPU A100-40GB Listwise Attention, Sparse EmbeddingBag, MMoE Gate & End-to-End 4/6-Kernel RecSys Pipelines:**
  - Listwise Self-Attention & PMA Cross-Attention ([`results_a100_listwise_attn.json`](../bench/ml/results_a100_listwise_attn.json)): **1.22x-1.87x** faster than PyTorch 2.8 Manual CUDAGraph (**1.24x-1.97x** vs eager) across all 8 configs (**0** PyTorch wins).
  - End-to-end 4-kernel RecSys pipeline (`PLE` + `DCN-V2` + `Listwise Attn TC` + `8-task BCE`; [`results_a100_recsys_e2e.json`](../bench/ml/results_a100_recsys_e2e.json)): **73.3-145.0 us** serving (**1.76M req/s** at `B=256`, **1.45x-1.63x** vs CG / **3.47x-6.80x** vs eager) and **462.9-637.6 us** training (**1.18x-1.39x** vs CG / **3.04x-4.07x** vs eager; **0** PyTorch wins).
  - Fused multi-table jagged `EmbeddingBag` + sparse Adagrad ([`results_a100_recsys_sparse_emb.json`](../bench/ml/results_a100_recsys_sparse_emb.json)): **3.46x-15.71x** faster than PyTorch 2.8 Manual CUDAGraph (**5.42x-58.01x** vs eager) across all 7 configs (`20.9-143.8 us` fwd, `655.7-1,168.7 us` train, **0** PyTorch wins).
  - Fused multi-task `MMoE` softmax gate + combine ([`results_a100_recsys_mmoe.json`](../bench/ml/results_a100_recsys_mmoe.json)): **1.18x-3.51x** faster than PyTorch 2.8 Manual CUDAGraph (**1.32x-3.59x** vs eager) across all 8 configs (`63.2-73.7 us` fwd, `173.5-212.0 us` train, **0** PyTorch wins).
  - Full-stack 6-kernel RecSys pipeline (`T=26 EmbeddingBag` + `PLE` + `DCN-V2` + `Listwise Attn` + `8x6 MMoE` + `8-task BCE`; [`results_a100_recsys_fullstack.json`](../bench/ml/results_a100_recsys_fullstack.json)): **145.4-423.0 us** serving (**605k req/s** at `B=256`, **1.73x-1.98x** vs CG / **3.99x-11.57x** vs eager) and **1.20-1.97 ms** training (**2.60M cands/s** at `B=256`, **2.72x-4.23x** vs CG / **6.07x-8.77x** vs eager, **0** PyTorch wins).
- **Single-GPU A100-40GB Fused FP8 `E4M3FN` Quantization, Residual+LN/RMSNorm & TensorCore HSTU Attention:**
  - FP8 quant/transpose/dequant ([`results_a100_fp8_quant_fused.json`](../bench/ml/results_a100_fp8_quant_fused.json)): **4.31x-6.57x** faster than PyTorch 2.8 Manual CUDAGraph (**4.46x-6.79x** vs eager, up to **939 GB/s**, **0** PyTorch wins across all 8 configs).
  - Fused Residual+Bias+LayerNorm/RMSNorm+SiLU ([`results_a100_recsys_fused_ln.json`](../bench/ml/results_a100_recsys_fused_ln.json)): **1.24x-5.06x** faster than PyTorch 2.8 Manual CUDAGraph (**1.63x-5.24x** vs eager, `75.4 us` fwd / `226.2-261.2 us` train, **0** PyTorch wins across all 7 configs).
  - TensorCore fused HSTU sequential attention ([`results_a100_recsys_hstu.json`](../bench/ml/results_a100_recsys_hstu.json)): **4.22x-12.81x** faster fwd (**5.59x-13.24x** vs eager, `35.7-206.3 us`) and **2.24x-5.06x** faster train (**3.22x-5.70x** vs eager, `139.9-562.3 us`, **0** PyTorch wins across all 8 configs).
- **Single-GPU A100-40GB Multi-Tensor Fused `AdamW`, `SwiGLU`/`GeGLU` & `QKV+RoPE` (`26/26` clean sweep vs PyTorch `2.8.0+cu128` CG):**
  - Multi-tensor fused `AdamW` ([`results_a100_recsys_adamw_fused.json`](../bench/ml/results_a100_recsys_adamw_fused.json)): **1.39x-2.89x** faster than PyTorch `AdamW(fused=True)` CG (`1,082.9 us` on `40M` BF16+FP8 dual shadow at `1,200.7 GB/s`, **0** PyTorch wins across all 8 configs).
  - Fused `SwiGLU`/`GeGLU` ([`results_a100_fused_swiglu.json`](../bench/ml/results_a100_fused_swiglu.json)): **1.69x-3.39x** faster fwd (**1.74x-4.01x** eager, `181.9 us` at `1,106.6 GB/s`) and **1.74x-2.14x** faster train (**0** PyTorch wins across all 8 configs).
  - Fused `QKV-Split` + `QK-Norm` + `RoPE` ([`results_a100_fused_qkv_rope.json`](../bench/ml/results_a100_fused_qkv_rope.json)): **4.13x-10.73x** faster fwd and **6.12x-10.92x** faster train (`Qwen3-8B N=8192` **7.58x** CG, `Gemma3 D=256` **10.92x** CG; **0** PyTorch wins across all 10 configs).
  - 9-module Full-Stack RecSys v2 (`HSTU` + `SwiGLU` + `AdamW` in 1 CUDA Graph; [`results_a100_recsys_fullstack_v2.json`](../bench/ml/results_a100_recsys_fullstack_v2.json)): **1.82x-2.13x** faster serving (`218.0-588.0 us`, up to `217.7k req/s`) and **1.35x-1.43x** faster training (`1,235.2-2,033.4 us`, up to `2.01M cands/s`; **0** PyTorch wins across all 5 configs).
- **Single-GPU A100-40GB RecSys & 16-Bit Sequence Ops (in-process FFI multi-run medians vs best-of-6 PyTorch `2.17.0a0`; [`results_a100_recsys.json`](../bench/ml/results_a100_recsys.json), [charts](benchmarks.md#54-nvidia-a100-40gb-recsys--16-bit-sequence-op-benchmarks)):**
  - Overall (`43` cells, `3.0%` tie rule, `43/43` parity PASS): **29** Alien wins, **14** ties, **0** PyTorch wins (**10/10** clean sweep on interleaved `PLAN_RUN`; strictly faster in raw latency on all `43/43` cells).
  - Alien sweeps all `10` interleaved `PLAN_RUN` cells (**1.13x-1.35x** `B=32`/`B=256` `FP32`/`INT8` DLRM infer, **1.31x-1.42x** `B=16 S=32` & `B=64 S=128` HSTU infer/train, and **8.69x-12.59x** sparse-Adagrad DLRM train vs eager-only), all `6` `B=4096` fused DLRM cells (**1.15x-2.78x**), both 4-layer Jagged HSTU cells (**1.22x** `BF16`, **1.10x** `FP32`), all `3` Sparse MoE v2 cells (**1.22x** `FP32`, **1.33x** `BF16`, **1.29x** `F16` vs `cap-padded` compiled PyTorch), `4` of `6` DCN-V2 cells (**1.03x-1.11x**, plus `1.02x` ties on `F16` infer and train), `2` of `6` MMoE cells (**1.05x** `FP32` infer and **1.04x** `F16` train, plus `4` ties at `1.00x-1.03x`), and `ln_dwdb` (**1.17x**, plus `8` HBM2 bandwidth-wall ties at `1.01x-1.03x` including single-pass `colsum`).

---

## Turnkey NVIDIA GPU Runbook (`sm_80+`)

### Hardware-Certification Boundary (Read First)

Be clear about what is already verified on CPU-only hosts vs. what requires a physical NVIDIA GPU:

- **Verified on CPU-only hosts**:
  - Real NVIDIA `ptxas` compilation (`sm_80` PTX 7.0 and `sm_90` PTX 7.8, 0 errors, 0 bytes spills) + `nvdisasm` SASS inspection.
  - Bit-for-bit emitter faithfulness (`ptx_interp(ptx_emit(ir)) == simt_sim(ir)`).
  - C11 runtime daemon under `-fsanitize=address,undefined` with fatal UBSan reports (0 leaks, 0 UB), and the daemon plus all three GPU mocks built that way so clang's `-fsanitize=function` checks every CUDA Driver, `cuBLAS`, and `NCCL` call against the shared `ext/ml/rt_device_abi.h` types.
  - Exact CUDA Driver, `cuBLAS`, and `NCCL` ABI call sequences via `mock_libcuda.so`, `mock_libcublas.so`, and `mock_libnccl.so` (`ALIEN_ML_ALLOW_MOCK=1`).
- **Requires physical silicon (`sm_80+` NVIDIA GPU host)**:
  - Real driver PTX JIT (`cuModuleLoadDataEx`), real GPU VRAM execution, live `cuBLAS` numerical throughput, and live NVLink/PCIe `libnccl.so.2` multi-GPU collectives.

### Step-by-Step Live Silicon Runbook

Run the following on a Linux host with 1+ NVIDIA `sm_80+` GPUs (Ampere A100/RTX 30xx, Hopper H100, etc.):

```bash
# 1. Preflight: verify GPU driver, cuBLAS, NCCL, and optional ptxas
nvidia-smi
ldconfig -p | grep -E 'libcuda\.so\.1|libcublas\.so|libnccl\.so\.2'
command -v ptxas && ptxas --version

# 2. Build Alien toolchain (if not already built), then expose alien-run for shebang scripts.
make all
export PATH="$PWD/build:$PATH"

# 3. Run the CUDA/GPU ML test suite, full ML suite, or turnkey M8 proof certificate
./tests/ml/run_ml_tests.aln cuda
./tests/ml/run_ml_tests.aln all
./tests/ml/run_ml_tests.aln verify --cert /tmp/ml_verify_cert.json

# 4. Run a custom Alien-S-GPU kernel on physical CUDA silicon
./build/alien -O1 --lib-dir lib --file examples/ml/guide/guide_06_cuda_gpu.aln \
  --out-elf /tmp/guide_06_cuda_gpu
/tmp/guide_06_cuda_gpu --call main -- --backend cuda

# 5. Train 2-layer MiniGPT end-to-end on GPU 0 (with cuBLAS GEMM + PTX kernels)
./build/alien -O1 --lib-dir lib --file examples/ml/train_minigpt.aln \
  --out-elf /tmp/train_minigpt
/tmp/train_minigpt --call main -- --backend cuda --device 0 --steps 50

# 6. Train 2-rank DDP MiniGPT across GPU 0 and GPU 1 over real libnccl.so.2
#    (the coordinator automatically pins GPU device <rank> per worker)
./build/alien -O1 --lib-dir lib --file examples/ml/train_ddp_minigpt.aln \
  --out-elf /tmp/train_ddp_minigpt
/tmp/train_ddp_minigpt --call main -- --backend cuda --transport nccl --world 2
```

#### 8-GPU Inference Optimizations vs vLLM / SGLang / llama.cpp (Share-Twin Prefill, Sharded Argmax, Host-Reduced All-Reduce, Qwen3 `tcmoe`)

Measured head-to-head on 8x A100 80 GB over PCIe (no NVLink) against vLLM 0.34, SGLang 1.0, and llama.cpp (CUDA, layer split):

- **Share-twin chunked prefill (`ext/ml/rt_cuda_llama3_tp4_turbo.h`, `lib/ml/llama3_70b_tp4.aln`)**:
  - `LLAMA3_INIT` option `share` opens a second engine over the parked engine's weights, norms, and paged KV pools (`LLAMA3_AUX_SWAP` swaps active and parked engines; only device pointers are borrowed while the lender retains ownership).
  - A `spec=R,share` twin (`R` up to 64) prefills `R` prompt positions per step via `LLAMA3_SPEC_FILL n p t_0 .. t_{R-1}`, then `B=1` decode continues via `LLAMA3_RESUME start tok` on the same KV pool without copying (`l3-aux-swap!`, `l3-spec-prefill!`, `l3-resume!`, bench `--pf 64`).
  - Llama-3.3-70B `TP=8` TTFT: **814 ms** at 512 tokens and **13.9 s** at 8,536 tokens (all six real-prompt answers unchanged).
- **Sharded greedy argmax (`ext/ml/rt_cuda_llama3_argmax.h`, INIT option `am=local`)**:
  - Each rank reduces its vocabulary shard to per-row `(order-preserving key, global index)` records, exchanging compact `W x B x 4 f32` records in one captured all-reduce instead of gathering `[W][B][V / W]` logits (`16 MiB` at `B=64`).
  - Uses the same tie rule as `SAMPLE_ARGMAX` (`LLAMA3_LOGITS` is refused), improving `B >= 8` decode throughput by **+4-9%**.
- **Host-reduced eager all-reduce (`ext/ml/rt_dist_hostred.h`, opt-in `ALIEN_ML_DIST_HOSTRED_BYTES=<min bytes>`)**:
  - CPUs sum rank contributions in rank-order `f32` (bit-identical to the captured two-shot path) across NUMA-local pipelined chunks so each GPU transfers `S` up + `S` down instead of `~1.9 S`.
  - 8 ranks, eager `bf16`: `16 MiB` in **4.95 ms** (vs NCCL SHM `6.30 ms`, sockets `7.21 ms`); `32 MiB` in **9.25 ms** (vs `12.28 ms` / `13.34 ms`). Below `~8 MiB` NCCL SHM matches it, so set `8388608` as the threshold.
- **Qwen3-MoE `tcmoe` (`lib/ml/qwen3_tp8.aln`, `q8-engine-new-tc!`)**:
  - Zero-repack tensor-core grouped 4-bit kernels (`DSTC_MOE_GU` / `DSTC_MOE_DN`) for `B >= 6` decode and prefill, benchmarked with distinct start tokens (`q8-bench-preseed-ex!`, `--seed distinct`).
  - Qwen3-235B-A22B throughput: **687 tok/s** at `B=32` and **814 tok/s** at `B=64`.
- **Verification & benchmarks**: `tests/ml/m11_llama3_twin_test.aln` and `bench/ml/w7/bench_allreduce_hostred_8gpu.aln`.

#### Compute / All-Reduce Overlap (`mb=2`) and Pipeline-Parallel Prefill Twin (`pp`)

- **Compute / All-Reduce Overlap (`ext/ml/rt_cuda_llama3_overlap.h`, `LLAMA3_INIT` option `mb=2`, even batch `>= 4`, bench `--mb 2`)**:
  - Runs two row halves as a ping-pong over two CUDA Graph branches so one half's GEMMs overlap the other half's PCIe all-reduce on one totally ordered high-priority comm branch (`ALIEN_ML_LLAMA3_OV_BLOCKS`, default `4`), keeping full-batch split-K/split-KV plans for bit-identical tokens and logits (`m11_llama3_overlap_test`).
  - 70B `B=64` decode (`TP=4`): **980 / 979 / 812 tok/s** at `512 / 2K / 8K` context (vs vLLM `694 / 662 / 550 tok/s`).
  - 70B `B=64` decode (`TP=8`): **831 / 831 / 828 tok/s** at `512 / 2K / 8K` context.
  - `spec=R,share` prefill twin (`TP=8`): reaches **820 tok/s**.
- **Pipeline-Parallel Prefill Twin (`ext/ml/rt_cuda_llama3_pp.h`, INIT `spec=R,pp` in graph mode `0`, verb `LLAMA3_PP_FILL h n`, `l3-pp-prefill!`, bench `--pf 64 --pp 1`)**:
  - Each rank `s` holds full-width layers `[s L / W, (s + 1) L / W)` and pipelines `R`-row prompt chunks (passing only the residual pair across stage boundaries), then hands each layer's KV heads to the parked TP engine's pools for `l3-resume!` decode.
  - Column-parallel GEMMs match the TP shard plan and row-parallel GEMMs sum across `W` shards via `l3pp_rank_sum` (rank-order `f32`), giving bit-exact parity with the TP engine (`m11_llama3_pp_prefill_test`).
  - 70B single-prompt prefill (`8` stages, `512 / 2K / 8K`): **1,952 / 3,015 / 2,859 tok/s** (vs llama.cpp 8-GPU layer split `564 / 1,611 / 2,199 tok/s`, vLLM TP `~960 tok/s`).
  - 70B single-prompt prefill (`4` stages, `512 / 2K / 8K`): **1,546 / 2,047 / 1,733 tok/s**.
  - Extra memory footprint: full-width weights of `L / W` layers (`~4.4 GB` at `W=8`) plus hand-off staging.

### Inspecting Live `INFO` Telemetry Fields

Calling `(rt/rt-info sess)` queries the daemon's `INFO` RPC. It returns `(ok . fields)` with string keys and values, or `(err . message)` if the RPC fails:

- **`backend`:** `"cuda"` when initialized on GPU (`"cpu"` on host fallback)
- **`device_id` / `device_name`:** Active CUDA device ordinal and sanitized GPU model name (e.g. `NVIDIA_A100-SXM4-80GB`)
- **`sm_arch`:** Detected compute capability target used for PTX emission (e.g. `sm_80`, `sm_90`)
- **`cublas`:** `1` when `libcublas.so.*` loaded and bound to the session stream (`0` if disabled via `ALIEN_ML_NO_CUBLAS=1`)
- **`cublas_calls`:** Total `GEMM`/`BMM` dispatches executed through `cuBLAS`
- **`cuda_launches`:** Total PTX `cuLaunchKernel` dispatches on the session's async stream
- **`cuda_syncs`:** Explicit stream synchronizations (keep low: batched ops run asynchronously on one stream)
- **`cuda_allocs` / `cuda_reuses`:** Raw `cuMemAlloc` count vs. stream-event-safe pool hits (`cuda_reuses` should dominate after step 1)
- **`pool_bytes` / `active_bytes` / `peak_bytes`:** Cached pool bytes, currently live tensor bytes, and high-water mark (resettable via `RESET_PEAK`)
- **`last_batch_ms`:** GPU event-timed duration (ms) of the most recent `BATCH_RUN` execution
- **`vram_free` / `vram_total`:** Live CUDA device free and total VRAM bytes (`cuMemGetInfo_v2`, outside graph capture)
- **`capturing` / `live_graphs`:** `1` during active CUDA Graph capture, and count of currently instantiated live CUDA Graphs
- **`deterministic` / `cublas_workspaces`:** `1` when fixed-order deterministic RecSys backward is active (`ALIEN_ML_DETERMINISTIC=1` / `SET_DETERMINISTIC`), plus attached persistent per-stream 32 MiB cuBLAS workspaces
- **`active_handles`:** Live tensor handle count (must return to `0` after `with-ml-epoch` or clean shutdown)

Useful runtime environment knobs:
- `ALIEN_ML_DEVICE_ID=<n>`: pin the daemon to CUDA device `<n>` (automatically set per rank by `train_ddp_minigpt.aln`).
- `ALIEN_ML_NO_CUBLAS=1`: force fallback from `cuBLAS` to Alien-S-GPU PTX GEMM kernels for A/B numerical comparison.
- `ALIEN_ML_STATIC_WEIGHTS=1`: opt-in inference mode declaring that FP32 `[N, K]` `B` weights passed to packed `XFORM_GEMM` (`M > 8`) are never mutated in place after first use, enabling per-slot-generation K-major transposed copies (`wt[K, N]`) for NN cuBLASLt prefill tuning.
- `ALIEN_ML_ALLOW_MOCK=1`: test-only gate permitting `ALIEN_ML_CUDA_LIB` / `ALIEN_ML_CUBLAS_LIB` / `ALIEN_ML_NCCL_LIB` overrides (logged loudly to `stderr`).

---

<a id="m8-full-stack-verification"></a>
## Full-Stack Verification

Full-stack verification combines formal proofs of pure integer and ownership models with tests of the live ML stack.

The proved modules cover shape/index rules, numeric encodings and counter arithmetic, PyTree donation, GPU control flow and shared memory, and exact-integer fusion laws (not arbitrary tensor programs or floating-point rewrites).

From the repository root, with `build/alien-run`, `build/alien`, `build/alien-verify`, Lean 4, a C11 compiler, and a compiler that can build sanitized programs (such as a Clang with sanitizer runtimes) available:

```bash
export PATH="$PWD/build:$PATH"
./tests/ml/run_ml_tests.aln verify --cert "$PWD/build/ml_verify_cert.json"
```

Verification runner behavior ([`tests/ml/run_ml_tests.aln`](../tests/ml/run_ml_tests.aln)):

- **Scope & certificates**: runs native and Lean verification over all formal proof sources, then formal/runtime parity, differential, runtime hardening, and inference/RLVR fixtures at `-O1`.
  - The JSON records modules, suites, failures, and skips (`PARTIAL` on optional skip, `FAIL` on required failure).
- **Sub-suite modes**: `./tests/ml/run_ml_tests.aln m8` and `./tests/ml/run_ml_tests.aln m9` run under `-O1`, `-O2`, and `-O1` with a 64 KiB heap; runtime hardening checks malformed runtime/checkpoint inputs and local distributed recovery.
- **Sanitizer probing (`san_probe`)**:
  - ASan/UBSan, TSan, and MSan builds (`rt-build-daemon`, `ml.runtime_build`'s `san-cc-for`) probe `ALIEN_ML_SAN_CC`, `ALIEN_ML_SANITIZER_CC`, `clang`, `gcc`, `cc` via [`san_probe`](../lib/SCRIPTING.md#safety-notes).
  - If none work, gates print `[SKIP] <gate>: <reason>` and `rt-build-daemon` returns `(no-sanitizer . reason)` (distinct from `(err . msg)` or `(no-cc . msg)`).
  - Use `ALIEN_ML_SAN_CC` + `ALIEN_ML_SAN_CC_ONLY=1` to restrict compilers (e.g., `ALIEN_ML_SAN_CC=/usr/bin/gcc ALIEN_ML_SAN_CC_ONLY=1`).
- **Fail-closed semantics**: exiting `0` without a pass marker is a skip only with `[SKIP-SUITE] <reason>` and no failure line; zero passing suites fails; any skip yields `PASSED-WITH-SKIPS`.
- **Optional `ptxas` checks**:
  - Set `ALIEN_ML_PTXAS` or put `ptxas` on `PATH` to check `sm_80`/`sm_90` assembly and spills (the Triton auto-tuner requires an absolute path with every parent directory owned by root or the current user and not group/world-writable).
  - Without `ptxas`, assembly is skipped while SIMT, PTX interpreter, and C11 checks still run. Assembly is not GPU execution; use the [live GPU runbook](#turnkey-nvidia-gpu-runbook-sm_80) for silicon testing.

### GPU, Quantized, ViT, OSS Parity & Safety Regression Suite

Run `./tests/ml/run_ml_tests.aln m14` (also included in `./tests/ml/run_ml_tests.aln all`) to execute these regression suites (GPU-only suites report `[SKIP]` cleanly on CPU-only hosts; `./tests/ml/run_ml_tests.aln cuda` and `./tests/ml/run_ml_tests.aln multigpu` enforce physical single-GPU and multi-GPU execution):

- `m14_gap1_quant_mma_test`: W8A16/W4A16 tensor-core MMA GEMM and batched 4-bit Turbo GEMV.
- `m14_gap2_prefill_bshd_cublaslt_test`: Native-BSHD `FLASH_ATTN_FWD` and bounded cached cuBLASLt dispatch.
- `m14_gap3_decode_gemv_fused_test`: Fused `ROPE_PAGED_KV_WRITE`, 128-bit BF16 GEMV, and fused residual RMSNorm + SwiGLU.
- `m14_gap4_cpu_bf16_prefill_test`: CPU BF16/quantized weight-pack prefill and decode paths.
- `m14_gap5_a100_train_parity_test`: A100 training numerical parity probes (`FLASH_ATTN_TRAIN_FWD/BWD` BHSD/BSHD, `OPTIM_TRAIN_*` spans & row-sparse embeddings).
- `m14_gap6_multigpu_dlpack_test`: Multi-GPU P2P/SHM collectives and zero-copy DLPack CPU offload.
- `m14_r62_wpack_release_test`: `CPU_WPACK` registry release on session teardown and fork.
- `m14_vit_parity_test`: ViT-B/16 `VIT_*` fused kernel pack parity and scorecard integrity gate.
- `m14_oss_frameworks_parity_test`: Open-source GPU framework scorecard integrity and `rt_cuda_skinny_gemm.h` / `ALIEN_ML_STATIC_WEIGHTS=1` live CUDA parity.
- `m14_oss_cpu_frameworks_parity_test`: Cross-framework CPU ML parity (`GEMM_EPI` packed BF16 + optional ONNX Runtime / JAX / `llama.cpp`).
- `m14_w34_safety_safetensors_test`: PathGuard jail, safetensors loader hardening, and libFuzzer smoke suite.
- `m14_w5_tbe_vec4_test`: CUDA RecSys `TBE_FWD` / `TBE_BWD_ADAGRAD` `D=64` vec4 parity and graph replay suite.
- `m14_qdecode_ggml_test`, `m14_qdecode_hardening_test`, `m14_qdecode_isa_subset_test`: GGUF `Q8_0` / `Q4_0` block-quantized decode kernels, hostile-input hardening, and ISA-subset builds.

## Module Map & Further Reading

- **Full Architecture & Design Spec**: [`docs/ML.md`](ML.md)
- **Recommendation Systems Guide (DLRM, DCN-V2, Bilinear-FM, MMoE/PLE, HSTU, GBDT & Serving)**: [`docs/RECSYS.md`](RECSYS.md)
- **CPU ANN Retrieval Engine**: [`docs/ML-ANN.md`](ML-ANN.md)
- **Inference & Closed-Loop RLVR Design Spec**: [`docs/ML-INFER.md`](ML-INFER.md)
- **Guide Examples**: [`examples/ml/guide/`](../examples/ml/guide/) (`guide_01_minigpt.aln` .. `guide_06_cuda_gpu.aln`)
- **End-to-End Showcases**:
  - [`examples/ml/train_minigpt.aln`](../examples/ml/train_minigpt.aln), [`examples/ml/train_ddp_minigpt.aln`](../examples/ml/train_ddp_minigpt.aln), [`examples/ml/gpt2_lora_demo.aln`](../examples/ml/gpt2_lora_demo.aln), [`examples/ml/train_dlrm.aln`](../examples/ml/train_dlrm.aln).
  - [`serve_llm.aln` HTTP/SSE self-test](../examples/ml/serve_llm.aln): runs via `./build/alien --acr -O1 --lib-dir lib --file examples/ml/serve_llm.aln --run xa-cli-main`.
- **Standalone Test, Benchmark & Utility Runners**: [`tests/ml/run_ml_tests.aln`](../tests/ml/run_ml_tests.aln), [`bench/ml/run_bench.aln`](../bench/ml/run_bench.aln), and the opt-in native checkpoint/scorecard/recommender CLIs and batching model server in [`tools/aln/`](../tools/aln/README.md) (`make build-aln-tools`).
- **Library Modules (`lib/ml/`, 318 `.aln` modules total; 191 primary domain modules highlighted below)**:
  - **Numeric substrate & formal proofs (14)**:
    - Core: `num.aln`, `math_pure.aln`, `bin_codec.aln`, `philox.aln`, `shape.aln`.
    - Extracted proofs: `verify_num.aln`, `verify_pytree.aln`, `verify_gpu.aln`, `verify_fusion_laws.aln`, `verify_paged_kv.aln`, `verify_infer.aln`, `verify_mem_plan.aln`, `verify_checkpoint.aln`, `verify_tbe_hstu.aln` (209 extracted + 391 hand-modeled in `bench/verify/ml/*.lean` = 600 total, `0 sorry`).
  - **Alien-S-GPU, certifying tile DSL & codegen backends (19)**:
    - IR & DSL: `gpu_ir.aln`, `gpu_fe.aln`, `gpu_verify.aln`, `gpu_bank_check.aln`, `defkernel.aln`, `air_ptx.aln`, `flash_attn.aln`, `triton.aln`, `triton_autotune.aln`, `triton_emit.aln`, `triton_pat.aln`.
    - Simulators & codegen: `simt_sim.aln`, `ptx_emit.aln`, `ptx_parse.aln`, `ptx_interp.aln`, `cpu_emit.aln`, `cpu_lower.aln`, `kernels.aln`, `tensor_kernels.aln`.
  - **CUDA, Apple Metal & Vulkan accelerators (55)**:
    - CUDA ops & quant: `cuda_ops.aln`, `cuda_cublaslt.aln`, `cuda_flash_attn.aln`, `cuda_xform_ops.aln`, `cuda_paged_attn.aln`, `cuda_quant.aln`, `cuda_quant_w4_turbo.aln`, `cuda_quant_mlp.aln` (W8A16/W4A16 rowwise-quantized dense serving MLP), `cuda_kv_quant.aln` (FP8/INT8 KV-quant), `cuda_fp8_quant_fused.aln` (fused FP8 E4M3FN quant/amax/transpose/dequant), `cuda_tbe_quant.aln` (INT4/INT8 rowwise-dequantizing TBE lookup), `cuda_lora.aln` (LoRA/QLoRA).
    - CUDA runtime & planning: `cuda_sampling.aln`, `cuda_optim.aln`, `cuda_optim_ffi.aln`, `cuda_recsys_adamw_fused.aln` (multi-tensor fused AdamW), `cuda_graph.aln`, `cuda_streams.aln`, `cuda_mem_plan.aln`, `cuda_mem_slots.aln`, `cuda_checkpoint.aln`, `cuda_fuse_lower.aln`.
    - CUDA fused RecSys core: `cuda_fuse_recsys.aln`, `cuda_dcn_tc_gemm.aln`, `cuda_dcn_tc_dyn.aln`, `cuda_dcn_quant.aln` (W8A16/W4A16 quantized DCN-V2 serving), `cuda_dlrm_fused.aln`, `cuda_mmoe_fused.aln`, `cuda_optim_guard_fused.aln`, `cuda_recsys_v2.aln`.
    - CUDA RecSys cross, norm & Hopper: `cuda_recsys_cross.aln` (Low-Rank DCN-V2 & Bilinear-FM), `cuda_bfm_tc.aln` (TensorCore `mma.sync` Bilinear-FM), `cuda_recsys_fused_ln.aln` (fused Residual+Bias+LayerNorm/RMSNorm+Act), `cuda_fused_swiglu.aln` (fused SwiGLU/GEGLU/ReGLU), `cuda_fused_qkv_rope.aln` (fused QKV-split + QK-Norm + RoPE), `cuda_recsys_sm90a_pipe.aln` (Hopper `sm_90a` 4-stage `wgmma` + `mbarrier` pipeline).
    - CUDA RecSys loss & gating: `cuda_recsys_loss.aln` (multi-task BCE/Focal loss+grad), `cuda_fused_ce_retrieval.aln` (chunked linear + CE / sampled-softmax retrieval loss), `cuda_retrieval_infonce.aln` (two-tower InfoNCE/Log-Q & L2-norm fwd+bwd), `cuda_listwise_rank_loss.aln` (fused ListNet Softmax-CE & pairwise LambdaRank loss), `cuda_recsys_mmoe.aln` (multi-task MMoE/PLE gate & combine), `cuda_ple_multilevel.aln` (multi-level Tang 2020 PLE L=1..4).
    - CUDA RecSys embedding & attention: `cuda_recsys_sparse_emb.aln` (jagged EmbeddingBag + sparse Adagrad), `cuda_recsys_hstu.aln` (TensorCore HSTU sequential attention), `cuda_hstu_prefix_cache.aln` (prefix-cached multi-candidate Flash-HSTU serving), `cuda_hstu_sm90a.aln` (Hopper `sm_90a` 4-stage `wgmma` Jagged Flash-HSTU), `cuda_listwise_attn.aln`, and `cuda_listwise_attn_tc.aln` (Short-List Self-Attn & PMA Cross-Attn).
    - CUDA tabular, GBDT & Metal/Vulkan: `cuda_ple.aln`, `cuda_node_tree.aln`, `cuda_node_flash.aln`, `cuda_gbdt_oblivious.aln` (14-kernel oblivious GBDT train & branchless infer), `cuda_gbdt_hist_leafwise.aln` (leaf-wise GBDT with `s64` histogram subtraction), `cuda_gbdt_multitask.aln` (multi-task vector-leaf GBDT with missing-value routing), `metal_rt.aln` (Apple Silicon Metal & Vulkan `MTL_*` compute sessions).
  - **Runtime bridge, execution & static planning (17)**:
    - Daemon & exec: `runtime.aln`, `runtime_build.aln`, `runtime_bulk.aln`, `runtime_ffi.aln`, `exec_rt.aln`, `exec_rt_cuda.aln`, `exec_rt_lower.aln`, `exec_wire.aln`, plus C11 daemon [`ext/ml/alien_ml_rt.c`](../ext/ml/alien_ml_rt.c).
    - Fusion & planning: `fuse_rt.aln`, `fuse_rt_cpu.aln`, `fuse_rt_preload.aln`, `fuse_rt_util.aln`, `fuse_rt_wire.aln`, `static_gen.aln`, `static_plan.aln`, `plan_opt_rt.aln`, `plan_dcn_fuse.aln`.
  - **Tensors, autograd, donation, fusion & PyTorch import (12)**: `tensor.aln`, `shape_fast.aln`, `shape_rank.aln`, `ops.aln`, `autograd.aln`, `autograd_index.aln`, `pytree_keys.aln`, `pytree_uniq.aln`, `graph.aln`, `fuse.aln`, `fx_import.aln`, `pt_import.aln`.
  - **Models, mixed precision, GGUF (`Q4_0`/`Q8_0` beating `llama.cpp`), trainers & checkpoints (14)**: `nn.aln`, `optim.aln`, `mixed_precision.aln`, `fp8.aln`, `bpe.aln`, `hf_gpt2.aln`, `hf_llama.aln`, `lora.aln`, `quant.aln`, `gguf.aln`, `ckpt.aln`, `safetensors.aln`, `trainer.aln`, `trainer_core.aln`.
  - **LLM serving, PagedAttention & multi-GPU scale serving (17)**:
    - `kv_pager.aln`, `sampling.aln`, `spec_decode.aln`, `infer_engine.aln`, `infer_engine_publish.aln`, `infer_model.aln`, `infer_openai.aln`, `llama3_70b_tp4.aln`, `llama3_scheduler.aln`, `llama3_serve.aln`, `tp4_qwen3_engine.aln`, `serve_gpu.aln`, `serve_gpu_pack.aln`, `serve_plan_fuse.aln`, `serve_pool.aln`, `serve_quant.aln`.
    - Model auto-detection: [`model_detect.aln`](../lib/ml/model_detect.aln) maps a HuggingFace or local model directory to its family, weight format, exact shard set and bytes, minimum TP degree and matching serving engine, failing closed with `res/Err` (tested by [`tests/ml/m15_model_detect_and_size_test.aln`](../tests/ml/m15_model_detect_and_size_test.aln), which also drives the [`check-ml-rt-size.aln`](../tools/scripts/check-ml-rt-size.aln) `alien-ml-rt` header, embedded-PTX and binary size ratchet).
  - **Data pipelines, FeatPrep, ANN retrieval, RecSys & HSTU (34)**:
    - Data & ANN: `data.aln`, `data_ffi.aln`, `parquet.aln`, `parquet_rt.aln`, `featprep.aln`, `featprep_rt.aln`, `ann.aln`, `ann_rt.aln`.
    - RecSys serving & training: `init.aln`, `ple_cpu.aln`, `recsys.aln`, `eval_recsys.aln`, `ensemble_recsys.aln`, `recsys_layers.aln`, `tabular_layers.aln`, `recsys_models.aln`, `recsys_serve.aln`, `recsys_serve_cli.aln`, `recsys_serve_http.aln`, `recsys_serve_bundle.aln`, `recsys_serve_codec.aln`, `recsys_serve_plan.aln`, `recsys_serve_recommend.aln`, `recsys_serve_util.aln`, `recsys_quant_serve.aln`, `recsys_serve_pool.aln`, `recsys_sharded_4gpu.aln`, `recsys_dataloader.aln`, `recsys_metrics.aln`, `recsys_trainer.aln`, `recsys_emb_cache.aln`.
    - TBE & HSTU: `tbe.aln`, `tbe_rt.aln`, `dyn_emb.aln`, `dyn_emb_rt.aln`, `hybrid_tbe.aln`, `hybrid_tbe_rt.aln`, `flash_hstu.aln`.
  - **Distributed training, online RL & collectives (9)**: `dist.aln`, `dist_comm.aln`, `dist_train.aln`, `dist_4gpu.aln`, `tp4_70b_grpo.aln`, `tp4_70b_grpo_model.aln`, `tp4_70b_grpo_rollout.aln`, `recsys_overlap_sched.aln`, `recsys_sharded_overlap.aln`.

---

## Using Alien-ML with Universal AlienMVC & Verified Privacy (Level 4)

Applications built on Universal AlienMVC can opt into pure `--caps none` ML ranking, warehouse feature export, and streaming AI assist via [`lib/mvc/ml.aln`](../lib/mvc/ml.aln):

- **Policy-checked feature specs (`MvcFeatureSpec`)**: Every feature input column is validated by name against the table's `PrivacyPolicy` (blocking `VIS-OWNER` fields like `email` or `private_notes` and requiring `PURP-ML-RANKING` or `PURP-ML-TRAINING`).
- **Consent- & erasure-filtered WH -> ML export & RecSys/ANN ranking**:
  - `mvc-ml-export-dw-matrix` enforces the live warehouse analytics fence and `PURP-ML-TRAINING` consent before exporting `[N, D]` `DwMlTensor` via `dw.ml_bridge`.
  - `mvc-ml-rank-candidates` pre-filters erased and opted-out subjects before `dw-ann-exact-simd-topk` and `ml.recsys_serve/format-recommend-response`.
- **Policy-checked AI prompt projection & SSE (`ml.infer_openai`)**: `mvc-ai-build-chat-prompt` admits only `PURP-AI-ASSIST` record fields into Llama-3/ChatML templates, and `mvc-ai-stream-tokens` emits UTF-8-safe OpenAI SSE chunks.
- **Reference sample**: See [`examples/alienpic/mvc/alienpic_ml.aln`](../examples/alienpic/mvc/alienpic_ml.aln), the **[App Builder Guide](ALIEN-APP-BUILDER-GUIDE.md)**, and the **[Verified Privacy Guide](ALIEN-PRIVACY-GUIDE.md)**.
