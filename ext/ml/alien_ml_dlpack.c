/* Zero-copy DLPack / raw-CUdeviceptr + caller-stream implementation for libalien_ml_rt.so.
 *
 * Included by ext/ml/alien_ml_rt_lib.c so all alien_ml_dlpack_* symbols share the in-process
 * runtime lock, CUDA context binding, slot table, and compiled plan executor with zero IPC.
 */

#include "rt_dlpack.h"

/* Maps a legacy DLPack DLDataType to Alien's RtDtype. Returns false if unsupported. */
static bool dlp_dtype_from_dlpack(RtDLDataType dt, RtDtype *out) {
    if (dt.lanes != 1) return false;
    if (dt.code == 2 && dt.bits == 32) { *out = DT_F32; return true; }
    if (dt.code == 2 && dt.bits == 64) { *out = DT_F64; return true; }
    if (dt.code == 0 && dt.bits == 32) { *out = DT_I32; return true; }
    if (dt.code == 1 && dt.bits == 32) { *out = DT_U32; return true; }
    if (dt.code == 0 && dt.bits == 64) { *out = DT_I64; return true; }
    if (dt.code == 1 && dt.bits == 64) { *out = DT_U64; return true; }
    if (dt.code == 6 && dt.bits == 8)  { *out = DT_BOOL; return true; }
    if (dt.code == 2 && dt.bits == 16) { *out = DT_F16; return true; }
    if (dt.code == 4 && dt.bits == 16) { *out = DT_BF16; return true; }
    if (dt.code == 1 && dt.bits == 8)  { *out = DT_U8; return true; }
    return false;
}

/* True when a non-empty caller buffer address is a multiple of its element size. Runtime kernels read and
 * write typed elements (float, int64_t, vector lanes) straight through these pointers, so a misaligned one
 * is undefined behavior in every CPU kernel; from_dlpack, wrap_cuda, rebind_cuda and plan_run_ptrs refuse it. */
static bool dlp_ptr_aligned(uint64_t addr, size_t nbytes, size_t elem) {
    return nbytes == 0 || elem <= 1 || (addr % (uint64_t)elem) == 0;
}

/* True when a non-empty caller buffer byte range [addr, addr + nbytes) does not wrap the address space. */
static bool dlp_ptr_range_ok(uint64_t addr, size_t nbytes, bool is_cuda) {
    if (nbytes == 0) return true;
    uint64_t limit = is_cuda ? UINT64_MAX : (uint64_t)UINTPTR_MAX;
    return addr <= limit && (uint64_t)nbytes <= limit - addr;
}

/* Deleter trampoline invoked from rt_free_slot_idx when an owned DLPack slot is freed. */
static void dlp_release_managed_tensor(void *ctx) {
    RtDLManagedTensor *mt = (RtDLManagedTensor *)ctx;
    if (mt && mt->deleter) mt->deleter(mt);
}

/* Allocates a slot table entry pointing at caller-owned device or host memory (zero copy). */
static int32_t dlp_alloc_external_slot(RtState *st, RtDtype dt, int64_t numel, bool is_cuda,
                                       void *host_ptr, CUdeviceptr dev_ptr,
                                       void (*free_fn)(void *), void *free_ctx, uint64_t *out_h) {
    size_t es = rt_dtype_size(dt);
    size_t nbytes = 0;
    if (es == 0 || numel < 0 || __builtin_mul_overflow((size_t)numel, es, &nbytes) || nbytes > RT_MAX_SLOT_BYTES) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG bad external tensor dtype or numel");
    }
    if (numel > 0 && (is_cuda ? (dev_ptr == 0) : (host_ptr == NULL))) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL external pointer with nonzero numel");
    }
    uint64_t ext_addr = is_cuda ? (uint64_t)dev_ptr : (uint64_t)(uintptr_t)host_ptr;
    if (!dlp_ptr_aligned(ext_addr, nbytes, es)) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG misaligned external tensor pointer");
    }
    if (!dlp_ptr_range_ok(ext_addr, nbytes, is_cuda)) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG external tensor address range overflow");
    }
    int slot = st->free_slot_head ? st->free_slot_head : st->last_new_slot + 1;
    if (slot >= RT_MAX_SLOTS) {
        return ffi_fail(RT_FFI_E_OOM, "ERR_OOM slot table full");
    }
    RtSlot *s = &st->slots[slot];
    if (st->free_slot_head) st->free_slot_head = s->next_free;
    else st->last_new_slot = slot;
    s->gen = rt_advance_gen(s->gen == 0 ? st->handle_seed : s->gen);
    s->in_use = true;
    s->next_free = 0;
    s->epoch = st->epoch_depth;
    s->dtype = dt;
    s->numel = numel;
    s->nbytes = nbytes;
    s->alloc_bytes = 0;
    s->is_cuda = is_cuda;
    s->is_kv_pool = false;
    s->is_vocab = false;
    s->arena_owned = false;
    s->is_mmap = false;
    s->mmap_writable = false;
    s->is_metal = false;
    s->metal_handle = 0;
    s->is_external = true;
    s->ext_free_fn = free_fn;
    s->ext_free_ctx = free_ctx;
    s->host_ptr = is_cuda ? NULL : host_ptr;
    s->dev_ptr = is_cuda ? dev_ptr : 0;
    s->dl_pin = NULL;
    s->last_use_epoch = st->comp_epoch ? st->comp_epoch : 1u;
    st->active_handles++;
    st->active_bytes += nbytes;
    if (st->active_bytes > st->peak_bytes) st->peak_bytes = st->active_bytes;
    *out_h = rt_make_handle(slot, s->gen);
    return RT_FFI_OK;
}

/* Synchronizes an arbitrary CUDA stream, including legacy default stream NULL (0). */
static bool dlp_sync_stream(RtState *st, CUstream stream) {
    if (!st->is_cuda || !st->cu.loaded || !st->cu.cuStreamSynchronize) return true;
    if (st->cu.cuStreamSynchronize(stream) != CUDA_SUCCESS) {
        st->poisoned = true;
        return false;
    }
    st->cuda_syncs++;
    return true;
}

/* Switches st->cu.stream (and cuBLAS handle if loaded) to target stream. */
static bool dlp_switch_stream(RtState *st, CUstream target) {
    if (!st->is_cuda || !st->cu.loaded) return true;
    if (st->cu.stream == target) return true;
    if (st->cublas.loaded && st->cublas.handle && st->cublas.cublasSetStream_v2) {
        if (rt_cublas_set_stream(st, target) != CUBLAS_STATUS_SUCCESS) return false;
    }
    st->cu.stream = target;
    return true;
}

/* Returns true when two byte ranges overlap on the same address space (wraparound-safe). */
static bool dlp_ranges_overlap(uint64_t a, size_t na, uint64_t b, size_t nb) {
    if (na == 0 || nb == 0 || a == 0 || b == 0) return false;
    return (a <= b) ? (b - a < (uint64_t)na) : (a - b < (uint64_t)nb);
}

/* Validates caller input/output pointer descriptors and fills synthetic RtSlots for inputs. */
static int32_t dlp_validate_ptr_args(const RtState *st, const RtCompiledPlan *pl,
                                     int32_t n_in, const RtDlPtrArg *inputs,
                                     int32_t n_out, const RtDlPtrArg *outputs,
                                     RtSlot *in_slots, RtSlot **in_ptrs,
                                     size_t *out_nbytes) {
    if (n_in != pl->n_inputs || n_out != pl->n_outputs) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG plan expects %d inputs / %d outputs, got %d / %d",
                        pl->n_inputs, pl->n_outputs, (int)n_in, (int)n_out);
    }
    if ((n_in > 0 && inputs == NULL) || (n_out > 0 && outputs == NULL)) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL inputs or outputs array");
    }
    for (int32_t i = 0; i < n_in; ++i) {
        if (inputs[i].dtype < 0 || inputs[i].dtype > (int32_t)DT_U8 || inputs[i].numel < 0) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG bad input[%d] dtype or numel", (int)i);
        }
        RtDtype dt = (RtDtype)inputs[i].dtype;
        size_t es = rt_dtype_size(dt), nb = 0;
        if (es == 0 || __builtin_mul_overflow((size_t)inputs[i].numel, es, &nb) || nb > RT_MAX_SLOT_BYTES) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG input[%d] byte size overflow", (int)i);
        }
        if (nb > 0 && inputs[i].dev_ptr == 0) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL pointer on input[%d]", (int)i);
        }
        if (!dlp_ptr_aligned(inputs[i].dev_ptr, nb, es)) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG misaligned pointer on input[%d]", (int)i);
        }
        if (!dlp_ptr_range_ok(inputs[i].dev_ptr, nb, st->is_cuda)) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG address range overflow on input[%d]", (int)i);
        }
        RtSlot *s = &in_slots[i];
        memset(s, 0, sizeof(*s));
        s->in_use = true;
        s->is_external = true;
        s->is_cuda = st->is_cuda;
        s->dtype = dt;
        s->numel = inputs[i].numel;
        s->nbytes = nb;
        s->alloc_bytes = nb;
        s->dev_ptr = st->is_cuda ? (CUdeviceptr)inputs[i].dev_ptr : 0;
        s->host_ptr = st->is_cuda ? NULL : (void *)(uintptr_t)inputs[i].dev_ptr;
        in_ptrs[i] = s;
    }
    for (int32_t j = 0; j < n_out; ++j) {
        if (outputs[j].dtype < 0 || outputs[j].dtype > (int32_t)DT_U8 || outputs[j].numel < 0) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG bad output[%d] dtype or numel", (int)j);
        }
        RtDtype dt = (RtDtype)outputs[j].dtype;
        size_t es = rt_dtype_size(dt), nb = 0;
        if (es == 0 || __builtin_mul_overflow((size_t)outputs[j].numel, es, &nb) || nb > RT_MAX_SLOT_BYTES) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG output[%d] byte size overflow", (int)j);
        }
        if (nb > 0 && outputs[j].dev_ptr == 0) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL pointer on output[%d]", (int)j);
        }
        if (!dlp_ptr_aligned(outputs[j].dev_ptr, nb, es)) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG misaligned pointer on output[%d]", (int)j);
        }
        if (!dlp_ptr_range_ok(outputs[j].dev_ptr, nb, st->is_cuda)) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG address range overflow on output[%d]", (int)j);
        }
        out_nbytes[j] = nb;
    }
    return RT_FFI_OK;
}

/* CR11-W5: true when output j has a source after a launch: its staging buffer, or (released after a
 * patched first launch) an owning entry the patch table can re-stage on demand. */
static bool dlp_cg_out_ok(const RtCompiledPlan *pl, int j) {
    if (rt_plan_cg_out_src(pl, j)) return true;
    int s = pl->cg_out_src[j];
    return s >= 0 && s <= j && s < pl->cg_n_out && pl->cg_patch && pl->cg_patch->ok[pl->cg_n_in + s];
}

/* CR11-W5: per-output patch targets of a DLPack launch. Output j is written in place only when the
 * plan has a patch table, the caller buffer is cuMemAlloc-aligned, resident on this device, and
 * shares no byte with any input or other output (in-place updates stay staged, copied after the
 * graph ran); every other entry is 0 (staged). */
static const CUdeviceptr *dlp_cg_patch_dsts(const RtState *st, const RtCompiledPlan *pl, int32_t n_in,
                                            RtSlot *const *in_ptrs, int32_t n_out, const RtDlPtrArg *outputs,
                                            const size_t *out_nbytes) {
    static CUdeviceptr dst[RT_PLAN_MAX_IO];
    for (int32_t j = 0; j < n_out; ++j) {
        uint64_t v = outputs[j].dev_ptr;
        bool ok = pl->cg_patch && v != 0 && out_nbytes[j] > 0 && v % RT_CGP_ALIGN == 0;
        for (int32_t i = 0; ok && i < n_in; ++i)
            ok = !dlp_ranges_overlap(v, out_nbytes[j], in_ptrs[i]->dev_ptr, in_ptrs[i]->nbytes);
        for (int32_t k = 0; ok && k < n_out; ++k)
            ok = k == j || !dlp_ranges_overlap(v, out_nbytes[j], outputs[k].dev_ptr, out_nbytes[k]);
        ok = ok && rt_cgp_ptr_device(st, pl->cg_patch, (CUdeviceptr)v, out_nbytes[j]);
        dst[j] = ok ? (CUdeviceptr)v : 0;
    }
    return dst;
}

/* Validates output descriptors against captured plan output metadata before launching. */
static bool dlp_cg_check_outputs(const RtCompiledPlan *pl, int32_t n_out, const RtDlPtrArg *outputs,
                                 const size_t *out_nbytes, char *errbuf, size_t errsz) {
    for (int32_t j = 0; j < n_out; ++j) {
        if ((int)pl->cg_out_dtype[j] != outputs[j].dtype || pl->cg_out_numel[j] != outputs[j].numel ||
            pl->cg_out_nbytes[j] != out_nbytes[j]) {
            snprintf(errbuf, errsz, "output[%d] shape/dtype mismatch (plan numel=%" PRId64 " dt=%d)",
                     (int)j, pl->cg_out_numel[j], (int)pl->cg_out_dtype[j]);
            return false;
        }
        if (out_nbytes[j] > 0 && (!dlp_cg_out_ok(pl, (int)j) || outputs[j].dev_ptr == 0)) {
            snprintf(errbuf, errsz, "invalid CUDA Graph output buffer at %d", (int)j);
            return false;
        }
    }
    return true;
}

/* Copies plan CUDA Graph outputs directly into caller device pointers (skipping exact self-matches). */
static bool dlp_cg_copy_outputs_to_ptrs(RtState *st, RtCompiledPlan *pl,
                                        int32_t n_out, const RtDlPtrArg *outputs,
                                        const size_t *out_nbytes, char *errbuf, size_t errsz) {
    static CUdeviceptr dst[RT_PLAN_MAX_IO];
    if (!dlp_cg_check_outputs(pl, n_out, outputs, out_nbytes, errbuf, errsz)) return false;
    for (int32_t j = 0; j < n_out; ++j) dst[j] = (CUdeviceptr)outputs[j].dev_ptr;
    /* CR11-W5: outputs the graph wrote in place are skipped, duplicates read their owner's location. */
    return rt_plan_cg_copy_outputs_to(st, pl, dst);
}

/* Runs the steady-state CUDA Graph replay directly on caller_stream with zero sync when async. */
static int32_t dlp_cg_replay(RtState *st, RtCompiledPlan *pl, CUstream caller_stream,
                             RtSlot *const *in_ptrs, int32_t n_out, const RtDlPtrArg *outputs,
                             const size_t *out_nbytes, bool async, bool *fallback_eager) {
    *fallback_eager = false;
    char errbuf[256] = {0};
    if (!dlp_cg_check_outputs(pl, n_out, outputs, out_nbytes, errbuf, sizeof(errbuf))) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG %s", errbuf);
    }
    if (pl->cg_async_pending && !rt_plan_async_wait_stream(st, pl, caller_stream)) {
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED async join before replay failed");
    }
    CUstream saved = st->cu.stream;
    st->cu.stream = caller_stream;
    bool launched = false;
    /* CR11-W5: patched inputs / outputs are bound to the caller's buffers instead of staged. */
    if (!rt_plan_cg_stage_io(st, pl, in_ptrs,
                             dlp_cg_patch_dsts(st, pl, pl->cg_n_in, in_ptrs, n_out, outputs, out_nbytes)))
        goto replay_fail;
    launched = true;
    if (st->cu.cuGraphLaunch(pl->cg_exec, caller_stream) != CUDA_SUCCESS) goto replay_fail;
    if (!dlp_cg_copy_outputs_to_ptrs(st, pl, n_out, outputs, out_nbytes, errbuf, sizeof(errbuf))) goto replay_fail;
    st->cu.stream = saved;
    if (async) {
        st->cu.stream = caller_stream;
        rt_plan_async_mark(st, pl);
        st->cu.stream = saved;
    } else {
        if (!dlp_sync_stream(st, caller_stream)) {
            return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED cuStreamSynchronize after replay failed");
        }
        pl->cg_async_pending = false;
        pl->cg_async_stream = NULL;
        pl->cg_async_ev_recorded = false;
    }
    pl->cg_replays++;
    rt_plan_cg_track_ptrs(pl, in_ptrs, pl->cg_n_in);
    return RT_FFI_OK;

replay_fail:
    st->cu.stream = saved;
    (void)dlp_sync_stream(st, caller_stream);
    rt_plan_cg_destroy(st, pl);
    pl->cg_disabled = true;
    rt_plan_scratch_mark_dirty(pl);
    if (st->poisoned || (launched && pl->cg_mutates_ext)) {
        st->poisoned = true;
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED CUDA Graph replay failed");
    }
    *fallback_eager = true;
    return RT_FFI_OK;
}

/* Pre-arms RT_DLPACK_ARG_STATIC inputs for immediate zero-copy binding on the first capture,
 * skipping any input that overlaps a caller output buffer. */
static void dlp_prearm_static_inputs(RtCompiledPlan *pl, int32_t n_in, const RtDlPtrArg *inputs,
                                     const RtSlot *in_slots, int32_t n_out, const RtDlPtrArg *outputs,
                                     const size_t *out_nbytes) {
    if (!pl->cg_bind_enable) return;
    for (int32_t i = 0; i < n_in; ++i) {
        if (!(inputs[i].flags & RT_DLPACK_ARG_STATIC) || pl->cg_bind_never[i] || inputs[i].dev_ptr == 0) continue;
        bool aliases_out = false;
        for (int32_t j = 0; j < n_out; ++j) {
            if (dlp_ranges_overlap(inputs[i].dev_ptr, in_slots[i].nbytes, outputs[j].dev_ptr, out_nbytes[j])) {
                aliases_out = true;
                break;
            }
        }
        if (aliases_out) continue;
        pl->cg_bind_want[i] = true;
        pl->cg_last_ptr[i] = (CUdeviceptr)inputs[i].dev_ptr;
        pl->cg_ptr_streak[i] = RT_PLAN_BIND_STREAK;
    }
}

/* Detaches captured register buffers into plan-owned cg_out_bufs and cg_scratch_bufs.
 * Returns false if scratch capacity RT_PLAN_MAX_CG_BUFS overflowed (overflowed buffers are freed via st). */
static bool dlp_cg_detach_buffers(RtState *st, RtCompiledPlan *pl, uint64_t *reg_h,
                                  RtSlot *const *in_ptrs, int32_t n_in) {
    static int detached_for_reg[RT_PLAN_MAX_OPS];
    static bool is_out[RT_PLAN_MAX_OPS];
    memset(is_out, 0, (size_t)pl->n_ops * sizeof(bool));
    for (int j = 0; j < pl->n_outputs; ++j) is_out[pl->out_regs[j]] = true;
    for (int i = 0; i < pl->n_ops; ++i) detached_for_reg[i] = -1;
    for (int j = 0; j < pl->n_outputs; ++j) {
        int ri = pl->out_regs[j];
        pl->cg_out_src[j] = j;
        if (detached_for_reg[ri] >= 0) {
            int src = detached_for_reg[ri];
            pl->cg_out_src[j] = src;
            pl->cg_out_bufs[j] = pl->cg_out_bufs[src];
            pl->cg_out_nbytes[j] = pl->cg_out_nbytes[src];
            pl->cg_out_numel[j] = pl->cg_out_numel[src];
            pl->cg_out_dtype[j] = pl->cg_out_dtype[src];
            pl->cg_out_bufs[j].dev_ptr = 0;
            pl->cg_out_bufs[j].alloc_bytes = 0;
            continue;
        }
        RtSlot *os = rt_lookup_handle(st, reg_h[ri]);
        if (os) {
            pl->cg_out_bufs[j].dev_ptr = os->dev_ptr;
            pl->cg_out_bufs[j].alloc_bytes = os->alloc_bytes;
            pl->cg_out_nbytes[j] = os->nbytes;
            pl->cg_out_numel[j] = os->numel;
            pl->cg_out_dtype[j] = os->dtype;
            os->dev_ptr = 0; os->alloc_bytes = 0; os->nbytes = 0;
            rt_free_slot_idx(st, rt_handle_slot(reg_h[ri]));
            detached_for_reg[ri] = j;
            reg_h[ri] = 0;
        }
    }
    pl->cg_n_out = pl->n_outputs;
    bool overflow = false;
    for (int i = 0; i < pl->n_ops; ++i) {
        if (is_out[i] || !reg_h[i]) continue;
        RtSlot *rs = rt_lookup_handle(st, reg_h[i]);
        if (rs) {
            if (pl->cg_n_scratch < RT_PLAN_MAX_CG_BUFS) {
                pl->cg_scratch_bufs[pl->cg_n_scratch].dev_ptr = rs->dev_ptr;
                pl->cg_scratch_bufs[pl->cg_n_scratch].alloc_bytes = rs->alloc_bytes;
                pl->cg_n_scratch++;
                rs->dev_ptr = 0; rs->alloc_bytes = 0; rs->nbytes = 0;
            } else {
                overflow = true;
            }
            rt_free_slot_idx(st, rt_handle_slot(reg_h[i]));
        }
        reg_h[i] = 0;
    }
    pl->cg_captured = true;
    pl->cg_tf32 = st->tf32;
    pl->cg_captures++;
    bool any_bound = false;
    for (int i = 0; i < pl->cg_n_in; ++i) any_bound = any_bound || pl->cg_in_bound[i];
    if (any_bound) pl->cg_binds++;
    pl->cg_bind_pending = false;
    rt_plan_cg_track_ptrs(pl, in_ptrs, n_in);
    return !overflow;
}

/* Restores st->cu_pool from saved_pool; frees isolated capture-pool blocks when safe (not poisoned). */
static void dlp_restore_pool(RtState *st, const CudaPoolEntry *saved_pool,
                             int saved_pool_len, size_t saved_pool_bytes, bool free_isolated) {
    if (free_isolated && !st->poisoned) {
        for (int p = 0; p < st->cu_pool_len; ++p) {
            if (st->cu_pool[p].dev_ptr) (void)st->cu.cuMemFree_v2(st->cu_pool[p].dev_ptr);
        }
    }
    st->cu_pool_len = saved_pool_len;
    st->cu_pool_bytes = saved_pool_bytes;
    if (saved_pool_len > 0) memcpy(st->cu_pool, saved_pool, (size_t)saved_pool_len * sizeof(CudaPoolEntry));
}

/* Captures pl into a CUDA Graph on the session's non-NULL private stream with per-op scratch
 * buffer reuse (isolating st->cu_pool so capture only allocates peak-simultaneous HBM), executes
 * the first launch, copies outputs into caller pointers, and joins once. */
static int32_t dlp_cg_capture_and_run(RtState *st, RtCompiledPlan *pl, CUstream caller_stream,
                                      int32_t n_in, const RtDlPtrArg *inputs, const RtSlot *in_slots,
                                      RtSlot *const *in_ptrs, int32_t n_out, const RtDlPtrArg *outputs,
                                      const size_t *out_nbytes, bool *fallback_eager) {
    static uint64_t warm_reg_h[RT_PLAN_MAX_OPS];
    static uint64_t reg_h[RT_PLAN_MAX_OPS];
    static RtSlot cap_in_slots[RT_PLAN_MAX_IO];
    static RtSlot *cap_in_ptrs[RT_PLAN_MAX_IO];
    static CudaPoolEntry saved_pool[RT_MAX_POOL];
    *fallback_eager = false;

    CUstream cap_stream = st->dlpack_stream_active && st->dlpack_saved_stream ? st->dlpack_saved_stream : st->cu.stream;
    if (cap_stream == NULL) { *fallback_eager = true; return RT_FFI_OK; }
    if (!dlp_sync_stream(st, caller_stream)) {
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED sync caller_stream before capture failed");
    }
    CUstream saved_stream = st->cu.stream;
    if (!dlp_switch_stream(st, cap_stream)) { *fallback_eager = true; return RT_FFI_OK; }

    bool need_ops = false, need_recsys = false;
    for (int i = 0; i < pl->n_ops; ++i) {
        RtPlanOpKind k = pl->ops[i].kind;
        if (k == POP_EMBEDDING_BAG || k == POP_EMBEDDING_BAG_BWD ||
            k == POP_ROWWISE_ADAGRAD_STATE || k == POP_ROWWISE_ADAGRAD_PARAM ||
            k == POP_JAGGED_TO_PADDED || k == POP_BUCKETIZE || k == POP_ARGSORT) need_ops = true;
        if (k == POP_TOPK_F32 || k == POP_TBE_FWD || k == POP_TBE_BWD_ADAGRAD ||
            k == POP_TBE_QUANT_FWD || k == POP_HSTU_ATTN_FWD || k == POP_HSTU_ATTN_BWD ||
            k == POP_INTERACT_DOT_FWD || k == POP_INTERACT_DOT_BWD ||
            k == POP_GEMM_EPI || k == POP_PADDED_TO_JAGGED || k == POP_LT_GEMM) need_recsys = true;
        if (k == POP_BMM_EX) (void)rt_cuda_cast_ensure(st);
    }
    char ec[64] = {0}, eb[256] = {0};
    if ((need_ops && !rt_cuda_ensure_plan_ops_mod(st, ec, eb, sizeof(eb))) ||
        (need_recsys && !rt_cuda_ensure_plan_recsys_mod(st, ec, eb, sizeof(eb)))) {
        (void)dlp_switch_stream(st, saved_stream);
        pl->cg_disabled = true;
        *fallback_eager = true;
        return RT_FFI_OK;
    }

    if (!rt_plan_cg_destroy(st, pl) || st->poisoned) {
        (void)dlp_switch_stream(st, saved_stream);
        pl->cg_disabled = true;
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED destroy prior graph before capture failed");
    }
    dlp_prearm_static_inputs(pl, n_in, inputs, in_slots, n_out, outputs, out_nbytes);
    bool prep_ok = rt_streams_drain_all(st, false);
    for (int i = 0; i < n_in && prep_ok; ++i) prep_ok = rt_plan_cg_prepare_input(st, pl, i, in_ptrs[i]);
    if (prep_ok && rt_cuda_sync(st) != CUDA_SUCCESS) prep_ok = false;

    /* Isolate st->cu_pool during warm-up + capture so intermediate buffers are reused in-stream
     * (10x-40x lower HBM on deep models) and every captured scratch buffer belongs strictly to pl. */
    int saved_pool_len = st->cu_pool_len;
    size_t saved_pool_bytes = st->cu_pool_bytes;
    if (saved_pool_len > 0) memcpy(saved_pool, st->cu_pool, (size_t)saved_pool_len * sizeof(CudaPoolEntry));
    st->cu_pool_len = 0;
    st->cu_pool_bytes = 0;

    if (prep_ok) {
        memset(warm_reg_h, 0, (size_t)pl->n_ops * sizeof(uint64_t));
        bool warm_ok = true;
        st->plan_warmup_dry = true;
        st->plan_pool_limit = RT_MAX_POOL;
        for (int i = 0; i < pl->n_ops && warm_ok; ++i) {
            uint64_t woh = 0;
            ec[0] = '\0'; eb[0] = '\0';
            if (!rt_plan_exec_op(st, &pl->ops[i], warm_reg_h, in_ptrs, &woh, NULL, NULL, ec, eb, sizeof(eb))) {
                warm_ok = false; break;
            }
            warm_reg_h[i] = woh;
            for (int j = pl->expire_head[i]; j >= 0; j = pl->expire_next[j]) {
                if (warm_reg_h[j]) { rt_free_slot_idx(st, rt_handle_slot(warm_reg_h[j])); warm_reg_h[j] = 0; }
            }
        }
        st->plan_warmup_dry = false;
        /* Always drain cap_stream before freeing warm-up buffers (prevents GPU UAF on mid-warmup error). */
        if (rt_cuda_sync(st) != CUDA_SUCCESS) {
            st->poisoned = true;
            warm_ok = false;
        }
        for (int i = 0; i < pl->n_ops; ++i) {
            if (warm_reg_h[i]) { rt_free_slot_idx(st, rt_handle_slot(warm_reg_h[i])); warm_reg_h[i] = 0; }
        }
        st->plan_pool_limit = 0;
        if (!warm_ok || st->poisoned) prep_ok = false;
    }
    if (!prep_ok) {
        dlp_restore_pool(st, saved_pool, saved_pool_len, saved_pool_bytes, true);
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        (void)dlp_switch_stream(st, saved_stream);
        *fallback_eager = !st->poisoned;
        return st->poisoned ? ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED capture warm-up failed") : RT_FFI_OK;
    }

    for (int i = 0; i < n_in; ++i) {
        cap_in_slots[i] = *in_ptrs[i];
        cap_in_slots[i].dev_ptr = pl->cg_in_ptrs[i];
        if (!pl->cg_in_bound[i]) cap_in_slots[i].alloc_bytes = pl->cg_in_bufs[i].alloc_bytes;
        cap_in_slots[i].host_ptr = NULL;
        cap_in_slots[i].is_cuda = true;
        cap_in_slots[i].in_use = true;
        cap_in_ptrs[i] = &cap_in_slots[i];
    }
    memset(reg_h, 0, (size_t)pl->n_ops * sizeof(uint64_t));
    if (st->cu.cuStreamBeginCapture_v2(cap_stream, CU_STREAM_CAPTURE_MODE_THREAD_LOCAL) != CUDA_SUCCESS) {
        dlp_restore_pool(st, saved_pool, saved_pool_len, saved_pool_bytes, true);
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        (void)dlp_switch_stream(st, saved_stream);
        *fallback_eager = true;
        return RT_FFI_OK;
    }
    st->cu.is_capturing = true;
    st->plan_own_capture = true;
    st->plan_pool_limit = RT_MAX_POOL;
    rt_cg_alloc_log_set(st, pl->cg_patch_enable); /* CR11-W5 */
    bool cap_ok = true;
    for (int i = 0; i < pl->n_ops; ++i) {
        uint64_t oh = 0;
        ec[0] = '\0'; eb[0] = '\0';
        bool ok = rt_plan_exec_op(st, &pl->ops[i], reg_h, cap_in_ptrs, &oh, NULL, NULL, ec, eb, sizeof(eb));
        reg_h[i] = (ok || rt_lookup_handle(st, oh)) ? oh : 0;
        if (!ok || !oh || st->poisoned) { cap_ok = false; break; }
        for (int j = pl->expire_head[i]; j >= 0; j = pl->expire_next[j]) {
            if (reg_h[j]) { rt_free_slot_idx(st, rt_handle_slot(reg_h[j])); reg_h[j] = 0; }
        }
    }
    st->plan_pool_limit = 0;
    CUgraph graph = NULL;
    CUresult eres = st->cu.cuStreamEndCapture(cap_stream, &graph);
    st->cu.is_capturing = false;
    st->plan_own_capture = false;
    CUgraphExec exec = NULL;
    if (cap_ok && eres == CUDA_SUCCESS && graph && st->n_deferred_frees == 0) {
        if (st->cu.cuGraphInstantiateWithFlags(&exec, graph, 0ULL) != CUDA_SUCCESS) exec = NULL;
    }
    /* CR11-W5: a patch-enabled plan keeps the template for its node handles (rt_plan_cg_patch_attach). */
    if (graph && (!exec || !pl->cg_patch_enable)) {
        st->cu.cuGraphDestroy(graph);
        graph = NULL;
    }
    if (!exec) {
        rt_cg_alloc_log_set(st, false);
        rt_cgraph_drain_deferred_frees(st, 0);
        for (int i = 0; i < pl->n_ops; ++i) {
            if (reg_h[i]) { rt_free_slot_idx(st, rt_handle_slot(reg_h[i])); reg_h[i] = 0; }
        }
        dlp_restore_pool(st, saved_pool, saved_pool_len, saved_pool_bytes, true);
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        (void)dlp_switch_stream(st, saved_stream);
        *fallback_eager = !st->poisoned;
        return st->poisoned ? ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED capture failed") : RT_FFI_OK;
    }

    pl->cg_exec = exec;
    bool scratch_overflow = !dlp_cg_detach_buffers(st, pl, reg_h, in_ptrs, n_in);
    rt_plan_cg_patch_attach(st, pl, graph); /* CR11-W5: takes the template graph, closes the log */
    /* Transfer all recycled scratch blocks from our isolated capture pool into pl->cg_scratch_bufs. */
    for (int p = 0; p < st->cu_pool_len; ++p) {
        if (!st->cu_pool[p].dev_ptr) continue;
        if (pl->cg_n_scratch < RT_PLAN_MAX_CG_BUFS) {
            pl->cg_scratch_bufs[pl->cg_n_scratch].dev_ptr = st->cu_pool[p].dev_ptr;
            pl->cg_scratch_bufs[pl->cg_n_scratch].alloc_bytes = st->cu_pool[p].alloc_bytes;
            pl->cg_n_scratch++;
            st->cu_pool[p].dev_ptr = 0;
        } else {
            scratch_overflow = true;
        }
    }
    dlp_restore_pool(st, saved_pool, saved_pool_len, saved_pool_bytes, scratch_overflow);
    if (scratch_overflow) {
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        (void)dlp_switch_stream(st, saved_stream);
        *fallback_eager = !st->poisoned;
        return st->poisoned ? ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED capture scratch overflow") : RT_FFI_OK;
    }

    ec[0] = '\0'; eb[0] = '\0';
    if (!rt_plan_flush_adamw_descs(st, pl, ec, eb, sizeof(eb))) {
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        (void)dlp_switch_stream(st, saved_stream);
        return ffi_fail(st->poisoned ? RT_FFI_E_POISONED : RT_FFI_E_CUDA,
                        "ERR_CUDA %s", eb[0] ? eb : "ADAMW_MULTI_STEP descriptor flush failed");
    }

    eb[0] = '\0';
    if (!dlp_cg_check_outputs(pl, n_out, outputs, out_nbytes, eb, sizeof(eb))) {
        (void)dlp_switch_stream(st, saved_stream);
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG %s", eb);
    }
    bool run_ok = rt_plan_cgp_bind(st, pl, in_ptrs, dlp_cg_patch_dsts(st, pl, n_in, in_ptrs, n_out, outputs, out_nbytes)) &&
                  st->cu.cuGraphLaunch(pl->cg_exec, cap_stream) == CUDA_SUCCESS &&
                  dlp_cg_copy_outputs_to_ptrs(st, pl, n_out, outputs, out_nbytes, eb, sizeof(eb)) &&
                  rt_cuda_sync(st) == CUDA_SUCCESS;
    if (run_ok) rt_plan_cgp_release(st, pl); /* CR11-W5 */
    (void)dlp_switch_stream(st, saved_stream);
    if (!run_ok) {
        (void)rt_plan_cg_destroy(st, pl);
        pl->cg_disabled = true;
        return ffi_fail(st->poisoned ? RT_FFI_E_POISONED : RT_FFI_E_CUDA,
                        "ERR_CUDA first CUDA Graph launch after capture failed");
    }
    return RT_FFI_OK;
}

/* Returns true when op kind allocates its single output tensor as its first CUDA rt_alloc_slot_ex call. */
static bool dlp_can_direct_output_op(RtPlanOpKind k) {
    return k == POP_ALLOC || k == POP_GEMM || k == POP_BMM || k == POP_BMM_EX ||
           k == POP_LT_GEMM || k == POP_GEMM_EPI || k == POP_FILL;
}

/* Parses an env var in MiB with fallback default; negative returns false (disabled). */
static bool dlp_parse_mb_env(const char *name, size_t default_mb, size_t *out_bytes, bool *was_explicit) {
    if (was_explicit) *was_explicit = false;
    const char *env = getenv(name);
    if (!env || !env[0]) {
        *out_bytes = default_mb << 20;
        return true;
    }
    char *end = NULL;
    long long mb = strtoll(env, &end, 10);
    if (end == env || *end != '\0') {
        *out_bytes = default_mb << 20;
        return true;
    }
    if (was_explicit) *was_explicit = true;
    if (mb < 0) return false;
    if ((uint64_t)mb > (uint64_t)(SIZE_MAX >> 20)) return false;
    *out_bytes = (size_t)mb << 20;
    return true;
}

/* Queries current device free VRAM via cuMemGetInfo_v2 without synchronizing any GPU stream.
 * Cache is keyed on st->cu.dl_handle (invalidated across dlclose/reopen) and uses memcpy for
 * strict-aliasing-clean C11 function-pointer conversion. */
static bool dlp_cuda_free_vram(RtState *st, size_t *out_free) {
    if (!st->is_cuda || !st->cu.loaded || !st->cu.dl_handle) return false;
    typedef CUresult (*CuMemGetInfoFn)(size_t *, size_t *);
    static void *cached_handle = NULL;
    static CuMemGetInfoFn fn = NULL;
    if (cached_handle != st->cu.dl_handle) {
        void *sym = dlsym(st->cu.dl_handle, "cuMemGetInfo_v2");
        CuMemGetInfoFn resolved_fn = NULL;
        if (sym) memcpy(&resolved_fn, &sym, sizeof(resolved_fn));
        fn = resolved_fn;
        cached_handle = st->cu.dl_handle;
    }
    if (!fn) return false;
    size_t free_b = 0, total_b = 0;
    if (fn(&free_b, &total_b) != CUDA_SUCCESS) return false;
    *out_free = free_b;
    return true;
}

/* Decides whether cu_pool should be trimmed. When ALIEN_ML_CUDA_POOL_MAX_MB is not forced to 0,
 * avoids expensive cuStreamSynchronize/cuMemFree_v2 stalls while ample device VRAM remains free
 * (above ALIEN_ML_CUDA_POOL_MIN_FREE_MB, default 4096 MiB) up to a hard cap (6x soft cap, >=16 GiB). */
static bool dlp_should_trim_pool(RtState *st, size_t *out_target_cap) {
    size_t soft_cap = 0;
    bool explicit_max = false;
    if (!dlp_parse_mb_env("ALIEN_ML_CUDA_POOL_MAX_MB", 2048u, &soft_cap, &explicit_max)) return false;
    if (st->cu_pool_bytes <= soft_cap) return false;
    *out_target_cap = soft_cap;
    if (explicit_max && soft_cap == 0) return true;
    size_t min_free = 0;
    if (!dlp_parse_mb_env("ALIEN_ML_CUDA_POOL_MIN_FREE_MB", 4096u, &min_free, NULL)) min_free = 0;
    size_t hard_cap = (soft_cap <= (SIZE_MAX / 6u)) ? (soft_cap * 6u) : SIZE_MAX;
    size_t floor_hard = (size_t)16384u << 20;
    if (!explicit_max && hard_cap < floor_hard) hard_cap = floor_hard;
    if (st->cu_pool_bytes > hard_cap) return true;
    size_t free_b = 0;
    if (min_free > 0 && dlp_cuda_free_vram(st, &free_b)) {
        return free_b < min_free;
    }
    return true;
}

/* Records runtime-owned CUevent on caller_stream so future cross-stream syncs stay valid even if
 * the caller destroys caller_stream. Falls back to synchronous stream drain if event recording fails. */
static bool dlp_mark_pool_event(RtState *st, CUstream caller_stream) {
    if (!st->is_cuda || st->cu_pool_len == 0) return true;
    if (!st->dlpack_pool_ev && st->cu.cuEventCreate) {
        /* CU_EVENT_DISABLE_TIMING = 2 */
        if (st->cu.cuEventCreate(&st->dlpack_pool_ev, 2u) != CUDA_SUCCESS) st->dlpack_pool_ev = NULL;
    }
    if (st->dlpack_pool_ev && st->cu.cuEventRecord &&
        st->cu.cuEventRecord(st->dlpack_pool_ev, caller_stream) == CUDA_SUCCESS) {
        st->dlpack_pool_stream = caller_stream;
        st->dlpack_pool_ev_pending = true;
        return true;
    }
    st->dlpack_pool_ev_pending = false;
    return dlp_sync_stream(st, caller_stream);
}

/* Evicts largest cached CUDA pool blocks down to cap_bytes after draining all streams. */
static bool dlp_trim_pool_to_cap(RtState *st, size_t cap_bytes) {
    if (!st->is_cuda || st->cu.is_capturing || st->cu_pool_bytes <= cap_bytes || st->cu_pool_len == 0) return true;
    if (!rt_streams_drain_all(st, false)) return false;
    while (st->cu_pool_len > 0 && st->cu_pool_bytes > cap_bytes) {
        int best = 0;
        for (int i = 1; i < st->cu_pool_len; ++i) {
            if (st->cu_pool[i].alloc_bytes > st->cu_pool[best].alloc_bytes) best = i;
        }
        CUdeviceptr p = st->cu_pool[best].dev_ptr;
        size_t ab = st->cu_pool[best].alloc_bytes;
        st->cu_pool[best] = st->cu_pool[st->cu_pool_len - 1];
        st->cu_pool_len--;
        st->cu_pool_bytes = (st->cu_pool_bytes >= ab) ? (st->cu_pool_bytes - ab) : 0;
        if (p) (void)st->cu.cuMemFree_v2(p);
    }
    return true;
}

typedef struct {
    uint64_t handle;
    uint64_t dev_ptr;
    size_t nbytes;
} RtDlpRefRange;

/* Appends handle's live CUDA range to out[0..*n) if not already recorded; sets *overflow on cap hit. */
static void dlp_add_ref_range(RtState *st, uint64_t handle, RtDlpRefRange *out, int cap, int *n, bool *overflow) {
    if (*overflow) return;
    for (int i = 0; i < *n; ++i) {
        if (out[i].handle == handle) return;
    }
    const RtSlot *hs = rt_lookup_handle(st, handle);
    if (!hs || !hs->is_cuda || hs->nbytes == 0 || hs->dev_ptr == 0) return;
    if (*n >= cap) {
        *overflow = true;
        return;
    }
    out[*n].handle = handle;
    out[*n].dev_ptr = (uint64_t)hs->dev_ptr;
    out[*n].nbytes = hs->nbytes;
    (*n)++;
}

/* Collects deduplicated live CUDA REF_HANDLE ranges referenced by pl once per eager call. */
static int dlp_collect_plan_ref_handles(RtState *st, const RtCompiledPlan *pl,
                                        RtDlpRefRange *out, int cap, bool *overflow) {
    int n = 0;
    *overflow = false;
    for (int i = 0; i < pl->n_ops && !*overflow; ++i) {
        const RtPlanOp *op = &pl->ops[i];
        for (int r = 0; r < (int)(sizeof(op->refs) / sizeof(op->refs[0])) && !*overflow; ++r) {
            if (op->refs[r].kind == REF_HANDLE) {
                dlp_add_ref_range(st, op->refs[r].handle, out, cap, &n, overflow);
            }
        }
        if (op->kind == POP_KERNEL_LAUNCH && op->klaunch) {
            for (int a = 0; a < op->klaunch->nargs && !*overflow; ++a) {
                const RtPlanKernelArg *pa = &op->klaunch->args[a];
                if ((pa->arg_kind == 1 || pa->arg_kind == 2) && pa->ref.kind == REF_HANDLE) {
                    dlp_add_ref_range(st, pa->ref.handle, out, cap, &n, overflow);
                }
            }
        }
    }
    return n;
}

/* Fallback full scan when a plan references more than 256 distinct live CUDA REF_HANDLE slots. */
static bool dlp_overlaps_plan_ref_handles(RtState *st, const RtCompiledPlan *pl,
                                          uint64_t dev_ptr, size_t nbytes) {
    for (int i = 0; i < pl->n_ops; ++i) {
        const RtPlanOp *op = &pl->ops[i];
        for (int r = 0; r < (int)(sizeof(op->refs) / sizeof(op->refs[0])); ++r) {
            if (op->refs[r].kind != REF_HANDLE) continue;
            const RtSlot *hs = rt_lookup_handle(st, op->refs[r].handle);
            if (hs && hs->is_cuda && dlp_ranges_overlap(dev_ptr, nbytes, (uint64_t)hs->dev_ptr, hs->nbytes)) {
                return true;
            }
        }
        if (op->kind == POP_KERNEL_LAUNCH && op->klaunch) {
            for (int a = 0; a < op->klaunch->nargs; ++a) {
                const RtPlanKernelArg *pa = &op->klaunch->args[a];
                if ((pa->arg_kind != 1 && pa->arg_kind != 2) || pa->ref.kind != REF_HANDLE) continue;
                const RtSlot *hs = rt_lookup_handle(st, pa->ref.handle);
                if (hs && hs->is_cuda && dlp_ranges_overlap(dev_ptr, nbytes, (uint64_t)hs->dev_ptr, hs->nbytes)) {
                    return true;
                }
            }
        }
    }
    return false;
}

/* Executes pl eagerly on caller_stream (CUDA) or host (CPU), writing non-overlapping 256B-aligned
 * CUDA plan outputs directly into caller device pointers with zero D2D copy and bounded cu_pool. */
static int32_t dlp_exec_eager(RtState *st, RtCompiledPlan *pl, CUstream caller_stream,
                              int32_t n_in, RtSlot *const *in_ptrs, int32_t n_out,
                              const RtDlPtrArg *outputs, const size_t *out_nbytes, bool async) {
    static uint64_t reg_h[RT_PLAN_MAX_OPS];
    static int32_t reg_to_out[RT_PLAN_MAX_OPS];
    memset(reg_h, 0, (size_t)pl->n_ops * sizeof(uint64_t));
    if (st->is_cuda && pl->cg_async_pending && !rt_plan_async_wait_stream(st, pl, caller_stream)) {
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED async join before eager failed");
    }
    if (st->is_cuda && st->dlpack_pool_ev_pending && !rt_dlpack_pool_wait_stream(st, caller_stream)) {
        return ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED pool event join before eager failed");
    }
    if (st->is_cuda) {
        RtDlpRefRange ref_ranges[256];
        bool ref_overflow = false;
        int n_refs = (n_out > 0) ? dlp_collect_plan_ref_handles(st, pl, ref_ranges, 256, &ref_overflow) : 0;
        for (int i = 0; i < pl->n_ops; ++i) reg_to_out[i] = -1;
        for (int32_t j = 0; j < n_out; ++j) {
            int ri = pl->out_regs[j];
            if (ri < 0 || ri >= pl->n_ops || reg_to_out[ri] >= 0 || out_nbytes[j] == 0 ||
                outputs[j].dev_ptr == 0 || (outputs[j].dev_ptr & UINT64_C(255)) != 0) {
                continue;
            }
            if (!dlp_can_direct_output_op(pl->ops[ri].kind)) continue;
            bool overlaps = false;
            for (int32_t k = 0; k < n_in && !overlaps; ++k) {
                if (dlp_ranges_overlap(outputs[j].dev_ptr, out_nbytes[j],
                                       (uint64_t)in_ptrs[k]->dev_ptr, in_ptrs[k]->nbytes)) {
                    overlaps = true;
                }
            }
            for (int32_t m = 0; m < n_out && !overlaps; ++m) {
                if (m != j && dlp_ranges_overlap(outputs[j].dev_ptr, out_nbytes[j],
                                                 outputs[m].dev_ptr, out_nbytes[m])) {
                    overlaps = true;
                }
            }
            if (!overlaps) {
                if (ref_overflow) {
                    overlaps = dlp_overlaps_plan_ref_handles(st, pl, outputs[j].dev_ptr, out_nbytes[j]);
                } else {
                    for (int h = 0; h < n_refs && !overlaps; ++h) {
                        if (dlp_ranges_overlap(outputs[j].dev_ptr, out_nbytes[j],
                                               ref_ranges[h].dev_ptr, ref_ranges[h].nbytes)) {
                            overlaps = true;
                        }
                    }
                }
            }
            if (!overlaps) reg_to_out[ri] = j;
        }
    }
    CUstream saved_stream = st->is_cuda ? st->cu.stream : NULL;
    if (st->is_cuda && !dlp_switch_stream(st, caller_stream)) {
        return ffi_fail(RT_FFI_E_CUDA, "ERR_CUDA cublasSetStream failed for caller stream");
    }
    char ec[64] = {0}, eb[256] = {0};
    int32_t rc = RT_FFI_OK;
    if (st->is_cuda) {
        st->dlpack_eager_stream = caller_stream;
        st->dlpack_eager_active = true;
    }
    for (int i = 0; i < pl->n_ops; ++i) {
        uint64_t oh = 0;
        ec[0] = '\0'; eb[0] = '\0';
        if (st->is_cuda && reg_to_out[i] >= 0) {
            int32_t oj = reg_to_out[i];
            st->dlpack_out_target_ptr = (CUdeviceptr)outputs[oj].dev_ptr;
            st->dlpack_out_target_bytes = out_nbytes[oj];
            st->dlpack_out_target_dtype = (RtDtype)outputs[oj].dtype;
            st->dlpack_out_target_armed = true;
        }
        bool ok = rt_plan_exec_op(st, &pl->ops[i], reg_h, in_ptrs, &oh, NULL, NULL, ec, eb, sizeof(eb));
        st->dlpack_out_target_armed = false;
        reg_h[i] = (ok || rt_lookup_handle(st, oh)) ? oh : 0;
        if (!ok || !oh || st->poisoned) {
            rc = ffi_fail(st->poisoned ? RT_FFI_E_POISONED : ffi_gpu_code_status(ec[0] ? ec : "ERR_INTERNAL"),
                          "%s op %d: %s", ec[0] ? ec : "ERR_INTERNAL", i, eb[0] ? eb : "plan op failed");
            break;
        }
        /* Safe on both CPU and single-stream in-order CUDA: expired intermediates recycle via cu_pool. */
        for (int j = pl->expire_head[i]; j >= 0; j = pl->expire_next[j]) {
            if (reg_h[j]) { rt_free_slot_idx(st, rt_handle_slot(reg_h[j])); reg_h[j] = 0; }
        }
    }
    if (rc == RT_FFI_OK) {
        for (int32_t j = 0; j < n_out; ++j) {
            RtSlot *os = rt_lookup_handle(st, reg_h[pl->out_regs[j]]);
            if (!os || (int)os->dtype != outputs[j].dtype || os->numel != outputs[j].numel ||
                os->nbytes != out_nbytes[j]) {
                rc = ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG eager output[%d] mismatch", (int)j);
                break;
            }
            if (out_nbytes[j] == 0) continue;
            if (st->is_cuda) {
                if (os->dev_ptr == (CUdeviceptr)outputs[j].dev_ptr) continue;
                if (st->cu.cuMemcpyDtoDAsync_v2((CUdeviceptr)outputs[j].dev_ptr, os->dev_ptr,
                                                out_nbytes[j], caller_stream) != CUDA_SUCCESS) {
                    rc = ffi_fail(RT_FFI_E_CUDA, "ERR_CUDA eager output D2D copy failed");
                    break;
                }
            } else {
                void *dst = (void *)(uintptr_t)outputs[j].dev_ptr;
                if (dst != os->host_ptr) memmove(dst, os->host_ptr, out_nbytes[j]);
            }
        }
    }
    for (int i = 0; i < pl->n_ops; ++i) {
        if (reg_h[i]) { rt_free_slot_idx(st, rt_handle_slot(reg_h[i])); reg_h[i] = 0; }
    }
    if (st->is_cuda) {
        st->dlpack_eager_active = false;
        st->dlpack_eager_stream = NULL;
        if (!async || rc != RT_FFI_OK) {
            if (!dlp_sync_stream(st, caller_stream) && rc == RT_FFI_OK) {
                rc = ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED eager stream sync failed");
            }
            if (!st->poisoned) {
                st->dlpack_pool_ev_pending = false;
                if (pl->cg_async_pending && pl->cg_async_stream == caller_stream) {
                    pl->cg_async_pending = false;
                    pl->cg_async_stream = NULL;
                    pl->cg_async_ev_recorded = false;
                }
            }
        } else if (st->cu_pool_len > 0) {
            if (!dlp_mark_pool_event(st, caller_stream)) {
                rc = ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED pool event record failed");
            }
        }
        size_t cap_bytes = 0;
        if (dlp_should_trim_pool(st, &cap_bytes)) {
            if (!dlp_trim_pool_to_cap(st, cap_bytes) && rc == RT_FFI_OK) {
                rc = ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED CUDA pool trim failed");
            }
        }
        (void)dlp_switch_stream(st, saved_stream);
    }
    if (rc == RT_FFI_OK) pl->run_count++;
    return rc;
}

/* -------------------------------------------------------------------------
 * Public Exported DLPack / Raw-CUdeviceptr / Caller-Stream API
 * ------------------------------------------------------------------------- */

RT_FFI_API uint32_t alien_ml_dlpack_abi_version(void) { return RT_DLPACK_ABI_VERSION; }

RT_FFI_API int32_t alien_ml_dlpack_set_stream(RtFfiState *handle, uint64_t cu_stream) {
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    if (!st->is_cuda || !st->cu.loaded) return ffi_leave(RT_FFI_OK);
    if (st->cu.is_capturing) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_CAPTURE cannot switch stream during capture"));
    }
    CUstream target = NULL;
    CUstream next_saved = st->dlpack_saved_stream;
    bool next_active = st->dlpack_stream_active;
    if (cu_stream == RT_DLPACK_STREAM_RESTORE) {
        if (!st->dlpack_stream_active) return ffi_leave(RT_FFI_OK);
        target = st->dlpack_saved_stream;
        next_active = false;
    } else {
        if (!st->dlpack_stream_active) {
            next_saved = st->cu.stream;
            next_active = true;
        }
        target = (CUstream)(uintptr_t)cu_stream;
    }
    if (!dlp_switch_stream(st, target)) {
        return ffi_leave(ffi_fail(RT_FFI_E_CUDA, "ERR_CUDA cublasSetStream failed"));
    }
    st->dlpack_saved_stream = next_saved;
    st->dlpack_stream_active = next_active;
    return ffi_leave(RT_FFI_OK);
}

RT_FFI_API int32_t alien_ml_dlpack_get_stream(RtFfiState *handle, uint64_t *out_cu_stream) {
    if (out_cu_stream == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL out_cu_stream");
    RtState *st = NULL;
    int32_t rc = ffi_enter_ex(handle, true, false, &st);
    if (rc != RT_FFI_OK) return rc;
    *out_cu_stream = (st->is_cuda && st->cu.loaded) ? (uint64_t)(uintptr_t)st->cu.stream : 0u;
    return ffi_leave(RT_FFI_OK);
}

RT_FFI_API int32_t alien_ml_dlpack_wrap_cuda(RtFfiState *handle, int32_t dtype, uint64_t dev_ptr, int64_t numel,
                                             uint64_t *out_h) {
    if (out_h == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL out_h");
    if (dtype < 0 || dtype > (int32_t)DT_U8) return ffi_fail(RT_FFI_E_DTYPE, "ERR_BAD_DTYPE unknown dtype");
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    *out_h = 0;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    if (!st->is_cuda) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_UNSUPPORTED wrap_cuda requires a CUDA session"));
    }
    rc = dlp_alloc_external_slot(st, (RtDtype)dtype, numel, true, NULL, (CUdeviceptr)dev_ptr, NULL, NULL, out_h);
    return ffi_leave(rc);
}

RT_FFI_API int32_t alien_ml_dlpack_rebind_cuda(RtFfiState *handle, uint64_t h, uint64_t dev_ptr, int64_t numel) {
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    RtSlot *s = rt_lookup_handle(st, h);
    if (!s) return ffi_leave(ffi_fail(RT_FFI_E_STALE, "ERR_STALE_HANDLE stale handle"));
    if (!s->is_external || !s->is_cuda || s->ext_free_fn != NULL) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG handle is not a rebindable external CUDA slot"));
    }
    size_t es = rt_dtype_size(s->dtype), nb = 0;
    if (numel < 0 || __builtin_mul_overflow((size_t)numel, es, &nb) || nb > RT_MAX_SLOT_BYTES) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG invalid rebind numel"));
    }
    if (nb > 0 && dev_ptr == 0) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL dev_ptr with nonzero numel"));
    }
    if (!dlp_ptr_aligned(dev_ptr, nb, es)) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG misaligned dev_ptr"));
    }
    if (!dlp_ptr_range_ok(dev_ptr, nb, true)) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG dev_ptr address range overflow"));
    }
    if (st->active_bytes >= s->nbytes) st->active_bytes -= s->nbytes;
    else st->active_bytes = 0;
    s->dev_ptr = (CUdeviceptr)dev_ptr;
    s->numel = numel;
    s->nbytes = nb;
    st->active_bytes += nb;
    if (st->active_bytes > st->peak_bytes) st->peak_bytes = st->active_bytes;
    return ffi_leave(RT_FFI_OK);
}

RT_FFI_API int32_t alien_ml_dlpack_from_dlpack(RtFfiState *handle, RtDLManagedTensor *mt, int32_t take_ownership,
                                               uint64_t *out_h) {
    if (mt == NULL || out_h == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL mt or out_h");
    const RtDLTensor *t = &mt->dl_tensor;
    if (t->ndim < 0 || t->ndim > 8 || (t->ndim > 0 && t->shape == NULL)) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG invalid DLPack ndim or shape");
    }
    RtDtype dt = DT_F32;
    if (!dlp_dtype_from_dlpack(t->dtype, &dt)) {
        return ffi_fail(RT_FFI_E_DTYPE, "ERR_BAD_DTYPE unsupported DLPack dtype");
    }
    int64_t numel = 1;
    for (int32_t i = 0; i < t->ndim; ++i) {
        if (t->shape[i] < 0 || __builtin_mul_overflow(numel, t->shape[i], &numel)) {
            return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG negative or overflowing DLPack shape");
        }
    }
    /* Verify compact row-major strides when provided (skip check on 0-element tensors). */
    if (t->strides != NULL && numel > 0) {
        int64_t expect = 1;
        for (int32_t i = t->ndim - 1; i >= 0; --i) {
            if (t->shape[i] > 1 && t->strides[i] != expect) {
                return ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_UNSUPPORTED non-contiguous DLPack tensor");
            }
            expect *= t->shape[i] > 0 ? t->shape[i] : 1;
        }
    }
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    *out_h = 0;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    bool is_cuda = (t->device.device_type == RT_FFI_DEVICE_CUDA);
    if (is_cuda != st->is_cuda || (!is_cuda && t->device.device_type != RT_FFI_DEVICE_CPU)) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_UNSUPPORTED DLPack device mismatch"));
    }
    if (is_cuda && t->device.device_id != st->device_id) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_UNSUPPORTED DLPack CUDA device_id mismatch"));
    }
    uint64_t base = (uint64_t)(uintptr_t)t->data;
    if (numel > 0 && base == 0) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL DLPack data pointer"));
    }
    uint64_t addr = 0;
    if (__builtin_add_overflow(base, t->byte_offset, &addr)) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG DLPack byte_offset overflow"));
    }
    size_t align = rt_dtype_size(dt);
    if (numel > 0 && align > 1 && (addr % (uint64_t)align) != 0) {
        return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG misaligned DLPack data pointer"));
    }
    void (*fn)(void *) = (take_ownership != 0 && mt->deleter != NULL) ? dlp_release_managed_tensor : NULL;
    void *ctx = fn ? (void *)mt : NULL;
    rc = dlp_alloc_external_slot(st, dt, numel, is_cuda,
                                 is_cuda ? NULL : (void *)(uintptr_t)addr,
                                 is_cuda ? (CUdeviceptr)addr : 0, fn, ctx, out_h);
    return ffi_leave(rc);
}

RT_FFI_API int32_t alien_ml_dlpack_plan_run_ptrs(RtFfiState *handle, int64_t plan_id, uint64_t cu_stream,
                                                 int32_t n_in, const RtDlPtrArg *inputs,
                                                 int32_t n_out, const RtDlPtrArg *outputs,
                                                 uint32_t run_flags) {
    if (n_in < 0 || n_in > RT_PLAN_MAX_IO || n_out < 0 || n_out > RT_PLAN_MAX_IO) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG plan IO count out of range");
    }
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    RtCompiledPlan *pl = (plan_id >= INT_MIN && plan_id <= INT_MAX) ? rt_plan_lookup(st, (int)plan_id) : NULL;
    if (!pl) return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG unknown plan_id"));
    if (st->is_cuda && st->cu.is_capturing) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_CAPTURE plan_run_ptrs cannot run during capture"));
    }

    static RtSlot in_slots[RT_PLAN_MAX_IO];
    static RtSlot *in_ptrs[RT_PLAN_MAX_IO];
    static size_t out_nbytes[RT_PLAN_MAX_IO];
    rc = dlp_validate_ptr_args(st, pl, n_in, inputs, n_out, outputs, in_slots, in_ptrs, out_nbytes);
    if (rc != RT_FFI_OK) return ffi_leave(rc);

    CUstream caller_stream = (CUstream)(uintptr_t)cu_stream;
    /* Enable CUDA Graph capture automatically for DLPack pointer plans unless explicitly opted out. */
    if (!pl->cgraph_enable && !pl->cg_disabled && !(run_flags & RT_DLPACK_RUN_NO_CGRAPH) &&
        st->plan_cgraph_mode >= 0 &&
        st->is_cuda && st->cu.loaded && rt_cgraph_plan_supported(st) && rt_plan_is_cgraph_safe(pl)) {
        const char *en = getenv("ALIEN_ML_PLAN_CGRAPH");
        if (st->plan_cgraph_mode > 0 || !(en && en[0] == '0' && en[1] == '\0')) {
            pl->cgraph_enable = true;
            const char *ben = getenv("ALIEN_ML_PLAN_CG_BIND");
            pl->cg_bind_enable = !(ben && ben[0] == '0' && ben[1] == '\0');
            const char *cen = getenv("ALIEN_ML_PLAN_CG_BATCH_COPY");
            pl->cg_bcopy_enable = !(cen && cen[0] == '0' && cen[1] == '\0');
            rt_plan_cgp_env(pl); /* CR11-W5 */
        }
    }
    /* CR11-W5: RT_DLPACK_RUN_CG_PATCH opts this plan into zero-copy pointer patching; a graph captured
     * without a patch table is dropped so the next capture builds one. */
    if ((run_flags & RT_DLPACK_RUN_CG_PATCH) && !pl->cg_patch_enable &&
        !pl->has_adamw_multi_in_ref && st->is_cuda) {
        if ((pl->cg_exec || pl->cg_captured) && !rt_plan_cg_destroy(st, pl))
            return ffi_leave(ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED join before patch enable failed"));
        const char *ren = getenv("ALIEN_ML_PLAN_CG_PATCH_RELEASE");
        pl->cg_patch_enable = true;
        pl->cg_patch_release = !(ren && strcmp(ren, "0") == 0);
    }
    bool use_cg = st->is_cuda && st->cu.loaded && pl->cgraph_enable && !pl->cg_disabled &&
                  st->plan_cgraph_mode >= 0 &&
                  !(run_flags & RT_DLPACK_RUN_NO_CGRAPH) && rt_cgraph_plan_supported(st) &&
                  pl->n_ops <= RT_MAX_POOL && !rt_plan_input_aliases_update(st, pl, in_ptrs, n_in);
    if (use_cg) {
        bool sig_ok = rt_plan_cg_sig_match(st, pl, in_ptrs, n_in);
        bool bind_cap = rt_plan_cg_bind_moves(st, pl, in_ptrs, n_in) && sig_ok;
        bool fallback = false;
        if (sig_ok && pl->cg_captured && rt_plan_ref_handles_live(st, pl) &&
            rt_plan_cg_bind_gate(st, pl, in_ptrs, n_in, &bind_cap)) {
            rc = dlp_cg_replay(st, pl, caller_stream, in_ptrs, n_out, outputs, out_nbytes,
                               (run_flags & RT_DLPACK_RUN_ASYNC) != 0, &fallback);
            if (!fallback) return ffi_leave(rc);
        } else {
            rc = dlp_cg_capture_and_run(st, pl, caller_stream, n_in, inputs, in_slots, in_ptrs,
                                        n_out, outputs, out_nbytes, &fallback);
            if (!fallback) return ffi_leave(rc);
        }
    }
    rc = dlp_exec_eager(st, pl, caller_stream, n_in, in_ptrs, n_out, outputs, out_nbytes,
                        (run_flags & RT_DLPACK_RUN_ASYNC) != 0);
    return ffi_leave(rc);
}

RT_FFI_API int32_t alien_ml_dlpack_plan_stats(RtFfiState *handle, int64_t plan_id, RtDlPlanStats *out) {
    if (out == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL out");
    RtState *st = NULL;
    int32_t rc = ffi_enter_ex(handle, true, false, &st);
    if (rc != RT_FFI_OK) return rc;
    RtCompiledPlan *pl = (plan_id >= INT_MIN && plan_id <= INT_MAX) ? rt_plan_lookup(st, (int)plan_id) : NULL;
    if (!pl) return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG unknown plan_id"));
    memset(out, 0, sizeof(*out));
    out->n_ops = pl->n_ops;
    out->cgraph_enable = pl->cgraph_enable ? 1 : 0;
    out->cg_captured = pl->cg_captured ? 1 : 0;
    out->cg_disabled = pl->cg_disabled ? 1 : 0;
    out->cg_captures = pl->cg_captures;
    out->cg_replays = pl->cg_replays;
    out->cg_in_copies = pl->cg_in_copies;
    out->cg_in_skipped = pl->cg_in_skipped;
    out->cg_copy_batches = pl->cg_copy_batches;
    return ffi_leave(RT_FFI_OK);
}

RT_FFI_API int32_t alien_ml_dlpack_load_ptx(RtFfiState *handle, const char *name,
                                            uint32_t bx, uint32_t by, uint32_t bz, uint32_t smem_bytes,
                                            const char *ptx, uint64_t ptx_len, int32_t *out_kid) {
    if (name == NULL || ptx == NULL || ptx_len == 0 || out_kid == NULL || bx == 0 || by == 0 || bz == 0) {
        return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG bad load_ptx arguments");
    }
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    *out_kid = 0;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    if (!st->is_cuda || !st->cu.loaded) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_NO_CUDA load_ptx requires CUDA"));
    }
    if (st->cu.is_capturing) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_CAPTURE cannot load PTX during capture"));
    }
    char ec[64] = {0}, eb[256] = {0};
    int kid = rt_kernel_load(st, true, name, bx, by, bz, smem_bytes, 0, NULL,
                             (const uint8_t *)ptx, (size_t)ptx_len, ec, eb, sizeof(eb));
    if (kid < 0) {
        return ffi_leave(ffi_fail(ffi_gpu_code_status(ec[0] ? ec : "ERR_CUDA"),
                                  "%s %s", ec[0] ? ec : "ERR_CUDA", eb[0] ? eb : "PTX load failed"));
    }
    *out_kid = (int32_t)kid;
    return ffi_leave(RT_FFI_OK);
}

/* -------------------------------------------------------------------------
 * CR11-W5: bounded / reclaimable device pool and patch telemetry (append-only ABI)
 * ------------------------------------------------------------------------- */

RT_FFI_API int32_t alien_ml_ctx_set_pool_cap_mb(RtFfiState *handle, uint64_t mb) {
    if (mb > RT_CU_POOL_MAX_MB) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG pool cap above %llu MiB",
                                                (unsigned long long)RT_CU_POOL_MAX_MB);
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    if (st->is_cuda && st->cu.is_capturing) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_CAPTURE cannot change the pool cap during capture"));
    }
    bool joined = rt_ctx_set_pool_cap_mb(st, mb);
    if (st->poisoned) return ffi_leave(ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED pool trim join failed"));
    return ffi_leave(joined ? RT_FFI_OK : ffi_fail(RT_FFI_E_CUDA, "ERR_DIST_TIMEOUT pool trim stream join failed"));
}

RT_FFI_API int32_t alien_ml_ctx_trim_pool(RtFfiState *handle, uint64_t target_bytes, uint64_t *out_freed_bytes) {
    if (out_freed_bytes) *out_freed_bytes = 0;
    RtState *st = NULL;
    int32_t rc = ffi_enter(handle, false, &st);
    if (rc != RT_FFI_OK) return rc;
    rc = ffi_check_poison(st);
    if (rc != RT_FFI_OK) return ffi_leave(rc);
    if (st->is_cuda && st->cu.is_capturing) {
        return ffi_leave(ffi_fail(RT_FFI_E_UNSUPPORTED, "ERR_CAPTURE cannot trim the pool during capture"));
    }
    size_t target = target_bytes > (uint64_t)SIZE_MAX ? SIZE_MAX : (size_t)target_bytes;
    bool joined = true;
    size_t freed = rt_ctx_trim_pool(st, target, &joined);
    if (out_freed_bytes) *out_freed_bytes = (uint64_t)freed;
    if (st->poisoned) return ffi_leave(ffi_fail(RT_FFI_E_POISONED, "ERR_SESSION_POISONED pool trim join failed"));
    return ffi_leave(joined ? RT_FFI_OK : ffi_fail(RT_FFI_E_CUDA, "ERR_DIST_TIMEOUT pool trim stream join failed"));
}

RT_FFI_API int32_t alien_ml_ctx_pool_stats(RtFfiState *handle, RtDlPoolStats *out) {
    if (out == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL out");
    RtState *st = NULL;
    int32_t rc = ffi_enter_ex(handle, true, false, &st);
    if (rc != RT_FFI_OK) return rc;
    RtCtxPoolStats ps;
    rt_ctx_pool_stats(st, &ps);
    *out = (RtDlPoolStats){ ps.pool_bytes, ps.cap_bytes, ps.entries, ps.trims, ps.trimmed_bytes,
                            ps.evictions, ps.oom_flushes };
    return ffi_leave(RT_FFI_OK);
}

RT_FFI_API int32_t alien_ml_dlpack_plan_patch_stats(RtFfiState *handle, int64_t plan_id, RtDlPlanPatchStats *out) {
    if (out == NULL) return ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG NULL out");
    RtState *st = NULL;
    int32_t rc = ffi_enter_ex(handle, true, false, &st);
    if (rc != RT_FFI_OK) return rc;
    RtCompiledPlan *pl = (plan_id >= INT_MIN && plan_id <= INT_MAX) ? rt_plan_lookup(st, (int)plan_id) : NULL;
    if (!pl) return ffi_leave(ffi_fail(RT_FFI_E_INVAL, "ERR_INVALID_ARG unknown plan_id"));
    memset(out, 0, sizeof(*out));
    out->patch_enable = pl->cg_patch_enable ? 1 : 0;
    out->patch_live = pl->cg_patch ? 1 : 0;
    out->patch_inputs = pl->cg_patch_n_in;
    out->patch_outputs = pl->cg_patch_n_out;
    out->hits = pl->cg_patch_hits;
    out->fallbacks = pl->cg_patch_fallbacks;
    out->d2d_bytes_saved = pl->cg_d2d_bytes_saved;
    out->node_sets = pl->cg_patch ? pl->cg_patch->node_sets : 0;
    out->released_bytes = pl->cg_patch_released;
    return ffi_leave(RT_FFI_OK);
}
