#ifndef ALIEN_ML_RT_DIST_SHM_DMA_H
#define ALIEN_ML_RT_DIST_SHM_DMA_H

/* rt_dist_shm_dma.h -- Full-Duplex Host-SHM DMA Collectives for Multi-GPU PCIe Nodes.
 *
 * Provides non-blocking, zero-SM-contention PCIe DMA + AVX-512 collective verbs on
 * single-node multi-GPU hosts (W in 2..8):
 *   1. FSDP8 Full-Duplex DMA Collectives (AG on H2D + RS on D2H run simultaneously):
 *        SHM_DMA_AG_ASYNC <pg> <in_h> <out_h> <wait_eid> <done_eid>
 *        SHM_DMA_RS_ASYNC <pg> <in_h> <out_h> <wait_eid> <done_eid>
 *        SHM_DMA_SYNC <pg>
 *      - AG pipelines 1/W D2H + (W-1)/W H2D + 1/W local D2D on dedicated copy streams
 *        with zero CPU threads and zero SM usage.
 *      - RS pipelines D2H into NUMA-local SHM, reduces all W shards in deterministic rank
 *        order 0..W-1 in FP32 with AVX-512 (single BF16 rounding), and H2Ds the 1/W BF16/F32
 *        reduced shard straight to `out` (zero GPU kernel launches, balanced full-duplex
 *        D2H/H2D when overlapped with next-step AG).
 *   2. Direct Host-SHM Context-Parallel KV Broadcast & dK/dV Reduction (Zig-Zag CP=2..8):
 *        SHM_CP_PREPARE <pg> <kv_bytes> <dkv_bytes>
 *        SHM_CP_KV_PUT <pg> <slot> <wait_eid> <done_eid> <n> <h0> ...
 *        SHM_CP_KV_GET <pg> <src> <slot> <wait_eid> <done_eid> <n> <h0> ...
 *        SHM_CP_KV_DONE <pg> <slot>
 *        SHM_CP_DKV_START <pg> <n_steps> <unit_elems>
 *        SHM_CP_DKV_PUT <pg> <dst> <step> <wait_eid> <done_eid> <n> <h0> ...
 *        SHM_CP_DKV_GET <pg> <wait_eid> <done_eid> <n> <h0> ...
 *      - Eliminates (W-1)-hop ring KV forwarding (1x D2H instead of 7x) and skips unused
 *        k1/v1 and dk1/dv1 transfers on causal j < r pairs, exploiting the step bijection
 *        dst = (r - step + W) % W for deterministic, double-buffered AVX-512 dK/dV reduction.
 *
 * Hardware-queue invariant (CUDA_DEVICE_MAX_CONNECTIONS):
 *   The six dedicated NON_BLOCKING copy streams (s_ag_up, s_ag_dn, s_rs_up, s_rs_dn, s_cp_up,
 *   s_cp_dn) issue cross-stream cuStreamWaitValue64 / cuStreamWriteValue64 pairs across ranks.
 *   That requires >= 2 independent hardware work queues; if CUDA_DEVICE_MAX_CONNECTIONS is
 *   explicitly set to <= 1 (forcing all streams onto one hardware queue), rt_dma_setup marks
 *   the channel unavailable so every collective falls back cleanly to NCCL with zero deadlock.
 *
 * Every collective falls back cleanly to NCCL when the SHM DMA channel is unavailable.
 * Included from alien_ml_rt.c after rt_cuda_fsdp_overlap.h. */

#include <sys/mman.h>
#include <sys/syscall.h>
#include <fcntl.h>
#include <sched.h>
#if defined(__x86_64__) && (defined(__AVX512F__) || defined(__AVX2__))
#include <immintrin.h>
#endif

#define RT_DMA_MAX_W 8
#define RT_DMA_AG_DEPTH 4u
#define RT_DMA_AG_CHUNK (4u << 20)
#define RT_DMA_RS_DEPTH 8u
#define RT_DMA_RS_CHUNK (1u << 20)
#define RT_DMA_RS_MAX_JOBS 512u
#define RT_DMA_CP_MAX_JOBS 32u
#define RT_DMA_HELPERS 3
#define RT_DMA_CTL_BYTES 8192u
#define RT_DMA_REC_BYTES 256u
#define RT_DMA_MAGIC 0x31414D44u /* "DMA1" */
#define RT_DMA_CP_MAGIC 0x32414D44u /* "DMA2" */

enum { RT_DMA_NONE = 0, RT_DMA_READY = 1, RT_DMA_FAILED = 2 };

/* Shared control page layout (8 KiB, cache-line separated per rank). */
typedef struct {
    volatile uint64_t ag_up[8];         /* 0..63 */
    volatile uint64_t ag_dn[8];         /* 64..127 */
    volatile uint64_t rs_up[8];         /* 128..191 */
    volatile uint64_t rs_red[8];        /* 192..255 */
    volatile uint64_t rs_dn[8];         /* 256..319 */
    volatile uint64_t rs_go_up[8];      /* 320..383 */
    volatile uint64_t rs_go_dn[8];      /* 384..447 */
    volatile uint64_t cp_kv_up[2][8];   /* 448..575 */
    volatile uint64_t cp_kv_dn[2][8];   /* 576..703 */
    volatile uint64_t cp_dkv_up[2][8];  /* 704..831 */
    volatile uint64_t cp_dkv_dn[2][8];  /* 832..959 */
    volatile uint64_t cp_dkv_rdy[8];    /* 960..1023 */
    volatile uint64_t cp_dkv_get_dn[8]; /* 1024..1087 */
    uint8_t pad[RT_DMA_CTL_BYTES - 1088];
} RtDmaCtl;
_Static_assert(sizeof(RtDmaCtl) == RT_DMA_CTL_BYTES, "RtDmaCtl size");

typedef struct {
    uint32_t magic;
    int32_t rank;
    uint32_t ok;
    uint32_t phase;
    uint64_t aux0, aux1;
    char shm_name[64];
    uint8_t pad[RT_DMA_REC_BYTES - 96];
} RtDmaRec;
_Static_assert(sizeof(RtDmaRec) == RT_DMA_REC_BYTES, "RtDmaRec size");

typedef struct {
    uint64_t g0;
    uint64_t n_chunks;
    size_t sh_bytes;
    size_t chunk_bytes;
    int ar_mode; /* 0 = RS avg, 1 = AR sum, 2 = AR mean */
    bool bf16;
    uint64_t timeout_ms;
} RtDmaRsJob;

typedef struct {
    uint64_t gen;
    int n_steps;
    size_t unit_elems; /* f32 elements per single dK/dV tensor */
    uint64_t base_step_seq;
    uint64_t timeout_ms;
} RtDmaCpJob;

typedef struct {
    int mode; /* 0 = reduce_all (with scale), 1 = acc_f32 */
    const uint8_t *srcs[RT_DMA_MAX_W];
    int W;
    uint8_t *dst;
    const float *fsrc;
    float *fdst;
    size_t n_elems;
    float scale;
    bool bf16;
    bool overwrite;
    pthread_mutex_t mu;
    pthread_cond_t cv;
    atomic_uint_fast64_t gen;
    atomic_int done;
    atomic_int sleeping;
    atomic_int stop;
    int n_help;
    bool started;
    int node;
    pthread_t tid[RT_DMA_HELPERS];
} RtDmaPool;

typedef struct {
    int state;
    uint64_t gen;
    int W, rank, node;
    RtState *st;
    RtDmaPool rs_pool;
    RtDmaPool cp_pool;
    /* Main FSDP AG/RS SHM channel */
    char shm_name[64];
    uint8_t *map;
    size_t bytes;
    bool reg, linked;
    CUdeviceptr dev;
    /* Dedicated copy streams */
    CUstream s_ag_up, s_ag_dn;
    CUstream s_rs_up, s_rs_dn;
    CUstream s_cp_up, s_cp_dn;
    CUdeviceptr scratch;
    void *stage;
    /* Counters */
    uint64_t ag_gseq;
    uint64_t rs_gseq;
    uint64_t rs_slot_last[RT_DMA_RS_DEPTH];
    bool rs_slot_ar[RT_DMA_RS_DEPTH];
    /* Background RS worker thread + ring queue */
    bool rs_thr_started;
    pthread_t rs_thr;
    pthread_mutex_t rs_mu;
    pthread_cond_t rs_cv;
    pthread_cond_t rs_space_cv;
    pthread_cond_t rs_idle_cv;
    atomic_bool rs_stop;
    atomic_bool rs_fault;
    atomic_bool ag_fault;
    RtDmaRsJob rs_q[RT_DMA_RS_MAX_JOBS];
    uint32_t rs_head, rs_tail, rs_inflight;
    /* Optional Direct Context-Parallel KV/dKV SHM segment */
    int cp_state;
    char cp_shm_name[64];
    uint8_t *cp_map;
    size_t cp_bytes;
    size_t cp_kv_stride;  /* max bytes for 4 KV tensors per rank, 4 KiB aligned */
    size_t cp_dkv_stride; /* max bytes for 4 FP32 dKV tensors per rank, 4 KiB aligned */
    bool cp_reg, cp_linked;
    uint64_t cp_kv_gen[2];
    uint64_t cp_dkv_seq;      /* global incoming dKV step counter (1-based) */
    uint64_t cp_dkv_job_gen;  /* completed dKV accumulation generation */
    bool cp_thr_started;
    pthread_t cp_thr;
    pthread_mutex_t cp_mu;
    pthread_cond_t cp_cv;
    pthread_cond_t cp_space_cv;
    pthread_cond_t cp_idle_cv;
    atomic_bool cp_stop;
    atomic_bool cp_fault;
    RtDmaCpJob cp_q[RT_DMA_CP_MAX_JOBS];
    uint32_t cp_head, cp_tail, cp_inflight;
} RtDmaChan;

static RtDmaChan g_dma[RT_MAX_DIST_GROUPS];

/* -------------------------------------------------------------------------
 * Offset Helpers & SIMD Reduction Kernels
 * ------------------------------------------------------------------------- */

static inline RtDmaCtl *rt_dma_ctl(RtDmaChan *c) { return (RtDmaCtl *)c->map; }

static inline size_t rt_dma_ag_off(int r, uint64_t slot) {
    return RT_DMA_CTL_BYTES + ((size_t)r * RT_DMA_AG_DEPTH + (size_t)slot) * RT_DMA_AG_CHUNK;
}

static inline size_t rt_dma_rs_in_base(const RtDmaChan *c) {
    return RT_DMA_CTL_BYTES + (size_t)c->W * RT_DMA_AG_DEPTH * RT_DMA_AG_CHUNK;
}

/* RS input buffer: [owner q][writer r][slot] -> contiguous per owner so AVX-512 reduction is local. */
static inline size_t rt_dma_rs_in_off(const RtDmaChan *c, int owner, int writer, uint64_t slot) {
    return rt_dma_rs_in_base(c) +
           (((size_t)owner * (size_t)c->W + (size_t)writer) * RT_DMA_RS_DEPTH + (size_t)slot) * RT_DMA_RS_CHUNK;
}

/* RS output buffer: [owner q][slot], exact shard dtype (BF16 or F32, 1x RT_DMA_RS_CHUNK). */
static inline size_t rt_dma_rs_out_off(const RtDmaChan *c, int owner, uint64_t slot) {
    size_t in_total = (size_t)c->W * (size_t)c->W * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
    return rt_dma_rs_in_base(c) + in_total +
           ((size_t)owner * RT_DMA_RS_DEPTH + (size_t)slot) * RT_DMA_RS_CHUNK;
}

/* Contiguous AR output buffer: [slot] (RT_DMA_RS_CHUNK bytes). Each rank backs its 1/W page-aligned
 * slice of the 1 MiB slot locally (100% NUMA-local for full 1 MiB chunks; sub-1 MiB chunks occupy
 * the contiguous prefix [0, len) so H2D stays a single DMA transfer). */
static inline size_t rt_dma_ar_out_off(const RtDmaChan *c, uint64_t slot) {
    size_t in_total = (size_t)c->W * (size_t)c->W * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
    size_t rs_out_total = (size_t)c->W * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
    return rt_dma_rs_in_base(c) + in_total + rs_out_total + (size_t)slot * RT_DMA_RS_CHUNK;
}

static inline size_t rt_dma_total_bytes(int W) {
    return RT_DMA_CTL_BYTES
         + (size_t)W * RT_DMA_AG_DEPTH * RT_DMA_AG_CHUNK
         + (size_t)W * (size_t)W * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK
         + ((size_t)W + 1u) * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
}

/* CP SHM layout: [kv: W x 2 x kv_stride][dkv_in: W x 2 x dkv_stride][dkv_acc: W x dkv_stride]. */
static inline size_t rt_dma_cp_kv_off(const RtDmaChan *c, int r, int slot) {
    return ((size_t)r * 2u + (size_t)slot) * c->cp_kv_stride;
}

static inline size_t rt_dma_cp_dkv_in_off(const RtDmaChan *c, int dst, int slot) {
    size_t kv_tot = (size_t)c->W * 2u * c->cp_kv_stride;
    return kv_tot + ((size_t)dst * 2u + (size_t)slot) * c->cp_dkv_stride;
}

static inline size_t rt_dma_cp_dkv_acc_off(const RtDmaChan *c, int owner) {
    size_t kv_tot = (size_t)c->W * 2u * c->cp_kv_stride;
    size_t in_tot = (size_t)c->W * 2u * c->cp_dkv_stride;
    return kv_tot + in_tot + (size_t)owner * c->cp_dkv_stride;
}

/* Reduces W BF16 or F32 buffers in rank order 0..W-1 in FP32, scales by scale (1.0 = sum, 1/W = mean),
 * and writes exact dtype to dst (matching rt_hr_f2bf & cvt.rn.bf16.f32 bit-for-bit, including subnormals). */
static void rt_dma_reduce_all(const uint8_t *const *srcs, int W, uint8_t *dst, size_t n_elems, bool bf16, float scale) {
    if (W <= 0 || n_elems == 0) return;
    const bool do_scale = (scale != 1.0f);
    size_t i = 0;
#if defined(__x86_64__) && defined(__AVX512F__) && defined(__AVX512BW__) && defined(__AVX512VL__)
    {
        const __m512 vscale = _mm512_set1_ps(scale);
        if (bf16) {
            uint16_t *y = (uint16_t *)dst;
            for (; i + 16u <= n_elems; i += 16u) {
                __m512 acc = _mm512_castsi512_ps(_mm512_slli_epi32(
                    _mm512_cvtepu16_epi32(_mm256_loadu_si256((const __m256i *)((const uint16_t *)srcs[0] + i))), 16));
                for (int q = 1; q < W; ++q) {
                    __m512 fq = _mm512_castsi512_ps(_mm512_slli_epi32(
                        _mm512_cvtepu16_epi32(_mm256_loadu_si256((const __m256i *)((const uint16_t *)srcs[q] + i))), 16));
                    acc = _mm512_add_ps(acc, fq);
                }
                if (do_scale) acc = _mm512_mul_ps(acc, vscale);
                /* Exact IEEE-754 RNE bf16 rounding matching rt_hr_f2bf & cvt.rn.bf16.f32 (preserves subnormals). */
                __m512i u = _mm512_castps_si512(acc);
                __m512i abs_u = _mm512_and_si512(u, _mm512_set1_epi32(0x7fffffff));
                __mmask16 is_nan = _mm512_cmpgt_epu32_mask(abs_u, _mm512_set1_epi32(0x7f800000));
                __m512i lsb = _mm512_and_si512(_mm512_srli_epi32(u, 16), _mm512_set1_epi32(1));
                __m512i rnd = _mm512_add_epi32(u, _mm512_add_epi32(_mm512_set1_epi32(0x7fff), lsb));
                __m512i res = _mm512_srli_epi32(rnd, 16);
                __m512i nan_v = _mm512_or_si512(_mm512_srli_epi32(u, 16), _mm512_set1_epi32(0x40));
                res = _mm512_mask_mov_epi32(res, is_nan, nan_v);
                _mm256_storeu_si256((__m256i *)(y + i), _mm512_cvtepi32_epi16(res));
            }
        } else {
            float *y = (float *)dst;
            for (; i + 16u <= n_elems; i += 16u) {
                __m512 acc = _mm512_loadu_ps((const float *)srcs[0] + i);
                for (int q = 1; q < W; ++q) acc = _mm512_add_ps(acc, _mm512_loadu_ps((const float *)srcs[q] + i));
                if (do_scale) acc = _mm512_mul_ps(acc, vscale);
                _mm512_storeu_ps(y + i, acc);
            }
        }
    }
#elif defined(__x86_64__) && defined(__AVX2__)
    if (!bf16) {
        const __m256 vscale = _mm256_set1_ps(scale);
        float *y = (float *)dst;
        for (; i + 8u <= n_elems; i += 8u) {
            __m256 acc = _mm256_loadu_ps((const float *)srcs[0] + i);
            for (int q = 1; q < W; ++q) acc = _mm256_add_ps(acc, _mm256_loadu_ps((const float *)srcs[q] + i));
            if (do_scale) acc = _mm256_mul_ps(acc, vscale);
            _mm256_storeu_ps(y + i, acc);
        }
    }
#endif
    for (; i < n_elems; ++i) {
        float s = bf16 ? rt_hr_bf2f(((const uint16_t *)srcs[0])[i]) : ((const float *)srcs[0])[i];
        for (int q = 1; q < W; ++q) {
            s += bf16 ? rt_hr_bf2f(((const uint16_t *)srcs[q])[i]) : ((const float *)srcs[q])[i];
        }
        if (do_scale) s *= scale;
        if (bf16) ((uint16_t *)dst)[i] = rt_hr_f2bf(s);
        else ((float *)dst)[i] = s;
    }
}

/* Accumulates FP32 src into FP32 dst (dst[i] += src[i], or dst[i] = src[i] when overwrite is true). */
static void rt_dma_acc_f32(float *dst, const float *src, size_t n_elems, bool overwrite) {
    if (overwrite) {
        memcpy(dst, src, n_elems * sizeof(float));
        return;
    }
    size_t i = 0;
#if defined(__x86_64__) && defined(__AVX512F__)
    for (; i + 16u <= n_elems; i += 16u) {
        __m512 a = _mm512_loadu_ps(dst + i);
        __m512 b = _mm512_loadu_ps(src + i);
        _mm512_storeu_ps(dst + i, _mm512_add_ps(a, b));
    }
#elif defined(__x86_64__) && defined(__AVX2__)
    for (; i + 8u <= n_elems; i += 8u) {
        __m256 a = _mm256_loadu_ps(dst + i);
        __m256 b = _mm256_loadu_ps(src + i);
        _mm256_storeu_ps(dst + i, _mm256_add_ps(a, b));
    }
#endif
    for (; i < n_elems; ++i) dst[i] += src[i];
}

/* Spins on a volatile uint64_t until *p >= want, bounded by deadline_ns and responsive to stop/fault flags. */
static bool rt_dma_wait_u64(volatile uint64_t *p, uint64_t want, uint64_t deadline_ns,
                            const atomic_bool *stop_flag, const atomic_bool *fault_flag) {
    unsigned spin = 0;
    while (__atomic_load_n(p, __ATOMIC_ACQUIRE) < want) {
        if (stop_flag && atomic_load_explicit(stop_flag, memory_order_acquire)) return false;
        if (fault_flag && atomic_load_explicit(fault_flag, memory_order_acquire)) return false;
        if ((++spin & 1023u) == 0) {
            if ((uint64_t)rt_fx_now_ns() > deadline_ns) return false;
            if ((spin & 0xfffffu) == 0) sched_yield();
        }
        rt_cpu_relax();
    }
    return true;
}

/* Validates a POSIX SHM object name received from rank 0 ("<prefix><safe chars>", no extra slash or traversal). */
static bool rt_dma_shm_name_ok(const char *name, const char *prefix) {
    if (!name || !prefix || name[0] != '/' || name[1] == '\0') return false;
    size_t plen = strlen(prefix);
    if (plen == 0 || strncmp(name, prefix, plen) != 0) return false;
    size_t nlen = strlen(name);
    if (nlen <= plen || nlen >= 64) return false;
    for (size_t i = 1; i < nlen; ++i) {
        unsigned char ch = (unsigned char)name[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        if (!ok) return false;
    }
    return true;
}

/* Opens an existing SHM object strictly without following symlinks and verifies regular file, UID, mode 0600, and size. */
static int rt_dma_shm_open_verified(const char *name, const char *prefix, size_t expected_bytes) {
    if (!rt_dma_shm_name_ok(name, prefix) || expected_bytes == 0 || expected_bytes > (size_t)INT64_MAX) return -1;
    int flags = O_RDWR;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    int fd = shm_open(name, flags, 0600);
    if (fd < 0) return -1;
    struct stat sb;
    if (fstat(fd, &sb) != 0 || !S_ISREG(sb.st_mode) || sb.st_uid != geteuid() ||
        (sb.st_mode & 0077) != 0 || sb.st_size < 0 || (size_t)sb.st_size != expected_bytes) {
        close(fd);
        return -1;
    }
    return fd;
}

/* -------------------------------------------------------------------------
 * Per-Worker Cleanly-Joined AVX-512 Helper Pool (zero detached threads)
 * ------------------------------------------------------------------------- */

static void rt_dma_pool_exec_part(const RtDmaPool *p, int part) {
    int parts = p->n_help + 1;
    size_t tot = p->n_elems;
    size_t lo = (part == 0) ? 0u : (((tot * (size_t)part / (size_t)parts) + 63u) & ~(size_t)63u);
    size_t hi = (part + 1 == parts) ? tot : (((tot * (size_t)(part + 1) / (size_t)parts) + 63u) & ~(size_t)63u);
    if (lo > tot) lo = tot;
    if (hi > tot) hi = tot;
    if (hi <= lo) return;
    if (p->mode == 0) {
        size_t esz = p->bf16 ? 2u : 4u;
        const uint8_t *ps[RT_DMA_MAX_W];
        for (int q = 0; q < p->W; ++q) ps[q] = p->srcs[q] + lo * esz;
        rt_dma_reduce_all(ps, p->W, p->dst + lo * esz, hi - lo, p->bf16, p->scale);
    } else {
        rt_dma_acc_f32(p->fdst + lo, p->fsrc + lo, hi - lo, p->overwrite);
    }
}

typedef struct { RtDmaPool *p; int idx; } RtDmaHelpArg;

static void *rt_dma_pool_worker(void *arg) {
    RtDmaHelpArg *ha = (RtDmaHelpArg *)arg;
    RtDmaPool *p = ha->p;
    int me = ha->idx;
    free(ha);
    if (p->node >= 0) rt_hr_numa_place(NULL, 0, p->node);
    uint_fast64_t seen = 0;
    int64_t idle_since = 0;
    unsigned spins = 0;
    for (;;) {
        uint_fast64_t g = atomic_load_explicit(&p->gen, memory_order_acquire);
        if (g == seen) {
            if (atomic_load_explicit(&p->stop, memory_order_acquire)) break;
            if (idle_since == 0) {
                idle_since = rt_fx_now_ns();
                spins = 0;
            }
            if ((++spins & 1023u) == 0 && rt_fx_now_ns() - idle_since >= 3000000LL) {
                pthread_mutex_lock(&p->mu);
                atomic_fetch_add_explicit(&p->sleeping, 1, memory_order_seq_cst);
                while (!atomic_load_explicit(&p->stop, memory_order_seq_cst) &&
                       atomic_load_explicit(&p->gen, memory_order_seq_cst) == seen) {
                    pthread_cond_wait(&p->cv, &p->mu);
                }
                atomic_fetch_sub_explicit(&p->sleeping, 1, memory_order_seq_cst);
                pthread_mutex_unlock(&p->mu);
                idle_since = 0;
            } else {
                rt_cpu_relax();
            }
            continue;
        }
        seen = g;
        idle_since = 0;
        rt_dma_pool_exec_part(p, me + 1);
        atomic_fetch_add_explicit(&p->done, 1, memory_order_release);
    }
    return NULL;
}

static void rt_dma_pool_init(RtDmaPool *p, int node) {
    memset(p, 0, sizeof(*p));
    p->node = node;
    pthread_mutex_init(&p->mu, NULL);
    pthread_cond_init(&p->cv, NULL);
    for (int i = 0; i < RT_DMA_HELPERS; ++i) {
        RtDmaHelpArg *ha = (RtDmaHelpArg *)malloc(sizeof(*ha));
        if (!ha) break;
        ha->p = p;
        ha->idx = i;
        if (pthread_create(&p->tid[i], NULL, rt_dma_pool_worker, ha) != 0) {
            free(ha);
            break;
        }
        p->n_help = i + 1;
    }
    p->started = true;
}

static void rt_dma_pool_destroy(RtDmaPool *p) {
    if (!p->started) return;
    pthread_mutex_lock(&p->mu);
    atomic_store_explicit(&p->stop, 1, memory_order_seq_cst);
    pthread_cond_broadcast(&p->cv);
    pthread_mutex_unlock(&p->mu);
    for (int i = 0; i < p->n_help; ++i) pthread_join(p->tid[i], NULL);
    pthread_mutex_destroy(&p->mu);
    pthread_cond_destroy(&p->cv);
    p->started = false;
    p->n_help = 0;
}

static void rt_dma_pool_reduce(RtDmaPool *p, const uint8_t *const *srcs, int W, uint8_t *dst, size_t n_elems,
                               bool bf16, float scale) {
    if (W <= 0 || W > RT_DMA_MAX_W) return;
    if (!p->started || p->n_help == 0 || n_elems < 16384u) {
        rt_dma_reduce_all(srcs, W, dst, n_elems, bf16, scale);
        return;
    }
    p->mode = 0;
    for (int q = 0; q < W; ++q) p->srcs[q] = srcs[q];
    p->W = W;
    p->dst = dst;
    p->n_elems = n_elems;
    p->scale = scale;
    p->bf16 = bf16;
    atomic_store_explicit(&p->done, 0, memory_order_relaxed);
    atomic_fetch_add_explicit(&p->gen, 1, memory_order_seq_cst);
    if (atomic_load_explicit(&p->sleeping, memory_order_seq_cst) > 0) {
        pthread_mutex_lock(&p->mu);
        pthread_cond_broadcast(&p->cv);
        pthread_mutex_unlock(&p->mu);
    }
    rt_dma_pool_exec_part(p, 0);
    while (atomic_load_explicit(&p->done, memory_order_acquire) < p->n_help) rt_cpu_relax();
}

static void rt_dma_pool_avg(RtDmaPool *p, const uint8_t *const *srcs, int W, uint8_t *dst, size_t n_elems, bool bf16) {
    rt_dma_pool_reduce(p, srcs, W, dst, n_elems, bf16, 1.0f / (float)W);
}

static void rt_dma_pool_acc(RtDmaPool *p, float *dst, const float *src, size_t n_elems, bool overwrite) {
    if (!p->started || p->n_help == 0 || n_elems < 65536u) {
        rt_dma_acc_f32(dst, src, n_elems, overwrite);
        return;
    }
    p->mode = 1;
    p->fdst = dst;
    p->fsrc = src;
    p->n_elems = n_elems;
    p->overwrite = overwrite;
    atomic_store_explicit(&p->done, 0, memory_order_relaxed);
    pthread_mutex_lock(&p->mu);
    atomic_fetch_add_explicit(&p->gen, 1, memory_order_release);
    pthread_cond_broadcast(&p->cv);
    pthread_mutex_unlock(&p->mu);
    rt_dma_pool_exec_part(p, 0);
    while (atomic_load_explicit(&p->done, memory_order_acquire) < p->n_help) rt_cpu_relax();
}

/* -------------------------------------------------------------------------
 * Collective Setup Helpers
 * ------------------------------------------------------------------------- */

static bool rt_dma_allgather_rec(RtState *st, RtDistGroup *pg, RtDmaChan *c, const RtDmaRec *rec,
                                 char *errcode, char *errbuf, size_t errsz) {
    uint8_t *h = (uint8_t *)c->stage;
    size_t W = (size_t)pg->world_size;
    memcpy(h, rec, RT_DMA_REC_BYTES);
    CUstream s = st->cu.stream;
    rt_nccl_mark_launch(st);
    if (st->cu.cuMemcpyHtoDAsync_v2(c->scratch, h, RT_DMA_REC_BYTES, s) != CUDA_SUCCESS ||
        g_nccl.ncclAllGather((const void *)(uintptr_t)c->scratch,
                             (void *)(uintptr_t)(c->scratch + RT_DMA_REC_BYTES),
                             RT_DMA_REC_BYTES, ncclUint8, pg->nccl_comm, s) != ncclSuccess ||
        st->cu.cuMemcpyDtoHAsync_v2(h + RT_DMA_REC_BYTES * (W + 1), c->scratch + RT_DMA_REC_BYTES,
                                    RT_DMA_REC_BYTES * W, s) != CUDA_SUCCESS) {
        rt_nccl_abort_comm(pg);
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "SHM DMA setup all-gather failed");
        return false;
    }
    return rt_nccl_wait(st, pg, "SHM DMA setup", errcode, errbuf, errsz);
}

static bool rt_dma_all_ok(const RtDmaChan *c, int W, uint32_t magic, uint32_t phase) {
    const RtDmaRec *all = (const RtDmaRec *)((const uint8_t *)c->stage + RT_DMA_REC_BYTES * (size_t)(W + 1));
    for (int j = 0; j < W; ++j) {
        if (all[j].magic != magic || all[j].rank != j || all[j].phase != phase || !all[j].ok) return false;
    }
    return true;
}

/* -------------------------------------------------------------------------
 * Background Workers: FSDP ReduceScatter & Direct CP dK/dV Reduction
 * ------------------------------------------------------------------------- */

static void *rt_dma_rs_worker(void *arg) {
    RtDmaChan *c = (RtDmaChan *)arg;
    if (c->node >= 0) rt_hr_numa_place(NULL, 0, c->node);
    RtDmaCtl *ctl = rt_dma_ctl(c);
    for (;;) {
        pthread_mutex_lock(&c->rs_mu);
        while (!atomic_load_explicit(&c->rs_stop, memory_order_acquire) && c->rs_head == c->rs_tail) {
            pthread_cond_wait(&c->rs_cv, &c->rs_mu);
        }
        if (atomic_load_explicit(&c->rs_stop, memory_order_acquire)) {
            pthread_mutex_unlock(&c->rs_mu);
            break;
        }
        RtDmaRsJob job = c->rs_q[c->rs_head % RT_DMA_RS_MAX_JOBS];
        c->rs_head++;
        pthread_cond_signal(&c->rs_space_cv);
        pthread_mutex_unlock(&c->rs_mu);

        uint64_t deadline = (uint64_t)rt_fx_now_ns() + job.timeout_ms * 1000000ull;
        bool ok = !atomic_load_explicit(&c->rs_fault, memory_order_acquire);
        const size_t esz = job.bf16 ? 2u : 4u;
        const size_t chsz = job.chunk_bytes > 0 ? job.chunk_bytes : RT_DMA_RS_CHUNK;
        for (uint64_t k = 0; ok && k < job.n_chunks; ++k) {
            uint64_t g = job.g0 + k;
            uint64_t slot = (g - 1u) % RT_DMA_RS_DEPTH;
            uint64_t prev = c->rs_slot_last[slot];
            bool prev_ar = c->rs_slot_ar[slot];
            size_t off = (size_t)k * chsz;
            size_t len = (job.sh_bytes - off < chsz) ? (job.sh_bytes - off) : chsz;
            for (int q = 0; q < c->W && ok; ++q) {
                ok = rt_dma_wait_u64(&ctl->rs_up[q], g, deadline, &c->rs_stop, &c->rs_fault);
            }
            if (ok && prev != UINT64_MAX) {
                if (job.ar_mode != 0 || prev_ar) {
                    for (int q = 0; q < c->W && ok; ++q) {
                        ok = rt_dma_wait_u64(&ctl->rs_dn[q], prev, deadline, &c->rs_stop, &c->rs_fault);
                    }
                } else {
                    ok = rt_dma_wait_u64(&ctl->rs_dn[c->rank], prev, deadline, &c->rs_stop, &c->rs_fault);
                }
            }
            if (!ok) break;
            if (job.ar_mode == 0) {
                const uint8_t *srcs[RT_DMA_MAX_W];
                for (int q = 0; q < c->W; ++q) srcs[q] = c->map + rt_dma_rs_in_off(c, c->rank, q, slot);
                uint8_t *out_p = c->map + rt_dma_rs_out_off(c, c->rank, slot);
                rt_dma_pool_avg(&c->rs_pool, srcs, c->W, out_p, len / esz, job.bf16);
                c->rs_slot_last[slot] = g;
                c->rs_slot_ar[slot] = false;
                __atomic_store_n(&ctl->rs_go_dn[c->rank], g, __ATOMIC_RELEASE);
                __atomic_store_n(&ctl->rs_red[c->rank], g, __ATOMIC_RELEASE);
                for (int q = 0; q < c->W && ok; ++q) {
                    ok = rt_dma_wait_u64(&ctl->rs_red[q], g, deadline, &c->rs_stop, &c->rs_fault);
                }
                if (ok) __atomic_store_n(&ctl->rs_go_up[c->rank], g + RT_DMA_RS_DEPTH, __ATOMIC_RELEASE);
            } else {
                size_t b0 = 0, b1 = 0;
                if (len >= (size_t)c->W * 64u) {
                    size_t u64s = len / 64u;
                    b0 = (u64s * (size_t)c->rank / (size_t)c->W) * 64u;
                    b1 = (c->rank + 1 == c->W) ? len : (u64s * (size_t)(c->rank + 1) / (size_t)c->W) * 64u;
                } else {
                    size_t u16s = len / 16u;
                    b0 = (u16s * (size_t)c->rank / (size_t)c->W) * 16u;
                    b1 = (c->rank + 1 == c->W) ? len : (u16s * (size_t)(c->rank + 1) / (size_t)c->W) * 16u;
                }
                if (b1 > b0) {
                    const uint8_t *srcs[RT_DMA_MAX_W];
                    for (int q = 0; q < c->W; ++q) srcs[q] = c->map + rt_dma_rs_in_off(c, q, q, slot) + b0;
                    /* Write this rank's 1/W slice into the contiguous ar_out[slot] buffer (100% NUMA-local at 1 MiB). */
                    uint8_t *out_p = c->map + rt_dma_ar_out_off(c, slot) + b0;
                    float scale = (job.ar_mode == 2) ? (1.0f / (float)c->W) : 1.0f;
                    rt_dma_pool_reduce(&c->rs_pool, srcs, c->W, out_p, (b1 - b0) / esz, job.bf16, scale);
                }
                c->rs_slot_last[slot] = g;
                c->rs_slot_ar[slot] = true;
                __atomic_store_n(&ctl->rs_red[c->rank], g, __ATOMIC_RELEASE);
                for (int q = 0; q < c->W && ok; ++q) {
                    ok = rt_dma_wait_u64(&ctl->rs_red[q], g, deadline, &c->rs_stop, &c->rs_fault);
                }
                if (!ok) break;
                __atomic_store_n(&ctl->rs_go_dn[c->rank], g, __ATOMIC_RELEASE);
                __atomic_store_n(&ctl->rs_go_up[c->rank], g + RT_DMA_RS_DEPTH, __ATOMIC_RELEASE);
            }
        }
        if (!ok) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            __atomic_store_n(&ctl->rs_go_up[c->rank], UINT64_MAX / 2, __ATOMIC_RELEASE);
            __atomic_store_n(&ctl->rs_go_dn[c->rank], UINT64_MAX / 2, __ATOMIC_RELEASE);
        }
        pthread_mutex_lock(&c->rs_mu);
        if (c->rs_inflight > 0) c->rs_inflight--;
        if (c->rs_inflight == 0 && c->rs_head == c->rs_tail) pthread_cond_broadcast(&c->rs_idle_cv);
        pthread_mutex_unlock(&c->rs_mu);
    }
    return NULL;
}

static void *rt_dma_cp_worker(void *arg) {
    RtDmaChan *c = (RtDmaChan *)arg;
    if (c->node >= 0) rt_hr_numa_place(NULL, 0, c->node);
    RtDmaCtl *ctl = rt_dma_ctl(c);
    for (;;) {
        pthread_mutex_lock(&c->cp_mu);
        while (!atomic_load_explicit(&c->cp_stop, memory_order_acquire) && c->cp_head == c->cp_tail) {
            pthread_cond_wait(&c->cp_cv, &c->cp_mu);
        }
        if (atomic_load_explicit(&c->cp_stop, memory_order_acquire)) {
            pthread_mutex_unlock(&c->cp_mu);
            break;
        }
        RtDmaCpJob job = c->cp_q[c->cp_head % RT_DMA_CP_MAX_JOBS];
        c->cp_head++;
        pthread_cond_signal(&c->cp_space_cv);
        pthread_mutex_unlock(&c->cp_mu);

        uint64_t deadline = (uint64_t)rt_fx_now_ns() + job.timeout_ms * 1000000ull;
        bool ok = !atomic_load_explicit(&c->cp_fault, memory_order_acquire);
        /* Wait for previous layer's H2D download of cp_dkv_acc[rank] to finish before overwriting. */
        if (ok && job.gen > 1u) {
            ok = rt_dma_wait_u64(&ctl->cp_dkv_get_dn[c->rank], job.gen - 1u, deadline, &c->cp_stop, &c->cp_fault);
        }
        float *acc = (float *)(c->cp_map + rt_dma_cp_dkv_acc_off(c, c->rank));
        bool have0 = false, have1 = false;
        const size_t u = job.unit_elems;

        for (int s = 1; ok && s <= job.n_steps; ++s) {
            uint64_t want = job.base_step_seq + (uint64_t)s;
            int slot = (int)(want & 1u);
            int sender = (c->rank + s) % c->W;
            ok = rt_dma_wait_u64(&ctl->cp_dkv_up[slot][c->rank], want, deadline, &c->cp_stop, &c->cp_fault);
            if (!ok) break;
            const float *in = (const float *)(c->cp_map + rt_dma_cp_dkv_in_off(c, c->rank, slot));
            /* Every sender != rank contributes dk0, dv0 (first 2*u f32 elements). */
            rt_dma_pool_acc(&c->cp_pool, acc, in, 2u * u, !have0);
            have0 = true;
            /* Only senders with sender < rank contribute dk1, dv1 (next 2*u f32 elements). */
            if (sender < c->rank) {
                rt_dma_pool_acc(&c->cp_pool, acc + 2u * u, in + 2u * u, 2u * u, !have1);
                have1 = true;
            }
            __atomic_store_n(&ctl->cp_dkv_dn[slot][c->rank], want, __ATOMIC_RELEASE);
        }
        if (ok) {
            if (!have0) memset(acc, 0, 2u * u * sizeof(float));
            if (c->rank > 0 && !have1) memset(acc + 2u * u, 0, 2u * u * sizeof(float));
            __atomic_store_n(&ctl->cp_dkv_rdy[c->rank], job.gen, __ATOMIC_RELEASE);
        } else {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            __atomic_store_n(&ctl->cp_dkv_rdy[c->rank], UINT64_MAX / 2, __ATOMIC_RELEASE);
        }
        pthread_mutex_lock(&c->cp_mu);
        if (c->cp_inflight > 0) c->cp_inflight--;
        if (c->cp_inflight == 0 && c->cp_head == c->cp_tail) pthread_cond_broadcast(&c->cp_idle_cv);
        pthread_mutex_unlock(&c->cp_mu);
    }
    return NULL;
}

/* -------------------------------------------------------------------------
 * Channel Lifecycle & Teardown
 * ------------------------------------------------------------------------- */

static bool rt_dma_sync_chan(RtState *st, RtDmaChan *c) {
    if (!c || c->state != RT_DMA_READY) return true;
    if (c->rs_thr_started) {
        pthread_mutex_lock(&c->rs_mu);
        while (c->rs_inflight > 0 || c->rs_head != c->rs_tail) {
            pthread_cond_wait(&c->rs_idle_cv, &c->rs_mu);
        }
        pthread_mutex_unlock(&c->rs_mu);
    }
    if (c->cp_thr_started) {
        pthread_mutex_lock(&c->cp_mu);
        while (c->cp_inflight > 0 || c->cp_head != c->cp_tail) {
            pthread_cond_wait(&c->cp_idle_cv, &c->cp_mu);
        }
        pthread_mutex_unlock(&c->cp_mu);
    }
    bool ok = !atomic_load_explicit(&c->rs_fault, memory_order_acquire) &&
              !atomic_load_explicit(&c->ag_fault, memory_order_acquire) &&
              !atomic_load_explicit(&c->cp_fault, memory_order_acquire);
    if (st && st->is_cuda && st->cu.loaded && !st->poisoned) {
        CUstream ss[6] = { c->s_ag_up, c->s_ag_dn, c->s_rs_up, c->s_rs_dn, c->s_cp_up, c->s_cp_dn };
        for (int i = 0; i < 6; ++i) {
            if (ss[i] && st->cu.cuStreamSynchronize && st->cu.cuStreamSynchronize(ss[i]) != CUDA_SUCCESS) {
                st->poisoned = true;
                ok = false;
            }
        }
    }
    return ok;
}

static bool rt_dma_sync_all(RtState *st) {
    bool ok = true;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_dma[i].state == RT_DMA_READY && (!g_dma[i].st || g_dma[i].st == st) &&
            !rt_dma_sync_chan(st, &g_dma[i])) ok = false;
    }
    return ok;
}

/* release_waits: full teardown only (rt_dma_free). A re-prepare keeps the shared control page, so releasing its
 * semaphores there would leave cp_dkv_rdy / cp_dkv_dn pre-satisfied for the next session's GPU waits. */
static void rt_dma_cp_free(RtState *st, RtDmaChan *c, bool release_waits) {
    if (c->cp_thr_started) {
        pthread_mutex_lock(&c->cp_mu);
        atomic_store_explicit(&c->cp_stop, true, memory_order_release);
        pthread_cond_broadcast(&c->cp_cv);
        pthread_cond_broadcast(&c->cp_space_cv);
        pthread_mutex_unlock(&c->cp_mu);
        pthread_join(c->cp_thr, NULL);
        pthread_mutex_destroy(&c->cp_mu);
        pthread_cond_destroy(&c->cp_cv);
        pthread_cond_destroy(&c->cp_space_cv);
        pthread_cond_destroy(&c->cp_idle_cv);
        c->cp_thr_started = false;
    }
    rt_dma_pool_destroy(&c->cp_pool);
    /* Release any GPU streams parked on cp_dkv_* wait values before synchronizing after an abrupt worker stop. */
    if (release_waits && c->map && c->rank >= 0 && c->rank < RT_DMA_MAX_W) {
        RtDmaCtl *ctl = rt_dma_ctl(c);
        __atomic_store_n(&ctl->cp_dkv_rdy[c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
        for (int sl = 0; sl < 2; ++sl) {
            __atomic_store_n(&ctl->cp_dkv_dn[sl][c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
        }
    }
    bool cuda_ok = st && st->is_cuda && st->cu.loaded && !st->poisoned;
    if (cuda_ok && c->s_cp_up) (void)st->cu.cuStreamSynchronize(c->s_cp_up);
    if (cuda_ok && c->s_cp_dn) (void)st->cu.cuStreamSynchronize(c->s_cp_dn);
    if (c->cp_reg && g_osg.cuMemHostUnregister) (void)g_osg.cuMemHostUnregister(c->cp_map);
    c->cp_reg = false;
    if (c->cp_map) munmap(c->cp_map, c->cp_bytes);
    c->cp_map = NULL;
    if (c->cp_linked) shm_unlink(c->cp_shm_name);
    c->cp_linked = false;
    c->cp_state = RT_DMA_NONE;
    c->cp_bytes = c->cp_kv_stride = c->cp_dkv_stride = 0;
}

static void rt_dma_free(RtState *st, RtDmaChan *c) {
    rt_dma_cp_free(st, c, true);
    if (c->rs_thr_started) {
        pthread_mutex_lock(&c->rs_mu);
        atomic_store_explicit(&c->rs_stop, true, memory_order_release);
        pthread_cond_broadcast(&c->rs_cv);
        pthread_cond_broadcast(&c->rs_space_cv);
        pthread_mutex_unlock(&c->rs_mu);
        pthread_join(c->rs_thr, NULL);
        pthread_mutex_destroy(&c->rs_mu);
        pthread_cond_destroy(&c->rs_cv);
        pthread_cond_destroy(&c->rs_space_cv);
        pthread_cond_destroy(&c->rs_idle_cv);
        c->rs_thr_started = false;
    }
    rt_dma_pool_destroy(&c->rs_pool);
    /* Release any GPU streams parked on ag / rs_go_up / rs_go_dn before synchronizing after an abrupt worker stop. */
    if (c->map && c->rank >= 0 && c->rank < RT_DMA_MAX_W) {
        RtDmaCtl *ctl = rt_dma_ctl(c);
        __atomic_store_n(&ctl->ag_up[c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
        __atomic_store_n(&ctl->ag_dn[c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
        __atomic_store_n(&ctl->rs_go_up[c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
        __atomic_store_n(&ctl->rs_go_dn[c->rank], UINT64_MAX / 2u, __ATOMIC_RELEASE);
    }
    bool cuda_ok = st && st->is_cuda && st->cu.loaded && !st->poisoned;
    CUstream *ss[6] = { &c->s_ag_up, &c->s_ag_dn, &c->s_rs_up, &c->s_rs_dn, &c->s_cp_up, &c->s_cp_dn };
    for (int i = 0; i < 6; ++i) {
        if (*ss[i] && cuda_ok) {
            (void)st->cu.cuStreamSynchronize(*ss[i]);
            (void)st->cu.cuStreamDestroy_v2(*ss[i]);
        }
        *ss[i] = NULL;
    }
    if (c->reg && g_osg.cuMemHostUnregister) (void)g_osg.cuMemHostUnregister(c->map);
    c->reg = false;
    if (c->map) munmap(c->map, c->bytes);
    c->map = NULL;
    if (c->linked) shm_unlink(c->shm_name);
    c->linked = false;
    if (c->scratch && cuda_ok && st->cu.cuMemFree_v2) (void)st->cu.cuMemFree_v2(c->scratch);
    c->scratch = 0;
    if (c->stage && g_osg.cuMemFreeHost) (void)g_osg.cuMemFreeHost(c->stage);
    c->stage = NULL;
    memset(c, 0, sizeof(*c));
}

static void rt_dma_group_closing(int pg_id) {
    if (pg_id < 0 || pg_id >= RT_MAX_DIST_GROUPS) return;
    RtDmaChan *c = &g_dma[pg_id];
    RtState *owner = c->st;
    if (owner && (c->state != RT_DMA_NONE || c->map || c->cp_map)) rt_dma_free(owner, c);
}

static void rt_dma_cleanup_all(RtState *st) {
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_dma[i].state != RT_DMA_NONE || g_dma[i].map || g_dma[i].cp_map) {
            rt_dma_free(g_dma[i].st ? g_dma[i].st : st, &g_dma[i]);
        }
    }
}

/* Creates a sized POSIX SHM object and optionally pre-allocates a small header prefix (e.g. control page).
 * Remaining disjoint per-rank ranges are backed via per-rank NUMA-local posix_fallocate before mmap so small
 * /dev/shm returns ENOSPC cleanly (zero SIGBUS) while every rank's buffers sit on its GPU's local NUMA node. */
static bool rt_dma_shm_create_sized(const char *name, size_t bytes, size_t prealloc_head, bool *linked_out) {
    *linked_out = false;
    if (!rt_dma_shm_name_ok(name, "/alien-") || bytes == 0 || bytes > (size_t)INT64_MAX || prealloc_head > bytes)
        return false;
    int flags = O_RDWR | O_CREAT | O_EXCL;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    int fd = shm_open(name, flags, 0600);
    if (fd < 0) return false;
    *linked_out = true;
    struct stat sb;
    bool ok = (fstat(fd, &sb) == 0 && S_ISREG(sb.st_mode) && sb.st_uid == geteuid() &&
               (sb.st_mode & 0077) == 0 && ftruncate(fd, (off_t)bytes) == 0);
    if (ok && prealloc_head > 0) ok = (posix_fallocate(fd, 0, (off_t)prealloc_head) == 0);
    close(fd);
    if (!ok) {
        shm_unlink(name);
        *linked_out = false;
    }
    return ok;
}

static bool rt_dma_ensure_rs_thread(RtDmaChan *c);
static bool rt_dma_ensure_cp_thread(RtDmaChan *c);

static bool rt_dma_setup(RtState *st, RtDistGroup *pg, RtDmaChan *c,
                         char *errcode, char *errbuf, size_t errsz) {
    rt_hr_resolve(st);
    const char *mc_env = getenv("CUDA_DEVICE_MAX_CONNECTIONS");
    bool single_hw_q = (mc_env && *mc_env && atoi(mc_env) <= 1);
    const char *force_dma = getenv("ALIEN_ML_SHM_DMA_FORCE");
    bool skip_nvlink = !(force_dma && strcmp(force_dma, "1") == 0) && rt_os_prefer_p2p(st);
    if (single_hw_q || skip_nvlink || !g_hrg.wait64 || !g_hrg.write64 || !g_osg.cuMemHostRegister || !g_osg.cuMemHostUnregister ||
        !g_osg.cuMemHostGetDevicePointer || !g_osg.cuMemHostAlloc || !g_osg.cuMemFreeHost ||
        pg->world_size < 2 || pg->world_size > RT_DMA_MAX_W) {
        c->state = RT_DMA_FAILED;
        c->gen = g_dist_close_gen[pg->pg_id];
        c->st = st;
        return true;
    }
    if (c->map || c->state != RT_DMA_NONE) rt_dma_free(c->st ? c->st : st, c);
    c->st = st;
    c->W = pg->world_size;
    c->rank = pg->rank;
    c->node = rt_hr_numa_node(st);
    c->gen = g_dist_close_gen[pg->pg_id];
    c->state = RT_DMA_FAILED;
    c->bytes = rt_dma_total_bytes(c->W);

    size_t W = (size_t)c->W;
    if (st->cu.cuMemAlloc_v2(&c->scratch, RT_DMA_REC_BYTES * (W + 1)) != CUDA_SUCCESS ||
        g_osg.cuMemHostAlloc(&c->stage, 2u * RT_DMA_REC_BYTES * (W + 1), 0u) != CUDA_SUCCESS) {
        rt_nccl_abort_comm(pg);
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_OOM");
        snprintf(errbuf, errsz, "SHM DMA setup staging alloc failed");
        uint64_t gen = c->gen;
        rt_dma_free(st, c);
        c->state = RT_DMA_FAILED;
        c->gen = gen;
        c->st = st;
        return false;
    }

    RtDmaRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.magic = RT_DMA_MAGIC;
    rec.rank = pg->rank;
    rec.phase = 1;
    if (pg->rank == 0) {
        static uint32_t ctr;
        snprintf(c->shm_name, sizeof(c->shm_name), "/alien-dma-%d-%d-%" PRIu64 "-%u",
                 (int)getpid(), pg->pg_id, c->gen, ++ctr);
        rec.ok = rt_dma_shm_create_sized(c->shm_name, c->bytes, RT_DMA_CTL_BYTES, &c->linked) ? 1u : 0u;
        snprintf(rec.shm_name, sizeof(rec.shm_name), "%s", c->shm_name);
    } else {
        rec.ok = 1;
    }
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        uint64_t gen = c->gen;
        rt_dma_free(st, c);
        c->state = RT_DMA_FAILED;
        c->gen = gen;
        c->st = st;
        return false;
    }
    const RtDmaRec *all = (const RtDmaRec *)((const uint8_t *)c->stage + RT_DMA_REC_BYTES * (W + 1));
    bool ok1 = rt_dma_all_ok(c, c->W, RT_DMA_MAGIC, 1);
    bool falloc_ok = false;
    if (ok1) {
        char name[64];
        snprintf(name, sizeof(name), "%.*s", (int)(sizeof(all[0].shm_name) - 1), all[0].shm_name);
        int fd = rt_dma_shm_open_verified(name, "/alien-dma-", c->bytes);
        if (fd >= 0) {
            {
                size_t ag_off = rt_dma_ag_off(c->rank, 0);
                size_t ag_len = (size_t)RT_DMA_AG_DEPTH * RT_DMA_AG_CHUNK;
                size_t rs_in_off = rt_dma_rs_in_off(c, c->rank, 0, 0);
                size_t rs_in_len = (size_t)c->W * RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
                size_t rs_out_off = rt_dma_rs_out_off(c, c->rank, 0);
                size_t rs_out_len = (size_t)RT_DMA_RS_DEPTH * RT_DMA_RS_CHUNK;
                size_t ar_sh = (RT_DMA_RS_CHUNK / (size_t)c->W) & ~(size_t)4095u;
                size_t ar_ooff = (size_t)c->rank * ar_sh;
                size_t ar_olen = (c->rank + 1 == c->W) ? (RT_DMA_RS_CHUNK - ar_ooff) : ar_sh;
                rt_hr_numa_place(NULL, 0, c->node);
                rt_hr_numa_mempolicy(c->node);
                bool aok = posix_fallocate(fd, (off_t)ag_off, (off_t)ag_len) == 0 &&
                           posix_fallocate(fd, (off_t)rs_in_off, (off_t)rs_in_len) == 0 &&
                           posix_fallocate(fd, (off_t)rs_out_off, (off_t)rs_out_len) == 0;
                for (unsigned j = 0; aok && j < RT_DMA_RS_DEPTH; ++j) {
                    aok = posix_fallocate(fd, (off_t)(rt_dma_ar_out_off(c, j) + ar_ooff), (off_t)ar_olen) == 0;
                }
                rt_hr_numa_mempolicy(-1);
                if (aok) {
                    void *m = mmap(NULL, c->bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
                    if (m != MAP_FAILED) {
                        c->map = (uint8_t *)m;
                        if (pg->rank == 0) memset(c->map, 0, RT_DMA_CTL_BYTES);
                        memset(c->map + ag_off, 0, ag_len);
                        memset(c->map + rs_in_off, 0, rs_in_len);
                        memset(c->map + rs_out_off, 0, rs_out_len);
                        for (unsigned j = 0; j < RT_DMA_RS_DEPTH; ++j) {
                            memset(c->map + rt_dma_ar_out_off(c, j) + ar_ooff, 0, ar_olen);
                        }
                        falloc_ok = true;
                    }
                }
            }
            close(fd);
        }
    }
    rec.phase = 2;
    rec.ok = ok1 && falloc_ok && c->map != NULL;
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        uint64_t gen = c->gen;
        rt_dma_free(st, c);
        c->state = RT_DMA_FAILED;
        c->gen = gen;
        c->st = st;
        return false;
    }
    bool ok2 = rt_dma_all_ok(c, c->W, RT_DMA_MAGIC, 2);
    bool lok = ok2 && g_osg.cuMemHostRegister(c->map, c->bytes, 0x1u | 0x2u) == CUDA_SUCCESS;
    c->reg = lok;
    lok = lok && g_osg.cuMemHostGetDevicePointer(&c->dev, c->map, 0) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_ag_up, 0x1u) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_ag_dn, 0x1u) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_rs_up, 0x1u) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_rs_dn, 0x1u) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_cp_up, 0x1u) == CUDA_SUCCESS &&
          st->cu.cuStreamCreate(&c->s_cp_dn, 0x1u) == CUDA_SUCCESS &&
          rt_dma_ensure_rs_thread(c);
    rec.phase = 3;
    rec.ok = lok;
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        uint64_t gen = c->gen;
        rt_dma_free(st, c);
        c->state = RT_DMA_FAILED;
        c->gen = gen;
        c->st = st;
        return false;
    }
    if (c->linked) {
        shm_unlink(c->shm_name);
        c->linked = false;
    }
    if (!rt_dma_all_ok(c, c->W, RT_DMA_MAGIC, 3)) {
        uint64_t gen = c->gen;
        rt_dma_free(st, c);
        c->state = RT_DMA_FAILED;
        c->gen = gen;
        c->st = st;
        return true;
    }
    atomic_store_explicit(&c->ag_fault, false, memory_order_relaxed);
    c->ag_gseq = c->rs_gseq = 0;
    for (unsigned j = 0; j < RT_DMA_RS_DEPTH; ++j) {
        c->rs_slot_last[j] = UINT64_MAX;
        c->rs_slot_ar[j] = false;
    }
    /* Pre-release initial RS_DEPTH slots so s_rs_up never stalls on job 0 or across back-to-back jobs. */
    __atomic_store_n(&rt_dma_ctl(c)->rs_go_up[c->rank], RT_DMA_RS_DEPTH, __ATOMIC_RELEASE);
    c->state = RT_DMA_READY;
    return true;
}

static bool rt_dma_ensure_rs_thread(RtDmaChan *c) {
    if (c->rs_thr_started) return true;
    pthread_mutex_init(&c->rs_mu, NULL);
    pthread_cond_init(&c->rs_cv, NULL);
    pthread_cond_init(&c->rs_space_cv, NULL);
    pthread_cond_init(&c->rs_idle_cv, NULL);
    atomic_store_explicit(&c->rs_stop, false, memory_order_relaxed);
    atomic_store_explicit(&c->rs_fault, false, memory_order_relaxed);
    c->rs_head = c->rs_tail = c->rs_inflight = 0;
    rt_dma_pool_init(&c->rs_pool, c->node);
    if (pthread_create(&c->rs_thr, NULL, rt_dma_rs_worker, c) != 0) {
        rt_dma_pool_destroy(&c->rs_pool);
        pthread_mutex_destroy(&c->rs_mu);
        pthread_cond_destroy(&c->rs_cv);
        pthread_cond_destroy(&c->rs_space_cv);
        pthread_cond_destroy(&c->rs_idle_cv);
        return false;
    }
    c->rs_thr_started = true;
    return true;
}

static bool rt_dma_ensure_cp_thread(RtDmaChan *c) {
    if (c->cp_thr_started) return true;
    pthread_mutex_init(&c->cp_mu, NULL);
    pthread_cond_init(&c->cp_cv, NULL);
    pthread_cond_init(&c->cp_space_cv, NULL);
    pthread_cond_init(&c->cp_idle_cv, NULL);
    atomic_store_explicit(&c->cp_stop, false, memory_order_relaxed);
    atomic_store_explicit(&c->cp_fault, false, memory_order_relaxed);
    c->cp_head = c->cp_tail = c->cp_inflight = 0;
    rt_dma_pool_init(&c->cp_pool, c->node);
    if (pthread_create(&c->cp_thr, NULL, rt_dma_cp_worker, c) != 0) {
        rt_dma_pool_destroy(&c->cp_pool);
        pthread_mutex_destroy(&c->cp_mu);
        pthread_cond_destroy(&c->cp_cv);
        pthread_cond_destroy(&c->cp_space_cv);
        pthread_cond_destroy(&c->cp_idle_cv);
        return false;
    }
    c->cp_thr_started = true;
    return true;
}

static bool rt_dma_check_pg_owner(RtState *st, RtDistGroup *pg, const char *verb,
                                  char *errcode, char *errbuf, size_t errsz) {
    if (pg->owner && pg->owner != st) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "%s: pg_id %d belongs to another session", verb, pg->pg_id);
        return false;
    }
    return true;
}

static bool rt_dma_ensure_chan(RtState *st, RtDistGroup *pg, RtDmaChan **out,
                               char *errcode, char *errbuf, size_t errsz) {
    RtDmaChan *c = &g_dma[pg->pg_id];
    if (c->state != RT_DMA_NONE && c->gen == g_dist_close_gen[pg->pg_id] && c->st && c->st != st) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM DMA: pg_id %d belongs to another session", pg->pg_id);
        return false;
    }
    if (c->state == RT_DMA_READY && c->gen == g_dist_close_gen[pg->pg_id]) {
        *out = c;
        return true;
    }
    if (c->state == RT_DMA_FAILED && c->gen == g_dist_close_gen[pg->pg_id]) {
        *out = NULL;
        return true;
    }
    if (!rt_dma_setup(st, pg, c, errcode, errbuf, errsz)) return false;
    *out = (c->state == RT_DMA_READY) ? c : NULL;
    return true;
}

/* -------------------------------------------------------------------------
 * 1. SHM_DMA_AG_ASYNC: Full-Duplex Pipelined Host-SHM DMA AllGather
 * ------------------------------------------------------------------------- */

static bool rt_dma_ag_async(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                            int wait_eid, int done_eid,
                            char *errcode, char *errbuf, size_t errsz) {
    if (!rt_fsdp_check_session(st, errcode, errbuf, errsz)) return false;
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_dma_check_pg_owner(st, pg, "SHM_DMA_AG_ASYNC", errcode, errbuf, errsz)) return false;
    RtSlot *s_in = rt_lookup_handle(st, in_h);
    RtSlot *s_out = rt_lookup_handle(st, out_h);
    if (!s_in || !s_out || !s_in->is_cuda || !s_out->is_cuda) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: stale or non-CUDA handle");
        return false;
    }
    if (!rt_fsdp_check_dtype(s_in, s_out, errcode, errbuf, errsz)) return false;
    int W = pg->world_size;
    int64_t expected_out = 0;
    if (W <= 0 || __builtin_mul_overflow(s_in->numel, (int64_t)W, &expected_out) || s_out->numel != expected_out) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: out.numel must equal in.numel * W");
        return false;
    }
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: requires active NCCL process group");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    if (W == 1 || s_in->nbytes == 0 || (s_in->nbytes & 15u) != 0) {
        return rt_fsdp_ag_async(st, pg_id, in_h, out_h, wait_eid, done_eid, errcode, errbuf, errsz);
    }
    RtDmaChan *c = NULL;
    if (!rt_dma_ensure_chan(st, pg, &c, errcode, errbuf, errsz)) return false;
    if (!c) {
        return rt_fsdp_ag_async(st, pg_id, in_h, out_h, wait_eid, done_eid, errcode, errbuf, errsz);
    }
    if (atomic_load_explicit(&c->ag_fault, memory_order_acquire)) {
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: channel faulted on prior collective");
        return false;
    }

    if (!rt_streams_wait_event_on(st, ss, c->s_ag_up, wait_eid, errcode, errbuf, errsz) ||
        !rt_streams_wait_event_on(st, ss, c->s_ag_dn, wait_eid, errcode, errbuf, errsz)) {
        return false;
    }

    CudaApi *cu = &st->cu;
    size_t sh_b = s_in->nbytes;
    uint64_t nch = (sh_b + RT_DMA_AG_CHUNK - 1u) / RT_DMA_AG_CHUNK;
    uint64_t g0 = c->ag_gseq;
    CUdeviceptr ag_up_base = c->dev + offsetof(RtDmaCtl, ag_up);
    CUdeviceptr ag_dn_base = c->dev + offsetof(RtDmaCtl, ag_dn);

    /* Own shard D2D copy on s_ag_dn (full HBM bandwidth, zero PCIe traffic). */
    if (cu->cuMemcpyDtoDAsync_v2(s_out->dev_ptr + (size_t)c->rank * sh_b, s_in->dev_ptr, sh_b, c->s_ag_dn) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->ag_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: local D2D copy failed");
        return false;
    }

    for (uint64_t k = 0; k < nch; ++k) {
        uint64_t g = g0 + k + 1u;
        uint64_t slot = (g - 1u) % RT_DMA_AG_DEPTH;
        size_t off = (size_t)k * RT_DMA_AG_CHUNK;
        size_t len = (sh_b - off < RT_DMA_AG_CHUNK) ? (sh_b - off) : RT_DMA_AG_CHUNK;
        if (g > RT_DMA_AG_DEPTH) {
            uint64_t prev = g - RT_DMA_AG_DEPTH;
            for (int q = 0; q < W; ++q) {
                if (q != c->rank && g_hrg.wait64(c->s_ag_up, ag_dn_base + (size_t)q * 8u, prev, 0u) != CUDA_SUCCESS) {
                    atomic_store_explicit(&c->ag_fault, true, memory_order_release);
                    strcpy(errcode, "ERR_CUDA");
                    snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: wait64(ag_dn) failed");
                    return false;
                }
            }
        }
        if (cu->cuMemcpyDtoHAsync_v2(c->map + rt_dma_ag_off(c->rank, slot), s_in->dev_ptr + off, len, c->s_ag_up) != CUDA_SUCCESS ||
            g_hrg.write64(c->s_ag_up, ag_up_base + (size_t)c->rank * 8u, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->ag_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: D2H upload failed");
            return false;
        }
        for (int q = 0; q < W; ++q) {
            if (q == c->rank) continue;
            if (g_hrg.wait64(c->s_ag_dn, ag_up_base + (size_t)q * 8u, g, 0u) != CUDA_SUCCESS ||
                cu->cuMemcpyHtoDAsync_v2(s_out->dev_ptr + (size_t)q * sh_b + off,
                                         c->map + rt_dma_ag_off(q, slot), len, c->s_ag_dn) != CUDA_SUCCESS) {
                atomic_store_explicit(&c->ag_fault, true, memory_order_release);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: H2D download failed");
                return false;
            }
        }
        if (g_hrg.write64(c->s_ag_dn, ag_dn_base + (size_t)c->rank * 8u, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->ag_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: write64(ag_dn) failed");
            return false;
        }
    }
    /* Join this rank's own s_ag_up into s_ag_dn before done_eid so callers waiting on done_eid
     * can safely overwrite/free `in` without racing against in-flight local D2H chunks. */
    if (g_hrg.wait64(c->s_ag_dn, ag_up_base + (size_t)c->rank * 8u, g0 + nch, 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->ag_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC: wait64(self ag_up) failed");
        return false;
    }
    c->ag_gseq = g0 + nch;
    return rt_streams_record_event_on(st, ss, c->s_ag_dn, done_eid, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * 2. SHM_DMA_RS_ASYNC: Full-Duplex Host-SHM DMA ReduceScatter-Avg
 *    (Balanced 8/8 D2H + 1/8 BF16/F32 H2D, zero GPU kernel launches!)
 * ------------------------------------------------------------------------- */

static bool rt_dma_rs_async(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                            int wait_eid, int done_eid,
                            char *errcode, char *errbuf, size_t errsz) {
    if (!rt_fsdp_check_session(st, errcode, errbuf, errsz)) return false;
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_dma_check_pg_owner(st, pg, "SHM_DMA_RS_ASYNC", errcode, errbuf, errsz)) return false;
    RtSlot *s_in = rt_lookup_handle(st, in_h);
    RtSlot *s_out = rt_lookup_handle(st, out_h);
    if (!s_in || !s_out || !s_in->is_cuda || !s_out->is_cuda) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: stale or non-CUDA handle");
        return false;
    }
    if (!rt_fsdp_check_dtype(s_in, s_out, errcode, errbuf, errsz)) return false;
    int W = pg->world_size;
    if (W <= 0 || (s_in->numel % (int64_t)W) != 0 || s_out->numel != (s_in->numel / (int64_t)W)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: in.numel must be divisible by W, out.numel == in.numel/W");
        return false;
    }
    if (s_in == s_out) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: input and output must not alias");
        return false;
    }
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: requires active NCCL process group");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    if (W == 1 || s_out->nbytes == 0 || (s_out->nbytes & 15u) != 0) {
        return rt_fsdp_rs_async(st, pg_id, in_h, out_h, wait_eid, done_eid, errcode, errbuf, errsz);
    }
    RtDmaChan *c = NULL;
    if (!rt_dma_ensure_chan(st, pg, &c, errcode, errbuf, errsz)) return false;
    if (!c) {
        return rt_fsdp_rs_async(st, pg_id, in_h, out_h, wait_eid, done_eid, errcode, errbuf, errsz);
    }
    if (atomic_load_explicit(&c->rs_fault, memory_order_acquire) || !c->rs_thr_started) {
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: channel faulted on prior collective");
        return false;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_rs_up, wait_eid, errcode, errbuf, errsz)) return false;

    CudaApi *cu = &st->cu;
    bool bf16 = (s_in->dtype == DT_BF16);
    size_t sh_b = s_out->nbytes;
    uint64_t nch = (sh_b + RT_DMA_RS_CHUNK - 1u) / RT_DMA_RS_CHUNK;
    /* Push job to background AVX-512 reducer BEFORE enqueueing GPU stream ops so rs_thr
     * pre-releases rs_go_up and stays deadlock-free even under compute-sanitizer initcheck
     * (which synchronizes cuMemcpyAsync calls synchronously on the calling thread). */
    pthread_mutex_lock(&c->rs_mu);
    while (!atomic_load_explicit(&c->rs_fault, memory_order_acquire) &&
           !atomic_load_explicit(&c->rs_stop, memory_order_acquire) &&
           c->rs_tail - c->rs_head >= RT_DMA_RS_MAX_JOBS) {
        pthread_cond_wait(&c->rs_space_cv, &c->rs_mu);
    }
    if (atomic_load_explicit(&c->rs_fault, memory_order_acquire) ||
        atomic_load_explicit(&c->rs_stop, memory_order_acquire)) {
        pthread_mutex_unlock(&c->rs_mu);
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: channel faulted while waiting for worker queue");
        return false;
    }
    uint64_t g0 = c->rs_gseq + 1u;
    c->rs_gseq += nch;
    RtDmaRsJob *j = &c->rs_q[c->rs_tail % RT_DMA_RS_MAX_JOBS];
    j->g0 = g0;
    j->n_chunks = nch;
    j->sh_bytes = sh_b;
    j->chunk_bytes = RT_DMA_RS_CHUNK;
    j->ar_mode = 0;
    j->bf16 = bf16;
    j->timeout_ms = pg->timeout_ms > 0 ? (uint64_t)pg->timeout_ms : 60000u;
    c->rs_tail++;
    c->rs_inflight++;
    pthread_cond_signal(&c->rs_cv);
    pthread_mutex_unlock(&c->rs_mu);

    CUdeviceptr dev_go_up = c->dev + offsetof(RtDmaCtl, rs_go_up) + (size_t)c->rank * 8u;
    CUdeviceptr dev_up = c->dev + offsetof(RtDmaCtl, rs_up) + (size_t)c->rank * 8u;
    CUdeviceptr dev_go_dn = c->dev + offsetof(RtDmaCtl, rs_go_dn) + (size_t)c->rank * 8u;
    CUdeviceptr dev_dn = c->dev + offsetof(RtDmaCtl, rs_dn) + (size_t)c->rank * 8u;

    for (uint64_t k = 0; k < nch; ++k) {
        uint64_t g = g0 + k;
        uint64_t slot = (g - 1u) % RT_DMA_RS_DEPTH;
        size_t off = (size_t)k * RT_DMA_RS_CHUNK;
        size_t len = (sh_b - off < RT_DMA_RS_CHUNK) ? (sh_b - off) : RT_DMA_RS_CHUNK;

        if (g_hrg.wait64(c->s_rs_up, dev_go_up, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: wait64(rs_go_up) failed");
            return false;
        }
        for (int q = 0; q < W; ++q) {
            if (cu->cuMemcpyDtoHAsync_v2(c->map + rt_dma_rs_in_off(c, q, c->rank, slot),
                                         s_in->dev_ptr + (size_t)q * sh_b + off, len, c->s_rs_up) != CUDA_SUCCESS) {
                atomic_store_explicit(&c->rs_fault, true, memory_order_release);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: D2H failed");
                return false;
            }
        }
        if (g_hrg.write64(c->s_rs_up, dev_up, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: write64(rs_up) failed");
            return false;
        }

        /* Single direct H2D of the 1/W reduced shard in native dtype (zero GPU finalize kernel!). */
        if (g_hrg.wait64(c->s_rs_dn, dev_go_dn, g, 0u) != CUDA_SUCCESS ||
            cu->cuMemcpyHtoDAsync_v2(s_out->dev_ptr + off, c->map + rt_dma_rs_out_off(c, c->rank, slot),
                                     len, c->s_rs_dn) != CUDA_SUCCESS ||
            g_hrg.write64(c->s_rs_dn, dev_dn, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC: H2D download failed");
            return false;
        }
    }
    return rt_streams_record_event_on(st, ss, c->s_rs_dn, done_eid, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * 2b. SHM_DMA_AR_ASYNC: Non-Blocking Full-Duplex Host-SHM DMA AllReduce (sum/mean)
 *     Moves exact minimum 1.0x S D2H + 1.0x S H2D in full duplex with zero SM contention,
 *     deterministic rank-order 0..W-1 FP32 AVX-512 reduction, and clean NCCL fallback.
 * ------------------------------------------------------------------------- */

static size_t rt_dma_ar_chunk(size_t bytes) {
    if (bytes <= (512u << 10)) return 128u << 10;
    if (bytes <= (4u << 20)) return 256u << 10;
    if (bytes <= (16u << 20)) return 512u << 10;
    return RT_DMA_RS_CHUNK;
}

static bool rt_dma_ar_async(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                            const char *op_str, bool has_slice, int64_t elem_off, int64_t slice_numel,
                            int wait_eid, int done_eid,
                            char *errcode, char *errbuf, size_t errsz) {
    if (st && st->is_cuda && st->cu.is_capturing) {
        strcpy(errcode, "ERR_CAPTURE");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC cannot run during CUDA Graph capture");
        return false;
    }
    if (!rt_fsdp_check_session(st, errcode, errbuf, errsz)) return false;
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_dma_check_pg_owner(st, pg, "SHM_DMA_AR_ASYNC", errcode, errbuf, errsz)) return false;
    RtSlot *s_in = rt_lookup_handle(st, in_h);
    RtSlot *s_out = rt_lookup_handle(st, out_h);
    if (!s_in || !s_out || !s_in->is_cuda || !s_out->is_cuda) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: stale or non-CUDA handle");
        return false;
    }
    if (!rt_fsdp_check_dtype(s_in, s_out, errcode, errbuf, errsz)) return false;
    int ar_mode = 0;
    if (strcmp(op_str, "sum") == 0) ar_mode = 1;
    else if (strcmp(op_str, "mean") == 0) ar_mode = 2;
    else {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: op must be sum or mean");
        return false;
    }
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: requires active NCCL process group");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    if (!has_slice) {
        if (s_in->numel != s_out->numel) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: in/out numel mismatch");
            return false;
        }
        elem_off = 0;
        slice_numel = s_in->numel;
    }
    if (elem_off < 0 || slice_numel < 0 || elem_off > s_in->numel || slice_numel > s_in->numel - elem_off ||
        elem_off > s_out->numel || slice_numel > s_out->numel - elem_off) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: slice range out of bounds");
        return false;
    }
    size_t esz = (s_in->dtype == DT_BF16) ? 2u : 4u;
    size_t byte_off = (size_t)elem_off * esz;
    size_t bytes = (size_t)slice_numel * esz;
    int W = pg->world_size;

    /* Helper fallback to NCCL async on comm lane (for NVLink, W==1, small/unaligned tensors, or single HW queue). */
    RtDmaChan *c = NULL;
    bool use_dma = (W >= 2 && bytes >= (256u << 10) && (bytes & 15u) == 0);
    if (use_dma) {
        if (!rt_dma_ensure_chan(st, pg, &c, errcode, errbuf, errsz)) return false;
        if (!c) use_dma = false;
    }
    if (!use_dma) {
        if (elem_off == 0 && slice_numel == s_in->numel && s_in->numel == s_out->numel) {
            return rt_streams_nccl_async_op(st, 1, pg_id, in_h, out_h, op_str, 0,
                                            wait_eid, done_eid, errcode, errbuf, errsz);
        }
        if (!rt_streams_ensure_lane(st, ss, pg_id, errcode, errbuf, errsz)) return false;
        CUstream lane_s = ss->lanes[pg_id].stream;
        if (!rt_streams_wait_event_on(st, ss, lane_s, wait_eid, errcode, errbuf, errsz)) return false;
        ncclDataType_t ndt = (s_in->dtype == DT_BF16) ? ncclBfloat16 : ncclFloat32;
        ncclRedOp_t nop = (ar_mode == 2) ? ncclAvg : ncclSum;
        if (slice_numel > 0) {
            const void *sb = (const void *)(uintptr_t)(s_in->dev_ptr + byte_off);
            void *rb = (void *)(uintptr_t)(s_out->dev_ptr + byte_off);
            if (!rt_dist_nccl_launch_on_stream(pg, 1, sb, rb, (size_t)slice_numel, ndt, nop, 0,
                                               lane_s, errcode, errbuf, errsz)) {
                return false;
            }
        }
        ss->comm_seq++;
        ss->lanes[pg_id].seq++;
        return rt_streams_record_event_on(st, ss, lane_s, done_eid, errcode, errbuf, errsz);
    }

    if (atomic_load_explicit(&c->rs_fault, memory_order_acquire) || !c->rs_thr_started) {
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: channel faulted on prior collective");
        return false;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_rs_up, wait_eid, errcode, errbuf, errsz)) return false;

    CudaApi *cu = &st->cu;
    bool bf16 = (s_in->dtype == DT_BF16);
    size_t chsz = rt_dma_ar_chunk(bytes);
    uint64_t nch = (bytes + chsz - 1u) / chsz;
    pthread_mutex_lock(&c->rs_mu);
    while (!atomic_load_explicit(&c->rs_fault, memory_order_acquire) &&
           !atomic_load_explicit(&c->rs_stop, memory_order_acquire) &&
           c->rs_tail - c->rs_head >= RT_DMA_RS_MAX_JOBS) {
        pthread_cond_wait(&c->rs_space_cv, &c->rs_mu);
    }
    if (atomic_load_explicit(&c->rs_fault, memory_order_acquire) ||
        atomic_load_explicit(&c->rs_stop, memory_order_acquire)) {
        pthread_mutex_unlock(&c->rs_mu);
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: channel faulted while waiting for worker queue");
        return false;
    }
    uint64_t g0 = c->rs_gseq + 1u;
    c->rs_gseq += nch;
    RtDmaRsJob *j = &c->rs_q[c->rs_tail % RT_DMA_RS_MAX_JOBS];
    j->g0 = g0;
    j->n_chunks = nch;
    j->sh_bytes = bytes;
    j->chunk_bytes = chsz;
    j->ar_mode = ar_mode;
    j->bf16 = bf16;
    j->timeout_ms = pg->timeout_ms > 0 ? (uint64_t)pg->timeout_ms : 60000u;
    c->rs_tail++;
    c->rs_inflight++;
    pthread_cond_signal(&c->rs_cv);
    pthread_mutex_unlock(&c->rs_mu);

    CUdeviceptr dev_go_up = c->dev + offsetof(RtDmaCtl, rs_go_up) + (size_t)c->rank * 8u;
    CUdeviceptr dev_up = c->dev + offsetof(RtDmaCtl, rs_up) + (size_t)c->rank * 8u;
    CUdeviceptr dev_go_dn = c->dev + offsetof(RtDmaCtl, rs_go_dn) + (size_t)c->rank * 8u;
    CUdeviceptr dev_dn = c->dev + offsetof(RtDmaCtl, rs_dn) + (size_t)c->rank * 8u;

    for (uint64_t k = 0; k < nch; ++k) {
        uint64_t g = g0 + k;
        uint64_t slot = (g - 1u) % RT_DMA_RS_DEPTH;
        size_t off = (size_t)k * chsz;
        size_t len = (bytes - off < chsz) ? (bytes - off) : chsz;

        if (g_hrg.wait64(c->s_rs_up, dev_go_up, g, 0u) != CUDA_SUCCESS ||
            cu->cuMemcpyDtoHAsync_v2(c->map + rt_dma_rs_in_off(c, c->rank, c->rank, slot),
                                     s_in->dev_ptr + byte_off + off, len, c->s_rs_up) != CUDA_SUCCESS ||
            g_hrg.write64(c->s_rs_up, dev_up, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: D2H upload failed");
            return false;
        }
        if (g_hrg.wait64(c->s_rs_dn, dev_go_dn, g, 0u) != CUDA_SUCCESS ||
            cu->cuMemcpyHtoDAsync_v2(s_out->dev_ptr + byte_off + off,
                                     c->map + rt_dma_ar_out_off(c, slot), len, c->s_rs_dn) != CUDA_SUCCESS ||
            g_hrg.write64(c->s_rs_dn, dev_dn, g, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->rs_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC: H2D download failed");
            return false;
        }
    }
    return rt_streams_record_event_on(st, ss, c->s_rs_dn, done_eid, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * 3. Direct Host-SHM Context-Parallel KV Broadcast & dK/dV Reduction
 * ------------------------------------------------------------------------- */

static bool rt_dma_cp_prepare(RtState *st, int pg_id, size_t kv_bytes, size_t dkv_bytes,
                              int *ready_out, char *errcode, char *errbuf, size_t errsz) {
    *ready_out = 0;
    if (!rt_fsdp_check_session(st, errcode, errbuf, errsz)) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg || !pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_PREPARE requires active NCCL process group");
        return false;
    }
    if (!rt_dma_check_pg_owner(st, pg, "SHM_CP_PREPARE", errcode, errbuf, errsz)) return false;
    if (pg->world_size < 2 || pg->world_size > RT_DMA_MAX_W) return true;
    RtDmaChan *c = NULL;
    if (!rt_dma_ensure_chan(st, pg, &c, errcode, errbuf, errsz)) return false;
    if (!c) return true;

    if (kv_bytes > SIZE_MAX - 4095u || dkv_bytes > SIZE_MAX - 4095u) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_PREPARE: byte size overflow");
        return false;
    }
    size_t kv_st = (kv_bytes + 4095u) & ~(size_t)4095u;
    size_t dkv_st = (dkv_bytes + 4095u) & ~(size_t)4095u;
    if (kv_st < 4096u) kv_st = 4096u;
    if (dkv_st < 4096u) dkv_st = 4096u;
    size_t W = (size_t)c->W;
    size_t kv_tot = 0, dkv_tot = 0, total = 0;
    if (__builtin_mul_overflow(W * 2u, kv_st, &kv_tot) ||
        __builtin_mul_overflow(W * 3u, dkv_st, &dkv_tot) ||
        __builtin_add_overflow(kv_tot, dkv_tot, &total) ||
        total > (1ull << 36) || total > (size_t)INT64_MAX) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_PREPARE: total SHM size overflow");
        return false;
    }
    if (atomic_load_explicit(&c->cp_fault, memory_order_acquire)) {
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_CP_PREPARE: channel faulted on prior collective");
        return false;
    }
    if (c->cp_state == RT_DMA_READY && c->cp_kv_stride >= kv_st && c->cp_dkv_stride >= dkv_st) {
        *ready_out = 1;
        return true;
    }
    if (!rt_dma_sync_chan(st, c)) {
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_CP_PREPARE: channel sync failed before re-prepare");
        return false;
    }
    rt_dma_cp_free(st, c, false);

    c->cp_kv_stride = kv_st;
    c->cp_dkv_stride = dkv_st;
    c->cp_bytes = total;

    RtDmaRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.magic = RT_DMA_CP_MAGIC;
    rec.rank = c->rank;
    rec.phase = 1;
    rec.aux0 = kv_st;
    rec.aux1 = dkv_st;
    if (c->rank == 0) {
        static uint32_t cctr;
        snprintf(c->cp_shm_name, sizeof(c->cp_shm_name), "/alien-cp-%d-%d-%" PRIu64 "-%u",
                 (int)getpid(), pg_id, c->gen, ++cctr);
        rec.ok = rt_dma_shm_create_sized(c->cp_shm_name, total, 0u, &c->cp_linked) ? 1u : 0u;
        snprintf(rec.shm_name, sizeof(rec.shm_name), "%s", c->cp_shm_name);
    } else {
        rec.ok = 1;
    }
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        rt_dma_cp_free(st, c, false);
        c->cp_state = RT_DMA_FAILED;
        return false;
    }
    const RtDmaRec *all = (const RtDmaRec *)((const uint8_t *)c->stage + RT_DMA_REC_BYTES * (W + 1));
    bool ok1 = rt_dma_all_ok(c, c->W, RT_DMA_CP_MAGIC, 1);
    for (int j = 0; ok1 && j < c->W; ++j) {
        if (all[j].aux0 != kv_st || all[j].aux1 != dkv_st) ok1 = false;
    }
    bool falloc_ok = false;
    if (ok1) {
        char name[64];
        snprintf(name, sizeof(name), "%.*s", (int)(sizeof(all[0].shm_name) - 1), all[0].shm_name);
        int fd = rt_dma_shm_open_verified(name, "/alien-cp-", total);
        if (fd >= 0) {
            {
                size_t kv_off = rt_dma_cp_kv_off(c, c->rank, 0);
                size_t dkv_in_off = rt_dma_cp_dkv_in_off(c, c->rank, 0);
                size_t dkv_acc_off = rt_dma_cp_dkv_acc_off(c, c->rank);
                rt_hr_numa_place(NULL, 0, c->node);
                rt_hr_numa_mempolicy(c->node);
                bool aok = posix_fallocate(fd, (off_t)kv_off, (off_t)(2u * kv_st)) == 0 &&
                           posix_fallocate(fd, (off_t)dkv_in_off, (off_t)(2u * dkv_st)) == 0 &&
                           posix_fallocate(fd, (off_t)dkv_acc_off, (off_t)dkv_st) == 0;
                rt_hr_numa_mempolicy(-1);
                if (aok) {
                    void *m = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
                    if (m != MAP_FAILED) {
                        c->cp_map = (uint8_t *)m;
                        memset(c->cp_map + kv_off, 0, 2u * kv_st);
                        memset(c->cp_map + dkv_in_off, 0, 2u * dkv_st);
                        memset(c->cp_map + dkv_acc_off, 0, dkv_st);
                        falloc_ok = true;
                    }
                }
            }
            close(fd);
        }
    }
    rec.phase = 2;
    rec.ok = ok1 && falloc_ok && c->cp_map != NULL;
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        rt_dma_cp_free(st, c, false);
        c->cp_state = RT_DMA_FAILED;
        return false;
    }
    bool ok2 = rt_dma_all_ok(c, c->W, RT_DMA_CP_MAGIC, 2);
    bool lok = ok2 && g_osg.cuMemHostRegister(c->cp_map, total, 0x1u) == CUDA_SUCCESS;
    c->cp_reg = lok;
    lok = lok && rt_dma_ensure_cp_thread(c);
    rec.phase = 3;
    rec.ok = lok;
    if (!rt_dma_allgather_rec(st, pg, c, &rec, errcode, errbuf, errsz)) {
        rt_dma_cp_free(st, c, false);
        c->cp_state = RT_DMA_FAILED;
        return false;
    }
    if (c->cp_linked) {
        shm_unlink(c->cp_shm_name);
        c->cp_linked = false;
    }
    if (!rt_dma_all_ok(c, c->W, RT_DMA_CP_MAGIC, 3)) {
        rt_dma_cp_free(st, c, false);
        c->cp_state = RT_DMA_FAILED;
        return true;
    }
    c->cp_state = RT_DMA_READY;
    *ready_out = 1;
    return true;
}

/* Validates session, live process group ownership, generation, readiness, and fault state for SHM_CP_* verbs. */
static RtDmaChan *rt_dma_get_cp_chan(RtState *st, int pg_id, const char *verb, RtDistGroup **pg_out,
                                     char *errcode, char *errbuf, size_t errsz) {
    if (!rt_fsdp_check_session(st, errcode, errbuf, errsz)) return NULL;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return NULL;
    if (!rt_dma_check_pg_owner(st, pg, verb, errcode, errbuf, errsz)) return NULL;
    RtDmaChan *c = &g_dma[pg_id];
    if (c->state != RT_DMA_READY || c->cp_state != RT_DMA_READY ||
        c->gen != g_dist_close_gen[pg_id] || c->st != st) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "%s: channel not prepared", verb);
        return NULL;
    }
    if (atomic_load_explicit(&c->cp_fault, memory_order_acquire)) {
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "%s: channel faulted on prior collective", verb);
        return NULL;
    }
    if (pg_out) *pg_out = pg;
    return c;
}

static bool rt_dma_cp_kv_put(RtState *st, int pg_id, int slot, int wait_eid, int done_eid,
                             int n, const uint64_t *hs, char *errcode, char *errbuf, size_t errsz) {
    if (slot < 0 || slot > 1 || n < 1 || n > 4) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_KV_PUT: bad slot or tensor count");
        return false;
    }
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_KV_PUT", NULL, errcode, errbuf, errsz);
    if (!c) return false;
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;

    RtSlot *slots[4] = {0};
    size_t chk_off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = rt_lookup_handle(st, hs[i]);
        if (!s || !s->is_cuda || s->nbytes > c->cp_kv_stride - chk_off) {
            strcpy(errcode, s ? "ERR_INVALID_ARG" : "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "SHM_CP_KV_PUT: bad tensor slot %d", i);
            return false;
        }
        slots[i] = s;
        chk_off += s->nbytes;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_cp_up, wait_eid, errcode, errbuf, errsz)) return false;

    uint64_t next_gen = c->cp_kv_gen[slot] + 1u;
    CUdeviceptr kv_dn_base = c->dev + offsetof(RtDmaCtl, cp_kv_dn) + (size_t)slot * 8u * 8u;
    CUdeviceptr kv_up_mine = c->dev + offsetof(RtDmaCtl, cp_kv_up) + ((size_t)slot * 8u + (size_t)c->rank) * 8u;
    if (next_gen > 1u) {
        for (int q = 0; q < c->W; ++q) {
            if (q != c->rank && g_hrg.wait64(c->s_cp_up, kv_dn_base + (size_t)q * 8u, next_gen - 1u, 0u) != CUDA_SUCCESS) {
                atomic_store_explicit(&c->cp_fault, true, memory_order_release);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "SHM_CP_KV_PUT: wait64(cp_kv_dn) failed");
                return false;
            }
        }
    }
    uint8_t *dst = c->cp_map + rt_dma_cp_kv_off(c, c->rank, slot);
    size_t off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = slots[i];
        if (st->cu.cuMemcpyDtoHAsync_v2(dst + off, s->dev_ptr, s->nbytes, c->s_cp_up) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_CP_KV_PUT: D2H failed");
            return false;
        }
        off += s->nbytes;
    }
    if (g_hrg.write64(c->s_cp_up, kv_up_mine, next_gen, 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_KV_PUT: write64 failed");
        return false;
    }
    c->cp_kv_gen[slot] = next_gen;
    return rt_streams_record_event_on(st, ss, c->s_cp_up, done_eid, errcode, errbuf, errsz);
}

static bool rt_dma_cp_kv_get(RtState *st, int pg_id, int src, int slot, int wait_eid, int done_eid,
                             int n, const uint64_t *hs, char *errcode, char *errbuf, size_t errsz) {
    if (slot < 0 || slot > 1 || n < 1 || n > 4) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_KV_GET: bad slot or tensor count");
        return false;
    }
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_KV_GET", NULL, errcode, errbuf, errsz);
    if (!c) return false;
    if (src < 0 || src >= c->W || c->cp_kv_gen[slot] == 0) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_KV_GET: bad src rank or missing KV put");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;

    RtSlot *slots[4] = {0};
    size_t chk_off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = rt_lookup_handle(st, hs[i]);
        if (!s || !s->is_cuda || s->nbytes > c->cp_kv_stride - chk_off) {
            strcpy(errcode, s ? "ERR_INVALID_ARG" : "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "SHM_CP_KV_GET: bad tensor slot %d", i);
            return false;
        }
        slots[i] = s;
        chk_off += s->nbytes;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_cp_dn, wait_eid, errcode, errbuf, errsz)) return false;

    CUdeviceptr kv_up_src = c->dev + offsetof(RtDmaCtl, cp_kv_up) + ((size_t)slot * 8u + (size_t)src) * 8u;
    if (g_hrg.wait64(c->s_cp_dn, kv_up_src, c->cp_kv_gen[slot], 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_KV_GET: wait64(cp_kv_up) failed");
        return false;
    }
    const uint8_t *base = c->cp_map + rt_dma_cp_kv_off(c, src, slot);
    size_t off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = slots[i];
        if (st->cu.cuMemcpyHtoDAsync_v2(s->dev_ptr, base + off, s->nbytes, c->s_cp_dn) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_CP_KV_GET: H2D failed");
            return false;
        }
        off += s->nbytes;
    }
    return rt_streams_record_event_on(st, ss, c->s_cp_dn, done_eid, errcode, errbuf, errsz);
}

static bool rt_dma_cp_kv_done(RtState *st, int pg_id, int slot, char *errcode, char *errbuf, size_t errsz) {
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_KV_DONE", NULL, errcode, errbuf, errsz);
    if (!c) return false;
    if (slot < 0 || slot > 1 || c->cp_kv_gen[slot] == 0) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_KV_DONE: invalid slot or missing KV put");
        return false;
    }
    CUdeviceptr kv_dn_mine = c->dev + offsetof(RtDmaCtl, cp_kv_dn) + ((size_t)slot * 8u + (size_t)c->rank) * 8u;
    if (g_hrg.write64(c->s_cp_dn, kv_dn_mine, c->cp_kv_gen[slot], 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_KV_DONE: write64 failed");
        return false;
    }
    return true;
}

static bool rt_dma_cp_dkv_start(RtState *st, int pg_id, int n_steps, size_t unit_elems,
                                char *errcode, char *errbuf, size_t errsz) {
    RtDistGroup *pg = NULL;
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_DKV_START", &pg, errcode, errbuf, errsz);
    if (!c) return false;
    size_t need_bytes = 0;
    if (!c->cp_thr_started || n_steps < 1 || n_steps >= c->W || unit_elems == 0 ||
        __builtin_mul_overflow(unit_elems, 4u * sizeof(float), &need_bytes) ||
        need_bytes > c->cp_dkv_stride) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_DKV_START: invalid channel or shape");
        return false;
    }
    pthread_mutex_lock(&c->cp_mu);
    while (!atomic_load_explicit(&c->cp_fault, memory_order_acquire) &&
           !atomic_load_explicit(&c->cp_stop, memory_order_acquire) &&
           c->cp_tail - c->cp_head >= RT_DMA_CP_MAX_JOBS) {
        pthread_cond_wait(&c->cp_space_cv, &c->cp_mu);
    }
    if (atomic_load_explicit(&c->cp_fault, memory_order_acquire) ||
        atomic_load_explicit(&c->cp_stop, memory_order_acquire)) {
        pthread_mutex_unlock(&c->cp_mu);
        rt_dist_abort_group(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "SHM_CP_DKV_START: channel faulted while waiting for worker queue");
        return false;
    }
    uint64_t next_gen = c->cp_dkv_job_gen + 1u;
    uint64_t base_seq = c->cp_dkv_seq;
    c->cp_dkv_job_gen = next_gen;
    RtDmaCpJob *j = &c->cp_q[c->cp_tail % RT_DMA_CP_MAX_JOBS];
    j->gen = next_gen;
    j->n_steps = n_steps;
    j->unit_elems = unit_elems;
    j->base_step_seq = base_seq;
    j->timeout_ms = pg->timeout_ms > 0 ? (uint64_t)pg->timeout_ms : 60000u;
    c->cp_tail++;
    c->cp_inflight++;
    pthread_cond_signal(&c->cp_cv);
    pthread_mutex_unlock(&c->cp_mu);
    return true;
}

static bool rt_dma_cp_dkv_put(RtState *st, int pg_id, int dst, int step, int wait_eid, int done_eid,
                              int n, const uint64_t *hs, char *errcode, char *errbuf, size_t errsz) {
    if (n != 2 && n != 4) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: n must be 2 or 4");
        return false;
    }
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_DKV_PUT", NULL, errcode, errbuf, errsz);
    if (!c) return false;
    if (dst < 0 || dst >= c->W || dst == c->rank || step < 1 || step >= c->W ||
        (c->rank < dst && n != 4)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: invalid dst/step/count");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;

    RtSlot *slots[4] = {0};
    size_t chk_off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = rt_lookup_handle(st, hs[i]);
        if (!s || !s->is_cuda || s->dtype != DT_F32 || s->nbytes > c->cp_dkv_stride - chk_off) {
            strcpy(errcode, s ? "ERR_INVALID_ARG" : "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: bad f32 slot %d", i);
            return false;
        }
        slots[i] = s;
        chk_off += s->nbytes;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_cp_up, wait_eid, errcode, errbuf, errsz)) return false;

    uint64_t seq = c->cp_dkv_seq + 1u;
    int slot = (int)(seq & 1u);
    CUdeviceptr dn_dst = c->dev + offsetof(RtDmaCtl, cp_dkv_dn) + ((size_t)slot * 8u + (size_t)dst) * 8u;
    CUdeviceptr up_dst = c->dev + offsetof(RtDmaCtl, cp_dkv_up) + ((size_t)slot * 8u + (size_t)dst) * 8u;
    if (seq > 2u) {
        if (g_hrg.wait64(c->s_cp_up, dn_dst, seq - 2u, 0u) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: wait64(cp_dkv_dn) failed");
            return false;
        }
    }
    uint8_t *base = c->cp_map + rt_dma_cp_dkv_in_off(c, dst, slot);
    size_t off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = slots[i];
        if (st->cu.cuMemcpyDtoHAsync_v2(base + off, s->dev_ptr, s->nbytes, c->s_cp_up) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: D2H failed");
            return false;
        }
        off += s->nbytes;
    }
    if (g_hrg.write64(c->s_cp_up, up_dst, seq, 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_DKV_PUT: write64 failed");
        return false;
    }
    c->cp_dkv_seq = seq;
    return rt_streams_record_event_on(st, ss, c->s_cp_up, done_eid, errcode, errbuf, errsz);
}

static bool rt_dma_cp_dkv_get(RtState *st, int pg_id, int wait_eid, int done_eid, int n, const uint64_t *hs,
                              char *errcode, char *errbuf, size_t errsz) {
    if (n != 2 && n != 4) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_DKV_GET: n must be 2 or 4");
        return false;
    }
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDmaChan *c = rt_dma_get_cp_chan(st, pg_id, "SHM_CP_DKV_GET", NULL, errcode, errbuf, errsz);
    if (!c) return false;
    if (c->cp_dkv_job_gen == 0) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "SHM_CP_DKV_GET: missing DKV start");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;

    RtSlot *slots[4] = {0};
    size_t chk_off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = rt_lookup_handle(st, hs[i]);
        if (!s || !s->is_cuda || s->dtype != DT_F32 || s->nbytes > c->cp_dkv_stride - chk_off) {
            strcpy(errcode, s ? "ERR_INVALID_ARG" : "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "SHM_CP_DKV_GET: bad f32 slot %d", i);
            return false;
        }
        slots[i] = s;
        chk_off += s->nbytes;
    }
    if (!rt_streams_wait_event_on(st, ss, c->s_cp_dn, wait_eid, errcode, errbuf, errsz)) return false;

    CUdeviceptr rdy_mine = c->dev + offsetof(RtDmaCtl, cp_dkv_rdy) + (size_t)c->rank * 8u;
    if (g_hrg.wait64(c->s_cp_dn, rdy_mine, c->cp_dkv_job_gen, 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_DKV_GET: wait64(cp_dkv_rdy) failed");
        return false;
    }
    const uint8_t *base = c->cp_map + rt_dma_cp_dkv_acc_off(c, c->rank);
    size_t off = 0;
    for (int i = 0; i < n; ++i) {
        RtSlot *s = slots[i];
        if (st->cu.cuMemcpyHtoDAsync_v2(s->dev_ptr, base + off, s->nbytes, c->s_cp_dn) != CUDA_SUCCESS) {
            atomic_store_explicit(&c->cp_fault, true, memory_order_release);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "SHM_CP_DKV_GET: H2D failed");
            return false;
        }
        off += s->nbytes;
    }
    CUdeviceptr get_dn_mine = c->dev + offsetof(RtDmaCtl, cp_dkv_get_dn) + (size_t)c->rank * 8u;
    if (g_hrg.write64(c->s_cp_dn, get_dn_mine, c->cp_dkv_job_gen, 0u) != CUDA_SUCCESS) {
        atomic_store_explicit(&c->cp_fault, true, memory_order_release);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "SHM_CP_DKV_GET: write64(cp_dkv_get_dn) failed");
        return false;
    }
    return rt_streams_record_event_on(st, ss, c->s_cp_dn, done_eid, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * RPC Dispatcher: Returns 1 = OK, -1 = ERROR, 0 = unknown verb
 * ------------------------------------------------------------------------- */

static int rt_dma_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                               char *payload, size_t payload_sz,
                               char *errcode, char *errbuf, size_t errsz) {
    payload[0] = '\0';
    if (strcmp(verb, "SHM_DMA_AG_ASYNC") == 0) {
        int pg_id = 0, we = 0, de = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 8 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_u64(toks[4], &in_h) ||
            !rt_parse_u64(toks[5], &out_h) || !rt_parse_int(toks[6], &we) || !rt_parse_int(toks[7], &de)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_DMA_AG_ASYNC expects pg in_h out_h wait_eid done_eid");
            return -1;
        }
        return rt_dma_ag_async(st, pg_id, in_h, out_h, we, de, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_DMA_RS_ASYNC") == 0) {
        int pg_id = 0, we = 0, de = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 8 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_u64(toks[4], &in_h) ||
            !rt_parse_u64(toks[5], &out_h) || !rt_parse_int(toks[6], &we) || !rt_parse_int(toks[7], &de)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_DMA_RS_ASYNC expects pg in_h out_h wait_eid done_eid");
            return -1;
        }
        return rt_dma_rs_async(st, pg_id, in_h, out_h, we, de, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_DMA_AR_ASYNC") == 0) {
        int pg_id = 0, we = 0, de = 0;
        uint64_t in_h = 0, out_h = 0;
        bool has_slice = false;
        int64_t elem_off = 0, slice_numel = 0;
        if (ntoks == 9) {
            if (!rt_parse_int(toks[3], &pg_id) || !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
                !rt_parse_int(toks[7], &we) || !rt_parse_int(toks[8], &de)) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC expects pg in_h out_h op wait_eid done_eid [elem_off numel]");
                return -1;
            }
        } else if (ntoks == 11) {
            has_slice = true;
            if (!rt_parse_int(toks[3], &pg_id) || !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
                !rt_parse_int(toks[7], &we) || !rt_parse_int(toks[8], &de) ||
                !rt_parse_i64(toks[9], &elem_off) || !rt_parse_i64(toks[10], &slice_numel)) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC expects pg in_h out_h op wait_eid done_eid [elem_off numel]");
                return -1;
            }
        } else {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_DMA_AR_ASYNC expects pg in_h out_h op wait_eid done_eid [elem_off numel]");
            return -1;
        }
        return rt_dma_ar_async(st, pg_id, in_h, out_h, toks[6], has_slice, elem_off, slice_numel, we, de,
                               errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_DMA_SYNC") == 0) {
        int pg_id = 0;
        if (st && st->is_cuda && st->cu.is_capturing) {
            strcpy(errcode, "ERR_CAPTURE");
            snprintf(errbuf, errsz, "SHM_DMA_SYNC cannot run during CUDA Graph capture");
            return -1;
        }
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id) || pg_id < 0 || pg_id >= RT_MAX_DIST_GROUPS) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_DMA_SYNC expects pg_id");
            return -1;
        }
        if ((g_dma[pg_id].st && g_dma[pg_id].st != st) ||
            (g_dist_groups[pg_id].active && g_dist_groups[pg_id].owner && g_dist_groups[pg_id].owner != st)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "SHM_DMA_SYNC: pg_id %d belongs to another session", pg_id);
            return -1;
        }
        if (!rt_dma_sync_chan(st, &g_dma[pg_id])) {
            strcpy(errcode, "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "SHM_DMA_SYNC detected peer fault or CUDA stream error");
            return -1;
        }
        return 1;
    }
    if (strncmp(verb, "SHM_CP_", 7) == 0 && st && st->is_cuda && st->cu.is_capturing) {
        strcpy(errcode, "ERR_CAPTURE");
        snprintf(errbuf, errsz, "%s cannot run during CUDA Graph capture", verb);
        return -1;
    }
    if (strcmp(verb, "SHM_CP_PREPARE") == 0) {
        int pg_id = 0, ready = 0;
        uint64_t kv_b = 0, dkv_b = 0;
        if (ntoks != 6 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_u64(toks[4], &kv_b) ||
            !rt_parse_u64(toks[5], &dkv_b)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_PREPARE expects pg kv_bytes dkv_bytes");
            return -1;
        }
        if (!rt_dma_cp_prepare(st, pg_id, (size_t)kv_b, (size_t)dkv_b, &ready, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "%d", ready);
        return 1;
    }
    if (strcmp(verb, "SHM_CP_KV_PUT") == 0) {
        int pg_id = 0, slot = 0, we = 0, de = 0, n = 0;
        uint64_t hs[4] = {0};
        if (ntoks < 9 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &slot) ||
            !rt_parse_int(toks[5], &we) || !rt_parse_int(toks[6], &de) || !rt_parse_int(toks[7], &n) ||
            n < 1 || n > 4 || ntoks != 8 + n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_KV_PUT expects pg slot wait_eid done_eid n h0 ...");
            return -1;
        }
        for (int i = 0; i < n; ++i) {
            if (!rt_parse_u64(toks[8 + i], &hs[i])) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_CP_KV_PUT bad handle");
                return -1;
            }
        }
        return rt_dma_cp_kv_put(st, pg_id, slot, we, de, n, hs, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_CP_KV_GET") == 0) {
        int pg_id = 0, src = 0, slot = 0, we = 0, de = 0, n = 0;
        uint64_t hs[4] = {0};
        if (ntoks < 10 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &src) ||
            !rt_parse_int(toks[5], &slot) || !rt_parse_int(toks[6], &we) || !rt_parse_int(toks[7], &de) ||
            !rt_parse_int(toks[8], &n) || n < 1 || n > 4 || ntoks != 9 + n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_KV_GET expects pg src slot wait_eid done_eid n h0 ...");
            return -1;
        }
        for (int i = 0; i < n; ++i) {
            if (!rt_parse_u64(toks[9 + i], &hs[i])) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_CP_KV_GET bad handle");
                return -1;
            }
        }
        return rt_dma_cp_kv_get(st, pg_id, src, slot, we, de, n, hs, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_CP_KV_DONE") == 0) {
        int pg_id = 0, slot = 0;
        if (ntoks != 5 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &slot)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_KV_DONE expects pg slot");
            return -1;
        }
        return rt_dma_cp_kv_done(st, pg_id, slot, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_CP_DKV_START") == 0) {
        int pg_id = 0, ns = 0;
        uint64_t ue = 0;
        if (ntoks != 6 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &ns) ||
            !rt_parse_u64(toks[5], &ue)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_DKV_START expects pg n_steps unit_elems");
            return -1;
        }
        return rt_dma_cp_dkv_start(st, pg_id, ns, (size_t)ue, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_CP_DKV_PUT") == 0) {
        int pg_id = 0, dst = 0, step = 0, we = 0, de = 0, n = 0;
        uint64_t hs[4] = {0};
        if (ntoks < 10 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &dst) ||
            !rt_parse_int(toks[5], &step) || !rt_parse_int(toks[6], &we) || !rt_parse_int(toks[7], &de) ||
            !rt_parse_int(toks[8], &n) || (n != 2 && n != 4) || ntoks != 9 + n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_DKV_PUT expects pg dst step wait_eid done_eid n h0 ...");
            return -1;
        }
        for (int i = 0; i < n; ++i) {
            if (!rt_parse_u64(toks[9 + i], &hs[i])) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_CP_DKV_PUT bad handle");
                return -1;
            }
        }
        return rt_dma_cp_dkv_put(st, pg_id, dst, step, we, de, n, hs, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "SHM_CP_DKV_GET") == 0) {
        int pg_id = 0, we = 0, de = 0, n = 0;
        uint64_t hs[4] = {0};
        if (ntoks < 8 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &we) ||
            !rt_parse_int(toks[5], &de) || !rt_parse_int(toks[6], &n) ||
            (n != 2 && n != 4) || ntoks != 7 + n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "SHM_CP_DKV_GET expects pg wait_eid done_eid n h0 ...");
            return -1;
        }
        for (int i = 0; i < n; ++i) {
            if (!rt_parse_u64(toks[7 + i], &hs[i])) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "SHM_CP_DKV_GET bad handle");
                return -1;
            }
        }
        return rt_dma_cp_dkv_get(st, pg_id, we, de, n, hs, errcode, errbuf, errsz) ? 1 : -1;
    }
    return 0;
}

#endif /* ALIEN_ML_RT_DIST_SHM_DMA_H */
