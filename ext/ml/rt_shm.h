#ifndef ALIEN_ML_RT_SHM_H
#define ALIEN_ML_RT_SHM_H

#include <stddef.h>

/* POSIX shared-memory SPSC RPC ring, protocol v2. The client is the Alien runtime (rt_b_shm_ring_call in
 * src/xa_air_rt_w1_sys.aln); the server is this daemon. The ring file is <session_dir>/rpc.shm, MAP_SHARED by
 * both sides, so every header field and both buffers are writable by the peer at any time.
 *
 *   client: copy the request into req_buf, release-store req_len, release-store
 *           req_seq = (req_seq + 1) & RT_SHM_SEQ_MASK, FUTEX_WAKE req_seq if daemon_sleeping.
 *   server: acquire-load req_seq != last served seq, acquire-load req_len, snapshot the request into private
 *           memory BEFORE validating it, dispatch, write resp_buf, release-store resp_len, then release-store
 *           resp_seq = the served req_seq and FUTEX_WAKE resp_seq if client_sleeping.
 *   client: accepts a response only when (resp_seq & RT_SHM_SEQ_MASK) equals its own req_seq exactly.
 *   close:  the server sets RT_SHM_FLAG_CLOSED, then ORs RT_SHM_SEQ_CLOSED into resp_seq and wakes every
 *           waiter, so a client that checked the flags just before the close still sees its FUTEX_WAIT value
 *           change and returns at once. The low bits keep the last published seq, so a response published
 *           before the close is still accepted.
 *   liveness: the server holds flock(LOCK_EX) on rpc.shm for its whole life (RT_SHM_FLAG_LIVENESS). The kernel
 *           drops it when the server dies, even on SIGKILL, so the client's non-blocking LOCK_SH probe in each
 *           <= 100 ms wait slice detects a dead server instead of waiting out its whole timeout.
 *   A client that times out (or sees a dead or closed server) poisons its handle and never writes the ring
 *   again, so the server can never read a request while it is being rewritten and a late response can never
 *   be mistaken for the answer to a newer request. */

#define RT_SHM_MAGIC UINT64_C(0x314D48534E4C4158) /* "XALNSHM1" little-endian */
#define RT_SHM_VERSION 2u
#define RT_SHM_FLAG_CLOSED 1u
#define RT_SHM_FLAG_LIVENESS 2u
#define RT_SHM_SEQ_MASK 0x7FFFFFFFu
#define RT_SHM_SEQ_CLOSED 0x80000000u
#define RT_SHM_MIN_CAP (64u * 1024u)
#define RT_SHM_MAX_CAP (32u * 1024u * 1024u)
#define RT_SHM_DEFAULT_CAP (4u * 1024u * 1024u)
#if defined(RT_HAS_TSAN)
#define RT_SHM_SPIN_ITERS 0
#else
#define RT_SHM_SPIN_ITERS 8000
#endif

#define RT_SHM_BIN_UPLOAD 0x01u
#define RT_SHM_BIN_DOWNLOAD 0x02u
/* Override hook for pre-0x03 daemon fallback test harnesses only. */
#ifndef RT_SHM_BIN_BULK_INTO
#define RT_SHM_BIN_BULK_INTO 0x03u
#endif
#define RT_SHM_BULK_INTO_READ 0x01u /* frame 0x03 flag: append the chained run's first output to its reply */
#define RT_SHM_BIN_OK 0x00u
#define RT_SHM_BIN_ERR 0xFFu
#define RT_SHM_BIN_HDR 12u

typedef struct {
    uint64_t magic;
    uint32_t version;
    _Atomic uint32_t flags;
    uint32_t req_off;
    uint32_t req_cap;
    uint32_t resp_off;
    uint32_t resp_cap;
    _Atomic uint32_t req_seq;
    _Atomic uint32_t req_len;
    _Atomic uint32_t daemon_sleeping;
    _Atomic uint32_t resp_seq;
    _Atomic uint32_t resp_len;
    _Atomic uint32_t client_sleeping;
    uint64_t reserved;
} RtShmHeader;

/* Cross-process atomics must be lock-free (address-free) for both processes to agree on them. */
_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "cross-process SHM ring needs lock-free 32-bit atomics");
_Static_assert(sizeof(RtShmHeader) == 64, "RtShmHeader must be 64 bytes");
_Static_assert(offsetof(RtShmHeader, magic) == 0, "magic offset");
_Static_assert(offsetof(RtShmHeader, version) == 8, "version offset");
_Static_assert(offsetof(RtShmHeader, flags) == 12, "flags offset");
_Static_assert(offsetof(RtShmHeader, req_off) == 16, "req_off offset");
_Static_assert(offsetof(RtShmHeader, req_cap) == 20, "req_cap offset");
_Static_assert(offsetof(RtShmHeader, resp_off) == 24, "resp_off offset");
_Static_assert(offsetof(RtShmHeader, resp_cap) == 28, "resp_cap offset");
_Static_assert(offsetof(RtShmHeader, req_seq) == 32, "req_seq offset");
_Static_assert(offsetof(RtShmHeader, req_len) == 36, "req_len offset");
_Static_assert(offsetof(RtShmHeader, daemon_sleeping) == 40, "daemon_sleeping offset");
_Static_assert(offsetof(RtShmHeader, resp_seq) == 44, "resp_seq offset");
_Static_assert(offsetof(RtShmHeader, resp_len) == 48, "resp_len offset");
_Static_assert(offsetof(RtShmHeader, client_sleeping) == 52, "client_sleeping offset");

/* rpc.shm fd whose flock(LOCK_EX) advertises server liveness; the daemon serves one ring per process. */
static int rt_shm_lock_fd = -1;

/* Defined in rt_bulk_io.h (later in this translation unit). The binary frames below bypass handle_line, so
 * they call it themselves: like any non-continuation request they must abandon a staged in-place bulk update
 * (poisoning the session) before reading or allocating, or a 0x02 download would return its torn targets. */
static inline void rt_bulk_stage_guard(RtState *st, const char *verb);
static uint32_t rt_bulk_shm_into(RtState *st, const uint8_t *frame, size_t size, uint8_t *resp, uint32_t cap,
                                 bool *ok);
static uint32_t rt_bulk_shm_append_output(RtState *st, uint8_t *resp, uint32_t n, uint32_t cap);
static void rt_bulk_prefetch_output(RtState *st, CUdeviceptr src, size_t nbytes, uint64_t h);
static void rt_bulk_prefetch_arm(bool on);

#if defined(__linux__)
/* Cross-process futex wait (FUTEX_WAIT = 0, NEVER FUTEX_WAIT_PRIVATE). */
static inline long rt_shm_futex_wait(_Atomic uint32_t *uaddr, uint32_t expected,
                                     const struct timespec *timeout) {
    return syscall(SYS_futex, (uint32_t *)uaddr, FUTEX_WAIT, expected, timeout, NULL, 0);
}

/* Cross-process futex wake (FUTEX_WAKE = 1, NEVER FUTEX_WAKE_PRIVATE). */
static inline long rt_shm_futex_wake(_Atomic uint32_t *uaddr, int count) {
    return syscall(SYS_futex, (uint32_t *)uaddr, FUTEX_WAKE, count, NULL, NULL, 0);
}
#else
/* No cross-process futex on this host: poll the shared word in 50 us sleeps until it changes or the
 * relative timeout elapses, with FUTEX_WAIT's return contract (0, or -1 with EAGAIN / ETIMEDOUT). */
static inline long rt_shm_futex_wait(_Atomic uint32_t *uaddr, uint32_t expected,
                                     const struct timespec *timeout) {
    if (atomic_load_explicit(uaddr, memory_order_acquire) != expected) {
        errno = EAGAIN;
        return -1;
    }
    struct timespec t0;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    const struct timespec tick = { 0, 50L * 1000L };
    for (;;) {
        (void)nanosleep(&tick, NULL);
        if (atomic_load_explicit(uaddr, memory_order_acquire) != expected) return 0;
        if (timeout) {
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC, &now);
            int64_t el = (int64_t)(now.tv_sec - t0.tv_sec) * 1000000000LL + (int64_t)(now.tv_nsec - t0.tv_nsec);
            if (el >= (int64_t)timeout->tv_sec * 1000000000LL + (int64_t)timeout->tv_nsec) {
                errno = ETIMEDOUT;
                return -1;
            }
        }
    }
}

/* The polling waiter above needs no wakeup. */
static inline long rt_shm_futex_wake(_Atomic uint32_t *uaddr, int count) {
    (void)uaddr;
    (void)count;
    return 0;
}
#endif

static inline uint32_t rt_shm_read_u32_le(const uint8_t *p) {
    uint32_t v = 0;
    memcpy(&v, p, sizeof(v));
    return v;
}

static inline uint64_t rt_shm_read_u64_le(const uint8_t *p) {
    uint64_t v = 0;
    memcpy(&v, p, sizeof(v));
    return v;
}

static inline void rt_shm_write_u64_le(uint8_t *p, uint64_t v) {
    memcpy(p, &v, sizeof(v));
}

static inline uint32_t rt_shm_write_text(uint8_t *resp, uint32_t resp_cap, const char *msg) {
    size_t n = strlen(msg);
    if (n > (size_t)resp_cap) n = (size_t)resp_cap;
    if (n > 0) memcpy(resp, msg, n);
    return (uint32_t)n;
}

/* Creates <session_dir>/rpc.shm, takes its liveness flock, and initializes the 64-byte SPSC ring header. */
static bool rt_shm_init(RtState *st, uint64_t cap_req, char *errbuf, size_t errsz) {
    if (st->shm_base != NULL || rt_shm_lock_fd >= 0) {
        snprintf(errbuf, errsz, "SHM ring already initialized");
        return false;
    }
    if (st->dir_fd < 0 || st->session_dir[0] == '\0') {
        snprintf(errbuf, errsz, "session directory not initialized");
        return false;
    }
    uint64_t cap = cap_req == 0 ? (uint64_t)RT_SHM_DEFAULT_CAP : cap_req;
    if (cap < RT_SHM_MIN_CAP) cap = RT_SHM_MIN_CAP;
    if (cap > RT_SHM_MAX_CAP) cap = RT_SHM_MAX_CAP;
    cap = (cap + 63u) & ~UINT64_C(63);
    if (cap > RT_SHM_MAX_CAP) cap = RT_SHM_MAX_CAP;

    size_t total_size = (size_t)(64u + 2u * cap);
    int fd = openat(st->dir_fd, "rpc.shm", O_CREAT | O_RDWR | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    if (fd < 0) {
        snprintf(errbuf, errsz, "openat rpc.shm failed: %s", strerror(errno));
        return false;
    }
    /* Held until rt_shm_cleanup (or process death): a client's LOCK_SH probe succeeds only once it is gone. */
    if (flock(fd, LOCK_EX | LOCK_NB) != 0) {
        snprintf(errbuf, errsz, "flock rpc.shm failed: %s", strerror(errno));
        close(fd);
        unlinkat(st->dir_fd, "rpc.shm", 0);
        return false;
    }
    if (ftruncate(fd, (off_t)total_size) != 0) {
        snprintf(errbuf, errsz, "ftruncate rpc.shm failed: %s", strerror(errno));
        close(fd);
        unlinkat(st->dir_fd, "rpc.shm", 0);
        return false;
    }
    void *base = mmap(NULL, total_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (base == MAP_FAILED) {
        snprintf(errbuf, errsz, "mmap rpc.shm failed: %s", strerror(errno));
        close(fd);
        unlinkat(st->dir_fd, "rpc.shm", 0);
        return false;
    }

    int pn = snprintf(st->shm_path, sizeof(st->shm_path), "%s/rpc.shm", st->session_dir);
    if (pn <= 0 || (size_t)pn >= sizeof(st->shm_path)) {
        munmap(base, total_size);
        close(fd);
        unlinkat(st->dir_fd, "rpc.shm", 0);
        st->shm_path[0] = '\0';
        snprintf(errbuf, errsz, "rpc.shm path exceeds PATH_MAX");
        return false;
    }

    RtShmHeader *hdr = (RtShmHeader *)base;
    memset(hdr, 0, sizeof(*hdr));
    hdr->magic = RT_SHM_MAGIC;
    hdr->version = RT_SHM_VERSION;
    atomic_store_explicit(&hdr->flags, RT_SHM_FLAG_LIVENESS, memory_order_relaxed);
    hdr->req_off = 64u;
    hdr->req_cap = (uint32_t)cap;
    hdr->resp_off = (uint32_t)(64u + cap);
    hdr->resp_cap = (uint32_t)cap;
    atomic_store_explicit(&hdr->req_seq, 0u, memory_order_relaxed);
    atomic_store_explicit(&hdr->req_len, 0u, memory_order_relaxed);
    atomic_store_explicit(&hdr->daemon_sleeping, 0u, memory_order_relaxed);
    atomic_store_explicit(&hdr->resp_seq, 0u, memory_order_relaxed);
    atomic_store_explicit(&hdr->resp_len, 0u, memory_order_relaxed);
    atomic_store_explicit(&hdr->client_sleeping, 0u, memory_order_relaxed);
    hdr->reserved = 0u;
    atomic_thread_fence(memory_order_release);

    rt_shm_lock_fd = fd;
    st->shm_base = base;
    st->shm_size = total_size;
    st->shm_req_off = 64u;
    st->shm_req_cap = (uint32_t)cap;
    st->shm_resp_off = (uint32_t)(64u + cap);
    st->shm_resp_cap = (uint32_t)cap;
    st->shm_last_req_seq = 0u;
    st->shm_active = false;
    st->shm_detach_requested = false;
    st->shm_resp_capture = false;
    st->shm_resp_overflow = false;
    st->shm_resp_pos = 0;
    return true;
}

/* Marks the ring closed for good: the flag first, then the resp_seq closed bit (so a client parked in
 * FUTEX_WAIT on resp_seq can never miss the close), then wakes every waiter. */
static void rt_shm_mark_closed(RtShmHeader *hdr) {
    atomic_fetch_or_explicit(&hdr->flags, RT_SHM_FLAG_CLOSED, memory_order_seq_cst);
    atomic_fetch_or_explicit(&hdr->resp_seq, RT_SHM_SEQ_CLOSED, memory_order_seq_cst);
    rt_shm_futex_wake(&hdr->resp_seq, INT_MAX);
}

/* Marks the ring closed, wakes any waiting client, unmaps, drops the liveness lock, and unlinks rpc.shm. */
static void rt_shm_cleanup(RtState *st) {
    if (st->shm_base != NULL) {
        rt_shm_mark_closed((RtShmHeader *)st->shm_base);
        munmap(st->shm_base, st->shm_size);
        st->shm_base = NULL;
        st->shm_size = 0;
        st->shm_active = false;
        st->shm_resp_capture = false;
    }
    if (rt_shm_lock_fd >= 0) {
        close(rt_shm_lock_fd);
        rt_shm_lock_fd = -1;
    }
    if (st->dir_fd >= 0) {
        unlinkat(st->dir_fd, "rpc.shm", 0);
    }
    st->shm_path[0] = '\0';
}

/* Handles binary zero-copy tensor upload:
 *   [0]=0x01, [1]=dtype_code, [2..4)=0, [4..12)=numel_u64, [12..]=raw_bytes.
 * Every header field comes from head, the private snapshot of the first 12 request bytes; only the raw payload
 * is copied straight out of the shared request buffer (req), whose bounds were validated against req_len.
 * Writes "OK <handle>\n" or "ERR 0 0 <code> <msg>\n" into resp_buf. */
static uint32_t rt_shm_handle_bin_upload(RtState *st, const uint8_t *head, const uint8_t *req, uint32_t req_len,
                                         uint8_t *resp, uint32_t resp_cap) {
    ht_dense_invalidate(st);
    rt_bulk_stage_guard(st, "SHM_BIN_UPLOAD");
    if (st->poisoned) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_SESSION_POISONED session is poisoned\n");
    }
    if (req_len < RT_SHM_BIN_HDR) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_PARSE binary upload header truncated\n");
    }
    uint8_t dt_code = head[1];
    if (dt_code > (uint8_t)DT_U8) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_INVALID_ARG unknown dtype code\n");
    }
    RtDtype dt = (RtDtype)dt_code;
    size_t dt_sz = rt_dtype_size(dt);
    uint64_t numel_u64 = rt_shm_read_u64_le(head + 4);
    if (dt_sz == 0 || numel_u64 > (uint64_t)INT64_MAX || numel_u64 > SIZE_MAX / dt_sz) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_INVALID_ARG binary upload numel overflow\n");
    }
    size_t expected = (size_t)numel_u64 * dt_sz;
    if ((size_t)(req_len - RT_SHM_BIN_HDR) != expected) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_INVALID_ARG binary upload byte size mismatch\n");
    }
    /* This frame bypasses handle_line, so it repeats the UPLOAD_INLINE/UPLOAD capture check
     * before allocating anything: memset nodes cannot record a larger upload. */
    if (st->is_cuda && st->cu.is_capturing && !rt_cuda_upload_capturable(expected)) {
        return rt_shm_write_text(resp, resp_cap, "ERR 0 0 ERR_CAPTURE " RT_CGRAPH_NO_UPLOAD "\n");
    }
    uint64_t h = 0;
    char errbuf[256] = {0};
    int slot = rt_alloc_slot_ex(st, dt, (int64_t)numel_u64, false, &h, errbuf, sizeof(errbuf));
    if (slot < 0) {
        char out[384];
        snprintf(out, sizeof(out), "ERR 0 0 %s %s\n",
                 st->poisoned ? "ERR_SESSION_POISONED" : "ERR_OOM",
                 errbuf[0] ? errbuf : "allocation failed");
        return rt_shm_write_text(resp, resp_cap, out);
    }
    RtSlot *s = &st->slots[slot];
    if (expected > 0) {
        if (s->is_cuda) {
            CUresult r = rt_cuda_upload_bytes_cap_safe(st, s->dev_ptr, req + RT_SHM_BIN_HDR, expected);
            if (r != CUDA_SUCCESS) {
                rt_free_slot_idx(st, slot);
                return rt_shm_write_text(resp, resp_cap,
                                         st->poisoned
                                             ? "ERR 0 0 ERR_SESSION_POISONED cuMemcpyHtoD_v2 failed\n"
                                             : "ERR 0 0 ERR_CUDA cuMemcpyHtoD_v2 failed\n");
            }
        } else {
            memcpy(s->host_ptr, req + RT_SHM_BIN_HDR, expected);
        }
    }
    /* A negotiated ring always has room for this fixed-size unsigned reply. */
    char out[32] = "OK ";
    size_t len = 3u + rt_fmt_u64(out + 3, h);
    out[len++] = '\n';
    if (len > resp_cap) len = resp_cap;
    memcpy(resp, out, len);
    return (uint32_t)len;
}

/* Handles binary zero-copy tensor download directly into SHM resp_buf:
 *   Req:  [0]=0x02, [1..4)=0, [4..12)=handle_u64 (read from head, the private request snapshot).
 *   Resp: [0]=0x00, [1..4)=0, [4..12)=nbytes_u64, [12..]=raw_bytes (or [0]=0xFF + ASCII err). */
static uint32_t rt_shm_handle_bin_download(RtState *st, const uint8_t *head, uint32_t req_len,
                                           uint8_t *resp, uint32_t resp_cap) {
    const char *err_msg = NULL;
    rt_bulk_stage_guard(st, "SHM_BIN_DOWNLOAD");
    if (st->poisoned) {
        err_msg = "ERR_SESSION_POISONED session is poisoned";
    } else if (st->cu.is_capturing) {
        /* As handle_line refuses DOWNLOAD*: the readback would sync the capturing stream. */
        err_msg = "ERR_CAPTURE " RT_CGRAPH_NO_DOWNLOAD;
    } else if (req_len != RT_SHM_BIN_HDR) {
        err_msg = "ERR_PARSE binary download expects 12-byte request";
    } else {
        uint64_t h = rt_shm_read_u64_le(head + 4);
        RtSlot *s = rt_lookup_handle(st, h);
        if (!s) {
            err_msg = "ERR_STALE_HANDLE stale handle";
        } else if (s->is_cuda && rt_cuda_sync(st) != CUDA_SUCCESS) {
            err_msg = "ERR_SESSION_POISONED cuStreamSynchronize before download failed";
        } else if (resp_cap < RT_SHM_BIN_HDR || s->nbytes > (size_t)resp_cap - RT_SHM_BIN_HDR) {
            err_msg = "ERR_TOO_LARGE tensor exceeds SHM response buffer capacity";
        } else {
            resp[0] = RT_SHM_BIN_OK;
            resp[1] = 0;
            resp[2] = 0;
            resp[3] = 0;
            rt_shm_write_u64_le(resp + 4, (uint64_t)s->nbytes);
            if (s->nbytes > 0) {
                if (s->is_cuda) {
                    if (st->cu.cuMemcpyDtoH_v2(resp + RT_SHM_BIN_HDR, s->dev_ptr, s->nbytes) != CUDA_SUCCESS) {
                        err_msg = "ERR_CUDA cuMemcpyDtoH_v2 failed";
                    }
                } else if (s->is_mmap) {
                    if (!rt_memcpy_sigbus_guarded(resp + RT_SHM_BIN_HDR, s->host_ptr, s->nbytes)) {
                        err_msg = "ERR_IO binary download mmap I/O error (SIGBUS: backing file truncated)";
                    }
                } else {
                    memcpy(resp + RT_SHM_BIN_HDR, s->host_ptr, s->nbytes);
                }
            }
            if (!err_msg) {
                return (uint32_t)(RT_SHM_BIN_HDR + s->nbytes);
            }
        }
    }
    if (resp_cap == 0) return 0;
    resp[0] = RT_SHM_BIN_ERR;
    size_t elen = strlen(err_msg);
    if (elen > (size_t)resp_cap - 1u) elen = (size_t)resp_cap - 1u;
    if (elen > 0) memcpy(resp + 1, err_msg, elen);
    return (uint32_t)(1u + elen);
}

/* A failed binary frame ends an open capture, as send_err does for a failed text request (the
 * graph would silently lack the frame's work), and its error text (a "\n"-terminated line when
 * text is set) gets the same note when it fits. Returns the response length. */
static uint32_t rt_shm_note_capture_abort(RtState *st, uint8_t *resp, uint32_t n, uint32_t cap, bool text) {
    bool cap_aborted = rt_cgraph_abort_capture(st);
    if (st) rt_cu_aux_force_join(st);
    if (!cap_aborted) return n;
    static const char note[] = " (CUDA Graph capture aborted)";
    uint32_t body = (text && n > 0u && resp[n - 1u] == '\n') ? n - 1u : n;
    if ((uint64_t)body + (sizeof(note) - 1u) + (text ? 1u : 0u) > (uint64_t)cap) return n;
    memcpy(resp + body, note, sizeof(note) - 1u);
    body += (uint32_t)(sizeof(note) - 1u);
    if (text) resp[body++] = '\n';
    return body;
}

/* Writes the text error for a request the ring rejects before handle_line runs (framing errors),
 * aborting an open capture with the same note, as send_err does (rev-1 R47 LOW-1). */
static uint32_t rt_shm_text_err(RtState *st, uint8_t *resp, uint32_t cap, const char *msg) {
    return rt_shm_note_capture_abort(st, resp, rt_shm_write_text(resp, cap, msg), cap, true);
}

/* Checks whether the paired AF_UNIX client socket has closed or errored. */
static bool rt_shm_client_disconnected(int cli_fd) {
    if (cli_fd < 0) return true;
    struct pollfd pfd;
    pfd.fd = cli_fd;
    pfd.events = POLLIN | POLLHUP | POLLERR;
    pfd.revents = 0;
    int pr = poll(&pfd, 1, 0);
    if (pr <= 0) return false;
    if (pfd.revents & (POLLHUP | POLLERR | POLLNVAL)) return true;
    if (pfd.revents & POLLIN) {
        char peek_b = 0;
        ssize_t n = recv(cli_fd, &peek_b, 1, MSG_PEEK | MSG_DONTWAIT);
        if (n == 0) return true;
    }
    return false;
}

/* Publishes the response to request seq: resp_len, then resp_seq = seq (both release), and wakes the client if
 * it is parked in futex. Echoing the served seq (never a free-running counter) lets the client require an exact
 * match, so a response can only ever be taken as the answer to the request that produced it. */
static inline void rt_shm_publish_resp(RtShmHeader *hdr, uint32_t seq, uint32_t resp_len) {
    atomic_store_explicit(&hdr->resp_len, resp_len, memory_order_release);
    atomic_store_explicit(&hdr->resp_seq, seq & RT_SHM_SEQ_MASK, memory_order_release);
    atomic_thread_fence(memory_order_seq_cst);
    if (atomic_load_explicit(&hdr->client_sleeping, memory_order_acquire) != 0u) {
        rt_shm_futex_wake(&hdr->resp_seq, 1);
    }
}

/* Main SHM SPSC ring service loop. Returns true if detached back to AF_UNIX, false to stop. */
static bool rt_shm_serve_loop(RtState *st, int cli_fd, volatile sig_atomic_t *stop_flag,
                              bool (*line_fn)(RtState *, int, char *)) {
    RtShmHeader *hdr = (RtShmHeader *)st->shm_base;
    const uint8_t *req_buf = (const uint8_t *)st->shm_base + st->shm_req_off;
    uint8_t *resp_buf = (uint8_t *)st->shm_base + st->shm_resp_off;
    char stack_line[4096];
    char *heap_line = NULL;
    size_t heap_cap = 0;
    bool keep_running = true;

    st->shm_active = true;
    st->shm_detach_requested = false;

    while (!(*stop_flag)) {
        uint32_t last_seq = st->shm_last_req_seq;
        uint32_t cur_seq = atomic_load_explicit(&hdr->req_seq, memory_order_acquire);

        /* Phase 1: bounded pause-spin before parking. TSan parks immediately.
         * After the fast counter burst, spin up to 4 ms wall-clock (checked every 4096 iters)
         * so AArch64 (1-cycle yield) and x86-64 alike avoid futex wakeup latency on sub-4ms RPC gaps. */
        for (int i = 0; i < RT_SHM_SPIN_ITERS && cur_seq == last_seq && !*stop_flag; ++i) {
            rt_cpu_relax();
            cur_seq = atomic_load_explicit(&hdr->req_seq, memory_order_acquire);
        }
#if !defined(RT_HAS_TSAN)
        if (cur_seq == last_seq && !(*stop_flag)) {
            struct timespec ts0;
            if (clock_gettime(CLOCK_MONOTONIC, &ts0) == 0) {
                uint64_t spin_end = (uint64_t)ts0.tv_sec * UINT64_C(1000000000) +
                                    (uint64_t)ts0.tv_nsec + UINT64_C(4000000);
                while (cur_seq == last_seq && !(*stop_flag)) {
                    for (int k = 0; k < 4096 && cur_seq == last_seq && !*stop_flag; ++k) {
                        rt_cpu_relax();
                        cur_seq = atomic_load_explicit(&hdr->req_seq, memory_order_acquire);
                    }
                    if (cur_seq != last_seq || *stop_flag) break;
                    struct timespec tsn;
                    if (clock_gettime(CLOCK_MONOTONIC, &tsn) != 0) break;
                    uint64_t now_ns = (uint64_t)tsn.tv_sec * UINT64_C(1000000000) + (uint64_t)tsn.tv_nsec;
                    if (now_ns >= spin_end) break;
                }
            }
        }
#endif

        /* Phase 2: futex sleep in 50 ms increments so client death or SIGTERM exits cleanly. */
        while (cur_seq == last_seq && !(*stop_flag)) {
            atomic_store_explicit(&hdr->daemon_sleeping, 1u, memory_order_release);
            atomic_thread_fence(memory_order_seq_cst);
            cur_seq = atomic_load_explicit(&hdr->req_seq, memory_order_acquire);
            if (cur_seq != last_seq) {
                atomic_store_explicit(&hdr->daemon_sleeping, 0u, memory_order_release);
                break;
            }
            struct timespec ts;
            ts.tv_sec = 0;
            ts.tv_nsec = 50L * 1000L * 1000L; /* 50 ms */
            (void)rt_shm_futex_wait(&hdr->req_seq, last_seq, &ts);
            atomic_store_explicit(&hdr->daemon_sleeping, 0u, memory_order_release);
            cur_seq = atomic_load_explicit(&hdr->req_seq, memory_order_acquire);
            if (cur_seq != last_seq) break;
            if (rt_shm_client_disconnected(cli_fd)) {
                keep_running = false;
                goto done;
            }
        }
        if (*stop_flag) {
            keep_running = false;
            break;
        }

        st->shm_last_req_seq = cur_seq;
        /* Acquire after req_seq: pairs with the client's release-store of req_len before req_seq. */
        uint32_t rlen = atomic_load_explicit(&hdr->req_len, memory_order_acquire);
        if (rlen > st->shm_req_cap) {
            uint32_t n = rt_shm_text_err(st, resp_buf, st->shm_resp_cap,
                                         "ERR 0 0 ERR_PARSE request exceeds shm_req_cap\n");
            rt_shm_publish_resp(hdr, cur_seq, n);
            continue;
        }

        /* Snapshot the binary header (and with it the request kind) once; never re-read it from req_buf. */
        uint8_t head[RT_SHM_BIN_HDR];
        memset(head, 0, sizeof(head));
        if (rlen > 0) memcpy(head, req_buf, rlen < RT_SHM_BIN_HDR ? rlen : RT_SHM_BIN_HDR);
        if (rlen > 0 && head[0] == RT_SHM_BIN_UPLOAD) {
            uint32_t n = rt_shm_handle_bin_upload(st, head, req_buf, rlen, resp_buf, st->shm_resp_cap);
            if (n >= 4u && memcmp(resp_buf, "ERR ", 4) == 0) {
                n = rt_shm_note_capture_abort(st, resp_buf, n, st->shm_resp_cap, true);
            }
            rt_shm_publish_resp(hdr, cur_seq, n);
            continue;
        }
        if (rlen > 0 && head[0] == RT_SHM_BIN_DOWNLOAD) {
            uint32_t n = rt_shm_handle_bin_download(st, head, rlen, resp_buf, st->shm_resp_cap);
            if (n >= 1u && resp_buf[0] == RT_SHM_BIN_ERR) {
                n = rt_shm_note_capture_abort(st, resp_buf, n, st->shm_resp_cap, false);
            }
            rt_shm_publish_resp(hdr, cur_seq, n);
            continue;
        }

        /* In-place bulk update, optionally chained with one V1 text request that runs only after the
         * update succeeded (e.g. the PLAN_RUN consuming the updated inputs), saving a ring round trip:
         *   [0]=0x03, [1]=flags, [2..4)=0, [4..8)=frame_len u32, [8..12)=0, [12, 12+frame_len)=MLB1 frame
         *   (handles are the targets; frame_len 0 = no update, then a request line is required),
         *   [12+frame_len, rlen)=optional V1 request line. The reply is the chained
         *   request's reply, or the update's own "OK h1 .. hn" / "ERR 0 0 ..." line when nothing is chained or
         *   it fails. With flags RT_SHM_BULK_INTO_READ a successful chained reply "OK <id> <h> ...\n" is followed
         *   by the raw bytes of tensor h when they fit (see rt_bulk_shm_append_output). */
        const uint8_t *line_src = req_buf;
        uint32_t line_len = rlen;
        bool append_out = false;
        if (rlen > 0 && head[0] == RT_SHM_BIN_BULK_INTO) {
            uint32_t flen = rt_shm_read_u32_le(head + 4);
            bool ok = false;
            uint32_t n;
            if (rlen < RT_SHM_BIN_HDR || (head[1] & ~RT_SHM_BULK_INTO_READ) || head[2] || head[3] ||
                rt_shm_read_u32_le(head + 8) != 0u ||
                flen > rlen - RT_SHM_BIN_HDR) {
                rt_bulk_stage_guard(st, "SHM_BIN_BULK_INTO");
                n = rt_shm_write_text(resp_buf, st->shm_resp_cap, "ERR 0 0 ERR_PARSE invalid binary bulk header\n");
            } else if (flen == 0u) {
                /* No update: only the chained request (and its appended output) runs. */
                rt_bulk_stage_guard(st, "SHM_BIN_BULK_INTO");
                ok = rlen > RT_SHM_BIN_HDR;
                n = ok ? 0u : rt_shm_write_text(resp_buf, st->shm_resp_cap, "ERR 0 0 ERR_PARSE empty binary bulk frame\n");
            } else {
                n = rt_bulk_shm_into(st, req_buf + RT_SHM_BIN_HDR, flen, resp_buf, st->shm_resp_cap, &ok);
            }
            if (!ok || flen == rlen - RT_SHM_BIN_HDR) {
                if (!ok) n = rt_shm_note_capture_abort(st, resp_buf, n, st->shm_resp_cap, true);
                rt_shm_publish_resp(hdr, cur_seq, n);
                continue;
            }
            line_src = req_buf + RT_SHM_BIN_HDR + flen;
            line_len = rlen - RT_SHM_BIN_HDR - flen;
            append_out = (head[1] & RT_SHM_BULK_INTO_READ) != 0;
        }
        rt_bulk_prefetch_arm(append_out);

        /* Standard text RPC: copy the request line into private memory FIRST (the client can rewrite the
         * MAP_SHARED buffer at any time), then strip one optional trailing LF and reject any NUL, CR or
         * remaining LF in the private copy before dispatching handle_line. */
        rlen = line_len;
        char *line = stack_line;
        if ((size_t)rlen + 1u > sizeof(stack_line)) {
            if ((size_t)rlen + 1u > heap_cap) {
                char *nb = (char *)realloc(heap_line, (size_t)rlen + 1u);
                if (!nb) {
                    uint32_t n = rt_shm_text_err(st, resp_buf, st->shm_resp_cap,
                                                 "ERR 0 0 ERR_OOM failed to allocate line buffer\n");
                    rt_shm_publish_resp(hdr, cur_seq, n);
                    continue;
                }
                heap_line = nb;
                heap_cap = (size_t)rlen + 1u;
            }
            line = heap_line;
        }
        if (rlen > 0) memcpy(line, line_src, rlen);
        uint32_t tlen = rlen;
        if (tlen > 0 && line[tlen - 1] == '\n') tlen--;
        line[tlen] = '\0';
        const char *bad = NULL;
        if (memchr(line, '\0', tlen) != NULL) {
            bad = "ERR 0 0 ERR_PARSE NUL byte not allowed\n";
        } else if (memchr(line, '\r', tlen) != NULL) {
            bad = "ERR 0 0 ERR_PARSE CR not allowed\n";
        } else if (memchr(line, '\n', tlen) != NULL) {
            bad = "ERR 0 0 ERR_PARSE embedded LF not allowed\n";
        }
        if (bad != NULL) {
            uint32_t n = rt_shm_text_err(st, resp_buf, st->shm_resp_cap, bad);
            rt_shm_publish_resp(hdr, cur_seq, n);
            continue;
        }

        st->shm_resp_capture = true;
        st->shm_resp_overflow = false;
        st->shm_resp_pos = 0;
        bool cont = line_fn(st, cli_fd, line);
        st->shm_resp_capture = false;

        uint32_t out_len = 0;
        if (st->shm_resp_overflow) {
            /* The client sees a failure, so a capture must not keep the request's work. */
            out_len = rt_shm_text_err(st, resp_buf, st->shm_resp_cap,
                                      "ERR 0 0 ERR_INTERNAL response exceeds shm_resp_cap\n");
        } else {
            out_len = (uint32_t)st->shm_resp_pos;
            if (append_out && cont) out_len = rt_bulk_shm_append_output(st, resp_buf, out_len, st->shm_resp_cap);
        }
        rt_bulk_prefetch_arm(false);
        rt_shm_publish_resp(hdr, cur_seq, out_len);

        if (!cont) {
            keep_running = false;
            rt_shm_mark_closed(hdr);
            break;
        }
        if (st->shm_detach_requested) {
            keep_running = true;
            break;
        }
    }

done:
    free(heap_line);
    st->shm_active = false;
    st->shm_resp_capture = false;
    return keep_running;
}

#endif /* ALIEN_ML_RT_SHM_H */
