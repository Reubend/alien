/* tests/ml/fuzz/w3_mock_cuda_ext.c -- ext/ml/mock_libcuda.c plus the driver symbols the Wave 3 engines look up
 * optionally, for the in-process dispatcher fuzzer (w3_ipc_line_fuzz.c). Built as a shared object and loaded
 * through ALIEN_ML_ALLOW_MOCK=1 ALIEN_ML_CUDA_LIB=<this .so>.
 *
 * Differences from the plain mock (test-only, deterministic):
 *   - device allocations are zero-filled (calloc), so host read-backs never see stale heap bytes;
 *   - every live stream (not only the most recently created one) is valid for launches and syncs;
 *   - stream capture, graph instantiate/launch/destroy, cuStreamWaitEvent, async DtoD copies, D16 memsets,
 *     cuMemGetInfo, cuFuncSetAttribute, stream priorities, cuEventQuery/cuStreamQuery and pinned host memory
 *     are provided, so the engines' host-side argument parsers run past their driver feature checks.
 * Kernels never execute: cuLaunchKernel only validates the function and stream.
 *
 * Build: clang -shared -fPIC -O1 -g -fsanitize=address -I ext/ml tests/ml/fuzz/w3_mock_cuda_ext.c -o libw3cuda.so
 */
#define cuLaunchKernel w3_base_cuLaunchKernel
#define cuStreamCreate w3_base_cuStreamCreate
#define cuStreamSynchronize w3_base_cuStreamSynchronize
#define cuStreamDestroy_v2 w3_base_cuStreamDestroy_v2
#define cuStreamQuery w3_base_cuStreamQuery
#define cuEventQuery w3_base_cuEventQuery
#define cuStreamWaitEvent w3_base_cuStreamWaitEvent
#define cuMemAlloc_v2 w3_base_cuMemAlloc_v2
#define cuMemFree_v2 w3_base_cuMemFree_v2
#define cuMemGetInfo_v2 w3_base_cuMemGetInfo_v2
#define cuDeviceGetAttribute w3_base_cuDeviceGetAttribute
#define cuFuncSetAttribute w3_base_cuFuncSetAttribute
#define cuMemcpyDtoDAsync_v2 w3_base_cuMemcpyDtoDAsync_v2
#define cuMemsetD16Async w3_base_cuMemsetD16Async
#define cuThreadExchangeStreamCaptureMode w3_base_cuThreadExchangeStreamCaptureMode
#define cuStreamBeginCapture_v2 w3_base_cuStreamBeginCapture_v2
#define cuStreamEndCapture w3_base_cuStreamEndCapture
#define cuGraphInstantiateWithFlags w3_base_cuGraphInstantiateWithFlags
#define cuGraphLaunch w3_base_cuGraphLaunch
#define cuGraphExecDestroy w3_base_cuGraphExecDestroy
#define cuGraphDestroy w3_base_cuGraphDestroy
#include "../../../ext/ml/mock_libcuda.c"
#undef cuLaunchKernel
#undef cuStreamCreate
#undef cuStreamSynchronize
#undef cuStreamDestroy_v2
#undef cuStreamQuery
#undef cuEventQuery
#undef cuStreamWaitEvent
#undef cuMemAlloc_v2
#undef cuMemFree_v2
#undef cuMemGetInfo_v2
#undef cuDeviceGetAttribute
#undef cuFuncSetAttribute
#undef cuMemcpyDtoDAsync_v2
#undef cuMemsetD16Async
#undef cuThreadExchangeStreamCaptureMode
#undef cuStreamBeginCapture_v2
#undef cuStreamEndCapture
#undef cuGraphInstantiateWithFlags
#undef cuGraphLaunch
#undef cuGraphExecDestroy
#undef cuGraphDestroy

#include <malloc.h>

#include <stdbool.h>

#define W3_MAX_STREAMS 4096
static CUstream g_w3_streams[W3_MAX_STREAMS];
static int g_w3_nstreams;
static CUstream g_w3_capturing; /* stream in capture, or NULL */

static bool w3_stream_live(CUstream s) {
    if (!s) return true; /* legacy default stream */
    for (int i = 0; i < g_w3_nstreams; ++i)
        if (g_w3_streams[i] == s) return true;
    return false;
}

/* Device memory is host memory here: cap one allocation at 256 MiB and the live total at 1 GiB, so a fuzzed
 * size behaves like a full GPU (CUDA_ERROR_OUT_OF_MEMORY) instead of exhausting the fuzzer's RSS. */
#define W3_MAX_ALLOC ((size_t)256 << 20)
#define W3_MAX_TOTAL ((size_t)1 << 30)
static size_t g_w3_dev_total;
CUresult cuMemAlloc_v2(CUdeviceptr *dptr, size_t bytesize) {
    if (!dptr) return CUDA_ERROR_INVALID_VALUE;
    size_t sz = bytesize ? bytesize : 1;
    if (sz > W3_MAX_ALLOC || g_w3_dev_total + sz > W3_MAX_TOTAL) return CUDA_ERROR_OUT_OF_MEMORY;
    if (mock_fault("ALIEN_ML_MOCK_CUDA_LIMIT_ALLOC") && sz > 256) return CUDA_ERROR_OUT_OF_MEMORY;
    void *p = calloc(1, sz);
    if (!p) return CUDA_ERROR_OUT_OF_MEMORY;
    g_w3_dev_total += malloc_usable_size(p);
    *dptr = (CUdeviceptr)(uintptr_t)p;
    return CUDA_SUCCESS;
}

CUresult cuMemFree_v2(CUdeviceptr dptr) {
    if (dptr != 0) {
        void *p = (void *)(uintptr_t)dptr;
        size_t n = malloc_usable_size(p);
        g_w3_dev_total = n > g_w3_dev_total ? 0 : g_w3_dev_total - n;
        free(p);
    }
    return CUDA_SUCCESS;
}

/* A100-like device attributes (the plain mock answers 0 for everything but the compute capability, which keeps
 * engines such as jagged attention, that size shared memory and grids from the device, from initializing). */
CUresult cuDeviceGetAttribute(int *pi, int attrib, CUdevice dev) {
    CUresult r = w3_base_cuDeviceGetAttribute(pi, attrib, dev);
    if (r != CUDA_SUCCESS) return r;
    switch (attrib) {
        case 1: *pi = 1024; break;            /* MAX_THREADS_PER_BLOCK */
        case 2: case 3: *pi = 1024; break;    /* MAX_BLOCK_DIM_X/Y */
        case 4: *pi = 64; break;              /* MAX_BLOCK_DIM_Z */
        case 5: *pi = 2147483647; break;      /* MAX_GRID_DIM_X */
        case 6: case 7: *pi = 65535; break;   /* MAX_GRID_DIM_Y/Z */
        case 8: *pi = 49152; break;           /* MAX_SHARED_MEMORY_PER_BLOCK */
        case 10: *pi = 32; break;             /* WARP_SIZE */
        case 12: *pi = 65536; break;          /* MAX_REGISTERS_PER_BLOCK */
        case 16: *pi = 108; break;            /* MULTIPROCESSOR_COUNT */
        case 38: *pi = 41943040; break;       /* L2_CACHE_SIZE */
        case 39: *pi = 2048; break;           /* MAX_THREADS_PER_MULTIPROCESSOR */
        case 81: *pi = 167936; break;         /* MAX_SHARED_MEMORY_PER_MULTIPROCESSOR */
        case 82: *pi = 65536; break;          /* MAX_REGISTERS_PER_MULTIPROCESSOR */
        case 97: *pi = 166912; break;         /* MAX_SHARED_MEMORY_PER_BLOCK_OPTIN */
        default: break;
    }
    return CUDA_SUCCESS;
}

CUresult cuStreamCreate(CUstream *ph, unsigned int flags) {
    if (!ph) return CUDA_ERROR_INVALID_VALUE;
    if (g_w3_nstreams == W3_MAX_STREAMS) return CUDA_ERROR_OUT_OF_MEMORY;
    CUresult r = w3_base_cuStreamCreate(ph, flags);
    if (r == CUDA_SUCCESS) g_w3_streams[g_w3_nstreams++] = *ph;
    return r;
}

CUresult cuStreamCreateWithPriority(CUstream *ph, unsigned int flags, int prio) {
    (void)prio;
    return cuStreamCreate(ph, flags);
}

CUresult cuCtxGetStreamPriorityRange(int *least, int *greatest) {
    if (least) *least = 0;
    if (greatest) *greatest = -5;
    return CUDA_SUCCESS;
}

CUresult cuStreamSynchronize(CUstream s) {
    if (!w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    if (s && s == g_w3_capturing) return CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED;
    return CUDA_SUCCESS;
}

CUresult cuStreamDestroy_v2(CUstream s) {
    if (!s) return CUDA_ERROR_INVALID_VALUE;
    for (int i = 0; i < g_w3_nstreams; ++i) {
        if (g_w3_streams[i] == s) {
            g_w3_streams[i] = g_w3_streams[--g_w3_nstreams];
            if (g_w3_capturing == s) g_w3_capturing = NULL;
            free(s);
            if (g_stream == s) g_stream = NULL;
            return CUDA_SUCCESS;
        }
    }
    return CUDA_ERROR_INVALID_VALUE; /* double destroy / foreign stream: the rt must never do this */
}

CUresult cuStreamQuery(CUstream s) { return w3_stream_live(s) ? CUDA_SUCCESS : CUDA_ERROR_INVALID_VALUE; }
CUresult cuEventQuery(CUevent e) { return e ? CUDA_SUCCESS : CUDA_ERROR_INVALID_VALUE; }

CUresult cuStreamWaitEvent(CUstream s, CUevent e, unsigned int flags) {
    (void)flags;
    if (!e || !w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    return CUDA_SUCCESS;
}

CUresult cuLaunchKernel(CUfunction f, unsigned int gx, unsigned int gy, unsigned int gz, unsigned int bx,
                        unsigned int by, unsigned int bz, unsigned int smem, CUstream s, void **params,
                        void **extra) {
    (void)smem;
    (void)params;
    (void)extra;
    if (!f || !w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    /* Real launch limits: grid.x < 2^31, grid.y/z <= 65535, <= 1024 threads per block. */
    if (gx == 0 || gy == 0 || gz == 0 || bx == 0 || by == 0 || bz == 0 || gx > 2147483647u || gy > 65535u ||
        gz > 65535u || (unsigned long long)bx * by * bz > 1024ull)
        return CUDA_ERROR_INVALID_VALUE;
    return CUDA_SUCCESS;
}

CUresult cuFuncSetAttribute(CUfunction f, int attr, int value) {
    (void)attr;
    (void)value;
    return f ? CUDA_SUCCESS : CUDA_ERROR_INVALID_VALUE;
}

CUresult cuMemcpyDtoDAsync_v2(CUdeviceptr dst, CUdeviceptr src, size_t n, CUstream s) {
    if (!w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    if (n == 0) return CUDA_SUCCESS;
    if (!dst || !src) return CUDA_ERROR_INVALID_VALUE;
    memmove((void *)(uintptr_t)dst, (const void *)(uintptr_t)src, n);
    return CUDA_SUCCESS;
}

CUresult cuMemsetD16Async(CUdeviceptr dst, unsigned short v, size_t n, CUstream s) {
    if (!w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    return cuMemsetD16_v2(dst, v, n);
}

CUresult cuMemGetInfo_v2(size_t *free_b, size_t *total_b) {
    if (free_b) *free_b = (size_t)40 << 30;
    if (total_b) *total_b = (size_t)40 << 30;
    return CUDA_SUCCESS;
}

CUresult cuMemHostAlloc(void **p, size_t n, unsigned int flags) {
    (void)flags;
    if (!p) return CUDA_ERROR_INVALID_VALUE;
    *p = calloc(1, n ? n : 1);
    return *p ? CUDA_SUCCESS : CUDA_ERROR_OUT_OF_MEMORY;
}
CUresult cuMemAllocHost_v2(void **p, size_t n) { return cuMemHostAlloc(p, n, 0); }
CUresult cuMemFreeHost(void *p) {
    free(p);
    return CUDA_SUCCESS;
}

CUresult cuThreadExchangeStreamCaptureMode(CUstreamCaptureMode *mode) {
    (void)mode;
    return CUDA_SUCCESS;
}

CUresult cuStreamBeginCapture_v2(CUstream s, CUstreamCaptureMode mode) {
    (void)mode;
    if (!s || !w3_stream_live(s) || g_w3_capturing) return CUDA_ERROR_INVALID_VALUE;
    g_w3_capturing = s;
    return CUDA_SUCCESS;
}

CUresult cuStreamEndCapture(CUstream s, CUgraph *g) {
    if (!g || s != g_w3_capturing) return CUDA_ERROR_INVALID_VALUE;
    g_w3_capturing = NULL;
    *g = (CUgraph)calloc(1, sizeof(struct CUgraph_st));
    return *g ? CUDA_SUCCESS : CUDA_ERROR_OUT_OF_MEMORY;
}

CUresult cuGraphInstantiateWithFlags(CUgraphExec *e, CUgraph g, unsigned long long flags) {
    (void)flags;
    if (!e || !g) return CUDA_ERROR_INVALID_VALUE;
    *e = (CUgraphExec)calloc(1, sizeof(struct CUgraphExec_st));
    return *e ? CUDA_SUCCESS : CUDA_ERROR_OUT_OF_MEMORY;
}

CUresult cuGraphLaunch(CUgraphExec e, CUstream s) {
    if (!e || !w3_stream_live(s)) return CUDA_ERROR_INVALID_VALUE;
    return CUDA_SUCCESS;
}

CUresult cuGraphExecDestroy(CUgraphExec e) {
    if (!e) return CUDA_ERROR_INVALID_VALUE;
    free(e);
    return CUDA_SUCCESS;
}

CUresult cuGraphDestroy(CUgraph g) {
    if (!g) return CUDA_ERROR_INVALID_VALUE;
    free(g);
    return CUDA_SUCCESS;
}

/* Harness hook: forget every stream (called after the rt tore its context down). */
void w3_mock_reset(void) {
    g_w3_dev_total = 0; /* allocations the rt leaked are forgotten (detect_leaks=0) */
    g_w3_nstreams = 0;
    g_w3_capturing = NULL;
    g_stream = NULL;
}
