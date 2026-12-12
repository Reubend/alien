#ifndef ALIEN_ML_RT_ANN_OPS_H
#define ALIEN_ML_RT_ANN_OPS_H

#include "rt_common.h"

#include <float.h>

#if defined(__AVX512F__)
#include <immintrin.h>
#endif
#if defined(__SSE4_2__) && defined(__x86_64__)
#include <nmmintrin.h>
#endif

/* The SEQ/L16 numeric contract below forbids FMA contraction regardless of the caller's
 * -ffp-contract flag (Clang defaults to "on", GCC's GNU modes to "fast"), so it is pinned
 * off for this header only and restored at its end. */
#if defined(__clang__)
#pragma float_control(push)
#pragma clang fp contract(off)
/* Clang's module-level -ffp-contract=fast (AllowFPOpFusion::Fast in SelectionDAG) overrides
 * `contract(off)`, `#pragma STDC FP_CONTRACT OFF` and `float_control(precise, on)`, and silently
 * fused the kernels below into FMAs, breaking the bit-identical AVX-512 / scalar contract. Strict
 * exception semantics inhibit that fusion, so the contract holds whatever the caller passes. It also
 * stops Clang auto-vectorizing the scalar tails of these headers (measured on this host: +9% on
 * rt_tbe_fwd_one_bag and 2x on rt_ann_t16_raw against Clang without it, both then matching GCC,
 * which the daemon builder prefers and whose own pragma costs nothing). */
#pragma clang fp exceptions(strict)
#elif defined(__GNUC__)
#pragma GCC push_options
#pragma GCC optimize("fp-contract=off")
#endif

#if defined(__AVX512F__)
/* The AVX-512 paths below are guarded by __AVX512F__ alone, so they must not use AVX-512DQ forms
 * (_mm512_extractf32x8_ps, _mm512_xor_ps): Knights Landing and -mavx512f -mno-avx512dq builds lack
 * them. These AVX-512F equivalents (vextractf64x4, vpxord) move the same bits. */
static inline __m256 rt_ann_hi256_ps(__m512 v) {
    return _mm256_castpd_ps(_mm512_extractf64x4_pd(_mm512_castps_pd(v), 1));
}

static inline __m512 rt_ann_xor512_ps(__m512 a, __m512 b) {
    return _mm512_castsi512_ps(_mm512_xor_si512(_mm512_castps_si512(a), _mm512_castps_si512(b)));
}
#endif

/* -------------------------------------------------------------------------
 * CPU Approximate Nearest Neighbor (ANN) retrieval engine
 *
 * Open-source parallels: FAISS IndexFlat / IndexIVFFlat / IndexIVFPQ /
 * IndexHNSWFlat and hnswlib. Index types:
 *   flat      exact brute force (one list, no coarse quantizer)
 *   ivf_flat  k-means coarse quantizer + inverted lists of raw vectors
 *   ivf_pq    residual product quantization, M x 8-bit codes, ADC lookup
 *             tables, optional exact re-ranking from stored/external vectors
 *   hnsw      hierarchical navigable small world graph (flat storage)
 *
 * Numeric contract (bit-reproducible on every build and thread count):
 *   - SEQ order: a vector distance is one f32 accumulator summed over
 *     j = 0..d-1 in ascending order, without FMA. The AVX-512 kernels keep
 *     this order by vectorizing ACROSS 16 vectors stored in transposed
 *     "T16" blocks (float blk[d][16]); the scalar fallback is identical.
 *     Flat, IVF-Flat, k-means, PQ tables and PQ re-ranking use SEQ order,
 *     so the pure references in lib/ml/ann.aln reproduce them exactly.
 *   - L16 order (HNSW only): 16 strided f32 partial sums then a fixed
 *     pairwise tree, identical in the AVX-512 and scalar paths.
 *   - Internally every metric is minimized: score = squared L2, or -dot
 *     for inner product. NaN scores are mapped to +inf. Ties between equal
 *     scores are broken by the smaller id (or list / centroid index).
 *   - k-means: fixed seed MINSTD partial Fisher-Yates init, fixed iteration
 *     count, centroid sums in f64 in point order, deterministic empty
 *     cluster split. HNSW insertion runs in fixed batches whose searches
 *     read a frozen graph and whose reverse links are applied per target
 *     in insertion order, so the graph does not depend on thread count.
 *   Consequently SET_DETERMINISTIC needs no special ANN mode.
 *
 * Index handles live in a small per-daemon table, independent of the tensor
 * slot table and of epochs, and are generation tagged so a stale or freed
 * handle never names a later index.
 * ------------------------------------------------------------------------- */

#define RT_ANN_MAX_INDEXES 64
#define RT_ANN_HANDLE_SLOT_BITS 6
#define RT_ANN_MAX_D 65536
#define RT_ANN_MAX_NLIST (1 << 20)
#define RT_ANN_MAX_NTOTAL ((int64_t)INT32_MAX - 64)
#define RT_ANN_MAX_K 65536
#define RT_ANN_MAX_EF 65536
/* Ids stay below 2^60 so they round-trip through Alien 61-bit fixnums. */
#define RT_ANN_MAX_ID ((int64_t)(((uint64_t)1 << 60) - 1))
#define RT_ANN_MAX_ITERS 1000
#define RT_ANN_HNSW_MAX_LEVEL 24
#define RT_ANN_HNSW_MAX_M 256
#define RT_ANN_HNSW_MAX_BATCH 4096
#define RT_ANN_PQ_KSUB 256
#define RT_ANN_PQ_MAX_M 256
#define RT_ANN_FILE_HDR 128
#define RT_ANN_SEC_HDR 64
#define RT_ANN_TRAILER 16

enum { RT_ANN_FLAT = 0, RT_ANN_IVF_FLAT = 1, RT_ANN_IVF_PQ = 2, RT_ANN_HNSW = 3 };
enum { RT_ANN_L2 = 0, RT_ANN_IP = 1 };

typedef struct {
    int64_t n;      /* live vectors */
    int64_t cap;    /* capacity in vectors (multiple of 16); 0 when borrowed from an mmap */
    float *vec;     /* flat / IVF-Flat: cap/16 T16 blocks of d*16 floats */
    uint8_t *codes; /* IVF-PQ: cap/16 T16 blocks of M*16 bytes */
    float *raw;     /* IVF-PQ store=1: row-major n x d */
    int64_t *ids;
} RtAnnList;

typedef struct {
    int M, M0, efc;
    int max_level;
    int32_t entry; /* -1 when empty */
    int64_t cap;
    float *vec;    /* row-major cap x d (borrowed when mapped) */
    int64_t *ids;  /* borrowed when mapped */
    int32_t *levels;
    int32_t *link0;   /* cap x (M0 + 1): count then neighbors */
    int32_t **linkup; /* per node: levels[i] x (M + 1), or NULL */
    bool ids_unsorted; /* false while ids strictly increase with position (pos order == id order) */
} RtAnnHnsw;

typedef struct {
    bool in_use;
    uint64_t gen;
    int type, metric;
    int64_t d;
    bool trained, readonly;
    int64_t ntotal;
    int64_t max_id;
    uint64_t seed;
    int iters;
    int64_t nlist;
    float *centroids; /* nlist x d */
    float *cent_t16;  /* ceil(nlist/16) T16 blocks */
    RtAnnList *lists;
    int pq_m, pq_nbits, pq_dsub;
    bool store_raw;
    float *codebooks; /* M x 256 x dsub */
    float *cb_t16;    /* M x 16 T16 blocks of dsub x 16 */
    RtAnnHnsw hnsw;
    void *map_base;
    size_t map_len;
    uint8_t *visited[RT_POOL_MAX_THREADS];
    uint8_t visit_tag[RT_POOL_MAX_THREADS];
    int64_t visited_cap[RT_POOL_MAX_THREADS];
    const void *owner; /* creating in-process context (g_rt_reg_owner), NULL in the daemon */
} RtAnnIndex;

static RtAnnIndex g_rt_ann[RT_ANN_MAX_INDEXES];
static uint64_t g_rt_ann_gen_seed;

static bool rt_ann_err(char *errcode, char *errbuf, size_t errsz, const char *code, const char *msg) {
    if (errcode) strcpy(errcode, code);
    if (errbuf && errsz > 0) snprintf(errbuf, errsz, "%s", msg);
    return false;
}

static inline float rt_ann_fix_nan(float s) {
    return (s != s) ? INFINITY : s;
}

/* True when all cnt floats are finite (inputs, trained state and loaded payloads must be). */
static bool rt_ann_check_finite(const float *x, int64_t cnt) {
    for (int64_t i = 0; i < cnt; ++i) if (!isfinite(x[i])) return false;
    return true;
}

/* -------------------------------------------------------------------------
 * Distance kernels
 * ------------------------------------------------------------------------- */

#if defined(__AVX512F__)
/* Live-lane mask of T16 block `b` of a kernel call covering `live` real vectors from its first block
 * (0xFFFF when the block is full, 0 when it lies entirely past the end). */
static inline __mmask16 rt_ann_blk_mask(int64_t live, int b) {
    int64_t rem = live - (int64_t)b * 16;
    if (rem >= 16) return (__mmask16)0xFFFFu;
    if (rem <= 0) return (__mmask16)0u;
    return (__mmask16)((1u << (unsigned)rem) - 1u);
}

/* Accumulates one dimension of a PARTIALLY live T16 block under live-lane mask `m`.
 * A block holding fewer than 16 real vectors is zero padded, and `q[j] - 0` squared overflows to
 * +inf for a large coordinate (q = 2e20), so the unmasked kernels raised FE_OVERFLOW on lanes whose
 * scores are discarded, killing a daemon that traps FE_INVALID | FE_OVERFLOW. The padding lanes are
 * zeroed first (BOTH operands: Clang 22 lowers a maskz op to an unmasked op plus a blend) and the
 * arithmetic is hardware masked, so a dead lane only ever computes 0 - 0, 0 * 0 and acc + 0. Live lanes are bit-identical to the
 * unmasked kernels, and the dead lanes they leave in `acc` stay +0.0. */
static inline __m512 rt_ann_t16_acc_masked(__m512 acc, __m512 qj, const float *row,
                                           __mmask16 m, int metric) {
#if defined(__clang__)
#pragma clang fp exceptions(strict)
#endif
    __m512 v = _mm512_maskz_loadu_ps(m, row);
    __m512 qm = _mm512_maskz_mov_ps(m, qj);
    if (metric == RT_ANN_L2) {
        __m512 t = _mm512_maskz_sub_ps(m, qm, v);
        return _mm512_mask_add_ps(acc, m, acc, _mm512_maskz_mul_ps(m, t, t));
    }
    return _mm512_mask_add_ps(acc, m, acc, _mm512_maskz_mul_ps(m, qm, v));
}
#endif

/* One ADC accumulation step over a T16 code block under live-lane mask `m16`: a partly filled block
 * pads with code 0, so an unmasked gather+add summed M copies of lut[m][0] on lanes whose scores the
 * caller discards, overflowing to +inf for a large table entry and raising FE_OVERFLOW. A dead lane
 * keeps its `init` and is never accumulated into; live lanes are bit-identical to the unmasked form. */
#if defined(__AVX512F__)
static inline __m512 rt_ann_adc_step(__m512 acc, __m512i idx, const float *lut_m, __mmask16 m16) {
#if defined(__clang__)
#pragma clang fp exceptions(strict)
#endif
    if (m16 == (__mmask16)0xFFFFu) return _mm512_add_ps(acc, _mm512_i32gather_ps(idx, lut_m, 4));
    return _mm512_mask_add_ps(acc, m16, acc,
                              _mm512_mask_i32gather_ps(_mm512_setzero_ps(), m16, idx, lut_m, 4));
}
#endif

/* SEQ-order raw distance (squared L2 or dot) of two row-major vectors. */
static float rt_ann_seq_raw(const float *a, const float *b, int64_t d, int metric) {
    float acc = 0.0f;
    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            float t = a[j] - b[j];
            acc = acc + t * t;
        }
    } else {
        for (int64_t j = 0; j < d; ++j) acc = acc + a[j] * b[j];
    }
    return acc;
}

static inline float rt_ann_raw_to_score(float raw, int metric) {
    return rt_ann_fix_nan(metric == RT_ANN_L2 ? raw : -raw);
}

/* SEQ-order raw distances from q to nb (1..4) consecutive T16 blocks; out[nb*16].
 * `live` counts the real vectors from the first block: lanes past it are zero padding whose
 * arithmetic is masked off (`rt_ann_t16_acc_masked`) and whose `out` slots read +0.0. */
static void rt_ann_t16_raw(const float *q, const float *blk, int64_t d, int nb, int64_t live,
                           int metric, float *out) {
    const int64_t bs = d * 16;
#if defined(__AVX512F__)
    if (nb == 4 && live >= 64) {
        __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps();
        __m512 a2 = _mm512_setzero_ps(), a3 = _mm512_setzero_ps();
        const float *b0 = blk, *b1 = blk + bs, *b2 = blk + 2 * bs, *b3 = blk + 3 * bs;
        if (metric == RT_ANN_L2) {
            for (int64_t j = 0; j < d; ++j) {
                __m512 qj = _mm512_set1_ps(q[j]);
                __m512 t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(b0 + j * 16));
                __m512 t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(b1 + j * 16));
                __m512 t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(b2 + j * 16));
                __m512 t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(b3 + j * 16));
                a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
                a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
                a2 = _mm512_add_ps(a2, _mm512_mul_ps(t2, t2));
                a3 = _mm512_add_ps(a3, _mm512_mul_ps(t3, t3));
            }
        } else {
            for (int64_t j = 0; j < d; ++j) {
                __m512 qj = _mm512_set1_ps(q[j]);
                a0 = _mm512_add_ps(a0, _mm512_mul_ps(qj, _mm512_loadu_ps(b0 + j * 16)));
                a1 = _mm512_add_ps(a1, _mm512_mul_ps(qj, _mm512_loadu_ps(b1 + j * 16)));
                a2 = _mm512_add_ps(a2, _mm512_mul_ps(qj, _mm512_loadu_ps(b2 + j * 16)));
                a3 = _mm512_add_ps(a3, _mm512_mul_ps(qj, _mm512_loadu_ps(b3 + j * 16)));
            }
        }
        _mm512_storeu_ps(out, a0);
        _mm512_storeu_ps(out + 16, a1);
        _mm512_storeu_ps(out + 32, a2);
        _mm512_storeu_ps(out + 48, a3);
        return;
    }
    for (int b = 0; b < nb; ++b) {
        const float *bb = blk + (int64_t)b * bs;
        __mmask16 m = rt_ann_blk_mask(live, b);
        __m512 a0 = _mm512_setzero_ps();
        if (m == (__mmask16)0xFFFFu) {
            if (metric == RT_ANN_L2) {
                for (int64_t j = 0; j < d; ++j) {
                    __m512 t0 = _mm512_sub_ps(_mm512_set1_ps(q[j]), _mm512_loadu_ps(bb + j * 16));
                    a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
                }
            } else {
                for (int64_t j = 0; j < d; ++j) {
                    a0 = _mm512_add_ps(a0, _mm512_mul_ps(_mm512_set1_ps(q[j]), _mm512_loadu_ps(bb + j * 16)));
                }
            }
        } else if (m != (__mmask16)0u) {
            for (int64_t j = 0; j < d; ++j) {
                a0 = rt_ann_t16_acc_masked(a0, _mm512_set1_ps(q[j]), bb + j * 16, m, metric);
            }
        }
        _mm512_storeu_ps(out + b * 16, a0);
    }
#else
    for (int b = 0; b < nb; ++b) {
        const float *bb = blk + (int64_t)b * bs;
        int64_t rem = live - (int64_t)b * 16;
        int nl = rem >= 16 ? 16 : (rem > 0 ? (int)rem : 0);
        float acc[16];
        for (int l = 0; l < 16; ++l) acc[l] = 0.0f;
        if (metric == RT_ANN_L2) {
            for (int64_t j = 0; j < d; ++j) {
                const float qj = q[j];
                const float *row = bb + j * 16;
                for (int l = 0; l < nl; ++l) {
                    float t = qj - row[l];
                    acc[l] = acc[l] + t * t;
                }
            }
        } else {
            for (int64_t j = 0; j < d; ++j) {
                const float qj = q[j];
                const float *row = bb + j * 16;
                for (int l = 0; l < nl; ++l) acc[l] = acc[l] + qj * row[l];
            }
        }
        for (int l = 0; l < 16; ++l) out[b * 16 + l] = acc[l];
    }
#endif
}

/* L16-order score (HNSW): lane l sums j = l, l+16, ...; then a fixed pairwise tree. */
static float rt_ann_l16_score(const float *a, const float *b, int64_t d, int metric) {
#if defined(__AVX512F__)
    __m512 acc = _mm512_setzero_ps();
    int64_t j = 0;
    if (metric == RT_ANN_L2) {
        for (; j + 16 <= d; j += 16) {
            __m512 t = _mm512_sub_ps(_mm512_loadu_ps(a + j), _mm512_loadu_ps(b + j));
            acc = _mm512_add_ps(acc, _mm512_mul_ps(t, t));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            __m512 t = _mm512_sub_ps(_mm512_maskz_loadu_ps(m, a + j), _mm512_maskz_loadu_ps(m, b + j));
            acc = _mm512_add_ps(acc, _mm512_mul_ps(t, t));
        }
    } else {
        for (; j + 16 <= d; j += 16) {
            acc = _mm512_add_ps(acc, _mm512_mul_ps(_mm512_loadu_ps(a + j), _mm512_loadu_ps(b + j)));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            acc = _mm512_add_ps(acc, _mm512_mul_ps(_mm512_maskz_loadu_ps(m, a + j), _mm512_maskz_loadu_ps(m, b + j)));
        }
    }
    /* Register-only fixed pairwise tree: exact same additions as the scalar reduction below. */
    __m256 s8 = _mm256_add_ps(_mm512_castps512_ps256(acc), rt_ann_hi256_ps(acc));
    __m128 s4 = _mm_add_ps(_mm256_castps256_ps128(s8), _mm256_extractf128_ps(s8, 1));
    __m128 s2 = _mm_add_ps(s4, _mm_movehl_ps(s4, s4));
    __m128 s1 = _mm_add_ss(s2, _mm_shuffle_ps(s2, s2, 1));
    float raw = _mm_cvtss_f32(s1);
    return rt_ann_raw_to_score(raw, metric);
#else
    float lanes[16];
    for (int l = 0; l < 16; ++l) lanes[l] = 0.0f;
    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            float t = a[j] - b[j];
            lanes[j & 15] = lanes[j & 15] + t * t;
        }
    } else {
        for (int64_t j = 0; j < d; ++j) lanes[j & 15] = lanes[j & 15] + a[j] * b[j];
    }
    /* Masked tail lanes add +0, which leaves every partial sum bit-identical to the scalar path. */
    for (int l = 0; l < 8; ++l) lanes[l] = lanes[l] + lanes[l + 8];
    for (int l = 0; l < 4; ++l) lanes[l] = lanes[l] + lanes[l + 4];
    for (int l = 0; l < 2; ++l) lanes[l] = lanes[l] + lanes[l + 2];
    float raw = lanes[0] + lanes[1];
    return rt_ann_raw_to_score(raw, metric);
#endif
}

/* 4-way batched L16-order scores for HNSW: shares q loads and overlaps 4 neighbor streams. */
static inline void rt_ann_l16_score4(const float *q, const float *b0, const float *b1,
                                     const float *b2, const float *b3, int64_t d, int metric,
                                     float out[4]) {
#if defined(__AVX512F__)
    __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps();
    __m512 a2 = _mm512_setzero_ps(), a3 = _mm512_setzero_ps();
    int64_t j = 0;
    if (metric == RT_ANN_L2) {
        for (; j + 16 <= d; j += 16) {
            __m512 qv = _mm512_loadu_ps(q + j);
            __m512 t0 = _mm512_sub_ps(qv, _mm512_loadu_ps(b0 + j));
            __m512 t1 = _mm512_sub_ps(qv, _mm512_loadu_ps(b1 + j));
            __m512 t2 = _mm512_sub_ps(qv, _mm512_loadu_ps(b2 + j));
            __m512 t3 = _mm512_sub_ps(qv, _mm512_loadu_ps(b3 + j));
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(t2, t2));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(t3, t3));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            __m512 qv = _mm512_maskz_loadu_ps(m, q + j);
            __m512 t0 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b0 + j));
            __m512 t1 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b1 + j));
            __m512 t2 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b2 + j));
            __m512 t3 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b3 + j));
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(t2, t2));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(t3, t3));
        }
    } else {
        for (; j + 16 <= d; j += 16) {
            __m512 qv = _mm512_loadu_ps(q + j);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(qv, _mm512_loadu_ps(b0 + j)));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(qv, _mm512_loadu_ps(b1 + j)));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(qv, _mm512_loadu_ps(b2 + j)));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(qv, _mm512_loadu_ps(b3 + j)));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            __m512 qv = _mm512_maskz_loadu_ps(m, q + j);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b0 + j)));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b1 + j)));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b2 + j)));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b3 + j)));
        }
    }
    __m256 s8_0 = _mm256_add_ps(_mm512_castps512_ps256(a0), rt_ann_hi256_ps(a0));
    __m256 s8_1 = _mm256_add_ps(_mm512_castps512_ps256(a1), rt_ann_hi256_ps(a1));
    __m256 s8_2 = _mm256_add_ps(_mm512_castps512_ps256(a2), rt_ann_hi256_ps(a2));
    __m256 s8_3 = _mm256_add_ps(_mm512_castps512_ps256(a3), rt_ann_hi256_ps(a3));
    __m128 s4_0 = _mm_add_ps(_mm256_castps256_ps128(s8_0), _mm256_extractf128_ps(s8_0, 1));
    __m128 s4_1 = _mm_add_ps(_mm256_castps256_ps128(s8_1), _mm256_extractf128_ps(s8_1, 1));
    __m128 s4_2 = _mm_add_ps(_mm256_castps256_ps128(s8_2), _mm256_extractf128_ps(s8_2, 1));
    __m128 s4_3 = _mm_add_ps(_mm256_castps256_ps128(s8_3), _mm256_extractf128_ps(s8_3, 1));
    _MM_TRANSPOSE4_PS(s4_0, s4_1, s4_2, s4_3);
    __m128 raw4 = _mm_add_ps(_mm_add_ps(s4_0, s4_2), _mm_add_ps(s4_1, s4_3));
    float raw[4];
    _mm_storeu_ps(raw, raw4);
    out[0] = rt_ann_raw_to_score(raw[0], metric);
    out[1] = rt_ann_raw_to_score(raw[1], metric);
    out[2] = rt_ann_raw_to_score(raw[2], metric);
    out[3] = rt_ann_raw_to_score(raw[3], metric);
#else
    out[0] = rt_ann_l16_score(q, b0, d, metric);
    out[1] = rt_ann_l16_score(q, b1, d, metric);
    out[2] = rt_ann_l16_score(q, b2, d, metric);
    out[3] = rt_ann_l16_score(q, b3, d, metric);
#endif
}

/* 2-way batched L16-order scores for HNSW tail pairs. */
static inline void rt_ann_l16_score2(const float *q, const float *b0, const float *b1,
                                     int64_t d, int metric, float out[2]) {
#if defined(__AVX512F__)
    __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps();
    int64_t j = 0;
    if (metric == RT_ANN_L2) {
        for (; j + 16 <= d; j += 16) {
            __m512 qv = _mm512_loadu_ps(q + j);
            __m512 t0 = _mm512_sub_ps(qv, _mm512_loadu_ps(b0 + j));
            __m512 t1 = _mm512_sub_ps(qv, _mm512_loadu_ps(b1 + j));
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            __m512 qv = _mm512_maskz_loadu_ps(m, q + j);
            __m512 t0 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b0 + j));
            __m512 t1 = _mm512_sub_ps(qv, _mm512_maskz_loadu_ps(m, b1 + j));
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
        }
    } else {
        for (; j + 16 <= d; j += 16) {
            __m512 qv = _mm512_loadu_ps(q + j);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(qv, _mm512_loadu_ps(b0 + j)));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(qv, _mm512_loadu_ps(b1 + j)));
        }
        if (j < d) {
            __mmask16 m = (__mmask16)((1u << (unsigned)(d - j)) - 1u);
            __m512 qv = _mm512_maskz_loadu_ps(m, q + j);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b0 + j)));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(qv, _mm512_maskz_loadu_ps(m, b1 + j)));
        }
    }
    __m256 s8_0 = _mm256_add_ps(_mm512_castps512_ps256(a0), rt_ann_hi256_ps(a0));
    __m256 s8_1 = _mm256_add_ps(_mm512_castps512_ps256(a1), rt_ann_hi256_ps(a1));
    __m128 s4_0 = _mm_add_ps(_mm256_castps256_ps128(s8_0), _mm256_extractf128_ps(s8_0, 1));
    __m128 s4_1 = _mm_add_ps(_mm256_castps256_ps128(s8_1), _mm256_extractf128_ps(s8_1, 1));
    __m128 s2_0 = _mm_add_ps(s4_0, _mm_movehl_ps(s4_0, s4_0));
    __m128 s2_1 = _mm_add_ps(s4_1, _mm_movehl_ps(s4_1, s4_1));
    out[0] = rt_ann_raw_to_score(_mm_cvtss_f32(_mm_add_ss(s2_0, _mm_shuffle_ps(s2_0, s2_0, 1))), metric);
    out[1] = rt_ann_raw_to_score(_mm_cvtss_f32(_mm_add_ss(s2_1, _mm_shuffle_ps(s2_1, s2_1, 1))), metric);
#else
    out[0] = rt_ann_l16_score(q, b0, d, metric);
    out[1] = rt_ann_l16_score(q, b1, d, metric);
#endif
}

#if !defined(__AVX512F__)
/* ADC: 16 codes of one T16 code block (layout [m][16]), acc = init + sum_m lut[m][code] in m order,
 * over the block's first `lim` live lanes. */
static void rt_ann_adc16(const uint8_t *cblk, const float *lut, int M, int lim, float init, float *out) {
    float acc[16];
    int nl = lim >= 16 ? 16 : (lim > 0 ? lim : 0);
    for (int l = 0; l < 16; ++l) acc[l] = init;
    for (int m = 0; m < M; ++m) {
        const uint8_t *row = cblk + (size_t)m * 16;
        const float *t = lut + (size_t)m * RT_ANN_PQ_KSUB;
        /* Only the `lim` live lanes: a partly filled block pads with code 0, and summing M copies of
         * lut[m][0] overflows for a large table entry on lanes the caller then discards. */
        for (int l = 0; l < nl; ++l) acc[l] = acc[l] + t[row[l]];
    }
    for (int l = 0; l < 16; ++l) out[l] = acc[l];
}
#endif

/* -------------------------------------------------------------------------
 * Bounded top-k max-heap with deterministic (score, id) order
 * ------------------------------------------------------------------------- */

typedef struct {
    float *s;
    int64_t *id;
    int64_t *aux;
    int64_t n, k;
} RtAnnHeap;

/* True when (s1, i1) ranks strictly after (s2, i2): larger score, then larger id. */
static inline bool rt_ann_after(float s1, int64_t i1, float s2, int64_t i2) {
    return s1 > s2 || (s1 == s2 && i1 > i2);
}

static void rt_ann_heap_sift_down(RtAnnHeap *h, int64_t i) {
    float rs = h->s[i];
    int64_t ri = h->id[i];
    int64_t ra = h->aux[i];
    int64_t n = h->n;
    for (;;) {
        int64_t l = 2 * i + 1;
        if (l >= n) break;
        int64_t w = l;
        int64_t r = l + 1;
        if (r < n && rt_ann_after(h->s[r], h->id[r], h->s[l], h->id[l])) w = r;
        if (!rt_ann_after(h->s[w], h->id[w], rs, ri)) break;
        h->s[i] = h->s[w]; h->id[i] = h->id[w]; h->aux[i] = h->aux[w];
        i = w;
    }
    h->s[i] = rs; h->id[i] = ri; h->aux[i] = ra;
}

static inline void rt_ann_heap_push(RtAnnHeap *h, float s, int64_t id, int64_t aux) {
    if (h->k <= 0) return;
    if (h->n < h->k) {
        int64_t i = h->n++;
        while (i > 0) {
            int64_t p = (i - 1) / 2;
            if (!rt_ann_after(s, id, h->s[p], h->id[p])) break;
            h->s[i] = h->s[p]; h->id[i] = h->id[p]; h->aux[i] = h->aux[p];
            i = p;
        }
        h->s[i] = s; h->id[i] = id; h->aux[i] = aux;
        return;
    }
    if (!rt_ann_after(h->s[0], h->id[0], s, id)) return;
    h->s[0] = s; h->id[0] = id; h->aux[0] = aux;
    rt_ann_heap_sift_down(h, 0);
}

/* Fast reject test: false when (s, id) cannot enter a full heap. */
static inline bool rt_ann_heap_admits(const RtAnnHeap *h, float s, int64_t id) {
    return h->n < h->k || rt_ann_after(h->s[0], h->id[0], s, id);
}

/* Sorts the heap contents ascending by (score, id) in place (heap is consumed). */
static void rt_ann_heap_sort(RtAnnHeap *h) {
    int64_t n = h->n;
    while (h->n > 1) {
        int64_t last = h->n - 1;
        float ts = h->s[0]; h->s[0] = h->s[last]; h->s[last] = ts;
        int64_t ti = h->id[0]; h->id[0] = h->id[last]; h->id[last] = ti;
        int64_t ta = h->aux[0]; h->aux[0] = h->aux[last]; h->aux[last] = ta;
        h->n--;
        rt_ann_heap_sift_down(h, 0);
    }
    h->n = n;
}

static bool rt_ann_heap_alloc(RtAnnHeap *h, int64_t k) {
    h->s = NULL;
    h->id = NULL;
    h->aux = NULL;
    h->n = 0;
    h->k = k;
    size_t kk = (size_t)(k > 0 ? k : 1);
    if (kk > SIZE_MAX / sizeof(int64_t)) return false;
    h->s = (float *)malloc(kk * sizeof(float));
    h->id = (int64_t *)malloc(kk * sizeof(int64_t));
    h->aux = (int64_t *)malloc(kk * sizeof(int64_t));
    if (!h->s || !h->id || !h->aux) {
        free(h->s);
        free(h->id);
        free(h->aux);
        h->s = NULL;
        h->id = NULL;
        h->aux = NULL;
        return false;
    }
    return true;
}

static void rt_ann_heap_free(RtAnnHeap *h) {
    free(h->s); free(h->id); free(h->aux);
    h->s = NULL; h->id = NULL; h->aux = NULL;
}

static inline bool rt_ann_allowed(const uint8_t *bm, int64_t bits, int64_t id) {
    if (!bm) return true;
    if (id < 0 || id >= bits) return false;
    return ((bm[id >> 3] >> (id & 7)) & 1u) != 0;
}

/* -------------------------------------------------------------------------
 * CRC32C (Castagnoli), hardware SSE4.2 with a bit-identical table fallback
 * ------------------------------------------------------------------------- */

#if !(defined(__SSE4_2__) && defined(__x86_64__))
static uint32_t rt_ann_crc_table[256];
static bool rt_ann_crc_ready;

static void rt_ann_crc_init(void) {
    if (rt_ann_crc_ready) return;
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t c = i;
        for (int b = 0; b < 8; ++b) c = (c & 1u) ? (c >> 1) ^ 0x82F63B78u : (c >> 1);
        rt_ann_crc_table[i] = c;
    }
    rt_ann_crc_ready = true;
}
#endif

/* Updates a running (pre-inverted) CRC32C state. */
static uint32_t rt_ann_crc_update(uint32_t crc, const void *buf, size_t n) {
    const uint8_t *p = (const uint8_t *)buf;
#if defined(__SSE4_2__) && defined(__x86_64__)
    uint64_t c64 = crc;
    while (n >= 8) {
        uint64_t v;
        memcpy(&v, p, 8);
        c64 = _mm_crc32_u64(c64, v);
        p += 8; n -= 8;
    }
    crc = (uint32_t)c64;
    while (n > 0) { crc = _mm_crc32_u8(crc, *p++); n--; }
    return crc;
#else
    rt_ann_crc_init();
    while (n > 0) { crc = rt_ann_crc_table[(crc ^ *p++) & 0xFFu] ^ (crc >> 8); n--; }
    return crc;
#endif
}

/* -------------------------------------------------------------------------
 * Index table and lifecycle
 * ------------------------------------------------------------------------- */

static uint64_t rt_ann_make_handle(int slot, uint64_t gen) {
    return (gen << RT_ANN_HANDLE_SLOT_BITS) | (uint64_t)slot;
}

static RtAnnIndex *rt_ann_lookup(uint64_t h) {
    int slot = (int)(h & ((1u << RT_ANN_HANDLE_SLOT_BITS) - 1u));
    uint64_t gen = h >> RT_ANN_HANDLE_SLOT_BITS;
    if (slot <= 0 || slot >= RT_ANN_MAX_INDEXES || gen == 0) return NULL;
    RtAnnIndex *ix = &g_rt_ann[slot];
    if (!ix->in_use || ix->gen != gen || ix->owner != g_rt_reg_owner) return NULL;
    return ix;
}

static bool rt_ann_mapped(const RtAnnIndex *ix, const void *p) {
    if (!ix->map_base || !p) return false;
    uintptr_t b = (uintptr_t)ix->map_base;
    uintptr_t q = (uintptr_t)p;
    return q >= b && (q - b) < ix->map_len;
}

static void rt_ann_free_owned(RtAnnIndex *ix, void *p) {
    if (!rt_ann_mapped(ix, p)) free(p);
}

static void rt_ann_release(RtAnnIndex *ix) {
    free(ix->centroids);
    free(ix->cent_t16);
    free(ix->codebooks);
    free(ix->cb_t16);
    if (ix->lists) {
        for (int64_t l = 0; l < ix->nlist; ++l) {
            RtAnnList *L = &ix->lists[l];
            rt_ann_free_owned(ix, L->vec);
            rt_ann_free_owned(ix, L->codes);
            rt_ann_free_owned(ix, L->raw);
            rt_ann_free_owned(ix, L->ids);
        }
        free(ix->lists);
    }
    RtAnnHnsw *g = &ix->hnsw;
    if (g->linkup) {
        for (int64_t i = 0; i < g->cap; ++i) free(g->linkup[i]);
        free(g->linkup);
    }
    rt_ann_free_owned(ix, g->vec);
    rt_ann_free_owned(ix, g->ids);
    free(g->levels);
    free(g->link0);
    for (int t = 0; t < RT_POOL_MAX_THREADS; ++t) free(ix->visited[t]);
    if (ix->map_base) munmap(ix->map_base, ix->map_len);
    uint64_t gen = ix->gen;
    memset(ix, 0, sizeof(*ix));
    ix->gen = gen;
}

/* Releases the indexes one in-process context created (its destroy while other contexts stay live). */
static void rt_ann_release_owner(const void *owner) {
    for (int s = 0; s < RT_ANN_MAX_INDEXES; ++s) {
        if (!g_rt_ann[s].in_use || g_rt_ann[s].owner != owner) continue;
        g_rt_ann[s].in_use = false;
        rt_ann_release(&g_rt_ann[s]);
    }
}

/* Releases every live index (heap buffers and mmap regions); called on daemon shutdown. */
static void rt_ann_release_all(void) {
    for (int s = 0; s < RT_ANN_MAX_INDEXES; ++s) {
        if (!g_rt_ann[s].in_use) continue;
        g_rt_ann[s].in_use = false;
        rt_ann_release(&g_rt_ann[s]);
    }
}

static int rt_ann_alloc_index(RtState *st) {
    if (g_rt_ann_gen_seed == 0) g_rt_ann_gen_seed = (st->handle_seed & 0xFFFFu) + 1u;
    for (int s = 1; s < RT_ANN_MAX_INDEXES; ++s) {
        if (!g_rt_ann[s].in_use) {
            uint64_t gen = g_rt_ann[s].gen;
            memset(&g_rt_ann[s], 0, sizeof(g_rt_ann[s]));
            gen = (gen == 0) ? g_rt_ann_gen_seed++ : gen + 1;
            gen &= (UINT64_C(1) << (60 - RT_ANN_HANDLE_SLOT_BITS)) - 1;
            if (gen == 0) gen = 1;
            g_rt_ann[s].gen = gen;
            g_rt_ann[s].in_use = true;
            g_rt_ann[s].owner = g_rt_reg_owner;
            g_rt_ann[s].hnsw.entry = -1;
            g_rt_ann[s].max_id = -1;
            return s;
        }
    }
    return -1;
}

static int rt_ann_threads(RtState *st) {
    rt_pool_init(&st->pool);
    int nt = st->pool.nthreads;
    if (nt < 1) nt = 1;
    if (nt > RT_POOL_MAX_THREADS) nt = RT_POOL_MAX_THREADS;
    return nt;
}

static int64_t rt_ann_round16(int64_t n) {
    return (n + 15) & ~(int64_t)15;
}

/* Packs n row-major vectors (dim d) into ceil(n/16) zero-padded T16 blocks. */
static float *rt_ann_pack_t16(const float *x, int64_t n, int64_t d) {
    int64_t nb = (n + 15) / 16;
    size_t cnt = 0;
    if (__builtin_mul_overflow((size_t)(nb > 0 ? nb : 1), (size_t)d * 16u, &cnt)) return NULL;
    float *out = (float *)calloc(cnt, sizeof(float));
    if (!out) return NULL;
    for (int64_t i = 0; i < n; ++i) {
        float *blk = out + (i / 16) * d * 16;
        int64_t lane = i % 16;
        for (int64_t j = 0; j < d; ++j) blk[j * 16 + lane] = x[i * d + j];
    }
    return out;
}

/* -------------------------------------------------------------------------
 * Deterministic k-means (shared by the IVF coarse quantizer and PQ codebooks)
 * ------------------------------------------------------------------------- */

static inline uint32_t rt_ann_minstd_next(uint32_t *s) {
    *s = (uint32_t)(((uint64_t)(*s) * 48271u) % 2147483647u);
    return *s;
}

typedef struct {
    const float *x;
    int64_t n, d, k;
    const float *ct16;
    int metric;
    int32_t *assign;
    _Atomic int64_t next;
} RtAnnAssignCtx;

#if defined(__AVX512F__)
/* 8 queries x 1 PARTIALLY live T16 block into `out[r * ostride + 0..15]`, masking the block's zero
 * padding lanes so their arithmetic raises no FP exception (`rt_ann_t16_acc_masked`). */
static inline void rt_ann_t16_raw_q8_blk_masked(const float *q0, int64_t qstride, const float *b0,
                                                int64_t d, __mmask16 m, int metric,
                                                float *out, int64_t ostride) {
    __m512 a[8];
    for (int r = 0; r < 8; ++r) a[r] = _mm512_setzero_ps();
    if (m != (__mmask16)0u) {
        for (int64_t j = 0; j < d; ++j) {
            const float *row = b0 + j * 16;
            for (int r = 0; r < 8; ++r) {
                a[r] = rt_ann_t16_acc_masked(a[r], _mm512_set1_ps(q0[(int64_t)r * qstride + j]), row, m, metric);
            }
        }
    }
    for (int r = 0; r < 8; ++r) _mm512_storeu_ps(out + (int64_t)r * ostride, a[r]);
}

/* SEQ-order raw distances from 8 queries (stride qstride) to 2 consecutive T16 blocks;
 * out[r * 32 + 0..31] gets block 0 and block 1 for query r. Non-FMA, bit-identical to rt_ann_t16_raw.
 * `live` counts the real vectors from block 0; a partially live block takes the masked path. */
static inline void rt_ann_t16_raw_q8_b2(const float *q0, int64_t qstride, const float *blk,
                                        int64_t d, int64_t live, int metric, float *out) {
    const float *b0 = blk;
    const float *b1 = blk + d * 16;
    if (live < 32) {
        rt_ann_t16_raw_q8_blk_masked(q0, qstride, b0, d, rt_ann_blk_mask(live, 0), metric, out, 32);
        rt_ann_t16_raw_q8_blk_masked(q0, qstride, b1, d, rt_ann_blk_mask(live, 1), metric, out + 16, 32);
        return;
    }
    const float *q1 = q0 + qstride, *q2 = q0 + 2 * qstride, *q3 = q0 + 3 * qstride;
    const float *q4 = q0 + 4 * qstride, *q5 = q0 + 5 * qstride, *q6 = q0 + 6 * qstride, *q7 = q0 + 7 * qstride;
    __m512 a00 = _mm512_setzero_ps(), a01 = _mm512_setzero_ps();
    __m512 a10 = _mm512_setzero_ps(), a11 = _mm512_setzero_ps();
    __m512 a20 = _mm512_setzero_ps(), a21 = _mm512_setzero_ps();
    __m512 a30 = _mm512_setzero_ps(), a31 = _mm512_setzero_ps();
    __m512 a40 = _mm512_setzero_ps(), a41 = _mm512_setzero_ps();
    __m512 a50 = _mm512_setzero_ps(), a51 = _mm512_setzero_ps();
    __m512 a60 = _mm512_setzero_ps(), a61 = _mm512_setzero_ps();
    __m512 a70 = _mm512_setzero_ps(), a71 = _mm512_setzero_ps();
    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            __m512 v0 = _mm512_loadu_ps(b0 + j * 16);
            __m512 v1 = _mm512_loadu_ps(b1 + j * 16);
            __m512 w, t0, t1;
            w = _mm512_set1_ps(q0[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a00 = _mm512_add_ps(a00, _mm512_mul_ps(t0, t0)); a01 = _mm512_add_ps(a01, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q1[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a10 = _mm512_add_ps(a10, _mm512_mul_ps(t0, t0)); a11 = _mm512_add_ps(a11, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q2[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a20 = _mm512_add_ps(a20, _mm512_mul_ps(t0, t0)); a21 = _mm512_add_ps(a21, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q3[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a30 = _mm512_add_ps(a30, _mm512_mul_ps(t0, t0)); a31 = _mm512_add_ps(a31, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q4[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a40 = _mm512_add_ps(a40, _mm512_mul_ps(t0, t0)); a41 = _mm512_add_ps(a41, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q5[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a50 = _mm512_add_ps(a50, _mm512_mul_ps(t0, t0)); a51 = _mm512_add_ps(a51, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q6[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a60 = _mm512_add_ps(a60, _mm512_mul_ps(t0, t0)); a61 = _mm512_add_ps(a61, _mm512_mul_ps(t1, t1));
            w = _mm512_set1_ps(q7[j]); t0 = _mm512_sub_ps(w, v0); t1 = _mm512_sub_ps(w, v1);
            a70 = _mm512_add_ps(a70, _mm512_mul_ps(t0, t0)); a71 = _mm512_add_ps(a71, _mm512_mul_ps(t1, t1));
        }
    } else {
        for (int64_t j = 0; j < d; ++j) {
            __m512 v0 = _mm512_loadu_ps(b0 + j * 16);
            __m512 v1 = _mm512_loadu_ps(b1 + j * 16);
            __m512 w;
            w = _mm512_set1_ps(q0[j]); a00 = _mm512_add_ps(a00, _mm512_mul_ps(w, v0)); a01 = _mm512_add_ps(a01, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q1[j]); a10 = _mm512_add_ps(a10, _mm512_mul_ps(w, v0)); a11 = _mm512_add_ps(a11, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q2[j]); a20 = _mm512_add_ps(a20, _mm512_mul_ps(w, v0)); a21 = _mm512_add_ps(a21, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q3[j]); a30 = _mm512_add_ps(a30, _mm512_mul_ps(w, v0)); a31 = _mm512_add_ps(a31, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q4[j]); a40 = _mm512_add_ps(a40, _mm512_mul_ps(w, v0)); a41 = _mm512_add_ps(a41, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q5[j]); a50 = _mm512_add_ps(a50, _mm512_mul_ps(w, v0)); a51 = _mm512_add_ps(a51, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q6[j]); a60 = _mm512_add_ps(a60, _mm512_mul_ps(w, v0)); a61 = _mm512_add_ps(a61, _mm512_mul_ps(w, v1));
            w = _mm512_set1_ps(q7[j]); a70 = _mm512_add_ps(a70, _mm512_mul_ps(w, v0)); a71 = _mm512_add_ps(a71, _mm512_mul_ps(w, v1));
        }
    }
    _mm512_storeu_ps(out + 0 * 32,      a00); _mm512_storeu_ps(out + 0 * 32 + 16, a01);
    _mm512_storeu_ps(out + 1 * 32,      a10); _mm512_storeu_ps(out + 1 * 32 + 16, a11);
    _mm512_storeu_ps(out + 2 * 32,      a20); _mm512_storeu_ps(out + 2 * 32 + 16, a21);
    _mm512_storeu_ps(out + 3 * 32,      a30); _mm512_storeu_ps(out + 3 * 32 + 16, a31);
    _mm512_storeu_ps(out + 4 * 32,      a40); _mm512_storeu_ps(out + 4 * 32 + 16, a41);
    _mm512_storeu_ps(out + 5 * 32,      a50); _mm512_storeu_ps(out + 5 * 32 + 16, a51);
    _mm512_storeu_ps(out + 6 * 32,      a60); _mm512_storeu_ps(out + 6 * 32 + 16, a61);
    _mm512_storeu_ps(out + 7 * 32,      a70); _mm512_storeu_ps(out + 7 * 32 + 16, a71);
}

/* SEQ-order raw distances from 8 queries (stride qstride) to 1 T16 block; out[r * 16 + 0..15].
 * `live` counts the block's real vectors; a partially live block takes the masked path. */
static inline void rt_ann_t16_raw_q8_b1(const float *q0, int64_t qstride, const float *b0,
                                        int64_t d, int64_t live, int metric, float *out) {
    if (live < 16) {
        rt_ann_t16_raw_q8_blk_masked(q0, qstride, b0, d, rt_ann_blk_mask(live, 0), metric, out, 16);
        return;
    }
    const float *q1 = q0 + qstride, *q2 = q0 + 2 * qstride, *q3 = q0 + 3 * qstride;
    const float *q4 = q0 + 4 * qstride, *q5 = q0 + 5 * qstride, *q6 = q0 + 6 * qstride, *q7 = q0 + 7 * qstride;
    __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps(), a2 = _mm512_setzero_ps(), a3 = _mm512_setzero_ps();
    __m512 a4 = _mm512_setzero_ps(), a5 = _mm512_setzero_ps(), a6 = _mm512_setzero_ps(), a7 = _mm512_setzero_ps();
    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            __m512 v0 = _mm512_loadu_ps(b0 + j * 16);
            __m512 t;
            t = _mm512_sub_ps(_mm512_set1_ps(q0[j]), v0); a0 = _mm512_add_ps(a0, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q1[j]), v0); a1 = _mm512_add_ps(a1, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q2[j]), v0); a2 = _mm512_add_ps(a2, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q3[j]), v0); a3 = _mm512_add_ps(a3, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q4[j]), v0); a4 = _mm512_add_ps(a4, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q5[j]), v0); a5 = _mm512_add_ps(a5, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q6[j]), v0); a6 = _mm512_add_ps(a6, _mm512_mul_ps(t, t));
            t = _mm512_sub_ps(_mm512_set1_ps(q7[j]), v0); a7 = _mm512_add_ps(a7, _mm512_mul_ps(t, t));
        }
    } else {
        for (int64_t j = 0; j < d; ++j) {
            __m512 v0 = _mm512_loadu_ps(b0 + j * 16);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(_mm512_set1_ps(q0[j]), v0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(_mm512_set1_ps(q1[j]), v0));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(_mm512_set1_ps(q2[j]), v0));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(_mm512_set1_ps(q3[j]), v0));
            a4 = _mm512_add_ps(a4, _mm512_mul_ps(_mm512_set1_ps(q4[j]), v0));
            a5 = _mm512_add_ps(a5, _mm512_mul_ps(_mm512_set1_ps(q5[j]), v0));
            a6 = _mm512_add_ps(a6, _mm512_mul_ps(_mm512_set1_ps(q6[j]), v0));
            a7 = _mm512_add_ps(a7, _mm512_mul_ps(_mm512_set1_ps(q7[j]), v0));
        }
    }
    _mm512_storeu_ps(out + 0 * 16, a0); _mm512_storeu_ps(out + 1 * 16, a1);
    _mm512_storeu_ps(out + 2 * 16, a2); _mm512_storeu_ps(out + 3 * 16, a3);
    _mm512_storeu_ps(out + 4 * 16, a4); _mm512_storeu_ps(out + 5 * 16, a5);
    _mm512_storeu_ps(out + 6 * 16, a6); _mm512_storeu_ps(out + 7 * 16, a7);
}
#endif

/* Returns the index of the best centroid for one point (ties: smaller index). */
static int32_t rt_ann_best_centroid(const float *xi, const float *ct16, int64_t d, int64_t k, int metric,
                                    float *best_score) {
    int64_t nblk = (k + 15) / 16;
#if defined(__AVX512F__)
    __m512 vbest = _mm512_set1_ps(INFINITY);
    __m512i vidx = _mm512_setzero_si512();
    const __m512 vsign = _mm512_set1_ps(-0.0f);
    const __m512i vlanes = _mm512_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
    float tmp[64];
    for (int64_t b = 0; b < nblk; b += 4) {
        int nb = (int)((nblk - b) < 4 ? (nblk - b) : 4);
        rt_ann_t16_raw(xi, ct16 + b * d * 16, d, nb, k - b * 16, metric, tmp);
        for (int u = 0; u < nb; ++u) {
            int64_t base = (b + u) * 16;
            int64_t lim = k - base;
            if (lim <= 0) break;
            __mmask16 vlim = (lim >= 16) ? (__mmask16)0xFFFFu : (__mmask16)((1u << (unsigned)lim) - 1u);
            __m512 vs = _mm512_loadu_ps(tmp + u * 16);
            if (metric != RT_ANN_L2) vs = rt_ann_xor512_ps(vs, vsign);
            __mmask16 lt = _mm512_mask_cmp_ps_mask(vlim, vs, vbest, _CMP_LT_OQ);
            if (lt) {
                vbest = _mm512_mask_mov_ps(vbest, lt, vs);
                vidx = _mm512_mask_mov_epi32(vidx, lt, _mm512_add_epi32(_mm512_set1_epi32((int)base), vlanes));
            }
        }
    }
    float ls[16];
    int32_t li[16];
    _mm512_storeu_ps(ls, vbest);
    _mm512_storeu_si512((void *)li, vidx);
    float bs = INFINITY;
    int32_t bc = 0;
    for (int l = 0; l < 16; ++l) {
        float s = ls[l];
        int32_t id = li[l];
        if (s < bs || (s == bs && id < bc)) { bs = s; bc = id; }
    }
    if (best_score) *best_score = bs;
    return bc;
#else
    float tmp[64];
    float bs = INFINITY;
    int32_t bc = 0;
    bool have = false;
    for (int64_t b = 0; b < nblk; b += 4) {
        int nb = (int)((nblk - b) < 4 ? (nblk - b) : 4);
        rt_ann_t16_raw(xi, ct16 + b * d * 16, d, nb, k - b * 16, metric, tmp);
        for (int t = 0; t < nb * 16; ++t) {
            int64_t c = b * 16 + t;
            if (c >= k) break;
            float s = rt_ann_raw_to_score(tmp[t], metric);
            if (!have || s < bs) { bs = s; bc = (int32_t)c; have = true; }
        }
    }
    if (best_score) *best_score = bs;
    return bc;
#endif
}

#if defined(__AVX512F__)
/* Assigns 8 consecutive points (stride xstride) to their nearest centroids in ct16; bit-identical to
 * 8 calls to rt_ann_best_centroid while reusing each centroid block across all 8 points. */
static void rt_ann_best_centroid_q8(const float *x0, int64_t xstride, const float *ct16,
                                    int64_t d, int64_t k, int metric, int32_t out_assign[8]) {
    int64_t nblk = (k + 15) / 16;
    __m512 vbest[8];
    __m512i vidx[8];
    for (int q = 0; q < 8; ++q) {
        vbest[q] = _mm512_set1_ps(INFINITY);
        vidx[q] = _mm512_setzero_si512();
    }
    const __m512 vsign = _mm512_set1_ps(-0.0f);
    const __m512i vlanes = _mm512_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
    float tmp[8 * 32];
    int64_t b = 0;
    for (; b + 2 <= nblk; b += 2) {
        rt_ann_t16_raw_q8_b2(x0, xstride, ct16 + b * d * 16, d, k - b * 16, metric, tmp);
        int64_t base0 = b * 16;
        int64_t base1 = (b + 1) * 16;
        int64_t lim1 = k - base1;
        __mmask16 vlim1 = (lim1 >= 16) ? (__mmask16)0xFFFFu : (__mmask16)((1u << (unsigned)lim1) - 1u);
        __m512i cidx0 = _mm512_add_epi32(_mm512_set1_epi32((int)base0), vlanes);
        __m512i cidx1 = _mm512_add_epi32(_mm512_set1_epi32((int)base1), vlanes);
        for (int q = 0; q < 8; ++q) {
            __m512 s0 = _mm512_loadu_ps(tmp + q * 32);
            __m512 s1 = _mm512_loadu_ps(tmp + q * 32 + 16);
            if (metric != RT_ANN_L2) {
                s0 = rt_ann_xor512_ps(s0, vsign);
                s1 = rt_ann_xor512_ps(s1, vsign);
            }
            __mmask16 lt0 = _mm512_cmp_ps_mask(s0, vbest[q], _CMP_LT_OQ);
            if (lt0) {
                vbest[q] = _mm512_mask_mov_ps(vbest[q], lt0, s0);
                vidx[q] = _mm512_mask_mov_epi32(vidx[q], lt0, cidx0);
            }
            __mmask16 lt1 = _mm512_mask_cmp_ps_mask(vlim1, s1, vbest[q], _CMP_LT_OQ);
            if (lt1) {
                vbest[q] = _mm512_mask_mov_ps(vbest[q], lt1, s1);
                vidx[q] = _mm512_mask_mov_epi32(vidx[q], lt1, cidx1);
            }
        }
    }
    if (b < nblk) {
        rt_ann_t16_raw_q8_b1(x0, xstride, ct16 + b * d * 16, d, k - b * 16, metric, tmp);
        int64_t base0 = b * 16;
        int64_t lim0 = k - base0;
        __mmask16 vlim0 = (lim0 >= 16) ? (__mmask16)0xFFFFu : (__mmask16)((1u << (unsigned)lim0) - 1u);
        __m512i cidx0 = _mm512_add_epi32(_mm512_set1_epi32((int)base0), vlanes);
        for (int q = 0; q < 8; ++q) {
            __m512 s0 = _mm512_loadu_ps(tmp + q * 16);
            if (metric != RT_ANN_L2) s0 = rt_ann_xor512_ps(s0, vsign);
            __mmask16 lt0 = _mm512_mask_cmp_ps_mask(vlim0, s0, vbest[q], _CMP_LT_OQ);
            if (lt0) {
                vbest[q] = _mm512_mask_mov_ps(vbest[q], lt0, s0);
                vidx[q] = _mm512_mask_mov_epi32(vidx[q], lt0, cidx0);
            }
        }
    }
    for (int q = 0; q < 8; ++q) {
        float ls[16];
        int32_t li[16];
        _mm512_storeu_ps(ls, vbest[q]);
        _mm512_storeu_si512((void *)li, vidx[q]);
        float bs = INFINITY;
        int32_t bc = 0;
        for (int l = 0; l < 16; ++l) {
            float s = ls[l];
            int32_t id = li[l];
            if (s < bs || (s == bs && id < bc)) { bs = s; bc = id; }
        }
        out_assign[q] = bc;
    }
}
#endif

static void rt_ann_assign_worker(void *vctx, int tid, int nthreads) {
    (void)tid; (void)nthreads;
    RtAnnAssignCtx *c = (RtAnnAssignCtx *)vctx;
    for (;;) {
        int64_t i0 = atomic_fetch_add_explicit(&c->next, 64, memory_order_relaxed);
        if (i0 >= c->n) break;
        int64_t i1 = i0 + 64 < c->n ? i0 + 64 : c->n;
        int64_t i = i0;
#if defined(__AVX512F__)
        for (; i + 8 <= i1; i += 8) {
            rt_ann_best_centroid_q8(c->x + i * c->d, c->d, c->ct16, c->d, c->k, c->metric, c->assign + i);
        }
#endif
        for (; i < i1; ++i) {
            c->assign[i] = rt_ann_best_centroid(c->x + i * c->d, c->ct16, c->d, c->k, c->metric, NULL);
        }
    }
}

static void rt_ann_assign_all(RtState *st, const float *x, int64_t n, int64_t d, const float *ct16, int64_t k,
                              int metric, int32_t *assign) {
    RtAnnAssignCtx c;
    c.x = x; c.n = n; c.d = d; c.k = k; c.ct16 = ct16; c.metric = metric; c.assign = assign;
    atomic_store_explicit(&c.next, 0, memory_order_relaxed);
    int nt = ((double)n * (double)k * (double)d >= 262144.0) ? rt_ann_threads(st) : 1;
    rt_pool_run(&st->pool, nt, rt_ann_assign_worker, &c);
}

typedef struct {
    const float *x;
    int64_t d, k;
    const int64_t *off;    /* k+1 CSR offsets */
    const int64_t *member; /* point indices grouped by cluster, ascending */
    float *cent;
    _Atomic int64_t next;
    _Atomic int oom;
} RtAnnUpdateCtx;

static void rt_ann_update_worker(void *vctx, int tid, int nthreads) {
    (void)tid; (void)nthreads;
    RtAnnUpdateCtx *c = (RtAnnUpdateCtx *)vctx;
    double *acc = (double *)malloc((size_t)c->d * sizeof(double));
    if (!acc) { atomic_store(&c->oom, 1); return; }
    for (;;) {
        int64_t cl = atomic_fetch_add_explicit(&c->next, 1, memory_order_relaxed);
        if (cl >= c->k) break;
        int64_t a = c->off[cl], b = c->off[cl + 1];
        if (a == b) continue;
        memset(acc, 0, (size_t)c->d * sizeof(double));
        for (int64_t p = a; p < b; ++p) {
            const float *xi = c->x + c->member[p] * c->d;
            int64_t j = 0;
#if defined(__AVX512F__)
            for (; j + 8 <= c->d; j += 8) {
                __m512d va = _mm512_loadu_pd(acc + j);
                __m512d vx = _mm512_cvtps_pd(_mm256_loadu_ps(xi + j));
                _mm512_storeu_pd(acc + j, _mm512_add_pd(va, vx));
            }
#endif
            for (; j < c->d; ++j) acc[j] = acc[j] + (double)xi[j];
        }
        double cnt = (double)(b - a);
        float *ce = c->cent + cl * c->d;
        for (int64_t j = 0; j < c->d; ++j) ce[j] = (float)(acc[j] / cnt);
    }
    free(acc);
}

/* Deterministic k-means; writes k x d centroids into cent. Requires n >= k >= 1.
 * When parallel is false, runs strictly on the caller thread (safe inside a pool worker). */
static bool rt_ann_kmeans_ex(RtState *st, const float *x, int64_t n, int64_t d, int64_t k, int iters, uint64_t seed,
                             int metric, float *cent, bool parallel, char *errcode, char *errbuf, size_t errsz) {
    if (k < 1 || n < k) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "k-means needs n >= k >= 1 training points");
    int64_t *perm = (int64_t *)malloc((size_t)n * sizeof(int64_t));
    int32_t *assign = (int32_t *)malloc((size_t)n * sizeof(int32_t));
    int64_t *off = (int64_t *)calloc((size_t)k + 1u, sizeof(int64_t));
    int64_t *cnt = (int64_t *)calloc((size_t)k, sizeof(int64_t));
    if (!perm || !assign || !off || !cnt) {
        free(perm); free(assign); free(off); free(cnt);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in k-means");
    }
    for (int64_t i = 0; i < n; ++i) perm[i] = i;
    uint32_t s = (uint32_t)(seed % 2147483646u) + 1u;
    for (int64_t i = 0; i < k; ++i) {
        uint32_t r = rt_ann_minstd_next(&s);
        int64_t j = i + (int64_t)((uint64_t)r % (uint64_t)(n - i));
        int64_t t = perm[i]; perm[i] = perm[j]; perm[j] = t;
    }
    for (int64_t c = 0; c < k; ++c) memcpy(cent + c * d, x + perm[c] * d, (size_t)d * sizeof(float));
    /* After the init, perm is reused as the cluster-grouped member list. */
    bool ok = true;
    for (int it = 0; it < iters && ok; ++it) {
        float *ct16 = rt_ann_pack_t16(cent, k, d);
        if (!ct16) { ok = false; rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in k-means"); break; }
        if (parallel) {
            rt_ann_assign_all(st, x, n, d, ct16, k, metric, assign);
        } else {
            RtAnnAssignCtx ac;
            ac.x = x; ac.n = n; ac.d = d; ac.k = k; ac.ct16 = ct16; ac.metric = metric; ac.assign = assign;
            atomic_store_explicit(&ac.next, 0, memory_order_relaxed);
            rt_ann_assign_worker(&ac, 0, 1);
        }
        free(ct16);
        memset(cnt, 0, (size_t)k * sizeof(int64_t));
        for (int64_t i = 0; i < n; ++i) cnt[assign[i]]++;
        off[0] = 0;
        for (int64_t c = 0; c < k; ++c) off[c + 1] = off[c] + cnt[c];
        memset(cnt, 0, (size_t)k * sizeof(int64_t));
        for (int64_t i = 0; i < n; ++i) {
            int32_t a = assign[i];
            perm[off[a] + cnt[a]] = i;
            cnt[a]++;
        }
        RtAnnUpdateCtx uc;
        uc.x = x; uc.d = d; uc.k = k; uc.off = off; uc.member = perm; uc.cent = cent;
        atomic_store_explicit(&uc.next, 0, memory_order_relaxed);
        atomic_store_explicit(&uc.oom, 0, memory_order_relaxed);
        if (parallel) {
            int nt = (n * d >= (int64_t)1 << 16) ? rt_ann_threads(st) : 1;
            rt_pool_run(&st->pool, nt, rt_ann_update_worker, &uc);
        } else {
            rt_ann_update_worker(&uc, 0, 1);
        }
        if (atomic_load(&uc.oom)) { ok = false; rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in k-means"); break; }
        /* Empty clusters: split the largest cluster (smallest index on ties), FAISS style. */
        const float eps = 1.0f / 1024.0f;
        for (int64_t c = 0; c < k; ++c) {
            if (cnt[c] != 0) continue;
            int64_t big = 0;
            for (int64_t b = 1; b < k; ++b) if (cnt[b] > cnt[big]) big = b;
            float *cb = cent + big * d, *cc = cent + c * d;
            for (int64_t j = 0; j < d; ++j) {
                float v = cb[j];
                if ((j & 1) == 0) { cc[j] = v * (1.0f + eps); cb[j] = v * (1.0f - eps); }
                else { cc[j] = v * (1.0f - eps); cb[j] = v * (1.0f + eps); }
                /* |v| near FLT_MAX: v * (1 + eps) overflows, so clamp to stay finite. */
                if (cc[j] > FLT_MAX) cc[j] = FLT_MAX;
                if (cc[j] < -FLT_MAX) cc[j] = -FLT_MAX;
                if (cb[j] > FLT_MAX) cb[j] = FLT_MAX;
                if (cb[j] < -FLT_MAX) cb[j] = -FLT_MAX;
            }
            cnt[c] = cnt[big] / 2;
            cnt[big] = cnt[big] - cnt[c];
        }
    }
    free(perm); free(assign); free(off); free(cnt);
    return ok;
}

static bool rt_ann_kmeans(RtState *st, const float *x, int64_t n, int64_t d, int64_t k, int iters, uint64_t seed,
                          int metric, float *cent, char *errcode, char *errbuf, size_t errsz) {
    return rt_ann_kmeans_ex(st, x, n, d, k, iters, seed, metric, cent, true, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * List storage helpers
 * ------------------------------------------------------------------------- */

static bool rt_ann_list_reserve(RtAnnIndex *ix, RtAnnList *L, int64_t need) {
    if (need < 0 || need > RT_ANN_MAX_NTOTAL) return false;
    if (need <= L->cap) return true;
    if (ix->readonly || ix->d <= 0) return false;
    int64_t nc = L->cap > 0 ? L->cap : 16;
    while (nc < need) {
        if (nc >= RT_ANN_MAX_NTOTAL / 2) { nc = RT_ANN_MAX_NTOTAL; break; }
        nc *= 2;
    }
    nc = rt_ann_round16(nc);
    if (nc > RT_ANN_MAX_NTOTAL) nc = RT_ANN_MAX_NTOTAL;
    if (nc < need) return false;
    size_t d = (size_t)ix->d;
    size_t id_bytes = 0;
    if (__builtin_mul_overflow((size_t)nc, sizeof(int64_t), &id_bytes)) return false;
    if (ix->type == RT_ANN_IVF_PQ) {
        if (ix->pq_m <= 0) return false;
        size_t cb = 0;
        if (__builtin_mul_overflow((size_t)nc, (size_t)ix->pq_m, &cb)) return false;
        size_t old_cb = (size_t)L->cap * (size_t)ix->pq_m;
        uint8_t *nco = (uint8_t *)realloc(L->codes, cb);
        if (!nco) return false;
        memset(nco + old_cb, 0, cb - old_cb);
        L->codes = nco;
        if (ix->store_raw) {
            size_t rb_elems = 0, rb = 0;
            if (__builtin_mul_overflow((size_t)nc, d, &rb_elems) ||
                __builtin_mul_overflow(rb_elems, sizeof(float), &rb))
                return false;
            float *nr = (float *)realloc(L->raw, rb);
            if (!nr) return false;
            L->raw = nr;
        }
    } else {
        size_t vb = 0, vbytes = 0;
        if (__builtin_mul_overflow((size_t)nc, d, &vb) ||
            __builtin_mul_overflow(vb, sizeof(float), &vbytes))
            return false;
        size_t old_vb = (size_t)L->cap * d;
        float *nv = (float *)realloc(L->vec, vbytes);
        if (!nv) return false;
        memset(nv + old_vb, 0, (vb - old_vb) * sizeof(float));
        L->vec = nv;
    }
    int64_t *ni = (int64_t *)realloc(L->ids, id_bytes);
    if (!ni) return false;
    L->ids = ni;
    L->cap = nc;
    return true;
}

/* -------------------------------------------------------------------------
 * Training
 * ------------------------------------------------------------------------- */

typedef struct {
    const float *res;
    int64_t n, d, M, ds;
    int iters;
    uint64_t seed;
    float *cb;
    _Atomic int64_t next;
    _Atomic int oom;
} RtAnnPqTrainCtx;

/* Trains independent PQ subquantizers in parallel without nested pool dispatches; each subquantizer
 * runs deterministic single-threaded k-means, producing bit-identical codebooks for any thread count. */
static void rt_ann_pq_train_worker(void *vctx, int tid, int nthreads) {
    (void)tid; (void)nthreads;
    RtAnnPqTrainCtx *c = (RtAnnPqTrainCtx *)vctx;
    float *sub = (float *)malloc((size_t)c->n * (size_t)c->ds * sizeof(float));
    if (!sub) { atomic_store(&c->oom, 1); return; }
    char ec[32], eb[64];
    for (;;) {
        int64_t m = atomic_fetch_add_explicit(&c->next, 1, memory_order_relaxed);
        if (m >= c->M || atomic_load_explicit(&c->oom, memory_order_relaxed)) break;
        for (int64_t i = 0; i < c->n; ++i) {
            memcpy(sub + i * c->ds, c->res + i * c->d + m * c->ds, (size_t)c->ds * sizeof(float));
        }
        if (!rt_ann_kmeans_ex(NULL, sub, c->n, c->ds, RT_ANN_PQ_KSUB, c->iters,
                              c->seed + 1u + (uint64_t)m, RT_ANN_L2,
                              c->cb + m * RT_ANN_PQ_KSUB * c->ds, false, ec, eb, sizeof(eb))) {
            atomic_store(&c->oom, 1);
            break;
        }
    }
    free(sub);
}

static bool rt_ann_train_pq(RtState *st, const RtAnnIndex *ix, const float *cent, const float *ct16,
                            const float *x, int64_t n, float **out_cb, float **out_cbt,
                            char *errcode, char *errbuf, size_t errsz) {
    int64_t d = ix->d, M = ix->pq_m, ds = ix->pq_dsub;
    if (n < RT_ANN_PQ_KSUB) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "IVF-PQ training needs n >= 256");
    int32_t *assign = (int32_t *)malloc((size_t)n * sizeof(int32_t));
    float *res = (float *)malloc((size_t)n * (size_t)d * sizeof(float));
    float *cb = (float *)malloc((size_t)M * RT_ANN_PQ_KSUB * (size_t)ds * sizeof(float));
    if (!assign || !res || !cb) {
        free(assign); free(res); free(cb);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in PQ training");
    }
    rt_ann_assign_all(st, x, n, d, ct16, ix->nlist, ix->metric, assign);
    for (int64_t i = 0; i < n; ++i) {
        const float *c = cent + (int64_t)assign[i] * d;
        const float *xi = x + i * d;
        float *ri = res + i * d;
        int64_t j = 0;
#if defined(__AVX512F__)
        for (; j + 16 <= d; j += 16) {
            _mm512_storeu_ps(ri + j, _mm512_sub_ps(_mm512_loadu_ps(xi + j), _mm512_loadu_ps(c + j)));
        }
#endif
        for (; j < d; ++j) ri[j] = xi[j] - c[j];
    }
    free(assign);
    if (!rt_ann_check_finite(res, n * d)) {
        free(res); free(cb);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "IVF-PQ residuals overflow f32 (|x - centroid| > FLT_MAX)");
    }
    bool ok = true;
    int nt = rt_ann_threads(st);
    int nt_pq = (nt < (int)M) ? nt : (int)M;
    if (nt_pq > 16) nt_pq = 16;
    if (nt_pq >= 2 && (size_t)n * (size_t)ds * sizeof(float) <= (32u << 20)) {
        RtAnnPqTrainCtx pc;
        pc.res = res; pc.n = n; pc.d = d; pc.M = M; pc.ds = ds;
        pc.iters = ix->iters; pc.seed = ix->seed; pc.cb = cb;
        atomic_store_explicit(&pc.next, 0, memory_order_relaxed);
        atomic_store_explicit(&pc.oom, 0, memory_order_relaxed);
        rt_pool_run(&st->pool, nt_pq, rt_ann_pq_train_worker, &pc);
        if (atomic_load(&pc.oom)) {
            ok = false;
            rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in PQ training");
        }
    } else {
        float *sub = (float *)malloc((size_t)n * (size_t)ds * sizeof(float));
        if (!sub) { free(res); free(cb); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in PQ training"); }
        for (int64_t m = 0; m < M && ok; ++m) {
            for (int64_t i = 0; i < n; ++i) memcpy(sub + i * ds, res + i * d + m * ds, (size_t)ds * sizeof(float));
            ok = rt_ann_kmeans(st, sub, n, ds, RT_ANN_PQ_KSUB, ix->iters, ix->seed + 1u + (uint64_t)m, RT_ANN_L2,
                               cb + m * RT_ANN_PQ_KSUB * ds, errcode, errbuf, errsz);
        }
        free(sub);
    }
    free(res);
    if (!ok) { free(cb); return false; }
    float *cbt = (float *)malloc((size_t)M * RT_ANN_PQ_KSUB * (size_t)ds * sizeof(float));
    if (!cbt) { free(cb); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in PQ training"); }
    for (int64_t m = 0; m < M; ++m) {
        float *t = rt_ann_pack_t16(cb + m * RT_ANN_PQ_KSUB * ds, RT_ANN_PQ_KSUB, ds);
        if (!t) { free(cb); free(cbt); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in PQ training"); }
        memcpy(cbt + m * RT_ANN_PQ_KSUB * ds, t, (size_t)RT_ANN_PQ_KSUB * (size_t)ds * sizeof(float));
        free(t);
    }
    *out_cb = cb;
    *out_cbt = cbt;
    return true;
}

static bool rt_ann_train(RtState *st, RtAnnIndex *ix, const float *x, int64_t n,
                         char *errcode, char *errbuf, size_t errsz) {
    if (ix->type == RT_ANN_FLAT || ix->type == RT_ANN_HNSW) return true;
    if (ix->ntotal > 0) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "cannot retrain a non-empty IVF index");
    if (n < ix->nlist) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "IVF training needs n >= nlist");
    if (ix->type == RT_ANN_IVF_PQ && n < RT_ANN_PQ_KSUB)
        return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "IVF-PQ training needs n >= 256");
    float *cent = (float *)malloc((size_t)ix->nlist * (size_t)ix->d * sizeof(float));
    if (!cent) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM allocating centroids");
    if (!rt_ann_kmeans(st, x, n, ix->d, ix->nlist, ix->iters, ix->seed, ix->metric, cent, errcode, errbuf, errsz)) {
        free(cent);
        return false;
    }
    float *ct16 = rt_ann_pack_t16(cent, ix->nlist, ix->d);
    if (!ct16) { free(cent); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM packing centroids"); }
    float *cb = NULL, *cbt = NULL;
    if (ix->type == RT_ANN_IVF_PQ && !rt_ann_train_pq(st, ix, cent, ct16, x, n, &cb, &cbt, errcode, errbuf, errsz)) {
        free(cent);
        free(ct16);
        return false;
    }
    free(ix->centroids); free(ix->cent_t16);
    ix->centroids = cent;
    ix->cent_t16 = ct16;
    if (ix->type == RT_ANN_IVF_PQ) {
        free(ix->codebooks); free(ix->cb_t16);
        ix->codebooks = cb;
        ix->cb_t16 = cbt;
    }
    ix->trained = true;
    return true;
}

/* -------------------------------------------------------------------------
 * HNSW construction
 * ------------------------------------------------------------------------- */

static inline uint64_t rt_ann_splitmix64(uint64_t z) {
    z += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

static int rt_ann_hnsw_level(uint64_t seed, int64_t pos, int M) {
    uint64_t r = rt_ann_splitmix64(seed ^ rt_ann_splitmix64((uint64_t)pos + 0x51ED2701ull));
    double u = (double)(r >> 11) * (1.0 / 9007199254740992.0);
    if (u <= 0.0) u = 1.0 / 9007199254740992.0;
    double ml = 1.0 / log((double)M);
    int lv = (int)floor(-log(u) * ml);
    if (lv < 0) lv = 0;
    if (lv > RT_ANN_HNSW_MAX_LEVEL) lv = RT_ANN_HNSW_MAX_LEVEL;
    return lv;
}

static inline int32_t *rt_ann_hnsw_links(RtAnnHnsw *g, int32_t pos, int level) {
    if (level == 0) return g->link0 + (int64_t)pos * (g->M0 + 1);
    return g->linkup[pos] + (int64_t)(level - 1) * (g->M + 1);
}

static bool rt_ann_hnsw_reserve(RtAnnIndex *ix, int64_t need) {
    RtAnnHnsw *g = &ix->hnsw;
    if (need < 0 || need > RT_ANN_MAX_NTOTAL) return false;
    if (need <= g->cap) return true;
    if (ix->readonly || ix->d <= 0 || g->M0 < 0) return false;
    int64_t nc = g->cap > 0 ? g->cap : 1024;
    while (nc < need) {
        if (nc >= RT_ANN_MAX_NTOTAL / 2) { nc = RT_ANN_MAX_NTOTAL; break; }
        nc *= 2;
    }
    if (nc > RT_ANN_MAX_NTOTAL) nc = RT_ANN_MAX_NTOTAL;
    if (nc < need) return false;
    size_t d = (size_t)ix->d;
    size_t stride0 = (size_t)g->M0 + 1u;
    size_t v_elems = 0, v_bytes = 0, id_bytes = 0, lv_bytes = 0, l0_elems = 0, l0_bytes = 0, lu_bytes = 0;
    if (__builtin_mul_overflow((size_t)nc, d, &v_elems) ||
        __builtin_mul_overflow(v_elems, sizeof(float), &v_bytes) ||
        __builtin_mul_overflow((size_t)nc, sizeof(int64_t), &id_bytes) ||
        __builtin_mul_overflow((size_t)nc, sizeof(int32_t), &lv_bytes) ||
        __builtin_mul_overflow((size_t)nc, stride0, &l0_elems) ||
        __builtin_mul_overflow(l0_elems, sizeof(int32_t), &l0_bytes) ||
        __builtin_mul_overflow((size_t)nc, sizeof(int32_t *), &lu_bytes))
        return false;
    float *nv = (float *)realloc(g->vec, v_bytes);
    if (!nv) return false;
    g->vec = nv;
    int64_t *ni = (int64_t *)realloc(g->ids, id_bytes);
    if (!ni) return false;
    g->ids = ni;
    int32_t *nl = (int32_t *)realloc(g->levels, lv_bytes);
    if (!nl) return false;
    g->levels = nl;
    int32_t *n0 = (int32_t *)realloc(g->link0, l0_bytes);
    if (!n0) return false;
    /* Zero the new link rows: unused slots are saved verbatim, so they must never carry heap bytes. */
    memset(n0 + (size_t)g->cap * stride0, 0,
           (size_t)(nc - g->cap) * stride0 * sizeof(int32_t));
    g->link0 = n0;
    int32_t **nu = (int32_t **)realloc(g->linkup, lu_bytes);
    if (!nu) return false;
    for (int64_t i = g->cap; i < nc; ++i) nu[i] = NULL;
    g->linkup = nu;
    g->cap = nc;
    return true;
}

/* Growable min-heap of (score, pos) used as the HNSW candidate queue. */
typedef struct {
    float *s;
    int32_t *p;
    int64_t n, cap;
} RtAnnMinQ;

static inline bool rt_ann_minq_before(float s1, int32_t p1, float s2, int32_t p2) {
    return s1 < s2 || (s1 == s2 && p1 < p2);
}

static bool rt_ann_minq_push(RtAnnMinQ *q, float s, int32_t p) {
    if (q->n == q->cap) {
        int64_t nc = 256;
        if (q->cap > 0) {
            if (q->cap > INT64_MAX / 2) return false;
            nc = q->cap * 2;
        }
        size_t s_bytes = 0, p_bytes = 0;
        if (__builtin_mul_overflow((size_t)nc, sizeof(float), &s_bytes) ||
            __builtin_mul_overflow((size_t)nc, sizeof(int32_t), &p_bytes))
            return false;
        float *ns = (float *)realloc(q->s, s_bytes);
        if (!ns) return false;
        q->s = ns;
        int32_t *np = (int32_t *)realloc(q->p, p_bytes);
        if (!np) return false;
        q->p = np;
        q->cap = nc;
    }
    int64_t i = q->n++;
    while (i > 0) {
        int64_t par = (i - 1) / 2;
        if (!rt_ann_minq_before(s, p, q->s[par], q->p[par])) break;
        q->s[i] = q->s[par]; q->p[i] = q->p[par];
        i = par;
    }
    q->s[i] = s; q->p[i] = p;
    return true;
}

static void rt_ann_minq_pop(RtAnnMinQ *q, float *s, int32_t *p) {
    *s = q->s[0]; *p = q->p[0];
    q->n--;
    if (q->n == 0) return;
    float ls = q->s[q->n];
    int32_t lp = q->p[q->n];
    int64_t i = 0;
    for (;;) {
        int64_t l = 2 * i + 1, r = l + 1, w = -1;
        if (l < q->n) w = l;
        if (r < q->n && rt_ann_minq_before(q->s[r], q->p[r], q->s[l], q->p[l])) w = r;
        if (w < 0 || !rt_ann_minq_before(q->s[w], q->p[w], ls, lp)) break;
        q->s[i] = q->s[w]; q->p[i] = q->p[w];
        i = w;
    }
    q->s[i] = ls; q->p[i] = lp;
}

/* Per-thread HNSW scratch: visited tags, candidate queue, result heap. */
typedef struct {
    uint8_t *visited;
    RtAnnMinQ cand;
    RtAnnHeap res;
    float *sel_s;
    int32_t *sel_p;
    int64_t sel_cap;
} RtAnnHnswScratch;

static bool rt_ann_visited_prepare(RtAnnIndex *ix, int tid, int64_t n) {
    if (n < 0 || n > INT64_MAX - 1024) return false;
    if (ix->visited_cap[tid] < n) {
        int64_t nc = n + 1024;
        uint8_t *nv = (uint8_t *)calloc((size_t)nc, sizeof(uint8_t));
        if (!nv) return false;
        free(ix->visited[tid]);
        ix->visited[tid] = nv;
        ix->visited_cap[tid] = nc;
        ix->visit_tag[tid] = 0;
    }
    return true;
}

static inline uint8_t rt_ann_next_tag(RtAnnIndex *ix, int tid) {
    ix->visit_tag[tid]++;
    if (ix->visit_tag[tid] == 0) {
        memset(ix->visited[tid], 0, (size_t)ix->visited_cap[tid] * sizeof(uint8_t));
        ix->visit_tag[tid] = 1;
    }
    return ix->visit_tag[tid];
}

static inline void rt_ann_prefetch_vec(const float *v, int64_t d) {
    const char *pv = (const char *)v;
    int64_t bytes = d * (int64_t)sizeof(float);
    if (bytes > 512) bytes = 512;
    for (int64_t off = 0; off < bytes; off += 64) __builtin_prefetch(pv + off, 0, 3);
}

/* Greedy descent at one upper level from *cur (ties: smaller pos). */
static void rt_ann_hnsw_greedy(RtAnnIndex *ix, const float *q, int level, int32_t *cur, float *cur_s) {
    RtAnnHnsw *g = &ix->hnsw;
    int64_t d = ix->d;
    int metric = ix->metric;
    bool changed = true;
    while (changed) {
        changed = false;
        int32_t *lk = rt_ann_hnsw_links(g, *cur, level);
        int32_t cnt = lk[0];
        int32_t i = 1;
        for (; i + 3 <= cnt; i += 4) {
            if (i + 7 <= cnt) {
                rt_ann_prefetch_vec(g->vec + (int64_t)lk[i + 4] * d, d);
                rt_ann_prefetch_vec(g->vec + (int64_t)lk[i + 5] * d, d);
                rt_ann_prefetch_vec(g->vec + (int64_t)lk[i + 6] * d, d);
                rt_ann_prefetch_vec(g->vec + (int64_t)lk[i + 7] * d, d);
            }
            int32_t e0 = lk[i], e1 = lk[i + 1], e2 = lk[i + 2], e3 = lk[i + 3];
            float s4[4];
            rt_ann_l16_score4(q, g->vec + (int64_t)e0 * d, g->vec + (int64_t)e1 * d,
                              g->vec + (int64_t)e2 * d, g->vec + (int64_t)e3 * d, d, metric, s4);
            int32_t es[4] = {e0, e1, e2, e3};
            for (int u = 0; u < 4; ++u) {
                if (rt_ann_minq_before(s4[u], es[u], *cur_s, *cur)) { *cur = es[u]; *cur_s = s4[u]; changed = true; }
            }
        }
        for (; i <= cnt; ++i) {
            int32_t e = lk[i];
            float s = rt_ann_l16_score(q, g->vec + (int64_t)e * d, d, metric);
            if (rt_ann_minq_before(s, e, *cur_s, *cur)) { *cur = e; *cur_s = s; changed = true; }
        }
    }
}

/* ef-bounded best-first search on one level; results land in sc->res. The heap is keyed by
 * (score, pos) during build (live != NULL) and when ids increase with pos (then pos order is id
 * order); otherwise queries key it by (score, user id), so ties at the ef boundary keep the
 * smaller user id like Flat and IVF. */
static bool rt_ann_hnsw_search_layer(RtAnnIndex *ix, RtAnnHnswScratch *sc, uint8_t tag, const float *q,
                                     int32_t ep, float ep_s, int level, int64_t ef,
                                     const uint8_t *filter, int64_t fbits, int64_t nlimit,
                                     const uint8_t *live) {
    RtAnnHnsw *g = &ix->hnsw;
    int64_t d = ix->d;
    int metric = ix->metric;
    const bool by_id = live == NULL && g->ids_unsorted;
    sc->cand.n = 0;
    sc->res.n = 0;
    sc->res.k = ef;
    sc->visited[ep] = tag;
    if (!rt_ann_minq_push(&sc->cand, ep_s, ep)) return false;
    if (!filter || rt_ann_allowed(filter, fbits, g->ids[ep])) rt_ann_heap_push(&sc->res, ep_s, by_id ? g->ids[ep] : ep, ep);
    int32_t unv[512];
    while (sc->cand.n > 0) {
        float cs; int32_t cp;
        rt_ann_minq_pop(&sc->cand, &cs, &cp);
        /* Queries stop only on a strictly worse score (hnswlib rule): the id key is unrelated to
         * graph position, and the queue only holds candidates that improved the heap. */
        if (sc->res.n >= ef && (by_id ? cs > sc->res.s[0] : rt_ann_after(cs, cp, sc->res.s[0], sc->res.id[0]))) break;
        if (sc->cand.n > 0) {
            __builtin_prefetch(rt_ann_hnsw_links(g, sc->cand.p[0], level), 0, 3);
        }
        int32_t *lk = rt_ann_hnsw_links(g, cp, level);
        int32_t cnt = lk[0];
        int32_t pos = 1;
        while (pos <= cnt) {
            int nunv = 0;
            /* Collect up to 512 unvisited neighbors, marking visited in exact list order and
             * issuing prefetches for the first batch so memory fetches overlap. */
            while (pos <= cnt && nunv < 512) {
                int32_t e = lk[pos++];
                if (pos + 2 <= cnt) {
                    int32_t nx = lk[pos + 2];
                    if (nx >= 0 && nx < nlimit) __builtin_prefetch(&sc->visited[nx], 0, 3);
                }
                if (e < 0 || e >= nlimit || sc->visited[e] == tag || (live && !live[e])) continue;
                sc->visited[e] = tag;
                unv[nunv++] = e;
                if (nunv <= 4) rt_ann_prefetch_vec(g->vec + (int64_t)e * d, d);
            }
            int u = 0;
            for (; u + 4 <= nunv; u += 4) {
                for (int pf = u + 4; pf < u + 8 && pf < nunv; ++pf) {
                    rt_ann_prefetch_vec(g->vec + (int64_t)unv[pf] * d, d);
                }
                int32_t e0 = unv[u], e1 = unv[u + 1], e2 = unv[u + 2], e3 = unv[u + 3];
                float s4[4];
                rt_ann_l16_score4(q, g->vec + (int64_t)e0 * d, g->vec + (int64_t)e1 * d,
                                  g->vec + (int64_t)e2 * d, g->vec + (int64_t)e3 * d, d, metric, s4);
                float ws = sc->res.n < ef ? INFINITY : sc->res.s[0];
                for (int r = 0; r < 4; ++r) {
                    float s = s4[r];
                    if (s > ws) continue;
                    int32_t e = unv[u + r];
                    if (sc->res.n < ef || s < sc->res.s[0] ||
                        (s == sc->res.s[0] && (by_id ? g->ids[e] : e) < sc->res.id[0])) {
                        if (!rt_ann_minq_push(&sc->cand, s, e)) return false;
                        if (!filter || rt_ann_allowed(filter, fbits, g->ids[e])) {
                            rt_ann_heap_push(&sc->res, s, by_id ? g->ids[e] : e, e);
                            if (sc->res.n >= ef) ws = sc->res.s[0];
                        }
                    }
                }
            }
            if (u + 2 <= nunv) {
                int32_t e0 = unv[u], e1 = unv[u + 1];
                float s2[2];
                rt_ann_l16_score2(q, g->vec + (int64_t)e0 * d, g->vec + (int64_t)e1 * d, d, metric, s2);
                for (int r = 0; r < 2; ++r) {
                    int32_t e = unv[u + r];
                    float s = s2[r];
                    if (sc->res.n < ef || s < sc->res.s[0] ||
                        (s == sc->res.s[0] && (by_id ? g->ids[e] : e) < sc->res.id[0])) {
                        if (!rt_ann_minq_push(&sc->cand, s, e)) return false;
                        if (!filter || rt_ann_allowed(filter, fbits, g->ids[e])) rt_ann_heap_push(&sc->res, s, by_id ? g->ids[e] : e, e);
                    }
                }
                u += 2;
            }
            for (; u < nunv; ++u) {
                int32_t e = unv[u];
                float s = rt_ann_l16_score(q, g->vec + (int64_t)e * d, d, metric);
                if (sc->res.n < ef || s < sc->res.s[0] ||
                    (s == sc->res.s[0] && (by_id ? g->ids[e] : e) < sc->res.id[0])) {
                    if (!rt_ann_minq_push(&sc->cand, s, e)) return false;
                    if (!filter || rt_ann_allowed(filter, fbits, g->ids[e])) rt_ann_heap_push(&sc->res, s, by_id ? g->ids[e] : e, e);
                }
            }
        }
    }
    return true;
}

static bool rt_ann_sel_reserve(RtAnnHnswScratch *sc, int64_t n) {
    if (sc->sel_cap >= n) return true;
    float *ns = (float *)realloc(sc->sel_s, (size_t)n * sizeof(float));
    if (!ns) return false;
    sc->sel_s = ns;
    int32_t *np = (int32_t *)realloc(sc->sel_p, (size_t)n * sizeof(int32_t));
    if (!np) return false;
    sc->sel_p = np;
    sc->sel_cap = n;
    return true;
}

/* hnswlib heuristic: keep candidate e (ascending order) unless a kept r is closer to e than the base. */
static int rt_ann_hnsw_heuristic(RtAnnIndex *ix, const float *cs, const int32_t *cp, int64_t nc, int maxm,
                                 int32_t *out) {
    RtAnnHnsw *g = &ix->hnsw;
    int nout = 0;
    for (int64_t i = 0; i < nc && nout < maxm; ++i) {
        bool good = true;
        const float *ve = g->vec + (int64_t)cp[i] * ix->d;
        for (int r = 0; r < nout; ++r) {
            float dr = rt_ann_l16_score(ve, g->vec + (int64_t)out[r] * ix->d, ix->d, ix->metric);
            if (dr < cs[i]) { good = false; break; }
        }
        if (good) out[nout++] = cp[i];
    }
    return nout;
}

typedef struct {
    RtAnnIndex *ix;
    const int32_t *ord; /* insertion order (level descending, then position) */
    int64_t b0, b1;     /* batch range within ord */
    int32_t entry;
    int max_level;
    int64_t nlimit;     /* storage bound for neighbor ids */
    const uint8_t *live; /* 1 for nodes already in the frozen graph */
    _Atomic int64_t next;
    _Atomic int oom;
    RtAnnHnswScratch sc[RT_POOL_MAX_THREADS];
} RtAnnBuildCtx;

static void rt_ann_hnsw_insert_one(RtAnnBuildCtx *c, RtAnnHnswScratch *sc, int tid, int64_t pos) {
    RtAnnIndex *ix = c->ix;
    RtAnnHnsw *g = &ix->hnsw;
    const float *q = g->vec + pos * ix->d;
    int L = g->levels[pos];
    if (c->entry < 0) return;
    int32_t cur = c->entry;
    float cur_s = rt_ann_l16_score(q, g->vec + (int64_t)cur * ix->d, ix->d, ix->metric);
    for (int l = c->max_level; l > L; --l) rt_ann_hnsw_greedy(ix, q, l, &cur, &cur_s);
    int top = L < c->max_level ? L : c->max_level;
    for (int l = top; l >= 0; --l) {
        uint8_t tag = rt_ann_next_tag(ix, tid);
        if (!rt_ann_hnsw_search_layer(ix, sc, tag, q, cur, cur_s, l, g->efc, NULL, 0, c->nlimit, c->live)) {
            atomic_store(&c->oom, 1);
            return;
        }
        rt_ann_heap_sort(&sc->res);
        int64_t nc = sc->res.n;
        if (!rt_ann_sel_reserve(sc, nc + 1)) { atomic_store(&c->oom, 1); return; }
        for (int64_t i = 0; i < nc; ++i) { sc->sel_s[i] = sc->res.s[i]; sc->sel_p[i] = (int32_t)sc->res.id[i]; }
        int32_t *lk = rt_ann_hnsw_links(g, (int32_t)pos, l);
        /* FAISS IndexHNSW: a new node keeps up to 2M neighbors at level 0 and M above. */
        int maxm = l == 0 ? g->M0 : g->M;
        int n = rt_ann_hnsw_heuristic(ix, sc->sel_s, sc->sel_p, nc, maxm, lk + 1);
        for (int i = n + 1; i <= maxm; ++i) lk[i] = 0;
        lk[0] = n;
        if (nc > 0) { cur = sc->sel_p[0]; cur_s = sc->sel_s[0]; }
    }
}

static void rt_ann_build_search_worker(void *vctx, int tid, int nthreads) {
    (void)nthreads;
    RtAnnBuildCtx *c = (RtAnnBuildCtx *)vctx;
    RtAnnHnswScratch *sc = &c->sc[tid];
    sc->visited = c->ix->visited[tid];
    for (;;) {
        int64_t p = atomic_fetch_add_explicit(&c->next, 1, memory_order_relaxed);
        if (p >= c->b1 - c->b0) break;
        if (atomic_load_explicit(&c->oom, memory_order_relaxed)) break;
        rt_ann_hnsw_insert_one(c, sc, tid, c->ord[c->b0 + p]);
    }
}

typedef struct {
    int32_t level;
    int32_t target;
    int32_t src;
    int32_t seq; /* insertion rank of src within its batch */
} RtAnnEdge;

static int rt_ann_edge_cmp(const void *a, const void *b) {
    const RtAnnEdge *x = (const RtAnnEdge *)a, *y = (const RtAnnEdge *)b;
    if (x->level != y->level) return x->level < y->level ? -1 : 1;
    if (x->target != y->target) return x->target < y->target ? -1 : 1;
    if (x->seq != y->seq) return x->seq < y->seq ? -1 : 1;
    return 0;
}

typedef struct {
    RtAnnIndex *ix;
    const RtAnnEdge *edges;
    const int64_t *gstart; /* group starts, ngroups+1 */
    int64_t ngroups;
    _Atomic int64_t next;
    _Atomic int oom;
    RtAnnHnswScratch *sc;
} RtAnnLinkCtx;

static void rt_ann_build_link_worker(void *vctx, int tid, int nthreads) {
    (void)nthreads;
    RtAnnLinkCtx *c = (RtAnnLinkCtx *)vctx;
    RtAnnIndex *ix = c->ix;
    RtAnnHnsw *g = &ix->hnsw;
    RtAnnHnswScratch *sc = &c->sc[tid];
    int32_t tmp[2 * RT_ANN_HNSW_MAX_M + 2];
    for (;;) {
        int64_t gi = atomic_fetch_add_explicit(&c->next, 1, memory_order_relaxed);
        if (gi >= c->ngroups) break;
        for (int64_t e = c->gstart[gi]; e < c->gstart[gi + 1]; ++e) {
            const RtAnnEdge *ed = &c->edges[e];
            int lvl = ed->level;
            int maxm = lvl == 0 ? g->M0 : g->M;
            int32_t *lk = rt_ann_hnsw_links(g, ed->target, lvl);
            int32_t cnt = lk[0];
            bool dup = false;
            for (int32_t i = 1; i <= cnt; ++i) if (lk[i] == ed->src) { dup = true; break; }
            if (dup) continue;
            if (cnt < maxm) { lk[cnt + 1] = ed->src; lk[0] = cnt + 1; continue; }
            if (!rt_ann_sel_reserve(sc, (int64_t)cnt + 1)) { atomic_store(&c->oom, 1); return; }
            const float *vt = g->vec + (int64_t)ed->target * ix->d;
            RtAnnHeap *h = &sc->res;
            h->n = 0; h->k = cnt + 1;
            for (int32_t i = 1; i <= cnt; ++i) {
                rt_ann_heap_push(h, rt_ann_l16_score(vt, g->vec + (int64_t)lk[i] * ix->d, ix->d, ix->metric), lk[i], 0);
            }
            rt_ann_heap_push(h, rt_ann_l16_score(vt, g->vec + (int64_t)ed->src * ix->d, ix->d, ix->metric), ed->src, 0);
            rt_ann_heap_sort(h);
            for (int64_t i = 0; i < h->n; ++i) { sc->sel_s[i] = h->s[i]; sc->sel_p[i] = (int32_t)h->id[i]; }
            int n = rt_ann_hnsw_heuristic(ix, sc->sel_s, sc->sel_p, h->n, maxm, tmp);
            for (int i = 0; i < n; ++i) lk[i + 1] = tmp[i];
            /* Pruning may shrink the list: clear the dropped tail so saved files stay canonical. */
            for (int32_t i = n + 1; i <= cnt; ++i) lk[i] = 0;
            lk[0] = n;
        }
    }
}

static void rt_ann_scratch_free(RtAnnHnswScratch *sc) {
    free(sc->cand.s); free(sc->cand.p);
    rt_ann_heap_free(&sc->res);
    free(sc->sel_s); free(sc->sel_p);
    memset(sc, 0, sizeof(*sc));
}

/* Inserts positions [p0, p1) (vectors/ids/levels already stored) in deterministic batches.
 * Like FAISS hnsw_add_vertices, nodes are inserted highest level first (ties: position order).
 * Each batch searches a frozen graph in parallel, then reverse links are applied per
 * (level, target) group in insertion order, so the graph never depends on the thread count.
 * Every new node starts with empty link lists, so a mid-build OOM leaves a memory-safe graph
 * (unlinked nodes are simply unreachable). */
static bool rt_ann_hnsw_build(RtState *st, RtAnnIndex *ix, int64_t p0, int64_t p1,
                              char *errcode, char *errbuf, size_t errsz) {
    RtAnnHnsw *g = &ix->hnsw;
    int64_t nn = p1 - p0;
    int nt = rt_ann_threads(st);
    int32_t *ord = (int32_t *)malloc((size_t)(nn > 0 ? nn : 1) * sizeof(int32_t));
    uint8_t *live = (uint8_t *)calloc((size_t)(p1 > 0 ? p1 : 1), 1);
    RtAnnBuildCtx *c = (RtAnnBuildCtx *)calloc(1, sizeof(RtAnnBuildCtx));
    bool ok = ord && live && c;
    for (int64_t p = p0; p < p1 && ok; ++p) {
        int L = g->levels[p];
        g->link0[p * (g->M0 + 1)] = 0;
        if (L > 0) {
            g->linkup[p] = (int32_t *)calloc((size_t)L * (size_t)(g->M + 1), sizeof(int32_t));
            if (!g->linkup[p]) ok = false;
        }
    }
    for (int t = 0; t < nt && ok; ++t) {
        if (!rt_ann_visited_prepare(ix, t, p1)) ok = false;
        if (ok && !rt_ann_heap_alloc(&c->sc[t].res, (int64_t)g->efc > 2 * g->M0 + 2 ? g->efc : 2 * g->M0 + 2)) ok = false;
    }
    if (!ok) {
        if (c) for (int t = 0; t < nt; ++t) rt_ann_scratch_free(&c->sc[t]);
        free(c); free(ord); free(live);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in HNSW build setup");
    }
    /* Stable counting sort by level, highest first. */
    {
        int64_t cnt[RT_ANN_HNSW_MAX_LEVEL + 2];
        memset(cnt, 0, sizeof(cnt));
        for (int64_t p = p0; p < p1; ++p) cnt[RT_ANN_HNSW_MAX_LEVEL - g->levels[p] + 1]++;
        for (int i = 1; i < RT_ANN_HNSW_MAX_LEVEL + 2; ++i) cnt[i] += cnt[i - 1];
        for (int64_t p = p0; p < p1; ++p) ord[cnt[RT_ANN_HNSW_MAX_LEVEL - g->levels[p]]++] = (int32_t)p;
    }
    for (int64_t p = 0; p < p0; ++p) live[p] = 1;
    int64_t maxb = RT_ANN_HNSW_MAX_BATCH;
    RtAnnEdge *edges = NULL;
    int64_t *gstart = NULL;
    size_t ecap = 0;
    int64_t oi = 0;
    while (oi < nn && ok) {
        int64_t in_graph = p0 + oi;
        int64_t bs = in_graph / 16;
        if (bs < 1) bs = 1;
        if (bs > maxb) bs = maxb;
        if (g->entry < 0) bs = 1;
        int64_t ob1 = oi + bs < nn ? oi + bs : nn;
        c->ix = ix; c->ord = ord; c->b0 = oi; c->b1 = ob1;
        c->entry = g->entry; c->max_level = g->max_level; c->nlimit = p1; c->live = live;
        atomic_store_explicit(&c->next, 0, memory_order_relaxed);
        atomic_store_explicit(&c->oom, 0, memory_order_relaxed);
        rt_pool_run(&st->pool, (ob1 - oi) >= 4 ? nt : 1, rt_ann_build_search_worker, c);
        if (atomic_load(&c->oom)) { ok = false; break; }
        /* Reverse links, grouped by (level, target) and applied in insertion order. */
        size_t ne = 0;
        for (int64_t i = oi; i < ob1; ++i) {
            int32_t p = ord[i];
            int top = g->entry < 0 ? -1 : (g->levels[p] < g->max_level ? g->levels[p] : g->max_level);
            for (int l = 0; l <= top; ++l) ne += (size_t)rt_ann_hnsw_links(g, p, l)[0];
        }
        if (ne > ecap) {
            free(edges); free(gstart);
            ecap = ne + 1024;
            edges = (RtAnnEdge *)malloc(ecap * sizeof(RtAnnEdge));
            gstart = (int64_t *)malloc((ecap + 1) * sizeof(int64_t));
            if (!edges || !gstart) { ok = false; break; }
        }
        size_t ei = 0;
        for (int64_t i = oi; i < ob1; ++i) {
            int32_t p = ord[i];
            int top = g->entry < 0 ? -1 : (g->levels[p] < g->max_level ? g->levels[p] : g->max_level);
            for (int l = 0; l <= top; ++l) {
                int32_t *lk = rt_ann_hnsw_links(g, p, l);
                for (int32_t j = 1; j <= lk[0]; ++j) {
                    edges[ei].level = l; edges[ei].target = lk[j]; edges[ei].src = p;
                    edges[ei].seq = (int32_t)(i - oi);
                    ei++;
                }
            }
        }
        if (ne > 0) {
            qsort(edges, ne, sizeof(RtAnnEdge), rt_ann_edge_cmp);
            int64_t ng = 0;
            for (size_t e = 0; e < ne; ++e) {
                if (e == 0 || edges[e].level != edges[e - 1].level || edges[e].target != edges[e - 1].target) gstart[ng++] = (int64_t)e;
            }
            gstart[ng] = (int64_t)ne;
            RtAnnLinkCtx lc;
            lc.ix = ix; lc.edges = edges; lc.gstart = gstart; lc.ngroups = ng; lc.sc = c->sc;
            atomic_store_explicit(&lc.next, 0, memory_order_relaxed);
            atomic_store_explicit(&lc.oom, 0, memory_order_relaxed);
            rt_pool_run(&st->pool, ng >= 64 ? nt : 1, rt_ann_build_link_worker, &lc);
            if (atomic_load(&lc.oom)) { ok = false; break; }
        }
        for (int64_t i = oi; i < ob1; ++i) {
            int32_t p = ord[i];
            live[p] = 1;
            if (g->entry < 0 || g->levels[p] > g->max_level) { g->entry = p; g->max_level = g->levels[p]; }
        }
        oi = ob1;
    }
    /* All new nodes are valid (possibly unlinked) graph members from here on. */
    ix->ntotal = p1;
    for (int t = 0; t < nt; ++t) rt_ann_scratch_free(&c->sc[t]);
    free(c); free(edges); free(gstart); free(ord); free(live);
    if (!ok) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in HNSW build (graph partially linked)");
    return true;
}

/* -------------------------------------------------------------------------
 * Add
 * ------------------------------------------------------------------------- */

typedef struct {
    RtAnnIndex *ix;
    const float *x;
    int64_t n;
    int32_t *assign;
    uint8_t *codes; /* n x M */
    _Atomic int64_t next;
    _Atomic int oom, range;
} RtAnnEncodeCtx;

static void rt_ann_encode_worker(void *vctx, int tid, int nthreads) {
    (void)tid; (void)nthreads;
    RtAnnEncodeCtx *c = (RtAnnEncodeCtx *)vctx;
    RtAnnIndex *ix = c->ix;
    int64_t d = ix->d, M = ix->pq_m, ds = ix->pq_dsub;
    float *res = (float *)malloc((size_t)8u * (size_t)d * sizeof(float));
    if (!res) { atomic_store(&c->oom, 1); return; }
    for (;;) {
        int64_t i0 = atomic_fetch_add_explicit(&c->next, 32, memory_order_relaxed);
        if (i0 >= c->n) break;
        int64_t i1 = i0 + 32 < c->n ? i0 + 32 : c->n;
        int64_t i = i0;
#if defined(__AVX512F__)
        for (; i + 8 <= i1; i += 8) {
            rt_ann_best_centroid_q8(c->x + i * d, d, ix->cent_t16, d, ix->nlist, ix->metric, c->assign + i);
            if (ix->type != RT_ANN_IVF_PQ) continue;
            for (int q = 0; q < 8; ++q) {
                const float *xi = c->x + (i + q) * d;
                const float *ce = ix->centroids + (int64_t)c->assign[i + q] * d;
                float *rq = res + (int64_t)q * d;
                int64_t j = 0;
                for (; j + 16 <= d; j += 16) {
                    _mm512_storeu_ps(rq + j, _mm512_sub_ps(_mm512_loadu_ps(xi + j), _mm512_loadu_ps(ce + j)));
                }
                for (; j < d; ++j) rq[j] = xi[j] - ce[j];
            }
            if (!rt_ann_check_finite(res, 8 * d)) goto overflow;
            for (int64_t m = 0; m < M; ++m) {
                int32_t c8[8];
                rt_ann_best_centroid_q8(res + m * ds, d, ix->cb_t16 + m * RT_ANN_PQ_KSUB * ds,
                                        ds, RT_ANN_PQ_KSUB, RT_ANN_L2, c8);
                for (int q = 0; q < 8; ++q) c->codes[(i + q) * M + m] = (uint8_t)c8[q];
            }
        }
#endif
        for (; i < i1; ++i) {
            const float *xi = c->x + i * d;
            int32_t a = rt_ann_best_centroid(xi, ix->cent_t16, d, ix->nlist, ix->metric, NULL);
            c->assign[i] = a;
            if (ix->type != RT_ANN_IVF_PQ) continue;
            const float *ce = ix->centroids + (int64_t)a * d;
            for (int64_t j = 0; j < d; ++j) res[j] = xi[j] - ce[j];
            if (!rt_ann_check_finite(res, d)) goto overflow;
            for (int64_t m = 0; m < M; ++m) {
                int32_t code = rt_ann_best_centroid(res + m * ds, ix->cb_t16 + m * RT_ANN_PQ_KSUB * ds, ds,
                                                    RT_ANN_PQ_KSUB, RT_ANN_L2, NULL);
                c->codes[i * M + m] = (uint8_t)code;
            }
        }
    }
    free(res);
    return;
overflow:
    /* Finite inputs and centroids can still produce an unrepresentable residual. */
    atomic_store_explicit(&c->range, 1, memory_order_relaxed);
    free(res);
}

static bool rt_ann_add(RtState *st, RtAnnIndex *ix, const float *x, int64_t n, const int64_t *ids,
                       char *errcode, char *errbuf, size_t errsz) {
    if (ix->readonly) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "index is read-only (mmap load)");
    if (!ix->trained) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "index must be trained before ANN_ADD");
    if (n == 0) return true;
    if (n > RT_ANN_MAX_NTOTAL - ix->ntotal) return rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "index would exceed max ntotal");
    int64_t base = ix->ntotal;
    int64_t new_max = ix->max_id;
    for (int64_t i = 0; i < n; ++i) {
        int64_t id = ids ? ids[i] : base + i;
        if (id < 0 || id > RT_ANN_MAX_ID) return rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "ANN id out of range [0, 2^60)");
        if (id > new_max) new_max = id;
    }
    int64_t d = ix->d;
    if (ix->type == RT_ANN_HNSW) {
        RtAnnHnsw *g = &ix->hnsw;
        if (!rt_ann_hnsw_reserve(ix, base + n)) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM growing HNSW storage");
        memcpy(g->vec + base * d, x, (size_t)n * (size_t)d * sizeof(float));
        for (int64_t i = 0; i < n; ++i) {
            g->ids[base + i] = ids ? ids[i] : base + i;
            if (base + i > 0 && g->ids[base + i] <= g->ids[base + i - 1]) g->ids_unsorted = true;
            g->levels[base + i] = rt_ann_hnsw_level(ix->seed, base + i, g->M);
            g->linkup[base + i] = NULL;
        }
        if (!rt_ann_hnsw_build(st, ix, base, base + n, errcode, errbuf, errsz)) {
            if (ix->ntotal == base) {
                /* Setup failed before any graph change: drop the staged nodes entirely. */
                for (int64_t p = base; p < base + n; ++p) { free(g->linkup[p]); g->linkup[p] = NULL; }
            } else {
                ix->max_id = new_max;
            }
            return false;
        }
        ix->max_id = new_max;
        return true;
    }
    if (ix->type == RT_ANN_FLAT) {
        RtAnnList *L = &ix->lists[0];
        if (!rt_ann_list_reserve(ix, L, L->n + n)) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM growing flat storage");
        for (int64_t i = 0; i < n; ++i) {
            int64_t p = L->n + i;
            float *blk = L->vec + (p / 16) * d * 16;
            for (int64_t j = 0; j < d; ++j) blk[j * 16 + (p % 16)] = x[i * d + j];
            L->ids[p] = ids ? ids[i] : base + i;
        }
        L->n += n;
        ix->ntotal += n;
        ix->max_id = new_max;
        return true;
    }
    int32_t *assign = (int32_t *)malloc((size_t)n * sizeof(int32_t));
    uint8_t *codes = NULL;
    if (ix->type == RT_ANN_IVF_PQ) codes = (uint8_t *)malloc((size_t)n * (size_t)ix->pq_m);
    if (!assign || (ix->type == RT_ANN_IVF_PQ && !codes)) {
        free(assign); free(codes);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in ANN_ADD");
    }
    RtAnnEncodeCtx ec;
    ec.ix = ix; ec.x = x; ec.n = n; ec.assign = assign; ec.codes = codes;
    atomic_store_explicit(&ec.next, 0, memory_order_relaxed);
    atomic_store_explicit(&ec.oom, 0, memory_order_relaxed);
    atomic_store_explicit(&ec.range, 0, memory_order_relaxed);
    rt_pool_run(&st->pool, n >= 64 ? rt_ann_threads(st) : 1, rt_ann_encode_worker, &ec);
    if (atomic_load(&ec.oom) || atomic_load(&ec.range)) {
        free(assign); free(codes);
        if (atomic_load(&ec.range))
            return rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "IVF-PQ append residual overflow");
        return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in ANN_ADD encode");
    }
    /* Reserve every touched list first so a failure leaves the index unchanged. */
    int64_t *cnt = (int64_t *)calloc((size_t)ix->nlist, sizeof(int64_t));
    if (!cnt) { free(assign); free(codes); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in ANN_ADD"); }
    for (int64_t i = 0; i < n; ++i) cnt[assign[i]]++;
    for (int64_t l = 0; l < ix->nlist; ++l) {
        if (cnt[l] > 0 && !rt_ann_list_reserve(ix, &ix->lists[l], ix->lists[l].n + cnt[l])) {
            free(cnt); free(assign); free(codes);
            return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM growing inverted list");
        }
    }
    free(cnt);
    int64_t M = ix->pq_m;
    for (int64_t i = 0; i < n; ++i) {
        RtAnnList *L = &ix->lists[assign[i]];
        int64_t p = L->n;
        if (ix->type == RT_ANN_IVF_PQ) {
            uint8_t *cb = L->codes + (p / 16) * M * 16;
            for (int64_t m = 0; m < M; ++m) cb[m * 16 + (p % 16)] = codes[i * M + m];
            if (ix->store_raw) memcpy(L->raw + p * d, x + i * d, (size_t)d * sizeof(float));
        } else {
            float *blk = L->vec + (p / 16) * d * 16;
            for (int64_t j = 0; j < d; ++j) blk[j * 16 + (p % 16)] = x[i * d + j];
        }
        L->ids[p] = ids ? ids[i] : base + i;
        L->n = p + 1;
    }
    ix->ntotal += n;
    ix->max_id = new_max;
    free(assign); free(codes);
    return true;
}

/* -------------------------------------------------------------------------
 * Search
 * ------------------------------------------------------------------------- */

typedef struct {
    RtAnnIndex *ix;
    const float *q;
    int64_t nq, k, nprobe, ef, rerank;
    const uint8_t *filter;
    int64_t fbits;
    const float *rr_src;
    int64_t rr_rows;
    float *out_d;
    int64_t *out_l;
    _Atomic int64_t next;
    _Atomic int oom;
} RtAnnSearchCtx;

static void rt_ann_emit(RtAnnSearchCtx *c, int64_t qi, RtAnnHeap *h) {
    rt_ann_heap_sort(h);
    int64_t k = c->k;
    float pad = c->ix->metric == RT_ANN_L2 ? INFINITY : -INFINITY;
    for (int64_t i = 0; i < k; ++i) {
        if (i < h->n) {
            float s = h->s[i];
            c->out_d[qi * k + i] = c->ix->metric == RT_ANN_L2 ? s : -s;
            c->out_l[qi * k + i] = h->id[i];
        } else {
            c->out_d[qi * k + i] = pad;
            c->out_l[qi * k + i] = -1;
        }
    }
}

#if defined(__AVX512F__)
/* SIMD top-K pruning of one 16-lane ZMM of SEQ raw distances against heap h.
 * Visits any admitting lanes in ascending lane order for exact tie-break parity. */
static inline void rt_ann_prune_zmm16(RtAnnHeap *h, __m512 raw_v, const int64_t *ids_blk,
                                      int lim, int metric, const uint8_t *filter, int64_t fbits) {
    if (h->k <= 0 || lim <= 0) return;
    unsigned valid = (lim >= 16) ? 0xFFFFu : ((1u << (unsigned)lim) - 1u);
    unsigned mask;
    if (h->n == h->k && isfinite(h->s[0])) {
        if (metric == RT_ANN_L2) {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(h->s[0]), _CMP_LE_OQ) & valid;
        } else {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(-h->s[0]), _CMP_GE_OQ) & valid;
        }
        if (mask == 0) return;
    } else {
        mask = valid;
    }
    _Alignas(64) float tmp[16];
    _mm512_store_ps(tmp, raw_v);
    while (mask) {
        int lane = __builtin_ctz(mask);
        mask &= mask - 1u;
        int64_t id = ids_blk[lane];
        float s = rt_ann_raw_to_score(tmp[lane], metric);
        if (!rt_ann_heap_admits(h, s, id)) continue;
        if (!rt_ann_allowed(filter, fbits, id)) continue;
        rt_ann_heap_push(h, s, id, 0);
    }
}

/* SIMD top-K pruning for sequential ids [base_id, base_id + lim) with no filter (coarse quantizer). */
static inline void rt_ann_prune_zmm16_seq(RtAnnHeap *h, __m512 raw_v, int64_t base_id,
                                          int lim, int metric) {
    if (h->k <= 0 || lim <= 0) return;
    unsigned valid = (lim >= 16) ? 0xFFFFu : ((1u << (unsigned)lim) - 1u);
    unsigned mask;
    if (h->n == h->k && isfinite(h->s[0])) {
        if (metric == RT_ANN_L2) {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(h->s[0]), _CMP_LE_OQ) & valid;
        } else {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(-h->s[0]), _CMP_GE_OQ) & valid;
        }
        if (mask == 0) return;
    } else {
        mask = valid;
    }
    _Alignas(64) float tmp[16];
    _mm512_store_ps(tmp, raw_v);
    while (mask) {
        int lane = __builtin_ctz(mask);
        mask &= mask - 1u;
        int64_t id = base_id + lane;
        float s = rt_ann_raw_to_score(tmp[lane], metric);
        if (!rt_ann_heap_admits(h, s, id)) continue;
        rt_ann_heap_push(h, s, id, 0);
    }
}

/* SIMD top-K pruning for IVF-PQ ADC block carrying (list l, pos) aux payload. */
static inline void rt_ann_prune_zmm16_pq(RtAnnHeap *h, __m512 raw_v, const int64_t *ids_blk,
                                         int64_t list_id, int64_t base_pos, int lim, int metric,
                                         const uint8_t *filter, int64_t fbits) {
    if (h->k <= 0 || lim <= 0) return;
    unsigned valid = (lim >= 16) ? 0xFFFFu : ((1u << (unsigned)lim) - 1u);
    unsigned mask;
    if (h->n == h->k && isfinite(h->s[0])) {
        if (metric == RT_ANN_L2) {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(h->s[0]), _CMP_LE_OQ) & valid;
        } else {
            mask = (unsigned)_mm512_cmp_ps_mask(raw_v, _mm512_set1_ps(-h->s[0]), _CMP_GE_OQ) & valid;
        }
        if (mask == 0) return;
    } else {
        mask = valid;
    }
    _Alignas(64) float tmp[16];
    _mm512_store_ps(tmp, raw_v);
    while (mask) {
        int lane = __builtin_ctz(mask);
        mask &= mask - 1u;
        int64_t pos = base_pos + lane;
        int64_t id = ids_blk[lane];
        float s = rt_ann_raw_to_score(tmp[lane], metric);
        if (!rt_ann_heap_admits(h, s, id)) continue;
        if (!rt_ann_allowed(filter, fbits, id)) continue;
        rt_ann_heap_push(h, s, id, (int64_t)(((uint64_t)list_id << 32) | (uint64_t)pos));
    }
}

/* 8-block T16 SEQ-order raw distance kernel returning 8 live ZMMs (zero intermediate memory).
 * `live` counts the real vectors from the first block; when the last block is only partly live the
 * masked per-block path runs instead, so no zero-padding lane is ever squared. */
static inline void rt_ann_t16_raw8_zmm(const float *q, const float *blk, int64_t d, int64_t live,
                                       int metric, __m512 out[8]) {
    const int64_t bs = d * 16;
    if (live < 128) {
        for (int u = 0; u < 8; ++u) {
            __mmask16 m = rt_ann_blk_mask(live, u);
            __m512 au = _mm512_setzero_ps();
            if (m != (__mmask16)0u) {
                const float *bu = blk + (int64_t)u * bs;
                for (int64_t j = 0; j < d; ++j) {
                    au = rt_ann_t16_acc_masked(au, _mm512_set1_ps(q[j]), bu + j * 16, m, metric);
                }
            }
            out[u] = au;
        }
        return;
    }
    __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps();
    __m512 a2 = _mm512_setzero_ps(), a3 = _mm512_setzero_ps();
    __m512 a4 = _mm512_setzero_ps(), a5 = _mm512_setzero_ps();
    __m512 a6 = _mm512_setzero_ps(), a7 = _mm512_setzero_ps();
    const float *b0 = blk, *b1 = blk + bs, *b2 = blk + 2 * bs, *b3 = blk + 3 * bs;
    const float *b4 = blk + 4 * bs, *b5 = blk + 5 * bs, *b6 = blk + 6 * bs, *b7 = blk + 7 * bs;
    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            __m512 qj = _mm512_set1_ps(q[j]);
            __m512 t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(b0 + j * 16));
            __m512 t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(b1 + j * 16));
            __m512 t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(b2 + j * 16));
            __m512 t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(b3 + j * 16));
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(t2, t2));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(t3, t3));
            __m512 t4 = _mm512_sub_ps(qj, _mm512_loadu_ps(b4 + j * 16));
            __m512 t5 = _mm512_sub_ps(qj, _mm512_loadu_ps(b5 + j * 16));
            __m512 t6 = _mm512_sub_ps(qj, _mm512_loadu_ps(b6 + j * 16));
            __m512 t7 = _mm512_sub_ps(qj, _mm512_loadu_ps(b7 + j * 16));
            a4 = _mm512_add_ps(a4, _mm512_mul_ps(t4, t4));
            a5 = _mm512_add_ps(a5, _mm512_mul_ps(t5, t5));
            a6 = _mm512_add_ps(a6, _mm512_mul_ps(t6, t6));
            a7 = _mm512_add_ps(a7, _mm512_mul_ps(t7, t7));
        }
    } else {
        for (int64_t j = 0; j < d; ++j) {
            __m512 qj = _mm512_set1_ps(q[j]);
            a0 = _mm512_add_ps(a0, _mm512_mul_ps(qj, _mm512_loadu_ps(b0 + j * 16)));
            a1 = _mm512_add_ps(a1, _mm512_mul_ps(qj, _mm512_loadu_ps(b1 + j * 16)));
            a2 = _mm512_add_ps(a2, _mm512_mul_ps(qj, _mm512_loadu_ps(b2 + j * 16)));
            a3 = _mm512_add_ps(a3, _mm512_mul_ps(qj, _mm512_loadu_ps(b3 + j * 16)));
            a4 = _mm512_add_ps(a4, _mm512_mul_ps(qj, _mm512_loadu_ps(b4 + j * 16)));
            a5 = _mm512_add_ps(a5, _mm512_mul_ps(qj, _mm512_loadu_ps(b5 + j * 16)));
            a6 = _mm512_add_ps(a6, _mm512_mul_ps(qj, _mm512_loadu_ps(b6 + j * 16)));
            a7 = _mm512_add_ps(a7, _mm512_mul_ps(qj, _mm512_loadu_ps(b7 + j * 16)));
        }
    }
    out[0] = a0; out[1] = a1; out[2] = a2; out[3] = a3;
    out[4] = a4; out[5] = a5; out[6] = a6; out[7] = a7;
}

/* 6-query x 4-T16-block register-blocked SEQ-order microkernel with fused SIMD top-K pruning.
 * Holds 24 ZMM accumulators in registers, shares each DB vector load across 6 queries, and
 * prunes against each query's heap directly from ZMM without writing rejected scores to memory. */
static inline void rt_ann_flat_6x4_prune_avx512(const float *qbase, const float *blk,
                                                const int64_t *ids_base, int64_t rem_vecs,
                                                int64_t d, int metric, RtAnnHeap *hs,
                                                const uint8_t *filter, int64_t fbits) {
    const int64_t bs = d * 16;
    const float *q0 = qbase, *q1 = qbase + d, *q2 = qbase + 2 * d;
    const float *q3 = qbase + 3 * d, *q4 = qbase + 4 * d, *q5 = qbase + 5 * d;
    const float *b0 = blk, *b1 = blk + bs, *b2 = blk + 2 * bs, *b3 = blk + 3 * bs;

    /* A group whose last block is only partly live routes through the masked kernel, which keeps the
     * same per-(query, block) SEQ accumulation order and skips the zero-padding lanes. */
    if (rem_vecs < 64) {
        float tmp[64];
        for (int r = 0; r < 6; ++r) {
            rt_ann_t16_raw(qbase + (int64_t)r * d, blk, d, 4, rem_vecs, metric, tmp);
            for (int u = 0; u < 4; ++u) {
                int64_t rem = rem_vecs - (int64_t)u * 16;
                int lim = rem >= 16 ? 16 : (rem > 0 ? (int)rem : 0);
                rt_ann_prune_zmm16(&hs[r], _mm512_loadu_ps(tmp + u * 16), ids_base + (int64_t)u * 16,
                                   lim, metric, filter, fbits);
            }
        }
        return;
    }

    __m512 a00 = _mm512_setzero_ps(), a01 = _mm512_setzero_ps(), a02 = _mm512_setzero_ps(), a03 = _mm512_setzero_ps();
    __m512 a10 = _mm512_setzero_ps(), a11 = _mm512_setzero_ps(), a12 = _mm512_setzero_ps(), a13 = _mm512_setzero_ps();
    __m512 a20 = _mm512_setzero_ps(), a21 = _mm512_setzero_ps(), a22 = _mm512_setzero_ps(), a23 = _mm512_setzero_ps();
    __m512 a30 = _mm512_setzero_ps(), a31 = _mm512_setzero_ps(), a32 = _mm512_setzero_ps(), a33 = _mm512_setzero_ps();
    __m512 a40 = _mm512_setzero_ps(), a41 = _mm512_setzero_ps(), a42 = _mm512_setzero_ps(), a43 = _mm512_setzero_ps();
    __m512 a50 = _mm512_setzero_ps(), a51 = _mm512_setzero_ps(), a52 = _mm512_setzero_ps(), a53 = _mm512_setzero_ps();

    if (metric == RT_ANN_L2) {
        for (int64_t j = 0; j < d; ++j) {
            __m512 bv0 = _mm512_loadu_ps(b0 + j * 16);
            __m512 bv1 = _mm512_loadu_ps(b1 + j * 16);
            __m512 bv2 = _mm512_loadu_ps(b2 + j * 16);
            __m512 bv3 = _mm512_loadu_ps(b3 + j * 16);
            __m512 qv, t0, t1;

            qv = _mm512_set1_ps(q0[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a00 = _mm512_add_ps(a00, _mm512_mul_ps(t0, t0)); a01 = _mm512_add_ps(a01, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a02 = _mm512_add_ps(a02, _mm512_mul_ps(t0, t0)); a03 = _mm512_add_ps(a03, _mm512_mul_ps(t1, t1));

            qv = _mm512_set1_ps(q1[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a10 = _mm512_add_ps(a10, _mm512_mul_ps(t0, t0)); a11 = _mm512_add_ps(a11, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a12 = _mm512_add_ps(a12, _mm512_mul_ps(t0, t0)); a13 = _mm512_add_ps(a13, _mm512_mul_ps(t1, t1));

            qv = _mm512_set1_ps(q2[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a20 = _mm512_add_ps(a20, _mm512_mul_ps(t0, t0)); a21 = _mm512_add_ps(a21, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a22 = _mm512_add_ps(a22, _mm512_mul_ps(t0, t0)); a23 = _mm512_add_ps(a23, _mm512_mul_ps(t1, t1));

            qv = _mm512_set1_ps(q3[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a30 = _mm512_add_ps(a30, _mm512_mul_ps(t0, t0)); a31 = _mm512_add_ps(a31, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a32 = _mm512_add_ps(a32, _mm512_mul_ps(t0, t0)); a33 = _mm512_add_ps(a33, _mm512_mul_ps(t1, t1));

            qv = _mm512_set1_ps(q4[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a40 = _mm512_add_ps(a40, _mm512_mul_ps(t0, t0)); a41 = _mm512_add_ps(a41, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a42 = _mm512_add_ps(a42, _mm512_mul_ps(t0, t0)); a43 = _mm512_add_ps(a43, _mm512_mul_ps(t1, t1));

            qv = _mm512_set1_ps(q5[j]);
            t0 = _mm512_sub_ps(qv, bv0); t1 = _mm512_sub_ps(qv, bv1);
            a50 = _mm512_add_ps(a50, _mm512_mul_ps(t0, t0)); a51 = _mm512_add_ps(a51, _mm512_mul_ps(t1, t1));
            t0 = _mm512_sub_ps(qv, bv2); t1 = _mm512_sub_ps(qv, bv3);
            a52 = _mm512_add_ps(a52, _mm512_mul_ps(t0, t0)); a53 = _mm512_add_ps(a53, _mm512_mul_ps(t1, t1));
        }
    } else {
        for (int64_t j = 0; j < d; ++j) {
            __m512 bv0 = _mm512_loadu_ps(b0 + j * 16);
            __m512 bv1 = _mm512_loadu_ps(b1 + j * 16);
            __m512 bv2 = _mm512_loadu_ps(b2 + j * 16);
            __m512 bv3 = _mm512_loadu_ps(b3 + j * 16);
            __m512 qv;

            qv = _mm512_set1_ps(q0[j]);
            a00 = _mm512_add_ps(a00, _mm512_mul_ps(qv, bv0)); a01 = _mm512_add_ps(a01, _mm512_mul_ps(qv, bv1));
            a02 = _mm512_add_ps(a02, _mm512_mul_ps(qv, bv2)); a03 = _mm512_add_ps(a03, _mm512_mul_ps(qv, bv3));

            qv = _mm512_set1_ps(q1[j]);
            a10 = _mm512_add_ps(a10, _mm512_mul_ps(qv, bv0)); a11 = _mm512_add_ps(a11, _mm512_mul_ps(qv, bv1));
            a12 = _mm512_add_ps(a12, _mm512_mul_ps(qv, bv2)); a13 = _mm512_add_ps(a13, _mm512_mul_ps(qv, bv3));

            qv = _mm512_set1_ps(q2[j]);
            a20 = _mm512_add_ps(a20, _mm512_mul_ps(qv, bv0)); a21 = _mm512_add_ps(a21, _mm512_mul_ps(qv, bv1));
            a22 = _mm512_add_ps(a22, _mm512_mul_ps(qv, bv2)); a23 = _mm512_add_ps(a23, _mm512_mul_ps(qv, bv3));

            qv = _mm512_set1_ps(q3[j]);
            a30 = _mm512_add_ps(a30, _mm512_mul_ps(qv, bv0)); a31 = _mm512_add_ps(a31, _mm512_mul_ps(qv, bv1));
            a32 = _mm512_add_ps(a32, _mm512_mul_ps(qv, bv2)); a33 = _mm512_add_ps(a33, _mm512_mul_ps(qv, bv3));

            qv = _mm512_set1_ps(q4[j]);
            a40 = _mm512_add_ps(a40, _mm512_mul_ps(qv, bv0)); a41 = _mm512_add_ps(a41, _mm512_mul_ps(qv, bv1));
            a42 = _mm512_add_ps(a42, _mm512_mul_ps(qv, bv2)); a43 = _mm512_add_ps(a43, _mm512_mul_ps(qv, bv3));

            qv = _mm512_set1_ps(q5[j]);
            a50 = _mm512_add_ps(a50, _mm512_mul_ps(qv, bv0)); a51 = _mm512_add_ps(a51, _mm512_mul_ps(qv, bv1));
            a52 = _mm512_add_ps(a52, _mm512_mul_ps(qv, bv2)); a53 = _mm512_add_ps(a53, _mm512_mul_ps(qv, bv3));
        }
    }

    int l0 = rem_vecs >= 16 ? 16 : (int)rem_vecs;
    int l1 = rem_vecs >= 32 ? 16 : (rem_vecs > 16 ? (int)(rem_vecs - 16) : 0);
    int l2 = rem_vecs >= 48 ? 16 : (rem_vecs > 32 ? (int)(rem_vecs - 32) : 0);
    int l3 = rem_vecs >= 64 ? 16 : (rem_vecs > 48 ? (int)(rem_vecs - 48) : 0);

    rt_ann_prune_zmm16(&hs[0], a00, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[0], a01, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[0], a02, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[0], a03, ids_base + 48, l3, metric, filter, fbits);

    rt_ann_prune_zmm16(&hs[1], a10, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[1], a11, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[1], a12, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[1], a13, ids_base + 48, l3, metric, filter, fbits);

    rt_ann_prune_zmm16(&hs[2], a20, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[2], a21, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[2], a22, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[2], a23, ids_base + 48, l3, metric, filter, fbits);

    rt_ann_prune_zmm16(&hs[3], a30, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[3], a31, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[3], a32, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[3], a33, ids_base + 48, l3, metric, filter, fbits);

    rt_ann_prune_zmm16(&hs[4], a40, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[4], a41, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[4], a42, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[4], a43, ids_base + 48, l3, metric, filter, fbits);

    rt_ann_prune_zmm16(&hs[5], a50, ids_base,      l0, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[5], a51, ids_base + 16, l1, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[5], a52, ids_base + 32, l2, metric, filter, fbits);
    rt_ann_prune_zmm16(&hs[5], a53, ids_base + 48, l3, metric, filter, fbits);
}
#endif

/* Selects the nprobe best lists for query q into probe_s/probe_l (ascending). */
static void rt_ann_coarse(RtAnnIndex *ix, const float *q, int64_t nprobe, RtAnnHeap *ph) {
    int64_t nblk = (ix->nlist + 15) / 16;
    ph->n = 0; ph->k = nprobe;
    int64_t b = 0;
#if defined(__AVX512F__)
    for (; b + 8 <= nblk; b += 8) {
        __m512 z[8];
        rt_ann_t16_raw8_zmm(q, ix->cent_t16 + b * ix->d * 16, ix->d, ix->nlist - b * 16, ix->metric, z);
        for (int u = 0; u < 8; ++u) {
            int64_t base_id = (b + u) * 16;
            int64_t rem = ix->nlist - base_id;
            int lim = rem >= 16 ? 16 : (int)rem;
            rt_ann_prune_zmm16_seq(ph, z[u], base_id, lim, ix->metric);
        }
    }
#endif
    float tmp[64];
    for (; b < nblk; b += 4) {
        int nb = (int)((nblk - b) < 4 ? (nblk - b) : 4);
        rt_ann_t16_raw(q, ix->cent_t16 + b * ix->d * 16, ix->d, nb, ix->nlist - b * 16, ix->metric, tmp);
        for (int t = 0; t < nb * 16; ++t) {
            int64_t l = b * 16 + t;
            if (l >= ix->nlist) break;
            rt_ann_heap_push(ph, rt_ann_raw_to_score(tmp[t], ix->metric), l, 0);
        }
    }
    rt_ann_heap_sort(ph);
}

static void rt_ann_scan_flat_list(RtAnnSearchCtx *c, const RtAnnList *L, const float *q, RtAnnHeap *h) {
    RtAnnIndex *ix = c->ix;
    int64_t d = ix->d;
    int64_t nblk = (L->n + 15) / 16;
    int64_t b = 0;
#if defined(__AVX512F__)
    for (; b + 8 <= nblk; b += 8) {
        __m512 z[8];
        rt_ann_t16_raw8_zmm(q, L->vec + b * d * 16, d, L->n - b * 16, ix->metric, z);
        for (int u = 0; u < 8; ++u) {
            int64_t base = (b + u) * 16;
            int64_t rem = L->n - base;
            int lim = rem >= 16 ? 16 : (int)rem;
            rt_ann_prune_zmm16(h, z[u], L->ids + base, lim, ix->metric, c->filter, c->fbits);
        }
    }
#endif
    float tmp[64];
    for (; b < nblk; b += 4) {
        int nb = (int)((nblk - b) < 4 ? (nblk - b) : 4);
        rt_ann_t16_raw(q, L->vec + b * d * 16, d, nb, L->n - b * 16, ix->metric, tmp);
        int64_t lim = L->n - b * 16;
        if (lim > nb * 16) lim = nb * 16;
        for (int64_t t = 0; t < lim; ++t) {
            int64_t id = L->ids[b * 16 + t];
            float s = rt_ann_raw_to_score(tmp[t], ix->metric);
            if (!rt_ann_heap_admits(h, s, id)) continue;
            if (!rt_ann_allowed(c->filter, c->fbits, id)) continue;
            rt_ann_heap_push(h, s, id, 0);
        }
    }
}

typedef struct {
    RtAnnHeap h, ph, ch;
    float *lut;
    float *rq;
} RtAnnQScratch;

static bool rt_ann_qscratch_alloc(RtAnnQScratch *s, RtAnnSearchCtx *c) {
    memset(s, 0, sizeof(*s));
    int64_t kr = c->rerank > c->k ? c->rerank : c->k;
    bool ok = rt_ann_heap_alloc(&s->h, c->k) && rt_ann_heap_alloc(&s->ph, c->nprobe > 0 ? c->nprobe : 1) &&
              rt_ann_heap_alloc(&s->ch, kr);
    if (ok && c->ix->type == RT_ANN_IVF_PQ) {
        s->lut = (float *)malloc((size_t)c->ix->pq_m * RT_ANN_PQ_KSUB * sizeof(float));
        s->rq = (float *)malloc((size_t)c->ix->d * sizeof(float));
        ok = s->lut && s->rq;
    }
    return ok;
}

static void rt_ann_qscratch_free(RtAnnQScratch *s) {
    rt_ann_heap_free(&s->h); rt_ann_heap_free(&s->ph); rt_ann_heap_free(&s->ch);
    free(s->lut); free(s->rq);
}

/* Fills lut[M][256] with SEQ-order sub-distances of v (residual for L2, query for IP). */
static void rt_ann_pq_lut(RtAnnIndex *ix, const float *v, float *lut) {
    int64_t M = ix->pq_m, ds = ix->pq_dsub;
    int metric = ix->metric == RT_ANN_L2 ? RT_ANN_L2 : RT_ANN_IP;
    for (int64_t m = 0; m < M; ++m) {
        const float *cbt = ix->cb_t16 + m * RT_ANN_PQ_KSUB * ds;
        const float *vm = v + m * ds;
        float *lm = lut + m * RT_ANN_PQ_KSUB;
#if defined(__AVX512F__)
        const int64_t bs = ds * 16;
        __m512 a0 = _mm512_setzero_ps(), a1 = _mm512_setzero_ps();
        __m512 a2 = _mm512_setzero_ps(), a3 = _mm512_setzero_ps();
        __m512 a4 = _mm512_setzero_ps(), a5 = _mm512_setzero_ps();
        __m512 a6 = _mm512_setzero_ps(), a7 = _mm512_setzero_ps();
        __m512 a8 = _mm512_setzero_ps(), a9 = _mm512_setzero_ps();
        __m512 a10 = _mm512_setzero_ps(), a11 = _mm512_setzero_ps();
        __m512 a12 = _mm512_setzero_ps(), a13 = _mm512_setzero_ps();
        __m512 a14 = _mm512_setzero_ps(), a15 = _mm512_setzero_ps();
        if (metric == RT_ANN_L2) {
            for (int64_t j = 0; j < ds; ++j) {
                __m512 qj = _mm512_set1_ps(vm[j]);
                int64_t off = j * 16;
                __m512 t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 0 * bs + off));
                __m512 t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 1 * bs + off));
                __m512 t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 2 * bs + off));
                __m512 t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 3 * bs + off));
                a0 = _mm512_add_ps(a0, _mm512_mul_ps(t0, t0)); a1 = _mm512_add_ps(a1, _mm512_mul_ps(t1, t1));
                a2 = _mm512_add_ps(a2, _mm512_mul_ps(t2, t2)); a3 = _mm512_add_ps(a3, _mm512_mul_ps(t3, t3));
                t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 4 * bs + off));
                t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 5 * bs + off));
                t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 6 * bs + off));
                t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 7 * bs + off));
                a4 = _mm512_add_ps(a4, _mm512_mul_ps(t0, t0)); a5 = _mm512_add_ps(a5, _mm512_mul_ps(t1, t1));
                a6 = _mm512_add_ps(a6, _mm512_mul_ps(t2, t2)); a7 = _mm512_add_ps(a7, _mm512_mul_ps(t3, t3));
                t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 8 * bs + off));
                t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 9 * bs + off));
                t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 10 * bs + off));
                t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 11 * bs + off));
                a8 = _mm512_add_ps(a8, _mm512_mul_ps(t0, t0)); a9 = _mm512_add_ps(a9, _mm512_mul_ps(t1, t1));
                a10 = _mm512_add_ps(a10, _mm512_mul_ps(t2, t2)); a11 = _mm512_add_ps(a11, _mm512_mul_ps(t3, t3));
                t0 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 12 * bs + off));
                t1 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 13 * bs + off));
                t2 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 14 * bs + off));
                t3 = _mm512_sub_ps(qj, _mm512_loadu_ps(cbt + 15 * bs + off));
                a12 = _mm512_add_ps(a12, _mm512_mul_ps(t0, t0)); a13 = _mm512_add_ps(a13, _mm512_mul_ps(t1, t1));
                a14 = _mm512_add_ps(a14, _mm512_mul_ps(t2, t2)); a15 = _mm512_add_ps(a15, _mm512_mul_ps(t3, t3));
            }
        } else {
            for (int64_t j = 0; j < ds; ++j) {
                __m512 qj = _mm512_set1_ps(vm[j]);
                int64_t off = j * 16;
                a0 = _mm512_add_ps(a0, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 0 * bs + off)));
                a1 = _mm512_add_ps(a1, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 1 * bs + off)));
                a2 = _mm512_add_ps(a2, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 2 * bs + off)));
                a3 = _mm512_add_ps(a3, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 3 * bs + off)));
                a4 = _mm512_add_ps(a4, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 4 * bs + off)));
                a5 = _mm512_add_ps(a5, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 5 * bs + off)));
                a6 = _mm512_add_ps(a6, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 6 * bs + off)));
                a7 = _mm512_add_ps(a7, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 7 * bs + off)));
                a8 = _mm512_add_ps(a8, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 8 * bs + off)));
                a9 = _mm512_add_ps(a9, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 9 * bs + off)));
                a10 = _mm512_add_ps(a10, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 10 * bs + off)));
                a11 = _mm512_add_ps(a11, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 11 * bs + off)));
                a12 = _mm512_add_ps(a12, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 12 * bs + off)));
                a13 = _mm512_add_ps(a13, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 13 * bs + off)));
                a14 = _mm512_add_ps(a14, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 14 * bs + off)));
                a15 = _mm512_add_ps(a15, _mm512_mul_ps(qj, _mm512_loadu_ps(cbt + 15 * bs + off)));
            }
        }
        _mm512_storeu_ps(lm + 0 * 16, a0);   _mm512_storeu_ps(lm + 1 * 16, a1);
        _mm512_storeu_ps(lm + 2 * 16, a2);   _mm512_storeu_ps(lm + 3 * 16, a3);
        _mm512_storeu_ps(lm + 4 * 16, a4);   _mm512_storeu_ps(lm + 5 * 16, a5);
        _mm512_storeu_ps(lm + 6 * 16, a6);   _mm512_storeu_ps(lm + 7 * 16, a7);
        _mm512_storeu_ps(lm + 8 * 16, a8);   _mm512_storeu_ps(lm + 9 * 16, a9);
        _mm512_storeu_ps(lm + 10 * 16, a10); _mm512_storeu_ps(lm + 11 * 16, a11);
        _mm512_storeu_ps(lm + 12 * 16, a12); _mm512_storeu_ps(lm + 13 * 16, a13);
        _mm512_storeu_ps(lm + 14 * 16, a14); _mm512_storeu_ps(lm + 15 * 16, a15);
#else
        for (int64_t b = 0; b < RT_ANN_PQ_KSUB / 16; b += 4) {
            rt_ann_t16_raw(vm, cbt + b * ds * 16, ds, 4, RT_ANN_PQ_KSUB - b * 16, metric, lm + b * 16);
        }
#endif
    }
}

static void rt_ann_search_ivf_query(RtAnnSearchCtx *c, RtAnnQScratch *s, int64_t qi) {
    RtAnnIndex *ix = c->ix;
    const float *q = c->q + qi * ix->d;
    s->h.n = 0;
    if (ix->type == RT_ANN_FLAT) {
        rt_ann_scan_flat_list(c, &ix->lists[0], q, &s->h);
        rt_ann_emit(c, qi, &s->h);
        return;
    }
    rt_ann_coarse(ix, q, c->nprobe, &s->ph);
    if (ix->type == RT_ANN_IVF_FLAT) {
        for (int64_t p = 0; p < s->ph.n; ++p) rt_ann_scan_flat_list(c, &ix->lists[s->ph.id[p]], q, &s->h);
        rt_ann_emit(c, qi, &s->h);
        return;
    }
    /* IVF-PQ ADC */
    int64_t d = ix->d, M = ix->pq_m;
    RtAnnHeap *ch = c->rerank > 0 ? &s->ch : &s->h;
    ch->n = 0;
    if (ix->metric == RT_ANN_IP) rt_ann_pq_lut(ix, q, s->lut);
    float tmp[16];
    for (int64_t p = 0; p < s->ph.n; ++p) {
        int64_t l = s->ph.id[p];
        const RtAnnList *L = &ix->lists[l];
        if (L->n == 0) continue;
        float init = 0.0f;
        if (ix->metric == RT_ANN_L2) {
            const float *ce = ix->centroids + l * d;
            for (int64_t j = 0; j < d; ++j) s->rq[j] = q[j] - ce[j];
            rt_ann_pq_lut(ix, s->rq, s->lut);
        } else {
            init = -s->ph.s[p];
        }
        int64_t nblk = (L->n + 15) / 16;
        int64_t b = 0;
#if defined(__AVX512F__)
        for (; b + 2 <= nblk; b += 2) {
            const uint8_t *cb0 = L->codes + b * M * 16;
            const uint8_t *cb1 = cb0 + M * 16;
            int64_t base0 = b * 16, base1 = (b + 1) * 16;
            int lim0 = (L->n - base0 >= 16) ? 16 : (int)(L->n - base0);
            int lim1 = (L->n - base1 >= 16) ? 16 : (int)(L->n - base1);
            __mmask16 k0 = rt_ann_blk_mask(lim0, 0);
            __mmask16 k1 = rt_ann_blk_mask(lim1, 0);
            __m512 acc0 = _mm512_set1_ps(init);
            __m512 acc1 = _mm512_set1_ps(init);
            for (int64_t m = 0; m < M; ++m) {
                const float *lm = s->lut + m * RT_ANN_PQ_KSUB;
                __m512i i0 = _mm512_cvtepu8_epi32(_mm_loadu_si128((const __m128i *)(const void *)(cb0 + m * 16)));
                __m512i i1 = _mm512_cvtepu8_epi32(_mm_loadu_si128((const __m128i *)(const void *)(cb1 + m * 16)));
                acc0 = rt_ann_adc_step(acc0, i0, lm, k0);
                acc1 = rt_ann_adc_step(acc1, i1, lm, k1);
            }
            rt_ann_prune_zmm16_pq(ch, acc0, L->ids + base0, l, base0, lim0, ix->metric, c->filter, c->fbits);
            rt_ann_prune_zmm16_pq(ch, acc1, L->ids + base1, l, base1, lim1, ix->metric, c->filter, c->fbits);
        }
        for (; b < nblk; ++b) {
            const uint8_t *cb0 = L->codes + b * M * 16;
            int64_t base0 = b * 16;
            int lim0 = (L->n - base0 >= 16) ? 16 : (int)(L->n - base0);
            __mmask16 k0 = rt_ann_blk_mask(lim0, 0);
            __m512 acc0 = _mm512_set1_ps(init);
            for (int64_t m = 0; m < M; ++m) {
                __m512i i0 = _mm512_cvtepu8_epi32(_mm_loadu_si128((const __m128i *)(const void *)(cb0 + m * 16)));
                acc0 = rt_ann_adc_step(acc0, i0, s->lut + m * RT_ANN_PQ_KSUB, k0);
            }
            rt_ann_prune_zmm16_pq(ch, acc0, L->ids + base0, l, base0, lim0, ix->metric, c->filter, c->fbits);
        }
        (void)tmp;
#else
        for (; b < nblk; ++b) {
            int64_t lim = L->n - b * 16;
            if (lim > 16) lim = 16;
            rt_ann_adc16(L->codes + b * M * 16, s->lut, (int)M, (int)lim, init, tmp);
            for (int64_t t = 0; t < lim; ++t) {
                int64_t pos = b * 16 + t;
                int64_t id = L->ids[pos];
                float sc = rt_ann_raw_to_score(tmp[t], ix->metric);
                if (!rt_ann_heap_admits(ch, sc, id)) continue;
                if (!rt_ann_allowed(c->filter, c->fbits, id)) continue;
                rt_ann_heap_push(ch, sc, id, (int64_t)(((uint64_t)l << 32) | (uint64_t)pos));
            }
        }
#endif
    }
    if (c->rerank > 0) {
        s->h.n = 0;
        for (int64_t i = 0; i < ch->n; ++i) {
            const float *v = NULL;
            int64_t id = ch->id[i];
            if (c->rr_src) {
                if (id < 0 || id >= c->rr_rows) continue; /* re-checked: mapped ids may change underneath */
                v = c->rr_src + id * d;
            } else {
                int64_t l = ch->aux[i] >> 32, pos = ch->aux[i] & 0xFFFFFFFFll;
                v = ix->lists[l].raw + pos * d;
            }
            rt_ann_heap_push(&s->h, rt_ann_raw_to_score(rt_ann_seq_raw(q, v, d, ix->metric), ix->metric), id, 0);
        }
    }
    rt_ann_emit(c, qi, &s->h);
}

static void rt_ann_search_ivf_worker(void *vctx, int tid, int nthreads) {
    (void)tid;
    RtAnnSearchCtx *c = (RtAnnSearchCtx *)vctx;
    RtAnnQScratch s;
    if (!rt_ann_qscratch_alloc(&s, c)) { rt_ann_qscratch_free(&s); atomic_store(&c->oom, 1); return; }
    int64_t chunk = (c->nq >= (int64_t)nthreads * 32) ? 8 : 1;
    for (;;) {
        int64_t q0 = atomic_fetch_add_explicit(&c->next, chunk, memory_order_relaxed);
        if (q0 >= c->nq) break;
        int64_t q1 = q0 + chunk < c->nq ? q0 + chunk : c->nq;
        for (int64_t qi = q0; qi < q1; ++qi) rt_ann_search_ivf_query(c, &s, qi);
    }
    rt_ann_qscratch_free(&s);
}

/* Flat search tiles up to 60 queries per task over L2-resident DB chunks with 6x4 AVX-512
 * register blocking and fused SIMD top-K pruning. */
#define RT_ANN_FLAT_QTILE 60
static void rt_ann_search_flat_worker(void *vctx, int tid, int nthreads) {
    (void)tid;
    RtAnnSearchCtx *c = (RtAnnSearchCtx *)vctx;
    RtAnnIndex *ix = c->ix;
    const RtAnnList *L = &ix->lists[0];
    int64_t d = ix->d;
    int64_t qtile = RT_ANN_FLAT_QTILE;
    if (nthreads > 1 && c->nq < (int64_t)nthreads * qtile) {
        int64_t per = (c->nq + (int64_t)nthreads * 2 - 1) / ((int64_t)nthreads * 2);
        if (per < 6) per = 6;
        per = ((per + 5) / 6) * 6;
        if (per < qtile) qtile = per;
    }
    RtAnnHeap hs[RT_ANN_FLAT_QTILE];
    bool ok = true;
    for (int64_t t = 0; t < qtile; ++t) {
        memset(&hs[t], 0, sizeof(hs[t]));
        if (ok && !rt_ann_heap_alloc(&hs[t], c->k)) ok = false;
    }
    if (!ok) {
        for (int64_t t = 0; t < qtile; ++t) rt_ann_heap_free(&hs[t]);
        atomic_store(&c->oom, 1);
        return;
    }
    int64_t ntile = (c->nq + qtile - 1) / qtile;
    int64_t nblk = (L->n + 15) / 16;
    int64_t blk_bytes = (d > 0 ? d : 1) * 16 * (int64_t)sizeof(float);
    int64_t b_chunk = (256 * 1024) / blk_bytes;
    b_chunk = (b_chunk / 4) * 4;
    if (b_chunk < 4) b_chunk = 4;
    float tmp[64];
    for (;;) {
        int64_t ti = atomic_fetch_add_explicit(&c->next, 1, memory_order_relaxed);
        if (ti >= ntile) break;
        int64_t q0 = ti * qtile;
        int64_t nqt = c->nq - q0 < qtile ? c->nq - q0 : qtile;
        for (int64_t t = 0; t < nqt; ++t) hs[t].n = 0;
        for (int64_t b0 = 0; b0 < nblk; b0 += b_chunk) {
            int64_t b1 = b0 + b_chunk < nblk ? b0 + b_chunk : nblk;
            int64_t t = 0;
#if defined(__AVX512F__)
            for (; t + 6 <= nqt; t += 6) {
                const float *qgrp = c->q + (q0 + t) * d;
                int64_t b = b0;
                for (; b + 4 <= b1; b += 4) {
                    rt_ann_flat_6x4_prune_avx512(qgrp, L->vec + b * d * 16, L->ids + b * 16,
                                                 L->n - b * 16, d, ix->metric, &hs[t],
                                                 c->filter, c->fbits);
                }
                if (b < b1) {
                    int nb = (int)(b1 - b);
                    int64_t lim = L->n - b * 16;
                    if (lim > nb * 16) lim = nb * 16;
                    for (int64_t u = 0; u < 6; ++u) {
                        rt_ann_t16_raw(qgrp + u * d, L->vec + b * d * 16, d, nb, L->n - b * 16, ix->metric, tmp);
                        RtAnnHeap *h = &hs[t + u];
                        for (int64_t v = 0; v < lim; ++v) {
                            int64_t id = L->ids[b * 16 + v];
                            float s = rt_ann_raw_to_score(tmp[v], ix->metric);
                            if (!rt_ann_heap_admits(h, s, id)) continue;
                            if (!rt_ann_allowed(c->filter, c->fbits, id)) continue;
                            rt_ann_heap_push(h, s, id, 0);
                        }
                    }
                }
            }
#endif
            for (; t < nqt; ++t) {
                const float *qt = c->q + (q0 + t) * d;
                RtAnnHeap *h = &hs[t];
                int64_t b = b0;
#if defined(__AVX512F__)
                for (; b + 8 <= b1; b += 8) {
                    __m512 z[8];
                    rt_ann_t16_raw8_zmm(qt, L->vec + b * d * 16, d, L->n - b * 16, ix->metric, z);
                    for (int u = 0; u < 8; ++u) {
                        int64_t base = (b + u) * 16;
                        int64_t rem = L->n - base;
                        int lim = rem >= 16 ? 16 : (int)rem;
                        rt_ann_prune_zmm16(h, z[u], L->ids + base, lim, ix->metric, c->filter, c->fbits);
                    }
                }
#endif
                for (; b < b1; b += 4) {
                    int nb = (int)((b1 - b) < 4 ? (b1 - b) : 4);
                    rt_ann_t16_raw(qt, L->vec + b * d * 16, d, nb, L->n - b * 16, ix->metric, tmp);
                    int64_t lim = L->n - b * 16;
                    if (lim > nb * 16) lim = nb * 16;
                    for (int64_t v = 0; v < lim; ++v) {
                        int64_t id = L->ids[b * 16 + v];
                        float s = rt_ann_raw_to_score(tmp[v], ix->metric);
                        if (!rt_ann_heap_admits(h, s, id)) continue;
                        if (!rt_ann_allowed(c->filter, c->fbits, id)) continue;
                        rt_ann_heap_push(h, s, id, 0);
                    }
                }
            }
        }
        for (int64_t t = 0; t < nqt; ++t) rt_ann_emit(c, q0 + t, &hs[t]);
    }
    for (int64_t t = 0; t < qtile; ++t) rt_ann_heap_free(&hs[t]);
}

typedef struct {
    RtAnnSearchCtx *c;
    RtAnnHnswScratch sc[RT_POOL_MAX_THREADS];
} RtAnnHnswSearchCtx;

static void rt_ann_search_hnsw_worker(void *vctx, int tid, int nthreads) {
    RtAnnHnswSearchCtx *hc = (RtAnnHnswSearchCtx *)vctx;
    RtAnnSearchCtx *c = hc->c;
    RtAnnIndex *ix = c->ix;
    RtAnnHnsw *g = &ix->hnsw;
    RtAnnHnswScratch *sc = &hc->sc[tid];
    sc->visited = ix->visited[tid];
    float fh_s_stk[64];
    int64_t fh_id_stk[64], fh_aux_stk[64];
    RtAnnHeap fh;
    bool fh_heap = c->k > 64;
    if (fh_heap) {
        if (!rt_ann_heap_alloc(&fh, c->k)) { rt_ann_heap_free(&fh); atomic_store(&c->oom, 1); return; }
    } else {
        fh.s = fh_s_stk; fh.id = fh_id_stk; fh.aux = fh_aux_stk;
        fh.n = 0; fh.k = c->k;
    }
    int64_t ef = c->ef > c->k ? c->ef : c->k;
    int64_t chunk = (c->nq >= (int64_t)nthreads * 64) ? 16 : ((c->nq >= (int64_t)nthreads * 32) ? 8 : 1);
    for (;;) {
        int64_t q0 = atomic_fetch_add_explicit(&c->next, chunk, memory_order_relaxed);
        if (q0 >= c->nq) break;
        int64_t q1 = q0 + chunk < c->nq ? q0 + chunk : c->nq;
        for (int64_t qi = q0; qi < q1; ++qi) {
            const float *q = c->q + qi * ix->d;
            int32_t cur = g->entry;
            float cur_s = rt_ann_l16_score(q, g->vec + (int64_t)cur * ix->d, ix->d, ix->metric);
            for (int l = g->max_level; l > 0; --l) rt_ann_hnsw_greedy(ix, q, l, &cur, &cur_s);
            uint8_t tag = rt_ann_next_tag(ix, tid);
            if (!rt_ann_hnsw_search_layer(ix, sc, tag, q, cur, cur_s, 0, ef, c->filter, c->fbits, ix->ntotal, NULL)) {
                atomic_store(&c->oom, 1);
                if (fh_heap) rt_ann_heap_free(&fh);
                return;
            }
            fh.n = 0;
            for (int64_t i = 0; i < sc->res.n; ++i) {
                int64_t id = g->ids_unsorted ? sc->res.id[i] : g->ids[sc->res.id[i]];
                rt_ann_heap_push(&fh, sc->res.s[i], id, 0);
            }
            rt_ann_emit(c, qi, &fh);
        }
    }
    if (fh_heap) rt_ann_heap_free(&fh);
}

static bool rt_ann_search(RtState *st, RtAnnIndex *ix, RtAnnSearchCtx *c, char *errcode, char *errbuf, size_t errsz) {
    int nt = c->nq >= 2 ? rt_ann_threads(st) : 1;
    atomic_store_explicit(&c->next, 0, memory_order_relaxed);
    atomic_store_explicit(&c->oom, 0, memory_order_relaxed);
    if (ix->type == RT_ANN_HNSW) {
        RtAnnHnswSearchCtx *hc = (RtAnnHnswSearchCtx *)calloc(1, sizeof(RtAnnHnswSearchCtx));
        if (!hc) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in HNSW search");
        hc->c = c;
        int nt2 = rt_ann_threads(st);
        bool ok = true;
        int64_t ef = c->ef > c->k ? c->ef : c->k;
        for (int t = 0; t < nt2 && ok; ++t) {
            if (!rt_ann_visited_prepare(ix, t, ix->ntotal)) ok = false;
            else if (!rt_ann_heap_alloc(&hc->sc[t].res, ef)) ok = false;
        }
        if (ok) rt_pool_run(&st->pool, nt, rt_ann_search_hnsw_worker, hc);
        for (int t = 0; t < nt2; ++t) rt_ann_scratch_free(&hc->sc[t]);
        free(hc);
        if (!ok) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in HNSW search scratch");
    } else if (ix->type == RT_ANN_FLAT && c->nq >= 2) {
        rt_pool_run(&st->pool, nt, rt_ann_search_flat_worker, c);
    } else {
        rt_pool_run(&st->pool, nt, rt_ann_search_ivf_worker, c);
    }
    if (atomic_load(&c->oom)) return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM in ANN search worker");
    return true;
}

/* -------------------------------------------------------------------------
 * Persistence: "ALIENANN" v1, 64-byte aligned sections, CRC32C trailer
 * ------------------------------------------------------------------------- */

#define RT_ANN_TAG(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))

typedef struct {
    int fd;
    uint32_t crc;
    uint64_t off;
    bool ok;
} RtAnnWriter;

static void rt_ann_w(RtAnnWriter *w, const void *buf, size_t n) {
    if (!w->ok || n == 0) return;
    w->crc = rt_ann_crc_update(w->crc, buf, n);
    const uint8_t *p = (const uint8_t *)buf;
    while (n > 0) {
        size_t chunk = n > ((size_t)1 << 26) ? ((size_t)1 << 26) : n;
        if (!rt_write_file_all(w->fd, p, chunk)) { w->ok = false; return; }
        p += chunk; n -= chunk;
    }
}

static void rt_ann_wput(RtAnnWriter *w, const void *buf, size_t n) {
    rt_ann_w(w, buf, n);
    w->off += n;
}

static void rt_ann_wpad(RtAnnWriter *w) {
    static const uint8_t zeros[64] = {0};
    size_t r = (size_t)(w->off % 64u);
    if (r) rt_ann_wput(w, zeros, 64u - r);
}

static void rt_ann_wsec(RtAnnWriter *w, uint32_t tag, uint64_t len) {
    uint8_t h[RT_ANN_SEC_HDR];
    memset(h, 0, sizeof(h));
    memcpy(h, &tag, 4);
    memcpy(h + 8, &len, 8);
    rt_ann_wpad(w);
    rt_ann_wput(w, h, sizeof(h));
}

typedef struct {
    char magic[8];
    uint32_t version, type, metric, flags;
    int64_t d, ntotal, nlist, pq_m, pq_nbits, hnsw_m, hnsw_m0, hnsw_efc, hnsw_max_level, hnsw_entry;
    uint64_t seed;
    int64_t iters;
} RtAnnFileHdr;

static _Atomic uint64_t g_rt_ann_save_seq = 0;

static bool rt_ann_save(const RtState *st, RtAnnIndex *ix, const char *path, uint64_t *out_bytes,
                        char *errcode, char *errbuf, size_t errsz) {
    if (!path || path[0] != '/') {
        return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_SAVE path must be absolute");
    }
    if (strlen(path) >= PATH_MAX - 64) {
        return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_SAVE path too long");
    }
    if (!ix->trained) return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "cannot save an untrained index");
    RtPathRef ref;
    const char *pcode = NULL, *pmsg = NULL;
    if (!rt_pg_resolve(st, path, true, &ref, &pcode, &pmsg)) {
        return rt_ann_err(errcode, errbuf, errsz, pcode, pmsg);
    }
    char tmp[NAME_MAX + 1];
    unsigned long long seq = (unsigned long long)atomic_fetch_add_explicit(&g_rt_ann_save_seq, 1u, memory_order_relaxed) + 1u;
    int fd = rt_pg_create_tmp(&ref, seq, tmp, sizeof(tmp));
    if (fd < 0) {
        rt_pg_release(&ref);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_SAVE cannot create temp file");
    }
    RtAnnWriter w;
    w.fd = fd; w.crc = 0xFFFFFFFFu; w.off = 0; w.ok = true;
    uint8_t hb[RT_ANN_FILE_HDR];
    memset(hb, 0, sizeof(hb));
    RtAnnFileHdr h;
    memset(&h, 0, sizeof(h));
    memcpy(h.magic, "ALIENANN", 8);
    h.version = 1; h.type = (uint32_t)ix->type; h.metric = (uint32_t)ix->metric; h.flags = ix->store_raw ? 1u : 0u;
    h.d = ix->d; h.ntotal = ix->ntotal; h.nlist = ix->nlist; h.pq_m = ix->pq_m; h.pq_nbits = ix->pq_nbits;
    h.hnsw_m = ix->hnsw.M; h.hnsw_m0 = ix->hnsw.M0; h.hnsw_efc = ix->hnsw.efc; h.hnsw_max_level = ix->hnsw.max_level;
    h.hnsw_entry = ix->hnsw.entry; h.seed = ix->seed; h.iters = ix->iters;
    memcpy(hb, &h, sizeof(h));
    rt_ann_wput(&w, hb, sizeof(hb));
    int64_t d = ix->d;
    if (ix->type == RT_ANN_HNSW) {
        RtAnnHnsw *g = &ix->hnsw;
        int64_t n = ix->ntotal;
        rt_ann_wsec(&w, RT_ANN_TAG('I', 'D', 'S', ' '), (uint64_t)n * 8u);
        rt_ann_wput(&w, g->ids, (size_t)n * 8u);
        rt_ann_wsec(&w, RT_ANN_TAG('V', 'E', 'C', 'R'), (uint64_t)n * (uint64_t)d * 4u);
        rt_ann_wput(&w, g->vec, (size_t)n * (size_t)d * 4u);
        rt_ann_wsec(&w, RT_ANN_TAG('L', 'E', 'V', 'L'), (uint64_t)n * 4u);
        rt_ann_wput(&w, g->levels, (size_t)n * 4u);
        rt_ann_wsec(&w, RT_ANN_TAG('L', 'N', 'K', '0'), (uint64_t)n * (uint64_t)(g->M0 + 1) * 4u);
        rt_ann_wput(&w, g->link0, (size_t)n * (size_t)(g->M0 + 1) * 4u);
        uint64_t up = 0;
        for (int64_t i = 0; i < n; ++i) up += (uint64_t)g->levels[i] * (uint64_t)(g->M + 1) * 4u;
        rt_ann_wsec(&w, RT_ANN_TAG('L', 'N', 'K', 'U'), up);
        for (int64_t i = 0; i < n; ++i) {
            if (g->levels[i] > 0) rt_ann_wput(&w, g->linkup[i], (size_t)g->levels[i] * (size_t)(g->M + 1) * 4u);
        }
    } else {
        if (ix->type != RT_ANN_FLAT) {
            rt_ann_wsec(&w, RT_ANN_TAG('C', 'E', 'N', 'T'), (uint64_t)ix->nlist * (uint64_t)d * 4u);
            rt_ann_wput(&w, ix->centroids, (size_t)ix->nlist * (size_t)d * 4u);
        }
        rt_ann_wsec(&w, RT_ANN_TAG('L', 'S', 'I', 'Z'), (uint64_t)ix->nlist * 8u);
        for (int64_t l = 0; l < ix->nlist; ++l) rt_ann_wput(&w, &ix->lists[l].n, 8u);
        rt_ann_wsec(&w, RT_ANN_TAG('I', 'D', 'S', ' '), (uint64_t)ix->ntotal * 8u);
        for (int64_t l = 0; l < ix->nlist; ++l) rt_ann_wput(&w, ix->lists[l].ids, (size_t)ix->lists[l].n * 8u);
        uint64_t tb = 0;
        for (int64_t l = 0; l < ix->nlist; ++l) tb += (uint64_t)((ix->lists[l].n + 15) / 16);
        if (ix->type == RT_ANN_IVF_PQ) {
            int64_t M = ix->pq_m;
            rt_ann_wsec(&w, RT_ANN_TAG('C', 'B', 'K', ' '), (uint64_t)M * RT_ANN_PQ_KSUB * (uint64_t)ix->pq_dsub * 4u);
            rt_ann_wput(&w, ix->codebooks, (size_t)M * RT_ANN_PQ_KSUB * (size_t)ix->pq_dsub * 4u);
            rt_ann_wsec(&w, RT_ANN_TAG('C', 'O', 'D', 'E'), tb * 16u * (uint64_t)M);
            for (int64_t l = 0; l < ix->nlist; ++l) {
                rt_ann_wput(&w, ix->lists[l].codes, (size_t)((ix->lists[l].n + 15) / 16) * 16u * (size_t)M);
            }
            if (ix->store_raw) {
                rt_ann_wsec(&w, RT_ANN_TAG('R', 'A', 'W', ' '), (uint64_t)ix->ntotal * (uint64_t)d * 4u);
                for (int64_t l = 0; l < ix->nlist; ++l) {
                    rt_ann_wput(&w, ix->lists[l].raw, (size_t)ix->lists[l].n * (size_t)d * 4u);
                }
            }
        } else {
            rt_ann_wsec(&w, RT_ANN_TAG('V', 'E', 'C', 'T'), tb * 16u * (uint64_t)d * 4u);
            for (int64_t l = 0; l < ix->nlist; ++l) {
                rt_ann_wput(&w, ix->lists[l].vec, (size_t)((ix->lists[l].n + 15) / 16) * 16u * (size_t)d * 4u);
            }
        }
    }
    rt_ann_wpad(&w);
    uint8_t tr[RT_ANN_TRAILER];
    uint64_t total = w.off + RT_ANN_TRAILER;
    uint32_t crc = w.crc ^ 0xFFFFFFFFu;
    uint32_t endtag = RT_ANN_TAG('A', 'E', 'N', 'D');
    memcpy(tr, &total, 8);
    memcpy(tr + 8, &crc, 4);
    memcpy(tr + 12, &endtag, 4);
    if (w.ok && !rt_write_file_all(fd, tr, sizeof(tr))) w.ok = false;
    if (w.ok && fsync(fd) != 0) w.ok = false;
    if (close(fd) != 0) w.ok = false;
    if (!w.ok) {
        (void)unlinkat(ref.dirfd, tmp, 0);
        rt_pg_release(&ref);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_SAVE write failed");
    }
    const char *cmsg = NULL;
    if (!rt_pg_commit_tmp(&ref, tmp, &cmsg)) {
        rt_pg_release(&ref);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", cmsg ? cmsg : "ANN_SAVE write failed");
    }
    rt_pg_release(&ref);
    *out_bytes = total;
    return true;
}

typedef struct {
    const uint8_t *base;
    size_t lim; /* end of section area (file size minus trailer) */
    size_t off;
} RtAnnReader;

/* Reads one section header, checks tag and exact length, returns its payload pointer. */
static const uint8_t *rt_ann_rsec(RtAnnReader *r, uint32_t tag, uint64_t expect) {
    size_t o = (r->off + 63u) & ~(size_t)63u;
    if (o < r->off || o > r->lim || r->lim - o < RT_ANN_SEC_HDR) return NULL;
    uint32_t t;
    uint64_t len;
    memcpy(&t, r->base + o, 4);
    memcpy(&len, r->base + o + 8, 8);
    if (t != tag || len != expect) return NULL;
    size_t p = o + RT_ANN_SEC_HDR;
    if (len > (uint64_t)(r->lim - p)) return NULL;
    r->off = p + (size_t)len;
    return r->base + p;
}

static bool rt_ann_mul3(uint64_t a, uint64_t b, uint64_t c, uint64_t *out) {
    uint64_t t;
    if (__builtin_mul_overflow(a, b, &t) || __builtin_mul_overflow(t, c, out)) return false;
    return true;
}

static void *rt_ann_dup(const void *src, size_t n) {
    void *p = malloc(n > 0 ? n : 1);
    if (p && n > 0) memcpy(p, src, n);
    return p;
}

/* Copies n bytes into a zero-padded buffer of cap >= n bytes (list capacity). */
static void *rt_ann_dup_cap(const void *src, size_t n, size_t cap) {
    void *p = calloc(cap > 0 ? cap : 1, 1);
    if (p && n > 0) memcpy(p, src, n);
    return p;
}

typedef struct {
    const uint8_t *b;
    size_t fsz;
    uint64_t total;
    uint32_t crc;
    uint32_t endtag;
    uint32_t calc_crc;
    RtAnnFileHdr h;
} RtAnnHdrProbe;

static bool rt_ann_read_hdr_crc_guarded(RtAnnHdrProbe *volatile vp) {
    rt_sigbus_init();
    volatile bool ok = false;
    RT_SIGBUS_TRY_BEGIN()
        RtAnnHdrProbe *p = vp;
        const uint8_t *b = p->b;
        size_t fsz = p->fsz;
        memcpy(&p->total, b + fsz - 16, 8);
        memcpy(&p->crc, b + fsz - 8, 4);
        memcpy(&p->endtag, b + fsz - 4, 4);
        memcpy(&p->h, b, sizeof(p->h));
        p->calc_crc = rt_ann_crc_update(0xFFFFFFFFu, b, fsz - RT_ANN_TRAILER) ^ 0xFFFFFFFFu;
        ok = true;
    RT_SIGBUS_CATCH()
        ok = false;
    RT_SIGBUS_TRY_END()
    return ok;
}

static bool rt_ann_load(RtState *st, const char *path, bool use_mmap, uint64_t *out_h,
                        char *errcode, char *errbuf, size_t errsz) {
    if (!path || path[0] != '/') return rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_LOAD path must be absolute");
    RtPathRef ref;
    const char *pcode = NULL, *pmsg = NULL;
    if (!rt_pg_resolve(st, path, false, &ref, &pcode, &pmsg)) {
        return rt_ann_err(errcode, errbuf, errsz, pcode, pmsg);
    }
    int fd = rt_pg_open_read(&ref);
    rt_pg_release(&ref);
    if (fd < 0) return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_LOAD cannot open file");
    struct stat sb;
    if (fstat(fd, &sb) != 0 || !S_ISREG(sb.st_mode) || sb.st_size < RT_ANN_FILE_HDR + RT_ANN_TRAILER ||
        (uint64_t)sb.st_size > RT_MAX_SLOT_BYTES) {
        close(fd);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_LOAD file too small, too large, or not regular");
    }
    size_t fsz = (size_t)sb.st_size;
    void *map = NULL;
    uint8_t *hbuf = NULL;
    const uint8_t *b = NULL;
    if (use_mmap) {
        map = mmap(NULL, fsz, PROT_READ, MAP_PRIVATE, fd, 0);
        close(fd);
        if (map == MAP_FAILED) return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_LOAD mmap failed");
        b = (const uint8_t *)map;
    } else {
        hbuf = (uint8_t *)malloc(fsz);
        if (!hbuf) { close(fd); return rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM"); }
        size_t got = 0;
        while (got < fsz) {
            ssize_t nr = read(fd, hbuf + got, fsz - got);
            if (nr < 0) {
                if (errno == EINTR) continue;
                free(hbuf);
                close(fd);
                return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "ANN_LOAD read failed");
            }
            if (nr == 0) break;
            got += (size_t)nr;
        }
        close(fd);
        if (got != fsz) {
            free(hbuf);
            return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", "bad trailer or truncated file");
        }
        b = hbuf;
    }
    const char *why = NULL;
    uint64_t total = 0;
    uint32_t crc = 0, endtag = 0, calc_crc = 0;
    RtAnnFileHdr h;
    memset(&h, 0, sizeof(h));
    if (use_mmap) {
        RtAnnHdrProbe pr;
        memset(&pr, 0, sizeof(pr));
        pr.b = b;
        pr.fsz = fsz;
        if (!rt_ann_read_hdr_crc_guarded(&pr)) {
            why = "ANN_LOAD mmap I/O error (SIGBUS: backing file truncated)";
        } else {
            total = pr.total;
            crc = pr.crc;
            endtag = pr.endtag;
            h = pr.h;
            calc_crc = pr.calc_crc;
        }
    } else {
        memcpy(&total, b + fsz - 16, 8);
        memcpy(&crc, b + fsz - 8, 4);
        memcpy(&endtag, b + fsz - 4, 4);
        memcpy(&h, b, sizeof(h));
        calc_crc = rt_ann_crc_update(0xFFFFFFFFu, b, fsz - RT_ANN_TRAILER) ^ 0xFFFFFFFFu;
    }
    if (why) {}
    else if (endtag != RT_ANN_TAG('A', 'E', 'N', 'D') || total != (uint64_t)fsz) why = "bad trailer or truncated file";
    else if (calc_crc != crc) why = "checksum mismatch";
    else if (memcmp(h.magic, "ALIENANN", 8) != 0 || h.version != 1) why = "bad magic or version";
    else if (h.type > RT_ANN_HNSW || h.metric > RT_ANN_IP || h.flags > 1u) why = "bad type, metric or flags";
    else if (h.d < 1 || h.d > RT_ANN_MAX_D || h.ntotal < 0 || h.ntotal > RT_ANN_MAX_NTOTAL) why = "bad d or ntotal";
    else if (h.iters < 0 || h.iters > RT_ANN_MAX_ITERS) why = "bad iters";
    if (why) {
        if (map) munmap(map, fsz);
        free(hbuf);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_IO", why);
    }
    int slot = rt_ann_alloc_index(st);
    if (slot < 0) {
        if (map) munmap(map, fsz);
        free(hbuf);
        return rt_ann_err(errcode, errbuf, errsz, "ERR_LIMIT", "ANN index table full");
    }
    RtAnnIndex *ix = &g_rt_ann[slot];
    /* Own the mapping from here on: rt_ann_release() skips borrowed pointers and unmaps it. */
    ix->map_base = map;
    ix->map_len = map ? fsz : 0u;
    ix->type = (int)h.type; ix->metric = (int)h.metric; ix->d = h.d; ix->seed = h.seed; ix->iters = (int)h.iters;
    ix->store_raw = h.flags == 1u; ix->trained = true;
    RtAnnReader r;
    r.base = b; r.lim = fsz - RT_ANN_TRAILER; r.off = RT_ANN_FILE_HDR;
    int64_t d = h.d, n = h.ntotal;
    uint64_t sz = 0;
    bool keep_map = false;
    if (h.type == RT_ANN_HNSW) {
        RtAnnHnsw *g = &ix->hnsw;
        if (h.hnsw_m < 2 || h.hnsw_m > RT_ANN_HNSW_MAX_M || h.hnsw_m0 != 2 * h.hnsw_m || h.hnsw_efc < 1 ||
            h.hnsw_efc > RT_ANN_MAX_EF || h.hnsw_max_level < 0 || h.hnsw_max_level > RT_ANN_HNSW_MAX_LEVEL ||
            (n == 0 && (h.hnsw_entry != -1 || h.hnsw_max_level != 0)) || (n > 0 && (h.hnsw_entry < 0 || h.hnsw_entry >= n)) ||
            h.flags != 0u) { why = "bad HNSW header"; goto fail; }
        g->M = (int)h.hnsw_m; g->M0 = (int)h.hnsw_m0; g->efc = (int)h.hnsw_efc;
        g->max_level = (int)h.hnsw_max_level; g->entry = (int32_t)h.hnsw_entry;
        const uint8_t *pids = rt_ann_rsec(&r, RT_ANN_TAG('I', 'D', 'S', ' '), (uint64_t)n * 8u);
        if (!pids || !rt_ann_mul3((uint64_t)n, (uint64_t)d, 4u, &sz)) { why = "bad IDS section"; goto fail; }
        const uint8_t *pvec = rt_ann_rsec(&r, RT_ANN_TAG('V', 'E', 'C', 'R'), sz);
        const uint8_t *plev = pvec ? rt_ann_rsec(&r, RT_ANN_TAG('L', 'E', 'V', 'L'), (uint64_t)n * 4u) : NULL;
        const uint8_t *pl0 = plev ? rt_ann_rsec(&r, RT_ANN_TAG('L', 'N', 'K', '0'), (uint64_t)n * (uint64_t)(g->M0 + 1) * 4u) : NULL;
        if (!pl0) { why = "bad HNSW vector/level/link0 section"; goto fail; }
        if (!rt_ann_check_finite((const float *)(const void *)pvec, n * d)) { why = "non-finite HNSW vectors"; goto fail; }
        int64_t cap = n > 0 ? n : 1;
        g->cap = n; /* every per-node array below holds exactly n entries */
        g->levels = (int32_t *)rt_ann_dup(plev, (size_t)n * 4u);
        g->link0 = (int32_t *)rt_ann_dup(pl0, (size_t)n * (size_t)(g->M0 + 1) * 4u);
        g->linkup = (int32_t **)calloc((size_t)cap, sizeof(int32_t *));
        if (!g->levels || !g->link0 || !g->linkup) { why = "OOM"; goto fail; }
        uint64_t up = 0;
        int maxl = 0;
        for (int64_t i = 0; i < n; ++i) {
            int32_t lv = g->levels[i];
            if (lv < 0 || lv > RT_ANN_HNSW_MAX_LEVEL) { why = "bad HNSW level"; goto fail; }
            if (lv > maxl) maxl = lv;
            up += (uint64_t)lv * (uint64_t)(g->M + 1) * 4u;
        }
        if (n > 0 && (maxl != g->max_level || g->levels[g->entry] != g->max_level)) { why = "bad HNSW entry level"; goto fail; }
        const uint8_t *pup = rt_ann_rsec(&r, RT_ANN_TAG('L', 'N', 'K', 'U'), up);
        if (!pup) { why = "bad LNKU section"; goto fail; }
        for (int64_t i = 0; i < n; ++i) {
            int32_t *lk = g->link0 + i * (g->M0 + 1);
            if (lk[0] < 0 || lk[0] > g->M0) { why = "bad HNSW link count"; goto fail; }
            for (int32_t j = 1; j <= lk[0]; ++j) if (lk[j] < 0 || lk[j] >= n) { why = "bad HNSW link"; goto fail; }
            for (int32_t j = lk[0] + 1; j <= g->M0; ++j) lk[j] = 0; /* canonical zero padding */
        }
        size_t uo = 0;
        for (int64_t i = 0; i < n; ++i) {
            int32_t lv = g->levels[i];
            if (lv == 0) continue;
            size_t bytes = (size_t)lv * (size_t)(g->M + 1) * 4u;
            g->linkup[i] = (int32_t *)rt_ann_dup(pup + uo, bytes);
            if (!g->linkup[i]) { why = "OOM"; goto fail; }
            uo += bytes;
            for (int32_t l = 0; l < lv; ++l) {
                int32_t *lk = g->linkup[i] + (int64_t)l * (g->M + 1);
                if (lk[0] < 0 || lk[0] > g->M) { why = "bad HNSW upper link count"; goto fail; }
                for (int32_t j = 1; j <= lk[0]; ++j) {
                    if (lk[j] < 0 || lk[j] >= n || g->levels[lk[j]] < l + 1) { why = "bad HNSW upper link"; goto fail; }
                }
                for (int32_t j = lk[0] + 1; j <= g->M; ++j) lk[j] = 0;
            }
        }
        if (use_mmap) {
            g->ids = (int64_t *)(uintptr_t)pids;
            g->vec = (float *)(uintptr_t)pvec;
            keep_map = true;
        } else {
            g->ids = (int64_t *)rt_ann_dup(pids, (size_t)n * 8u);
            g->vec = (float *)rt_ann_dup(pvec, (size_t)sz);
            if (!g->ids || !g->vec) { why = "OOM"; goto fail; }
        }
        for (int64_t i = 0; i < n; ++i) {
            int64_t id;
            memcpy(&id, pids + i * 8, 8);
            if (id < 0 || id > RT_ANN_MAX_ID) { why = "bad id"; goto fail; }
            if (i > 0 && id <= ix->max_id) g->ids_unsorted = true;
            if (id > ix->max_id) ix->max_id = id;
        }
        ix->nlist = 0;
    } else {
        int64_t nlist = h.nlist;
        if (h.type == RT_ANN_FLAT ? nlist != 1 : (nlist < 1 || nlist > RT_ANN_MAX_NLIST)) { why = "bad nlist"; goto fail; }
        int64_t M = 0, ds = 0;
        if (h.type == RT_ANN_IVF_PQ) {
            M = h.pq_m;
            if (M < 1 || M > RT_ANN_PQ_MAX_M || d % M != 0 || h.pq_nbits != 8) { why = "bad PQ header"; goto fail; }
            ds = d / M;
        } else if (h.flags != 0 || h.pq_m != 0 || h.pq_nbits != 0) { why = "bad flags or PQ header"; goto fail; }
        ix->nlist = nlist; ix->pq_m = (int)M; ix->pq_nbits = (int)h.pq_nbits; ix->pq_dsub = (int)ds;
        if (h.type != RT_ANN_FLAT) {
            if (!rt_ann_mul3((uint64_t)nlist, (uint64_t)d, 4u, &sz)) { why = "bad CENT size"; goto fail; }
            const uint8_t *pc = rt_ann_rsec(&r, RT_ANN_TAG('C', 'E', 'N', 'T'), sz);
            if (!pc) { why = "bad CENT section"; goto fail; }
            if (!rt_ann_check_finite((const float *)(const void *)pc, nlist * d)) { why = "non-finite centroids"; goto fail; }
            ix->centroids = (float *)rt_ann_dup(pc, (size_t)sz);
            if (!ix->centroids) { why = "OOM"; goto fail; }
            ix->cent_t16 = rt_ann_pack_t16(ix->centroids, nlist, d);
            if (!ix->cent_t16) { why = "OOM"; goto fail; }
        }
        const uint8_t *ps = rt_ann_rsec(&r, RT_ANN_TAG('L', 'S', 'I', 'Z'), (uint64_t)nlist * 8u);
        if (!ps) { why = "bad LSIZ section"; goto fail; }
        ix->lists = (RtAnnList *)calloc((size_t)nlist, sizeof(RtAnnList));
        if (!ix->lists) { why = "OOM"; goto fail; }
        int64_t sum = 0;
        uint64_t tb = 0;
        for (int64_t l = 0; l < nlist; ++l) {
            int64_t ln;
            memcpy(&ln, ps + l * 8, 8);
            if (ln < 0 || ln > n - sum) { why = "bad list size"; goto fail; }
            sum += ln;
            ix->lists[l].n = ln;
            tb += (uint64_t)((ln + 15) / 16);
        }
        if (sum != n) { why = "list sizes do not sum to ntotal"; goto fail; }
        const uint8_t *pids = rt_ann_rsec(&r, RT_ANN_TAG('I', 'D', 'S', ' '), (uint64_t)n * 8u);
        if (!pids) { why = "bad IDS section"; goto fail; }
        for (int64_t i = 0; i < n; ++i) {
            int64_t id;
            memcpy(&id, pids + i * 8, 8);
            if (id < 0 || id > RT_ANN_MAX_ID) { why = "bad id"; goto fail; }
            if (id > ix->max_id) ix->max_id = id;
        }
        const uint8_t *pcb = NULL, *pcodes = NULL, *praw = NULL, *pvec = NULL;
        if (h.type == RT_ANN_IVF_PQ) {
            if (!rt_ann_mul3((uint64_t)M * RT_ANN_PQ_KSUB, (uint64_t)ds, 4u, &sz)) { why = "bad CBK size"; goto fail; }
            pcb = rt_ann_rsec(&r, RT_ANN_TAG('C', 'B', 'K', ' '), sz);
            if (!pcb || !rt_ann_mul3(tb, 16u, (uint64_t)M, &sz)) { why = "bad CBK section"; goto fail; }
            if (!rt_ann_check_finite((const float *)(const void *)pcb, M * RT_ANN_PQ_KSUB * ds)) { why = "non-finite codebooks"; goto fail; }
            pcodes = rt_ann_rsec(&r, RT_ANN_TAG('C', 'O', 'D', 'E'), sz);
            if (!pcodes) { why = "bad CODE section"; goto fail; }
            if (ix->store_raw) {
                if (!rt_ann_mul3((uint64_t)n, (uint64_t)d, 4u, &sz)) { why = "bad RAW size"; goto fail; }
                praw = rt_ann_rsec(&r, RT_ANN_TAG('R', 'A', 'W', ' '), sz);
                if (!praw) { why = "bad RAW section"; goto fail; }
                if (!rt_ann_check_finite((const float *)(const void *)praw, n * d)) { why = "non-finite RAW vectors"; goto fail; }
            }
            ix->codebooks = (float *)rt_ann_dup(pcb, (size_t)M * RT_ANN_PQ_KSUB * (size_t)ds * 4u);
            ix->cb_t16 = (float *)malloc((size_t)M * RT_ANN_PQ_KSUB * (size_t)ds * 4u);
            if (!ix->codebooks || !ix->cb_t16) { why = "OOM"; goto fail; }
            for (int64_t m = 0; m < M; ++m) {
                float *t = rt_ann_pack_t16(ix->codebooks + m * RT_ANN_PQ_KSUB * ds, RT_ANN_PQ_KSUB, ds);
                if (!t) { why = "OOM"; goto fail; }
                memcpy(ix->cb_t16 + m * RT_ANN_PQ_KSUB * ds, t, (size_t)RT_ANN_PQ_KSUB * (size_t)ds * 4u);
                free(t);
            }
        } else {
            if (!rt_ann_mul3(tb, 16u, (uint64_t)d * 4u, &sz)) { why = "bad VECT size"; goto fail; }
            pvec = rt_ann_rsec(&r, RT_ANN_TAG('V', 'E', 'C', 'T'), sz);
            if (!pvec) { why = "bad VECT section"; goto fail; }
            if (!rt_ann_check_finite((const float *)(const void *)pvec, (int64_t)tb * 16 * d)) { why = "non-finite vectors"; goto fail; }
        }
        size_t io = 0, bo = 0, ro = 0;
        for (int64_t l = 0; l < nlist; ++l) {
            RtAnnList *L = &ix->lists[l];
            int64_t ln = L->n;
            int64_t padn = rt_ann_round16(ln);
            size_t ib = (size_t)ln * 8u;
            size_t blk_bytes = (h.type == RT_ANN_IVF_PQ) ? (size_t)padn * (size_t)M : (size_t)padn * (size_t)d * 4u;
            size_t rb = ix->store_raw ? (size_t)ln * (size_t)d * 4u : 0u;
            if (use_mmap) {
                L->ids = (int64_t *)(uintptr_t)(pids + io);
                if (h.type == RT_ANN_IVF_PQ) L->codes = (uint8_t *)(uintptr_t)(pcodes + bo);
                else L->vec = (float *)(uintptr_t)(pvec + bo);
                if (praw) L->raw = (float *)(uintptr_t)(praw + ro);
                L->cap = 0;
                keep_map = true;
            } else {
                L->cap = padn;
                L->ids = (int64_t *)rt_ann_dup_cap(pids + io, ib, (size_t)padn * 8u);
                if (h.type == RT_ANN_IVF_PQ) L->codes = (uint8_t *)rt_ann_dup(pcodes + bo, blk_bytes);
                else L->vec = (float *)rt_ann_dup(pvec + bo, blk_bytes);
                if (praw) L->raw = (float *)rt_ann_dup_cap(praw + ro, rb, (size_t)padn * (size_t)d * 4u);
                if (!L->ids || (h.type == RT_ANN_IVF_PQ ? !L->codes : !L->vec) || (praw && !L->raw)) { why = "OOM"; goto fail; }
            }
            io += ib; bo += blk_bytes; ro += rb;
        }
    }
    if (((r.off + 63u) & ~(size_t)63u) != r.lim) { why = "trailing bytes after last section"; goto fail; }
    ix->ntotal = n;
    if (keep_map) {
        ix->readonly = true;
    } else {
        if (map) munmap(map, fsz);
        ix->map_base = NULL;
        ix->map_len = 0;
    }
    free(hbuf);
    *out_h = rt_ann_make_handle(slot, ix->gen);
    return true;
fail:
    free(hbuf);
    ix->in_use = false;
    rt_ann_release(ix);
    return rt_ann_err(errcode, errbuf, errsz, strcmp(why, "OOM") == 0 ? "ERR_OOM" : "ERR_IO", why);
}

/* -------------------------------------------------------------------------
 * RPC verbs
 * ------------------------------------------------------------------------- */

static bool rt_ann_parse_handle_tok(const char *tok, uint64_t *out) {
    if (!tok) return false;
    if (strncmp(tok, "h:", 2) == 0) tok += 2;
    return rt_parse_u64(tok, out);
}

/* Matches "key=value"; returns the value pointer or NULL. */
static const char *rt_ann_kv(const char *tok, const char *key) {
    size_t kl = strlen(key);
    if (strncmp(tok, key, kl) == 0 && tok[kl] == '=') return tok + kl + 1;
    return NULL;
}

static bool rt_ann_kv_i64(const char *tok, const char *key, int64_t lo, int64_t hi, int64_t *out, bool *matched, bool *bad) {
    const char *v = rt_ann_kv(tok, key);
    if (!v) return false;
    *matched = true;
    int64_t x = 0;
    if (!rt_parse_i64(v, &x) || x < lo || x > hi) { *bad = true; return true; }
    *out = x;
    return true;
}

/* Resolves a CPU f32 tensor handle with exactly cnt elements. */
static const float *rt_ann_f32_arg(RtState *st, const char *tok, int64_t cnt, const char *what,
                                   char *errcode, char *errbuf, size_t errsz) {
    uint64_t h = 0;
    if (!rt_ann_parse_handle_tok(tok, &h)) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", what); return NULL; }
    RtSlot *s = rt_lookup_handle(st, h);
    if (!s) { rt_ann_err(errcode, errbuf, errsz, "ERR_STALE_HANDLE", what); return NULL; }
    if (s->is_cuda || s->dtype != DT_F32) { rt_ann_err(errcode, errbuf, errsz, "ERR_DTYPE", what); return NULL; }
    if (s->numel != cnt) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", what); return NULL; }
    return (const float *)s->host_ptr;
}

static const char *rt_ann_type_name(int t) {
    switch (t) {
        case RT_ANN_FLAT: return "flat";
        case RT_ANN_IVF_FLAT: return "ivf_flat";
        case RT_ANN_IVF_PQ: return "ivf_pq";
        default: return "hnsw";
    }
}

static size_t rt_ann_bytes(const RtAnnIndex *ix) {
    size_t b = 0;
    size_t d = (size_t)ix->d;
    if (ix->centroids) b += (size_t)ix->nlist * d * 8u;
    if (ix->codebooks) b += (size_t)ix->pq_m * RT_ANN_PQ_KSUB * (size_t)ix->pq_dsub * 8u;
    for (int64_t l = 0; ix->lists && l < ix->nlist; ++l) {
        const RtAnnList *L = &ix->lists[l];
        size_t c = (size_t)(L->cap > 0 ? L->cap : rt_ann_round16(L->n));
        b += c * 8u;
        if (L->vec) b += c * d * 4u;
        if (L->codes) b += c * (size_t)ix->pq_m;
        if (L->raw) b += c * d * 4u;
    }
    const RtAnnHnsw *g = &ix->hnsw;
    if (ix->type == RT_ANN_HNSW) {
        size_t c = (size_t)g->cap;
        b += c * (d * 4u + 8u + 4u + (size_t)(g->M0 + 1) * 4u + sizeof(void *));
        for (int64_t i = 0; i < ix->ntotal; ++i) b += (size_t)g->levels[i] * (size_t)(g->M + 1) * 4u;
    }
    return b;
}

typedef enum {
    ANN_CREATE, ANN_LOAD, ANN_FREE, ANN_INFO, ANN_TRAIN, ANN_ADD,
    ANN_SEARCH, ANN_SAVE, ANN_EXPORT, ANN_VERB_COUNT
} RtAnnVerb;

/* Keep the cold ANN handlers out of the common RPC stack frame. */
#if defined(__GNUC__) || defined(__clang__)
__attribute__((noinline))
#endif
static int rt_ann_dispatch_impl(RtState *st, const char *verb, char **toks, int ntoks,
                                char *payload, size_t psz, char *errcode, char *errbuf, size_t errsz) {
    static const char *const names[ANN_VERB_COUNT] = {
        [ANN_CREATE] = "ANN_CREATE",
        [ANN_LOAD] = "ANN_LOAD",
        [ANN_FREE] = "ANN_FREE",
        [ANN_INFO] = "ANN_INFO",
        [ANN_TRAIN] = "ANN_TRAIN",
        [ANN_ADD] = "ANN_ADD",
        [ANN_SEARCH] = "ANN_SEARCH",
        [ANN_SAVE] = "ANN_SAVE",
        [ANN_EXPORT] = "ANN_EXPORT"
    };
    RtAnnVerb op = ANN_CREATE;
    while (op < ANN_VERB_COUNT && strcmp(verb, names[op]) != 0) ++op;
    if (op == ANN_VERB_COUNT) return 0;
    if (st->is_cuda) {
        rt_ann_err(errcode, errbuf, errsz, "ERR_UNSUPPORTED", "ANN verbs require the cpu backend");
        return -1;
    }
    if (op == ANN_CREATE) {
        /* ANN_CREATE <type> <metric> <d> [nlist= m= nbits= store= hnsw_m= efc= seed= iters=] */
        if (ntoks < 6) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_CREATE expects type metric d [k=v...]"); return -1; }
        int type, metric;
        if (strcmp(toks[3], "flat") == 0) type = RT_ANN_FLAT;
        else if (strcmp(toks[3], "ivf_flat") == 0) type = RT_ANN_IVF_FLAT;
        else if (strcmp(toks[3], "ivf_pq") == 0) type = RT_ANN_IVF_PQ;
        else if (strcmp(toks[3], "hnsw") == 0) type = RT_ANN_HNSW;
        else { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "unknown ANN index type"); return -1; }
        if (strcmp(toks[4], "l2") == 0) metric = RT_ANN_L2;
        else if (strcmp(toks[4], "ip") == 0) metric = RT_ANN_IP;
        else { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "unknown ANN metric (l2|ip)"); return -1; }
        int64_t d = 0;
        if (!rt_parse_i64(toks[5], &d) || d < 1 || d > RT_ANN_MAX_D) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN d out of range"); return -1; }
        int64_t nlist = 1, m = 8, nbits = 8, store = 0, hm = 16, efc = 40, seed = 1234, iters = 10;
        bool bad = false;
        for (int i = 6; i < ntoks; ++i) {
            bool mt = false;
            rt_ann_kv_i64(toks[i], "nlist", 1, RT_ANN_MAX_NLIST, &nlist, &mt, &bad);
            rt_ann_kv_i64(toks[i], "m", 1, RT_ANN_PQ_MAX_M, &m, &mt, &bad);
            rt_ann_kv_i64(toks[i], "nbits", 1, 16, &nbits, &mt, &bad);
            rt_ann_kv_i64(toks[i], "store", 0, 1, &store, &mt, &bad);
            rt_ann_kv_i64(toks[i], "hnsw_m", 2, RT_ANN_HNSW_MAX_M, &hm, &mt, &bad);
            rt_ann_kv_i64(toks[i], "efc", 1, RT_ANN_MAX_EF, &efc, &mt, &bad);
            rt_ann_kv_i64(toks[i], "seed", 0, INT64_MAX, &seed, &mt, &bad);
            rt_ann_kv_i64(toks[i], "iters", 0, RT_ANN_MAX_ITERS, &iters, &mt, &bad);
            if (!mt || bad) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "bad ANN_CREATE option"); return -1; }
        }
        if (type == RT_ANN_IVF_PQ && (nbits != 8 || d % m != 0)) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "IVF-PQ needs nbits=8 and d divisible by m");
            return -1;
        }
        int slot = rt_ann_alloc_index(st);
        if (slot < 0) { rt_ann_err(errcode, errbuf, errsz, "ERR_LIMIT", "ANN index table full"); return -1; }
        RtAnnIndex *ix = &g_rt_ann[slot];
        ix->type = type; ix->metric = metric; ix->d = d; ix->seed = (uint64_t)seed; ix->iters = (int)iters;
        ix->nlist = (type == RT_ANN_FLAT) ? 1 : (type == RT_ANN_HNSW ? 0 : nlist);
        if (type == RT_ANN_IVF_PQ) { ix->pq_m = (int)m; ix->pq_nbits = 8; ix->pq_dsub = (int)(d / m); ix->store_raw = store != 0; }
        if (type == RT_ANN_HNSW) { ix->hnsw.M = (int)hm; ix->hnsw.M0 = (int)(2 * hm); ix->hnsw.efc = (int)efc; }
        ix->trained = (type == RT_ANN_FLAT || type == RT_ANN_HNSW);
        if (ix->nlist > 0) {
            ix->lists = (RtAnnList *)calloc((size_t)ix->nlist, sizeof(RtAnnList));
            if (!ix->lists) { ix->in_use = false; rt_ann_release(ix); rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", "OOM allocating lists"); return -1; }
        }
        snprintf(payload, psz, "%" PRIu64, rt_ann_make_handle(slot, ix->gen));
        return 1;
    }
    if (op == ANN_LOAD) {
        if (ntoks != 4 && ntoks != 5) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_LOAD expects path [mmap=0|1]"); return -1; }
        int64_t mm = 0;
        if (ntoks == 5) {
            bool mt = false, bad = false;
            rt_ann_kv_i64(toks[4], "mmap", 0, 1, &mm, &mt, &bad);
            if (!mt || bad) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "bad ANN_LOAD option"); return -1; }
        }
        uint64_t h = 0;
        if (!rt_ann_load(st, toks[3], mm == 1, &h, errcode, errbuf, errsz)) return -1;
        snprintf(payload, psz, "%" PRIu64, h);
        return 1;
    }
    /* Every remaining verb names an index first. */
    if (ntoks < 4) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN verb expects an index handle"); return -1; }
    uint64_t ih = 0;
    if (!rt_parse_u64(toks[3], &ih)) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "bad ANN index handle"); return -1; }
    RtAnnIndex *ix = rt_ann_lookup(ih);
    if (!ix) { rt_ann_err(errcode, errbuf, errsz, "ERR_STALE_HANDLE", "stale ANN index handle"); return -1; }
    if (op == ANN_FREE) {
        if (ntoks != 4) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_FREE expects index"); return -1; }
        ix->in_use = false;
        rt_ann_release(ix);
        payload[0] = '\0';
        return 1;
    }
    if (op == ANN_INFO) {
        if (ntoks != 4) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_INFO expects index"); return -1; }
        snprintf(payload, psz,
                 "type=%s metric=%s d=%" PRId64 " ntotal=%" PRId64 " trained=%d readonly=%d nlist=%" PRId64
                 " pq_m=%d nbits=%d store=%d hnsw_m=%d efc=%d max_level=%d max_id=%" PRId64 " bytes=%zu",
                 rt_ann_type_name(ix->type), ix->metric == RT_ANN_L2 ? "l2" : "ip", ix->d, ix->ntotal,
                 ix->trained ? 1 : 0, ix->readonly ? 1 : 0, ix->nlist, ix->pq_m, ix->pq_nbits,
                 ix->store_raw ? 1 : 0, ix->hnsw.M, ix->hnsw.efc, ix->hnsw.max_level, ix->max_id, rt_ann_bytes(ix));
        return 1;
    }
    if (op == ANN_TRAIN) {
        /* ANN_TRAIN <idx> <x_h> <n> */
        int64_t n = 0, cnt = 0;
        if (ntoks != 6 || !rt_parse_i64(toks[5], &n) || n < 1 || n > RT_ANN_MAX_NTOTAL ||
            __builtin_mul_overflow(n, ix->d, &cnt)) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_TRAIN expects index x n>=1");
            return -1;
        }
        if (ix->readonly) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "index is read-only (mmap load)"); return -1; }
        const float *x = rt_ann_f32_arg(st, toks[4], cnt, "ANN_TRAIN x must be a cpu f32 tensor of n*d", errcode, errbuf, errsz);
        if (!x) return -1;
        if (!rt_ann_check_finite(x, cnt)) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_TRAIN x has non-finite values"); return -1; }
        if (!rt_ann_train(st, ix, x, n, errcode, errbuf, errsz)) return -1;
        snprintf(payload, psz, "%" PRId64, n);
        return 1;
    }
    if (op == ANN_ADD) {
        /* ANN_ADD <idx> <x_h> <n> <ids_h|none> */
        int64_t n = 0, cnt = 0;
        if (ntoks != 7 || !rt_parse_i64(toks[5], &n) || n < 0 || n > RT_ANN_MAX_NTOTAL ||
            __builtin_mul_overflow(n, ix->d, &cnt)) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_ADD expects index x n ids|none");
            return -1;
        }
        const float *x = rt_ann_f32_arg(st, toks[4], cnt, "ANN_ADD x must be a cpu f32 tensor of n*d", errcode, errbuf, errsz);
        if (!x) return -1;
        const int64_t *ids = NULL;
        if (strcmp(toks[6], "none") != 0) {
            uint64_t hi = 0;
            if (!rt_ann_parse_handle_tok(toks[6], &hi)) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "bad ANN_ADD ids handle"); return -1; }
            RtSlot *si = rt_lookup_handle(st, hi);
            if (!si) { rt_ann_err(errcode, errbuf, errsz, "ERR_STALE_HANDLE", "stale ANN_ADD ids handle"); return -1; }
            if (si->is_cuda || si->dtype != DT_I64) { rt_ann_err(errcode, errbuf, errsz, "ERR_DTYPE", "ANN_ADD ids must be cpu i64"); return -1; }
            if (si->numel != n) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_ADD ids numel must equal n"); return -1; }
            ids = (const int64_t *)si->host_ptr;
        }
        if (!rt_ann_check_finite(x, cnt)) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_ADD x has non-finite values"); return -1; }
        if (!rt_ann_add(st, ix, x, n, ids, errcode, errbuf, errsz)) return -1;
        snprintf(payload, psz, "%" PRId64, ix->ntotal);
        return 1;
    }
    if (op == ANN_SEARCH) {
        /* ANN_SEARCH <idx> <q_h> <nq> <k> [nprobe= ef= rerank= filter=h rerank_src=h] */
        int64_t nq = 0, k = 0, cnt = 0, outn = 0;
        if (ntoks < 7 || !rt_parse_i64(toks[5], &nq) || !rt_parse_i64(toks[6], &k) || nq < 1 ||
            nq > RT_ANN_MAX_NTOTAL || __builtin_mul_overflow(nq, ix->d, &cnt)) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_SEARCH expects index q nq k [k=v...]");
            return -1;
        }
        if (!ix->trained) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "index is not trained"); return -1; }
        if (k < 1 || k > RT_ANN_MAX_K || k > ix->ntotal) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_SEARCH needs 1 <= k <= min(ntotal, 65536)");
            return -1;
        }
        if (__builtin_mul_overflow(nq, k, &outn)) { rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "nq*k overflow"); return -1; }
        RtAnnSearchCtx c;
        memset(&c, 0, sizeof(c));
        c.ix = ix; c.nq = nq; c.k = k; c.nprobe = 1; c.ef = 16; c.rerank = 0;
        for (int i = 7; i < ntoks; ++i) {
            bool mt = false, bad = false;
            rt_ann_kv_i64(toks[i], "nprobe", 1, RT_ANN_MAX_NLIST, &c.nprobe, &mt, &bad);
            rt_ann_kv_i64(toks[i], "ef", 1, RT_ANN_MAX_EF, &c.ef, &mt, &bad);
            rt_ann_kv_i64(toks[i], "rerank", 0, RT_ANN_MAX_K, &c.rerank, &mt, &bad);
            const char *fv = rt_ann_kv(toks[i], "filter");
            const char *rv = rt_ann_kv(toks[i], "rerank_src");
            if (fv) {
                mt = true;
                uint64_t fh = 0;
                RtSlot *fs = rt_ann_parse_handle_tok(fv, &fh) ? rt_lookup_handle(st, fh) : NULL;
                if (!fs) { rt_ann_err(errcode, errbuf, errsz, "ERR_STALE_HANDLE", "stale ANN filter handle"); return -1; }
                if (fs->is_cuda || fs->dtype != DT_U8) { rt_ann_err(errcode, errbuf, errsz, "ERR_DTYPE", "ANN filter must be a cpu u8 bitmap"); return -1; }
                if (fs->numel > (INT64_MAX / 8)) { bad = true; }
                c.filter = (const uint8_t *)fs->host_ptr;
                c.fbits = fs->numel * 8;
            }
            if (rv) {
                mt = true;
                uint64_t rh = 0;
                RtSlot *rs = rt_ann_parse_handle_tok(rv, &rh) ? rt_lookup_handle(st, rh) : NULL;
                if (!rs) { rt_ann_err(errcode, errbuf, errsz, "ERR_STALE_HANDLE", "stale ANN rerank_src handle"); return -1; }
                if (rs->is_cuda || rs->dtype != DT_F32) { rt_ann_err(errcode, errbuf, errsz, "ERR_DTYPE", "ANN rerank_src must be cpu f32"); return -1; }
                if (rs->numel % ix->d != 0) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "rerank_src numel must be rows*d"); return -1; }
                c.rr_src = (const float *)rs->host_ptr;
                c.rr_rows = rs->numel / ix->d;
            }
            if (!mt || bad) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "bad ANN_SEARCH option"); return -1; }
        }
        if (ix->type == RT_ANN_IVF_FLAT || ix->type == RT_ANN_IVF_PQ) {
            if (c.nprobe > ix->nlist) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "nprobe must be <= nlist"); return -1; }
        } else {
            c.nprobe = 1;
        }
        if (c.rerank > 0) {
            if (ix->type != RT_ANN_IVF_PQ) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "rerank only applies to ivf_pq"); return -1; }
            if (c.rerank < k) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "rerank must be >= k"); return -1; }
            if (!c.rr_src && !ix->store_raw) {
                rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "rerank needs store=1 or rerank_src");
                return -1;
            }
            if (c.rr_src && ix->max_id >= c.rr_rows) { rt_ann_err(errcode, errbuf, errsz, "ERR_RANGE", "rerank_src has fewer rows than max id + 1"); return -1; }
        } else if (c.rr_src) {
            rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "rerank_src requires rerank > 0");
            return -1;
        }
        c.q = rt_ann_f32_arg(st, toks[4], cnt, "ANN_SEARCH q must be a cpu f32 tensor of nq*d", errcode, errbuf, errsz);
        if (!c.q) return -1;
        if (!rt_ann_check_finite(c.q, cnt)) { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "ANN_SEARCH q has non-finite values"); return -1; }
        uint64_t hd = 0, hl = 0;
        char eb[128];
        int sd = rt_alloc_slot(st, DT_F32, outn, &hd, eb, sizeof(eb));
        if (sd < 0) { rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", eb); return -1; }
        int sl = rt_alloc_slot(st, DT_I64, outn, &hl, eb, sizeof(eb));
        if (sl < 0) { rt_free_slot_idx(st, sd); rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", eb); return -1; }
        c.out_d = (float *)st->slots[sd].host_ptr;
        c.out_l = (int64_t *)st->slots[sl].host_ptr;
        if (!rt_ann_search(st, ix, &c, errcode, errbuf, errsz)) {
            rt_free_slot_idx(st, sl);
            rt_free_slot_idx(st, sd);
            return -1;
        }
        snprintf(payload, psz, "%" PRIu64 " %" PRIu64, hd, hl);
        return 1;
    }
    if (op == ANN_SAVE) {
        if (ntoks != 5) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_SAVE expects index path"); return -1; }
        uint64_t bytes = 0;
        if (!rt_ann_save(st, ix, toks[4], &bytes, errcode, errbuf, errsz)) return -1;
        snprintf(payload, psz, "%" PRIu64, bytes);
        return 1;
    }
    if (op == ANN_EXPORT) {
        /* ANN_EXPORT <idx> centroids|codebook -> f32 tensor handle */
        if (ntoks != 5) { rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "ANN_EXPORT expects index centroids|codebook"); return -1; }
        const float *src = NULL;
        int64_t cnt = 0;
        if (ix->trained && strcmp(toks[4], "centroids") == 0 && ix->centroids) { src = ix->centroids; cnt = ix->nlist * ix->d; }
        else if (ix->trained && strcmp(toks[4], "codebook") == 0 && ix->codebooks) { src = ix->codebooks; cnt = (int64_t)ix->pq_m * RT_ANN_PQ_KSUB * ix->pq_dsub; }
        else { rt_ann_err(errcode, errbuf, errsz, "ERR_INVALID_ARG", "nothing to export (untrained or wrong type)"); return -1; }
        uint64_t h = 0;
        char eb[128];
        int s = rt_alloc_slot(st, DT_F32, cnt, &h, eb, sizeof(eb));
        if (s < 0) { rt_ann_err(errcode, errbuf, errsz, "ERR_OOM", eb); return -1; }
        memcpy(st->slots[s].host_ptr, src, (size_t)cnt * sizeof(float));
        snprintf(payload, psz, "%" PRIu64, h);
        return 1;
    }
    rt_ann_err(errcode, errbuf, errsz, "ERR_PARSE", "unknown verb");
    return -1;
}

/* Returns 0 when verb is not an ANN verb, 1 on success (payload set), -1 on error. */
static int rt_ann_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                               char *payload, size_t psz, char *errcode, char *errbuf, size_t errsz) {
    if (strncmp(verb, "ANN_", 4) != 0) return 0;
    if (ntoks < 3) return 0;
    return rt_ann_dispatch_impl(st, verb, toks, ntoks, payload, psz, errcode, errbuf, errsz);
}

#if defined(__clang__)
#pragma float_control(pop)
#elif defined(__GNUC__)
#pragma GCC pop_options
#endif

#endif
