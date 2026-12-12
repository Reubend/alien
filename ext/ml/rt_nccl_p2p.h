#ifndef ALIEN_ML_RT_NCCL_P2P_H
#define ALIEN_ML_RT_NCCL_P2P_H

/* rt_nccl_p2p.h -- NCCL point-to-point and multi-group extensions for alien-ml-rt.
 *
 *  - DIST_SEND / DIST_RECV / DIST_SENDRECV: ncclSend/ncclRecv always issued inside
 *    ncclGroupStart/ncclGroupEnd, so simultaneous bidirectional exchanges (1F1B
 *    pipeline steady state, ring shifts) can never deadlock on stream ordering.
 *  - DIST_ALLTOALL: grouped all-to-all (W-1 send/recv pairs + local self copy).
 *  - DIST_SPLIT: 2D-mesh sub-communicators.  ncclCommSplit only exists in
 *    NCCL >= 2.18, so the split is emulated over the parent communicator: an
 *    in-place ncclAllGather of (color, key), then of each sub-group leader's
 *    ncclUniqueId, then one ncclCommInitRank per rank.  No extra TCP ports.
 *  - Uneven-count NCCL ALLGATHER / REDUCESCATTER (floor shards used by ZeRO-1 and
 *    FSDP when numel % W != 0) via grouped ncclBroadcast / ncclReduce.
 *  - Bounded NCCL completion waits: cuStreamQuery polling with the group timeout
 *    plus ncclCommGetAsyncError; on expiry the communicator is aborted with
 *    ncclCommAbort and the RPC fails with ERR_DIST_TIMEOUT instead of hanging.
 *    Like the TCP backend, DIST_INIT timeout_ms bounds every collective of the group;
 *    ALIEN_ML_NCCL_TIMEOUT_MS overrides it for NCCL waits (0 = unbounded, legacy).
 *  - Eager P2P pre-connection: NCCL 2.10 connects send/recv lazily inside the
 *    host-blocking ncclGroupEnd, which no stream wait can bound.  Groups of up to
 *    RT_NCCL_PRECONNECT_MAX_WORLD ranks therefore exchange one element with every
 *    peer right after ncclCommInitRank (all ranks are known present then), so later
 *    P2P and all-to-all calls only ever block on the stream, where the timeout applies.
 *
 * All optional NCCL entry points are resolved lazily from the already-loaded
 * libnccl handle, so older/mock NCCL libraries keep working for the base verbs.
 * Included at the end of rt_dist.h (the guard makes direct inclusion safe too). */

#include "rt_dist.h"

#define NCCL_P2P_SEND_RECV 1
#define NCCL_ALL_TO_ALL 1
#define RT_NCCL_SPLIT_NOCOLOR (-1)
#define RT_CUDA_ERROR_NOT_READY 600
#define RT_NCCL_UID_BYTES ((int64_t)sizeof(ncclUniqueId))
#define RT_NCCL_PRECONNECT_MAX_WORLD 16

/* Direct NVLink/PCIe P2P posted-write push-based one-shot small-message AllReduce.
 * Every remote transfer is a 128-bit posted write (st.global.v4) into peer local HBM,
 * eliminating non-posted PCIe read-completion stalls; all reductions read 100% local HBM2e.
 * Arena layout per rank (each CTA b in 0..7 owns isolated header/flag/inbox slices):
 *   [0    .. 127]   : uint32_t local_seq[8]
 *   [256  .. 511]   : uint32_t arr_flag[8][8]
 *   [1536 .. 1791]  : uint32_t done_flag[8][8]
 *   [4096 .. end]   : 2 ping-pong slots, each W * (8 * cta_stride) bytes */
#define RT_P2P_AR_CTAS 8u
#define RT_P2P_AR_THREADS 256u
#define RT_P2P_AR_HDR_BYTES 4096u
#define RT_P2P_AR_DEFAULT_BYTES (512u * 1024u)
#define RT_P2P_AR_MIN_BYTES 4096u
#define RT_P2P_AR_HARD_MAX_BYTES (4u * 1024u * 1024u)
#define RT_CU_IPC_MEM_LAZY_ENABLE_PEER_ACCESS 0x1u
#define RT_CU_P2P_ATTR_NATIVE_ATOMIC 3
#define RT_CU_MEMHOSTREGISTER_DEVICEMAP 0x2u

typedef struct {
    char reserved[64];
} RtCUipcMemHandle;

typedef struct {
    bool tried;
    bool p2p_ok;
    int version;
    ncclResult_t (*ncclSend)(const void *, size_t, ncclDataType_t, int, ncclComm_t, CUstream);
    ncclResult_t (*ncclRecv)(void *, size_t, ncclDataType_t, int, ncclComm_t, CUstream);
    ncclResult_t (*ncclGroupStart)(void);
    ncclResult_t (*ncclGroupEnd)(void);
    ncclResult_t (*ncclReduce)(const void *, void *, size_t, ncclDataType_t, ncclRedOp_t, int,
                               ncclComm_t, CUstream);
    ncclResult_t (*ncclCommAbort)(ncclComm_t);
    ncclResult_t (*ncclCommGetAsyncError)(ncclComm_t, ncclResult_t *);
    ncclResult_t (*ncclGetVersion)(int *);
    bool cu_tried;
    void *cu_dl_handle;
    CUresult (*cuStreamQuery)(CUstream);
    CUresult (*cuEventQuery)(CUevent);
    CUresult (*cuStreamWaitEvent)(CUstream, CUevent, unsigned int);
    CUresult (*cuDeviceCanAccessPeer)(int *, CUdevice, CUdevice);
    CUresult (*cuDeviceGetP2PAttribute)(int *, int, CUdevice, CUdevice);
    CUresult (*cuIpcGetMemHandle)(RtCUipcMemHandle *, CUdeviceptr);
    CUresult (*cuIpcOpenMemHandle)(CUdeviceptr *, RtCUipcMemHandle, unsigned int);
    CUresult (*cuIpcCloseMemHandle)(CUdeviceptr);
    CUresult (*cuMemHostRegister)(void *, size_t, unsigned int);
    CUresult (*cuMemHostGetDevicePointer)(CUdeviceptr *, void *, unsigned int);
    CUresult (*cuMemHostUnregister)(void *);
    CUresult (*cuMemHostAlloc)(void **, size_t, unsigned int);
    CUresult (*cuMemFreeHost)(void *);
    CUresult (*cuCtxGetStreamPriorityRange)(int *, int *);
    CUresult (*cuStreamCreateWithPriority)(CUstream *, unsigned int, int);
    /* Persistent per-PG host-mapped control blocks: [0]=active_gen, [1]=timeout_hit, [2]=stale_hit
     * plus a GPU-local L2-cached active_gen mirror for zero-PCIe-overhead entry guard checks. */
    uint32_t *ctrl_host[RT_MAX_DIST_GROUPS];
    CUdeviceptr ctrl_dev[RT_MAX_DIST_GROUPS];
    CUdeviceptr dev_gen[RT_MAX_DIST_GROUPS];
    uint32_t next_gen;
    /* Cached PTX 7.0 direct P2P & Zero-Copy SHM one-shot AllReduce module & entrypoints */
    CUmodule p2p_mod;
    CUfunction fn_f32_w2_v4;
    CUfunction fn_f32_w4_v4;
    CUfunction fn_bf16_w2_v4;
    CUfunction fn_bf16_w4_v4;
    CUfunction fn_f32_generic;
    CUfunction fn_bf16_generic;
    CUfunction fn_shm_f32_w4_v4;
    CUfunction fn_shm_bf16_w4_v4;
    CUfunction fn_shm_f32_generic;
    CUfunction fn_shm_bf16_generic;
    /* Cached PTX 7.0 BF16 wire-compression cast module & entrypoints */
    CUmodule bf16_cast_mod;
    CUfunction fn_f32_to_bf16;
    CUfunction fn_bf16_to_f32;
} RtNcclP2pApi;

static RtNcclP2pApi g_nccl_p2p;

/* -------------------------------------------------------------------------
 * Built-in PTX 7.0 Direct NVLink/PCIe Push-Based One-Shot AllReduce Kernels
 *
 * Each CTA b in 0..7 pushes its local input slice via 128-bit posted writes
 * into every peer's local inbox[slot][rank], syncs CTA-to-CTA via device-resident
 * monotonic generation flags (zero host sync, 100% CUDA Graph capture+replay safe),
 * and reduces exclusively from local HBM2e (zero remote PCIe reads!).
 * Every kernel compiles with 0 B stack and 0 B spills on sm_80/sm_90.
 * ------------------------------------------------------------------------- */

#define RT_P2P_PTX_ENTRY_GUARD \
    "  .shared .u32 s_ok;\n" \
    "  mov.u32 %u0, %ctaid.x;\n" \
    "  mov.u32 %u1, %tid.x;\n" \
    "  setp.eq.u32 %p0, %u1, 0;\n" \
    "  @!%p0 bra L_EG_SYNC;\n" \
    "  ld.acquire.gpu.global.u32 %u2, [%rd_dgen];\n" \
    "  setp.eq.u32 %p1, %u2, %u_agen;\n" \
    "  selp.u32 %u3, 1, 0, %p1;\n" \
    "  st.shared.u32 [s_ok], %u3;\n" \
    "  @%p1 bra L_EG_SYNC;\n" \
    "  add.u64 %rd10, %rd_ctrl, 8;\n" \
    "  mov.u32 %u3, 1;\n" \
    "  st.release.sys.global.u32 [%rd10], %u3;\n" \
    "L_EG_SYNC:\n" \
    "  bar.sync 0;\n" \
    "  ld.shared.u32 %u3, [s_ok];\n" \
    "  setp.eq.u32 %p0, %u3, 0;\n" \
    "  @%p0 bra L_ABORT_EXIT;\n"

#define RT_P2P_PTX_SPIN_WATCHDOG(SPIN_LBL, ABORT_LBL) \
    "  add.u32 %u_sp, %u_sp, 1;\n" \
    "  and.b32 %u3, %u_sp, 4095;\n" \
    "  setp.ne.u32 %p2, %u3, 0;\n" \
    "  @%p2 bra " SPIN_LBL ";\n" \
    "  ld.global.cv.u32 %u3, [%rd_ctrl];\n" \
    "  setp.ne.u32 %p2, %u3, %u_agen;\n" \
    "  @%p2 bra " ABORT_LBL ";\n" \
    "  setp.eq.u64 %p2, %rd_tmo, 0;\n" \
    "  @%p2 bra " SPIN_LBL ";\n" \
    "  mov.u64 %rd11, %globaltimer;\n" \
    "  sub.u64 %rd11, %rd11, %rd_t0;\n" \
    "  setp.lt.u64 %p2, %rd11, %rd_tmo;\n" \
    "  @%p2 bra " SPIN_LBL ";\n" \
    "  add.u64 %rd11, %rd_ctrl, 4;\n" \
    "  mov.u32 %u3, 1;\n" \
    "  st.release.sys.global.u32 [%rd11], %u3;\n" \
    "  mov.u32 %u3, 0;\n" \
    "  st.release.sys.global.u32 [%rd_ctrl], %u3;\n" \
    "  st.release.gpu.global.u32 [%rd_dgen], %u3;\n" \
    ABORT_LBL ":\n" \
    "  mov.u32 %u3, 0;\n" \
    "  st.shared.u32 [s_ok], %u3;\n"

#define RT_P2P_PTX_WAIT_DONE \
    "  mul.wide.u32 %rd10, %u0, 4;\n" \
    "  add.u64 %rd_seq, %rd_self, %rd10;\n" \
    "  ld.global.u32 %u_gen, [%rd_seq];\n" \
    "  add.u32 %u_gen, %u_gen, 1;\n" \
    "  sub.u32 %u_need, %u_gen, 2;\n" \
    "  setp.lt.u32 %p0, %u1, %u_world;\n" \
    "  setp.ne.u32 %p1, %u1, %u_rank;\n" \
    "  and.pred %p0, %p0, %p1;\n" \
    "  @!%p0 bra L_WD_END;\n" \
    "  shl.b32 %u2, %u0, 3;\n" \
    "  add.u32 %u2, %u2, %u1;\n" \
    "  shl.b32 %u2, %u2, 2;\n" \
    "  add.u32 %u2, %u2, 1536;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd10, %rd_self, %rd10;\n" \
    "  mov.u64 %rd_t0, %globaltimer;\n" \
    "  mov.u32 %u_sp, 0;\n" \
    "L_WD_SPIN:\n" \
    "  ld.acquire.sys.global.u32 %u3, [%rd10];\n" \
    "  sub.u32 %u3, %u3, %u_need;\n" \
    "  mov.b32 %r0, %u3;\n" \
    "  setp.ge.s32 %p2, %r0, 0;\n" \
    "  @%p2 bra L_WD_END;\n" \
    RT_P2P_PTX_SPIN_WATCHDOG("L_WD_SPIN", "L_WD_ABORT") \
    "L_WD_END:\n" \
    "  bar.sync 0;\n" \
    "  ld.shared.u32 %u3, [s_ok];\n" \
    "  setp.eq.u32 %p0, %u3, 0;\n" \
    "  @%p0 bra L_ABORT_EXIT;\n" \
    "  and.b32 %u2, %u_gen, 1;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  cvt.u64.u32 %rd11, %u_world;\n" \
    "  mul.lo.u64 %rd11, %rd11, %rd_ss;\n" \
    "  mad.lo.u64 %rd_base, %rd10, %rd11, 4096;\n" \
    "  cvt.u64.u32 %rd10, %u0;\n" \
    "  mad.lo.u64 %rd_base, %rd10, %rd_cs, %rd_base;\n" \
    "  cvt.u64.u32 %rd10, %u_rank;\n" \
    "  mad.lo.u64 %rd_moff, %rd10, %rd_ss, %rd_base;\n"

#define RT_P2P_PTX_ARRIVE_TAIL \
    "  shl.b32 %u2, %u0, 3;\n" \
    "  add.u32 %u3, %u2, %u_rank;\n" \
    "  shl.b32 %u3, %u3, 2;\n" \
    "  add.u32 %u3, %u3, 256;\n" \
    "  cvt.u64.u32 %rd10, %u3;\n" \
    "  add.u64 %rd10, %rd_peer, %rd10;\n" \
    "  fence.acq_rel.sys;\n" \
    "  st.release.sys.global.u32 [%rd10], %u_gen;\n" \
    "  add.u32 %u3, %u2, %u1;\n" \
    "  shl.b32 %u3, %u3, 2;\n" \
    "  add.u32 %u3, %u3, 256;\n" \
    "  cvt.u64.u32 %rd10, %u3;\n" \
    "  add.u64 %rd10, %rd_self, %rd10;\n" \
    "  mov.u64 %rd_t0, %globaltimer;\n" \
    "  mov.u32 %u_sp, 0;\n" \
    "L_ARR_SPIN:\n" \
    "  ld.acquire.sys.global.u32 %u3, [%rd10];\n" \
    "  sub.u32 %u3, %u3, %u_gen;\n" \
    "  mov.b32 %r0, %u3;\n" \
    "  setp.ge.s32 %p2, %r0, 0;\n" \
    "  @%p2 bra L_ARR_END;\n" \
    RT_P2P_PTX_SPIN_WATCHDOG("L_ARR_SPIN", "L_ARR_ABORT") \
    "L_ARR_END:\n" \
    "  bar.sync 0;\n" \
    "  ld.shared.u32 %u3, [s_ok];\n" \
    "  setp.eq.u32 %p0, %u3, 0;\n" \
    "  @%p0 bra L_ABORT_EXIT;\n"

#define RT_P2P_PTX_DONE_TAIL \
    "  shl.b32 %u2, %u0, 3;\n" \
    "  add.u32 %u3, %u2, %u_rank;\n" \
    "  shl.b32 %u3, %u3, 2;\n" \
    "  add.u32 %u3, %u3, 1536;\n" \
    "  cvt.u64.u32 %rd10, %u3;\n" \
    "  add.u64 %rd10, %rd_peer, %rd10;\n" \
    "  fence.acq_rel.sys;\n" \
    "  st.release.sys.global.u32 [%rd10], %u_gen;\n" \
    "L_DN_END:\n" \
    "  setp.eq.u32 %p3, %u1, 0;\n" \
    "  @%p3 st.global.u32 [%rd_seq], %u_gen;\n" \
    "L_ABORT_EXIT:\n" \
    "  ret;\n"

#define RT_P2P_PTX_SEL_PEER2(REG_OUT, IDX_U32) \
    "  setp.eq.u32 %p4, " IDX_U32 ", 0;\n" \
    "  selp.u64 " REG_OUT ", %rd_p0, %rd_p1, %p4;\n"

#define RT_P2P_PTX_SEL_PEER4(REG_OUT, IDX_U32) \
    "  setp.eq.u32 %p4, " IDX_U32 ", 0;\n" \
    "  selp.u64 " REG_OUT ", %rd_p0, %rd_p1, %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 2;\n" \
    "  selp.u64 " REG_OUT ", %rd_p2, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 3;\n" \
    "  selp.u64 " REG_OUT ", %rd_p3, " REG_OUT ", %p4;\n"

#define RT_P2P_PTX_SEL_PEER8(REG_OUT, IDX_U32) \
    "  setp.eq.u32 %p4, " IDX_U32 ", 0;\n" \
    "  selp.u64 " REG_OUT ", %rd_p0, %rd_p1, %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 2;\n" \
    "  selp.u64 " REG_OUT ", %rd_p2, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 3;\n" \
    "  selp.u64 " REG_OUT ", %rd_p3, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 4;\n" \
    "  selp.u64 " REG_OUT ", %rd_p4, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 5;\n" \
    "  selp.u64 " REG_OUT ", %rd_p5, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 6;\n" \
    "  selp.u64 " REG_OUT ", %rd_p6, " REG_OUT ", %p4;\n" \
    "  setp.eq.u32 %p4, " IDX_U32 ", 7;\n" \
    "  selp.u64 " REG_OUT ", %rd_p7, " REG_OUT ", %p4;\n"

#define RT_P2P_PTX_BF16_PAIR_SUM2(UA, UB, UOUT) \
    "  shl.b32 %u_t0, " UA ", 16; mov.b32 %f0, %u_t0;\n" \
    "  and.b32 %u_t1, " UA ", 0xffff0000; mov.b32 %f1, %u_t1;\n" \
    "  shl.b32 %u_t0, " UB ", 16; mov.b32 %f2, %u_t0;\n" \
    "  and.b32 %u_t1, " UB ", 0xffff0000; mov.b32 %f3, %u_t1;\n" \
    "  add.f32 %f0, %f0, %f2; add.f32 %f1, %f1, %f3;\n" \
    "  cvt.rn.bf16.f32 %h0, %f0; cvt.rn.bf16.f32 %h1, %f1;\n" \
    "  mov.b32 " UOUT ", {%h0, %h1};\n"

#define RT_P2P_PTX_BF16_PAIR_SUM4(UA, UB, UC, UD, UOUT) \
    "  shl.b32 %u_t0, " UA ", 16; mov.b32 %f0, %u_t0;\n" \
    "  and.b32 %u_t1, " UA ", 0xffff0000; mov.b32 %f1, %u_t1;\n" \
    "  shl.b32 %u_t0, " UB ", 16; mov.b32 %f2, %u_t0;\n" \
    "  and.b32 %u_t1, " UB ", 0xffff0000; mov.b32 %f3, %u_t1;\n" \
    "  add.f32 %f0, %f0, %f2; add.f32 %f1, %f1, %f3;\n" \
    "  shl.b32 %u_t0, " UC ", 16; mov.b32 %f2, %u_t0;\n" \
    "  and.b32 %u_t1, " UC ", 0xffff0000; mov.b32 %f3, %u_t1;\n" \
    "  add.f32 %f0, %f0, %f2; add.f32 %f1, %f1, %f3;\n" \
    "  shl.b32 %u_t0, " UD ", 16; mov.b32 %f2, %u_t0;\n" \
    "  and.b32 %u_t1, " UD ", 0xffff0000; mov.b32 %f3, %u_t1;\n" \
    "  add.f32 %f0, %f0, %f2; add.f32 %f1, %f1, %f3;\n" \
    "  cvt.rn.bf16.f32 %h0, %f0; cvt.rn.bf16.f32 %h1, %f1;\n" \
    "  mov.b32 " UOUT ", {%h0, %h1};\n"

#define RT_P2P_SHM_WAIT_DONE \
    "  shl.b32 %u2, %u_rank, 5;\n" \
    "  shl.b32 %u3, %u0, 2;\n" \
    "  add.u32 %u2, %u2, %u3;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd_seq, %rd_shm, %rd10;\n" \
    "  ld.global.cv.u32 %u_gen, [%rd_seq];\n" \
    "  add.u32 %u_gen, %u_gen, 1;\n" \
    "  sub.u32 %u_need, %u_gen, 2;\n" \
    "  setp.lt.u32 %p0, %u1, %u_world;\n" \
    "  setp.ne.u32 %p1, %u1, %u_rank;\n" \
    "  and.pred %p0, %p0, %p1;\n" \
    "  @!%p0 bra L_WD_END;\n" \
    "  shl.b32 %u2, %u0, 6;\n" \
    "  shl.b32 %u3, %u1, 2;\n" \
    "  add.u32 %u2, %u2, %u3;\n" \
    "  add.u32 %u2, %u2, 1536;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd10, %rd_shm, %rd10;\n" \
    "  mov.u64 %rd_t0, %globaltimer;\n" \
    "  mov.u32 %u_sp, 0;\n" \
    "L_WD_SPIN:\n" \
    "  ld.acquire.sys.global.u32 %u3, [%rd10];\n" \
    "  sub.u32 %u3, %u3, %u_need;\n" \
    "  mov.b32 %r0, %u3;\n" \
    "  setp.ge.s32 %p2, %r0, 0;\n" \
    "  @%p2 bra L_WD_END;\n" \
    RT_P2P_PTX_SPIN_WATCHDOG("L_WD_SPIN", "L_WD_ABORT") \
    "L_WD_END:\n" \
    "  bar.sync 0;\n" \
    "  ld.shared.u32 %u3, [s_ok];\n" \
    "  setp.eq.u32 %p0, %u3, 0;\n" \
    "  @%p0 bra L_ABORT_EXIT;\n" \
    "  and.b32 %u2, %u_gen, 1;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  cvt.u64.u32 %rd11, %u_world;\n" \
    "  mul.lo.u64 %rd11, %rd11, %rd_ss;\n" \
    "  mad.lo.u64 %rd_base, %rd10, %rd11, 4096;\n" \
    "  cvt.u64.u32 %rd10, %u0;\n" \
    "  mad.lo.u64 %rd_base, %rd10, %rd_cs, %rd_base;\n" \
    "  cvt.u64.u32 %rd10, %u_rank;\n" \
    "  mad.lo.u64 %rd_moff, %rd10, %rd_ss, %rd_base;\n"

#define RT_P2P_SHM_ARRIVE \
    "  bar.sync 0;\n" \
    "  setp.eq.u32 %p0, %u1, 0;\n" \
    "  @!%p0 bra L_ARR_WAIT;\n" \
    "  shl.b32 %u2, %u0, 6;\n" \
    "  shl.b32 %u3, %u_rank, 2;\n" \
    "  add.u32 %u2, %u2, %u3;\n" \
    "  add.u32 %u2, %u2, 512;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd10, %rd_shm, %rd10;\n" \
    "  fence.acq_rel.sys;\n" \
    "  st.release.sys.global.u32 [%rd10], %u_gen;\n" \
    "L_ARR_WAIT:\n" \
    "  setp.lt.u32 %p0, %u1, %u_world;\n" \
    "  setp.ne.u32 %p1, %u1, %u_rank;\n" \
    "  and.pred %p0, %p0, %p1;\n" \
    "  @!%p0 bra L_ARR_END;\n" \
    "  shl.b32 %u2, %u0, 6;\n" \
    "  shl.b32 %u3, %u1, 2;\n" \
    "  add.u32 %u2, %u2, %u3;\n" \
    "  add.u32 %u2, %u2, 512;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd10, %rd_shm, %rd10;\n" \
    "  mov.u64 %rd_t0, %globaltimer;\n" \
    "  mov.u32 %u_sp, 0;\n" \
    "L_ARR_SPIN:\n" \
    "  ld.acquire.sys.global.u32 %u3, [%rd10];\n" \
    "  sub.u32 %u3, %u3, %u_gen;\n" \
    "  mov.b32 %r0, %u3;\n" \
    "  setp.ge.s32 %p2, %r0, 0;\n" \
    "  @%p2 bra L_ARR_END;\n" \
    RT_P2P_PTX_SPIN_WATCHDOG("L_ARR_SPIN", "L_ARR_ABORT") \
    "L_ARR_END:\n" \
    "  bar.sync 0;\n" \
    "  ld.shared.u32 %u3, [s_ok];\n" \
    "  setp.eq.u32 %p0, %u3, 0;\n" \
    "  @%p0 bra L_ABORT_EXIT;\n"

#define RT_P2P_SHM_DONE \
    "  bar.sync 0;\n" \
    "  setp.eq.u32 %p0, %u1, 0;\n" \
    "  @!%p0 bra L_DN_END;\n" \
    "  shl.b32 %u2, %u0, 6;\n" \
    "  shl.b32 %u3, %u_rank, 2;\n" \
    "  add.u32 %u2, %u2, %u3;\n" \
    "  add.u32 %u2, %u2, 1536;\n" \
    "  cvt.u64.u32 %rd10, %u2;\n" \
    "  add.u64 %rd10, %rd_shm, %rd10;\n" \
    "  fence.acq_rel.sys;\n" \
    "  st.release.sys.global.u32 [%rd10], %u_gen;\n" \
    "  st.global.wt.u32 [%rd_seq], %u_gen;\n" \
    "L_DN_END:\n" \
    "L_ABORT_EXIT:\n" \
    "  ret;\n"

static const char RT_CUDA_P2P_AR_PTX[] =
    ".version 7.0\n"
    ".target sm_80\n"
    ".address_size 64\n\n"
    /* 1. 2-GPU FP32 128-bit vectorized peer-only push one-shot SUM AllReduce (adaptive CTAs, r0+r1 order) */
    ".visible .entry alien_p2p_ar_f32_w2_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank, .param .u32 p_cshift,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_sh, %u_agen, %u_sp, %ua<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_self, %rd_peer, %rd_seq;\n"
    "  .reg .u64 %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff, %rd_d0, %rd_d1;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<8>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_nv, [p_nv]; ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_sh, [p_cshift];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 2;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER2("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    /* Push ONLY to remote peer (half the writes; local input stays hot in L2!) */
    "  xor.b32 %u2, %u_rank, 1;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u2")
    "  add.u64 %rd_d0, %rd_peer, %rd_moff;\n"
    "  mov.u32 %u4, 1; shl.b32 %u4, %u4, %u_sh; sub.u32 %u4, %u4, 1; cvt.u64.u32 %rd10, %u4;\n"
    "  add.u64 %rd_chk, %rd_nv, %rd10; shr.b64 %rd_chk, %rd_chk, %u_sh;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    /* Deterministic rank-0 + rank-1 reduction: self from local L2 rd_in, peer from local HBM inbox */
    "  shl.b64 %rd10, %rd_st, 4; add.u64 %rd11, %rd_in, %rd10;\n"
    "  xor.b32 %u2, %u_rank, 1; cvt.u64.u32 %rd12, %u2;\n"
    "  mad.lo.u64 %rd12, %rd12, %rd_ss, %rd_base; add.u64 %rd12, %rd_self, %rd12;\n"
    "  setp.eq.u32 %p4, %u_rank, 0;\n"
    "  selp.u64 %rd_d0, %rd11, %rd12, %p4;\n"
    "  selp.u64 %rd_d1, %rd12, %rd11, %p4;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  ld.global.cg.v4.f32 {%f0, %f1, %f2, %f3}, [%rd11];\n"
    "  ld.global.cg.v4.f32 {%f4, %f5, %f6, %f7}, [%rd12];\n"
    "  add.f32 %f0, %f0, %f4; add.f32 %f1, %f1, %f5;\n"
    "  add.f32 %f2, %f2, %f6; add.f32 %f3, %f3, %f7;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.f32 [%rd10], {%f0, %f1, %f2, %f3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 2. 4-GPU FP32 128-bit vectorized push-based one-shot SUM AllReduce */
    ".visible .entry alien_p2p_ar_f32_w4_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1, .param .u64 p_p2, .param .u64 p_p3,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<4>, %u_gen, %u_need, %u_rank, %u_world, %u_agen, %u_sp, %ua<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_p2, %rd_p3, %rd_self, %rd_peer, %rd_seq;\n"
    "  .reg .u64 %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff, %rd_d0, %rd_d1, %rd_d2, %rd_d3;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12, %rd13, %rd14;\n"
    "  .reg .f32 %f<16>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_p2, [p_p2]; ld.param.u64 %rd_p3, [p_p3];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_nv, [p_nv]; ld.param.u32 %u_rank, [p_rank];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 4;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER4("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    "  add.u64 %rd_d0, %rd_p0, %rd_moff; add.u64 %rd_d1, %rd_p1, %rd_moff;\n"
    "  add.u64 %rd_d2, %rd_p2, %rd_moff; add.u64 %rd_d3, %rd_p3, %rd_moff;\n"
    "  add.u64 %rd_chk, %rd_nv, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  add.u64 %rd12, %rd_d0, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d1, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d2, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d3, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER4("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    "  add.u64 %rd_d0, %rd_self, %rd_base; add.u64 %rd_d1, %rd_d0, %rd_ss;\n"
    "  add.u64 %rd_d2, %rd_d1, %rd_ss; add.u64 %rd_d3, %rd_d2, %rd_ss;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  add.u64 %rd13, %rd_d2, %rd10; add.u64 %rd14, %rd_d3, %rd10;\n"
    "  ld.global.cg.v4.f32 {%f0, %f1, %f2, %f3}, [%rd11];\n"
    "  ld.global.cg.v4.f32 {%f4, %f5, %f6, %f7}, [%rd12];\n"
    "  ld.global.cg.v4.f32 {%f8, %f9, %f10, %f11}, [%rd13];\n"
    "  ld.global.cg.v4.f32 {%f12, %f13, %f14, %f15}, [%rd14];\n"
    "  add.f32 %f0, %f0, %f4; add.f32 %f1, %f1, %f5; add.f32 %f2, %f2, %f6; add.f32 %f3, %f3, %f7;\n"
    "  add.f32 %f0, %f0, %f8; add.f32 %f1, %f1, %f9; add.f32 %f2, %f2, %f10; add.f32 %f3, %f3, %f11;\n"
    "  add.f32 %f0, %f0, %f12; add.f32 %f1, %f1, %f13; add.f32 %f2, %f2, %f14; add.f32 %f3, %f3, %f15;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.f32 [%rd10], {%f0, %f1, %f2, %f3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER4("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 3. 2-GPU BF16 128-bit vectorized peer-only push one-shot SUM AllReduce (adaptive CTAs, r0+r1 order) */
    ".visible .entry alien_p2p_ar_bf16_w2_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank, .param .u32 p_cshift,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_sh, %u_agen, %u_sp, %u_t0, %u_t1, %ua<4>, %ub<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_self, %rd_peer, %rd_seq;\n"
    "  .reg .u64 %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff, %rd_d0, %rd_d1;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<4>;\n"
    "  .reg .b16 %h<2>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_nv, [p_nv]; ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_sh, [p_cshift];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 2;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER2("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    "  xor.b32 %u2, %u_rank, 1;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u2")
    "  add.u64 %rd_d0, %rd_peer, %rd_moff;\n"
    "  mov.u32 %u4, 1; shl.b32 %u4, %u4, %u_sh; sub.u32 %u4, %u4, 1; cvt.u64.u32 %rd10, %u4;\n"
    "  add.u64 %rd_chk, %rd_nv, %rd10; shr.b64 %rd_chk, %rd_chk, %u_sh;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    "  shl.b64 %rd10, %rd_st, 4; add.u64 %rd11, %rd_in, %rd10;\n"
    "  xor.b32 %u2, %u_rank, 1; cvt.u64.u32 %rd12, %u2;\n"
    "  mad.lo.u64 %rd12, %rd12, %rd_ss, %rd_base; add.u64 %rd12, %rd_self, %rd12;\n"
    "  setp.eq.u32 %p4, %u_rank, 0;\n"
    "  selp.u64 %rd_d0, %rd11, %rd12, %p4;\n"
    "  selp.u64 %rd_d1, %rd12, %rd11, %p4;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  ld.global.cg.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd11];\n"
    "  ld.global.cg.v4.u32 {%ub0, %ub1, %ub2, %ub3}, [%rd12];\n"
    RT_P2P_PTX_BF16_PAIR_SUM2("%ua0", "%ub0", "%ua0")
    RT_P2P_PTX_BF16_PAIR_SUM2("%ua1", "%ub1", "%ua1")
    RT_P2P_PTX_BF16_PAIR_SUM2("%ua2", "%ub2", "%ua2")
    RT_P2P_PTX_BF16_PAIR_SUM2("%ua3", "%ub3", "%ua3")
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.u32 [%rd10], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER2("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 4. 4-GPU BF16 128-bit vectorized (8 BF16/thread) push-based one-shot SUM AllReduce */
    ".visible .entry alien_p2p_ar_bf16_w4_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1, .param .u64 p_p2, .param .u64 p_p3,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<4>, %u_gen, %u_need, %u_rank, %u_world, %u_agen, %u_sp, %u_t0, %u_t1;\n"
    "  .reg .u32 %ua<4>, %ub<4>, %uc<4>, %ud<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_p2, %rd_p3, %rd_self, %rd_peer, %rd_seq;\n"
    "  .reg .u64 %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff, %rd_d0, %rd_d1, %rd_d2, %rd_d3;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12, %rd13, %rd14;\n"
    "  .reg .f32 %f<4>;\n"
    "  .reg .b16 %h<2>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_p2, [p_p2]; ld.param.u64 %rd_p3, [p_p3];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_nv, [p_nv]; ld.param.u32 %u_rank, [p_rank];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 4;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER4("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    "  add.u64 %rd_d0, %rd_p0, %rd_moff; add.u64 %rd_d1, %rd_p1, %rd_moff;\n"
    "  add.u64 %rd_d2, %rd_p2, %rd_moff; add.u64 %rd_d3, %rd_p3, %rd_moff;\n"
    "  add.u64 %rd_chk, %rd_nv, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  add.u64 %rd12, %rd_d0, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d1, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d2, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd12, %rd_d3, %rd11; st.global.cg.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER4("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    "  add.u64 %rd_d0, %rd_self, %rd_base; add.u64 %rd_d1, %rd_d0, %rd_ss;\n"
    "  add.u64 %rd_d2, %rd_d1, %rd_ss; add.u64 %rd_d3, %rd_d2, %rd_ss;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  add.u64 %rd13, %rd_d2, %rd10; add.u64 %rd14, %rd_d3, %rd10;\n"
    "  ld.global.cg.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd11];\n"
    "  ld.global.cg.v4.u32 {%ub0, %ub1, %ub2, %ub3}, [%rd12];\n"
    "  ld.global.cg.v4.u32 {%uc0, %uc1, %uc2, %uc3}, [%rd13];\n"
    "  ld.global.cg.v4.u32 {%ud0, %ud1, %ud2, %ud3}, [%rd14];\n"
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua0", "%ub0", "%uc0", "%ud0", "%ua0")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua1", "%ub1", "%uc1", "%ud1", "%ua1")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua2", "%ub2", "%uc2", "%ud2", "%ua2")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua3", "%ub3", "%uc3", "%ud3", "%ua3")
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.u32 [%rd10], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER4("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 5. Generic W in 2..8 FP32 scalar push-based AllReduce (any alignment/odd numel, sum/mean/max) */
    ".visible .entry alien_p2p_ar_f32_generic(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1, .param .u64 p_p2, .param .u64 p_p3,\n"
    "  .param .u64 p_p4, .param .u64 p_p5, .param .u64 p_p6, .param .u64 p_p7,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_n,\n"
    "  .param .u32 p_rank, .param .u32 p_world, .param .s32 p_op, .param .f32 p_scale,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>, %r_op;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_p, %u_agen, %u_sp;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_p2, %rd_p3, %rd_p4, %rd_p5, %rd_p6, %rd_p7;\n"
    "  .reg .u64 %rd_self, %rd_peer, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_n, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<4>, %f_sc;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_p2, [p_p2]; ld.param.u64 %rd_p3, [p_p3];\n"
    "  ld.param.u64 %rd_p4, [p_p4]; ld.param.u64 %rd_p5, [p_p5];\n"
    "  ld.param.u64 %rd_p6, [p_p6]; ld.param.u64 %rd_p7, [p_p7];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_n, [p_n]; ld.param.u32 %u_rank, [p_rank];\n"
    "  ld.param.u32 %u_world, [p_world]; ld.param.s32 %r_op, [p_op]; ld.param.f32 %f_sc, [p_scale];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER8("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    "  add.u64 %rd_chk, %rd_n, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_n;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 2; add.u64 %rd10, %rd_in, %rd10;\n"
    "  ld.global.u32 %u4, [%rd10];\n"
    "  shl.b64 %rd11, %rd_i, 2; add.u64 %rd11, %rd_moff, %rd11;\n"
    "  mov.u32 %u_p, 0;\n"
    "L_PUSH:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_PUSH_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u_p")
    "  add.u64 %rd12, %rd_peer, %rd11; st.global.cg.u32 [%rd12], %u4;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_PUSH;\n"
    "L_PUSH_END:\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd11, %rd_i, 2; add.u64 %rd11, %rd_base, %rd11; add.u64 %rd11, %rd_self, %rd11;\n"
    "  ld.global.cg.f32 %f0, [%rd11];\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f0, %f0, %f_sc;\n"
    "  mov.u32 %u_p, 1;\n"
    "L_P:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_P_END;\n"
    "  add.u64 %rd11, %rd11, %rd_ss; ld.global.cg.f32 %f1, [%rd11];\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f1, %f1, %f_sc;\n"
    "  setp.eq.s32 %p5, %r_op, 2;\n"
    "  @%p5 max.f32 %f0, %f0, %f1;\n"
    "  @!%p5 add.f32 %f0, %f0, %f1;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_P;\n"
    "L_P_END:\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 2; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.f32 [%rd10], %f0;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 6. Generic W in 2..8 BF16 scalar push-based AllReduce (any alignment/odd numel, sum/mean/max) */
    ".visible .entry alien_p2p_ar_bf16_generic(\n"
    "  .param .u64 p_in, .param .u64 p_out,\n"
    "  .param .u64 p_p0, .param .u64 p_p1, .param .u64 p_p2, .param .u64 p_p3,\n"
    "  .param .u64 p_p4, .param .u64 p_p5, .param .u64 p_p6, .param .u64 p_p7,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_n,\n"
    "  .param .u32 p_rank, .param .u32 p_world, .param .s32 p_op, .param .f32 p_scale,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>, %r_op;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_p, %u_agen, %u_sp;\n"
    "  .reg .b16 %h0;\n"
    "  .reg .u16 %uh0;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_p0, %rd_p1, %rd_p2, %rd_p3, %rd_p4, %rd_p5, %rd_p6, %rd_p7;\n"
    "  .reg .u64 %rd_self, %rd_peer, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_n, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<4>, %f_sc;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out];\n"
    "  ld.param.u64 %rd_p0, [p_p0]; ld.param.u64 %rd_p1, [p_p1];\n"
    "  ld.param.u64 %rd_p2, [p_p2]; ld.param.u64 %rd_p3, [p_p3];\n"
    "  ld.param.u64 %rd_p4, [p_p4]; ld.param.u64 %rd_p5, [p_p5];\n"
    "  ld.param.u64 %rd_p6, [p_p6]; ld.param.u64 %rd_p7, [p_p7];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs];\n"
    "  ld.param.u64 %rd_n, [p_n]; ld.param.u32 %u_rank, [p_rank];\n"
    "  ld.param.u32 %u_world, [p_world]; ld.param.s32 %r_op, [p_op]; ld.param.f32 %f_sc, [p_scale];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_PTX_SEL_PEER8("%rd_self", "%u_rank")
    RT_P2P_PTX_WAIT_DONE
    "  add.u64 %rd_chk, %rd_n, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_n;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 1; add.u64 %rd10, %rd_in, %rd10;\n"
    "  ld.global.u16 %uh0, [%rd10];\n"
    "  shl.b64 %rd11, %rd_i, 1; add.u64 %rd11, %rd_moff, %rd11;\n"
    "  mov.u32 %u_p, 0;\n"
    "L_PUSH:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_PUSH_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u_p")
    "  add.u64 %rd12, %rd_peer, %rd11; st.global.cg.u16 [%rd12], %uh0;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_PUSH;\n"
    "L_PUSH_END:\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_ARR_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u1")
    RT_P2P_PTX_ARRIVE_TAIL
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd11, %rd_i, 1; add.u64 %rd11, %rd_base, %rd11; add.u64 %rd11, %rd_self, %rd11;\n"
    "  ld.global.cg.u16 %uh0, [%rd11];\n"
    "  cvt.u32.u16 %u4, %uh0; shl.b32 %u4, %u4, 16; mov.b32 %f0, %u4;\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f0, %f0, %f_sc;\n"
    "  mov.u32 %u_p, 1;\n"
    "L_P:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_P_END;\n"
    "  add.u64 %rd11, %rd11, %rd_ss; ld.global.cg.u16 %uh0, [%rd11];\n"
    "  cvt.u32.u16 %u4, %uh0; shl.b32 %u4, %u4, 16; mov.b32 %f1, %u4;\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f1, %f1, %f_sc;\n"
    "  setp.eq.s32 %p5, %r_op, 2;\n"
    "  @%p5 max.f32 %f0, %f0, %f1;\n"
    "  @!%p5 add.f32 %f0, %f0, %f1;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_P;\n"
    "L_P_END:\n"
    "  cvt.rn.bf16.f32 %h0, %f0; mov.b16 %uh0, %h0;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 1; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.u16 [%rd10], %uh0;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    "  bar.sync 0;\n"
    "  setp.lt.u32 %p0, %u1, %u_world; setp.ne.u32 %p1, %u1, %u_rank; and.pred %p0, %p0, %p1;\n"
    "  @!%p0 bra L_DN_END;\n"
    RT_P2P_PTX_SEL_PEER8("%rd_peer", "%u1")
    RT_P2P_PTX_DONE_TAIL
    "}\n\n"
    /* 7. 4-GPU Zero-Copy Host-SHM (DDIO) FP32 128-bit vectorized one-shot SUM AllReduce (fixed 0..3 order) */
    ".visible .entry alien_p2p_ar_shm_f32_w4_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out, .param .u64 p_shm,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank, .param .u32 p_cshift,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_sh, %u_agen, %u_sp, %ua<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_shm, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_d0, %rd_d1, %rd_d2, %rd_d3, %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12, %rd13, %rd14;\n"
    "  .reg .f32 %f<16>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out]; ld.param.u64 %rd_shm, [p_shm];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs]; ld.param.u64 %rd_nv, [p_nv];\n"
    "  ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_sh, [p_cshift];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 4;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_SHM_WAIT_DONE
    "  add.u64 %rd_d0, %rd_shm, %rd_moff;\n"
    "  mov.u32 %u4, 1; shl.b32 %u4, %u4, %u_sh; sub.u32 %u4, %u4, 1; cvt.u64.u32 %rd10, %u4;\n"
    "  add.u64 %rd_chk, %rd_nv, %rd10; shr.b64 %rd_chk, %rd_chk, %u_sh;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  st.global.wt.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    RT_P2P_SHM_ARRIVE
    /* Fixed rank 0->1->2->3 accumulation order across all ranks (self reads local L2 rd_in) */
    "  shl.b64 %rd10, %rd_st, 4; add.u64 %rd11, %rd_in, %rd10;\n"
    "  add.u64 %rd_d0, %rd_shm, %rd_base;\n"
    "  add.u64 %rd_d1, %rd_d0, %rd_ss;\n"
    "  add.u64 %rd_d2, %rd_d1, %rd_ss;\n"
    "  add.u64 %rd_d3, %rd_d2, %rd_ss;\n"
    "  setp.eq.u32 %p4, %u_rank, 0; selp.u64 %rd_d0, %rd11, %rd_d0, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 1; selp.u64 %rd_d1, %rd11, %rd_d1, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 2; selp.u64 %rd_d2, %rd11, %rd_d2, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 3; selp.u64 %rd_d3, %rd11, %rd_d3, %p4;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  add.u64 %rd13, %rd_d2, %rd10; add.u64 %rd14, %rd_d3, %rd10;\n"
    "  ld.global.cv.v4.f32 {%f0, %f1, %f2, %f3}, [%rd11];\n"
    "  ld.global.cv.v4.f32 {%f4, %f5, %f6, %f7}, [%rd12];\n"
    "  ld.global.cv.v4.f32 {%f8, %f9, %f10, %f11}, [%rd13];\n"
    "  ld.global.cv.v4.f32 {%f12, %f13, %f14, %f15}, [%rd14];\n"
    "  add.f32 %f0, %f0, %f4; add.f32 %f1, %f1, %f5; add.f32 %f2, %f2, %f6; add.f32 %f3, %f3, %f7;\n"
    "  add.f32 %f0, %f0, %f8; add.f32 %f1, %f1, %f9; add.f32 %f2, %f2, %f10; add.f32 %f3, %f3, %f11;\n"
    "  add.f32 %f0, %f0, %f12; add.f32 %f1, %f1, %f13; add.f32 %f2, %f2, %f14; add.f32 %f3, %f3, %f15;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.f32 [%rd10], {%f0, %f1, %f2, %f3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    RT_P2P_SHM_DONE
    "}\n\n"
    /* 8. 4-GPU Zero-Copy Host-SHM (DDIO) BF16 128-bit vectorized one-shot SUM AllReduce (fixed 0..3 order) */
    ".visible .entry alien_p2p_ar_shm_bf16_w4_v4(\n"
    "  .param .u64 p_in, .param .u64 p_out, .param .u64 p_shm,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_nv,\n"
    "  .param .u32 p_rank, .param .u32 p_cshift,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_sh, %u_agen, %u_sp, %u_t0, %u_t1;\n"
    "  .reg .u32 %ua<4>, %ub<4>, %uc<4>, %ud<4>;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_shm, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_nv, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_d0, %rd_d1, %rd_d2, %rd_d3, %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12, %rd13, %rd14;\n"
    "  .reg .f32 %f<4>;\n"
    "  .reg .b16 %h<2>;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out]; ld.param.u64 %rd_shm, [p_shm];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs]; ld.param.u64 %rd_nv, [p_nv];\n"
    "  ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_sh, [p_cshift];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    "  mov.u32 %u_world, 4;\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_SHM_WAIT_DONE
    "  add.u64 %rd_d0, %rd_shm, %rd_moff;\n"
    "  mov.u32 %u4, 1; shl.b32 %u4, %u4, %u_sh; sub.u32 %u4, %u4, 1; cvt.u64.u32 %rd10, %u4;\n"
    "  add.u64 %rd_chk, %rd_nv, %rd10; shr.b64 %rd_chk, %rd_chk, %u_sh;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_nv;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_in, %rd10;\n"
    "  shl.b64 %rd11, %rd_i, 4; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  ld.global.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd10];\n"
    "  st.global.wt.v4.u32 [%rd12], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    RT_P2P_SHM_ARRIVE
    "  shl.b64 %rd10, %rd_st, 4; add.u64 %rd11, %rd_in, %rd10;\n"
    "  add.u64 %rd_d0, %rd_shm, %rd_base;\n"
    "  add.u64 %rd_d1, %rd_d0, %rd_ss;\n"
    "  add.u64 %rd_d2, %rd_d1, %rd_ss;\n"
    "  add.u64 %rd_d3, %rd_d2, %rd_ss;\n"
    "  setp.eq.u32 %p4, %u_rank, 0; selp.u64 %rd_d0, %rd11, %rd_d0, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 1; selp.u64 %rd_d1, %rd11, %rd_d1, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 2; selp.u64 %rd_d2, %rd11, %rd_d2, %p4;\n"
    "  setp.eq.u32 %p4, %u_rank, 3; selp.u64 %rd_d3, %rd11, %rd_d3, %p4;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd10, %rd_i, 4;\n"
    "  add.u64 %rd11, %rd_d0, %rd10; add.u64 %rd12, %rd_d1, %rd10;\n"
    "  add.u64 %rd13, %rd_d2, %rd10; add.u64 %rd14, %rd_d3, %rd10;\n"
    "  ld.global.cv.v4.u32 {%ua0, %ua1, %ua2, %ua3}, [%rd11];\n"
    "  ld.global.cv.v4.u32 {%ub0, %ub1, %ub2, %ub3}, [%rd12];\n"
    "  ld.global.cv.v4.u32 {%uc0, %uc1, %uc2, %uc3}, [%rd13];\n"
    "  ld.global.cv.v4.u32 {%ud0, %ud1, %ud2, %ud3}, [%rd14];\n"
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua0", "%ub0", "%uc0", "%ud0", "%ua0")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua1", "%ub1", "%uc1", "%ud1", "%ua1")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua2", "%ub2", "%uc2", "%ud2", "%ua2")
    RT_P2P_PTX_BF16_PAIR_SUM4("%ua3", "%ub3", "%uc3", "%ud3", "%ua3")
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 4; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.v4.u32 [%rd10], {%ua0, %ua1, %ua2, %ua3};\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    RT_P2P_SHM_DONE
    "}\n\n"
    /* 9. Generic W in 2..8 Zero-Copy Host-SHM FP32 scalar AllReduce (odd sizes, sum/mean/max) */
    ".visible .entry alien_p2p_ar_shm_f32_generic(\n"
    "  .param .u64 p_in, .param .u64 p_out, .param .u64 p_shm,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_n,\n"
    "  .param .u32 p_rank, .param .u32 p_world, .param .s32 p_op, .param .f32 p_scale,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>, %r_op;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_p, %u_agen, %u_sp;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_shm, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_n, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_d0, %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<4>, %f_sc;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out]; ld.param.u64 %rd_shm, [p_shm];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs]; ld.param.u64 %rd_n, [p_n];\n"
    "  ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_world, [p_world];\n"
    "  ld.param.s32 %r_op, [p_op]; ld.param.f32 %f_sc, [p_scale];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_SHM_WAIT_DONE
    "  add.u64 %rd_d0, %rd_shm, %rd_moff;\n"
    "  add.u64 %rd_chk, %rd_n, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_n;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 2; add.u64 %rd10, %rd_in, %rd10;\n"
    "  ld.global.u32 %u4, [%rd10];\n"
    "  shl.b64 %rd11, %rd_i, 2; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  st.global.wt.u32 [%rd12], %u4;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    RT_P2P_SHM_ARRIVE
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd11, %rd_i, 2; add.u64 %rd11, %rd_base, %rd11; add.u64 %rd11, %rd_shm, %rd11;\n"
    "  ld.global.cv.f32 %f0, [%rd11];\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f0, %f0, %f_sc;\n"
    "  mov.u32 %u_p, 1;\n"
    "L_P:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_P_END;\n"
    "  add.u64 %rd11, %rd11, %rd_ss; ld.global.cv.f32 %f1, [%rd11];\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f1, %f1, %f_sc;\n"
    "  setp.eq.s32 %p5, %r_op, 2;\n"
    "  @%p5 max.f32 %f0, %f0, %f1;\n"
    "  @!%p5 add.f32 %f0, %f0, %f1;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_P;\n"
    "L_P_END:\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 2; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.f32 [%rd10], %f0;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    RT_P2P_SHM_DONE
    "}\n\n"
    /* 10. Generic W in 2..8 Zero-Copy Host-SHM BF16 scalar AllReduce (odd sizes, sum/mean/max) */
    ".visible .entry alien_p2p_ar_shm_bf16_generic(\n"
    "  .param .u64 p_in, .param .u64 p_out, .param .u64 p_shm,\n"
    "  .param .u64 p_ss, .param .u64 p_cs, .param .u64 p_n,\n"
    "  .param .u32 p_rank, .param .u32 p_world, .param .s32 p_op, .param .f32 p_scale,\n"
    "  .param .u64 p_ctrl, .param .u64 p_dgen, .param .u64 p_tmo, .param .u32 p_agen\n"
    ") {\n"
    "  .reg .pred %p<6>;\n"
    "  .reg .s32 %r<2>, %r_op;\n"
    "  .reg .u32 %u<5>, %u_gen, %u_need, %u_rank, %u_world, %u_p, %u_agen, %u_sp;\n"
    "  .reg .b16 %h0;\n"
    "  .reg .u16 %uh0;\n"
    "  .reg .u64 %rd_in, %rd_out, %rd_shm, %rd_seq, %rd_ctrl, %rd_dgen, %rd_tmo, %rd_t0;\n"
    "  .reg .u64 %rd_ss, %rd_cs, %rd_n, %rd_base, %rd_moff;\n"
    "  .reg .u64 %rd_d0, %rd_chk, %rd_st, %rd_en, %rd_cnt, %rd_i, %rd10, %rd11, %rd12;\n"
    "  .reg .f32 %f<4>, %f_sc;\n"
    "  ld.param.u64 %rd_in, [p_in]; ld.param.u64 %rd_out, [p_out]; ld.param.u64 %rd_shm, [p_shm];\n"
    "  ld.param.u64 %rd_ss, [p_ss]; ld.param.u64 %rd_cs, [p_cs]; ld.param.u64 %rd_n, [p_n];\n"
    "  ld.param.u32 %u_rank, [p_rank]; ld.param.u32 %u_world, [p_world];\n"
    "  ld.param.s32 %r_op, [p_op]; ld.param.f32 %f_sc, [p_scale];\n"
    "  ld.param.u64 %rd_ctrl, [p_ctrl]; ld.param.u64 %rd_dgen, [p_dgen]; ld.param.u64 %rd_tmo, [p_tmo]; ld.param.u32 %u_agen, [p_agen];\n"
    RT_P2P_PTX_ENTRY_GUARD
    RT_P2P_SHM_WAIT_DONE
    "  add.u64 %rd_d0, %rd_shm, %rd_moff;\n"
    "  add.u64 %rd_chk, %rd_n, 7; shr.b64 %rd_chk, %rd_chk, 3;\n"
    "  cvt.u64.u32 %rd10, %u0; mul.lo.u64 %rd_st, %rd10, %rd_chk;\n"
    "  add.u64 %rd_en, %rd_st, %rd_chk; min.u64 %rd_en, %rd_en, %rd_n;\n"
    "  setp.lt.u64 %p0, %rd_st, %rd_en; sub.u64 %rd_cnt, %rd_en, %rd_st;\n"
    "  selp.u64 %rd_cnt, %rd_cnt, 0, %p0;\n"
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_CP:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_CP_END;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 1; add.u64 %rd10, %rd_in, %rd10;\n"
    "  ld.global.u16 %uh0, [%rd10];\n"
    "  shl.b64 %rd11, %rd_i, 1; add.u64 %rd12, %rd_d0, %rd11;\n"
    "  st.global.wt.u16 [%rd12], %uh0;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_CP;\n"
    "L_CP_END:\n"
    RT_P2P_SHM_ARRIVE
    "  cvt.u64.u32 %rd_i, %u1;\n"
    "L_RED:\n"
    "  setp.ge.u64 %p0, %rd_i, %rd_cnt; @%p0 bra L_RED_END;\n"
    "  shl.b64 %rd11, %rd_i, 1; add.u64 %rd11, %rd_base, %rd11; add.u64 %rd11, %rd_shm, %rd11;\n"
    "  ld.global.cv.u16 %uh0, [%rd11];\n"
    "  cvt.u32.u16 %u4, %uh0; shl.b32 %u4, %u4, 16; mov.b32 %f0, %u4;\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f0, %f0, %f_sc;\n"
    "  mov.u32 %u_p, 1;\n"
    "L_P:\n"
    "  setp.ge.u32 %p0, %u_p, %u_world; @%p0 bra L_P_END;\n"
    "  add.u64 %rd11, %rd11, %rd_ss; ld.global.cv.u16 %uh0, [%rd11];\n"
    "  cvt.u32.u16 %u4, %uh0; shl.b32 %u4, %u4, 16; mov.b32 %f1, %u4;\n"
    "  setp.eq.s32 %p5, %r_op, 1; @%p5 mul.f32 %f1, %f1, %f_sc;\n"
    "  setp.eq.s32 %p5, %r_op, 2;\n"
    "  @%p5 max.f32 %f0, %f0, %f1;\n"
    "  @!%p5 add.f32 %f0, %f0, %f1;\n"
    "  add.u32 %u_p, %u_p, 1; bra L_P;\n"
    "L_P_END:\n"
    "  cvt.rn.bf16.f32 %h0, %f0; mov.b16 %uh0, %h0;\n"
    "  add.u64 %rd10, %rd_st, %rd_i; shl.b64 %rd10, %rd10, 1; add.u64 %rd10, %rd_out, %rd10;\n"
    "  st.global.u16 [%rd10], %uh0;\n"
    "  add.u64 %rd_i, %rd_i, 256; bra L_RED;\n"
    "L_RED_END:\n"
    RT_P2P_SHM_DONE
    "}\n";

/* Clears all cached optional CUDA driver symbols (used on dlclose and before switching driver DSOs). */
static void rt_nccl_p2p_clear_cuda_syms(void) {
    g_nccl_p2p.cu_tried = false;
    g_nccl_p2p.cu_dl_handle = NULL;
    g_nccl_p2p.cuStreamQuery = NULL;
    g_nccl_p2p.cuEventQuery = NULL;
    g_nccl_p2p.cuStreamWaitEvent = NULL;
    g_nccl_p2p.cuDeviceCanAccessPeer = NULL;
    g_nccl_p2p.cuDeviceGetP2PAttribute = NULL;
    g_nccl_p2p.cuIpcGetMemHandle = NULL;
    g_nccl_p2p.cuIpcOpenMemHandle = NULL;
    g_nccl_p2p.cuIpcCloseMemHandle = NULL;
    g_nccl_p2p.cuMemHostRegister = NULL;
    g_nccl_p2p.cuMemHostGetDevicePointer = NULL;
    g_nccl_p2p.cuMemHostUnregister = NULL;
    g_nccl_p2p.cuMemHostAlloc = NULL;
    g_nccl_p2p.cuMemFreeHost = NULL;
    g_nccl_p2p.cuCtxGetStreamPriorityRange = NULL;
    g_nccl_p2p.cuStreamCreateWithPriority = NULL;
}

static void rt_nccl_p2p_on_cuda_dlclose(void *dl_handle) {
    if (!dl_handle || g_nccl_p2p.cu_dl_handle != dl_handle) return;
    rt_nccl_p2p_clear_cuda_syms();
}

/* Resolves optional NCCL/CUDA entry points once per loaded DSO; never fails the base NCCL load. */
static void rt_nccl_p2p_resolve(RtState *st) {
    if (!g_nccl_p2p.tried && g_nccl.loaded && g_nccl.dl_handle) {
        void *h = g_nccl.dl_handle;
        g_nccl_p2p.tried = true;
        bool ok = true;
        ok = rt_nccl_load_sym(h, "ncclSend", &g_nccl_p2p.ncclSend) && ok;
        ok = rt_nccl_load_sym(h, "ncclRecv", &g_nccl_p2p.ncclRecv) && ok;
        ok = rt_nccl_load_sym(h, "ncclGroupStart", &g_nccl_p2p.ncclGroupStart) && ok;
        ok = rt_nccl_load_sym(h, "ncclGroupEnd", &g_nccl_p2p.ncclGroupEnd) && ok;
        g_nccl_p2p.p2p_ok = ok;
        (void)rt_nccl_load_sym(h, "ncclReduce", &g_nccl_p2p.ncclReduce);
        (void)rt_nccl_load_sym(h, "ncclCommAbort", &g_nccl_p2p.ncclCommAbort);
        (void)rt_nccl_load_sym(h, "ncclCommGetAsyncError", &g_nccl_p2p.ncclCommGetAsyncError);
        (void)rt_nccl_load_sym(h, "ncclGetVersion", &g_nccl_p2p.ncclGetVersion);
        if (g_nccl_p2p.ncclGetVersion) {
            int v = 0;
            if (g_nccl_p2p.ncclGetVersion(&v) == ncclSuccess) g_nccl_p2p.version = v;
        }
    }
    if (st && st->is_cuda && st->cu.loaded && st->cu.dl_handle &&
        (!g_nccl_p2p.cu_tried || g_nccl_p2p.cu_dl_handle != st->cu.dl_handle)) {
        rt_nccl_p2p_clear_cuda_syms();
        g_nccl_p2p.cu_tried = true;
        g_nccl_p2p.cu_dl_handle = st->cu.dl_handle;
        void *sym = dlsym(st->cu.dl_handle, "cuStreamQuery");
        if (sym) memcpy(&g_nccl_p2p.cuStreamQuery, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuEventQuery");
        if (sym) memcpy(&g_nccl_p2p.cuEventQuery, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuStreamWaitEvent");
        if (sym) memcpy(&g_nccl_p2p.cuStreamWaitEvent, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuDeviceCanAccessPeer");
        if (sym) memcpy(&g_nccl_p2p.cuDeviceCanAccessPeer, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuDeviceGetP2PAttribute");
        if (sym) memcpy(&g_nccl_p2p.cuDeviceGetP2PAttribute, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuIpcGetMemHandle");
        if (sym) memcpy(&g_nccl_p2p.cuIpcGetMemHandle, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuIpcOpenMemHandle_v2");
        if (!sym) sym = dlsym(st->cu.dl_handle, "cuIpcOpenMemHandle");
        if (sym) memcpy(&g_nccl_p2p.cuIpcOpenMemHandle, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuIpcCloseMemHandle");
        if (sym) memcpy(&g_nccl_p2p.cuIpcCloseMemHandle, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuMemHostRegister_v2");
        if (!sym) sym = dlsym(st->cu.dl_handle, "cuMemHostRegister");
        if (sym) memcpy(&g_nccl_p2p.cuMemHostRegister, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuMemHostGetDevicePointer_v2");
        if (!sym) sym = dlsym(st->cu.dl_handle, "cuMemHostGetDevicePointer");
        if (sym) memcpy(&g_nccl_p2p.cuMemHostGetDevicePointer, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuMemHostUnregister");
        if (sym) memcpy(&g_nccl_p2p.cuMemHostUnregister, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuMemHostAlloc");
        if (sym) memcpy(&g_nccl_p2p.cuMemHostAlloc, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuMemFreeHost");
        if (sym) memcpy(&g_nccl_p2p.cuMemFreeHost, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuCtxGetStreamPriorityRange");
        if (sym) memcpy(&g_nccl_p2p.cuCtxGetStreamPriorityRange, &sym, sizeof(sym));
        sym = dlsym(st->cu.dl_handle, "cuStreamCreateWithPriority");
        if (sym) memcpy(&g_nccl_p2p.cuStreamCreateWithPriority, &sym, sizeof(sym));
    }
}

static inline void *rt_p2p_slot_ptr(const RtSlot *s) {
    return s->is_cuda ? (void *)(uintptr_t)s->dev_ptr : s->host_ptr;
}

static inline void *rt_p2p_ptr_off(void *base, size_t off) {
    return (void *)((uint8_t *)base + off);
}

/* Aborts (not destroys) a group's NCCL communicator: safe with operations in flight.
 * The group stays allocated (aborted) until DIST_DESTROY or session cleanup. */
static void rt_nccl_abort_comm(RtDistGroup *pg) {
    if (!pg) return;
    rt_nccl_p2p_resolve(NULL);
    rt_dist_abort_group(pg);
    if (pg->is_nccl && pg->nccl_comm) {
        if (g_nccl_p2p.ncclCommAbort) (void)g_nccl_p2p.ncclCommAbort(pg->nccl_comm);
        else if (g_nccl.ncclCommDestroy) (void)g_nccl.ncclCommDestroy(pg->nccl_comm);
        pg->nccl_comm = NULL;
    }
}

/* Aborts pg after an NCCL call failed part-way (a failing ncclGroupEnd may already have
 * launched some kernels), then drains the session stream, bounded, so callers never return
 * buffers those kernels still touch to the device pool. A stream that does not drain poisons. */
static void rt_nccl_abort_drain(RtState *st, RtDistGroup *pg) {
    rt_nccl_abort_comm(pg);
    if (!st || !st->is_cuda || !st->cu.loaded || st->cu.is_capturing || st->poisoned) return;
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery) {
        (void)rt_cuda_sync(st); /* Aborted NCCL kernels exit; a failed sync poisons. */
        return;
    }
    int64_t started = dist_now_ms();
    for (;;) {
        CUresult q = g_nccl_p2p.cuStreamQuery(st->cu.stream);
        if (q == CUDA_SUCCESS) return;
        if (q != RT_CUDA_ERROR_NOT_READY || dist_now_ms() - started >= 10000) {
            st->poisoned = true;
            return;
        }
        struct timespec sl = { 0, 100000L };
        nanosleep(&sl, NULL);
    }
}

/* Parses ALIEN_ML_NCCL_TIMEOUT_MS (0 = unbounded); malformed or out-of-range values keep dflt. */
static int64_t rt_nccl_timeout_override(int64_t dflt) {
    const char *ov = getenv("ALIEN_ML_NCCL_TIMEOUT_MS");
    if (!ov || ov[0] == '\0') return dflt;
    char *end = NULL;
    errno = 0;
    long long v = strtoll(ov, &end, 10);
    return (errno == 0 && end != ov && *end == '\0' && v >= 0) ? (int64_t)v : dflt;
}

/* Waits for the session stream with the group's timeout instead of an unbounded
 * cuStreamSynchronize.  A peer that never posts its matching operation (schedule
 * mismatch, crashed rank) aborts the communicator and yields ERR_DIST_TIMEOUT. */
static bool rt_nccl_wait(RtState *st, RtDistGroup *pg, const char *what,
                         char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda) return true;
    if (st->cu.is_capturing) {
        /* Waiting on a capturing stream is illegal; refuse without poisoning (S7 rt_cuda_sync). */
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "%s: NCCL wait is not allowed during CUDA Graph capture", what);
        return false;
    }
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery) {
        if (rt_cuda_sync(st) != CUDA_SUCCESS) {
            rt_dist_abort_group(pg);
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "cuStreamSynchronize failed after %s", what);
            return false;
        }
        return true;
    }
    int64_t timeout = rt_nccl_timeout_override((pg && pg->timeout_ms > 0) ? (int64_t)pg->timeout_ms : 5000);
    /* Elapsed-time comparison: now + timeout would overflow int64 for a huge override. */
    int64_t started = dist_now_ms();
    int64_t err_since = -1;
    for (uint64_t it = 0;; ++it) {
        CUresult r = g_nccl_p2p.cuStreamQuery(st->cu.stream);
        if (r == CUDA_SUCCESS) {
            st->cuda_syncs++;
            return true;
        }
        if (r != RT_CUDA_ERROR_NOT_READY) {
            st->poisoned = true;
            rt_dist_abort_group(pg);
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "CUDA stream fault (%d) during %s", (int)r, what);
            return false;
        }
        if ((it & 63) != 63) {
            if (it > 4096) {
                struct timespec sl = { 0, 20000L };
                nanosleep(&sl, NULL);
            }
            continue;
        }
        ncclResult_t ae = ncclSuccess;
        bool async_err = pg && pg->nccl_comm && g_nccl_p2p.ncclCommGetAsyncError &&
                         g_nccl_p2p.ncclCommGetAsyncError(pg->nccl_comm, &ae) == ncclSuccess &&
                         ae != ncclSuccess;
        int64_t now = dist_now_ms();
        bool expired = timeout > 0 && now - started >= timeout;
        /* A peer that finished this collective and already tore its communicator down raises an
         * async error here while our kernel is about to complete (S7): give the stream a short
         * grace window before treating the error as fatal. */
        if (async_err && err_since < 0) err_since = now;
        if (async_err && now - err_since < 1000 && !expired) async_err = false;
        if (!async_err && !expired) continue;
        /* Aborted NCCL kernels exit; drain the stream with a second bounded wait. */
        rt_nccl_abort_drain(st, pg);
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED"
                                     : (async_err ? "ERR_DIST_NCCL" : "ERR_DIST_TIMEOUT"));
        snprintf(errbuf, errsz, "%s %s after %" PRId64 " ms; communicator aborted", what,
                 async_err ? "hit an NCCL async error" : "timed out (peer never matched)", now - started);
        return false;
    }
}

/* Resolves an active NCCL group with P2P entry points, rejecting TCP groups and capture. */
static RtDistGroup *rt_p2p_group(RtState *st, int pg_id, char *errcode, char *errbuf, size_t errsz) {
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return NULL;
    if (!pg->is_nccl) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "P2P/all-to-all/split require a nccl process group (pg %d is tcp)", pg_id);
        return NULL;
    }
    if (!pg->nccl_comm) {
        strcpy(errcode, "ERR_DIST_GROUP_ABORTED");
        snprintf(errbuf, errsz, "process group %d has no live NCCL communicator", pg_id);
        return NULL;
    }
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.p2p_ok) {
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "NCCL library lacks ncclSend/ncclRecv/ncclGroupStart/ncclGroupEnd");
        return NULL;
    }
    if (st && st->is_cuda && st->cu.is_capturing) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL P2P is not allowed during CUDA graph capture");
        return NULL;
    }
    return pg;
}

/* Allocates a scratch slot and fills it from host memory (device or host session). */
static int rt_p2p_scratch(RtState *st, RtDtype dt, int64_t numel, const void *init, size_t init_off,
                          size_t init_bytes, char *errcode, char *errbuf, size_t errsz) {
    uint64_t h = 0;
    int slot = rt_alloc_slot(st, dt, numel, &h, errbuf, errsz);
    if (slot < 0) {
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_OOM");
        return -1;
    }
    RtSlot *s = &st->slots[slot];
    if (init && init_bytes > 0) {
        if (s->is_cuda) {
            /* A pageable legacy-stream HtoD can return before its DMA lands, and a non-blocking
             * session stream (STREAM_SET) does not wait for it: order the upload on that stream. */
            CUresult cr = st->cu.cuMemcpyHtoDAsync_v2
                ? st->cu.cuMemcpyHtoDAsync_v2(s->dev_ptr + init_off, init, init_bytes, st->cu.stream)
                : st->cu.cuMemcpyHtoD_v2(s->dev_ptr + init_off, init, init_bytes);
            if (cr != CUDA_SUCCESS) {
                rt_free_slot_idx(st, slot);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "cuMemcpyHtoD_v2 failed for NCCL scratch");
                return -1;
            }
        } else {
            memcpy((uint8_t *)s->host_ptr + init_off, init, init_bytes);
        }
    }
    return slot;
}

/* Copies a (synchronized) scratch slot back to host memory. */
static bool rt_p2p_scratch_read(RtState *st, int slot, void *dst, size_t nbytes,
                                char *errcode, char *errbuf, size_t errsz) {
    RtSlot *s = &st->slots[slot];
    if (nbytes == 0) return true;
    if (s->is_cuda) {
        if (st->cu.cuMemcpyDtoH_v2(dst, s->dev_ptr, nbytes) != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "cuMemcpyDtoH_v2 failed for NCCL scratch");
            return false;
        }
    } else {
        memcpy(dst, s->host_ptr, nbytes);
    }
    return true;
}

/* In-place ncclAllGather of `per_rank` elements per rank over pg into host `out`
 * (W * per_rank * es bytes), with this rank's contribution taken from `mine`. */
static bool rt_nccl_host_allgather(RtState *st, RtDistGroup *pg, RtDtype dt, ncclDataType_t ndt,
                                   int64_t per_rank, const void *mine, void *out,
                                   char *errcode, char *errbuf, size_t errsz) {
    int W = pg->world_size;
    size_t es = rt_dtype_size(dt);
    size_t chunk = (size_t)per_rank * es;
    int slot = rt_p2p_scratch(st, dt, per_rank * (int64_t)W, mine, chunk * (size_t)pg->rank, chunk,
                              errcode, errbuf, errsz);
    if (slot < 0) {
        /* Peers are entering this collective: abort so this rank's comm cannot drift out of step. */
        rt_nccl_abort_comm(pg);
        return false;
    }
    void *base = rt_p2p_slot_ptr(&st->slots[slot]);
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    if (g_nccl.ncclAllGather(rt_p2p_ptr_off(base, chunk * (size_t)pg->rank), base, (size_t)per_rank,
                             ndt, pg->nccl_comm, stream) != ncclSuccess) {
        rt_nccl_abort_drain(st, pg);
        rt_free_slot_idx(st, slot);
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "ncclAllGather (metadata exchange) failed");
        return false;
    }
    if (!rt_nccl_wait(st, pg, "ncclAllGather metadata exchange", errcode, errbuf, errsz)) {
        rt_free_slot_idx(st, slot);
        return false;
    }
    bool ok = rt_p2p_scratch_read(st, slot, out, chunk * (size_t)W, errcode, errbuf, errsz);
    rt_free_slot_idx(st, slot);
    return ok;
}

/* -------------------------------------------------------------------------
 * Uneven-count NCCL collectives (called from rt_dist.h NCCL branches)
 * ------------------------------------------------------------------------- */

/* Rank-order NCCL all-gather that tolerates different per-rank counts. The caller has
 * already exchanged every rank's count (rt_dist_allgather's NCCL schedule preflight, which
 * also checks seq/op/dtype agreement); uses ncclAllGather when uniform, else grouped
 * ncclBroadcast. */
static bool rt_nccl_allgather_counts(RtState *st, RtDistGroup *pg, RtSlot *in, ncclDataType_t ndt,
                                     const int64_t *counts, uint64_t *out_h,
                                     char *errcode, char *errbuf, size_t errsz) {
    int W = pg->world_size;
    int r = pg->rank;
    size_t es = rt_dtype_size(in->dtype);
    int64_t mine = in->numel;
    rt_nccl_p2p_resolve(st);
    int64_t total = 0;
    bool uniform = true;
    for (int i = 0; i < W; ++i) {
        if (counts[i] < 0 || __builtin_add_overflow(total, counts[i], &total)) {
            rt_nccl_abort_comm(pg);
            strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
            snprintf(errbuf, errsz, "allgather peer count invalid (rank %d sent %" PRId64 ")", i, counts[i]);
            return false;
        }
        if (counts[i] != counts[0]) uniform = false;
    }
    if (counts[r] != mine) {
        rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
        snprintf(errbuf, errsz, "allgather count exchange corrupted");
        return false;
    }
    if (!uniform && (!g_nccl_p2p.p2p_ok || !g_nccl.ncclBroadcast)) {
        rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "uneven NCCL allgather needs ncclGroupStart/ncclGroupEnd");
        return false;
    }
    int out_slot = rt_alloc_slot(st, in->dtype, total, out_h, errbuf, errsz);
    if (out_slot < 0) {
        /* Peers already passed the count exchange and are entering the data phase. */
        rt_nccl_abort_comm(pg);
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_OOM");
        return false;
    }
    RtSlot *out = &st->slots[out_slot];
    const void *sb = rt_p2p_slot_ptr(in);
    void *rb = rt_p2p_slot_ptr(out);
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    bool ok = true;
    if (uniform) {
        ok = g_nccl.ncclAllGather(sb, rb, (size_t)mine, ndt, pg->nccl_comm, stream) == ncclSuccess;
    } else {
        ok = g_nccl_p2p.ncclGroupStart() == ncclSuccess;
        if (ok) {
            size_t off = 0;
            for (int j = 0; j < W; ++j) {
                void *dst = rt_p2p_ptr_off(rb, off);
                if (counts[j] > 0) {
                    const void *src = (j == r) ? sb : dst;
                    if (g_nccl.ncclBroadcast(src, dst, (size_t)counts[j], ndt, j, pg->nccl_comm, stream) != ncclSuccess) {
                        ok = false;
                    }
                }
                off += (size_t)counts[j] * es;
            }
            if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
        }
    }
    if (!ok) {
        rt_nccl_abort_drain(st, pg);
        rt_free_slot_idx(st, out_slot);
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, uniform ? "ncclAllGather failed" : "grouped ncclBroadcast allgather failed");
        return false;
    }
    if (!rt_nccl_wait(st, pg, uniform ? "ncclAllGather" : "uneven allgather", errcode, errbuf, errsz)) {
        rt_free_slot_idx(st, out_slot);
        return false;
    }
    return true;
}

/* NCCL reduce-scatter onto floor shards [r*N/W, (r+1)*N/W) when N % W != 0:
 * one grouped ncclReduce per destination rank (same bytes as a ring RS). */
static bool rt_nccl_reducescatter_uneven(RtState *st, RtDistGroup *pg, RtSlot *in, RtSlot *out,
                                         ncclDataType_t ndt, ncclRedOp_t nop,
                                         char *errcode, char *errbuf, size_t errsz) {
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.p2p_ok || !g_nccl_p2p.ncclReduce) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "NCCL reducescatter with numel %% world_size != 0 needs ncclReduce + groups");
        return false;
    }
    int W = pg->world_size;
    int r = pg->rank;
    size_t es = rt_dtype_size(in->dtype);
    void *sb = rt_p2p_slot_ptr(in);
    void *rb = rt_p2p_slot_ptr(out);
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    bool ok = g_nccl_p2p.ncclGroupStart() == ncclSuccess;
    if (ok) {
        for (int j = 0; j < W; ++j) {
            int64_t s = dist_chunk_start(in->numel, j, W);
            int64_t n = dist_chunk_end(in->numel, j, W) - s;
            if (n <= 0) continue;
            void *src = rt_p2p_ptr_off(sb, (size_t)s * es);
            /* recvbuff is only written on the root; non-roots pass their (unwritten) send chunk. */
            void *dst = (j == r) ? rb : src;
            if (g_nccl_p2p.ncclReduce(src, dst, (size_t)n, ndt, nop, j, pg->nccl_comm, stream) != ncclSuccess) {
                ok = false;
            }
        }
        if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
    }
    if (!ok) {
        rt_nccl_abort_drain(st, pg); /* The caller frees out next. */
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "grouped ncclReduce reducescatter failed");
        return false;
    }
    return rt_nccl_wait(st, pg, "uneven reducescatter", errcode, errbuf, errsz);
}

/* -------------------------------------------------------------------------
 * P2P SEND / RECV / SENDRECV and grouped ALL-TO-ALL
 * ------------------------------------------------------------------------- */

/* Grouped send to send_peer and/or receive from recv_peer (-1 disables a side). */
static bool rt_nccl_sendrecv(RtState *st, int pg_id, int send_peer, uint64_t in_h,
                             int recv_peer, RtDtype rdt, int64_t rnumel, uint64_t *out_h,
                             char *errcode, char *errbuf, size_t errsz) {
    *out_h = 0;
    RtDistGroup *pg = rt_p2p_group(st, pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_nccl_comm_order_sync_op(st, pg, errcode, errbuf, errsz)) return false;
    int W = pg->world_size;
    if (send_peer < -1 || send_peer >= W || recv_peer < -1 || recv_peer >= W ||
        send_peer == pg->rank || recv_peer == pg->rank || (send_peer < 0 && recv_peer < 0)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "invalid P2P peers send=%d recv=%d (rank %d of %d)",
                 send_peer, recv_peer, pg->rank, W);
        return false;
    }
    RtSlot *in = NULL;
    ncclDataType_t sdt = ncclFloat32, ndt = ncclFloat32;
    if (send_peer >= 0) {
        in = rt_lookup_handle(st, in_h);
        if (!in) {
            strcpy(errcode, "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "stale send handle");
            return false;
        }
        if (!rt_dtype_to_nccl(in->dtype, &sdt)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "unsupported NCCL send dtype");
            return false;
        }
    }
    int out_slot = -1;
    RtSlot *out = NULL;
    if (recv_peer >= 0) {
        if (rnumel < 0 || !rt_dtype_to_nccl(rdt, &ndt)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid recv dtype/numel");
            return false;
        }
        out_slot = rt_alloc_slot(st, rdt, rnumel, out_h, errbuf, errsz);
        if (out_slot < 0) {
            *out_h = 0;
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_OOM");
            return false;
        }
        out = &st->slots[out_slot];
    }
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    bool ok = g_nccl_p2p.ncclGroupStart() == ncclSuccess;
    if (ok) {
        if (in && g_nccl_p2p.ncclSend(rt_p2p_slot_ptr(in), (size_t)in->numel, sdt, send_peer,
                                      pg->nccl_comm, stream) != ncclSuccess) {
            ok = false;
        }
        if (out && g_nccl_p2p.ncclRecv(rt_p2p_slot_ptr(out), (size_t)rnumel, ndt, recv_peer,
                                       pg->nccl_comm, stream) != ncclSuccess) {
            ok = false;
        }
        if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
    }
    if (!ok) {
        rt_nccl_abort_drain(st, pg);
        if (out_slot >= 0) rt_free_slot_idx(st, out_slot);
        *out_h = 0;
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "grouped ncclSend/ncclRecv failed");
        return false;
    }
    if (!rt_nccl_wait(st, pg, "ncclSend/ncclRecv", errcode, errbuf, errsz)) {
        if (out_slot >= 0) rt_free_slot_idx(st, out_slot);
        *out_h = 0;
        return false;
    }
    return true;
}

/* Grouped all-to-all: chunk p of the input goes to rank p, chunk p of the output
 * comes from rank p (numel must be divisible by world_size). When dst_h != 0, writes
 * directly into caller-owned distinct buffer dst_h (for CUDA Graph consumers). */
static bool rt_nccl_alltoall(RtState *st, int pg_id, int64_t seq, uint64_t in_h, uint64_t dst_h, uint64_t *out_h,
                             char *errcode, char *errbuf, size_t errsz) {
    *out_h = 0;
    RtDistGroup *pg = rt_p2p_group(st, pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_nccl_comm_order_sync_op(st, pg, errcode, errbuf, errsz)) return false;
    RtSlot *in = rt_lookup_handle(st, in_h);
    if (!in) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "stale input handle");
        return false;
    }
    if (in->is_cuda != st->is_cuda) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "all-to-all input device mismatch");
        return false;
    }
    ncclDataType_t ndt;
    if (!rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype");
        return false;
    }
    int W = pg->world_size;
    int r = pg->rank;
    if (in->numel % (int64_t)W != 0) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "all-to-all requires numel (%" PRId64 ") divisible by world_size (%d)",
                 in->numel, W);
        return false;
    }
    RtSlot *out = NULL;
    if (dst_h != 0) {
        out = rt_lookup_handle(st, dst_h);
        if (!out) {
            strcpy(errcode, "ERR_STALE_HANDLE");
            snprintf(errbuf, errsz, "stale all-to-all destination handle");
            return false;
        }
        if (out == in || out->dtype != in->dtype || out->numel != in->numel || out->is_cuda != in->is_cuda) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "all-to-all destination must be distinct with matching dtype/numel/device");
            return false;
        }
        size_t total_bytes = (size_t)in->numel * rt_dtype_size(in->dtype);
        if (total_bytes > 0) {
            uintptr_t ia = in->is_cuda ? (uintptr_t)in->dev_ptr : (uintptr_t)in->host_ptr;
            uintptr_t oa = out->is_cuda ? (uintptr_t)out->dev_ptr : (uintptr_t)out->host_ptr;
            if (ia < oa + total_bytes && oa < ia + total_bytes) {
                strcpy(errcode, "ERR_INVALID_ARG");
                snprintf(errbuf, errsz, "all-to-all input and destination buffers must not overlap");
                return false;
            }
        }
    }
    /* Schedule preflight (S7): mismatched seq/numel/dtype across ranks would give mismatched
     * ncclSend/ncclRecv counts (undefined: hang or stray bytes); detect it on every rank first. */
    DistPreflight npf = { pg_id, 7, seq, in->numel, (int32_t)in->dtype, 0 };
    if (!dist_nccl_preflight(st, pg, &npf, true, NULL, errcode, errbuf, errsz)) {
        if (st->poisoned) strcpy(errcode, "ERR_SESSION_POISONED");
        return false;
    }
    int64_t chunk = in->numel / (int64_t)W;
    size_t cbytes = (size_t)chunk * rt_dtype_size(in->dtype);
    int owned_slot = -1;
    if (dst_h != 0) {
        *out_h = dst_h;
    } else {
        owned_slot = rt_alloc_slot(st, in->dtype, in->numel, out_h, errbuf, errsz);
        if (owned_slot < 0) {
            if (W > 1) rt_nccl_abort_comm(pg);
            *out_h = 0;
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_OOM");
            return false;
        }
        out = &st->slots[owned_slot];
    }
    void *sb = rt_p2p_slot_ptr(in);
    void *rb = rt_p2p_slot_ptr(out);
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    /* Local chunk: device-to-device copy on the session stream (ordered before NCCL). */
    if (cbytes > 0) {
        if (out->is_cuda) {
            CUresult cr = (CUresult)1; /* CUDA_ERROR_INVALID_VALUE */
            CUdeviceptr d = out->dev_ptr + cbytes * (size_t)r;
            CUdeviceptr s = in->dev_ptr + cbytes * (size_t)r;
            if (st->cu.cuMemcpyDtoDAsync_v2) cr = st->cu.cuMemcpyDtoDAsync_v2(d, s, cbytes, stream);
            else if (st->cu.cuMemcpyDtoD_v2) cr = st->cu.cuMemcpyDtoD_v2(d, s, cbytes);
            if (cr != CUDA_SUCCESS) {
                if (W > 1) rt_nccl_abort_comm(pg);
                if (owned_slot >= 0) rt_free_slot_idx(st, owned_slot);
                *out_h = 0;
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "all-to-all self-chunk copy failed: %d", (int)cr);
                return false;
            }
        } else {
            memcpy(rt_p2p_ptr_off(rb, cbytes * (size_t)r), rt_p2p_ptr_off(sb, cbytes * (size_t)r), cbytes);
        }
    }
    bool ok = true;
    if (W > 1) {
        ok = g_nccl_p2p.ncclGroupStart() == ncclSuccess;
        if (ok) {
            for (int k = 1; k < W; ++k) {
                int to = (r + k) % W;
                int from = (r - k + W) % W;
                if (g_nccl_p2p.ncclSend(rt_p2p_ptr_off(sb, cbytes * (size_t)to), (size_t)chunk, ndt, to,
                                        pg->nccl_comm, stream) != ncclSuccess) ok = false;
                if (g_nccl_p2p.ncclRecv(rt_p2p_ptr_off(rb, cbytes * (size_t)from), (size_t)chunk, ndt, from,
                                        pg->nccl_comm, stream) != ncclSuccess) ok = false;
            }
            if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
        }
    }
    if (!ok) {
        rt_nccl_abort_drain(st, pg);
        if (owned_slot >= 0) rt_free_slot_idx(st, owned_slot);
        *out_h = 0;
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "grouped all-to-all ncclSend/ncclRecv failed");
        return false;
    }
    if (!rt_nccl_wait(st, pg, "all-to-all", errcode, errbuf, errsz)) {
        if (owned_slot >= 0) rt_free_slot_idx(st, owned_slot);
        *out_h = 0;
        return false;
    }
    return true;
}

/* -------------------------------------------------------------------------
 * DIST_SPLIT: 2D-mesh sub-communicators over a parent NCCL group
 * ------------------------------------------------------------------------- */

/* Eagerly connects P2P channels to every peer (one grouped 1-element exchange) so that
 * NCCL's lazy, host-blocking connection setup happens while all ranks are present. */
static bool rt_nccl_preconnect(RtState *st, RtDistGroup *pg, char *errcode, char *errbuf, size_t errsz) {
    rt_nccl_p2p_resolve(st);
    int W = pg->world_size;
    if (W <= 1 || W > RT_NCCL_PRECONNECT_MAX_WORLD || !g_nccl_p2p.p2p_ok || !pg->nccl_comm) return true;
    int32_t one = pg->rank;
    int slot = rt_p2p_scratch(st, DT_I32, (int64_t)W + 1, &one, 0, sizeof(one), errcode, errbuf, errsz);
    if (slot < 0) return false;
    void *base = rt_p2p_slot_ptr(&st->slots[slot]);
    CUstream stream = (st && st->is_cuda) ? st->cu.stream : NULL;
    bool ok = g_nccl_p2p.ncclGroupStart() == ncclSuccess;
    if (ok) {
        for (int k = 1; k < W; ++k) {
            int to = (pg->rank + k) % W;
            int from = (pg->rank - k + W) % W;
            if (g_nccl_p2p.ncclSend(base, 1, ncclInt32, to, pg->nccl_comm, stream) != ncclSuccess) ok = false;
            if (g_nccl_p2p.ncclRecv(rt_p2p_ptr_off(base, sizeof(int32_t) * (size_t)(1 + from)), 1, ncclInt32, from,
                                    pg->nccl_comm, stream) != ncclSuccess) ok = false;
        }
        if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
    }
    if (!ok) {
        /* Abort and drain before the scratch slot returns to the pool. */
        rt_nccl_abort_drain(st, pg);
        rt_free_slot_idx(st, slot);
        strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "NCCL P2P pre-connection failed");
        return false;
    }
    bool waited = rt_nccl_wait(st, pg, "NCCL P2P pre-connection", errcode, errbuf, errsz);
    rt_free_slot_idx(st, slot);
    return waited;
}

/* Collective over parent_id: ranks with equal color >= 0 form new group new_id,
 * ordered by (key, parent rank).  color -1 participates but joins no group.  Every
 * local failure that can happen before ncclCommInitRank is detected first and folded
 * into the (color, key) exchange as color -2, so all ranks fail together instead of
 * leaving peers blocked in the exchange or in ncclCommInitRank. */
static bool rt_nccl_split(RtState *st, int parent_id, int new_id, int color, int key,
                          int *out_rank, int *out_world,
                          char *errcode, char *errbuf, size_t errsz) {
    *out_rank = -1;
    *out_world = 0;
    RtDistGroup *parent = rt_p2p_group(st, parent_id, errcode, errbuf, errsz);
    if (!parent) return false;
    const int32_t bad_color = RT_NCCL_SPLIT_NOCOLOR - 1;
    char local_err[160] = {0};
    if (new_id < 0 || new_id >= RT_MAX_DIST_GROUPS || new_id == parent_id) {
        snprintf(local_err, sizeof(local_err), "split new_pg %d out of range 0..%d or equal to parent",
                 new_id, RT_MAX_DIST_GROUPS - 1);
    } else if (color < RT_NCCL_SPLIT_NOCOLOR) {
        snprintf(local_err, sizeof(local_err), "split color must be >= -1");
    } else if (color >= 0 && g_dist_groups[new_id].active) {
        snprintf(local_err, sizeof(local_err), "split new_pg %d already active", new_id);
    } else if (color >= 0 && st && st->is_cuda && st->cu.loaded && st->cu.cuCtxSetCurrent && st->cu.ctx &&
               st->cu.cuCtxSetCurrent(st->cu.ctx) != CUDA_SUCCESS) {
        snprintf(local_err, sizeof(local_err), "cuCtxSetCurrent failed before split");
    }
    int W = parent->world_size;
    int pr = parent->rank;
    uint8_t *uids = (uint8_t *)malloc((size_t)W * sizeof(ncclUniqueId));
    if (!uids && !local_err[0]) snprintf(local_err, sizeof(local_err), "split uid buffer alloc failed");
    int32_t kv_mine[2] = { local_err[0] ? bad_color : (int32_t)color, (int32_t)key };
    int32_t kv[2 * RT_DIST_MAX_WORLD];
    if (!rt_nccl_host_allgather(st, parent, DT_I32, ncclInt32, 2, kv_mine, kv, errcode, errbuf, errsz)) {
        free(uids);
        return false;
    }
    if (local_err[0]) {
        /* Peers saw color -2 from us and fail below as well; nobody calls ncclCommInitRank. */
        free(uids);
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "%s", local_err);
        return false;
    }
    int members[RT_DIST_MAX_WORLD];
    int nm = 0;
    int bad_peer = -1;
    for (int i = 0; i < W; ++i) {
        if (kv[2 * i] < RT_NCCL_SPLIT_NOCOLOR) bad_peer = i;
        if (color >= 0 && kv[2 * i] == color) {
            /* Insertion sort by (key, parent rank). */
            int pos = nm++;
            while (pos > 0) {
                int prev = members[pos - 1];
                if (kv[2 * prev + 1] < kv[2 * i + 1] ||
                    (kv[2 * prev + 1] == kv[2 * i + 1] && prev < i)) break;
                members[pos] = prev;
                --pos;
            }
            members[pos] = i;
        }
    }
    if (bad_peer >= 0) {
        free(uids);
        strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
        snprintf(errbuf, errsz, "parent rank %d rejected DIST_SPLIT (bad argument or local failure)", bad_peer);
        return false;
    }
    int sub_rank = -1;
    for (int i = 0; i < nm; ++i) {
        if (members[i] == pr) sub_rank = i;
    }
    if (color >= 0 && sub_rank < 0) {
        free(uids);
        rt_nccl_abort_comm(parent);
        strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
        snprintf(errbuf, errsz, "split exchange lost this rank's color");
        return false;
    }
    bool leader = (color >= 0 && sub_rank == 0);
    ncclUniqueId my_uid;
    memset(&my_uid, 0, sizeof(my_uid));
    if (leader && g_nccl.ncclGetUniqueId(&my_uid) != ncclSuccess) {
        /* Contribute a zero uid; the members of this sub-group detect it and fail together. */
        memset(&my_uid, 0, sizeof(my_uid));
    }
    if (!rt_nccl_host_allgather(st, parent, DT_U8, ncclUint8, RT_NCCL_UID_BYTES, &my_uid, uids,
                                errcode, errbuf, errsz)) {
        free(uids);
        return false;
    }
    if (color < 0) {
        free(uids);
        return true;
    }
    ncclUniqueId uid;
    memcpy(&uid, uids + (size_t)members[0] * sizeof(ncclUniqueId), sizeof(uid));
    free(uids);
    int32_t ready = 1;
    char nr_code[32] = {0}, nr_msg[160] = {0};
    static const ncclUniqueId zero_uid;
    if (memcmp(&uid, &zero_uid, sizeof(uid)) == 0) {
        ready = 0;
        strcpy(nr_code, "ERR_DIST_NCCL");
        snprintf(nr_msg, sizeof(nr_msg), "sub-group leader (parent rank %d) failed ncclGetUniqueId", members[0]);
    } else if (rt_dist_fault_take(RT_DIST_FAULT_UID_DROP, pr)) {
        ready = 0;
        memset(&uid, 0, sizeof(uid));
        strcpy(nr_code, "ERR_DIST_FAULT_INJECTED");
        snprintf(nr_msg, sizeof(nr_msg), "fault injected (uid_drop): parent rank %d dropped its sub-group uid", pr);
    }
    int32_t readies[RT_DIST_MAX_WORLD];
    if (!rt_nccl_host_allgather(st, parent, DT_I32, ncclInt32, 1, &ready, readies, errcode, errbuf, errsz)) {
        return false;
    }
    int not_ready = -1;
    for (int i = 0; i < W; ++i) {
        if (!readies[i]) { not_ready = i; break; }
    }
    if (not_ready >= 0) {
        if (nr_code[0]) {
            strcpy(errcode, nr_code);
            snprintf(errbuf, errsz, "%s", nr_msg);
        } else {
            strcpy(errcode, "ERR_DIST_PEER_REJECTED");
            snprintf(errbuf, errsz, "parent rank %d did not confirm its sub-group uid; DIST_SPLIT aborted cleanly", not_ready);
        }
        return false;
    }
    if (rt_dist_fault_take(RT_DIST_FAULT_GO_SKIP, pr)) {
        strcpy(errcode, "ERR_DIST_FAULT_INJECTED");
        snprintf(errbuf, errsz, "fault injected (go_skip): parent rank %d skipped split ncclCommInitRank", pr);
        return false;
    }
    ncclComm_t comm = NULL;
    if (g_nccl.ncclCommInitRank(&comm, nm, uid, sub_rank) != ncclSuccess || !comm) {
        /* A failed init can still hand back a partially built communicator. */
        if (comm) {
            rt_nccl_p2p_resolve(st);
            if (g_nccl_p2p.ncclCommAbort) (void)g_nccl_p2p.ncclCommAbort(comm);
            else if (g_nccl.ncclCommDestroy) (void)g_nccl.ncclCommDestroy(comm);
        }
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "split ncclCommInitRank(%d ranks, sub-rank %d) failed", nm, sub_rank);
        return false;
    }
    RtDistGroup *pg = &g_dist_groups[new_id];
    memset(pg, 0, sizeof(*pg));
    pg->owner = g_rt_reg_owner;
    pg->pg_id = new_id;
    pg->rank = sub_rank;
    pg->world_size = nm;
    pg->timeout_ms = parent->timeout_ms;
    pg->is_nccl = true;
    pg->send_fd = -1;
    pg->recv_fd = -1;
    pg->nccl_comm = comm;
    memcpy(pg->auth_token, parent->auth_token, sizeof(pg->auth_token));
    if (!rt_nccl_preconnect(st, pg, errcode, errbuf, errsz)) {
        rt_nccl_abort_comm(pg);
        return false;
    }
    pg->active = true;
    *out_rank = sub_rank;
    *out_world = nm;
    return true;
}

/* -------------------------------------------------------------------------
 * Direct NVLink/PCIe P2P One-Shot Small-Message AllReduce Runtime
 * ------------------------------------------------------------------------- */

static bool rt_p2p_ar_ensure_mod(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    if (g_nccl_p2p.p2p_mod) return true;
    if (!st || !st->is_cuda || !st->cu.loaded || !st->cu.cuModuleLoadDataEx || !st->cu.cuModuleGetFunction) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "CUDA module API unavailable for P2P AllReduce");
        return false;
    }
    CUmodule mod = NULL;
    CUresult r = st->cu.cuModuleLoadDataEx(&mod, RT_CUDA_P2P_AR_PTX, 0, NULL, NULL);
    if (r != CUDA_SUCCESS || !mod) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to load P2P AllReduce PTX module: %d", (int)r);
        return false;
    }
    bool ok = true;
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_f32_w2_v4, mod, "alien_p2p_ar_f32_w2_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_f32_w4_v4, mod, "alien_p2p_ar_f32_w4_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_bf16_w2_v4, mod, "alien_p2p_ar_bf16_w2_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_bf16_w4_v4, mod, "alien_p2p_ar_bf16_w4_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_f32_generic, mod, "alien_p2p_ar_f32_generic") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_bf16_generic, mod, "alien_p2p_ar_bf16_generic") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_shm_f32_w4_v4, mod, "alien_p2p_ar_shm_f32_w4_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_shm_bf16_w4_v4, mod, "alien_p2p_ar_shm_bf16_w4_v4") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_shm_f32_generic, mod, "alien_p2p_ar_shm_f32_generic") == CUDA_SUCCESS);
    ok = ok && (st->cu.cuModuleGetFunction(&g_nccl_p2p.fn_shm_bf16_generic, mod, "alien_p2p_ar_shm_bf16_generic") == CUDA_SUCCESS);
    if (!ok) {
        if (st->cu.cuModuleUnload) (void)st->cu.cuModuleUnload(mod);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to resolve P2P AllReduce PTX entrypoints");
        return false;
    }
    g_nccl_p2p.p2p_mod = mod;
    return true;
}

static bool rt_p2p_ar_ensure_ctrl(RtState *st, int pg_id) {
    if (pg_id < 0 || pg_id >= RT_MAX_DIST_GROUPS) return false;
    if (g_nccl_p2p.ctrl_host[pg_id] && g_nccl_p2p.ctrl_dev[pg_id] && g_nccl_p2p.dev_gen[pg_id]) return true;
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuMemHostAlloc || !g_nccl_p2p.cuMemHostGetDevicePointer || !g_nccl_p2p.cuMemFreeHost ||
        !st || !st->cu.cuMemAlloc_v2 || !st->cu.cuMemFree_v2 || !st->cu.cuMemsetD32Async) {
        return false;
    }
    void *hp = NULL;
    CUdeviceptr dp = 0, dg = 0;
    if (g_nccl_p2p.cuMemHostAlloc(&hp, 64u, RT_CU_MEMHOSTREGISTER_DEVICEMAP) != CUDA_SUCCESS || !hp) {
        return false;
    }
    memset(hp, 0, 64u);
    if (g_nccl_p2p.cuMemHostGetDevicePointer(&dp, hp, 0u) != CUDA_SUCCESS || !dp ||
        st->cu.cuMemAlloc_v2(&dg, 64u) != CUDA_SUCCESS || !dg) {
        if (dg) (void)st->cu.cuMemFree_v2(dg);
        (void)g_nccl_p2p.cuMemFreeHost(hp);
        return false;
    }
    (void)st->cu.cuMemsetD32Async(dg, 0u, 16u, st->cu.stream);
    g_nccl_p2p.ctrl_host[pg_id] = (uint32_t *)hp;
    g_nccl_p2p.ctrl_dev[pg_id] = dp;
    g_nccl_p2p.dev_gen[pg_id] = dg;
    return true;
}

static void rt_p2p_ar_signal_abort(int pg_id) {
    if (pg_id >= 0 && pg_id < RT_MAX_DIST_GROUPS && g_nccl_p2p.ctrl_host[pg_id]) {
        __atomic_store_n(&g_nccl_p2p.ctrl_host[pg_id][0], 0u, __ATOMIC_RELEASE);
    }
}

static void rt_p2p_ar_clear_ctrl(int pg_id) {
    if (pg_id >= 0 && pg_id < RT_MAX_DIST_GROUPS && g_nccl_p2p.ctrl_host[pg_id]) {
        __atomic_store_n(&g_nccl_p2p.ctrl_host[pg_id][1], 0u, __ATOMIC_RELEASE);
        __atomic_store_n(&g_nccl_p2p.ctrl_host[pg_id][2], 0u, __ATOMIC_RELEASE);
    }
}

static void rt_p2p_ar_on_stream_free(CUstream stream) {
    if (!stream) return;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_dist_groups[i].p2p_last_stream == stream && !rt_dist_group_foreign(i)) {
            g_dist_groups[i].p2p_last_stream = NULL;
            g_dist_groups[i].p2p_has_last_stream = false;
        }
    }
}

static void rt_p2p_ar_on_stream_sync(CUstream stream) {
    /* rt_streams_sync_handle treats NULL (legacy stream 0) as a no-op; never clear stream-0 P2P tracking here. */
    if (!stream) return;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_dist_groups[i].p2p_last_stream == stream && !rt_dist_group_foreign(i)) {
            g_dist_groups[i].p2p_last_stream = NULL;
            g_dist_groups[i].p2p_has_last_stream = false;
        }
    }
}

/* Ensures any prior eager P2P AllReduce on a different stream completes before a graph replay on stream. */
static bool rt_p2p_ar_order_before_graph(RtState *st, CUstream stream, char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded || st->cu.is_capturing) return true;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        RtDistGroup *pg = &g_dist_groups[i];
        if (!pg->active || !pg->p2p_ar_ready || rt_dist_group_foreign(i)) continue;
        if (pg->p2p_has_last_stream && pg->p2p_last_stream != stream) {
            CUresult (*wait_fn)(CUstream, CUevent, unsigned int) =
                st->cu.cuStreamWaitEvent ? st->cu.cuStreamWaitEvent : g_nccl_p2p.cuStreamWaitEvent;
            if (!pg->p2p_order_ev || !st->cu.cuEventRecord || !wait_fn) {
                strcpy(errcode, "ERR_NO_CUDA");
                snprintf(errbuf, errsz, "CUDA event wait unavailable to order prior P2P stream");
                return false;
            }
            if (st->cu.cuEventRecord(pg->p2p_order_ev, pg->p2p_last_stream) != CUDA_SUCCESS ||
                wait_fn(stream, pg->p2p_order_ev, 0u) != CUDA_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "failed to order prior P2P stream before CUDA Graph replay");
                return false;
            }
        }
        pg->p2p_last_stream = stream;
        pg->p2p_has_last_stream = true;
    }
    return true;
}

/* Scans all P2P control blocks for GPU watchdog timeout or stale CUDA Graph replay so
 * CGRAPH_RUN/CGRAPH_RUN_MANY/SYNC/STREAM_SYNC never return silent OK after an abort or stale replay. */
static bool rt_p2p_ar_check_poison(RtState *st, char *errcode, char *errbuf, size_t errsz) {
    (void)st;
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        uint32_t *ch = g_nccl_p2p.ctrl_host[i];
        if (!ch || rt_dist_group_foreign(i)) continue; /* another in-process context's group */
        if (__atomic_load_n(&ch[1], __ATOMIC_ACQUIRE) != 0u) {
            if (g_dist_groups[i].active) rt_nccl_abort_comm(&g_dist_groups[i]);
            if (errcode) strcpy(errcode, "ERR_DIST_TIMEOUT");
            if (errbuf && errsz > 0) {
                snprintf(errbuf, errsz, "P2P one-shot AllReduce GPU watchdog timed out on pg %d (peer absent or stalled)", i);
            }
            return false;
        }
    }
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        uint32_t *ch = g_nccl_p2p.ctrl_host[i];
        if (!ch || rt_dist_group_foreign(i)) continue;
        if (__atomic_load_n(&ch[2], __ATOMIC_ACQUIRE) != 0u) {
            if (errcode) strcpy(errcode, "ERR_DIST_INVALID");
            if (errbuf && errsz > 0) {
                snprintf(errbuf, errsz, "stale CUDA Graph replay rejected after P2P arena teardown on pg %d", i);
            }
            return false;
        }
    }
    return true;
}

static bool rt_p2p_ar_check_ctrl_error(RtDistGroup *pg, char *errcode, char *errbuf, size_t errsz) {
    if (!pg || pg->pg_id < 0 || pg->pg_id >= RT_MAX_DIST_GROUPS) return true;
    uint32_t *ch = g_nccl_p2p.ctrl_host[pg->pg_id];
    if (!ch) return true;
    if (__atomic_load_n(&ch[1], __ATOMIC_ACQUIRE) != 0u) {
        rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_TIMEOUT");
        snprintf(errbuf, errsz, "P2P one-shot AllReduce GPU watchdog timed out (peer absent or stalled)");
        return false;
    }
    if (__atomic_load_n(&ch[2], __ATOMIC_ACQUIRE) != 0u) {
        strcpy(errcode, "ERR_DIST_INVALID");
        snprintf(errbuf, errsz, "stale CUDA Graph replay detected on pg %d", pg->pg_id);
        return false;
    }
    return true;
}

static void rt_p2p_ar_unload_mod(RtState *st) {
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        if (g_nccl_p2p.dev_gen[i]) {
            if (st && st->is_cuda && st->cu.loaded && !st->poisoned && st->cu.cuMemFree_v2) {
                (void)st->cu.cuMemFree_v2(g_nccl_p2p.dev_gen[i]);
            }
            g_nccl_p2p.dev_gen[i] = 0;
        }
        if (g_nccl_p2p.ctrl_host[i]) {
            __atomic_store_n(&g_nccl_p2p.ctrl_host[i][0], 0u, __ATOMIC_RELEASE);
            if (st && st->is_cuda && st->cu.loaded && !st->poisoned && g_nccl_p2p.cuMemFreeHost) {
                (void)g_nccl_p2p.cuMemFreeHost(g_nccl_p2p.ctrl_host[i]);
            }
            g_nccl_p2p.ctrl_host[i] = NULL;
            g_nccl_p2p.ctrl_dev[i] = 0;
        }
    }
    if (g_nccl_p2p.p2p_mod) {
        if (st && st->is_cuda && st->cu.loaded && !st->poisoned && st->cu.cuModuleUnload) {
            (void)st->cu.cuModuleUnload(g_nccl_p2p.p2p_mod);
        }
        g_nccl_p2p.p2p_mod = NULL;
    }
    g_nccl_p2p.fn_f32_w2_v4 = NULL;
    g_nccl_p2p.fn_f32_w4_v4 = NULL;
    g_nccl_p2p.fn_bf16_w2_v4 = NULL;
    g_nccl_p2p.fn_bf16_w4_v4 = NULL;
    g_nccl_p2p.fn_f32_generic = NULL;
    g_nccl_p2p.fn_bf16_generic = NULL;
    g_nccl_p2p.fn_shm_f32_w4_v4 = NULL;
    g_nccl_p2p.fn_shm_bf16_w4_v4 = NULL;
    g_nccl_p2p.fn_shm_f32_generic = NULL;
    g_nccl_p2p.fn_shm_bf16_generic = NULL;
    if (g_nccl_p2p.bf16_cast_mod) {
        if (st && st->is_cuda && st->cu.loaded && !st->poisoned && st->cu.cuModuleUnload) {
            (void)st->cu.cuModuleUnload(g_nccl_p2p.bf16_cast_mod);
        }
        g_nccl_p2p.bf16_cast_mod = NULL;
    }
    g_nccl_p2p.fn_f32_to_bf16 = NULL;
    g_nccl_p2p.fn_bf16_to_f32 = NULL;
}

static void rt_cuda_streams_sync_comm(RtState *st);

/* Bounded stream drain that honors timeout_ms and signals the GPU-visible P2P abort flag on expiry. */
static bool rt_p2p_ar_drain_stream_bounded(RtState *st, RtDistGroup *pg, CUstream stream, int64_t timeout_ms,
                                           char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded || st->poisoned || st->cu.is_capturing) return true;
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery) {
        if (st->cu.cuStreamSynchronize && st->cu.cuStreamSynchronize(stream) != CUDA_SUCCESS) {
            st->poisoned = true;
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "CUDA stream sync failed during P2P teardown");
            return false;
        }
        return true;
    }
    int64_t started = dist_now_ms();
    for (uint64_t it = 0;; ++it) {
        CUresult q = g_nccl_p2p.cuStreamQuery(stream);
        if (q == CUDA_SUCCESS) return true;
        if (q != RT_CUDA_ERROR_NOT_READY) {
            st->poisoned = true;
            strcpy(errcode, "ERR_SESSION_POISONED");
            snprintf(errbuf, errsz, "CUDA stream fault (%d) during P2P drain", (int)q);
            return false;
        }
        if (timeout_ms > 0 && dist_now_ms() - started >= timeout_ms) {
            rt_p2p_ar_signal_abort(pg ? pg->pg_id : -1);
            int64_t ab_start = dist_now_ms();
            for (;;) {
                CUresult aq = g_nccl_p2p.cuStreamQuery(stream);
                if (aq == CUDA_SUCCESS) break;
                if (aq != RT_CUDA_ERROR_NOT_READY || dist_now_ms() - ab_start >= 5000) {
                    st->poisoned = true;
                    break;
                }
                struct timespec sl = { 0, 100000L };
                nanosleep(&sl, NULL);
            }
            if (pg) rt_nccl_abort_comm(pg);
            strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            snprintf(errbuf, errsz, "P2P AllReduce drain timed out after %" PRId64 " ms", dist_now_ms() - started);
            return false;
        }
        if (it > 1024) {
            struct timespec sl = { 0, 50000L };
            nanosleep(&sl, NULL);
        }
    }
}

/* Releases IPC handles / zero-copy SHM mapping and local symmetric arena of pg after draining work. */
static void rt_p2p_ar_teardown(RtState *st, RtDistGroup *pg) {
    if (!pg) return;
    /* Invalidate arena generation first so any stale CUDA Graph replay fails closed immediately. */
    rt_p2p_ar_signal_abort(pg->pg_id);
    bool had_any = pg->p2p_ar_ready || pg->p2p_self_ptr != 0 || pg->p2p_shm_host != NULL;
    for (int i = 0; !had_any && i < RT_P2P_AR_MAX_WORLD; ++i) {
        if (pg->p2p_peer_ptrs[i] != 0) had_any = true;
    }
    if (!had_any) return;
    if (st && st->is_cuda && st->cu.loaded && !st->poisoned && !st->cu.is_capturing) {
        char ec[64] = {0}, eb[256] = {0};
        int64_t tmo = rt_nccl_timeout_override((pg->timeout_ms > 0) ? (int64_t)pg->timeout_ms : 5000);
        if (tmo <= 0 || tmo > 5000) tmo = 5000;
        if (pg->p2p_has_last_stream && pg->p2p_last_stream != st->cu.stream) {
            (void)rt_p2p_ar_drain_stream_bounded(st, pg, pg->p2p_last_stream, tmo, ec, eb, sizeof(eb));
        }
        (void)rt_p2p_ar_drain_stream_bounded(st, pg, st->cu.stream, tmo, ec, eb, sizeof(eb));
        if (!st->poisoned && g_nccl_p2p.dev_gen[pg->pg_id] && st->cu.cuMemsetD32Async) {
            (void)st->cu.cuMemsetD32Async(g_nccl_p2p.dev_gen[pg->pg_id], 0u, 1u, st->cu.stream);
            (void)rt_cuda_sync(st);
        }
    }
    if (pg->p2p_order_ev && st && st->is_cuda && st->cu.loaded && !st->poisoned && st->cu.cuEventDestroy_v2) {
        (void)st->cu.cuEventDestroy_v2(pg->p2p_order_ev);
    }
    pg->p2p_order_ev = NULL;
    pg->p2p_last_stream = NULL;
    pg->p2p_has_last_stream = false;
    if (pg->p2p_is_shm) {
        if (pg->p2p_shm_host) {
            if (st && st->is_cuda && st->cu.loaded && !st->poisoned && g_nccl_p2p.cuMemHostUnregister) {
                (void)g_nccl_p2p.cuMemHostUnregister(pg->p2p_shm_host);
            }
            if (pg->p2p_shm_bytes > 0) (void)munmap(pg->p2p_shm_host, pg->p2p_shm_bytes);
            pg->p2p_shm_host = NULL;
            pg->p2p_shm_bytes = 0;
        }
    } else if (st && st->is_cuda && st->cu.loaded && !st->poisoned) {
        for (int i = 0; i < RT_P2P_AR_MAX_WORLD; ++i) {
            if (i != pg->rank && pg->p2p_peer_ptrs[i] != 0 && g_nccl_p2p.cuIpcCloseMemHandle) {
                (void)g_nccl_p2p.cuIpcCloseMemHandle(pg->p2p_peer_ptrs[i]);
            }
        }
        if (pg->p2p_self_ptr != 0 && st->cu.cuMemFree_v2) {
            (void)st->cu.cuMemFree_v2(pg->p2p_self_ptr);
        }
    }
    pg->p2p_ar_ready = false;
    pg->p2p_is_shm = false;
    pg->p2p_gen = 0;
    pg->p2p_max_bytes = 0;
    pg->p2p_slot_stride = 0;
    pg->p2p_cta_stride = 0;
    pg->p2p_self_ptr = 0;
    memset(pg->p2p_peer_ptrs, 0, sizeof(pg->p2p_peer_ptrs));
}

/* Unified bounded drain + peer barrier + generation invalidation + arena teardown for
 * DIST_P2P_AR_FREE, DIST_DESTROY, and rt_dist_cleanup_all. */
static bool rt_p2p_ar_free_group(RtState *st, RtDistGroup *pg, bool do_barrier, int64_t barrier_cap_ms,
                                 char *errcode, char *errbuf, size_t errsz) {
    if (!pg) return true;
    bool ok = true;
    if (pg->p2p_ar_ready && st && st->is_cuda && st->cu.loaded && !st->poisoned && !st->cu.is_capturing) {
        int64_t tmo = rt_nccl_timeout_override((pg->timeout_ms > 0) ? (int64_t)pg->timeout_ms : 5000);
        if (barrier_cap_ms > 0 && (tmo <= 0 || tmo > barrier_cap_ms)) tmo = barrier_cap_ms;
        if (pg->p2p_has_last_stream && pg->p2p_last_stream != st->cu.stream) {
            if (!rt_p2p_ar_drain_stream_bounded(st, pg, pg->p2p_last_stream, tmo, errcode, errbuf, errsz)) {
                ok = false;
            }
        }
        if (ok && !rt_p2p_ar_drain_stream_bounded(st, pg, st->cu.stream, tmo, errcode, errbuf, errsz)) {
            ok = false;
        }
        if (ok && !rt_p2p_ar_check_ctrl_error(pg, errcode, errbuf, errsz)) {
            ok = false;
        }
        if (ok && !st->poisoned) rt_cuda_streams_sync_comm(st);
        if (ok && do_barrier && pg->is_nccl && pg->nccl_comm && !pg->aborted &&
            !st->poisoned && pg->world_size >= 2) {
            int saved_tmo = pg->timeout_ms;
            if (barrier_cap_ms > 0 && (pg->timeout_ms <= 0 || pg->timeout_ms > (int)barrier_cap_ms)) {
                pg->timeout_ms = (int)barrier_cap_ms;
            }
            int32_t done_v = 1;
            int32_t all_done[RT_DIST_MAX_WORLD];
            if (!rt_nccl_host_allgather(st, pg, DT_I32, ncclInt32, 1, &done_v, all_done,
                                        errcode, errbuf, errsz)) {
                ok = false;
            }
            pg->timeout_ms = saved_tmo;
        }
    }
    rt_p2p_ar_teardown(st, pg);
    return ok;
}

/* Collective initialization of Zero-Copy Host-SHM (DDIO) arena for W >= 3 PCIe PHB topologies.
 * Returns false only on fatal collective transport failure; sets *out_enabled=true on success. */
static bool rt_p2p_ar_try_init_shm(RtState *st, RtDistGroup *pg, size_t req_max_bytes,
                                   size_t cta_stride, size_t sender_stride, size_t total_bytes,
                                   bool *out_enabled, char *errcode, char *errbuf, size_t errsz) {
    *out_enabled = false;
    if (!g_nccl_p2p.cuMemHostRegister || !g_nccl_p2p.cuMemHostGetDevicePointer ||
        !g_nccl_p2p.cuMemHostUnregister) {
        return true;
    }
    int W = pg->world_size;
    int r = pg->rank;
    size_t shm_bytes = (total_bytes + 4095u) & ~(size_t)4095u;
    typedef struct {
        int32_t ok;
        char path[64];
    } ShmNameRec;
    ShmNameRec mine;
    memset(&mine, 0, sizeof(mine));
    if (r == 0) {
        uint64_t rnd = 0;
        if (getentropy(&rnd, sizeof(rnd)) != 0) rnd = (uint64_t)dist_now_ms() ^ ((uint64_t)getpid() << 16);
        snprintf(mine.path, sizeof(mine.path), "/dev/shm/aln_p2p_%d_%d_%016" PRIx64,
                 (int)getpid(), pg->pg_id, rnd);
        int fd = open(mine.path, O_CREAT | O_EXCL | O_RDWR | O_NOFOLLOW | O_CLOEXEC, 0600);
        if (fd >= 0) {
            if (ftruncate(fd, (off_t)shm_bytes) == 0) {
                mine.ok = 1;
            } else {
                (void)unlink(mine.path);
            }
            close(fd);
        }
    }
    ShmNameRec all_names[RT_P2P_AR_MAX_WORLD];
    memset(all_names, 0, sizeof(all_names));
    if (!rt_nccl_host_allgather(st, pg, DT_U8, ncclUint8, (int64_t)sizeof(ShmNameRec),
                                &mine, all_names, errcode, errbuf, errsz)) {
        if (r == 0 && mine.ok) (void)unlink(mine.path);
        return false;
    }
    if (!all_names[0].ok || all_names[0].path[0] == '\0') {
        if (r == 0 && mine.ok) (void)unlink(mine.path);
        return true;
    }
    all_names[0].path[sizeof(all_names[0].path) - 1] = '\0';

    void *host_p = NULL;
    CUdeviceptr dev_p = 0;
    bool host_reg = false;
    int32_t map_ok = 0;
    int fd = open(all_names[0].path, O_RDWR | O_NOFOLLOW | O_CLOEXEC | O_NONBLOCK);
    if (fd >= 0) {
        struct stat sb;
        void *mp = MAP_FAILED;
        if (fstat(fd, &sb) == 0 && S_ISREG(sb.st_mode) && sb.st_uid == geteuid() &&
            (sb.st_mode & 0077) == 0 && sb.st_size >= 0 && (size_t)sb.st_size >= shm_bytes) {
            mp = mmap(NULL, shm_bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        }
        close(fd);
        if (mp != MAP_FAILED && mp != NULL) {
            host_p = mp;
            if (g_nccl_p2p.cuMemHostRegister(host_p, shm_bytes, RT_CU_MEMHOSTREGISTER_DEVICEMAP) == CUDA_SUCCESS) {
                host_reg = true;
                if (g_nccl_p2p.cuMemHostGetDevicePointer(&dev_p, host_p, 0u) == CUDA_SUCCESS && dev_p != 0) {
                    map_ok = 1;
                }
            }
        }
    }
    int32_t all_map[RT_DIST_MAX_WORLD];
    memset(all_map, 0, sizeof(all_map));
    if (!rt_nccl_host_allgather(st, pg, DT_I32, ncclInt32, 1, &map_ok, all_map, errcode, errbuf, errsz)) {
        if (r == 0) (void)unlink(all_names[0].path);
        if (host_reg && !st->poisoned) (void)g_nccl_p2p.cuMemHostUnregister(host_p);
        if (host_p) (void)munmap(host_p, shm_bytes);
        return false;
    }
    /* Every rank has now mmap'd the file (or failed): unlink immediately so zero stale files remain. */
    if (r == 0) (void)unlink(all_names[0].path);

    bool ready = true;
    for (int p = 0; p < W; ++p) {
        if (!all_map[p]) ready = false;
    }
    if (!ready) {
        if (host_reg && !st->poisoned) (void)g_nccl_p2p.cuMemHostUnregister(host_p);
        if (host_p) (void)munmap(host_p, shm_bytes);
        return true;
    }

    pg->p2p_ar_ready = true;
    pg->p2p_is_shm = true;
    pg->p2p_max_bytes = req_max_bytes;
    pg->p2p_slot_stride = sender_stride;
    pg->p2p_cta_stride = cta_stride;
    pg->p2p_self_ptr = dev_p;
    pg->p2p_peer_ptrs[0] = dev_p;
    pg->p2p_shm_host = host_p;
    pg->p2p_shm_bytes = shm_bytes;
    *out_enabled = true;
    return true;
}

static void rt_p2p_ar_activate_ctrl(RtState *st, RtDistGroup *pg) {
    uint32_t gen = ++g_nccl_p2p.next_gen;
    if (gen == 0u) gen = ++g_nccl_p2p.next_gen;
    pg->p2p_gen = gen;
    pg->p2p_last_stream = NULL;
    pg->p2p_has_last_stream = false;
    if (!pg->p2p_order_ev && st && st->is_cuda && st->cu.loaded && !st->poisoned && st->cu.cuEventCreate) {
        (void)st->cu.cuEventCreate(&pg->p2p_order_ev, 2u /* CU_EVENT_DISABLE_TIMING */);
    }
    uint32_t *ch = g_nccl_p2p.ctrl_host[pg->pg_id];
    if (ch) {
        __atomic_store_n(&ch[1], 0u, __ATOMIC_RELAXED);
        __atomic_store_n(&ch[2], 0u, __ATOMIC_RELAXED);
        __atomic_store_n(&ch[0], gen, __ATOMIC_RELEASE);
    }
    if (st && st->is_cuda && st->cu.loaded && !st->poisoned &&
        g_nccl_p2p.dev_gen[pg->pg_id] && st->cu.cuMemsetD32Async) {
        (void)st->cu.cuMemsetD32Async(g_nccl_p2p.dev_gen[pg->pg_id], gen, 1u, st->cu.stream);
        (void)rt_cuda_sync(st);
    }
}

/* Collective initialization of the symmetric CUDA IPC P2P AllReduce arena over pg.
 * Agrees readiness, max_bytes, and transport across all ranks; fails closed on mismatches.
 * Gracefully falls back to NCCL (p2p=0) on single-GPU, non-CUDA, mock, or non-P2P topologies. */
static bool rt_p2p_ar_init(RtState *st, int pg_id, size_t req_max_bytes,
                           char *payload, size_t payload_sz,
                           char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    int W = pg->world_size;
    int r = pg->rank;
    if (!pg->is_nccl || !pg->nccl_comm || !st || !st->is_cuda || !st->cu.loaded || st->cu.is_mock ||
        W < 2 || W > RT_P2P_AR_MAX_WORLD) {
        snprintf(payload, payload_sz, "p2p=0 world=%d max_bytes=0 fallback=%s",
                 W, pg->is_nccl ? "nccl" : "tcp");
        return true;
    }
    rt_nccl_p2p_resolve(st);
    if (req_max_bytes == 0) req_max_bytes = RT_P2P_AR_DEFAULT_BYTES;
    if (req_max_bytes < RT_P2P_AR_MIN_BYTES) req_max_bytes = RT_P2P_AR_MIN_BYTES;
    if (req_max_bytes > RT_P2P_AR_HARD_MAX_BYTES) req_max_bytes = RT_P2P_AR_HARD_MAX_BYTES;
    req_max_bytes = (req_max_bytes + 255u) & ~(size_t)255u;

    int64_t api_ok = (g_nccl_p2p.cuDeviceCanAccessPeer && g_nccl_p2p.cuIpcGetMemHandle &&
                      g_nccl_p2p.cuIpcOpenMemHandle && g_nccl_p2p.cuIpcCloseMemHandle &&
                      st->cu.cuDeviceGet && st->cu.cuMemAlloc_v2 && st->cu.cuMemFree_v2 &&
                      st->cu.cuMemsetD32Async && rt_p2p_ar_ensure_ctrl(st, pg_id)) ? 1 : 0;

    /* Step 1: Collective agreement on (api_ok, req_max_bytes, device_id, already_ready) across all ranks.
     * Mismatched readiness or max_bytes fails closed collectively instead of deadlocking. */
    int64_t agree_mine[4] = { api_ok, (int64_t)req_max_bytes, (int64_t)st->device_id, pg->p2p_ar_ready ? 1 : 0 };
    int64_t agree_all[4 * RT_DIST_MAX_WORLD];
    memset(agree_all, 0, sizeof(agree_all));
    if (!rt_nccl_host_allgather(st, pg, DT_I64, ncclInt64, 4, agree_mine, agree_all, errcode, errbuf, errsz)) {
        return false;
    }
    bool all_api_ok = true;
    bool all_already_ready = (agree_all[3] != 0);
    int32_t all_devs[RT_DIST_MAX_WORLD];
    memset(all_devs, 0, sizeof(all_devs));
    for (int p = 0; p < W; ++p) {
        if (!agree_all[4 * p]) all_api_ok = false;
        if (agree_all[4 * p + 3] != agree_all[3]) {
            strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
            snprintf(errbuf, errsz, "DIST_P2P_AR_INIT readiness mismatch across ranks (rank 0=%" PRId64 ", rank %d=%" PRId64 ")",
                     agree_all[3], p, agree_all[4 * p + 3]);
            return false;
        }
        if (agree_all[4 * p + 1] != agree_all[1]) {
            strcpy(errcode, "ERR_DIST_SCHEDULE_MISMATCH");
            snprintf(errbuf, errsz, "DIST_P2P_AR_INIT max_bytes mismatch across ranks (rank 0=%" PRId64 ", rank %d=%" PRId64 ")",
                     agree_all[1], p, agree_all[4 * p + 1]);
            return false;
        }
        all_devs[p] = (int32_t)agree_all[4 * p + 2];
    }
    if (all_already_ready) {
        if (!rt_p2p_ar_check_ctrl_error(pg, errcode, errbuf, errsz)) return false;
        snprintf(payload, payload_sz, "p2p=1 mode=%s world=%d max_bytes=%zu ctas=%u",
                 pg->p2p_is_shm ? "shm" : "ipc", pg->world_size, pg->p2p_max_bytes, RT_P2P_AR_CTAS);
        return true;
    }
    if (!all_api_ok) {
        snprintf(payload, payload_sz, "p2p=0 world=%d max_bytes=0 fallback=nccl", W);
        return true;
    }

    size_t cta_stride = ((req_max_bytes / RT_P2P_AR_CTAS) + 255u) & ~(size_t)255u;
    size_t sender_stride = (size_t)RT_P2P_AR_CTAS * cta_stride;
    size_t total_bytes = (size_t)RT_P2P_AR_HDR_BYTES + 2u * (size_t)W * sender_stride;

    int32_t local_ok = 1;
    int32_t local_nvlink = 1;
    CUdevice self_cu = 0;
    if (st->cu.cuDeviceGet(&self_cu, st->device_id) != CUDA_SUCCESS) local_ok = 0;
    for (int p = 0; local_ok && p < W; ++p) {
        if (p == r) continue;
        if (all_devs[p] == st->device_id) { local_ok = 0; break; }
        CUdevice peer_cu = 0;
        int can = 0;
        if (st->cu.cuDeviceGet(&peer_cu, all_devs[p]) != CUDA_SUCCESS ||
            g_nccl_p2p.cuDeviceCanAccessPeer(&can, self_cu, peer_cu) != CUDA_SUCCESS || !can) {
            local_ok = 0;
        } else if (g_nccl_p2p.cuDeviceGetP2PAttribute) {
            int nat = 0;
            if (g_nccl_p2p.cuDeviceGetP2PAttribute(&nat, RT_CU_P2P_ATTR_NATIVE_ATOMIC, self_cu, peer_cu) != CUDA_SUCCESS || !nat) {
                local_nvlink = 0;
            }
        } else {
            local_nvlink = 0;
        }
    }
    if (local_ok && !rt_p2p_ar_ensure_mod(st, errcode, errbuf, errsz)) {
        local_ok = 0;
    }

    /* On PCIe PHB topologies (native_atomic == 0) with W >= 3 GPUs, all-to-all GPU->GPU PCIe
     * P2P saturates the CPU root complex; Zero-Copy Host-Pinned SHM (DEVICEMAP/DDIO) gives every
     * GPU full PCIe x16 bandwidth to L3/DRAM with a single write per rank instead of W-1. */
    int32_t topo_mine[2] = { local_ok, local_nvlink };
    int32_t topo_all[2 * RT_DIST_MAX_WORLD];
    memset(topo_all, 0, sizeof(topo_all));
    if (!rt_nccl_host_allgather(st, pg, DT_I32, ncclInt32, 2, topo_mine, topo_all, errcode, errbuf, errsz)) {
        return false;
    }
    bool all_topo_ok = true;
    bool all_nvlink = true;
    for (int p = 0; p < W; ++p) {
        if (!topo_all[2 * p]) all_topo_ok = false;
        if (!topo_all[2 * p + 1]) all_nvlink = false;
    }
    if (all_topo_ok && !all_nvlink && W >= 3) {
        bool shm_ok = false;
        if (!rt_p2p_ar_try_init_shm(st, pg, req_max_bytes, cta_stride, sender_stride, total_bytes,
                                    &shm_ok, errcode, errbuf, errsz)) {
            return false;
        }
        if (shm_ok) {
            rt_p2p_ar_activate_ctrl(st, pg);
            snprintf(payload, payload_sz, "p2p=1 mode=shm world=%d max_bytes=%zu ctas=%u",
                     W, pg->p2p_max_bytes, RT_P2P_AR_CTAS);
            return true;
        }
    }

    CUdeviceptr self_ptr = 0;
    RtCUipcMemHandle my_ipc;
    memset(&my_ipc, 0, sizeof(my_ipc));
    if (local_ok) {
        if (st->cu.cuMemAlloc_v2(&self_ptr, total_bytes) != CUDA_SUCCESS || !self_ptr) {
            local_ok = 0;
        } else if (st->cu.cuMemsetD32Async(self_ptr, 0u, total_bytes / 4u, st->cu.stream) != CUDA_SUCCESS ||
                   rt_cuda_sync(st) != CUDA_SUCCESS ||
                   g_nccl_p2p.cuIpcGetMemHandle(&my_ipc, self_ptr) != CUDA_SUCCESS) {
            if (!st->poisoned) (void)st->cu.cuMemFree_v2(self_ptr);
            self_ptr = 0;
            local_ok = 0;
        }
    }

    /* Step 2: Gather readiness + IPC handles across all ranks in one collective agreement. */
    typedef struct {
        int32_t ok;
        int32_t pad;
        RtCUipcMemHandle ipc;
    } P2pInitRec;
    P2pInitRec mine;
    memset(&mine, 0, sizeof(mine));
    mine.ok = local_ok;
    mine.ipc = my_ipc;
    P2pInitRec all_rec[RT_P2P_AR_MAX_WORLD];
    memset(all_rec, 0, sizeof(all_rec));
    if (!rt_nccl_host_allgather(st, pg, DT_U8, ncclUint8, (int64_t)sizeof(P2pInitRec),
                                &mine, all_rec, errcode, errbuf, errsz)) {
        if (self_ptr && !st->poisoned) (void)st->cu.cuMemFree_v2(self_ptr);
        return false;
    }
    bool all_ok = true;
    for (int p = 0; p < W; ++p) {
        if (!all_rec[p].ok) all_ok = false;
    }

    CUdeviceptr peers[RT_P2P_AR_MAX_WORLD];
    memset(peers, 0, sizeof(peers));
    int32_t open_ok = all_ok ? 1 : 0;
    if (open_ok) {
        peers[r] = self_ptr;
        for (int p = 0; p < W; ++p) {
            if (p == r) continue;
            if (g_nccl_p2p.cuIpcOpenMemHandle(&peers[p], all_rec[p].ipc,
                                              RT_CU_IPC_MEM_LAZY_ENABLE_PEER_ACCESS) != CUDA_SUCCESS ||
                !peers[p]) {
                open_ok = 0;
                break;
            }
        }
    }

    /* Step 3: Barrier + confirm every rank opened every peer IPC handle before enabling P2P. */
    int32_t all_open[RT_DIST_MAX_WORLD];
    memset(all_open, 0, sizeof(all_open));
    if (!rt_nccl_host_allgather(st, pg, DT_I32, ncclInt32, 1, &open_ok, all_open, errcode, errbuf, errsz)) {
        for (int p = 0; p < W; ++p) {
            if (p != r && peers[p] && !st->poisoned) (void)g_nccl_p2p.cuIpcCloseMemHandle(peers[p]);
        }
        if (self_ptr && !st->poisoned) (void)st->cu.cuMemFree_v2(self_ptr);
        return false;
    }
    bool ready = true;
    for (int p = 0; p < W; ++p) {
        if (!all_open[p]) ready = false;
    }
    if (!ready) {
        for (int p = 0; p < W; ++p) {
            if (p != r && peers[p] && !st->poisoned) (void)g_nccl_p2p.cuIpcCloseMemHandle(peers[p]);
        }
        if (self_ptr && !st->poisoned) (void)st->cu.cuMemFree_v2(self_ptr);
        snprintf(payload, payload_sz, "p2p=0 world=%d max_bytes=0 fallback=nccl", W);
        return true;
    }

    pg->p2p_ar_ready = true;
    pg->p2p_is_shm = false;
    pg->p2p_max_bytes = req_max_bytes;
    pg->p2p_slot_stride = sender_stride;
    pg->p2p_cta_stride = cta_stride;
    pg->p2p_self_ptr = self_ptr;
    for (int p = 0; p < W; ++p) pg->p2p_peer_ptrs[p] = peers[p];
    rt_p2p_ar_activate_ctrl(st, pg);
    snprintf(payload, payload_sz, "p2p=1 mode=ipc world=%d max_bytes=%zu ctas=%u",
             W, pg->p2p_max_bytes, RT_P2P_AR_CTAS);
    return true;
}

/* True iff pg can execute this AllReduce on the direct P2P one-shot PTX fast path. */
static bool rt_p2p_ar_eligible(const RtDistGroup *pg, const RtSlot *in, int red_op) {
    if (!pg || !pg->p2p_ar_ready || !in || !in->is_cuda) return false;
    if (pg->world_size < 2 || pg->world_size > RT_P2P_AR_MAX_WORLD) return false;
    if (in->dtype != DT_F32 && in->dtype != DT_BF16) return false;
    if (red_op < 0 || red_op > 2) return false;
    if (in->nbytes > pg->p2p_max_bytes) return false;
    return true;
}

/* Launches the direct P2P one-shot AllReduce PTX kernel on stream (zero host sync,
 * 100% CUDA Graph capture+replay safe, bounded by device watchdog + mapped abort ctrl). */
static bool rt_p2p_ar_launch_on_stream(RtState *st, RtDistGroup *pg,
                                       const RtSlot *in, RtSlot *out, int red_op, CUstream stream,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (in->numel <= 0) return true;
    if (!rt_p2p_ar_check_ctrl_error(pg, errcode, errbuf, errsz)) return false;
    if (!g_nccl_p2p.p2p_mod && !rt_p2p_ar_ensure_mod(st, errcode, errbuf, errsz)) return false;

    CUdeviceptr in_p = in->dev_ptr;
    CUdeviceptr out_p = out->dev_ptr;
    if (((in_p | out_p) & 15u) != 0u) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "P2P one-shot AllReduce requires 16-byte aligned CUDA device slots");
        return false;
    }
    /* Cross-stream ordering (MEDIUM-B): serialize P2P arena reuse across STREAM_SET switches. */
    if (pg->p2p_has_last_stream && pg->p2p_last_stream != stream) {
        if (st->cu.is_capturing) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "sync prior P2P stream before capturing P2P AllReduce on a different stream");
            return false;
        }
        CUresult (*wait_fn)(CUstream, CUevent, unsigned int) =
            st->cu.cuStreamWaitEvent ? st->cu.cuStreamWaitEvent : g_nccl_p2p.cuStreamWaitEvent;
        if (!pg->p2p_order_ev || !st->cu.cuEventRecord || !wait_fn) {
            strcpy(errcode, "ERR_NO_CUDA");
            snprintf(errbuf, errsz, "CUDA event wait unavailable to serialize cross-stream P2P AllReduce");
            return false;
        }
        if (st->cu.cuEventRecord(pg->p2p_order_ev, pg->p2p_last_stream) != CUDA_SUCCESS ||
            wait_fn(stream, pg->p2p_order_ev, 0u) != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "failed to serialize cross-stream P2P AllReduce");
            return false;
        }
    }
    CUdeviceptr ctrl_p = g_nccl_p2p.ctrl_dev[pg->pg_id];
    CUdeviceptr dgen_p = g_nccl_p2p.dev_gen[pg->pg_id];
    int64_t tmo_ms = rt_nccl_timeout_override((pg->timeout_ms > 0) ? (int64_t)pg->timeout_ms : 5000);
    uint64_t tmo_ns = (tmo_ms > 0) ? (uint64_t)tmo_ms * 1000000ULL : 0ULL;
    uint32_t agen = pg->p2p_gen;
    uint64_t ss = (uint64_t)pg->p2p_slot_stride;
    uint64_t cs = (uint64_t)pg->p2p_cta_stride;
    uint32_t rank = (uint32_t)pg->rank;
    uint32_t world = (uint32_t)pg->world_size;
    /* Adaptive CTA count (1/2/4/8 CTAs): purely rank-invariant from (nbytes, p2p_cta_stride). */
    uint32_t cshift = 3u;
    if (in->nbytes <= pg->p2p_cta_stride && in->nbytes <= 16384u) cshift = 0u;
    else if (in->nbytes <= pg->p2p_cta_stride * 2u && in->nbytes <= 65536u) cshift = 1u;
    else if (in->nbytes <= pg->p2p_cta_stride * 4u && in->nbytes <= 262144u) cshift = 2u;
    unsigned int nctas = 1u << cshift;
    CUresult lr = CUDA_SUCCESS;

    if (pg->p2p_is_shm) {
        CUdeviceptr shm_p = pg->p2p_self_ptr;
        if (red_op == 0 && in->dtype == DT_F32 && (in->numel % 4) == 0 && world == 4u) {
            uint64_t nv = (uint64_t)(in->numel / 4);
            void *params[12] = { &in_p, &out_p, &shm_p, &ss, &cs, &nv, &rank, &cshift, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_shm_f32_w4_v4, nctas, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        } else if (red_op == 0 && in->dtype == DT_BF16 && (in->numel % 8) == 0 && world == 4u) {
            uint64_t nv = (uint64_t)(in->numel / 8);
            void *params[12] = { &in_p, &out_p, &shm_p, &ss, &cs, &nv, &rank, &cshift, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_shm_bf16_w4_v4, nctas, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        } else {
            uint64_t n = (uint64_t)in->numel;
            int32_t op32 = (int32_t)red_op;
            float sc = (red_op == 1) ? (1.0f / (float)world) : 1.0f;
            void *params[14] = { &in_p, &out_p, &shm_p, &ss, &cs, &n, &rank, &world, &op32, &sc,
                                 &ctrl_p, &dgen_p, &tmo_ns, &agen };
            CUfunction fn = (in->dtype == DT_BF16) ? g_nccl_p2p.fn_shm_bf16_generic : g_nccl_p2p.fn_shm_f32_generic;
            lr = st->cu.cuLaunchKernel(fn, RT_P2P_AR_CTAS, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        }
    } else if (red_op == 0 && in->dtype == DT_F32 && (in->numel % 4) == 0 &&
               (world == 2u || world == 4u)) {
        uint64_t nv = (uint64_t)(in->numel / 4);
        CUdeviceptr p0 = pg->p2p_peer_ptrs[0], p1 = pg->p2p_peer_ptrs[1];
        if (world == 2u) {
            void *params[13] = { &in_p, &out_p, &p0, &p1, &ss, &cs, &nv, &rank, &cshift, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_f32_w2_v4, nctas, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        } else {
            CUdeviceptr p2 = pg->p2p_peer_ptrs[2], p3 = pg->p2p_peer_ptrs[3];
            void *params[14] = { &in_p, &out_p, &p0, &p1, &p2, &p3, &ss, &cs, &nv, &rank, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_f32_w4_v4, RT_P2P_AR_CTAS, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        }
    } else if (red_op == 0 && in->dtype == DT_BF16 && (in->numel % 8) == 0 &&
               (world == 2u || world == 4u)) {
        uint64_t nv = (uint64_t)(in->numel / 8);
        CUdeviceptr p0 = pg->p2p_peer_ptrs[0], p1 = pg->p2p_peer_ptrs[1];
        if (world == 2u) {
            void *params[13] = { &in_p, &out_p, &p0, &p1, &ss, &cs, &nv, &rank, &cshift, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_bf16_w2_v4, nctas, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        } else {
            CUdeviceptr p2 = pg->p2p_peer_ptrs[2], p3 = pg->p2p_peer_ptrs[3];
            void *params[14] = { &in_p, &out_p, &p0, &p1, &p2, &p3, &ss, &cs, &nv, &rank, &ctrl_p, &dgen_p, &tmo_ns, &agen };
            lr = st->cu.cuLaunchKernel(g_nccl_p2p.fn_bf16_w4_v4, RT_P2P_AR_CTAS, 1u, 1u,
                                       RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
        }
    } else {
        uint64_t n = (uint64_t)in->numel;
        int32_t op32 = (int32_t)red_op;
        float sc = (red_op == 1) ? (1.0f / (float)world) : 1.0f;
        CUdeviceptr ps[RT_P2P_AR_MAX_WORLD];
        for (int i = 0; i < RT_P2P_AR_MAX_WORLD; ++i) {
            ps[i] = (i < pg->world_size) ? pg->p2p_peer_ptrs[i] : 0;
        }
        void *params[21] = {
            &in_p, &out_p,
            &ps[0], &ps[1], &ps[2], &ps[3], &ps[4], &ps[5], &ps[6], &ps[7],
            &ss, &cs, &n, &rank, &world, &op32, &sc, &ctrl_p, &dgen_p, &tmo_ns, &agen
        };
        CUfunction fn = (in->dtype == DT_BF16) ? g_nccl_p2p.fn_bf16_generic : g_nccl_p2p.fn_f32_generic;
        lr = st->cu.cuLaunchKernel(fn, RT_P2P_AR_CTAS, 1u, 1u,
                                   RT_P2P_AR_THREADS, 1u, 1u, 0, stream, params, NULL);
    }
    if (lr != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "P2P one-shot AllReduce kernel launch failed: %d", (int)lr);
        return false;
    }
    if (!st->cu.is_capturing) {
        pg->p2p_last_stream = stream;
        pg->p2p_has_last_stream = true;
    }
    st->cuda_launches++;
    return true;
}

/* Capture-safe, zero-host-sync AllReduce on active compute stream st->cu.stream.
 * Uses direct P2P one-shot PTX for small eligible payloads and falls back seamlessly to NCCL. */
static bool rt_p2p_allreduce_stream(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                                    const char *op_str, char *payload, size_t payload_sz,
                                    char *errcode, char *errbuf, size_t errsz) {
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->is_nccl || !pg->nccl_comm || !g_nccl.loaded) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "DIST_P2P_ALLREDUCE requires an active nccl process group");
        return false;
    }
    if (!st || !st->is_cuda || !st->cu.loaded) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "DIST_P2P_ALLREDUCE requires --backend cuda");
        return false;
    }
    int red_op = -1;
    ncclRedOp_t nop = ncclSum;
    if (strcmp(op_str, "sum") == 0) { red_op = 0; nop = ncclSum; }
    else if (strcmp(op_str, "mean") == 0 || strcmp(op_str, "avg") == 0) { red_op = 1; nop = ncclAvg; }
    else if (strcmp(op_str, "max") == 0) { red_op = 2; nop = ncclMax; }
    else {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported P2P allreduce op: %s", op_str);
        return false;
    }
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "stale handle in DIST_P2P_ALLREDUCE");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda || in->dtype != out->dtype || in->numel != out->numel) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_P2P_ALLREDUCE requires matching CUDA slots");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported dtype in DIST_P2P_ALLREDUCE");
        return false;
    }
    CUstream stream = st->cu.stream;
    if (in->numel == 0) {
        snprintf(payload, payload_sz, "noop");
        return true;
    }
    if (pg->world_size == 1) {
        if (in->dev_ptr != out->dev_ptr) {
            CUresult cr = st->cu.cuMemcpyDtoDAsync_v2
                ? st->cu.cuMemcpyDtoDAsync_v2(out->dev_ptr, in->dev_ptr, in->nbytes, stream)
                : (st->cu.cuMemcpyDtoD_v2 ? st->cu.cuMemcpyDtoD_v2(out->dev_ptr, in->dev_ptr, in->nbytes) : CUDA_SUCCESS);
            if (cr != CUDA_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "local copy failed in DIST_P2P_ALLREDUCE: %d", (int)cr);
                return false;
            }
        }
        snprintf(payload, payload_sz, "local");
        return true;
    }
    if (rt_p2p_ar_eligible(pg, in, red_op)) {
        if (!rt_p2p_ar_launch_on_stream(st, pg, in, out, red_op, stream, errcode, errbuf, errsz)) {
            return false;
        }
        snprintf(payload, payload_sz, "p2p");
        return true;
    }
    const void *sb = (const void *)(uintptr_t)in->dev_ptr;
    void *rb = (void *)(uintptr_t)out->dev_ptr;
    if (g_nccl.ncclAllReduce(sb, rb, (size_t)in->numel, ndt, nop, pg->nccl_comm, stream) != ncclSuccess) {
        if (!st->cu.is_capturing) rt_nccl_abort_comm(pg);
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "ncclAllReduce fallback failed in DIST_P2P_ALLREDUCE");
        return false;
    }
    snprintf(payload, payload_sz, "nccl");
    return true;
}

/* -------------------------------------------------------------------------
 * Dedicated NCCL Communication Stream, Event Handoff & BF16 Wire Compression
 * ------------------------------------------------------------------------- */

static const char RT_CUDA_DIST_BF16_CAST_PTX[] =
    ".version 7.0\n"
    ".target sm_80\n"
    ".address_size 64\n\n"
    ".visible .entry alien_dist_f32_to_bf16(\n"
    "  .param .u64 p_src,\n"
    "  .param .u64 p_dst,\n"
    "  .param .u64 p_n\n"
    ") {\n"
    "  .reg .pred %p<4>;\n"
    "  .reg .b16 %h<4>;\n"
    "  .reg .u16 %uh<2>;\n"
    "  .reg .u32 %u<6>;\n"
    "  .reg .f32 %f<4>;\n"
    "  .reg .u64 %rd<12>;\n"
    "  .reg .u64 %rd_src, %rd_dst, %rd_n;\n"
    "  ld.param.u64 %rd_src, [p_src];\n"
    "  ld.param.u64 %rd_dst, [p_dst];\n"
    "  ld.param.u64 %rd_n, [p_n];\n"
    "  mov.u32 %u0, %ctaid.x;\n"
    "  mov.u32 %u1, %ntid.x;\n"
    "  mov.u32 %u2, %tid.x;\n"
    "  mov.u32 %u3, %nctaid.x;\n"
    "  mad.lo.u32 %u4, %u0, %u1, %u2;\n"
    "  mul.lo.u32 %u5, %u3, %u1;\n"
    "  cvt.u64.u32 %rd0, %u4;\n"
    "  cvt.u64.u32 %rd1, %u5;\n"
    "  shr.u64 %rd2, %rd_n, 2;\n"
    "  and.b64 %rd3, %rd_src, 15; and.b64 %rd4, %rd_dst, 7; or.b64 %rd3, %rd3, %rd4;\n"
    "  setp.ne.u64 %p0, %rd3, 0; @%p0 mov.u64 %rd2, 0;\n"
    "L_V4:\n"
    "  setp.ge.u64 %p0, %rd0, %rd2;\n"
    "  @%p0 bra L_TAIL_INIT;\n"
    "  shl.b64 %rd3, %rd0, 4;\n"
    "  shl.b64 %rd4, %rd0, 3;\n"
    "  add.u64 %rd5, %rd_src, %rd3;\n"
    "  add.u64 %rd6, %rd_dst, %rd4;\n"
    "  ld.global.v4.f32 {%f0, %f1, %f2, %f3}, [%rd5];\n"
    "  cvt.rn.bf16.f32 %h0, %f0;\n"
    "  cvt.rn.bf16.f32 %h1, %f1;\n"
    "  cvt.rn.bf16.f32 %h2, %f2;\n"
    "  cvt.rn.bf16.f32 %h3, %f3;\n"
    "  mov.b32 %u0, {%h0, %h1};\n"
    "  mov.b32 %u1, {%h2, %h3};\n"
    "  st.global.v2.u32 [%rd6], {%u0, %u1};\n"
    "  add.u64 %rd0, %rd0, %rd1;\n"
    "  bra L_V4;\n"
    "L_TAIL_INIT:\n"
    "  shl.b64 %rd7, %rd2, 2;\n"
    "  cvt.u64.u32 %rd8, %u4;\n"
    "  add.u64 %rd9, %rd7, %rd8;\n"
    "L_TAIL:\n"
    "  setp.ge.u64 %p1, %rd9, %rd_n;\n"
    "  @%p1 bra L_DONE;\n"
    "  shl.b64 %rd3, %rd9, 2;\n"
    "  shl.b64 %rd4, %rd9, 1;\n"
    "  add.u64 %rd5, %rd_src, %rd3;\n"
    "  add.u64 %rd6, %rd_dst, %rd4;\n"
    "  ld.global.f32 %f0, [%rd5];\n"
    "  cvt.rn.bf16.f32 %h0, %f0;\n"
    "  mov.b16 %uh0, %h0;\n"
    "  st.global.u16 [%rd6], %uh0;\n"
    "  add.u64 %rd9, %rd9, %rd1;\n"
    "  bra L_TAIL;\n"
    "L_DONE:\n"
    "  ret;\n"
    "}\n\n"
    ".visible .entry alien_dist_bf16_to_f32(\n"
    "  .param .u64 p_src,\n"
    "  .param .u64 p_dst,\n"
    "  .param .u64 p_n\n"
    ") {\n"
    "  .reg .pred %p<4>;\n"
    "  .reg .u16 %uh<2>;\n"
    "  .reg .u32 %u<10>;\n"
    "  .reg .f32 %f<4>;\n"
    "  .reg .u64 %rd<12>;\n"
    "  .reg .u64 %rd_src, %rd_dst, %rd_n;\n"
    "  ld.param.u64 %rd_src, [p_src];\n"
    "  ld.param.u64 %rd_dst, [p_dst];\n"
    "  ld.param.u64 %rd_n, [p_n];\n"
    "  mov.u32 %u0, %ctaid.x;\n"
    "  mov.u32 %u1, %ntid.x;\n"
    "  mov.u32 %u2, %tid.x;\n"
    "  mov.u32 %u3, %nctaid.x;\n"
    "  mad.lo.u32 %u4, %u0, %u1, %u2;\n"
    "  mul.lo.u32 %u5, %u3, %u1;\n"
    "  cvt.u64.u32 %rd0, %u4;\n"
    "  cvt.u64.u32 %rd1, %u5;\n"
    "  shr.u64 %rd2, %rd_n, 2;\n"
    "  and.b64 %rd3, %rd_src, 7; and.b64 %rd4, %rd_dst, 15; or.b64 %rd3, %rd3, %rd4;\n"
    "  setp.ne.u64 %p0, %rd3, 0; @%p0 mov.u64 %rd2, 0;\n"
    "L_V4:\n"
    "  setp.ge.u64 %p0, %rd0, %rd2;\n"
    "  @%p0 bra L_TAIL_INIT;\n"
    "  shl.b64 %rd3, %rd0, 3;\n"
    "  shl.b64 %rd4, %rd0, 4;\n"
    "  add.u64 %rd5, %rd_src, %rd3;\n"
    "  add.u64 %rd6, %rd_dst, %rd4;\n"
    "  ld.global.v2.u32 {%u6, %u7}, [%rd5];\n"
    "  shl.b32 %u8, %u6, 16; mov.b32 %f0, %u8;\n"
    "  and.b32 %u9, %u6, 0xffff0000; mov.b32 %f1, %u9;\n"
    "  shl.b32 %u8, %u7, 16; mov.b32 %f2, %u8;\n"
    "  and.b32 %u9, %u7, 0xffff0000; mov.b32 %f3, %u9;\n"
    "  st.global.v4.f32 [%rd6], {%f0, %f1, %f2, %f3};\n"
    "  add.u64 %rd0, %rd0, %rd1;\n"
    "  bra L_V4;\n"
    "L_TAIL_INIT:\n"
    "  shl.b64 %rd7, %rd2, 2;\n"
    "  cvt.u64.u32 %rd8, %u4;\n"
    "  add.u64 %rd9, %rd7, %rd8;\n"
    "L_TAIL:\n"
    "  setp.ge.u64 %p1, %rd9, %rd_n;\n"
    "  @%p1 bra L_DONE;\n"
    "  shl.b64 %rd3, %rd9, 1;\n"
    "  shl.b64 %rd4, %rd9, 2;\n"
    "  add.u64 %rd5, %rd_src, %rd3;\n"
    "  add.u64 %rd6, %rd_dst, %rd4;\n"
    "  ld.global.u16 %uh0, [%rd5];\n"
    "  cvt.u32.u16 %u6, %uh0;\n"
    "  shl.b32 %u6, %u6, 16;\n"
    "  mov.b32 %f0, %u6;\n"
    "  st.global.f32 [%rd6], %f0;\n"
    "  add.u64 %rd9, %rd9, %rd1;\n"
    "  bra L_TAIL;\n"
    "L_DONE:\n"
    "  ret;\n"
    "}\n";

/* Ensures the per-group BF16 wire cast PTX module is loaded in the group's CUDA context. */
static bool rt_nccl_comm_ensure_bf16_mod(RtState *st, RtDistGroup *pg,
                                         char *errcode, char *errbuf, size_t errsz) {
    if (!pg) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "BF16 wire cast requires a live process group");
        return false;
    }
    if (pg->bf16_cast_mod) return true;
    if (!st || !st->is_cuda || !st->cu.loaded || !st->cu.cuModuleLoadDataEx || !st->cu.cuModuleGetFunction) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "CUDA module API unavailable for BF16 wire cast");
        return false;
    }
    CUmodule mod = NULL;
    CUresult r = st->cu.cuModuleLoadDataEx(&mod, RT_CUDA_DIST_BF16_CAST_PTX, 0, NULL, NULL);
    if (r != CUDA_SUCCESS || !mod) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to load BF16 wire cast PTX module: %d", (int)r);
        return false;
    }
    bool ok = (st->cu.cuModuleGetFunction(&pg->fn_f32_to_bf16, mod, "alien_dist_f32_to_bf16") == CUDA_SUCCESS) &&
              (st->cu.cuModuleGetFunction(&pg->fn_bf16_to_f32, mod, "alien_dist_bf16_to_f32") == CUDA_SUCCESS);
    if (!ok) {
        if (st->cu.cuModuleUnload) (void)st->cu.cuModuleUnload(mod);
        pg->fn_f32_to_bf16 = NULL;
        pg->fn_bf16_to_f32 = NULL;
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "failed to resolve BF16 wire cast PTX entrypoints");
        return false;
    }
    pg->bf16_cast_mod = mod;
    return true;
}

static int g_nccl_comm_stream_active = 0;

/* Bounded drain of pg->nccl_comm_stream.
 * Polls cuStreamQuery up to timeout_ms (honoring ALIEN_ML_NCCL_TIMEOUT_MS if positive).
 * On timeout: if abort_on_timeout, aborts pg's NCCL communicator first so in-flight NCCL
 * kernels exit, then polls up to 5000 ms for the stream to finish (poisoning st only if the
 * stream still fails to drain after abort). Returns true iff the stream is idle. */
static bool rt_nccl_comm_drain_bounded_ex(RtState *st, RtDistGroup *pg, int64_t timeout_ms,
                                          bool abort_on_timeout, bool *out_idle,
                                          char *errcode, char *errbuf, size_t errsz) {
    if (out_idle) *out_idle = false;
    if (!pg || !pg->nccl_comm_stream) {
        if (out_idle) *out_idle = true;
        return true;
    }
    if (!st || !st->is_cuda || !st->cu.loaded || st->poisoned || st->cu.is_capturing) return false;
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery) {
        if (errcode) strcpy(errcode, "ERR_NO_CUDA");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "bounded nccl_comm_stream drain requires cuStreamQuery");
        return false;
    }
    int64_t tmo = rt_nccl_timeout_override(timeout_ms);
    if (tmo <= 0) tmo = timeout_ms;
    int64_t started = dist_now_ms();
    for (uint64_t it = 0;; ++it) {
        CUresult q = g_nccl_p2p.cuStreamQuery(pg->nccl_comm_stream);
        if (q == CUDA_SUCCESS) {
            pg->nccl_compute_waited = false;
            pg->nccl_waited_mask = 0u;
            if (out_idle) *out_idle = true;
            return true;
        }
        if (q != RT_CUDA_ERROR_NOT_READY) {
            st->poisoned = true;
            if (errcode) strcpy(errcode, "ERR_SESSION_POISONED");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "nccl_comm_stream fault (%d)", (int)q);
            return false;
        }
        if (tmo > 0 && dist_now_ms() - started >= tmo) {
            if (abort_on_timeout) {
                rt_nccl_abort_comm(pg);
                int64_t ab_start = dist_now_ms();
                for (;;) {
                    CUresult aq = g_nccl_p2p.cuStreamQuery(pg->nccl_comm_stream);
                    if (aq == CUDA_SUCCESS) {
                        pg->nccl_compute_waited = false;
                        pg->nccl_waited_mask = 0u;
                        if (out_idle) *out_idle = true;
                        break;
                    }
                    if (aq != RT_CUDA_ERROR_NOT_READY || dist_now_ms() - ab_start >= 5000) {
                        st->poisoned = true;
                        break;
                    }
                    struct timespec sl = { 0, 100000L };
                    nanosleep(&sl, NULL);
                }
            }
            if (errcode) strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            if (errbuf && errsz > 0) {
                snprintf(errbuf, errsz, "nccl_comm_stream drain timed out after %" PRId64 " ms",
                         dist_now_ms() - started);
            }
            return false;
        }
        if (it > 1024) {
            struct timespec sl = { 0, 50000L };
            nanosleep(&sl, NULL);
        }
    }
}

static bool rt_nccl_comm_drain_bounded(RtState *st, RtDistGroup *pg, int64_t timeout_ms,
                                       bool abort_on_timeout,
                                       char *errcode, char *errbuf, size_t errsz) {
    return rt_nccl_comm_drain_bounded_ex(st, pg, timeout_ms, abort_on_timeout, NULL, errcode, errbuf, errsz);
}

/* Aborts pg after a partial async failure and drains pg->nccl_comm_stream boundedly so
 * half-launched NCCL kernels exit before callers reuse or free send/recv buffers. */
static void rt_nccl_comm_abort_drain(RtState *st, RtDistGroup *pg) {
    rt_nccl_abort_comm(pg);
    if (!pg || !pg->nccl_comm_stream || !st || !st->is_cuda || !st->cu.loaded || st->poisoned) return;
    if (!rt_nccl_comm_drain_bounded(st, pg, 5000, false, NULL, NULL, 0)) {
        st->poisoned = true;
    }
}

/* Returns true if `stream` can be recorded into slot's waited-stream table (already present or < 16). */
static inline bool rt_nccl_slot_can_track_stream(const RtDistGroup *pg, int slot, CUstream stream,
                                                 char *errcode, char *errbuf, size_t errsz) {
    uint8_t bit = (uint8_t)(1u << slot);
    if ((pg->nccl_waited_mask & bit) == 0u) return true;
    for (uint8_t i = 0; i < pg->nccl_waited_nstreams[slot]; ++i) {
        if (pg->nccl_waited_streams[slot][i] == stream) return true;
    }
    if (pg->nccl_waited_nstreams[slot] >= 16u) {
        if (errcode) strcpy(errcode, "ERR_INVALID_ARG");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "too many distinct streams waiting on comm slot %d (max 16)", slot);
        return false;
    }
    return true;
}

/* Records that compute stream `stream` now depends on comm_done event `slot` (exact per-stream tracking). */
static inline bool rt_nccl_mark_slot_waited(RtDistGroup *pg, int slot, CUstream stream,
                                            char *errcode, char *errbuf, size_t errsz) {
    if (!rt_nccl_slot_can_track_stream(pg, slot, stream, errcode, errbuf, errsz)) return false;
    uint8_t bit = (uint8_t)(1u << slot);
    if ((pg->nccl_waited_mask & bit) == 0u) {
        pg->nccl_waited_streams[slot][0] = stream;
        pg->nccl_waited_nstreams[slot] = 1u;
        pg->nccl_waited_mask |= bit;
        pg->nccl_compute_waited = true;
        return true;
    }
    for (uint8_t i = 0; i < pg->nccl_waited_nstreams[slot]; ++i) {
        if (pg->nccl_waited_streams[slot][i] == stream) return true;
    }
    pg->nccl_waited_streams[slot][pg->nccl_waited_nstreams[slot]++] = stream;
    return true;
}

/* Returns true iff `stream` explicitly waited on comm_done event `slot`. */
static inline bool rt_nccl_slot_waited_by_stream(const RtDistGroup *pg, int slot, CUstream stream) {
    if ((pg->nccl_waited_mask & (uint8_t)(1u << slot)) == 0u) return false;
    for (uint8_t i = 0; i < pg->nccl_waited_nstreams[slot]; ++i) {
        if (pg->nccl_waited_streams[slot][i] == stream) return true;
    }
    return false;
}

/* Bounded wait for one recorded comm_done event slot (does not wait on later unwaited ops). */
static bool rt_nccl_comm_wait_event_bounded(RtState *st, RtDistGroup *pg, int ev_slot, int64_t timeout_ms,
                                            bool abort_on_timeout,
                                            char *errcode, char *errbuf, size_t errsz) {
    if (!pg || ev_slot < 0 || ev_slot >= RT_NCCL_COMM_EV_SLOTS || !pg->nccl_ev_done[ev_slot]) return true;
    if (!g_nccl_p2p.cuEventQuery) {
        if (errcode) strcpy(errcode, "ERR_NO_CUDA");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "bounded event wait requires cuEventQuery");
        return false;
    }
    int64_t tmo = rt_nccl_timeout_override(timeout_ms);
    if (tmo <= 0) tmo = timeout_ms;
    int64_t started = dist_now_ms();
    for (uint64_t it = 0;; ++it) {
        CUresult q = g_nccl_p2p.cuEventQuery(pg->nccl_ev_done[ev_slot]);
        if (q == CUDA_SUCCESS) return true;
        if (q != (CUresult)RT_CUDA_ERROR_NOT_READY) {
            st->poisoned = true;
            if (errcode) strcpy(errcode, "ERR_SESSION_POISONED");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "nccl_comm event[%d] fault (%d)", ev_slot, (int)q);
            return false;
        }
        if (dist_now_ms() - started >= tmo) {
            if (abort_on_timeout) {
                rt_nccl_abort_comm(pg);
                int64_t ab_start = dist_now_ms();
                for (;;) {
                    CUresult aq = g_nccl_p2p.cuEventQuery(pg->nccl_ev_done[ev_slot]);
                    if (aq == CUDA_SUCCESS) break;
                    if (aq != (CUresult)RT_CUDA_ERROR_NOT_READY || dist_now_ms() - ab_start >= 5000) {
                        st->poisoned = true;
                        break;
                    }
                    struct timespec sl = { 0, 100000L };
                    nanosleep(&sl, NULL);
                }
            }
            if (errcode) strcpy(errcode, st->poisoned ? "ERR_SESSION_POISONED" : "ERR_DIST_TIMEOUT");
            if (errbuf && errsz > 0) snprintf(errbuf, errsz, "nccl_comm event[%d] timed out after %" PRId64 " ms", ev_slot, tmo);
            return false;
        }
        if (it > 1024) {
            struct timespec sl = { 0, 50000L };
            nanosleep(&sl, NULL);
        }
    }
}

/* Bounded drain of active per-PG nccl_comm_stream(s) honoring pg->timeout_ms.
 * When only_waited is true (used by rt_cuda_sync), waits only on the specific comm_done event slot(s)
 * that st->cu.stream actually waited on (never blocking on later unwaited collectives on comm_stream). */
static bool rt_dist_sync_comm_streams(RtState *st, bool abort_on_timeout, bool only_waited,
                                      char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded || st->cu.is_capturing || g_nccl_comm_stream_active <= 0) {
        return true;
    }
    if (st->poisoned) {
        if (errcode) strcpy(errcode, "ERR_SESSION_POISONED");
        if (errbuf && errsz > 0) snprintf(errbuf, errsz, "session is poisoned");
        return false;
    }
    rt_nccl_p2p_resolve(st);
    for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) {
        RtDistGroup *pg = &g_dist_groups[i];
        /* Another in-process context's comm stream (possibly on another CUDA context) is never drained or aborted. */
        if (!pg->active || !pg->nccl_comm_stream || rt_dist_group_foreign(i)) continue;
        if (only_waited && !pg->nccl_compute_waited && pg->nccl_waited_mask == 0u) continue;
        int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
        if (only_waited) {
            if (pg->nccl_waited_mask == 0u) continue;
            for (int s = 0; s < RT_NCCL_COMM_EV_SLOTS; ++s) {
                /* Skip slots not waited on by st->cu.stream so unrelated streams never abort collectives. */
                if (!rt_nccl_slot_waited_by_stream(pg, s, st->cu.stream)) continue;
                if (!rt_nccl_comm_wait_event_bounded(st, pg, s, cap, abort_on_timeout, errcode, errbuf, errsz)) {
                    return false;
                }
                pg->nccl_waited_mask &= (uint8_t)~(1u << s);
                pg->nccl_waited_nstreams[s] = 0u;
            }
            if (pg->nccl_waited_mask == 0u) pg->nccl_compute_waited = false;
        } else {
            if (!rt_nccl_comm_drain_bounded(st, pg, cap, abort_on_timeout, errcode, errbuf, errsz)) {
                return false;
            }
            pg->nccl_waited_mask = 0u;
            memset(pg->nccl_waited_nstreams, 0, sizeof(pg->nccl_waited_nstreams));
        }
    }
    return true;
}

/* Orders a blocking collective on st->cu.stream after any in-flight async op on pg->nccl_comm_stream. */
static bool rt_nccl_comm_order_sync_op(RtState *st, RtDistGroup *pg,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded || st->cu.is_capturing || !pg || !pg->nccl_comm_stream) {
        return true;
    }
    int s1 = pg->nccl_last_done_slot_plus1;
    if (s1 >= 1 && s1 <= RT_NCCL_COMM_EV_SLOTS) {
        int slot = s1 - 1;
        if (pg->nccl_ev_done[slot] && pg->nccl_ev_done_recorded[slot] && st->cu.cuStreamWaitEvent) {
            if (!rt_nccl_slot_can_track_stream(pg, slot, st->cu.stream, errcode, errbuf, errsz)) return false;
            CUresult er = st->cu.cuStreamWaitEvent(st->cu.stream, pg->nccl_ev_done[slot], 0u);
            if (er != CUDA_SUCCESS) {
                if (errcode) strcpy(errcode, "ERR_CUDA");
                if (errbuf && errsz > 0) {
                    snprintf(errbuf, errsz, "cuStreamWaitEvent ordering sync collective failed (%d)", (int)er);
                }
                return false;
            }
            if (!rt_nccl_mark_slot_waited(pg, slot, st->cu.stream, errcode, errbuf, errsz)) return false;
        }
    }
    return true;
}

static void rt_nccl_comm_free_group(RtState *st, RtDistGroup *pg) {
    if (!pg) return;
    bool can_cu = st && st->is_cuda && st->cu.loaded && !st->poisoned;
    bool drained = true;
    if (pg->nccl_comm_stream && can_cu) {
        if (pg->aborted) {
            if (pg->nccl_comm) rt_nccl_abort_comm(pg);
            drained = rt_nccl_comm_drain_bounded(st, pg, 5000, false, NULL, NULL, 0);
            if (!drained) st->poisoned = true;
        } else {
            int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
            bool idle = false;
            (void)rt_nccl_comm_drain_bounded_ex(st, pg, cap, true, &idle, NULL, NULL, 0);
            drained = idle && !st->poisoned;
        }
    }
    bool free_ok = can_cu && drained && !st->poisoned;
    if (pg->bf16_send_buf) {
        if (free_ok && st->cu.cuMemFree_v2) (void)st->cu.cuMemFree_v2(pg->bf16_send_buf);
        pg->bf16_send_buf = 0;
        pg->bf16_send_cap = 0;
    }
    if (pg->bf16_recv_buf) {
        if (free_ok && st->cu.cuMemFree_v2) (void)st->cu.cuMemFree_v2(pg->bf16_recv_buf);
        pg->bf16_recv_buf = 0;
        pg->bf16_recv_cap = 0;
    }
    if (pg->bf16_cast_mod) {
        if (free_ok && st->cu.cuModuleUnload) (void)st->cu.cuModuleUnload(pg->bf16_cast_mod);
        pg->bf16_cast_mod = NULL;
    }
    pg->fn_f32_to_bf16 = NULL;
    pg->fn_bf16_to_f32 = NULL;
    if (pg->nccl_ev_compute_ready) {
        if (free_ok && st->cu.cuEventDestroy_v2) (void)st->cu.cuEventDestroy_v2(pg->nccl_ev_compute_ready);
        pg->nccl_ev_compute_ready = NULL;
    }
    for (int i = 0; i < RT_NCCL_COMM_EV_SLOTS; ++i) {
        if (pg->nccl_ev_done[i]) {
            if (free_ok && st->cu.cuEventDestroy_v2) (void)st->cu.cuEventDestroy_v2(pg->nccl_ev_done[i]);
            pg->nccl_ev_done[i] = NULL;
        }
        pg->nccl_ev_done_recorded[i] = false;
    }
    if (pg->nccl_comm_stream) {
        if (free_ok && st->cu.cuStreamDestroy_v2) (void)st->cu.cuStreamDestroy_v2(pg->nccl_comm_stream);
        pg->nccl_comm_stream = NULL;
        if (g_nccl_comm_stream_active > 0) g_nccl_comm_stream_active--;
    }
    pg->nccl_last_done_slot_plus1 = 0;
    pg->nccl_compute_waited = false;
    pg->nccl_waited_mask = 0u;
}

static bool rt_nccl_comm_ensure_stream(RtState *st, RtDistGroup *pg,
                                       char *errcode, char *errbuf, size_t errsz) {
    if (!st || !st->is_cuda || !st->cu.loaded || !pg || !pg->is_nccl) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "dedicated NCCL comm stream requires a CUDA NCCL process group");
        return false;
    }
    if (!st->cu.cuStreamCreate || !st->cu.cuEventCreate || !st->cu.cuEventRecord || !st->cu.cuStreamWaitEvent) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "CUDA stream/event driver symbols unavailable");
        return false;
    }
    rt_nccl_p2p_resolve(st);
    if (!g_nccl_p2p.cuStreamQuery || !g_nccl_p2p.cuEventQuery) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "dedicated NCCL comm stream requires cuStreamQuery and cuEventQuery");
        return false;
    }
    if (!pg->nccl_comm_stream) {
        CUresult sr = (CUresult)999;
        if (g_nccl_p2p.cuCtxGetStreamPriorityRange && g_nccl_p2p.cuStreamCreateWithPriority) {
            int least_p = 0, greatest_p = 0;
            if (g_nccl_p2p.cuCtxGetStreamPriorityRange(&least_p, &greatest_p) == CUDA_SUCCESS) {
                sr = g_nccl_p2p.cuStreamCreateWithPriority(&pg->nccl_comm_stream, 1u /* CU_STREAM_NON_BLOCKING */,
                                                           greatest_p);
            }
        }
        if (sr != CUDA_SUCCESS || !pg->nccl_comm_stream) {
            sr = st->cu.cuStreamCreate(&pg->nccl_comm_stream, 1u /* CU_STREAM_NON_BLOCKING */);
        }
        if (sr != CUDA_SUCCESS || !pg->nccl_comm_stream) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "failed to create dedicated nccl_comm_stream (%d)", (int)sr);
            return false;
        }
        g_nccl_comm_stream_active++;
        g_rt_dist_sync_comm_fn = rt_dist_sync_comm_streams;
    }
    if (!pg->nccl_ev_compute_ready) {
        CUresult er = st->cu.cuEventCreate(&pg->nccl_ev_compute_ready, 2u /* CU_EVENT_DISABLE_TIMING */);
        if (er != CUDA_SUCCESS || !pg->nccl_ev_compute_ready) {
            rt_nccl_comm_free_group(st, pg);
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "failed to create compute_ready event (%d)", (int)er);
            return false;
        }
    }
    for (int i = 0; i < RT_NCCL_COMM_EV_SLOTS; ++i) {
        if (!pg->nccl_ev_done[i]) {
            CUresult er = st->cu.cuEventCreate(&pg->nccl_ev_done[i], 2u /* CU_EVENT_DISABLE_TIMING */);
            if (er != CUDA_SUCCESS || !pg->nccl_ev_done[i]) {
                rt_nccl_comm_free_group(st, pg);
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "failed to create comm_done event %d (%d)", i, (int)er);
                return false;
            }
            pg->nccl_ev_done_recorded[i] = false;
        }
    }
    return true;
}

static bool rt_nccl_comm_ensure_bf16_bufs(RtState *st, RtDistGroup *pg, size_t need_bytes,
                                          char *errcode, char *errbuf, size_t errsz) {
    if (need_bytes == 0) return true;
    size_t aligned = (need_bytes + 255u) & ~(size_t)255u;
    if (pg->bf16_send_cap >= aligned && pg->bf16_recv_cap >= aligned) return true;
    if (!st->cu.cuMemAlloc_v2 || !st->cu.cuMemFree_v2) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "cuMemAlloc_v2 unavailable for BF16 comm staging");
        return false;
    }
    /* Bounded drain before releasing old staging buffers so no in-flight kernel aliases them
     * and a dead/unmatched peer cannot hang resize. */
    if (pg->nccl_comm_stream && (pg->bf16_send_buf || pg->bf16_recv_buf)) {
        int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
        if (!rt_nccl_comm_drain_bounded(st, pg, cap, true, errcode, errbuf, errsz)) {
            return false;
        }
    }
    if (pg->bf16_send_buf) {
        (void)st->cu.cuMemFree_v2(pg->bf16_send_buf);
        pg->bf16_send_buf = 0;
        pg->bf16_send_cap = 0;
    }
    if (pg->bf16_recv_buf) {
        (void)st->cu.cuMemFree_v2(pg->bf16_recv_buf);
        pg->bf16_recv_buf = 0;
        pg->bf16_recv_cap = 0;
    }
    CUdeviceptr sb = 0, rb = 0;
    if (st->cu.cuMemAlloc_v2(&sb, aligned) != CUDA_SUCCESS || !sb) {
        strcpy(errcode, "ERR_OOM");
        snprintf(errbuf, errsz, "OOM allocating BF16 comm send buffer (%zu bytes)", aligned);
        return false;
    }
    if (st->cu.cuMemAlloc_v2(&rb, aligned) != CUDA_SUCCESS || !rb) {
        (void)st->cu.cuMemFree_v2(sb);
        strcpy(errcode, "ERR_OOM");
        snprintf(errbuf, errsz, "OOM allocating BF16 comm recv buffer (%zu bytes)", aligned);
        return false;
    }
    pg->bf16_send_buf = sb;
    pg->bf16_send_cap = aligned;
    pg->bf16_recv_buf = rb;
    pg->bf16_recv_cap = aligned;
    return true;
}

static bool rt_nccl_comm_launch_cast(RtState *st, CUfunction fn, CUdeviceptr src, CUdeviceptr dst,
                                     uint64_t n, CUstream stream,
                                     char *errcode, char *errbuf, size_t errsz) {
    if (n == 0) return true;
    bool aligned16 = ((src | dst) & (CUdeviceptr)15) == 0;
    uint64_t vec_n = aligned16 ? ((n + 3u) / 4u) : n;
    unsigned int threads = 256u;
    unsigned int blocks = (unsigned int)((vec_n + threads - 1u) / threads);
    if (blocks == 0u) blocks = 1u;
    if (blocks > 4096u) blocks = 4096u;
    void *params[3] = { &src, &dst, &n };
    CUresult r = st->cu.cuLaunchKernel(fn, blocks, 1u, 1u, threads, 1u, 1u, 0u, stream, params, NULL);
    if (r != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "BF16 wire cast kernel launch failed (%d)", (int)r);
        return false;
    }
    return true;
}

static bool rt_nccl_comm_parse_wire_prec(const char *s, bool *out_bf16,
                                         char *errcode, char *errbuf, size_t errsz) {
    if (!s || strcmp(s, "f32") == 0 || strcmp(s, "native") == 0) {
        *out_bf16 = false;
        return true;
    }
    if (strcmp(s, "bf16") == 0) {
        *out_bf16 = true;
        return true;
    }
    strcpy(errcode, "ERR_INVALID_ARG");
    snprintf(errbuf, errsz, "invalid wire precision '%s' (expected f32, native, or bf16)", s);
    return false;
}

static bool rt_nccl_comm_sync(RtState *st, int pg_id, char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->nccl_comm_stream) return true;
    int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
    return rt_nccl_comm_drain_bounded(st, pg, cap, true, errcode, errbuf, errsz);
}

static bool rt_nccl_comm_wait(RtState *st, int pg_id, int ev_slot,
                              char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    if (ev_slot < 0 || ev_slot >= RT_NCCL_COMM_EV_SLOTS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "ev_slot %d out of range [0, %d)", ev_slot, RT_NCCL_COMM_EV_SLOTS);
        return false;
    }
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!pg->nccl_comm_stream || !pg->nccl_ev_done[ev_slot] || !pg->nccl_ev_done_recorded[ev_slot]) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_COMM_WAIT: event slot %d has no recorded async op", ev_slot);
        return false;
    }
    if (!rt_nccl_slot_can_track_stream(pg, ev_slot, st->cu.stream, errcode, errbuf, errsz)) return false;
    CUresult r = st->cu.cuStreamWaitEvent(st->cu.stream, pg->nccl_ev_done[ev_slot], 0u);
    if (r != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuStreamWaitEvent on comm_done[%d] failed (%d)", ev_slot, (int)r);
        return false;
    }
    if (!rt_nccl_mark_slot_waited(pg, ev_slot, st->cu.stream, errcode, errbuf, errsz)) return false;
    return true;
}

/* Returns true if two non-empty CUDA device byte ranges [a0, a0+an) and [b0, b0+bn) overlap. */
static inline bool rt_nccl_dev_ranges_overlap(CUdeviceptr a0, size_t an, CUdeviceptr b0, size_t bn) {
    if (an == 0 || bn == 0) return false;
    uint64_t ua = (uint64_t)a0, ub = (uint64_t)b0;
    uint64_t ea = (ua <= UINT64_MAX - (uint64_t)an) ? (ua + (uint64_t)an) : UINT64_MAX;
    uint64_t eb = (ub <= UINT64_MAX - (uint64_t)bn) ? (ub + (uint64_t)bn) : UINT64_MAX;
    return ua < eb && ub < ea;
}

static bool rt_nccl_comm_alltoall_async(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                                        bool wire_bf16, int ev_slot,
                                        char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    if (ev_slot < 0 || ev_slot >= RT_NCCL_COMM_EV_SLOTS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "ev_slot %d out of range [0, %d)", ev_slot, RT_NCCL_COMM_EV_SLOTS);
        return false;
    }
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_nccl_comm_ensure_stream(st, pg, errcode, errbuf, errsz)) return false;
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC stale handle");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC requires CUDA tensors");
        return false;
    }
    if (in->dtype != out->dtype || in->numel != out->numel) {
        strcpy(errcode, "ERR_SHAPE");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC input/output dtype or numel mismatch");
        return false;
    }
    int W = pg->world_size;
    if (W <= 0 || (in->numel % (int64_t)W) != 0) {
        strcpy(errcode, "ERR_SHAPE");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC numel %" PRId64 " not divisible by world %d", in->numel, W);
        return false;
    }
    if (in->numel > 0 && (in_h == out_h || rt_nccl_dev_ranges_overlap(in->dev_ptr, in->nbytes, out->dev_ptr, out->nbytes))) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC requires non-overlapping in_h and out_h");
        return false;
    }
    if (in->numel > 0 && !st->cu.cuMemcpyDtoDAsync_v2) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC requires cuMemcpyDtoDAsync_v2");
        return false;
    }
    bool do_cast = wire_bf16 && (in->dtype == DT_F32);
    if (wire_bf16 && in->dtype != DT_F32 && in->dtype != DT_BF16) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC bf16 wire precision requires f32 or bf16 tensors");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!do_cast && !rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype for DIST_ALLTOALL_ASYNC");
        return false;
    }
    if (W > RT_NCCL_PRECONNECT_MAX_WORLD) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC requires world_size <= %d (preconnected channels)",
                 RT_NCCL_PRECONNECT_MAX_WORLD);
        return false;
    }
    if (W > 1 && !g_nccl_p2p.p2p_ok) {
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "NCCL P2P symbols unavailable for DIST_ALLTOALL_ASYNC");
        return false;
    }
    if (do_cast && in->numel > 0) {
        if (!rt_nccl_comm_ensure_bf16_mod(st, pg, errcode, errbuf, errsz)) return false;
        if (!rt_nccl_comm_ensure_bf16_bufs(st, pg, (size_t)in->numel * 2u, errcode, errbuf, errsz)) return false;
    }
    /* Compute -> Comm lightweight GPU event handoff (zero host sync).
     * Preserve prior ev_slot bookkeeping if compute_ready handoff fails before enqueueing. */
    CUresult er = st->cu.cuEventRecord(pg->nccl_ev_compute_ready, st->cu.stream);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord compute_ready failed (%d)", (int)er);
        return false;
    }
    er = st->cu.cuStreamWaitEvent(pg->nccl_comm_stream, pg->nccl_ev_compute_ready, 0u);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuStreamWaitEvent compute_ready failed (%d)", (int)er);
        return false;
    }
    if ((pg->nccl_waited_mask & (uint8_t)(1u << ev_slot)) != 0u) {
        int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
        if (!rt_nccl_comm_wait_event_bounded(st, pg, ev_slot, cap, true, errcode, errbuf, errsz)) return false;
        pg->nccl_waited_mask &= (uint8_t)~(1u << ev_slot);
        pg->nccl_waited_nstreams[ev_slot] = 0u;
        if (pg->nccl_waited_mask == 0u) pg->nccl_compute_waited = false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = false;
    if (pg->nccl_last_done_slot_plus1 == ev_slot + 1) pg->nccl_last_done_slot_plus1 = 0;
    CUstream cs = pg->nccl_comm_stream;
    if (in->numel > 0) {
        CUdeviceptr sb = do_cast ? pg->bf16_send_buf : in->dev_ptr;
        CUdeviceptr rb = do_cast ? pg->bf16_recv_buf : out->dev_ptr;
        ncclDataType_t wire_ndt = do_cast ? ncclBfloat16 : ndt;
        size_t elem_sz = do_cast ? 2u : rt_dtype_size(in->dtype);
        int64_t chunk = in->numel / (int64_t)W;
        size_t cbytes = (size_t)chunk * elem_sz;
        if (do_cast) {
            if (!rt_nccl_comm_launch_cast(st, pg->fn_f32_to_bf16, in->dev_ptr, sb,
                                          (uint64_t)in->numel, cs, errcode, errbuf, errsz)) {
                rt_nccl_comm_abort_drain(st, pg);
                return false;
            }
        }
        /* Local chunk async D2D copy on comm stream (strictly stream-ordered). */
        CUdeviceptr self_s = sb + (CUdeviceptr)((size_t)pg->rank * cbytes);
        CUdeviceptr self_d = rb + (CUdeviceptr)((size_t)pg->rank * cbytes);
        CUresult cr = st->cu.cuMemcpyDtoDAsync_v2(self_d, self_s, cbytes, cs);
        if (cr != CUDA_SUCCESS) {
            strcpy(errcode, "ERR_CUDA");
            snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC local copy failed (%d)", (int)cr);
            rt_nccl_comm_abort_drain(st, pg);
            return false;
        }
        if (W > 1) {
            bool ok = (g_nccl_p2p.ncclGroupStart() == ncclSuccess);
            if (ok) {
                for (int p = 0; ok && p < W; ++p) {
                    if (p == pg->rank) continue;
                    const void *sp = (const void *)(uintptr_t)(sb + (CUdeviceptr)((size_t)p * cbytes));
                    void *rp = (void *)(uintptr_t)(rb + (CUdeviceptr)((size_t)p * cbytes));
                    if (g_nccl_p2p.ncclSend(sp, (size_t)chunk, wire_ndt, p, pg->nccl_comm, cs) != ncclSuccess) ok = false;
                    if (ok && g_nccl_p2p.ncclRecv(rp, (size_t)chunk, wire_ndt, p, pg->nccl_comm, cs) != ncclSuccess) ok = false;
                }
                if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
            }
            if (!ok) {
                rt_nccl_comm_abort_drain(st, pg);
                strcpy(errcode, "ERR_DIST_NCCL");
                snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC NCCL grouped send/recv failed");
                return false;
            }
        }
        if (do_cast) {
            if (!rt_nccl_comm_launch_cast(st, pg->fn_bf16_to_f32, rb, out->dev_ptr,
                                          (uint64_t)in->numel, cs, errcode, errbuf, errsz)) {
                rt_nccl_comm_abort_drain(st, pg);
                return false;
            }
        }
    }
    er = st->cu.cuEventRecord(pg->nccl_ev_done[ev_slot], cs);
    if (er != CUDA_SUCCESS) {
        rt_nccl_comm_abort_drain(st, pg);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord comm_done[%d] failed (%d)", ev_slot, (int)er);
        return false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = true;
    pg->nccl_last_done_slot_plus1 = ev_slot + 1;
    return true;
}

/* Validates and computes prefix offsets for variable-size async AllToAllv splits.
 * Collective contract: callers must ensure pairwise cross-rank split and dtype symmetry
 * (rank_i.send_splits[j] == rank_j.recv_splits[i]) across all ranks in pg_id. */
static inline bool rt_nccl_comm_alltoallv_validate(RtState *st, RtDistGroup *pg,
                                                   uint64_t in_h, uint64_t out_h, int world_size,
                                                   const int64_t *send_splits, const int64_t *recv_splits,
                                                   bool wire_bf16, RtSlot **out_in, RtSlot **out_out,
                                                   int64_t *send_off, int64_t *recv_off,
                                                   int64_t *out_send_tot, int64_t *out_recv_tot,
                                                   ncclDataType_t *out_ndt, bool *out_do_cast, bool *out_need_p2p,
                                                   char *errcode, char *errbuf, size_t errsz) {
    int W = pg->world_size, r = pg->rank;
    if (W <= 0 || W > RT_DIST_MAX_WORLD || r < 0 || r >= W || world_size != W || !send_splits || !recv_splits) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC invalid world_size=%d (pg world=%d) or NULL splits",
                 world_size, W);
        return false;
    }
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC stale handle");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda || in->is_mmap || out->is_mmap || in->is_kv_pool || out->is_kv_pool) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC requires standard CUDA tensors");
        return false;
    }
    if (in->dtype != out->dtype) {
        strcpy(errcode, "ERR_DTYPE");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC input/output dtype mismatch");
        return false;
    }
    int64_t send_tot = 0, recv_tot = 0;
    bool need_p2p = false;
    for (int i = 0; i < W; ++i) {
        if (send_splits[i] < 0 || recv_splits[i] < 0) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC negative split at rank %d", i);
            return false;
        }
        send_off[i] = send_tot;
        recv_off[i] = recv_tot;
        if (__builtin_add_overflow(send_tot, send_splits[i], &send_tot) ||
            __builtin_add_overflow(recv_tot, recv_splits[i], &recv_tot)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC split sum overflow");
            return false;
        }
        if (i != r && (send_splits[i] > 0 || recv_splits[i] > 0)) need_p2p = true;
    }
    if (send_tot != in->numel || recv_tot != out->numel) {
        strcpy(errcode, "ERR_SHAPE");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC split totals (%" PRId64 ", %" PRId64 ") != numels (%" PRId64 ", %" PRId64 ")",
                 send_tot, recv_tot, in->numel, out->numel);
        return false;
    }
    if (send_splits[r] != recv_splits[r]) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC self send_split (%" PRId64 ") != self recv_split (%" PRId64 ")",
                 send_splits[r], recv_splits[r]);
        return false;
    }
    if ((send_tot > 0 || recv_tot > 0) &&
        (in_h == out_h || rt_nccl_dev_ranges_overlap(in->dev_ptr, in->nbytes, out->dev_ptr, out->nbytes))) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC requires non-overlapping in_h and out_h");
        return false;
    }
    if (send_splits[r] > 0 && !st->cu.cuMemcpyDtoDAsync_v2) {
        strcpy(errcode, "ERR_NO_CUDA");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC requires cuMemcpyDtoDAsync_v2");
        return false;
    }
    bool do_cast = wire_bf16 && (in->dtype == DT_F32);
    if (wire_bf16 && in->dtype != DT_F32 && in->dtype != DT_BF16) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC bf16 wire precision requires f32 or bf16 tensors");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!do_cast && !rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype for DIST_ALLTOALLV_ASYNC");
        return false;
    }
    if (need_p2p && W > RT_NCCL_PRECONNECT_MAX_WORLD) {
        strcpy(errcode, "ERR_UNSUPPORTED");
        snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC remote P2P requires world_size <= %d (preconnected channels)",
                 RT_NCCL_PRECONNECT_MAX_WORLD);
        return false;
    }
    if (need_p2p && !g_nccl_p2p.p2p_ok) {
        strcpy(errcode, "ERR_DIST_NCCL");
        snprintf(errbuf, errsz, "NCCL P2P symbols unavailable for DIST_ALLTOALLV_ASYNC");
        return false;
    }
    int64_t max_tot = (send_tot > recv_tot) ? send_tot : recv_tot;
    if (do_cast && max_tot > 0) {
        if ((uint64_t)max_tot > (SIZE_MAX / 2u)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC bf16 staging byte size overflow");
            return false;
        }
        if (!rt_nccl_comm_ensure_bf16_mod(st, pg, errcode, errbuf, errsz)) return false;
        if (!rt_nccl_comm_ensure_bf16_bufs(st, pg, (size_t)max_tot * 2u, errcode, errbuf, errsz)) return false;
    }
    *out_in = in;
    *out_out = out;
    *out_send_tot = send_tot;
    *out_recv_tot = recv_tot;
    *out_ndt = ndt;
    *out_do_cast = do_cast;
    *out_need_p2p = need_p2p;
    return true;
}

/* Generic variable-size NCCL AllToAllv on the dedicated async comm stream:
 *   - Enforces CUDA Graph capture safety (dist_reject_capture).
 *   - Uses compute->comm event handoff (nccl_ev_compute_ready) and records nccl_ev_done[ev_slot].
 *   - Performs stream-ordered local self-slice D2D copy and grouped ncclSend/ncclRecv for remote peers.
 *   - Collective contract: callers must ensure pairwise split/dtype symmetry across all ranks. */
static inline bool rt_nccl_comm_alltoallv_async(RtState *st, int pg_id, uint64_t in_h, uint64_t out_h,
                                                int world_size, const int64_t *send_splits, const int64_t *recv_splits,
                                                bool wire_bf16, int ev_slot,
                                                char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    if (ev_slot < 0 || ev_slot >= RT_NCCL_COMM_EV_SLOTS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "ev_slot %d out of range [0, %d)", ev_slot, RT_NCCL_COMM_EV_SLOTS);
        return false;
    }
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_nccl_comm_ensure_stream(st, pg, errcode, errbuf, errsz)) return false;

    RtSlot *in = NULL, *out = NULL;
    int64_t send_off[RT_DIST_MAX_WORLD], recv_off[RT_DIST_MAX_WORLD];
    int64_t send_tot = 0, recv_tot = 0;
    ncclDataType_t ndt = ncclFloat32;
    bool do_cast = false, need_p2p = false;
    if (!rt_nccl_comm_alltoallv_validate(st, pg, in_h, out_h, world_size, send_splits, recv_splits, wire_bf16,
                                         &in, &out, send_off, recv_off, &send_tot, &recv_tot, &ndt, &do_cast,
                                         &need_p2p, errcode, errbuf, errsz)) {
        return false;
    }

    CUresult er = st->cu.cuEventRecord(pg->nccl_ev_compute_ready, st->cu.stream);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord compute_ready failed (%d)", (int)er);
        return false;
    }
    er = st->cu.cuStreamWaitEvent(pg->nccl_comm_stream, pg->nccl_ev_compute_ready, 0u);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuStreamWaitEvent compute_ready failed (%d)", (int)er);
        return false;
    }
    if ((pg->nccl_waited_mask & (uint8_t)(1u << ev_slot)) != 0u) {
        int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
        if (!rt_nccl_comm_wait_event_bounded(st, pg, ev_slot, cap, true, errcode, errbuf, errsz)) return false;
        pg->nccl_waited_mask &= (uint8_t)~(1u << ev_slot);
        pg->nccl_waited_nstreams[ev_slot] = 0u;
        if (pg->nccl_waited_mask == 0u) pg->nccl_compute_waited = false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = false;
    if (pg->nccl_last_done_slot_plus1 == ev_slot + 1) pg->nccl_last_done_slot_plus1 = 0;
    CUstream cs = pg->nccl_comm_stream;
    int W = pg->world_size, r = pg->rank;
    if (send_tot > 0 || recv_tot > 0) {
        CUdeviceptr sb = do_cast ? pg->bf16_send_buf : in->dev_ptr;
        CUdeviceptr rb = do_cast ? pg->bf16_recv_buf : out->dev_ptr;
        ncclDataType_t wire_ndt = do_cast ? ncclBfloat16 : ndt;
        size_t elem_sz = do_cast ? 2u : rt_dtype_size(in->dtype);
        if (do_cast && send_tot > 0 &&
            !rt_nccl_comm_launch_cast(st, pg->fn_f32_to_bf16, in->dev_ptr, sb, (uint64_t)send_tot, cs,
                                      errcode, errbuf, errsz)) {
            rt_nccl_comm_abort_drain(st, pg);
            return false;
        }
        if (send_splits[r] > 0) {
            size_t self_bytes = (size_t)send_splits[r] * elem_sz;
            CUdeviceptr self_s = sb + (CUdeviceptr)((size_t)send_off[r] * elem_sz);
            CUdeviceptr self_d = rb + (CUdeviceptr)((size_t)recv_off[r] * elem_sz);
            CUresult cr = st->cu.cuMemcpyDtoDAsync_v2(self_d, self_s, self_bytes, cs);
            if (cr != CUDA_SUCCESS) {
                strcpy(errcode, "ERR_CUDA");
                snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC local copy failed (%d)", (int)cr);
                rt_nccl_comm_abort_drain(st, pg);
                return false;
            }
        }
        if (need_p2p) {
            bool ok = (g_nccl_p2p.ncclGroupStart() == ncclSuccess);
            if (ok) {
                for (int p = 0; ok && p < W; ++p) {
                    if (p == r) continue;
                    if (send_splits[p] > 0) {
                        const void *sp = (const void *)(uintptr_t)(sb + (CUdeviceptr)((size_t)send_off[p] * elem_sz));
                        if (g_nccl_p2p.ncclSend(sp, (size_t)send_splits[p], wire_ndt, p, pg->nccl_comm, cs) != ncclSuccess) {
                            ok = false;
                        }
                    }
                    if (ok && recv_splits[p] > 0) {
                        void *rp = (void *)(uintptr_t)(rb + (CUdeviceptr)((size_t)recv_off[p] * elem_sz));
                        if (g_nccl_p2p.ncclRecv(rp, (size_t)recv_splits[p], wire_ndt, p, pg->nccl_comm, cs) != ncclSuccess) {
                            ok = false;
                        }
                    }
                }
                if (g_nccl_p2p.ncclGroupEnd() != ncclSuccess) ok = false;
            }
            if (!ok) {
                rt_nccl_comm_abort_drain(st, pg);
                strcpy(errcode, "ERR_DIST_NCCL");
                snprintf(errbuf, errsz, "DIST_ALLTOALLV_ASYNC NCCL grouped send/recv failed");
                return false;
            }
        }
        if (do_cast && recv_tot > 0 &&
            !rt_nccl_comm_launch_cast(st, pg->fn_bf16_to_f32, rb, out->dev_ptr, (uint64_t)recv_tot, cs,
                                      errcode, errbuf, errsz)) {
            rt_nccl_comm_abort_drain(st, pg);
            return false;
        }
    }
    er = st->cu.cuEventRecord(pg->nccl_ev_done[ev_slot], cs);
    if (er != CUDA_SUCCESS) {
        rt_nccl_comm_abort_drain(st, pg);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord comm_done[%d] failed (%d)", ev_slot, (int)er);
        return false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = true;
    pg->nccl_last_done_slot_plus1 = ev_slot + 1;
    return true;
}

static bool rt_nccl_comm_allreduce_async(RtState *st, int pg_id, const char *op_str,
                                         uint64_t in_h, uint64_t out_h, bool wire_bf16, int ev_slot,
                                         char *errcode, char *errbuf, size_t errsz) {
    if (dist_reject_capture(st, errcode, errbuf, errsz)) return false;
    if (ev_slot < 0 || ev_slot >= RT_NCCL_COMM_EV_SLOTS) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "ev_slot %d out of range [0, %d)", ev_slot, RT_NCCL_COMM_EV_SLOTS);
        return false;
    }
    ncclRedOp_t nop = ncclSum;
    if (strcmp(op_str, "sum") == 0) nop = ncclSum;
    else if (strcmp(op_str, "mean") == 0 || strcmp(op_str, "avg") == 0) nop = ncclAvg;
    else if (strcmp(op_str, "max") == 0) nop = ncclMax;
    else {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC invalid op '%s'", op_str);
        return false;
    }
    RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
    if (!pg) return false;
    if (!rt_nccl_comm_ensure_stream(st, pg, errcode, errbuf, errsz)) return false;
    RtSlot *in = rt_lookup_handle(st, in_h);
    RtSlot *out = rt_lookup_handle(st, out_h);
    if (!in || !out) {
        strcpy(errcode, "ERR_STALE_HANDLE");
        snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC stale handle");
        return false;
    }
    if (!in->is_cuda || !out->is_cuda) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC requires CUDA tensors");
        return false;
    }
    if (in->dtype != out->dtype || in->numel != out->numel) {
        strcpy(errcode, "ERR_SHAPE");
        snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC input/output dtype or numel mismatch");
        return false;
    }
    bool do_cast = wire_bf16 && (in->dtype == DT_F32);
    if (wire_bf16 && in->dtype != DT_F32 && in->dtype != DT_BF16) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC bf16 wire precision requires f32 or bf16 tensors");
        return false;
    }
    ncclDataType_t ndt = ncclFloat32;
    if (!do_cast && !rt_dtype_to_nccl(in->dtype, &ndt)) {
        strcpy(errcode, "ERR_INVALID_ARG");
        snprintf(errbuf, errsz, "unsupported NCCL dtype for DIST_ALLREDUCE_ASYNC");
        return false;
    }
    if (do_cast && in->numel > 0) {
        if (!rt_nccl_comm_ensure_bf16_mod(st, pg, errcode, errbuf, errsz)) return false;
        if (!rt_nccl_comm_ensure_bf16_bufs(st, pg, (size_t)in->numel * 2u, errcode, errbuf, errsz)) return false;
    }
    /* Invalidate slot only after validation succeeds, just before enqueueing on the comm stream,
     * so an invalid call never clobbers an active in-flight op's event slot. */
    CUresult er = st->cu.cuEventRecord(pg->nccl_ev_compute_ready, st->cu.stream);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord compute_ready failed (%d)", (int)er);
        return false;
    }
    er = st->cu.cuStreamWaitEvent(pg->nccl_comm_stream, pg->nccl_ev_compute_ready, 0u);
    if (er != CUDA_SUCCESS) {
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuStreamWaitEvent compute_ready failed (%d)", (int)er);
        return false;
    }
    if ((pg->nccl_waited_mask & (uint8_t)(1u << ev_slot)) != 0u) {
        int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
        if (!rt_nccl_comm_wait_event_bounded(st, pg, ev_slot, cap, true, errcode, errbuf, errsz)) return false;
        pg->nccl_waited_mask &= (uint8_t)~(1u << ev_slot);
        pg->nccl_waited_nstreams[ev_slot] = 0u;
        if (pg->nccl_waited_mask == 0u) pg->nccl_compute_waited = false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = false;
    if (pg->nccl_last_done_slot_plus1 == ev_slot + 1) pg->nccl_last_done_slot_plus1 = 0;
    CUstream cs = pg->nccl_comm_stream;
    if (in->numel > 0) {
        CUdeviceptr sb = do_cast ? pg->bf16_send_buf : in->dev_ptr;
        CUdeviceptr rb = do_cast ? pg->bf16_recv_buf : out->dev_ptr;
        ncclDataType_t wire_ndt = do_cast ? ncclBfloat16 : ndt;
        if (do_cast) {
            if (!rt_nccl_comm_launch_cast(st, pg->fn_f32_to_bf16, in->dev_ptr, sb,
                                          (uint64_t)in->numel, cs, errcode, errbuf, errsz)) {
                rt_nccl_comm_abort_drain(st, pg);
                return false;
            }
        }
        if (pg->world_size == 1) {
            if (sb != rb) {
                size_t nbytes = do_cast ? (size_t)in->numel * 2u : in->nbytes;
                CUresult cr = CUDA_SUCCESS;
                if (st->cu.cuMemcpyDtoDAsync_v2) {
                    cr = st->cu.cuMemcpyDtoDAsync_v2(rb, sb, nbytes, cs);
                } else if (st->cu.cuMemcpyDtoD_v2) {
                    int64_t cap = pg->timeout_ms > 0 ? (int64_t)pg->timeout_ms : 30000;
                    if (!rt_nccl_comm_drain_bounded(st, pg, cap, true, errcode, errbuf, errsz)) return false;
                    cr = st->cu.cuMemcpyDtoD_v2(rb, sb, nbytes);
                } else {
                    strcpy(errcode, "ERR_NO_CUDA");
                    snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC requires cuMemcpyDtoDAsync_v2");
                    rt_nccl_comm_abort_drain(st, pg);
                    return false;
                }
                if (cr != CUDA_SUCCESS) {
                    strcpy(errcode, "ERR_CUDA");
                    snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC W=1 copy failed (%d)", (int)cr);
                    rt_nccl_comm_abort_drain(st, pg);
                    return false;
                }
            }
        } else {
            ncclResult_t nr = g_nccl.ncclAllReduce((const void *)(uintptr_t)sb, (void *)(uintptr_t)rb,
                                                   (size_t)in->numel, wire_ndt, nop, pg->nccl_comm, cs);
            if (nr != ncclSuccess) {
                rt_nccl_comm_abort_drain(st, pg);
                strcpy(errcode, "ERR_DIST_NCCL");
                snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC ncclAllReduce failed (%d)", (int)nr);
                return false;
            }
        }
        if (do_cast) {
            if (!rt_nccl_comm_launch_cast(st, pg->fn_bf16_to_f32, rb, out->dev_ptr,
                                          (uint64_t)in->numel, cs, errcode, errbuf, errsz)) {
                rt_nccl_comm_abort_drain(st, pg);
                return false;
            }
        }
    }
    er = st->cu.cuEventRecord(pg->nccl_ev_done[ev_slot], cs);
    if (er != CUDA_SUCCESS) {
        rt_nccl_comm_abort_drain(st, pg);
        strcpy(errcode, "ERR_CUDA");
        snprintf(errbuf, errsz, "cuEventRecord comm_done[%d] failed (%d)", ev_slot, (int)er);
        return false;
    }
    pg->nccl_ev_done_recorded[ev_slot] = true;
    pg->nccl_last_done_slot_plus1 = ev_slot + 1;
    return true;
}

/* -------------------------------------------------------------------------
 * Wire dispatch (0 = not a P2P verb, 1 = OK with payload, -1 = error)
 * ------------------------------------------------------------------------- */

static int rt_nccl_p2p_try_dispatch(RtState *st, const char *verb, char **toks, int ntoks,
                                    char *payload, size_t payload_sz,
                                    char *errcode, char *errbuf, size_t errsz) {
    if (strncmp(verb, "DIST_", 5) != 0) return 0;
    payload[0] = '\0';
    int pg_id = 0;
    int64_t seq = 0;
    uint64_t out_h = 0;
    if (strcmp(verb, "DIST_SEND") == 0) {
        int peer = 0;
        uint64_t in_h = 0;
        if (ntoks != 7 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_i64(toks[4], &seq) ||
            !rt_parse_int(toks[5], &peer) || !rt_parse_u64(toks[6], &in_h) || peer < 0) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_SEND expects pg seq peer in_h");
            return -1;
        }
        if (!rt_nccl_sendrecv(st, pg_id, peer, in_h, -1, DT_F32, 0, &out_h, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_RECV") == 0) {
        int peer = 0;
        int64_t numel = 0;
        RtDtype dt;
        if (ntoks != 8 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_i64(toks[4], &seq) ||
            !rt_parse_int(toks[5], &peer) || !rt_parse_dtype(toks[6], &dt) ||
            !rt_parse_i64(toks[7], &numel) || peer < 0) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_RECV expects pg seq peer dtype numel");
            return -1;
        }
        if (!rt_nccl_sendrecv(st, pg_id, -1, 0, peer, dt, numel, &out_h, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "%" PRIu64, out_h);
        return 1;
    }
    if (strcmp(verb, "DIST_SENDRECV") == 0) {
        int sp = 0, rp = 0;
        uint64_t in_h = 0;
        int64_t numel = 0;
        RtDtype dt;
        if (ntoks != 10 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_i64(toks[4], &seq) ||
            !rt_parse_int(toks[5], &sp) || !rt_parse_u64(toks[6], &in_h) ||
            !rt_parse_int(toks[7], &rp) || !rt_parse_dtype(toks[8], &dt) ||
            !rt_parse_i64(toks[9], &numel)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_SENDRECV expects pg seq send_peer in_h recv_peer dtype numel");
            return -1;
        }
        if (!rt_nccl_sendrecv(st, pg_id, sp, in_h, rp, dt, numel, &out_h, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "%" PRIu64, out_h);
        return 1;
    }
    if (strcmp(verb, "DIST_ALLTOALL") == 0) {
        uint64_t in_h = 0, dst_h = 0;
        if ((ntoks != 6 && ntoks != 7) || !rt_parse_int(toks[3], &pg_id) || !rt_parse_i64(toks[4], &seq) ||
            !rt_parse_u64(toks[5], &in_h) || (ntoks == 7 && (!rt_parse_u64(toks[6], &dst_h) || dst_h == 0))) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_ALLTOALL expects pg seq in_h [dst_h]");
            return -1;
        }
        if (!rt_nccl_alltoall(st, pg_id, seq, in_h, dst_h, &out_h, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "%" PRIu64, out_h);
        return 1;
    }
    if (strcmp(verb, "DIST_SPLIT") == 0) {
        int new_id = 0, color = 0, key = 0, sub_rank = -1, sub_world = 0;
        if (ntoks != 7 || !rt_parse_int(toks[3], &pg_id) || !rt_parse_int(toks[4], &new_id) ||
            !rt_parse_int(toks[5], &color) || !rt_parse_int(toks[6], &key)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_SPLIT expects parent_pg new_pg color key");
            return -1;
        }
        if (!rt_nccl_split(st, pg_id, new_id, color, key, &sub_rank, &sub_world, errcode, errbuf, errsz)) {
            return -1;
        }
        snprintf(payload, payload_sz, "%d %d %d", sub_rank >= 0 ? new_id : -1, sub_rank, sub_world);
        return 1;
    }
    if (strcmp(verb, "DIST_P2P_AR_INIT") == 0) {
        uint64_t max_b = 0;
        if ((ntoks != 4 && ntoks != 5) || !rt_parse_int(toks[3], &pg_id) ||
            (ntoks == 5 && !rt_parse_u64(toks[4], &max_b))) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_P2P_AR_INIT expects pg [max_bytes]");
            return -1;
        }
        return rt_p2p_ar_init(st, pg_id, (size_t)max_b, payload, payload_sz, errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "DIST_P2P_AR_INFO") == 0) {
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_P2P_AR_INFO expects pg");
            return -1;
        }
        if (!rt_dist_group_live(pg_id)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid or inactive pg_id %d", pg_id);
            return -1;
        }
        const RtDistGroup *pg = &g_dist_groups[pg_id];
        uint32_t tmo_hit = g_nccl_p2p.ctrl_host[pg_id] ? __atomic_load_n(&g_nccl_p2p.ctrl_host[pg_id][1], __ATOMIC_ACQUIRE) : 0u;
        uint32_t stale_hit = g_nccl_p2p.ctrl_host[pg_id] ? __atomic_load_n(&g_nccl_p2p.ctrl_host[pg_id][2], __ATOMIC_ACQUIRE) : 0u;
        snprintf(payload, payload_sz, "p2p=%d mode=%s world=%d rank=%d max_bytes=%zu ctas=%u timeout_hit=%u stale_replays=%u",
                 pg->p2p_ar_ready ? 1 : 0, pg->p2p_ar_ready ? (pg->p2p_is_shm ? "shm" : "ipc") : "none",
                 pg->world_size, pg->rank, pg->p2p_max_bytes, RT_P2P_AR_CTAS, tmo_hit, stale_hit);
        return 1;
    }
    if (strcmp(verb, "DIST_P2P_ALLREDUCE") == 0) {
        uint64_t in_h = 0, dst_h = 0;
        if (ntoks != 7 || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &dst_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_P2P_ALLREDUCE expects pg in_h out_h op");
            return -1;
        }
        return rt_p2p_allreduce_stream(st, pg_id, in_h, dst_h, toks[6], payload, payload_sz,
                                       errcode, errbuf, errsz) ? 1 : -1;
    }
    if (strcmp(verb, "DIST_P2P_AR_FREE") == 0) {
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_P2P_AR_FREE expects pg");
            return -1;
        }
        if (dist_reject_capture(st, errcode, errbuf, errsz)) return -1;
        RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
        if (!pg) return -1;
        if (!rt_p2p_ar_free_group(st, pg, true, 0, errcode, errbuf, errsz)) {
            return -1;
        }
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_FAULT") == 0) {
        int kind = RT_DIST_FAULT_NONE, frank = -1;
        if (ntoks != 4 || !rt_dist_fault_parse(toks[3], &kind, &frank)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_FAULT expects valid fault spec");
            return -1;
        }
        g_dist_fault.armed_kind = kind;
        g_dist_fault.armed_rank = frank;
        snprintf(payload, payload_sz, "armed=%s", toks[3]);
        return 1;
    }
    if (strcmp(verb, "DIST_COMM_STREAM_INIT") == 0) {
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_COMM_STREAM_INIT expects pg");
            return -1;
        }
        if (dist_reject_capture(st, errcode, errbuf, errsz)) return -1;
        RtDistGroup *pg = rt_dist_get_group(pg_id, errcode, errbuf, errsz);
        if (!pg) return -1;
        if (!rt_nccl_comm_ensure_stream(st, pg, errcode, errbuf, errsz)) return -1;
        if (!rt_nccl_comm_ensure_bf16_mod(st, pg, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "ready=1");
        return 1;
    }
    if (strcmp(verb, "DIST_ALLTOALL_ASYNC") == 0) {
        uint64_t in_h = 0, dst_h = 0;
        bool wire_bf16 = false;
        int ev_slot = 0;
        if ((ntoks < 6 || ntoks > 8) || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[4], &in_h) || !rt_parse_u64(toks[5], &dst_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC expects pg in_h out_h [wire_prec] [ev_slot]");
            return -1;
        }
        if (ntoks >= 7 && !rt_nccl_comm_parse_wire_prec(toks[6], &wire_bf16, errcode, errbuf, errsz)) return -1;
        if (ntoks == 8 && !rt_parse_int(toks[7], &ev_slot)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_ALLTOALL_ASYNC invalid ev_slot");
            return -1;
        }
        if (!rt_nccl_comm_alltoall_async(st, pg_id, in_h, dst_h, wire_bf16, ev_slot, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_ALLREDUCE_ASYNC") == 0) {
        uint64_t in_h = 0, dst_h = 0;
        bool wire_bf16 = false;
        int ev_slot = 0;
        if ((ntoks < 7 || ntoks > 9) || !rt_parse_int(toks[3], &pg_id) ||
            !rt_parse_u64(toks[5], &in_h) || !rt_parse_u64(toks[6], &dst_h)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC expects pg op in_h out_h [wire_prec] [ev_slot]");
            return -1;
        }
        if (ntoks >= 8 && !rt_nccl_comm_parse_wire_prec(toks[7], &wire_bf16, errcode, errbuf, errsz)) return -1;
        if (ntoks == 9 && !rt_parse_int(toks[8], &ev_slot)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_ALLREDUCE_ASYNC invalid ev_slot");
            return -1;
        }
        if (!rt_nccl_comm_allreduce_async(st, pg_id, toks[4], in_h, dst_h, wire_bf16, ev_slot,
                                          errcode, errbuf, errsz)) {
            return -1;
        }
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_COMM_WAIT") == 0) {
        int ev_slot = 0;
        if ((ntoks != 4 && ntoks != 5) || !rt_parse_int(toks[3], &pg_id) ||
            (ntoks == 5 && !rt_parse_int(toks[4], &ev_slot))) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_COMM_WAIT expects pg [ev_slot]");
            return -1;
        }
        if (!rt_nccl_comm_wait(st, pg_id, ev_slot, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_COMM_SYNC") == 0) {
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_COMM_SYNC expects pg");
            return -1;
        }
        if (!rt_nccl_comm_sync(st, pg_id, errcode, errbuf, errsz)) return -1;
        snprintf(payload, payload_sz, "0");
        return 1;
    }
    if (strcmp(verb, "DIST_PG_INFO") == 0) {
        if (ntoks != 4 || !rt_parse_int(toks[3], &pg_id)) {
            strcpy(errcode, "ERR_PARSE");
            snprintf(errbuf, errsz, "DIST_PG_INFO expects pg");
            return -1;
        }
        if (!rt_dist_group_live(pg_id)) {
            strcpy(errcode, "ERR_INVALID_ARG");
            snprintf(errbuf, errsz, "invalid or inactive pg_id %d", pg_id);
            return -1;
        }
        const RtDistGroup *pg = &g_dist_groups[pg_id];
        rt_nccl_p2p_resolve(st);
        int live = 0;
        for (int i = 0; i < RT_MAX_DIST_GROUPS; ++i) live += rt_dist_group_live(i) ? 1 : 0;
        char osb[320] = {0};
        rt_os_pg_info(st, pg, osb, sizeof(osb));
        snprintf(payload, payload_sz, "rank=%d world=%d backend=%s aborted=%d nccl_version=%d p2p=%d live_groups=%d"
                 " comm_stream=%d graph_ok=%u%s", pg->rank, pg->world_size, pg->is_nccl ? "nccl" : "tcp",
                 pg->aborted ? 1 : 0, g_nccl_p2p.version, g_nccl_p2p.p2p_ok ? 1 : 0, live,
                 pg->nccl_comm_stream ? 1 : 0, pg->fx_graph_ok, osb);
        return 1;
    }
    return 0;
}

#endif /* ALIEN_ML_RT_NCCL_P2P_H */
