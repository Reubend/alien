/* M11 In-Process Zero-IPC GPU FFI Certification, Hostile Probes, TSan Multi-Context Stress,
 * Bit-Exact Parity, and Daemon (POSIX SHM SPSC) vs In-Process FFI Benchmark Harness.
 *
 * Modes:
 *   --hostile [--cpu]           Run 16 hostile FFI probes + leak check (ideal under ASan+UBSan)
 *   --tsan                      Run 4-context x 8-thread concurrent stress (ideal under TSan)
 *   --parity <daemon-bin>       Verify bit-exact parity (max_abs == 0.0) across GEMM, TBE, FA2,
 *                               PLAN_RUN, UPLOAD_MULTI/DOWNLOAD_MULTI, EXT_MULTI, and CUDA Graphs
 *   --bench <daemon-bin>        Run interleaved Daemon (SHM SPSC) vs In-Process FFI GPU benchmarks
 */

#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <linux/futex.h>

#include "../../ext/ml/rt_ffi_api.h"
#include "../../ext/ml/rt_dlpack.h"

/* -------------------------------------------------------------------------
 * Utilities & Timing
 * ------------------------------------------------------------------------- */

static int g_fails = 0;

static void chk(bool cond, const char *what) {
    if (!cond) {
        fprintf(stderr, "[FAIL] %s (last_error=%s)\n", what, alien_ml_ffi_last_error());
        g_fails++;
    }
}

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * UINT64_C(1000000000) + (uint64_t)ts.tv_nsec;
}

static int cmp_double(const void *a, const void *b) {
    double da = *(const double *)a, db = *(const double *)b;
    return (da > db) - (da < db);
}

static double median_of(double *arr, int n) {
    qsort(arr, (size_t)n, sizeof(double), cmp_double);
    if (n <= 0) return 0.0;
    return (n & 1) ? arr[n / 2] : 0.5 * (arr[n / 2 - 1] + arr[n / 2]);
}

static void fill_f32_det(float *dst, int64_t n, uint32_t seed, float scale) {
    uint32_t x = seed ? seed : 1u;
    for (int64_t i = 0; i < n; ++i) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        float u = (float)(x & 0xFFFFu) / 65536.0f - 0.5f;
        dst[i] = u * scale;
    }
}

static double max_abs_diff_f32(const float *a, const float *b, int64_t n, bool *out_bit_exact) {
    double m = 0.0;
    bool exact = true;
    for (int64_t i = 0; i < n; ++i) {
        uint32_t ua = 0, ub = 0;
        memcpy(&ua, &a[i], 4);
        memcpy(&ub, &b[i], 4);
        if (ua != ub) exact = false;
        double d = fabs((double)a[i] - (double)b[i]);
        if (isnan(d) || d > m) m = isnan(d) ? 1e30 : d;
    }
    if (out_bit_exact) *out_bit_exact = exact;
    return m;
}

/* -------------------------------------------------------------------------
 * Minimal POSIX SHM SPSC Daemon Client (mirrors lib/ml/runtime.aln)
 * ------------------------------------------------------------------------- */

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
} ShmHdr;

typedef struct {
    pid_t pid;
    int sock_fd;
    int shm_fd;
    uint8_t *shm_base;
    size_t shm_size;
    ShmHdr *hdr;
    uint64_t next_id;
    char sess_dir[PATH_MAX];
} DaemonCli;

static bool write_all_fd(int fd, const void *buf, size_t n) {
    const uint8_t *p = (const uint8_t *)buf;
    size_t off = 0;
    while (off < n) {
        ssize_t w = write(fd, p + off, n - off);
        if (w < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        off += (size_t)w;
    }
    return true;
}

static ssize_t read_line_fd(int fd, char *buf, size_t cap) {
    size_t pos = 0;
    while (pos + 1 < cap) {
        char c = 0;
        ssize_t r = read(fd, &c, 1);
        if (r < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (r == 0) break;
        buf[pos++] = c;
        if (c == '\n') break;
    }
    buf[pos] = '\0';
    return (ssize_t)pos;
}

static bool daemon_shm_call(DaemonCli *d, const void *req, uint32_t req_len, void *resp, uint32_t resp_cap,
                            uint32_t *out_len) {
    if (!d || !d->hdr || req_len > d->hdr->req_cap) return false;
    memcpy(d->shm_base + d->hdr->req_off, req, req_len);
    atomic_store_explicit(&d->hdr->req_len, req_len, memory_order_relaxed);
    uint32_t prev_resp = atomic_load_explicit(&d->hdr->resp_seq, memory_order_acquire);
    uint32_t nseq = atomic_load_explicit(&d->hdr->req_seq, memory_order_relaxed) + 1u;
    atomic_store_explicit(&d->hdr->req_seq, nseq, memory_order_release);
    if (atomic_load_explicit(&d->hdr->daemon_sleeping, memory_order_seq_cst) != 0) {
        syscall(SYS_futex, (uint32_t *)&d->hdr->req_seq, FUTEX_WAKE, 1, NULL, NULL, 0);
    }
    int spins = 0;
    while (atomic_load_explicit(&d->hdr->resp_seq, memory_order_acquire) == prev_resp) {
        if (++spins > 2000) {
            atomic_store_explicit(&d->hdr->client_sleeping, 1u, memory_order_seq_cst);
            if (atomic_load_explicit(&d->hdr->resp_seq, memory_order_acquire) == prev_resp) {
                struct timespec ts = {30, 0};
                syscall(SYS_futex, (uint32_t *)&d->hdr->resp_seq, FUTEX_WAIT, prev_resp, &ts, NULL, 0);
            }
            atomic_store_explicit(&d->hdr->client_sleeping, 0u, memory_order_relaxed);
        }
    }
    uint32_t rlen = atomic_load_explicit(&d->hdr->resp_len, memory_order_acquire);
    if (rlen > resp_cap || rlen > d->hdr->resp_cap) return false;
    if (rlen > 0) memcpy(resp, d->shm_base + d->hdr->resp_off, rlen);
    if (out_len) *out_len = rlen;
    return true;
}

static bool daemon_start(DaemonCli *d, const char *rt_bin, const char *backend) {
    memset(d, 0, sizeof(*d));
    d->sock_fd = -1;
    d->shm_fd = -1;
    d->next_id = 1;
    int pfd[2];
    if (pipe(pfd) != 0) return false;
    pid_t pid = fork();
    if (pid < 0) {
        close(pfd[0]);
        close(pfd[1]);
        return false;
    }
    if (pid == 0) {
        close(pfd[0]);
        dup2(pfd[1], STDOUT_FILENO);
        close(pfd[1]);
        setenv("ALIEN_ML_PLAN_CGRAPH", "1", 1);
        execl(rt_bin, rt_bin, "--backend", backend, (char *)NULL);
        _exit(127);
    }
    close(pfd[1]);
    d->pid = pid;
    char line[4096];
    ssize_t n = read_line_fd(pfd[0], line, sizeof(line));
    close(pfd[0]);
    if (n <= 0 || strncmp(line, "READY ", 6) != 0) return false;
    char sock_path[PATH_MAX], sdir[PATH_MAX], be[64];
    if (sscanf(line, "READY %4095s %4095s %63s", sock_path, sdir, be) != 3) return false;
    snprintf(d->sess_dir, sizeof(d->sess_dir), "%s", sdir);

    int sfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sfd < 0) return false;
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    size_t sp_len = strlen(sock_path);
    if (sp_len == 0 || sp_len >= sizeof(addr.sun_path)) {
        close(sfd);
        return false;
    }
    memcpy(addr.sun_path, sock_path, sp_len + 1u);
    if (connect(sfd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        close(sfd);
        return false;
    }
    d->sock_fd = sfd;

    const char *init_cmd = "V1 1 SHM_INIT 4194304\n";
    if (!write_all_fd(sfd, init_cmd, strlen(init_cmd))) return false;
    if (read_line_fd(sfd, line, sizeof(line)) <= 0) return false;
    char shm_path[PATH_MAX];
    unsigned long long shm_sz = 0;
    if (sscanf(line, "OK 1 SHM %4095s %llu", shm_path, &shm_sz) != 2) return false;

    int shm_fd = open(shm_path, O_RDWR);
    if (shm_fd < 0) return false;
    void *base = mmap(NULL, (size_t)shm_sz, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (base == MAP_FAILED) {
        close(shm_fd);
        return false;
    }
    d->shm_fd = shm_fd;
    d->shm_base = (uint8_t *)base;
    d->shm_size = (size_t)shm_sz;
    d->hdr = (ShmHdr *)base;

    const char *enter_cmd = "V1 2 SHM_ENTER\n";
    if (!write_all_fd(sfd, enter_cmd, strlen(enter_cmd))) return false;
    if (read_line_fd(sfd, line, sizeof(line)) <= 0 || strncmp(line, "OK 2 SHM_READY", 14) != 0) return false;
    return true;
}

static bool daemon_rpc(DaemonCli *d, const char *cmd, char *payload, size_t pcap) {
    uint64_t id = ++d->next_id;
    char req[8192];
    int rn = snprintf(req, sizeof(req), "V1 %" PRIu64 " %s\n", id, cmd);
    if (rn <= 0 || (size_t)rn >= sizeof(req)) return false;
    char resp[8192];
    uint32_t rlen = 0;
    if (!daemon_shm_call(d, req, (uint32_t)rn, resp, (uint32_t)(sizeof(resp) - 1), &rlen)) return false;
    while (rlen > 0 && (resp[rlen - 1] == '\n' || resp[rlen - 1] == '\r')) rlen--;
    resp[rlen] = '\0';
    char pfx[64];
    int pn = snprintf(pfx, sizeof(pfx), "OK %" PRIu64, id);
    if (strncmp(resp, pfx, (size_t)pn) != 0) {
        fprintf(stderr, "[DAEMON-ERR] cmd='%.80s' resp='%s'\n", cmd, resp);
        return false;
    }
    const char *rest = resp + pn;
    if (*rest == ' ') rest++;
    if (payload && pcap > 0) snprintf(payload, pcap, "%s", rest);
    return true;
}

static bool daemon_upload_raw(DaemonCli *d, uint8_t dt_code, int64_t numel, const void *src, size_t nbytes,
                              uint64_t *out_h) {
    size_t flen = 12u + nbytes;
    uint8_t *frame = (uint8_t *)malloc(flen);
    if (!frame) return false;
    frame[0] = 1u; /* binary upload */
    frame[1] = dt_code;
    frame[2] = 0u;
    frame[3] = 0u;
    uint64_t u_numel = (uint64_t)numel;
    memcpy(frame + 4, &u_numel, 8);
    if (nbytes > 0) memcpy(frame + 12, src, nbytes);
    char resp[256];
    uint32_t rlen = 0;
    bool ok = daemon_shm_call(d, frame, (uint32_t)flen, resp, (uint32_t)(sizeof(resp) - 1), &rlen);
    free(frame);
    if (!ok) return false;
    while (rlen > 0 && resp[rlen - 1] == '\n') rlen--;
    resp[rlen] = '\0';
    if (strncmp(resp, "OK ", 3) != 0) return false;
    *out_h = strtoull(resp + 3, NULL, 10);
    return *out_h != 0;
}

static bool daemon_upload_into(DaemonCli *d, uint64_t dst_h, uint8_t dt_code, int64_t numel, const void *src,
                               size_t nbytes) {
    uint64_t tmp = 0;
    if (!daemon_upload_raw(d, dt_code, numel, src, nbytes, &tmp)) return false;
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "COPY_INTO %" PRIu64 " %" PRIu64, tmp, dst_h);
    bool ok = daemon_rpc(d, cmd, NULL, 0);
    char fcmd[64];
    snprintf(fcmd, sizeof(fcmd), "FREE %" PRIu64, tmp);
    (void)daemon_rpc(d, fcmd, NULL, 0);
    return ok;
}

static bool daemon_download_raw(DaemonCli *d, uint64_t h, void *dst, size_t cap, size_t *out_n) {
    uint8_t frame[12];
    frame[0] = 2u; /* binary download */
    frame[1] = frame[2] = frame[3] = 0u;
    memcpy(frame + 4, &h, 8);
    uint8_t *resp = (uint8_t *)malloc(cap + 12u);
    if (!resp) return false;
    uint32_t rlen = 0;
    bool ok = daemon_shm_call(d, frame, 12u, resp, (uint32_t)(cap + 12u), &rlen);
    if (!ok || rlen < 12u || resp[0] != 0u) {
        free(resp);
        return false;
    }
    uint64_t n = 0;
    memcpy(&n, resp + 4, 8);
    if (n > cap || (uint64_t)(rlen - 12u) != n) {
        free(resp);
        return false;
    }
    if (n > 0) memcpy(dst, resp + 12, (size_t)n);
    if (out_n) *out_n = (size_t)n;
    free(resp);
    return true;
}

static void daemon_stop(DaemonCli *d) {
    if (d->hdr) {
        char resp[128];
        uint32_t rlen = 0;
        const char *bye = "V1 999999 SHUTDOWN\n";
        (void)daemon_shm_call(d, bye, (uint32_t)strlen(bye), resp, (uint32_t)sizeof(resp), &rlen);
        munmap(d->shm_base, d->shm_size);
        d->shm_base = NULL;
        d->hdr = NULL;
    }
    if (d->shm_fd >= 0) close(d->shm_fd);
    if (d->sock_fd >= 0) close(d->sock_fd);
    if (d->pid > 0) {
        int st = 0;
        if (waitpid(d->pid, &st, 0) < 0) {
            kill(d->pid, SIGTERM);
            (void)waitpid(d->pid, &st, 0);
        }
    }
}

/* -------------------------------------------------------------------------
 * Mode 1: 16 Hostile FFI Probes (run on live GPU 0 under Clang 21 ASan+UBSan)
 * ------------------------------------------------------------------------- */

static int run_hostile_probes(bool use_cuda) {
    const char *be = use_cuda ? "cuda" : "cpu";
    printf("[HOSTILE] Starting 16 hostile FFI probes (backend=%s)...\n", be);

    char rbuf[512];
    uint64_t h0 = 0;
    int32_t gid = 0, cnt = 0;
    float f4[4] = {1.0f, 2.0f, 3.0f, 4.0f};

    /* Probe 1: NULL ctx passed to every entry point */
    chk(alien_ml_ffi_gpu_is_cuda(NULL) == RT_FFI_E_CLOSED, "P1: is_cuda(NULL)");
    chk(alien_ml_ffi_exec_cmd(NULL, "PING", 4, rbuf, sizeof(rbuf)) == RT_FFI_E_CLOSED, "P1: exec_cmd(NULL)");
    chk(alien_ml_ffi_cuda_sync(NULL) == RT_FFI_E_CLOSED, "P1: cuda_sync(NULL)");
    chk(alien_ml_ffi_cgraph_begin(NULL) == RT_FFI_E_CLOSED, "P1: cgraph_begin(NULL)");
    chk(alien_ml_ffi_cgraph_end(NULL, &gid) == RT_FFI_E_CLOSED, "P1: cgraph_end(NULL)");
    chk(alien_ml_ffi_cgraph_launch_fast(NULL, 1) == RT_FFI_E_CLOSED, "P1: cgraph_launch_fast(NULL)");
    chk(alien_ml_ffi_cgraph_launch_ex(NULL, 1, 0, 1) == RT_FFI_E_CLOSED, "P1: cgraph_launch_ex(NULL)");
    chk(alien_ml_ffi_cgraph_free(NULL, 1) == RT_FFI_E_CLOSED, "P1: cgraph_free(NULL)");
    chk(alien_ml_ffi_upload_direct(NULL, 1, f4, sizeof(f4)) == RT_FFI_E_CLOSED, "P1: upload_direct(NULL)");
    chk(alien_ml_ffi_upload_multi(NULL, 0, NULL, NULL, NULL, NULL) == RT_FFI_E_CLOSED, "P1: upload_multi(NULL)");
    chk(alien_ml_ffi_upload_multi_into(NULL, 0, NULL, NULL, NULL) == RT_FFI_E_CLOSED, "P1: upload_multi_into(NULL)");
    chk(alien_ml_ffi_download_multi(NULL, 0, NULL, NULL, NULL, NULL) == RT_FFI_E_CLOSED, "P1: download_multi(NULL)");
    chk(alien_ml_ffi_ext_multi(NULL, "", 0, &cnt) == RT_FFI_E_CLOSED, "P1: ext_multi(NULL)");
    chk(alien_ml_ffi_destroy(NULL) == RT_FFI_E_CLOSED, "P1: destroy(NULL)");

    /* Create two independent live contexts simultaneously! */
    RtFfiState *ctx1 = alien_ml_ffi_gpu_create(be, use_cuda ? 0 : -1, 2);
    RtFfiState *ctx2 = alien_ml_ffi_gpu_create(be, use_cuda ? 0 : -1, 2);
    chk(ctx1 != NULL && ctx2 != NULL && ctx1 != ctx2, "P2: multi-context gpu_create");
    if (!ctx1 || !ctx2) return 1;
    chk(alien_ml_ffi_gpu_is_cuda(ctx1) == (use_cuda ? 1 : 0), "P2: gpu_is_cuda matches");

    /* Probe 2 & 3: Invalid/fabricated handle and stale freed handle */
    chk(alien_ml_ffi_upload_direct(ctx1, 0, f4, sizeof(f4)) == RT_FFI_E_STALE, "P2: upload_direct(handle=0)");
    chk(alien_ml_ffi_upload_direct(ctx1, UINT64_C(0xdeadbeefcafebabe), f4, sizeof(f4)) == RT_FFI_E_STALE,
        "P2: upload_direct(fabricated handle)");
    chk(alien_ml_ffi_upload_f32(ctx1, f4, 4, &h0) == RT_FFI_OK, "P3: upload h0");
    chk(alien_ml_ffi_free(ctx1, h0) == RT_FFI_OK, "P3: free h0");
    chk(alien_ml_ffi_upload_direct(ctx1, h0, f4, sizeof(f4)) == RT_FFI_E_STALE, "P3: upload_direct(stale freed h0)");

    /* Probe 4: Cross-context handle isolation (handle from ctx1 rejected in ctx2) */
    uint64_t h_ctx1 = 0;
    chk(alien_ml_ffi_upload_f32(ctx1, f4, 4, &h_ctx1) == RT_FFI_OK, "P4: upload in ctx1");
    chk(alien_ml_ffi_upload_direct(ctx2, h_ctx1, f4, sizeof(f4)) == RT_FFI_E_STALE,
        "P4: ctx1 handle rejected in ctx2");
    void *dl_ptrs[1] = {f4};
    uint64_t dl_caps[1] = {sizeof(f4)};
    chk(alien_ml_ffi_download_multi(ctx2, 1, &h_ctx1, dl_ptrs, dl_caps, NULL) == RT_FFI_E_STALE,
        "P4: download_multi rejects foreign ctx handle");

    /* Probe 5 & 6: Oversized response, zero resp_cap, NULL resp_buf in exec_cmd */
    char tiny[4] = {0};
    int64_t er = alien_ml_ffi_exec_cmd(ctx1, "INFO", 4, tiny, sizeof(tiny));
    chk(er == RT_FFI_E_OVERFLOW, "P5: exec_cmd INFO into 4-byte buf -> OVERFLOW");
    chk(alien_ml_ffi_exec_cmd(ctx1, "PING", 4, NULL, 64) == RT_FFI_E_INVAL, "P6: exec_cmd NULL resp_buf");
    chk(alien_ml_ffi_exec_cmd(ctx1, "PING", 4, rbuf, 0) == RT_FFI_E_INVAL, "P6: exec_cmd zero resp_cap");
    chk(alien_ml_ffi_exec_cmd(ctx1, NULL, 4, rbuf, sizeof(rbuf)) == RT_FFI_E_INVAL, "P6: exec_cmd NULL cmd nonzero len");

    /* Probe 7: Oversized cmd_len, embedded NUL/CR/LF in exec_cmd */
    const char nul_cmd[8] = {'P', 'I', '\0', 'N', 'G', 0, 0, 0};
    int64_t nr = alien_ml_ffi_exec_cmd(ctx1, nul_cmd, 5, rbuf, sizeof(rbuf));
    chk(nr > 0 && strstr(rbuf, "ERR_PARSE") != NULL, "P7: embedded NUL rejected");
    nr = alien_ml_ffi_exec_cmd(ctx1, "PING\r\n", 6, rbuf, sizeof(rbuf));
    chk(nr > 0 && strstr(rbuf, "ERR_PARSE") != NULL, "P7: CR rejected");
    nr = alien_ml_ffi_exec_cmd(ctx1, "PING\nPING", 9, rbuf, sizeof(rbuf));
    chk(nr > 0 && strstr(rbuf, "ERR_PARSE") != NULL, "P7: embedded LF rejected");

    /* Probe 8: Use-after-destroy on ctx2 while ctx1 remains healthy */
    chk(alien_ml_ffi_destroy(ctx2) == RT_FFI_OK, "P8: destroy ctx2");
    chk(alien_ml_ffi_destroy(ctx2) == RT_FFI_E_CLOSED, "P8: double destroy ctx2");
    chk(alien_ml_ffi_exec_cmd(ctx2, "PING", 4, rbuf, sizeof(rbuf)) == RT_FFI_E_CLOSED, "P8: exec_cmd after destroy");
    chk(alien_ml_ffi_cgraph_launch_fast(ctx2, 1) == RT_FFI_E_CLOSED, "P8: launch_fast after destroy");
    chk(alien_ml_ffi_upload_direct(ctx2, h_ctx1, f4, sizeof(f4)) == RT_FFI_E_CLOSED, "P8: upload_direct after destroy");
    nr = alien_ml_ffi_exec_cmd(ctx1, "PING", 4, rbuf, sizeof(rbuf));
    chk(nr > 0 && strncmp(rbuf, "OK 1 PONG", 9) == 0, "P8: ctx1 unaffected by ctx2 destroy");

    /* Probe 9 & 10: Bad graph ids, bad repeat/sync, launch/end without begin */
    chk(alien_ml_ffi_cgraph_launch_fast(ctx1, 0) == RT_FFI_E_INVAL, "P9: launch_fast(0)");
    chk(alien_ml_ffi_cgraph_launch_fast(ctx1, -7) == RT_FFI_E_INVAL, "P9: launch_fast(-7)");
    chk(alien_ml_ffi_cgraph_launch_fast(ctx1, 999999) < 0, "P9: launch_fast(nonexistent)");
    chk(alien_ml_ffi_cgraph_launch_fast(ctx1, INT32_MAX) < 0, "P9: launch_fast(INT32_MAX)");
    chk(alien_ml_ffi_cgraph_free(ctx1, 0) == RT_FFI_E_INVAL, "P9: cgraph_free(0)");
    chk(alien_ml_ffi_cgraph_free(ctx1, 999999) < 0, "P9: cgraph_free(nonexistent)");
    chk(alien_ml_ffi_cgraph_launch_ex(ctx1, 1, 0, 0) == RT_FFI_E_INVAL, "P10: launch_ex(repeat=0)");
    chk(alien_ml_ffi_cgraph_launch_ex(ctx1, 1, 2, 1) == RT_FFI_E_INVAL, "P10: launch_ex(do_sync=2)");
    chk(alien_ml_ffi_cgraph_end(ctx1, NULL) == RT_FFI_E_INVAL, "P10: cgraph_end(NULL out)");
    chk(alien_ml_ffi_cgraph_end(ctx1, &gid) < 0 && gid == 0, "P10: cgraph_end without begin");

    /* Probe 11: Mid-capture safety (oversized upload_direct + download_multi + double begin) */
    if (use_cuda) {
        uint64_t h_big = 0;
        float big_buf[512];
        memset(big_buf, 0, sizeof(big_buf));
        chk(alien_ml_ffi_upload_f32(ctx1, big_buf, 512, &h_big) == RT_FFI_OK, "P11: alloc 2KB tensor");
        chk(alien_ml_ffi_cgraph_begin(ctx1) == RT_FFI_OK, "P11: cgraph_begin");
        /* Oversized (>1024B) upload_direct mid-capture must fail with RT_FFI_E_UNSUPPORTED and abort capture */
        chk(alien_ml_ffi_upload_direct(ctx1, h_big, big_buf, sizeof(big_buf)) == RT_FFI_E_UNSUPPORTED,
            "P11: >1KB upload_direct mid-capture refused");
        /* Capture was cleanly aborted, so a fresh begin/end succeeds */
        chk(alien_ml_ffi_cgraph_begin(ctx1) == RT_FFI_OK, "P11: cgraph_begin after abort");
        void *b_dsts[1] = {big_buf};
        uint64_t b_caps[1] = {sizeof(big_buf)};
        chk(alien_ml_ffi_download_multi(ctx1, 1, &h_big, b_dsts, b_caps, NULL) == RT_FFI_E_UNSUPPORTED,
            "P11: download_multi mid-capture refused");
        chk(alien_ml_ffi_free(ctx1, h_big) == RT_FFI_OK, "P11: free h_big");
    }

    /* Probe 12: Byte-size mismatch, overflow, count bounds, NULL arrays */
    chk(alien_ml_ffi_upload_direct(ctx1, h_ctx1, f4, 8) == RT_FFI_E_INVAL, "P12: upload_direct wrong nbytes");
    chk(alien_ml_ffi_upload_direct(ctx1, h_ctx1, NULL, sizeof(f4)) == RT_FFI_E_INVAL, "P12: upload_direct NULL src");
    chk(alien_ml_ffi_upload_multi(ctx1, -1, NULL, NULL, NULL, NULL) == RT_FFI_E_INVAL, "P12: upload_multi count=-1");
    chk(alien_ml_ffi_upload_multi(ctx1, RT_FFI_MULTI_MAX + 1, NULL, NULL, NULL, NULL) == RT_FFI_E_INVAL,
        "P12: upload_multi count > max");
    chk(alien_ml_ffi_upload_multi(ctx1, 1, NULL, NULL, NULL, NULL) == RT_FFI_E_INVAL, "P12: upload_multi NULL arrays");
    chk(alien_ml_ffi_upload_multi_into(ctx1, -1, NULL, NULL, NULL) == RT_FFI_E_INVAL, "P12: upload_multi_into count=-1");
    chk(alien_ml_ffi_download_multi(ctx1, -1, NULL, NULL, NULL, NULL) == RT_FFI_E_INVAL, "P12: download_multi count=-1");
    uint64_t ov_h = 0;
    chk(alien_ml_ffi_upload(ctx1, RT_FFI_F64, f4, INT64_MAX / 2, &ov_h) == RT_FFI_E_INVAL, "P12: numel*es overflow");
    uint64_t dl_small_cap[1] = {4};
    uint64_t dl_req[1] = {0};
    chk(alien_ml_ffi_download_multi(ctx1, 1, &h_ctx1, dl_ptrs, dl_small_cap, dl_req) == RT_FFI_E_OVERFLOW &&
            dl_req[0] == sizeof(f4),
        "P12: download_multi cap too small -> OVERFLOW with required size");

    /* Probe 13: upload_multi atomic rollback on mid-batch failure (0 leaked handles) */
    int64_t ah_before = -1, ah_after = -1;
    chk(alien_ml_ffi_stats(ctx1, &ah_before, NULL, NULL) == RT_FFI_OK, "P13: stats before");
    int32_t bad_dts[2] = {RT_FFI_F32, 999};
    const void *bad_ptrs[2] = {f4, f4};
    int64_t bad_nums[2] = {4, 4};
    uint64_t bad_out[2] = {123, 456};
    chk(alien_ml_ffi_upload_multi(ctx1, 2, bad_dts, bad_ptrs, bad_nums, bad_out) == RT_FFI_E_DTYPE,
        "P13: upload_multi mid-batch bad dtype fails");
    chk(bad_out[0] == 0 && bad_out[1] == 0, "P13: upload_multi zeroes rolled-back handles");
    chk(alien_ml_ffi_stats(ctx1, &ah_after, NULL, NULL) == RT_FFI_OK && ah_after == ah_before,
        "P13: upload_multi rollback leaks 0 handles");

    /* Probe 14: SHM_* verbs refused through exec_cmd (both bare and V1-framed) */
    nr = alien_ml_ffi_exec_cmd(ctx1, "SHM_INIT 4096", 13, rbuf, sizeof(rbuf));
    chk(nr > 0 && strstr(rbuf, "ERR_UNSUPPORTED") != NULL, "P14: bare SHM_INIT refused");
    nr = alien_ml_ffi_exec_cmd(ctx1, "V1 7 SHM_ENTER", 14, rbuf, sizeof(rbuf));
    chk(nr > 0 && strstr(rbuf, "ERR_UNSUPPORTED") != NULL, "P14: V1 SHM_ENTER refused");

    /* Probe 15: EXT_MULTI hostile inputs */
    chk(alien_ml_ffi_ext_multi(ctx1, NULL, 5, &cnt) == RT_FFI_E_INVAL, "P15: ext_multi NULL cmds");
    chk(alien_ml_ffi_ext_multi(ctx1, "EXT_MULTI PING", 14, &cnt) < 0, "P15: nested EXT_MULTI refused");
    chk(alien_ml_ffi_ext_multi(ctx1, "SHUTDOWN", 8, &cnt) < 0, "P15: SHUTDOWN inside EXT_MULTI refused");
    chk(alien_ml_ffi_ext_multi(ctx1, "SHM_INIT 4096", 13, &cnt) < 0, "P15: SHM_INIT inside EXT_MULTI refused");
    chk(alien_ml_ffi_ext_multi(ctx1, "BOGUS_VERB 1 2 3", 16, &cnt) < 0, "P15: unknown verb inside EXT_MULTI refused");
    chk(alien_ml_ffi_ext_multi(ctx1, "BIAS_RELU_FWD 1\n2", 17, &cnt) == RT_FFI_E_INVAL,
        "P15: embedded LF in ext_multi refused");

    /* Probe 15b: Multi-session VOCAB_BUILD / VOCAB_REMAP isolation (per-slot is_vocab, no shared global clobber) */
    if (!use_cuda) {
        RtFfiState *ctx_v = alien_ml_ffi_gpu_create("cpu", -1, 1);
        chk(ctx_v != NULL, "P15b: create second cpu context");
        if (ctx_v) {
            int64_t vids[3] = {10, 20, 30};
            uint64_t h_id1 = 0, h_id2 = 0;
            chk(alien_ml_ffi_upload(ctx1, RT_FFI_I64, vids, 3, &h_id1) == RT_FFI_OK, "P15b: upload vids ctx1");
            chk(alien_ml_ffi_upload(ctx_v, RT_FFI_I64, vids, 3, &h_id2) == RT_FFI_OK, "P15b: upload vids ctx_v");
            char vcmd[128], vr1[128], vr2[128];
            int vn1 = snprintf(vcmd, sizeof(vcmd), "VOCAB_BUILD %" PRIu64 " none 1", h_id1);
            int64_t r1 = alien_ml_ffi_exec_cmd(ctx1, vcmd, (uint64_t)vn1, vr1, sizeof(vr1));
            uint64_t v1 = (r1 > 0 && strncmp(vr1, "OK 1 ", 5) == 0) ? strtoull(vr1 + 5, NULL, 10) : 0;
            chk(v1 > 0, "P15b: VOCAB_BUILD ctx1");
            /* Allocate a dummy slot in ctx_v if needed so ctx_v's VOCAB_BUILD lands on the same slot index as v1. */
            uint64_t pad_h = 0;
            (void)alien_ml_ffi_upload(ctx_v, RT_FFI_I64, vids, 3, &pad_h);
            int vn2 = snprintf(vcmd, sizeof(vcmd), "VOCAB_BUILD %" PRIu64 " none 1", h_id2);
            int64_t r2 = alien_ml_ffi_exec_cmd(ctx_v, vcmd, (uint64_t)vn2, vr2, sizeof(vr2));
            uint64_t v2 = (r2 > 0 && strncmp(vr2, "OK 1 ", 5) == 0) ? strtoull(vr2 + 5, NULL, 10) : 0;
            chk(v2 > 0, "P15b: VOCAB_BUILD ctx_v");
            vn1 = snprintf(vcmd, sizeof(vcmd), "VOCAB_REMAP %" PRIu64 " %" PRIu64 " 4 0", h_id1, v1);
            r1 = alien_ml_ffi_exec_cmd(ctx1, vcmd, (uint64_t)vn1, vr1, sizeof(vr1));
            uint64_t remapped = (r1 > 0 && strncmp(vr1, "OK 1 ", 5) == 0) ? strtoull(vr1 + 5, NULL, 10) : 0;
            chk(remapped > 0, "P15b: ctx1 VOCAB_REMAP succeeds after ctx_v VOCAB_BUILD");
            if (remapped > 0) {
                int64_t got[3] = {-1, -1, -1};
                uint64_t gnb = 0;
                chk(alien_ml_ffi_download(ctx1, remapped, got, sizeof(got), &gnb) == RT_FFI_OK &&
                    got[0] == 0 && got[1] == 1 && got[2] == 2,
                    "P15b: ctx1 VOCAB_REMAP values exact");
                chk(alien_ml_ffi_free(ctx1, remapped) == RT_FFI_OK, "P15b: free remapped");
            }
            /* Forged u64 tensor with FP_VOCAB_MAGIC must be rejected by VOCAB_REMAP. */
            uint64_t fake_tbl[4] = {UINT64_C(0x4650564f43414231), 0, 0, 0};
            uint64_t h_fake = 0;
            chk(alien_ml_ffi_upload(ctx_v, RT_FFI_U64, fake_tbl, 4, &h_fake) == RT_FFI_OK, "P15b: upload fake vocab");
            vn2 = snprintf(vcmd, sizeof(vcmd), "VOCAB_REMAP %" PRIu64 " %" PRIu64 " 4 0", h_id2, h_fake);
            r2 = alien_ml_ffi_exec_cmd(ctx_v, vcmd, (uint64_t)vn2, vr2, sizeof(vr2));
            chk(r2 > 0 && strstr(vr2, "ERR_INVALID_ARG") != NULL, "P15b: forged u64 rejected by VOCAB_REMAP");
            if (v1 > 0) (void)alien_ml_ffi_free(ctx1, v1);
            if (h_id1 > 0) (void)alien_ml_ffi_free(ctx1, h_id1);
            chk(alien_ml_ffi_destroy(ctx_v) == RT_FFI_OK, "P15b: destroy ctx_v");
        }
    }

    /* Probe 16: Clean destroy with live handle + zero leaks */
    chk(alien_ml_ffi_free(ctx1, h_ctx1) == RT_FFI_OK, "P16: free h_ctx1");
    chk(alien_ml_ffi_stats(ctx1, &ah_after, NULL, NULL) == RT_FFI_OK && ah_after == 0, "P16: active_handles == 0");
    chk(alien_ml_ffi_destroy(ctx1) == RT_FFI_OK, "P16: clean destroy ctx1");

    printf("[HOSTILE] Completed 16 hostile probes: fails=%d\n", g_fails);
    return g_fails == 0 ? 0 : 1;
}

/* -------------------------------------------------------------------------
 * Mode 2: Clang 21 TSan Concurrent Multi-Context Stress (4 contexts x 8 threads)
 * ------------------------------------------------------------------------- */

typedef struct {
    RtFfiState *ctx;
    int tid;
    int iters;
    int errs;
} TsanWorker;

static void *tsan_worker_fn(void *arg) {
    TsanWorker *w = (TsanWorker *)arg;
    float a[32], b[32], out[32], out2[32];
    char cmd[256], resp[256];
    for (int it = 0; it < w->iters; ++it) {
        for (int i = 0; i < 32; ++i) {
            a[i] = (float)(w->tid * 100 + it + i) * 0.25f;
            b[i] = (float)(i + 1) * 0.5f;
        }
        int32_t dts[2] = {RT_FFI_F32, RT_FFI_F32};
        const void *ptrs[2] = {a, b};
        int64_t nums[2] = {32, 32};
        uint64_t hs[2] = {0, 0};
        if (alien_ml_ffi_upload_multi(w->ctx, 2, dts, ptrs, nums, hs) != RT_FFI_OK) {
            w->errs++;
            continue;
        }
        /* Direct in-place overwrite via upload_direct */
        a[0] += 1.0f;
        if (alien_ml_ffi_upload_direct(w->ctx, hs[0], a, sizeof(a)) != RT_FFI_OK) w->errs++;
        /* Execute EW_BINARY via alien_ml_ffi_exec_cmd */
        int cn = snprintf(cmd, sizeof(cmd), "EW_BINARY add %" PRIu64 " %" PRIu64, hs[0], hs[1]);
        int64_t rn = alien_ml_ffi_exec_cmd(w->ctx, cmd, (uint64_t)cn, resp, sizeof(resp));
        if (rn <= 0 || strncmp(resp, "OK 1 ", 5) != 0) {
            w->errs++;
        } else {
            uint64_t hc = strtoull(resp + 5, NULL, 10);
            void *dsts[2] = {out, out2};
            uint64_t caps[2] = {sizeof(out), sizeof(out2)};
            uint64_t dhs[2] = {hc, hs[0]};
            if (alien_ml_ffi_download_multi(w->ctx, 2, dhs, dsts, caps, NULL) != RT_FFI_OK) {
                w->errs++;
            } else {
                for (int i = 0; i < 32; ++i) {
                    if (out[i] != a[i] + b[i] || out2[i] != a[i]) {
                        w->errs++;
                        break;
                    }
                }
            }
            if (alien_ml_ffi_free(w->ctx, hc) != RT_FFI_OK) w->errs++;
        }
        if (alien_ml_ffi_cuda_sync(w->ctx) != RT_FFI_OK) w->errs++;
        if (alien_ml_ffi_free(w->ctx, hs[0]) != RT_FFI_OK || alien_ml_ffi_free(w->ctx, hs[1]) != RT_FFI_OK) {
            w->errs++;
        }
    }
    return NULL;
}

static int run_tsan_stress(void) {
    printf("[TSAN] Launching 4 independent contexts x 8 concurrent threads...\n");
    RtFfiState *ctxs[4] = {0};
    for (int i = 0; i < 4; ++i) {
        ctxs[i] = alien_ml_ffi_gpu_create("cpu", -1, 2);
        chk(ctxs[i] != NULL, "tsan gpu_create");
        if (!ctxs[i]) return 1;
    }
    pthread_t th[8];
    TsanWorker wk[8];
    for (int t = 0; t < 8; ++t) {
        wk[t].ctx = ctxs[t % 4];
        wk[t].tid = t;
        wk[t].iters = 40;
        wk[t].errs = 0;
        pthread_create(&th[t], NULL, tsan_worker_fn, &wk[t]);
    }
    int total_errs = 0;
    for (int t = 0; t < 8; ++t) {
        pthread_join(th[t], NULL);
        total_errs += wk[t].errs;
    }
    chk(total_errs == 0, "tsan workers had 0 errors");
    for (int i = 0; i < 4; ++i) {
        int64_t ah = -1;
        chk(alien_ml_ffi_stats(ctxs[i], &ah, NULL, NULL) == RT_FFI_OK && ah == 0, "tsan active_handles == 0");
        chk(alien_ml_ffi_destroy(ctxs[i]) == RT_FFI_OK, "tsan destroy");
    }
    printf("[TSAN] Concurrent multi-context stress complete: errs=%d fails=%d\n", total_errs, g_fails);
    return (total_errs == 0 && g_fails == 0) ? 0 : 1;
}

/* -------------------------------------------------------------------------
 * Mode 3: Bit-Exact Parity (Daemon SHM SPSC vs In-Process FFI on GPU 0)
 * ------------------------------------------------------------------------- */

static uint64_t ffi_cmd_u64(RtFfiState *ctx, const char *cmd) {
    char resp[512];
    int64_t n = alien_ml_ffi_exec_cmd(ctx, cmd, strlen(cmd), resp, sizeof(resp));
    if (n <= 0 || strncmp(resp, "OK 1 ", 5) != 0) {
        fprintf(stderr, "[FFI-ERR] cmd='%.80s' rc=%" PRId64 " resp='%s' err='%s'\n", cmd, n, resp,
                alien_ml_ffi_last_error());
        g_fails++;
        return 0;
    }
    return strtoull(resp + 5, NULL, 10);
}

static bool ffi_cmd_ok(RtFfiState *ctx, const char *cmd) {
    char resp[512];
    int64_t n = alien_ml_ffi_exec_cmd(ctx, cmd, strlen(cmd), resp, sizeof(resp));
    if (n <= 0 || strncmp(resp, "OK 1", 4) != 0) {
        fprintf(stderr, "[FFI-ERR] cmd='%.80s' rc=%" PRId64 " resp='%s' err='%s'\n", cmd, n, resp,
                alien_ml_ffi_last_error());
        g_fails++;
        return false;
    }
    return true;
}

static uint64_t daemon_cmd_u64(DaemonCli *d, const char *cmd) {
    char payload[512];
    if (!daemon_rpc(d, cmd, payload, sizeof(payload))) {
        g_fails++;
        return 0;
    }
    return strtoull(payload, NULL, 10);
}

static int run_parity(const char *daemon_bin) {
    printf("[PARITY] Comparing Subprocess Daemon (POSIX SHM SPSC) vs In-Process FFI on GPU 0...\n");
    setenv("ALIEN_ML_PLAN_CGRAPH", "1", 1);

    DaemonCli d;
    chk(daemon_start(&d, daemon_bin, "cuda"), "start CUDA daemon");
    RtFfiState *f = alien_ml_ffi_gpu_create("cuda", 0, 0);
    chk(f != NULL && alien_ml_ffi_gpu_is_cuda(f) == 1, "create CUDA FFI ctx");
    if (g_fails > 0) {
        daemon_stop(&d);
        if (f) alien_ml_ffi_destroy(f);
        return 1;
    }

    char cmd[2048];
    /* 1. GEMM parity (64 x 128 @ 128 x 64) */
    {
        int M = 64, N = 64, K = 128;
        float *a = (float *)malloc((size_t)(M * K) * sizeof(float));
        float *b = (float *)malloc((size_t)(K * N) * sizeof(float));
        float *cd = (float *)calloc((size_t)(M * N), sizeof(float));
        float *cf = (float *)calloc((size_t)(M * N), sizeof(float));
        fill_f32_det(a, M * K, 101, 1.0f);
        fill_f32_det(b, K * N, 202, 1.0f);

        uint64_t da = 0, db = 0, fa = 0, fb = 0;
        chk(daemon_upload_raw(&d, RT_FFI_F32, M * K, a, (size_t)(M * K) * 4, &da), "d upload A");
        chk(daemon_upload_raw(&d, RT_FFI_F32, K * N, b, (size_t)(K * N) * 4, &db), "d upload B");
        int32_t dts[2] = {RT_FFI_F32, RT_FFI_F32};
        const void *ptrs[2] = {a, b};
        int64_t nums[2] = {M * K, K * N};
        uint64_t fhs[2] = {0, 0};
        chk(alien_ml_ffi_upload_multi(f, 2, dts, ptrs, nums, fhs) == RT_FFI_OK, "f upload_multi A,B");
        fa = fhs[0];
        fb = fhs[1];

        snprintf(cmd, sizeof(cmd), "GEMM %" PRIu64 " %" PRIu64 " %d %d %d 0 0", da, db, M, N, K);
        uint64_t dc = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "GEMM %" PRIu64 " %" PRIu64 " %d %d %d 0 0", fa, fb, M, N, K);
        uint64_t fc = ffi_cmd_u64(f, cmd);

        size_t got = 0;
        chk(daemon_download_raw(&d, dc, cd, (size_t)(M * N) * 4, &got), "d dl GEMM");
        void *f_dsts[1] = {cf};
        uint64_t f_caps[1] = {(uint64_t)(M * N) * 4};
        chk(alien_ml_ffi_download_multi(f, 1, &fc, f_dsts, f_caps, NULL) == RT_FFI_OK, "f dl_multi GEMM");

        bool exact = false;
        double md = max_abs_diff_f32(cd, cf, M * N, &exact);
        printf("  [PARITY] GEMM (64x128x64) + UPLOAD_MULTI/DOWNLOAD_MULTI: max_abs=%.3e bit_exact=%d\n", md, exact ? 1 : 0);
        chk(md == 0.0 && exact, "GEMM bit-exact parity");

        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, da); (void)daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, db); (void)daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dc); (void)daemon_rpc(&d, cmd, NULL, 0);
        alien_ml_ffi_free(f, fa); alien_ml_ffi_free(f, fb); alien_ml_ffi_free(f, fc);
        free(a); free(b); free(cd); free(cf);
    }

    /* 2. TBE_FWD parity (B=16, T=4 tables, D=32, 4 ids/bag) */
    {
        int B = 16, T = 4, D = 32, R = 64, L = 4;
        int64_t tot_rows = (int64_t)T * R;
        float *tab = (float *)malloc((size_t)(tot_rows * D) * sizeof(float));
        fill_f32_det(tab, tot_rows * D, 303, 1.0f);
        int64_t row_offs[5];
        for (int t = 0; t <= T; ++t) row_offs[t] = (int64_t)t * R;
        int64_t n_bags = (int64_t)T * B;
        int32_t *offs = (int32_t *)malloc((size_t)(n_bags + 1) * sizeof(int32_t));
        int32_t *idxs = (int32_t *)malloc((size_t)(n_bags * L) * sizeof(int32_t));
        for (int64_t bag = 0; bag < n_bags; ++bag) {
            offs[bag] = (int32_t)(bag * L);
            for (int l = 0; l < L; ++l) idxs[bag * L + l] = (int32_t)((bag * 7 + l * 13) % R);
        }
        offs[n_bags] = (int32_t)(n_bags * L);

        uint64_t d_tab = 0, d_ro = 0, d_idx = 0, d_off = 0, d_out = 0;
        chk(daemon_upload_raw(&d, RT_FFI_F32, tot_rows * D, tab, (size_t)(tot_rows * D) * 4, &d_tab), "d tbe tab");
        chk(daemon_upload_raw(&d, RT_FFI_I64, T + 1, row_offs, sizeof(row_offs), &d_ro), "d tbe ro");
        chk(daemon_upload_raw(&d, RT_FFI_I32, n_bags * L, idxs, (size_t)(n_bags * L) * 4, &d_idx), "d tbe idx");
        chk(daemon_upload_raw(&d, RT_FFI_I32, n_bags + 1, offs, (size_t)(n_bags + 1) * 4, &d_off), "d tbe off");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * T * D);
        d_out = daemon_cmd_u64(&d, cmd);

        int32_t f_dts[4] = {RT_FFI_F32, RT_FFI_I64, RT_FFI_I32, RT_FFI_I32};
        const void *f_ptrs[4] = {tab, row_offs, idxs, offs};
        int64_t f_nums[4] = {tot_rows * D, T + 1, n_bags * L, n_bags + 1};
        uint64_t f_hs[4] = {0};
        chk(alien_ml_ffi_upload_multi(f, 4, f_dts, f_ptrs, f_nums, f_hs) == RT_FFI_OK, "f tbe upload_multi");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * T * D);
        uint64_t f_out = ffi_cmd_u64(f, cmd);

        snprintf(cmd, sizeof(cmd), "TBE_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d %d 0 0",
                 d_tab, d_ro, d_idx, d_off, d_out, B, T, D, T);
        chk(daemon_rpc(&d, cmd, NULL, 0), "d TBE_FWD");
        snprintf(cmd, sizeof(cmd), "TBE_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d %d 0 0",
                 f_hs[0], f_hs[1], f_hs[2], f_hs[3], f_out, B, T, D, T);
        chk(ffi_cmd_ok(f, cmd), "f TBE_FWD");

        float *od = (float *)calloc((size_t)(B * T * D), sizeof(float));
        float *of = (float *)calloc((size_t)(B * T * D), sizeof(float));
        size_t got = 0;
        chk(daemon_download_raw(&d, d_out, od, (size_t)(B * T * D) * 4, &got), "d dl TBE");
        uint64_t gotf = 0;
        chk(alien_ml_ffi_download(f, f_out, of, (size_t)(B * T * D) * 4, &gotf) == RT_FFI_OK, "f dl TBE");
        bool exact = false;
        double md = max_abs_diff_f32(od, of, B * T * D, &exact);
        printf("  [PARITY] TBE_FWD (B=16, T=4, D=32): max_abs=%.3e bit_exact=%d\n", md, exact ? 1 : 0);
        chk(md == 0.0 && exact, "TBE_FWD bit-exact parity");

        uint64_t d_all[5] = {d_tab, d_ro, d_idx, d_off, d_out};
        for (int i = 0; i < 5; ++i) { snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, d_all[i]); (void)daemon_rpc(&d, cmd, NULL, 0); }
        for (int i = 0; i < 4; ++i) alien_ml_ffi_free(f, f_hs[i]);
        alien_ml_ffi_free(f, f_out);
        free(tab); free(offs); free(idxs); free(od); free(of);
    }

    /* 3. FA2 (FLASH_ATTN_FWD) parity (B=2, Hq=4, Hkv=4, Sq=32, Sk=32, D=64, causal=1) */
    {
        int B = 2, Hq = 4, Hkv = 4, Sq = 32, Sk = 32, D = 64;
        int64_t nq = (int64_t)B * Hq * Sq * D;
        int64_t nlse = (int64_t)B * Hq * Sq;
        float *q = (float *)malloc((size_t)nq * 4);
        float *k = (float *)malloc((size_t)nq * 4);
        float *v = (float *)malloc((size_t)nq * 4);
        fill_f32_det(q, nq, 404, 0.5f);
        fill_f32_det(k, nq, 505, 0.5f);
        fill_f32_det(v, nq, 606, 0.5f);

        chk(daemon_rpc(&d, "FLASH_ATTN_PREPARE", NULL, 0), "d FA2 prepare");
        chk(ffi_cmd_ok(f, "FLASH_ATTN_PREPARE"), "f FA2 prepare");

        uint64_t dq = 0, dk = 0, dv = 0, do_h = 0, dlse = 0;
        chk(daemon_upload_raw(&d, RT_FFI_F32, nq, q, (size_t)nq * 4, &dq), "d Q");
        chk(daemon_upload_raw(&d, RT_FFI_F32, nq, k, (size_t)nq * 4, &dk), "d K");
        chk(daemon_upload_raw(&d, RT_FFI_F32, nq, v, (size_t)nq * 4, &dv), "d V");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %" PRId64, nq); do_h = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %" PRId64, nlse); dlse = daemon_cmd_u64(&d, cmd);

        int32_t dts[3] = {RT_FFI_F32, RT_FFI_F32, RT_FFI_F32};
        const void *ptrs[3] = {q, k, v};
        int64_t nums[3] = {nq, nq, nq};
        uint64_t fqkv[3] = {0};
        chk(alien_ml_ffi_upload_multi(f, 3, dts, ptrs, nums, fqkv) == RT_FFI_OK, "f QKV upload_multi");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %" PRId64, nq); uint64_t fo_h = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %" PRId64, nlse); uint64_t flse = ffi_cmd_u64(f, cmd);

        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64
                                   " 0 %d %d %d %d %d %d 0.125 1",
                 dq, dk, dv, do_h, dlse, B, Hq, Hkv, Sq, Sk, D);
        chk(daemon_rpc(&d, cmd, NULL, 0), "d FA2 FWD");
        snprintf(cmd, sizeof(cmd), "FLASH_ATTN_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64
                                   " 0 %d %d %d %d %d %d 0.125 1",
                 fqkv[0], fqkv[1], fqkv[2], fo_h, flse, B, Hq, Hkv, Sq, Sk, D);
        chk(ffi_cmd_ok(f, cmd), "f FA2 FWD");

        float *od = (float *)calloc((size_t)nq, 4);
        float *of = (float *)calloc((size_t)nq, 4);
        size_t got = 0;
        uint64_t gotf = 0;
        chk(daemon_download_raw(&d, do_h, od, (size_t)nq * 4, &got), "d dl FA2");
        chk(alien_ml_ffi_download(f, fo_h, of, (size_t)nq * 4, &gotf) == RT_FFI_OK, "f dl FA2");
        bool exact = false;
        double md = max_abs_diff_f32(od, of, nq, &exact);
        printf("  [PARITY] FA2 FLASH_ATTN_FWD (B=2, H=4, S=32, D=64, causal=1): max_abs=%.3e bit_exact=%d\n",
               md, exact ? 1 : 0);
        chk(md == 0.0 && exact, "FA2 bit-exact parity");

        uint64_t dall[5] = {dq, dk, dv, do_h, dlse};
        for (int i = 0; i < 5; ++i) { snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dall[i]); (void)daemon_rpc(&d, cmd, NULL, 0); }
        for (int i = 0; i < 3; ++i) alien_ml_ffi_free(f, fqkv[i]);
        alien_ml_ffi_free(f, fo_h); alien_ml_ffi_free(f, flse);
        free(q); free(k); free(v); free(od); free(of);
    }

    /* 4. PLAN_RUN + CUDA Graph + EXT_MULTI + UPLOAD_MULTI_INTO parity */
    {
        int B = 32, K = 64, N = 32;
        float *x = (float *)malloc((size_t)(B * K) * 4);
        float *w = (float *)malloc((size_t)(K * N) * 4);
        float *bias = (float *)malloc((size_t)N * 4);
        fill_f32_det(x, B * K, 707, 1.0f);
        fill_f32_det(w, K * N, 808, 0.5f);
        fill_f32_det(bias, N, 909, 0.25f);

        /* PLAN_RUN parity */
        uint64_t dx = 0, dw = 0, fx = 0, fw = 0;
        chk(daemon_upload_raw(&d, RT_FFI_F32, B * K, x, (size_t)(B * K) * 4, &dx), "d plan x");
        chk(daemon_upload_raw(&d, RT_FFI_F32, K * N, w, (size_t)(K * N) * 4, &dw), "d plan w");
        chk(alien_ml_ffi_upload_f32(f, x, B * K, &fx) == RT_FFI_OK, "f plan x");
        chk(alien_ml_ffi_upload_f32(f, w, K * N, &fw) == RT_FFI_OK, "f plan w");

        snprintf(cmd, sizeof(cmd), "PLAN_CREATE_INLINE INPUTS 2;OUTPUTS 1 1;NOPS 2;GEMM p:0 p:1 %d %d %d 0 0;EW_UNARY silu r:0", B, N, K);
        uint64_t dpid = daemon_cmd_u64(&d, cmd);
        uint64_t fpid = ffi_cmd_u64(f, cmd);

        snprintf(cmd, sizeof(cmd), "PLAN_RUN %" PRIu64 " 2 %" PRIu64 " %" PRIu64 " 0", dpid, dx, dw);
        uint64_t dp_out = daemon_cmd_u64(&d, cmd);
        uint64_t f_ins[2] = {fx, fw};
        uint64_t f_outs[2] = {0};
        int32_t f_nout = 0;
        chk(alien_ml_ffi_plan_run(f, (int64_t)fpid, f_ins, 2, NULL, 0, f_outs, 2, &f_nout) == RT_FFI_OK && f_nout == 1,
            "f alien_ml_ffi_plan_run");

        float *pd = (float *)calloc((size_t)(B * N), 4);
        float *pf = (float *)calloc((size_t)(B * N), 4);
        size_t got = 0;
        uint64_t gotf = 0;
        chk(daemon_download_raw(&d, dp_out, pd, (size_t)(B * N) * 4, &got), "d dl PLAN_RUN");
        chk(alien_ml_ffi_download(f, f_outs[0], pf, (size_t)(B * N) * 4, &gotf) == RT_FFI_OK, "f dl PLAN_RUN");
        bool exact = false;
        double md = max_abs_diff_f32(pd, pf, B * N, &exact);
        printf("  [PARITY] PLAN_RUN (GEMM + SiLU, CUDA Graph): max_abs=%.3e bit_exact=%d\n", md, exact ? 1 : 0);
        chk(md == 0.0 && exact, "PLAN_RUN bit-exact parity");

        /* EXT_MULTI + CUDA Graph replay + UPLOAD_MULTI_INTO parity */
        uint64_t dbias = 0, dmid = 0, dout = 0;
        chk(daemon_upload_raw(&d, RT_FFI_F32, N, bias, (size_t)N * 4, &dbias), "d bias");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * N); dmid = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * N); dout = daemon_cmd_u64(&d, cmd);

        uint64_t fbias = 0, fmid = 0, fout = 0;
        chk(alien_ml_ffi_upload_f32(f, bias, N, &fbias) == RT_FFI_OK, "f bias");
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * N); fmid = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * N); fout = ffi_cmd_u64(f, cmd);

        /* Capture graph using EXT_MULTI on BOTH daemon and FFI */
        chk(daemon_rpc(&d, "CGRAPH_BEGIN", NULL, 0), "d CGRAPH_BEGIN");
        snprintf(cmd, sizeof(cmd), "EXT_MULTI GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1",
                 dx, dw, dmid, B, N, K, dmid, dbias, dout, B, N);
        chk(daemon_rpc(&d, cmd, NULL, 0), "d EXT_MULTI inside capture");
        uint64_t dgid = daemon_cmd_u64(&d, "CGRAPH_END");

        chk(alien_ml_ffi_cgraph_begin(f) == RT_FFI_OK, "f cgraph_begin");
        snprintf(cmd, sizeof(cmd), "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1",
                 fx, fw, fmid, B, N, K, fmid, fbias, fout, B, N);
        int32_t ecnt = 0;
        chk(alien_ml_ffi_ext_multi(f, cmd, strlen(cmd), &ecnt) == RT_FFI_OK && ecnt == 2, "f ext_multi inside capture");
        int32_t fgid = 0;
        chk(alien_ml_ffi_cgraph_end(f, &fgid) == RT_FFI_OK && fgid > 0, "f cgraph_end");

        /* Mutate inputs in-place (daemon COPY_INTO vs FFI upload_multi_into), replay graph, compare */
        fill_f32_det(x, B * K, 1111, 1.25f);
        fill_f32_det(bias, N, 2222, 0.3f);
        chk(daemon_upload_into(&d, dx, RT_FFI_F32, B * K, x, (size_t)(B * K) * 4), "d mutate x");
        chk(daemon_upload_into(&d, dbias, RT_FFI_F32, N, bias, (size_t)N * 4), "d mutate bias");
        uint64_t u_hs[2] = {fx, fbias};
        const void *u_ptrs[2] = {x, bias};
        uint64_t u_nbs[2] = {(uint64_t)(B * K) * 4, (uint64_t)N * 4};
        chk(alien_ml_ffi_upload_multi_into(f, 2, u_hs, u_ptrs, u_nbs) == RT_FFI_OK, "f upload_multi_into");

        snprintf(cmd, sizeof(cmd), "CGRAPH_RUN %" PRIu64 " 1 1", dgid);
        chk(daemon_rpc(&d, cmd, NULL, 0), "d CGRAPH_RUN");
        chk(alien_ml_ffi_cgraph_launch_fast(f, fgid) == RT_FFI_OK, "f cgraph_launch_fast");
        chk(alien_ml_ffi_cuda_sync(f) == RT_FFI_OK, "f cuda_sync");

        chk(daemon_download_raw(&d, dout, pd, (size_t)(B * N) * 4, &got), "d dl CGRAPH");
        chk(alien_ml_ffi_download(f, fout, pf, (size_t)(B * N) * 4, &gotf) == RT_FFI_OK, "f dl CGRAPH");
        md = max_abs_diff_f32(pd, pf, B * N, &exact);
        printf("  [PARITY] EXT_MULTI + UPLOAD_MULTI_INTO + CGRAPH_LAUNCH_FAST: max_abs=%.3e bit_exact=%d\n",
               md, exact ? 1 : 0);
        chk(md == 0.0 && exact, "EXT_MULTI + CGRAPH bit-exact parity");

        snprintf(cmd, sizeof(cmd), "CGRAPH_FREE %" PRIu64, dgid); (void)daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "PLAN_FREE %" PRIu64, dpid); (void)daemon_rpc(&d, cmd, NULL, 0);
        uint64_t dall[6] = {dx, dw, dp_out, dbias, dmid, dout};
        for (int i = 0; i < 6; ++i) { snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dall[i]); (void)daemon_rpc(&d, cmd, NULL, 0); }

        chk(alien_ml_ffi_cgraph_free(f, fgid) == RT_FFI_OK, "f cgraph_free");
        snprintf(cmd, sizeof(cmd), "PLAN_FREE %" PRIu64, fpid); (void)ffi_cmd_ok(f, cmd);
        uint64_t fall[6] = {fx, fw, f_outs[0], fbias, fmid, fout};
        for (int i = 0; i < 6; ++i) chk(alien_ml_ffi_free(f, fall[i]) == RT_FFI_OK, "f free");
        free(x); free(w); free(bias); free(pd); free(pf);
    }

    int64_t ah = -1;
    chk(alien_ml_ffi_stats(f, &ah, NULL, NULL) == RT_FFI_OK && ah == 0, "parity final FFI active_handles == 0");
    chk(alien_ml_ffi_destroy(f) == RT_FFI_OK, "parity destroy FFI");
    daemon_stop(&d);

    printf("[PARITY] Complete: fails=%d\n", g_fails);
    return g_fails == 0 ? 0 : 1;
}

/* -------------------------------------------------------------------------
 * Mode 4: Interleaved Daemon (POSIX SHM SPSC) vs In-Process FFI Benchmark
 * ------------------------------------------------------------------------- */

static int run_bench(const char *daemon_bin) {
    printf("[BENCH] Running Interleaved Daemon (POSIX SHM SPSC) vs In-Process Zero-IPC FFI on A100 GPU 0...\n");
    DaemonCli d;
    chk(daemon_start(&d, daemon_bin, "cuda"), "bench start CUDA daemon");
    RtFfiState *f = alien_ml_ffi_gpu_create("cuda", 0, 0);
    chk(f != NULL && alien_ml_ffi_gpu_is_cuda(f) == 1, "bench create CUDA FFI ctx");
    if (g_fails > 0) {
        daemon_stop(&d);
        if (f) alien_ml_ffi_destroy(f);
        return 1;
    }

    const int ROUNDS = 7;
    double d_us[7], f_us[7];
    char rbuf[256], cmd[1024];

    /* 1. Null-op / PING host dispatch latency */
    {
        const int ITERS = 2000;
        for (int i = 0; i < 100; ++i) {
            (void)daemon_rpc(&d, "PING", NULL, 0);
            (void)alien_ml_ffi_exec_cmd(f, "PING", 4, rbuf, sizeof(rbuf));
        }
        for (int r = 0; r < ROUNDS; ++r) {
            if ((r & 1) == 0) {
                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)daemon_rpc(&d, "PING", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)alien_ml_ffi_exec_cmd(f, "PING", 4, rbuf, sizeof(rbuf));
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
            } else {
                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)alien_ml_ffi_exec_cmd(f, "PING", 4, rbuf, sizeof(rbuf));
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)daemon_rpc(&d, "PING", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
            }
        }
        double dm = median_of(d_us, ROUNDS), fm = median_of(f_us, ROUNDS);
        printf("[BENCH-ROW] ping_dispatch daemon_us=%.3f ffi_us=%.3f speedup=%.2fx\n", dm, fm, dm / (fm > 1e-6 ? fm : 1e-6));
    }

    /* 2. CUDA_SYNC host dispatch latency */
    {
        const int ITERS = 1000;
        for (int i = 0; i < 50; ++i) {
            (void)daemon_rpc(&d, "SYNC", NULL, 0);
            (void)alien_ml_ffi_cuda_sync(f);
        }
        for (int r = 0; r < ROUNDS; ++r) {
            if ((r & 1) == 0) {
                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)daemon_rpc(&d, "SYNC", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)alien_ml_ffi_cuda_sync(f);
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
            } else {
                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)alien_ml_ffi_cuda_sync(f);
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) (void)daemon_rpc(&d, "SYNC", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
            }
        }
        double dm = median_of(d_us, ROUNDS), fm = median_of(f_us, ROUNDS);
        printf("[BENCH-ROW] cuda_sync_dispatch daemon_us=%.3f ffi_us=%.3f speedup=%.2fx\n", dm, fm, dm / (fm > 1e-6 ? fm : 1e-6));
    }

    /* 3. Raw CUDA Graph async launch latency (1 small Bias+ReLU node) */
    {
        float x[64], b[64];
        fill_f32_det(x, 64, 1, 1.0f);
        fill_f32_det(b, 64, 2, 0.5f);
        uint64_t dx = 0, db = 0, dy = 0, fx = 0, fb = 0, fy = 0;
        daemon_upload_raw(&d, RT_FFI_F32, 64, x, sizeof(x), &dx);
        daemon_upload_raw(&d, RT_FFI_F32, 64, b, sizeof(b), &db);
        dy = daemon_cmd_u64(&d, "ALLOC f32 64");
        daemon_rpc(&d, "CGRAPH_BEGIN", NULL, 0);
        snprintf(cmd, sizeof(cmd), "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 64 1", dx, db, dy);
        daemon_rpc(&d, cmd, NULL, 0);
        uint64_t dgid = daemon_cmd_u64(&d, "CGRAPH_END");

        alien_ml_ffi_upload_f32(f, x, 64, &fx);
        alien_ml_ffi_upload_f32(f, b, 64, &fb);
        fy = ffi_cmd_u64(f, "ALLOC f32 64");
        alien_ml_ffi_cgraph_begin(f);
        snprintf(cmd, sizeof(cmd), "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 64 1", fx, fb, fy);
        ffi_cmd_ok(f, cmd);
        int32_t fgid = 0;
        alien_ml_ffi_cgraph_end(f, &fgid);

        char d_launch[64];
        snprintf(d_launch, sizeof(d_launch), "CGRAPH_RUN %" PRIu64 " 0 1", dgid);
        const int ITERS = 500;
        for (int i = 0; i < 20; ++i) {
            daemon_rpc(&d, d_launch, NULL, 0);
            alien_ml_ffi_cgraph_launch_fast(f, fgid);
        }
        daemon_rpc(&d, "SYNC", NULL, 0);
        alien_ml_ffi_cuda_sync(f);

        for (int r = 0; r < ROUNDS; ++r) {
            if ((r & 1) == 0) {
                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) daemon_rpc(&d, d_launch, NULL, 0);
                daemon_rpc(&d, "SYNC", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);

                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) alien_ml_ffi_cgraph_launch_fast(f, fgid);
                alien_ml_ffi_cuda_sync(f);
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
            } else {
                uint64_t t1 = now_ns();
                for (int i = 0; i < ITERS; ++i) alien_ml_ffi_cgraph_launch_fast(f, fgid);
                alien_ml_ffi_cuda_sync(f);
                f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);

                uint64_t t0 = now_ns();
                for (int i = 0; i < ITERS; ++i) daemon_rpc(&d, d_launch, NULL, 0);
                daemon_rpc(&d, "SYNC", NULL, 0);
                d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
            }
        }
        double dm = median_of(d_us, ROUNDS), fm = median_of(f_us, ROUNDS);
        printf("[BENCH-ROW] cgraph_launch_async daemon_us=%.3f ffi_us=%.3f speedup=%.2fx\n", dm, fm, dm / (fm > 1e-6 ? fm : 1e-6));

        snprintf(cmd, sizeof(cmd), "CGRAPH_FREE %" PRIu64, dgid); daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dx); daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, db); daemon_rpc(&d, cmd, NULL, 0);
        snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dy); daemon_rpc(&d, cmd, NULL, 0);
        alien_ml_ffi_cgraph_free(f, fgid);
        alien_ml_ffi_free(f, fx); alien_ml_ffi_free(f, fb); alien_ml_ffi_free(f, fy);
    }

    /* 4. RecSys serve_gpu micro-batch loop (B = 1, 8, 32, 64):
     *    Upload dense[B, 16] + TBE indices[T*B*4] -> CUDA Graph (BotMLP + TBE_FWD + TopMLP) -> sync -> download logits[B] */
    const int batches[4] = {1, 8, 32, 64};
    for (int bi = 0; bi < 4; ++bi) {
        int B = batches[bi];
        int ND = 16, D = 32, T = 4, R = 128, L = 4, H = 64;
        int64_t n_bags = (int64_t)T * B;
        float *dense = (float *)malloc((size_t)(B * ND) * 4);
        float *w_bot = (float *)malloc((size_t)(ND * D) * 4);
        float *b_bot = (float *)malloc((size_t)D * 4);
        float *tab = (float *)malloc((size_t)(T * R * D) * 4);
        float *w_top1 = (float *)malloc((size_t)((T + 1) * D * H) * 4);
        float *b_top1 = (float *)malloc((size_t)H * 4);
        float *w_top2 = (float *)malloc((size_t)(H * 1) * 4);
        float *b_top2 = (float *)malloc((size_t)1 * 4);
        int64_t row_offs[5];
        for (int t = 0; t <= T; ++t) row_offs[t] = (int64_t)t * R;
        int32_t *offs = (int32_t *)malloc((size_t)(n_bags + 1) * 4);
        int32_t *idxs = (int32_t *)malloc((size_t)(n_bags * L) * 4);
        for (int64_t bag = 0; bag < n_bags; ++bag) {
            offs[bag] = (int32_t)(bag * L);
            for (int l = 0; l < L; ++l) idxs[bag * L + l] = (int32_t)((bag * 11 + l * 5) % R);
        }
        offs[n_bags] = (int32_t)(n_bags * L);
        fill_f32_det(dense, B * ND, 11, 1.0f);
        fill_f32_det(w_bot, ND * D, 12, 0.25f);
        fill_f32_det(b_bot, D, 13, 0.1f);
        fill_f32_det(tab, T * R * D, 14, 0.5f);
        fill_f32_det(w_top1, (T + 1) * D * H, 15, 0.2f);
        fill_f32_det(b_top1, H, 16, 0.05f);
        fill_f32_det(w_top2, H, 17, 0.2f);
        b_top2[0] = 0.01f;

        /* Setup Daemon */
        uint64_t d_den = 0, d_wb = 0, d_bb = 0, d_tab = 0, d_ro = 0, d_idx = 0, d_off = 0;
        uint64_t d_wt1 = 0, d_bt1 = 0, d_wt2 = 0, d_bt2 = 0;
        daemon_upload_raw(&d, RT_FFI_F32, B * ND, dense, (size_t)(B * ND) * 4, &d_den);
        daemon_upload_raw(&d, RT_FFI_F32, ND * D, w_bot, (size_t)(ND * D) * 4, &d_wb);
        daemon_upload_raw(&d, RT_FFI_F32, D, b_bot, (size_t)D * 4, &d_bb);
        daemon_upload_raw(&d, RT_FFI_F32, (int64_t)T * R * D, tab, (size_t)(T * R * D) * 4, &d_tab);
        daemon_upload_raw(&d, RT_FFI_I64, T + 1, row_offs, sizeof(row_offs), &d_ro);
        daemon_upload_raw(&d, RT_FFI_I32, n_bags * L, idxs, (size_t)(n_bags * L) * 4, &d_idx);
        daemon_upload_raw(&d, RT_FFI_I32, n_bags + 1, offs, (size_t)(n_bags + 1) * 4, &d_off);
        daemon_upload_raw(&d, RT_FFI_F32, (T + 1) * D * H, w_top1, (size_t)((T + 1) * D * H) * 4, &d_wt1);
        daemon_upload_raw(&d, RT_FFI_F32, H, b_top1, (size_t)H * 4, &d_bt1);
        daemon_upload_raw(&d, RT_FFI_F32, H, w_top2, (size_t)H * 4, &d_wt2);
        daemon_upload_raw(&d, RT_FFI_F32, 1, b_top2, 4, &d_bt2);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * D); uint64_t d_b1 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * D); uint64_t d_b2 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * (T + 1) * D); uint64_t d_cat = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * H); uint64_t d_h1 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * H); uint64_t d_h2 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B); uint64_t d_l1 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B); uint64_t d_out = daemon_cmd_u64(&d, cmd);

        daemon_rpc(&d, "CGRAPH_BEGIN", NULL, 0);
        snprintf(cmd, sizeof(cmd),
                 "EXT_MULTI GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1 ; "
                 "COPY_2D_TO_3D %" PRIu64 " %" PRIu64 " %d %d %d 0 ; "
                 "TBE_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d %d 1 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d 1 %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d 1 0",
                 d_den, d_wb, d_b1, B, D, ND,
                 d_b1, d_bb, d_b2, B, D,
                 d_b2, d_cat, B, T + 1, D,
                 d_tab, d_ro, d_idx, d_off, d_cat, B, T, D, T + 1,
                 d_cat, d_wt1, d_h1, B, H, (T + 1) * D,
                 d_h1, d_bt1, d_h2, B, H,
                 d_h2, d_wt2, d_l1, B, H,
                 d_l1, d_bt2, d_out, B);
        chk(daemon_rpc(&d, cmd, NULL, 0), "bench d recsys EXT_MULTI");
        uint64_t d_gid = daemon_cmd_u64(&d, "CGRAPH_END");

        /* Setup FFI */
        int32_t fdts[11] = {RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_I64, RT_FFI_I32,
                            RT_FFI_I32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32};
        const void *fptrs[11] = {dense, w_bot, b_bot, tab, row_offs, idxs, offs, w_top1, b_top1, w_top2, b_top2};
        int64_t fnums[11] = {B * ND, ND * D, D, (int64_t)T * R * D, T + 1, n_bags * L, n_bags + 1,
                             (T + 1) * D * H, H, H, 1};
        uint64_t fhs[11] = {0};
        chk(alien_ml_ffi_upload_multi(f, 11, fdts, fptrs, fnums, fhs) == RT_FFI_OK, "bench f recsys upload_multi");
        uint64_t f_den = fhs[0], f_wb = fhs[1], f_bb = fhs[2], f_tab = fhs[3], f_ro = fhs[4], f_idx = fhs[5],
                 f_off = fhs[6], f_wt1 = fhs[7], f_bt1 = fhs[8], f_wt2 = fhs[9], f_bt2 = fhs[10];
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * D); uint64_t f_b1 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * D); uint64_t f_b2 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * (T + 1) * D); uint64_t f_cat = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * H); uint64_t f_h1 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B * H); uint64_t f_h2 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B); uint64_t f_l1 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", B); uint64_t f_out = ffi_cmd_u64(f, cmd);

        chk(alien_ml_ffi_cgraph_begin(f) == RT_FFI_OK, "bench f recsys cgraph_begin");
        snprintf(cmd, sizeof(cmd),
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1 ; "
                 "COPY_2D_TO_3D %" PRIu64 " %" PRIu64 " %d %d %d 0 ; "
                 "TBE_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d %d 1 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d %d 1 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " %d 1 %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %d 1 0",
                 f_den, f_wb, f_b1, B, D, ND,
                 f_b1, f_bb, f_b2, B, D,
                 f_b2, f_cat, B, T + 1, D,
                 f_tab, f_ro, f_idx, f_off, f_cat, B, T, D, T + 1,
                 f_cat, f_wt1, f_h1, B, H, (T + 1) * D,
                 f_h1, f_bt1, f_h2, B, H,
                 f_h2, f_wt2, f_l1, B, H,
                 f_l1, f_bt2, f_out, B);
        int32_t ec = 0;
        chk(alien_ml_ffi_ext_multi(f, cmd, strlen(cmd), &ec) == RT_FFI_OK && ec == 8, "bench f recsys ext_multi");
        int32_t f_gid = 0;
        chk(alien_ml_ffi_cgraph_end(f, &f_gid) == RT_FFI_OK && f_gid > 0, "bench f recsys cgraph_end");

        /* Verify parity of RecSys micro-batch before timing */
        float *out_d = (float *)calloc((size_t)B, 4);
        float *out_f = (float *)calloc((size_t)B, 4);
        char d_run[64];
        snprintf(d_run, sizeof(d_run), "CGRAPH_RUN %" PRIu64 " 0 1", d_gid);
        daemon_upload_into(&d, d_den, RT_FFI_F32, B * ND, dense, (size_t)(B * ND) * 4);
        daemon_upload_into(&d, d_idx, RT_FFI_I32, n_bags * L, idxs, (size_t)(n_bags * L) * 4);
        daemon_rpc(&d, d_run, NULL, 0);
        size_t got = 0;
        daemon_download_raw(&d, d_out, out_d, (size_t)B * 4, &got);

        uint64_t u_hs[2] = {f_den, f_idx};
        const void *u_ptrs[2] = {dense, idxs};
        uint64_t u_nbs[2] = {(uint64_t)(B * ND) * 4, (uint64_t)(n_bags * L) * 4};
        alien_ml_ffi_upload_multi_into(f, 2, u_hs, u_ptrs, u_nbs);
        alien_ml_ffi_cgraph_launch_fast(f, f_gid);
        uint64_t gotf = 0;
        alien_ml_ffi_download(f, f_out, out_f, (size_t)B * 4, &gotf);
        bool exact = false;
        double md = max_abs_diff_f32(out_d, out_f, B, &exact);
        chk(md == 0.0 && exact, "bench recsys bit-exact parity");

        /* Interleaved timing: full request loop (upload inputs -> graph launch -> download logits) */
        const int ITERS = 300;
        for (int i = 0; i < 20; ++i) {
            daemon_upload_into(&d, d_den, RT_FFI_F32, B * ND, dense, (size_t)(B * ND) * 4);
            daemon_upload_into(&d, d_idx, RT_FFI_I32, n_bags * L, idxs, (size_t)(n_bags * L) * 4);
            daemon_rpc(&d, d_run, NULL, 0);
            daemon_download_raw(&d, d_out, out_d, (size_t)B * 4, &got);
            alien_ml_ffi_upload_multi_into(f, 2, u_hs, u_ptrs, u_nbs);
            alien_ml_ffi_cgraph_launch_fast(f, f_gid);
            alien_ml_ffi_download(f, f_out, out_f, (size_t)B * 4, &gotf);
        }
        for (int r = 0; r < ROUNDS; ++r) {
            for (int arm = 0; arm < 2; ++arm) {
                bool run_f = ((r + arm) & 1) == 1;
                if (!run_f) {
                    uint64_t t0 = now_ns();
                    for (int i = 0; i < ITERS; ++i) {
                        daemon_upload_into(&d, d_den, RT_FFI_F32, B * ND, dense, (size_t)(B * ND) * 4);
                        daemon_upload_into(&d, d_idx, RT_FFI_I32, n_bags * L, idxs, (size_t)(n_bags * L) * 4);
                        daemon_rpc(&d, d_run, NULL, 0);
                        daemon_download_raw(&d, d_out, out_d, (size_t)B * 4, &got);
                    }
                    d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
                } else {
                    uint64_t t1 = now_ns();
                    for (int i = 0; i < ITERS; ++i) {
                        alien_ml_ffi_upload_multi_into(f, 2, u_hs, u_ptrs, u_nbs);
                        alien_ml_ffi_cgraph_launch_fast(f, f_gid);
                        alien_ml_ffi_download(f, f_out, out_f, (size_t)B * 4, &gotf);
                    }
                    f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
                }
            }
        }
        double dm = median_of(d_us, ROUNDS), fm = median_of(f_us, ROUNDS);
        printf("[BENCH-ROW] recsys_serve_B%d daemon_us=%.2f ffi_us=%.2f daemon_rps=%.0f ffi_rps=%.0f speedup=%.2fx parity_max_abs=%.1e\n",
               B, dm, fm, 1e6 / dm, 1e6 / fm, dm / fm, md);

        snprintf(cmd, sizeof(cmd), "CGRAPH_FREE %" PRIu64, d_gid); daemon_rpc(&d, cmd, NULL, 0);
        uint64_t dall[18] = {d_den, d_wb, d_bb, d_tab, d_ro, d_idx, d_off, d_wt1, d_bt1, d_wt2, d_bt2,
                             d_b1, d_b2, d_cat, d_h1, d_h2, d_l1, d_out};
        for (int i = 0; i < 18; ++i) { snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dall[i]); daemon_rpc(&d, cmd, NULL, 0); }
        alien_ml_ffi_cgraph_free(f, f_gid);
        for (int i = 0; i < 11; ++i) alien_ml_ffi_free(f, fhs[i]);
        uint64_t fextra[7] = {f_b1, f_b2, f_cat, f_h1, f_h2, f_l1, f_out};
        for (int i = 0; i < 7; ++i) alien_ml_ffi_free(f, fextra[i]);
        free(dense); free(w_bot); free(b_bot); free(tab); free(w_top1); free(b_top1);
        free(w_top2); free(b_top2); free(offs); free(idxs); free(out_d); free(out_f);
    }

    /* 5. B=1 Transformer Decode Step (H=512, Hq=8, D=64, Sk=64, FFN=1024):
     *    Upload hidden[1, 512] -> CUDA Graph (Q-proj GEMM + FA2 FWD + O-proj GEMM + FFN up/down GEMMs) -> download[1, 512] */
    {
        int H = 512, Hq = 8, D = 64, Sk = 64, FFN = 1024;
        float *x = (float *)malloc((size_t)H * 4);
        float *wq = (float *)malloc((size_t)(H * H) * 4);
        float *kc = (float *)malloc((size_t)(Hq * Sk * D) * 4);
        float *vc = (float *)malloc((size_t)(Hq * Sk * D) * 4);
        float *wo = (float *)malloc((size_t)(H * H) * 4);
        float *w1 = (float *)malloc((size_t)(H * FFN) * 4);
        float *b1 = (float *)malloc((size_t)FFN * 4);
        float *w2 = (float *)malloc((size_t)(FFN * H) * 4);
        fill_f32_det(x, H, 41, 0.5f);
        fill_f32_det(wq, H * H, 42, 0.1f);
        fill_f32_det(kc, Hq * Sk * D, 43, 0.2f);
        fill_f32_det(vc, Hq * Sk * D, 44, 0.2f);
        fill_f32_det(wo, H * H, 45, 0.1f);
        fill_f32_det(w1, H * FFN, 46, 0.1f);
        fill_f32_det(b1, FFN, 47, 0.05f);
        fill_f32_det(w2, FFN * H, 48, 0.1f);

        daemon_rpc(&d, "FLASH_ATTN_PREPARE", NULL, 0);
        ffi_cmd_ok(f, "FLASH_ATTN_PREPARE");

        uint64_t dx = 0, dwq = 0, dkc = 0, dvc = 0, dwo = 0, dw1 = 0, db1 = 0, dw2 = 0;
        daemon_upload_raw(&d, RT_FFI_F32, H, x, (size_t)H * 4, &dx);
        daemon_upload_raw(&d, RT_FFI_F32, H * H, wq, (size_t)(H * H) * 4, &dwq);
        daemon_upload_raw(&d, RT_FFI_F32, Hq * Sk * D, kc, (size_t)(Hq * Sk * D) * 4, &dkc);
        daemon_upload_raw(&d, RT_FFI_F32, Hq * Sk * D, vc, (size_t)(Hq * Sk * D) * 4, &dvc);
        daemon_upload_raw(&d, RT_FFI_F32, H * H, wo, (size_t)(H * H) * 4, &dwo);
        daemon_upload_raw(&d, RT_FFI_F32, H * FFN, w1, (size_t)(H * FFN) * 4, &dw1);
        daemon_upload_raw(&d, RT_FFI_F32, FFN, b1, (size_t)FFN * 4, &db1);
        daemon_upload_raw(&d, RT_FFI_F32, FFN * H, w2, (size_t)(FFN * H) * 4, &dw2);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t dq = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t dao = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", Hq); uint64_t dlse = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t dproj = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", FFN); uint64_t df1 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", FFN); uint64_t df2 = daemon_cmd_u64(&d, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t dout = daemon_cmd_u64(&d, cmd);

        daemon_rpc(&d, "CGRAPH_BEGIN", NULL, 0);
        snprintf(cmd, sizeof(cmd),
                 "EXT_MULTI GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "FLASH_ATTN_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " 0 1 %d %d 1 %d %d 0.125 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d 1 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0",
                 dx, dwq, dq, H, H,
                 dq, dkc, dvc, dao, dlse, Hq, Hq, Sk, D,
                 dao, dwo, dproj, H, H,
                 dproj, dw1, df1, FFN, H,
                 df1, db1, df2, FFN,
                 df2, dw2, dout, H, FFN);
        chk(daemon_rpc(&d, cmd, NULL, 0), "bench d decode EXT_MULTI");
        uint64_t d_gid = daemon_cmd_u64(&d, "CGRAPH_END");

        int32_t fdts[8] = {RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32, RT_FFI_F32};
        const void *fptrs[8] = {x, wq, kc, vc, wo, w1, b1, w2};
        int64_t fnums[8] = {H, H * H, Hq * Sk * D, Hq * Sk * D, H * H, H * FFN, FFN, FFN * H};
        uint64_t fhs[8] = {0};
        chk(alien_ml_ffi_upload_multi(f, 8, fdts, fptrs, fnums, fhs) == RT_FFI_OK, "bench f decode upload_multi");
        uint64_t fx = fhs[0], fwq = fhs[1], fkc = fhs[2], fvc = fhs[3], fwo = fhs[4], fw1 = fhs[5], fb1 = fhs[6], fw2 = fhs[7];
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t fq = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t fao = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", Hq); uint64_t flse = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t fproj = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", FFN); uint64_t ff1 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", FFN); uint64_t ff2 = ffi_cmd_u64(f, cmd);
        snprintf(cmd, sizeof(cmd), "ALLOC f32 %d", H); uint64_t fout = ffi_cmd_u64(f, cmd);

        chk(alien_ml_ffi_cgraph_begin(f) == RT_FFI_OK, "bench f decode cgraph_begin");
        snprintf(cmd, sizeof(cmd),
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "FLASH_ATTN_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " 0 1 %d %d 1 %d %d 0.125 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0 ; "
                 "BIAS_RELU_FWD %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d 1 ; "
                 "GEMM_INTO %" PRIu64 " %" PRIu64 " %" PRIu64 " 1 %d %d 0 0",
                 fx, fwq, fq, H, H,
                 fq, fkc, fvc, fao, flse, Hq, Hq, Sk, D,
                 fao, fwo, fproj, H, H,
                 fproj, fw1, ff1, FFN, H,
                 ff1, fb1, ff2, FFN,
                 ff2, fw2, fout, H, FFN);
        int32_t ec = 0;
        chk(alien_ml_ffi_ext_multi(f, cmd, strlen(cmd), &ec) == RT_FFI_OK && ec == 6, "bench f decode ext_multi");
        int32_t f_gid = 0;
        chk(alien_ml_ffi_cgraph_end(f, &f_gid) == RT_FFI_OK && f_gid > 0, "bench f decode cgraph_end");

        float *out_d = (float *)calloc((size_t)H, 4);
        float *out_f = (float *)calloc((size_t)H, 4);
        char d_run[64];
        snprintf(d_run, sizeof(d_run), "CGRAPH_RUN %" PRIu64 " 0 1", d_gid);
        size_t got = 0;
        uint64_t gotf = 0;

        daemon_upload_into(&d, dx, RT_FFI_F32, H, x, (size_t)H * 4);
        daemon_rpc(&d, d_run, NULL, 0);
        daemon_download_raw(&d, dout, out_d, (size_t)H * 4, &got);

        alien_ml_ffi_upload_direct(f, fx, x, (size_t)H * 4);
        alien_ml_ffi_cgraph_launch_fast(f, f_gid);
        alien_ml_ffi_download(f, fout, out_f, (size_t)H * 4, &gotf);
        bool exact = false;
        double md = max_abs_diff_f32(out_d, out_f, H, &exact);
        chk(md == 0.0 && exact, "bench decode B=1 bit-exact parity");

        const int ITERS = 300;
        for (int i = 0; i < 20; ++i) {
            daemon_upload_into(&d, dx, RT_FFI_F32, H, x, (size_t)H * 4);
            daemon_rpc(&d, d_run, NULL, 0);
            daemon_download_raw(&d, dout, out_d, (size_t)H * 4, &got);
            alien_ml_ffi_upload_direct(f, fx, x, (size_t)H * 4);
            alien_ml_ffi_cgraph_launch_fast(f, f_gid);
            alien_ml_ffi_download(f, fout, out_f, (size_t)H * 4, &gotf);
        }
        for (int r = 0; r < ROUNDS; ++r) {
            for (int arm = 0; arm < 2; ++arm) {
                bool run_f = ((r + arm) & 1) == 1;
                if (!run_f) {
                    uint64_t t0 = now_ns();
                    for (int i = 0; i < ITERS; ++i) {
                        daemon_upload_into(&d, dx, RT_FFI_F32, H, x, (size_t)H * 4);
                        daemon_rpc(&d, d_run, NULL, 0);
                        daemon_download_raw(&d, dout, out_d, (size_t)H * 4, &got);
                    }
                    d_us[r] = (double)(now_ns() - t0) / (1000.0 * ITERS);
                } else {
                    uint64_t t1 = now_ns();
                    for (int i = 0; i < ITERS; ++i) {
                        alien_ml_ffi_upload_direct(f, fx, x, (size_t)H * 4);
                        alien_ml_ffi_cgraph_launch_fast(f, f_gid);
                        alien_ml_ffi_download(f, fout, out_f, (size_t)H * 4, &gotf);
                    }
                    f_us[r] = (double)(now_ns() - t1) / (1000.0 * ITERS);
                }
            }
        }
        double dm = median_of(d_us, ROUNDS), fm = median_of(f_us, ROUNDS);
        printf("[BENCH-ROW] transformer_decode_B1 daemon_us=%.2f ffi_us=%.2f daemon_tps=%.0f ffi_tps=%.0f speedup=%.2fx parity_max_abs=%.1e\n",
               dm, fm, 1e6 / dm, 1e6 / fm, dm / fm, md);

        snprintf(cmd, sizeof(cmd), "CGRAPH_FREE %" PRIu64, d_gid); daemon_rpc(&d, cmd, NULL, 0);
        uint64_t dall[15] = {dx, dwq, dkc, dvc, dwo, dw1, db1, dw2, dq, dao, dlse, dproj, df1, df2, dout};
        for (int i = 0; i < 15; ++i) { snprintf(cmd, sizeof(cmd), "FREE %" PRIu64, dall[i]); daemon_rpc(&d, cmd, NULL, 0); }
        alien_ml_ffi_cgraph_free(f, f_gid);
        for (int i = 0; i < 8; ++i) alien_ml_ffi_free(f, fhs[i]);
        uint64_t fextra[7] = {fq, fao, flse, fproj, ff1, ff2, fout};
        for (int i = 0; i < 7; ++i) alien_ml_ffi_free(f, fextra[i]);
        free(x); free(wq); free(kc); free(vc); free(wo); free(w1); free(b1); free(w2); free(out_d); free(out_f);
    }

    int64_t ah = -1;
    chk(alien_ml_ffi_stats(f, &ah, NULL, NULL) == RT_FFI_OK && ah == 0, "bench final FFI active_handles == 0");
    chk(alien_ml_ffi_destroy(f) == RT_FFI_OK, "bench destroy FFI");
    daemon_stop(&d);

    printf("[BENCH] Complete: fails=%d\n", g_fails);
    return g_fails == 0 ? 0 : 1;
}

/* -------------------------------------------------------------------------
 * Mode 5: Mock-CUDA CUstream ABA Guard Regression (CPU-runnable via mock libcuda)
 * ------------------------------------------------------------------------- */

static int count_log_exact(const char *path, const char *needle) {
    FILE *fp = fopen(path, "r");
    if (!fp) return 0;
    int count = 0;
    char line[256];
    size_t nlen = strlen(needle);
    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) len--;
        if (len == nlen && memcmp(line, needle, nlen) == 0) count++;
    }
    fclose(fp);
    return count;
}

static int run_aba_mock(const char *log_path) {
    printf("[ABA-MOCK] Verifying CUstream ABA cuStreamWaitEvent/cuEventSynchronize guards...\n");
    setenv("ALIEN_ML_PLAN_CGRAPH", "1", 1);
    RtFfiState *ctx = alien_ml_ffi_gpu_create("cuda", 0, 0);
    chk(ctx != NULL && alien_ml_ffi_gpu_is_cuda(ctx) == 1, "aba mock cuda ctx");
    if (!ctx || g_fails > 0) {
        if (ctx) alien_ml_ffi_destroy(ctx);
        return 1;
    }

    void *in_mem = NULL;
    void *out_mem = NULL;
    chk(posix_memalign(&in_mem, 256, 256) == 0 && in_mem != NULL, "aba aligned in_mem");
    chk(posix_memalign(&out_mem, 256, 256) == 0 && out_mem != NULL, "aba aligned out_mem");
    if (!in_mem || !out_mem) {
        free(in_mem);
        free(out_mem);
        alien_ml_ffi_destroy(ctx);
        return 1;
    }
    float *in_f = (float *)in_mem;
    for (int i = 0; i < 64; ++i) in_f[i] = (float)(i + 1);
    memset(out_mem, 0, 256);

    uint64_t cur_stream = 0u;
    chk(alien_ml_dlpack_get_stream(ctx, &cur_stream) == RT_FFI_OK && cur_stream != 0u, "aba get_stream");

    RtDlPtrArg in_arg = { (uint64_t)(uintptr_t)in_mem, 64, RT_FFI_F32, 0u };
    RtDlPtrArg out_arg = { (uint64_t)(uintptr_t)out_mem, 64, RT_FFI_F32, 0u };

    /* 1. Async eager 2-op plan populates cu_pool (op0 intermediate freed to pool) and records dlpack_pool_ev on cur_stream. */
    int64_t p_eager = (int64_t)ffi_cmd_u64(
        ctx, "PLAN_CREATE_INLINE INPUTS 1;OUTPUTS 1 1;NOPS 2;EW_BINARY add p:0 p:0;EW_BINARY add r:0 p:0");
    chk(p_eager > 0, "aba eager plan created");
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_eager, cur_stream, 1, &in_arg, 1, &out_arg,
                                      RT_DLPACK_RUN_ASYNC | RT_DLPACK_RUN_NO_CGRAPH) == RT_FFI_OK,
        "aba eager run 1");

    /* 1a. Same-stream async eager run must wait on dlpack_pool_ev via cuStreamWaitEvent (ABA guard). */
    int w0 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_eager, cur_stream, 1, &in_arg, 1, &out_arg,
                                      RT_DLPACK_RUN_ASYNC | RT_DLPACK_RUN_NO_CGRAPH) == RT_FFI_OK,
        "aba eager run 2");
    int w1 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(w1 > w0, "dlp_exec_eager same-stream ABA guard calls cuStreamWaitEvent");

    /* 1b. rt_cuda_alloc_dev same-stream pool reuse after alien_ml_dlpack_set_stream must also call cuStreamWaitEvent. */
    chk(alien_ml_dlpack_set_stream(ctx, cur_stream) == RT_FFI_OK, "aba set_stream cur_stream");
    int w2 = count_log_exact(log_path, "cuStreamWaitEvent");
    uint64_t h_alloc = ffi_cmd_u64(ctx, "ALLOC f32 64");
    chk(h_alloc > 0, "aba ALLOC f32 64");
    int w3 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(w3 > w2, "rt_cuda_alloc_dev same-stream ABA guard calls cuStreamWaitEvent");
    if (h_alloc > 0) chk(alien_ml_ffi_free(ctx, h_alloc) == RT_FFI_OK, "aba free alloc");
    chk(alien_ml_dlpack_set_stream(ctx, RT_DLPACK_STREAM_RESTORE) == RT_FFI_OK, "aba restore stream");

    /* 2. Async CUDA Graph replay records pl->cg_async_ev; next same-stream replay & eager must wait on it. */
    int64_t p_cg = (int64_t)ffi_cmd_u64(ctx, "PLAN_CREATE_INLINE INPUTS 1;OUTPUTS 1 0;NOPS 1;EW_BINARY add p:0 p:0");
    chk(p_cg > 0, "aba cg plan created");
    /* Run 1 captures graph; Run 2 replays async and arms cg_async_ev on cur_stream. */
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_cg, cur_stream, 1, &in_arg, 1, &out_arg, RT_DLPACK_RUN_ASYNC) == RT_FFI_OK,
        "aba cg capture run");
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_cg, cur_stream, 1, &in_arg, 1, &out_arg, RT_DLPACK_RUN_ASYNC) == RT_FFI_OK,
        "aba cg async replay 1");
    int w4 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_cg, cur_stream, 1, &in_arg, 1, &out_arg, RT_DLPACK_RUN_ASYNC) == RT_FFI_OK,
        "aba cg async replay 2");
    int w5 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(w5 > w4, "dlp_cg_replay same-stream ABA guard calls cuStreamWaitEvent");

    /* 2b. Eager run on same stream after async CG replay must also wait on pl->cg_async_ev. */
    int w6 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(alien_ml_dlpack_plan_run_ptrs(ctx, p_cg, cur_stream, 1, &in_arg, 1, &out_arg,
                                      RT_DLPACK_RUN_ASYNC | RT_DLPACK_RUN_NO_CGRAPH) == RT_FFI_OK,
        "aba eager after cg async");
    int w7 = count_log_exact(log_path, "cuStreamWaitEvent");
    chk(w7 > w6, "dlp_exec_eager after async CG replay same-stream ABA guard calls cuStreamWaitEvent");

    /* 2c. PLAN_FREE joins pending async replay via cuEventSynchronize(pl->cg_async_ev) rather than stream ptr only. */
    int ev0 = count_log_exact(log_path, "cuEventSynchronize");
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "PLAN_FREE %" PRId64, p_cg);
    chk(ffi_cmd_ok(ctx, cmd), "aba free cg plan");
    int ev1 = count_log_exact(log_path, "cuEventSynchronize");
    chk(ev1 > ev0, "rt_plan_async_join synchronizes cg_async_ev via cuEventSynchronize");

    snprintf(cmd, sizeof(cmd), "PLAN_FREE %" PRId64, p_eager);
    chk(ffi_cmd_ok(ctx, cmd), "aba free eager plan");
    chk(alien_ml_ffi_destroy(ctx) == RT_FFI_OK, "aba destroy ctx");
    free(in_mem);
    free(out_mem);
    printf("[ABA-MOCK] Complete: waits=(%d->%d, %d->%d, %d->%d, %d->%d) evsync=(%d->%d) fails=%d\n",
           w0, w1, w2, w3, w4, w5, w6, w7, ev0, ev1, g_fails);
    return g_fails == 0 ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s --hostile [--cpu] | --tsan | --aba-mock <log> | --parity <daemon> | --bench <daemon>\n", argv[0]);
        return 2;
    }
    if (strcmp(argv[1], "--hostile") == 0) {
        bool use_cuda = !(argc >= 3 && strcmp(argv[2], "--cpu") == 0);
        return run_hostile_probes(use_cuda);
    }
    if (strcmp(argv[1], "--tsan") == 0) {
        return run_tsan_stress();
    }
    if (strcmp(argv[1], "--aba-mock") == 0 && argc >= 3) {
        return run_aba_mock(argv[2]);
    }
    if (strcmp(argv[1], "--parity") == 0 && argc >= 3) {
        return run_parity(argv[2]);
    }
    if (strcmp(argv[1], "--bench") == 0 && argc >= 3) {
        return run_bench(argv[2]);
    }
    fprintf(stderr, "Unknown mode: %s\n", argv[1]);
    return 2;
}
