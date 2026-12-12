/* White-box CUDA launch regression using ext/ml/mock_libcuda.c (no GPU).
 * Build from repo root:
 *   cc -std=c11 -shared -fPIC ext/ml/mock_libcuda.c -o "$TMPDIR/libcuda-bh6.so" -lm
 *   cc -std=c11 -O2 -Werror -Iext/ml tests/ml/m12_bh6_cuda_flash_xform_test.c \
 *      -o "$TMPDIR/bh6" -ldl -lm -pthread
 *   "$TMPDIR/bh6" "$TMPDIR/libcuda-bh6.so"
 *   "$TMPDIR/bh6" --gpu  # run numerical witnesses on an SM80+ device
 */
#define main bh6_daemon_main
#include "alien_ml_rt.c"
#undef main

static int failures;
static unsigned launches, fail_on;
static char code[64], message[256];
static CUresult (*launch_saved)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned,
                                unsigned, unsigned, CUstream, void **, void **);

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "FAIL line %d: %s (%s: %s)\n", __LINE__, #expr, code, message); ++failures; \
} } while (0)

/* Preserve real mock behavior, but allow one precise failure after prior work is queued. */
static CUresult launch_probe(CUfunction f, unsigned gx, unsigned gy, unsigned gz,
                             unsigned bx, unsigned by, unsigned bz, unsigned smem,
                             CUstream stream, void **params, void **extra) {
    if (++launches == fail_on) return (CUresult)1;
    CHECK(gx > 0 && gx <= INT_MAX && gy > 0 && gy <= 65535 && gz == 1);
    CHECK(bx * by * bz <= 1024);
    return launch_saved(f, gx, gy, gz, bx, by, bz, smem, stream, params, extra);
}

static int dispatch(RtState *st, const char *command) {
    char line[512], *toks[32], *save = NULL;
    int n = 0;
    snprintf(line, sizeof(line), "REQ 1 %s", command);
    for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save))
        toks[n++] = p;
    code[0] = message[0] = '\0';
    if (strncmp(toks[2], "FLASH_", 6) == 0)
        return rt_cuda_flash_try_dispatch(st, toks[2], toks, n, code, message, sizeof(message));
    return rt_cuda_xform_try_dispatch(st, toks[2], toks, n, NULL, 0, code, message, sizeof(message));
}

static uint64_t allocate(RtState *st, RtDtype dt, int64_t n) {
    uint64_t h = 0;
    if (rt_alloc_slot(st, dt, n, &h, message, sizeof(message)) < 0) {
        fprintf(stderr, "alloc: %s\n", message);
        exit(2);
    }
    return h;
}

/* Failed validation must happen before any launch, and never poison the session. */
static void reject(RtState *st, const char *want, const char *command) {
    unsigned prev = launches;
    CHECK(dispatch(st, command) == -1 && strcmp(code, want) == 0);
    CHECK(launches == prev && !st->poisoned);
}

#define H(n) (unsigned long long)h[n]
static void xform_cases(RtState *st, const uint64_t *h) {
    char cmd[384];
    RtSlot *slot = rt_lookup_handle(st, h[0]);
    float marker = 123.0f, got = 0.0f;
    CHECK(st->cu.cuMemcpyHtoD_v2(slot->dev_ptr, &marker, sizeof(marker)) == CUDA_SUCCESS);
    snprintf(cmd, sizeof(cmd), "XFORM_XENT_FWD_BWD %llu %llu %llu 0 2 2 -100 1", H(0), H(4), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    CHECK(st->cu.cuMemcpyDtoH_v2(&got, slot->dev_ptr, sizeof(got)) == CUDA_SUCCESS && got == marker);
    snprintf(cmd, sizeof(cmd), "XFORM_XENT_FWD_BWD %llu %llu %llu+8 %llu 2 2 -100 1", H(0), H(4), H(0), H(0));
    CHECK(dispatch(st, cmd) == 1); /* in-place gradients, disjoint loss subview */

    snprintf(cmd, sizeof(cmd), "XFORM_RMSNORM_BWD %llu %llu %llu %llu 0 %llu 0 %llu 2 2 0",
             H(1), H(2), H(0), H(3), H(1), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    CHECK(st->cu.cuMemcpyDtoH_v2(&got, slot->dev_ptr, sizeof(got)) == CUDA_SUCCESS && got == marker);
    snprintf(cmd, sizeof(cmd), "XFORM_RMSNORM_BWD %llu %llu %llu %llu 0 %llu 0 %llu+8 2 2 0",
             H(1), H(2), H(0), H(3), H(1), H(0));
    CHECK(dispatch(st, cmd) == 1);

    snprintf(cmd, sizeof(cmd), "XFORM_ACT_BWD %llu %llu %llu %llu %llu 2 2 1 0",
             H(2), H(0), H(1), H(1), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    CHECK(st->cu.cuMemcpyDtoH_v2(&got, slot->dev_ptr, sizeof(got)) == CUDA_SUCCESS && got == marker);
    snprintf(cmd, sizeof(cmd), "XFORM_ACT_BWD %llu %llu %llu %llu %llu+8 2 2 1 0",
             H(2), H(0), H(1), H(1), H(0));
    CHECK(dispatch(st, cmd) == 1);

    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu+1 2 2 1 0 1 0 0", H(0), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 2 1 0 1 0 0", H(0), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_BWD %llu %llu %llu+1 2 2 1", H(1), H(0), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_BWD %llu %llu %llu 2 2 1", H(1), H(0), H(0));
    CHECK(dispatch(st, cmd) == 1);

    snprintf(cmd, sizeof(cmd), "XFORM_SWIGLU_BWD %llu %llu+2 %llu %llu %llu+1 2 2 4 4",
             H(0), H(0), H(1), H(0), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_SWIGLU_BWD %llu %llu+2 %llu %llu %llu+2 2 2 4 4",
             H(0), H(0), H(1), H(0), H(0));
    CHECK(dispatch(st, cmd) == 1); /* disjoint interleaved views of a fused buffer */

    snprintf(cmd, sizeof(cmd), "XFORM_DECODE_ATTN %llu %llu %llu %llu 0 1 2 1 1 3 4 1",
             H(0), H(1), H(2), H(2));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_DECODE_ATTN %llu %llu %llu %llu 0 1 2 1 1 3 4 1",
             H(0), H(1), H(2), H(0));
    CHECK(dispatch(st, cmd) == 1); /* each block consumes its own query before writing */
    snprintf(cmd, sizeof(cmd), "XFORM_DECODE_ATTN %llu %llu %llu %llu 0 1 1 1 1 3 4 1",
             H(4), H(1), H(2), H(0));
    reject(st, "ERR_DTYPE", cmd);

    snprintf(cmd, sizeof(cmd), "XFORM_ROPE_FWD %llu %llu+4 0 %llu %llu+4 0 0 0 1 1 1 2 0 0 4 0 4 0 0",
             H(0), H(0), H(2), H(2));
    CHECK(dispatch(st, cmd) == 1); /* a one-row strided view does not touch a second row */

    for (unsigned i = 0; i < 128; ++i) {
        /* Small, deterministic shape/offset sweep without allocating according to bad inputs. */
        snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu+%u %llu %u %u 1 0 1 0 0",
                 H(0), 16u + i % 7u, H(1), 1u + i % 11u, 1u + i % 13u);
        reject(st, "ERR_INVALID_ARG", cmd);
    }
}

/* Exercise writable forward verbs and optimizer state, including packed disjoint views. */
static void xform_more_aliases(RtState *st, const uint64_t *h) {
    char cmd[384];
    snprintf(cmd, sizeof(cmd), "XFORM_RMSNORM_FWD %llu %llu %llu+1 0 2 4 1e-5", H(0), H(1), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_RMSNORM_FWD %llu %llu %llu 0 2 4 1e-5", H(0), H(1), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_RESIDUAL_RMSNORM_FWD %llu %llu 0 %llu %llu %llu 0 2 4 1e-5",
             H(0), H(1), H(2), H(2), H(3));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_LAYERNORM_FWD %llu 0 0 %llu 0 %llu %llu 2 4 1e-5",
             H(0), H(1), H(2), H(2));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_BIAS_ACT %llu %llu 0 %llu 2 4 1", H(0), H(1), H(1));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_GELU_FWD %llu %llu %llu+1 2 4 0", H(0), H(1), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_GELU_FWD %llu %llu %llu 2 4 0", H(0), H(1), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_CAST %llu %llu+1 8", H(0), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_CAST %llu %llu+8 8", H(0), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_GRAD_SUMSQ %llu 8 %llu", H(0), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_GRAD_SUMSQ %llu 8 %llu+8", H(0), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu+1 %llu 0 8 %llu 0.1 0.9 0.99 1e-8 0 0",
             H(0), H(1), H(0), H(2), H(3));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu %llu 0 8 %llu 0.1 0.9 0.99 1e-8 0 0",
             H(0), H(1), H(3), H(2), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu %llu 0 8 %llu+8 0.1 0.9 0.99 1e-8 0 0",
             H(0), H(1), H(3), H(2), H(0));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_ARGMAX %llu %llu 2 2 2 %llu 0", H(0), H(4), H(4));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_ARGMAX %llu %llu 2 2 2 0 0", H(0), H(4));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_GEMM %llu %llu %llu 1 2 2 2 0 0 -1 -1 -1 -1 -1 -1 1 0",
             H(0), H(1), H(0));
    reject(st, "ERR_INVALID_ARG", cmd);
}

/* One nonzero product per depth chunk avoids any assumption about the
 * Tensor Core's internal product-reduction order. Chunk 0 is 65536*65536;
 * chunk 1 uses Q=4096.25 and K=1023.84375, with exact TF32 splits. */
static float flash_witness_score(bool qlo_first) {
    float c = 4294967296.0f;
    if (qlo_first) {
        c = fmaf(0.25f, 1024.0f, c);
        c = fmaf(4096.0f, -0.15625f, c);
    } else {
        c = fmaf(4096.0f, -0.15625f, c);
        c = fmaf(0.25f, 1024.0f, c);
    }
    return fmaf(4096.0f, 1024.0f, c);
}

/* Pull A/B operand tuples from the first score MMA triplet. The last MMA
 * multiplies hi*hi, so its operands identify which term each prior MMA adds. */
static void flash_tf32_order(const char *name, bool key_owner) {
    char entry[96];
    snprintf(entry, sizeof(entry), ".entry %s(", name);
    const char *p = strstr(RT_CUDA_FLASH_PTX, entry);
    const char *next = p ? strstr(p + strlen(entry), ".entry ") : NULL;
    const char *ops[3][2], *ends[3][2];
    for (int i = 0; i < 3; ++i) {
        p = p ? strstr(p, "mma.sync.aligned.m16n8k8.row.col.f32.tf32.tf32.f32") : NULL;
        if (!p || (next && p >= next)) { CHECK(false); return; }
        p = strchr(p, '}'); /* skip the destination tuple */
        for (int j = 0; j < 2; ++j) {
            p = p ? strchr(p + 1, '{') : NULL;
            if (!p || !(ends[i][j] = strchr(p + 1, '}'))) { CHECK(false); return; }
            ops[i][j] = p;
            p = ends[i][j];
        }
    }
    bool first_a_hi = false;
    for (int term = 0; term < 2; ++term) {
        for (int operand = 0; operand < 2; ++operand) {
            size_t n = (size_t)(ends[term][operand] - ops[term][operand]);
            bool hi = n == (size_t)(ends[2][operand] - ops[2][operand]) &&
                      memcmp(ops[term][operand], ops[2][operand], n) == 0;
            if (term == 0 && operand == 0) first_a_hi = hi;
            if (hi != ((term != operand) != key_owner)) {
                fprintf(stderr, "TF32 score term order mismatch: %s\n", name);
                ++failures;
            }
        }
    }
    /* For a single key, P and dV must be 1. The old dKV order adds
     * 512 to the logit difference and overflows the exponential instead. */
    CHECK(flash_witness_score(false) - flash_witness_score(true) == 512.0f);
    CHECK(expf(flash_witness_score(first_a_hi == key_owner) - flash_witness_score(true)) == 1.0f);
}

static void flash_cases(RtState *st) {
    const unsigned dims[] = {32, 64, 128};
    char entry[64];
    for (unsigned i = 0; i < sizeof(dims) / sizeof(dims[0]); ++i) {
        snprintf(entry, sizeof(entry), "flash_fwd_f32_d%u", dims[i]);
        flash_tf32_order(entry, false);
        snprintf(entry, sizeof(entry), "s3_flash_dq_f32_%u", dims[i]);
        flash_tf32_order(entry, false);
        snprintf(entry, sizeof(entry), "s3_flash_dkv_f32_%u", dims[i]);
        flash_tf32_order(entry, true);
    }
    uint64_t h[] = {allocate(st, DT_F32, 32), allocate(st, DT_F32, 32),
                    allocate(st, DT_F32, 1)};
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 1 1 32 1 1",
             H(0), H(0), H(0), H(1), H(2));
    reject(st, "ERR_UNSUPPORTED", cmd);
    /* Mock the driver's function registrations/launches, not the kernel arithmetic. */
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    reject(st, "ERR_INVALID_ARG", "FLASH_ATTN_PREPARE");
    CHECK(rt_cgraph_abort_capture(st));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 65536 1 1 1 1 32 1 1",
             H(0), H(0), H(0), H(1), H(2));
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 1 1 32 1 1",
             H(0), H(0), H(0), H(0), H(2));
    reject(st, "ERR_INVALID_ARG", cmd);
    for (unsigned i = 0; i < sizeof(h) / sizeof(h[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
    reject(st, "ERR_STALE_HANDLE", cmd);
}

/* Outside capture a successful memset or first kernel cannot be rolled back. */
static void partial_case(RtState *st, const char *cmd, unsigned failing_launch) {
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    fail_on = launches + failing_launch;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0 && !st->poisoned);
    int id = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(id == -1 && !st->poisoned && !st->cu.is_capturing);
    if (id > 0) { /* Let baseline failures proceed without leaving a mock graph live. */
        st->poisoned = false;
        CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, id)));
    }
    fail_on = launches + failing_launch;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0 && st->poisoned);
    st->poisoned = false; /* harness-only: allow cleanup after injected driver failure */
    fail_on = 0;
}

/* Driver rejection before recording any writes should leave eager state usable. */
static void initial_failure(RtState *st, const char *cmd) {
    fail_on = launches + 1;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0 && !st->poisoned);
    fail_on = 0;
}

static CUresult fail_memset(CUdeviceptr dst, unsigned int word, size_t count, CUstream stream) {
    (void)dst; (void)word; (void)count; (void)stream;
    return (CUresult)1;
}

/* An earlier successful node must not replay after a direct single-op error. */
static void captured_initial_failure(RtState *st, const char *cmd) {
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    CHECK(dispatch(st, cmd) == 1);
    fail_on = launches + 1;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0);
    CHECK(st->cu.is_capturing && !st->poisoned);
    fail_on = 0;
    int id = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(id == -1 && !st->cu.is_capturing && !st->poisoned);
    if (id > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, id)));
}

static void single_capture_cases(RtState *st, const uint64_t *h) {
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 2 1 0 1 0 0", H(0), H(1));
    captured_initial_failure(st, cmd);
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_ZERO %llu 4", H(1));
    CUresult (*saved)(CUdeviceptr, unsigned int, size_t, CUstream) = st->cu.cuMemsetD32Async;
    st->cu.cuMemsetD32Async = fail_memset;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0);
    st->cu.cuMemsetD32Async = saved;
    int id = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(id == -1 && !st->cu.is_capturing && !st->poisoned);
    if (id > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, id)));
}

/* Exercise the eager/captured failure transitions for memset and multi-kernel verbs. */
static void partial_cases(RtState *st, const uint64_t *h) {
    char cmd[384];
    snprintf(cmd, sizeof(cmd), "XFORM_XENT_FWD_BWD %llu %llu %llu 0 2 2 -100 1", H(0), H(4), H(1));
    partial_case(st, cmd, 1);
    CUresult (*memset_saved)(CUdeviceptr, unsigned int, size_t, CUstream) = st->cu.cuMemsetD32Async;
    unsigned prev = launches;
    st->cu.cuMemsetD32Async = fail_memset;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0 && !st->poisoned && launches == prev);
    st->cu.cuMemsetD32Async = memset_saved;
    snprintf(cmd, sizeof(cmd), "XFORM_RMSNORM_BWD %llu %llu %llu %llu 0 %llu 0 %llu+8 2 2 0",
             H(1), H(2), H(0), H(3), H(1), H(0));
    partial_case(st, cmd, 1);
    cmd[strlen(cmd) - 1] = '1';
    initial_failure(st, cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_ACT_BWD %llu %llu %llu %llu %llu+8 2 2 1 0",
             H(2), H(0), H(1), H(1), H(0));
    partial_case(st, cmd, 1);
    cmd[strlen(cmd) - 1] = '1';
    initial_failure(st, cmd);
    snprintf(cmd, sizeof(cmd), "XFORM_EMBED_BWD %llu %llu %llu 2 2 2 2 0", H(0), H(4), H(1));
    partial_case(st, cmd, 1);
    cmd[strlen(cmd) - 1] = '1';
    initial_failure(st, cmd);

    uint64_t a = allocate(st, DT_F32, 32), b = allocate(st, DT_F32, 32);
    uint64_t c = allocate(st, DT_F32, 32), d = allocate(st, DT_F32, 32);
    uint64_t norm = allocate(st, DT_F32, 2), delta = allocate(st, DT_F32, 1);
    uint64_t dq = allocate(st, DT_F32, 32), dk = allocate(st, DT_F32, 32), dv = allocate(st, DT_F32, 32);
    snprintf(cmd, sizeof(cmd), "XFORM_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 32 1 0",
             (unsigned long long)a, (unsigned long long)b, (unsigned long long)c,
             (unsigned long long)d, (unsigned long long)d, H(3), (unsigned long long)delta,
             (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
    partial_case(st, cmd, 2);
    initial_failure(st, cmd);
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 1 1 32 1 0",
             (unsigned long long)a, (unsigned long long)b, (unsigned long long)c,
             (unsigned long long)d, (unsigned long long)d, (unsigned long long)norm, (unsigned long long)delta,
             (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
    partial_case(st, cmd, 2);
    partial_case(st, cmd, 3);
    initial_failure(st, cmd);
    captured_initial_failure(st, cmd);
    CHECK(setenv("ALIEN_ML_MOCK_CUDA_FAIL_CAPTURE_NODE", "1", 1) == 0);
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    CHECK(dispatch(st, cmd) == -1 && !st->poisoned);
    CHECK(rt_cgraph_end(st, code, message, sizeof(message)) == -1 && !st->poisoned);
    CHECK(unsetenv("ALIEN_ML_MOCK_CUDA_FAIL_CAPTURE_NODE") == 0);
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 1 1 32 1 0",
             (unsigned long long)a, (unsigned long long)b, (unsigned long long)c,
             (unsigned long long)d, (unsigned long long)d, (unsigned long long)norm, (unsigned long long)delta,
             (unsigned long long)a, (unsigned long long)dk, (unsigned long long)dv);
    reject(st, "ERR_INVALID_ARG", cmd);
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 1 1 32 1 0",
             (unsigned long long)a, (unsigned long long)b, (unsigned long long)c,
             (unsigned long long)d, (unsigned long long)delta);
    captured_initial_failure(st, cmd);
    const uint64_t temps[] = {a, b, c, d, norm, delta, dq, dk, dv};
    for (unsigned i = 0; i < sizeof(temps) / sizeof(temps[0]); ++i)
        rt_free_slot_idx(st, rt_handle_slot(temps[i]));
}

/* Model a successful GEMM enqueue followed by failure to restore handle-wide math state. */
static cublasStatus_t math_restore_failure(cublasHandle_t handle, cublasMath_t mode) {
    (void)handle;
    return mode == CUBLAS_DEFAULT_MATH ? CUBLAS_STATUS_SUCCESS : 1;
}

static cublasStatus_t gemm_success(cublasHandle_t handle, cublasOperation_t ta, cublasOperation_t tb,
                                    int m, int n, int k, const float *alpha, const float *a, int lda,
                                    const float *b, int ldb, const float *beta, float *c, int ldc) {
    (void)handle; (void)ta; (void)tb; (void)m; (void)n; (void)k; (void)alpha; (void)a; (void)lda;
    (void)b; (void)ldb; (void)beta; (void)c; (void)ldc;
    return CUBLAS_STATUS_SUCCESS;
}

static void gemm_restore_case(RtState *st, const uint64_t *h) {
    char cmd[384];
    snprintf(cmd, sizeof(cmd), "XFORM_GEMM %llu %llu %llu 1 2 2 2 0 0 -1 -1 -1 -1 -1 -1 1 0",
             H(0), H(1), H(2));
    CublasApi saved = st->cublas;
    st->cublas.loaded = true;
    st->cublas.cublasSetMathMode = math_restore_failure;
    st->cublas.cublasSgemm_v2 = gemm_success;
    CHECK(dispatch(st, cmd) == -1 && strcmp(code, "ERR_CUDA") == 0 && st->poisoned);
    st->poisoned = false;
    st->cublas = saved;
}

/* Model two lanes of the online-softmax reduction with the actual PTX max
 * opcode. A NaN with no finite score in its lane used to look like an empty
 * lane, discarding even the NaN denominator in the empty-state merge. */
static bool entry_has(const char *ptx, const char *name, const char *op, const char *operand) {
    char signature[112];
    int n = snprintf(signature, sizeof(signature), ".entry %s(", name);
    if (n < 0 || (size_t)n >= sizeof(signature)) return false;
    const char *begin = strstr(ptx, signature);
    if (!begin) return false;
    const char *end = strstr(begin + strlen(signature), ".entry ");
    size_t n_op = strlen(op);
    for (const char *hit = strstr(begin, op); hit && (!end || hit < end);
         hit = strstr(hit + n_op, op)) {
        if (!operand) return true;
        const char *arg = strstr(hit + n_op, operand);
        const char *line_end = strchr(hit, '\n');
        if (arg && (!line_end || arg < line_end)) return true;
    }
    return false;
}

static void ptx_oracles(void) {
    const char *xf[] = {"alien_xf_softmax_fwd", "alien_xf_xent_fwd_bwd"};
    for (size_t i = 0; i < sizeof(xf) / sizeof(xf[0]); ++i) {
        bool propagates = entry_has(RT_CUDA_XFORM_PTX, xf[i], "max.NaN.f32", NULL);
        /* For logits [NaN, 1] and target 1, NaN must reach both merged statistics. */
        float m0 = propagates ? NAN : -INFINITY;
        float m1 = 1.0f;
        float m = propagates ? NAN : fmaxf(m0, m1);
        float s = (m0 == -INFINITY ? 0.0f : NAN * expf(m0 - m)) + expf(m1 - m);
        CHECK(isnan(m + logf(s) - 1.0f));
        CHECK(isnan(expf(1.0f - m) / s));
    }
    /* Weight zero has two meanings. The exceptional contraction skips a
     * structural -0, but must not confuse it with a valid exp underflow. */
    const char *kinds[] = {"fwd", "decode"};
    const char *types[] = {"f32", "bf16"};
    const int dims[] = {32, 64, 128};
    for (size_t k = 0; k < sizeof(kinds) / sizeof(kinds[0]); ++k) {
        for (size_t t = 0; t < sizeof(types) / sizeof(types[0]); ++t) {
            for (size_t d = 0; d < sizeof(dims) / sizeof(dims[0]); ++d) {
                char name[96];
                snprintf(name, sizeof(name), "flash_%s_%s_d%d", kinds[k], types[t], dims[d]);
                float p = entry_has(RT_CUDA_FLASH_PTX, name, "0f80000000", NULL) ? -0.0f : 0.0f;
                CHECK(entry_has(RT_CUDA_FLASH_PTX, name, "max.NaN.f32", NULL));
                CHECK((signbit(p) ? 2.0f : fmaf(p, NAN, 2.0f)) == 2.0f);
                CHECK((signbit(p) ? 3.0f : fmaf(p, INFINITY, 3.0f)) == 3.0f);
            }
        }
    }
    const char *grad[] = {"dq", "dkv"};
    for (size_t g = 0; g < sizeof(grad) / sizeof(grad[0]); ++g) {
        for (size_t t = 0; t < sizeof(types) / sizeof(types[0]); ++t) {
            for (size_t d = 0; d < sizeof(dims) / sizeof(dims[0]); ++d) {
                char name[96];
                snprintf(name, sizeof(name), "s3_flash_%s_%s_%d", grad[g], types[t], dims[d]);
                CHECK(entry_has(RT_CUDA_FLASH_PTX, name, "0f80000000", NULL));
                CHECK(entry_has(RT_CUDA_FLASH_PTX, name, "add.rn.f32", NULL));
                CHECK(!entry_has(RT_CUDA_FLASH_PTX, name, "fma.rn.f32", ", 0f00000000;"));
            }
        }
    }
    CHECK(isnan(fmaf(0.0f, NAN, 0.0f)));
    /* Fusing the two operations would round a negative underflow to the
     * excluded -0 sentinel. An independently rounded add must yield +0. */
    volatile float rounded = -0x1p-149f * 0.125f;
    CHECK(signbit(rounded) && !signbit(rounded + 0.0f));
}

/* BF16 witnesses use values whose high half is exactly representable. */
static void put_floats(RtState *st, uint64_t h, const float *x, size_t n) {
    RtSlot *s = rt_lookup_handle(st, h);
    uint16_t bf[256];
    if (s->dtype == DT_BF16) {
        if (n > sizeof(bf) / sizeof(bf[0])) { CHECK(false); return; }
        for (size_t i = 0; i < n; ++i) {
            uint32_t bits;
            memcpy(&bits, &x[i], sizeof(bits));
            bf[i] = (uint16_t)(bits >> 16);
        }
    }
    CHECK(st->cu.cuMemcpyHtoD_v2(s->dev_ptr, s->dtype == DT_BF16 ? (void *)bf : (const void *)x,
                                  n * rt_dtype_size(s->dtype)) == CUDA_SUCCESS);
}

static void read_floats(RtState *st, uint64_t h, float *x, size_t n) {
    RtSlot *s = rt_lookup_handle(st, h);
    uint16_t bf[256] = {0};
    if (s->dtype == DT_BF16 && n > sizeof(bf) / sizeof(bf[0])) { CHECK(false); return; }
    CHECK(st->cu.cuStreamSynchronize(st->cu.stream) == CUDA_SUCCESS);
    CHECK(st->cu.cuMemcpyDtoH_v2(s->dtype == DT_BF16 ? (void *)bf : (void *)x, s->dev_ptr,
                                  n * rt_dtype_size(s->dtype)) == CUDA_SUCCESS);
    if (s->dtype == DT_BF16) {
        for (size_t i = 0; i < n; ++i) {
            uint32_t bits = (uint32_t)bf[i] << 16;
            memcpy(&x[i], &bits, sizeof(bits));
        }
    }
}

static void live_xform(RtState *st) {
    enum { width = 257 };
    uint64_t h[] = {allocate(st, DT_F32, width), allocate(st, DT_F32, width),
                    allocate(st, DT_F32, 1), allocate(st, DT_I32, 1)};
    float logits[width], out[width], loss = 0.0f;
    int32_t target = 1;
    CHECK(st->cu.cuMemcpyHtoD_v2(rt_lookup_handle(st, h[3])->dev_ptr, &target, sizeof(target)) == CUDA_SUCCESS);
    for (int i = 0; i < width; ++i) logits[i] = -INFINITY;
    logits[0] = NAN;
    logits[1] = 1.0f;
    put_floats(st, h[0], logits, width);
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 1 %d 1 0 1 0 0", H(0), H(1), width);
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[1], out, width);
    CHECK(isnan(out[0]) && isnan(out[1]));
    snprintf(cmd, sizeof(cmd), "XFORM_XENT_FWD_BWD %llu %llu %llu %llu 1 %d -100 1", H(0), H(3), H(2), H(1), width);
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[2], &loss, 1);
    read_floats(st, h[1], out, width);
    CHECK(isnan(loss) && isnan(out[0]) && isnan(out[1]) && isnan(out[width - 1]));
    for (size_t i = 0; i < sizeof(h) / sizeof(h[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}

/* An excluded XForm attention row must contribute nothing, even with nonfinite V/dO. */
static void live_xform_attention(RtState *st) {
    uint64_t h[11];
    for (int i = 0; i < 10; ++i) h[i] = allocate(st, DT_F32,
                                                (i == 5 || i == 6) ? 1 : (i == 1 || i == 2) ? 64 : 32);
    h[10] = allocate(st, DT_I32, 1);
    float q[32], k[32], other[32], out[32], lse = 0.0f;
    for (int i = 0; i < 32; ++i) {
        q[i] = 0x1p70f;
        k[i] = -0x1p70f;
        other[i] = INFINITY;
    }
    put_floats(st, h[0], q, 32);
    put_floats(st, h[1], k, 32);
    put_floats(st, h[2], other, 32);
    put_floats(st, h[4], other, 32);
    char cmd[384];
    snprintf(cmd, sizeof(cmd), "XFORM_POS_SET %llu 0", H(10));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_DECODE_ATTN %llu %llu %llu %llu %llu 1 1 1 1 32 1 1",
             H(0), H(1), H(2), H(3), H(10));
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[3], out, 32);
    for (int i = 0; i < 32; ++i) CHECK(out[i] == 0.0f);
    snprintf(cmd, sizeof(cmd), "XFORM_ATTN_FWD %llu %llu %llu %llu %llu 1 1 1 32 1 0",
             H(0), H(1), H(2), H(3), H(5));
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[3], out, 32);
    read_floats(st, h[5], &lse, 1);
    CHECK(lse == -INFINITY);
    for (int i = 0; i < 32; ++i) CHECK(out[i] == 0.0f);
    snprintf(cmd, sizeof(cmd), "XFORM_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 32 1 0",
             H(0), H(1), H(2), H(3), H(4), H(5), H(6), H(7), H(8), H(9));
    CHECK(dispatch(st, cmd) == 1);
    for (int i = 7; i < 10; ++i) {
        read_floats(st, h[i], out, 32);
        for (int j = 0; j < 32; ++j) CHECK(out[j] == 0.0f);
    }
    float keys[64] = {0}, vals[64];
    for (int i = 0; i < 32; ++i) {
        keys[i] = k[i];
        vals[i] = INFINITY;
        vals[i + 32] = 2.0f;
    }
    put_floats(st, h[1], keys, 64);
    put_floats(st, h[2], vals, 64);
    snprintf(cmd, sizeof(cmd), "XFORM_POS_SET %llu 1", H(10));
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_DECODE_ATTN %llu %llu %llu %llu %llu 1 1 1 1 32 2 1",
             H(0), H(1), H(2), H(3), H(10));
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[3], out, 32);
    for (int i = 0; i < 32; ++i) CHECK(out[i] == 2.0f);
    /* A finite score of -1024 underflows, but must not masquerade as exclusion. */
    memset(keys, 0, sizeof(keys));
    keys[0] = -0x1p-60f;
    put_floats(st, h[1], keys, 64);
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[3], out, 32);
    for (int i = 0; i < 32; ++i) CHECK(isnan(out[i]));
    for (int i = 0; i < 11; ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}

static void live_flash(RtState *st, RtDtype dtype, int d) {
    uint64_t h[RT_FLASH_NSLOTS];
    for (int i = 0; i < RT_FLASH_NSLOTS; ++i) {
        bool tape = i == RT_FLASH_LSE || i == RT_FLASH_DELTA || i == RT_FLASH_NORM;
        int n = i == RT_FLASH_NORM ? 4 : (tape ? 2 : 2 * d);
        h[i] = allocate(st, tape || i >= RT_FLASH_DQ ? DT_F32 : dtype, n);
    }
    float q[256], k[256], v[256], dout[256], out[256], norm[4], lse[2];
    char fwd[384], bwd[384], decode[384];
    snprintf(fwd, sizeof(fwd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu %llu 1 1 1 2 2 %d 1 1",
             H(RT_FLASH_Q), H(RT_FLASH_K), H(RT_FLASH_V), H(RT_FLASH_O), H(RT_FLASH_LSE), H(RT_FLASH_NORM), d);
    snprintf(bwd, sizeof(bwd), "FLASH_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 2 2 %d 1 1",
             H(RT_FLASH_Q), H(RT_FLASH_K), H(RT_FLASH_V), H(RT_FLASH_O), H(RT_FLASH_DO), H(RT_FLASH_NORM),
             H(RT_FLASH_DELTA), H(RT_FLASH_DQ), H(RT_FLASH_DK), H(RT_FLASH_DV), d);

    for (int i = 0; i < 2 * d; ++i) {
        q[i] = 1.0f;
        k[i] = i < d ? 0.0f : (i == d ? NAN : INFINITY);
        v[i] = i < d ? 2.0f : (i == d ? INFINITY : NAN);
        dout[i] = 1.0f;
    }
    put_floats(st, h[RT_FLASH_Q], q, 2 * d);
    put_floats(st, h[RT_FLASH_K], k, 2 * d);
    put_floats(st, h[RT_FLASH_V], v, 2 * d);
    put_floats(st, h[RT_FLASH_DO], dout, 2 * d);
    CHECK(dispatch(st, fwd) == 1);
    read_floats(st, h[RT_FLASH_O], out, 2 * d);
    read_floats(st, h[RT_FLASH_LSE], lse, 2);
    CHECK(lse[0] == 0.0f && isnan(lse[1]));
    for (int i = 0; i < d; ++i) CHECK(out[i] == 2.0f && isnan(out[d + i]));
    CHECK(dispatch(st, bwd) == 1);
    read_floats(st, h[RT_FLASH_DQ], out, 2 * d);
    for (int i = 0; i < d; ++i) CHECK(out[i] == 0.0f);

    /* Unmasked V remains observable, even at an underflowed probability. */
    for (int i = d; i < 2 * d; ++i) k[i] = -100.0f;
    put_floats(st, h[RT_FLASH_K], k, 2 * d);
    CHECK(dispatch(st, fwd) == 1);
    read_floats(st, h[RT_FLASH_O], out, 2 * d);
    for (int i = 0; i < d; ++i) CHECK(out[i] == 2.0f && isnan(out[d + i]));

    /* In the transposed gradient, key 1 must exclude nonfinite Q/dO of row 0. */
    for (int i = 0; i < 2 * d; ++i) {
        q[i] = i < d ? NAN : 1.0f;
        k[i] = 0.0f;
        v[i] = i < d ? 2.0f : 4.0f;
        dout[i] = i < d ? INFINITY : 1.0f;
    }
    put_floats(st, h[RT_FLASH_Q], q, 2 * d);
    put_floats(st, h[RT_FLASH_K], k, 2 * d);
    put_floats(st, h[RT_FLASH_V], v, 2 * d);
    put_floats(st, h[RT_FLASH_DO], dout, 2 * d);
    CHECK(dispatch(st, fwd) == 1);
    CHECK(dispatch(st, bwd) == 1);
    read_floats(st, h[RT_FLASH_DK], out, 2 * d);
    for (int i = d; i < 2 * d; ++i) CHECK(fabsf(out[i] - d * 0.5f) < 0.01f);
    read_floats(st, h[RT_FLASH_DV], out, 2 * d);
    for (int i = d; i < 2 * d; ++i) CHECK(fabsf(out[i] - 0.5f) < 0.001f);

    /* Finite, exactly representable Q/K overflow to -Inf scores in both
     * Tensor Core and decode reductions. The empty row ignores nonfinite V. */
    for (int i = 0; i < 2 * d; ++i) {
        q[i] = 0x1p70f; k[i] = -0x1p70f;
        v[i] = i < d ? INFINITY : NAN;
    }
    put_floats(st, h[RT_FLASH_Q], q, 2 * d);
    put_floats(st, h[RT_FLASH_K], k, 2 * d);
    put_floats(st, h[RT_FLASH_V], v, 2 * d);
    CHECK(dispatch(st, fwd) == 1);
    read_floats(st, h[RT_FLASH_O], out, 2 * d);
    read_floats(st, h[RT_FLASH_LSE], lse, 2);
    read_floats(st, h[RT_FLASH_NORM], norm, 4);
    CHECK(lse[0] == -INFINITY && lse[1] == -INFINITY);
    CHECK(norm[0] == -INFINITY && norm[1] == 0.0f && norm[2] == -INFINITY && norm[3] == 0.0f);
    for (int i = 0; i < 2 * d; ++i) CHECK(out[i] == 0.0f);
    CHECK(dispatch(st, bwd) == 1);
    for (int idx = RT_FLASH_DQ; idx <= RT_FLASH_DV; ++idx) {
        read_floats(st, h[idx], out, 2 * d);
        for (int i = 0; i < 2 * d; ++i) CHECK(out[i] == 0.0f);
    }

    /* Decode requires exact-sized slots and omits the training tape. */
    uint64_t q1 = allocate(st, dtype, d), o1 = allocate(st, dtype, d), lse1 = allocate(st, DT_F32, 1);
    put_floats(st, q1, q, d);
    snprintf(decode, sizeof(decode), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 1 2 %d 1 1",
             (unsigned long long)q1, H(RT_FLASH_K), H(RT_FLASH_V), (unsigned long long)o1, (unsigned long long)lse1, d);
    CHECK(dispatch(st, decode) == 1);
    read_floats(st, o1, out, d);
    read_floats(st, lse1, lse, 1);
    CHECK(lse[0] == -INFINITY);
    for (int i = 0; i < d; ++i) CHECK(out[i] == 0.0f);
    rt_free_slot_idx(st, rt_handle_slot(q1));
    rt_free_slot_idx(st, rt_handle_slot(o1));
    rt_free_slot_idx(st, rt_handle_slot(lse1));
    for (int i = 0; i < RT_FLASH_NSLOTS; ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}

/* Exercise an interior finite tile followed by a causal tile with infinities.
 * Previously masked V became NaN even in rows before its causal position. */
static void live_flash_interior(RtState *st) {
    enum { seq = 64, d = 32, elems = seq * d };
    uint64_t h[] = {allocate(st, DT_F32, elems), allocate(st, DT_F32, elems),
                    allocate(st, DT_F32, elems), allocate(st, DT_F32, seq)};
    float values[elems] = {0};
    put_floats(st, h[0], values, elems); /* Q and K share the same zero-score matrix. */
    for (int i = 0; i < elems; ++i) values[i] = 2.0f;
    values[d * 40] = INFINITY;
    values[d * 40 + 1] = -INFINITY;
    values[d * 40 + 2] = NAN;
    put_floats(st, h[1], values, elems);
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 %d %d %d 1 1",
             H(0), H(0), H(1), H(2), H(3), seq, seq, d);
    CHECK(dispatch(st, cmd) == 1);
    read_floats(st, h[2], values, elems);
    for (int i = 0; i < elems; i += d) {
        int ordinary = 0;
        if (i / d >= 40) {
            CHECK(values[i] == INFINITY && values[i + 1] == -INFINITY && isnan(values[i + 2]));
            ordinary = 3;
        }
        for (int j = ordinary; j < d; ++j) CHECK(fabsf(values[i + j] - 2.0f) < 1e-6f);
    }
    for (size_t i = 0; i < sizeof(h) / sizeof(h[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}

/* DIST_ALLTOALLV_QUANT must honor dist_reject_capture during CUDA Graph capture. */
static void qcomms_capture_case(RtState *st, const uint64_t *h) {
    int64_t ss[1] = {16}, rs[1] = {16};
    uint64_t out_h = 0, wire_b = 0;
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    code[0] = message[0] = '\0';
    CHECK(!rt_dist_all_to_all_v_quant(st, 99, 1, h[0], RT_DIST_Q_BF16, 4, 1, ss, rs,
                                      &out_h, &wire_b, code, message, sizeof(message)));
    CHECK(strcmp(code, "ERR_CAPTURE") == 0 && strstr(message, "CUDA Graph capture") != NULL);
    CHECK(out_h == 0 && wire_b == 0 && !st->poisoned);
    CHECK(rt_cgraph_abort_capture(st));
}
#undef H

/* Counts accepted launches without entering the mock driver (the fixtures below use fake CUfunction handles). */
static CUresult guard_launch_count(CUfunction f, unsigned gx, unsigned gy, unsigned gz, unsigned bx, unsigned by,
                                   unsigned bz, unsigned smem, CUstream s, void **p, void **e) {
    (void)f; (void)gx; (void)gy; (void)gz; (void)bx; (void)by; (void)bz; (void)smem; (void)s; (void)p; (void)e;
    ++launches;
    return CUDA_SUCCESS;
}

/* Multimodal FA2 scale/alignment validation (VLM_FLASH_FWD_D80, FX_ATTN_TOK) and L3 spec record bounds. */
static void multimodal_and_spec_guard_cases(RtState *st) {
    char line[512], *toks[32], *save = NULL, pay[64];
    int n = 0;
    uint64_t q = allocate(st, DT_BF16, 1 * 2 * 16 * 128), k = allocate(st, DT_BF16, 1 * 2 * 16 * 128);
    uint64_t v = allocate(st, DT_BF16, 1 * 2 * 16 * 128), o = allocate(st, DT_BF16, 1 * 2 * 16 * 256);
    uint64_t lse = allocate(st, DT_F32, 1 * 2 * 16);
    bool saved_mock = st->cu.is_mock;
    CUfunction saved_vlm_fn = st->cu.vlm_flash_d80_fn;
    void *saved_flux = st->cu.flux;
    struct RtCublasLt *saved_lt = st->cublaslt;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.vlm_flash_d80_fn = (CUfunction)(uintptr_t)0x1234;
    RtFlxState fx;
    memset(&fx, 0, sizeof(fx));
    fx.mod = (CUmodule)(uintptr_t)0x1;
    fx.attn_fn_bm128 = (CUfunction)(uintptr_t)0x5678;
    fx.attn_fn_bm64 = (CUfunction)(uintptr_t)0x5679;
    fx.fn[RT_FLX_SOFTMAX] = (CUfunction)(uintptr_t)0x9abc;
    st->cu.flux = &fx;
    struct RtCublasLt dummy_lt;
    memset(&dummy_lt, 0, sizeof(dummy_lt));
    st->cublaslt = &dummy_lt;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.cuLaunchKernel = guard_launch_count;

    const char *bad_vlm[] = {"0.0", "-0.1118", "3.0e38", " 0.1118", "nan", "inf"};
    for (size_t i = 0; i < sizeof(bad_vlm) / sizeof(bad_vlm[0]); ++i) {
        unsigned prev = launches;
        n = 0;
        snprintf(line, sizeof(line), "REQ 1 VLM_FLASH_FWD_D80 %llu %llu %llu %llu %llu 0 1 2 2 16 16 PLACEHOLDER 0",
                 (unsigned long long)q, (unsigned long long)k, (unsigned long long)v,
                 (unsigned long long)o, (unsigned long long)lse);
        for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
        toks[14] = (char *)bad_vlm[i];
        code[0] = message[0] = pay[0] = '\0';
        CHECK(rt_cuda_vlm_try_dispatch(st, toks[2], toks, n, pay, sizeof(pay), code, message, sizeof(message)) == -1);
        CHECK(strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
    }
    const char *bad_fx[] = {"0.0", "-0.0884", "1e39", "3.0e38", "1e-46", "nan", "inf"};
    for (size_t i = 0; i < sizeof(bad_fx) / sizeof(bad_fx[0]); ++i) {
        unsigned prev = launches;
        n = 0;
        snprintf(line, sizeof(line), "REQ 1 FX_ATTN_TOK %llu %llu %llu %llu 256 2 16 %s",
                 (unsigned long long)q, (unsigned long long)k, (unsigned long long)v,
                 (unsigned long long)o, bad_fx[i]);
        for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
        code[0] = message[0] = pay[0] = '\0';
        CHECK(rt_cuda_flux_try_dispatch(st, toks[2], toks, n, pay, sizeof(pay), code, message, sizeof(message)) == -1);
        CHECK(strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
    }
    /* FX_SOFTMAX mirrors the FX_ATTN_TOK fp32 scale * log2(e) guard: bad scales reject, positive finite scale launches. */
    {
        uint64_t sm_s = allocate(st, DT_F32, 4 * 8), sm_p = allocate(st, DT_BF16, 4 * 8);
        for (size_t i = 0; i < sizeof(bad_fx) / sizeof(bad_fx[0]); ++i) {
            unsigned prev = launches;
            n = 0;
            snprintf(line, sizeof(line), "REQ 1 FX_SOFTMAX %llu %llu 4 8 %s",
                     (unsigned long long)sm_s, (unsigned long long)sm_p, bad_fx[i]);
            for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
            code[0] = message[0] = pay[0] = '\0';
            CHECK(rt_cuda_flux_try_dispatch(st, toks[2], toks, n, pay, sizeof(pay), code, message, sizeof(message)) == -1);
            CHECK(strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        {
            unsigned prev = launches;
            n = 0;
            snprintf(line, sizeof(line), "REQ 1 FX_SOFTMAX %llu %llu 4 8 0.125",
                     (unsigned long long)sm_s, (unsigned long long)sm_p);
            for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
            code[0] = message[0] = pay[0] = '\0';
            CHECK(rt_cuda_flux_try_dispatch(st, toks[2], toks, n, pay, sizeof(pay), code, message, sizeof(message)) == 1);
            CHECK(launches == prev + 1);
        }
        rt_free_slot_idx(st, rt_handle_slot(sm_s));
        rt_free_slot_idx(st, rt_handle_slot(sm_p));
    }
    /* lse and norm are written with 4-byte f32 stores: +2 B bases fail closed, +4 B bases launch. */
    {
        uint64_t nrm = allocate(st, DT_F32, 2 * 1 * 2 * 16);
        struct { uint64_t h; unsigned delta; bool ok; } al[] = {{lse, 2, false}, {nrm, 2, false}, {lse, 4, true}, {nrm, 4, true}};
        for (size_t i = 0; i < sizeof(al) / sizeof(al[0]); ++i) {
            RtSlot *s = rt_lookup_handle(st, al[i].h);
            CUdeviceptr keep = s->dev_ptr;
            unsigned prev = launches;
            s->dev_ptr += al[i].delta;
            n = 0;
            snprintf(line, sizeof(line), "REQ 1 VLM_FLASH_FWD_D80 %llu %llu %llu %llu %llu %llu 1 2 2 16 16 0.1118 0",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)lse, (unsigned long long)nrm);
            for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
            code[0] = message[0] = pay[0] = '\0';
            int rc = rt_cuda_vlm_try_dispatch(st, toks[2], toks, n, pay, sizeof(pay), code, message, sizeof(message));
            CHECK(al[i].ok ? (rc == 1 && launches == prev + 1) : (rc == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev));
            s->dev_ptr = keep;
        }
        rt_free_slot_idx(st, rt_handle_slot(nrm));
    }
    /* The real post-download record guard: 2^31 (== 2147483647.0f), fractions, p > capacity - R, tokens >= vocab. */
    {
        int cap = 128, R = 5, vocab = 128256;
        float good[6] = {(float)(cap - R), 0.0f, 1.0f, 2.0f, (float)(vocab - 1), 7.0f};
        CHECK(rt_l3t_spec_record_ok(good, R, cap, vocab));
        float bad_p[] = {2147483648.0f, -1.0f, 1.5f, (float)(cap - R + 1), NAN, INFINITY};
        for (size_t i = 0; i < sizeof(bad_p) / sizeof(bad_p[0]); ++i) {
            float rec[6] = {bad_p[i], 0.0f, 1.0f, 2.0f, 3.0f, 4.0f};
            CHECK(!rt_l3t_spec_record_ok(rec, R, cap, vocab));
        }
        float bad_t[] = {(float)vocab, 2147483648.0f, 0.5f, -1.0f, NAN};
        for (size_t i = 0; i < sizeof(bad_t) / sizeof(bad_t[0]); ++i) {
            float rec[6] = {0.0f, 0.0f, 1.0f, bad_t[i], 3.0f, 4.0f};
            CHECK(!rt_l3t_spec_record_ok(rec, R, cap, vocab));
        }
    }

    st->cu.cuLaunchKernel = saved_launch;
    st->cu.is_mock = saved_mock;
    st->cu.vlm_flash_d80_fn = saved_vlm_fn;
    st->cu.flux = saved_flux;
    st->cublaslt = saved_lt;
    rt_free_slot_idx(st, rt_handle_slot(q));
    rt_free_slot_idx(st, rt_handle_slot(k));
    rt_free_slot_idx(st, rt_handle_slot(v));
    rt_free_slot_idx(st, rt_handle_slot(o));
    rt_free_slot_idx(st, rt_handle_slot(lse));
}

static int dispatch_aux(RtState *st, const char *command, char *pay, size_t psz) {
    char line[512], *toks[32], *save = NULL;
    int n = 0;
    snprintf(line, sizeof(line), "REQ 1 %s", command);
    for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save))
        toks[n++] = p;
    code[0] = message[0] = '\0';
    if (pay && psz) pay[0] = '\0';
    if (strncmp(toks[2], "FLASH_", 6) == 0)
        return rt_cuda_flash_try_dispatch(st, toks[2], toks, n, code, message, sizeof(message));
    if (strncmp(toks[2], "MXFP4_", 6) == 0)
        return rt_cuda_mxfp4_try_dispatch(st, toks[2], toks, n, pay, psz, code, message, sizeof(message));
    if (strncmp(toks[2], "NVFP4_", 6) == 0 || strncmp(toks[2], "G4_", 3) == 0)
        return rt_cuda_nvfp4_try_dispatch(st, toks[2], toks, n, pay, psz, code, message, sizeof(message));
    return rt_cuda_8gpu_scale_try_dispatch(st, toks[2], toks, n, pay, psz, code, message, sizeof(message));
}

static CUresult mock_dev_attr_sm80(int *val, int attr, CUdevice dev) {
    (void)dev;
    if (attr == 75) { *val = 8; return CUDA_SUCCESS; }
    *val = 0;
    return CUDA_SUCCESS;
}

static void wave19_r2_audit_cases(RtState *st) {
    char cmd[512], pay[128];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_attr)(int *, int, CUdevice) = st->cu.cuDeviceGetAttribute;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuDeviceGetAttribute = mock_dev_attr_sm80;
    st->cu.cuLaunchKernel = guard_launch_count;

    /* 1. FlashAttention bwd_v2 / accum / alignment / byte-range overlap guards. */
    {
        int64_t rows = 1 * 4 * 256, nq = rows * 128, nkv = 1 * 2 * 256 * 128;
        uint64_t q = allocate(st, DT_BF16, nq), k = allocate(st, DT_BF16, nkv), v = allocate(st, DT_BF16, nkv);
        uint64_t o = allocate(st, DT_BF16, nq), o2 = allocate(st, DT_BF16, nq), g = allocate(st, DT_BF16, nq);
        uint64_t nrm = allocate(st, DT_F32, 2 * rows), dl = allocate(st, DT_F32, rows);
        uint64_t dq = allocate(st, DT_F32, nq), dk = allocate(st, DT_F32, nkv), dv = allocate(st, DT_F32, nkv);
        /* Initialize delta in BHSD layout, then verify cross-layout/shape/O/dO accum all reject. */
        snprintf(cmd, sizeof(cmd),
                 "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0",
                 (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                 (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                 (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
        CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1);
        /* Matching BHSD accum succeeds. */
        snprintf(cmd, sizeof(cmd),
                 "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 accum",
                 (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                 (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                 (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
        CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1);
        /* Cross-layout BHSD -> bshd_accum must fail closed! */
        {
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 bshd_accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        /* Re-init delta in BSHD layout: matching bshd_accum succeeds, cross-layout BHSD accum fails closed! */
        {
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 bshd",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1);
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 bshd_accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1);
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            /* Restore BHSD delta for the remaining shape/O/failure checks below. */
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1);
        }
        /* Same total rows (2*2*256 == 1*4*256) with different (B, Hq) must fail closed! */
        {
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 2 2 1 256 256 128 0.0883883476 0 accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        /* Different O buffer with same delta slot must fail closed! */
        {
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o2,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        /* Misaligned q (+2 B) and dk (+4 B) must fail closed before launching bwd_v2 / prep! */
        {
            RtSlot *sq = rt_lookup_handle(st, q);
            CUdeviceptr keep = sq->dev_ptr;
            unsigned prev = launches;
            sq->dev_ptr += 2;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sq->dev_ptr = keep;
        }
        /* Distinct slots with overlapping dev_ptr ranges must fail closed! */
        {
            RtSlot *sdk = rt_lookup_handle(st, dk), *sdv = rt_lookup_handle(st, dv);
            CUdeviceptr keep = sdv->dev_ptr;
            unsigned prev = launches;
            sdv->dev_ptr = sdk->dev_ptr + 16;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sdv->dev_ptr = keep;
        }
        /* Failed non-accum backward must clear flash_delta_ready so subsequent accum rejects! */
        {
            st->cu.cuLaunchKernel = launch_probe;
            fail_on = launches + 1;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1);
            fail_on = 0;
            st->poisoned = false;
            st->cu.cuLaunchKernel = guard_launch_count;
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 128 0.0883883476 0 accum",
                     (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                     (unsigned long long)g, (unsigned long long)nrm, (unsigned long long)dl,
                     (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        uint64_t fhs[] = {q, k, v, o, o2, g, nrm, dl, dq, dk, dv};
        for (size_t i = 0; i < sizeof(fhs) / sizeof(fhs[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(fhs[i]));
    }

    /* 2. 8-GPU scale partial overlap & alignment guards (SCALE8_ADD_INPLACE / RING_ATTN_*). */
    {
        uint64_t a = allocate(st, DT_F32, 64), b = allocate(st, DT_F32, 64);
        uint64_t la = allocate(st, DT_F32, 16), lb = allocate(st, DT_F32, 16), ob = allocate(st, DT_BF16, 64);
        uint64_t nrm = allocate(st, DT_F32, 32);
        RtSlot *sa = rt_lookup_handle(st, a), *sb = rt_lookup_handle(st, b);
        RtSlot *sla = rt_lookup_handle(st, la), *snrm = rt_lookup_handle(st, nrm);
        /* Partial byte-range overlap on SCALE8_ADD_INPLACE must fail closed! */
        {
            CUdeviceptr keep = sb->dev_ptr;
            unsigned prev = launches;
            sb->dev_ptr = sa->dev_ptr + 16;
            snprintf(cmd, sizeof(cmd), "SCALE8_ADD_INPLACE %llu %llu 16",
                     (unsigned long long)a, (unsigned long long)b);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sb->dev_ptr = keep;
        }
        /* Misaligned F32 pointer (+2 B) on SCALE8_ADD_INPLACE must fail closed! */
        {
            CUdeviceptr keep = sb->dev_ptr;
            unsigned prev = launches;
            sb->dev_ptr += 2;
            snprintf(cmd, sizeof(cmd), "SCALE8_ADD_INPLACE %llu %llu 16",
                     (unsigned long long)a, (unsigned long long)b);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sb->dev_ptr = keep;
        }
        /* Distinct-slot dev_ptr overlap on RING_ATTN_MERGE must fail closed! */
        {
            RtSlot *sob = rt_lookup_handle(st, ob);
            CUdeviceptr keep = sob->dev_ptr;
            unsigned prev = launches;
            sob->dev_ptr = sa->dev_ptr + 8;
            snprintf(cmd, sizeof(cmd), "RING_ATTN_MERGE %llu %llu %llu %llu 16 4",
                     (unsigned long long)a, (unsigned long long)la, (unsigned long long)ob, (unsigned long long)lb);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sob->dev_ptr = keep;
        }
        /* Misaligned norm (+4 B, non-8B aligned for st.global.v2.f32) on RING_ATTN_LSE_TO_NORM must fail closed! */
        {
            CUdeviceptr keep = snrm->dev_ptr;
            unsigned prev = launches;
            snrm->dev_ptr += 4;
            snprintf(cmd, sizeof(cmd), "RING_ATTN_LSE_TO_NORM %llu %llu 16 1",
                     (unsigned long long)la, (unsigned long long)nrm);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            snrm->dev_ptr = keep;
        }
        /* Distinct-slot dev_ptr overlap on RING_ATTN_LSE_TO_NORM must fail closed! */
        {
            CUdeviceptr keep = snrm->dev_ptr;
            unsigned prev = launches;
            snrm->dev_ptr = sla->dev_ptr + 8;
            snprintf(cmd, sizeof(cmd), "RING_ATTN_LSE_TO_NORM %llu %llu 16 1",
                     (unsigned long long)la, (unsigned long long)nrm);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            snrm->dev_ptr = keep;
        }
        /* Misaligned (+2 B) and distinct-slot overlap on RING_ATTN_SLICE_SEQ must fail closed! */
        {
            CUdeviceptr keep = sb->dev_ptr;
            unsigned prev = launches;
            sb->dev_ptr += 2;
            snprintf(cmd, sizeof(cmd), "RING_ATTN_SLICE_SEQ %llu %llu 1 4 4 0 0 4 4",
                     (unsigned long long)a, (unsigned long long)b);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sb->dev_ptr = sa->dev_ptr + 16;
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sb->dev_ptr = keep;
        }
        uint64_t shs[] = {a, b, la, lb, ob, nrm};
        for (size_t i = 0; i < sizeof(shs) / sizeof(shs[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(shs[i]));
    }

    /* 3. MXFP4 D=64 sink decode 4B alignment, add_rmsnorm h/w overlap, and route logits alignment guards. */
    {
        uint64_t q = allocate(st, DT_BF16, 64), kc = allocate(st, DT_BF16, 4 * 64), vc = allocate(st, DT_BF16, 4 * 64);
        uint64_t sk = allocate(st, DT_BF16, 1), sl = allocate(st, DT_I32, 1), out = allocate(st, DT_BF16, 64);
        /* D=64 fast path uses u32 loads/stores: +2 B q or out must fail closed; +4 B succeeds. */
        {
            RtSlot *sq = rt_lookup_handle(st, q), *so = rt_lookup_handle(st, out);
            CUdeviceptr kq = sq->dev_ptr, ko = so->dev_ptr;
            unsigned prev = launches;
            sq->dev_ptr += 2;
            snprintf(cmd, sizeof(cmd), "MXFP4_SINK_ATTN_DECODE %llu %llu %llu %llu %llu %llu 0 0 1 4 1 1 64 0 1",
                     (unsigned long long)q, (unsigned long long)kc, (unsigned long long)vc,
                     (unsigned long long)sk, (unsigned long long)sl, (unsigned long long)out);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sq->dev_ptr = kq;
            so->dev_ptr += 2;
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            so->dev_ptr = ko + 4;
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1 && launches == prev + 1);
            so->dev_ptr = ko;
        }
        /* MXFP4_ADD_RMSNORM with delta != 0 and h overlapping w must fail closed! */
        {
            uint64_t h = allocate(st, DT_BF16, 64), dlt = allocate(st, DT_BF16, 64);
            uint64_t w = allocate(st, DT_BF16, 64), y = allocate(st, DT_BF16, 64);
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd), "MXFP4_ADD_RMSNORM %llu %llu %llu %llu 1 64 1e-5",
                     (unsigned long long)h, (unsigned long long)dlt, (unsigned long long)h, (unsigned long long)y);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            snprintf(cmd, sizeof(cmd), "MXFP4_ADD_RMSNORM %llu %llu %llu %llu 1 64 1e-5",
                     (unsigned long long)h, (unsigned long long)dlt, (unsigned long long)w, (unsigned long long)y);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == 1 && launches == prev + 1);
            uint64_t rhs[] = {h, dlt, w, y};
            for (size_t i = 0; i < 4; ++i) rt_free_slot_idx(st, rt_handle_slot(rhs[i]));
        }
        /* MXFP4_MOE_ROUTE_GROUP with +2 B misaligned F32 logits must fail closed! */
        {
            uint64_t lg = allocate(st, DT_F32, 4), tke = allocate(st, DT_I32, 2), tkw = allocate(st, DT_F32, 2);
            uint64_t tids = allocate(st, DT_I32, 2), sids = allocate(st, DT_I32, 2), wts = allocate(st, DT_F32, 2);
            uint64_t texp = allocate(st, DT_I32, 2), tst = allocate(st, DT_I32, 2), tcnt = allocate(st, DT_I32, 2);
            uint64_t nt = allocate(st, DT_I32, 1);
            RtSlot *slg = rt_lookup_handle(st, lg);
            CUdeviceptr keep = slg->dev_ptr;
            unsigned prev = launches;
            slg->dev_ptr += 2;
            snprintf(cmd, sizeof(cmd), "MXFP4_MOE_ROUTE_GROUP %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 4",
                     (unsigned long long)lg, (unsigned long long)tke, (unsigned long long)tkw,
                     (unsigned long long)tids, (unsigned long long)sids, (unsigned long long)wts,
                     (unsigned long long)texp, (unsigned long long)tst, (unsigned long long)tcnt,
                     (unsigned long long)nt);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            slg->dev_ptr = keep;
            uint64_t mhs[] = {lg, tke, tkw, tids, sids, wts, texp, tst, tcnt, nt};
            for (size_t i = 0; i < 10; ++i) rt_free_slot_idx(st, rt_handle_slot(mhs[i]));
        }
        uint64_t dhs[] = {q, kc, vc, sk, sl, out};
        for (size_t i = 0; i < 6; ++i) rt_free_slot_idx(st, rt_handle_slot(dhs[i]));
    }

    /* 4. NVFP4 / Gemma-4 float narrowing, alignment, and overlap guards. */
    {
        uint64_t qkv = allocate(st, DT_BF16, 768), qo = allocate(st, DT_BF16, 256);
        uint64_t qn = allocate(st, DT_BF16, 256), kn = allocate(st, DT_BF16, 256);
        uint64_t ct = allocate(st, DT_BF16, 4 * 256), st_t = allocate(st, DT_BF16, 4 * 256);
        uint64_t kc = allocate(st, DT_BF16, 4 * 256), vc = allocate(st, DT_BF16, 4 * 256);
        uint64_t ao = allocate(st, DT_BF16, 256), pb = allocate(st, DT_I32, 1);
        /* eps = 1e-100 underflows to 0.0f -> must reject! */
        {
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd),
                     "G4_QK_NORM_ROPE_KV %llu %llu %llu %llu %llu %llu %llu %llu 0 1 1 1 1 256 0 256 512 768 4 0 1e-100",
                     (unsigned long long)qkv, (unsigned long long)qo, (unsigned long long)qn, (unsigned long long)kn,
                     (unsigned long long)ct, (unsigned long long)st_t, (unsigned long long)kc, (unsigned long long)vc);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        /* +1 B misaligned cos_tab must reject! */
        {
            RtSlot *sct = rt_lookup_handle(st, ct);
            CUdeviceptr keep = sct->dev_ptr;
            unsigned prev = launches;
            sct->dev_ptr += 1;
            snprintf(cmd, sizeof(cmd),
                     "G4_QK_NORM_ROPE_KV %llu %llu %llu %llu %llu %llu %llu %llu 0 1 1 1 1 256 0 256 512 768 4 0 1e-6",
                     (unsigned long long)qkv, (unsigned long long)qo, (unsigned long long)qn, (unsigned long long)kn,
                     (unsigned long long)ct, (unsigned long long)st_t, (unsigned long long)kc, (unsigned long long)vc);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            sct->dev_ptr = keep;
        }
        /* scale = 1e300 overflows to +inf in float on G4_ATTN_PREFILL and G4_ATTN_DECODE -> must reject! */
        {
            unsigned prev = launches;
            snprintf(cmd, sizeof(cmd), "G4_ATTN_PREFILL %llu %llu %llu %llu 1 1 1 1 256 4 0 0 1e300",
                     (unsigned long long)qo, (unsigned long long)kc, (unsigned long long)vc, (unsigned long long)ao);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            snprintf(cmd, sizeof(cmd), "G4_ATTN_DECODE %llu %llu %llu %llu 0 0 %llu 1 1 1 256 4 0 0 1 1e300",
                     (unsigned long long)qo, (unsigned long long)kc, (unsigned long long)vc,
                     (unsigned long long)pb, (unsigned long long)ao);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
        }
        /* Odd H=7 G4_EMBED_SCALE with +1 B misaligned emb must reject! */
        {
            uint64_t emb = allocate(st, DT_BF16, 14), out = allocate(st, DT_BF16, 7);
            RtSlot *se = rt_lookup_handle(st, emb);
            CUdeviceptr keep = se->dev_ptr;
            unsigned prev = launches;
            se->dev_ptr += 1;
            snprintf(cmd, sizeof(cmd), "G4_EMBED_SCALE %llu %llu %llu 1 7 1.0",
                     (unsigned long long)pb, (unsigned long long)emb, (unsigned long long)out);
            CHECK(dispatch_aux(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev);
            se->dev_ptr = keep;
            rt_free_slot_idx(st, rt_handle_slot(emb));
            rt_free_slot_idx(st, rt_handle_slot(out));
        }
        /* rt_nvfp4_overlap must return true for a == b even when nbytes/alloc_bytes are 0. */
        {
            RtSlot z;
            memset(&z, 0, sizeof(z));
            z.dtype = DT_BF16;
            z.numel = 8;
            z.dev_ptr = 0x1000;
            CHECK(rt_nvfp4_overlap(&z, &z));
        }
        uint64_t ghs[] = {qkv, qo, qn, kn, ct, st_t, kc, vc, ao, pb};
        for (size_t i = 0; i < 10; ++i) rt_free_slot_idx(st, rt_handle_slot(ghs[i]));
    }

    rt_cuda_mxfp4_shutdown(st);
    rt_scale8_shutdown(st);
    st->cu.cuLaunchKernel = saved_launch;
    st->cu.cuDeviceGetAttribute = saved_attr;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}

/* R575 pins: per-role vector alignment on every FlashAttention verb, single-field accum delta metadata, exact
 * adjacency acceptance, RING_ATTN_* alignment/aliasing per operand, and the MXFP4/NVFP4 edge cases that the
 * wave19_r2 cases left unpinned. The guard_launch_count hook never enters the mock driver, so aliased views are
 * only ever validated, never dereferenced. */
static int r575_rej(RtState *st, const char *cmd) {
    char pay[128];
    unsigned prev = launches;
    int rc = dispatch_aux(st, cmd, pay, sizeof(pay));
    return rc == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev && !st->poisoned;
}

static int r575_acc(RtState *st, const char *cmd, unsigned want_launches) {
    char pay[128];
    unsigned prev = launches;
    int rc = dispatch_aux(st, cmd, pay, sizeof(pay));
    return rc == 1 && launches == prev + want_launches;
}

#define R575_TB(buf, H, b, hq, hkv, sq, sk, d, tail) \
    snprintf(buf, sizeof(buf), "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %d %d %d %d %d %d 0.125 0%s", \
             (unsigned long long)H[0], (unsigned long long)H[1], (unsigned long long)H[2], (unsigned long long)H[3], \
             (unsigned long long)H[4], (unsigned long long)H[5], (unsigned long long)H[6], (unsigned long long)H[7], \
             (unsigned long long)H[8], (unsigned long long)H[9], b, hq, hkv, sq, sk, d, tail)

static void r575_pin_cases(RtState *st) {
    char cmd[640];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_attr)(int *, int, CUdevice) = st->cu.cuDeviceGetAttribute;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuDeviceGetAttribute = mock_dev_attr_sm80;
    st->cu.cuLaunchKernel = guard_launch_count;

    /* 1. BF16 training: every 16-byte role refuses an element-aligned but not 16-byte-aligned view. */
    int64_t rows = 1 * 4 * 256, nq = rows * 64, nkv = 1 * 2 * 256 * 64;
    uint64_t T[10] = {allocate(st, DT_BF16, nq), allocate(st, DT_BF16, nkv), allocate(st, DT_BF16, nkv),
                      allocate(st, DT_BF16, nq), allocate(st, DT_BF16, nq), allocate(st, DT_F32, 2 * rows),
                      allocate(st, DT_F32, rows), allocate(st, DT_F32, nq), allocate(st, DT_F32, nkv),
                      allocate(st, DT_F32, nkv)};
    R575_TB(cmd, T, 1, 4, 2, 256, 256, 64, "");
    CHECK(r575_acc(st, cmd, 2));
    {
        const int roles[] = {1, 2, 3, 4, 7, 8, 9};   /* K V O dO dQ dK dV */
        const int shift[] = {2, 2, 2, 2, 4, 8, 4};
        for (size_t i = 0; i < sizeof(roles) / sizeof(roles[0]); ++i) {
            RtSlot *sl = rt_lookup_handle(st, T[roles[i]]);
            CUdeviceptr keep = sl->dev_ptr;
            sl->dev_ptr += (CUdeviceptr)shift[i];
            CHECK(r575_rej(st, cmd));
            sl->dev_ptr = keep;
        }
    }
    /* 2. accum delta metadata, one field at a time (aliased views keep every other field equal). */
    {
        uint64_t g2 = allocate(st, DT_BF16, nq);
        R575_TB(cmd, T, 1, 4, 2, 256, 256, 64, "");
        CHECK(r575_acc(st, cmd, 2));
        uint64_t A[10];
        memcpy(A, T, sizeof(A));
        A[4] = g2;                                   /* dO only */
        R575_TB(cmd, A, 1, 4, 2, 256, 256, 64, " accum");
        CHECK(r575_rej(st, cmd));
        /* Sq only: the delta slot keeps its buffer but is re-sized like a DLPack rebind; Sq=128 views of the
         * recorded Q/O/dO/norm/dQ buffers keep layout, dtype, B, Hq and the O/dO pointers equal. */
        int64_t rows2 = 1 * 4 * 128, nq2 = rows2 * 64;
        uint64_t B[10];
        memcpy(B, T, sizeof(B));
        B[0] = allocate(st, DT_BF16, nq2); B[3] = allocate(st, DT_BF16, nq2); B[4] = allocate(st, DT_BF16, nq2);
        B[5] = allocate(st, DT_F32, 2 * rows2); B[7] = allocate(st, DT_F32, nq2);
        CUdeviceptr keepb[10];
        const int al[] = {0, 3, 4, 5, 7};
        for (size_t i = 0; i < 5; ++i) {
            RtSlot *v = rt_lookup_handle(st, B[al[i]]);
            keepb[al[i]] = v->dev_ptr;
            v->dev_ptr = rt_lookup_handle(st, T[al[i]])->dev_ptr;
        }
        RtSlot *dlt = rt_lookup_handle(st, T[6]);
        int64_t dl_numel = dlt->numel;
        size_t dl_nbytes = dlt->nbytes;
        dlt->numel = rows2;
        dlt->nbytes = (size_t)rows2 * 4u;
        R575_TB(cmd, B, 1, 4, 2, 128, 256, 64, " accum");
        CHECK(r575_rej(st, cmd));
        dlt->flash_delta_sq = 128;                   /* positive control: the same call passes once Sq matches */
        CHECK(r575_acc(st, cmd, 1));
        dlt->flash_delta_ready = 0;
        dlt->numel = dl_numel;
        dlt->nbytes = dl_nbytes;
        for (size_t i = 0; i < 5; ++i) rt_lookup_handle(st, B[al[i]])->dev_ptr = keepb[al[i]];
        for (size_t i = 0; i < 5; ++i) rt_free_slot_idx(st, rt_handle_slot(B[al[i]]));
        rt_free_slot_idx(st, rt_handle_slot(g2));
    }
    /* dtype only: an IEEE (f32) backward records delta; a BF16 accum over views aliased onto its O/dO must refuse */
    {
        uint64_t I[10] = {allocate(st, DT_F32, nq), allocate(st, DT_F32, nkv), allocate(st, DT_F32, nkv),
                          allocate(st, DT_F32, nq), allocate(st, DT_F32, nq), T[5], T[6], T[7],
                          allocate(st, DT_F32, nkv), allocate(st, DT_F32, nkv)};
        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_IEEE_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 64 0.125 0",
                 (unsigned long long)I[0], (unsigned long long)I[1], (unsigned long long)I[2], (unsigned long long)I[3],
                 (unsigned long long)I[4], (unsigned long long)I[5], (unsigned long long)I[6], (unsigned long long)I[7],
                 (unsigned long long)I[8], (unsigned long long)I[9]);
        CHECK(r575_acc(st, cmd, 2));
        RtSlot *so = rt_lookup_handle(st, T[3]), *sg = rt_lookup_handle(st, T[4]);
        CUdeviceptr ko = so->dev_ptr, kg = sg->dev_ptr;
        so->dev_ptr = rt_lookup_handle(st, I[3])->dev_ptr;
        sg->dev_ptr = rt_lookup_handle(st, I[4])->dev_ptr;
        R575_TB(cmd, T, 1, 4, 2, 256, 256, 64, " accum");
        CHECK(r575_rej(st, cmd));
        rt_lookup_handle(st, T[6])->flash_delta_dtype = DT_BF16;   /* positive control: only dtype differed */
        CHECK(r575_acc(st, cmd, 1));
        rt_lookup_handle(st, T[6])->flash_delta_ready = 0;
        so->dev_ptr = ko; sg->dev_ptr = kg;
        const int fr[] = {0, 1, 2, 3, 4, 8, 9};
        for (size_t i = 0; i < 7; ++i) rt_free_slot_idx(st, rt_handle_slot(I[fr[i]]));
    }
    /* FLASH_ATTN_BWD (bf16 BHSD) records a reusable delta; a failed one clears it */
    {
        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 64 0.125 0",
                 (unsigned long long)T[0], (unsigned long long)T[1], (unsigned long long)T[2], (unsigned long long)T[3],
                 (unsigned long long)T[4], (unsigned long long)T[5], (unsigned long long)T[6], (unsigned long long)T[7],
                 (unsigned long long)T[8], (unsigned long long)T[9]);
        char acc[640];
        R575_TB(acc, T, 1, 4, 2, 256, 256, 64, " accum");
        CHECK(r575_acc(st, cmd, 3));
        CHECK(r575_acc(st, acc, 1));
        st->cu.cuLaunchKernel = launch_probe;
        fail_on = launches + 2;                      /* delta succeeds, dQ fails */
        CHECK(dispatch_aux(st, cmd, NULL, 0) == -1);
        fail_on = 0;
        st->poisoned = false;
        st->cu.cuLaunchKernel = guard_launch_count;
        CHECK(r575_rej(st, acc));
    }
    /* 3. exact adjacency is not aliasing: dQ|dK|dV packed back to back in one buffer (DLPack-style views) */
    {
        uint64_t big = allocate(st, DT_F32, nq + 2 * nkv);
        RtSlot *sb = rt_lookup_handle(st, big), *v7 = rt_lookup_handle(st, T[7]);
        RtSlot *v8 = rt_lookup_handle(st, T[8]), *v9 = rt_lookup_handle(st, T[9]);
        CUdeviceptr k7 = v7->dev_ptr, k8 = v8->dev_ptr, k9 = v9->dev_ptr;
        size_t a7 = v7->alloc_bytes, a8 = v8->alloc_bytes, a9 = v9->alloc_bytes;
        v7->alloc_bytes = v8->alloc_bytes = v9->alloc_bytes = 0;
        v7->dev_ptr = sb->dev_ptr;
        v8->dev_ptr = v7->dev_ptr + (CUdeviceptr)(nq * 4);
        v9->dev_ptr = v8->dev_ptr + (CUdeviceptr)(nkv * 4);
        R575_TB(cmd, T, 1, 4, 2, 256, 256, 64, "");
        CHECK(r575_acc(st, cmd, 2));
        v9->dev_ptr -= 16;
        CHECK(r575_rej(st, cmd));
        v7->dev_ptr = k7; v8->dev_ptr = k8; v9->dev_ptr = k9;
        v7->alloc_bytes = a7; v8->alloc_bytes = a8; v9->alloc_bytes = a9;
        rt_free_slot_idx(st, rt_handle_slot(big));
    }
    for (size_t i = 0; i < 10; ++i) rt_free_slot_idx(st, rt_handle_slot(T[i]));

    /* 4. RING_ATTN_MERGE / LSE_TO_NORM / SLICE_SEQ: alignment and aliasing of every operand; adjacency accepted. */
    {
        uint64_t oa = allocate(st, DT_F32, 64), la = allocate(st, DT_F32, 16), ob = allocate(st, DT_BF16, 64);
        uint64_t lb = allocate(st, DT_F32, 16), obf = allocate(st, DT_F32, 64), nrm = allocate(st, DT_F32, 32);
        uint64_t mh[4] = {oa, la, ob, lb};
        snprintf(cmd, sizeof(cmd), "RING_ATTN_MERGE %llu %llu %llu %llu 16 4", (unsigned long long)oa,
                 (unsigned long long)la, (unsigned long long)ob, (unsigned long long)lb);
        CHECK(r575_acc(st, cmd, 1));
        const int sh[4] = {2, 2, 1, 2};
        for (int i = 0; i < 4; ++i) {
            RtSlot *v = rt_lookup_handle(st, mh[i]);
            CUdeviceptr keep = v->dev_ptr;
            v->dev_ptr += (CUdeviceptr)sh[i];
            CHECK(r575_rej(st, cmd));
            v->dev_ptr = keep;
        }
        const int pr[4][2] = {{0, 1}, {0, 3}, {1, 2}, {1, 3}};   /* (oa,la) (oa,lb) (la,ob) (la,lb) */
        for (int i = 0; i < 4; ++i) {
            RtSlot *x = rt_lookup_handle(st, mh[pr[i][0]]), *y = rt_lookup_handle(st, mh[pr[i][1]]);
            CUdeviceptr keep = y->dev_ptr;
            y->dev_ptr = x->dev_ptr + 4;
            CHECK(r575_rej(st, cmd));
            y->dev_ptr = keep;
        }
        snprintf(cmd, sizeof(cmd), "RING_ATTN_MERGE %llu %llu %llu %llu 16 4", (unsigned long long)oa,
                 (unsigned long long)la, (unsigned long long)obf, (unsigned long long)lb);
        RtSlot *vf = rt_lookup_handle(st, obf);
        CUdeviceptr kf = vf->dev_ptr;
        vf->dev_ptr += 2;                            /* f32 o_blk needs 4 bytes */
        CHECK(r575_rej(st, cmd));
        vf->dev_ptr = kf;
        RtSlot *vl = rt_lookup_handle(st, la);
        CUdeviceptr kl = vl->dev_ptr;
        vl->dev_ptr += 2;
        snprintf(cmd, sizeof(cmd), "RING_ATTN_LSE_TO_NORM %llu %llu 16 1", (unsigned long long)la, (unsigned long long)nrm);
        CHECK(r575_rej(st, cmd));
        vl->dev_ptr = kl;
        RtSlot *va = rt_lookup_handle(st, oa), *vb = rt_lookup_handle(st, obf);
        CUdeviceptr ka = va->dev_ptr, kb = vb->dev_ptr;
        size_t aa = va->alloc_bytes, ab = vb->alloc_bytes;
        va->dev_ptr += 2;
        snprintf(cmd, sizeof(cmd), "RING_ATTN_SLICE_SEQ %llu %llu 1 4 4 0 0 4 4", (unsigned long long)oa, (unsigned long long)obf);
        CHECK(r575_rej(st, cmd));                    /* misaligned source */
        va->dev_ptr = ka;
        va->alloc_bytes = vb->alloc_bytes = 0;
        vb->dev_ptr = va->dev_ptr + 64 * 4;          /* exactly adjacent: accepted */
        CHECK(r575_acc(st, cmd, 1));
        snprintf(cmd, sizeof(cmd), "SCALE8_ADD_INPLACE %llu %llu 64", (unsigned long long)oa, (unsigned long long)obf);
        CHECK(r575_acc(st, cmd, 1));
        vb->dev_ptr = kb; va->alloc_bytes = aa; vb->alloc_bytes = ab;
        uint64_t hs[] = {oa, la, ob, lb, obf, nrm};
        for (size_t i = 0; i < 6; ++i) rt_free_slot_idx(st, rt_handle_slot(hs[i]));
    }

    /* 5. MXFP4: the 4-byte q/out rule is D == 64 only; h may alias w when there is no delta. */
    {
        uint64_t q = allocate(st, DT_BF16, 128), kc = allocate(st, DT_BF16, 4 * 128), vc = allocate(st, DT_BF16, 4 * 128);
        uint64_t sk = allocate(st, DT_BF16, 1), sl = allocate(st, DT_I32, 1), out = allocate(st, DT_BF16, 128);
        RtSlot *sq = rt_lookup_handle(st, q);
        CUdeviceptr kq = sq->dev_ptr;
        sq->dev_ptr += 2;
        snprintf(cmd, sizeof(cmd), "MXFP4_SINK_ATTN_DECODE %llu %llu %llu %llu %llu %llu 0 0 1 4 1 1 128 0 1",
                 (unsigned long long)q, (unsigned long long)kc, (unsigned long long)vc, (unsigned long long)sk,
                 (unsigned long long)sl, (unsigned long long)out);
        CHECK(r575_acc(st, cmd, 1));
        sq->dev_ptr = kq;
        uint64_t h = allocate(st, DT_BF16, 64), y = allocate(st, DT_BF16, 64);
        snprintf(cmd, sizeof(cmd), "MXFP4_ADD_RMSNORM %llu 0 %llu %llu 1 64 1e-5",
                 (unsigned long long)h, (unsigned long long)h, (unsigned long long)y);
        CHECK(r575_acc(st, cmd, 1));
        uint64_t hs[] = {q, kc, vc, sk, sl, out, h, y};
        for (size_t i = 0; i < 8; ++i) rt_free_slot_idx(st, rt_handle_slot(hs[i]));
    }

    /* 6. Gemma-4: a finite double eps that overflows f32, and a misaligned sin table. */
    {
        uint64_t qkv = allocate(st, DT_BF16, 768), qo = allocate(st, DT_BF16, 256);
        uint64_t qn = allocate(st, DT_BF16, 256), kn = allocate(st, DT_BF16, 256);
        uint64_t ct = allocate(st, DT_BF16, 4 * 256), stt = allocate(st, DT_BF16, 4 * 256);
        uint64_t kc = allocate(st, DT_BF16, 4 * 256), vc = allocate(st, DT_BF16, 4 * 256);
        const char *fmt = "G4_QK_NORM_ROPE_KV %llu %llu %llu %llu %llu %llu %llu %llu 0 1 1 1 1 256 0 256 512 768 4 0 %s";
        snprintf(cmd, sizeof(cmd), fmt, (unsigned long long)qkv, (unsigned long long)qo, (unsigned long long)qn,
                 (unsigned long long)kn, (unsigned long long)ct, (unsigned long long)stt, (unsigned long long)kc,
                 (unsigned long long)vc, "1e39");
        CHECK(r575_rej(st, cmd));
        snprintf(cmd, sizeof(cmd), fmt, (unsigned long long)qkv, (unsigned long long)qo, (unsigned long long)qn,
                 (unsigned long long)kn, (unsigned long long)ct, (unsigned long long)stt, (unsigned long long)kc,
                 (unsigned long long)vc, "1e-40");
        CHECK(r575_acc(st, cmd, 1));                 /* subnormal f32 eps: IEEE sqrt.rn/rcp.rn stay finite */
        RtSlot *ss = rt_lookup_handle(st, stt);
        CUdeviceptr ks = ss->dev_ptr;
        ss->dev_ptr += 1;
        snprintf(cmd, sizeof(cmd), fmt, (unsigned long long)qkv, (unsigned long long)qo, (unsigned long long)qn,
                 (unsigned long long)kn, (unsigned long long)ct, (unsigned long long)stt, (unsigned long long)kc,
                 (unsigned long long)vc, "1e-6");
        CHECK(r575_rej(st, cmd));
        ss->dev_ptr = ks;
        uint64_t hs[] = {qkv, qo, qn, kn, ct, stt, kc, vc};
        for (size_t i = 0; i < 8; ++i) rt_free_slot_idx(st, rt_handle_slot(hs[i]));
    }

    rt_cuda_mxfp4_shutdown(st);
    rt_scale8_shutdown(st);
    st->cu.cuLaunchKernel = saved_launch;
    st->cu.cuDeviceGetAttribute = saved_attr;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}
#undef R575_TB

/* R575 pins that need the MED-1 (per-verb vector alignment) and LOW-2 (delta self pointer, forward clears) fixes. */
#define R575_TB2(buf, H, tail) \
    snprintf(buf, sizeof(buf), "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 4 2 256 256 64 0.125 0%s", \
             (unsigned long long)H[0], (unsigned long long)H[1], (unsigned long long)H[2], (unsigned long long)H[3], \
             (unsigned long long)H[4], (unsigned long long)H[5], (unsigned long long)H[6], (unsigned long long)H[7], \
             (unsigned long long)H[8], (unsigned long long)H[9], tail)
static void r575_fix_pin_cases(RtState *st) {
    char cmd[640];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_attr)(int *, int, CUdevice) = st->cu.cuDeviceGetAttribute;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuDeviceGetAttribute = mock_dev_attr_sm80;
    st->cu.cuLaunchKernel = guard_launch_count;
    /* MED-1: FLASH_ATTN_FWD/BWD/IEEE kernels issue cp.async 16 / v4 / v2 accesses on these roles. */
    for (int t = 0; t < 2; ++t) {
        RtDtype dt = t ? DT_BF16 : DT_F32;
        int64_t nq = 1 * 2 * 64 * 64, rows = 1 * 2 * 64;
        uint64_t h[11] = {allocate(st, dt, nq), allocate(st, dt, nq), allocate(st, dt, nq), allocate(st, dt, nq),
                          allocate(st, dt, nq), allocate(st, DT_F32, 2 * rows), allocate(st, DT_F32, rows),
                          allocate(st, DT_F32, nq), allocate(st, DT_F32, nq), allocate(st, DT_F32, nq),
                          allocate(st, DT_F32, rows)};
        char fwd[640], bwd[640];
        snprintf(fwd, sizeof(fwd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 2 2 64 64 64 0.125 0",
                 (unsigned long long)h[0], (unsigned long long)h[1], (unsigned long long)h[2],
                 (unsigned long long)h[3], (unsigned long long)h[10]);
        snprintf(bwd, sizeof(bwd), "%s %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 2 2 64 64 64 0.125 0",
                 t ? "FLASH_ATTN_BWD" : "FLASH_ATTN_IEEE_BWD",
                 (unsigned long long)h[0], (unsigned long long)h[1], (unsigned long long)h[2], (unsigned long long)h[3],
                 (unsigned long long)h[4], (unsigned long long)h[5], (unsigned long long)h[6], (unsigned long long)h[7],
                 (unsigned long long)h[8], (unsigned long long)h[9]);
        CHECK(r575_acc(st, fwd, 1));
        CHECK(r575_acc(st, bwd, t ? 3 : 2));
        const int fr[] = {0, 1, 2, 3};               /* Q K V O on the forward */
        const int fs[] = {t ? 2 : 4, t ? 8 : 4, t ? 2 : 4, t ? 2 : 4};
        for (int i = 0; i < 4; ++i) {
            if (t && i == 3) continue;               /* bf16 O is stored as bf16x2: 4-byte views stay valid */
            RtSlot *v = rt_lookup_handle(st, h[fr[i]]);
            CUdeviceptr keep = v->dev_ptr;
            v->dev_ptr += (CUdeviceptr)fs[i];
            CHECK(r575_rej(st, fwd));
            v->dev_ptr = keep;
        }
        RtSlot *vk = rt_lookup_handle(st, h[t ? 5 : 8]);  /* bf16: norm +4 (v2.f32); IEEE: dK +4 (st.v4.f32) */
        CUdeviceptr kk = vk->dev_ptr;
        vk->dev_ptr += 4;
        CHECK(r575_rej(st, bwd));
        vk->dev_ptr = kk;
        for (size_t i = 0; i < 11; ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
    }
    {   /* bf16 decode D=128 Sk=256: aligned Q takes Split-K (2 launches), a 2-byte Q falls back to scalar decode (1) */
        uint64_t q = allocate(st, DT_BF16, 128), k = allocate(st, DT_BF16, 256 * 128), v = allocate(st, DT_BF16, 256 * 128);
        uint64_t o = allocate(st, DT_BF16, 128), lse = allocate(st, DT_F32, 1);
        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %llu %llu %llu %llu %llu 0 1 1 1 1 256 128 0.088 0",
                 (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
                 (unsigned long long)lse);
        CHECK(r575_acc(st, cmd, 2));
        RtSlot *sq = rt_lookup_handle(st, q);
        CUdeviceptr kq = sq->dev_ptr;
        sq->dev_ptr += 2;
        CHECK(r575_acc(st, cmd, 1));
        sq->dev_ptr = kq;
        uint64_t hs[] = {q, k, v, o, lse};
        for (size_t i = 0; i < 5; ++i) rt_free_slot_idx(st, rt_handle_slot(hs[i]));
    }
    /* LOW-2: rebinding the delta slot or overwriting it as a forward output invalidates delta. */
    {
        int64_t rows = 1 * 4 * 256, nq = rows * 64, nkv = 1 * 2 * 256 * 64;
        uint64_t T[10] = {allocate(st, DT_BF16, nq), allocate(st, DT_BF16, nkv), allocate(st, DT_BF16, nkv),
                          allocate(st, DT_BF16, nq), allocate(st, DT_BF16, nq), allocate(st, DT_F32, 2 * rows),
                          allocate(st, DT_F32, rows), allocate(st, DT_F32, nq), allocate(st, DT_F32, nkv),
                          allocate(st, DT_F32, nkv)};
        uint64_t other = allocate(st, DT_F32, rows);
        char init[640], acc[640];
        R575_TB2(init, T, "");
        R575_TB2(acc, T, " accum");
        CHECK(r575_acc(st, init, 2));
        CHECK(r575_acc(st, acc, 1));
        RtSlot *d = rt_lookup_handle(st, T[6]);
        CUdeviceptr keep = d->dev_ptr;
        d->dev_ptr = rt_lookup_handle(st, other)->dev_ptr;   /* what alien_ml_dlpack_rebind_cuda does */
        CHECK(r575_rej(st, acc));
        d->dev_ptr = keep;                           /* rebinding back to the untouched buffer is fine */
        CHECK(r575_acc(st, acc, 1));
        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_TRAIN_FWD %llu %llu %llu %llu %llu %llu 1 4 2 256 256 64 0.125 0",
                 (unsigned long long)T[0], (unsigned long long)T[1], (unsigned long long)T[2],
                 (unsigned long long)T[3], (unsigned long long)T[6], (unsigned long long)T[5]);
        CHECK(r575_acc(st, cmd, 1));                 /* delta slot used as the forward's LSE output */
        CHECK(r575_rej(st, acc));
        for (size_t i = 0; i < 10; ++i) rt_free_slot_idx(st, rt_handle_slot(T[i]));
        rt_free_slot_idx(st, rt_handle_slot(other));
    }
    st->cu.cuLaunchKernel = saved_launch;
    st->cu.cuDeviceGetAttribute = saved_attr;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}
#undef R575_TB2
static CUfunction fp4_last_fn;

static CUresult fp4_launch_count(CUfunction f, unsigned gx, unsigned gy, unsigned gz,
                                 unsigned bx, unsigned by, unsigned bz, unsigned smem,
                                 CUstream stream, void **params, void **extra) {
    (void)gx; (void)gy; (void)gz; (void)bx; (void)by; (void)bz; (void)smem; (void)stream; (void)params; (void)extra;
    ++launches;
    fp4_last_fn = f;
    return CUDA_SUCCESS;
}

static int dispatch_fp4(RtState *st, const char *command) {
    char line[600], *toks[32] = {NULL}, *save = NULL;
    int n = 0;
    snprintf(line, sizeof(line), "REQ 1 %s", command);
    for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save))
        toks[n++] = p;
    code[0] = message[0] = '\0';
    return rt_fp4_lt_try_dispatch(st, toks[2], toks, n, code, message, sizeof(message));
}

/* Pin FP4_RESIDUAL_RMSNORM_QUANT_NVFP4 alias/overlap validation in rt_cublaslt_fp4.h:
 * exact in-place aliasing (xs == x or xs == r) and half-open adjacency stay allowed,
 * while partial overlaps between xs and x/r (and exact/partial overlaps with w/q/sf)
 * fail closed with ERR_INVALID_ARG before launching any kernel. */
static void fp4_res_rmsnorm_quant_alias_cases(RtState *st) {
    enum { M = 4, D = 32 };
    const uint64_t xb = (uint64_t)M * (uint64_t)D * 2u;
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned,
                             unsigned, unsigned, CUstream, void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_100");
    st->cu.cuLaunchKernel = fp4_launch_count;

    uint64_t harena = allocate(st, DT_U8, 0x8000);
    uint64_t hx = allocate(st, DT_BF16, M * D);
    uint64_t hr = allocate(st, DT_BF16, M * D);
    uint64_t hw = allocate(st, DT_BF16, D);
    uint64_t hxs = allocate(st, DT_BF16, M * D);
    uint64_t hq = allocate(st, DT_U8, M * D / 2);
    uint64_t hsf = allocate(st, DT_U8, 128 * 4);
    uint64_t hs[7] = {harena, hx, hr, hw, hxs, hq, hsf};
    CUdeviceptr orig[7];
    for (int i = 0; i < 7; ++i) orig[i] = rt_lookup_handle_peek(st, hs[i])->dev_ptr;
    CUdeviceptr abase = (orig[0] + 255u) & ~(CUdeviceptr)255u;

    struct {
        uint64_t ox, or_, ow, oxs, oq, osf;
        int use_r, use_xs, use_w;
        int expect_ok;
    } cases[] = {
        /* Disjoint layouts */
        {0x0000, 0x1000, 0x2000, 0x3000, 0x4000, 0x5000, 1, 1, 1, 1},
        {0x0000, 0x1000, 0x2000, 0x3000, 0x4000, 0x5000, 0, 1, 1, 1},
        {0x0000, 0x1000, 0x2000, 0x3000, 0x4000, 0x5000, 1, 0, 1, 1},
        /* Exact in-place aliasing allowed */
        {0x0000, 0x1000, 0x2000, 0x0000, 0x4000, 0x5000, 1, 1, 1, 1},
        {0x0000, 0x1000, 0x2000, 0x0000, 0x4000, 0x5000, 0, 1, 1, 1},
        {0x0000, 0x1000, 0x2000, 0x1000, 0x4000, 0x5000, 1, 1, 1, 1},
        {0x0000, 0x0000, 0x2000, 0x0000, 0x4000, 0x5000, 1, 1, 1, 1},
        /* Partial overlap between xs and x / r rejected */
        {0x0000, 0x1000, 0x2000, 0x0010, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x0010, 0x4000, 0x5000, 0, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x0040, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x00f0, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0010, 0x1000, 0x2000, 0x0000, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x1020, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x0040, 0x2000, 0x0000, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x0040, 0x2000, 0x3000, 0x4000, 0x5000, 1, 0, 1, 1},
        {0x0000, 0x0040, 0x2000, 0x0040, 0x4000, 0x5000, 1, 1, 1, 0},
        /* Half-open adjacency allowed; last-16B overlap rejected */
        {0x0000, 0x1000, 0x2000, xb,     0x4000, 0x5000, 1, 1, 1, 1},
        {0x0400, 0x1000, 0x2000, 0x0400 - xb, 0x4000, 0x5000, 1, 1, 1, 1},
        {0x0000, 0x1000, 0x2000, xb - 16u, 0x4000, 0x5000, 1, 1, 1, 0},
        /* Exact overlap against weight or quantized outputs rejected */
        {0x0000, 0x1000, 0x2000, 0x2000, 0x4000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x3000, 0x0000, 0x5000, 1, 1, 1, 0},
        {0x0000, 0x1000, 0x2000, 0x3000, 0x4000, 0x3000, 1, 1, 1, 0},
    };
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        char cmd[512];
        rt_lookup_handle_peek(st, hx)->dev_ptr = abase + (CUdeviceptr)cases[i].ox;
        rt_lookup_handle_peek(st, hr)->dev_ptr = abase + (CUdeviceptr)cases[i].or_;
        rt_lookup_handle_peek(st, hw)->dev_ptr = abase + (CUdeviceptr)cases[i].ow;
        rt_lookup_handle_peek(st, hxs)->dev_ptr = abase + (CUdeviceptr)cases[i].oxs;
        rt_lookup_handle_peek(st, hq)->dev_ptr = abase + (CUdeviceptr)cases[i].oq;
        rt_lookup_handle_peek(st, hsf)->dev_ptr = abase + (CUdeviceptr)cases[i].osf;
        snprintf(cmd, sizeof(cmd),
                 "FP4_RESIDUAL_RMSNORM_QUANT_NVFP4 %llu %llu %llu %llu %llu %llu %d %d 0.00001",
                 (unsigned long long)hx, (unsigned long long)(cases[i].use_r ? hr : 0),
                 (unsigned long long)(cases[i].use_w ? hw : 0),
                 (unsigned long long)(cases[i].use_xs ? hxs : 0),
                 (unsigned long long)hq, (unsigned long long)hsf, M, D);
        unsigned prev = launches;
        fp4_last_fn = NULL;
        int rc = dispatch_fp4(st, cmd);
        if (cases[i].expect_ok) {
            CHECK(rc == 1 && launches == prev + 1 &&
                  fp4_last_fn == ((RtFp4LtState *)st->fp4_lt_state)->fn_res_rmsnorm_quant_nvfp4);
        } else {
            CHECK(rc == -1 && strcmp(code, "ERR_INVALID_ARG") == 0 && launches == prev && !st->poisoned);
        }
    }

    for (int i = 0; i < 7; ++i) rt_lookup_handle_peek(st, hs[i])->dev_ptr = orig[i];
    for (int i = 0; i < 7; ++i) rt_free_slot_idx(st, rt_handle_slot(hs[i]));
    st->cu.cuLaunchKernel = saved_launch;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}

/* R589 pins: the vec_align table entries the R575 pins left open (IEEE Q/K/V/O/dO/dV, BF16 FLASH_ATTN_BWD Q/K/V/dO,
 * FLASH_ATTN_FWD bf16 O and Sq == 1 with a norm slot, the decode K/V entries, the bf16 Split-K masks for D=128 and
 * D=64) and the forward O / norm clears of a recorded delta. Each refusal has an accept control at its boundary. */
#define R589_U(x) (unsigned long long)(x)
#define R589_SHIFT(h, off, cmd, want) do {                                                    \
        RtSlot *sl_ = rt_lookup_handle(st, (h));                                              \
        CUdeviceptr keep_ = sl_->dev_ptr;                                                     \
        sl_->dev_ptr += (CUdeviceptr)(off);                                                   \
        if ((want) < 0) CHECK(r575_rej(st, (cmd))); else CHECK(r575_acc(st, (cmd), (unsigned)(want))); \
        sl_->dev_ptr = keep_;                                                                 \
    } while (0)
/* Forward roles Q K V O LSE norm (norm optional); backward roles Q K V O dO norm delta dQ dK dV. B = 1. */
static void r589_alloc(RtState *st, uint64_t *h, bool bwd, RtDtype dt, int hq, int hkv, int sq, int sk, int d,
                       bool norm) {
    int64_t rows = (int64_t)hq * sq, nq = rows * d, nkv = (int64_t)hkv * sk * d;
    h[0] = allocate(st, dt, nq); h[1] = allocate(st, dt, nkv); h[2] = allocate(st, dt, nkv); h[3] = allocate(st, dt, nq);
    if (!bwd) {
        h[4] = allocate(st, DT_F32, rows); h[5] = norm ? allocate(st, DT_F32, 2 * rows) : 0;
        return;
    }
    h[4] = allocate(st, dt, nq); h[5] = allocate(st, DT_F32, 2 * rows); h[6] = allocate(st, DT_F32, rows);
    h[7] = allocate(st, DT_F32, nq); h[8] = allocate(st, DT_F32, nkv); h[9] = allocate(st, DT_F32, nkv);
}
static void r589_cmd(char *buf, size_t n, const char *verb, const uint64_t *h, bool bwd, int hq, int hkv, int sq, int sk,
                     int d, const char *tail) {
    if (!bwd)
        snprintf(buf, n, "%s %llu %llu %llu %llu %llu %llu 1 %d %d %d %d %d 0.125 0%s", verb, R589_U(h[0]), R589_U(h[1]),
                 R589_U(h[2]), R589_U(h[3]), R589_U(h[4]), R589_U(h[5]), hq, hkv, sq, sk, d, tail);
    else
        snprintf(buf, n, "%s %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 %d %d %d %d %d 0.125 0%s", verb,
                 R589_U(h[0]), R589_U(h[1]), R589_U(h[2]), R589_U(h[3]), R589_U(h[4]), R589_U(h[5]), R589_U(h[6]),
                 R589_U(h[7]), R589_U(h[8]), R589_U(h[9]), hq, hkv, sq, sk, d, tail);
}
static void r589_free(RtState *st, const uint64_t *h, int n) {
    for (int i = 0; i < n; ++i) if (h[i]) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}
static void r589_pin_cases(RtState *st) {
    char cmd[640], init[640], acc[640];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_attr)(int *, int, CUdevice) = st->cu.cuDeviceGetAttribute;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuDeviceGetAttribute = mock_dev_attr_sm80;
    st->cu.cuLaunchKernel = guard_launch_count;
    uint64_t h[10] = {0};
    /* 1. IEEE (f32, D=64): ld/st.v4.f32 on Q/K/V/O (forward) and Q/K/V/dO/dK/dV (backward). */
    r589_alloc(st, h, false, DT_F32, 2, 2, 64, 64, 64, true);
    r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_IEEE_FWD", h, false, 2, 2, 64, 64, 64, "");
    CHECK(r575_acc(st, cmd, 1));
    for (int i = 0; i < 4; ++i) R589_SHIFT(h[i], 4, cmd, -1);
    R589_SHIFT(h[4], 4, cmd, 1);                         /* LSE is stored per row as f32 */
    r589_free(st, h, 6);
    r589_alloc(st, h, true, DT_F32, 2, 2, 64, 64, 64, true);
    r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_IEEE_BWD", h, true, 2, 2, 64, 64, 64, "");
    CHECK(r575_acc(st, cmd, 2));
    {
        const int r[] = {0, 1, 2, 4, 8, 9};             /* Q K V dO dK dV */
        for (size_t i = 0; i < sizeof(r) / sizeof(r[0]); ++i) R589_SHIFT(h[r[i]], 4, cmd, -1);
        R589_SHIFT(h[3], 4, cmd, 2);                     /* O is read by the f32 delta kernel per element */
    }
    r589_free(st, h, 10);
    /* 2. FLASH_ATTN_BWD (D=64): bf16 Q/K/V/dO go through cp.async 16; the f32 dQ/dK/dV kernels load them per element. */
    for (int t = 0; t < 2; ++t) {
        r589_alloc(st, h, true, t ? DT_BF16 : DT_F32, 2, 2, 64, 64, 64, true);
        r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_BWD", h, true, 2, 2, 64, 64, 64, "");
        CHECK(r575_acc(st, cmd, 3));
        const int r[] = {0, 1, 2, 4};                    /* Q K V dO */
        for (size_t i = 0; i < sizeof(r) / sizeof(r[0]); ++i) R589_SHIFT(h[r[i]], t ? 2 : 4, cmd, t ? -1 : 3);
        r589_free(st, h, 10);
    }
    /* 3. FLASH_ATTN_FWD (D=64): bf16 O is stored as bf16x2; Sq == 1 with a norm slot takes the non-decode kernel. */
    r589_alloc(st, h, false, DT_BF16, 2, 2, 64, 64, 64, true);
    r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_FWD", h, false, 2, 2, 64, 64, 64, "");
    CHECK(r575_acc(st, cmd, 1));
    R589_SHIFT(h[3], 2, cmd, -1);
    R589_SHIFT(h[3], 4, cmd, 1);
    r589_free(st, h, 6);
    for (int t = 0; t < 2; ++t) {
        r589_alloc(st, h, false, t ? DT_BF16 : DT_F32, 2, 2, 1, 64, 64, true);
        r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_FWD", h, false, 2, 2, 1, 64, 64, "");
        CHECK(r575_acc(st, cmd, 1));
        R589_SHIFT(h[0], t ? 2 : 4, cmd, -1);
        r589_free(st, h, 6);
    }
    /* 4. Generic decode (Sq=1, no norm, Sk=64 so no Split-K): K bf16 8 / f32 16; V bf16 2 (D=32) or 4, f32 D/8. */
    {
        const struct { RtDtype dt; int d, role, off, want; } c[] = {
            {DT_BF16, 64, 0, 2, 1}, {DT_BF16, 64, 1, 4, -1}, {DT_BF16, 64, 1, 8, 1}, {DT_BF16, 64, 2, 2, -1},
            {DT_BF16, 64, 2, 4, 1}, {DT_BF16, 32, 2, 2, 1}, {DT_F32, 128, 1, 8, -1}, {DT_F32, 128, 2, 8, -1},
            {DT_F32, 64, 2, 4, -1}, {DT_F32, 64, 2, 8, 1}, {DT_F32, 32, 2, 4, 1},
        };
        for (size_t i = 0; i < sizeof(c) / sizeof(c[0]); ++i) {
            r589_alloc(st, h, false, c[i].dt, 2, 2, 1, 64, c[i].d, false);
            r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_FWD", h, false, 2, 2, 1, 64, c[i].d, "");
            CHECK(r575_acc(st, cmd, 1));
            R589_SHIFT(h[c[i].role], c[i].off, cmd, c[i].want);
            r589_free(st, h, 6);
        }
    }
    /* 5. bf16 Split-K decode (Sk=256, one KV group, 2 launches): Q/K/V need 16 B at D=128 and 8 B at D=64,
     * otherwise the call falls back to the scalar decode kernel (1 launch). */
    {
        const struct { int d, role, off, want; } c[] = {{128, 0, 8, 1}, {128, 1, 8, 1}, {128, 2, 8, 1}, {64, 0, 4, 1}, {64, 0, 8, 2}};
        for (size_t i = 0; i < sizeof(c) / sizeof(c[0]); ++i) {
            r589_alloc(st, h, false, DT_BF16, 2, 2, 1, 256, c[i].d, false);
            r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_FWD", h, false, 2, 2, 1, 256, c[i].d, "");
            CHECK(r575_acc(st, cmd, 2));
            R589_SHIFT(h[c[i].role], c[i].off, cmd, c[i].want);
            r589_free(st, h, 6);
        }
    }
    /* 6. A forward that writes a recorded delta (1024 f32) as its O (f32, Sq=16 x D=64) or norm (2 x 512 rows). */
    {
        uint64_t A[10], f[6];
        r589_alloc(st, A, true, DT_BF16, 4, 2, 256, 256, 64, true);
        r589_cmd(init, sizeof(init), "FLASH_ATTN_TRAIN_BWD", A, true, 4, 2, 256, 256, 64, "");
        r589_cmd(acc, sizeof(acc), "FLASH_ATTN_TRAIN_BWD", A, true, 4, 2, 256, 256, 64, " accum");
        for (int w = 0; w < 2; ++w) {
            CHECK(r575_acc(st, init, 2));
            CHECK(r575_acc(st, acc, 1));
            if (w == 0) r589_alloc(st, f, false, DT_F32, 1, 1, 16, 16, 64, true);
            else r589_alloc(st, f, false, DT_F32, 2, 2, 256, 256, 64, true);
            uint64_t own = f[w ? 5 : 3];
            f[w ? 5 : 3] = A[6];
            r589_cmd(cmd, sizeof(cmd), "FLASH_ATTN_FWD", f, false, w ? 2 : 1, w ? 2 : 1, w ? 256 : 16, w ? 256 : 16, 64, "");
            CHECK(r575_acc(st, cmd, 1));
            CHECK(r575_rej(st, acc));
            f[w ? 5 : 3] = own;
            r589_free(st, f, 6);
        }
        r589_free(st, A, 10);
    }
    st->cu.cuLaunchKernel = saved_launch;
    st->cu.cuDeviceGetAttribute = saved_attr;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}
/* R589 pins that need the LOW-2 follow-up (a backward's dQ / dK / dV outputs also invalidate a delta recorded in that
 * slot): with B=1 Hq=Hkv=1 Sq=Sk=16 D=64 the dQ, dK and dV slots hold 1024 f32 elements, the size of the delta that a
 * B=1 Hq=4 Sq=256 backward records, so the recorded slot is a valid output of all three backward verbs. */
static void r589_fix_pin_cases(RtState *st) {
    char cmd[640], init[640], acc[640];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_attr)(int *, int, CUdevice) = st->cu.cuDeviceGetAttribute;
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuDeviceGetAttribute = mock_dev_attr_sm80;
    st->cu.cuLaunchKernel = guard_launch_count;
    uint64_t A[10], b[10];
    r589_alloc(st, A, true, DT_BF16, 4, 2, 256, 256, 64, true);
    r589_cmd(init, sizeof(init), "FLASH_ATTN_TRAIN_BWD", A, true, 4, 2, 256, 256, 64, "");
    r589_cmd(acc, sizeof(acc), "FLASH_ATTN_TRAIN_BWD", A, true, 4, 2, 256, 256, 64, " accum");
    const struct { const char *verb; RtDtype dt; int role; unsigned nl; } ov[] = {
        {"FLASH_ATTN_TRAIN_BWD", DT_BF16, 7, 2}, {"FLASH_ATTN_TRAIN_BWD", DT_BF16, 8, 2}, {"FLASH_ATTN_TRAIN_BWD", DT_BF16, 9, 2},
        {"FLASH_ATTN_BWD", DT_BF16, 7, 3}, {"FLASH_ATTN_BWD", DT_F32, 8, 3}, {"FLASH_ATTN_IEEE_BWD", DT_F32, 7, 2},
    };
    for (size_t k = 0; k < sizeof(ov) / sizeof(ov[0]); ++k) {
        CHECK(r575_acc(st, init, 2));
        CHECK(r575_acc(st, acc, 1));
        r589_alloc(st, b, true, ov[k].dt, 1, 1, 16, 16, 64, true);
        uint64_t own = b[ov[k].role];
        b[ov[k].role] = A[6];
        r589_cmd(cmd, sizeof(cmd), ov[k].verb, b, true, 1, 1, 16, 16, 64, "");
        CHECK(r575_acc(st, cmd, ov[k].nl));
        CHECK(r575_rej(st, acc));                        /* the recorded delta now holds dQ / dK / dV of the other call */
        b[ov[k].role] = own;
        r589_free(st, b, 10);
    }
    CHECK(r575_acc(st, init, 2));                        /* re-recording restores accum */
    CHECK(r575_acc(st, acc, 1));
    r589_free(st, A, 10);
    st->cu.cuLaunchKernel = saved_launch;
    st->cu.cuDeviceGetAttribute = saved_attr;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}
#undef R589_SHIFT
#undef R589_U

static int r327_disp_any(RtState *st, const char *command) {
    char line[640], payload[128] = {0}, *toks[32] = {NULL}, *save = NULL;
    int n = 0;
    snprintf(line, sizeof(line), "REQ 1 %s", command);
    for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
    code[0] = message[0] = '\0';
    int rc = rt_cuda_sampling_try_dispatch(st, toks[2], toks, n, payload, sizeof(payload), code, message, sizeof(message));
    if (rc == 0) rc = rt_cuda_paged_attn_try_dispatch(st, toks[2], toks, n, payload, sizeof(payload), code, message, sizeof(message));
    if (rc == 0) rc = rt_cuda_quant_try_dispatch(st, toks[2], toks, n, code, message, sizeof(message));
    if (rc == 0) rc = rt_cuda_xform_try_dispatch(st, toks[2], toks, n, payload, sizeof(payload), code, message, sizeof(message));
    return rc;
}

static bool r327_rej(RtState *st, const char *want_code, const char *cmd) {
    unsigned prev = launches;
    return r327_disp_any(st, cmd) == -1 && strcmp(code, want_code) == 0 && launches == prev && !st->poisoned;
}

static bool r327_acc(RtState *st, const char *cmd, unsigned expect_nl) {
    unsigned prev = launches;
    return r327_disp_any(st, cmd) == 1 && launches == prev + expect_nl && !st->poisoned;
}

/* Pin Task 3 sampling/SwiGLU & quant byte-range overlap guards. */
static void r327_sampling_and_quant_cases(RtState *st) {
    char cmd[512];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuLaunchKernel = guard_launch_count;

    /* 1. SWIGLU_SPLIT_FWD/BWD alias guards */
    uint64_t gu = allocate(st, DT_F32, 32), out = allocate(st, DT_F32, 16);
    uint64_t dout = allocate(st, DT_F32, 32), dgu = allocate(st, DT_F32, 32);
    snprintf(cmd, sizeof(cmd), "SWIGLU_SPLIT_FWD %llu %llu 2 8 0", (unsigned long long)gu, (unsigned long long)gu);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "SWIGLU_SPLIT_FWD %llu %llu 2 8 0", (unsigned long long)gu, (unsigned long long)out);
    CHECK(r327_acc(st, cmd, 1));
    snprintf(cmd, sizeof(cmd), "SWIGLU_SPLIT_BWD %llu %llu %llu 2 8 0",
             (unsigned long long)gu, (unsigned long long)dout, (unsigned long long)dout);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "SWIGLU_SPLIT_BWD %llu %llu %llu 2 8 0",
             (unsigned long long)gu, (unsigned long long)dout, (unsigned long long)gu);
    CHECK(r327_acc(st, cmd, 1));                         /* exact in-place dgate_up == gate_up stays allowed */
    CUdeviceptr dgu_orig = rt_lookup_handle(st, dgu)->dev_ptr;
    rt_lookup_handle(st, dgu)->dev_ptr = rt_lookup_handle(st, gu)->dev_ptr + 16u;
    snprintf(cmd, sizeof(cmd), "SWIGLU_SPLIT_BWD %llu %llu %llu 2 8 0",
             (unsigned long long)gu, (unsigned long long)dout, (unsigned long long)dgu);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, dgu)->dev_ptr = dgu_orig;
    CHECK(r327_acc(st, cmd, 1));

    /* 2. SAMPLE_TOPK_TOPP / SAMPLE_ARGMAX / SAMPLE_REP_PENALTY overlap guards */
    uint64_t lg = allocate(st, DT_F32, 64), tok = allocate(st, DT_I32, 16), step = allocate(st, DT_I64, 1);
    uint64_t probs = allocate(st, DT_F32, 16), ids = allocate(st, DT_I32, 16), hist = allocate(st, DT_I32, 16);
    snprintf(cmd, sizeof(cmd), "SAMPLE_TOPK_TOPP %llu %llu %llu 2 32 4 1.0 1.0 42 1 %llu %llu",
             (unsigned long long)lg, (unsigned long long)tok, (unsigned long long)step,
             (unsigned long long)probs, (unsigned long long)tok);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* out == ids */
    snprintf(cmd, sizeof(cmd), "SAMPLE_TOPK_TOPP %llu %llu %llu 2 32 4 1.0 1.0 42 1 %llu %llu",
             (unsigned long long)lg, (unsigned long long)tok, (unsigned long long)step,
             (unsigned long long)lg, (unsigned long long)ids);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* probs == logits */
    snprintf(cmd, sizeof(cmd), "SAMPLE_TOPK_TOPP %llu %llu %llu 2 32 4 1.0 1.0 42 1 %llu %llu",
             (unsigned long long)lg, (unsigned long long)tok, (unsigned long long)step,
             (unsigned long long)probs, (unsigned long long)ids);
    CHECK(r327_acc(st, cmd, 2));                         /* cold workspace zero + topk launch */
    CHECK(r327_acc(st, cmd, 1));                         /* warm topk launch */
    CUdeviceptr tok_orig = rt_lookup_handle(st, tok)->dev_ptr;
    rt_lookup_handle(st, tok)->dev_ptr = rt_lookup_handle(st, lg)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "SAMPLE_ARGMAX %llu %llu 2 32", (unsigned long long)lg, (unsigned long long)tok);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, tok)->dev_ptr = tok_orig;
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr hist_orig = rt_lookup_handle(st, hist)->dev_ptr;
    rt_lookup_handle(st, hist)->dev_ptr = rt_lookup_handle(st, lg)->dev_ptr + 4u;
    snprintf(cmd, sizeof(cmd), "SAMPLE_REP_PENALTY %llu %llu 2 32 4 1.1 0.0 0.0",
             (unsigned long long)lg, (unsigned long long)hist);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, hist)->dev_ptr = hist_orig;
    CHECK(r327_acc(st, cmd, 1));

    /* 3. QUANT_PACK_W8 & QUANT_W8A16_GEMV cross-slot / partial residual overlap guards */
    uint64_t qw = allocate(st, DT_F32, 32), qp = allocate(st, DT_U8, 32), qs = allocate(st, DT_F32, 4);
    uint64_t qx = allocate(st, DT_F32, 8), qy = allocate(st, DT_F32, 4), qr = allocate(st, DT_F32, 4);
    CUdeviceptr qp_orig = rt_lookup_handle(st, qp)->dev_ptr;
    rt_lookup_handle(st, qp)->dev_ptr = rt_lookup_handle(st, qw)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "QUANT_PACK_W8 %llu %llu %llu 4 8",
             (unsigned long long)qw, (unsigned long long)qp, (unsigned long long)qs);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, qp)->dev_ptr = qp_orig;
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr qr_orig = rt_lookup_handle(st, qr)->dev_ptr;
    rt_lookup_handle(st, qr)->dev_ptr = rt_lookup_handle(st, qy)->dev_ptr + 4u;
    snprintf(cmd, sizeof(cmd), "QUANT_W8A16_GEMV %llu %llu %llu %llu 1 4 8 0 %llu",
             (unsigned long long)qx, (unsigned long long)qp, (unsigned long long)qs,
             (unsigned long long)qy, (unsigned long long)qr);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* partial residual overlap rejected */
    rt_lookup_handle(st, qr)->dev_ptr = qr_orig;
    snprintf(cmd, sizeof(cmd), "QUANT_W8A16_GEMV %llu %llu %llu %llu 1 4 8 0 %llu",
             (unsigned long long)qx, (unsigned long long)qp, (unsigned long long)qs,
             (unsigned long long)qy, (unsigned long long)qy);
    CHECK(r327_acc(st, cmd, 1));                         /* exact in-place residual allowed */

    uint64_t all[] = {gu, out, dout, dgu, lg, tok, step, probs, ids, hist, qw, qp, qs, qx, qy, qr};
    for (size_t i = 0; i < sizeof(all) / sizeof(all[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(all[i]));
    st->cu.cuLaunchKernel = saved_launch;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}

/* Pin Task 3 PagedAttention (out==q, alignment, NaN/neg-inf merge PTX) & XForm scalar/cross-slot guards. */
static void r327_paged_and_xform_cases(RtState *st) {
    char cmd[512];
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuLaunchKernel = guard_launch_count;

    /* 1. PagedAttention PTX merge oracle: NaN propagation + M == -inf / L == 0 guards */
    {
        RtPaBuf pb = {0};
        CHECK(rt_pa_gen_decode_mma_ptx(&pb, 64, true));
        CHECK(pb.p && strstr(pb.p, "max.NaN.f32 %M, %M, %mw;") != NULL);
        CHECK(strstr(pb.p, "max.f32 %M, %M, %mw;") == NULL);
        CHECK(strstr(pb.p, "setp.eq.f32 %p5, %M, 0fFF800000;") != NULL);
        CHECK(strstr(pb.p, "setp.eq.f32 %p5, %L, 0f00000000;") != NULL);
        free(pb.p);
    }

    /* 2. PAGED_ATTN_DECODE out == q + alignment; PAGED_KV_WRITE slots overlap + alignment */
    uint64_t pq = allocate(st, DT_F32, 64), po = allocate(st, DT_F32, 64);
    uint64_t pkc = allocate(st, DT_F32, 16 * 64), pvc = allocate(st, DT_F32, 16 * 64);
    uint64_t pbt = allocate(st, DT_I32, 1), pcl = allocate(st, DT_I32, 1), psl = allocate(st, DT_I32, 1);
    snprintf(cmd, sizeof(cmd), "PAGED_ATTN_DECODE %llu %llu %llu %llu %llu %llu 1 1 1 64 16 1 0.125",
             (unsigned long long)pq, (unsigned long long)pq, (unsigned long long)pkc,
             (unsigned long long)pvc, (unsigned long long)pbt, (unsigned long long)pcl);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* out == q rejected */
    snprintf(cmd, sizeof(cmd), "PAGED_ATTN_DECODE %llu %llu %llu %llu %llu %llu 1 1 1 64 16 1 0.125",
             (unsigned long long)po, (unsigned long long)pq, (unsigned long long)pkc,
             (unsigned long long)pvc, (unsigned long long)pbt, (unsigned long long)pcl);
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr pq_orig = rt_lookup_handle(st, pq)->dev_ptr;
    rt_lookup_handle(st, pq)->dev_ptr = pq_orig + 4u;
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* 16B alignment required on q */
    rt_lookup_handle(st, pq)->dev_ptr = pq_orig;

    snprintf(cmd, sizeof(cmd), "PAGED_KV_WRITE %llu %llu %llu %llu %llu 1 64 16",
             (unsigned long long)pq, (unsigned long long)po, (unsigned long long)pkc,
             (unsigned long long)pvc, (unsigned long long)psl);
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr psl_orig = rt_lookup_handle(st, psl)->dev_ptr;
    rt_lookup_handle(st, psl)->dev_ptr = rt_lookup_handle(st, pkc)->dev_ptr;
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* slots overlapping k_cache rejected */
    rt_lookup_handle(st, psl)->dev_ptr = psl_orig;
    rt_lookup_handle(st, pq)->dev_ptr = pq_orig + 4u;
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* 16B alignment required on k_new */
    rt_lookup_handle(st, pq)->dev_ptr = pq_orig;

    /* 3. XFORM scalar NaN/Inf/f32-overflow/negative hyperparams + cross-slot mixed-width alias */
    uint64_t xf0 = allocate(st, DT_F32, 16), xf1 = allocate(st, DT_F32, 16), xf2 = allocate(st, DT_F32, 16);
    uint64_t xf3 = allocate(st, DT_F32, 16), xst = allocate(st, DT_F32, 8), xbf = allocate(st, DT_BF16, 16);
    uint64_t xi32 = allocate(st, DT_I32, 4);
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 8 nan 0 2 0 0", (unsigned long long)xf0, (unsigned long long)xf1);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 8 1e100 0 2 0 0", (unsigned long long)xf0, (unsigned long long)xf1);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "XFORM_OPT_BEGIN %llu -0.1 0.9 0.99", (unsigned long long)xst);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "XFORM_OPT_BEGIN %llu nan 0.9 0.99", (unsigned long long)xst);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu %llu 0 8 %llu 0.1 1.0 0.99 1e-8 0 0",
             (unsigned long long)xf0, (unsigned long long)xf1, (unsigned long long)xf2,
             (unsigned long long)xf3, (unsigned long long)xst);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));               /* b1 >= 1 rejected */
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu %llu 0 8 %llu 0.1 0.9 0.99 -1e-8 0 0",
             (unsigned long long)xf0, (unsigned long long)xf1, (unsigned long long)xf2,
             (unsigned long long)xf3, (unsigned long long)xst);
    CHECK(r327_rej(st, "ERR_PARSE", cmd));               /* eps < 0 rejected */
    snprintf(cmd, sizeof(cmd), "XFORM_ADAMW %llu %llu %llu %llu 0 8 %llu 0.1 0.9 0.99 1e-8 0 0",
             (unsigned long long)xf0, (unsigned long long)xf1, (unsigned long long)xf2,
             (unsigned long long)xf3, (unsigned long long)xst);
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr xbf_orig = rt_lookup_handle(st, xbf)->dev_ptr;
    rt_lookup_handle(st, xbf)->dev_ptr = rt_lookup_handle(st, xf0)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "XFORM_CAST %llu %llu 8", (unsigned long long)xbf, (unsigned long long)xf0);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* cross-slot BF16 -> F32 in-place rejected */
    rt_lookup_handle(st, xbf)->dev_ptr = xbf_orig;
    CHECK(r327_acc(st, cmd, 1));
    CUdeviceptr xi_orig = rt_lookup_handle(st, xi32)->dev_ptr;
    rt_lookup_handle(st, xi32)->dev_ptr = rt_lookup_handle(st, xf0)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "XFORM_ARGMAX %llu %llu 2 2 2 0 0", (unsigned long long)xf0, (unsigned long long)xi32);
    CHECK(r327_rej(st, "ERR_INVALID_ARG", cmd));         /* cross-slot ids overlapping logits rejected */
    rt_lookup_handle(st, xi32)->dev_ptr = xi_orig;

    uint64_t all[] = {pq, po, pkc, pvc, pbt, pcl, psl, xf0, xf1, xf2, xf3, xst, xbf, xi32};
    for (size_t i = 0; i < sizeof(all) / sizeof(all[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(all[i]));
    st->cu.cuLaunchKernel = saved_launch;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}

static int pt_opt_disp(RtState *st, const char *command, char *payload, size_t psz) {
    char line[640], *toks[32] = {NULL}, *save = NULL;
    int n = 0;
    if (payload && psz) payload[0] = '\0';
    snprintf(line, sizeof(line), "REQ 1 %s", command);
    for (char *p = strtok_r(line, " ", &save); p && n < 32; p = strtok_r(NULL, " ", &save)) toks[n++] = p;
    code[0] = message[0] = '\0';
    int rc = rt_cuda_pretrain_try_dispatch(st, toks[2], toks, n, payload, psz, code, message, sizeof(message));
    if (rc == 0) rc = rt_cuda_optim_try_dispatch(st, toks[2], toks, n, payload, psz, code, message, sizeof(message));
    return rc;
}

static bool pt_opt_rej(RtState *st, const char *want_code, const char *cmd) {
    char pay[128] = {0};
    unsigned prev = launches;
    return pt_opt_disp(st, cmd, pay, sizeof(pay)) == -1 && strcmp(code, want_code) == 0 &&
           launches == prev && !st->poisoned;
}

static bool pt_opt_acc(RtState *st, const char *cmd, unsigned expect_nl) {
    char pay[128] = {0};
    unsigned prev = launches;
    return pt_opt_disp(st, cmd, pay, sizeof(pay)) == 1 && launches == prev + expect_nl && !st->poisoned;
}

/* Pin BF16 pretraining PTX numerics (xent_smem finite overflow, NaN-propagating clip), host guards,
 * OPTIM_TRAIN_* DLPack overlap/f32-hyperparam checks, and safetensors W4 byte-range overlap checks. */
static void pretrain_optim_safetensors_cases(RtState *st) {
    char cmd[640], pay[128];

    /* 1. PTX whitelist oracles: alien_pt_xent_smem overflow-free (v - M) * l2e & min.NaN.f32 clip */
    {
        const char *xs = strstr(RT_CUDA_PRETRAIN_PTX, ".visible .entry alien_pt_xent_smem(");
        const char *xe = xs ? strstr(xs + 1, ".visible .entry ") : NULL;
        CHECK(xs && xe);
        if (xs && xe) {
            size_t len = (size_t)(xe - xs);
            char *fn = malloc(len + 1);
            CHECK(fn != NULL);
            if (fn) {
                memcpy(fn, xs, len);
                fn[len] = '\0';
                CHECK(strstr(fn, "%f15, %f12, 0f3FB8AA3B;") == NULL);
                CHECK(strstr(fn, ", %f15;") == NULL);
                unsigned pairs = 0;
                for (const char *p = fn; (p = strstr(p, ", %f12;\n\tmul.f32 \t")) != NULL; p += 16) pairs++;
                CHECK(pairs == 48u);
                free(fn);
            }
        }
        const char *ls = strstr(RT_CUDA_PRETRAIN_PTX, ".visible .entry alien_pt_emb_lazy_step(");
        const char *le = ls ? strstr(ls + 1, ".visible .entry ") : NULL;
        CHECK(ls && le);
        if (ls && le) {
            size_t len = (size_t)(le - ls);
            char *fn = malloc(len + 1);
            CHECK(fn != NULL);
            if (fn) {
                memcpy(fn, ls, len);
                fn[len] = '\0';
                CHECK(strstr(fn, "min.NaN.f32 \t%f51, %f15, 0f3F800000;") != NULL);
                CHECK(strstr(fn, "min.f32 \t%f51, %f15, 0f3F800000;") == NULL);
                free(fn);
            }
        }
        CHECK(strstr(RT_TRAIN_OPT_MODULE, "min.NaN.f32  %f132, %f47, 0f3F800000;") != NULL);
        CHECK(strstr(RT_TRAIN_OPT_MODULE, "min.f32  %f132, %f47, 0f3F800000;") == NULL);
        CHECK(strstr(RT_CUDA_XFORM_PTX, "min.NaN.f32   %f206, %f19, 0f3F800000;") != NULL);
        CHECK(strstr(RT_CUDA_XFORM_PTX, "min.f32   %f206, %f19, 0f3F800000;") == NULL);
        /* Two-stage multi-tensor grad-norm (f32 + bf16) must also propagate NaN in clip_coef. */
        {
            const char *gn_names[2] = {
                ".visible .entry alien_optim_gnorm_f32(",
                ".visible .entry alien_optim_gnorm_bf16("
            };
            for (int i = 0; i < 2; ++i) {
                const char *gs = strstr(RT_CUDA_OPTIM_PTX, gn_names[i]);
                const char *ge = gs ? strstr(gs + 1, ".visible .entry ") : NULL;
                CHECK(gs && ge);
                if (gs && ge) {
                    size_t len = (size_t)(ge - gs);
                    char *fn = malloc(len + 1);
                    CHECK(fn != NULL);
                    if (fn) {
                        memcpy(fn, gs, len);
                        fn[len] = '\0';
                        CHECK(strstr(fn, "min.NaN.f32 %f13, %f15, 0f3F800000;") != NULL);
                        CHECK(strstr(fn, "min.f32 ") == NULL);
                        free(fn);
                    }
                }
            }
            CHECK(strstr(RT_CUDA_OPTIM_PTX, "min.f32") == NULL);
        }
    }

    /* 2. rt_st_slots_overlap direct unit checks (same slot, distinct overlapping DLPack views, adjacent) */
    {
        RtSlot a = {0}, b = {0};
        a.dev_ptr = 0x10000u; a.nbytes = 64u;
        b.dev_ptr = 0x10020u; b.nbytes = 64u;
        CHECK(rt_st_slots_overlap(&a, &a));
        CHECK(rt_st_slots_overlap(&a, &b));
        CHECK(rt_st_slots_overlap(&b, &a));
        b.dev_ptr = 0x10040u;
        CHECK(!rt_st_slots_overlap(&a, &b));
        CHECK(!rt_st_slots_overlap(&b, &a));
    }

    /* 3. PT_EMB_*, PT_SUMSQ, PT_NORM_*, PT_ROPE_TABLE guards & capture-failure marking (mock mode) */
    bool saved_mock = st->cu.is_mock;
    char saved_arch[sizeof(st->sm_arch)];
    memcpy(saved_arch, st->sm_arch, sizeof(saved_arch));
    CUresult (*saved_launch)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream,
                             void **, void **) = st->cu.cuLaunchKernel;
    st->cu.cuLaunchKernel = guard_launch_count;

    uint64_t p = allocate(st, DT_F32, 32), g = allocate(st, DT_F32, 32), m = allocate(st, DT_F32, 32);
    uint64_t v = allocate(st, DT_F32, 32), sh = allocate(st, DT_BF16, 32), ids = allocate(st, DT_I64, 4);
    uint64_t fmask = allocate(st, DT_I32, 4), uniq = allocate(st, DT_I32, 8), lstep = allocate(st, DT_I32, 8);
    uint64_t tstate = allocate(st, DT_F32, 8), hist = allocate(st, DT_F32, 64);
    {
        float st_init[8] = {1.0f, 0.0f, 0.001f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        float hi_init[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        CHECK(st->cu.cuMemcpyHtoD_v2(rt_lookup_handle(st, tstate)->dev_ptr, st_init, sizeof(st_init)) == CUDA_SUCCESS);
        CHECK(st->cu.cuMemcpyHtoD_v2(rt_lookup_handle(st, hist)->dev_ptr, hi_init, sizeof(hi_init)) == CUDA_SUCCESS);
    }
    uint64_t d2 = allocate(st, DT_F64, 2), d2b = allocate(st, DT_F64, 2), z1 = allocate(st, DT_F32, 1);
    uint64_t cos_s = allocate(st, DT_F32, 16), sin_s = allocate(st, DT_F32, 16);
    uint64_t opt_st = allocate(st, DT_F32, 64);

    /* PT_EMB_HIST_PUSH: 16B hist align + hyperparams */
    snprintf(cmd, sizeof(cmd), "PT_EMB_HIST_PUSH %llu %llu+1 0.001 0.01 8",
             (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_HIST_PUSH %llu %llu -0.001 0.01 8",
             (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_HIST_PUSH %llu %llu nan 0.01 8",
             (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_HIST_PUSH %llu %llu 1e200 1e200 8",
             (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_HIST_PUSH %llu %llu 0.001 0.01 8",
             (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_acc(st, cmd, 1));

    /* PT_EMB_LAZY_CATCHUP: 16B hist align, hyperparams, byte-range overlap */
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_CATCHUP %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu+1 4 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)ids, (unsigned long long)fmask, (unsigned long long)uniq,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_CATCHUP %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.9 -0.5 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)ids, (unsigned long long)fmask, (unsigned long long)uniq,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_CATCHUP %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)p, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)ids, (unsigned long long)fmask, (unsigned long long)uniq,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_CATCHUP %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)ids, (unsigned long long)fmask, (unsigned long long)uniq,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_acc(st, cmd, 3));

    /* PT_EMB_LAZY_STEP: hyperparams + byte-range overlap */
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_STEP %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.001 0.01 0.9 0.99 1e-8 1e100",
             (unsigned long long)p, (unsigned long long)g, (unsigned long long)m, (unsigned long long)v,
             (unsigned long long)sh, (unsigned long long)uniq, (unsigned long long)lstep, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_STEP %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.001 0.01 0.9 0.99 1e-8 1.0",
             (unsigned long long)p, (unsigned long long)p, (unsigned long long)m, (unsigned long long)v,
             (unsigned long long)sh, (unsigned long long)uniq, (unsigned long long)lstep, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_STEP %llu %llu %llu %llu %llu %llu %llu %llu 4 4 8 0.001 0.01 0.9 0.99 1e-8 1.0",
             (unsigned long long)p, (unsigned long long)g, (unsigned long long)m, (unsigned long long)v,
             (unsigned long long)sh, (unsigned long long)uniq, (unsigned long long)lstep, (unsigned long long)tstate);
    CHECK(pt_opt_acc(st, cmd, 1));

    /* PT_EMB_LAZY_FLUSH: 16B hist align, hyperparams, byte-range overlap */
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_FLUSH %llu %llu %llu %llu %llu %llu %llu+1 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_FLUSH %llu %llu %llu %llu %llu %llu %llu 4 8 0.9 0.99 inf 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_PARSE", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_FLUSH %llu %llu %llu %llu %llu %llu %llu 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)lstep, (unsigned long long)hist, (unsigned long long)hist);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    snprintf(cmd, sizeof(cmd), "PT_EMB_LAZY_FLUSH %llu %llu %llu %llu %llu %llu %llu 4 8 0.9 0.99 1e-8 8",
             (unsigned long long)p, (unsigned long long)m, (unsigned long long)v, (unsigned long long)sh,
             (unsigned long long)lstep, (unsigned long long)tstate, (unsigned long long)hist);
    CHECK(pt_opt_acc(st, cmd, 2));

    /* PT_SUMSQ, PT_NORM_DUMMY, PT_NORM_EXPORT, PT_ROPE_TABLE distinct-slot overlap & alignment */
    CUdeviceptr orig = rt_lookup_handle(st, d2)->dev_ptr;
    rt_lookup_handle(st, d2)->dev_ptr = rt_lookup_handle(st, p)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "PT_SUMSQ %llu 8 %llu", (unsigned long long)p, (unsigned long long)d2);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, d2)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 1));

    orig = rt_lookup_handle(st, z1)->dev_ptr;
    rt_lookup_handle(st, z1)->dev_ptr = rt_lookup_handle(st, d2)->dev_ptr + 8u;
    snprintf(cmd, sizeof(cmd), "PT_NORM_DUMMY %llu %llu %llu",
             (unsigned long long)d2, (unsigned long long)d2b, (unsigned long long)z1);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, z1)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 1));

    orig = rt_lookup_handle(st, opt_st)->dev_ptr;
    rt_lookup_handle(st, opt_st)->dev_ptr = orig + 4u;
    snprintf(cmd, sizeof(cmd), "PT_NORM_EXPORT %llu %llu", (unsigned long long)opt_st, (unsigned long long)d2);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* 8B alignment check before reg lookup */
    rt_lookup_handle(st, opt_st)->dev_ptr = rt_lookup_handle(st, d2)->dev_ptr;
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* distinct overlapping out rejected */
    rt_lookup_handle(st, opt_st)->dev_ptr = orig;

    orig = rt_lookup_handle(st, sin_s)->dev_ptr;
    rt_lookup_handle(st, sin_s)->dev_ptr = rt_lookup_handle(st, cos_s)->dev_ptr + 16u;
    snprintf(cmd, sizeof(cmd), "PT_ROPE_TABLE %llu %llu 4 4 10000.0",
             (unsigned long long)cos_s, (unsigned long long)sin_s);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));
    rt_lookup_handle(st, sin_s)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 1));

    /* rt_pt_launch marks capture failed on kernel launch error */
    st->cu.cuLaunchKernel = launch_probe;
    fail_on = launches + 1;
    st->cu.is_capturing = true;
    st->cu.capturing_gid = 1;
    st->cgraphs[1].failed_capture = false;
    snprintf(cmd, sizeof(cmd), "PT_INIT %llu 4 4 4 0 0 4 123 0.02 0.0", (unsigned long long)p);
    CHECK(pt_opt_disp(st, cmd, pay, sizeof(pay)) == -1 && st->cgraphs[1].failed_capture);
    st->cu.is_capturing = false;
    st->cu.capturing_gid = 0;
    st->cgraphs[1].failed_capture = false;
    fail_on = 0;

    /* 4. OPTIM_TRAIN_SPLITK_REDUCE, OPTIM_TRAIN_EMBED_*, OPTIM_TRAIN_SPAN_ADAMW guards */
    st->cu.is_mock = false;
    snprintf(st->sm_arch, sizeof(st->sm_arch), "sm_80");
    st->cu.cuLaunchKernel = guard_launch_count;

    uint64_t parts = allocate(st, DT_F32, 32), rout = allocate(st, DT_F32, 16);
    orig = rt_lookup_handle(st, rout)->dev_ptr;
    rt_lookup_handle(st, rout)->dev_ptr = rt_lookup_handle(st, parts)->dev_ptr + 16u;
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPLITK_REDUCE %llu 2 16 %llu",
             (unsigned long long)parts, (unsigned long long)rout);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* distinct overlapping slots rejected */
    rt_lookup_handle(st, rout)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 1));

    uint64_t prev_ids = allocate(st, DT_I64, 4);
    orig = rt_lookup_handle(st, g)->dev_ptr;
    rt_lookup_handle(st, g)->dev_ptr = rt_lookup_handle(st, p)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_EMBED_BWD %llu %llu %llu %llu %llu 4 4 8",
             (unsigned long long)p, (unsigned long long)ids, (unsigned long long)prev_ids,
             (unsigned long long)g, (unsigned long long)fmask);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* grad overlaps dout via distinct slot */
    rt_lookup_handle(st, g)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 2));

    orig = rt_lookup_handle(st, tstate)->dev_ptr;
    rt_lookup_handle(st, tstate)->dev_ptr = rt_lookup_handle(st, g)->dev_ptr;
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_EMBED_SUMSQ %llu %llu 4 4 8 %llu",
             (unsigned long long)g, (unsigned long long)ids, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* state overlaps grad via distinct slot */
    rt_lookup_handle(st, tstate)->dev_ptr = orig;
    CHECK(pt_opt_acc(st, cmd, 1));

    CHECK(pt_opt_disp(st, "OPTIM_TRAIN_SPANS_NEW 1", pay, sizeof(pay)) == 1);
    int sp_id = atoi(pay);
    CHECK(sp_id >= 1);
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPANS %d 0 1 %llu %llu %llu %llu 0 16 0 0 0",
             sp_id, (unsigned long long)p, (unsigned long long)g, (unsigned long long)m, (unsigned long long)v);
    CHECK(pt_opt_disp(st, cmd, pay, sizeof(pay)) == 1);
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPANS_PACK %d", sp_id);
    CHECK(pt_opt_disp(st, cmd, pay, sizeof(pay)) == 1);
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPAN_ADAMW %d %llu 0.001 0.9 0.99 1e100 0.01 1.0",
             sp_id, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* eps overflows f32 */
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPAN_ADAMW %d %llu 0.001 0.9 0.99 1e-8 0.01 1e100",
             sp_id, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* max_norm overflows f32 */
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPAN_ADAMW %d %llu 1e200 0.9 0.99 1e-8 1e200 1.0",
             sp_id, (unsigned long long)tstate);
    CHECK(pt_opt_rej(st, "ERR_INVALID_ARG", cmd));       /* 1 - lr*wd overflows f32 */
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPAN_ADAMW %d %llu 0.001 0.9 0.99 1e-8 0.01 1.0",
             sp_id, (unsigned long long)tstate);
    CHECK(pt_opt_acc(st, cmd, 1));
    snprintf(cmd, sizeof(cmd), "OPTIM_TRAIN_SPANS_FREE %d", sp_id);
    CHECK(pt_opt_disp(st, cmd, pay, sizeof(pay)) == 1);

    uint64_t all[] = {p, g, m, v, sh, ids, fmask, uniq, lstep, tstate, hist, d2, d2b, z1, cos_s, sin_s, opt_st,
                      parts, rout, prev_ids};
    for (size_t i = 0; i < sizeof(all) / sizeof(all[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(all[i]));
    st->cu.cuLaunchKernel = saved_launch;
    memcpy(st->sm_arch, saved_arch, sizeof(saved_arch));
    st->cu.is_mock = saved_mock;
}

/* Regression cases for SET_DETERMINISTIC backward guards:
 * 1. FLASH_ATTN_IEEE_BWD under SET_DETERMINISTIC 1 requires 16-byte aligned dQ (flash_det_dq_f32_d64 uses fa_st4).
 * 2. Unwarmed deterministic XFORM_EMBED_BWD (or unwarmed xform_mod) inside CGRAPH_BEGIN marks capture failed.
 * 3. Initial launch failure in rt_cuda_flash_train_bwd_det leaves eager state unpoisoned; partial failure poisons. */
static void det_bwd_guard_cases(RtState *st) {
    /* PTX oracle: confirm flash_det_dq_f32_d64 performs 16-byte vector stores on dQ. */
    CHECK(entry_has(RT_CUDA_FLASH_DET_PTX, "flash_det_dq_f32_d64", "st.global.v4.f32", NULL));

    bool saved_det = st->deterministic;
    uint64_t q = allocate(st, DT_F32, 64), k = allocate(st, DT_F32, 64), v = allocate(st, DT_F32, 64);
    uint64_t o = allocate(st, DT_F32, 64), dout = allocate(st, DT_F32, 64);
    uint64_t norm = allocate(st, DT_F32, 2), delta = allocate(st, DT_F32, 1);
    uint64_t dq = allocate(st, DT_F32, 64), dk = allocate(st, DT_F32, 64), dv = allocate(st, DT_F32, 64);
    char cmd[384];
    snprintf(cmd, sizeof(cmd),
             "FLASH_ATTN_IEEE_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 1 1 64 1 0",
             (unsigned long long)q, (unsigned long long)k, (unsigned long long)v, (unsigned long long)o,
             (unsigned long long)dout, (unsigned long long)norm, (unsigned long long)delta,
             (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);

    /* Bug 1: 4-byte and 8-byte aligned dQ rejected under SET_DETERMINISTIC 1, 16-byte aligned accepted. */
    st->deterministic = true;
    CUdeviceptr orig_dq = rt_lookup_handle(st, dq)->dev_ptr;
    rt_lookup_handle(st, dq)->dev_ptr = orig_dq + 4u;
    reject(st, "ERR_INVALID_ARG", cmd);
    rt_lookup_handle(st, dq)->dev_ptr = orig_dq + 8u;
    reject(st, "ERR_INVALID_ARG", cmd);
    rt_lookup_handle(st, dq)->dev_ptr = orig_dq;
    CHECK(dispatch(st, cmd) == 1);

    /* Bug 3: initial launch failure on det IEEE bwd leaves !poisoned; partial (2nd/3rd launch) poisons eagerly. */
    initial_failure(st, cmd);
    partial_case(st, cmd, 2);
    partial_case(st, cmd, 3);

    /* Bug 3 (BF16 TRAIN_BWD det): initial failure on non-accum (prep) and accum (kv) leaves !poisoned; partial poisons. */
    uint64_t bq = allocate(st, DT_BF16, 64), bk = allocate(st, DT_BF16, 64), bv = allocate(st, DT_BF16, 64);
    uint64_t bo = allocate(st, DT_BF16, 64), bdo = allocate(st, DT_BF16, 64);
    char bcmd[384], acmd[400];
    snprintf(bcmd, sizeof(bcmd),
             "FLASH_ATTN_TRAIN_BWD %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu 1 1 1 1 1 64 1 0",
             (unsigned long long)bq, (unsigned long long)bk, (unsigned long long)bv, (unsigned long long)bo,
             (unsigned long long)bdo, (unsigned long long)norm, (unsigned long long)delta,
             (unsigned long long)dq, (unsigned long long)dk, (unsigned long long)dv);
    snprintf(acmd, sizeof(acmd), "%s accum", bcmd);
    initial_failure(st, bcmd);
    partial_case(st, bcmd, 2);
    partial_case(st, bcmd, 3);
    CHECK(dispatch(st, bcmd) == 1); /* populate delta_ready for accum */
    initial_failure(st, acmd);
    partial_case(st, acmd, 2);

    /* Bug 2: unwarmed deterministic XFORM_EMBED_BWD inside CGRAPH_BEGIN marks capture failed (no silent partial graph). */
    CUmodule saved_xdet_mod = st->cu.xform_det_mod;
    CUfunction saved_xdet_fn = st->cu.xform_det_fn;
    st->cu.xform_det_mod = NULL;
    st->cu.xform_det_fn = NULL;
    uint64_t xdout = allocate(st, DT_F32, 16), xids = allocate(st, DT_I32, 4), xdt = allocate(st, DT_F32, 16);
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 2 1 0 1 0 0",
             (unsigned long long)xdout, (unsigned long long)xdt);
    CHECK(dispatch(st, cmd) == 1);
    snprintf(cmd, sizeof(cmd), "XFORM_EMBED_BWD %llu %llu %llu 2 2 2 2 1",
             (unsigned long long)xdout, (unsigned long long)xids, (unsigned long long)xdt);
    reject(st, "ERR_INVALID_ARG", cmd);
    int gid = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(gid == -1 && !st->cu.is_capturing && !st->poisoned);
    if (gid > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, gid)));

    /* Also verify unwarmed xform_mod inside CGRAPH_BEGIN marks capture failed. */
    CUmodule saved_xmod = st->cu.xform_mod;
    st->cu.xform_mod = NULL;
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    snprintf(cmd, sizeof(cmd), "XFORM_SOFTMAX_FWD %llu %llu 2 2 1 0 1 0 0",
             (unsigned long long)xdout, (unsigned long long)xdt);
    reject(st, "ERR_INVALID_ARG", cmd);
    gid = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(gid == -1 && !st->cu.is_capturing && !st->poisoned);
    if (gid > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, gid)));
    st->cu.xform_mod = saved_xmod;
    st->cu.xform_det_mod = saved_xdet_mod;
    st->cu.xform_det_fn = saved_xdet_fn;

    const uint64_t temps[] = {q, k, v, o, dout, norm, delta, dq, dk, dv, bq, bk, bv, bo, bdo, xdout, xids, xdt};
    for (size_t i = 0; i < sizeof(temps) / sizeof(temps[0]); ++i)
        rt_free_slot_idx(st, rt_handle_slot(temps[i]));
    st->deterministic = saved_det;
}

static unsigned r687_tmap_calls;
static CUresult r687_stub_tmap_encode(
    void *out, int dt, uint32_t rank, void *ptr,
    const uint64_t *gdim, const uint64_t *gstr, const uint32_t *box,
    const uint32_t *estr, int interleave, int swizzle, int l2, int oob
) {
    (void)out; (void)dt; (void)rank; (void)ptr; (void)gdim; (void)gstr;
    (void)box; (void)estr; (void)interleave; (void)swizzle; (void)l2; (void)oob;
    ++r687_tmap_calls;
    return CUDA_SUCCESS;
}

static unsigned r687_launch_ex_calls;
static CUresult r687_stub_launch_ex(
    const RtFa4Cg2LaunchConfig *cfg, CUfunction fn, void **params, void **extra
) {
    (void)cfg; (void)fn; (void)params; (void)extra;
    ++r687_launch_ex_calls;
    return CUDA_SUCCESS;
}

static int r687_last_heur_req_p16, r687_last_heur_req_p;
static int r687_heur_overflow_mode;
static cublasStatus_t r687_stub_heur(
    RtLtHandle h, RtLtOp op, RtLtLayout a, RtLtLayout b, RtLtLayout c, RtLtLayout d,
    RtLtPreference pref, int req, RtLtHeuristic *out, int *cnt
) {
    (void)h; (void)op; (void)a; (void)b; (void)c; (void)d;
    bool is_p16 = (pref == (RtLtPreference)(uintptr_t)0x16);
    if (is_p16) r687_last_heur_req_p16 = req;
    else r687_last_heur_req_p = req;
    int base = is_p16 ? 100 : 200;
    for (int i = 0; i < req; ++i) {
        memset(&out[i], 0, sizeof(out[i]));
        out[i].algo.data[0] = (uint64_t)(base + i);
        out[i].state = CUBLAS_STATUS_SUCCESS;
        out[i].workspace_size = (size_t)(i == 0 ? 4096 : 0);
    }
    *cnt = r687_heur_overflow_mode ? (req + 100) : req;
    return CUBLAS_STATUS_SUCCESS;
}

static cublasStatus_t r687_stub_op_set(RtLtOp op, RtLtOpAttr attr, const void *buf, size_t sz) {
    (void)op; (void)attr; (void)buf; (void)sz;
    return CUBLAS_STATUS_SUCCESS;
}

/* Regressions for Blackwell 21a810f286 (FA4 CG2/B256/BWD nwork & TMA overflow, 64-cand BF16
 * cuBLASLt heuristics, deterministic hot-tune has_det_algo & cgraph no-alloc, short sm_arch,
 * and scale8 cgraph-failure marking). */
static void blackwell_21a810_guard_cases(RtState *st) {
    /* 1. FA4 nwork overflow & wraparound bypass (previously signed int64 UB wrapping to 16). */
    int64_t nw = -1;
    CHECK(!rt_fa4_checked_nwork(1369877, 841925761, 8192, 512, &nw));
    CHECK(!rt_fa4_checked_nwork(1369877, 841925761, 8192, 256, &nw));
    CHECK(!rt_fa4_checked_nwork(1369877, 841925761, 8192, 128, &nw));
    CHECK(!rt_fa4_checked_nwork(1, 0x40000000, 512, 512, &nw));
    CHECK(rt_fa4_checked_nwork(1, 0x3FFFFFFF, 512, 512, &nw) && nw == 0x3FFFFFFFLL);
    CHECK(rt_fa4_checked_nwork(2, 4, 1024, 512, &nw) && nw == 16);

    /* 2. FA4 TMA b_stride uint64 wraparound (h=2^30, seq=2^26 -> b_stride=0 < 2^40) & bh > INT32_MAX. */
    RtFa4TensorMap tm;
    memset(&tm, 0, sizeof(tm));
    r687_tmap_calls = 0;
    CHECK(!rt_fa4_cg2_encode_half_tmap(r687_stub_tmap_encode, &tm, (CUdeviceptr)256, 1, 1 << 30, 1 << 26, 1, 128u, 0));
    CHECK(!rt_fa4_cg2_encode_half_tmap(r687_stub_tmap_encode, &tm, (CUdeviceptr)256, 65536, 65536, 128, 0, 128u, 0));
    CHECK(!rt_fa4_cg2_encode_half_tmap(r687_stub_tmap_encode, NULL, (CUdeviceptr)256, 1, 1, 128, 0, 128u, 0));
    CHECK(!rt_fa4_cg2_encode_half_tmap(r687_stub_tmap_encode, &tm, (CUdeviceptr)256, 1, 1, 128, 0, 0u, 0));
    CHECK(r687_tmap_calls == 0);
    CHECK(rt_fa4_cg2_encode_half_tmap(r687_stub_tmap_encode, &tm, (CUdeviceptr)256, 2, 8, 512, 1, 128u, 0));
    CHECK(r687_tmap_calls == 1);

    RtFlashFa4State fake_fs;
    memset(&fake_fs, 0, sizeof(fake_fs));
    fake_fs.tried = true;
    fake_fs.ready = true;
    fake_fs.bwd_ready = true;
    fake_fs.cg2_ready = true;
    fake_fs.num_sms = 152;
    fake_fs.fn_tmap_encode = r687_stub_tmap_encode;
    fake_fs.fn_launch_ex = r687_stub_launch_ex;
    r687_tmap_calls = 0;
    CHECK(!rt_fa4_encode_bf16_tmap(&fake_fs, &tm, (CUdeviceptr)256, 1, 1 << 30, 1 << 26, 1));
    CHECK(!rt_fa4_encode_f32_dq_tmap(&fake_fs, &tm, (CUdeviceptr)256, 1, 1 << 29, 1 << 26, 1));
    CHECK(!rt_fa4_encode_fp8_tmap(&fake_fs, &tm, (CUdeviceptr)256, 65536, 65536, 128));
    CHECK(r687_tmap_calls == 0);

    /* rt_fa4_cg2_enabled must reject non-positive nwork_clusters even when ALIEN_ML_FA4_CG2=1. */
    const char *prev_cg2 = getenv("ALIEN_ML_FA4_CG2");
    char saved_cg2[32] = {0};
    if (prev_cg2) snprintf(saved_cg2, sizeof(saved_cg2), "%s", prev_cg2);
    CHECK(setenv("ALIEN_ML_FA4_CG2", "1", 1) == 0);
    CHECK(!rt_fa4_cg2_enabled(256, 0));
    CHECK(!rt_fa4_cg2_enabled(512, -4));
    CHECK(rt_fa4_cg2_enabled(256, 1));
    if (prev_cg2) (void)setenv("ALIEN_ML_FA4_CG2", saved_cg2, 1);
    else (void)unsetenv("ALIEN_ML_FA4_CG2");

    /* Live dispatcher calls with synthetic ready FA4 state: overflow, NULL output, misaligned lse/norm/delta. */
    RtFlashB128State fake_bs;
    memset(&fake_bs, 0, sizeof(fake_bs));
    fake_bs.fa4_state = &fake_fs;
    void *saved_b128 = st->flash_b128_state;
    bool saved_mock = st->cu.is_mock;
    st->flash_b128_state = &fake_bs;
    st->cu.is_mock = false;
    r687_tmap_calls = 0;
    r687_launch_ex_calls = 0;
    CHECK(rt_fa4_sm100_try_bf16_fwd(st, 256, 512, 768, 1024, 1280, 1536,
                                    1369877, 841925761, 1, 8192, 128, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_bf16_fwd(st, 256, 512, 768, 0, 1280, 0,
                                    1, 8, 8, 512, 512, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_bf16_fwd(st, 256, 512, 768, 1024, 258, 0,
                                    1, 8, 8, 512, 512, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_fp8_fwd(st, 256, 512, 768, 1024, 1280,
                                   1369877, 841925761, 1, 8192, 128, 128, 0.0883883476f, 1.0f, 1,
                                   code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_fp8_fwd(st, 256, 512, 768, 0, 1280,
                                   1, 8, 8, 512, 512, 128, 0.0883883476f, 1.0f, 1,
                                   code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_bf16_bwd(st, 256, 512, 768, 1024, 1280, 1536, 1792, 2048, 2304,
                                    1369877, 841925761, 1, 512, 8192, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_bf16_bwd(st, 256, 512, 768, 1024, 0, 1536, 1792, 2048, 2304,
                                    1, 8, 8, 512, 512, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(rt_fa4_sm100_try_bf16_bwd(st, 256, 512, 768, 1024, 1282, 1536, 1792, 2048, 2304,
                                    1, 8, 8, 512, 512, 128, 0.0883883476f, 1, 0,
                                    code, message, sizeof(message)) == 0);
    CHECK(r687_tmap_calls == 0 && r687_launch_ex_calls == 0);
    st->flash_b128_state = saved_b128;
    st->cu.is_mock = saved_mock;

    /* 3. cuBLASLt 64-candidate BF16/FP16 heuristics (no 32-cand truncation) + cnt clamping. */
    struct RtCublasLt mock_lt;
    memset(&mock_lt, 0, sizeof(mock_lt));
    mock_lt.handle = (RtLtHandle)(uintptr_t)0x1;
    mock_lt.pref = (RtLtPreference)(uintptr_t)0x32;
    mock_lt.pref16 = (RtLtPreference)(uintptr_t)0x16;
    mock_lt.heuristic = r687_stub_heur;
    mock_lt.op_set = r687_stub_op_set;
    RtLtEntry bf_entry;
    memset(&bf_entry, 0, sizeof(bf_entry));
    bf_entry.key.m = 128; bf_entry.key.n = 128; bf_entry.key.k = 128;
    bf_entry.key.dtype = DT_BF16;
    bf_entry.key.ep = RT_LT_NONE;
    RtLtHeuristic cands[RT_LT_PLAIN_CANDIDATES];
    int got_cnt = 0;
    r687_last_heur_req_p16 = 0;
    r687_last_heur_req_p = 0;
    r687_heur_overflow_mode = 0;
    CHECK(rt_lt_heuristics(&mock_lt, &bf_entry, cands, RT_LT_PLAIN_CANDIDATES, &got_cnt) == CUBLAS_STATUS_SUCCESS);
    CHECK(got_cnt == RT_LT_PLAIN_CANDIDATES && r687_last_heur_req_p16 == 48 && r687_last_heur_req_p == 64);
    r687_heur_overflow_mode = 1;
    CHECK(rt_lt_heuristics(&mock_lt, &bf_entry, cands, RT_LT_PLAIN_CANDIDATES, &got_cnt) == CUBLAS_STATUS_SUCCESS);
    CHECK(got_cnt == RT_LT_PLAIN_CANDIDATES);
    r687_heur_overflow_mode = 0;

    /* 4. rt_lt_maybe_tune_hot must populate det_algo / has_det_algo on cold-bucket entries,
     * and rt_cublaslt_tune_pending_for_cgraph must not allocate scratch under SET_DETERMINISTIC 1. */
    struct RtCublasLt *saved_lt = st->cublaslt;
    bool saved_det = st->deterministic;
    st->cublaslt = &mock_lt;
    st->deterministic = false;
    RtLtStreamBufs dummy_bufs;
    memset(&dummy_bufs, 0, sizeof(dummy_bufs));
    bf_entry.op = (RtLtOp)(uintptr_t)0x2;
    bf_entry.used = 1;
    mock_lt.clock = 1;
    bf_entry.tune_done = false;
    bf_entry.has_det_algo = false;
    CHECK(rt_lt_maybe_tune_hot(st, &dummy_bufs, &bf_entry, true, NULL, NULL, NULL, NULL, NULL,
                               code, message, sizeof(message)));
    CHECK(bf_entry.has_det_algo && bf_entry.det_algo.data[0] == 100u && bf_entry.det_workspace_size == 4096u);

    mock_lt.entries[0] = bf_entry;
    mock_lt.entries[0].key.m = 2048; mock_lt.entries[0].key.n = 2048; mock_lt.entries[0].key.k = 2048;
    mock_lt.entries[0].key.lda = 2048; mock_lt.entries[0].key.ldb = 2048; mock_lt.entries[0].key.ldc = 2048;
    mock_lt.entries[0].tune_done = false;
    mock_lt.entries[0].det_workspace_size = 0;
    mock_lt.entries[0].workspace_size = 0;
    uint64_t prev_scratch_allocs = st->lt_tune_scratch_allocs;
    st->deterministic = true;
    st->cu.is_mock = false;
    CHECK(rt_cublaslt_tune_pending_for_cgraph(st));
    CHECK(st->lt_tune_scratch_allocs == prev_scratch_allocs);
    st->cu.is_mock = saved_mock;
    st->deterministic = saved_det;
    st->cublaslt = saved_lt;

    /* 5. Short st->sm_arch must not read past NUL in rt_cuda_flash_prepare. */
    RtState *short_st = (RtState *)calloc(1, sizeof(*short_st));
    CHECK(short_st != NULL);
    if (short_st) {
        short_st->is_cuda = true;
        short_st->cu.loaded = true;
        short_st->cu.is_mock = false;
        short_st->sm_arch[0] = '\0';
        code[0] = message[0] = '\0';
        CHECK(!rt_cuda_flash_prepare(short_st, code, message, sizeof(message)));
        CHECK(strcmp(code, "ERR_UNSUPPORTED") == 0);
        free(short_st);
    }

    /* 6. rt_cuda_8gpu_scale launch failure during CUDA Graph capture must mark capture failed. */
    uint64_t s_oa = allocate(st, DT_F32, 64), s_la = allocate(st, DT_F32, 4);
    uint64_t s_ob = allocate(st, DT_F32, 64), s_lb = allocate(st, DT_F32, 4);
    uint64_t s_nm = allocate(st, DT_F32, 8);
    char scmd[256], spay[64];
    const char *scale_cmds[4];
    char c0[128], c1[128], c2[128], c3[128];
    snprintf(c0, sizeof(c0), "SCALE8_ADD_INPLACE %llu %llu 16", (unsigned long long)s_oa, (unsigned long long)s_ob);
    snprintf(c1, sizeof(c1), "RING_ATTN_MERGE %llu %llu %llu %llu 4 16",
             (unsigned long long)s_oa, (unsigned long long)s_la, (unsigned long long)s_ob, (unsigned long long)s_lb);
    snprintf(c2, sizeof(c2), "RING_ATTN_LSE_TO_NORM %llu %llu 4 0",
             (unsigned long long)s_la, (unsigned long long)s_nm);
    snprintf(c3, sizeof(c3), "RING_ATTN_SLICE_SEQ %llu %llu 1 4 4 0 0 4 16",
             (unsigned long long)s_oa, (unsigned long long)s_ob);
    scale_cmds[0] = c0; scale_cmds[1] = c1; scale_cmds[2] = c2; scale_cmds[3] = c3;
    CHECK(rt_scale8_ensure_mod(st, code, message, sizeof(message)));
    for (int ci = 0; ci < 4; ++ci) {
        CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
        snprintf(scmd, sizeof(scmd), "REQ 1 %s", scale_cmds[ci]);
        char *stoks[32], *ssave = NULL;
        int sn = 0;
        for (char *p = strtok_r(scmd, " ", &ssave); p && sn < 32; p = strtok_r(NULL, " ", &ssave))
            stoks[sn++] = p;
        fail_on = launches + 1;
        CHECK(rt_cuda_8gpu_scale_try_dispatch(st, stoks[2], stoks, sn, spay, sizeof(spay),
                                              code, message, sizeof(message)) == -1);
        fail_on = 0;
        int sgid = rt_cgraph_end(st, code, message, sizeof(message));
        CHECK(sgid == -1 && !st->cu.is_capturing && !st->poisoned);
        if (sgid > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, sgid)));
    }
    const uint64_t stemps[] = {s_oa, s_la, s_ob, s_lb, s_nm};
    for (size_t i = 0; i < sizeof(stemps) / sizeof(stemps[0]); ++i)
        rt_free_slot_idx(st, rt_handle_slot(stemps[i]));
}

static unsigned g_r709_unloads;
static CUresult r709_mock_unload(CUmodule m) {
    (void)m;
    ++g_r709_unloads;
    return CUDA_SUCCESS;
}

static void r709_c11_safety_cases(RtState *st) {
    /* 1. rt_cuda_flash_capture_slots must handle > RT_FLASH_NSLOTS (11) unique handles without stack overflow. */
    CHECK(rt_cgraph_begin(st, code, message, sizeof(message)));
    uint64_t many[24];
    for (int i = 0; i < 20; ++i) many[i] = (uint64_t)(1000 + i);
    many[20] = 0;
    many[21] = 1005;
    many[22] = 1019;
    many[23] = 0;
    CHECK(rt_cuda_flash_capture_slots(st, many, 24, code, message, sizeof(message)));
    CHECK(rt_cuda_flash_capture_slots(st, many, 0, code, message, sizeof(message)));
    CHECK(rt_cuda_flash_capture_slots(st, many, -1, code, message, sizeof(message)));
    RtCudaGraph *cg = &st->cgraphs[st->cu.capturing_gid];
    CHECK(cg->n_flash_handles == 20u);
    int gid = rt_cgraph_end(st, code, message, sizeof(message));
    CHECK(gid > 0);
    if (gid > 0) CHECK(rt_cgraph_discard(st, rt_cgraph_lookup_slot(st, gid)));

    /* 2. rt_ann_ops.h reserve/minq/visited must fail closed on negative or > RT_ANN_MAX_NTOTAL / INT64_MAX inputs. */
    RtAnnIndex ix;
    memset(&ix, 0, sizeof(ix));
    ix.d = 16;
    ix.type = RT_ANN_HNSW;
    ix.hnsw.M0 = 16;
    CHECK(!rt_ann_hnsw_reserve(&ix, -1));
    CHECK(!rt_ann_hnsw_reserve(&ix, RT_ANN_MAX_NTOTAL + 1));
    CHECK(!rt_ann_hnsw_reserve(&ix, INT64_MAX));
    CHECK(ix.hnsw.cap == 0 && ix.hnsw.vec == NULL);
    RtAnnList lst;
    memset(&lst, 0, sizeof(lst));
    ix.type = RT_ANN_IVF_FLAT;
    CHECK(!rt_ann_list_reserve(&ix, &lst, -1));
    CHECK(!rt_ann_list_reserve(&ix, &lst, RT_ANN_MAX_NTOTAL + 1));
    CHECK(!rt_ann_list_reserve(&ix, &lst, INT64_MAX));
    CHECK(lst.cap == 0 && lst.vec == NULL);
    RtAnnMinQ mq;
    memset(&mq, 0, sizeof(mq));
    mq.n = mq.cap = (INT64_MAX / 2) + 1;
    CHECK(!rt_ann_minq_push(&mq, 1.0f, 0));
    CHECK(!rt_ann_visited_prepare(&ix, 0, -1));
    CHECK(!rt_ann_visited_prepare(&ix, 0, INT64_MAX));
    CHECK(ix.visited[0] == NULL && ix.visited_cap[0] == 0);

    /* 3. rt_jag_align / rt_jag_ws must reject size_t wraparound near SIZE_MAX instead of wrapping to 0. */
    CHECK(rt_jag_align(SIZE_MAX) == SIZE_MAX);
    CHECK(rt_jag_align(SIZE_MAX - 100u) == SIZE_MAX);
    RtJagState jst;
    memset(&jst, 0, sizeof(jst));
    CUdeviceptr ws_out = 0;
    CHECK(!rt_jag_ws(st, &jst, SIZE_MAX - 100u, &ws_out, code, message, sizeof(message)));
    CHECK(strcmp(code, "ERR_OOM") == 0 && ws_out == 0);

    /* 4. rt_kvx_cleanup must unload g_kvx.mod when init fails before kv_stream/ready are set. */
    CUresult (*saved_unload)(CUmodule) = st->cu.cuModuleUnload;
    st->cu.cuModuleUnload = r709_mock_unload;
    g_r709_unloads = 0;
    memset(&g_kvx, 0, sizeof(g_kvx));
    g_kvx.mod = (CUmodule)(void *)&g_kvx;
    rt_kvx_cleanup(st);
    CHECK(g_r709_unloads == 1u && g_kvx.mod == NULL);
    st->cu.cuModuleUnload = saved_unload;

    /* 5. rt_awq_symgptq_lookup must reject overlong prefixes instead of silently truncating & colliding. */
    RtStFile sf;
    memset(&sf, 0, sizeof(sf));
    char long_pfx[600];
    memset(long_pfx, 'a', sizeof(long_pfx) - 1u);
    long_pfx[sizeof(long_pfx) - 1u] = '\0';
    int iw = 0, iz = 0, isc = 0, igi = 0;
    uint64_t on = 0, ok = 0;
    code[0] = message[0] = '\0';
    CHECK(!rt_awq_symgptq_lookup(&sf, long_pfx, 0, 0, &iw, &iz, &isc, &igi, &on, &ok, code, message, sizeof(message)));
    CHECK(strcmp(code, "ERR_INVALID_ARG") == 0);
}

static void mock_cases(RtState *st) {
    ptx_oracles();
    launch_saved = st->cu.cuLaunchKernel;
    st->cu.cuLaunchKernel = launch_probe;
    uint64_t h[] = {allocate(st, DT_F32, 16), allocate(st, DT_F32, 16), allocate(st, DT_F32, 16),
                    allocate(st, DT_F32, 16), allocate(st, DT_I32, 4)};
    xform_cases(st, h);
    xform_more_aliases(st, h);
    flash_cases(st);
    partial_cases(st, h);
    single_capture_cases(st, h);
    gemm_restore_case(st, h);
    qcomms_capture_case(st, h);
    multimodal_and_spec_guard_cases(st);
    wave19_r2_audit_cases(st);
    fp4_res_rmsnorm_quant_alias_cases(st);
    r575_pin_cases(st);
    r575_fix_pin_cases(st);
    r589_pin_cases(st);
    r589_fix_pin_cases(st);
    r327_sampling_and_quant_cases(st);
    r327_paged_and_xform_cases(st);
    pretrain_optim_safetensors_cases(st);
    det_bwd_guard_cases(st);
    blackwell_21a810_guard_cases(st);
    r709_c11_safety_cases(st);
    for (unsigned i = 0; i < sizeof(h) / sizeof(h[0]); ++i) rt_free_slot_idx(st, rt_handle_slot(h[i]));
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    bool live = strcmp(argv[1], "--gpu") == 0;
    if (!live && (setenv("ALIEN_ML_ALLOW_MOCK", "1", 1) != 0 ||
                  setenv("ALIEN_ML_CUDA_LIB", argv[1], 1) != 0)) return 2;
    RtState *st = calloc(1, sizeof(*st));
    if (!st || !rt_cuda_init(st, true, 0, message, sizeof(message))) {
        fprintf(stderr, "CUDA init: %s\n", message);
        free(st);
        return 2;
    }
    if (live) {
        CHECK(!st->cu.is_mock);
        live_xform(st);
        live_xform_attention(st);
        live_flash_interior(st);
        for (int d = 32; d <= 128; d *= 2) {
            live_flash(st, DT_F32, d);
            live_flash(st, DT_BF16, d);
        }
    } else {
        mock_cases(st);
    }
    CHECK(st->active_handles == 0 && st->active_bytes == 0);
    rt_cuda_shutdown(st);
    free(st);
    if (!failures) printf("PASS: FlashAttention/XForm %s; active_handles=0\n", live ? "live numerics" : "mock and PTX oracles");
    return failures != 0;
}
