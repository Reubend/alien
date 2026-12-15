#ifndef ALIEN_ML_RT_CUBLASLT_H
#define ALIEN_ML_RT_CUBLASLT_H

/* NVIDIA cuBLASLt 12/13 C ABI. Only the algorithm and heuristic result
 * cross the ABI by size. The other descriptors are library-owned. */
typedef struct cublasLtContext *RtLtHandle;
typedef struct RtLtOpOpaque *RtLtOp;
typedef struct RtLtLayoutOpaque *RtLtLayout;
typedef struct RtLtTransformOpaque *RtLtTransform;
typedef struct RtLtPreferenceOpaque *RtLtPreference;
typedef struct { uint64_t data[8]; } RtLtAlgo;
typedef struct {
    RtLtAlgo algo;
    size_t workspace_size;
    cublasStatus_t state;
    float waves_count;
    int reserved[4];
} RtLtHeuristic;

typedef enum {
    RT_LT_DESC_TRANSA = 3,
    RT_LT_DESC_TRANSB = 4,
    RT_LT_DESC_EPILOGUE = 7,
    RT_LT_DESC_BIAS_POINTER = 8,
    RT_LT_DESC_AUX_POINTER = 11,
    RT_LT_DESC_AUX_LD = 12
} RtLtOpAttr;

typedef enum {
    RT_LT_PREF_MAX_WORKSPACE_BYTES = 1,
    RT_LT_PREF_REDUCTION_SCHEME_MASK = 3
} RtLtPreferenceAttr;

typedef enum { RT_LT_TRANSFORM_TRANSA = 2 } RtLtTransformAttr;

typedef enum {
    RT_LT_NONE = 1,
    RT_LT_BIAS = 4,
    RT_LT_RELU_BIAS = 2 | 4,
    RT_LT_RELU_AUX_BIAS = 2 | 4 | 128,
    RT_LT_GELU_BIAS = 32 | 4,
    RT_LT_GELU_AUX_BIAS = 32 | 4 | 128,
    RT_LT_DRELU_BGRAD = 8 | 16 | 128,
    RT_LT_DGELU_BGRAD = 64 | 16 | 128,
    /* This is Lt BGRADA. The row-major B is passed as Lt's first operand. */
    RT_LT_BGRADB = 256,
    /* CR8-W3 pseudo-epilogue: Lt BIAS, then an in-place SiLU on the output (Lt has no SiLU epilogue). */
    RT_LT_SILU_BIAS = 4 | 0x10000,
    /* CR10-W1: bias-free activations (Lt RELU / GELU, and Lt NONE + in-place SiLU) for POP_LT_GEMM. */
    RT_LT_RELU = 2,
    RT_LT_GELU = 32,
    RT_LT_SILU = 1 | 0x10000
} RtLtEpilogue;

/* The cuBLASLt epilogue that realizes ep (pseudo-epilogues map to the Lt part they run). */
static uint32_t rt_lt_native_epilogue(RtLtEpilogue ep) {
    return ep == RT_LT_SILU_BIAS ? (uint32_t)RT_LT_BIAS : ep == RT_LT_SILU ? (uint32_t)RT_LT_NONE : (uint32_t)ep;
}

/* CR10-W1: true when ep reads (or, for the bgrad epilogues, writes) a length-N bias operand. */
static bool rt_lt_ep_takes_bias(RtLtEpilogue ep) {
    return ep != RT_LT_NONE && ep != RT_LT_RELU && ep != RT_LT_GELU && ep != RT_LT_SILU;
}

/* CR10-W1: true when ep finishes with the in-place SiLU kernel (or the fused SiLU mma kernels). */
static bool rt_lt_ep_has_silu(RtLtEpilogue ep) { return ep == RT_LT_SILU_BIAS || ep == RT_LT_SILU; }

/* True for the forward epilogues (no aux output, no bias gradient). */
static bool rt_lt_ep_forward(RtLtEpilogue ep) {
    return ep == RT_LT_NONE || ep == RT_LT_BIAS || ep == RT_LT_RELU || ep == RT_LT_RELU_BIAS ||
           ep == RT_LT_GELU || ep == RT_LT_GELU_BIAS || ep == RT_LT_SILU || ep == RT_LT_SILU_BIAS;
}

/* True for forward epilogues that read a bias vector. */
static bool rt_lt_ep_has_bias(RtLtEpilogue ep) {
    return ep == RT_LT_BIAS || ep == RT_LT_RELU_BIAS || ep == RT_LT_GELU_BIAS || ep == RT_LT_SILU_BIAS;
}

/* CR11-W1: symbolic-M/N/K fixed-configuration GEMM kernels (zero-stall dynamic-shape route). */
#include "rt_cuda_gemm_sym.h"

/* rt_cuda_plan_ops.h: lazy plan_recsys module load (outside capture). */
static bool rt_cuda_ensure_plan_recsys_mod(RtState *st, char *errcode, char *errbuf, size_t errsz);
/* rt_cuda_tbe_fast.h (plan_recsys module): the SiLU half of RT_LT_SILU_BIAS. */
static bool rt_cr8_silu_inplace(RtState *st, CUdeviceptr x, int64_t n, RtDtype dt, char *errcode, char *errbuf,
                                size_t errsz);

typedef struct {
    int m, n, k, ta, tb, lda, ldb, ldc;
    RtDtype dtype;
    RtLtEpilogue ep;
    int tf32; /* f32 only: "<epilogue>_tf32" selects CUBLAS_COMPUTE_32F_FAST_TF32 */
    int acc;  /* L3: 1 when beta=1.0 (LT_GEMM_ACC with C_in), 0 when beta=0.0 */
} RtLtKey;

/* Plan epilogue callers predate explicit leading dimensions and use packed rows. */
static RtLtKey rt_lt_packed_defaults(RtLtKey key) {
    if (!key.lda) key.lda = key.ta ? key.m : key.k;
    if (!key.ldb) key.ldb = key.tb ? key.k : key.n;
    if (!key.ldc) key.ldc = key.n;
    return key;
}

typedef struct {
    uint64_t used;
    RtLtKey key;
    RtLtOp op;
    RtLtLayout first, second, out, transpose_input;
    RtLtAlgo algo, no_workspace_algo, det_algo;
    size_t workspace_size, det_workspace_size;
    bool has_no_workspace_algo, has_det_algo, prefer_classic, tune_done;
    unsigned int hot_calls, tune_tries;
} RtLtEntry;

#define RT_LT_CACHE_SIZE 256
#define RT_LT_PLAIN_CACHE_SIZE 512
#define RT_LT_GRAPH_RESERVES 16
#define RT_LT_WORKSPACE_BYTES (32 * 1024 * 1024)
#define RT_LT_TUNE_MIN_FMA (UINT64_C(128) * 1024 * 1024)
/* Raise tuning ceilings to 4T FMA so Blackwell-scale GEMMs like [8192,28672,8192] (1.92T) are tuned. */
#define RT_LT_TUNE_MAX_FMA (UINT64_C(4096) * 1024 * 1024 * 1024)
#define RT_LT_PLAIN_TUNE_MAX_FMA (UINT64_C(4096) * 1024 * 1024 * 1024)
#define RT_LT_PREPARE_CANDIDATES 32
#define RT_LT_PLAIN_CANDIDATES 64
#define RT_LT_PREPARE_CANDIDATES_16 RT_LT_PLAIN_CANDIDATES
#define RT_LT_PLAIN_HOT_WINDOW 32
#define RT_LT_HOT_WINDOW RT_LT_PLAIN_HOT_WINDOW
#define RT_LT_TUNE_WARMUPS 2
#define RT_LT_TUNE_SAMPLES 5
/* M3 / L4 / L5: wall-clock tuning deadline, early candidate prune ratio, win margin, and scratch cap. */
#define RT_LT_SELECT_BUDGET_NS UINT64_C(200000000)
#define RT_LT_SELECT_PRUNE_RATIO 1.20f
#define RT_LT_SELECT_WIN_RATIO 0.97f
#define RT_LT_TUNE_SCRATCH_MAX_BYTES (128u * 1024u * 1024u)
#define RT_LT_TUNE_MIN_HITS_DEFAULT 2u
/* A plain search gets RT_LT_PLAIN_BUDGET_SCALE times the cost of timing heuristic #0, clamped
 * to [BUDGET, MAX_BUDGET], for empirical timing-based selection across up to 64 candidates and classic cuBLAS. */
#define RT_LT_PLAIN_BUDGET_NS UINT64_C(80000000)
#define RT_LT_PLAIN_MAX_BUDGET_NS UINT64_C(800000000)
#define RT_LT_PLAIN_BUDGET_SCALE 32
/* Earlier eager work may still be queued; wait this long for it before timing anything. */
#define RT_LT_PLAIN_DRAIN_NS UINT64_C(200000000)
#define RT_LT_PLAIN_TUNE_TRIES 3
enum { RT_LT_EVENT_NOT_READY = 600 };
/* CR11-W8: cublasLtReductionScheme_t bits, cublasLtMatmulAlgoConfigAttributes_t ids. */
enum { RT_LT_RED_INPLACE = 1, RT_LT_RED_COMPUTE_TYPE = 2, RT_LT_RED_OUTPUT_TYPE = 4, RT_LT_RED_ALL = 7 };
enum { RT_LT_ALGO_SPLITK_NUM = 2, RT_LT_ALGO_REDUCTION_SCHEME = 3 };

typedef struct RtLtScratch {
    CUdeviceptr ptr;
    size_t bytes;
    struct RtLtScratch *previous;
} RtLtScratch;

/* cuBLASLt must not share one workspace (nor the BGRADB transpose scratch) between streams that
 * can run concurrently: after STREAM_SET two streams' split-K partials would race. Each stream the
 * dispatcher runs on owns its buffers, allocated outside capture and kept until shutdown. */
typedef struct {
    CUstream stream;
    CUdeviceptr workspace;
    RtLtScratch *scratch;
    CUevent plain_start, plain_stop;
} RtLtStreamBufs;

/* CR15-W3: per-family cold dynamic-M representatives. A family is every RtLtKey field except m and lda; bucket b
 * holds heuristic #0 of M = 2^b (M = 1 .. 65536), so an unseen eager M reuses a resident, already launched
 * algorithm instead of a synchronous cuBLASLt heuristic query (and its lazy kernel load) on the dispatch path. */
#define RT_LT_FAM_BUCKETS 17
#define RT_LT_FAM_CACHE 32
/* Representative kernels are first-launched on the current operands only up to this many FMAs. */
#define RT_LT_FAM_WARM_MAX_FMA (UINT64_C(8) * 1024 * 1024 * 1024)

typedef struct {
    RtLtKey key;
    uint64_t used; /* LRU clock; 0 = free slot */
    uint32_t have, tried, warmed; /* bucket bits with an algorithm / already queried / already warmed */
    RtLtAlgo algo[RT_LT_FAM_BUCKETS];
} RtLtFamily;

struct RtCublasLt {
    void *lib;
    RtLtHandle handle;
    /* pref (and no_workspace_pref) allow only COMPUTE_TYPE split-K; CR11-W8 pref16 allows every reduction
     * scheme for bf16 / f16 heuristics (NULL when the library refuses it). */
    RtLtPreference pref, no_workspace_pref, pref16;
    RtLtTransform transpose;
    RtLtStreamBufs bufs[RT_CUBLAS_MAX_WORKSPACES];
    int n_bufs;
    /* Buffers of freed streams that a live CUDA Graph may still replay against: detached from
     * bufs (so a recycled CUstream address gets fresh buffers) and freed once no graph is live. */
    RtLtStreamBufs *retired;
    int n_retired, cap_retired;
    /* Public graph replay may select any stream and run asynchronously. A
     * private workspace lease keeps each graph disjoint from other graphs
     * and eager GEMMs, even after the capture stream is freed. PLAN_RUN
     * replays are synchronous and share one separate workspace. */
    CUdeviceptr graph_ws[RT_MAX_CGRAPHS];
    CUdeviceptr spare_graph_ws[RT_LT_GRAPH_RESERVES], plan_ws;
    int n_spare_graph_ws;
    RtLtScratch *graph_scratch[RT_MAX_CGRAPHS];
    RtLtStreamBufs spare_transpose, plan_transpose;
    CUevent tune_start, tune_stop;
    CUresult (*event_query)(CUevent);
    CUmodule silu_gemm_mod;
    CUfunction fn_silu_bf16_nn, fn_silu_bf16_nt, fn_silu_f16_nn, fn_silu_f16_nt;
    CUfunction fn_silu32_bf16_nn, fn_silu32_bf16_nt, fn_silu32_f16_nn, fn_silu32_f16_nt;
    CUfunction fn_silu128_bf16_nn, fn_silu128_bf16_nt, fn_silu128_f16_nn, fn_silu128_f16_nt;
    int silu_gemm_state; /* 0 = untested, 1 = loaded, -1 = unavailable/disabled */
    bool plain_enabled;
    uint64_t clock, plain_clock;
    RtLtEntry entries[RT_LT_CACHE_SIZE], plain_entries[RT_LT_PLAIN_CACHE_SIZE];
    int n_plain_entries;
    RtLtFamily fam[RT_LT_FAM_CACHE];
    uint64_t fam_clock;
    cublasStatus_t (*create)(RtLtHandle *);
    cublasStatus_t (*destroy)(RtLtHandle);
    cublasStatus_t (*op_create)(RtLtOp *, cublasComputeType_t, cudaDataType_t);
    cublasStatus_t (*op_destroy)(RtLtOp);
    cublasStatus_t (*op_set)(RtLtOp, RtLtOpAttr, const void *, size_t);
    cublasStatus_t (*layout_create)(RtLtLayout *, cudaDataType_t, uint64_t, uint64_t, int64_t);
    cublasStatus_t (*layout_destroy)(RtLtLayout);
    cublasStatus_t (*pref_create)(RtLtPreference *);
    cublasStatus_t (*pref_destroy)(RtLtPreference);
    cublasStatus_t (*pref_set)(RtLtPreference, RtLtPreferenceAttr, const void *, size_t);
    cublasStatus_t (*transform_create)(RtLtTransform *, cudaDataType_t);
    cublasStatus_t (*transform_destroy)(RtLtTransform);
    cublasStatus_t (*transform_set)(RtLtTransform, RtLtTransformAttr, const void *, size_t);
    cublasStatus_t (*transform)(RtLtHandle, RtLtTransform, const void *, const void *, RtLtLayout,
                                const void *, const void *, RtLtLayout, void *, RtLtLayout, CUstream);
    cublasStatus_t (*heuristic)(RtLtHandle, RtLtOp, RtLtLayout, RtLtLayout,
                               RtLtLayout, RtLtLayout, RtLtPreference, int, RtLtHeuristic *, int *);
    cublasStatus_t (*matmul)(RtLtHandle, RtLtOp, const void *, const void *, RtLtLayout,
                            const void *, RtLtLayout, const void *, const void *, RtLtLayout,
                            void *, RtLtLayout, const RtLtAlgo *, void *, size_t, CUstream);
    /* CR11-W1: optional cublasLtMatmulAlgoCheck (ALIEN_ML_LT_NO_STALL_CACHE bucket reuse) and the
     * symbolic GEMM module with the zero-stall telemetry. */
    cublasStatus_t (*algo_check)(RtLtHandle, RtLtOp, RtLtLayout, RtLtLayout, RtLtLayout, RtLtLayout,
                                 const RtLtAlgo *, RtLtHeuristic *);
    /* CR11-W8: optional algorithm config accessors (ALIEN_ML_GEMM_FP32_REDUCTION rewrites split-K schemes). */
    cublasStatus_t (*algo_cfg_get)(const RtLtAlgo *, int, void *, size_t, size_t *);
    cublasStatus_t (*algo_cfg_set)(RtLtAlgo *, int, const void *, size_t);
    RtSymGemm sym;
};

static void rt_lt_entry_destroy(struct RtCublasLt *lt, RtLtEntry *e) {
    if (e->transpose_input) lt->layout_destroy(e->transpose_input);
    if (e->out) lt->layout_destroy(e->out);
    if (e->second) lt->layout_destroy(e->second);
    if (e->first) lt->layout_destroy(e->first);
    if (e->op) lt->op_destroy(e->op);
}

static void rt_lt_free_scratch(RtState *st, RtLtScratch *scratch) {
    while (scratch) {
        RtLtScratch *previous = scratch->previous;
        st->cu.cuMemFree_v2(scratch->ptr);
        free(scratch);
        scratch = previous;
    }
}

/* Frees one stream's workspace and every scratch generation it still holds. */
static void rt_lt_free_bufs(RtState *st, RtLtStreamBufs *bufs) {
    if (bufs->workspace) st->cu.cuMemFree_v2(bufs->workspace);
    rt_lt_free_scratch(st, bufs->scratch);
    if (bufs->plain_start) st->cu.cuEventDestroy_v2(bufs->plain_start);
    if (bufs->plain_stop) st->cu.cuEventDestroy_v2(bufs->plain_stop);
    memset(bufs, 0, sizeof(*bufs));
}

/* rt_cuda_graph.h marks an aborted capture so an incomplete graph cannot replay. */
static void rt_cgraph_mark_failed(RtState *st);

/* rt_plan.h: true while a compiled plan holds an instantiated PLAN_RUN CUDA Graph exec. */
static bool rt_plan_graph_live(const RtCompiledPlan *pl);

/* True while any CUDA Graph exec exists, a CGRAPH_BEGIN / CGRAPH_END graph or a plan's captured
 * PLAN_RUN graph, since a replay may use any stream's Lt buffers. */
static bool rt_lt_graphs_live(const RtState *st) {
    for (int i = 1; i < RT_MAX_CGRAPHS; ++i) {
        if (st->cgraphs[i].in_use) return true;
    }
    for (int i = 0; i < RT_MAX_PLANS; ++i) {
        if (st->plans[i] && rt_plan_graph_live(st->plans[i])) return true;
    }
    return false;
}

static CUdeviceptr rt_lt_recycle_workspace(RtState *st);

/* After graph destruction, refill the reserve from idle allocations and
 * release retired stream storage once no replay can still reference it. */
static void rt_cublaslt_reap_retired(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || st->cu.is_capturing) return;
    while (lt->n_spare_graph_ws < RT_LT_GRAPH_RESERVES) {
        CUdeviceptr ptr = rt_lt_recycle_workspace(st);
        if (!ptr) break;
        lt->spare_graph_ws[lt->n_spare_graph_ws++] = ptr;
    }
    if (lt->n_retired == 0 || rt_lt_graphs_live(st)) return;
    for (int i = 0; i < lt->n_retired; ++i) rt_lt_free_bufs(st, &lt->retired[i]);
    lt->n_retired = 0;
}

/* STREAM_FREE hook (the stream is already synchronized): detaches the stream's workspace and
 * scratch so neither the 20-entry table nor a recycled CUstream address keeps them. They are
 * freed now, or retired until the last live CUDA Graph is destroyed. */
static void rt_cublaslt_on_stream_free(RtState *st, CUstream stream) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt) return;
    rt_cublaslt_reap_retired(st);
    for (int i = 0; i < lt->n_bufs; ++i) {
        if (lt->bufs[i].stream != stream) continue;
        RtLtStreamBufs gone = lt->bufs[i];
        lt->bufs[i] = lt->bufs[--lt->n_bufs];
        memset(&lt->bufs[lt->n_bufs], 0, sizeof(lt->bufs[lt->n_bufs]));
        if (!rt_lt_graphs_live(st) && !st->cu.is_capturing) {
            rt_lt_free_bufs(st, &gone);
            return;
        }
        if (lt->n_retired == lt->cap_retired) {
            if (lt->cap_retired < 0 || lt->cap_retired > INT_MAX / 2) return;
            int cap = lt->cap_retired ? lt->cap_retired * 2 : 8;
            size_t rbytes = 0;
            if (__builtin_mul_overflow((size_t)cap, sizeof(RtLtStreamBufs), &rbytes)) return;
            RtLtStreamBufs *grown = (RtLtStreamBufs *)realloc(lt->retired, rbytes);
            if (!grown) return; /* Leak rather than free VRAM a live graph may still use. */
            lt->retired = grown;
            lt->cap_retired = cap;
        }
        gone.stream = NULL;
        lt->retired[lt->n_retired++] = gone;
        return;
    }
}

/* Release a complete or partially initialized library before trying the next one. */
static void rt_lt_close_library(struct RtCublasLt *lt) {
    if (lt->pref16) lt->pref_destroy(lt->pref16);
    if (lt->no_workspace_pref) lt->pref_destroy(lt->no_workspace_pref);
    if (lt->pref) lt->pref_destroy(lt->pref);
    if (lt->transpose) lt->transform_destroy(lt->transpose);
    if (lt->handle) lt->destroy(lt->handle);
    if (lt->lib) dlclose(lt->lib);
    lt->pref16 = lt->no_workspace_pref = lt->pref = NULL;
    lt->transpose = NULL;
    lt->handle = NULL;
    lt->lib = NULL;
    lt->algo_check = NULL;
    lt->algo_cfg_get = NULL;
    lt->algo_cfg_set = NULL;
}

static void rt_cublaslt_shutdown(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt) return;
    for (int i = 0; i < RT_LT_CACHE_SIZE; ++i) rt_lt_entry_destroy(lt, &lt->entries[i]);
    for (int i = 0; i < lt->n_plain_entries; ++i) rt_lt_entry_destroy(lt, &lt->plain_entries[i]);
    rt_lt_close_library(lt);
    for (int i = 0; i < lt->n_bufs; ++i) rt_lt_free_bufs(st, &lt->bufs[i]);
    for (int i = 0; i < lt->n_retired; ++i) rt_lt_free_bufs(st, &lt->retired[i]);
    for (int i = 1; i < RT_MAX_CGRAPHS; ++i) {
        if (lt->graph_ws[i]) st->cu.cuMemFree_v2(lt->graph_ws[i]);
        rt_lt_free_scratch(st, lt->graph_scratch[i]);
    }
    rt_lt_free_bufs(st, &lt->spare_transpose);
    rt_lt_free_bufs(st, &lt->plan_transpose);
    for (int i = 0; i < lt->n_spare_graph_ws; ++i) st->cu.cuMemFree_v2(lt->spare_graph_ws[i]);
    if (lt->plan_ws) st->cu.cuMemFree_v2(lt->plan_ws);
    if (lt->tune_start) st->cu.cuEventDestroy_v2(lt->tune_start);
    if (lt->tune_stop) st->cu.cuEventDestroy_v2(lt->tune_stop);
    if (lt->silu_gemm_mod && st->cu.cuModuleUnload) st->cu.cuModuleUnload(lt->silu_gemm_mod);
    rt_sym_gemm_unload(st, &lt->sym);
    free(lt->retired);
    free(lt);
    st->cublaslt = NULL;
}

/* CR11-W8: the bf16 / f16 preference. Restricting 16-bit heuristics to COMPUTE_TYPE split-K (pref) hides the
 * INPLACE split-K Tensor Core kernels cuBLAS itself runs on huge-K and unaligned (align1 / align2) shapes, which
 * left 16x16-tile kernels about 30x slower than cublasGemmEx. Optional: without it 16-bit keeps pref. */
static void rt_lt_create_pref16(struct RtCublasLt *lt) {
    const uint64_t workspace = RT_LT_WORKSPACE_BYTES;
    const uint32_t all = RT_LT_RED_ALL;
    if (lt->pref_create(&lt->pref16) != CUBLAS_STATUS_SUCCESS) {
        lt->pref16 = NULL;
        return;
    }
    if (lt->pref_set(lt->pref16, RT_LT_PREF_MAX_WORKSPACE_BYTES, &workspace, sizeof(workspace)) != CUBLAS_STATUS_SUCCESS ||
        lt->pref_set(lt->pref16, RT_LT_PREF_REDUCTION_SCHEME_MASK, &all, sizeof(all)) != CUBLAS_STATUS_SUCCESS) {
        lt->pref_destroy(lt->pref16);
        lt->pref16 = NULL;
    }
}

/* dlopen alone cannot establish compatibility: creation and preferences may fail. */
static bool rt_lt_open_library(struct RtCublasLt *lt, const char *name, char *errbuf, size_t errsz) {
    lt->lib = dlopen(name, RTLD_NOW | RTLD_LOCAL);
    if (!lt->lib) {
        snprintf(errbuf, errsz, "could not load cuBLASLt: %s", dlerror());
        return false;
    }
#define RT_LT_LOAD(field, name) \
    if (!(lt->field = dlsym(lt->lib, "cublasLt" name))) { \
        snprintf(errbuf, errsz, "missing cuBLASLt symbol cublasLt%s", name); \
        goto fail; \
    }
    RT_LT_LOAD(create, "Create")
    RT_LT_LOAD(destroy, "Destroy")
    RT_LT_LOAD(op_create, "MatmulDescCreate")
    RT_LT_LOAD(op_destroy, "MatmulDescDestroy")
    RT_LT_LOAD(op_set, "MatmulDescSetAttribute")
    RT_LT_LOAD(layout_create, "MatrixLayoutCreate")
    RT_LT_LOAD(layout_destroy, "MatrixLayoutDestroy")
    RT_LT_LOAD(pref_create, "MatmulPreferenceCreate")
    RT_LT_LOAD(pref_destroy, "MatmulPreferenceDestroy")
    RT_LT_LOAD(pref_set, "MatmulPreferenceSetAttribute")
    RT_LT_LOAD(transform_create, "MatrixTransformDescCreate")
    RT_LT_LOAD(transform_destroy, "MatrixTransformDescDestroy")
    RT_LT_LOAD(transform_set, "MatrixTransformDescSetAttribute")
    RT_LT_LOAD(transform, "MatrixTransform")
    RT_LT_LOAD(heuristic, "MatmulAlgoGetHeuristic")
    RT_LT_LOAD(matmul, "Matmul")
#undef RT_LT_LOAD
    lt->algo_check = dlsym(lt->lib, "cublasLtMatmulAlgoCheck"); /* optional */
    lt->algo_cfg_get = dlsym(lt->lib, "cublasLtMatmulAlgoConfigGetAttribute"); /* optional */
    lt->algo_cfg_set = dlsym(lt->lib, "cublasLtMatmulAlgoConfigSetAttribute"); /* optional */
    const uint64_t workspace = RT_LT_WORKSPACE_BYTES, no_workspace = 0;
    /* Keep split-K intermediates in the FP32 compute type. */
    const uint32_t reduction = 2; /* CUBLASLT_REDUCTION_SCHEME_COMPUTE_TYPE */
    cublasStatus_t status = lt->create(&lt->handle);
    if (status == CUBLAS_STATUS_SUCCESS && !lt->handle) {
        snprintf(errbuf, errsz, "cuBLASLt returned an empty handle");
        goto fail;
    }
    if (status == CUBLAS_STATUS_SUCCESS) status = lt->pref_create(&lt->pref);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->pref_set(lt->pref, RT_LT_PREF_MAX_WORKSPACE_BYTES, &workspace, sizeof(workspace));
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->pref_set(lt->pref, RT_LT_PREF_REDUCTION_SCHEME_MASK, &reduction, sizeof(reduction));
    if (status == CUBLAS_STATUS_SUCCESS) status = lt->pref_create(&lt->no_workspace_pref);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->pref_set(lt->no_workspace_pref, RT_LT_PREF_MAX_WORKSPACE_BYTES, &no_workspace, sizeof(no_workspace));
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->pref_set(lt->no_workspace_pref, RT_LT_PREF_REDUCTION_SCHEME_MASK, &reduction, sizeof(reduction));
    if (status != CUBLAS_STATUS_SUCCESS) {
        snprintf(errbuf, errsz, "cuBLASLt initialization failed: status=%d", status);
        goto fail;
    }
    rt_lt_create_pref16(lt);
    return true;

fail:
    rt_lt_close_library(lt);
    return false;
}

/* Parses ALIEN_ML_LT_TUNE_MIN_HITS: strict ASCII digits '1'..'9' followed by '0'..'9' in 1..1000000,
 * rejecting whitespace, signs, and invalid values (falling back to default 2). */
static unsigned int rt_lt_parse_tune_min_hits(const char *env) {
    if (!env || env[0] < '1' || env[0] > '9') return RT_LT_TUNE_MIN_HITS_DEFAULT;
    uint64_t v = 0;
    for (const char *p = env; *p; ++p) {
        if (*p < '0' || *p > '9') return RT_LT_TUNE_MIN_HITS_DEFAULT;
        v = v * 10u + (uint64_t)(*p - '0');
        if (v > 1000000u) return RT_LT_TUNE_MIN_HITS_DEFAULT;
    }
    return (unsigned int)v;
}

/* Minimum hit count before empirical autotuning of an epilogue cuBLASLt shape (cached per RtState). */
static unsigned int rt_lt_tune_min_hits(RtState *st) {
    if (st && st->lt_tune_min_hits_cached != 0u) return st->lt_tune_min_hits_cached;
    unsigned int v = rt_lt_parse_tune_min_hits(getenv("ALIEN_ML_LT_TUNE_MIN_HITS"));
    if (st) st->lt_tune_min_hits_cached = v;
    return v;
}

static bool rt_cublaslt_init(RtState *st, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = calloc(1, sizeof(*lt));
    if (!lt) {
        snprintf(errbuf, errsz, "could not allocate cuBLASLt state");
        return false;
    }
    /* Even without Lt, classic cuBLAS can reserve isolated graph workspaces. */
    st->cublaslt = lt;
    (void)rt_lt_tune_min_hits(st);
    (void)rt_sym_gemm_no_stall_cache(st);
    /* CR11-W1: load the symbolic GEMM module at startup, so no dispatch ever loads it. */
    if (rt_sym_gemm_mode() != RT_SYM_MODE_OFF) (void)rt_sym_gemm_ensure(st, &lt->sym);
    const char *allow_mock = getenv("ALIEN_ML_ALLOW_MOCK");
    const char *mock_lt = getenv("ALIEN_ML_CUBLASLT_LIB");
    if (allow_mock && strcmp(allow_mock, "1") == 0 && mock_lt && mock_lt[0] != '\0') {
        if (!rt_lt_open_library(lt, mock_lt, errbuf, errsz)) return false;
        const char *no_lt = getenv("ALIEN_ML_NO_CUBLASLT_GEMM");
        lt->plain_enabled = !no_lt || strcmp(no_lt, "1") != 0;
        if (st->cu.dl_handle)
            (void)rt_cublas_load_sym(st->cu.dl_handle, "cuEventQuery", &lt->event_query);
        return true;
    }
    static const char *const candidates[] = {"libcublasLt.so.13", "libcublasLt.so.12", "libcublasLt.so"};
    size_t first = rt_cublas_driver_supports_v13(st) ? 0 : 1;
    for (size_t i = first; i < sizeof(candidates) / sizeof(candidates[0]); ++i) {
        if (!rt_lt_open_library(lt, candidates[i], errbuf, errsz)) continue;
        const char *no_lt = getenv("ALIEN_ML_NO_CUBLASLT_GEMM");
        lt->plain_enabled = !no_lt || strcmp(no_lt, "1") != 0;
        if (st->cu.dl_handle)
            (void)rt_cublas_load_sym(st->cu.dl_handle, "cuEventQuery", &lt->event_query);
        return true;
    }
    return false;
}

/* Returns the current stream's workspace and scratch, allocating the workspace on first use.
 * NULL (with errbuf set) during capture of a stream that never ran cuBLASLt, or on OOM. */
static RtLtStreamBufs *rt_lt_stream_bufs(RtState *st, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    for (int i = 0; i < lt->n_bufs; ++i) {
        if (lt->bufs[i].stream == st->cu.stream) return &lt->bufs[i];
    }
    if (st->cu.is_capturing) {
        snprintf(errbuf, errsz, "cuBLASLt has no workspace on this stream; prepare or run it before CUDA Graph capture");
        return NULL;
    }
    if (lt->n_bufs >= RT_CUBLAS_MAX_WORKSPACES) {
        snprintf(errbuf, errsz, "cuBLASLt workspace table is full (%d streams)", RT_CUBLAS_MAX_WORKSPACES);
        return NULL;
    }
    CUdeviceptr workspace = 0;
    CUresult result = st->cu.cuMemAlloc_v2(&workspace, RT_LT_WORKSPACE_BYTES);
    if (result != CUDA_SUCCESS) {
        snprintf(errbuf, errsz, "cuBLASLt workspace allocation failed: CUDA status=%d", result);
        return NULL;
    }
    st->cuda_allocs++;
    RtLtStreamBufs *bufs = &lt->bufs[lt->n_bufs++];
    bufs->stream = st->cu.stream;
    bufs->workspace = workspace;
    bufs->scratch = NULL;
    return bufs;
}

typedef RtLtStreamBufs RtLtStreamWs;
static RtLtStreamWs *rt_lt_stream_ws(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    RtLtStreamBufs *bufs = rt_lt_stream_bufs(st, errbuf, errsz);
    if (!bufs && errcode) strcpy(errcode, st->cu.is_capturing ? "ERR_CAPTURE" : "ERR_CUDA");
    return bufs;
}

/* Grow geometrically. Keep older addresses while graphs can reference them. */
static bool rt_lt_prepare_transpose(RtState *st, RtLtStreamBufs *bufs, size_t needed, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    if (bufs->scratch && bufs->scratch->bytes >= needed) return true;
    if (st->cu.is_capturing) {
        snprintf(errbuf, errsz, "cuBLASLt transpose scratch is cold on this stream; run it before CUDA Graph capture");
        return false;
    }
    if (!lt->transpose) {
        RtLtTransform desc = NULL;
        const int32_t trans = CUBLAS_OP_T;
        cublasStatus_t status = lt->transform_create(&desc, CUDA_R_32F);
        if (status == CUBLAS_STATUS_SUCCESS)
            status = lt->transform_set(desc, RT_LT_TRANSFORM_TRANSA, &trans, sizeof(trans));
        if (status != CUBLAS_STATUS_SUCCESS) {
            if (desc) lt->transform_destroy(desc);
            snprintf(errbuf, errsz, "cuBLASLt transpose setup failed: status=%d", status);
            return false;
        }
        lt->transpose = desc;
    }
    RtLtScratch *scratch = calloc(1, sizeof(*scratch));
    if (!scratch) {
        snprintf(errbuf, errsz, "could not allocate cuBLASLt transpose state");
        return false;
    }
    size_t capacity = bufs->scratch ? bufs->scratch->bytes : 256;
    while (capacity < needed) {
        if (capacity > SIZE_MAX / 2u) { capacity = needed; break; }
        capacity *= 2u;
    }
    CUresult result = st->cu.cuMemAlloc_v2(&scratch->ptr, capacity);
    if (result != CUDA_SUCCESS) {
        snprintf(errbuf, errsz, "cuBLASLt transpose allocation failed: CUDA status=%d", result);
        free(scratch);
        return false;
    }
    scratch->bytes = capacity;
    scratch->previous = bufs->scratch;
    bufs->scratch = scratch;
    st->cuda_allocs++;
    /* Older generations stay while any graph (CGRAPH or plan) may replay against them. */
    if (rt_lt_graphs_live(st)) return true;
    rt_lt_free_scratch(st, scratch->previous);
    scratch->previous = NULL;
    return true;
}

static cublasStatus_t rt_lt_bind_aux(struct RtCublasLt *lt, RtLtOp op, RtSlot *bias, RtSlot *aux) {
    cublasStatus_t status = CUBLAS_STATUS_SUCCESS;
    if (bias) {
        void *ptr = (void *)(uintptr_t)bias->dev_ptr;
        status = lt->op_set(op, RT_LT_DESC_BIAS_POINTER, &ptr, sizeof(ptr));
    }
    if (status == CUBLAS_STATUS_SUCCESS && aux) {
        void *ptr = (void *)(uintptr_t)aux->dev_ptr;
        status = lt->op_set(op, RT_LT_DESC_AUX_POINTER, &ptr, sizeof(ptr));
    }
    return status;
}

static cublasStatus_t rt_lt_matmul_raw_ex(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *e,
                                          const void *first, const RtSlot *a, const void *c_in, void *out,
                                          float beta, const RtLtAlgo *algo, size_t workspace_size) {
    const float alpha = 1.0f;
    struct RtCublasLt *lt = st->cublaslt;
    return lt->matmul(lt->handle, e->op, &alpha, first, e->first,
                      (const void *)(uintptr_t)a->dev_ptr, e->second, &beta, c_in, e->out,
                      out, e->out, algo, (void *)(uintptr_t)bufs->workspace, workspace_size, st->cu.stream);
}

static cublasStatus_t rt_lt_matmul_raw(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *e,
                                      const void *first, const RtSlot *a, void *out,
                                      const RtLtAlgo *algo, size_t workspace_size) {
    return rt_lt_matmul_raw_ex(st, bufs, e, first, a, out, out, 0.0f, algo, workspace_size);
}

/* CR11-W8: true for the bf16 / f16 keys whose heuristics may use every split-K reduction scheme. */
static bool rt_lt_key_16bit(RtLtKey key) { return key.dtype == DT_BF16 || key.dtype == DT_F16; }

/* ALIEN_ML_GEMM_FP32_REDUCTION=1: rewrites a split-K candidate that reduces in the 16-bit output type (INPLACE or
 * OUTPUT_TYPE) into a COMPUTE_TYPE (FP32) reduction, lowering the split count until the FP32 partials fit the
 * workspace; cublasLtMatmulAlgoCheck validates the result. False when the candidate must be dropped. */
static bool rt_lt_fp32_reduce(struct RtCublasLt *lt, const RtLtEntry *e, RtLtHeuristic *h) {
    uint32_t red = 0, compute = RT_LT_RED_COMPUTE_TYPE;
    int32_t splits = 1;
    size_t got = 0;
    if (!lt->algo_cfg_get || lt->algo_cfg_get(&h->algo, RT_LT_ALGO_REDUCTION_SCHEME, &red, sizeof(red), &got) !=
            CUBLAS_STATUS_SUCCESS) return false;
    if (!(red & (RT_LT_RED_INPLACE | RT_LT_RED_OUTPUT_TYPE))) return true;
    RtLtAlgo algo = h->algo;
    if (!lt->algo_cfg_set || !lt->algo_check ||
        lt->algo_cfg_get(&algo, RT_LT_ALGO_SPLITK_NUM, &splits, sizeof(splits), &got) != CUBLAS_STATUS_SUCCESS ||
        lt->algo_cfg_set(&algo, RT_LT_ALGO_REDUCTION_SCHEME, &compute, sizeof(compute)) != CUBLAS_STATUS_SUCCESS)
        return false;
    uint64_t partial = (uint64_t)e->key.m * (uint64_t)e->key.n * sizeof(float);
    for (int pass = 0; pass < 2; ++pass) {
        if (pass) {
            uint64_t fit = RT_LT_WORKSPACE_BYTES / partial;
            if (fit >= (uint64_t)splits) fit = (uint64_t)splits - 1;
            splits = (int32_t)fit;
            if (splits < 2 || lt->algo_cfg_set(&algo, RT_LT_ALGO_SPLITK_NUM, &splits, sizeof(splits)) !=
                                  CUBLAS_STATUS_SUCCESS) return false;
        }
        RtLtHeuristic res;
        memset(&res, 0, sizeof(res));
        if (lt->algo_check(lt->handle, e->op, e->first, e->second, e->out, e->out, &algo, &res) ==
                CUBLAS_STATUS_SUCCESS && res.state == CUBLAS_STATUS_SUCCESS && res.workspace_size <= RT_LT_WORKSPACE_BYTES) {
            h->algo = algo;
            h->workspace_size = res.workspace_size;
            return true;
        }
    }
    return false;
}

/* Appends the candidates of extra that out[0..*count) lacks, up to cap. */
static void rt_lt_merge_heuristics(RtLtHeuristic *out, int *count, int cap, const RtLtHeuristic *extra, int n) {
    for (int i = 0; i < n && *count < cap; ++i) {
        bool dup = false;
        for (int j = 0; j < *count && !dup; ++j) dup = memcmp(&out[j].algo, &extra[i].algo, sizeof(extra[i].algo)) == 0;
        if (!dup) out[(*count)++] = extra[i];
    }
}

/* CR11-W8: the heuristic candidates (best first) of a descriptor set. f32 queries pref unchanged. bf16 / f16 list
 * pref16's candidates (every reduction scheme, the kernels cublasGemmEx and PyTorch run) first, then pref's
 * distinct COMPUTE_TYPE-only ones so empirical tuning compares both; ALIEN_ML_GEMM_FP32_REDUCTION=1 then rewrites
 * (or drops) every candidate that would reduce split-K partials in the 16-bit output type. */
static cublasStatus_t rt_lt_heuristics(struct RtCublasLt *lt, const RtLtEntry *e, RtLtHeuristic *out, int cap,
                                       int *count) {
    *count = 0;
    bool fp32 = rt_gemm_fp32_reduction();
    if (!rt_lt_key_16bit(e->key) || !lt->pref16 ||
        (fp32 && (!lt->algo_cfg_get || !lt->algo_cfg_set || !lt->algo_check))) {
        cublasStatus_t s = lt->heuristic(lt->handle, e->op, e->first, e->second, e->out, e->out, lt->pref, cap, out, count);
        if (*count < 0) *count = 0;
        if (*count > cap) *count = cap;
        return s;
    }
    RtLtHeuristic extra[RT_LT_PREPARE_CANDIDATES_16];
    if (cap > RT_LT_PREPARE_CANDIDATES_16) cap = RT_LT_PREPARE_CANDIDATES_16;
    int n16 = 0, n = 0, first = cap >= 4 ? cap - cap / 4 : cap;
    cublasStatus_t s16 = lt->heuristic(lt->handle, e->op, e->first, e->second, e->out, e->out, lt->pref16,
                                       first, out, &n16);
    if (n16 < 0) n16 = 0;
    if (n16 > first) n16 = first;
    *count = s16 == CUBLAS_STATUS_SUCCESS ? n16 : 0;
    cublasStatus_t s = cap > 1 || !*count
        ? lt->heuristic(lt->handle, e->op, e->first, e->second, e->out, e->out, lt->pref, cap, extra, &n)
        : CUBLAS_STATUS_SUCCESS;
    if (n < 0) n = 0;
    if (n > cap) n = cap;
    if (s == CUBLAS_STATUS_SUCCESS) rt_lt_merge_heuristics(out, count, cap, extra, n);
    if (fp32) {
        int kept = 0;
        for (int i = 0; i < *count; ++i) {
            if (out[i].state == CUBLAS_STATUS_SUCCESS && rt_lt_fp32_reduce(lt, e, &out[i])) out[kept++] = out[i];
        }
        *count = kept;
    }
    return *count ? CUBLAS_STATUS_SUCCESS : s16 != CUBLAS_STATUS_SUCCESS ? s16 : s;
}

/* Tuning must not overwrite the events used for enclosing BATCH_RUN timing. */
static bool rt_lt_tune_events(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    CudaApi *cu = &st->cu;
    if (!cu->has_batch_events || !cu->cuEventElapsedTime || st->cu.is_capturing) return false;
    if (!lt->tune_start && cu->cuEventCreate(&lt->tune_start, 0) != CUDA_SUCCESS) return false;
    if (!lt->tune_stop && cu->cuEventCreate(&lt->tune_stop, 0) != CUDA_SUCCESS) return false;
    return true;
}

/* Returns the median of RT_LT_TUNE_SAMPLES timing values. */
static float rt_lt_median5(float s[RT_LT_TUNE_SAMPLES]) {
    for (int i = 1; i < RT_LT_TUNE_SAMPLES; ++i) {
        float v = s[i];
        int j = i - 1;
        while (j >= 0 && s[j] > v) { s[j + 1] = s[j]; --j; }
        s[j + 1] = v;
    }
    return s[RT_LT_TUNE_SAMPLES / 2];
}

static uint64_t rt_lt_monotonic_ns(void) {
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return 0;
    return (uint64_t)now.tv_sec * UINT64_C(1000000000) + (uint64_t)now.tv_nsec;
}

static bool rt_lt_budget_left(uint64_t deadline) {
    uint64_t now = rt_lt_monotonic_ns();
    return now && now < deadline;
}

/* Wall-clock budget for rt_lt_select_algo (default 200 ms; ALIEN_ML_LT_TUNE_BUDGET_MS overrides in [1, 5000]). */
static uint64_t rt_lt_select_budget_ns(void) {
    const char *env = getenv("ALIEN_ML_LT_TUNE_BUDGET_MS");
    if (env && env[0]) {
        char *end = NULL;
        long ms = strtol(env, &end, 10);
        if (end && *end == '\0' && ms >= 1 && ms <= 5000)
            return (uint64_t)ms * UINT64_C(1000000);
    }
    return RT_LT_SELECT_BUDGET_NS;
}

static size_t rt_lt_tune_scratch_cap(void) {
    const char *env = getenv("ALIEN_ML_LT_TUNE_SCRATCH_MB");
    if (env && env[0]) {
        char *end = NULL;
        long mb = strtol(env, &end, 10);
        if (end && *end == '\0' && mb >= 0 && mb <= 2048)
            return (size_t)mb * (size_t)(1024u * 1024u);
    }
    return RT_LT_TUNE_SCRATCH_MAX_BYTES;
}

/* Returns true when a cold cuBLASLt epilogue shape should run empirical autotuning immediately
 * (explicit LT_GEMM_PREPARE, PLAN_RUN warmup before CUDA Graph capture, or ALIEN_ML_LT_TUNE_MIN_HITS=1). */
static bool rt_lt_should_tune_now(RtState *st, bool prepare) {
    if (st->deterministic) return false;
    if (prepare) return true;
    if (rt_sym_gemm_no_stall_cache(st)) return false;
    return st->plan_warmup_dry || rt_lt_tune_min_hits(st) <= 1u;
}

/* Times one cuBLASLt candidate (or classic cuBLAS when candidate == NULL): 2 warmups + median of 5 GPU events,
 * pruning early when the first timed sample exceeds prune_ms. */
static float rt_lt_measure(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *e, const RtSlot *a,
                           const RtSlot *b, const RtSlot *c_in, void *out, const RtLtHeuristic *candidate,
                           float prune_ms) {
    CudaApi *cu = &st->cu;
    struct RtCublasLt *lt = st->cublaslt;
    RtLtKey key = e->key;
    if (!a || !b || a->dtype != key.dtype || b->dtype != key.dtype) return INFINITY;
    float beta = key.acc ? 1.0f : 0.0f;
    const void *first = (const void *)(uintptr_t)b->dev_ptr;
    const void *cp = (key.acc && c_in) ? (const void *)(uintptr_t)c_in->dev_ptr : out;
    RtSlot out_slot = {.in_use = true, .is_cuda = true, .dtype = key.dtype,
                       .dev_ptr = (CUdeviceptr)(uintptr_t)out,
                       .numel = (int64_t)(key.m - 1) * key.ldc + key.n};
    for (int w = 0; w < RT_LT_TUNE_WARMUPS; ++w) {
        cublasStatus_t s = candidate
            ? rt_lt_matmul_raw_ex(st, bufs, e, first, a, cp, out, beta, &candidate->algo, candidate->workspace_size)
            : rt_cublas_classic_gemm(st, a, b, &out_slot, key.m, key.n, key.k, key.ta, key.tb, key.lda, key.ldb, key.ldc);
        if (s != CUBLAS_STATUS_SUCCESS) goto failed;
    }
    float samples[RT_LT_TUNE_SAMPLES];
    for (int i = 0; i < RT_LT_TUNE_SAMPLES; ++i) {
        if (cu->cuEventRecord(lt->tune_start, cu->stream) != CUDA_SUCCESS) goto failed;
        cublasStatus_t s = candidate
            ? rt_lt_matmul_raw_ex(st, bufs, e, first, a, cp, out, beta, &candidate->algo, candidate->workspace_size)
            : rt_cublas_classic_gemm(st, a, b, &out_slot, key.m, key.n, key.k, key.ta, key.tb, key.lda, key.ldb, key.ldc);
        if (s != CUBLAS_STATUS_SUCCESS ||
            cu->cuEventRecord(lt->tune_stop, cu->stream) != CUDA_SUCCESS ||
            cu->cuEventSynchronize(lt->tune_stop) != CUDA_SUCCESS ||
            cu->cuEventElapsedTime(&samples[i], lt->tune_start, lt->tune_stop) != CUDA_SUCCESS) goto failed;
        if (!isfinite(samples[i]) || samples[i] <= 0.0f) goto failed;
        if (i == 0 && isfinite(prune_ms) && samples[0] > prune_ms) return INFINITY;
    }
    return rt_lt_median5(samples);

failed:
    /* A timing error can be an earlier execution fault. */
    (void)rt_cuda_sync(st);
    return INFINITY;
}

/* Epilogue prepares leave user slots untouched by using the tail of workspace or a capped temp scratch as D. */
static int rt_lt_select_algo(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *e, const RtSlot *a,
                             const RtSlot *b, const RtSlot *c_in, const RtLtHeuristic *candidates, int first, int count,
                             bool *prefer_classic_out) {
    if (prefer_classic_out) *prefer_classic_out = false;
    if (st->deterministic) return first;
    RtLtKey key = e->key;
    if (!a || !b || a->dtype != key.dtype || b->dtype != key.dtype) return first;
    uint64_t output_elems = (uint64_t)key.m * key.n;
    bool try_classic = prefer_classic_out && !key.acc && key.ep == RT_LT_NONE && !key.tf32 &&
                       st->cublas.loaded && !st->cu.is_mock;
    /* Event timing on small GEMMs is sensitive to host enqueue gaps. */
    if ((first + 1 >= count && !try_classic) || output_elems > RT_LT_TUNE_MAX_FMA / (uint64_t)key.k ||
        output_elems * key.k < RT_LT_TUNE_MIN_FMA ||
        (key.ep != RT_LT_NONE && key.ep != RT_LT_BIAS && key.ep != RT_LT_RELU_BIAS &&
         key.ep != RT_LT_GELU_BIAS && key.ep != RT_LT_SILU_BIAS && key.ep != RT_LT_RELU &&
         key.ep != RT_LT_GELU && key.ep != RT_LT_SILU) ||
        !rt_lt_tune_events(st))
        return first;
    uint64_t elems = (uint64_t)(key.m - 1) * key.ldc + key.n;
    size_t elem_bytes = rt_dtype_size(key.dtype);
    if (elems > (uint64_t)(RT_MAX_SLOT_BYTES / elem_bytes)) return first;
    size_t out_bytes = ((size_t)elems * elem_bytes + 255u) & ~(size_t)255u;
    size_t max_ws = 0;
    for (int i = first; i < count; ++i) {
        if (candidates[i].state == CUBLAS_STATUS_SUCCESS &&
            candidates[i].workspace_size <= RT_LT_WORKSPACE_BYTES &&
            candidates[i].workspace_size > max_ws)
            max_ws = candidates[i].workspace_size;
    }
    size_t available = RT_LT_WORKSPACE_BYTES;
    CUdeviceptr scratch_out = 0;
    void *out = NULL;
    if (out_bytes <= available && max_ws <= ((available - out_bytes) & ~(size_t)255u)) {
        available = (available - out_bytes) & ~(size_t)255u;
        out = (void *)(uintptr_t)(bufs->workspace + available);
    } else if (out_bytes <= rt_lt_tune_scratch_cap()) {
        if (st->cu.cuMemAlloc_v2(&scratch_out, out_bytes) != CUDA_SUCCESS || !scratch_out) return first;
        st->cuda_allocs++;
        st->lt_tune_scratch_allocs++;
        out = (void *)(uintptr_t)scratch_out;
    } else {
        return first;
    }
    int chosen = first;
    if (st->cu.aux_forked && st->cu.cuStreamSynchronize) {
        if (st->cu.aux_saved_stream) (void)st->cu.cuStreamSynchronize(st->cu.aux_saved_stream);
        if (st->cu.aux_stream) (void)st->cu.cuStreamSynchronize(st->cu.aux_stream);
    }
    uint64_t t0 = rt_lt_monotonic_ns();
    uint64_t deadline = t0 ? t0 + rt_lt_select_budget_ns() : 0;
    float baseline = rt_lt_measure(st, bufs, e, a, b, c_in, out, &candidates[first], INFINITY);
    float best_time = baseline;
    int best = first;
    for (int i = first + 1; i < count && !st->poisoned; ++i) {
        if (deadline && !rt_lt_budget_left(deadline)) break;
        if (candidates[i].state != CUBLAS_STATUS_SUCCESS || candidates[i].workspace_size > available) continue;
        float prune = isfinite(best_time) ? best_time * RT_LT_SELECT_PRUNE_RATIO : INFINITY;
        float ms = rt_lt_measure(st, bufs, e, a, b, c_in, out, &candidates[i], prune);
        if (ms < best_time) { best = i; best_time = ms; }
    }
    float chosen_time = baseline;
    if (!st->poisoned && !isfinite(baseline) && isfinite(best_time)) {
        chosen = best;
        chosen_time = best_time;
    } else if (!st->poisoned && isfinite(baseline) && best != first && best_time < baseline * RT_LT_SELECT_WIN_RATIO) {
        float repeat = rt_lt_measure(st, bufs, e, a, b, c_in, out, &candidates[first], INFINITY);
        if (isfinite(repeat) && best_time < repeat * RT_LT_SELECT_WIN_RATIO) {
            float confirm = rt_lt_measure(st, bufs, e, a, b, c_in, out, &candidates[best], INFINITY);
            if (confirm < fminf(baseline, repeat) * RT_LT_SELECT_WIN_RATIO) { chosen = best; chosen_time = confirm; }
        }
    }
    if (!st->poisoned && try_classic && isfinite(chosen_time) && (!deadline || rt_lt_budget_left(deadline))) {
        float cl = rt_lt_measure(st, bufs, e, a, b, c_in, out, NULL, chosen_time * RT_LT_SELECT_PRUNE_RATIO);
        if (isfinite(cl) && cl < chosen_time * RT_LT_SELECT_WIN_RATIO) {
            float re_lt = rt_lt_measure(st, bufs, e, a, b, c_in, out, &candidates[chosen], INFINITY);
            float re_cl = rt_lt_measure(st, bufs, e, a, b, c_in, out, NULL, INFINITY);
            if (isfinite(re_lt) && isfinite(re_cl) && re_cl < fminf(chosen_time, re_lt) * RT_LT_SELECT_WIN_RATIO)
                *prefer_classic_out = true;
        }
    }
    if (scratch_out) st->cu.cuMemFree_v2(scratch_out);
    return chosen;
}

/* SETTLED ends tuning for an entry. BUSY (a stale trial is still queued)
 * retries on a later hot call for free; RETRY consumes one of the tries. */
typedef enum { RT_LT_TUNE_SETTLED, RT_LT_TUNE_BUSY, RT_LT_TUNE_RETRY } RtLtTuneResult;

/* A timed-out trial can leave events queued. Keep them with their stream and
 * report BUSY until both previous records complete. */
static RtLtTuneResult rt_lt_plain_events(RtState *st, RtLtStreamBufs *bufs, bool *ready) {
    CudaApi *cu = &st->cu;
    struct RtCublasLt *lt = st->cublaslt;
    *ready = false;
    if (st->cu.is_capturing || !cu->has_batch_events || !cu->cuEventElapsedTime || !lt->event_query)
        return RT_LT_TUNE_SETTLED;
    CUevent *events[] = {&bufs->plain_start, &bufs->plain_stop};
    for (size_t i = 0; i < sizeof(events) / sizeof(events[0]); ++i) {
        CUevent *event = events[i];
        if (!*event) {
            if (cu->cuEventCreate(event, 0) != CUDA_SUCCESS) return RT_LT_TUNE_SETTLED;
        } else {
            CUresult result = lt->event_query(*event);
            if (result == RT_LT_EVENT_NOT_READY) return RT_LT_TUNE_BUSY;
            if (result != CUDA_SUCCESS) { st->poisoned = true; return RT_LT_TUNE_SETTLED; }
        }
    }
    *ready = true;
    return RT_LT_TUNE_SETTLED;
}

static bool rt_lt_record_trial(RtState *st, CUevent event) {
    if (st->cu.cuEventRecord(event, st->cu.stream) == CUDA_SUCCESS) return true;
    st->poisoned = true;
    return false;
}

/* Polls a recorded event until it completes (true) or the deadline passes
 * (false). Any other status is a deferred fault and poisons the session. */
static bool rt_lt_wait_event(RtState *st, CUevent event, uint64_t deadline) {
    const struct timespec pause = {.tv_nsec = 20000};
    while (rt_lt_budget_left(deadline)) {
        CUresult status = st->cublaslt->event_query(event);
        if (status == CUDA_SUCCESS) return true;
        if (status != RT_LT_EVENT_NOT_READY) {
            st->poisoned = true;
            return false;
        }
        (void)nanosleep(&pause, NULL);
    }
    return false;
}

/* Plain candidates write the same output on the same stream: batched 4x for sub-ms shapes (<=5e11 FLOPs)
 * and ultra-lean 1+1 for large/frontier shapes (>5e11 FLOPs) to keep Blackwell TDP boost clocks cool. */
static float rt_lt_measure_plain(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *e,
                                 const RtSlot *a, const RtSlot *b, const RtSlot *out,
                                 const RtLtHeuristic *candidate, uint64_t deadline) {
    CudaApi *cu = &st->cu;
    RtLtKey key = e->key;
    double flops = 2.0 * (double)key.m * (double)key.n * (double)key.k;
    int batch_reps = (flops <= 5.0e11) ? 4 : 1;
    int n_samples = (flops > 5.0e11) ? 1 : 3;
    if (!rt_lt_budget_left(deadline)) return INFINITY;
    {
        cublasStatus_t status = candidate
            ? rt_lt_matmul_raw(st, bufs, e, (const void *)(uintptr_t)b->dev_ptr, a,
                               (void *)(uintptr_t)out->dev_ptr, &candidate->algo, candidate->workspace_size)
            : rt_cublas_classic_gemm(st, a, b, out, key.m, key.n, key.k, key.ta, key.tb, key.lda, key.ldb, key.ldc);
        if (status != CUBLAS_STATUS_SUCCESS) {
            if (status != (cublasStatus_t)15 /* CUBLAS_STATUS_NOT_SUPPORTED */)
                st->poisoned = true;
            return INFINITY;
        }
    }
    float samples[3];
    for (int i = 0; i < n_samples; ++i) {
        if (!rt_lt_budget_left(deadline) || !rt_lt_record_trial(st, bufs->plain_start)) return INFINITY;
        for (int r = 0; r < batch_reps; ++r) {
            cublasStatus_t status = candidate
                ? rt_lt_matmul_raw(st, bufs, e, (const void *)(uintptr_t)b->dev_ptr, a,
                                   (void *)(uintptr_t)out->dev_ptr, &candidate->algo, candidate->workspace_size)
                : rt_cublas_classic_gemm(st, a, b, out, key.m, key.n, key.k, key.ta, key.tb, key.lda, key.ldb, key.ldc);
            if (status != CUBLAS_STATUS_SUCCESS) {
                if (status != (cublasStatus_t)15 /* CUBLAS_STATUS_NOT_SUPPORTED */)
                    st->poisoned = true;
                return INFINITY;
            }
        }
        if (!rt_lt_budget_left(deadline) || !rt_lt_record_trial(st, bufs->plain_stop) ||
            !rt_lt_wait_event(st, bufs->plain_stop, deadline)) return INFINITY;
        if (cu->cuEventElapsedTime(&samples[i], bufs->plain_start, bufs->plain_stop) != CUDA_SUCCESS) {
            st->poisoned = true;
            return INFINITY;
        }
        samples[i] /= (float)batch_reps;
        if (!(samples[i] > 0.0f && isfinite(samples[i]))) return INFINITY;
    }
    if (n_samples == 1) return samples[0];
    if (n_samples == 2) return samples[0] < samples[1] ? samples[0] : samples[1];
    if (samples[0] > samples[1]) { float t = samples[0]; samples[0] = samples[1]; samples[1] = t; }
    if (samples[1] > samples[2]) { float t = samples[1]; samples[1] = samples[2]; samples[2] = t; }
    if (samples[0] > samples[1]) { float t = samples[0]; samples[0] = samples[1]; samples[1] = t; }
    return samples[1];
}

/* Times the remaining Lt heuristics against the current best while a whole
 * trial (cost_ns) still fits before the deadline, confirming any replacement
 * head-to-head against heuristic #0 so a cold first sample never mispicks. */
static void rt_lt_search_plain(RtState *st, RtLtStreamBufs *bufs, RtLtEntry *e, const RtSlot *a,
                               const RtSlot *b, const RtSlot *out, const RtLtHeuristic *top,
                               float *best, uint64_t cost_ns, uint64_t deadline) {
    struct RtCublasLt *lt = st->cublaslt;
    RtLtHeuristic candidates[RT_LT_PLAIN_CANDIDATES];
    int count = 0;
    if (!rt_lt_budget_left(deadline) ||
        rt_lt_heuristics(lt, e, candidates, RT_LT_PLAIN_CANDIDATES, &count) != CUBLAS_STATUS_SUCCESS) return;
    int best_idx = -1;
    float best_ms = *best;
    for (int i = 0; i < count && !st->poisoned && rt_lt_budget_left(deadline); ++i) {
        const RtLtHeuristic *cand = &candidates[i];
        if (cand->state != CUBLAS_STATUS_SUCCESS || cand->workspace_size > RT_LT_WORKSPACE_BYTES ||
            memcmp(&cand->algo, &top->algo, sizeof(top->algo)) == 0) continue;
        uint64_t now = rt_lt_monotonic_ns();
        if (!now || now + cost_ns >= deadline) break; /* Never abandon a trial mid-flight. */
        float ms = rt_lt_measure_plain(st, bufs, e, a, b, out, cand, deadline);
        if (ms < best_ms * 0.996f) {
            best_ms = ms;
            best_idx = i;
        }
    }
    if (best_idx >= 0 && !st->poisoned && rt_lt_budget_left(deadline)) {
        float re_top = rt_lt_measure_plain(st, bufs, e, a, b, out, top, deadline);
        float re_win = (!st->poisoned && rt_lt_budget_left(deadline))
            ? rt_lt_measure_plain(st, bufs, e, a, b, out, &candidates[best_idx], deadline)
            : INFINITY;
        float top_ref = isfinite(re_top) ? fminf(*best, re_top) : *best;
        if (!st->poisoned && isfinite(re_win) && re_win < top_ref * 0.996f) {
            *best = re_win;
            e->algo = candidates[best_idx].algo;
            e->workspace_size = candidates[best_idx].workspace_size;
        } else if (isfinite(re_top) && re_top < *best) {
            *best = re_top;
        }
    }
}

/* Wide or long-reuse workloads keep heuristic #0; only frequently reused
 * exact shapes earn one bounded empirical search, always including classic
 * cuBLAS. Earlier queued work drains first so it cannot eat the budget. */
static RtLtTuneResult rt_lt_tune_plain(RtState *st, RtLtStreamBufs *bufs, RtLtEntry *e,
                                       const RtSlot *a, const RtSlot *b, const RtSlot *out) {
    if (st->deterministic) return RT_LT_TUNE_SETTLED;
    struct RtCublasLt *lt = st->cublaslt;
    RtLtKey key = e->key;
    uint64_t elems = (uint64_t)key.m * key.n;
    if (elems > RT_LT_PLAIN_TUNE_MAX_FMA / (uint64_t)key.k || elems * key.k < RT_LT_TUNE_MIN_FMA ||
        !lt->event_query) return RT_LT_TUNE_SETTLED;
    bool ready;
    RtLtTuneResult events = rt_lt_plain_events(st, bufs, &ready);
    if (!ready) return events;
    uint64_t drain = rt_lt_monotonic_ns();
    if (!drain || !rt_lt_record_trial(st, bufs->plain_start)) return RT_LT_TUNE_SETTLED;
    if (!rt_lt_wait_event(st, bufs->plain_start, drain + RT_LT_PLAIN_DRAIN_NS)) return RT_LT_TUNE_RETRY;
    uint64_t start = rt_lt_monotonic_ns();
    if (!start) return RT_LT_TUNE_SETTLED;
    RtLtHeuristic top = {.algo = e->algo, .workspace_size = e->workspace_size};
    float best = rt_lt_measure_plain(st, bufs, e, a, b, out, &top, start + RT_LT_PLAIN_MAX_BUDGET_NS);
    uint64_t now = rt_lt_monotonic_ns();
    if (st->poisoned || !isfinite(best) || now <= start) return RT_LT_TUNE_RETRY;
    uint64_t cost = now - start;
    uint64_t budget = cost > RT_LT_PLAIN_MAX_BUDGET_NS / RT_LT_PLAIN_BUDGET_SCALE
                          ? RT_LT_PLAIN_MAX_BUDGET_NS : cost * RT_LT_PLAIN_BUDGET_SCALE;
    uint64_t deadline = start + (budget > RT_LT_PLAIN_BUDGET_NS ? budget : RT_LT_PLAIN_BUDGET_NS);
    bool is_blackwell_bf16 = (key.dtype == DT_BF16 &&
                              st->sm_arch[0] == 's' && st->sm_arch[1] == 'm' && st->sm_arch[2] == '_' &&
                              strtoul(st->sm_arch + 3, NULL, 10) >= 100u);
    float classic = (is_blackwell_bf16 || (key.tf32 && !st->cublas.cublasGemmEx))
                        ? INFINITY
                        : rt_lt_measure_plain(st, bufs, e, a, b, out, NULL, deadline);
    if (st->poisoned) return RT_LT_TUNE_SETTLED;
    rt_lt_search_plain(st, bufs, e, a, b, out, &top, &best, cost, deadline);
    if (!st->poisoned) e->prefer_classic = classic < best * 0.995f;
    return RT_LT_TUNE_SETTLED;
}

/* The main heuristic list may be entirely split-K. Query again at limit 0 so
 * additional captures can still use Lt after the last workspace is leased. */
static void rt_lt_cache_no_workspace(struct RtCublasLt *lt, RtLtEntry *e,
                                     const RtLtHeuristic *results, int first, int count) {
    for (int i = first; i < count; ++i) {
        if (results[i].state == CUBLAS_STATUS_SUCCESS && !results[i].workspace_size) {
            e->no_workspace_algo = results[i].algo;
            e->has_no_workspace_algo = true;
            return;
        }
    }
    RtLtHeuristic candidate;
    int n = 0;
    if (lt->heuristic(lt->handle, e->op, e->first, e->second, e->out, e->out,
                      lt->no_workspace_pref, 1, &candidate, &n) == CUBLAS_STATUS_SUCCESS &&
        n == 1 && candidate.state == CUBLAS_STATUS_SUCCESS && !candidate.workspace_size) {
        e->no_workspace_algo = candidate.algo;
        e->has_no_workspace_algo = true;
    }
}

/* Creates the matmul descriptor and the layouts of a fresh entry for key (packed defaults applied).
 * Host-only: no heuristic query and no device work. */
static cublasStatus_t rt_lt_entry_descs(struct RtCublasLt *lt, RtLtEntry *fresh, RtLtKey key,
                                        RtSlot *bias, RtSlot *aux, int64_t aux_ld) {
    cudaDataType_t dt = key.dtype == DT_F32 ? CUDA_R_32F :
                        key.dtype == DT_F16 ? CUDA_R_16F : CUDA_R_16BF;
    /* Lt BGRADA needs a non-transposed first operand. Materialize that
     * layout for transposed row-major B, then reduce it in the fused GEMM. */
    bool transpose_first = key.ep == RT_LT_BGRADB && key.tb;
    int32_t trans_first = key.tb && !transpose_first ? CUBLAS_OP_T : CUBLAS_OP_N;
    int32_t trans_second = key.ta ? CUBLAS_OP_T : CUBLAS_OP_N;
    uint32_t epilogue = rt_lt_native_epilogue(key.ep);
    /* The row-major D[M,N] is column-major D[N,M]. Swapping B and A
     * keeps the packed length-N bias on the row dimension of that view. */
    uint64_t first_rows = trans_first == CUBLAS_OP_T ? key.k : key.n;
    uint64_t first_cols = trans_first == CUBLAS_OP_T ? key.n : key.k;
    uint64_t second_rows = key.ta ? key.m : key.k;
    uint64_t second_cols = key.ta ? key.k : key.m;
    /* Use full FP32 inputs/intermediates unless explicitly opted into TF32 ("<ep>_tf32"). */
    cublasComputeType_t compute = (key.tf32 && key.dtype == DT_F32) ? CUBLAS_COMPUTE_32F_FAST_TF32 : CUBLAS_COMPUTE_32F;
    cublasStatus_t status = lt->op_create(&fresh->op, compute, CUDA_R_32F);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->op_set(fresh->op, RT_LT_DESC_TRANSA, &trans_first, sizeof(trans_first));
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->op_set(fresh->op, RT_LT_DESC_TRANSB, &trans_second, sizeof(trans_second));
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->op_set(fresh->op, RT_LT_DESC_EPILOGUE, &epilogue, sizeof(epilogue));
    if (status == CUBLAS_STATUS_SUCCESS && aux)
        status = lt->op_set(fresh->op, RT_LT_DESC_AUX_LD, &aux_ld, sizeof(aux_ld));
    if (status == CUBLAS_STATUS_SUCCESS) status = rt_lt_bind_aux(lt, fresh->op, bias, aux);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->layout_create(&fresh->first, dt, first_rows, first_cols, transpose_first ? key.n : key.ldb);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->layout_create(&fresh->second, dt, second_rows, second_cols, key.lda);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->layout_create(&fresh->out, dt, key.n, key.m, key.ldc);
    if (status == CUBLAS_STATUS_SUCCESS && transpose_first)
        status = lt->layout_create(&fresh->transpose_input, dt, key.k, key.n, key.ldb);
    return status;
}

static bool rt_lt_entry_prepare_acc(RtState *st, const RtLtStreamBufs *bufs, RtLtEntry *e, RtLtKey key,
                                    const RtSlot *a, const RtSlot *b, const RtSlot *c_in, const RtSlot *plain_out,
                                    RtSlot *bias, RtSlot *aux, int64_t aux_ld,
                                    char *errcode, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt->handle) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "cuBLASLt is unavailable on this driver");
        return false;
    }
    key = rt_lt_packed_defaults(key);
    RtLtEntry fresh = {.key = key};
    uint32_t epilogue = rt_lt_native_epilogue(key.ep);
    cublasStatus_t status = rt_lt_entry_descs(lt, &fresh, key, bias, aux, aux_ld);

    RtLtHeuristic candidates[RT_LT_PREPARE_CANDIDATES];
    int count = 0;
    if (status != CUBLAS_STATUS_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuBLASLt descriptor setup failed: status=%d", status);
        rt_lt_entry_destroy(lt, &fresh);
        return false;
    }
    /* CR12-W2: plain GEMMs take the best heuristic (a few when FP32 reductions may drop some); epilogue prepares
     * query up to 32 candidates (pref16 + pref for 16-bit, pref for strict f32) and autotune empirically. */
    bool wide = rt_lt_key_16bit(key);
    int requested = plain_out ? (wide && rt_gemm_fp32_reduction() ? 4 : 1) : RT_LT_PREPARE_CANDIDATES;
    status = rt_lt_heuristics(lt, &fresh, candidates, requested, &count);
    if (status == CUBLAS_STATUS_SUCCESS) {
        for (int i = 0; i < count; ++i) {
            if (candidates[i].state == CUBLAS_STATUS_SUCCESS &&
                candidates[i].workspace_size <= RT_LT_WORKSPACE_BYTES) {
                bool pref_classic = false;
                int best = plain_out ? i : rt_lt_select_algo(st, bufs, &fresh, a, b, c_in, candidates, i, count, &pref_classic);
                if (st->poisoned) break;
                fresh.det_algo = candidates[i].algo;
                fresh.det_workspace_size = candidates[i].workspace_size;
                fresh.has_det_algo = true;
                fresh.algo = candidates[best].algo;
                fresh.workspace_size = candidates[best].workspace_size;
                fresh.prefer_classic = pref_classic;
                fresh.tune_done = (plain_out == NULL);
                rt_lt_cache_no_workspace(lt, &fresh, candidates, i, count);
                rt_lt_entry_destroy(lt, e);
                *e = fresh;
                return true;
            }
        }
    }
    rt_lt_entry_destroy(lt, &fresh);
    if (st->poisoned) {
        strcpy(errcode, "ERR_SESSION_POISONED");
        snprintf(errbuf, errsz, "CUDA synchronization failed while tuning cuBLASLt");
        return false;
    }
    strcpy(errcode, "ERR_UNSUPPORTED");
    snprintf(errbuf, errsz, "no cuBLASLt heuristic for %dx%dx%d, transposes %d%d, dtype %d, epilogue %u (status=%d)",
             key.m, key.n, key.k, key.ta, key.tb, key.dtype, epilogue, status);
    return false;
}

static bool rt_lt_entry_prepare_ex(RtState *st, const RtLtStreamBufs *bufs, RtLtEntry *e, RtLtKey key,
                                   const RtSlot *a, const RtSlot *b, const RtSlot *plain_out,
                                   RtSlot *bias, RtSlot *aux, int64_t aux_ld,
                                   char *errcode, char *errbuf, size_t errsz) {
    return rt_lt_entry_prepare_acc(st, bufs, e, key, a, b, NULL, plain_out, bias, aux, aux_ld, errcode, errbuf, errsz);
}

/* Promotes a cold heuristic-only cuBLASLt entry to an empirically autotuned algorithm once it becomes hot
 * within RT_LT_HOT_WINDOW (hot_calls >= ALIEN_ML_LT_TUNE_MIN_HITS), during PLAN_RUN warmup,
 * on CGRAPH_BEGIN pre-capture promotion, or on explicit LT_GEMM_PREPARE. */
static bool rt_lt_maybe_tune_hot(RtState *st, const RtLtStreamBufs *bufs, RtLtEntry *hit, bool force,
                                 const RtSlot *a, const RtSlot *b, const RtSlot *c_in, RtSlot *bias, RtSlot *aux,
                                 char *errcode, char *errbuf, size_t errsz) {
    if (!hit || hit->tune_done || st->cu.is_capturing || !bufs || st->deterministic) return true;
    if (!force && rt_sym_gemm_no_stall_cache(st)) {
        hit->tune_done = true;
        return true;
    }
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || !lt->handle) return true;
    uint64_t tick = lt->clock + 1u;
    if (hit->used && tick >= hit->used && tick - hit->used <= RT_LT_HOT_WINDOW) {
        if (hit->hot_calls < UINT_MAX) hit->hot_calls++;
    } else {
        hit->hot_calls = 1u;
    }
    if (!force && !st->plan_warmup_dry && hit->hot_calls < rt_lt_tune_min_hits(st)) return true;
    hit->tune_done = true;
    if (rt_lt_bind_aux(lt, hit->op, bias, aux) != CUBLAS_STATUS_SUCCESS) return true;
    RtLtHeuristic candidates[RT_LT_PREPARE_CANDIDATES];
    int count = 0;
    if (rt_lt_heuristics(lt, hit, candidates, RT_LT_PREPARE_CANDIDATES, &count) != CUBLAS_STATUS_SUCCESS) return true;
    for (int i = 0; i < count; ++i) {
        if (candidates[i].state == CUBLAS_STATUS_SUCCESS &&
            candidates[i].workspace_size <= RT_LT_WORKSPACE_BYTES) {
            bool pref_classic = false;
            int best = rt_lt_select_algo(st, bufs, hit, a, b, c_in, candidates, i, count, &pref_classic);
            if (st->poisoned) {
                if (errcode) strcpy(errcode, "ERR_SESSION_POISONED");
                if (errbuf && errsz > 0) snprintf(errbuf, errsz, "CUDA synchronization failed while tuning cuBLASLt");
                return false;
            }
            hit->det_algo = candidates[i].algo;
            hit->det_workspace_size = candidates[i].workspace_size;
            hit->has_det_algo = true;
            hit->algo = candidates[best].algo;
            hit->workspace_size = candidates[best].workspace_size;
            hit->prefer_classic = pref_classic;
            rt_lt_cache_no_workspace(lt, hit, candidates, i, count);
            break;
        }
    }
    return true;
}

static bool rt_lt_key_equal(RtLtKey a, RtLtKey b) {
    b = rt_lt_packed_defaults(b);
    return a.m == b.m && a.n == b.n && a.k == b.k && a.ta == b.ta && a.tb == b.tb &&
           a.lda == b.lda && a.ldb == b.ldb && a.ldc == b.ldc && a.dtype == b.dtype &&
           a.ep == b.ep && a.tf32 == b.tf32 && a.acc == b.acc;
}

/* Find the exact descriptor or the least recently used eviction candidate.
 * The plain cache's populated prefix includes negative entries (op == NULL). */
static RtLtEntry *rt_lt_find_entry(RtLtEntry *entries, int count, int capacity,
                                   RtLtKey key, RtLtEntry **oldest) {
    *oldest = &entries[count < capacity ? count : 0];
    for (int i = 0; i < count; ++i) {
        RtLtEntry *e = &entries[i];
        if (e->used && rt_lt_key_equal(e->key, key)) return e;
        if (e->used < (*oldest)->used) *oldest = e;
    }
    return NULL;
}

static RtLtEntry *rt_lt_cache_lookup(struct RtCublasLt *lt, RtLtKey key, RtLtEntry **oldest) {
    return rt_lt_find_entry(lt->entries, RT_LT_CACHE_SIZE, RT_LT_CACHE_SIZE, key, oldest);
}

static RtLtEpilogue rt_lt_parse_epilogue_ex(const char *name, int *tf32_out) {
    char base[32];
    size_t n = strlen(name);
    *tf32_out = 0;
    if (n > 5 && strcmp(name + n - 5, "_tf32") == 0) {
        if (n - 5 >= sizeof(base)) return 0;
        memcpy(base, name, n - 5);
        base[n - 5] = '\0';
        name = base;
        *tf32_out = 1;
    }
    static const struct { const char *name; RtLtEpilogue ep; } epilogues[] = {
        {"none", RT_LT_NONE}, {"bias", RT_LT_BIAS}, {"relu", RT_LT_RELU}, {"gelu", RT_LT_GELU}, {"silu", RT_LT_SILU},
        {"relu_bias", RT_LT_RELU_BIAS}, {"relu_aux_bias", RT_LT_RELU_AUX_BIAS},
        {"gelu_bias", RT_LT_GELU_BIAS}, {"gelu_aux_bias", RT_LT_GELU_AUX_BIAS}, {"silu_bias", RT_LT_SILU_BIAS},
        {"bgradb", RT_LT_BGRADB}, {"drelu_bgrad", RT_LT_DRELU_BGRAD}, {"dgelu_bgrad", RT_LT_DGELU_BGRAD}
    };
    for (size_t i = 0; i < sizeof(epilogues) / sizeof(epilogues[0]); ++i) {
        if (strcmp(epilogues[i].name, name) == 0) return epilogues[i].ep;
    }
    return 0;
}

static bool rt_lt_slot_fits(const RtSlot *s, RtDtype dtype, int64_t elems) {
    /* Every slot holds the base of a CUDA allocation. Check the alignment
     * used by the heuristic preferences so it also holds on cache hits. */
    return s && s->is_cuda && s->dtype == dtype && s->numel >= elems &&
           s->dev_ptr && s->dev_ptr % 256 == 0;
}

/* Slots become reusable only after graph exec teardown and its replay drain. */
static CUdeviceptr rt_lt_recycle_workspace(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    for (int i = 1; i < RT_MAX_CGRAPHS; ++i) {
        if (lt->graph_ws[i] && !st->cgraphs[i].in_use) {
            CUdeviceptr ws = lt->graph_ws[i];
            lt->graph_ws[i] = 0;
            return ws;
        }
    }
    return 0;
}

static CUdeviceptr rt_lt_alloc_workspace(RtState *st) {
    CUdeviceptr ptr = 0;
    if (st->cu.cuMemAlloc_v2(&ptr, RT_LT_WORKSPACE_BYTES) != CUDA_SUCCESS) return 0;
    st->cuda_allocs++;
    return ptr;
}

/* Bank a bounded set of workspaces before capture so several graphs may be
 * captured consecutively. During capture one can only claim or recycle. */
static void rt_lt_warm_graph_workspace(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || st->cu.is_capturing || (!lt->handle && !st->cublas.cublasSetWorkspace_v2)) return;
    if (st->plan_warmup_dry) {
        if (!lt->plan_ws) lt->plan_ws = rt_lt_alloc_workspace(st);
        return;
    }
    while (lt->n_spare_graph_ws < RT_LT_GRAPH_RESERVES) {
        CUdeviceptr ptr = rt_lt_recycle_workspace(st);
        if (!ptr) ptr = rt_lt_alloc_workspace(st);
        if (!ptr) break;
        lt->spare_graph_ws[lt->n_spare_graph_ws++] = ptr;
    }
}

/* Computes 256-byte-aligned scratch slices for A, B, optional bias, and optional acc C_in of a forward cuBLASLt entry,
 * capping A+B+bias and C_in independently at RT_LT_TUNE_SCRATCH_MAX_BYTES (128 MiB each, matching D's cap). */
static bool rt_lt_cgraph_scratch_layout(RtLtKey key, size_t *a_bytes_out, size_t *b_bytes_out,
                                        size_t *bias_bytes_out, size_t *c_bytes_out, size_t *total_out,
                                        int64_t *a_elems_out, int64_t *b_elems_out, int64_t *c_elems_out) {
    if (key.m <= 0 || key.n <= 0 || key.k <= 0 || key.lda <= 0 || key.ldb <= 0 || key.ldc <= 0)
        return false;
    size_t esz = rt_dtype_size(key.dtype);
    if (!esz) return false;
    uint64_t a_rows = key.ta ? (uint64_t)key.m : (uint64_t)key.k;
    uint64_t a_cols = key.ta ? (uint64_t)key.k : (uint64_t)key.m;
    uint64_t b_rows = key.tb ? (uint64_t)key.k : (uint64_t)key.n;
    uint64_t b_cols = key.tb ? (uint64_t)key.n : (uint64_t)key.k;
    if (a_cols - 1u > UINT64_MAX / (uint64_t)key.lda || b_cols - 1u > UINT64_MAX / (uint64_t)key.ldb)
        return false;
    uint64_t a_elems = (a_cols - 1u) * (uint64_t)key.lda + a_rows;
    uint64_t b_elems = (b_cols - 1u) * (uint64_t)key.ldb + b_rows;
    uint64_t c_elems = 0u;
    if (key.acc) {
        if ((uint64_t)key.m - 1u > UINT64_MAX / (uint64_t)key.ldc) return false;
        uint64_t c_stride = ((uint64_t)key.m - 1u) * (uint64_t)key.ldc;
        if (c_stride > UINT64_MAX - (uint64_t)key.n) return false;
        c_elems = c_stride + (uint64_t)key.n;
    }
    uint64_t max_elems = (uint64_t)(RT_LT_TUNE_SCRATCH_MAX_BYTES / esz);
    if (a_elems > max_elems || b_elems > max_elems || c_elems > max_elems) return false;
    size_t a_b = ((size_t)a_elems * esz + 255u) & ~(size_t)255u;
    size_t b_b = ((size_t)b_elems * esz + 255u) & ~(size_t)255u;
    size_t bi_b = rt_lt_ep_has_bias(key.ep) ? (((size_t)key.n * esz + 255u) & ~(size_t)255u) : 0u;
    size_t c_b = key.acc ? (((size_t)c_elems * esz + 255u) & ~(size_t)255u) : 0u;
    if (a_b > RT_LT_TUNE_SCRATCH_MAX_BYTES || b_b > RT_LT_TUNE_SCRATCH_MAX_BYTES - a_b ||
        bi_b > RT_LT_TUNE_SCRATCH_MAX_BYTES - a_b - b_b || c_b > RT_LT_TUNE_SCRATCH_MAX_BYTES)
        return false;
    *a_bytes_out = a_b;
    *b_bytes_out = b_b;
    *bias_bytes_out = bi_b;
    *c_bytes_out = c_b;
    *total_out = a_b + b_b + bi_b + c_b;
    *a_elems_out = (int64_t)a_elems;
    *b_elems_out = (int64_t)b_elems;
    *c_elems_out = (int64_t)c_elems;
    return true;
}

/* Pre-tunes recently-hit untuned cuBLASLt forward entries before CUDA Graph capture begins, using
 * bounded temporary zeroed scratch buffers (<= 128 MiB A+B+bias plus <= 128 MiB C_in when acc=1) so
 * one eager warmup + CGRAPH_BEGIN captures the empirically tuned algorithm without touching live user
 * tensors. Returns false only if poisoned. */
static bool rt_cublaslt_tune_pending_for_cgraph(RtState *st) {
    if (!st || !st->is_cuda || st->cu.is_mock || st->cu.is_capturing || st->poisoned)
        return !st || !st->poisoned;
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || !lt->handle || rt_sym_gemm_no_stall_cache(st)) return true;
    if (st->deterministic) {
        for (int i = 0; i < RT_LT_CACHE_SIZE; ++i) {
            RtLtEntry *e = &lt->entries[i];
            if (!e->used || !e->op) continue;
            if (lt->clock < e->used || (lt->clock - e->used) >= RT_LT_HOT_WINDOW) continue;
            size_t ws = e->has_det_algo ? e->det_workspace_size : e->workspace_size;
            if (ws) {
                rt_lt_warm_graph_workspace(st);
                break;
            }
        }
        return true;
    }
    int pending[RT_LT_CACHE_SIZE];
    int n_pending = 0;
    size_t max_scratch = 0;
    for (int i = 0; i < RT_LT_CACHE_SIZE; ++i) {
        RtLtEntry *e = &lt->entries[i];
        if (!e->used || !e->op || e->tune_done) continue;
        if (lt->clock < e->used || (lt->clock - e->used) >= RT_LT_HOT_WINDOW) continue;
        if (!rt_lt_ep_forward(e->key.ep) || e->key.m <= 0 || e->key.n <= 0 || e->key.k <= 0) continue;
        uint64_t out_elems = (uint64_t)e->key.m * (uint64_t)e->key.n;
        if (out_elems > RT_LT_TUNE_MAX_FMA / (uint64_t)e->key.k ||
            out_elems * (uint64_t)e->key.k < RT_LT_TUNE_MIN_FMA)
            continue;
        size_t ab = 0, bb = 0, bib = 0, cb = 0, tot = 0;
        int64_t ae = 0, be = 0, ce = 0;
        if (!rt_lt_cgraph_scratch_layout(e->key, &ab, &bb, &bib, &cb, &tot, &ae, &be, &ce)) continue;
        pending[n_pending++] = i;
        if (tot > max_scratch) max_scratch = tot;
    }
    if (n_pending == 0 || max_scratch == 0) return true;
    char eb[256] = {0};
    RtLtStreamBufs *bufs = rt_lt_stream_bufs(st, eb, sizeof(eb));
    if (!bufs) return true;
    CUdeviceptr ab_scratch = 0;
    if (st->cu.cuMemAlloc_v2(&ab_scratch, max_scratch) != CUDA_SUCCESS || !ab_scratch) return true;
    st->cuda_allocs++;
    st->lt_tune_scratch_allocs++;
    if (st->cu.cuMemsetD8Async &&
        st->cu.cuMemsetD8Async(ab_scratch, 0, max_scratch, st->cu.stream) != CUDA_SUCCESS) {
        st->cu.cuMemFree_v2(ab_scratch);
        return !st->poisoned;
    }
    for (int p = 0; p < n_pending && !st->poisoned; ++p) {
        RtLtEntry *e = &lt->entries[pending[p]];
        size_t ab = 0, bb = 0, bib = 0, cb = 0, tot = 0;
        int64_t ae = 0, be = 0, ce = 0;
        if (!rt_lt_cgraph_scratch_layout(e->key, &ab, &bb, &bib, &cb, &tot, &ae, &be, &ce)) continue;
        RtSlot sa = {.in_use = true, .is_cuda = true, .dtype = e->key.dtype, .dev_ptr = ab_scratch,
                     .numel = ae, .nbytes = ab, .alloc_bytes = ab};
        RtSlot sb = {.in_use = true, .is_cuda = true, .dtype = e->key.dtype, .dev_ptr = ab_scratch + ab,
                     .numel = be, .nbytes = bb, .alloc_bytes = bb};
        RtSlot sbias = {.in_use = bib > 0, .is_cuda = true, .dtype = e->key.dtype,
                        .dev_ptr = ab_scratch + ab + bb, .numel = e->key.n, .nbytes = bib, .alloc_bytes = bib};
        RtSlot sc = {.in_use = cb > 0, .is_cuda = true, .dtype = e->key.dtype,
                     .dev_ptr = ab_scratch + ab + bb + bib, .numel = ce, .nbytes = cb, .alloc_bytes = cb};
        RtSlot *pbias = bib > 0 ? &sbias : NULL;
        const RtSlot *pc_in = cb > 0 ? &sc : NULL;
        (void)rt_lt_maybe_tune_hot(st, bufs, e, true, &sa, &sb, pc_in, pbias, NULL, NULL, NULL, 0);
        if (!st->poisoned && (e->workspace_size || e->prefer_classic)) rt_lt_warm_graph_workspace(st);
    }
    if (!st->poisoned) (void)rt_cuda_sync(st);
    st->cu.cuMemFree_v2(ab_scratch);
    return !st->poisoned;
}

/* PLAN_RUN graph launches are synchronized before the daemon accepts another
 * request. Public graphs can overlap each other and eager launches instead. */
static CUdeviceptr rt_lt_claim_graph_workspace(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    if (st->plan_own_capture) return lt->plan_ws;
    int gid = st->cu.capturing_gid;
    if (gid <= 0 || gid >= RT_MAX_CGRAPHS || !st->cgraphs[gid].in_use) return 0;
    /* BEGIN drains all streams before reusing a discarded graph's slot. */
    if (!lt->graph_ws[gid]) {
        /* Prefer a retired allocation so consecutive frees refill without allocation. */
        lt->graph_ws[gid] = rt_lt_recycle_workspace(st);
        if (!lt->graph_ws[gid] && lt->n_spare_graph_ws > 0)
            lt->graph_ws[gid] = lt->spare_graph_ws[--lt->n_spare_graph_ws];
    }
    return lt->graph_ws[gid];
}

/* The classic fallback may share a lease with preceding Lt nodes on this graph. */
static CUdeviceptr rt_cublaslt_classic_graph_workspace(RtState *st) {
    _Static_assert(RT_LT_WORKSPACE_BYTES >= RT_CUBLAS_WORKSPACE_BYTES, "classic workspace fits Lt lease");
    if (!st->cublaslt || !st->cublas.cublasSetWorkspace_v2 ||
        !rt_cublas_stream_workspace(&st->cublas, st->cu.stream)) return 0;
    return rt_lt_claim_graph_workspace(st);
}

/* Lease transpose scratch independently of eager work. Larger generations may
 * join the lease, but a captured transform keeps its original address. */
static RtLtScratch *rt_lt_claim_graph_transpose(RtState *st, size_t bytes) {
    struct RtCublasLt *lt = st->cublaslt;
    if (st->plan_own_capture) {
        RtLtScratch *p = lt->plan_transpose.scratch;
        return (p && p->bytes >= bytes) ? p : NULL;
    }
    int gid = st->cu.capturing_gid;
    if (gid <= 0 || gid >= RT_MAX_CGRAPHS || !st->cgraphs[gid].in_use) return NULL;
    RtLtScratch *held = lt->graph_scratch[gid];
    if (held && held->bytes >= bytes) return held;
    RtLtScratch **source = &lt->spare_transpose.scratch;
    if (!*source || (*source)->bytes < bytes) {
        for (int i = 1; i < RT_MAX_CGRAPHS; ++i) {
            if (!st->cgraphs[i].in_use && lt->graph_scratch[i] && lt->graph_scratch[i]->bytes >= bytes) {
                source = &lt->graph_scratch[i];
                break;
            }
        }
    }
    RtLtScratch *fresh = *source;
    if (!fresh || fresh->bytes < bytes) return NULL;
    *source = NULL;
    RtLtScratch *last = fresh;
    while (last->previous) last = last->previous;
    last->previous = held;
    lt->graph_scratch[gid] = fresh;
    return fresh;
}

/* Use private storage for all captured Lt matmuls (including plan epilogues),
 * not the eager stream's workspace. Public graphs can replay on other streams. */
static cublasStatus_t rt_lt_matmul_ex(RtState *st, const RtLtStreamBufs *eager, const RtLtEntry *e,
                                      const void *first, const RtSlot *a, const void *c_in, void *out,
                                      float beta, const RtLtAlgo *algo, size_t bytes) {
    RtLtStreamBufs lease = {0};
    if (bytes && st->cu.is_capturing) {
        lease.workspace = rt_lt_claim_graph_workspace(st);
        if (!lease.workspace) {
            if (!e->has_no_workspace_algo) return (cublasStatus_t)15; /* CUBLAS_STATUS_NOT_SUPPORTED */
            algo = &e->no_workspace_algo;
            bytes = 0;
        }
    } else if (bytes) {
        if (!eager) return (cublasStatus_t)15;
        lease.workspace = eager->workspace;
        rt_lt_warm_graph_workspace(st);
    }
    return rt_lt_matmul_raw_ex(st, &lease, e, first, a, c_in, out, beta, algo, bytes);
}

static cublasStatus_t rt_lt_matmul(RtState *st, const RtLtStreamBufs *eager, const RtLtEntry *e,
                                   const void *first, const RtSlot *a, void *out,
                                   const RtLtAlgo *algo, size_t bytes) {
    return rt_lt_matmul_ex(st, eager, e, first, a, out, out, 0.0f, algo, bytes);
}

/* Dispatch a prepared plain GEMM. Failure must not trigger a second launch. */
static int rt_lt_run_plain(RtState *st, const RtLtStreamBufs *eager, const RtLtEntry *hit,
                           const RtSlot *a, const RtSlot *b, RtSlot *d,
                           char *errbuf, size_t errsz) {
    const RtLtAlgo *run_algo = (st->deterministic && hit->has_det_algo) ? &hit->det_algo : &hit->algo;
    size_t run_ws = (st->deterministic && hit->has_det_algo) ? hit->det_workspace_size : hit->workspace_size;
    cublasStatus_t status = rt_lt_matmul(st, eager, hit, (const void *)(uintptr_t)b->dev_ptr, a,
                                         (void *)(uintptr_t)d->dev_ptr, run_algo, run_ws);
    if (status != CUBLAS_STATUS_SUCCESS) {
        if (errbuf && errsz) snprintf(errbuf, errsz, "cublasLtMatmul failed: status=%d", status);
        rt_cgraph_mark_failed(st);
        return -1;
    }
    st->cublas_calls++;
    return 1;
}

/* CR11-W1: zero-stall route of plain GEMMs (rt_cublas_gemm via rt_cublaslt_gemm, spans already validated).
 * ALIEN_ML_SYM_GEMM=1 runs every f32 / bf16 / f16 GEMM on the symbolic kernels; auto only the shapes the
 * plain cuBLASLt cache has not prepared (a cold shape would otherwise query the heuristic, or fall back to
 * classic cuBLAS, on the dispatch path). Returns 1 when it ran, -1 on a launch error, 0 otherwise. */
static int rt_lt_sym_plain(RtState *st, const RtSlot *a, const RtSlot *b, RtSlot *c, int m, int n, int k,
                           bool ta, bool tb, int lda, int ldb, int ldc, char *errbuf, size_t errsz) {
    RtSymMode mode = rt_sym_gemm_mode();
    struct RtCublasLt *lt = st->cublaslt;
    if (mode == RT_SYM_MODE_OFF || !lt || st->cu.is_mock || !a || !b || !c || !a->is_cuda || !b->is_cuda ||
        !c->is_cuda || a->dtype != b->dtype || a->dtype != c->dtype)
        return 0;
    if (mode == RT_SYM_MODE_AUTO && lt->handle && lt->plain_enabled) {
        RtLtKey key = {.m = m, .n = n, .k = k, .ta = ta, .tb = tb, .lda = lda, .ldb = ldb,
                       .ldc = ldc, .dtype = a->dtype, .ep = RT_LT_NONE};
        RtLtEntry *oldest = NULL;
        RtLtEntry *hit = rt_lt_find_entry(lt->plain_entries, lt->n_plain_entries, RT_LT_PLAIN_CACHE_SIZE, key, &oldest);
        if (hit && hit->op) return 0;
    }
    RtSymLaunch l;
    if (!rt_sym_gemm_ensure(st, &lt->sym) ||
        !rt_sym_gemm_plan(&lt->sym, a->dtype, m, n, k, ta, tb, lda, ldb, ldc, 0, &l))
        return 0;
    if (mode == RT_SYM_MODE_AUTO) lt->sym.lt_cache_misses++;
    char ec[64];
    int rc = rt_sym_gemm_launch(st, &lt->sym, &l, a->dev_ptr, b->dev_ptr, 0, c->dev_ptr, m, n, k, ec, errbuf, errsz);
    if (rc > 0) lt->sym.plain_hits++;
    return rc;
}

/* rt_cublas_gemm validates spans and aliases before calling this optional
 * route. A cold capture or unsupported shape may use the classic cuBLAS path;
 * never fall back after attempting a launch. */
static int rt_cublaslt_gemm(RtState *st, const RtSlot *a, const RtSlot *b, RtSlot *c,
                           int m, int n, int k, bool ta, bool tb, int lda, int ldb, int ldc,
                           char *errbuf, size_t errsz) {
    int tf32 = (st->tf32 && a && a->dtype == DT_F32) ? 1 : 0;
    if (!tf32) {
        int sym = rt_lt_sym_plain(st, a, b, c, m, n, k, ta, tb, lda, ldb, ldc, errbuf, errsz);
        if (sym != 0) return sym;
    }
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || !lt->handle || !lt->plain_enabled || st->cu.is_mock ||
        !rt_lt_slot_fits(a, a->dtype, 0) || !rt_lt_slot_fits(b, a->dtype, 0) ||
        !rt_lt_slot_fits(c, a->dtype, 0)) return 0;
    RtLtKey key = {.m = m, .n = n, .k = k, .ta = ta, .tb = tb, .lda = lda, .ldb = ldb,
                   .ldc = ldc, .dtype = a->dtype, .ep = RT_LT_NONE, .tf32 = tf32};
    RtLtEntry *oldest = NULL;
    RtLtEntry *hit = rt_lt_find_entry(lt->plain_entries, lt->n_plain_entries,
                                     RT_LT_PLAIN_CACHE_SIZE, key, &oldest);
    uint64_t tick = ++lt->plain_clock;
    if (!hit) {
        if (st->cu.is_capturing) return 0;
        char ec[64], details[256];
        bool empty = !oldest->used;
        uint64_t t0 = rt_sym_now_ns();
        lt->sym.lt_cache_misses++;
        bool prepared = rt_lt_entry_prepare_ex(st, NULL, oldest, key, a, b, c, NULL, NULL, 0, ec, details, sizeof(details));
        rt_sym_gemm_note_stall(&lt->sym, t0);
        if (!prepared) {
            if (st->poisoned) {
                if (errbuf && errsz) snprintf(errbuf, errsz, "%s", details);
                return -1;
            }
            rt_lt_entry_destroy(lt, oldest);
            *oldest = (RtLtEntry){.key = key}; /* Remember the unavailable descriptor. */
        }
        if (empty) ++lt->n_plain_entries;
        hit = oldest;
    }
    uint64_t last = hit->used;
    hit->used = tick;
    if (!hit->op) return 0;

    RtLtStreamBufs *bufs = NULL;
    bool pref_classic = !st->deterministic && hit->prefer_classic;
    size_t run_ws = (st->deterministic && hit->has_det_algo) ? hit->det_workspace_size : hit->workspace_size;
    if (!st->cu.is_capturing) {
        /* Repeated sweeps with dozens of distinct shapes are not hot reuse.
         * Promote to empirical autotuning once hit reaches rt_lt_tune_min_hits(st) (default 2). */
        if (!hit->tune_done && !st->deterministic)
            hit->hot_calls = last && tick - last <= RT_LT_PLAIN_HOT_WINDOW ? hit->hot_calls + 1 : 1;
        bool tune = !st->deterministic && !hit->tune_done && hit->hot_calls >= rt_lt_tune_min_hits(st) && !rt_sym_gemm_no_stall_cache(st);
        if (tune || (!pref_classic && run_ws)) {
            char details[256];
            bufs = rt_lt_stream_bufs(st, details, sizeof(details));
            if (!bufs) return 0;
        }
        if (tune) {
            RtLtTuneResult r = rt_lt_tune_plain(st, bufs, hit, a, b, c);
            hit->tune_done = r == RT_LT_TUNE_SETTLED ||
                             (r == RT_LT_TUNE_RETRY && ++hit->tune_tries >= RT_LT_PLAIN_TUNE_TRIES);
            if (st->poisoned) {
                if (errbuf && errsz) snprintf(errbuf, errsz, "CUDA fault while timing cuBLASLt candidates");
                return -1;
            }
            pref_classic = !st->deterministic && hit->prefer_classic;
        }
        if (pref_classic) return 0;
    } else if (pref_classic && rt_cublaslt_classic_graph_workspace(st)) {
        return 0;
    }
    return rt_lt_run_plain(st, bufs, hit, a, b, c, errbuf, errsz);
}

/* CR9-W2: Single-pass fused sm_80 mma.sync.m16n8k16 BF16/FP16 GEMM + bias + SiLU PTX kernel.
 * CTA tile 64x64x32, 4 warps (128 threads, 2x2 warp grid, 32x32 per warp = 2x4 m16n8k16 tiles),
 * double-buffered 16 KB XOR-swizzled shared memory with 16-byte cp.async.cg.shared.global and
 * ldmatrix.x4. Zero stack frame, zero spills across sm_80/86/90/100. */
#define RT_CR9_CP_A(STG, P_ROW, OFF, PTR, LBL) \
    "  and.pred %p7, " P_ROW ", %p6;\n" \
    "  add.u32 %r40, " STG ", " OFF ";\n" \
    "  @%p7  cp.async.cg.shared.global [%r40], [" PTR "], 16;\n" \
    "  @!%p7 st.shared.v4.u32 [%r40], {%r39, %r39, %r39, %r39};\n"

#define RT_CR9_CP_B_NN(STG, P_K, OFF, PTR, LBL) \
    "  and.pred %p7, %p2, " P_K ";\n" \
    "  add.u32 %r40, " STG ", " OFF ";\n" \
    "  @%p7  cp.async.cg.shared.global [%r40], [" PTR "], 16;\n" \
    "  @!%p7 st.shared.v4.u32 [%r40], {%r39, %r39, %r39, %r39};\n"

#define RT_CR9_CP_B_NT(STG, P_N, OFF, PTR, LBL) \
    "  and.pred %p7, " P_N ", %p6;\n" \
    "  add.u32 %r40, " STG ", " OFF ";\n" \
    "  @%p7  cp.async.cg.shared.global [%r40], [" PTR "], 16;\n" \
    "  @!%p7 st.shared.v4.u32 [%r40], {%r39, %r39, %r39, %r39};\n"

#define RT_CR9_MMA8(DT, A0, A1, A2, A3, A4, A5, A6, A7) \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c0,%c1,%c2,%c3}, {" A0 "," A1 "," A2 "," A3 "}, {%b0,%b1}, {%c0,%c1,%c2,%c3};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c4,%c5,%c6,%c7}, {" A0 "," A1 "," A2 "," A3 "}, {%b2,%b3}, {%c4,%c5,%c6,%c7};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c8,%c9,%c10,%c11}, {" A0 "," A1 "," A2 "," A3 "}, {%b4,%b5}, {%c8,%c9,%c10,%c11};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c12,%c13,%c14,%c15}, {" A0 "," A1 "," A2 "," A3 "}, {%b6,%b7}, {%c12,%c13,%c14,%c15};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c16,%c17,%c18,%c19}, {" A4 "," A5 "," A6 "," A7 "}, {%b0,%b1}, {%c16,%c17,%c18,%c19};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c20,%c21,%c22,%c23}, {" A4 "," A5 "," A6 "," A7 "}, {%b2,%b3}, {%c20,%c21,%c22,%c23};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c24,%c25,%c26,%c27}, {" A4 "," A5 "," A6 "," A7 "}, {%b4,%b5}, {%c24,%c25,%c26,%c27};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c28,%c29,%c30,%c31}, {" A4 "," A5 "," A6 "," A7 "}, {%b6,%b7}, {%c28,%c29,%c30,%c31};\n"

#define RT_CR9_SILU_F32(V) \
    "  mul.f32 %f6, " V ", 0fBFB8AA3B;\n" \
    "  ex2.approx.ftz.f32 %f6, %f6;\n" \
    "  add.f32 %f6, %f6, 0f3F800000;\n" \
    "  rcp.approx.ftz.f32 %f6, %f6;\n" \
    "  mul.f32 " V ", " V ", %f6;\n"

#define RT_CR9_PACK_BF16(R, LO, HI) "  cvt.rn.bf16x2.f32 " R ", " HI ", " LO ";\n"
#define RT_CR9_PACK_F16(R, LO, HI) \
    "  cvt.rn.f16.f32 %h0, " LO "; cvt.rn.f16.f32 %h1, " HI "; mov.b32 " R ", {%h0, %h1};\n"

#define RT_CR9_BIAS_BF16 \
    "  shl.b32 %r42, %r41, 16; and.b32 %r43, %r41, 0xffff0000; mov.b32 %f0, %r42; mov.b32 %f1, %r43;\n"
#define RT_CR9_BIAS_F16 \
    "  mov.b32 {%h0, %h1}, %r41; cvt.f32.f16 %f0, %h0; cvt.f32.f16 %f1, %h1;\n"

#define RT_CR9_EPI_SROW(ROW_L, C0, C1, PACK_MAC) \
    "  add.f32 %f2, " C0 ", %f0; add.f32 %f3, " C1 ", %f1;\n" \
    RT_CR9_SILU_F32("%f2") RT_CR9_SILU_F32("%f3") \
    PACK_MAC("%r44", "%f2", "%f3") \
    "  mad.lo.u32 %r40, " ROW_L ", 144, %r45; add.u32 %r40, %r10, %r40;\n" \
    "  st.shared.b32 [%r40], %r44;\n"

#define RT_CR9_EPI_NI(NI, C0, C1, C2, C3, C16, C17, C18, C19, BIAS_MAC, PACK_MAC) \
    "  add.s32 %r42, %r46, " #NI "*8;\n" \
    "  setp.lt.s32 %p12, %r42, %r1;\n" \
    "  @!%p12 bra L_en_" #NI ";\n" \
    "  cvt.u64.s32 %rd12, %r42; shl.b64 %rd12, %rd12, 1; add.s64 %rd12, %rd2, %rd12;\n" \
    "  ld.global.nc.b32 %r41, [%rd12];\n" \
    BIAS_MAC \
    "  add.u32 %r45, %r51, " #NI "*16;\n" \
    RT_CR9_EPI_SROW("%r47", C0, C1, PACK_MAC) \
    RT_CR9_EPI_SROW("%r48", C2, C3, PACK_MAC) \
    RT_CR9_EPI_SROW("%r49", C16, C17, PACK_MAC) \
    RT_CR9_EPI_SROW("%r50", C18, C19, PACK_MAC) \
    "L_en_" #NI ":\n"

#define RT_CR9_STORE_V4(ROFF, LBL) \
    "  add.s32 %r47, %r46, " #ROFF ";\n" \
    "  setp.lt.s32 %p8, %r47, %r0;\n" \
    "  @!%p8 bra " LBL ";\n" \
    "  add.u32 %r48, %r44, " #ROFF "*144;\n" \
    "  ld.shared.v4.u32 {%r52, %r53, %r54, %r55}, [%r48];\n" \
    "  mul.wide.s32 %rd12, %r47, %r1; add.s64 %rd12, %rd12, %rd13; shl.b64 %rd12, %rd12, 1; add.s64 %rd12, %rd3, %rd12;\n" \
    "  st.global.v4.u32 [%rd12], {%r52, %r53, %r54, %r55};\n" \
    LBL ":\n"

#define RT_CR9_EPILOGUE(BIAS_MAC, PACK_MAC) \
    "  shr.u32 %r40, %r5, 2; and.b32 %r41, %r5, 3; shl.b32 %r41, %r41, 1;\n" \
    "  add.s32 %r46, %r7, %r9; add.s32 %r46, %r46, %r41;\n" \
    "  add.u32 %r51, %r9, %r41; shl.b32 %r51, %r51, 1;\n" \
    "  add.u32 %r47, %r8, %r40; add.u32 %r48, %r47, 8; add.u32 %r49, %r47, 16; add.u32 %r50, %r47, 24;\n" \
    RT_CR9_EPI_NI(0, "%c0", "%c1", "%c2", "%c3", "%c16", "%c17", "%c18", "%c19", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI_NI(1, "%c4", "%c5", "%c6", "%c7", "%c20", "%c21", "%c22", "%c23", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI_NI(2, "%c8", "%c9", "%c10", "%c11", "%c24", "%c25", "%c26", "%c27", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI_NI(3, "%c12", "%c13", "%c14", "%c15", "%c28", "%c29", "%c30", "%c31", BIAS_MAC, PACK_MAC) \
    "  bar.sync 0;\n" \
    "  shr.u32 %r40, %r3, 3; and.b32 %r41, %r3, 7; shl.b32 %r42, %r41, 3; add.s32 %r43, %r7, %r42;\n" \
    "  setp.lt.s32 %p9, %r43, %r1;\n" \
    "  @!%p9 bra L_edone;\n" \
    "  shl.b32 %r45, %r41, 4; mad.lo.u32 %r44, %r40, 144, %r45; add.u32 %r44, %r10, %r44;\n" \
    "  add.s32 %r46, %r6, %r40; cvt.u64.s32 %rd13, %r43;\n" \
    RT_CR9_STORE_V4(0,  "L_sv0") \
    RT_CR9_STORE_V4(16, "L_sv1") \
    RT_CR9_STORE_V4(32, "L_sv2") \
    RT_CR9_STORE_V4(48, "L_sv3") \
    "L_edone:\n"

/* Helper macros for NN (tb=0) and NT (tb=1) B-tile setup, async copy, and ldmatrix. */
#define RT_CR9_TB_NN_SETUP \
    "  shr.u32 %r30, %r3, 3; and.b32 %r31, %r3, 7; add.u32 %r32, %r30, 16;\n" \
    "  and.b32 %r33, %r30, 7; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r13, %r30, 3; add.u32 %r13, %r13, %r33; shl.b32 %r13, %r13, 4; add.u32 %r13, %r13, 4096;\n" \
    "  add.u32 %r14, %r13, 2048;\n" \
    "  shl.b32 %r34, %r31, 3; add.s32 %r34, %r7, %r34; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  mov.s32 %r37, %r30; mov.s32 %r38, %r32;\n" \
    "  mul.wide.s32 %rd6, %r30, %r1; cvt.u64.s32 %rd12, %r34; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r32, %r1; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  cvt.u64.s32 %rd8, %r1; shl.b64 %rd8, %rd8, 6;\n" \
    /* B NN ldmatrix offsets (%r24..%r27): kr = ks*16 + (lane&15), n8 = (warp_n>>3) + nb*2 + (lane>>4). */ \
    "  and.b32 %r30, %r5, 15; shr.u32 %r31, %r9, 3; shr.u32 %r32, %r5, 4; add.u32 %r31, %r31, %r32;\n" \
    "  and.b32 %r33, %r30, 7; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r24, %r30, 3; add.u32 %r24, %r24, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 4096;\n" \
    "  add.u32 %r26, %r24, 2048;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r25, %r30, 3; add.u32 %r25, %r25, %r34; shl.b32 %r25, %r25, 4; add.u32 %r25, %r25, 4096;\n" \
    "  add.u32 %r27, %r25, 2048;\n"

#define RT_CR9_TB_NT_SETUP \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 32;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r13, %r30, 2; add.u32 %r13, %r13, %r33; shl.b32 %r13, %r13, 4; add.u32 %r13, %r13, 4096;\n" \
    "  add.u32 %r14, %r13, 2048;\n" \
    "  add.s32 %r34, %r7, %r30; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  add.s32 %r35, %r7, %r32; setp.lt.s32 %p3, %r35, %r1;\n" \
    "  mul.wide.s32 %rd6, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r35, %r2; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  mov.u64 %rd8, 64;\n" \
    /* B NT ldmatrix offsets (%r24..%r27): nr = warp_n + nb*16 + ((lane>>4)<<3) + (lane&7), k8 = ks*2 + ((lane>>3)&1). */ \
    "  shr.u32 %r30, %r5, 4; shl.b32 %r30, %r30, 3; and.b32 %r31, %r5, 7; add.u32 %r30, %r30, %r31; add.u32 %r30, %r9, %r30;\n" \
    "  shr.u32 %r31, %r5, 3; and.b32 %r31, %r31, 1;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r24, %r30, 2; add.u32 %r24, %r24, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 4096;\n" \
    "  add.u32 %r25, %r24, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r26, %r30, 2; add.u32 %r26, %r26, %r34; shl.b32 %r26, %r26, 4; add.u32 %r26, %r26, 4096;\n" \
    "  add.u32 %r27, %r26, 1024;\n"

#define RT_CR9_KERNEL_NN(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 128, 1, 1 .minnctapersm 2 {\n" \
    "  .shared .align 16 .b8 smem_silu[16384];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<64>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<32>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<8>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 6; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 6;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 5; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 5;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    "  mov.f32 %c0,0f00000000; mov.f32 %c1,0f00000000; mov.f32 %c2,0f00000000; mov.f32 %c3,0f00000000;\n" \
    "  mov.f32 %c4,0f00000000; mov.f32 %c5,0f00000000; mov.f32 %c6,0f00000000; mov.f32 %c7,0f00000000;\n" \
    "  mov.f32 %c8,0f00000000; mov.f32 %c9,0f00000000; mov.f32 %c10,0f00000000; mov.f32 %c11,0f00000000;\n" \
    "  mov.f32 %c12,0f00000000; mov.f32 %c13,0f00000000; mov.f32 %c14,0f00000000; mov.f32 %c15,0f00000000;\n" \
    "  mov.f32 %c16,0f00000000; mov.f32 %c17,0f00000000; mov.f32 %c18,0f00000000; mov.f32 %c19,0f00000000;\n" \
    "  mov.f32 %c20,0f00000000; mov.f32 %c21,0f00000000; mov.f32 %c22,0f00000000; mov.f32 %c23,0f00000000;\n" \
    "  mov.f32 %c24,0f00000000; mov.f32 %c25,0f00000000; mov.f32 %c26,0f00000000; mov.f32 %c27,0f00000000;\n" \
    "  mov.f32 %c28,0f00000000; mov.f32 %c29,0f00000000; mov.f32 %c30,0f00000000; mov.f32 %c31,0f00000000;\n" \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 32;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.u32 %r12, %r11, 2048;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  add.s32 %r35, %r6, %r32; setp.lt.s32 %p1, %r35, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  mul.wide.s32 %rd5, %r35, %r2; add.s64 %rd5, %rd5, %rd12; shl.b64 %rd5, %rd5, 1; add.s64 %rd5, %rd0, %rd5;\n" \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r21, %r20, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    "  add.u32 %r23, %r22, 1024;\n" \
    RT_CR9_TB_NN_SETUP \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    "  setp.lt.s32 %p4, %r37, %r2; setp.lt.s32 %p5, %r38, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L_pa0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L_pa1") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L_pb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L_pb1") \
    "  cp.async.commit_group;\n" \
    "L_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64; add.s64 %rd5, %rd5, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  xor.b32 %r54, %r53, 8192; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r37; setp.lt.s32 %p4, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r38; setp.lt.s32 %p5, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L_la0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L_la1") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L_lb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L_ksync;\n" \
    "L_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r21; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r23; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  bar.sync 0;\n" \
    "  xor.b32 %r53, %r53, 8192;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L_kloop;\n" \
    RT_CR9_EPILOGUE(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

#define RT_CR9_KERNEL_NT(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 128, 1, 1 .minnctapersm 2 {\n" \
    "  .shared .align 16 .b8 smem_silu[16384];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<64>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<32>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<8>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 6; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 6;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 5; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 5;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    "  mov.f32 %c0,0f00000000; mov.f32 %c1,0f00000000; mov.f32 %c2,0f00000000; mov.f32 %c3,0f00000000;\n" \
    "  mov.f32 %c4,0f00000000; mov.f32 %c5,0f00000000; mov.f32 %c6,0f00000000; mov.f32 %c7,0f00000000;\n" \
    "  mov.f32 %c8,0f00000000; mov.f32 %c9,0f00000000; mov.f32 %c10,0f00000000; mov.f32 %c11,0f00000000;\n" \
    "  mov.f32 %c12,0f00000000; mov.f32 %c13,0f00000000; mov.f32 %c14,0f00000000; mov.f32 %c15,0f00000000;\n" \
    "  mov.f32 %c16,0f00000000; mov.f32 %c17,0f00000000; mov.f32 %c18,0f00000000; mov.f32 %c19,0f00000000;\n" \
    "  mov.f32 %c20,0f00000000; mov.f32 %c21,0f00000000; mov.f32 %c22,0f00000000; mov.f32 %c23,0f00000000;\n" \
    "  mov.f32 %c24,0f00000000; mov.f32 %c25,0f00000000; mov.f32 %c26,0f00000000; mov.f32 %c27,0f00000000;\n" \
    "  mov.f32 %c28,0f00000000; mov.f32 %c29,0f00000000; mov.f32 %c30,0f00000000; mov.f32 %c31,0f00000000;\n" \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 32;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.u32 %r12, %r11, 2048;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  add.s32 %r35, %r6, %r32; setp.lt.s32 %p1, %r35, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  mul.wide.s32 %rd5, %r35, %r2; add.s64 %rd5, %rd5, %rd12; shl.b64 %rd5, %rd5, 1; add.s64 %rd5, %rd0, %rd5;\n" \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r21, %r20, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    "  add.u32 %r23, %r22, 1024;\n" \
    RT_CR9_TB_NT_SETUP \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L_pa0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L_pa1") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L_pb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L_pb1") \
    "  cp.async.commit_group;\n" \
    "L_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64; add.s64 %rd5, %rd5, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  xor.b32 %r54, %r53, 8192; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L_la0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L_la1") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L_lb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L_ksync;\n" \
    "L_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r21; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r23; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  bar.sync 0;\n" \
    "  xor.b32 %r53, %r53, 8192;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L_kloop;\n" \
    RT_CR9_EPILOGUE(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

/* 128x128x32 CTA tile (8 warps = 256 threads, 4x2 warp layout, 32x64 per warp = 2x8 m16n8k16 tiles,
 * double-buffered 32 KB XOR-swizzled SMEM, 100% coalesced 256-byte row st.global.v4.u32 epilogue). */
#define RT_CR9_MMA8_HI(DT, A0, A1, A2, A3, A4, A5, A6, A7) \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c32,%c33,%c34,%c35}, {" A0 "," A1 "," A2 "," A3 "}, {%b0,%b1}, {%c32,%c33,%c34,%c35};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c36,%c37,%c38,%c39}, {" A0 "," A1 "," A2 "," A3 "}, {%b2,%b3}, {%c36,%c37,%c38,%c39};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c40,%c41,%c42,%c43}, {" A0 "," A1 "," A2 "," A3 "}, {%b4,%b5}, {%c40,%c41,%c42,%c43};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c44,%c45,%c46,%c47}, {" A0 "," A1 "," A2 "," A3 "}, {%b6,%b7}, {%c44,%c45,%c46,%c47};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c48,%c49,%c50,%c51}, {" A4 "," A5 "," A6 "," A7 "}, {%b0,%b1}, {%c48,%c49,%c50,%c51};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c52,%c53,%c54,%c55}, {" A4 "," A5 "," A6 "," A7 "}, {%b2,%b3}, {%c52,%c53,%c54,%c55};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c56,%c57,%c58,%c59}, {" A4 "," A5 "," A6 "," A7 "}, {%b4,%b5}, {%c56,%c57,%c58,%c59};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c60,%c61,%c62,%c63}, {" A4 "," A5 "," A6 "," A7 "}, {%b6,%b7}, {%c60,%c61,%c62,%c63};\n"

#define RT_CR9_EPI128_SROW(ROW_L, C0, C1, PACK_MAC) \
    "  add.f32 %f2, " C0 ", %f0; add.f32 %f3, " C1 ", %f1;\n" \
    RT_CR9_SILU_F32("%f2") RT_CR9_SILU_F32("%f3") \
    PACK_MAC("%r44", "%f2", "%f3") \
    "  and.b32 %r40, " ROW_L ", 7; xor.b32 %r40, %r45, %r40; shl.b32 %r40, %r40, 4;\n" \
    "  shl.b32 %r52, " ROW_L ", 8; add.u32 %r40, %r40, %r52; add.u32 %r40, %r40, %r51; add.u32 %r40, %r10, %r40;\n" \
    "  st.shared.b32 [%r40], %r44;\n"

#define RT_CR9_EPI128_NI(NI, C0, C1, C2, C3, C16, C17, C18, C19, BIAS_MAC, PACK_MAC) \
    "  add.s32 %r42, %r46, " #NI "*8;\n" \
    "  setp.lt.s32 %p12, %r42, %r1;\n" \
    "  @!%p12 bra L128_en_" #NI ";\n" \
    "  cvt.u64.s32 %rd12, %r42; shl.b64 %rd12, %rd12, 1; add.s64 %rd12, %rd2, %rd12;\n" \
    "  ld.global.nc.b32 %r41, [%rd12];\n" \
    BIAS_MAC \
    "  add.u32 %r45, %r53, " #NI ";\n" \
    RT_CR9_EPI128_SROW("%r47", C0, C1, PACK_MAC) \
    RT_CR9_EPI128_SROW("%r48", C2, C3, PACK_MAC) \
    RT_CR9_EPI128_SROW("%r49", C16, C17, PACK_MAC) \
    RT_CR9_EPI128_SROW("%r50", C18, C19, PACK_MAC) \
    "L128_en_" #NI ":\n"

#define RT_CR9_STORE128_V4(ROFF, LBL) \
    "  add.s32 %r47, %r46, " #ROFF ";\n" \
    "  setp.lt.s32 %p8, %r47, %r0;\n" \
    "  @!%p8 bra " LBL ";\n" \
    "  add.u32 %r48, %r40, " #ROFF "; and.b32 %r49, %r48, 7; xor.b32 %r49, %r41, %r49; shl.b32 %r49, %r49, 4;\n" \
    "  shl.b32 %r48, %r48, 8; add.u32 %r48, %r48, %r49; add.u32 %r48, %r10, %r48;\n" \
    "  ld.shared.v4.u32 {%r52, %r53, %r54, %r55}, [%r48];\n" \
    "  st.global.v4.u32 [%rd12], {%r52, %r53, %r54, %r55};\n" \
    "  add.s64 %rd12, %rd12, %rd14;\n" \
    LBL ":\n"

#define RT_CR9_EPILOGUE128(BIAS_MAC, PACK_MAC) \
    "  shr.u32 %r40, %r5, 2; and.b32 %r41, %r5, 3; shl.b32 %r41, %r41, 1;\n" \
    "  add.s32 %r46, %r7, %r9; add.s32 %r46, %r46, %r41;\n" \
    "  shr.u32 %r53, %r9, 3; shl.b32 %r51, %r41, 1;\n" \
    "  add.u32 %r47, %r8, %r40; add.u32 %r48, %r47, 8; add.u32 %r49, %r47, 16; add.u32 %r50, %r47, 24;\n" \
    RT_CR9_EPI128_NI(0, "%c0", "%c1", "%c2", "%c3", "%c16", "%c17", "%c18", "%c19", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(1, "%c4", "%c5", "%c6", "%c7", "%c20", "%c21", "%c22", "%c23", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(2, "%c8", "%c9", "%c10", "%c11", "%c24", "%c25", "%c26", "%c27", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(3, "%c12", "%c13", "%c14", "%c15", "%c28", "%c29", "%c30", "%c31", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(4, "%c32", "%c33", "%c34", "%c35", "%c48", "%c49", "%c50", "%c51", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(5, "%c36", "%c37", "%c38", "%c39", "%c52", "%c53", "%c54", "%c55", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(6, "%c40", "%c41", "%c42", "%c43", "%c56", "%c57", "%c58", "%c59", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI128_NI(7, "%c44", "%c45", "%c46", "%c47", "%c60", "%c61", "%c62", "%c63", BIAS_MAC, PACK_MAC) \
    "  bar.sync 0;\n" \
    "  shr.u32 %r40, %r3, 4; and.b32 %r41, %r3, 15; shl.b32 %r42, %r41, 3; add.s32 %r43, %r7, %r42;\n" \
    "  setp.lt.s32 %p9, %r43, %r1;\n" \
    "  @!%p9 bra L128_edone;\n" \
    "  add.s32 %r46, %r6, %r40; cvt.u64.s32 %rd13, %r43;\n" \
    "  mul.wide.s32 %rd12, %r46, %r1; add.s64 %rd12, %rd12, %rd13; shl.b64 %rd12, %rd12, 1; add.s64 %rd12, %rd3, %rd12;\n" \
    "  cvt.u64.s32 %rd14, %r1; shl.b64 %rd14, %rd14, 5;\n" \
    RT_CR9_STORE128_V4(0,   "L128_sv0") \
    RT_CR9_STORE128_V4(16,  "L128_sv1") \
    RT_CR9_STORE128_V4(32,  "L128_sv2") \
    RT_CR9_STORE128_V4(48,  "L128_sv3") \
    RT_CR9_STORE128_V4(64,  "L128_sv4") \
    RT_CR9_STORE128_V4(80,  "L128_sv5") \
    RT_CR9_STORE128_V4(96,  "L128_sv6") \
    RT_CR9_STORE128_V4(112, "L128_sv7") \
    "L128_edone:\n"

#define RT_CR9_ZERO_C64 \
    "  mov.f32 %c0,0f00000000; mov.f32 %c1,0f00000000; mov.f32 %c2,0f00000000; mov.f32 %c3,0f00000000;\n" \
    "  mov.f32 %c4,0f00000000; mov.f32 %c5,0f00000000; mov.f32 %c6,0f00000000; mov.f32 %c7,0f00000000;\n" \
    "  mov.f32 %c8,0f00000000; mov.f32 %c9,0f00000000; mov.f32 %c10,0f00000000; mov.f32 %c11,0f00000000;\n" \
    "  mov.f32 %c12,0f00000000; mov.f32 %c13,0f00000000; mov.f32 %c14,0f00000000; mov.f32 %c15,0f00000000;\n" \
    "  mov.f32 %c16,0f00000000; mov.f32 %c17,0f00000000; mov.f32 %c18,0f00000000; mov.f32 %c19,0f00000000;\n" \
    "  mov.f32 %c20,0f00000000; mov.f32 %c21,0f00000000; mov.f32 %c22,0f00000000; mov.f32 %c23,0f00000000;\n" \
    "  mov.f32 %c24,0f00000000; mov.f32 %c25,0f00000000; mov.f32 %c26,0f00000000; mov.f32 %c27,0f00000000;\n" \
    "  mov.f32 %c28,0f00000000; mov.f32 %c29,0f00000000; mov.f32 %c30,0f00000000; mov.f32 %c31,0f00000000;\n" \
    "  mov.f32 %c32,0f00000000; mov.f32 %c33,0f00000000; mov.f32 %c34,0f00000000; mov.f32 %c35,0f00000000;\n" \
    "  mov.f32 %c36,0f00000000; mov.f32 %c37,0f00000000; mov.f32 %c38,0f00000000; mov.f32 %c39,0f00000000;\n" \
    "  mov.f32 %c40,0f00000000; mov.f32 %c41,0f00000000; mov.f32 %c42,0f00000000; mov.f32 %c43,0f00000000;\n" \
    "  mov.f32 %c44,0f00000000; mov.f32 %c45,0f00000000; mov.f32 %c46,0f00000000; mov.f32 %c47,0f00000000;\n" \
    "  mov.f32 %c48,0f00000000; mov.f32 %c49,0f00000000; mov.f32 %c50,0f00000000; mov.f32 %c51,0f00000000;\n" \
    "  mov.f32 %c52,0f00000000; mov.f32 %c53,0f00000000; mov.f32 %c54,0f00000000; mov.f32 %c55,0f00000000;\n" \
    "  mov.f32 %c56,0f00000000; mov.f32 %c57,0f00000000; mov.f32 %c58,0f00000000; mov.f32 %c59,0f00000000;\n" \
    "  mov.f32 %c60,0f00000000; mov.f32 %c61,0f00000000; mov.f32 %c62,0f00000000; mov.f32 %c63,0f00000000;\n"

#define RT_CR9_KERNEL128_NN(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 256, 1, 1 .minnctapersm 2 {\n" \
    "  .shared .align 16 .b8 smem_silu[32768];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<72>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<64>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<8>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 7; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 7;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 5; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 6;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    RT_CR9_ZERO_C64 \
    /* A[128][32]: 256 threads -> 2 chunks/thread (rows tid>>2 and +64). */ \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 64;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.u32 %r12, %r11, 4096;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  add.s32 %r35, %r6, %r32; setp.lt.s32 %p1, %r35, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  mul.wide.s32 %rd5, %r35, %r2; add.s64 %rd5, %rd5, %rd12; shl.b64 %rd5, %rd5, 1; add.s64 %rd5, %rd0, %rd5;\n" \
    /* A ldmatrix offsets (%r20..%r23). */ \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r21, %r20, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    "  add.u32 %r23, %r22, 1024;\n" \
    /* B[32][128] NN: 256 threads -> 2 chunks/thread (kr = tid>>4 and +16, n8 = tid&15). */ \
    "  shr.u32 %r30, %r3, 4; and.b32 %r31, %r3, 15; add.u32 %r32, %r30, 16;\n" \
    "  and.b32 %r33, %r30, 7; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r13, %r30, 4; add.u32 %r13, %r13, %r33; shl.b32 %r13, %r13, 4; add.u32 %r13, %r13, 8192;\n" \
    "  add.u32 %r14, %r13, 4096;\n" \
    "  shl.b32 %r34, %r31, 3; add.s32 %r34, %r7, %r34; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  mov.s32 %r37, %r30; mov.s32 %r38, %r32;\n" \
    "  mul.wide.s32 %rd6, %r30, %r1; cvt.u64.s32 %rd12, %r34; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r32, %r1; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  cvt.u64.s32 %rd8, %r1; shl.b64 %rd8, %rd8, 6;\n" \
    /* B NN ldmatrix offsets: %r24..%r27 (ks=0, nb=0..3), %r60..%r63 (ks=1, nb=0..3). */ \
    "  and.b32 %r30, %r5, 15; shr.u32 %r31, %r9, 3; shr.u32 %r32, %r5, 4; add.u32 %r31, %r31, %r32;\n" \
    "  and.b32 %r33, %r30, 7; shl.b32 %r35, %r30, 4;\n" \
    "  xor.b32 %r34, %r31, %r33; add.u32 %r24, %r35, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 8192; add.u32 %r60, %r24, 4096;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33; add.u32 %r25, %r35, %r34; shl.b32 %r25, %r25, 4; add.u32 %r25, %r25, 8192; add.u32 %r61, %r25, 4096;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33; add.u32 %r26, %r35, %r34; shl.b32 %r26, %r26, 4; add.u32 %r26, %r26, 8192; add.u32 %r62, %r26, 4096;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33; add.u32 %r27, %r35, %r34; shl.b32 %r27, %r27, 4; add.u32 %r27, %r27, 8192; add.u32 %r63, %r27, 4096;\n" \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    "  setp.lt.s32 %p4, %r37, %r2; setp.lt.s32 %p5, %r38, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L128_pa0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L128_pa1") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L128_pb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L128_pb1") \
    "  cp.async.commit_group;\n" \
    "L128_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L128_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64; add.s64 %rd5, %rd5, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  xor.b32 %r54, %r53, 16384; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r37; setp.lt.s32 %p4, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r38; setp.lt.s32 %p5, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L128_la0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L128_la1") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L128_lb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L128_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L128_ksync;\n" \
    "L128_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L128_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r21; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8_HI(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r23; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r60; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r61; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r62; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r63; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8_HI(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  bar.sync 0;\n" \
    "  xor.b32 %r53, %r53, 16384;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L128_kloop;\n" \
    RT_CR9_EPILOGUE128(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

#define RT_CR9_KERNEL128_NT(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 256, 1, 1 .minnctapersm 2 {\n" \
    "  .shared .align 16 .b8 smem_silu[32768];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<72>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<64>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<8>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 7; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 7;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 5; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 6;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    RT_CR9_ZERO_C64 \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 64;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.u32 %r12, %r11, 4096;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  add.s32 %r35, %r6, %r32; setp.lt.s32 %p1, %r35, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  mul.wide.s32 %rd5, %r35, %r2; add.s64 %rd5, %rd5, %rd12; shl.b64 %rd5, %rd5, 1; add.s64 %rd5, %rd0, %rd5;\n" \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r21, %r20, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    "  add.u32 %r23, %r22, 1024;\n" \
    /* B[128][32] NT: same layout as A, offset +8192. */ \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3; add.u32 %r32, %r30, 64;\n" \
    "  add.u32 %r13, %r11, 8192; add.u32 %r14, %r12, 8192;\n" \
    "  add.s32 %r34, %r7, %r30; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  add.s32 %r35, %r7, %r32; setp.lt.s32 %p3, %r35, %r1;\n" \
    "  mul.wide.s32 %rd6, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r35, %r2; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  mov.u64 %rd8, 64;\n" \
    "  shr.u32 %r30, %r5, 4; shl.b32 %r30, %r30, 3; and.b32 %r31, %r5, 7; add.u32 %r30, %r30, %r31; add.u32 %r30, %r9, %r30;\n" \
    "  shr.u32 %r31, %r5, 3; and.b32 %r31, %r31, 1;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r24, %r30, 2; add.u32 %r24, %r24, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 8192;\n" \
    "  add.u32 %r25, %r24, 1024; add.u32 %r26, %r24, 2048; add.u32 %r27, %r24, 3072;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r60, %r30, 2; add.u32 %r60, %r60, %r34; shl.b32 %r60, %r60, 4; add.u32 %r60, %r60, 8192;\n" \
    "  add.u32 %r61, %r60, 1024; add.u32 %r62, %r60, 2048; add.u32 %r63, %r60, 3072;\n" \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L128_pa0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L128_pa1") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L128_pb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L128_pb1") \
    "  cp.async.commit_group;\n" \
    "L128_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L128_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64; add.s64 %rd5, %rd5, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  xor.b32 %r54, %r53, 16384; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L128_la0") \
    RT_CR9_CP_A("%r55", "%p1", "%r12", "%rd5", "L128_la1") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L128_lb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L128_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L128_ksync;\n" \
    "L128_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L128_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r21; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8_HI(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r23; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a4,%a5,%a6,%a7}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r60; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r61; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  add.u32 %r59, %r58, %r62; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r63; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA8_HI(DT, "%a0", "%a1", "%a2", "%a3", "%a4", "%a5", "%a6", "%a7") \
    "  bar.sync 0;\n" \
    "  xor.b32 %r53, %r53, 16384;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L128_kloop;\n" \
    RT_CR9_EPILOGUE128(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

/* 32x64x32 CTA tile (4 warps = 128 threads, 2x2 warp layout, 16x32 per warp = 1x4 m16n8k16 tiles,
 * 16 accumulators -> ~64 regs -> high occupancy & 2x CTA count on small-M RecSys MLP shapes). */
#define RT_CR9_MMA4(DT) \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c0,%c1,%c2,%c3}, {%a0,%a1,%a2,%a3}, {%b0,%b1}, {%c0,%c1,%c2,%c3};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c4,%c5,%c6,%c7}, {%a0,%a1,%a2,%a3}, {%b2,%b3}, {%c4,%c5,%c6,%c7};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c8,%c9,%c10,%c11}, {%a0,%a1,%a2,%a3}, {%b4,%b5}, {%c8,%c9,%c10,%c11};\n" \
    "  mma.sync.aligned.m16n8k16.row.col.f32." DT "." DT ".f32 {%c12,%c13,%c14,%c15}, {%a0,%a1,%a2,%a3}, {%b6,%b7}, {%c12,%c13,%c14,%c15};\n"

#define RT_CR9_EPI32_NI(NI, C0, C1, C2, C3, BIAS_MAC, PACK_MAC) \
    "  add.s32 %r42, %r46, " #NI "*8;\n" \
    "  setp.lt.s32 %p12, %r42, %r1;\n" \
    "  @!%p12 bra L32_en_" #NI ";\n" \
    "  cvt.u64.s32 %rd12, %r42; shl.b64 %rd12, %rd12, 1; add.s64 %rd12, %rd2, %rd12;\n" \
    "  ld.global.nc.b32 %r41, [%rd12];\n" \
    BIAS_MAC \
    "  add.u32 %r45, %r51, " #NI "*16;\n" \
    RT_CR9_EPI_SROW("%r47", C0, C1, PACK_MAC) \
    RT_CR9_EPI_SROW("%r48", C2, C3, PACK_MAC) \
    "L32_en_" #NI ":\n"

#define RT_CR9_EPILOGUE32(BIAS_MAC, PACK_MAC) \
    "  shr.u32 %r40, %r5, 2; and.b32 %r41, %r5, 3; shl.b32 %r41, %r41, 1;\n" \
    "  add.s32 %r46, %r7, %r9; add.s32 %r46, %r46, %r41;\n" \
    "  add.u32 %r51, %r9, %r41; shl.b32 %r51, %r51, 1;\n" \
    "  add.u32 %r47, %r8, %r40; add.u32 %r48, %r47, 8;\n" \
    RT_CR9_EPI32_NI(0, "%c0", "%c1", "%c2", "%c3", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI32_NI(1, "%c4", "%c5", "%c6", "%c7", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI32_NI(2, "%c8", "%c9", "%c10", "%c11", BIAS_MAC, PACK_MAC) \
    RT_CR9_EPI32_NI(3, "%c12", "%c13", "%c14", "%c15", BIAS_MAC, PACK_MAC) \
    "  bar.sync 0;\n" \
    "  shr.u32 %r40, %r3, 3; and.b32 %r41, %r3, 7; shl.b32 %r42, %r41, 3; add.s32 %r43, %r7, %r42;\n" \
    "  setp.lt.s32 %p9, %r43, %r1;\n" \
    "  @!%p9 bra L32_edone;\n" \
    "  shl.b32 %r45, %r41, 4; mad.lo.u32 %r44, %r40, 144, %r45; add.u32 %r44, %r10, %r44;\n" \
    "  add.s32 %r46, %r6, %r40; cvt.u64.s32 %rd13, %r43;\n" \
    RT_CR9_STORE_V4(0,  "L32_sv0") \
    RT_CR9_STORE_V4(16, "L32_sv1") \
    "L32_edone:\n"

#define RT_CR9_KERNEL32_NN(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 128, 1, 1 .minnctapersm 4 {\n" \
    "  .shared .align 16 .b8 smem_silu[12288];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<64>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<16>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<4>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 5; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 6;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 4; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 5;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    "  mov.f32 %c0,0f00000000; mov.f32 %c1,0f00000000; mov.f32 %c2,0f00000000; mov.f32 %c3,0f00000000;\n" \
    "  mov.f32 %c4,0f00000000; mov.f32 %c5,0f00000000; mov.f32 %c6,0f00000000; mov.f32 %c7,0f00000000;\n" \
    "  mov.f32 %c8,0f00000000; mov.f32 %c9,0f00000000; mov.f32 %c10,0f00000000; mov.f32 %c11,0f00000000;\n" \
    "  mov.f32 %c12,0f00000000; mov.f32 %c13,0f00000000; mov.f32 %c14,0f00000000; mov.f32 %c15,0f00000000;\n" \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    /* B[32][64] NN starts at +2048 inside each 6144-byte stage. */ \
    "  shr.u32 %r30, %r3, 3; and.b32 %r31, %r3, 7; add.u32 %r32, %r30, 16;\n" \
    "  and.b32 %r33, %r30, 7; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r13, %r30, 3; add.u32 %r13, %r13, %r33; shl.b32 %r13, %r13, 4; add.u32 %r13, %r13, 2048;\n" \
    "  add.u32 %r14, %r13, 2048;\n" \
    "  shl.b32 %r34, %r31, 3; add.s32 %r34, %r7, %r34; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  mov.s32 %r37, %r30; mov.s32 %r38, %r32;\n" \
    "  mul.wide.s32 %rd6, %r30, %r1; cvt.u64.s32 %rd12, %r34; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r32, %r1; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  cvt.u64.s32 %rd8, %r1; shl.b64 %rd8, %rd8, 6;\n" \
    "  and.b32 %r30, %r5, 15; shr.u32 %r31, %r9, 3; shr.u32 %r32, %r5, 4; add.u32 %r31, %r31, %r32;\n" \
    "  and.b32 %r33, %r30, 7; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r24, %r30, 3; add.u32 %r24, %r24, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 2048;\n" \
    "  add.u32 %r26, %r24, 2048;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r25, %r30, 3; add.u32 %r25, %r25, %r34; shl.b32 %r25, %r25, 4; add.u32 %r25, %r25, 2048;\n" \
    "  add.u32 %r27, %r25, 2048;\n" \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    "  setp.lt.s32 %p4, %r37, %r2; setp.lt.s32 %p5, %r38, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L32_pa0") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L32_pb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L32_pb1") \
    "  cp.async.commit_group;\n" \
    "L32_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L32_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  sub.u32 %r54, 6144, %r53; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r37; setp.lt.s32 %p4, %r57, %r2;\n" \
    "  add.s32 %r57, %r56, %r38; setp.lt.s32 %p5, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L32_la0") \
    RT_CR9_CP_B_NN("%r55", "%p4", "%r13", "%rd6", "L32_lb0") \
    RT_CR9_CP_B_NN("%r55", "%p5", "%r14", "%rd7", "L32_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L32_ksync;\n" \
    "L32_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L32_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA4(DT) \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.trans.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA4(DT) \
    "  bar.sync 0;\n" \
    "  sub.u32 %r53, 6144, %r53;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L32_kloop;\n" \
    RT_CR9_EPILOGUE32(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

#define RT_CR9_KERNEL32_NT(NAME, DT, BIAS_MAC, PACK_MAC) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_a, .param .u64 p_b, .param .u64 p_bias, .param .u64 p_d,\n" \
    "  .param .s32 p_m, .param .s32 p_n, .param .s32 p_k\n" \
    ") .maxntid 128, 1, 1 .minnctapersm 4 {\n" \
    "  .shared .align 16 .b8 smem_silu[12288];\n" \
    "  .reg .pred %p<16>; .reg .b32 %r<64>; .reg .b64 %rd<16>;\n" \
    "  .reg .f32 %c<16>; .reg .f32 %f<8>; .reg .b16 %h<4>;\n" \
    "  .reg .b32 %a<4>; .reg .b32 %b<8>;\n" \
    "  ld.param.u64 %rd0, [p_a]; ld.param.u64 %rd1, [p_b]; ld.param.u64 %rd2, [p_bias]; ld.param.u64 %rd3, [p_d];\n" \
    "  ld.param.s32 %r0, [p_m]; ld.param.s32 %r1, [p_n]; ld.param.s32 %r2, [p_k];\n" \
    "  mov.u32 %r3, %tid.x; shr.u32 %r4, %r3, 5; and.b32 %r5, %r3, 31;\n" \
    "  mov.u32 %r6, %ctaid.y; shl.b32 %r6, %r6, 5; mov.u32 %r7, %ctaid.x; shl.b32 %r7, %r7, 6;\n" \
    "  shr.u32 %r8, %r4, 1; shl.b32 %r8, %r8, 4; and.b32 %r9, %r4, 1; shl.b32 %r9, %r9, 5;\n" \
    "  mov.u32 %r10, smem_silu; mov.u32 %r39, 0;\n" \
    "  mov.f32 %c0,0f00000000; mov.f32 %c1,0f00000000; mov.f32 %c2,0f00000000; mov.f32 %c3,0f00000000;\n" \
    "  mov.f32 %c4,0f00000000; mov.f32 %c5,0f00000000; mov.f32 %c6,0f00000000; mov.f32 %c7,0f00000000;\n" \
    "  mov.f32 %c8,0f00000000; mov.f32 %c9,0f00000000; mov.f32 %c10,0f00000000; mov.f32 %c11,0f00000000;\n" \
    "  mov.f32 %c12,0f00000000; mov.f32 %c13,0f00000000; mov.f32 %c14,0f00000000; mov.f32 %c15,0f00000000;\n" \
    "  shr.u32 %r30, %r3, 2; and.b32 %r31, %r3, 3;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r33, %r31, %r33;\n" \
    "  shl.b32 %r11, %r30, 2; add.u32 %r11, %r11, %r33; shl.b32 %r11, %r11, 4;\n" \
    "  add.s32 %r34, %r6, %r30; setp.lt.s32 %p0, %r34, %r0;\n" \
    "  shl.b32 %r36, %r31, 3;\n" \
    "  mul.wide.s32 %rd4, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd4, %rd4, %rd12; shl.b64 %rd4, %rd4, 1; add.s64 %rd4, %rd0, %rd4;\n" \
    "  and.b32 %r30, %r5, 15; add.u32 %r30, %r8, %r30; shr.u32 %r31, %r5, 4;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r20, %r30, 2; add.u32 %r20, %r20, %r34; shl.b32 %r20, %r20, 4;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r22, %r30, 2; add.u32 %r22, %r22, %r34; shl.b32 %r22, %r22, 4;\n" \
    /* B[64][32] NT starts at +2048 inside each 6144-byte stage. */ \
    "  shr.u32 %r30, %r3, 2; add.u32 %r32, %r30, 32;\n" \
    "  add.u32 %r13, %r11, 2048; add.u32 %r14, %r13, 2048;\n" \
    "  add.s32 %r34, %r7, %r30; setp.lt.s32 %p2, %r34, %r1;\n" \
    "  add.s32 %r35, %r7, %r32; setp.lt.s32 %p3, %r35, %r1;\n" \
    "  mul.wide.s32 %rd6, %r34, %r2; cvt.u64.s32 %rd12, %r36; add.s64 %rd6, %rd6, %rd12; shl.b64 %rd6, %rd6, 1; add.s64 %rd6, %rd1, %rd6;\n" \
    "  mul.wide.s32 %rd7, %r35, %r2; add.s64 %rd7, %rd7, %rd12; shl.b64 %rd7, %rd7, 1; add.s64 %rd7, %rd1, %rd7;\n" \
    "  mov.u64 %rd8, 64;\n" \
    "  shr.u32 %r30, %r5, 4; shl.b32 %r30, %r30, 3; and.b32 %r31, %r5, 7; add.u32 %r30, %r30, %r31; add.u32 %r30, %r9, %r30;\n" \
    "  shr.u32 %r31, %r5, 3; and.b32 %r31, %r31, 1;\n" \
    "  and.b32 %r33, %r30, 3; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r24, %r30, 2; add.u32 %r24, %r24, %r34; shl.b32 %r24, %r24, 4; add.u32 %r24, %r24, 2048;\n" \
    "  add.u32 %r25, %r24, 1024;\n" \
    "  add.u32 %r31, %r31, 2; xor.b32 %r34, %r31, %r33;\n" \
    "  shl.b32 %r26, %r30, 2; add.u32 %r26, %r26, %r34; shl.b32 %r26, %r26, 4; add.u32 %r26, %r26, 2048;\n" \
    "  add.u32 %r27, %r26, 1024;\n" \
    "  mov.s32 %r52, 0; mov.u32 %r53, 0; mov.u32 %r55, %r10;\n" \
    "  setp.lt.s32 %p6, %r36, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L32_pa0") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L32_pb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L32_pb1") \
    "  cp.async.commit_group;\n" \
    "L32_kloop:\n" \
    "  add.s32 %r56, %r52, 32;\n" \
    "  setp.lt.s32 %p13, %r56, %r2;\n" \
    "  @!%p13 bra L32_kwait0;\n" \
    "  add.s64 %rd4, %rd4, 64;\n" \
    "  add.s64 %rd6, %rd6, %rd8; add.s64 %rd7, %rd7, %rd8;\n" \
    "  sub.u32 %r54, 6144, %r53; add.u32 %r55, %r10, %r54;\n" \
    "  add.s32 %r57, %r56, %r36; setp.lt.s32 %p6, %r57, %r2;\n" \
    RT_CR9_CP_A("%r55", "%p0", "%r11", "%rd4", "L32_la0") \
    RT_CR9_CP_B_NT("%r55", "%p2", "%r13", "%rd6", "L32_lb0") \
    RT_CR9_CP_B_NT("%r55", "%p3", "%r14", "%rd7", "L32_lb1") \
    "  cp.async.commit_group;\n" \
    "  cp.async.wait_group 1;\n" \
    "  bra L32_ksync;\n" \
    "L32_kwait0:\n" \
    "  cp.async.wait_group 0;\n" \
    "L32_ksync:\n" \
    "  bar.sync 0;\n" \
    "  add.u32 %r58, %r10, %r53;\n" \
    "  add.u32 %r59, %r58, %r20; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r24; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r25; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA4(DT) \
    "  add.u32 %r59, %r58, %r22; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%a0,%a1,%a2,%a3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r26; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b0,%b1,%b2,%b3}, [%r59];\n" \
    "  add.u32 %r59, %r58, %r27; ldmatrix.sync.aligned.m8n8.x4.shared.b16 {%b4,%b5,%b6,%b7}, [%r59];\n" \
    RT_CR9_MMA4(DT) \
    "  bar.sync 0;\n" \
    "  sub.u32 %r53, 6144, %r53;\n" \
    "  add.s32 %r52, %r52, 32;\n" \
    "  setp.lt.s32 %p14, %r52, %r2;\n" \
    "  @%p14 bra L32_kloop;\n" \
    RT_CR9_EPILOGUE32(BIAS_MAC, PACK_MAC) \
    "  ret;\n}\n"

#define RT_CR9_SILU_GEMM_PTX \
    ".version 7.1\n.target sm_80\n.address_size 64\n" \
    RT_CR9_KERNEL32_NN("alien_cr9_gemm32_silu_bias_bf16_nn", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL32_NT("alien_cr9_gemm32_silu_bias_bf16_nt", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL32_NN("alien_cr9_gemm32_silu_bias_f16_nn",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16) \
    RT_CR9_KERNEL32_NT("alien_cr9_gemm32_silu_bias_f16_nt",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16) \
    RT_CR9_KERNEL_NN("alien_cr9_gemm_silu_bias_bf16_nn", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL_NT("alien_cr9_gemm_silu_bias_bf16_nt", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL_NN("alien_cr9_gemm_silu_bias_f16_nn",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16) \
    RT_CR9_KERNEL_NT("alien_cr9_gemm_silu_bias_f16_nt",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16) \
    RT_CR9_KERNEL128_NN("alien_cr9_gemm128_silu_bias_bf16_nn", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL128_NT("alien_cr9_gemm128_silu_bias_bf16_nt", "bf16", RT_CR9_BIAS_BF16, RT_CR9_PACK_BF16) \
    RT_CR9_KERNEL128_NN("alien_cr9_gemm128_silu_bias_f16_nn",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16) \
    RT_CR9_KERNEL128_NT("alien_cr9_gemm128_silu_bias_f16_nt",  "f16",  RT_CR9_BIAS_F16,  RT_CR9_PACK_F16)

static bool rt_lt_silu_gemm_eligible(RtLtKey key, int *tile_out, unsigned int *gx_out, unsigned int *gy_out) {
    if (key.ep != RT_LT_SILU_BIAS || (key.dtype != DT_BF16 && key.dtype != DT_F16) ||
        key.ta != 0 || (key.tb != 0 && key.tb != 1) || (key.k % 16) != 0 || (key.n % 8) != 0)
        return false;
    int64_t g128x = ((int64_t)key.n + 127) / 128;
    int64_t g128y = ((int64_t)key.m + 127) / 128;
    bool use128 = key.m >= 256 && key.n >= 256 && g128x * g128y >= 64;
    bool use32 = !use128 && key.m <= 512 && (((int64_t)key.m + 63) / 64) * (((int64_t)key.n + 63) / 64) <= 128;
    int64_t gx = use128 ? g128x : ((int64_t)key.n + 63) / 64;
    int64_t gy = use128 ? g128y : (use32 ? ((int64_t)key.m + 31) / 32 : ((int64_t)key.m + 63) / 64);
    if (gx <= 0 || gy <= 0 || (uint64_t)gx > 2147483647ULL || (uint64_t)gy > 65535ULL)
        return false;
    if (tile_out) *tile_out = use128 ? 128 : (use32 ? 32 : 64);
    if (gx_out) *gx_out = (unsigned int)gx;
    if (gy_out) *gy_out = (unsigned int)gy;
    /* ALIEN_ML_FUSED_SILU_GEMM: 0 = disable (checked in ensure), 1 or unset = default heuristic,
     * 2 = force fused kernel for every eligible shape within CUDA grid limits. */
    const char *env = getenv("ALIEN_ML_FUSED_SILU_GEMM");
    if (env && strcmp(env, "2") == 0) return true;
    /* Fused 1-pass wins on small launch-bound MLPs (M<=512, K<=512, M*N<=512K) and large shallow-K
     * output tensors (M*N > 8M elems and K<=256, where a 2nd SiLU pass spills past L2 to HBM);
     * wide-N M<=512, medium L2-resident, and deep-K compute-bound shapes keep cuBLASLt + SiLU. */
    int64_t out = (int64_t)key.m * (int64_t)key.n;
    return (key.m <= 512 && key.k <= 512 && out <= INT64_C(524288)) ||
           (out > INT64_C(8388608) && key.k <= 256);
}

/* Lazy-load the fused sm_80 GEMM+bias+SiLU PTX module outside CUDA Graph capture. */
static bool rt_lt_silu_gemm_ensure(RtState *st) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt) return false;
    if (lt->silu_gemm_state != 0) return lt->silu_gemm_state == 1;
    const char *env = getenv("ALIEN_ML_FUSED_SILU_GEMM");
    if (env && strcmp(env, "0") == 0) {
        lt->silu_gemm_state = -1;
        return false;
    }
    if (st->cu.is_capturing || !st->cu.cuModuleLoadDataEx || !st->cu.cuModuleGetFunction) return false;
    if (st->cu.cuDeviceGetAttribute) {
        int major = 0;
        if (st->cu.cuDeviceGetAttribute(&major, 75 /* CU_DEVICE_ATTRIBUTE_COMPUTE_CAPABILITY_MAJOR */, st->cu.dev) == CUDA_SUCCESS &&
            major < 8) {
            lt->silu_gemm_state = -1;
            return false;
        }
    }
    CUmodule mod = NULL;
    if (st->cu.cuModuleLoadDataEx(&mod, RT_CR9_SILU_GEMM_PTX, 0, NULL, NULL) != CUDA_SUCCESS || !mod) {
        lt->silu_gemm_state = -1;
        return false;
    }
    if (st->cu.cuModuleGetFunction(&lt->fn_silu32_bf16_nn, mod, "alien_cr9_gemm32_silu_bias_bf16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu32_bf16_nt, mod, "alien_cr9_gemm32_silu_bias_bf16_nt") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu32_f16_nn, mod, "alien_cr9_gemm32_silu_bias_f16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu32_f16_nt, mod, "alien_cr9_gemm32_silu_bias_f16_nt") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu_bf16_nn, mod, "alien_cr9_gemm_silu_bias_bf16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu_bf16_nt, mod, "alien_cr9_gemm_silu_bias_bf16_nt") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu_f16_nn, mod, "alien_cr9_gemm_silu_bias_f16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu_f16_nt, mod, "alien_cr9_gemm_silu_bias_f16_nt") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu128_bf16_nn, mod, "alien_cr9_gemm128_silu_bias_bf16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu128_bf16_nt, mod, "alien_cr9_gemm128_silu_bias_bf16_nt") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu128_f16_nn, mod, "alien_cr9_gemm128_silu_bias_f16_nn") != CUDA_SUCCESS ||
        st->cu.cuModuleGetFunction(&lt->fn_silu128_f16_nt, mod, "alien_cr9_gemm128_silu_bias_f16_nt") != CUDA_SUCCESS) {
        if (st->cu.cuModuleUnload) st->cu.cuModuleUnload(mod);
        lt->silu_gemm_state = -1;
        return false;
    }
    lt->silu_gemm_mod = mod;
    lt->silu_gemm_state = 1;
    return true;
}

static int rt_lt_silu_gemm_launch(RtState *st, RtLtKey key, int tile, unsigned int gx, unsigned int gy,
                                  const RtSlot *a, const RtSlot *b, const RtSlot *bias, RtSlot *d,
                                  char *errcode, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    CUfunction fn = (tile == 128)
        ? ((key.dtype == DT_BF16) ? (key.tb ? lt->fn_silu128_bf16_nt : lt->fn_silu128_bf16_nn)
                                  : (key.tb ? lt->fn_silu128_f16_nt  : lt->fn_silu128_f16_nn))
        : ((tile == 32)
            ? ((key.dtype == DT_BF16) ? (key.tb ? lt->fn_silu32_bf16_nt : lt->fn_silu32_bf16_nn)
                                      : (key.tb ? lt->fn_silu32_f16_nt  : lt->fn_silu32_f16_nn))
            : ((key.dtype == DT_BF16) ? (key.tb ? lt->fn_silu_bf16_nt   : lt->fn_silu_bf16_nn)
                                      : (key.tb ? lt->fn_silu_f16_nt    : lt->fn_silu_f16_nn)));
    CUdeviceptr pa = a->dev_ptr, pb = b->dev_ptr, pbias = bias->dev_ptr, pd = d->dev_ptr;
    int32_t m = key.m, n = key.n, k = key.k;
    void *params[] = {&pa, &pb, &pbias, &pd, &m, &n, &k};
    unsigned int bx = (tile == 128) ? 256u : 128u;
    CUresult r = st->cu.cuLaunchKernel(fn, gx, gy, 1, bx, 1, 1, 0, st->cu.stream, params, NULL);
    if (r != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "fused silu_bias mma kernel launch failed: CUDA status=%d", r);
        rt_cgraph_mark_failed(st);
        return -1;
    }
    st->cuda_launches++;
    return 1;
}

/* CR11-W1 begin: zero-stall routes (symbolic GEMM kernels and bucketed cuBLASLt algorithm reuse). */

/* True when two completed keys belong to one family (every field but m and lda). */
static bool rt_lt_family_match(RtLtKey o, RtLtKey key) {
    return o.n == key.n && o.k == key.k && o.ta == key.ta && o.tb == key.tb && o.ldb == key.ldb &&
           o.ldc == key.ldc && o.dtype == key.dtype && o.ep == key.ep && o.tf32 == key.tf32 && o.acc == key.acc;
}

/* Ceil(log2(m)): the M bucket of the no-stall algorithm cache. */
static int rt_lt_m_bucket(int m) {
    int b = 0;
    while (b < 31 && (INT64_C(1) << b) < (int64_t)m) ++b;
    return b;
}

/* Symbolic-kernel epilogue flags of key; false for GELU, the aux / bgrad epilogues and _tf32. */
static bool rt_lt_sym_flags(RtLtKey key, uint32_t *flags) {
    if (key.tf32) return false;
    switch (key.ep) {
        case RT_LT_NONE: *flags = 0; return true;
        case RT_LT_BIAS: *flags = RT_SYM_EP_BIAS; return true;
        case RT_LT_RELU: *flags = RT_SYM_EP_RELU; return true;
        case RT_LT_RELU_BIAS: *flags = RT_SYM_EP_BIAS | RT_SYM_EP_RELU; return true;
        case RT_LT_SILU: *flags = RT_SYM_EP_SILU; return true;
        case RT_LT_SILU_BIAS: *flags = RT_SYM_EP_BIAS | RT_SYM_EP_SILU; return true;
        default: return false;
    }
}

/* The prepared epilogue entry with key's N, K, transposes, dtype, epilogue and B / D layouts whose M bucket
 * is nearest to key's (same bucket first, then larger buckets before smaller ones), or NULL. */
static RtLtEntry *rt_lt_bucket_sibling(struct RtCublasLt *lt, RtLtKey key) {
    RtLtEntry *best = NULL;
    int best_score = INT_MAX, bm = rt_lt_m_bucket(key.m);
    for (int i = 0; i < RT_LT_CACHE_SIZE; ++i) {
        RtLtEntry *e = &lt->entries[i];
        RtLtKey o = e->key;
        if (!e->used || !e->op || e->transpose_input || !rt_lt_family_match(o, key)) continue;
        int dlt = rt_lt_m_bucket(o.m) - bm, score = dlt < 0 ? 1 - 2 * dlt : 2 * dlt;
        if (score < best_score) {
            best = e;
            best_score = score;
        }
    }
    return best;
}

/* ALIEN_ML_LT_NO_STALL_CACHE: builds the cache entry of a cold key from a bucket sibling's algorithm,
 * validated by cublasLtMatmulAlgoCheck: host-only descriptor work, no heuristic, no tuning, no new
 * kernel. True when the entry now exists (the cuBLASLt path then hits it). */
static bool rt_lt_bucket_build(RtState *st, RtLtKey key, RtSlot *bias) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || !lt->handle || !lt->algo_check || st->cu.is_capturing || st->deterministic || !rt_lt_ep_forward(key.ep)) return false;
    key = rt_lt_packed_defaults(key);
    RtLtEntry *sib = rt_lt_bucket_sibling(lt, key);
    if (!sib) return false;
    sib->used = ++lt->clock; /* keep the sibling out of the eviction choice below */
    RtLtAlgo algo = sib->algo, no_ws = sib->no_workspace_algo;
    bool has_no_ws = sib->has_no_workspace_algo;
    RtLtEntry fresh = {.key = key};
    RtLtHeuristic res;
    memset(&res, 0, sizeof(res));
    cublasStatus_t status = rt_lt_entry_descs(lt, &fresh, key, bias, NULL, 0);
    if (status == CUBLAS_STATUS_SUCCESS)
        status = lt->algo_check(lt->handle, fresh.op, fresh.first, fresh.second, fresh.out, fresh.out, &algo, &res);
    if (status != CUBLAS_STATUS_SUCCESS || res.state != CUBLAS_STATUS_SUCCESS ||
        res.workspace_size > RT_LT_WORKSPACE_BYTES) {
        rt_lt_entry_destroy(lt, &fresh);
        return false;
    }
    fresh.algo = algo;
    fresh.workspace_size = res.workspace_size;
    if (has_no_ws) {
        RtLtHeuristic r0;
        memset(&r0, 0, sizeof(r0));
        if (lt->algo_check(lt->handle, fresh.op, fresh.first, fresh.second, fresh.out, fresh.out, &no_ws, &r0) ==
                CUBLAS_STATUS_SUCCESS && r0.state == CUBLAS_STATUS_SUCCESS && r0.workspace_size == 0) {
            fresh.no_workspace_algo = no_ws;
            fresh.has_no_workspace_algo = true;
        }
    }
    fresh.tune_done = true;
    RtLtEntry *oldest = NULL;
    (void)rt_lt_cache_lookup(lt, key, &oldest);
    rt_lt_entry_destroy(lt, oldest);
    *oldest = fresh;
    oldest->used = ++lt->clock;
    return true;
}

/* CR15-W3 begin: default-on cold dynamic-M bucket representatives (see RtLtFamily). */

/* Case-insensitive ASCII equality against a lowercase literal (strict C11, no strcasecmp). */
static bool rt_lt_eq_ci(const char *s, const char *lit) {
    while (*s && *lit) {
        unsigned char c = (unsigned char)*s++;
        if (c >= 'A' && c <= 'Z') c = (unsigned char)(c - 'A' + 'a');
        if (c != (unsigned char)*lit++) return false;
    }
    return *s == '\0' && *lit == '\0';
}

/* ALIEN_ML_LT_COLD_BUCKETS: unset / 1 serves unseen eager forward shapes from their family's bucket
 * representatives; 0 / false / off (case-insensitive) restores per-shape synchronous heuristic queries. */
static bool rt_lt_cold_buckets_enabled(void) {
    const char *e = getenv("ALIEN_ML_LT_COLD_BUCKETS");
    return !(e && (rt_lt_eq_ci(e, "0") || rt_lt_eq_ci(e, "false") || rt_lt_eq_ci(e, "off")));
}

/* The family slot of key, created (evicting the least recently used slot) when absent. */
static RtLtFamily *rt_lt_family_get(struct RtCublasLt *lt, RtLtKey key) {
    RtLtFamily *victim = &lt->fam[0];
    for (int i = 0; i < RT_LT_FAM_CACHE; ++i) {
        RtLtFamily *f = &lt->fam[i];
        if (f->used && rt_lt_family_match(f->key, key)) {
            f->used = ++lt->fam_clock;
            return f;
        }
        if (f->used < victim->used) victim = f;
    }
    memset(victim, 0, sizeof(*victim));
    victim->key = key;
    victim->used = ++lt->fam_clock;
    return victim;
}

/* Queries heuristic #0 of every not yet queried representative M = 2^b with temporary host-only descriptors.
 * Returns the bucket bits that gained an algorithm. */
static uint32_t rt_lt_family_fill(struct RtCublasLt *lt, RtLtFamily *f, RtLtKey key, RtSlot *bias) {
    uint32_t got = 0;
    int req = rt_lt_key_16bit(key) && rt_gemm_fp32_reduction() ? 4 : 1;
    for (int b = 0; b < RT_LT_FAM_BUCKETS; ++b) {
        uint32_t bit = UINT32_C(1) << b;
        if (f->tried & bit) continue;
        f->tried |= bit;
        RtLtKey rk = key;
        rk.m = 1 << b;
        rk.lda = key.ta ? rk.m : key.k;
        RtLtEntry tmp = {.key = rk};
        RtLtHeuristic h[4];
        int count = 0;
        memset(h, 0, sizeof(h));
        if (rt_lt_entry_descs(lt, &tmp, rk, bias, NULL, 0) == CUBLAS_STATUS_SUCCESS &&
            rt_lt_heuristics(lt, &tmp, h, req, &count) == CUBLAS_STATUS_SUCCESS) {
            for (int i = 0; i < count && i < 4; ++i) {
                if (h[i].state == CUBLAS_STATUS_SUCCESS && h[i].workspace_size <= RT_LT_WORKSPACE_BYTES) {
                    f->algo[b] = h[i].algo;
                    f->have |= bit;
                    f->warmed &= ~bit;
                    got |= bit;
                    break;
                }
            }
        }
        rt_lt_entry_destroy(lt, &tmp);
    }
    return got;
}

/* True when algo is valid for e's descriptors within the workspace cap; *ws receives its workspace size. */
static bool rt_lt_algo_fits(struct RtCublasLt *lt, const RtLtEntry *e, const RtLtAlgo *algo, size_t *ws) {
    RtLtHeuristic res;
    memset(&res, 0, sizeof(res));
    if (lt->algo_check(lt->handle, e->op, e->first, e->second, e->out, e->out, algo, &res) != CUBLAS_STATUS_SUCCESS ||
        res.state != CUBLAS_STATUS_SUCCESS || res.workspace_size > RT_LT_WORKSPACE_BYTES)
        return false;
    *ws = res.workspace_size;
    return true;
}

/* Builds cache slot e for key from the nearest representative cublasLtMatmulAlgoCheck accepts (same bucket,
 * then larger before smaller), plus a workspace-free representative for capture. Host-only; false on no match. */
static bool rt_lt_family_derive(struct RtCublasLt *lt, const RtLtFamily *f, RtLtEntry *e, RtLtKey key, RtSlot *bias) {
    int bm = rt_lt_m_bucket(key.m);
    if (bm >= RT_LT_FAM_BUCKETS) bm = RT_LT_FAM_BUCKETS - 1;
    RtLtEntry fresh = {.key = key};
    bool found = false;
    if (rt_lt_entry_descs(lt, &fresh, key, bias, NULL, 0) == CUBLAS_STATUS_SUCCESS) {
        for (int d = 0; d < RT_LT_FAM_BUCKETS && !found; ++d) {
            for (int s = 0; s < 2 && !found; ++s) {
                int b = s ? bm - d : bm + d;
                if ((s && d == 0) || b < 0 || b >= RT_LT_FAM_BUCKETS || !(f->have & (UINT32_C(1) << b))) continue;
                found = rt_lt_algo_fits(lt, &fresh, &f->algo[b], &fresh.workspace_size);
                if (found) fresh.algo = f->algo[b];
            }
        }
    }
    for (int b = 0; found && fresh.workspace_size && b < RT_LT_FAM_BUCKETS && !fresh.has_no_workspace_algo; ++b) {
        size_t ws = 1;
        if ((f->have & (UINT32_C(1) << b)) && rt_lt_algo_fits(lt, &fresh, &f->algo[b], &ws) && ws == 0) {
            fresh.no_workspace_algo = f->algo[b];
            fresh.has_no_workspace_algo = true;
        }
    }
    if (!found) {
        rt_lt_entry_destroy(lt, &fresh);
        return false;
    }
    fresh.hot_calls = 1;
    rt_lt_entry_destroy(lt, e);
    *e = fresh;
    return true;
}

/* First-launches each distinct representative gained by a fill on the current operands, so lazy kernel
 * loading happens on this already synchronous call, not on a later unseen M. When M * N * K exceeds
 * RT_LT_FAM_WARM_MAX_FMA, temporary descriptors sized to M_warm = min(M, max(1, MAX_FMA / (N * K))) rows
 * of the same buffers keep warming within both the buffer bounds and the FMA budget. D is overwritten by
 * the real GEMM afterwards (beta = 0, forward epilogue, no C input). Not counted as cuBLAS calls. */
static void rt_lt_family_warm(RtState *st, const RtLtStreamBufs *bufs, RtLtFamily *f, uint32_t pending,
                              const RtLtEntry *e, const RtSlot *a, const RtSlot *b, RtSlot *d, RtSlot *bias) {
    struct RtCublasLt *lt = st->cublaslt;
    uint64_t nk = (uint64_t)e->key.n * (uint64_t)e->key.k;
    uint64_t m_cap = nk ? RT_LT_FAM_WARM_MAX_FMA / nk : 1u;
    if (m_cap < 1u) m_cap = 1u;
    int m_warm = (uint64_t)e->key.m > m_cap ? (int)m_cap : e->key.m;
    RtLtEntry tmp = {0};
    const RtLtEntry *warm_e = e;
    if (m_warm < e->key.m) {
        RtLtKey wk = e->key;
        wk.m = m_warm;
        tmp.key = wk;
        if (rt_lt_entry_descs(lt, &tmp, wk, bias, NULL, 0) != CUBLAS_STATUS_SUCCESS) {
            rt_lt_entry_destroy(lt, &tmp);
            return;
        }
        warm_e = &tmp;
    } else if (rt_lt_bind_aux(lt, e->op, bias, NULL) != CUBLAS_STATUS_SUCCESS) {
        return;
    }
    void *out = (void *)(uintptr_t)d->dev_ptr;
    const void *first = (const void *)(uintptr_t)b->dev_ptr;
    for (int i = 0; i < RT_LT_FAM_BUCKETS; ++i) {
        uint32_t bit = UINT32_C(1) << i;
        if (!(pending & bit)) continue;
        bool dup = memcmp(&f->algo[i], &e->algo, sizeof(e->algo)) == 0;
        for (int j = 0; j < RT_LT_FAM_BUCKETS && !dup; ++j)
            dup = (f->warmed & (UINT32_C(1) << j)) && memcmp(&f->algo[j], &f->algo[i], sizeof(f->algo[i])) == 0;
        if (dup) {
            f->warmed |= bit;
            continue;
        }
        size_t ws = 0;
        if (!rt_lt_algo_fits(lt, warm_e, &f->algo[i], &ws)) {
            f->warmed |= bit;
            continue;
        }
        if (rt_lt_matmul_ex(st, bufs, warm_e, first, a, out, out, 0.0f, &f->algo[i], ws) != CUBLAS_STATUS_SUCCESS) {
            /* Drop the failing bucket permanently (keep its tried bit set to prevent infinite retry stalls),
             * and allow strictly later unattempted buckets to be retried on a subsequent shape. */
            uint32_t rem = pending & (~UINT32_C(0) << i);
            uint32_t rem_after = (i + 1 < RT_LT_FAM_BUCKETS) ? (pending & (~UINT32_C(0) << (i + 1))) : 0u;
            f->have &= ~rem;
            f->warmed &= ~rem;
            f->tried &= ~rem_after;
            break;
        }
        f->warmed |= bit;
    }
    if (warm_e == &tmp) rt_lt_entry_destroy(lt, &tmp);
}

/* Cold path of an unseen eager forward shape in the default mode (no symbolic route, no no-stall cache, no
 * immediate tuning, outside capture): the first shape of a family fills its representatives (one counted
 * synchronous stall) and first-launches them; every later unseen M derives its entry host-only (a bucket hit).
 * The derived entry stays heuristic-grade, so RT_LT_HOT_WINDOW still autotunes it once it turns hot.
 * Returns the new cache entry, or NULL to take the heuristic path. */
static RtLtEntry *rt_lt_cold_bucket_entry(RtState *st, const RtLtStreamBufs *bufs, RtLtKey key, RtSlot *a, RtSlot *b,
                                         RtSlot *d, RtSlot *bias) {
    struct RtCublasLt *lt = st->cublaslt;
    if (!lt || !lt->handle || !lt->algo_check || !bufs || st->cu.is_capturing || st->deterministic || key.acc ||
        !rt_lt_ep_forward(key.ep) || rt_sym_gemm_no_stall_cache(st) || !rt_lt_cold_buckets_enabled())
        return NULL;
    uint64_t t0 = rt_sym_now_ns();
    key = rt_lt_packed_defaults(key);
    RtLtFamily *f = rt_lt_family_get(lt, key);
    uint32_t all = (UINT32_C(1) << RT_LT_FAM_BUCKETS) - 1u;
    bool filled = (f->tried & all) != all;
    if (filled) (void)rt_lt_family_fill(lt, f, key, bias);
    RtLtEntry *slot = NULL;
    if (rt_lt_cache_lookup(lt, key, &slot) || !slot || !f->have || !rt_lt_family_derive(lt, f, slot, key, bias))
        return NULL;
    slot->used = ++lt->clock;
    uint32_t pending = f->have & ~f->warmed;
    if (pending) rt_lt_family_warm(st, bufs, f, pending, slot, a, b, d, bias);
    lt->sym.lt_cache_misses++;
    if (filled || pending)
        rt_sym_gemm_note_stall(&lt->sym, t0);
    else
        lt->sym.lt_bucket_hits++;
    return slot;
}
/* CR15-W3 end */

/* Zero-stall route of rt_cublaslt_exec (key validated and completed). ALIEN_ML_SYM_GEMM=1 runs every
 * eligible shape on the symbolic kernels; auto, and ALIEN_ML_LT_NO_STALL_CACHE alone, keep warm cuBLASLt
 * shapes (a cache hit, loaded fused SiLU kernels, or a bucket sibling build) on cuBLASLt and send cold ones
 * to the symbolic kernels (auto) or a heuristic-only preparation (no-stall cache alone). An explicit
 * LT_GEMM_PREPARE still prepares cuBLASLt in those modes. Returns 1 when the symbolic kernel ran (with
 * prepare: is resident), -1 on a launch error, 0 when the cuBLASLt path must run. */
static int rt_lt_sym_route(RtState *st, RtLtKey key, bool prepare, RtSlot *a, RtSlot *b, RtSlot *d, RtSlot *bias,
                           bool *launched, char *errcode, char *errbuf, size_t errsz) {
    RtSymMode mode = rt_sym_gemm_mode();
    uint32_t flags = 0;
    bool sym_ok = !key.acc && mode != RT_SYM_MODE_OFF && rt_lt_sym_flags(key, &flags);
    bool bucket = rt_sym_gemm_no_stall_cache(st) && rt_lt_ep_forward(key.ep);
    if (!sym_ok && !bucket) return 0;
    if (!st->cublaslt) {
        char eb[256];
        if (st->cu.is_capturing) return 0;
        (void)rt_cublaslt_init(st, eb, sizeof(eb));
        if (!st->cublaslt) return 0;
    }
    struct RtCublasLt *lt = st->cublaslt;
    if (!(sym_ok && mode == RT_SYM_MODE_ON)) {
        RtLtEntry *oldest = NULL;
        /* The fused SiLU mma kernels count as warm once loaded; while untested only the no-stall cache alone
         * (no symbolic mode) lets them load as before, auto never loads a module on a dispatch. */
        bool silu = rt_lt_silu_gemm_eligible(key, NULL, NULL, NULL);
        RtLtEntry *no_stall_hit = rt_lt_cache_lookup(lt, key, &oldest);
        if (prepare || (no_stall_hit && (!st->deterministic || no_stall_hit->has_det_algo)) ||
            (!st->deterministic && silu && (lt->silu_gemm_state == 1 || (!sym_ok && lt->silu_gemm_state == 0))))
            return 0;
        if (bucket && rt_lt_bucket_build(st, key, bias)) {
            lt->sym.lt_cache_misses++;
            lt->sym.lt_bucket_hits++;
            return 0;
        }
        if (!sym_ok) return 0;
    }
    RtSymLaunch l;
    if (!rt_sym_gemm_ensure(st, &lt->sym) ||
        !rt_sym_gemm_plan(&lt->sym, key.dtype, key.m, key.n, key.k, key.ta != 0, key.tb != 0, key.lda, key.ldb,
                          key.ldc, flags, &l))
        return 0;
    if (prepare) return 1;
    if (mode == RT_SYM_MODE_AUTO) lt->sym.lt_cache_misses++;
    if (launched) *launched = true;
    return rt_sym_gemm_launch(st, &lt->sym, &l, a->dev_ptr, b->dev_ptr, bias ? bias->dev_ptr : 0, d->dev_ptr,
                              key.m, key.n, key.k, errcode, errbuf, errsz);
}

/* LT_SYM_STATS <h> [reset]: writes the RT_SYM_STATS_N i64 telemetry values (rt_sym_gemm_stats) into the
 * existing i64 tensor h (CPU or CUDA, outside capture), optionally zeroing the counters afterwards.
 * LT_SYM_PREPARE: loads the symbolic GEMM module now (CUDA only). */
static int rt_lt_sym_verb(RtState *st, const char *verb, char **toks, int ntoks,
                          char *errcode, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    if (strcmp(verb, "LT_SYM_PREPARE") == 0) {
        if (ntoks != 3 || !st->is_cuda || !lt || !rt_sym_gemm_ensure(st, &lt->sym)) {
            strcpy(errcode, ntoks != 3 ? "ERR_PARSE" : "ERR_UNSUPPORTED");
            snprintf(errbuf, errsz, "LT_SYM_PREPARE: symbolic GEMM kernels unavailable (needs CUDA sm_80+, outside capture)");
            return -1;
        }
        return 1;
    }
    uint64_t h = 0;
    int reset = 0;
    if ((ntoks != 4 && ntoks != 5) || !rt_parse_u64(toks[3], &h) ||
        (ntoks == 5 && (!rt_parse_int(toks[4], &reset) || (reset & ~1)))) {
        strcpy(errcode, "ERR_PARSE");
        snprintf(errbuf, errsz, "LT_SYM_STATS expects <i64 handle> [0|1]");
        return -1;
    }
    RtSlot *s = rt_lookup_handle(st, h);
    int64_t v[RT_SYM_STATS_N];
    rt_sym_gemm_stats(lt ? &lt->sym : NULL, v);
    bool ok = s && s->dtype == DT_I64 && s->numel >= RT_SYM_STATS_N;
    if (ok && s->is_cuda)
        ok = !st->cu.is_capturing && st->cu.cuMemcpyHtoD_v2 && st->cu.cuMemcpyHtoD_v2(s->dev_ptr, v, sizeof(v)) == CUDA_SUCCESS;
    else if (ok)
        ok = s->host_ptr != NULL && memcpy(s->host_ptr, v, sizeof(v)) != NULL;
    if (!ok) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "LT_SYM_STATS needs a live i64 tensor of at least %d elements (not during capture)",
                 RT_SYM_STATS_N);
        return -1;
    }
    if (reset && lt) rt_sym_gemm_stats_reset(&lt->sym);
    return 1;
}
/* CR11-W1 end */

/* Validates one rt_cublaslt_exec[_ex] request and completes key (dtype, packed leading dimensions); *aux_ld_out
 * receives the aux leading dimension of the aux epilogues (0 otherwise). False with errcode set. */
static bool rt_lt_exec_validate(RtState *st, RtLtKey *kp, RtSlot *a, RtSlot *b, RtSlot *c_in, RtSlot *d,
                                RtSlot *bias, RtSlot *aux, bool bias_given, bool aux_given, int64_t *aux_ld_out,
                                char *errcode, char *errbuf, size_t errsz) {
    RtLtKey key = *kp;
    if (!st->is_cuda || !st->cu.loaded || st->cu.is_mock) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "cuBLASLt requires a physical CUDA backend");
        return false;
    }
    if (key.m <= 0 || key.n <= 0 || key.k <= 0 || (key.ta & ~1) || (key.tb & ~1) ||
        !a || (a->dtype != DT_F32 && a->dtype != DT_F16 && a->dtype != DT_BF16)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "cuBLASLt requires positive dimensions, 0/1 transpose flags and f32/f16/bf16 slots");
        return false;
    }
    key.dtype = a->dtype;
    if (key.dtype == DT_F32) {
        if (st->tf32) key.tf32 = 1;
    } else {
        key.tf32 = 0;
    }
    key.lda = key.ta ? key.m : key.k;
    key.ldb = key.tb ? key.k : key.n;
    key.ldc = key.n;
    bool relu_aux = key.ep == RT_LT_RELU_AUX_BIAS || key.ep == RT_LT_DRELU_BGRAD;
    bool gelu_aux = key.ep == RT_LT_GELU_AUX_BIAS || key.ep == RT_LT_DGELU_BGRAD;
    bool bias_out = key.ep == RT_LT_BGRADB || key.ep == RT_LT_DRELU_BGRAD || key.ep == RT_LT_DGELU_BGRAD;
    bool aux_out = key.ep == RT_LT_RELU_AUX_BIAS || key.ep == RT_LT_GELU_AUX_BIAS;
    int64_t aux_ld = relu_aux ? (((int64_t)key.n + 127) & ~INT64_C(127)) :
                     gelu_aux ? (((int64_t)key.n + 7) & ~INT64_C(7)) : 0;
    int64_t aux_len = key.m * (relu_aux ? aux_ld / 8 : aux_ld);
    if (!rt_lt_slot_fits(a, key.dtype, (int64_t)key.m * key.k) ||
        !rt_lt_slot_fits(b, key.dtype, (int64_t)key.k * key.n) ||
        !rt_lt_slot_fits(d, key.dtype, (int64_t)key.m * key.n) ||
        (c_in && (!rt_lt_ep_forward(key.ep) || !rt_lt_slot_fits(c_in, key.dtype, (int64_t)key.m * key.n))) ||
        (rt_lt_ep_takes_bias(key.ep) ? !rt_lt_slot_fits(bias, key.dtype, key.n) : bias_given) ||
        (aux_ld ? !rt_lt_slot_fits(aux, relu_aux ? DT_U8 : key.dtype, aux_len) : aux_given) ||
        d == a || d == b || d == bias || d == aux || d->is_kv_pool ||
        (bias_out && (bias == a || bias == b || bias == aux || bias->is_kv_pool)) ||
        (aux_out && (aux == a || aux == b || aux == bias || aux->is_kv_pool))) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "cuBLASLt slot dtype, size, alignment, or output alias mismatch");
        return false;
    }
    *kp = key;
    *aux_ld_out = aux_ld;
    return true;
}

/* Dispatches a prepared cuBLASLt entry (beta=0 when c_in == NULL, beta=1 when c_in != NULL). */
static int rt_lt_exec_launch(RtState *st, const RtLtStreamBufs *bufs, const RtLtEntry *hit, RtLtKey key,
                             RtSlot *a, RtSlot *b, RtSlot *c_in, RtSlot *d, RtSlot *bias, RtSlot *aux,
                             const RtLtScratch *transpose, bool *launched,
                             char *errcode, char *errbuf, size_t errsz) {
    struct RtCublasLt *lt = st->cublaslt;
    const RtLtAlgo *run_algo = (st->deterministic && hit->has_det_algo) ? &hit->det_algo : &hit->algo;
    size_t run_ws = (st->deterministic && hit->has_det_algo) ? hit->det_workspace_size : hit->workspace_size;
    if (!c_in && !st->deterministic && hit->prefer_classic && key.ep == RT_LT_NONE && !key.tf32 &&
        st->cublas.loaded && !st->cu.is_mock &&
        (!st->cu.is_capturing || rt_cublaslt_classic_graph_workspace(st))) {
        CUdeviceptr gws = 0, orig = 0;
        if (!rt_cublas_capture_ws_begin(st, &gws, &orig, "LT_GEMM", errbuf, errsz)) {
            strcpy(errcode, "ERR_CAPTURE");
            return -1;
        }
        if (launched) *launched = true;
        cublasStatus_t cs = rt_cublas_classic_gemm(st, a, b, d, key.m, key.n, key.k,
                                                   key.ta != 0, key.tb != 0, key.lda, key.ldb, key.ldc);
        bool ws_ok = rt_cublas_capture_ws_end(st, gws, orig, "LT_GEMM", errbuf, errsz);
        if (cs != CUBLAS_STATUS_SUCCESS || !ws_ok) {
            rt_cgraph_mark_failed(st);
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_CUDA");
            if (cs != CUBLAS_STATUS_SUCCESS) snprintf(errbuf, errsz, "classic cuBLAS GEMM failed: status=%d", cs);
            return -1;
        }
        st->cublas_calls++;
        return 1;
    }
    if (st->cu.is_capturing && run_ws && !hit->has_no_workspace_algo &&
        !rt_lt_claim_graph_workspace(st)) {
        rt_cgraph_mark_failed(st);
        strcpy(errcode, "ERR_CAPTURE");
        snprintf(errbuf, errsz, "cuBLASLt graph workspace is cold; prepare it before capture");
        return -1;
    }
    const void *first = (const void *)(uintptr_t)b->dev_ptr;
    if (launched) *launched = true;
    if (hit->transpose_input) {
        const float alpha = 1.0f, beta0 = 0.0f;
        void *transposed = (void *)(uintptr_t)transpose->ptr;
        cublasStatus_t status = lt->transform(lt->handle, lt->transpose, &alpha, first, hit->transpose_input,
                                              &beta0, NULL, NULL, transposed, hit->first, st->cu.stream);
        if (status != CUBLAS_STATUS_SUCCESS) {
            rt_cgraph_mark_failed(st);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cublasLtMatrixTransform failed: status=%d", status);
            return -1;
        }
        st->cuda_launches++;
        first = transposed;
    }
    void *out = (void *)(uintptr_t)d->dev_ptr;
    const void *cp = c_in ? (const void *)(uintptr_t)c_in->dev_ptr : out;
    float beta = c_in ? 1.0f : 0.0f;
    cublasStatus_t status = rt_lt_bind_aux(lt, hit->op, bias, aux);
    if (status == CUBLAS_STATUS_SUCCESS) {
        status = rt_lt_matmul_ex(st, bufs, hit, first, a, cp, out, beta, run_algo, run_ws);
        if (c_in && status == (cublasStatus_t)15 && run_ws && hit->has_no_workspace_algo)
            status = rt_lt_matmul_ex(st, bufs, hit, first, a, cp, out, beta, &hit->no_workspace_algo, 0);
    }
    if (status != CUBLAS_STATUS_SUCCESS) {
        rt_cgraph_mark_failed(st);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cublasLtMatmul failed: status=%d", status);
        return -1;
    }
    st->cublas_calls++;
    if (rt_lt_ep_has_silu(key.ep) &&
        !rt_cr8_silu_inplace(st, d->dev_ptr, (int64_t)key.m * key.n, key.dtype, errcode, errbuf, errsz)) {
        rt_cgraph_mark_failed(st);
        return -1;
    }
    return 1;
}

/* CR10-W1 / CR12-W2: one validated cuBLASLt GEMM (or prepare). When c_in != NULL, runs with beta=1.0
 * accumulation: D = ep(op(A) @ op(B) + C_in (+ bias)). */
static int rt_cublaslt_exec_ex(RtState *st, RtLtKey key, bool prepare, RtSlot *a, RtSlot *b, RtSlot *c_in,
                               RtSlot *d, RtSlot *bias, RtSlot *aux, bool bias_given, bool aux_given,
                               bool *launched, char *errcode, char *errbuf, size_t errsz) {
    if (launched) *launched = false;
    key.acc = c_in ? 1 : 0;
    int64_t aux_ld = 0;
    if (!rt_lt_exec_validate(st, &key, a, b, c_in, d, bias, aux, bias_given, aux_given, &aux_ld, errcode, errbuf, errsz))
        return -1;
    int sym = rt_lt_sym_route(st, key, prepare, a, b, d, bias, launched, errcode, errbuf, errsz);
    if (sym != 0) return sym;
    if (!st->cublaslt && !st->cu.is_capturing && !rt_cublaslt_init(st, errbuf, errsz)) {
        strcpy(errcode, "ERR_CUDA");
        return -1;
    }
    struct RtCublasLt *lt = st->cublaslt;
    if (lt && !lt->handle) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "cuBLASLt is unavailable on this driver");
        return -1;
    }
    rt_cublaslt_reap_retired(st);
    int silu_tile = 0;
    unsigned int silu_gx = 0, silu_gy = 0;
    if (!c_in && !st->deterministic && rt_lt_silu_gemm_eligible(key, &silu_tile, &silu_gx, &silu_gy) &&
        rt_lt_silu_gemm_ensure(st)) {
        if (prepare) return 1;
        if (launched) *launched = true;
        return rt_lt_silu_gemm_launch(st, key, silu_tile, silu_gx, silu_gy, a, b, bias, d, errcode, errbuf, errsz);
    }
    RtLtStreamBufs *bufs = NULL;
    if (!st->cu.is_capturing && !(bufs = rt_lt_stream_bufs(st, errbuf, errsz))) {
        strcpy(errcode, "ERR_CUDA");
        return -1;
    }
    RtLtEntry *oldest = NULL;
    RtLtEntry *hit = lt ? rt_lt_cache_lookup(lt, key, &oldest) : NULL;
    if (hit && st->deterministic && !hit->has_det_algo) {
        oldest = hit;
        hit = NULL;
    }
    if (!hit && st->cu.is_capturing) {
        rt_cgraph_mark_failed(st);
        strcpy(errcode, "ERR_CAPTURE");
        snprintf(errbuf, errsz, "cuBLASLt shape is cold; prepare or run it before CUDA Graph capture");
        return -1;
    }
    RtLtScratch *transpose = NULL;
    if (key.ep == RT_LT_BGRADB && key.tb) {
        size_t bytes = (size_t)key.k * key.n * rt_dtype_size(key.dtype);
        if (st->cu.is_capturing) {
            transpose = rt_lt_claim_graph_transpose(st, bytes);
            if (!transpose) {
                rt_cgraph_mark_failed(st);
                strcpy(errcode, "ERR_CAPTURE");
                snprintf(errbuf, errsz, "cuBLASLt transpose scratch is cold; prepare it before capture");
                return -1;
            }
        } else {
            if (!rt_lt_prepare_transpose(st, bufs, bytes, errbuf, errsz) ||
                (st->plan_warmup_dry && !rt_lt_prepare_transpose(st, &lt->plan_transpose, bytes, errbuf, errsz)) ||
                (!rt_lt_prepare_transpose(st, &lt->spare_transpose, bytes, errbuf, errsz) && prepare)) {
                strcpy(errcode, "ERR_CUDA");
                return -1;
            }
            transpose = bufs->scratch;
        }
    }
    if (!hit) {
        uint64_t t0 = rt_sym_now_ns();
        const RtSlot *heur_only = rt_lt_should_tune_now(st, prepare) ? NULL : d;
        if (!(heur_only && !prepare && (hit = rt_lt_cold_bucket_entry(st, bufs, key, a, b, d, bias)) != NULL)) {
            if (!rt_lt_entry_prepare_acc(st, bufs, oldest, key, a, b, c_in, heur_only, bias, aux, aux_ld, errcode,
                                         errbuf, errsz))
                return -1;
            hit = oldest;
            if (!hit->tune_done) hit->hot_calls = 1;
            if (!prepare) {
                lt->sym.lt_cache_misses++;
                rt_sym_gemm_note_stall(&lt->sym, t0);
            }
        }
    } else if (!rt_lt_maybe_tune_hot(st, bufs, hit, prepare, a, b, c_in, bias, aux, errcode, errbuf, errsz)) {
        return -1;
    }
    hit->used = ++lt->clock;
    if (rt_lt_ep_has_silu(key.ep) && !st->cu.is_capturing &&
        !rt_cuda_ensure_plan_recsys_mod(st, errcode, errbuf, errsz))
        return -1;
    if (prepare) {
        size_t prep_ws = (st->deterministic && hit->has_det_algo) ? hit->det_workspace_size : hit->workspace_size;
        if (prep_ws) rt_lt_warm_graph_workspace(st);
        return 1;
    }
    return rt_lt_exec_launch(st, bufs, hit, key, a, b, c_in, d, bias, aux, transpose, launched, errcode, errbuf, errsz);
}

static int rt_cublaslt_exec(RtState *st, RtLtKey key, bool prepare, RtSlot *a, RtSlot *b, RtSlot *d,
                            RtSlot *bias, RtSlot *aux, bool bias_given, bool aux_given, bool *launched,
                            char *errcode, char *errbuf, size_t errsz) {
    return rt_cublaslt_exec_ex(st, key, prepare, a, b, NULL, d, bias, aux, bias_given, aux_given,
                               launched, errcode, errbuf, errsz);
}

/* CR12-W2: beta=1.0 cuBLASLt accumulation: D = ep(op(A) @ op(B) + C_in (+ bias)). */
static int rt_cublaslt_gemm_acc(RtState *st, RtLtKey key, bool prepare, RtSlot *a, RtSlot *b, RtSlot *c_in,
                                RtSlot *d, RtSlot *bias, bool bias_given, bool *launched,
                                char *errcode, char *errbuf, size_t errsz) {
    return rt_cublaslt_exec_ex(st, key, prepare, a, b, c_in, d, bias, NULL, bias_given, false,
                               launched, errcode, errbuf, errsz);
}

/* Returns 1 on success, -1 for a rejected request, and 0 for another verb. */
static int rt_cublaslt_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                                     char *errcode, char *errbuf, size_t errsz) {
    if (strcmp(verb, "LT_SYM_STATS") == 0 || strcmp(verb, "LT_SYM_PREPARE") == 0)
        return rt_lt_sym_verb(st, verb, toks, ntoks, errcode, errbuf, errsz);
    bool acc_prepare = strcmp(verb, "LT_GEMM_ACC_PREPARE") == 0;
    if (acc_prepare || strcmp(verb, "LT_GEMM_ACC") == 0) {
        RtLtKey key = {0};
        uint64_t ah, bh, ch, dh, biash;
        if (ntoks != 14 || !(key.ep = rt_lt_parse_epilogue_ex(toks[3], &key.tf32)) ||
            !rt_parse_u64(toks[4], &ah) || !rt_parse_u64(toks[5], &bh) ||
            !rt_parse_u64(toks[6], &ch) || !rt_parse_u64(toks[7], &dh) ||
            !rt_parse_int(toks[8], &key.m) || !rt_parse_int(toks[9], &key.n) || !rt_parse_int(toks[10], &key.k) ||
            !rt_parse_int(toks[11], &key.ta) || !rt_parse_int(toks[12], &key.tb) ||
            !rt_parse_u64(toks[13], &biash)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "%s expects ep A B C D M N K ta tb bias", verb);
            return -1;
        }
        RtSlot *cs = rt_lookup_handle(st, ch);
        if (!cs) {
            strcpy(errcode, "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "%s: invalid C accumulator handle", verb);
            return -1;
        }
        return rt_cublaslt_gemm_acc(st, key, acc_prepare, rt_lookup_handle(st, ah), rt_lookup_handle(st, bh),
                                    cs, rt_lookup_handle(st, dh), rt_lookup_handle(st, biash),
                                    biash != 0, NULL, errcode, errbuf, errsz);
    }
    bool prepare = strcmp(verb, "LT_GEMM_PREPARE") == 0;
    if (!prepare && strcmp(verb, "LT_GEMM") != 0) return 0;

    RtLtKey key = {0};
    uint64_t ah, bh, dh, biash, auxh;
    if (ntoks != 14 || !(key.ep = rt_lt_parse_epilogue_ex(toks[3], &key.tf32)) ||
        !rt_parse_u64(toks[4], &ah) || !rt_parse_u64(toks[5], &bh) || !rt_parse_u64(toks[6], &dh) ||
        !rt_parse_int(toks[7], &key.m) || !rt_parse_int(toks[8], &key.n) || !rt_parse_int(toks[9], &key.k) ||
        !rt_parse_int(toks[10], &key.ta) || !rt_parse_int(toks[11], &key.tb) ||
        !rt_parse_u64(toks[12], &biash) || !rt_parse_u64(toks[13], &auxh)) {
        strcpy(errcode, "ERR_PARSE");
        snprintf(errbuf, errsz, "%s expects ep A B D M N K ta tb bias aux", verb);
        return -1;
    }
    return rt_cublaslt_exec(st, key, prepare, rt_lookup_handle(st, ah), rt_lookup_handle(st, bh),
                            rt_lookup_handle(st, dh), rt_lookup_handle(st, biash), rt_lookup_handle(st, auxh),
                            biash != 0, auxh != 0, NULL, errcode, errbuf, errsz);
}

#endif
