#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "rt_device_abi.h"
#include "rt_fp8.h"
#include "rt_ptx_entry.h"

#define CUDA_ERROR_INVALID_VALUE 1
#define CUDA_ERROR_OUT_OF_MEMORY 2
#define CUDA_ERROR_ILLEGAL_STATE 401
#define CUDA_ERROR_NOT_FOUND 500
#define CUDA_ERROR_NOT_SUPPORTED 801
#define CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED 900
#define CUDA_ERROR_STREAM_CAPTURE_INVALIDATED 901
#define CUDA_ERROR_STREAM_CAPTURE_IMPLICIT 906
#define MOCK_FUNC_ATTR_MAX_DYNAMIC_SMEM 8
#define MOCK_DEFAULT_MAX_DYNAMIC_SMEM 49152
#define MOCK_SM80_MAX_DYNAMIC_SMEM 166912
#define MOCK_SM90_MAX_DYNAMIC_SMEM 232448

static int mock_max_dynamic_smem(void) {
    const char *env_maj = getenv("ALIEN_ML_MOCK_CC_MAJOR");
    int maj = (env_maj && env_maj[0] != '\0') ? (int)strtol(env_maj, NULL, 10) : 8;
    return (maj >= 9) ? MOCK_SM90_MAX_DYNAMIC_SMEM : MOCK_SM80_MAX_DYNAMIC_SMEM;
}
#define MOCK_STREAM_NON_BLOCKING 1u
#define MOCK_CAPTURE_MAX_PARAMS 32

struct CUctx_st {
    int dev;
    int refcount;
};

struct CUfunc_st {
    char name[128];
    int max_dynamic_smem;
    struct CUfunc_st *next;
};

struct CUmod_st {
    size_t image_len;
    char *image;
    struct CUfunc_st *funcs;
};

/* Shares the daemon's .entry lexer so whitespace, comments and quoted strings
 * have the same meaning when a test resolves a kernel through the mock. */
static int mock_ptx_has_entry(const char *image, const char *name) {
    return rt_ptx_find_entry(image, name) != NULL;
}

/* Mock CUDA Graphs. Work queued on a capturing stream is recorded instead of
 * executed and replayed by cuGraphLaunch: kernel launches (the nine built-in
 * plan kernels, the alien_pr_* RecSys plan kernels and the f32 vec add / sub /
 * mul / div kernels are emulated on the CPU, others are no-ops), memsets, device
 * copies and host-to-device copies (which re-read their source on every
 * replay). Calls the CUDA driver forbids during capture (synchronizing the
 * capturing stream, legacy-stream work while a blocking stream captures,
 * device-to-host copies, cuMemFree, and cuMemAlloc or module loads outside
 * relaxed mode) fail and invalidate the capture, as on real hardware. */
#define MOCK_STREAM_MAGIC UINT64_C(0x4d4f434b53545231)
#define MOCK_HOST_CTX_MAX 160
typedef void (*MockHostFn)(const void *ctx);

typedef enum {
    MOCK_NODE_LAUNCH = 1,
    MOCK_NODE_MEMCPY_D2D = 2,
    MOCK_NODE_MEMSET = 3,
    MOCK_NODE_MEMCPY_H2D = 4,
    MOCK_NODE_HOST = 5
} MockNodeKind;

typedef struct {
    int kind;
    /* MOCK_NODE_LAUNCH */
    struct CUfunc_st *func;
    unsigned int gx, gy, gz, bx, by, bz;
    int nparam;
    uint64_t params[MOCK_CAPTURE_MAX_PARAMS];
    /* MOCK_NODE_MEMCPY_D2D and MOCK_NODE_MEMCPY_H2D (host_src) */
    CUdeviceptr dst, src;
    const void *host_src;
    size_t nbytes;
    /* MOCK_NODE_MEMSET: memset_n elements of memset_elem (1, 2 or 4) bytes */
    unsigned int memset_val;
    unsigned int memset_elem;
    size_t memset_n;
    /* MOCK_NODE_HOST: host callback and its copied argument block */
    MockHostFn host_fn;
    unsigned char host_ctx[MOCK_HOST_CTX_MAX];
} MockGraphNode;

struct CUgraph_st {
    MockGraphNode *nodes;
    size_t len;
    size_t cap;
};

struct CUgraphExec_st {
    MockGraphNode *nodes; /* owned heap copy */
    size_t len;
};

/* CR2-W3: test-only host-work hook. mock_libcublas.so reaches it through the stream it was
 * given (magic-checked), so its GEMMs are recorded into and replayed by mock CUDA Graphs
 * instead of running once at capture time. */

struct CUstream_st {
    unsigned int flags;
    unsigned int pad;
    uint64_t magic;
    CUresult (*enqueue_host)(CUstream, MockHostFn, const void *, size_t);
};

struct CUevent_st {
    int id;
    unsigned int flags;
    int recorded;
    struct timespec ts;
};

static int mock_fail_nth(const char *env_name, long *counter) {
    const char *v = getenv(env_name);
    if (!v || v[0] == '\0') return 0;
    long target = strtol(v, NULL, 10);
    if (target <= 0) return 0;
    (*counter)++;
    return (*counter == target) ? 1 : 0;
}

static void mock_log_event(const char *kind, int id) {
    const char *path = getenv("ALIEN_ML_MOCK_CUDA_EVENT_LOG");
    if (!path || path[0] == '\0') return;
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd < 0) return;
    char buf[64];
    int pos = 0;
    while (kind[pos] && pos < 32) {
        buf[pos] = kind[pos];
        pos++;
    }
    buf[pos++] = ' ';
    char digits[16];
    int nd = 0;
    unsigned int u = (id < 0) ? 0u : (unsigned int)id;
    do {
        digits[nd++] = (char)('0' + (u % 10u));
        u /= 10u;
    } while (u > 0u && nd < 16);
    while (nd > 0) buf[pos++] = digits[--nd];
    buf[pos++] = '\n';
    ssize_t wr = write(fd, buf, (size_t)pos);
    (void)wr;
    close(fd);
}

static struct CUctx_st g_primary_ctx = {0, 0};
static CUstream g_stream;
static CUstream g_capture_stream;

static struct CUgraph_st *g_capture;
static int g_capture_mode;
static int g_capture_invalid;
/* The calling thread's capture interaction mode (cuThreadExchangeStreamCaptureMode). The mock
 * serves one thread, so a single global stands in for the thread-local value. */
static int g_thread_capture_mode = CU_STREAM_CAPTURE_MODE_GLOBAL;

/* -------------------------------------------------------------------------
 * CPU dispatch for the 9 built-in alien_plan_*_f32/i64 PTX kernels. Called
 * both by eager cuLaunchKernel and during cuGraphLaunch replay.
 *
 * All kernels are deterministic, atomics-free (bwd uses sequential adds in
 * the mock since there is only one thread), and match the CPU rt_op_*
 * reference bit-for-bit for the dtypes they support.
 * ------------------------------------------------------------------------- */

static int32_t mock_read_s32(uint64_t raw) { return (int32_t)(raw & 0xffffffffu); }
static float   mock_read_f32(uint64_t raw) { uint32_t u = (uint32_t)(raw & 0xffffffffu); float f; memcpy(&f, &u, 4); return f; }
static int64_t mock_read_s64(uint64_t raw) { return (int64_t)raw; }

static int64_t mock_read_idx(const void *base, int is_i64, int64_t i) {
    if (!base) return 0;
    if (is_i64) return ((const int64_t *)base)[i];
    return (int64_t)((const int32_t *)base)[i];
}

static void mock_exec_embedding_bag_f32(const MockGraphNode *n) {
    const float *tbl = (const float *)(uintptr_t)n->params[0];
    const void *vals = (const void *)(uintptr_t)n->params[1];
    const void *offs = (const void *)(uintptr_t)n->params[2];
    const float *wts = (const float *)(uintptr_t)n->params[3];
    float *out = (float *)(uintptr_t)n->params[4];
    int64_t V = mock_read_s64(n->params[5]);
    int64_t D = mock_read_s64(n->params[6]);
    int64_t L = mock_read_s64(n->params[7]);
    int32_t B = mock_read_s32(n->params[8]);
    int32_t mode = mock_read_s32(n->params[9]);
    int32_t has_w = mock_read_s32(n->params[10]);
    int32_t idx_i64 = mock_read_s32(n->params[11]);
    int32_t off_i64 = mock_read_s32(n->params[12]);
    if (!tbl || !vals || !offs || !out || D <= 0 || B < 0) return;
    for (int64_t b = 0; b < B; ++b) {
        int64_t s0 = mock_read_idx(offs, off_i64, b);
        int64_t s1 = mock_read_idx(offs, off_i64, b + 1);
        float *dst = out + b * D;
        for (int64_t d = 0; d < D; ++d) dst[d] = 0.0f;
        if (s0 < 0 || s1 > L || s1 < s0) continue;
        for (int64_t k = s0; k < s1; ++k) {
            int64_t r = mock_read_idx(vals, idx_i64, k);
            if (r < 0 || r >= V) continue;
            float w = has_w && wts ? wts[k] : 1.0f;
            for (int64_t d = 0; d < D; ++d) dst[d] += tbl[r * D + d] * w;
        }
        if (mode != 0 && (s1 - s0) > 1) {
            float inv = 1.0f / (float)(s1 - s0);
            for (int64_t d = 0; d < D; ++d) dst[d] *= inv;
        }
    }
}

static void mock_exec_embedding_bag_bwd_f32(const MockGraphNode *n) {
    const float *dout = (const float *)(uintptr_t)n->params[0];
    const void *vals = (const void *)(uintptr_t)n->params[1];
    const void *offs = (const void *)(uintptr_t)n->params[2];
    const float *wts = (const float *)(uintptr_t)n->params[3];
    float *dtbl = (float *)(uintptr_t)n->params[4];
    int64_t V = mock_read_s64(n->params[5]);
    int64_t D = mock_read_s64(n->params[6]);
    int64_t L = mock_read_s64(n->params[7]);
    int32_t B = mock_read_s32(n->params[8]);
    int32_t mode = mock_read_s32(n->params[9]);
    int32_t has_w = mock_read_s32(n->params[10]);
    int32_t idx_i64 = mock_read_s32(n->params[11]);
    int32_t off_i64 = mock_read_s32(n->params[12]);
    if (!dout || !vals || !offs || !dtbl || D <= 0 || B < 0 || V < 0) return;
    for (int64_t v = 0; v < V * D; ++v) dtbl[v] = 0.0f;
    for (int64_t b = 0; b < B; ++b) {
        int64_t s0 = mock_read_idx(offs, off_i64, b);
        int64_t s1 = mock_read_idx(offs, off_i64, b + 1);
        if (s0 < 0 || s1 > L || s1 < s0) continue;
        const float *gsrc = dout + b * D;
        float mean_scale = (mode != 0 && (s1 - s0) > 1) ? (1.0f / (float)(s1 - s0)) : 1.0f;
        for (int64_t k = s0; k < s1; ++k) {
            int64_t r = mock_read_idx(vals, idx_i64, k);
            if (r < 0 || r >= V) continue;
            float sc = has_w && wts ? wts[k] : mean_scale;
            for (int64_t d = 0; d < D; ++d) dtbl[r * D + d] += gsrc[d] * sc;
        }
    }
}

static void mock_exec_rwad_state_f32(const MockGraphNode *n) {
    const float *acc = (const float *)(uintptr_t)n->params[0];
    const float *grad = (const float *)(uintptr_t)n->params[1];
    float *na = (float *)(uintptr_t)n->params[2];
    int64_t V = mock_read_s64(n->params[3]);
    int64_t D = mock_read_s64(n->params[4]);
    const float *w = (const float *)(uintptr_t)n->params[5];
    float wd = mock_read_f32(n->params[6]);
    if (!acc || !grad || !na || D <= 0 || V < 0 || (wd != 0.0f && !w)) return;
    /* Mirrors PTX kernel 3 (and the f32 CPU path): wd == 0 sums g*g as 16 lane partials over the
     * first floor(D/16)*16 columns, the fixed _mm512_reduce_add_ps tree, then a sequential tail;
     * wd != 0 sums (g + wd*w)^2 sequentially; acc == 0 copies acc[v]; else acc[v] + s / (float)D. */
    float df = (float)D;
    for (int64_t v = 0; v < V; ++v) {
        const float *gr = grad + v * D;
        float s = 0.0f;
        int64_t d = 0;
        if (wd == 0.0f) {
            float lane[16] = {0};
            for (; d + 16 <= D; d += 16)
                for (int j = 0; j < 16; ++j) { float sq = gr[d + j] * gr[d + j]; lane[j] = lane[j] + sq; }
            for (int j = 0; j < 8; ++j) lane[j] = lane[j + 8] + lane[j];
            for (int j = 0; j < 4; ++j) lane[j] = lane[j + 4] + lane[j];
            float t0 = lane[0] + lane[2], t1 = lane[1] + lane[3];
            s = t0 + t1;
            for (; d < D; ++d) { float sq = gr[d] * gr[d]; s = s + sq; }
        } else {
            const float *wr = w + v * D;
            for (; d < D; ++d) {
                float wv = wd * wr[d];
                float ge = gr[d] + wv;
                float sq = ge * ge;
                s = s + sq;
            }
        }
        if (s == 0.0f) { na[v] = acc[v]; continue; }
        float q = s / df;
        na[v] = acc[v] + q;
    }
}

static void mock_exec_rwad_param_f32(const MockGraphNode *n) {
    const float *w = (const float *)(uintptr_t)n->params[0];
    const float *g = (const float *)(uintptr_t)n->params[1];
    const float *na = (const float *)(uintptr_t)n->params[2];
    float *out = (float *)(uintptr_t)n->params[3];
    int64_t V = mock_read_s64(n->params[4]);
    int64_t D = mock_read_s64(n->params[5]);
    float lr = mock_read_f32(n->params[6]);
    float eps = mock_read_f32(n->params[7]);
    float wd = mock_read_f32(n->params[8]);
    if (!w || !g || !na || !out || D <= 0 || V < 0) return;
    /* Mirrors PTX kernel 4 and CPU rt_op_rowwise_adagrad_param bit for bit: g_eff = g when
     * wd == 0 (never 0 * w), w - g_eff * (lr / denom) when that scale is usable, otherwise
     * w - lr * (g_eff / denom), and a verbatim copy of all-zero-grad rows in the wd == 0 case. */
    bool scalars_ok = isfinite(lr) && isfinite(eps) && eps > 0.0f;
    for (int64_t v = 0; v < V; ++v) {
        float sv = na[v];
        float denom = sqrtf(sv) + eps;
        float scale = lr / denom;
        bool fast_scale = isfinite(scale) && (lr == 0.0f || scale != 0.0f);
        bool copy_ok = wd == 0.0f && scalars_ok && sv >= 0.0f && isfinite(sv);
        bool nonzero = false;
        for (int64_t d = 0; d < D && copy_ok; ++d) if (g[v * D + d] != 0.0f) { nonzero = true; break; }
        for (int64_t d = 0; d < D; ++d) {
            int64_t k = v * D + d;
            if (copy_ok && !nonzero) { out[k] = w[k]; continue; }
            float ge = g[k];
            if (wd != 0.0f) { float t = wd * w[k]; ge = g[k] + t; }
            float term;
            if (fast_scale) term = ge * scale;
            else { float q = ge / denom; term = lr * q; }
            out[k] = w[k] - term;
        }
    }
}

static void mock_exec_j2p_f32(const MockGraphNode *n) {
    const float *vals = (const float *)(uintptr_t)n->params[0];
    const void *offs = (const void *)(uintptr_t)n->params[1];
    float *out = (float *)(uintptr_t)n->params[2];
    int64_t D = mock_read_s64(n->params[3]);
    int64_t L = mock_read_s64(n->params[4]);
    int32_t B = mock_read_s32(n->params[5]);
    int32_t max_len = mock_read_s32(n->params[6]);
    int32_t off_i64 = mock_read_s32(n->params[7]);
    float pad = mock_read_f32(n->params[8]);
    if (!vals || !offs || !out || D <= 0 || max_len < 0 || B < 0) return;
    int64_t total = (int64_t)B * max_len * D;
    for (int64_t i = 0; i < total; ++i) out[i] = pad;
    for (int64_t b = 0; b < B; ++b) {
        int64_t s0 = mock_read_idx(offs, off_i64, b);
        int64_t s1 = mock_read_idx(offs, off_i64, b + 1);
        if (s0 < 0 || s1 > L || s1 < s0) continue;
        int64_t cnt = s1 - s0;
        if (cnt > max_len) cnt = max_len;
        for (int64_t j = 0; j < cnt; ++j) {
            for (int64_t d = 0; d < D; ++d)
                out[b * max_len * D + j * D + d] = vals[(s0 + j) * D + d];
        }
    }
}

static void mock_exec_p2j_f32(const MockGraphNode *n) {
    const float *padded = (const float *)(uintptr_t)n->params[0];
    const void *offs = (const void *)(uintptr_t)n->params[1];
    const int32_t *batch_id = (const int32_t *)(uintptr_t)n->params[2];
    float *out = (float *)(uintptr_t)n->params[3];
    int64_t D = mock_read_s64(n->params[4]);
    int64_t L = mock_read_s64(n->params[5]);
    int32_t B = mock_read_s32(n->params[6]);
    int32_t max_len = mock_read_s32(n->params[7]);
    int32_t off_i64 = mock_read_s32(n->params[8]);
    if (!padded || !offs || !out || !batch_id || D <= 0 || L < 0) return;
    for (int64_t l = 0; l < L; ++l) {
        int64_t b = batch_id[l];
        for (int64_t d = 0; d < D; ++d) out[l * D + d] = 0.0f;
        /* Sentinel (-1) or out-of-range b: row stays zero (matches PTX bounds check). */
        if (b < 0 || b >= B) continue;
        int64_t s0 = mock_read_idx(offs, off_i64, b);
        int64_t j = l - s0;
        if (j < 0 || j >= max_len) continue;
        for (int64_t d = 0; d < D; ++d)
            out[l * D + d] = padded[b * max_len * D + j * D + d];
    }
}

static void mock_exec_bucketize_f32_i64(const MockGraphNode *n) {
    const float *x = (const float *)(uintptr_t)n->params[0];
    const float *bnd = (const float *)(uintptr_t)n->params[1];
    int64_t *out = (int64_t *)(uintptr_t)n->params[2];
    int64_t N = mock_read_s64(n->params[3]);
    int64_t M = mock_read_s64(n->params[4]);
    int32_t right = mock_read_s32(n->params[5]);
    if (!x || !bnd || !out) return;
    for (int64_t i = 0; i < N; ++i) {
        float v = x[i];
        /* NaN bucketizes to M (matches CPU rt_op_bucketize and torch.bucketize). */
        if (isnan(v)) { out[i] = M; continue; }
        int64_t lo = 0, hi = M;
        while (lo < hi) {
            int64_t mid = lo + (hi - lo) / 2;
            /* torch/CPU negated compares: a NaN boundary moves lo right (matches PTX kernel 7). */
            int cmp = right ? !(bnd[mid] > v) : !(bnd[mid] >= v);
            if (cmp) lo = mid + 1; else hi = mid;
        }
        out[i] = lo;
    }
}

static void mock_exec_argsort_i64(const MockGraphNode *n) {
    const int64_t *x = (const int64_t *)(uintptr_t)n->params[0];
    int64_t *out = (int64_t *)(uintptr_t)n->params[1];
    int64_t N = mock_read_s64(n->params[2]);
    int32_t desc = mock_read_s32(n->params[3]);
    int64_t outer = mock_read_s64(n->params[4]);
    if (!x || !out || N < 0 || outer < 0) return;
    for (int64_t o = 0; o < outer; ++o) {
        const int64_t *row_x = x + (size_t)o * N;
        int64_t *row_o = out + (size_t)o * N;
        for (int64_t i = 0; i < N; ++i) row_o[i] = i;
        for (int64_t i = 1; i < N; ++i) {
            int64_t idx = row_o[i];
            int64_t key = row_x[idx];
            int64_t j = i;
            while (j > 0) {
                int64_t idx_prev = row_o[j - 1];
                int64_t key_prev = row_x[idx_prev];
                int cmp = desc ? (key_prev < key) : (key_prev > key);
                if (!cmp) break;
                row_o[j] = row_o[j - 1];
                j--;
            }
            row_o[j] = idx;
        }
    }
}

static void mock_exec_unique_consecutive_i64(const MockGraphNode *n) {
    const int64_t *in = (const int64_t *)(uintptr_t)n->params[0];
    int64_t *out = (int64_t *)(uintptr_t)n->params[1];
    int64_t *inv = (int64_t *)(uintptr_t)n->params[2];
    int64_t *cnt = (int64_t *)(uintptr_t)n->params[3];
    int64_t *n_unique = (int64_t *)(uintptr_t)n->params[4];
    int64_t N = mock_read_s64(n->params[5]);
    if (!in || !out || !inv || !cnt || !n_unique) return;
    if (N <= 0) { *n_unique = 0; return; }
    int64_t w = 0, c = 1;
    int64_t cur = in[0];
    inv[0] = 0;
    for (int64_t i = 1; i < N; ++i) {
        if (in[i] == cur) { c++; }
        else { out[w] = cur; cnt[w] = c; w++; cur = in[i]; c = 1; }
        inv[i] = w;
    }
    out[w] = cur; cnt[w] = c;
    *n_unique = w + 1;
}

/* CR2-W3 begin */
/* -------------------------------------------------------------------------
 * CPU emulation of the RT_CUDA_PLAN_RECSYS_PTX kernels (alien_pr_*) and the four
 * equal-numel f32 vec kernels plans route EW_BINARY to. Each launch runs the whole
 * problem sequentially with the kernel's own arithmetic contract (atomics become
 * ordered adds), so mock-CUDA plans match the CPU daemon within float rounding.
 * ------------------------------------------------------------------------- */

static float mock_pr_bf16_to_f32(uint16_t h) {
    uint32_t u = (uint32_t)h << 16;
    float f;
    memcpy(&f, &u, 4);
    return f;
}

static uint16_t mock_pr_f32_to_bf16(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    if ((u & 0x7fffffffu) > 0x7f800000u) return (uint16_t)((u >> 16) | 0x40u);
    uint32_t r = u + 0x7fffu + ((u >> 16) & 1u);
    return (uint16_t)(r >> 16);
}

static float mock_pr_f16_to_f32(uint16_t h) {
    uint32_t s = (uint32_t)(h & 0x8000u) << 16, e = (h >> 10) & 0x1fu, m = h & 0x3ffu, u;
    if (e == 0) {
        if (m == 0) { u = s; }
        else {
            int sh = 0;
            while (!(m & 0x400u)) { m <<= 1; sh++; }
            m &= 0x3ffu;
            u = s | ((uint32_t)(113 - sh) << 23) | (m << 13);
        }
    } else if (e == 31) {
        u = s | 0x7f800000u | (m << 13);
    } else {
        u = s | ((e + 112u) << 23) | (m << 13);
    }
    float f;
    memcpy(&f, &u, 4);
    return f;
}

static uint16_t mock_pr_f32_to_f16(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    uint32_t s = (u >> 16) & 0x8000u, a = u & 0x7fffffffu;
    if (a > 0x7f800000u) return (uint16_t)(s | 0x7e00u);
    if (a >= 0x477ff000u) return (uint16_t)(s | 0x7c00u);
    if (a < 0x33000001u) return (uint16_t)s;
    int e = (int)(a >> 23) - 127;
    uint32_t m = (a & 0x7fffffu) | 0x800000u;
    if (e < -14) {
        int sh = -14 - e + 13;
        uint32_t q = m >> sh, rem = m & ((1u << sh) - 1u), half = 1u << (sh - 1);
        if (rem > half || (rem == half && (q & 1u))) q++;
        return (uint16_t)(s | q);
    }
    uint32_t q = m >> 13, rem = m & 0x1fffu;
    if (rem > 0x1000u || (rem == 0x1000u && (q & 1u))) q++;
    uint32_t hv = ((uint32_t)(e + 15) << 10) + (q - 0x400u);
    return (uint16_t)(s | hv);
}

static float mock_pr_load_w(const void *w, int wdt, int64_t i) {
    if (wdt == 0) return ((const float *)w)[i];
    uint16_t h = ((const uint16_t *)w)[i];
    return wdt == 1 ? mock_pr_bf16_to_f32(h) : mock_pr_f16_to_f32(h);
}

static uint64_t mock_pr_hash(int64_t row) {
    uint64_t x = (uint64_t)row;
    x ^= x >> 33; x *= UINT64_C(0xff51afd7ed558ccd);
    x ^= x >> 33; x *= UINT64_C(0xc4ceb9fe1a85ec53);
    x ^= x >> 33;
    return x;
}

/* Bag geometry shared by the TBE kernels; returns 0 for a malformed bag or table segment. */
static int mock_pr_bag(const void *ro, int ro64, const void *bo, int bo64, int64_t B, int64_t t, int64_t b,
                       int64_t L, int64_t R, int64_t *s0, int64_t *s1, int64_t *rb, int64_t *lv) {
    int64_t tb = t * B + b;
    *s0 = mock_read_idx(bo, bo64, tb);
    *s1 = mock_read_idx(bo, bo64, tb + 1);
    *rb = mock_read_idx(ro, ro64, t);
    int64_t re = mock_read_idx(ro, ro64, t + 1);
    if (*s0 < 0 || *s1 > L || *s1 < *s0 || *rb < 0 || re > R || re < *rb) return 0;
    *lv = re - *rb;
    return 1;
}

static void mock_exec_pr_tbe_fwd(const MockGraphNode *n, int quant) {
    int k0 = quant ? 1 : 0;
    const void *w = (const void *)(uintptr_t)n->params[0];
    const float *qp = quant ? (const float *)(uintptr_t)n->params[1] : NULL;
    const void *ro = (const void *)(uintptr_t)n->params[1 + k0];
    const void *idx = (const void *)(uintptr_t)n->params[2 + k0];
    const void *bo = (const void *)(uintptr_t)n->params[3 + k0];
    const float *psw = (const float *)(uintptr_t)n->params[4 + k0];
    float *out = (float *)(uintptr_t)n->params[5 + k0];
    int64_t B = mock_read_s64(n->params[6 + k0]), T = mock_read_s64(n->params[7 + k0]);
    int64_t D = mock_read_s64(n->params[8 + k0]), L = mock_read_s64(n->params[9 + k0]);
    int64_t R = mock_read_s64(n->params[10 + k0]);
    int64_t qstride = quant ? mock_read_s64(n->params[12]) : 0;
    int base = quant ? 14 : 11;
    int32_t bits = quant ? mock_read_s32(n->params[13]) : 0;
    int32_t mode = mock_read_s32(n->params[base]);
    int32_t wdt = quant ? 0 : mock_read_s32(n->params[base + 1]);
    int off = quant ? 1 : 2;
    int32_t i64 = mock_read_s32(n->params[base + off]);
    int32_t ro64 = mock_read_s32(n->params[base + off + 1]);
    int32_t bo64 = mock_read_s32(n->params[base + off + 2]);
    if (!w || !ro || !idx || !bo || !out || D <= 0) return;
    for (int64_t o = 0; o < B * T; ++o) {
        int64_t b = o / T, t = o - b * T, s0, s1, rb, lv;
        float *dst = out + o * D;
        for (int64_t d = 0; d < D; ++d) dst[d] = 0.0f;
        if (!mock_pr_bag(ro, ro64, bo, bo64, B, t, b, L, R, &s0, &s1, &rb, &lv)) continue;
        for (int64_t k = s0; k < s1; ++k) {
            int64_t ix = mock_read_idx(idx, i64, k);
            if (ix < 0 || ix >= lv) continue;
            int64_t row = rb + ix;
            for (int64_t d = 0; d < D; ++d) {
                float v;
                if (bits == RT_TBE_FP8) {
                    v = rt_fp8_decode(((const uint8_t *)w)[row * qstride + d]) * qp[row];
                } else if (quant) {
                    const uint8_t *qr = (const uint8_t *)w + row * qstride;
                    uint32_t q = bits == 8 ? qr[d] : (uint32_t)((qr[d >> 1] >> ((d & 1) * 4)) & 15u);
                    float sc = qp[2 * row], bi = qp[2 * row + 1];
                    float mp = (bits == 8 ? 255.0f : 15.0f) * sc;
                    v = isfinite(mp) ? (float)q * sc + bi : (float)((double)q * (double)sc + (double)bi);
                } else {
                    v = mock_pr_load_w(w, wdt, row * D + d);
                }
                if (psw) v = v * psw[k];
                dst[d] = dst[d] + v;
            }
        }
        if (mode == 1 && s1 - s0 > 1) {
            float inv = 1.0f / (float)(s1 - s0);
            for (int64_t d = 0; d < D; ++d) dst[d] = dst[d] * inv;
        }
    }
}

static void mock_exec_pr_tbe_insert(const MockGraphNode *n) {
    const void *ro = (const void *)(uintptr_t)n->params[0];
    const void *idx = (const void *)(uintptr_t)n->params[1];
    const void *bo = (const void *)(uintptr_t)n->params[2];
    int64_t *keys = (int64_t *)(uintptr_t)n->params[3];
    int64_t B = mock_read_s64(n->params[4]), T = mock_read_s64(n->params[5]);
    int64_t L = mock_read_s64(n->params[6]), R = mock_read_s64(n->params[7]), mask = mock_read_s64(n->params[8]);
    int32_t i64 = mock_read_s32(n->params[9]), ro64 = mock_read_s32(n->params[10]), bo64 = mock_read_s32(n->params[11]);
    if (!ro || !idx || !bo || !keys) return;
    for (int64_t tb = 0; tb < T * B; ++tb) {
        int64_t t = tb / B, b = tb - t * B, s0, s1, rb, lv;
        if (!mock_pr_bag(ro, ro64, bo, bo64, B, t, b, L, R, &s0, &s1, &rb, &lv)) continue;
        for (int64_t k = s0; k < s1; ++k) {
            int64_t ix = mock_read_idx(idx, i64, k);
            if (ix < 0 || ix >= lv) continue;
            int64_t g = rb + ix;
            uint64_t h = mock_pr_hash(g) & (uint64_t)mask;
            for (int64_t p = 0; p <= mask; ++p) {
                if (keys[h] == -1) { keys[h] = g; break; }
                if (keys[h] == g) break;
                h = (h + 1) & (uint64_t)mask;
            }
        }
    }
}

static void mock_exec_pr_tbe_assign(const MockGraphNode *n) {
    const int64_t *keys = (const int64_t *)(uintptr_t)n->params[0];
    int64_t *vals = (int64_t *)(uintptr_t)n->params[1];
    int64_t *rows = (int64_t *)(uintptr_t)n->params[2];
    int64_t *cnt = (int64_t *)(uintptr_t)n->params[3];
    int64_t cap = mock_read_s64(n->params[4]), rows_cap = mock_read_s64(n->params[5]);
    int64_t *claim = (int64_t *)(uintptr_t)n->params[6];
    if (!keys || !vals || !rows || !cnt) return;
    for (int64_t h = 0; h < cap; ++h) {
        if (keys[h] == -1) continue;
        if (claim) ++*claim;
        /* Bounded claim: cnt[0] never exceeds rows_cap (the device publishes min(claims, rows_cap)). */
        int64_t slot = -1, old = __atomic_load_n(cnt, __ATOMIC_RELAXED);
        while (old < rows_cap) {
            if (__atomic_compare_exchange_n(cnt, &old, old + 1, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
                slot = old;
                break;
            }
        }
        vals[h] = slot;
        if (slot >= 0) rows[slot] = keys[h];
    }
}

static void mock_exec_pr_tbe_accum(const MockGraphNode *n) {
    const void *ro = (const void *)(uintptr_t)n->params[0];
    const void *idx = (const void *)(uintptr_t)n->params[1];
    const void *bo = (const void *)(uintptr_t)n->params[2];
    const float *psw = (const float *)(uintptr_t)n->params[3];
    const float *dout = (const float *)(uintptr_t)n->params[4];
    const int64_t *keys = (const int64_t *)(uintptr_t)n->params[5];
    const int64_t *vals = (const int64_t *)(uintptr_t)n->params[6];
    float *grads = (float *)(uintptr_t)n->params[7];
    int64_t B = mock_read_s64(n->params[8]), T = mock_read_s64(n->params[9]), D = mock_read_s64(n->params[10]);
    int64_t L = mock_read_s64(n->params[11]), R = mock_read_s64(n->params[12]), mask = mock_read_s64(n->params[13]);
    int32_t mode = mock_read_s32(n->params[14]), i64 = mock_read_s32(n->params[15]);
    int32_t ro64 = mock_read_s32(n->params[16]), bo64 = mock_read_s32(n->params[17]);
    if (!ro || !idx || !bo || !dout || !keys || !vals || !grads || D <= 0) return;
    for (int64_t o = 0; o < B * T; ++o) {
        int64_t b = o / T, t = o - b * T, s0, s1, rb, lv;
        if (!mock_pr_bag(ro, ro64, bo, bo64, B, t, b, L, R, &s0, &s1, &rb, &lv)) continue;
        float inv = mode == 1 ? 1.0f / (float)(s1 - s0) : 1.0f;
        for (int64_t k = s0; k < s1; ++k) {
            int64_t ix = mock_read_idx(idx, i64, k);
            if (ix < 0 || ix >= lv) continue;
            int64_t g = rb + ix, slot = -1;
            uint64_t h = mock_pr_hash(g) & (uint64_t)mask;
            for (int64_t p = 0; p <= mask; ++p) {
                if (keys[h] == g) { slot = vals[h]; break; }
                if (keys[h] == -1) break;
                h = (h + 1) & (uint64_t)mask;
            }
            if (slot < 0) continue;
            float sc = psw ? psw[k] * inv : inv;
            for (int64_t d = 0; d < D; ++d) grads[slot * D + d] += dout[o * D + d] * sc;
        }
    }
}

static void mock_exec_pr_tbe_adagrad(const MockGraphNode *n) {
    void *w = (void *)(uintptr_t)n->params[0];
    float *acc = (float *)(uintptr_t)n->params[1];
    const int64_t *rows = (const int64_t *)(uintptr_t)n->params[2];
    float *grads = (float *)(uintptr_t)n->params[3];
    const int64_t *cnt = (const int64_t *)(uintptr_t)n->params[4];
    int64_t D = mock_read_s64(n->params[5]);
    int64_t rows_cap = mock_read_s64(n->params[6]), R = mock_read_s64(n->params[7]);
    float lr = mock_read_f32(n->params[8]), eps = mock_read_f32(n->params[9]);
    float wd = mock_read_f32(n->params[10]), inv_d = mock_read_f32(n->params[11]);
    int32_t wdt = mock_read_s32(n->params[12]);
    if (!w || !acc || !rows || !grads || !cnt || D <= 0) return;
    int64_t active = *cnt < rows_cap ? *cnt : rows_cap;
    for (int64_t s = 0; s < active; ++s) {
        int64_t row = rows[s];
        float *g = grads + s * D;
        if (row < 0 || row >= R) {
            for (int64_t j = 0; j < D; ++j) g[j] = 0.0f;
            continue;
        }
        float lanes[16] = {0}, sum = 0.0f;
        int64_t d = 0;
        if (D >= 16) {
            for (; d + 16 <= D; d += 16) {
                for (int k = 0; k < 16; ++k) {
                    float ge = g[d + k];
                    if (wd != 0.0f) ge = ge + wd * mock_pr_load_w(w, wdt, row * D + d + k);
                    lanes[k] = lanes[k] + ge * ge;
                }
            }
            for (int k = 0; k < 16; ++k) sum = sum + lanes[k];
        }
        for (; d < D; ++d) {
            float ge = g[d];
            if (wd != 0.0f) ge = ge + wd * mock_pr_load_w(w, wdt, row * D + d);
            sum = sum + ge * ge;
        }
        float na = sum == 0.0f ? acc[row] : acc[row] + sum * inv_d;
        acc[row] = na;
        int upd = sum != 0.0f || wd != 0.0f;
        for (int64_t j = 0; !upd && j < D; ++j) upd = g[j] != 0.0f;
        if (upd) {
            float denom = sqrtf(na) + eps, step = lr / denom;
            int slow = !isfinite(step) || (step == 0.0f && lr != 0.0f);
            for (int64_t j = 0; j < D; ++j) {
                float wv = mock_pr_load_w(w, wdt, row * D + j);
                float ge = wd == 0.0f ? g[j] : g[j] + wd * wv;
                wv = slow ? wv - lr * (ge / denom) : wv - ge * step;
                if (wdt == 0) ((float *)w)[row * D + j] = wv;
                else if (wdt == 1) ((uint16_t *)w)[row * D + j] = mock_pr_f32_to_bf16(wv);
                else ((uint16_t *)w)[row * D + j] = mock_pr_f32_to_f16(wv);
            }
        }
        for (int64_t j = 0; j < D; ++j) g[j] = 0.0f;
    }
}

/* Pointer to vector r of batch b in the interaction's [dense[b], sparse[b, 0..T-1]] list. */
static const float *mock_pr_ivec(const float *dense, const float *sparse, int64_t b, int64_t r, int64_t T, int64_t D) {
    return r == 0 ? dense + b * D : sparse + (b * T + r - 1) * D;
}

static void mock_exec_pr_interact_fwd(const MockGraphNode *n) {
    const float *dense = (const float *)(uintptr_t)n->params[0];
    const float *sparse = (const float *)(uintptr_t)n->params[1];
    float *out = (float *)(uintptr_t)n->params[2];
    int64_t B = mock_read_s64(n->params[3]), T = mock_read_s64(n->params[4]), D = mock_read_s64(n->params[5]);
    if (!dense || !sparse || !out) return;
    int64_t M = T + 1, P = T * M / 2, OD = D + P;
    for (int64_t b = 0; b < B; ++b) {
        float *ob = out + b * OD;
        for (int64_t d = 0; d < D; ++d) ob[d] = dense[b * D + d];
        int64_t p = 0;
        for (int64_t r = 0; r < T; ++r) {
            for (int64_t c = r + 1; c < M; ++c) {
                const float *vr = mock_pr_ivec(dense, sparse, b, r, T, D), *vc = mock_pr_ivec(dense, sparse, b, c, T, D);
                float acc = 0.0f;
                for (int64_t k = 0; k < D; ++k) acc = acc + vr[k] * vc[k];
                ob[D + p++] = acc;
            }
        }
    }
}

static void mock_exec_pr_interact_bwd(const MockGraphNode *n) {
    const float *dout = (const float *)(uintptr_t)n->params[0];
    const float *dense = (const float *)(uintptr_t)n->params[1];
    const float *sparse = (const float *)(uintptr_t)n->params[2];
    float *out = (float *)(uintptr_t)n->params[3];
    int64_t B = mock_read_s64(n->params[4]), T = mock_read_s64(n->params[5]), D = mock_read_s64(n->params[6]);
    if (!dout || !dense || !sparse || !out) return;
    int64_t M = T + 1, OD = D + T * M / 2;
    for (int64_t b = 0; b < B; ++b) {
        const float *gp = dout + b * OD + D;
        for (int64_t i = 0; i < M; ++i) {
            float *dst = i == 0 ? out + b * D : out + B * D + (b * T + i - 1) * D;
            for (int64_t d = 0; d < D; ++d) {
                float acc = i == 0 ? dout[b * OD + d] : 0.0f;
                for (int64_t j = 0; j < M; ++j) {
                    if (j == i) continue;
                    int64_t r = j < i ? j : i, c = j < i ? i : j;
                    int64_t p = r * M - r * (r + 1) / 2 + (c - r - 1);
                    acc = acc + gp[p] * mock_pr_ivec(dense, sparse, b, j, T, D)[d];
                }
                dst[d] = acc;
            }
        }
    }
}

static float mock_pr_act(int act, float x) {
    switch (act) {
        case 1: return (isnan(x) || x > 0.0f) ? x : 0.0f;
        case 2: return x / (1.0f + expf(-x));
        case 3: return 0.5f * x * (1.0f + erff(x * 0.70710678118654752f));
        case 4: {
            if (fabsf(x) > 10.0f) return x > 0.0f ? x : -0.0f;
            float in = 0.7978845608028654f * (x + 0.044715f * x * x * x);
            return 0.5f * x * (1.0f + tanhf(in));
        }
        case 5: return 1.0f / (1.0f + expf(-x));
        default: return x;
    }
}

static void mock_exec_pr_gemm_epi(const MockGraphNode *n) {
    float *c = (float *)(uintptr_t)n->params[0];
    const float *bias = (const float *)(uintptr_t)n->params[1];
    const float *res = (const float *)(uintptr_t)n->params[2];
    int64_t M = mock_read_s64(n->params[3]), N = mock_read_s64(n->params[4]);
    int32_t act = mock_read_s32(n->params[5]);
    const float *a = (const float *)(uintptr_t)n->params[6];
    const float *b = (const float *)(uintptr_t)n->params[7];
    if (!c || N <= 0) return;
    for (int64_t i = 0; i < M * N; ++i) {
        float v = a ? a[i / N] * b[i % N] : c[i];
        if (act == 6) {
            if (res && res[i] <= 0.0f) v = 0.0f;
        } else {
            if (bias) v = v + bias[i % N];
            if (res) v = v + res[i];
            v = mock_pr_act(act, v);
        }
        c[i] = v;
    }
}

static void mock_exec_pr_p2j(const MockGraphNode *n) {
    const uint8_t *pad = (const uint8_t *)(uintptr_t)n->params[0];
    const void *offs = (const void *)(uintptr_t)n->params[1];
    uint8_t *out = (uint8_t *)(uintptr_t)n->params[2];
    int64_t D = mock_read_s64(n->params[3]), L = mock_read_s64(n->params[4]);
    int64_t B = mock_read_s64(n->params[5]), ml = mock_read_s64(n->params[6]);
    int32_t o64 = mock_read_s32(n->params[7]), e8 = mock_read_s32(n->params[8]);
    size_t es = e8 ? 8u : 4u;
    if (!pad || !offs || !out || D <= 0) return;
    for (int64_t l = 0; l < L; ++l) {
        int64_t lo = 0, hi = B + 1;
        while (lo < hi) {
            int64_t mid = (lo + hi) >> 1;
            if (mock_read_idx(offs, o64, mid) > l) hi = mid; else lo = mid + 1;
        }
        int64_t b = lo - 1, j = -1;
        if (b >= 0 && b < B) {
            int64_t s0 = mock_read_idx(offs, o64, b), s1 = mock_read_idx(offs, o64, b + 1);
            if (l >= s0 && l < s1 && l - s0 < ml) j = l - s0;
        }
        for (int64_t d = 0; d < D; ++d) {
            uint8_t *dst = out + (size_t)(l * D + d) * es;
            if (j < 0) memset(dst, 0, es);
            else memcpy(dst, pad + (size_t)((b * ml + j) * D + d) * es, es);
        }
    }
}

/* HSTU kernels: kind 0 = forward (O), 1 = dQ + d_bias pass, 2 = dK / dV pass. */
static float mock_pr_silu(float s, float *dsilu) {
    float sig, oms;
    if (isnan(s)) { *dsilu = s; return s; }
    if (s > 87.0f) { *dsilu = 1.0f; return s; }
    if (s < -87.0f) { *dsilu = 0.0f; return 0.0f; }
    float e = expf(-fabsf(s)), inv = 1.0f / (1.0f + e);
    if (s >= 0.0f) { sig = inv; oms = e * inv; } else { sig = e * inv; oms = inv; }
    *dsilu = sig * (1.0f + s * oms);
    return s * sig;
}

static float mock_pr_rb(float x, int bf) { return bf ? mock_pr_bf16_to_f32(mock_pr_f32_to_bf16(x)) : x; }

static void mock_exec_pr_hstu(const MockGraphNode *n, int kind) {
    const void *Q = (const void *)(uintptr_t)n->params[0], *K = (const void *)(uintptr_t)n->params[1];
    const void *V = (const void *)(uintptr_t)n->params[2], *offs = (const void *)(uintptr_t)n->params[3];
    const float *bias = (const float *)(uintptr_t)n->params[4];
    void *out = (void *)(uintptr_t)n->params[5];
    const void *dO = (const void *)(uintptr_t)n->params[6];
    float *dbias = (float *)(uintptr_t)n->params[7];
    int64_t totL = mock_read_s64(n->params[8]);
    int32_t H = mock_read_s32(n->params[9]), D = mock_read_s32(n->params[10]), maxS = mock_read_s32(n->params[11]);
    int32_t bmode = mock_read_s32(n->params[12]), biasH = mock_read_s32(n->params[13]);
    int32_t dBb = mock_read_s32(n->params[14]), dHb = mock_read_s32(n->params[15]);
    int32_t norm = mock_read_s32(n->params[16]), causal = mock_read_s32(n->params[17]);
    int32_t bf = mock_read_s32(n->params[18]), o64 = mock_read_s32(n->params[19]);
    float scale = mock_read_f32(n->params[22]);
    int64_t B = (int64_t)n->gz, HD = (int64_t)H * D, nqkv = totL * HD;
    if (!Q || !K || !V || !offs || !out || D <= 0) return;
#define MOCK_HLD(P, i) (bf ? mock_pr_bf16_to_f32(((const uint16_t *)(P))[i]) : ((const float *)(P))[i])
    for (int64_t b = 0; b < B; ++b) {
        int64_t s0 = mock_read_idx(offs, o64, b), s1 = mock_read_idx(offs, o64, b + 1), Lb = s1 - s0;
        if (s0 < 0 || Lb < 0 || s1 > totL || (bmode != 0 && Lb > maxS)) continue;
        float nsc = norm == 0 ? (maxS > 0 ? 1.0f / (float)maxS : 0.0f)
                              : (norm == 1 ? (Lb > 0 ? 1.0f / (float)Lb : 0.0f) : 1.0f);
        for (int64_t h = 0; h < H; ++h) {
            const float *brow = NULL;
            float *dbrow = NULL;
            if (bmode == 1) {
                int64_t off = (biasH == 1 ? 0 : h) * (2 * (int64_t)maxS - 1);
                brow = bias + off; dbrow = dbias ? dbias + off : NULL;
            } else if (bmode == 2) {
                int64_t Hb = dHb ? H : 1, slice = (dBb ? b : 0) * Hb + (dHb ? h : 0);
                brow = bias + slice * (int64_t)maxS * maxS; dbrow = dbias ? dbias + slice * (int64_t)maxS * maxS : NULL;
            }
            for (int64_t i = 0; kind != 0 && i < Lb; ++i) {
                int64_t qi = (s0 + i) * HD + h * D;
                for (int64_t j = 0; j < Lb; ++j) {
                    if (causal && j > i) continue;
                    int64_t kj = (s0 + j) * HD + h * D;
                    float s = 0.0f, dw = 0.0f, dsil = 0.0f;
                    for (int64_t d = 0; d < D; ++d) s += MOCK_HLD(Q, qi + d) * MOCK_HLD(K, kj + d);
                    s = s * scale;
                    if (bmode == 1) s = s + brow[i - j + maxS - 1];
                    else if (bmode == 2) s = s + brow[i * maxS + j];
                    float w = mock_pr_silu(s, &dsil) * nsc;
                    for (int64_t d = 0; d < D; ++d) dw += MOCK_HLD(dO, qi + d) * MOCK_HLD(V, kj + d);
                    float dsr = dw * nsc * dsil, ds = mock_pr_rb(dsr * scale, bf);
                    float *fo = (float *)out;
                    if (kind == 1) {
                        for (int64_t d = 0; d < D; ++d) fo[qi + d] += ds * MOCK_HLD(K, kj + d);
                        if (dbrow) {
                            if (bmode == 1) dbrow[i - j + maxS - 1] += dsr;
                            else dbrow[i * maxS + j] += dsr;
                        }
                    } else {
                        float wr = mock_pr_rb(w, bf);
                        for (int64_t d = 0; d < D; ++d) {
                            fo[nqkv + kj + d] += ds * MOCK_HLD(Q, qi + d);
                            fo[2 * nqkv + kj + d] += wr * MOCK_HLD(dO, qi + d);
                        }
                    }
                }
            }
            if (kind == 0) {
                /* Forward: recompute per row with an f32 accumulator, then store in O's dtype. */
                float *acc = (float *)calloc((size_t)D, sizeof(float));
                if (!acc) return;
                for (int64_t i = 0; i < Lb; ++i) {
                    int64_t qi = (s0 + i) * HD + h * D;
                    memset(acc, 0, (size_t)D * sizeof(float));
                    for (int64_t j = 0; j < Lb; ++j) {
                        if (causal && j > i) continue;
                        int64_t kj = (s0 + j) * HD + h * D;
                        float s = 0.0f, dsil = 0.0f;
                        for (int64_t d = 0; d < D; ++d) s += MOCK_HLD(Q, qi + d) * MOCK_HLD(K, kj + d);
                        s = s * scale;
                        if (bmode == 1) s = s + brow[i - j + maxS - 1];
                        else if (bmode == 2) s = s + brow[i * maxS + j];
                        float w = mock_pr_rb(mock_pr_silu(s, &dsil) * nsc, bf);
                        for (int64_t d = 0; d < D; ++d) acc[d] += w * MOCK_HLD(V, kj + d);
                    }
                    for (int64_t d = 0; d < D; ++d) {
                        if (bf) ((uint16_t *)out)[qi + d] = mock_pr_f32_to_bf16(acc[d]);
                        else ((float *)out)[qi + d] = acc[d];
                    }
                }
                free(acc);
            }
        }
    }
#undef MOCK_HLD
}

static void mock_exec_vec_bin_f32(const MockGraphNode *n, int op) {
    const float *a = (const float *)(uintptr_t)n->params[0], *b = (const float *)(uintptr_t)n->params[1];
    float *o = (float *)(uintptr_t)n->params[2];
    uint64_t cnt = n->params[3];
    if (!a || !b || !o) return;
    for (uint64_t i = 0; i < cnt; ++i) {
        float x = a[i], y = b[i];
        if (op == 4) { o[i] = (isnan(x) || isnan(y)) ? NAN : (x > y ? x : (y > x ? y : (signbit(x) ? y : x))); continue; }
        o[i] = op == 0 ? x + y : (op == 1 ? x - y : (op == 2 ? x * y : x / y));
    }
}
/* CR2-W3 end */

/* CR3-W1 begin */
/* Descending order of unique (key << 32 | ~index) composites. */
static int mock_topk_cmp(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return x < y ? 1 : (x > y ? -1 : 0);
}

/* alien_topk_f32_radix(x, vals, idx, N, K, sortn), one row per grid x block: the reference
 * order (NaN first, -0 == +0, lowest index among ties, original value bits) by a full sort. */
static void mock_exec_topk_f32(const MockGraphNode *n) {
    const uint32_t *x = (const uint32_t *)(uintptr_t)n->params[0];
    uint32_t *vals = (uint32_t *)(uintptr_t)n->params[1];
    int64_t *idx = (int64_t *)(uintptr_t)n->params[2];
    uint32_t N = (uint32_t)n->params[3], K = (uint32_t)n->params[4];
    if (!x || !vals || !idx || K > N || N == 0) return;
    uint64_t *c = (uint64_t *)malloc((size_t)N * sizeof(uint64_t));
    if (!c) return;
    for (uint32_t r = 0; r < n->gx; ++r) {
        const uint32_t *row = x + (size_t)r * N;
        for (uint32_t i = 0; i < N; ++i) {
            uint32_t u = row[i], a = u & 0x7FFFFFFFu, k;
            if (a > 0x7F800000u) k = 0xFFFFFFFFu;
            else { if (a == 0) u = 0; k = (u & 0x80000000u) ? ~u : (u | 0x80000000u); }
            c[i] = ((uint64_t)k << 32) | (uint32_t)~i;
        }
        qsort(c, N, sizeof(uint64_t), mock_topk_cmp);
        for (uint32_t j = 0; j < K; ++j) {
            uint32_t i = ~(uint32_t)c[j];
            vals[(size_t)r * K + j] = row[i];
            idx[(size_t)r * K + j] = (int64_t)i;
        }
    }
    free(c);
}
/* CR3-W1 end */

/* Runs the FP8 QGEMM launch against host buffers owned by the mock driver. */
static void mock_exec_fp8_qgemm(const MockGraphNode *n) {
    const void *a = (const void *)(uintptr_t)n->params[0];
    const uint8_t *w = (const uint8_t *)(uintptr_t)n->params[1];
    const float *sc = (const float *)(uintptr_t)n->params[2];
    float *c = (float *)(uintptr_t)n->params[3];
    int64_t M = mock_read_s64(n->params[4]), N = mock_read_s64(n->params[5]), K = mock_read_s64(n->params[6]);
    int wdt = mock_read_s32(n->params[8]);
    for (int64_t m = 0; m < M; ++m) {
        for (int64_t col = 0; col < N; ++col) {
            float d = 0.0f;
            for (int64_t k = 0; k < K; ++k)
                d = fmaf(mock_pr_load_w(a, wdt, m * K + k), rt_fp8_decode(w[col * K + k]) * sc[col], d);
            c[m * N + col] = d;
        }
    }
}

static void mock_exec_cr9_cast(const MockGraphNode *n, int kind) {
    const void *in = (const void *)(uintptr_t)n->params[0];
    void *out = (void *)(uintptr_t)n->params[1];
    uint64_t cnt = n->params[3];
    if (!in || !out || cnt == 0) return;
    for (uint64_t i = 0; i < cnt; ++i) {
        if (kind == 0) {
            ((uint16_t *)out)[i] = mock_pr_f32_to_bf16(((const float *)in)[i]);
        } else if (kind == 1) {
            ((uint16_t *)out)[i] = mock_pr_f32_to_f16(((const float *)in)[i]);
        } else if (kind == 2) {
            ((float *)out)[i] = mock_pr_bf16_to_f32(((const uint16_t *)in)[i]);
        } else if (kind == 3) {
            ((float *)out)[i] = mock_pr_f16_to_f32(((const uint16_t *)in)[i]);
        } else if (kind == 4) {
            ((uint16_t *)out)[i] = mock_pr_f32_to_f16(mock_pr_bf16_to_f32(((const uint16_t *)in)[i]));
        } else {
            ((uint16_t *)out)[i] = mock_pr_f32_to_bf16(mock_pr_f16_to_f32(((const uint16_t *)in)[i]));
        }
    }
}

static void mock_dispatch_kernel(struct CUfunc_st *func, const MockGraphNode *n) {
    if (!func) return;
    const char *name = func->name;
    if (strcmp(name, "alien_plan_embedding_bag_f32") == 0) mock_exec_embedding_bag_f32(n);
    else if (strcmp(name, "alien_plan_embedding_bag_bwd_f32") == 0) mock_exec_embedding_bag_bwd_f32(n);
    else if (strcmp(name, "alien_plan_rowwise_adagrad_state_f32") == 0) mock_exec_rwad_state_f32(n);
    else if (strcmp(name, "alien_plan_rowwise_adagrad_param_f32") == 0) mock_exec_rwad_param_f32(n);
    else if (strcmp(name, "alien_plan_jagged_to_padded_f32") == 0) mock_exec_j2p_f32(n);
    else if (strcmp(name, "alien_plan_padded_to_jagged_f32") == 0) mock_exec_p2j_f32(n);
    else if (strcmp(name, "alien_plan_bucketize_f32_i64") == 0) mock_exec_bucketize_f32_i64(n);
    else if (strcmp(name, "alien_plan_argsort_i64_rank") == 0) mock_exec_argsort_i64(n);
    else if (strcmp(name, "alien_plan_unique_consecutive_i64") == 0) mock_exec_unique_consecutive_i64(n);
    /* CR2-W3 begin */
    else if (strcmp(name, "alien_pr_tbe_fwd") == 0) mock_exec_pr_tbe_fwd(n, 0);
    else if (strcmp(name, "alien_pr_tbe_quant_fwd") == 0) mock_exec_pr_tbe_fwd(n, 1);
    else if (strcmp(name, "alien_fp8_qgemm") == 0) mock_exec_fp8_qgemm(n);
    else if (strcmp(name, "alien_pr_tbe_insert") == 0) mock_exec_pr_tbe_insert(n);
    else if (strcmp(name, "alien_pr_tbe_assign") == 0) mock_exec_pr_tbe_assign(n);
    else if (strcmp(name, "alien_pr_tbe_accum") == 0) mock_exec_pr_tbe_accum(n);
    else if (strcmp(name, "alien_pr_tbe_adagrad") == 0) mock_exec_pr_tbe_adagrad(n);
    else if (strncmp(name, "alien_pr_interact_fwd", 21) == 0) mock_exec_pr_interact_fwd(n);
    else if (strncmp(name, "alien_pr_interact_bwd", 21) == 0) mock_exec_pr_interact_bwd(n);
    else if (strcmp(name, "alien_pr_gemm_epi") == 0) mock_exec_pr_gemm_epi(n);
    else if (strcmp(name, "alien_pr_p2j_bsearch") == 0) mock_exec_pr_p2j(n);
    else if (strcmp(name, "alien_pr_hstu_fwd") == 0) mock_exec_pr_hstu(n, 0);
    else if (strcmp(name, "alien_pr_hstu_dq") == 0) mock_exec_pr_hstu(n, 1);
    else if (strcmp(name, "alien_pr_hstu_dkv") == 0) mock_exec_pr_hstu(n, 2);
    else if (strcmp(name, "alien_topk_f32_radix") == 0) mock_exec_topk_f32(n); /* CR3-W1 */
    else if (strcmp(name, "alien_vec_add_f32") == 0) mock_exec_vec_bin_f32(n, 0);
    else if (strcmp(name, "alien_vec_sub_f32") == 0) mock_exec_vec_bin_f32(n, 1);
    else if (strcmp(name, "alien_vec_mul_f32") == 0) mock_exec_vec_bin_f32(n, 2);
    else if (strcmp(name, "alien_vec_div_f32") == 0) mock_exec_vec_bin_f32(n, 3);
    else if (strcmp(name, "alien_vec_max_f32") == 0) mock_exec_vec_bin_f32(n, 4); /* CR3-W2: max.NaN.f32 */
    else if (strcmp(name, "alien_cr9_cast_f32_bf16") == 0) mock_exec_cr9_cast(n, 0);
    else if (strcmp(name, "alien_cr9_cast_f32_f16") == 0) mock_exec_cr9_cast(n, 1);
    else if (strcmp(name, "alien_cr9_cast_bf16_f32") == 0) mock_exec_cr9_cast(n, 2);
    else if (strcmp(name, "alien_cr9_cast_f16_f32") == 0) mock_exec_cr9_cast(n, 3);
    else if (strcmp(name, "alien_cr9_cast_bf16_f16") == 0) mock_exec_cr9_cast(n, 4);
    else if (strcmp(name, "alien_cr9_cast_f16_bf16") == 0) mock_exec_cr9_cast(n, 5);
    /* CR2-W3 end */
    /* Unknown kernels are silently ignored by the mock (other kernels under test
     * use their own mock paths; the plan auto-capture path only launches the 9 above). */
}

/* Per-kernel parameter sizes (4 or 8 bytes) used when recording/replaying launches. */
static int mock_kernel_schema(const char *name, int *out_sizes, int max_sizes) {
    static const int K1[13] = {8,8,8,8,8, 8,8,8, 4,4,4,4,4};
    static const int K3[7]  = {8,8,8, 8,8, 8,4};
    static const int K4[9]  = {8,8,8,8, 8,8, 4,4,4};
    static const int K5[9]  = {8,8,8, 8,8, 4,4,4, 4};
    static const int K6[9]  = {8,8,8,8, 8,8, 4,4,4};
    static const int K7[6]  = {8,8,8, 8,8, 4};
    static const int K8[5]  = {8,8, 8, 4, 8};
    static const int K9[6]  = {8,8,8,8,8, 8};
    /* CR2-W3 begin */
    static const int PR_FWD[16] = {8,8,8,8,8,8, 8,8,8,8,8, 4,4,4,4,4};
    static const int PR_QFWD[18] = {8,8,8,8,8,8,8, 8,8,8,8,8,8, 4,4,4,4,4};
    static const int FP8_GEMM[10] = {8,8,8,8,8,8,8,8,4,8};
    static const int PR_INS[12] = {8,8,8,8, 8,8,8,8,8, 4,4,4};
    static const int PR_ASG[7] = {8,8,8,8, 8,8, 8};
    static const int PR_ACC[18] = {8,8,8,8,8,8,8,8, 8,8,8,8,8,8, 4,4,4,4};
    static const int PR_UPD[13] = {8,8,8,8,8, 8,8,8, 4,4,4,4, 4};
    static const int PR_IF[6] = {8,8,8, 8,8,8};
    static const int PR_IB[7] = {8,8,8,8, 8,8,8};
    static const int PR_GE[8] = {8,8,8, 8,8, 4, 8,8};
    static const int PR_PJ[9] = {8,8,8, 8,8,8,8, 4,4};
    static const int PR_HS[23] = {8,8,8,8,8,8,8,8, 8, 4,4,4,4,4,4,4,4,4,4,4,4,4, 4};
    static const int PR_VB[4] = {8,8,8,8};
    /* CR2-W3 end */
    static const int TOPK[6] = {8,8,8, 4,4,4}; /* CR3-W1 */
    const int *src = NULL; int n = 0;
    if (strcmp(name, "alien_plan_embedding_bag_f32") == 0 ||
        strcmp(name, "alien_plan_embedding_bag_bwd_f32") == 0) { src = K1; n = 13; }
    else if (strcmp(name, "alien_plan_rowwise_adagrad_state_f32") == 0) { src = K3; n = 7; }
    else if (strcmp(name, "alien_plan_rowwise_adagrad_param_f32") == 0) { src = K4; n = 9; }
    else if (strcmp(name, "alien_plan_jagged_to_padded_f32") == 0) { src = K5; n = 9; }
    else if (strcmp(name, "alien_plan_padded_to_jagged_f32") == 0) { src = K6; n = 9; }
    else if (strcmp(name, "alien_plan_bucketize_f32_i64") == 0) { src = K7; n = 6; }
    else if (strcmp(name, "alien_plan_argsort_i64_rank") == 0) { src = K8; n = 5; }
    else if (strcmp(name, "alien_plan_unique_consecutive_i64") == 0) { src = K9; n = 6; }
    /* CR2-W3 begin */
    else if (strcmp(name, "alien_pr_tbe_fwd") == 0) { src = PR_FWD; n = 16; }
    else if (strcmp(name, "alien_pr_tbe_quant_fwd") == 0) { src = PR_QFWD; n = 18; }
    else if (strcmp(name, "alien_fp8_qgemm") == 0) { src = FP8_GEMM; n = 10; }
    else if (strcmp(name, "alien_pr_tbe_insert") == 0) { src = PR_INS; n = 12; }
    else if (strcmp(name, "alien_pr_tbe_assign") == 0) { src = PR_ASG; n = 7; }
    else if (strcmp(name, "alien_pr_tbe_accum") == 0) { src = PR_ACC; n = 18; }
    else if (strcmp(name, "alien_pr_tbe_adagrad") == 0) { src = PR_UPD; n = 13; }
    else if (strncmp(name, "alien_pr_interact_fwd", 21) == 0) { src = PR_IF; n = 6; }
    else if (strncmp(name, "alien_pr_interact_bwd", 21) == 0) { src = PR_IB; n = 7; }
    else if (strcmp(name, "alien_pr_gemm_epi") == 0) { src = PR_GE; n = 8; }
    else if (strcmp(name, "alien_pr_p2j_bsearch") == 0) { src = PR_PJ; n = 9; }
    else if (strncmp(name, "alien_pr_hstu_", 14) == 0) { src = PR_HS; n = 23; }
    else if (strcmp(name, "alien_vec_add_f32") == 0 || strcmp(name, "alien_vec_sub_f32") == 0 ||
             strcmp(name, "alien_vec_mul_f32") == 0 || strcmp(name, "alien_vec_div_f32") == 0 ||
             strcmp(name, "alien_vec_max_f32") == 0) { src = PR_VB; n = 4; }
    else if (strcmp(name, "alien_topk_f32_radix") == 0) { src = TOPK; n = 6; } /* CR3-W1 */
    else if (strcmp(name, "alien_cr9_cast_f32_bf16") == 0 || strcmp(name, "alien_cr9_cast_f32_f16") == 0 ||
             strcmp(name, "alien_cr9_cast_bf16_f32") == 0 || strcmp(name, "alien_cr9_cast_f16_f32") == 0 ||
             strcmp(name, "alien_cr9_cast_bf16_f16") == 0 || strcmp(name, "alien_cr9_cast_f16_bf16") == 0) {
        src = PR_VB; n = 4;
    }
    /* CR2-W3 end */
    else return 0;
    if (n > max_sizes) n = max_sizes;
    for (int i = 0; i < n; ++i) out_sizes[i] = src[i];
    return n;
}

static void mock_snapshot_params(MockGraphNode *node, const char *name,
                                 void **kernelParams) {
    int sizes[MOCK_CAPTURE_MAX_PARAMS];
    int n = mock_kernel_schema(name, sizes, MOCK_CAPTURE_MAX_PARAMS);
    node->nparam = n;
    for (int i = 0; i < n; ++i) {
        node->params[i] = 0;
        if (kernelParams && kernelParams[i]) {
            memcpy(&node->params[i], kernelParams[i], (size_t)sizes[i]);
        }
    }
}

static int mock_stream_valid(CUstream s) {
    return s != NULL && s->magic == MOCK_STREAM_MAGIC;
}

static int mock_capturing(CUstream s) {
    return g_capture != NULL && s != NULL && s == g_capture_stream;
}

/* Fails a call that conflicts with the active capture and invalidates it. */
static CUresult mock_capture_violation(CUresult code) {
    if (g_capture) g_capture_invalid = 1;
    return code;
}

/* Legacy-stream work is invalid while a blocking (non-NON_BLOCKING) stream captures. */
static int mock_legacy_conflict(void) {
    return g_capture != NULL && g_capture_stream != NULL &&
           (g_capture_stream->flags & MOCK_STREAM_NON_BLOCKING) == 0;
}

/* A potentially unsafe call is allowed mid-capture only when the capture or the calling
 * thread's interaction mode is relaxed. */
static int mock_unsafe_call_conflict(void) {
    return g_capture != NULL && g_capture_mode != CU_STREAM_CAPTURE_MODE_RELAXED &&
           g_thread_capture_mode != CU_STREAM_CAPTURE_MODE_RELAXED;
}

static int mock_fault(const char *name);

/* Records n into the active capture. ALIEN_ML_MOCK_CUDA_FAIL_CAPTURE_NODE=1 makes every recording
 * fail and invalidate the capture (a node the driver cannot record), so a captured op fails
 * after it has allocated its output. */
static CUresult mock_record(const MockGraphNode *n) {
    if (g_capture_invalid) return CUDA_ERROR_STREAM_CAPTURE_INVALIDATED;
    if (mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_CAPTURE_NODE")) {
        return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    }
    if (g_capture->len == g_capture->cap) {
        size_t ncap = g_capture->cap ? g_capture->cap * 2 : 16;
        MockGraphNode *nn = (MockGraphNode *)realloc(g_capture->nodes, ncap * sizeof(*nn));
        if (!nn) return mock_capture_violation(CUDA_ERROR_OUT_OF_MEMORY);
        g_capture->nodes = nn;
        g_capture->cap = ncap;
    }
    g_capture->nodes[g_capture->len++] = *n;
    return CUDA_SUCCESS;
}

static void mock_memset_exec(CUdeviceptr dst, unsigned int value, unsigned int elem_size, size_t count) {
    if (count == 0 || dst == 0) return;
    if (elem_size == 1) {
        memset((void *)(uintptr_t)dst, (int)(value & 0xFFu), count);
    } else if (elem_size == 2) {
        uint16_t *p = (uint16_t *)(uintptr_t)dst;
        for (size_t i = 0; i < count; ++i) p[i] = (uint16_t)value;
    } else {
        uint32_t *p = (uint32_t *)(uintptr_t)dst;
        for (size_t i = 0; i < count; ++i) p[i] = (uint32_t)value;
    }
}

static CUresult mock_memset_async(CUdeviceptr dst, unsigned int value, unsigned int elem_size,
                                  size_t count, CUstream stream) {
    if (!mock_stream_valid(stream)) return CUDA_ERROR_INVALID_VALUE;
    if (count == 0) return CUDA_SUCCESS;
    if (dst == 0) return CUDA_ERROR_INVALID_VALUE;
    if (mock_capturing(stream)) {
        MockGraphNode n = {0};
        n.kind = MOCK_NODE_MEMSET;
        n.dst = dst;
        n.memset_val = value;
        n.memset_elem = elem_size;
        n.memset_n = count;
        return mock_record(&n);
    }
    mock_memset_exec(dst, value, elem_size, count);
    return CUDA_SUCCESS;
}

static void mock_replay_node(const MockGraphNode *node) {
    switch (node->kind) {
        case MOCK_NODE_LAUNCH: mock_dispatch_kernel(node->func, node); break;
        case MOCK_NODE_MEMCPY_D2D:
            if (node->dst && node->src && node->nbytes > 0)
                memmove((void *)(uintptr_t)node->dst, (const void *)(uintptr_t)node->src, node->nbytes);
            break;
        case MOCK_NODE_MEMCPY_H2D:
            if (node->dst && node->host_src && node->nbytes > 0)
                memcpy((void *)(uintptr_t)node->dst, node->host_src, node->nbytes);
            break;
        case MOCK_NODE_MEMSET:
            mock_memset_exec(node->dst, node->memset_val, node->memset_elem, node->memset_n);
            break;
        case MOCK_NODE_HOST:
            if (node->host_fn) node->host_fn(node->host_ctx);
            break;
        default: break;
    }
}

static int mock_fault(const char *name) {
    const char *setting = getenv(name);
    return setting && strcmp(setting, "1") == 0;
}

static void mock_log_call(const char *name) {
    const char *log_path = getenv("ALIEN_ML_MOCK_CUDA_LOG");
    if (!log_path || log_path[0] == '\0') {
        return;
    }
    int fd = open(log_path, O_WRONLY | O_CREAT | O_APPEND | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0) {
        return;
    }
    char buf[128];
    size_t len = strlen(name);
    if (len + 1 >= sizeof(buf)) {
        len = sizeof(buf) - 2;
    }
    memcpy(buf, name, len);
    buf[len] = '\n';
    ssize_t wr = write(fd, buf, len + 1);
    (void)wr;
    close(fd);
}

static int mock_num_gpus(void) {
    const char *env = getenv("ALIEN_ML_MOCK_NUM_GPUS");
    if (!env || env[0] == '\0') {
        return 4;
    }
    errno = 0;
    char *end = NULL;
    long v = strtol(env, &end, 10);
    if (errno != 0 || !end || *end != '\0' || v < 0 || v > 256) {
        return 4;
    }
    return (int)v;
}

CUresult cuInit(unsigned int Flags) {
    (void)Flags;
    mock_log_call("cuInit");
    return CUDA_SUCCESS;
}

CUresult cuDeviceGetCount(int *count) {
    mock_log_call("cuDeviceGetCount");
    if (!count) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    *count = mock_num_gpus();
    return CUDA_SUCCESS;
}

CUresult cuDeviceGet(CUdevice *device, int ordinal) {
    mock_log_call("cuDeviceGet");
    if (!device || ordinal < 0 || ordinal >= mock_num_gpus()) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    *device = ordinal;
    return CUDA_SUCCESS;
}

CUresult cuCtxGetDevice(CUdevice *device) {
    mock_log_call("cuCtxGetDevice");
    if (!device) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    *device = g_primary_ctx.dev;
    return CUDA_SUCCESS;
}

CUresult cuDeviceGetName(char *name, int len, CUdevice dev) {
    mock_log_call("cuDeviceGetName");
    if (!name || len <= 0 || dev < 0 || dev >= mock_num_gpus()) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    static const char MOCK_NAME[] = "Mock-A100-SXM4-80GB";
    size_t copy_len = sizeof(MOCK_NAME) - 1;
    if (copy_len >= (size_t)len) {
        copy_len = (size_t)len - 1;
    }
    memcpy(name, MOCK_NAME, copy_len);
    name[copy_len] = '\0';
    return CUDA_SUCCESS;
}

CUresult cuDeviceGetAttribute(int *pi, int attrib, CUdevice dev) {
    mock_log_call("cuDeviceGetAttribute");
    if (!pi || dev < 0 || dev >= mock_num_gpus()) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (attrib == CU_DEVICE_ATTRIBUTE_COMPUTE_CAPABILITY_MAJOR) {
        const char *env_maj = getenv("ALIEN_ML_MOCK_CC_MAJOR");
        *pi = (env_maj && env_maj[0] != '\0') ? (int)strtol(env_maj, NULL, 10) : 8;
    } else if (attrib == CU_DEVICE_ATTRIBUTE_COMPUTE_CAPABILITY_MINOR) {
        const char *env_min = getenv("ALIEN_ML_MOCK_CC_MINOR");
        *pi = (env_min && env_min[0] != '\0') ? (int)strtol(env_min, NULL, 10) : 0;
    } else if (attrib == 16) { /* CU_DEVICE_ATTRIBUTE_MULTIPROCESSOR_COUNT */
        const char *env_sms = getenv("ALIEN_ML_MOCK_SM_COUNT");
        *pi = (env_sms && env_sms[0] != '\0') ? (int)strtol(env_sms, NULL, 10) : 108;
    } else if (attrib == CU_DEVICE_ATTRIBUTE_MAX_SHARED_MEMORY_PER_BLOCK) {
        *pi = MOCK_DEFAULT_MAX_DYNAMIC_SMEM;
    } else if (attrib == CU_DEVICE_ATTRIBUTE_MAX_SHARED_MEMORY_PER_BLOCK_OPTIN) {
        *pi = mock_max_dynamic_smem();
    } else {
        *pi = 0;
    }
    return CUDA_SUCCESS;
}

CUresult cuDevicePrimaryCtxRetain(CUcontext *pctx, CUdevice dev) {
    mock_log_call("cuDevicePrimaryCtxRetain");
    if (!pctx || dev < 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    g_primary_ctx.dev = dev;
    g_primary_ctx.refcount++;
    *pctx = &g_primary_ctx;
    return CUDA_SUCCESS;
}

CUresult cuCtxSetCurrent(CUcontext ctx) {
    (void)ctx;
    mock_log_call("cuCtxSetCurrent");
    return CUDA_SUCCESS;
}

CUresult cuDevicePrimaryCtxRelease(CUdevice dev) {
    (void)dev;
    mock_log_call("cuDevicePrimaryCtxRelease");
    if (g_primary_ctx.refcount > 0) {
        g_primary_ctx.refcount--;
    }
    return CUDA_SUCCESS;
}

CUresult cuDevicePrimaryCtxRelease_v2(CUdevice dev) {
    return cuDevicePrimaryCtxRelease(dev);
}

CUresult cuMemAlloc_v2(CUdeviceptr *dptr, size_t bytesize) {
    mock_log_call("cuMemAlloc_v2");
    if (!dptr) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    /* Outside relaxed mode the driver forbids cuMemAlloc_v2 during stream capture;
     * enforce the same rule so a missed pool pre-warm is caught at test time. */
    if (mock_unsafe_call_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    static long alloc_nth = 0;
    if (mock_fail_nth("ALIEN_ML_MOCK_CUDA_FAIL_ALLOC_NTH", &alloc_nth)) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    size_t sz = bytesize ? bytesize : 1;
    if (mock_fault("ALIEN_ML_MOCK_CUDA_LIMIT_ALLOC") && sz > 256) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    void *p = malloc(sz);
    if (!p) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    *dptr = (CUdeviceptr)(uintptr_t)p;
    return CUDA_SUCCESS;
}

CUresult cuMemFree_v2(CUdeviceptr dptr) {
    mock_log_call("cuMemFree_v2");
    /* cuMemFree_v2 may synchronize, which a capture forbids. */
    if (g_capture) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    if (dptr != 0) {
        free((void *)(uintptr_t)dptr);
    }
    return CUDA_SUCCESS;
}

CUresult cuMemcpyHtoD_v2(CUdeviceptr dstDevice, const void *srcHost, size_t ByteCount) {
    mock_log_call("cuMemcpyHtoD_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (ByteCount == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0 || !srcHost) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    memcpy((void *)(uintptr_t)dstDevice, srcHost, ByteCount);
    return CUDA_SUCCESS;
}

CUresult cuMemcpyDtoH_v2(void *dstHost, CUdeviceptr srcDevice, size_t ByteCount) {
    mock_log_call("cuMemcpyDtoH_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_DTOH")) return CUDA_ERROR_INVALID_VALUE;
    if (ByteCount == 0) {
        return CUDA_SUCCESS;
    }
    if (!dstHost || srcDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    memcpy(dstHost, (const void *)(uintptr_t)srcDevice, ByteCount);
    return CUDA_SUCCESS;
}

CUresult cuMemsetD8_v2(CUdeviceptr dstDevice, unsigned char uc, size_t N) {
    mock_log_call("cuMemsetD8_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (N == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    memset((void *)(uintptr_t)dstDevice, (int)uc, N);
    return CUDA_SUCCESS;
}

CUresult cuMemsetD16_v2(CUdeviceptr dstDevice, unsigned short us, size_t N) {
    mock_log_call("cuMemsetD16_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (N == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    uint16_t *p = (uint16_t *)(uintptr_t)dstDevice;
    for (size_t i = 0; i < N; ++i) {
        p[i] = (uint16_t)us;
    }
    return CUDA_SUCCESS;
}

CUresult cuMemsetD32_v2(CUdeviceptr dstDevice, unsigned int ui, size_t N) {
    mock_log_call("cuMemsetD32_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (N == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    uint32_t *p = (uint32_t *)(uintptr_t)dstDevice;
    for (size_t i = 0; i < N; ++i) {
        p[i] = (uint32_t)ui;
    }
    return CUDA_SUCCESS;
}

CUresult cuMemsetD8Async(CUdeviceptr dstDevice, unsigned char uc, size_t N, CUstream stream) {
    mock_log_call("cuMemsetD8Async");
    return mock_memset_async(dstDevice, uc, 1u, N, stream);
}

CUresult cuMemsetD16Async(CUdeviceptr dstDevice, unsigned short us, size_t N, CUstream stream) {
    mock_log_call("cuMemsetD16Async");
    return mock_memset_async(dstDevice, us, 2u, N, stream);
}

CUresult cuMemsetD32Async(CUdeviceptr dstDevice, unsigned int ui, size_t N, CUstream stream) {
    mock_log_call("cuMemsetD32Async");
    return mock_memset_async(dstDevice, ui, 4u, N, stream);
}

/* Test hooks: -DALIEN_ML_MOCK_OMIT_DTOD / -DALIEN_ML_MOCK_OMIT_DTOD_ASYNC drop these optional
 * driver exports so tests can cover the daemon's fallbacks for drivers that lack them. */
#ifndef ALIEN_ML_MOCK_OMIT_DTOD
CUresult cuMemcpyDtoD_v2(CUdeviceptr dstDevice, CUdeviceptr srcDevice, size_t ByteCount) {
    mock_log_call("cuMemcpyDtoD_v2");
    if (mock_legacy_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT);
    if (ByteCount == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0 || srcDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    memmove((void *)(uintptr_t)dstDevice, (const void *)(uintptr_t)srcDevice, ByteCount);
    return CUDA_SUCCESS;
}
#endif

#ifndef ALIEN_ML_MOCK_OMIT_DTOD_ASYNC
CUresult cuMemcpyDtoDAsync_v2(CUdeviceptr dstDevice, CUdeviceptr srcDevice, size_t ByteCount, CUstream hStream) {
    mock_log_call("cuMemcpyDtoDAsync_v2");
    if (!hStream || hStream->magic != MOCK_STREAM_MAGIC || mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_DTOD_ASYNC")) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (ByteCount == 0) return CUDA_SUCCESS;
    if (dstDevice == 0 || srcDevice == 0) return CUDA_ERROR_INVALID_VALUE;
    if (mock_capturing(hStream)) {
        MockGraphNode n = {0};
        n.kind = MOCK_NODE_MEMCPY_D2D;
        n.dst = dstDevice;
        n.src = srcDevice;
        n.nbytes = ByteCount;
        return mock_record(&n);
    }
    memmove((void *)(uintptr_t)dstDevice, (const void *)(uintptr_t)srcDevice, ByteCount);
    return CUDA_SUCCESS;
}
#endif

CUresult cuMemcpyHtoDAsync_v2(CUdeviceptr dstDevice, const void *srcHost, size_t ByteCount, CUstream hStream) {
    mock_log_call("cuMemcpyHtoDAsync_v2");
    if (ByteCount == 0) {
        return CUDA_SUCCESS;
    }
    if (dstDevice == 0 || !srcHost) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (mock_capturing(hStream)) {
        /* A captured HtoD node re-reads srcHost on every replay. */
        MockGraphNode n = {0};
        n.kind = MOCK_NODE_MEMCPY_H2D;
        n.dst = dstDevice;
        n.host_src = srcHost;
        n.nbytes = ByteCount;
        return mock_record(&n);
    }
    memcpy((void *)(uintptr_t)dstDevice, srcHost, ByteCount);
    return CUDA_SUCCESS;
}

CUresult cuMemcpyDtoHAsync_v2(void *dstHost, CUdeviceptr srcDevice, size_t ByteCount, CUstream hStream) {
    mock_log_call("cuMemcpyDtoHAsync_v2");
    if (mock_capturing(hStream)) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    if (ByteCount == 0) {
        return CUDA_SUCCESS;
    }
    if (!dstHost || srcDevice == 0) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    memcpy(dstHost, (const void *)(uintptr_t)srcDevice, ByteCount);
    return CUDA_SUCCESS;
}

CUresult cuModuleLoadDataEx(CUmodule *module, const void *image, unsigned int numOptions,
                            CUjit_option *options, void **optionValues) {
    (void)numOptions;
    (void)options;
    (void)optionValues;
    mock_log_call("cuModuleLoadDataEx");
    if (!module || !image) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    /* Outside relaxed mode the driver forbids cuModuleLoadDataEx during stream capture;
     * enforce the same rule so a missing pre-capture ensure_mod call is caught at test time. */
    if (mock_unsafe_call_conflict()) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    struct CUmod_st *m = (struct CUmod_st *)calloc(1, sizeof(*m));
    if (!m) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    m->image_len = strlen((const char *)image);
    m->image = (char *)malloc(m->image_len + 1);
    if (!m->image) {
        free(m);
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    memcpy(m->image, image, m->image_len + 1);
    *module = m;
    return CUDA_SUCCESS;
}

CUresult cuModuleGetFunction(CUfunction *hfunc, CUmodule hmod, const char *name) {
    mock_log_call("cuModuleGetFunction");
    if (!hfunc || !hmod || !name) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (!hmod->image || !mock_ptx_has_entry(hmod->image, name)) {
        return CUDA_ERROR_NOT_FOUND;
    }
    for (struct CUfunc_st *it = hmod->funcs; it; it = it->next) {
        if (strcmp(it->name, name) == 0) {
            *hfunc = it;
            return CUDA_SUCCESS;
        }
    }
    struct CUfunc_st *f = (struct CUfunc_st *)calloc(1, sizeof(*f));
    if (!f) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    size_t nlen = strlen(name);
    if (nlen >= sizeof(f->name)) {
        nlen = sizeof(f->name) - 1;
    }
    memcpy(f->name, name, nlen);
    f->name[nlen] = '\0';
    f->max_dynamic_smem = MOCK_DEFAULT_MAX_DYNAMIC_SMEM;
    f->next = hmod->funcs;
    hmod->funcs = f;
    *hfunc = f;
    return CUDA_SUCCESS;
}

CUresult cuFuncGetAttribute(int *pi, int attrib, CUfunction hfunc) {
    mock_log_call("cuFuncGetAttribute");
    if (!pi || !hfunc) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (attrib == CU_FUNC_ATTRIBUTE_SHARED_SIZE_BYTES) {
        const char *env_s = getenv("ALIEN_ML_MOCK_STATIC_SMEM");
        if (env_s && env_s[0] != '\0') {
            long v = strtol(env_s, NULL, 10);
            if (v >= 0 && v <= mock_max_dynamic_smem()) {
                *pi = (int)v;
                return CUDA_SUCCESS;
            }
        }
        *pi = 0;
        return CUDA_SUCCESS;
    }
    if (attrib == MOCK_FUNC_ATTR_MAX_DYNAMIC_SMEM) {
        *pi = hfunc->max_dynamic_smem;
        return CUDA_SUCCESS;
    }
    return CUDA_ERROR_NOT_SUPPORTED;
}

CUresult cuFuncSetAttribute(CUfunction hfunc, int attrib, int value) {
    mock_log_call("cuFuncSetAttribute");
    if (!hfunc) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (attrib == MOCK_FUNC_ATTR_MAX_DYNAMIC_SMEM) {
        if (value < 0 || value > mock_max_dynamic_smem()) {
            return CUDA_ERROR_INVALID_VALUE;
        }
        hfunc->max_dynamic_smem = value;
        return CUDA_SUCCESS;
    }
    if (attrib == CU_FUNC_ATTRIBUTE_PREFERRED_SHARED_MEMORY_CARVEOUT) {
        if (value < 0 || value > 100) {
            return CUDA_ERROR_INVALID_VALUE;
        }
        return CUDA_SUCCESS;
    }
    return CUDA_ERROR_NOT_SUPPORTED;
}

CUresult cuModuleUnload(CUmodule hmod) {
    mock_log_call("cuModuleUnload");
    if (!hmod) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    struct CUfunc_st *cur = hmod->funcs;
    while (cur) {
        struct CUfunc_st *next = cur->next;
        free(cur);
        cur = next;
    }
    free(hmod->image);
    free(hmod);
    return CUDA_SUCCESS;
}

/* CR3-W1: sticky device fault (an illegal address in a kernel): every later synchronization fails,
 * like a real faulted context. */
static int g_mock_ctx_fault;

/* CR3-W1: opt-in emulation of alien_plan_batch_copy (ALIEN_ML_MOCK_CUDA_BCOPY=1) so the daemon's
 * batched replay copies run on the mock: params[0] is the by-value {dst, src, nbytes} table,
 * params[1] the u32 entry count. A null address, or ALIEN_ML_MOCK_CUDA_BCOPY_FAULT=1, faults the
 * context instead of copying. Returns 0 (leave the launch to the generic no-op path) when the
 * emulation is off or the stream captures (the daemon never captures this kernel). */
static int mock_bcopy_launch(CUstream s, void **kernelParams) {
    if (!mock_fault("ALIEN_ML_MOCK_CUDA_BCOPY") || mock_capturing(s) || !kernelParams || !kernelParams[0] ||
        !kernelParams[1])
        return 0;
    const unsigned char *tab = (const unsigned char *)kernelParams[0];
    uint32_t m = 0;
    memcpy(&m, kernelParams[1], sizeof(m));
    if (m > 128 || mock_fault("ALIEN_ML_MOCK_CUDA_BCOPY_FAULT")) {
        g_mock_ctx_fault = 1;
        return 1;
    }
    for (uint32_t i = 0; i < m; ++i) {
        uint64_t e[3];
        memcpy(e, tab + (size_t)i * sizeof(e), sizeof(e));
        if (e[2] == 0) continue;
        if (e[0] == 0 || e[1] == 0) {
            g_mock_ctx_fault = 1;
            return 1;
        }
        memmove((void *)(uintptr_t)e[0], (const void *)(uintptr_t)e[1], (size_t)e[2]);
    }
    return 1;
}

CUresult cuLaunchKernel(CUfunction f,
                        unsigned int gridDimX, unsigned int gridDimY, unsigned int gridDimZ,
                        unsigned int blockDimX, unsigned int blockDimY, unsigned int blockDimZ,
                        unsigned int sharedMemBytes, CUstream hStream,
                        void **kernelParams, void **extra) {
    (void)extra;
    mock_log_call("cuLaunchKernel");
    if (!f || !mock_stream_valid(hStream)) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (sharedMemBytes > (unsigned int)f->max_dynamic_smem) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (strcmp(f->name, "alien_plan_batch_copy") == 0 && mock_bcopy_launch(hStream, kernelParams)) {
        return CUDA_SUCCESS;
    }
    MockGraphNode n = {0};
    n.kind = MOCK_NODE_LAUNCH;
    n.func = f;
    n.gx = gridDimX; n.gy = gridDimY; n.gz = gridDimZ;
    n.bx = blockDimX; n.by = blockDimY; n.bz = blockDimZ;
    mock_snapshot_params(&n, f->name, kernelParams);
    if (mock_capturing(hStream)) return mock_record(&n);
    mock_dispatch_kernel(f, &n);
    return CUDA_SUCCESS;
}

CUresult cuThreadExchangeStreamCaptureMode(CUstreamCaptureMode *mode) {
    mock_log_call("cuThreadExchangeStreamCaptureMode");
    if (!mode || *mode < CU_STREAM_CAPTURE_MODE_GLOBAL || *mode > CU_STREAM_CAPTURE_MODE_RELAXED) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    int prev = g_thread_capture_mode;
    g_thread_capture_mode = (int)*mode;
    *mode = (CUstreamCaptureMode)prev;
    return CUDA_SUCCESS;
}

CUresult cuStreamBeginCapture_v2(CUstream hStream, CUstreamCaptureMode mode) {
    mock_log_call("cuStreamBeginCapture_v2");
    if (!mock_stream_valid(hStream) || mode < CU_STREAM_CAPTURE_MODE_GLOBAL ||
        mode > CU_STREAM_CAPTURE_MODE_RELAXED) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (g_capture) return CUDA_ERROR_ILLEGAL_STATE;
    struct CUgraph_st *g = (struct CUgraph_st *)calloc(1, sizeof(*g));
    if (!g) return CUDA_ERROR_OUT_OF_MEMORY;
    g_capture = g;
    g_capture_stream = hStream;
    g_capture_mode = mode;
    g_capture_invalid = 0;
    return CUDA_SUCCESS;
}

CUresult cuStreamEndCapture(CUstream hStream, CUgraph *phGraph) {
    mock_log_call("cuStreamEndCapture");
    if (!phGraph || !mock_stream_valid(hStream)) return CUDA_ERROR_INVALID_VALUE;
    *phGraph = NULL;
    if (!g_capture || hStream != g_capture_stream) return CUDA_ERROR_ILLEGAL_STATE;
    struct CUgraph_st *g = g_capture;
    int invalid = g_capture_invalid;
    g_capture = NULL;
    g_capture_stream = NULL;
    g_capture_invalid = 0;
    if (invalid) {
        free(g->nodes);
        free(g);
        return CUDA_ERROR_STREAM_CAPTURE_INVALIDATED;
    }
    *phGraph = g;
    return CUDA_SUCCESS;
}

/* Reports CU_STREAM_CAPTURE_STATUS_NONE (0), _ACTIVE (1) or _INVALIDATED (2). */
CUresult cuStreamIsCapturing(CUstream hStream, int *captureStatus) {
    mock_log_call("cuStreamIsCapturing");
    if (!captureStatus || mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_CAP_QUERY") || g_mock_ctx_fault) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (hStream && !mock_stream_valid(hStream)) return CUDA_ERROR_INVALID_VALUE;
    *captureStatus = (hStream && mock_capturing(hStream)) ? (g_capture_invalid ? 2 : 1) : 0;
    return CUDA_SUCCESS;
}

CUresult cuGraphInstantiateWithFlags(CUgraphExec *phExec, CUgraph hGraph, unsigned long long flags) {
    (void)flags;
    mock_log_call("cuGraphInstantiateWithFlags");
    if (!phExec || !hGraph) return CUDA_ERROR_INVALID_VALUE;
    struct CUgraphExec_st *e = (struct CUgraphExec_st *)calloc(1, sizeof(*e));
    if (!e) return CUDA_ERROR_OUT_OF_MEMORY;
    if (hGraph->len > 0) {
        e->nodes = (MockGraphNode *)malloc(hGraph->len * sizeof(*e->nodes));
        if (!e->nodes) {
            free(e);
            return CUDA_ERROR_OUT_OF_MEMORY;
        }
        memcpy(e->nodes, hGraph->nodes, hGraph->len * sizeof(*e->nodes));
    }
    e->len = hGraph->len;
    *phExec = e;
    return CUDA_SUCCESS;
}

CUresult cuGraphInstantiate(CUgraphExec *phExec, CUgraph hGraph, void *phErrorNode, char *log, size_t bufsz) {
    (void)phErrorNode; (void)log; (void)bufsz;
    return cuGraphInstantiateWithFlags(phExec, hGraph, 0ULL);
}

CUresult cuGraphLaunch(CUgraphExec hExec, CUstream hStream) {
    mock_log_call("cuGraphLaunch");
    if (!hExec || !mock_stream_valid(hStream)) return CUDA_ERROR_INVALID_VALUE;
    if (g_capture) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    /* ALIEN_ML_MOCK_CUDA_GRAPH_ABORT_LAUNCH=K makes the K-th launch (1-based) replay every node before
     * the graph's last kernel launch and then fail, like a graph aborted mid-run. */
    static long launches = 0;
    const char *abort_at = getenv("ALIEN_ML_MOCK_CUDA_GRAPH_ABORT_LAUNCH");
    size_t end = hExec->len;
    bool aborted = abort_at && abort_at[0] != '\0' && ++launches == strtol(abort_at, NULL, 10);
    if (aborted)
        while (end > 0 && hExec->nodes[end - 1].kind != MOCK_NODE_LAUNCH) end--;
    if (aborted && end > 0) end--;
    for (size_t i = 0; i < end; ++i) mock_replay_node(&hExec->nodes[i]);
    return aborted ? CUDA_ERROR_INVALID_VALUE : CUDA_SUCCESS;
}

CUresult cuGraphDestroy(CUgraph hGraph) {
    mock_log_call("cuGraphDestroy");
    if (!hGraph) return CUDA_ERROR_INVALID_VALUE;
    free(hGraph->nodes);
    free(hGraph);
    return CUDA_SUCCESS;
}

CUresult cuGraphExecDestroy(CUgraphExec hExec) {
    mock_log_call("cuGraphExecDestroy");
    if (!hExec) return CUDA_ERROR_INVALID_VALUE;
    free(hExec->nodes);
    free(hExec);
    return CUDA_SUCCESS;
}

/* Runs host work in stream order: recorded as a MOCK_NODE_HOST while the stream captures. */
static CUresult mock_enqueue_host(CUstream s, MockHostFn fn, const void *ctx, size_t len) {
    if (!mock_stream_valid(s) || !fn || len > MOCK_HOST_CTX_MAX) return CUDA_ERROR_INVALID_VALUE;
    if (mock_capturing(s)) {
        MockGraphNode n;
        memset(&n, 0, sizeof(n));
        n.kind = MOCK_NODE_HOST;
        n.host_fn = fn;
        if (len) memcpy(n.host_ctx, ctx, len);
        return mock_record(&n);
    }
    fn(ctx);
    return CUDA_SUCCESS;
}

CUresult cuStreamCreate(CUstream *phStream, unsigned int Flags) {
    mock_log_call("cuStreamCreate");
    if (!phStream) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_STREAM_CREATE")) return CUDA_ERROR_OUT_OF_MEMORY;
    struct CUstream_st *s = (struct CUstream_st *)calloc(1, sizeof(*s));
    if (!s) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    s->flags = Flags;
    s->magic = MOCK_STREAM_MAGIC;
    s->enqueue_host = mock_enqueue_host;
    *phStream = s;
    if (!g_stream) g_stream = s;
    return CUDA_SUCCESS;
}

CUresult cuStreamSynchronize(CUstream hStream) {
    mock_log_call("cuStreamSynchronize");
    if ((hStream && hStream->magic != MOCK_STREAM_MAGIC) || mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_SYNC") || g_mock_ctx_fault) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    /* NULL is the legacy default stream. Mock work completes synchronously, so draining it only
     * needs the capture rule: legacy-stream work is invalid while a blocking stream captures. */
    if (!hStream) return mock_legacy_conflict() ? mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_IMPLICIT)
                                               : CUDA_SUCCESS;
    /* The driver forbids synchronizing a stream in capture mode, and it invalidates the capture. */
    if (mock_capturing(hStream)) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    /* ALIEN_ML_MOCK_CUDA_FAIL_SYNC_AFTER=N lets the first N synchronizations
     * succeed and fails every later one (e.g. a batch commit that succeeds
     * followed by a pool-full free that does not). */
    static long syncs_ok = 0;
    const char *after = getenv("ALIEN_ML_MOCK_CUDA_FAIL_SYNC_AFTER");
    if (after && after[0] != '\0' && syncs_ok >= strtol(after, NULL, 10)) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    syncs_ok++;
    return CUDA_SUCCESS;
}

CUresult cuStreamDestroy_v2(CUstream hStream) {
    mock_log_call("cuStreamDestroy_v2");
    if (!hStream) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (hStream == g_capture_stream && g_capture) {
        /* Destroying a capturing stream abandons (and frees) the partial graph. */
        free(g_capture->nodes);
        free(g_capture);
        g_capture = NULL;
        g_capture_stream = NULL;
        g_capture_invalid = 0;
    }
    if (hStream == g_stream) g_stream = NULL;
    hStream->magic = 0;
    free(hStream);
    return CUDA_SUCCESS;
}

CUresult cuEventCreate(CUevent *phEvent, unsigned int Flags) {
    mock_log_call("cuEventCreate");
    if (!phEvent) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    static long ev_create_nth = 0;
    if (mock_fail_nth("ALIEN_ML_MOCK_CUDA_FAIL_EVENT_CREATE_NTH", &ev_create_nth)) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    struct CUevent_st *e = (struct CUevent_st *)calloc(1, sizeof(*e));
    if (!e) {
        return CUDA_ERROR_OUT_OF_MEMORY;
    }
    static int next_ev_id = 0;
    e->id = ++next_ev_id;
    e->flags = Flags;
    mock_log_event("CREATE", e->id);
    *phEvent = e;
    return CUDA_SUCCESS;
}

CUresult cuEventRecord(CUevent hEvent, CUstream hStream) {
    mock_log_call("cuEventRecord");
    if (!hEvent || (hStream && !mock_stream_valid(hStream))) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    clock_gettime(CLOCK_MONOTONIC, &hEvent->ts);
    hEvent->recorded = 1;
    return CUDA_SUCCESS;
}

CUresult cuEventSynchronize(CUevent hEvent) {
    mock_log_call("cuEventSynchronize");
    if (!hEvent) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    return CUDA_SUCCESS;
}

CUresult cuEventElapsedTime(float *pMilliseconds, CUevent hStart, CUevent hEnd) {
    mock_log_call("cuEventElapsedTime");
    if (!pMilliseconds || !hStart || !hEnd || !hStart->recorded || !hEnd->recorded) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    double sec = (double)(hEnd->ts.tv_sec - hStart->ts.tv_sec);
    double nsec = (double)(hEnd->ts.tv_nsec - hStart->ts.tv_nsec);
    double ms = sec * 1000.0 + nsec * 1e-6;
    if (ms < 0.0) {
        ms = 0.0;
    }
    *pMilliseconds = (float)ms;
    return CUDA_SUCCESS;
}

CUresult cuEventDestroy_v2(CUevent hEvent) {
    mock_log_call("cuEventDestroy_v2");
    if (!hEvent) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    int eid = hEvent->id;
    mock_log_event("DESTROY", eid);
    free(hEvent);
    static long ev_destroy_nth = 0;
    if (mock_fail_nth("ALIEN_ML_MOCK_CUDA_FAIL_EVENT_DESTROY_NTH", &ev_destroy_nth)) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    return CUDA_SUCCESS;
}

CUresult cuStreamWaitEvent(CUstream hStream, CUevent hEvent, unsigned int Flags) {
    (void)Flags;
    mock_log_call("cuStreamWaitEvent");
    if (!hEvent || (hStream && !mock_stream_valid(hStream))) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    return CUDA_SUCCESS;
}

CUresult cuStreamQuery(CUstream hStream) {
    mock_log_call("cuStreamQuery");
    if ((hStream && !mock_stream_valid(hStream)) ||
        mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_SYNC") || g_mock_ctx_fault) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    const char *busy = getenv("ALIEN_ML_MOCK_CUDA_BUSY_FILE");
    if (busy && busy[0] && hStream && access(busy, F_OK) == 0) {
        return (CUresult)600;
    }
    return CUDA_SUCCESS;
}

CUresult cuEventQuery(CUevent hEvent) {
    mock_log_call("cuEventQuery");
    if (!hEvent || mock_fault("ALIEN_ML_MOCK_CUDA_FAIL_SYNC") || g_mock_ctx_fault) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if (mock_fault("ALIEN_ML_MOCK_CUDA_EVENT_NOT_READY")) {
        return (CUresult)600; /* CUDA_ERROR_NOT_READY */
    }
    return CUDA_SUCCESS;
}

CUresult cuTensorMapEncodeTiled(
    void *tensorMap, int tensorDataType, uint32_t tensorRank, void *globalAddress,
    const uint64_t *globalDim, const uint64_t *globalStrides, const uint32_t *boxDim,
    const uint32_t *elementStrides, int interleave, int swizzle, int l2Promotion, int oobFill
) {
    (void)tensorDataType;
    (void)globalStrides;
    (void)interleave;
    (void)swizzle;
    (void)l2Promotion;
    (void)oobFill;
    mock_log_call("cuTensorMapEncodeTiled");
    if (!tensorMap || !globalAddress || !globalDim || !boxDim || !elementStrides ||
        tensorRank < 1u || tensorRank > 5u) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    if ((((uintptr_t)globalAddress) & 15u) != 0u) {
        return CUDA_ERROR_INVALID_VALUE;
    }
    for (uint32_t i = 0; i < tensorRank; ++i) {
        if (globalDim[i] == 0 || boxDim[i] == 0 || elementStrides[i] == 0) {
            return CUDA_ERROR_INVALID_VALUE;
        }
    }
    memset(tensorMap, 0, 128u);
    return CUDA_SUCCESS;
}

CUresult cuMemGetInfo_v2(size_t *free_out, size_t *total_out) {
    mock_log_call("cuMemGetInfo_v2");
    const char *vf = getenv("ALIEN_ML_MOCK_CUDA_VRAM_FREE");
    size_t free_b = (vf && vf[0]) ? (size_t)strtoull(vf, NULL, 10) : 0u;
    if (free_out) *free_out = free_b;
    if (total_out) *total_out = free_b;
    return CUDA_SUCCESS;
}

#ifdef ALIEN_ML_MOCK_WITH_HOST_ALLOC
/* Opt-in page-locked host allocations (malloc-backed), refused mid-capture like cuMemFree_v2. */
CUresult cuMemHostAlloc(void **pp, size_t bytesize, unsigned int Flags) {
    (void)Flags;
    mock_log_call("cuMemHostAlloc");
    if (g_capture) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    if (!pp) return CUDA_ERROR_INVALID_VALUE;
    *pp = malloc(bytesize ? bytesize : 1);
    return *pp ? CUDA_SUCCESS : CUDA_ERROR_OUT_OF_MEMORY;
}

CUresult cuMemFreeHost(void *p) {
    mock_log_call("cuMemFreeHost");
    if (g_capture) return mock_capture_violation(CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED);
    free(p);
    return CUDA_SUCCESS;
}
#endif
