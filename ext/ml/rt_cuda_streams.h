#ifndef ALIEN_ML_RT_CUDA_STREAMS_H
#define ALIEN_ML_RT_CUDA_STREAMS_H

#include "rt_common.h"

/* -------------------------------------------------------------------------
 * Multi-Stream CUDA Concurrency, Cross-Stream Events & Async Bucketed NCCL
 *
 * Provides:
 *   - Non-blocking priority CUDA stream pool (RT_MAX_STREAMS = 16; sid 0 = default,
 *     1..15 = user streams, -1 = dedicated high-priority NCCL comm stream)
 *   - Cross-stream CUDA event pool (RT_MAX_EVENTS = 64; eid 1..63, 0 = none)
 *   - Dynamic driver loading for cuStreamCreateWithPriority, cuCtxGetStreamPriorityRange,
 *     cuStreamWaitEvent, cuMemHostAlloc, cuMemFreeHost (zero SDK header dependency)
 *   - Async non-blocking NCCL collectives on dedicated high-priority comm_stream:
 *     NCCL_ALLREDUCE_ASYNC, NCCL_ALLGATHER_ASYNC, NCCL_REDUCESCATTER_ASYNC,
 *     NCCL_BROADCAST_ASYNC, NCCL_COMM_SYNC
 *   - Fused PTX 7.0 multi-tensor bucket pack/unpack (u64/u32/u16/u8, sm_80/sm_90 0 spills)
 *     + pinned metadata ring buffer for zero-stall async bucketed DDP AllReduce
 *     (NCCL_BUCKET_ALLREDUCE_ASYNC / NCCL_BUCKET_ALLREDUCE_OUT_ASYNC)
 * ------------------------------------------------------------------------- */

#define RT_MAX_STREAMS 16
#define RT_MAX_EVENTS 64
#define RT_MAX_BUCKET_TENSORS 512
#define RT_BUCKET_RING 16
#define RT_CU_STREAM_NON_BLOCKING 0x1u

typedef struct {
    CUstream stream;
    uint64_t seq;
} RtCommLane;

typedef struct {
    bool syms_loaded;
    CUresult (*cuStreamCreateWithPriority)(CUstream *, unsigned int, int);
    CUresult (*cuCtxGetStreamPriorityRange)(int *, int *);
    CUresult (*cuStreamWaitEvent)(CUstream, CUevent, unsigned int);
    CUresult (*cuMemHostAlloc)(void **, size_t, unsigned int);
    CUresult (*cuMemFreeHost)(void *);
    int prio_least;
    int prio_greatest;

    CUstream default_stream;
    int active_sid; /* 0 = default, 1..RT_MAX_STREAMS-1 = user, -1 = comm */

    CUstream streams[RT_MAX_STREAMS];
    bool stream_used[RT_MAX_STREAMS];

    CUstream comm_stream;
    bool has_comm_stream;

    /* Dedicated non-blocking copy streams and handoff events for async bulk H2D/D2H overlap */
    CUstream h2d_stream;
    CUstream d2h_stream;
    CUevent h2d_done_ev;
    CUevent d2h_ready_ev;
    CUevent d2h_done_ev;
    CUevent comp_done_ev;
    bool has_copy_streams;

    CUevent events[RT_MAX_EVENTS];
    bool event_used[RT_MAX_EVENTS];
    bool event_recorded[RT_MAX_EVENTS];

    /* Built-in PTX 7.0 fused bucket pack/unpack module */
    CUmodule bucket_mod;
    CUfunction fn_pack_u64;
    CUfunction fn_unpack_u64;
    CUfunction fn_pack_u32;
    CUfunction fn_unpack_u32;
    CUfunction fn_pack_u16;
    CUfunction fn_unpack_u16;
    CUfunction fn_pack_u8;
    CUfunction fn_unpack_u8;

    /* Persistent flat bucket staging buffer on GPU */
    CUdeviceptr flat_buf;
    size_t flat_cap_bytes;

    /* Ring of pinned-host + device metadata buffers for non-blocking bucket launches */
    void *pinned_meta[RT_BUCKET_RING];
    bool meta_is_pinned[RT_BUCKET_RING];
    CUdeviceptr dev_meta[RT_BUCKET_RING];
    CUevent meta_ev[RT_BUCKET_RING];
    bool meta_in_flight[RT_BUCKET_RING];
    int meta_ring_idx;
    bool meta_ready;
    bool meta_needs_drain; /* an accepted HtoD could not be fenced */

    /* Blocks the full device pool could not cache while the comm stream was busy; freed once
     * it is idle (rt_streams_release_dev, rt_streams_drain_all) or at shutdown. */
    CUdeviceptr *parked; /* grows on demand; freed in rt_cuda_streams_shutdown */
    int n_parked;
    int parked_cap;

    /* Per-group non-blocking comm lanes (Wave 6 4D/8-GPU async overlap) */
    RtCommLane lanes[RT_MAX_DIST_GROUPS];
    CUevent lane_join_ev[RT_MAX_DIST_GROUPS];
    uint64_t comm_seq;
    bool event_captured[RT_MAX_EVENTS];
    uint64_t event_dep[RT_MAX_EVENTS][1];
    CUevent range_pre_ev;
    CUevent range_post_ev;

    /* Per-capture side-stream fork/join DAG tracker (prevents CUDA error 904 at CGRAPH_END) */
    uint64_t cap_dag_seq;
    uint64_t cap_work_seq[RT_MAX_STREAMS + 1];
    uint64_t cap_joined_seq[RT_MAX_STREAMS + 1];
    int ev_cap_src_idx[RT_MAX_EVENTS];
    uint64_t ev_cap_rec_seq[RT_MAX_EVENTS];
} RtCudaStreamsState;

static RtDistGroup *g_rt_comm_abort_owner;
static bool g_rt_join_expired;
static char g_rt_sync_errmsg[256];

/* -------------------------------------------------------------------------
 * Built-in PTX 7.0 Fused Multi-Tensor Bucket Pack & Unpack Kernels
 *
 * Each thread maps global word index `idx` via O(log2(n)) binary search over
 * strictly increasing prefix offsets `offs[0..n]` (with `offs[0]=0, offs[n]=total`)
 * to `(tensor_id, local_idx)` and copies 1 word (u64/u32/u16/u8).
 * Compiles with 0 spills on both sm_80 and sm_90.
 * ------------------------------------------------------------------------- */

#define RT_BUCKET_PTX_KERNEL(NAME, SHIFT_STR, VAL_REG_DECL, COPY_STR) \
    ".visible .entry " NAME "(\n" \
    "  .param .u64 p_flat, .param .u64 p_ptrs, .param .u64 p_offs,\n" \
    "  .param .s32 p_n, .param .u64 p_total\n" \
    ") {\n" \
    "  .reg .pred %p<4>;\n" \
    "  .reg .s32 %r<6>;\n" \
    "  .reg .u32 %u<4>;\n" \
    "  .reg .u64 %rd<16>;\n" \
    VAL_REG_DECL \
    "  ld.param.u64 %rd0, [p_flat];\n" \
    "  ld.param.u64 %rd1, [p_ptrs];\n" \
    "  ld.param.u64 %rd2, [p_offs];\n" \
    "  ld.param.s32 %r0, [p_n];\n" \
    "  ld.param.u64 %rd3, [p_total];\n" \
    "  mov.u32 %u0, %ctaid.x; mov.u32 %u1, %ntid.x; mov.u32 %u2, %tid.x;\n" \
    "  cvt.u64.u32 %rd4, %u0; cvt.u64.u32 %rd5, %u1; cvt.u64.u32 %rd6, %u2;\n" \
    "  mad.lo.u64 %rd7, %rd4, %rd5, %rd6;\n" \
    "  setp.ge.u64 %p0, %rd7, %rd3;\n" \
    "  @%p0 bra L_END;\n" \
    "  mov.s32 %r1, 0;\n" \
    "  mov.s32 %r2, %r0;\n" \
    "L_BS:\n" \
    "  add.s32 %r3, %r1, 1;\n" \
    "  setp.ge.s32 %p1, %r3, %r2;\n" \
    "  @%p1 bra L_FOUND;\n" \
    "  add.s32 %r3, %r1, %r2;\n" \
    "  shr.s32 %r3, %r3, 1;\n" \
    "  cvt.u64.s32 %rd8, %r3;\n" \
    "  shl.b64 %rd9, %rd8, 3;\n" \
    "  add.u64 %rd10, %rd2, %rd9;\n" \
    "  ld.global.nc.u64 %rd11, [%rd10];\n" \
    "  setp.le.u64 %p2, %rd11, %rd7;\n" \
    "  @%p2 mov.s32 %r1, %r3;\n" \
    "  @!%p2 mov.s32 %r2, %r3;\n" \
    "  bra L_BS;\n" \
    "L_FOUND:\n" \
    "  cvt.u64.s32 %rd8, %r1;\n" \
    "  shl.b64 %rd9, %rd8, 3;\n" \
    "  add.u64 %rd10, %rd2, %rd9;\n" \
    "  ld.global.nc.u64 %rd11, [%rd10];\n" \
    "  add.u64 %rd12, %rd1, %rd9;\n" \
    "  ld.global.nc.u64 %rd13, [%rd12];\n" \
    "  sub.u64 %rd14, %rd7, %rd11;\n" \
    SHIFT_STR \
    "  add.u64 %rd13, %rd13, %rd14;\n" \
    "  add.u64 %rd12, %rd0, %rd15;\n" \
    COPY_STR \
    "L_END:\n" \
    "  ret;\n" \
    "}\n"

static const char RT_CUDA_STREAMS_BUCKET_PTX[] =
    ".version 7.0\n"
    ".target sm_80\n"
    ".address_size 64\n\n"
    RT_BUCKET_PTX_KERNEL("alien_bucket_pack_u64",
        "  shl.b64 %rd14, %rd14, 3;\n  shl.b64 %rd15, %rd7, 3;\n",
        "  .reg .u64 %v0;\n",
        "  ld.global.u64 %v0, [%rd13];\n  st.global.u64 [%rd12], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_unpack_u64",
        "  shl.b64 %rd14, %rd14, 3;\n  shl.b64 %rd15, %rd7, 3;\n",
        "  .reg .u64 %v0;\n",
        "  ld.global.u64 %v0, [%rd12];\n  st.global.u64 [%rd13], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_pack_u32",
        "  shl.b64 %rd14, %rd14, 2;\n  shl.b64 %rd15, %rd7, 2;\n",
        "  .reg .u32 %v0;\n",
        "  ld.global.u32 %v0, [%rd13];\n  st.global.u32 [%rd12], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_unpack_u32",
        "  shl.b64 %rd14, %rd14, 2;\n  shl.b64 %rd15, %rd7, 2;\n",
        "  .reg .u32 %v0;\n",
        "  ld.global.u32 %v0, [%rd12];\n  st.global.u32 [%rd13], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_pack_u16",
        "  shl.b64 %rd14, %rd14, 1;\n  shl.b64 %rd15, %rd7, 1;\n",
        "  .reg .u16 %v0;\n",
        "  ld.global.u16 %v0, [%rd13];\n  st.global.u16 [%rd12], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_unpack_u16",
        "  shl.b64 %rd14, %rd14, 1;\n  shl.b64 %rd15, %rd7, 1;\n",
        "  .reg .u16 %v0;\n",
        "  ld.global.u16 %v0, [%rd12];\n  st.global.u16 [%rd13], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_pack_u8",
        "  mov.u64 %rd15, %rd7;\n",
        "  .reg .u16 %v0;\n",
        "  ld.global.u8 %v0, [%rd13];\n  st.global.u8 [%rd12], %v0;\n")
    RT_BUCKET_PTX_KERNEL("alien_bucket_unpack_u8",
        "  mov.u64 %rd15, %rd7;\n",
        "  .reg .u16 %v0;\n",
        "  ld.global.u8 %v0, [%rd12];\n  st.global.u8 [%rd13], %v0;\n");

/* -------------------------------------------------------------------------
 * Lazy State Init, Dynamic Symbol Loading & Teardown
 * ------------------------------------------------------------------------- */

static void rt_streams_load_opt_sym(void *h, const char *name, void *dst) {
    void *sym = dlsym(h, name);
    if (sym) memcpy(dst, &sym, sizeof(sym));
}

static bool rt_streams_sync_handle(RtState *st, CUstream s, char *errcode, char *errbuf, size_t errsz);

/* The stream pool alone, for the daemon-ordered bulk copy streams (rt_streams_ensure_copy); every other
 * stream feature goes through rt_streams_ensure. */
static RtCudaStreamsState *rt_streams_pool(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded) {
        if (errcode) strcpy(errcode, "ERR_NO_CUDA");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "CUDA streams require --backend cuda");
        return NULL;
    }
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    if (!ss) {
        /* Small bulk uploads stay async on the default stream while no other stream
         * exists. Drain them once before the first non-blocking stream can read the
         * tensors (graph capture already synced the stream before it began). */
        if (!st->cu.is_capturing && !rt_streams_sync_handle(st, st->cu.stream, errcode, errbuf, errsz)) {
            return NULL;
        }
        ss = (RtCudaStreamsState *)calloc(1, sizeof(RtCudaStreamsState));
        if (!ss) {
            if (errcode) strcpy(errcode, "ERR_OOM");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "failed to allocate stream pool state");
            return NULL;
        }
        ss->default_stream = st->cu.stream;
        ss->active_sid = 0;
        st->streams_state = ss;
    }
    if (!ss->syms_loaded && st->cu.dl_handle) {
        rt_streams_load_opt_sym(st->cu.dl_handle, "cuStreamCreateWithPriority", &ss->cuStreamCreateWithPriority);
        rt_streams_load_opt_sym(st->cu.dl_handle, "cuCtxGetStreamPriorityRange", &ss->cuCtxGetStreamPriorityRange);
        rt_streams_load_opt_sym(st->cu.dl_handle, "cuStreamWaitEvent", &ss->cuStreamWaitEvent);
        rt_streams_load_opt_sym(st->cu.dl_handle, "cuMemHostAlloc", &ss->cuMemHostAlloc);
        rt_streams_load_opt_sym(st->cu.dl_handle, "cuMemFreeHost", &ss->cuMemFreeHost);
        ss->prio_least = 0;
        ss->prio_greatest = 0;
        if (ss->cuCtxGetStreamPriorityRange) {
            int lp = 0, gp = 0;
            if (ss->cuCtxGetStreamPriorityRange(&lp, &gp) == CUDA_SUCCESS && gp <= lp) {
                ss->prio_least = lp;
                ss->prio_greatest = gp;
            }
        }
        ss->syms_loaded = true;
    }
    return ss;
}

/* User streams, events, comm-stream collectives and the other stream features can run client work that reads
 * tensors with no ordering against the default stream, so small bulk uploads stay joined once any of them exists
 * (rt_bulk_copy). The pool itself may already exist for the bulk copy streams alone, while uploads are still queued
 * on the default stream: join those once, at that transition, as pool creation does. */
static RtCudaStreamsState *rt_streams_ensure(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    bool fresh = st && !st->streams_state;
    RtCudaStreamsState *ss = rt_streams_pool(st, errcode, errbuf, errsz);
    if (ss && !st->has_user_streams) {
        if (!fresh && !st->cu.is_capturing && !rt_streams_sync_handle(st, st->cu.stream, errcode, errbuf, errsz))
            return NULL;
        st->has_user_streams = true;
    }
    return ss;
}

static bool rt_streams_create_raw(RtState *st, RtCudaStreamsState *ss, int prio,
                                  CUstream *out_stream, char *errcode, char *errbuf, size_t errsz) {
    CUstream s = NULL;
    CUresult r = CUDA_SUCCESS;
    if (ss->cuStreamCreateWithPriority) {
        int clamped = prio;
        if (clamped < ss->prio_greatest) clamped = ss->prio_greatest;
        if (clamped > ss->prio_least) clamped = ss->prio_least;
        r = ss->cuStreamCreateWithPriority(&s, RT_CU_STREAM_NON_BLOCKING, clamped);
    } else if (st->cu.cuStreamCreate) {
        r = st->cu.cuStreamCreate(&s, RT_CU_STREAM_NON_BLOCKING);
        if (r != CUDA_SUCCESS) {
            r = st->cu.cuStreamCreate(&s, 0);
        }
    } else {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "cuStreamCreate not available");
        return false;
    }
    if (r != CUDA_SUCCESS || !s) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "stream creation failed: %d", r);
        return false;
    }
    *out_stream = s;
    return true;
}

static bool rt_streams_ensure_comm(RtState *st, RtCudaStreamsState *ss,
                                   char *errcode, char *errbuf, size_t errsz) {
    if (ss->has_comm_stream && ss->comm_stream) return true;
    /* Dedicated non-blocking highest-priority stream for NCCL overlap */
    if (!rt_streams_create_raw(st, ss, ss->prio_greatest, &ss->comm_stream, errcode, errbuf, errsz)) {
        return false;
    }
    ss->has_comm_stream = true;
    return true;
}

static bool rt_streams_resolve(RtState *st, RtCudaStreamsState *ss, int sid,
                               CUstream *out_stream, char *errcode, char *errbuf, size_t errsz) {
    if (sid == 0) {
        *out_stream = ss->default_stream;
        return true;
    }
    if (sid == -2) {
        *out_stream = st->cu.stream;
        return true;
    }
    if (sid == -1) {
        if (!rt_streams_ensure_comm(st, ss, errcode, errbuf, errsz)) return false;
        if (!st->cu.is_capturing) {
            for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
                if (ss->lanes[i].stream && ss->lanes[i].stream != ss->comm_stream) {
                    if (!ss->cuStreamWaitEvent || !st->cu.cuEventRecord ||
                        (!ss->lane_join_ev[i] && !st->cu.cuEventCreate)) {
                        if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                        if (errbuf && errsz > 0) {
                            snprintf(errbuf, errsz, "comm lane %d join unavailable: missing CUDA event/wait symbol", i);
                        }
                        return false;
                    }
                    if (!ss->lane_join_ev[i]) {
                        CUresult r = st->cu.cuEventCreate(&ss->lane_join_ev[i], 2u);
                        if (r != CUDA_SUCCESS) {
                            ss->lane_join_ev[i] = NULL;
                            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                            if (errbuf && errsz > 0) {
                                snprintf(errbuf, errsz, "cuEventCreate(lane_join_ev[%d]) failed: %d", i, (int)r);
                            }
                            return false;
                        }
                    }
                    CUresult r = st->cu.cuEventRecord(ss->lane_join_ev[i], ss->lanes[i].stream);
                    if (r != CUDA_SUCCESS) {
                        if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                        if (errbuf && errsz > 0) {
                            snprintf(errbuf, errsz, "cuEventRecord(lane_join_ev[%d]) failed: %d", i, (int)r);
                        }
                        return false;
                    }
                    r = ss->cuStreamWaitEvent(ss->comm_stream, ss->lane_join_ev[i], 0);
                    if (r != CUDA_SUCCESS) {
                        if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                        if (errbuf && errsz > 0) {
                            snprintf(errbuf, errsz, "cuStreamWaitEvent(comm, lane_join_ev[%d]) failed: %d", i, (int)r);
                        }
                        return false;
                    }
                }
            }
        }
        *out_stream = ss->comm_stream;
        return true;
    }
    if (sid >= 1 && sid < RT_MAX_STREAMS && ss->stream_used[sid] && ss->streams[sid]) {
        *out_stream = ss->streams[sid];
        return true;
    }
    strcpy(errcode, "ERR_INVALID_ARG");
    snprintf(errbuf, errsz, "invalid stream id: %d", sid);
    return false;
}

static bool rt_streams_sync_handle(RtState *st, CUstream s, char *errcode, char *errbuf, size_t errsz) {
    if (!s) return true;
    CUresult r = st->cu.cuStreamSynchronize(s);
    if (r != CUDA_SUCCESS) {
        st->poisoned = true;
        if (errcode) strcpy(errcode, "ERR_SESSION_POISONED");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuStreamSynchronize failed: %d", r);
        return false;
    }
    st->cuda_syncs++;
    return true;
}

static bool rt_streams_ensure_lane(RtState *st, RtCudaStreamsState *ss, int pg_id,
                                   char *errcode, char *errbuf, size_t errsz);

/* Waits for the comm stream; only teardown may abort every group to make progress.
 * In an ordinary RPC, timeout leaves the work and communicator intact for a later retry. */
static bool rt_streams_wait_comm(RtState *st, bool teardown) {
    if (!st || !st->is_cuda || !st->cu.loaded) return true;
    if (st->poisoned) return false;
    RtCudaStreamsState *ss = st->streams_state ? (RtCudaStreamsState *)st->streams_state : NULL;
    bool has_ss_comm = (ss && ss->has_comm_stream && ss->comm_stream);
    bool has_pg_comm = false;
    int64_t timeout = 0;
    bool has_nccl = false;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        const RtDistGroup *pg = &g_dist_groups[i];
        if (!pg->active || rt_dist_group_foreign(i)) continue; /* another in-process context's group */
        if (pg->nccl_comm_stream) has_pg_comm = true;
        if (!pg->is_nccl || (!pg->nccl_comm && !pg->aborted)) continue;
        has_nccl = true;
        if (pg->timeout_ms > timeout) timeout = pg->timeout_ms;
    }
    if ((!has_ss_comm && !has_pg_comm) || !st->cu.cuStreamSynchronize) return true;
    rt_nccl_p2p_resolve(st);
    if (timeout <= 0) timeout = 5000;
    if (!g_nccl_p2p.cuStreamQuery || (!teardown && !has_nccl)) {
        if (has_ss_comm && !rt_streams_sync_handle(st, ss->comm_stream, NULL, NULL, 0)) return false;
        if (ss) {
            for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
                if (ss->lanes[i].stream && ss->lanes[i].stream != ss->comm_stream) {
                    if (!rt_streams_sync_handle(st, ss->lanes[i].stream, NULL, NULL, 0)) return false;
                }
            }
        }
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
            if (g_dist_groups[i].active && g_dist_groups[i].nccl_comm_stream && !rt_dist_group_foreign(i)) {
                if (!rt_streams_sync_handle(st, g_dist_groups[i].nccl_comm_stream, NULL, NULL, 0)) return false;
            }
        }
        return true;
    }
    const char *ov = getenv("ALIEN_ML_NCCL_TIMEOUT_MS");
    if (ov && ov[0] != '\0') {
        char *end = NULL;
        errno = 0;
        long long v = strtoll(ov, &end, 10);
        if (errno == 0 && end != ov && *end == '\0' && v >= 0 && (!teardown || v > 0)) timeout = (int64_t)v;
    }
    for (int phase = 0; phase < 2; ++phase) {
        int64_t max_wait = phase == 0 ? timeout : 10000;
        int64_t started = dist_now_ms();
        for (;;) {
            bool all_done = true;
            if (has_ss_comm) {
                CUresult q = g_nccl_p2p.cuStreamQuery(ss->comm_stream);
                if (q != CUDA_SUCCESS && q != RT_CUDA_ERROR_NOT_READY) { st->poisoned = true; return false; }
                if (q != CUDA_SUCCESS) all_done = false;
            }
            if (ss) {
                for (int i = 0; all_done && i < RT_MAX_DIST_GROUPS; ++i) {
                    if (ss->lanes[i].stream && ss->lanes[i].stream != ss->comm_stream) {
                        CUresult lq = g_nccl_p2p.cuStreamQuery(ss->lanes[i].stream);
                        if (lq != CUDA_SUCCESS && lq != RT_CUDA_ERROR_NOT_READY) { st->poisoned = true; return false; }
                        if (lq != CUDA_SUCCESS) all_done = false;
                    }
                }
            }
            for (int i = 0; all_done && i < RT_MAX_DIST_GROUPS; ++i) {
                if (g_dist_groups[i].active && g_dist_groups[i].nccl_comm_stream && !rt_dist_group_foreign(i)) {
                    CUresult pq = g_nccl_p2p.cuStreamQuery(g_dist_groups[i].nccl_comm_stream);
                    if (pq != CUDA_SUCCESS && pq != RT_CUDA_ERROR_NOT_READY) { st->poisoned = true; return false; }
                    if (pq != CUDA_SUCCESS) all_done = false;
                }
            }
            if (all_done) return true;
            if (max_wait > 0 && dist_now_ms() - started >= max_wait) break;
            struct timespec sl = { 0, 100000L };
            nanosleep(&sl, NULL);
        }
        if (!teardown) return false;
        if (phase == 0) {
            for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
                if (g_dist_groups[i].active && g_dist_groups[i].is_nccl && !rt_dist_group_foreign(i))
                    rt_nccl_abort_comm(&g_dist_groups[i]);
            }
        }
    }
    st->poisoned = true;
    return false;
}

/* Lazily creates dedicated non-blocking H2D/D2H copy streams and lightweight handoff events. */
static bool rt_streams_ensure_copy(RtState *st, CUstream *out_h2d, CUstream *out_d2h,
                                   CUevent *out_h2d_done, CUevent *out_d2h_ready, CUevent *out_d2h_done,
                                   CUevent *out_comp_done) {
    if (!st || !st->is_cuda || !st->cu.loaded || st->poisoned || st->cu.is_capturing) return false;
    RtCudaStreamsState *ss = rt_streams_pool(st, NULL, NULL, 0);
    if (!ss || !ss->cuStreamWaitEvent || !st->cu.cuEventCreate || !st->cu.cuEventRecord ||
        !st->cu.cuEventSynchronize) return false;
    if (!ss->has_copy_streams) {
        char ec[32] = {0}, eb[128] = {0};
        if (!ss->h2d_stream && !rt_streams_create_raw(st, ss, ss->prio_least, &ss->h2d_stream, ec, eb, sizeof(eb)))
            return false;
        if (!ss->d2h_stream && !rt_streams_create_raw(st, ss, ss->prio_least, &ss->d2h_stream, ec, eb, sizeof(eb)))
            return false;
        if (!ss->h2d_done_ev && st->cu.cuEventCreate(&ss->h2d_done_ev, 2u) != CUDA_SUCCESS) {
            ss->h2d_done_ev = NULL;
            return false;
        }
        if (!ss->d2h_ready_ev && st->cu.cuEventCreate(&ss->d2h_ready_ev, 2u) != CUDA_SUCCESS) {
            ss->d2h_ready_ev = NULL;
            return false;
        }
        if (!ss->d2h_done_ev && st->cu.cuEventCreate(&ss->d2h_done_ev, 2u) != CUDA_SUCCESS) {
            ss->d2h_done_ev = NULL;
            return false;
        }
        if (!ss->comp_done_ev && st->cu.cuEventCreate(&ss->comp_done_ev, 2u) != CUDA_SUCCESS) {
            ss->comp_done_ev = NULL;
            return false;
        }
        ss->has_copy_streams = true;
    }
    if (out_h2d) *out_h2d = ss->h2d_stream;
    if (out_d2h) *out_d2h = ss->d2h_stream;
    if (out_h2d_done) *out_h2d_done = ss->h2d_done_ev;
    if (out_d2h_ready) *out_d2h_ready = ss->d2h_ready_ev;
    if (out_d2h_done) *out_d2h_done = ss->d2h_done_ev;
    if (out_comp_done) *out_comp_done = ss->comp_done_ev;
    return true;
}

/* Inserts a GPU-side dependency so `stream` waits for `ev` with zero host stall. */
static CUresult rt_streams_wait_event(RtState *st, CUstream stream, CUevent ev) {
    RtCudaStreamsState *ss = st ? (RtCudaStreamsState *)st->streams_state : NULL;
    if (!ss || !ss->cuStreamWaitEvent || !ev) return 801; /* CUDA_ERROR_NOT_SUPPORTED */
    return ss->cuStreamWaitEvent(stream, ev, 0u);
}

/* Drains dedicated H2D/D2H copy streams if they have been created. */
static bool rt_streams_sync_copy(RtState *st) {
    if (!st || !st->is_cuda || !st->cu.loaded || !st->streams_state) return true;
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    if (ss->h2d_stream && !rt_streams_sync_handle(st, ss->h2d_stream, NULL, NULL, 0)) return false;
    if (ss->d2h_stream && !rt_streams_sync_handle(st, ss->d2h_stream, NULL, NULL, 0)) return false;
    return true;
}

/* Drains async collectives and copy streams before a group or session is destroyed. */
static void rt_cuda_streams_sync_comm(RtState *st) {
    (void)rt_streams_wait_comm(st, true);
    (void)rt_streams_sync_copy(st);
}

/* Drains every stream before a graph changes ownership of buffers. Check the bounded
 * NCCL stream first: the default or a user stream may depend on its events. */
/* Syncs the default, copy, and every user stream (not the comm stream); a failed sync poisons. */
static bool rt_streams_sync_local(RtState *st) {
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    if (!rt_streams_sync_handle(st, ss ? ss->default_stream : st->cu.stream, NULL, NULL, 0)) return false;
    if (!rt_dlpack_pool_sync(st)) return false;
    if (ss) {
        if (!rt_streams_sync_copy(st)) return false;
        for (int i = 1; i < RT_MAX_STREAMS; ++i) {
            if (ss->stream_used[i] && !rt_streams_sync_handle(st, ss->streams[i], NULL, NULL, 0)) return false;
        }
    }
    return true;
}

/* Frees parked pool-full blocks; only call once every stream is known to be idle. */
static void rt_streams_free_parked(RtState *st) {
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    if (!ss || st->cu.is_capturing || !st->cu.cuMemFree_v2) return;
    for (int i = 0; i < ss->n_parked; ++i) {
        if (ss->parked[i]) (void)st->cu.cuMemFree_v2(ss->parked[i]);
        ss->parked[i] = 0;
    }
    ss->n_parked = 0;
}

static int rt_streams_get_active_sid(const RtState *st) {
    const RtCudaStreamsState *ss = st ? (const RtCudaStreamsState *)st->streams_state : NULL;
    return ss ? ss->active_sid : 0;
}

static int rt_streams_cap_slot(const RtCudaStreamsState *ss, CUstream s) {
    if (!ss || !s) return -1;
    if (s == ss->default_stream) return 0;
    for (int i = 1; i < RT_MAX_STREAMS; ++i) {
        if (ss->stream_used[i] && ss->streams[i] == s) return i;
    }
    if (ss->has_comm_stream && ss->comm_stream == s) return RT_MAX_STREAMS;
    return -1;
}

static void rt_streams_cap_reset(RtState *st) {
    RtCudaStreamsState *ss = st ? (RtCudaStreamsState *)st->streams_state : NULL;
    if (!ss) return;
    ss->cap_dag_seq = 0;
    memset(ss->cap_work_seq, 0, sizeof(ss->cap_work_seq));
    memset(ss->cap_joined_seq, 0, sizeof(ss->cap_joined_seq));
    for (int i = 0; i < RT_MAX_EVENTS; ++i) {
        ss->ev_cap_src_idx[i] = -1;
        ss->ev_cap_rec_seq[i] = 0;
    }
}

static bool rt_streams_has_unjoined(const RtState *st) {
    const RtCudaStreamsState *ss = st ? (const RtCudaStreamsState *)st->streams_state : NULL;
    if (!ss || !st->cu.cap_origin_stream) return false;
    int orig = rt_streams_cap_slot(ss, st->cu.cap_origin_stream);
    for (int i = 0; i <= RT_MAX_STREAMS; ++i) {
        if (i != orig && ss->cap_work_seq[i] > ss->cap_joined_seq[i]) return true;
    }
    return false;
}

static void rt_streams_rejoin_one(RtState *st, CUstream s, CUstream origin,
                                  CUresult (*wait_fn)(CUstream, CUevent, unsigned int)) {
    if (!s || s == origin || !st->cu.cap_rejoin_ev || !st->cu.cuEventRecord || !wait_fn) return;
    if (!st->cu.is_mock && st->cu.cuStreamGetCaptureInfo_v2) {
        int cap_st = 0;
        uint64_t cap_id = 0;
        if (st->cu.cuStreamGetCaptureInfo_v2(s, &cap_st, &cap_id, NULL, NULL, NULL) != CUDA_SUCCESS ||
            cap_st != 1 || (st->cu.cap_origin_id != 0 && cap_id != st->cu.cap_origin_id)) {
            return;
        }
    }
    (void)st->cu.cuEventRecord(st->cu.cap_rejoin_ev, s);
    (void)wait_fn(origin, st->cu.cap_rejoin_ev, 0u);
}

/* Rejoins every forked side stream back to cap_origin_stream and restores active_sid,
 * st->cu.stream, cuBLAS stream, and ts_cap so abort/forced-end never triggers CUDA error 904
 * (UNJOINED) or poisons the session. */
static void rt_streams_rejoin_captured(RtState *st) {
    if (!st || !st->cu.cap_origin_stream) return;
    CUstream origin = st->cu.cap_origin_stream;
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    CUresult (*wait_fn)(CUstream, CUevent, unsigned int) =
        st->cu.cuStreamWaitEvent ? st->cu.cuStreamWaitEvent : (ss ? ss->cuStreamWaitEvent : NULL);
    if (st->cu.stream && st->cu.stream != origin) {
        rt_streams_rejoin_one(st, st->cu.stream, origin, wait_fn);
    }
    if (ss) {
        for (int i = 1; i < RT_MAX_STREAMS; ++i) {
            if (ss->stream_used[i] && ss->streams[i] && ss->streams[i] != origin &&
                ss->streams[i] != st->cu.stream) {
                rt_streams_rejoin_one(st, ss->streams[i], origin, wait_fn);
            }
        }
        if (ss->has_comm_stream && ss->comm_stream && ss->comm_stream != origin &&
            ss->comm_stream != st->cu.stream) {
            rt_streams_rejoin_one(st, ss->comm_stream, origin, wait_fn);
        }
        ss->active_sid = st->cu.cap_origin_sid;
    }
    st->cu.stream = origin;
    st->cu.ts_cap = 0u;
    if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
        (void)st->cublas.cublasSetStream_v2(st->cublas.handle, origin);
    }
}

/* Ends any stray active/invalidated capture left on a side stream after an unjoined CGRAPH_END
 * and returns true iff any stream still reports non-NONE capture status (forcing fail-closed poison). */
static bool rt_streams_cleanup_unjoined(RtState *st, CUstream origin) {
    if (!st || st->cu.is_mock || !st->cu.cuStreamGetCaptureInfo_v2) return false;
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    CUstream check[RT_MAX_STREAMS + 2];
    int n = 0;
    if (origin) check[n++] = origin;
    if (ss) {
        for (int i = 1; i < RT_MAX_STREAMS; ++i) {
            if (ss->stream_used[i] && ss->streams[i] && ss->streams[i] != origin) {
                check[n++] = ss->streams[i];
            }
        }
        if (ss->has_comm_stream && ss->comm_stream && ss->comm_stream != origin) {
            check[n++] = ss->comm_stream;
        }
        ss->active_sid = st->cu.cap_origin_sid;
    }
    if (origin) {
        st->cu.stream = origin;
        if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
            (void)st->cublas.cublasSetStream_v2(st->cublas.handle, origin);
        }
    }
    st->cu.ts_cap = 0u;
    bool any_stuck = false;
    for (int i = 0; i < n; ++i) {
        int cap_st = 0;
        if (st->cu.cuStreamGetCaptureInfo_v2(check[i], &cap_st, NULL, NULL, NULL, NULL) == CUDA_SUCCESS &&
            cap_st != 0) {
            CUgraph dummy = NULL;
            if (st->cu.cuStreamEndCapture) {
                (void)st->cu.cuStreamEndCapture(check[i], &dummy);
                if (dummy && st->cu.cuGraphDestroy) (void)st->cu.cuGraphDestroy(dummy);
            }
            int cap_after = 0;
            if (st->cu.cuStreamGetCaptureInfo_v2(check[i], &cap_after, NULL, NULL, NULL, NULL) != CUDA_SUCCESS ||
                cap_after != 0) {
                any_stuck = true;
            }
        }
    }
    return any_stuck;
}

static bool rt_streams_drain_all(RtState *st, bool teardown) {
    if (st->poisoned || !st->cu.cuStreamSynchronize || !rt_streams_wait_comm(st, teardown)) return false;
    if (!rt_streams_sync_local(st)) return false;
    rt_streams_free_parked(st);
    return true;
}

/* True while pool-full frees are parked; OOM recovery can reclaim them. */
static bool rt_streams_has_parked(const RtState *st) {
    const RtCudaStreamsState *ss = (const RtCudaStreamsState *)st->streams_state;
    return ss && ss->n_parked > 0;
}

/* Appends p to the parked list, growing it; false only on host allocation failure. */
static bool rt_streams_park(RtCudaStreamsState *ss, CUdeviceptr p) {
    if (ss->n_parked == ss->parked_cap) {
        if (ss->parked_cap > INT_MAX / 2) return false;
        int cap = ss->parked_cap ? ss->parked_cap * 2 : 64;
        CUdeviceptr *grown = (CUdeviceptr *)realloc(ss->parked, (size_t)cap * sizeof(*grown));
        if (!grown) return false;
        ss->parked = grown;
        ss->parked_cap = cap;
    }
    ss->parked[ss->n_parked++] = p;
    return true;
}

/* Returns a block the full device pool cannot cache to the driver. Any stream may still use
 * it. The comm stream is checked first and without blocking, as in rt_streams_drain_all: the
 * default or a user stream may wait on its events, so syncing them while it is busy could hang
 * on a dead peer. A busy comm stream (an overlapped async collective, a slow peer) parks the
 * block instead of stalling the RPC; parked blocks are freed once it is idle. Only if the
 * parked list cannot grow does this fall back to the bounded comm wait. A block that cannot be
 * released safely (poisoned session, comm still busy after that wait) is kept: the context
 * release at shutdown reclaims it. Only a failed sync poisons; a timeout never does. */
static void rt_streams_release_dev(RtState *st, CUdeviceptr p) {
    if (st->poisoned || !st->cu.cuStreamSynchronize) return;
    RtCudaStreamsState *ss = st->streams_state ? (RtCudaStreamsState *)st->streams_state : NULL;
    bool busy = false;
    if (ss && ss->has_comm_stream && ss->comm_stream) {
        rt_nccl_p2p_resolve(st);
        CUresult q = g_nccl_p2p.cuStreamQuery ? g_nccl_p2p.cuStreamQuery(ss->comm_stream)
                                              : st->cu.cuStreamSynchronize(ss->comm_stream);
        if (q == RT_CUDA_ERROR_NOT_READY) busy = true;
        else if (q != CUDA_SUCCESS) { st->poisoned = true; return; }
    }
    if (!busy && ss) {
        rt_nccl_p2p_resolve(st);
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
            if (!ss->lanes[i].stream || ss->lanes[i].stream == ss->comm_stream) continue;
            CUresult q = g_nccl_p2p.cuStreamQuery ? g_nccl_p2p.cuStreamQuery(ss->lanes[i].stream)
                                                  : st->cu.cuStreamSynchronize(ss->lanes[i].stream);
            if (q == RT_CUDA_ERROR_NOT_READY) { busy = true; break; }
            if (q != CUDA_SUCCESS) { st->poisoned = true; return; }
        }
    }
    if (!busy && g_nccl_comm_stream_active > 0) {
        rt_nccl_p2p_resolve(st);
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
            if (!g_dist_groups[i].active || !g_dist_groups[i].nccl_comm_stream || rt_dist_group_foreign(i)) continue;
            CUresult q = g_nccl_p2p.cuStreamQuery
                ? g_nccl_p2p.cuStreamQuery(g_dist_groups[i].nccl_comm_stream)
                : st->cu.cuStreamSynchronize(g_dist_groups[i].nccl_comm_stream);
            if (q == RT_CUDA_ERROR_NOT_READY) { busy = true; break; }
            if (q != CUDA_SUCCESS) { st->poisoned = true; return; }
        }
    }
    if (busy) {
        if (ss && rt_streams_park(ss, p)) return;
        if (g_nccl_comm_stream_active > 0) {
            if (!rt_dist_sync_comm_streams(st, true, false, NULL, NULL, 0)) return;
        }
        if (ss && !rt_streams_wait_comm(st, false)) return;
    }
    if (!rt_streams_sync_local(st)) return;
    rt_streams_free_parked(st);
    st->cu.cuMemFree_v2(p);
}

static void rt_cuda_streams_shutdown(RtState *st) {
    if (!st || !st->streams_state) return;
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;

    if (st->cu.loaded) {
        /* Restore original default stream before rt_cuda_shutdown tears down cuBLAS & stream */
        bool blas_unbound = false;
        if (ss->default_stream) {
            st->cu.stream = ss->default_stream;
            if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
                blas_unbound = rt_cublas_set_stream(st, st->cu.stream) != CUBLAS_STATUS_SUCCESS;
            }
        }
        if (blas_unbound) {
            /* The handle may still be bound to a side stream destroyed below: drain all work,
             * then destroy cuBLAS first (rt_cuda_shutdown's later rt_cublas_shutdown is a no-op). */
            (void)rt_dist_sync_comm_streams(st, true, false, NULL, NULL, 0);
            if (!st->poisoned && st->cu.cuStreamSynchronize) {
                if (ss->has_comm_stream && ss->comm_stream && st->cu.cuStreamSynchronize(ss->comm_stream) != CUDA_SUCCESS) {
                    st->poisoned = true;
                }
                for (int i = 1; i < RT_MAX_STREAMS; ++i) {
                    if (ss->stream_used[i] && ss->streams[i] && st->cu.cuStreamSynchronize(ss->streams[i]) != CUDA_SUCCESS) {
                        st->poisoned = true;
                    }
                }
                if (ss->default_stream && st->cu.cuStreamSynchronize(ss->default_stream) != CUDA_SUCCESS) {
                    st->poisoned = true;
                }
            }
            rt_cublas_shutdown(st);
        }
        /* Drain comm stream and user streams */
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
            if (ss->lanes[i].stream && ss->lanes[i].stream != ss->comm_stream) {
                if (!st->poisoned && st->cu.cuStreamSynchronize &&
                    st->cu.cuStreamSynchronize(ss->lanes[i].stream) != CUDA_SUCCESS) {
                    st->poisoned = true;
                }
                if (st->cu.cuStreamDestroy_v2) (void)st->cu.cuStreamDestroy_v2(ss->lanes[i].stream);
            }
            ss->lanes[i].stream = NULL;
            ss->lanes[i].seq = 0;
            if (ss->lane_join_ev[i] && st->cu.cuEventDestroy_v2) (void)st->cu.cuEventDestroy_v2(ss->lane_join_ev[i]);
            ss->lane_join_ev[i] = NULL;
        }
        if (ss->range_pre_ev && st->cu.cuEventDestroy_v2) (void)st->cu.cuEventDestroy_v2(ss->range_pre_ev);
        ss->range_pre_ev = NULL;
        if (ss->range_post_ev && st->cu.cuEventDestroy_v2) (void)st->cu.cuEventDestroy_v2(ss->range_post_ev);
        ss->range_post_ev = NULL;
        if (ss->has_comm_stream && ss->comm_stream) {
            if (!st->poisoned && st->cu.cuStreamSynchronize &&
                st->cu.cuStreamSynchronize(ss->comm_stream) != CUDA_SUCCESS) {
                st->poisoned = true;
            }
            if (st->cu.cuStreamDestroy_v2) {
                (void)st->cu.cuStreamDestroy_v2(ss->comm_stream);
            }
            ss->comm_stream = NULL;
            ss->has_comm_stream = false;
        }
        for (int i = 1; i < RT_MAX_STREAMS; ++i) {
            if (ss->stream_used[i] && ss->streams[i]) {
                if (!st->poisoned && st->cu.cuStreamSynchronize &&
                    st->cu.cuStreamSynchronize(ss->streams[i]) != CUDA_SUCCESS) {
                    st->poisoned = true;
                }
                if (st->cu.cuStreamDestroy_v2) {
                    (void)st->cu.cuStreamDestroy_v2(ss->streams[i]);
                }
                ss->streams[i] = NULL;
                ss->stream_used[i] = false;
            }
        }
        /* Drain and destroy dedicated H2D/D2H copy streams and handoff events */
        if (ss->h2d_stream) {
            if (!st->poisoned && st->cu.cuStreamSynchronize &&
                st->cu.cuStreamSynchronize(ss->h2d_stream) != CUDA_SUCCESS) {
                st->poisoned = true;
            }
            if (st->cu.cuStreamDestroy_v2) (void)st->cu.cuStreamDestroy_v2(ss->h2d_stream);
            ss->h2d_stream = NULL;
        }
        if (ss->d2h_stream) {
            if (!st->poisoned && st->cu.cuStreamSynchronize &&
                st->cu.cuStreamSynchronize(ss->d2h_stream) != CUDA_SUCCESS) {
                st->poisoned = true;
            }
            if (st->cu.cuStreamDestroy_v2) (void)st->cu.cuStreamDestroy_v2(ss->d2h_stream);
            ss->d2h_stream = NULL;
        }
        if (ss->h2d_done_ev && st->cu.cuEventDestroy_v2) {
            (void)st->cu.cuEventDestroy_v2(ss->h2d_done_ev);
            ss->h2d_done_ev = NULL;
        }
        if (ss->d2h_ready_ev && st->cu.cuEventDestroy_v2) {
            (void)st->cu.cuEventDestroy_v2(ss->d2h_ready_ev);
            ss->d2h_ready_ev = NULL;
        }
        if (ss->d2h_done_ev && st->cu.cuEventDestroy_v2) {
            (void)st->cu.cuEventDestroy_v2(ss->d2h_done_ev);
            ss->d2h_done_ev = NULL;
        }
        if (ss->comp_done_ev && st->cu.cuEventDestroy_v2) {
            (void)st->cu.cuEventDestroy_v2(ss->comp_done_ev);
            ss->comp_done_ev = NULL;
        }
        ss->has_copy_streams = false;

        /* Every stream was drained above (a failed sync poisons: then keep the blocks). */
        if (!st->poisoned && ss->default_stream && st->cu.cuStreamSynchronize &&
            st->cu.cuStreamSynchronize(ss->default_stream) != CUDA_SUCCESS) {
            st->poisoned = true;
        }
        if (!st->poisoned) rt_streams_free_parked(st);
        for (int i = 1; i < RT_MAX_EVENTS; ++i) {
            if (ss->event_used[i] && ss->events[i]) {
                if (st->cu.cuEventDestroy_v2) {
                    (void)st->cu.cuEventDestroy_v2(ss->events[i]);
                }
                ss->events[i] = NULL;
                ss->event_used[i] = false;
                ss->event_recorded[i] = false;
            }
        }
        for (int i = 0; i < RT_BUCKET_RING; ++i) {
            if (ss->meta_ev[i] && st->cu.cuEventDestroy_v2) {
                (void)st->cu.cuEventDestroy_v2(ss->meta_ev[i]);
                ss->meta_ev[i] = NULL;
            }
            if (ss->dev_meta[i] && st->cu.cuMemFree_v2) {
                (void)st->cu.cuMemFree_v2(ss->dev_meta[i]);
                ss->dev_meta[i] = 0;
            }
            if (ss->pinned_meta[i]) {
                if (ss->meta_is_pinned[i] && ss->cuMemFreeHost) {
                    (void)ss->cuMemFreeHost(ss->pinned_meta[i]);
                } else {
                    free(ss->pinned_meta[i]);
                }
                ss->pinned_meta[i] = NULL;
                ss->meta_is_pinned[i] = false;
            }
            ss->meta_in_flight[i] = false;
        }
        ss->meta_ready = false;
        if (ss->flat_buf && st->cu.cuMemFree_v2) {
            (void)st->cu.cuMemFree_v2(ss->flat_buf);
            ss->flat_buf = 0;
            ss->flat_cap_bytes = 0;
        }
        if (ss->bucket_mod && st->cu.cuModuleUnload) {
            (void)st->cu.cuModuleUnload(ss->bucket_mod);
            ss->bucket_mod = NULL;
        }
    } else {
        for (int i = 0; i < RT_BUCKET_RING; ++i) {
            if (ss->pinned_meta[i] && !ss->meta_is_pinned[i]) {
                free(ss->pinned_meta[i]);
                ss->pinned_meta[i] = NULL;
            }
        }
    }

    free(ss->parked);
    free(ss);
    st->streams_state = NULL;
}

/* -------------------------------------------------------------------------
 * Fused Bucket PTX Module & Metadata Ring Initialization
 * ------------------------------------------------------------------------- */

static bool rt_streams_ensure_bucket_ptx(RtState *st, RtCudaStreamsState *ss,
                                         char *errcode, char *errbuf, size_t errsz) {
    if (ss->bucket_mod) return true;
    CUmodule mod = NULL;
    CUresult r = st->cu.cuModuleLoadDataEx(&mod, RT_CUDA_STREAMS_BUCKET_PTX, 0, NULL, NULL);
    if (r != CUDA_SUCCESS || !mod) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to load bucket pack/unpack PTX module: %d", r);
        return false;
    }
    bool ok = true;
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_pack_u64,   mod, "alien_bucket_pack_u64")   == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_unpack_u64, mod, "alien_bucket_unpack_u64") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_pack_u32,   mod, "alien_bucket_pack_u32")   == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_unpack_u32, mod, "alien_bucket_unpack_u32") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_pack_u16,   mod, "alien_bucket_pack_u16")   == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_unpack_u16, mod, "alien_bucket_unpack_u16") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_pack_u8,    mod, "alien_bucket_pack_u8")    == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&ss->fn_unpack_u8,  mod, "alien_bucket_unpack_u8")  == CUDA_SUCCESS);
    if (!ok) {
        (void)st->cu.cuModuleUnload(mod);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to resolve bucket pack/unpack PTX entrypoints");
        return false;
    }
    ss->bucket_mod = mod;
    return true;
}

static bool rt_streams_ensure_meta_ring(RtState *st, RtCudaStreamsState *ss,
                                        char *errcode, char *errbuf, size_t errsz) {
    if (ss->meta_ready) return true;
    const size_t slot_bytes = (size_t)(3 * RT_MAX_BUCKET_TENSORS + 1) * sizeof(uint64_t);
    for (int i = 0; i < RT_BUCKET_RING; ++i) {
        /* Completed slots remain owned by the ring if a later slot fails. */
        if (ss->pinned_meta[i]) continue;
        void *hp = NULL;
        bool is_pinned = false;
        if (ss->cuMemHostAlloc && ss->cuMemFreeHost &&
            ss->cuMemHostAlloc(&hp, slot_bytes, 0) == CUDA_SUCCESS && hp) {
            is_pinned = true;
        } else {
            hp = malloc(slot_bytes);
            if (!hp) {
                strcpy(errcode, "ERR_OOM");
                snprintf(errbuf, errsz, "failed to alloc bucket host metadata");
                return false;
            }
        }
        CUdeviceptr dp = 0;
        if (st->cu.cuMemAlloc_v2(&dp, slot_bytes) != CUDA_SUCCESS || !dp) {
            if (is_pinned && ss->cuMemFreeHost) (void)ss->cuMemFreeHost(hp);
            else free(hp);
            strcpy(errcode, "ERR_OOM");
            snprintf(errbuf, errsz, "failed to alloc bucket device metadata");
            return false;
        }
        CUevent ev = NULL;
        if (st->cu.cuEventCreate(&ev, 0x2u /* CU_EVENT_DISABLE_TIMING */) != CUDA_SUCCESS) {
            if (st->cu.cuEventCreate(&ev, 0) != CUDA_SUCCESS) {
                (void)st->cu.cuMemFree_v2(dp);
                if (is_pinned && ss->cuMemFreeHost) (void)ss->cuMemFreeHost(hp);
                else free(hp);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "failed to create bucket ring event");
                return false;
            }
        }
        ss->pinned_meta[i] = hp;
        ss->meta_is_pinned[i] = is_pinned;
        ss->dev_meta[i] = dp;
        ss->meta_ev[i] = ev;
        ss->meta_in_flight[i] = false;
    }
    ss->meta_ring_idx = 0;
    ss->meta_ready = true;
    return true;
}

static bool rt_streams_ensure_flat_buf(RtState *st, RtCudaStreamsState *ss, size_t need_bytes,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (need_bytes <= ss->flat_cap_bytes && ss->flat_buf) return true;
    /* Drain comm_stream before releasing the previous staging buffer so no in-flight bucket aliases it */
    if (ss->flat_buf) {
        if (!rt_streams_sync_handle(st, ss->comm_stream, errcode, errbuf, errsz)) return false;
        (void)st->cu.cuMemFree_v2(ss->flat_buf);
        ss->flat_buf = 0;
        ss->flat_cap_bytes = 0;
    }
    size_t alloc_sz = rt_cuda_align_alloc(need_bytes);
    CUdeviceptr dp = 0;
    CUresult r = st->cu.cuMemAlloc_v2(&dp, alloc_sz);
    if (r != CUDA_SUCCESS || !dp) {
        strcpy(errcode, "ERR_OOM");
        snprintf(errbuf, errsz, "failed to alloc %zu bytes for NCCL bucket staging buffer (err=%d)", alloc_sz, r);
        return false;
    }
    ss->flat_buf = dp;
    ss->flat_cap_bytes = alloc_sz;
    return true;
}

/* -------------------------------------------------------------------------
 * Helpers: Event Wait/Record & NCCL Reduction Op Parsing
 * ------------------------------------------------------------------------- */

static bool rt_streams_parse_nccl_op(const char *s, ncclRedOp_t *out, char *errcode, char *errbuf, size_t errsz) {
    if (strcmp(s, "sum") == 0)  { *out = ncclSum;  return true; }
    if (strcmp(s, "mean") == 0 || strcmp(s, "avg") == 0) { *out = ncclAvg;  return true; }
    if (strcmp(s, "max") == 0)  { *out = ncclMax;  return true; }
    if (strcmp(s, "min") == 0)  { *out = ncclMin;  return true; }
    if (strcmp(s, "prod") == 0) { *out = ncclProd; return true; }
    strcpy(errcode, "ERR_INVALID_ARG");
    snprintf(errbuf, errsz, "unsupported async NCCL op: %s", s);
    return false;
}

static bool rt_streams_check_event_opt(const RtCudaStreamsState *ss, int eid, const char *label,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (eid == 0) return true;
    if (eid < 1 || eid >= RT_MAX_EVENTS || !ss->event_used[eid] || !ss->events[eid]) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "invalid %s event id: %d", label, eid);
        return false;
    }
    return true;
}

static bool rt_streams_wait_event_on(RtState *st, RtCudaStreamsState *ss, CUstream stream, int wait_eid,
                                     char *errcode, char *errbuf, size_t errsz) {
    if (wait_eid == 0) return true;
    if (!ss->cuStreamWaitEvent) {
        if (st->cu.is_mock) return true;
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "cuStreamWaitEvent not available");
        return false;
    }
    CUresult r = ss->cuStreamWaitEvent(stream, ss->events[wait_eid], 0u);
    if (r != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuStreamWaitEvent failed: %d", r);
        return false;
    }
    return true;
}

static bool rt_streams_record_event_on(RtState *st, RtCudaStreamsState *ss, CUstream stream, int done_eid,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (done_eid == 0) return true;
    CUresult r = st->cu.cuEventRecord(ss->events[done_eid], stream);
    if (r != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord failed: %d", r);
        return false;
    }
    ss->event_recorded[done_eid] = true;
    return true;
}

/* -------------------------------------------------------------------------
 * Async Non-Blocking Single-Tensor NCCL Collectives (on comm_stream)
 * ------------------------------------------------------------------------- */

static bool rt_streams_nccl_async_op(RtState *st, int kind, int pg_id,
                                     uint64_t in_h, uint64_t out_h,
                                     const char *op_str, int root,
                                     int wait_eid, int done_eid,
                                     char *errcode, char *errbuf, size_t errsz) {
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "async NCCL requires an active nccl process group");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "stale handle in async NCCL collective");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "async NCCL requires CUDA slots");
        return false;
    }
    if (in->dtype != out->dtype) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "async NCCL input/output dtype mismatch");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype");
        return false;
    }

    ncclRedOp_t nop = ncclSum;
    size_t count = 0;
    int W = pg->world_size;
    if (kind == 1) { /* ALLREDUCE */
        if (!rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
        if (in->numel != out->numel) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_ALLREDUCE_ASYNC numel mismatch");
            return false;
        }
        count = (size_t)in->numel;
    } else if (kind == 2) { /* ALLGATHER */
        int64_t expected_out = 0;
        if (__builtin_mul_overflow(in->numel, (int64_t)W, &expected_out) || out->numel != expected_out) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_ALLGATHER_ASYNC requires out.numel == in.numel * world_size");
            return false;
        }
        count = (size_t)in->numel;
    } else if (kind == 3) { /* REDUCESCATTER */
        if (!rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
        if (W <= 0 || (in->numel % (int64_t)W) != 0 || out->numel != (in->numel / (int64_t)W)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_REDUCESCATTER_ASYNC requires in.numel divisible by world_size and out.numel == in.numel / world_size");
            return false;
        }
        count = (size_t)out->numel;
    } else if (kind == 4) { /* BROADCAST */
        if (root < 0 || root >= W || in->numel != out->numel) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_BROADCAST_ASYNC invalid root or numel mismatch");
            return false;
        }
        count = (size_t)in->numel;
    } else {
        strcpy(errcode, "ERR_INVALID_ARG");
        return false;
    }

    if (!rt_streams_ensure_lane(st, ss, pg_id, errcode, errbuf, errsz)) return false;
    CUstream lane_s = ss->lanes[pg_id].stream;
    if (!rt_streams_wait_event_on(st, ss, lane_s, wait_eid, errcode, errbuf, errsz)) return false;
    ss->comm_seq++;
    ss->lanes[pg_id].seq++;

    if (count > 0) {
        const void *sb = (const void *)(uintptr_t)in->dev_ptr;
        void *rb = (void *)(uintptr_t)out->dev_ptr;
        if (!rt_dist_nccl_launch_on_stream(pg, kind, sb, rb, count, ndt, nop, root,
                                           lane_s, errcode, errbuf, errsz)) {
            return false;
        }
    }
    if (!rt_streams_record_event_on(st, ss, lane_s, done_eid, errcode, errbuf, errsz)) return false;
    return true;
}

/* Capture-safe single-tensor collective on active stream st->cu.stream (eager or CUDA Graph capture).
 * kind: 1 = ALLREDUCE (auto P2P fast path + NCCL fallback), 2 = ALLGATHER, 3 = REDUCESCATTER. */
static bool rt_streams_nccl_capture_op(RtState *st, int kind, int pg_id,
                                       uint64_t in_h, uint64_t out_h, const char *op_str,
                                       char *payload, size_t payload_sz,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (!rt_streams_ensure(st, errcode, errbuf, errsz)) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "capture collective requires an active nccl process group");
        return false;
    }
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "stale handle in capture collective");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda || in->dtype != out->dtype) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "capture collective requires matching CUDA slots");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype in capture collective");
        return false;
    }
    ncclRedOp_t nop = ncclSum;
    size_t count = 0;
    int W = pg->world_size;
    if (kind == 1) {
        if (!rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
        if (in->numel != out->numel) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_ALLREDUCE_CAPTURE numel mismatch");
            return false;
        }
        count = (size_t)in->numel;
    } else if (kind == 2) {
        int64_t expected_out = 0;
        if (__builtin_mul_overflow(in->numel, (int64_t)W, &expected_out) || out->numel != expected_out) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_ALLGATHER_CAPTURE requires out.numel == in.numel * world_size");
            return false;
        }
        count = (size_t)in->numel;
    } else if (kind == 3) {
        if (!rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
        if (W <= 0 || (in->numel % (int64_t)W) != 0 || out->numel != (in->numel / (int64_t)W)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "NCCL_REDUCESCATTER_CAPTURE requires divisible numel and out.numel == in.numel / world_size");
            return false;
        }
        count = (size_t)out->numel;
    } else {
        strcpy(errcode, "ERR_INVALID_ARG");
        return false;
    }
    CUstream stream = st->cu.stream;
    if (count == 0) {
        snprintf(payload, payload_sz, "noop");
        return true;
    }
    int p2p_op = (nop == ncclSum) ? 0 : (nop == ncclAvg ? 1 : (nop == ncclMax ? 2 : -1));
    if (kind == 1 && p2p_op >= 0 && rt_p2p_ar_eligible(pg, in, p2p_op)) {
        if (!rt_p2p_ar_launch_on_stream(st, pg, in, out, p2p_op, stream, errcode, errbuf, errsz)) {
            return false;
        }
        snprintf(payload, payload_sz, "p2p");
        return true;
    }
    const void *sb = (const void *)(uintptr_t)in->dev_ptr;
    void *rb = (void *)(uintptr_t)out->dev_ptr;
    ncclResult_t nr = ncclSuccess;
    if (kind == 1) nr = g_nccl.ncclAllReduce(sb, rb, count, ndt, nop, pg->nccl_comm, stream);
    else if (kind == 2) nr = g_nccl.ncclAllGather(sb, rb, count, ndt, pg->nccl_comm, stream);
    else nr = g_nccl.ncclReduceScatter(sb, rb, count, ndt, nop, pg->nccl_comm, stream);
    if (nr != ncclSuccess) {
        if (!st->cu.is_capturing) rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "capture NCCL op %d failed: %d", kind, (int)nr);
        return false;
    }
    snprintf(payload, payload_sz, "nccl");
    return true;
}

/* -------------------------------------------------------------------------
 * Async Bucketed Multi-Tensor Pack -> NCCL AllReduce -> Unpack
 * ------------------------------------------------------------------------- */

/* Bucket verbs carry 1..RT_MAX_BUCKET_TENSORS handles; ERR_INVALID_ARG otherwise. */
static bool rt_streams_bucket_count_ok(int n, char *errcode, char *errbuf, size_t errsz) {
    if (n >= 1 && n <= RT_MAX_BUCKET_TENSORS) return true;
    strcpy(errcode, "ERR_INVALID_ARG");
    snprintf(errbuf, errsz, "bucket tensor count %d out of range 1..%d", n, RT_MAX_BUCKET_TENSORS);
    return false;
}

static bool rt_streams_parse_handle_list(char **toks, int ntoks, int start_idx, int n, bool csv_single,
                                         uint64_t *out_h, char *errcode, char *errbuf, size_t errsz) {
    if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return false;
    if (csv_single) {
        if (start_idx >= ntoks) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "missing bucket handle CSV");
            return false;
        }
        const char *p = toks[start_idx];
        int count = 0;
        while (*p && count < n) {
            const char *comma = strchr(p, ',');
            char buf[32];
            size_t len = comma ? (size_t)(comma - p) : strlen(p);
            if (len == 0 || len >= sizeof(buf)) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "bad handle in bucket CSV");
                return false;
            }
            memcpy(buf, p, len);
            buf[len] = '\0';
            if (!rt_parse_u64(buf, &out_h[count])) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "bad handle integer in bucket CSV");
                return false;
            }
            count++;
            if (!comma) break;
            p = comma + 1;
            if (!*p) {
                strcpy(errcode, "ERR_PARSE");
                snprintf(errbuf, errsz, "trailing comma in bucket CSV");
                return false;
            }
        }
        if (count != n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "bucket handle CSV count mismatch (got %d, expected %d)", count, n);
            return false;
        }
        return true;
    }
    if (start_idx + n > ntoks) {
        strcpy(errcode, "ERR_PARSE");
        snprintf(errbuf, errsz, "too few handles for bucket count %d", n);
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (!rt_parse_u64(toks[start_idx + i], &out_h[i])) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "bad handle token at bucket index %d", i);
            return false;
        }
    }
    return true;
}

static bool rt_streams_bucket_allreduce_async(RtState *st, int pg_id, const char *op_str,
                                              int wait_eid, int done_eid, int n,
                                              const uint64_t *in_hs, const uint64_t *out_hs,
                                              char *errcode, char *errbuf, size_t errsz) {
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "bucket allreduce requires an active nccl process group");
        return false;
    }
    ncclRedOp_t nop = ncclSum;
    if (!rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    if (n < 1 || n > RT_MAX_BUCKET_TENSORS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "bucket tensor count out of range");
        return false;
    }

    RtSlot *src_ne[RT_MAX_BUCKET_TENSORS];
    RtSlot *dst_ne[RT_MAX_BUCKET_TENSORS];
    int m = 0;
    RtDtype bucket_dt = DT_F32;
    bool dt_set = false;
    size_t total_numel = 0;
    size_t total_bytes = 0;
    bool all_inplace = true;
    size_t align_mask = 0;

    for (int i = 0; i < n; ++i) {
        RtSlot *s_in = rt_lookup_handle(st, in_hs[i]);
        RtSlot *s_out = rt_lookup_handle(st, out_hs[i]);
        if (!s_in || !s_out) {
            strcpy(errcode, "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "stale handle at bucket index %d", i);
            return false;
        }
        if (!s_in->is_cuda || !s_out->is_cuda) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "bucket allreduce requires CUDA slots");
            return false;
        }
        if (s_in->dtype != s_out->dtype || s_in->numel != s_out->numel) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "bucket src/dst mismatch at index %d", i);
            return false;
        }
        if (!dt_set) {
            bucket_dt = s_in->dtype;
            dt_set = true;
        } else if (s_in->dtype != bucket_dt) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "all tensors in a bucket must have identical dtype");
            return false;
        }
        if (s_in->numel == 0) continue;
        /* Prevent write-write races during parallel unpack */
        for (int j = 0; j < m; ++j) {
            if (dst_ne[j]->dev_ptr == s_out->dev_ptr) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz, "duplicate output buffer in bucket at index %d", i);
                return false;
            }
        }
        if (__builtin_add_overflow(total_numel, (size_t)s_in->numel, &total_numel) ||
            __builtin_add_overflow(total_bytes, s_in->nbytes, &total_bytes)) {
            strcpy(errcode, "ERR_OOM");
            snprintf(errbuf, errsz, "bucket total size overflow");
            return false;
        }
        if (s_in->dev_ptr != s_out->dev_ptr) all_inplace = false;
        align_mask |= s_in->nbytes | (size_t)s_in->dev_ptr | (size_t)s_out->dev_ptr;
        src_ne[m] = s_in;
        dst_ne[m] = s_out;
        m++;
    }

    ncclDataType_t ndt = ncclFloat32;
    if (!rt_dtype_to_nccl(bucket_dt, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype for bucket allreduce");
        return false;
    }

    if (!rt_streams_ensure_comm(st, ss, errcode, errbuf, errsz)) return false;
    if (!rt_streams_wait_event_on(st, ss, ss->comm_stream, wait_eid, errcode, errbuf, errsz)) return false;

    if (m == 0) {
        return rt_streams_record_event_on(st, ss, ss->comm_stream, done_eid, errcode, errbuf, errsz);
    }

    /* Fast path: single non-empty tensor bypasses staging copy completely */
    if (m == 1) {
        const void *sb = (const void *)(uintptr_t)src_ne[0]->dev_ptr;
        void *rb = (void *)(uintptr_t)dst_ne[0]->dev_ptr;
        if (!rt_dist_nccl_launch_on_stream(pg, 1, sb, rb, total_numel, ndt, nop, 0,
                                           ss->comm_stream, errcode, errbuf, errsz)) {
            return false;
        }
        return rt_streams_record_event_on(st, ss, ss->comm_stream, done_eid, errcode, errbuf, errsz);
    }

    /* Multi-tensor bucket: pack -> single ncclAllReduce -> unpack on comm_stream */
    if (!rt_streams_ensure_flat_buf(st, ss, total_bytes, errcode, errbuf, errsz)) return false;
    align_mask |= (size_t)ss->flat_buf;

    if (!st->cu.is_mock) {
        if (!rt_streams_ensure_bucket_ptx(st, ss, errcode, errbuf, errsz)) return false;
        if (!rt_streams_ensure_meta_ring(st, ss, errcode, errbuf, errsz)) return false;
        if (ss->meta_needs_drain) {
            if (!rt_streams_wait_comm(st, false)) {
                strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
                snprintf(errbuf, errsz, "cannot drain unfenced bucket metadata upload");
                return false;
            }
            ss->meta_needs_drain = false;
        }

        int ridx = ss->meta_ring_idx;
        ss->meta_ring_idx = (ridx + 1) % RT_BUCKET_RING;
        if (ss->meta_in_flight[ridx]) {
            CUresult sr = st->cu.cuEventSynchronize(ss->meta_ev[ridx]);
            if (sr != CUDA_SUCCESS) {
                st->poisoned = true;
                strcpy(errcode, "ERR_SESSION_POISONED");
                snprintf(errbuf, errsz, "bucket ring event sync failed: %d", sr);
                return false;
            }
            ss->meta_in_flight[ridx] = false;
        }

        size_t word_bytes = 1;
        CUfunction fn_pack = ss->fn_pack_u8;
        CUfunction fn_unpack = ss->fn_unpack_u8;
        if ((align_mask & 7u) == 0u) {
            word_bytes = 8; fn_pack = ss->fn_pack_u64; fn_unpack = ss->fn_unpack_u64;
        } else if ((align_mask & 3u) == 0u) {
            word_bytes = 4; fn_pack = ss->fn_pack_u32; fn_unpack = ss->fn_unpack_u32;
        } else if ((align_mask & 1u) == 0u) {
            word_bytes = 2; fn_pack = ss->fn_pack_u16; fn_unpack = ss->fn_unpack_u16;
        }

        uint64_t *mhost = (uint64_t *)ss->pinned_meta[ridx];
        uint64_t cur_words = 0;
        CUdeviceptr dev_src_ptrs = ss->dev_meta[ridx];
        CUdeviceptr dev_dst_ptrs = dev_src_ptrs;
        CUdeviceptr dev_offs = 0;
        size_t meta_bytes = 0;

        if (all_inplace) {
            for (int i = 0; i < m; ++i) {
                mhost[i] = (uint64_t)src_ne[i]->dev_ptr;
            }
            uint64_t *offs_dst = mhost + m;
            for (int i = 0; i < m; ++i) {
                offs_dst[i] = cur_words;
                cur_words += (uint64_t)(src_ne[i]->nbytes / word_bytes);
            }
            offs_dst[m] = cur_words;
            dev_offs = ss->dev_meta[ridx] + (CUdeviceptr)((size_t)m * sizeof(uint64_t));
            meta_bytes = (size_t)(2 * m + 1) * sizeof(uint64_t);
        } else {
            for (int i = 0; i < m; ++i) {
                mhost[i] = (uint64_t)src_ne[i]->dev_ptr;
                mhost[m + i] = (uint64_t)dst_ne[i]->dev_ptr;
            }
            uint64_t *offs_dst = mhost + 2 * m;
            for (int i = 0; i < m; ++i) {
                offs_dst[i] = cur_words;
                cur_words += (uint64_t)(src_ne[i]->nbytes / word_bytes);
            }
            offs_dst[m] = cur_words;
            dev_dst_ptrs = ss->dev_meta[ridx] + (CUdeviceptr)((size_t)m * sizeof(uint64_t));
            dev_offs = ss->dev_meta[ridx] + (CUdeviceptr)((size_t)(2 * m) * sizeof(uint64_t));
            meta_bytes = (size_t)(3 * m + 1) * sizeof(uint64_t);
        }

        bool async_meta = ss->meta_is_pinned[ridx] && st->cu.cuMemcpyHtoDAsync_v2;
        if (!async_meta && !rt_streams_wait_comm(st, false)) {
            /* The legacy-stream copy would race earlier comm-stream metadata reads. */
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "cannot drain comm stream before bucket metadata HtoD");
            return false;
        }
        CUresult hr = async_meta
            ? st->cu.cuMemcpyHtoDAsync_v2(ss->dev_meta[ridx], mhost, meta_bytes, ss->comm_stream)
            : st->cu.cuMemcpyHtoD_v2(ss->dev_meta[ridx], mhost, meta_bytes);
        if (hr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "bucket metadata HtoD failed: %d", hr);
            return false;
        }
        if (async_meta) {
            /* Protect the host source even if pack/NCCL/unpack fails later. Device metadata
             * is only accessed on comm_stream, so its reuse is already stream ordered. */
            CUresult er = st->cu.cuEventRecord(ss->meta_ev[ridx], ss->comm_stream);
            if (er != CUDA_SUCCESS) {
                /* A timeout leaves the copy queued. Do not reuse ring storage until it drains. */
                ss->meta_needs_drain = !rt_streams_wait_comm(st, false);
                strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_CUDA");
                snprintf(errbuf, errsz, "bucket metadata event record failed: %d", er);
                return false;
            }
            ss->meta_in_flight[ridx] = true;
        } else {
            /* Pageable HtoD may return after staging, before the legacy-stream copy finishes. */
            CUresult sr = st->cu.cuStreamSynchronize(NULL);
            if (sr != CUDA_SUCCESS) {
                st->poisoned = true;
                strcpy(errcode, "ERR_SESSION_POISONED");
                snprintf(errbuf, errsz, "bucket metadata HtoD sync failed: %d", sr);
                return false;
            }
            st->cuda_syncs++;
        }

        int32_t m32 = (int32_t)m;
        uint64_t total_words = cur_words;
        unsigned int gx = (unsigned int)((total_words + 255ULL) / 256ULL);
        CUdeviceptr flat_p = ss->flat_buf;
        void *pack_params[5] = { &flat_p, &dev_src_ptrs, &dev_offs, &m32, &total_words };
        CUresult lr = st->cu.cuLaunchKernel(fn_pack, gx, 1u, 1u, 256u, 1u, 1u, 0,
                                            ss->comm_stream, pack_params, NULL);
        if (lr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "bucket pack PTX launch failed: %d", lr);
            return false;
        }
        st->cuda_launches++;

        void *flat_ptr = (void *)(uintptr_t)ss->flat_buf;
        if (!rt_dist_nccl_launch_on_stream(pg, 1, flat_ptr, flat_ptr, total_numel, ndt, nop, 0,
                                           ss->comm_stream, errcode, errbuf, errsz)) {
            return false;
        }

        void *unpack_params[5] = { &flat_p, &dev_dst_ptrs, &dev_offs, &m32, &total_words };
        lr = st->cu.cuLaunchKernel(fn_unpack, gx, 1u, 1u, 256u, 1u, 1u, 0,
                                   ss->comm_stream, unpack_params, NULL);
        if (lr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "bucket unpack PTX launch failed: %d", lr);
            return false;
        }
        st->cuda_launches++;
    } else {
        /* Mock CUDA fallback using async/sync D2D scatter/gather */
        size_t off = 0;
        for (int i = 0; i < m; ++i) {
            CUresult r = st->cu.cuMemcpyDtoDAsync_v2
                ? st->cu.cuMemcpyDtoDAsync_v2(ss->flat_buf + (CUdeviceptr)off, src_ne[i]->dev_ptr, src_ne[i]->nbytes, ss->comm_stream)
                : (st->cu.cuMemcpyDtoD_v2 ? st->cu.cuMemcpyDtoD_v2(ss->flat_buf + (CUdeviceptr)off, src_ne[i]->dev_ptr, src_ne[i]->nbytes) : CUDA_SUCCESS);
            if (r != CUDA_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "mock bucket pack D2D failed: %d", r);
                return false;
            }
            off += src_ne[i]->nbytes;
        }
        void *flat_ptr = (void *)(uintptr_t)ss->flat_buf;
        if (!rt_dist_nccl_launch_on_stream(pg, 1, flat_ptr, flat_ptr, total_numel, ndt, nop, 0,
                                           ss->comm_stream, errcode, errbuf, errsz)) {
            return false;
        }
        off = 0;
        for (int i = 0; i < m; ++i) {
            CUresult r = st->cu.cuMemcpyDtoDAsync_v2
                ? st->cu.cuMemcpyDtoDAsync_v2(dst_ne[i]->dev_ptr, ss->flat_buf + (CUdeviceptr)off, dst_ne[i]->nbytes, ss->comm_stream)
                : (st->cu.cuMemcpyDtoD_v2 ? st->cu.cuMemcpyDtoD_v2(dst_ne[i]->dev_ptr, ss->flat_buf + (CUdeviceptr)off, dst_ne[i]->nbytes) : CUDA_SUCCESS);
            if (r != CUDA_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "mock bucket unpack D2D failed: %d", r);
                return false;
            }
            off += dst_ne[i]->nbytes;
        }
    }

    return rt_streams_record_event_on(st, ss, ss->comm_stream, done_eid, errcode, errbuf, errsz);
}

/* Grouped zero-copy async AllGather (kind=2) or ReduceScatter (kind=3) across n layer tensors
 * on comm_stream via ncclGroupStart/ncclGroupEnd, overlapped with compute via CUDA events. */
static bool rt_streams_bucket_fsdp_async(RtState *st, int kind, int pg_id, const char *op_str,
                                         int wait_eid, int done_eid, int n,
                                         const uint64_t *in_hs, const uint64_t *out_hs,
                                         char *errcode, char *errbuf, size_t errsz) {
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "bucket FSDP collective requires an active nccl process group");
        return false;
    }
    ncclRedOp_t nop = ncclSum;
    if (kind == 3 && !rt_streams_parse_nccl_op(op_str, &nop, errcode, errbuf, errsz)) return false;
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) {
        return false;
    }
    if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return false;

    int W = pg->world_size;
    RtSlot *src_ne[RT_MAX_BUCKET_TENSORS];
    RtSlot *dst_ne[RT_MAX_BUCKET_TENSORS];
    ncclDataType_t ndts[RT_MAX_BUCKET_TENSORS];
    size_t counts[RT_MAX_BUCKET_TENSORS];
    int m = 0;

    for (int i = 0; i < n; ++i) {
        RtSlot *s_in = rt_lookup_handle(st, in_hs[i]);
        RtSlot *s_out = rt_lookup_handle(st, out_hs[i]);
        if (!s_in || !s_out) {
            strcpy(errcode, "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "stale handle at FSDP bucket index %d", i);
            return false;
        }
        if (!s_in->is_cuda || !s_out->is_cuda || s_in->dtype != s_out->dtype) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "FSDP bucket requires matching CUDA slots at index %d", i);
            return false;
        }
        ncclDataType_t ndt = ncclFloat32;
        if (!rt_dtype_to_nccl(s_in->dtype, &ndt)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "unsupported NCCL dtype in FSDP bucket at index %d", i);
            return false;
        }
        size_t cnt = 0;
        if (kind == 2) {
            int64_t expected_out = 0;
            if (__builtin_mul_overflow(s_in->numel, (int64_t)W, &expected_out) || s_out->numel != expected_out) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz, "FSDP bucket AllGather out.numel != in.numel * W at index %d", i);
                return false;
            }
            cnt = (size_t)s_in->numel;
        } else {
            if (W <= 0 || (s_in->numel % (int64_t)W) != 0 || s_out->numel != (s_in->numel / (int64_t)W)) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz, "FSDP bucket ReduceScatter size mismatch at index %d", i);
                return false;
            }
            cnt = (size_t)s_out->numel;
        }
        if (cnt == 0) continue;
        for (int j = 0; j < m; ++j) {
            if (dst_ne[j]->dev_ptr == s_out->dev_ptr) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz, "duplicate output buffer in FSDP bucket at index %d", i);
                return false;
            }
        }
        src_ne[m] = s_in;
        dst_ne[m] = s_out;
        ndts[m] = ndt;
        counts[m] = cnt;
        m++;
    }

    if (!rt_streams_ensure_comm(st, ss, errcode, errbuf, errsz)) return false;
    if (!rt_streams_wait_event_on(st, ss, ss->comm_stream, wait_eid, errcode, errbuf, errsz)) return false;
    if (m == 0) {
        return rt_streams_record_event_on(st, ss, ss->comm_stream, done_eid, errcode, errbuf, errsz);
    }

    bool use_group = (m > 1 && g_nccl.ncclGroupStart && g_nccl.ncclGroupEnd);
    ncclResult_t nr = use_group ? g_nccl.ncclGroupStart() : ncclSuccess;
    if (nr == ncclSuccess) {
        ncclResult_t first_err = ncclSuccess;
        for (int i = 0; i < m && first_err == ncclSuccess; ++i) {
            const void *sb = (const void *)(uintptr_t)src_ne[i]->dev_ptr;
            void *rb = (void *)(uintptr_t)dst_ne[i]->dev_ptr;
            if (kind == 2) {
                first_err = g_nccl.ncclAllGather(sb, rb, counts[i], ndts[i], pg->nccl_comm, ss->comm_stream);
            } else {
                first_err = g_nccl.ncclReduceScatter(sb, rb, counts[i], ndts[i], nop, pg->nccl_comm, ss->comm_stream);
            }
        }
        ncclResult_t end_err = use_group ? g_nccl.ncclGroupEnd() : ncclSuccess;
        nr = (first_err != ncclSuccess) ? first_err : end_err;
    }
    if (nr != ncclSuccess) {
        rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "grouped FSDP async NCCL op %d failed: %d", kind, (int)nr);
        return false;
    }
    return rt_streams_record_event_on(st, ss, ss->comm_stream, done_eid, errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * RPC Dispatcher: Returns 1 = OK, -1 = ERROR, 0 = unknown verb
 * ------------------------------------------------------------------------- */

static bool rt_dma_sync_all(RtState *st);

static int rt_cuda_streams_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                                        char *payload, size_t payload_sz,
                                        char *errcode, char *errbuf, size_t errsz) {
    payload[0] = '\0';
    /* Host syncs on a capturing stream fail and (via rt_streams_sync_handle) would poison the
     * session, and eager async NCCL work must never be captured while peers run it eagerly
     * (S7 policy); only explicit NCCL_*_CAPTURE verbs run on the capturing stream. */
    bool is_nccl_capture = (strcmp(verb, "NCCL_ALLREDUCE_CAPTURE") == 0 ||
                            strcmp(verb, "NCCL_ALLGATHER_CAPTURE") == 0 ||
                            strcmp(verb, "NCCL_REDUCESCATTER_CAPTURE") == 0);
    if (st->cu.is_capturing &&
        (strcmp(verb, "STREAM_SYNC") == 0 || strcmp(verb, "EVENT_SYNC") == 0 ||
         strcmp(verb, "EVENT_ELAPSED_MS") == 0 || (strncmp(verb, "NCCL_", 5) == 0 && !is_nccl_capture))) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "%s is not allowed during CUDA Graph capture", verb);
        return -1;
    }

    if (strcmp(verb, "STREAM_CREATE") == 0) {
        int prio = 0;
        if (ntoks < 3 || ntoks > 4 || (ntoks == 4 && !rt_parse_int(toks[3], &prio))) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_CREATE expects [prio]");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        int sid = -1;
        for (int i = 1; i < RT_MAX_STREAMS; ++i) {
            if (!ss->stream_used[i]) { sid = i; break; }
        }
        if (sid < 0) {
            strcpy(errcode, "ERR_OOM");
            snprintf(errbuf, errsz, "stream pool full (max %d)", RT_MAX_STREAMS - 1);
            return -1;
        }
        /* CR9-W3: PLAN_RUN ASYNC replays left unjoined on the default stream are joined before the
         * first user stream can read their outputs (ASYNC is refused from then on). */
        if (!st->has_user_streams && !st->cu.is_capturing &&
            !rt_streams_sync_handle(st, ss->default_stream, errcode, errbuf, errsz))
            return -1;
        CUstream s = NULL;
        if (!rt_streams_create_raw(st, ss, prio, &s, errcode, errbuf, errsz)) return -1;
        ss->streams[sid] = s;
        ss->stream_used[sid] = true;
        st->has_user_streams = true;
        snprintf(payload, payload_sz, "%d", sid);
        return 1;
    }

    if (strcmp(verb, "STREAM_SET") == 0) {
        int sid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &sid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_SET expects sid");
            return -1;
        }
        if (st->cu.is_capturing) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "cannot switch stream during CUDA Graph capture");
            return -1;
        }
        if (st->cu.aux_forked) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "cannot switch user stream while aux stream is forked");
            return -1;
        }
        /* The bare pool: re-selecting the default stream runs nothing off it, and the non-default
         * branch below joins the default stream and marks user streams live itself. */
        RtCudaStreamsState *ss = rt_streams_pool(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        CUstream target = NULL;
        if (!rt_streams_resolve(st, ss, sid, &target, errcode, errbuf, errsz)) return -1;
        /* CR9-W3: selecting any non-default stream (incl. the comm stream, sid -1) ends the
         * single-stream epoch model. Join unjoined PLAN_RUN ASYNC work on the default stream
         * first, then mark user streams live so a SYNC on that stream can never advance
         * comp_completed_epoch past default-stream work (and PLAN_FREE drains every stream). */
        if (target != ss->default_stream) {
            if (!st->has_user_streams &&
                !rt_streams_sync_handle(st, ss->default_stream, errcode, errbuf, errsz))
                return -1;
            st->has_user_streams = true;
        }
        if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
            if (rt_cublas_set_stream(st, target) != CUBLAS_STATUS_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "cublasSetStream_v2 failed");
                return -1;
            }
        }
        st->cu.stream = target;
        if (sid != -2) ss->active_sid = sid;
        return 1;
    }

    if (strcmp(verb, "STREAM_CAP_SET") == 0) {
        int sid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &sid) || sid < 0) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_CAP_SET expects sid >= 0");
            return -1;
        }
        if (!st->cu.is_capturing) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "STREAM_CAP_SET requires an active CUDA Graph capture");
            return -1;
        }
        if (st->cu.aux_forked) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "cannot switch user stream while aux stream is forked");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_pool(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        CUstream target = NULL;
        if (!rt_streams_resolve(st, ss, sid, &target, errcode, errbuf, errsz)) return -1;
        if (target != st->cu.cap_origin_stream && !st->cu.is_mock) {
            if (!st->cu.cuStreamGetCaptureInfo_v2) {
                strcpy(errcode, "ERR_UNSUPPORTED");
                snprintf(errbuf, errsz, "STREAM_CAP_SET requires cuStreamGetCaptureInfo_v2");
                return -1;
            }
            int cap_st = 0;
            uint64_t cap_id = 0;
            CUresult ci = st->cu.cuStreamGetCaptureInfo_v2(target, &cap_st, &cap_id, NULL, NULL, NULL);
            if (ci != CUDA_SUCCESS || cap_st != 1 ||
                (st->cu.cap_origin_id != 0 && cap_id != st->cu.cap_origin_id)) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz,
                         "STREAM_CAP_SET: stream %d is not joined to active CUDA Graph capture", sid);
                return -1;
            }
        }
        if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
            if (rt_cublas_set_stream(st, target) != CUBLAS_STATUS_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "cublasSetStream_v2 failed during capture stream switch");
                return -1;
            }
        }
        st->cu.stream = target;
        ss->active_sid = sid;
        if (target != st->cu.cap_origin_stream) {
            int idx = rt_streams_cap_slot(ss, target);
            if (idx >= 0) ss->cap_work_seq[idx] = ++ss->cap_dag_seq;
        }
        return 1;
    }

    if (strcmp(verb, "STREAM_GET") == 0) {
        if (ntoks != 3) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_GET takes no args");
            return -1;
        }
        /* A read-only query runs no client work, so it must not mark user streams live (that would
         * permanently turn every later PLAN_RUN ASYNC into a joined run): the bare pool suffices. */
        RtCudaStreamsState *ss = rt_streams_pool(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        snprintf(payload, payload_sz, "%d", ss->active_sid);
        return 1;
    }

    if (strcmp(verb, "STREAM_SYNC") == 0) {
        int sid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &sid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_SYNC expects sid");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (sid == -1 && !ss->has_comm_stream) return 1;
        CUstream s = NULL;
        if (!rt_streams_resolve(st, ss, sid, &s, errcode, errbuf, errsz)) return -1;
        if (!rt_streams_sync_handle(st, s, errcode, errbuf, errsz)) return -1;
        rt_p2p_ar_on_stream_sync(s);
        if (!rt_p2p_ar_check_poison(st, errcode, errbuf, errsz)) return -1;
        if (sid == 0 && !rt_dma_sync_all(st)) {
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "STREAM_SYNC: SHM DMA channel fault or CUDA stream error");
            return -1;
        }
        return 1;
    }

    if (strcmp(verb, "STREAM_FREE") == 0) {
        int sid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &sid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_FREE expects sid");
            return -1;
        }
        if (st->cu.is_capturing) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "cannot free stream during CUDA Graph capture");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (sid < 1 || sid >= RT_MAX_STREAMS || !ss->stream_used[sid]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid or non-freeable stream id: %d", sid);
            return -1;
        }
        if (!rt_streams_sync_handle(st, ss->streams[sid], errcode, errbuf, errsz)) return -1;
        if (ss->active_sid == sid) {
            /* cuBLAS is bound to this stream: rebind it first, and keep the stream (and the
             * selection) if that fails, so the handle never refers to a destroyed stream. */
            if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2 &&
                rt_cublas_set_stream(st, ss->default_stream) != CUBLAS_STATUS_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "cublasSetStream_v2 failed; stream %d not freed", sid);
                return -1;
            }
            st->cu.stream = ss->default_stream;
            ss->active_sid = 0;
        }
        /* Synced above: detach its cuBLASLt buffers and P2P stream tracking before CUstream address reuse. */
        rt_p2p_ar_on_stream_free(ss->streams[sid]);
        rt_cublaslt_on_stream_free(st, ss->streams[sid]);
        if (st->cu.fp8_lt_on_stream_free) st->cu.fp8_lt_on_stream_free(st, ss->streams[sid]);
        CUresult dr = st->cu.cuStreamDestroy_v2(ss->streams[sid]);
        ss->streams[sid] = NULL;
        ss->stream_used[sid] = false;
        if (dr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuStreamDestroy_v2 failed: %d", dr);
            return -1;
        }
        return 1;
    }

    if (strcmp(verb, "EVENT_CREATE") == 0) {
        int flags = 0;
        if (ntoks < 3 || ntoks > 4 || (ntoks == 4 && (!rt_parse_int(toks[3], &flags) || flags < 0))) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "EVENT_CREATE expects [flags]");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        int eid = -1;
        for (int i = 1; i < RT_MAX_EVENTS; ++i) {
            if (!ss->event_used[i]) { eid = i; break; }
        }
        if (eid < 0) {
            strcpy(errcode, "ERR_OOM");
            snprintf(errbuf, errsz, "event pool full (max %d)", RT_MAX_EVENTS - 1);
            return -1;
        }
        CUevent ev = NULL;
        CUresult r = st->cu.cuEventCreate(&ev, (unsigned int)flags);
        if (r != CUDA_SUCCESS || !ev) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuEventCreate failed: %d", r);
            return -1;
        }
        ss->events[eid] = ev;
        ss->event_used[eid] = true;
        ss->event_recorded[eid] = false;
        ss->ev_cap_src_idx[eid] = -1;
        ss->ev_cap_rec_seq[eid] = 0;
        snprintf(payload, payload_sz, "%d", eid);
        return 1;
    }

    if (strcmp(verb, "EVENT_RECORD") == 0) {
        int eid = 0, sid = 0;
        if (ntoks != 5 || !rt_parse_int(toks[3], &eid) || !rt_parse_int(toks[4], &sid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "EVENT_RECORD expects eid sid");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (eid < 1 || eid >= RT_MAX_EVENTS || !ss->event_used[eid]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid event id: %d", eid);
            return -1;
        }
        CUstream s = NULL;
        if (!rt_streams_resolve(st, ss, sid, &s, errcode, errbuf, errsz)) return -1;
        if (!rt_streams_record_event_on(st, ss, s, eid, errcode, errbuf, errsz)) return -1;
        if (st->cu.is_capturing) {
            int idx = rt_streams_cap_slot(ss, s);
            ss->ev_cap_src_idx[eid] = idx;
            ss->ev_cap_rec_seq[eid] = (idx >= 0) ? ss->cap_work_seq[idx] : 0;
        }
        return 1;
    }

    if (strcmp(verb, "STREAM_WAIT_EVENT") == 0) {
        int sid = 0, eid = 0;
        if (ntoks != 5 || !rt_parse_int(toks[3], &sid) || !rt_parse_int(toks[4], &eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "STREAM_WAIT_EVENT expects sid eid");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (eid < 1 || eid >= RT_MAX_EVENTS || !ss->event_used[eid]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid event id: %d", eid);
            return -1;
        }
        CUstream s = NULL;
        if (!rt_streams_resolve(st, ss, sid, &s, errcode, errbuf, errsz)) return -1;
        if (!rt_streams_wait_event_on(st, ss, s, eid, errcode, errbuf, errsz)) return -1;
        if (st->cu.is_capturing) {
            int dst_idx = rt_streams_cap_slot(ss, s);
            int src_idx = ss->ev_cap_src_idx[eid];
            if (s != st->cu.cap_origin_stream && dst_idx >= 0) {
                ss->cap_work_seq[dst_idx] = ++ss->cap_dag_seq;
            }
            if (src_idx >= 0 && src_idx != dst_idx && ss->ev_cap_rec_seq[eid] > ss->cap_joined_seq[src_idx]) {
                ss->cap_joined_seq[src_idx] = ss->ev_cap_rec_seq[eid];
            }
        }
        return 1;
    }

    if (strcmp(verb, "EVENT_SYNC") == 0) {
        int eid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "EVENT_SYNC expects eid");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (eid < 1 || eid >= RT_MAX_EVENTS || !ss->event_used[eid]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid event id: %d", eid);
            return -1;
        }
        CUresult r = st->cu.cuEventSynchronize(ss->events[eid]);
        if (r != CUDA_SUCCESS) {
            st->poisoned = true;
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "cuEventSynchronize failed: %d", r);
            return -1;
        }
        return 1;
    }

    if (strcmp(verb, "EVENT_ELAPSED_MS") == 0) {
        int e1 = 0, e2 = 0;
        if (ntoks != 5 || !rt_parse_int(toks[3], &e1) || !rt_parse_int(toks[4], &e2)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "EVENT_ELAPSED_MS expects e1 e2");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (e1 < 1 || e1 >= RT_MAX_EVENTS || !ss->event_used[e1] || !ss->event_recorded[e1] ||
            e2 < 1 || e2 >= RT_MAX_EVENTS || !ss->event_used[e2] || !ss->event_recorded[e2]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid or unrecorded event ids: %d %d", e1, e2);
            return -1;
        }
        if (!st->cu.cuEventElapsedTime) {
            strcpy(errcode, "ERR_UNSUPPORTED");
            snprintf(errbuf, errsz, "cuEventElapsedTime not available");
            return -1;
        }
        CUresult sr = st->cu.cuEventSynchronize(ss->events[e2]);
        if (sr != CUDA_SUCCESS) {
            st->poisoned = true;
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "cuEventSynchronize failed: %d", sr);
            return -1;
        }
        float ms = 0.0f;
        CUresult er = st->cu.cuEventElapsedTime(&ms, ss->events[e1], ss->events[e2]);
        if (er != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuEventElapsedTime failed: %d", er);
            return -1;
        }
        snprintf(payload, payload_sz, "%.6f", (double)ms);
        return 1;
    }

    if (strcmp(verb, "EVENT_FREE") == 0) {
        int eid = 0;
        if (ntoks != 4 || !rt_parse_int(toks[3], &eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "EVENT_FREE expects eid");
            return -1;
        }
        if (st->cu.is_capturing) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "cannot free event during CUDA Graph capture");
            return -1;
        }
        RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
        if (!ss) return -1;
        if (eid < 1 || eid >= RT_MAX_EVENTS || !ss->event_used[eid]) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid event id: %d", eid);
            return -1;
        }
        CUresult dr = st->cu.cuEventDestroy_v2(ss->events[eid]);
        ss->events[eid] = NULL;
        ss->event_used[eid] = false;
        ss->event_recorded[eid] = false;
        ss->ev_cap_src_idx[eid] = -1;
        ss->ev_cap_rec_seq[eid] = 0;
        if (dr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuEventDestroy_v2 failed: %d", dr);
            return -1;
        }
        return 1;
    }

    if (strcmp(verb, "NCCL_COMM_SYNC") == 0) {
        if (ntoks != 3) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_COMM_SYNC takes no args");
            return -1;
        }
        if (!st->is_cuda || !st->cu.loaded) {
            strcpy(errcode, "ERR_NO_CUDA");
            snprintf(errbuf, errsz, "NCCL_COMM_SYNC requires a CUDA backend");
            return -1;
        }
        if (st->poisoned) {
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "NCCL_COMM_SYNC: session poisoned after prior CUDA error");
            return -1;
        }
        if (!rt_dma_sync_all(st)) {
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "NCCL_COMM_SYNC: SHM DMA sync failed or timed out");
            return -1;
        }
        if (!rt_streams_wait_comm(st, false)) {
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "NCCL_COMM_SYNC failed or timed out");
            return -1;
        }
        return 1;
    }

    if (strcmp(verb, "NCCL_ALLREDUCE_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 9 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
            !rt_parse_int(toks[7], &wait_eid) || !rt_parse_int(toks[8], &done_eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_ALLREDUCE_ASYNC expects pg_id in_h out_h op wait_eid done_eid");
            return -1;
        }
        return rt_streams_nccl_async_op(st, 1, pg_id, in_h, out_h, toks[6], 0,
                                        wait_eid, done_eid, errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_ALLGATHER_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 8 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
            !rt_parse_int(toks[6], &wait_eid) || !rt_parse_int(toks[7], &done_eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_ALLGATHER_ASYNC expects pg_id in_h out_h wait_eid done_eid");
            return -1;
        }
        return rt_streams_nccl_async_op(st, 2, pg_id, in_h, out_h, NULL, 0,
                                        wait_eid, done_eid, errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_REDUCESCATTER_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 9 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
            !rt_parse_int(toks[7], &wait_eid) || !rt_parse_int(toks[8], &done_eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_REDUCESCATTER_ASYNC expects pg_id in_h out_h op wait_eid done_eid");
            return -1;
        }
        return rt_streams_nccl_async_op(st, 3, pg_id, in_h, out_h, toks[6], 0,
                                        wait_eid, done_eid, errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_BROADCAST_ASYNC") == 0) {
        int pg_id = 0, root = 0, wait_eid = 0, done_eid = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 9 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h) ||
            !rt_parse_int(toks[6], &root) ||
            !rt_parse_int(toks[7], &wait_eid) || !rt_parse_int(toks[8], &done_eid)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BROADCAST_ASYNC expects pg_id in_h out_h root wait_eid done_eid");
            return -1;
        }
        return rt_streams_nccl_async_op(st, 4, pg_id, in_h, out_h, NULL, root,
                                        wait_eid, done_eid, errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_BUCKET_ALLREDUCE_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0, n = 0;
        if (ntoks < 9 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_int(toks[5], &wait_eid) || !rt_parse_int(toks[6], &done_eid) ||
            !rt_parse_int(toks[7], &n)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLREDUCE_ASYNC expects pg_id op wait_eid done_eid n h0...");
            return -1;
        }
        /* Range-check n before the ntoks arithmetic below (8 + n overflows int for a huge n). */
        if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return -1;
        bool csv_mode = (ntoks == 9 && (n == 1 || strchr(toks[8], ',') != NULL));
        if (!csv_mode && ntoks != 8 + n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLREDUCE_ASYNC handle count mismatch");
            return -1;
        }
        uint64_t hs[RT_MAX_BUCKET_TENSORS];
        if (!rt_streams_parse_handle_list(toks, ntoks, 8, n, csv_mode, hs, errcode, errbuf, errsz)) return -1;
        return rt_streams_bucket_allreduce_async(st, pg_id, toks[4], wait_eid, done_eid, n, hs, hs,
                                                 errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_BUCKET_ALLREDUCE_OUT_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0, n = 0;
        if (ntoks < 10 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_int(toks[5], &wait_eid) || !rt_parse_int(toks[6], &done_eid) ||
            !rt_parse_int(toks[7], &n)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLREDUCE_OUT_ASYNC expects pg_id op wait_eid done_eid n in... out...");
            return -1;
        }
        /* Range-check n before the ntoks arithmetic below (8 + 2 * n overflows int for a huge n). */
        if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return -1;
        bool csv_mode = (ntoks == 10 && (n == 1 || (strchr(toks[8], ',') != NULL && strchr(toks[9], ',') != NULL)));
        if (!csv_mode && ntoks != 8 + 2 * n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLREDUCE_OUT_ASYNC handle count mismatch");
            return -1;
        }
        uint64_t in_hs[RT_MAX_BUCKET_TENSORS], out_hs[RT_MAX_BUCKET_TENSORS];
        if (!rt_streams_parse_handle_list(toks, ntoks, 8, n, csv_mode, in_hs, errcode, errbuf, errsz)) return -1;
        int out_start = csv_mode ? 9 : (8 + n);
        if (!rt_streams_parse_handle_list(toks, ntoks, out_start, n, csv_mode, out_hs, errcode, errbuf, errsz)) return -1;
        return rt_streams_bucket_allreduce_async(st, pg_id, toks[4], wait_eid, done_eid, n, in_hs, out_hs,
                                                 errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_BUCKET_ALLGATHER_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0, n = 0;
        if (ntoks < 9 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_int(toks[4], &wait_eid) || !rt_parse_int(toks[5], &done_eid) ||
            !rt_parse_int(toks[6], &n)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLGATHER_ASYNC expects pg_id wait_eid done_eid n in... out...");
            return -1;
        }
        if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return -1;
        bool csv_mode = (ntoks == 9 && (n == 1 || (strchr(toks[7], ',') != NULL && strchr(toks[8], ',') != NULL)));
        if (!csv_mode && ntoks != 7 + 2 * n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_ALLGATHER_ASYNC handle count mismatch");
            return -1;
        }
        uint64_t in_hs[RT_MAX_BUCKET_TENSORS], out_hs[RT_MAX_BUCKET_TENSORS];
        if (!rt_streams_parse_handle_list(toks, ntoks, 7, n, csv_mode, in_hs, errcode, errbuf, errsz)) return -1;
        int out_start = csv_mode ? 8 : (7 + n);
        if (!rt_streams_parse_handle_list(toks, ntoks, out_start, n, csv_mode, out_hs, errcode, errbuf, errsz)) return -1;
        return rt_streams_bucket_fsdp_async(st, 2, pg_id, NULL, wait_eid, done_eid, n, in_hs, out_hs,
                                            errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_BUCKET_REDUCESCATTER_ASYNC") == 0) {
        int pg_id = 0, wait_eid = 0, done_eid = 0, n = 0;
        if (ntoks < 10 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_int(toks[5], &wait_eid) || !rt_parse_int(toks[6], &done_eid) ||
            !rt_parse_int(toks[7], &n)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_REDUCESCATTER_ASYNC expects pg_id op wait_eid done_eid n in... out...");
            return -1;
        }
        if (!rt_streams_bucket_count_ok(n, errcode, errbuf, errsz)) return -1;
        bool csv_mode = (ntoks == 10 && (n == 1 || (strchr(toks[8], ',') != NULL && strchr(toks[9], ',') != NULL)));
        if (!csv_mode && ntoks != 8 + 2 * n) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_BUCKET_REDUCESCATTER_ASYNC handle count mismatch");
            return -1;
        }
        uint64_t in_hs[RT_MAX_BUCKET_TENSORS], out_hs[RT_MAX_BUCKET_TENSORS];
        if (!rt_streams_parse_handle_list(toks, ntoks, 8, n, csv_mode, in_hs, errcode, errbuf, errsz)) return -1;
        int out_start = csv_mode ? 9 : (8 + n);
        if (!rt_streams_parse_handle_list(toks, ntoks, out_start, n, csv_mode, out_hs, errcode, errbuf, errsz)) return -1;
        return rt_streams_bucket_fsdp_async(st, 3, pg_id, toks[4], wait_eid, done_eid, n, in_hs, out_hs,
                                            errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_ALLREDUCE_CAPTURE") == 0) {
        int pg_id = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 7 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_ALLREDUCE_CAPTURE expects pg_id in_h out_h op");
            return -1;
        }
        return rt_streams_nccl_capture_op(st, 1, pg_id, in_h, out_h, toks[6], payload, payload_sz,
                                          errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_ALLGATHER_CAPTURE") == 0) {
        int pg_id = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 6 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_ALLGATHER_CAPTURE expects pg_id in_h out_h");
            return -1;
        }
        return rt_streams_nccl_capture_op(st, 2, pg_id, in_h, out_h, NULL, payload, payload_sz,
                                          errcode, errbuf, errsz) ? 1 : -1;
    }

    if (strcmp(verb, "NCCL_REDUCESCATTER_CAPTURE") == 0) {
        int pg_id = 0;
        uint64_t in_h = 0, out_h = 0;
        if (ntoks != 7 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &out_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "NCCL_REDUCESCATTER_CAPTURE expects pg_id in_h out_h op");
            return -1;
        }
        return rt_streams_nccl_capture_op(st, 3, pg_id, in_h, out_h, toks[6], payload, payload_sz,
                                          errcode, errbuf, errsz) ? 1 : -1;
    }

    return 0;
}

static inline bool rt_streams_is_comm(const RtCudaStreamsState *ss, CUstream s) {
    return ss && s && s == ss->comm_stream;
}

/* rt_dist.h hook: true iff neither the comm stream nor any per-group comm lane has queued work, so the one-shot
 * arena (owned by the compute stream) is never reused while a lane collective may still run (fail closed: a
 * query error counts as busy). */
static bool rt_streams_comm_idle(RtState *st) {
    if (!st || !st->is_cuda || !st->cu.loaded) return true;
    RtCudaStreamsState *ss = st->streams_state ? (RtCudaStreamsState *)st->streams_state : NULL;
    if (!ss && g_nccl_comm_stream_active <= 0) return true;
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery) return false;
    if (ss) {
        if (ss->comm_stream && g_nccl_p2p.cuStreamQuery(ss->comm_stream) != CUDA_SUCCESS) return false;
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
            if (ss->lanes[i].stream && g_nccl_p2p.cuStreamQuery(ss->lanes[i].stream) != CUDA_SUCCESS) return false;
        }
    }
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_dist_groups[i].active && g_dist_groups[i].nccl_comm_stream && !rt_dist_group_foreign(i) &&
            g_nccl_p2p.cuStreamQuery(g_dist_groups[i].nccl_comm_stream) != CUDA_SUCCESS) {
            return false;
        }
    }
    return true;
}
/* No wedge tracking in this tree: a failed replay takes the synchronous bounded drain (rt_dg_abort_async below),
 * which poisons the session instead of leaving comm kernels running. */
static bool rt_streams_comm_wedged(void) { return false; }

static void rt_dg_streams_ensure(RtState *st) {
    char ec[64] = {0}, eb[256] = {0};
    (void)rt_streams_ensure(st, ec, eb, sizeof(eb));
}
static void rt_dg_abort_mask(RtState *st, uint32_t mask) {
    (void)st;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if ((mask & (1u << i)) && g_dist_groups[i].active && !rt_dist_group_foreign(i)) {
            rt_nccl_abort_comm(&g_dist_groups[i]);
        }
    }
}
/* This tree has no background drain helper (C4 B3), so report "not started": the caller then runs the synchronous
 * C3 abort with its bounded stream drain and poisoning, instead of returning while the session stream may still run
 * the aborted replay with no drain gate in front of later RPCs. */
static bool rt_dg_abort_async(RtState *st, uint32_t mask, int gid) {
    (void)st; (void)mask; (void)gid;
    return false;
}
/* Nothing ever drains in the background here: 1 = drained (DIST_GRAPH_DRAIN reports draining=0, not forever 1). */
static int rt_dg_drain_wait(RtState *st, int64_t wait_ms) {
    (void)st; (void)wait_ms;
    return 1;
}
static inline bool rt_dg_drain_active(void) { return false; }

static bool rt_streams_ensure_lane(RtState *st, RtCudaStreamsState *ss, int pg_id,
                                   char *errcode, char *errbuf, size_t errsz) {
    if (pg_id < 0 || pg_id >= RT_MAX_DIST_GROUPS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "invalid pg_id %d for comm lane", pg_id);
        return false;
    }
    if (ss->lanes[pg_id].stream) return true;
    if (!rt_streams_ensure_comm(st, ss, errcode, errbuf, errsz)) return false;
    CUstream s = NULL;
    CUresult r = CUDA_SUCCESS;
    if (ss->cuStreamCreateWithPriority) {
        r = ss->cuStreamCreateWithPriority(&s, 1u /* CU_STREAM_NON_BLOCKING */, ss->prio_greatest);
    } else if (st->cu.cuStreamCreate) {
        r = st->cu.cuStreamCreate(&s, 1u);
    }
    if (r != CUDA_SUCCESS || !s) {
        s = ss->comm_stream;
    }
    ss->lanes[pg_id].stream = s;
    return true;
}

static inline void rt_streams_lane_mark(RtState *st, RtCudaStreamsState *ss, int pg_id) {
    (void)st; (void)ss; (void)pg_id;
}

static inline void rt_streams_note_group_op(RtState *st, RtCudaStreamsState *ss, int pg_id) {
    (void)st; (void)ss; (void)pg_id;
}

static bool rt_streams_record_done_on_lane(RtState *st, RtCudaStreamsState *ss, int pg_id, int done_eid,
                                           char *errcode, char *errbuf, size_t errsz) {
    if (done_eid <= 0) return true;
    CUstream s = (pg_id >= 0 && pg_id < RT_MAX_DIST_GROUPS && ss->lanes[pg_id].stream)
                 ? ss->lanes[pg_id].stream : ss->comm_stream;
    return rt_streams_record_event_on(st, ss, s, done_eid, errcode, errbuf, errsz);
}

static inline uint64_t *rt_streams_dep_of_stream(RtCudaStreamsState *ss, CUstream s) {
    (void)ss; (void)s;
    return NULL;
}

static bool rt_streams_wait_bounded(RtState *st, RtCudaStreamsState *ss, CUstream s, CUevent ev,
                                    int pg_id, const char *what, char *errcode, char *errbuf, size_t errsz) {
    (void)ss; (void)what;
    if (ev && st->cu.cuEventSynchronize) {
        CUresult r = st->cu.cuEventSynchronize(ev);
        if (r != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuEventSynchronize failed: %d", r);
            return false;
        }
        return true;
    }
    if (s && st->cu.cuStreamSynchronize) {
        CUresult r = st->cu.cuStreamSynchronize(s);
        if (r != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuStreamSynchronize failed: %d", r);
            return false;
        }
        return true;
    }
    if (pg_id >= 0 && pg_id < RT_MAX_DIST_GROUPS && ss && ss->lanes[pg_id].stream && st->cu.cuStreamSynchronize) {
        (void)st->cu.cuStreamSynchronize(ss->lanes[pg_id].stream);
    }
    return rt_streams_wait_comm(st, false);
}

static bool rt_streams_teardown_wedged(RtState *st) {
    if (!st || !st->streams_state) return false;
    RtCudaStreamsState *ss = (RtCudaStreamsState *)st->streams_state;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (ss->lanes[i].stream && ss->lanes[i].stream != ss->comm_stream) {
            if (st->cu.cuStreamSynchronize) (void)st->cu.cuStreamSynchronize(ss->lanes[i].stream);
            if (st->cu.cuStreamDestroy_v2) (void)st->cu.cuStreamDestroy_v2(ss->lanes[i].stream);
        }
        ss->lanes[i].stream = NULL;
        ss->lanes[i].seq = 0;
    }
    return false;
}

static bool rt_streams_lane_allreduce_range(RtState *st, int pg_id, CUdeviceptr ptr, size_t count, RtDtype dt,
                                            ncclDataType_t ndt, ncclRedOp_t nop, int wait_eid, int done_eid,
                                            bool join_compute, char *errcode, char *errbuf, size_t errsz) {
    (void)dt;
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded || !g_nccl.ncclAllReduce) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "lane allreduce requires an active nccl process group");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;
    if (!rt_streams_ensure_lane(st, ss, pg_id, errcode, errbuf, errsz)) return false;
    CUstream lane_s = ss->lanes[pg_id].stream;
    if (join_compute) {
        if (!ss->cuStreamWaitEvent || !st->cu.cuEventRecord ||
            ((!ss->range_pre_ev || !ss->range_post_ev) && !st->cu.cuEventCreate)) {
            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
            if (errbuf && errsz > 0) {
                snprintf(errbuf, errsz, "PT_AR_RANGE compute join unavailable: missing CUDA event/wait symbol");
            }
            return false;
        }
        if (!ss->range_pre_ev) {
            CUresult er = st->cu.cuEventCreate(&ss->range_pre_ev, 2u);
            if (er != CUDA_SUCCESS || !ss->range_pre_ev) {
                ss->range_pre_ev = NULL;
                if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuEventCreate(range_pre_ev) failed: %d", (int)er);
                return false;
            }
        }
        if (!ss->range_post_ev) {
            CUresult er = st->cu.cuEventCreate(&ss->range_post_ev, 2u);
            if (er != CUDA_SUCCESS || !ss->range_post_ev) {
                ss->range_post_ev = NULL;
                if (errcode) strcpy(errcode, "ERR_CUDA_OP");
                if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuEventCreate(range_post_ev) failed: %d", (int)er);
                return false;
            }
        }
        CUresult er = st->cu.cuEventRecord(ss->range_pre_ev, st->cu.stream);
        if (er != CUDA_SUCCESS) {
            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuEventRecord(range_pre_ev) failed: %d", (int)er);
            return false;
        }
        er = ss->cuStreamWaitEvent(lane_s, ss->range_pre_ev, 0);
        if (er != CUDA_SUCCESS) {
            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuStreamWaitEvent(lane, range_pre_ev) failed: %d", (int)er);
            return false;
        }
    }
    if (wait_eid > 0 && !rt_streams_wait_event_on(st, ss, lane_s, wait_eid, errcode, errbuf, errsz)) return false;
    ss->comm_seq++;
    ss->lanes[pg_id].seq++;
    if (count > 0) {
        void *p = (void *)(uintptr_t)ptr;
        ncclResult_t nr = g_nccl.ncclAllReduce(p, p, count, ndt, nop, pg->nccl_comm, lane_s);
        if (nr != ncclSuccess) {
            rt_nccl_abort_comm(pg);
            strcpy(errcode, "ERR_DIST_NCCL");
            snprintf(errbuf, errsz, "ncclAllReduce (lane range) failed: %d", (int)nr);
            return false;
        }
    }
    if (join_compute) {
        CUresult er = st->cu.cuEventRecord(ss->range_post_ev, lane_s);
        if (er != CUDA_SUCCESS) {
            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuEventRecord(range_post_ev) failed: %d", (int)er);
            return false;
        }
        er = ss->cuStreamWaitEvent(st->cu.stream, ss->range_post_ev, 0);
        if (er != CUDA_SUCCESS) {
            if (errcode) strcpy(errcode, "ERR_CUDA_OP");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "cuStreamWaitEvent(compute, range_post_ev) failed: %d", (int)er);
            return false;
        }
    }
    return rt_streams_record_done_on_lane(st, ss, pg_id, done_eid, errcode, errbuf, errsz);
}

static inline bool rt_nccl_alltoall_async_unused(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                                   int wait_eid, int done_eid,
                                   char *errcode, char *errbuf, size_t errsz) {
    if (st->cu.is_capturing) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL_ALLTOALL_ASYNC is not allowed during CUDA Graph capture");
        return false;
    }
    RtCudaStreamsState *ss = rt_streams_ensure(st, errcode, errbuf, errsz);
    if (!ss) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg || !pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL_ALLTOALL_ASYNC requires an active nccl process group");
        return false;
    }
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.ncclGroupStart || !g_nccl_p2p.ncclGroupEnd ||
        !g_nccl_p2p.ncclSend || !g_nccl_p2p.ncclRecv) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "NCCL P2P symbols unavailable for NCCL_ALLTOALL_ASYNC");
        return false;
    }
    if (!rt_streams_check_event_opt(ss, wait_eid, "wait", errcode, errbuf, errsz) ||
        !rt_streams_check_event_opt(ss, done_eid, "done", errcode, errbuf, errsz)) return false;
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "stale handle in NCCL_ALLTOALL_ASYNC");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!in->is_cuda || !out->is_cuda || in == out ||
        in->dtype != out->dtype || in->numel != out->numel || !rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL_ALLTOALL_ASYNC requires distinct matching CUDA slots");
        return false;
    }
    int W = pg->world_size;
    if (W <= 0 || (in->numel % (int64_t)W) != 0) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL_ALLTOALL_ASYNC requires numel divisible by world_size");
        return false;
    }
    if (!rt_streams_ensure_lane(st, ss, pg_id, errcode, errbuf, errsz)) return false;
    CUstream cstream = ss->lanes[pg_id].stream;
    if (!rt_streams_wait_event_on(st, ss, cstream, wait_eid, errcode, errbuf, errsz)) return false;
    ss->comm_seq++;
    ss->lanes[pg_id].seq++;
    size_t chunk_elems = (size_t)(in->numel / (int64_t)W);
    size_t chunk_bytes = chunk_elems * rt_dtype_size(in->dtype);
    if (chunk_elems > 0) {
        ncclResult_t nr = g_nccl_p2p.ncclGroupStart();
        for (int p = 0; p < W && nr == ncclSuccess; ++p) {
            const void *sb = (const void *)(uintptr_t)(in->dev_ptr + (size_t)p * chunk_bytes);
            void *rb = (void *)(uintptr_t)(out->dev_ptr + (size_t)p * chunk_bytes);
            nr = g_nccl_p2p.ncclSend(sb, chunk_elems, ndt, p, pg->nccl_comm, cstream);
            if (nr == ncclSuccess) nr = g_nccl_p2p.ncclRecv(rb, chunk_elems, ndt, p, pg->nccl_comm, cstream);
        }
        if (nr == ncclSuccess) nr = g_nccl_p2p.ncclGroupEnd();
        else (void)g_nccl_p2p.ncclGroupEnd();
        if (nr != ncclSuccess) {
            rt_nccl_abort_comm(pg);
            strcpy(errcode, "ERR_DIST_NCCL");
            snprintf(errbuf, errsz, "NCCL_ALLTOALL_ASYNC failed: %d", (int)nr);
            return false;
        }
    }
    return rt_streams_record_done_on_lane(st, ss, pg_id, done_eid, errcode, errbuf, errsz);
}

#endif /* ALIEN_ML_RT_CUDA_STREAMS_H */
