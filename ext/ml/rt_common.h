#ifndef ALIEN_ML_RT_COMMON_H
#define ALIEN_ML_RT_COMMON_H

#define _GNU_SOURCE
#include <ctype.h>
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <setjmp.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#if defined(__aarch64__) && defined(__linux__)
#include <sys/auxv.h>
#endif
/* Linux-only kernel interfaces (futex, prctl, getrandom); Darwin gets the POSIX equivalents in
 * the "Host portability" section below, so this header and alien_ml_rt.c build on both hosts. */
#if defined(__linux__)
#include <linux/futex.h>
#include <sys/prctl.h>
#include <sys/random.h>
#include <sys/syscall.h>
#elif defined(__APPLE__)
#include <sys/random.h> /* getentropy */
#include <sys/sysctl.h>
#endif

/* -------------------------------------------------------------------------
 * Host portability (Linux and Darwin)
 * ------------------------------------------------------------------------- */

/* Darwin has no MSG_NOSIGNAL on older SDKs: sockets get SO_NOSIGPIPE from rt_fd_cloexec_setup instead. */
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
#ifndef FUTEX_BITSET_MATCH_ANY
#define FUTEX_BITSET_MATCH_ANY 0xffffffffu
#endif

/* Marks a new fd close-on-exec (and optionally non-blocking); sockets also get SO_NOSIGPIPE where the
 * host has it. Returns fd, or -1 after closing it when fcntl fails. */
static inline int rt_fd_cloexec_setup(int fd, bool nonblock, bool is_socket) {
    if (fd < 0) return fd;
    int fdf = fcntl(fd, F_GETFD);
    int fl = nonblock ? fcntl(fd, F_GETFL) : 0;
    if (fdf < 0 || fcntl(fd, F_SETFD, fdf | FD_CLOEXEC) != 0 || fl < 0 ||
        (nonblock && fcntl(fd, F_SETFL, fl | O_NONBLOCK) != 0)) {
        int saved = errno;
        close(fd);
        errno = saved;
        return -1;
    }
#if defined(SO_NOSIGPIPE)
    if (is_socket) {
        int one = 1;
        (void)setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one));
    }
#else
    (void)is_socket;
#endif
    return fd;
}

/* socket() with SOCK_CLOEXEC (and SOCK_NONBLOCK when asked) on Linux, fcntl afterwards elsewhere. */
static inline int rt_socket_cloexec(int domain, int type, bool nonblock) {
#if defined(__linux__)
    return socket(domain, type | SOCK_CLOEXEC | (nonblock ? SOCK_NONBLOCK : 0), 0);
#else
    return rt_fd_cloexec_setup(socket(domain, type, 0), nonblock, true);
#endif
}

/* accept4(SOCK_CLOEXEC) on Linux; accept + FD_CLOEXEC (+ SO_NOSIGPIPE) elsewhere. */
static inline int rt_accept_cloexec(int fd) {
#if defined(__linux__)
    return accept4(fd, NULL, NULL, SOCK_CLOEXEC);
#else
    return rt_fd_cloexec_setup(accept(fd, NULL, NULL), false, true);
#endif
}

/* posix_fallocate on Linux. Darwin has no hole-filling preallocation for an existing range, so it reports
 * EOPNOTSUPP, which callers treat like a filesystem without fallocate support. */
static inline int rt_posix_fallocate(int fd, off_t off, off_t len) {
#if defined(__linux__)
    return posix_fallocate(fd, off, len);
#else
    (void)fd;
    (void)off;
    (void)len;
    return EOPNOTSUPP;
#endif
}

#if !defined(__linux__)
/* Parent-death watchdog for hosts without PR_SET_PDEATHSIG: polls getppid() and sends SIGTERM to the
 * thread that armed it (the accept loop) once the parent is gone. */
typedef struct {
    pid_t ppid;
    pthread_t target;
} RtPdeathWatch;

static void *rt_pdeath_watch_main(void *arg) {
    RtPdeathWatch w = *(RtPdeathWatch *)arg;
    free(arg);
    const struct timespec tick = { 0, 100L * 1000L * 1000L };
    while (getppid() == w.ppid) (void)nanosleep(&tick, NULL);
    (void)pthread_kill(w.target, SIGTERM);
    return NULL;
}
#endif

/* Delivers SIGTERM to the daemon when its parent (pid orig_ppid) exits: prctl on Linux, a detached
 * getppid() watchdog thread elsewhere. */
static inline void rt_set_parent_death_sigterm(pid_t orig_ppid) {
#if defined(__linux__)
    (void)orig_ppid;
    (void)prctl(PR_SET_PDEATHSIG, SIGTERM);
#else
    RtPdeathWatch *w = (RtPdeathWatch *)malloc(sizeof(*w));
    if (!w) return;
    w->ppid = orig_ppid;
    w->target = pthread_self();
    pthread_attr_t attr;
    pthread_t th;
    if (pthread_attr_init(&attr) != 0) {
        free(w);
        return;
    }
    (void)pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&th, &attr, rt_pdeath_watch_main, w) != 0) free(w);
    (void)pthread_attr_destroy(&attr);
#endif
}

#if !defined(__linux__)
/* Process-private futex emulation: a striped mutex/condvar parking lot keyed by address. A waiter
 * re-checks the word under its bucket lock before sleeping and a waker broadcasts under the same lock
 * after its store, so no wakeup is lost; waking every waiter of a bucket (any bitset) is only a
 * spurious wakeup, which every futex caller already tolerates by re-checking its condition. */
#define RT_PARK_BUCKETS 64u
typedef struct {
    pthread_mutex_t mu;
    pthread_cond_t cv;
} RtParkBucket;
static RtParkBucket g_rt_park[RT_PARK_BUCKETS];
static pthread_once_t g_rt_park_once = PTHREAD_ONCE_INIT;

static void rt_park_init(void) {
    for (unsigned i = 0; i < RT_PARK_BUCKETS; ++i) {
        (void)pthread_mutex_init(&g_rt_park[i].mu, NULL);
        (void)pthread_cond_init(&g_rt_park[i].cv, NULL);
    }
}

static inline RtParkBucket *rt_park_bucket(const void *addr) {
    (void)pthread_once(&g_rt_park_once, rt_park_init);
    uint64_t h = (uint64_t)(uintptr_t)addr * UINT64_C(0x9E3779B97F4A7C15);
    return &g_rt_park[(unsigned)(h >> 58) % RT_PARK_BUCKETS];
}

static inline void rt_park_wait(_Atomic uint32_t *uaddr, uint32_t expected) {
    RtParkBucket *b = rt_park_bucket((const void *)uaddr);
    pthread_mutex_lock(&b->mu);
    if (atomic_load_explicit(uaddr, memory_order_seq_cst) == expected) pthread_cond_wait(&b->cv, &b->mu);
    pthread_mutex_unlock(&b->mu);
}

static inline void rt_park_wake(_Atomic uint32_t *uaddr) {
    RtParkBucket *b = rt_park_bucket((const void *)uaddr);
    pthread_mutex_lock(&b->mu);
    pthread_cond_broadcast(&b->cv);
    pthread_mutex_unlock(&b->mu);
}
#endif

/* GCC defines __SANITIZE_ADDRESS__ under -fsanitize=address; clang only exposes
 * __has_feature(address_sanitizer). ASan builds must bypass the host pool so freed
 * slot buffers reach ASan's quarantine and every slot keeps exact-size redzones. */
#if defined(__SANITIZE_ADDRESS__)
#define RT_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define RT_ASAN 1
#endif
#endif

#define RT_HANDLE_SLOT_BITS 15
#define RT_MAX_SLOTS (1 << RT_HANDLE_SLOT_BITS)
/* Keep opaque handles positive and within Alien's signed 61-bit integer. */
#define RT_HANDLE_GEN_MASK ((UINT64_C(1) << (60 - RT_HANDLE_SLOT_BITS)) - 1)
#define RT_MAX_KERNEL_ARGS 64
#define RT_MAX_BLOBS 2048
#define RT_MAX_KERNELS 4096
#define RT_MAX_PLANS 256
/* The device free-list must hold one buffer per plan op plus every plan input during
 * pre-capture warm-up (RT_PLAN_MAX_OPS + RT_PLAN_MAX_IO, asserted in rt_plan.h).
 * Ordinary frees still park at most RT_POOL_EAGER_MAX blocks. PLAN_RUN trims the pool
 * back to that limit after capture, so the larger table does not retain more idle VRAM. */
#define RT_MAX_POOL 20480
#define RT_POOL_EAGER_MAX 2048
#define RT_HOST_POOL_MAX 256
#define RT_HOST_POOL_MAX_BYTES (64ULL * 1024ULL * 1024ULL)
#define RT_HOST_POOL_BUCKETS 32
#define RT_HOST_BUCKET_CAP 32
#define RT_HOST_POOL_MAX_ALLOC (4ULL * 1024ULL * 1024ULL)
#define RT_MAX_ALIASES 32
#define RT_POOL_DEFAULT_THREADS 8
#define RT_POOL_MAX_THREADS 16
#define RT_MAX_LINE_BYTES (16 * 1024 * 1024)
#define RT_MAX_BLOB_READ_BYTES (256ULL * 1024ULL * 1024ULL)
#define RT_MAX_TENSOR_BLOB_BYTES (4ULL * 1024ULL * 1024ULL * 1024ULL)
/* Pre-capture blocks FREEd during a CUDA Graph capture, returned to cu_pool after CGRAPH_END. */
#define RT_MAX_DEFERRED_FREES 256
/* Persistent cuBLAS workspace attached at handle creation (never allocated during capture). */
#define RT_CUBLAS_WORKSPACE_BYTES ((size_t)32 * 1024 * 1024)
#define RT_CUBLAS_MAX_WORKSPACES 20
#define RT_MAX_SLOT_BYTES (64ULL * 1024ULL * 1024ULL * 1024ULL)

static inline void rt_cpu_relax(void) {
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#elif defined(__aarch64__)
    __asm__ __volatile__("yield" ::: "memory");
#endif
}

/* Scoped thread-local SIGBUS guard for mmap-backed table accesses.
 * Installed lazily by rt_sigbus_init with SA_SIGINFO | SA_ONSTACK; when armed on the faulting
 * thread it recovers via siglongjmp, so external truncation or ENOSPC returns ERR_IO without
 * terminating the process. An unarmed fault is chained to the handler that was installed before
 * ours, with the kernel's own siginfo_t and ucontext_t, and ours stays installed for later guarded
 * accesses. rt_sigbus_uninstall (the in-process library's destroy) restores that previous handler
 * while ours is still the current one, so no dangling handler survives a dlclose. */
static _Thread_local sigjmp_buf g_rt_sigbus_jmp;
static _Thread_local volatile sig_atomic_t g_rt_sigbus_armed = 0;

/* What rt_sigbus_handler chains an unarmed fault to: the replaced handler and the flags that change how
 * it is called. A record is immutable once published and never freed (one per distinct replaced
 * disposition), and the handler reads only the record g_rt_sigbus_chain points at, so an install,
 * uninstall or SA_RESETHAND retirement on another thread never shows it a torn (flags, function) pair. */
typedef struct RtSigbusChain {
    void (*handler)(int);                     /* SIG_DFL, SIG_IGN or a function */
    void (*action)(int, siginfo_t *, void *); /* the same function, called when flags holds SA_SIGINFO */
    int flags;                                /* the SA_SIGINFO and SA_RESETHAND bits of the replaced action */
    struct RtSigbusChain *next;               /* every record made so far (g_rt_sigbus_chains) */
} RtSigbusChain;
static RtSigbusChain g_rt_sigbus_chain_dfl = {SIG_DFL, NULL, 0, NULL};
static _Atomic(RtSigbusChain *) g_rt_sigbus_chain = &g_rt_sigbus_chain_dfl;
_Static_assert(ATOMIC_POINTER_LOCK_FREE == 2, "rt_sigbus_handler needs lock-free pointer atomics");
/* The full replaced action (restored by rt_sigbus_uninstall) and the record list: only under g_rt_sigbus_mu. */
static struct sigaction g_rt_sigbus_prev;
static RtSigbusChain *g_rt_sigbus_chains = NULL;
static _Atomic bool g_rt_sigbus_installed = false;
static pthread_mutex_t g_rt_sigbus_mu = PTHREAD_MUTEX_INITIALIZER;

/* Marks file-scope state a translation unit may include without referencing (standalone header builds). */
#if defined(__GNUC__) || defined(__clang__)
#define RT_MAYBE_UNUSED __attribute__((unused))
#else
#define RT_MAYBE_UNUSED
#endif

/* Owner tag of the process-wide registries (ANN indexes, dynamic embedding tables, columnar readers and
 * process groups): the in-process FFI context whose call runs on this thread, NULL in the daemon (one
 * session per process). Entries record the creating owner; lookups from any other context miss, and a
 * context's destroy releases exactly the entries it owns, so no context can reach, free or outlive into
 * another context's registry state. */
RT_MAYBE_UNUSED static _Thread_local const void *g_rt_reg_owner = NULL;

/* True for the kernel's synchronous SIGBUS memory faults, which the faulting access raises again when it
 * re-executes; false for a signal sent by kill, raise or sigqueue and for asynchronous reports such as a
 * queued BUS_MCEERR_AO. */
static inline bool rt_sigbus_repeats(const siginfo_t *info) {
    if (info == NULL) return false;
    switch (info->si_code) {
        case BUS_ADRALN:
        case BUS_ADRERR:
        case BUS_OBJERR:
#ifdef BUS_MCEERR_AR
        case BUS_MCEERR_AR:
#endif
            return true;
        default:
            return false;
    }
}

static void rt_sigbus_handler(int sig, siginfo_t *info, void *uctx) {
    if (g_rt_sigbus_armed) {
        g_rt_sigbus_armed = 0;
        siglongjmp(g_rt_sigbus_jmp, 1);
    }
    RtSigbusChain *prev = atomic_load_explicit(&g_rt_sigbus_chain, memory_order_acquire);
    for (;;) {
        void (*h)(int) = prev->handler;
        if (h == SIG_DFL || h == SIG_IGN) break;
        /* The kernel resets a one-shot (SA_RESETHAND) handler to SIG_DFL on delivery: only the thread that
         * retires its record calls it, and later unarmed faults take the default action. */
        if ((prev->flags & SA_RESETHAND) &&
            !atomic_compare_exchange_strong_explicit(&g_rt_sigbus_chain, &prev, &g_rt_sigbus_chain_dfl,
                                                     memory_order_acq_rel, memory_order_acquire)) {
            continue; /* prev now holds the record that replaced it */
        }
        if (prev->flags & SA_SIGINFO) {
            prev->action(sig, info, uctx);
        } else {
            h(sig);
        }
        return;
    }
    bool repeats = rt_sigbus_repeats(info);
    if (prev->handler == SIG_IGN && !repeats) return;
    /* Default action (a repeating fault cannot be ignored): reinstate SIG_DFL and forget our installation,
     * so a later guarded access installs the guard again should the process survive. A repeating fault then
     * re-executes and dies with its real siginfo; anything else is re-raised (it stays pending until this
     * handler returns). */
    struct sigaction dfl;
    memset(&dfl, 0, sizeof(dfl));
    dfl.sa_handler = SIG_DFL;
    sigemptyset(&dfl.sa_mask);
    (void)sigaction(sig, &dfl, NULL);
    atomic_store_explicit(&g_rt_sigbus_installed, false, memory_order_release);
    if (!repeats) (void)raise(sig);
}

/* Returns the immutable chain record for the action sa (made on first sight), or NULL when out of memory.
 * Our own handler (another install of this code) is never chained to. Caller holds g_rt_sigbus_mu. */
static inline RtSigbusChain *rt_sigbus_chain_for(const struct sigaction *sa) {
    void (*h)(int) = sa->sa_handler;
    int flags = sa->sa_flags & (SA_SIGINFO | SA_RESETHAND);
    if (h == SIG_DFL || ((flags & SA_SIGINFO) && sa->sa_sigaction == rt_sigbus_handler)) {
        return &g_rt_sigbus_chain_dfl;
    }
    for (RtSigbusChain *c = g_rt_sigbus_chains; c != NULL; c = c->next) {
        if (c->handler == h && c->flags == flags) return c;
    }
    RtSigbusChain *c = (RtSigbusChain *)calloc(1, sizeof(RtSigbusChain));
    if (c == NULL) return NULL;
    c->handler = h;
    c->action = sa->sa_sigaction;
    c->flags = flags;
    c->next = g_rt_sigbus_chains;
    g_rt_sigbus_chains = c;
    return c;
}

static inline void rt_sigbus_init(void) {
    if (atomic_load_explicit(&g_rt_sigbus_installed, memory_order_acquire)) return;
    pthread_mutex_lock(&g_rt_sigbus_mu);
    if (!atomic_load_explicit(&g_rt_sigbus_installed, memory_order_relaxed)) {
        /* Publish the record of the handler being replaced before ours can run; when sigaction replaced
         * a different one (another thread changed it in between), publish that one instead. */
        struct sigaction cur;
        RtSigbusChain *c = sigaction(SIGBUS, NULL, &cur) == 0 ? rt_sigbus_chain_for(&cur) : NULL;
        if (c != NULL) {
            atomic_store_explicit(&g_rt_sigbus_chain, c, memory_order_release);
            struct sigaction sa;
            memset(&sa, 0, sizeof(sa));
            sa.sa_sigaction = rt_sigbus_handler;
            sigemptyset(&sa.sa_mask);
            sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
            if (sigaction(SIGBUS, &sa, &cur) == 0) {
                RtSigbusChain *c2 = rt_sigbus_chain_for(&cur);
                if (c2 != NULL && c2 != c) atomic_store_explicit(&g_rt_sigbus_chain, c2, memory_order_release);
                g_rt_sigbus_prev = cur;
                atomic_store_explicit(&g_rt_sigbus_installed, true, memory_order_release);
            }
        }
    }
    pthread_mutex_unlock(&g_rt_sigbus_mu);
}

/* Restores the handler rt_sigbus_init replaced when ours is still the current one (SIG_DFL when that
 * was a one-shot handler that already ran). Returns false when ours stays installed because a later
 * handler replaced it (that handler may chain to ours, so our code must stay mapped). Callers must
 * have quiesced every guarded access. */
static inline bool rt_sigbus_uninstall(void) {
    bool removed = true;
    pthread_mutex_lock(&g_rt_sigbus_mu);
    if (atomic_load_explicit(&g_rt_sigbus_installed, memory_order_relaxed)) {
        struct sigaction cur, dfl;
        memset(&dfl, 0, sizeof(dfl));
        dfl.sa_handler = SIG_DFL;
        sigemptyset(&dfl.sa_mask);
        bool spent = atomic_load_explicit(&g_rt_sigbus_chain, memory_order_acquire) == &g_rt_sigbus_chain_dfl;
        if (sigaction(SIGBUS, NULL, &cur) == 0 && (cur.sa_flags & SA_SIGINFO) &&
            cur.sa_sigaction == rt_sigbus_handler && sigaction(SIGBUS, spent ? &dfl : &g_rt_sigbus_prev, NULL) == 0) {
            atomic_store_explicit(&g_rt_sigbus_installed, false, memory_order_release);
        } else {
            removed = false;
        }
    }
    pthread_mutex_unlock(&g_rt_sigbus_mu);
    return removed;
}

/* Strict C11 7.13.1.1p4 compliant SIGBUS guard: sigsetjmp() is tested directly
 * as `if (sigsetjmp(g_rt_sigbus_jmp, 1) == 0)` (never passed as a call arg).
 * Signal fences stop the compiler from hoisting/sinking guarded memory accesses
 * across the arm/disarm stores. Callers must not read non-volatile locals that
 * were modified inside the try block after a fault (C11 7.13.2.1p3). */
#define RT_SIGBUS_TRY_BEGIN()                                                \
    if (sigsetjmp(g_rt_sigbus_jmp, 1) == 0) {                                \
        g_rt_sigbus_armed = 1;                                               \
        atomic_signal_fence(memory_order_seq_cst);
#define RT_SIGBUS_CATCH()                                                    \
        atomic_signal_fence(memory_order_seq_cst);                           \
        g_rt_sigbus_armed = 0;                                               \
    } else {                                                                 \
        atomic_signal_fence(memory_order_seq_cst);                           \
        g_rt_sigbus_armed = 0;
#define RT_SIGBUS_TRY_END()                                                  \
    }

static inline bool rt_memcpy_sigbus_guarded(void *dst, const void *src, size_t nbytes) {
    if (nbytes == 0) return true;
    rt_sigbus_init();
    volatile bool ok = false;
    RT_SIGBUS_TRY_BEGIN()
        memcpy(dst, src, nbytes);
        ok = true;
    RT_SIGBUS_CATCH()
        ok = false;
    RT_SIGBUS_TRY_END()
    return ok;
}

typedef void (*RtPoolTaskFn)(void *ctx, int tid, int nthreads);

typedef struct RtPool RtPool;
typedef struct RtPoolCore RtPoolCore;

struct RtPool {
    bool initialized;
    int cpu_budget; /* Effective CPU capacity, cached on first use by the dispatch thread. */
    int nthreads;
    int nworkers;
    uint32_t plan_entry_parked; /* Dispatch-thread snapshot scoped to multi-op CPU plans. */
    RtPoolCore *core; /* 64-byte aligned dispatch/barrier state, allocated in rt_pool_init. */
};

/* Dtype codes matching AlienArg */
typedef enum {
    DT_F32 = 0,
    DT_F64 = 1,
    DT_I32 = 2,
    DT_U32 = 3,
    DT_I64 = 4,
    DT_U64 = 5,
    DT_BOOL = 6,
    DT_F16 = 7,
    DT_BF16 = 8,
    DT_U8 = 9
} RtDtype;

typedef struct {
    int32_t kind;     /* 0=scalar, 1=slice_ro, 2=slice_mut */
    int32_t dtype;    /* 0=f32, 1=f64, 2=i32, 3=u32, 4=i64, 5=u64, 6=bool, 7=f16, 8=bf16, 9=u8 */
    void *ptr;        /* for slices */
    int64_t len;      /* element count for slices */
    union {
        float f32;
        double f64;
        int32_t i32;
        uint32_t u32;
        int64_t i64;
        uint64_t u64;
        uint16_t u16;
        uint8_t b;
    } val;
} AlienArg;

typedef void (*AlienKernelFn)(uint32_t bid_x, uint32_t bid_y, uint32_t bid_z,
                              uint32_t gdim_x, uint32_t gdim_y, uint32_t gdim_z,
                              const AlienArg *args, int32_t nargs,
                              _Atomic uint32_t *err_flag);

typedef void (*AlienKernelGridFn)(uint32_t bx_start, uint32_t bx_end,
                                  uint32_t gdim_x, uint32_t gdim_y, uint32_t gdim_z,
                                  const AlienArg *args, int32_t nargs,
                                  _Atomic uint32_t *err_flag);

#include "rt_device_abi.h"

#define RT_XFORM_MAX_FNS 25
#define RT_FLASH_DET_MAX_FNS 9
#define RT_VIT_MAX_FNS 48

typedef struct {
    void *dl_handle;
    bool loaded;
    CUdevice dev;
    CUcontext ctx;
    CUstream stream;
    CUresult (*cuInit)(unsigned int);
    CUresult (*cuDeviceGet)(CUdevice *, int);
    CUresult (*cuDevicePrimaryCtxRetain)(CUcontext *, CUdevice);
    CUresult (*cuCtxSetCurrent)(CUcontext);
    CUresult (*cuDevicePrimaryCtxRelease)(CUdevice);
    CUresult (*cuMemAlloc_v2)(CUdeviceptr *, size_t);
    CUresult (*cuMemFree_v2)(CUdeviceptr);
    CUresult (*cuMemcpyHtoD_v2)(CUdeviceptr, const void *, size_t);
    CUresult (*cuMemcpyDtoH_v2)(void *, CUdeviceptr, size_t);
    CUresult (*cuModuleLoadDataEx)(CUmodule *, const void *, unsigned int, CUjit_option *, void **);
    CUresult (*cuModuleGetFunction)(CUfunction *, CUmodule, const char *);
    CUresult (*cuModuleUnload)(CUmodule);
    CUresult (*cuLaunchKernel)(CUfunction, unsigned int, unsigned int, unsigned int,
                               unsigned int, unsigned int, unsigned int,
                               unsigned int, CUstream, void **, void **);
    CUresult (*cuStreamCreate)(CUstream *, unsigned int);
    CUresult (*cuStreamSynchronize)(CUstream);
    CUresult (*cuStreamDestroy_v2)(CUstream);
    CUresult (*cuEventCreate)(CUevent *, unsigned int);
    CUresult (*cuEventRecord)(CUevent, CUstream);
    CUresult (*cuEventSynchronize)(CUevent);
    CUresult (*cuEventDestroy_v2)(CUevent);
    /* Optional driver symbols (loaded via dlsym, non-fatal if absent) */
    CUresult (*cuDeviceGetCount)(int *);
    CUresult (*cuDeviceGetName)(char *, int, CUdevice);
    CUresult (*cuDeviceGetAttribute)(int *, int, CUdevice);
    CUresult (*cuFuncGetAttribute)(int *, int, CUfunction);
    CUresult (*cuFuncSetAttribute)(CUfunction, int, int);
    int max_smem_per_block;
    int max_smem_per_block_optin;
    CUresult (*cuStreamWaitEvent)(CUstream, CUevent, unsigned int);
    CUresult (*cuEventElapsedTime)(float *, CUevent, CUevent);
    CUresult (*cuMemsetD8Async)(CUdeviceptr, unsigned char, size_t, CUstream);
    CUresult (*cuMemsetD16Async)(CUdeviceptr, unsigned short, size_t, CUstream);
    CUresult (*cuMemsetD32Async)(CUdeviceptr, unsigned int, size_t, CUstream);
    CUresult (*cuMemsetD16_v2)(CUdeviceptr, unsigned short, size_t);
    CUresult (*cuMemcpyDtoD_v2)(CUdeviceptr, CUdeviceptr, size_t);
    CUresult (*cuMemcpyHtoDAsync_v2)(CUdeviceptr, const void *, size_t, CUstream);
    CUresult (*cuMemcpyDtoHAsync_v2)(void *, CUdeviceptr, size_t, CUstream);
    CUresult (*cuMemcpyDtoDAsync_v2)(CUdeviceptr, CUdeviceptr, size_t, CUstream);
    /* Optional CUDA Graph driver symbols */
    CUresult (*cuStreamBeginCapture_v2)(CUstream, CUstreamCaptureMode);
    CUresult (*cuStreamEndCapture)(CUstream, CUgraph *);
    CUresult (*cuStreamIsCapturing)(CUstream, int *);
    CUresult (*cuStreamGetCaptureInfo_v2)(CUstream, int *, uint64_t *, void **, void *const **, size_t *);
    CUresult (*cuGraphInstantiateWithFlags)(CUgraphExec *, CUgraph, unsigned long long);
    CUresult (*cuGraphLaunch)(CUgraphExec, CUstream);
    CUresult (*cuGraphExecDestroy)(CUgraphExec);
    CUresult (*cuGraphDestroy)(CUgraph);
    /* Optional: relaxed-mode cuMemAlloc during capture, and VRAM accounting for INFO */
    CUresult (*cuThreadExchangeStreamCaptureMode)(CUstreamCaptureMode *);
    CUresult (*cuMemGetInfo_v2)(size_t *, size_t *);
    /* Optional: lets the in-process library restore a caller thread's own context after a call. */
    CUresult (*cuCtxGetCurrent)(CUcontext *);
    /* The binding rt_cuda_init found on its thread before binding ctx (caller_ctx_known: the driver could
     * report it); a failed init and the in-process library's create hand it back. */
    CUcontext caller_ctx;
    bool caller_ctx_known;
    /* Reusable per-session batch timing events */
    CUevent ev_start;
    CUevent ev_stop;
    bool has_batch_events;
    /* Reusable capture-aware auxiliary stream for intra-graph fork/join concurrency */
    CUstream aux_stream;
    CUevent aux_ev_fork;
    CUevent aux_ev_join;
    CUstream aux_saved_stream;
    bool aux_forked;
    bool is_capturing;
    CUstream cap_origin_stream;
    int cap_origin_sid;
    uint64_t cap_origin_id;
    CUevent cap_rejoin_ev;
    bool is_mock;
    int capturing_gid;  /* slot index in [1, RT_MAX_CGRAPHS-1] while capturing */
    int cgraph_serial;  /* monotonic serial counter for non-reusable graph IDs */
    /* Built-in PTX 7.0 half-precision (bf16/f16) cast & strided-copy kernels */
    CUmodule half_mod;
    CUfunction fn_f32_to_bf16;
    CUfunction fn_bf16_to_f32;
    CUfunction fn_f32_to_f16;
    CUfunction fn_f16_to_f32;
    CUfunction fn_f64_to_bf16;
    CUfunction fn_bf16_to_f64;
    CUfunction fn_f64_to_f16;
    CUfunction fn_f16_to_f64;
    CUfunction fn_bf16_to_f16;
    CUfunction fn_f16_to_bf16;
    CUfunction fn_copy_u16;
    CUfunction fn_copy_strided_u16;
    CUfunction fn_fill_rand_f32;
    CUfunction fn_fill_rand_bf16;
    CUfunction fn_fill_rand_u32;
    /* Built-in PTX 7.0 vectorized 64-bit f32 elementwise, broadcast & mask kernels (S15) */
    CUmodule vec_mod;
    CUfunction fn_vec_add_f32;
    CUfunction fn_vec_sub_f32;
    CUfunction fn_vec_mul_f32;
    CUfunction fn_vec_div_f32;
    CUfunction fn_vec_max_f32; /* CR3-W2 */
    CUfunction fn_vec_bcast_f32;
    CUfunction fn_vec_exp_f32;
    CUfunction fn_vec_silu_f32;
    CUfunction fn_vec_rsqrt_f32;
    CUfunction fn_vec_tril_mask_f32;
    CUfunction fn_vec_copy_row_strided_f32;
    CUfunction fn_vec_copy_row_strided_u32_f32;
    CUfunction fn_vec_reduce_row_f32;
    CUfunction fn_vec_softmax_row_f32;
    /* Built-in PTX 7.0 fused RecSys + Optimizer kernels */
    CUmodule recsys_mod;
    CUfunction fn_tbe_fwd;
    CUfunction fn_tbe_fwd_d64;
    CUfunction fn_tbe_ht_clear;
    CUfunction fn_tbe_dedup_insert;
    CUfunction fn_tbe_dedup_lookup;
    CUfunction fn_tbe_zero_grads;
    CUfunction fn_tbe_zero_grads_d64;
    CUfunction fn_tbe_bwd_accum;
    /* ALIEN_ML_DETERMINISTIC TBE backward (fixed CSR-order row sums, S16). */
    CUfunction fn_tbe_dedup_insert_det;
    CUfunction fn_tbe_dedup_link_det;
    CUfunction fn_tbe_bwd_accum_det;
    CUfunction fn_tbe_adagrad_apply;
    CUfunction fn_tbe_adagrad_d64;
    CUfunction fn_interact_fwd;
    CUfunction fn_interact_bwd;
    CUfunction fn_bias_relu_fwd;
    CUfunction fn_relu_bias_bwd;
    CUfunction fn_bce_fwd_bwd;
    CUfunction fn_hinge_fwd_bwd;
    CUfunction fn_adam_advance;
    CUfunction fn_adam_step;
    CUfunction fn_copy_2d_to_3d;
    CUfunction fn_copy_3d_to_2d;
    CUfunction fn_copy_2d_slice;
    CUfunction fn_fill_u64;
    /* Built-in PTX 7.0 GPU plan op kernels (rt_cuda_plan_ops.h), lazy-loaded */
    CUmodule plan_ops_mod;
    CUfunction fn_plan_emb_bag;
    CUfunction fn_plan_emb_bag_bwd;
    CUfunction fn_plan_rwad_state;
    CUfunction fn_plan_rwad_param;
    CUfunction fn_plan_j2p;
    CUfunction fn_plan_p2j;
    CUfunction fn_plan_bucketize;
    CUfunction fn_plan_argsort;
    CUfunction fn_plan_unique_cons;
    /* CR2-W3 begin: built-in PTX 7.0 GPU plan RecSys kernels (RT_CUDA_PLAN_RECSYS_PTX), lazy-loaded */
    CUmodule plan_recsys_mod;
    CUmodule fp8_mod;
    CUfunction fn_fp8_qgemm, fn_fp8_lt_pack;
    CUfunction fn_pr_tbe_fwd;
    CUfunction fn_pr_tbe_insert;
    CUfunction fn_pr_tbe_assign;
    CUfunction fn_pr_tbe_accum;
    CUfunction fn_pr_tbe_adagrad;
    CUfunction fn_pr_tbe_qfwd;
    CUfunction fn_pr_interact_fwd;
    CUfunction fn_pr_interact_bwd;
    CUfunction fn_pr_interact_fwd_smem;
    CUfunction fn_pr_interact_bwd_smem;
    CUfunction fn_pr_gemm_epi;
    CUfunction fn_pr_p2j;
    CUfunction fn_pr_hstu_fwd;
    CUfunction fn_pr_hstu_dq;
    CUfunction fn_pr_hstu_dkv;
    /* CR2-W3 end */
    /* Built-in PTX 7.0 fused Transformer kernel pack (rt_cuda_xform_ops.h) */
    CUmodule xform_mod;
    CUfunction xform_fn[RT_XFORM_MAX_FNS];
    int xform_sm_count;
    /* SET_DETERMINISTIC embedding backward module (RT_CUDA_XFORM_DET_PTX), loaded on first deterministic use. */
    CUmodule xform_det_mod;
    CUfunction xform_det_fn;
    uint64_t xform_det_launches; /* deterministic XFORM_EMBED_BWD launches (INFO xform_det_embed_launches) */
    /* Built-in PTX FlashAttention kernels indexed by dtype, then head dimension. */
    struct {
        CUmodule mod, bwd_v2_mod;
        CUfunction fwd[2][3], decode[2][3], delta[2], dq[2][3], dkv[2][3];
        CUfunction bwd_v2_fn[2]; /* [0]=BHSD, [1]=BSHD D=128 BN=128/BM=64 staggered */
        uint64_t bwd_v2_launches;
        /* SET_DETERMINISTIC training backward module (RT_CUDA_FLASH_DET_PTX), loaded on first deterministic use. */
        CUmodule det_mod;
        CUfunction det_fn[RT_FLASH_DET_MAX_FNS];
        uint64_t det_launches; /* deterministic training backward launches (INFO flash_det_bwd_launches) */
    } flash;
    /* Split-K GQA decode module (additive, rt_cuda_flash_attn.h). */
    struct {
        CUmodule mod, gqa8_mod;
        CUfunction p1[2][3], p2[2][3]; /* [dim:d64/d128][g:g1/g2/g4] */
        CUfunction gqa8_p1, gqa8_p2;   /* TC m16n8k16 GQA-8 D=128 BF16 */
        CUfunction gqa16_p1;           /* TC m16n8k16 GQA-16 D=128 BF16 */
        uint64_t gqa16_launches;       /* counter of GQA-16 TC Split-K launches for INFO telemetry */
        int sm_count;                  /* cached CU_DEVICE_ATTRIBUTE_MULTIPROCESSOR_COUNT */
        CUdeviceptr scratch_O, scratch_M, scratch_S;
        size_t scratch_O_bytes, scratch_meta_bytes;
        bool used_in_cgraph;
        int8_t force_gqa8_tc; /* 0 = unqueried; else 1 | 2 (ALIEN_ML_FORCE_GQA8_TC=1) | 4 (ALIEN_ML_FA_GQA_DECODE=1 single-pass) */
    } splitk;
    /* Built-in PTX 7.0 Mixed-Precision (bf16/f16) RecSys v2 kernels */
    CUmodule recsys_v2_mod;
    CUfunction fn_v2_tbe_fwd_bf16_vec;
    CUfunction fn_v2_tbe_fwd_bf16_scalar;
    CUfunction fn_v2_tbe_fwd_f16_vec;
    CUfunction fn_v2_tbe_fwd_f16_scalar;
    CUfunction fn_v2_tbe_ht_clear;
    CUfunction fn_v2_tbe_dedup_insert;
    CUfunction fn_v2_tbe_dedup_lookup;
    CUfunction fn_v2_tbe_zero_grads;
    CUfunction fn_v2_tbe_zero_grads_v4;
    CUfunction fn_v2_tbe_bwd_accum_bf16;
    CUfunction fn_v2_tbe_adagrad_bf16;
    CUfunction fn_v2_tbe_adagrad_bf16_vec;
    CUfunction fn_v2_tbe_bwd_accum_f16;
    CUfunction fn_v2_tbe_adagrad_f16;
    CUfunction fn_v2_interact_fwd_bf16;
    CUfunction fn_v2_interact_bwd_bf16;
    CUfunction fn_v2_interact_bwd_bf16_smem;
    CUfunction fn_v2_bias_relu_fwd_bf16;
    CUfunction fn_v2_relu_bias_bwd_bf16;
    CUfunction fn_v2_bce_fwd_bwd_bf16;
    CUfunction fn_v2_adam_step_bf16;
    CUfunction fn_v2_copy_2d_to_3d_bf16;
    CUfunction fn_v2_copy_3d_to_2d_bf16;
    CUfunction fn_v2_copy_2d_slice_bf16;
    CUfunction fn_v2_copy_2d_slice_scaled_bf16;
    CUfunction fn_v2_unpack_sharded_bf16;
    /* Built-in PTX 7.0 multi-tensor optimizer engine (rt_cuda_optim.h) */
    CUmodule optim_mod;
    void *optim_ctx;
    void (*optim_ctx_free)(void *);
    /* Hopper sm_90a WGMMA+TMA engine (RtSm90WgmmaState*, rt_cuda_sm90a_wgmma.h) */
    void *sm90a_wgmma;
    void (*sm90a_wgmma_free)(void *, void *);
    bool sm90a_tried;
    CUmodule quant_mod;
    CUfunction quant_fn[8];
    /* PagedAttention decode + paged KV write state (RtPagedAttnState*, rt_cuda_paged_attn.h) */
    void *paged_attn;
    /* Quantized INT8/FP8 PagedAttention state (rt_cuda_kv_quant.h). */
    void *kv_quant;
    void (*kvq_lora_prior_teardown)(void *st);
    /* LoRA/QLoRA modules and stream-ordered eager scratch (rt_cuda_lora.h). */
    CUmodule lora_mod[2];
    CUfunction lora_fn[9];
    CUdeviceptr lora_scratch;
    size_t lora_scratch_bytes;
    CUevent lora_scratch_done;
    CUstream lora_scratch_stream;
    /* On-GPU sampling engine (rt_cuda_sampling.h): opaque ctx + teardown hook */
    void *sampling;
    void (*sampling_teardown)(void *st);
    CUmodule w4t_mod;
    CUfunction fn_w4t_pack, fn_w4t_gemv[3]; /* f16 fast, bf16 fast, general */
    /* W4T v2 layout (W4T_PACK_V2 / W4T_GEMV_V2; reads weight bytes once for all M rows). */
    CUmodule w4t_v2_mod;
    CUfunction fn_w4t_v2_pack, fn_w4t_v2_gemv[3];
    /* Native W8A8 SmoothQuant INT8 Tensor Core state (rt_cuda_w8a8.h): opaque ctx + teardown hook */
    void *w8a8;
    void (*w8a8_teardown)(void *st);
    /* Generic INT8 W8A16 / W8A8 quantized matmul state (rt_quant_matmul.h): opaque ctx + teardown hook */
    void *qm_state;
    void (*qm_teardown)(void *st);
    /* Production cuBLASLt FP8 GEMM engine (rt_cublaslt_fp8.h / rt_ffi_fp8_lt.h) */
    void *fp8_lt_state;
    void (*fp8_lt_teardown)(void *st);
    void (*fp8_lt_on_stream_free)(void *st, CUstream stream);
    /* Hardware 2:4 structured sparse tensor core engine (rt_cuda_sparse24.h) */
    void *sparse24;
    void (*sparse24_teardown)(void *st);
    /* Universal quantizer & calibrated pruning suite (rt_cuda_quant_suite.h) */
    void *qs_state;
    void (*qs_teardown)(void *st);
    /* RecSys quantized overarch fusion & fail-closed kernels (rt_cuda_recsys_quant.h) */
    void *rq_state;
    void (*rq_teardown)(void *st);
    /* Qwen3 QK-Norm & MoE serving kernels (rt_cuda_qwen3_moe.h) */
    CUmodule q3_mod;
    CUfunction q3_fn[18];
    /* Per-session fused argmax module (rt_cuda_llama3_argmax.h) */
    CUmodule l3am_mod;
    CUfunction l3am_shard, l3am_merge;
    bool l3am_tried;
    bool q3_wide_ok;  /* this session's chunk kernels accepted RT_Q3_WIDE_SMEM of dynamic shared memory */
    int q3_wide_mode; /* Q3_MOE_WIDE of this session: 0 = auto (default), 1 = on, 2 = off */
    /* BF16 Active-Expert MoE kernels (Q3_MOE_BF16_GATE_UP_SILU / Q3_MOE_BF16_DOWN_ACC) */
    CUmodule q3_bf16_mod;
    CUfunction q3_bf16_fn[2];
    /* Jagged FlashAttention-2 / HSTU state (RtJagState*, rt_cuda_jagged_attn.h) */
    void *jagged;
    void (*jagged_teardown)(void *st);
    /* Native AWQ & GPTQ W4A16 kernels (rt_cuda_awq_gptq.h) */
    CUmodule awq_mod;
    CUfunction awq_fn[16];
    /* Native NVFP4 (E2M1 + FP8-E4M3) kernels (rt_cuda_nvfp4.h) */
    CUmodule nvfp4_mod;
    CUfunction nvfp4_fn[64];
    CUstream nvfp4_aux_stream;
    CUevent nvfp4_deq_done[2];
    CUevent nvfp4_gemm_done[2];
    CUevent nvfp4_main_ready[2];
    bool nvfp4_deq_rec[2];
    bool nvfp4_gemm_rec[2];
    /* GPU constrained structured decoding (rt_cuda_grammar.h) */
    CUmodule grammar_mod;
    CUfunction grammar_fn[4];
    /* GPU RAG & Vector-Search ANN kernels (rt_cuda_ann.h) */
    CUmodule ann_mod;
    CUfunction ann_fn[20];
    /* Vision Foundation ViT kernels (rt_cuda_vision_vit.h) */
    CUmodule vitf_mod;
    CUfunction vitf_fn[32];
    /* Wave 7 HSTU Prefix & Multimodal RecSys kernels (rt_cuda_hstu_prefix.h) */
    CUmodule hstup_mod;
    CUfunction hstup_fn[32];
    /* Gated DeltaNet & Qwen3-Next hybrid serving kernels (rt_cuda_deltanet.h) */
    CUmodule dn_mod;
    CUfunction dn_fn[32];
    /* Mamba-2 SSD serving kernels (rt_cuda_mamba2.h) */
    CUmodule m2_mod;
    CUfunction m2_fn[16];
    /* Qwen3-VL multimodal Vision + MRoPE + DeepStack kernels (rt_cuda_vlm.h) */
    CUmodule vlm_mod;
    CUfunction vlm_fn[16];
    CUmodule vlm_flash_d80_mod;
    CUfunction vlm_flash_d80_fn;
    CUfunction vlm_flash_d80_bm128_fn;
    /* FLUX.1 MMDiT / VAE kernels + cuBLASLt plans (rt_cuda_flux.h) */
    void *flux;
    void (*flux_teardown)(void *st);
    /* Wan2.2 video DiT / causal 3D VAE kernels + cuBLASLt plans (rt_cuda_video_dit.h) */
    void *vdit;
    void (*vdit_teardown)(void *st);
    /* Wave 7 R2: per-session two-shot all-reduce block cap (0 = default 32; replaces process-global g_ts_cap). */
    unsigned ts_cap;
    /* Direct 1-D conv kernels (rt_cuda_conv1d_direct.h) */
    CUmodule c1d_mod;
    CUfunction c1d_fn[16];
    int c1d_max_smem;
    int c1d_sms;
    int c1d_force_tile;
    /* Fused MoE PTX and grouped expert state (rt_cuda_moe.h). */
    void *moe;
    /* 4-GPU LLM pretraining support verbs (rt_cuda_pretrain.h) */
    void *pretrain;
    void (*pretrain_teardown)(void *st);
    /* Fused DCNv2 / DIN / multi-task ranking kernels (rt_cuda_dcn_prod.h) */
    void *dcn_prod;
    void (*dcn_prod_teardown)(void *st);
    /* Batched dot-interaction BMM kernels (rt_cuda_interact_bmm.h) */
    void *interact_bmm;
    void (*interact_bmm_teardown)(void *st);
    /* Fused RL post-training (DPO/GRPO) & batched W4 decode kernels (rt_cuda_rl.h) */
    void *rl_ctx;
    void (*rl_teardown)(void *st);
    /* Serving PTX modules have the same lifetime as the session's CUDA graphs. */
    CUmodule l3_mod, sv_mod;
    CUfunction l3_fn[16], sv_fn[13];
    bool sv_force_l3;
    void (*serve_prior_teardown)(void *st);
    /* Fused ViT-B/16 kernel pack (rt_cuda_vit_fused.h), unloaded by a chained late teardown. */
    CUmodule vit_mod;
    CUfunction vit_fn[RT_VIT_MAX_FNS];
    void (*vit_prior_teardown)(void *st);
    void *vit_gemm; /* VIT_GEMM tuned cuBLASLt descriptor cache (rt_cuda_vit_fused.h) */
    /* CR5-W1: block-tiled column reduction kernels (rt_cuda_colred.h RT_COLRED_FN_*). */
    CUmodule colred_mod;
    CUfunction fn_colred[5]; /* RT_COLRED_NFN */
    /* Skinny-M GEMM, two-pass argmax and FP32 prefill plans (rt_cuda_skinny_gemm.h) + teardown link. */
    void *skinny;
    void (*skinny_prior_teardown)(void *st);
} CudaApi;

typedef struct {
    size_t alloc_bytes;
    CUdeviceptr dev_ptr;
    uint64_t free_epoch;
} CudaPoolEntry;

/* CR11-W5: every device block rt_cuda_alloc_dev hands out while a plan's own CUDA Graph capture is
 * open, so zero-copy pointer patching can prove a captured output buffer had exactly one owner. */
typedef struct {
    CUdeviceptr *ptrs;
    size_t *bytes;
    int n, cap;
    bool active, overflow;
} RtCgAllocLog;

#define RT_MAX_CGRAPHS 258

typedef struct {
    uint64_t first, last;
} RtGraphUses;

typedef struct {
    bool in_use;
    bool failed_capture;
    bool engine_owned;
    uint64_t last_run;
    CUstream sampling_stream; /* Captured sampling nodes use stream-local scratch. */
    int id; /* monotonic session-local graph id = serial * RT_MAX_CGRAPHS + slot */
    CUgraphExec exec;
    /* Scratch VRAM buffers owned by this graph while live, returned to cu_pool on CGRAPH_FREE */
    int n_pinned_pool;
    int cap_pinned_pool;
    CudaPoolEntry *pinned_pool;
    /* Device blocks handed out during this graph's capture: freeing one while the graph
     * lives parks it in pinned_pool rather than cu_pool, so replays never alias it. */
    int n_owned;
    int cap_owned;
    CUdeviceptr *owned;
    /* Slot generations referenced by captured FlashAttention nodes. */
    uint64_t *flash_handles;
    size_t n_flash_handles, flash_handle_capacity;
    /* Snapshot of live external handles at CGRAPH_END (for #168 stale-handle guard). */
    uint64_t *ref_handles;
    int n_ref_handles;
    int ref_active_handles;
    uint64_t ref_allocations;
    uint64_t cap_seq; /* capture order: later graphs may reference blocks owned by earlier ones */
    /* Non-overlapping engine workspaces pinned for the lifetime of this graph. */
    CudaPoolEntry kv_quant_ws, lora_ws;
    /* Captured lazy embedding history pushes for fail-closed overflow checks on replay. */
    uint64_t emb_hist_handle, emb_tstate_handle;
    int emb_hist_cap, emb_hist_pushes;
} RtCudaGraph;

#define RT_MAX_EMB_HIST 16
typedef struct {
    bool in_use;
    uint64_t hist_handle;
    uint64_t tstate_handle;
    int max_hist;
    int rel_steps;
} RtEmbHistSlot;

typedef struct {
    void *dl_handle;
    bool loaded;
    cublasHandle_t handle;
    cublasStatus_t (*cublasCreate_v2)(cublasHandle_t *);
    cublasStatus_t (*cublasDestroy_v2)(cublasHandle_t);
    cublasStatus_t (*cublasSetStream_v2)(cublasHandle_t, CUstream);
    cublasStatus_t (*cublasSetMathMode)(cublasHandle_t, cublasMath_t);
    cublasStatus_t (*cublasSgemm_v2)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                      int, int, int,
                                      const float *,
                                      const float *, int,
                                      const float *, int,
                                      const float *,
                                      float *, int);
    cublasStatus_t (*cublasDgemm_v2)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                      int, int, int,
                                      const double *,
                                      const double *, int,
                                      const double *, int,
                                      const double *,
                                      double *, int);
    cublasStatus_t (*cublasSgemmStridedBatched)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                                int, int, int,
                                                const float *,
                                                const float *, int, long long int,
                                                const float *, int, long long int,
                                                const float *,
                                                float *, int, long long int,
                                                int);
    cublasStatus_t (*cublasDgemmStridedBatched)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                                int, int, int,
                                                const double *,
                                                const double *, int, long long int,
                                                const double *, int, long long int,
                                                const double *,
                                                double *, int, long long int,
                                                int);
    cublasStatus_t (*cublasGemmEx)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                   int, int, int,
                                   const void *,
                                   const void *, cudaDataType_t, int,
                                   const void *, cudaDataType_t, int,
                                   const void *,
                                   void *, cudaDataType_t, int,
                                   cublasComputeType_t, cublasGemmAlgo_t);
    cublasStatus_t (*cublasGemmStridedBatchedEx)(cublasHandle_t, cublasOperation_t, cublasOperation_t,
                                                 int, int, int,
                                                 const void *,
                                                 const void *, cudaDataType_t, int, long long int,
                                                 const void *, cudaDataType_t, int, long long int,
                                                 const void *,
                                                 void *, cudaDataType_t, int, long long int,
                                                 int,
                                                 cublasComputeType_t, cublasGemmAlgo_t);
    /* Optional (cuBLAS >= 11): persistent device workspace so cuBLAS never allocates inside
     * CUDA Graph capture. cublasSetStream resets it, so it is re-attached after every switch. */
    cublasStatus_t (*cublasSetWorkspace_v2)(cublasHandle_t, void *, size_t);
    /* One workspace per stream the handle has been bound to (work on different streams may run
     * concurrently, so they must not share scratch). Allocated outside capture only. */
    struct { CUstream stream; CUdeviceptr ptr; } ws[RT_CUBLAS_MAX_WORKSPACES];
    int n_ws;
} CublasApi;

typedef struct {
    int64_t num_blocks;
    int64_t n_kv_heads;
    int64_t block_size;
    int64_t head_dim;
} KvPoolMeta;

/* Lifetime record of a slot buffer exported zero-copy as DLPack (alien_ml_rt.c). */
struct RtDlPin;

typedef struct {
    bool in_use;
    int next_free;    /* recycled slot link, valid only when !in_use */
    uint64_t gen;
    int epoch;
    RtDtype dtype;
    int64_t numel;
    size_t nbytes;
    size_t alloc_bytes;
    bool is_cuda;
    bool is_kv_pool;
    bool is_vocab;
    /* CR1-W3 begin */
    bool arena_owned;
    /* CR1-W3 end */
    bool is_mmap;
    bool mmap_writable;
    KvPoolMeta kv_meta;
    void *host_ptr;
    CUdeviceptr dev_ptr;
    bool is_metal;         /* host_ptr is the CPU view of a shared MTLBuffer (rt_metal_dispatch.h) */
    uint64_t metal_handle;
    bool is_external;      /* caller-owned device/host buffer (rt_dlpack.h): never freed to pools */
    void (*ext_free_fn)(void *);
    void *ext_free_ctx;
    /* Non-NULL once the buffer was exported as DLPack: while its dlpack_exports count is non-zero,
     * rt_free_slot_idx detaches the buffer instead of recycling it. NULL whenever the slot is free. */
    struct RtDlPin *dl_pin;
    /* Compute epoch at which this CUDA slot was last referenced by a GPU op or recycled from cu_pool. */
    uint64_t last_use_epoch;
    /* Non-zero once a non-accum FlashAttention backward wrote delta into this slot (1=BHSD, 2=BSHD).
     * Records dtype, shape (B, Hq, Sq) and (O, dO) pointers so accum/bshd_accum rejects cross-layout/shape reuse. */
    uint8_t flash_delta_ready;
    RtDtype flash_delta_dtype;
    int flash_delta_b;
    int flash_delta_hq;
    int flash_delta_sq;
    uint64_t flash_delta_o_ptr;
    uint64_t flash_delta_do_ptr;
    uint64_t flash_delta_self_ptr; /* this slot's own dev_ptr when delta was written (a rebind invalidates it) */
} RtSlot;

typedef struct {
    bool in_use;
    uint64_t id;
    char name[64];
    char path[PATH_MAX];
    size_t nbytes;
} RtBlob;

typedef struct {
    int ro_idx;
    int mut_idx;
} RtAlias;

typedef struct {
    bool in_use;
    int id;
    bool is_ptx;
    char name[128];
    char code_sha[65];
    uint32_t bx, by, bz;
    uint32_t smem_bytes;
    int naliases;
    RtAlias aliases[RT_MAX_ALIASES];
    void *dl_handle;
    AlienKernelFn cpu_fn;
    AlienKernelGridFn cpu_grid_fn;
    CUmodule cu_mod;
    CUfunction cu_fn;
    uint32_t static_smem_bytes;
    uint32_t configured_max_dyn_smem;
    /* CR5-W1: nonzero when this PTX kernel is a generated axis-sum kernel that
     * rt_kernel_launch reroutes to the block-tiled column reduction (rt_cuda_colred.h). */
    uint8_t colred;
    /* Launch ABI arity, or -1 when unknown: the C11 kernel's exported
     * alien_kernel_nparams (one AlienArg per parameter), or the number of
     * .param entries of the PTX .entry (two per slice, plus the checked-mode
     * error flag). Launches with a different count are refused, since the
     * kernel (or the driver) would otherwise read arguments that were never
     * supplied. */
    int cpu_nargs;
    int ptx_nparams;
} RtKernel;

typedef struct RtCompiledPlan RtCompiledPlan;

#define RT_PLAN_MMAP_MAX_IO_WORDS 64 /* one bit per input up to RT_PLAN_MAX_IO */
#define RT_PLAN_MMAP_EXT_INLINE 8

typedef struct {
    int plan_id;
    int n_ext_handles; /* -1 => >RT_PLAN_MMAP_EXT_INLINE external handles (fallback scan) */
    bool has_non_tbe_in;
    uint64_t ext_handles[RT_PLAN_MMAP_EXT_INLINE];
    uint64_t non_tbe_in_mask[RT_PLAN_MMAP_MAX_IO_WORDS];
} RtPlanMmapCache;

typedef struct {
    void (*fn)(void *);
    void *ctx;
} RtExtDefer;

typedef struct {
    bool is_cuda;
    bool is_metal;              /* --device metal session (rt_metal_dispatch.h) */
    struct RtMetalCtx *metal;
#ifdef ALIEN_ML_WITH_VULKAN
    struct RtVulkanCtx *vulkan; /* synchronous scratch backend; slots stay host-owned */
    bool vulkan_auto;           /* generic operations retain their CPU fallback */
#endif
    bool poisoned;
    /* ALIEN_ML_DETERMINISTIC=1 or SET_DETERMINISTIC 1: fixed-order (atomic-free) TBE backward and
     * bias-grad reductions, so identical CUDA Graph replays are bitwise identical. */
    bool deterministic;
    bool tf32;                  /* ALIEN_ML_TF32=1 or SET_TF32 1 */
    int plan_cgraph_mode;       /* 0 = env default, 1 = SET_PLAN_CGRAPH 1, -1 = SET_PLAN_CGRAPH 0 */
    /* CR2-W3: set while handle_plan_run's pre-capture warm-up pass runs. Ops that mutate
     * caller-visible state (in-place TBE backward) then only reserve their buffers, so the
     * capture run applies each update exactly once (in the first graph launch). */
    bool plan_warmup_dry;
    /* CR2-W3: set while handle_plan_run's own auto-capture is open (cu.is_capturing without it
     * means a caller's CGRAPH_BEGIN capture). */
    bool plan_own_capture;
    int epoch_depth;
    int active_handles;
    int active_mmap_handles;
    int free_slot_head;  /* 0 when the recycled slot list is empty */
    int last_new_slot;   /* slot 0 is reserved and the table starts zeroed */
    int active_blobs;
    size_t active_bytes;
    size_t peak_bytes;
    uint64_t next_blob_id;
    uint64_t handle_seed;
    int next_kernel_id;
    char session_dir[PATH_MAX];
    char sock_path[PATH_MAX];
    char cache_dir[PATH_MAX];
    int dir_fd;
    int lock_fd;
    CudaApi cu;
    CublasApi cublas;
    struct RtCublasLt *cublaslt;
    int device_id;
    int device_count;
    char device_name[128];
    char sm_arch[16];
    CudaPoolEntry cu_pool[RT_MAX_POOL];
    int cu_pool_len;
    size_t cu_pool_bytes;
    /* CR11-W5: cap on idle cu_pool bytes (0 = unbounded; ALIEN_ML_CU_POOL_MAX_MB, CU_POOL_CAP or
     * rt_ctx_set_pool_cap_mb) and reclaim telemetry: trims run, bytes and blocks they freed, and
     * out-of-memory flushes of the whole pool before an allocation retry. */
    size_t cu_pool_cap_bytes;
    uint64_t cu_pool_trims;
    uint64_t cu_pool_trimmed_bytes;
    uint64_t cu_pool_evictions;
    uint64_t cu_pool_oom_flushes;
    /* Frees left before cap enforcement retries after a failed stream join (a busy comm stream). */
    int cu_pool_cap_backoff;
    /* Joins every stream and pending replay before pooled blocks go back to the driver (set by
     * rt_cuda_init to rt_cu_pool_join; NULL leaves rt_cuda_retry_oom without a flush). */
    bool (*cu_pool_join_fn)(void *st);
    RtCgAllocLog cg_alloc_log;
    /* CR11-W5: session totals of zero-copy CUDA Graph pointer patching (rt_cuda_cg_patch.h). */
    uint64_t cg_patch_hits;
    uint64_t cg_patch_fallbacks;
    uint64_t cg_d2d_bytes_saved;
    uint64_t cg_patch_node_sets;
    uint64_t cg_patch_plans;
    uint64_t cg_patch_rejects;
    /* External-input guard: a block allocated before CGRAPH_BEGIN and FREEd mid-capture is
     * parked here (not in cu_pool, where a later capture-time allocation could alias memory
     * the captured work reads on every replay) and drained right after the capture ends. */
    CudaPoolEntry deferred_frees[RT_MAX_DEFERRED_FREES];
    int n_deferred_frees;
    void *host_pool[RT_HOST_POOL_BUCKETS][RT_HOST_BUCKET_CAP];
    unsigned int host_bucket_len[RT_HOST_POOL_BUCKETS];
    int host_pool_len;
    size_t host_pool_bytes;
    uint64_t cuda_allocs;
    uint64_t cuda_reuses;
    uint64_t cuda_launches;
    uint64_t cuda_syncs;
    uint64_t cublas_calls;
    uint64_t lt_tune_scratch_allocs;
    uint8_t lt_no_stall_cache_state;      /* 0 = uncached, 1 = off, 2 = on */
    unsigned int lt_tune_min_hits_cached; /* 0 = uncached, >= 1 = cached ALIEN_ML_LT_TUNE_MIN_HITS */
    double last_batch_ms;
    RtPool pool;
    RtSlot slots[RT_MAX_SLOTS];
    RtBlob blobs[RT_MAX_BLOBS];
    RtKernel kernels[RT_MAX_KERNELS];
    RtCudaGraph cgraphs[RT_MAX_CGRAPHS];
    RtCompiledPlan *plans[RT_MAX_PLANS];
    RtPlanMmapCache plan_mmap[RT_MAX_PLANS];
    void *streams_state;
    struct HtState *hybrid_tbe_state;
    struct RtCudaProfile *profile;
    bool prof_enabled;
    void *mxfp4_state; /* RtMxfp4State* (rt_cuda_mxfp4.h): native MXFP4 + sink-attn + MoE module */
    void *fp4_lt_state; /* RtFp4LtState* (rt_cublaslt_fp4.h): Blackwell hardware FP4 cuBLASLt + GEMV */
    void (*fp4_lt_teardown)(void *);
    void *flash_b128_state; /* RtFlashB128State* (rt_cuda_flash_b128.h): Br=128 BF16 + FP8 FlashAttn */
    void (*flash_b128_teardown)(void *);
    uint64_t cgraph_clock;
    struct RtLlama3Model *llama3_aux; /* W7: parked second engine (LLAMA3_AUX_SWAP), e.g. the lender of a share twin */
    /* Per-context Elastic Giant-TBE state (RtEtbeState*, rt_cuda_elastic_tbe.h): module, scratch, gather
     * buffer and delta-checkpoint writer, freed by rt_etbe_shutdown when this context closes. */
    void *etbe_state;
    int ext_multi_depth;
    void *jba_state; /* Tensor Core jagged attention/BMM state. */
    /* POSIX shared-memory SPSC RPC ring state */
    void *shm_base;
    size_t shm_size;
    uint32_t shm_req_off;
    uint32_t shm_req_cap;
    uint32_t shm_resp_off;
    uint32_t shm_resp_cap;
    uint32_t shm_last_req_seq;
    bool shm_active;
    bool shm_detach_requested;
    bool shm_resp_capture;
    bool shm_resp_overflow;
    size_t shm_resp_pos;
    char shm_path[PATH_MAX];

    /* Generation counter tagging plan ids, so a stale or double-freed id never
     * names a plan created later in the same table slot. */
    uint32_t plan_seq;
    /* CR1-W2 begin */
    void *tbe_scratch;
    /* CR1-W2 end */
    void *qgemm_scratch;
    void *qd_scratch;      /* rt_qdecode.h activation scratch, freed in rt_cleanup_all */
    size_t qd_scratch_cap;
    void *hstu_scratch;
    int hstu_scratch_cap;
    /* CR1-W3 begin */
    void *arena_bind_ptr;
    size_t arena_bind_nbytes;
    int arena_live_slots;
    uint64_t host_allocs;
    uint64_t arena_slot_reuses;
    size_t arena_total_bytes;
    /* CR1-W3 end */
    /* In-process library session (libalien_ml_rt.so): handle_line refuses every SHM_* verb, since the
     * SHM capture fields point at the caller's response buffer rather than a ring. */
    bool is_inproc;
    /* CUDA buffers of freed slots that DLPack exports still reference, released through the normal
     * device free path once their last export is gone (alien_ml_rt.c). */
    struct RtDlPin *dl_zombies;
    struct RtLlama3Model *llama3_model;
    /* CR5-W1: plan-owned partial-sum scratch lent to the next rerouted column reduction
     * (0 = none: eager work uses the session buffer below, a caller's CGRAPH capture borrows a
     * pooled block that CGRAPH_END pins), plus the number of rerouted launches this session. */
    CUdeviceptr colred_ws;
    size_t colred_ws_bytes;
    uint64_t colred_launches;
    /* CR5-W1: session-owned partial buffer of eager (uncaptured) reductions without plan scratch.
     * Never pooled; colred_ev, recorded after each use on colred_ev_stream, orders a later use on
     * another stream (or a regrowth) behind the last writer without a stream sync. */
    CUdeviceptr colred_eager_ws;
    size_t colred_eager_bytes;
    size_t colred_eager_alloc;
    CUevent colred_ev;
    CUstream colred_ev_stream;
    CUstream dlpack_saved_stream;
    bool dlpack_stream_active;
    CUevent dlpack_pool_ev;
    CUstream dlpack_pool_stream;
    bool dlpack_pool_ev_pending;
    CUstream dlpack_eager_stream;
    bool dlpack_eager_active;
    CUdeviceptr dlpack_out_target_ptr;
    size_t dlpack_out_target_bytes;
    RtDtype dlpack_out_target_dtype;
    bool dlpack_out_target_armed;
    RtExtDefer *ext_defers;
    int n_ext_defers;
    int cap_ext_defers;
    bool colred_ev_pending;
    /* CR5-W1: nonzero only while PLAN_RUN parks its pre-capture warm-up outputs in cu_pool: the
     * pool limit that admits every one of them (<= RT_MAX_POOL). Trimmed back after the run. */
    int plan_pool_limit;
    /* CR8-W2: compute-stream epoch tracking for zero-race H2D overlap and small-upload sync contract. */
    uint64_t comp_epoch;
    /* Set by rt_plan_async_mark; cleared once a full scan/join proves no plan has an unjoined async replay. */
    bool plan_async_maybe;
    uint64_t comp_completed_epoch;
    uint64_t comp_any_slot_epoch;
    uint64_t last_alloc_free_epoch;
    /* Set by the first stream feature other than the bulk copy streams (rt_streams_ensure): client work may
     * then run on streams the epochs above do not track, so small bulk uploads join and the overlap lanes
     * stand down. */
    bool has_user_streams;
    /* Authoritative host-side lazy embedding history step trackers (keyed by full 64-bit handle). */
    RtEmbHistSlot emb_hist[RT_MAX_EMB_HIST];
} RtState;

/* Finds (or allocates when create=true) the lazy embedding history tracker for hist_h. */
static inline RtEmbHistSlot *rt_emb_hist_find(RtState *st, uint64_t hist_h, bool create) {
    if (!st || !hist_h) return NULL;
    RtEmbHistSlot *empty = NULL;
    for (int i = 0; i < RT_MAX_EMB_HIST; ++i) {
        RtEmbHistSlot *e = &st->emb_hist[i];
        if (e->in_use && e->hist_handle == hist_h) return e;
        if (!e->in_use && !empty) empty = e;
    }
    if (!create || !empty) return NULL;
    empty->in_use = true;
    empty->hist_handle = hist_h;
    empty->tstate_handle = 0;
    empty->max_hist = 0;
    empty->rel_steps = 0;
    return empty;
}

/* Resets (or removes on handle free) any lazy embedding history tracker referencing handle h. */
static inline void rt_emb_hist_reset_handle(RtState *st, uint64_t h, bool remove) {
    if (!st || !h) return;
    for (int i = 0; i < RT_MAX_EMB_HIST; ++i) {
        RtEmbHistSlot *e = &st->emb_hist[i];
        if (!e->in_use) continue;
        if (e->hist_handle != h && e->tstate_handle != h) continue;
        if (remove) {
            e->in_use = false;
            e->hist_handle = 0;
            e->tstate_handle = 0;
            e->max_hist = 0;
            e->rel_steps = 0;
        } else {
            e->rel_steps = 0;
        }
    }
}

/* CR5-W1: how many freed device blocks cu_pool may park right now (see RT_POOL_EAGER_MAX). */
static inline int rt_cu_pool_limit(const RtState *st) {
    return st->plan_pool_limit > 0 ? st->plan_pool_limit : RT_POOL_EAGER_MAX;
}

static inline size_t rt_dtype_size(RtDtype dt) {
    switch (dt) {
        case DT_F32: case DT_I32: case DT_U32: return 4;
        case DT_F64: case DT_I64: case DT_U64: return 8;
        case DT_F16: case DT_BF16: return 2;
        case DT_BOOL: case DT_U8: return 1;
        default: return 0;
    }
}

static inline bool rt_parse_dtype(const char *s, RtDtype *out) {
    if (strcmp(s, "f32") == 0) { *out = DT_F32; return true; }
    if (strcmp(s, "f64") == 0) { *out = DT_F64; return true; }
    if (strcmp(s, "i32") == 0) { *out = DT_I32; return true; }
    if (strcmp(s, "u32") == 0) { *out = DT_U32; return true; }
    if (strcmp(s, "i64") == 0) { *out = DT_I64; return true; }
    if (strcmp(s, "u64") == 0) { *out = DT_U64; return true; }
    if (strcmp(s, "bool") == 0) { *out = DT_BOOL; return true; }
    if (strcmp(s, "f16") == 0) { *out = DT_F16; return true; }
    if (strcmp(s, "bf16") == 0) { *out = DT_BF16; return true; }
    if (strcmp(s, "u8") == 0) { *out = DT_U8; return true; }
    return false;
}

/* Hook registered by rt_nccl_p2p.h when per-PG NCCL comm streams are active; NULL in standalone
 * rt_common.h builds so -Werror never sees an undefined static forward declaration. */
typedef bool (*RtDistSyncCommFn)(RtState *st, bool abort_on_timeout, bool only_waited,
                                 char *errcode, char *errbuf, size_t errsz);
RT_MAYBE_UNUSED static RtDistSyncCommFn g_rt_dist_sync_comm_fn = NULL;

/* Queries active CUDA stream capture state: 0 = not capturing, 1 = capturing, -1 = driver query fault.
 * Maps CUDA_ERROR_STREAM_CAPTURE_IMPLICIT (906) to capturing (1) so legacy stream 0 is not poisoned. */
static inline int rt_cuda_capture_state(const RtState *st) {
    if (!st || !st->is_cuda) return 0;
    if (st->cu.is_capturing) return 1;
    if (st->cu.cuStreamIsCapturing) {
        int cap_status = 0;
        CUresult cr = st->cu.cuStreamIsCapturing(st->cu.stream, &cap_status);
        if (cr == (CUresult)906) return 1; /* CUDA_ERROR_STREAM_CAPTURE_IMPLICIT */
        if (cr != CUDA_SUCCESS) return -1;
        if (cap_status != 0) return 1;
    }
    return 0;
}

/* Returns true iff st's active CUDA stream is confirmed capturing (runtime-owned OR caller-owned). */
static inline bool rt_cuda_any_capturing(const RtState *st) {
    return rt_cuda_capture_state(st) > 0;
}

/* A failed synchronization may leave queued writes or a faulted CUDA context.
 * Do not let a later RPC continue using those allocations. */
static inline CUresult rt_cuda_sync(RtState *st) {
    /* Synchronizing a capturing stream is illegal and would invalidate the capture: report
     * it as a recoverable error (the failing RPC aborts the capture) instead of poisoning.
     * A sticky asynchronous CUDA fault reported by cuStreamIsCapturing MUST poison the session. */
    int cap_st = rt_cuda_capture_state(st);
    if (cap_st > 0) return CUDA_ERROR_STREAM_CAPTURE_UNSUPPORTED;
    if (cap_st < 0) {
        st->poisoned = true;
        return (CUresult)999; /* CUDA_ERROR_UNKNOWN */
    }
    /* Only drain per-PG NCCL comm streams that st->cu.stream actually depends on (via
     * DIST_COMM_WAIT or sync-op ordering). Unrelated tensor downloads/ops skip this
     * completely so they never block on or abort healthy in-flight collectives. */
    if (g_rt_dist_sync_comm_fn && !g_rt_dist_sync_comm_fn(st, true, true, NULL, NULL, 0)) {
        return (CUresult)999; /* CUDA_ERROR_UNKNOWN */
    }
    CUresult r = st->cu.cuStreamSynchronize(st->cu.stream);
    if (r == CUDA_SUCCESS) {
        st->cuda_syncs++;
        if (!st->has_user_streams) {
            uint64_t ep = st->comp_epoch ? st->comp_epoch : 1u;
            if (ep > st->comp_completed_epoch) st->comp_completed_epoch = ep;
            st->comp_epoch = ep + 1u;
        }
    } else st->poisoned = true;
    return r;
}

static inline CUresult rt_cu_htod(RtState *st, CUdeviceptr dst, const void *src, size_t n) {
    return st->cu.cuMemcpyHtoD_v2(dst, src, n);
}
static inline CUresult rt_cu_dtoh(RtState *st, void *dst, CUdeviceptr src, size_t n) {
    return st->cu.cuMemcpyDtoH_v2(dst, src, n);
}
static inline CUresult rt_cu_dtod(RtState *st, CUdeviceptr dst, CUdeviceptr src, size_t n) {
    return st->cu.cuMemcpyDtoD_v2(dst, src, n);
}

static inline const char *rt_cuda_sync_errcode(const RtState *st, CUresult r) {
    (void)r;
    return st->poisoned ? "ERR_SESSION_POISONED" : "ERR_CUDA";
}

static inline CUresult rt_cuda_free_quiesced(RtState *st, CUdeviceptr p) {
    return st->cu.cuMemFree_v2(p);
}

static inline CUresult rt_cuda_sync_quiesced(RtState *st) {
    return rt_cuda_sync(st);
}

static inline void rt_cgraph_note_use(RtState *st, RtGraphUses *u) {
    if (!st || !u || !st->cu.is_capturing) return;
    int gid = st->cu.capturing_gid;
    if (gid <= 0 || gid >= RT_MAX_CGRAPHS) return;
    uint64_t seq = st->cgraphs[gid].cap_seq;
    if (!seq) return;
    if (!u->first || seq < u->first) u->first = seq;
    if (seq > u->last) u->last = seq;
}

static inline bool rt_cgraph_uses_live(const RtState *st, RtGraphUses u) {
    if (!st || !u.first) return false;
    for (int i = 1; i < RT_MAX_CGRAPHS; ++i) {
        const RtCudaGraph *cg = &st->cgraphs[i];
        if (cg->in_use && cg->cap_seq >= u.first && cg->cap_seq <= u.last) return true;
    }
    return false;
}

#define RT_CUDA_ERROR_OUT_OF_MEMORY 2

RT_MAYBE_UNUSED static const RtSlot *g_rt_l3_sem_slot;
RT_MAYBE_UNUSED static bool g_rt_l3_sem_dirty = true;

static inline bool rt_dlpack_pool_sync(RtState *st) {
    if (!st->is_cuda || !st->cu.loaded) return true;
    if (st->dlpack_eager_active && st->cu.cuStreamSynchronize) {
        if (st->cu.cuStreamSynchronize(st->dlpack_eager_stream) != CUDA_SUCCESS) {
            st->poisoned = true;
            return false;
        }
        st->cuda_syncs++;
    }
    if (st->dlpack_pool_ev_pending && st->dlpack_pool_ev && st->cu.cuEventSynchronize) {
        if (st->cu.cuEventSynchronize(st->dlpack_pool_ev) != CUDA_SUCCESS) {
            st->poisoned = true;
            return false;
        }
        st->cuda_syncs++;
        st->dlpack_pool_ev_pending = false;
    }
    return true;
}

/* Orders stream after any pending DLPack pool event: uses zero-host-stall cuStreamWaitEvent on the
 * same-stream path (guarding against ABA CUstream handle pointer reuse after cuStreamDestroy), or
 * syncs the host when switching streams or when cuStreamWaitEvent is unavailable/fails. */
static inline bool rt_dlpack_pool_wait_stream(RtState *st, CUstream stream) {
    if (!st->is_cuda || !st->cu.loaded || st->cu.is_capturing || !st->dlpack_pool_ev_pending) return true;
    if (st->dlpack_pool_stream != stream) {
        return rt_dlpack_pool_sync(st);
    }
    if (st->dlpack_pool_ev && st->cu.cuStreamWaitEvent) {
        if (st->cu.cuStreamWaitEvent(stream, st->dlpack_pool_ev, 0u) == CUDA_SUCCESS) {
            return true;
        }
    }
    return rt_dlpack_pool_sync(st);
}

static inline CUresult rt_cuda_retry_oom(RtState *st, CUdeviceptr *p, size_t alloc, CUresult r) {
    if (r != RT_CUDA_ERROR_OUT_OF_MEMORY || st->cu.is_capturing || st->cu_pool_len == 0) return r;
    /* CR11-W5: a pooled block may still be read by queued work on any stream: join first. */
    if (st->poisoned || !rt_dlpack_pool_sync(st)) return r;
    if (!st->cu_pool_join_fn || !st->cu_pool_join_fn(st)) return r;
    for (int i = 0; i < st->cu_pool_len; ++i) {
        if (st->cu_pool[i].dev_ptr) (void)st->cu.cuMemFree_v2(st->cu_pool[i].dev_ptr);
    }
    st->cu_pool_oom_flushes++; /* CR11-W5 */
    st->cu_pool_trimmed_bytes += st->cu_pool_bytes;
    st->cu_pool_evictions += (uint64_t)st->cu_pool_len;
    st->cu_pool_len = 0;
    st->cu_pool_bytes = 0;
    return st->cu.cuMemAlloc_v2(p, alloc);
}

static inline uint64_t rt_fast_now_ns(void) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (uint64_t)now.tv_sec * UINT64_C(1000000000) + (uint64_t)now.tv_nsec;
}

static inline uint64_t rt_advance_gen(uint64_t gen) {
    gen = (gen + 1) & RT_HANDLE_GEN_MASK;
    return gen == 0 ? 1 : gen;
}

static inline uint64_t rt_make_handle(int slot, uint64_t gen) {
    return (gen << RT_HANDLE_SLOT_BITS) | (uint64_t)slot;
}

/* Reconstructs the live opaque handle for an RtSlot pointer belonging to st->slots. */
static inline uint64_t rt_slot_handle(const RtState *st, const RtSlot *s) {
    if (!st || !s) return 0;
    int64_t idx = (int64_t)(s - st->slots);
    if (idx <= 0 || idx >= RT_MAX_SLOTS) return 0;
    return rt_make_handle((int)idx, s->gen);
}

static inline int rt_handle_slot(uint64_t h) {
    return (int)(h & (RT_MAX_SLOTS - 1));
}

static inline uint64_t rt_handle_gen(uint64_t h) {
    return h >> RT_HANDLE_SLOT_BITS;
}

static inline RtSlot *rt_lookup_handle_peek(RtState *st, uint64_t h) {
    int slot = rt_handle_slot(h);
    uint64_t gen = rt_handle_gen(h);
    if (slot <= 0 || slot >= RT_MAX_SLOTS || gen == 0) return NULL;
    RtSlot *s = &st->slots[slot];
    if (!s->in_use || s->gen != gen) return NULL;
    return s;
}

static inline RtSlot *rt_lookup_handle_raw(RtState *st, uint64_t h) {
    return rt_lookup_handle_peek(st, h);
}

static inline RtSlot *rt_lookup_handle(RtState *st, uint64_t h) {
    RtSlot *s = rt_lookup_handle_raw(st, h);
    if (s && s->is_cuda) s->last_use_epoch = st->comp_epoch ? st->comp_epoch : 1u;
    return s;
}

/* Protocol integers are ASCII digits, without locale, separators, or a '+'. */
static inline bool rt_parse_u64(const char *s, uint64_t *out) {
    if (!s || *s < '0' || *s > '9') return false;
    uint64_t v = 0;
    do {
        unsigned int d = (unsigned char)*s - (unsigned int)'0';
        if (d > 9 || v > UINT64_MAX / 10u ||
            (v == UINT64_MAX / 10u && d > UINT64_MAX % 10u)) return false;
        v = v * 10u + d;
    } while (*++s);
    *out = v;
    return true;
}

/* The negative limit admits one more magnitude; avoid negating INT64_MIN. */
static inline bool rt_parse_i64(const char *s, int64_t *out) {
    if (!s) return false;
    bool neg = *s == '-';
    uint64_t v;
    if (!rt_parse_u64(s + neg, &v)) return false;
    uint64_t limit = (uint64_t)INT64_MAX + (uint64_t)neg;
    if (v > limit) return false;
    *out = v > INT64_MAX ? INT64_MIN : (neg ? -(int64_t)v : (int64_t)v);
    return true;
}

static inline bool rt_parse_int(const char *s, int *out) {
    int64_t n;
    if (!rt_parse_i64(s, &n) || n < INT_MIN || n > INT_MAX) return false;
    *out = (int)n;
    return true;
}

static inline bool rt_parse_f64_str(const char *s, double *out) {
    if (!s || !s[0] || isspace((unsigned char)s[0])) return false;
    char *end = NULL;
    errno = 0;
    double v = strtod(s, &end);
    if (!end || *end != '\0' || !isfinite(v)) return false;
    *out = v;
    return true;
}

/* Emits a decimal u64 without a trailing NUL; the caller provides at least 20 bytes. */
static inline size_t rt_fmt_u64(char *dst, uint64_t v) {
    char tmp[20];
    size_t n = 0;
    do {
        tmp[n++] = (char)('0' + (v % 10u));
        v /= 10u;
    } while (v != 0u);
    for (size_t i = 0; i < n; ++i) dst[i] = tmp[n - 1u - i];
    return n;
}

static inline bool rt_parse_hex_u64(const char *s, uint64_t *out) {
    if (!s || !s[0]) return false;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s += 2;
    if (!s[0]) return false;
    for (const char *p = s; *p; ++p) {
        if (!isxdigit((unsigned char)*p)) return false;
    }
    errno = 0;
    char *end = NULL;
    unsigned long long v = strtoull(s, &end, 16);
    if (errno != 0 || !end || *end != '\0') return false;
    *out = (uint64_t)v;
    return true;
}

/* Exact IEEE-754 binary16 (FP16) and bfloat16 (BF16) bit conversions */
static inline float rt_f16_to_f32(uint16_t h) {
    uint32_t sign = ((uint32_t)h & 0x8000u) << 16;
    uint32_t exp = ((uint32_t)h >> 10) & 0x1fu;
    uint32_t mant = (uint32_t)h & 0x03ffu;
    uint32_t u;
    if (exp == 0x1fu) {
        if (mant == 0u) {
            u = sign | 0x7f800000u;
        } else {
            u = sign | 0x7fc00000u | (mant << 13);
        }
    } else if (exp == 0u) {
        if (mant == 0u) {
            u = sign;
        } else {
            uint32_t f32_exp = 113u; /* 127 - 14 */
            while ((mant & 0x0400u) == 0u) {
                mant <<= 1;
                f32_exp--;
            }
            mant &= 0x03ffu;
            u = sign | (f32_exp << 23) | (mant << 13);
        }
    } else {
        u = sign | ((exp + 112u) << 23) | (mant << 13);
    }
    float out;
    memcpy(&out, &u, sizeof(out));
    return out;
}

static inline uint16_t rt_f32_to_f16(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    uint16_t sign16 = (uint16_t)((u >> 16) & 0x8000u);
    uint32_t exp32 = (u >> 23) & 0xffu;
    uint32_t mant23 = u & 0x7fffffu;
    if (exp32 == 0xffu) {
        if (mant23 == 0u) {
            return (uint16_t)(sign16 | 0x7c00u);
        }
        return (uint16_t)(sign16 | 0x7e00u | (uint16_t)(mant23 >> 13));
    }
    if (exp32 == 0u) {
        return sign16;
    }
    int32_t e = (int32_t)exp32 - 127;
    if (e > 15) {
        return (uint16_t)(sign16 | 0x7c00u);
    }
    if (e < -25) {
        return sign16;
    }
    uint32_t sig24 = 0x00800000u | mant23;
    if (e >= -14) {
        uint32_t q = sig24 >> 13;
        uint32_t rem = sig24 & 0x1fffu;
        if (rem > 0x1000u || (rem == 0x1000u && (q & 1u) != 0u)) {
            q++;
        }
        if (q == 2048u) {
            e++;
            if (e > 15) {
                return (uint16_t)(sign16 | 0x7c00u);
            }
            return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10));
        }
        return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10) | (uint16_t)(q & 0x03ffu));
    } else {
        uint32_t shift = (uint32_t)(-1 - e); /* 14..24 */
        uint32_t q = sig24 >> shift;
        uint32_t half = 1u << (shift - 1u);
        uint32_t rem = sig24 & ((1u << shift) - 1u);
        if (rem > half || (rem == half && (q & 1u) != 0u)) {
            q++;
        }
        return (uint16_t)(sign16 | (uint16_t)q);
    }
}

static inline uint16_t rt_f64_to_f16(double d) {
    uint64_t u;
    memcpy(&u, &d, sizeof(u));
    uint16_t sign16 = (uint16_t)((u >> 48) & 0x8000u);
    uint32_t exp64 = (uint32_t)((u >> 52) & 0x7ffu);
    uint64_t mant52 = u & 0x000fffffffffffffull;
    if (exp64 == 0x7ffu) {
        if (mant52 == 0ull) {
            return (uint16_t)(sign16 | 0x7c00u);
        }
        return (uint16_t)(sign16 | 0x7e00u | (uint16_t)(mant52 >> 42));
    }
    if (exp64 == 0u) {
        return sign16;
    }
    int32_t e = (int32_t)exp64 - 1023;
    if (e > 15) {
        return (uint16_t)(sign16 | 0x7c00u);
    }
    if (e < -25) {
        return sign16;
    }
    uint64_t sig53 = 0x0010000000000000ull | mant52;
    if (e >= -14) {
        uint64_t q = sig53 >> 42;
        uint64_t half = 1ull << 41;
        uint64_t rem = sig53 & ((1ull << 42) - 1ull);
        if (rem > half || (rem == half && (q & 1ull) != 0ull)) {
            q++;
        }
        if (q == 2048ull) {
            e++;
            if (e > 15) {
                return (uint16_t)(sign16 | 0x7c00u);
            }
            return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10));
        }
        return (uint16_t)(sign16 | ((uint16_t)(e + 15) << 10) | (uint16_t)(q & 0x03ffu));
    } else {
        uint32_t shift = (uint32_t)(28 - e); /* 43..53 */
        uint64_t q = sig53 >> shift;
        uint64_t half = 1ull << (shift - 1u);
        uint64_t rem = sig53 & ((1ull << shift) - 1ull);
        if (rem > half || (rem == half && (q & 1ull) != 0ull)) {
            q++;
        }
        return (uint16_t)(sign16 | (uint16_t)q);
    }
}

static inline float rt_bf16_to_f32(uint16_t b) {
    uint32_t u = (uint32_t)b << 16;
    float out;
    memcpy(&out, &u, sizeof(out));
    return out;
}

static inline uint16_t rt_f32_to_bf16(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof(u));
    if ((u & 0x7fffffffu) > 0x7f800000u) {
        return (uint16_t)((u >> 16) | 0x0040u);
    }
    uint32_t lsb = (u >> 16) & 1u;
    uint32_t rounding_bias = 0x7fffu + lsb;
    return (uint16_t)((u + rounding_bias) >> 16);
}

static inline uint16_t rt_f64_to_bf16(double d) {
    uint64_t u;
    memcpy(&u, &d, sizeof(u));
    uint16_t sign16 = (uint16_t)((u >> 48) & 0x8000u);
    uint32_t exp64 = (uint32_t)((u >> 52) & 0x7ffu);
    uint64_t mant52 = u & 0x000fffffffffffffull;
    if (exp64 == 0x7ffu) {
        if (mant52 == 0ull) {
            return (uint16_t)(sign16 | 0x7f80u);
        }
        return (uint16_t)(sign16 | 0x7fc0u | (uint16_t)(mant52 >> 45));
    }
    if (exp64 == 0u) {
        return sign16;
    }
    int32_t e = (int32_t)exp64 - 1023;
    if (e > 127) {
        return (uint16_t)(sign16 | 0x7f80u);
    }
    if (e < -134) {
        return sign16;
    }
    uint64_t sig53 = 0x0010000000000000ull | mant52;
    if (e >= -126) {
        uint64_t q = sig53 >> 45;
        uint64_t half = 1ull << 44;
        uint64_t rem = sig53 & ((1ull << 45) - 1ull);
        if (rem > half || (rem == half && (q & 1ull) != 0ull)) {
            q++;
        }
        if (q == 256ull) {
            e++;
            if (e > 127) {
                return (uint16_t)(sign16 | 0x7f80u);
            }
            return (uint16_t)(sign16 | ((uint16_t)(e + 127) << 7));
        }
        return (uint16_t)(sign16 | ((uint16_t)(e + 127) << 7) | (uint16_t)(q & 0x007fu));
    } else {
        uint32_t shift = (uint32_t)(-81 - e); /* 46..53 */
        uint64_t q = sig53 >> shift;
        uint64_t half = 1ull << (shift - 1u);
        uint64_t rem = sig53 & ((1ull << shift) - 1ull);
        if (rem > half || (rem == half && (q & 1ull) != 0ull)) {
            q++;
        }
        return (uint16_t)(sign16 | (uint16_t)q);
    }
}

static inline bool rt_parse_scalar_val(RtDtype dt, const char *tok, AlienArg *arg) {
    memset(&arg->val, 0, sizeof(arg->val));
    arg->kind = 0;
    arg->dtype = (int32_t)dt;
    if (!tok || tok[0] == '\0' || isspace((unsigned char)tok[0])) return false;
    if (dt == DT_F32) {
        uint64_t bits = 0;
        if (tok[0] == '0' && (tok[1] == 'x' || tok[1] == 'X') &&
            strlen(tok) == 10 && rt_parse_hex_u64(tok, &bits)) {
            uint32_t u = (uint32_t)bits;
            memcpy(&arg->val.f32, &u, 4);
            return true;
        }
        char *end = NULL;
        errno = 0;
        float fv = strtof(tok, &end);
        if (!end || *end != '\0' || (errno == ERANGE && (fv == 0.0f || isinf(fv))) || (errno != 0 && errno != ERANGE)) return false;
        arg->val.f32 = fv;
        return true;
    } else if (dt == DT_F64) {
        uint64_t bits = 0;
        if (tok[0] == '0' && (tok[1] == 'x' || tok[1] == 'X') &&
            strlen(tok) == 18 && rt_parse_hex_u64(tok, &bits)) {
            memcpy(&arg->val.f64, &bits, 8);
            return true;
        }
        char *end = NULL;
        errno = 0;
        double dv = strtod(tok, &end);
        if (!end || *end != '\0' || (errno == ERANGE && (dv == 0.0 || isinf(dv))) || (errno != 0 && errno != ERANGE)) return false;
        arg->val.f64 = dv;
        return true;
    } else if (dt == DT_F16 || dt == DT_BF16) {
        uint64_t bits = 0;
        if (tok[0] == '0' && (tok[1] == 'x' || tok[1] == 'X') &&
            strlen(tok) == 6 && rt_parse_hex_u64(tok, &bits)) {
            arg->val.u16 = (uint16_t)bits;
            return true;
        }
        char *end = NULL;
        errno = 0;
        double dv = strtod(tok, &end);
        if (!end || *end != '\0' || (errno == ERANGE && (dv == 0.0 || isinf(dv))) || (errno != 0 && errno != ERANGE)) return false;
        arg->val.u16 = (dt == DT_F16) ? rt_f64_to_f16(dv) : rt_f64_to_bf16(dv);
        return true;
    } else if (dt == DT_I32) {
        int64_t iv = 0;
        if (!rt_parse_i64(tok, &iv) || iv < INT32_MIN || iv > INT32_MAX) return false;
        arg->val.i32 = (int32_t)iv;
        return true;
    } else if (dt == DT_U32) {
        uint64_t uv = 0;
        if (!rt_parse_u64(tok, &uv) || uv > UINT32_MAX) return false;
        arg->val.u32 = (uint32_t)uv;
        return true;
    } else if (dt == DT_I64) {
        int64_t iv = 0;
        if (!rt_parse_i64(tok, &iv)) return false;
        arg->val.i64 = iv;
        return true;
    } else if (dt == DT_U64) {
        uint64_t uv = 0;
        if (!rt_parse_u64(tok, &uv)) return false;
        arg->val.u64 = uv;
        return true;
    } else if (dt == DT_BOOL) {
        int64_t iv = 0;
        if (!rt_parse_i64(tok, &iv)) return false;
        arg->val.b = (uint8_t)(iv != 0 ? 1 : 0);
        return true;
    } else if (dt == DT_U8) {
        int64_t iv = 0;
        if (!rt_parse_i64(tok, &iv) || iv < 0 || iv > 255) return false;
        arg->val.b = (uint8_t)iv;
        return true;
    }
    return false;
}

/* Minimal SHA-256 for compiled kernel cache verification */
typedef struct {
    uint32_t h[8];
    uint64_t len;
    uint8_t buf[64];
    size_t pos;
} RtSha256;

static inline uint32_t rt_rotr32(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32u - n));
}

static void rt_sha256_block(RtSha256 *c, const uint8_t b[64]) {
    static const uint32_t K[64] = {
        0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
        0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
        0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
        0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
        0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
        0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
        0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
        0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
    };
    uint32_t w[64];
    for (int i = 0; i < 16; ++i) {
        w[i] = ((uint32_t)b[i*4] << 24) | ((uint32_t)b[i*4+1] << 16) |
               ((uint32_t)b[i*4+2] << 8) | (uint32_t)b[i*4+3];
    }
    for (int i = 16; i < 64; ++i) {
        uint32_t s0 = rt_rotr32(w[i-15], 7) ^ rt_rotr32(w[i-15], 18) ^ (w[i-15] >> 3);
        uint32_t s1 = rt_rotr32(w[i-2], 17) ^ rt_rotr32(w[i-2], 19) ^ (w[i-2] >> 10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a=c->h[0],bb=c->h[1],cc=c->h[2],d=c->h[3],e=c->h[4],f=c->h[5],g=c->h[6],hh=c->h[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t S1 = rt_rotr32(e, 6) ^ rt_rotr32(e, 11) ^ rt_rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = hh + S1 + ch + K[i] + w[i];
        uint32_t S0 = rt_rotr32(a, 2) ^ rt_rotr32(a, 13) ^ rt_rotr32(a, 22);
        uint32_t maj = (a & bb) ^ (a & cc) ^ (bb & cc);
        uint32_t t2 = S0 + maj;
        hh=g; g=f; f=e; e=d+t1; d=cc; cc=bb; bb=a; a=t1+t2;
    }
    c->h[0]+=a; c->h[1]+=bb; c->h[2]+=cc; c->h[3]+=d;
    c->h[4]+=e; c->h[5]+=f; c->h[6]+=g; c->h[7]+=hh;
}

static inline void rt_sha256_init(RtSha256 *c) {
    c->h[0]=0x6a09e667u; c->h[1]=0xbb67ae85u; c->h[2]=0x3c6ef372u; c->h[3]=0xa54ff53au;
    c->h[4]=0x510e527fu; c->h[5]=0x9b05688cu; c->h[6]=0x1f83d9abu; c->h[7]=0x5be0cd19u;
    c->len = 0; c->pos = 0;
}

static inline void rt_sha256_update(RtSha256 *c, const void *data, size_t n) {
    const uint8_t *p = (const uint8_t *)data;
    c->len += (uint64_t)n;
    while (n > 0) {
        size_t take = 64 - c->pos;
        if (take > n) take = n;
        memcpy(c->buf + c->pos, p, take);
        c->pos += take; p += take; n -= take;
        if (c->pos == 64) { rt_sha256_block(c, c->buf); c->pos = 0; }
    }
}

static inline void rt_sha256_hex(RtSha256 *c, char out[65]) {
    uint64_t bits = c->len * 8ULL;
    uint8_t pad = 0x80;
    rt_sha256_update(c, &pad, 1);
    uint8_t zero = 0;
    while (c->pos != 56) rt_sha256_update(c, &zero, 1);
    uint8_t lenb[8];
    for (int i = 0; i < 8; ++i) lenb[i] = (uint8_t)(bits >> (56 - 8*i));
    rt_sha256_update(c, lenb, 8);
    static const char HEX[] = "0123456789abcdef";
    for (int i = 0; i < 8; ++i) {
        for (int j = 7; j >= 0; --j) {
            out[i*8 + (7-j)] = HEX[(c->h[i] >> (j*4)) & 0xFu];
        }
    }
    out[64] = '\0';
}

/* Forward declarations for pool helpers defined later in this header. The cross-module
 * slot/file/stream forward declarations live after the include guard (see the end of file). */
static void rt_pool_run(RtPool *p, int max_threads, RtPoolTaskFn fn, void *ctx);
static void rt_pool_destroy(RtPool *p);

/* Linux can have a kernel CPU mask larger than the libc cpu_set_t. Retry with
 * a larger mask only in that case; online CPUs are a fallback, not the limit. */
static long rt_pool_affinity_count(void) {
#if defined(__linux__)
    cpu_set_t set;
    if (sched_getaffinity(0, sizeof(set), &set) == 0) return CPU_COUNT(&set);
    if (errno == EINVAL) {
        for (int bits = 2 * CPU_SETSIZE; bits <= 65536; bits *= 2) {
            cpu_set_t *big = CPU_ALLOC(bits);
            if (!big) break;
            size_t sz = CPU_ALLOC_SIZE(bits);
            int rc = sched_getaffinity(0, sz, big);
            int saved = errno;
            int count = rc == 0 ? CPU_COUNT_S(sz, big) : 0;
            CPU_FREE(big);
            if (rc == 0) return count;
            if (saved != EINVAL) break;
        }
    }
#endif
    return sysconf(_SC_NPROCESSORS_ONLN);
}

static bool rt_pool_read_quota(const char *dir, const char *name,
                               uint64_t *quota, uint64_t *period) {
    char file[PATH_MAX], a[32], b[32];
    int len = snprintf(file, sizeof(file), "%s/%s", dir, name);
    if (len < 0 || (size_t)len >= sizeof(file)) return false;
    FILE *f = fopen(file, "r");
    if (!f) return false;
    int fields = period ? fscanf(f, "%31s %31s", a, b) : fscanf(f, "%31s", a);
    fclose(f);
    return fields == (period ? 2 : 1) && rt_parse_u64(a, quota) &&
           (!period || rt_parse_u64(b, period));
}

/* A child may say "max" while a parent still has a quota. Check the membership
 * path and its ancestors on the usual Linux cgroup mounts. Missing/unlimited
 * files don't constrain the affinity count. */
static int rt_pool_limit_cgroup(const char *root, const char *member, bool v2, int n) {
    char dir[PATH_MAX];
    size_t rootlen = strlen(root);
    int len = snprintf(dir, sizeof(dir), "%s%s", root, member);
    if (len < 0 || (size_t)len >= sizeof(dir)) return n;
    for (;;) {
        uint64_t quota = 0, period = 0;
        bool found = v2 ? rt_pool_read_quota(dir, "cpu.max", &quota, &period) :
            (rt_pool_read_quota(dir, "cpu.cfs_quota_us", &quota, NULL) &&
             rt_pool_read_quota(dir, "cpu.cfs_period_us", &period, NULL));
        if (found && quota && period) {
            uint64_t cpus = quota / period; /* Don't spill onto an extra full worker. */
            if (cpus < (uint64_t)n) n = cpus ? (int)cpus : 1;
        }
        if (n <= 1 || dir[rootlen] == '\0') break;
        *strrchr(dir + rootlen, '/') = '\0';
    }
    return n;
}

static bool rt_pool_has_cpu_controller(const char *s) {
    const char *end;
    do {
        end = strchr(s, ',');
        size_t len = end ? (size_t)(end - s) : strlen(s);
        if (len == 3 && memcmp(s, "cpu", 3) == 0) return true;
        if (end) s = end + 1;
    } while (end);
    return false;
}

static int rt_pool_cpu_budget(RtPool *p) {
    if (p->cpu_budget) return p->cpu_budget;
    long allowed = rt_pool_affinity_count();
    int n = allowed < 1 ? 1 : (allowed > RT_POOL_MAX_THREADS ? RT_POOL_MAX_THREADS : (int)allowed);
    /* The root also covers cgroup namespaces with a delegated mount root. */
    n = rt_pool_limit_cgroup("/sys/fs/cgroup", "", true, n);
    FILE *groups = n > 1 ? fopen("/proc/self/cgroup", "r") : NULL;
    if (groups) {
        char line[PATH_MAX + 128];
        while (n > 1 && fgets(line, sizeof(line), groups)) {
            char *controllers = strchr(line, ':');
            char *member = controllers ? strchr(++controllers, ':') : NULL;
            char *nl = member ? strchr(member, '\n') : NULL;
            if (!nl) continue;
            *nl = '\0';
            *member++ = '\0';
            if (*member != '/' || strstr(member, "/../") ||
                strcmp(strrchr(member, '/'), "/..") == 0) continue;
            if (!*controllers) {
                n = rt_pool_limit_cgroup("/sys/fs/cgroup", member, true, n);
            } else if (rt_pool_has_cpu_controller(controllers)) {
                n = rt_pool_limit_cgroup("/sys/fs/cgroup/cpu", member, false, n);
                n = rt_pool_limit_cgroup("/sys/fs/cgroup/cpu,cpuacct", member, false, n);
                n = rt_pool_limit_cgroup("/sys/fs/cgroup/cpuacct,cpu", member, false, n);
            }
        }
        fclose(groups);
    }
    p->cpu_budget = n;
    return n;
}

static int rt_pool_default_threads(RtPool *p) {
    int budget = rt_pool_cpu_budget(p);
    long wanted = RT_POOL_DEFAULT_THREADS;
    const char *env = getenv("ALIEN_ML_THREADS");
    if (env && env[0] != '\0') {
        /* Clamp in long before narrowing: (int)4294967297L would wrap to 1. */
        long v = strtol(env, NULL, 10);
        if (v > 0) wanted = v;
    }
    return wanted < budget ? (int)wanted : budget;
}

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define RT_HAS_ASAN 1
#endif
#if __has_feature(thread_sanitizer)
#define RT_HAS_TSAN 1
#endif
#endif
#if defined(__SANITIZE_ADDRESS__) && !defined(RT_HAS_ASAN)
#define RT_HAS_ASAN 1
#endif
#if defined(__SANITIZE_THREAD__) && !defined(RT_HAS_TSAN)
#define RT_HAS_TSAN 1
#endif

/* CR1-W3 begin */
#if defined(RT_HAS_ASAN)
/* A sanitizing toolchain need not ship <sanitizer/asan_interface.h> (a plain clang without the compiler-rt
 * headers fails the whole build on it), and the two entry points this file uses are exported by the ASan
 * runtime itself, so declare them when the header is absent. */
#if defined(__has_include)
#if __has_include(<sanitizer/asan_interface.h>)
#include <sanitizer/asan_interface.h>
#define RT_ASAN_IFACE_DECLARED 1
#endif
#endif
#if !defined(RT_ASAN_IFACE_DECLARED)
void __asan_poison_memory_region(void const volatile *addr, size_t size);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#endif
#define RT_ASAN_POISON(addr, size)   __asan_poison_memory_region((addr), (size))
#define RT_ASAN_UNPOISON(addr, size) __asan_unpoison_memory_region((addr), (size))
#define RT_ARENA_REDZONE ((size_t)64u)
#else
#define RT_ASAN_POISON(addr, size)   ((void)(addr), (void)(size))
#define RT_ASAN_UNPOISON(addr, size) ((void)(addr), (void)(size))
#define RT_ARENA_REDZONE ((size_t)0u)
#endif
/* CR1-W3 end */

#define RT_POOL_DEFAULT_SPIN_US 220u
#define RT_POOL_TSAN_DEFAULT_SPIN_US 20u
#define RT_POOL_MAX_SPIN_US 1000000u
#define RT_POOL_MAX_SPIN_ITERS 2000000u
#define RT_POOL_MAIN_YIELD_ITERS 8
#define RT_POOL_TAG_SHUTDOWN 0xFFu
#define RT_POOL_GEN_MAX (UINT64_MAX >> 8)

_Static_assert(RT_POOL_MAX_THREADS <= 30, "RtPool bitmasks must fit in uint32_t");
_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "RtPool futex words require lock-free 32-bit atomics");
_Static_assert(sizeof(_Atomic uint32_t) == sizeof(uint32_t) &&
               _Alignof(_Atomic uint32_t) == _Alignof(uint32_t),
               "RtPool futex words must match uint32_t layout");

typedef struct {
    _Alignas(64) _Atomic uint64_t done_gen;
    RtPoolCore *core;
    int tid;
} RtPoolWorkerSlot;

/* Cache-line isolated thread-pool core allocated 64-byte aligned via posix_memalign so
 * embedding RtPool in calloc()-allocated RtState never violates alignment rules. */
struct RtPoolCore {
    /* Line 0: job payload + single-word dispatch ((gen << 8) | tag).
     * Packing fn, ctx, and dispatch on one line delivers all three to waking workers in a
     * single cross-core coherence transfer while remaining strictly synchronized via
     * dispatch (release/acquire) going in and slots[t].done_gen (release/acquire) coming out. */
    _Alignas(64) RtPoolTaskFn fn;
    void *ctx;
    _Atomic uint64_t dispatch;

    /* Line 1: slow-path worker park/wake state (untouched on warm spin bursts). */
    _Alignas(64) _Atomic uint32_t parked_mask;
    _Atomic uint32_t wake_epoch;

    /* Line 2: slow-path main-thread barrier park/wake state (untouched on warm bursts). */
    _Alignas(64) _Atomic uint32_t main_waiting;
    _Atomic uint32_t done_epoch;

    /* Lines 3..: per-worker private completion cache lines (zero inter-worker RMW contention). */
    _Alignas(64) RtPoolWorkerSlot slots[RT_POOL_MAX_THREADS];

    /* Cold metadata owned by the dispatch thread (read-only by workers after init). */
    _Alignas(64) uint64_t cur_gen;
    int worker_spin_iters;
    int main_spin_iters;
    pthread_t threads[RT_POOL_MAX_THREADS];
};

_Static_assert(_Alignof(RtPoolCore) == 64 && (sizeof(RtPoolCore) % 64u) == 0u,
               "RtPoolCore must be 64-byte aligned");

#if defined(__linux__)
static inline void rt_pool_futex_wait_bitset(_Atomic uint32_t *uaddr, uint32_t expected,
                                             uint32_t bitset) {
    (void)syscall(SYS_futex, (void *)uaddr, FUTEX_WAIT_BITSET_PRIVATE,
                  expected, NULL, NULL, bitset);
}

static inline void rt_pool_futex_wake_bitset(_Atomic uint32_t *uaddr, int count,
                                             uint32_t bitset) {
    (void)syscall(SYS_futex, (void *)uaddr, FUTEX_WAKE_BITSET_PRIVATE,
                  count, NULL, NULL, bitset);
}

static inline void rt_pool_futex_wait(_Atomic uint32_t *uaddr, uint32_t expected) {
    (void)syscall(SYS_futex, (void *)uaddr, FUTEX_WAIT_PRIVATE, expected, NULL, NULL, 0);
}

static inline void rt_pool_futex_wake(_Atomic uint32_t *uaddr, int count) {
    (void)syscall(SYS_futex, (void *)uaddr, FUTEX_WAKE_PRIVATE, count, NULL, NULL, 0);
}
#else
/* Darwin: the parking lot wakes every waiter of the word, a superset of any bitset or count. */
static inline void rt_pool_futex_wait_bitset(_Atomic uint32_t *uaddr, uint32_t expected,
                                             uint32_t bitset) {
    (void)bitset;
    rt_park_wait(uaddr, expected);
}

static inline void rt_pool_futex_wake_bitset(_Atomic uint32_t *uaddr, int count,
                                             uint32_t bitset) {
    (void)count;
    (void)bitset;
    rt_park_wake(uaddr);
}

static inline void rt_pool_futex_wait(_Atomic uint32_t *uaddr, uint32_t expected) {
    rt_park_wait(uaddr, expected);
}

static inline void rt_pool_futex_wake(_Atomic uint32_t *uaddr, int count) {
    (void)count;
    rt_park_wake(uaddr);
}
#endif

static uint64_t rt_pool_spin_us(void) {
    const char *env = getenv("ALIEN_ML_POOL_SPIN_US");
    if (env && env[0] != '\0') {
        uint64_t us = 0;
        if (rt_parse_u64(env, &us)) {
            return us > RT_POOL_MAX_SPIN_US ? RT_POOL_MAX_SPIN_US : us;
        }
    }
#if defined(RT_HAS_TSAN)
    return RT_POOL_TSAN_DEFAULT_SPIN_US;
#else
    return RT_POOL_DEFAULT_SPIN_US;
#endif
}

/* One-time micro-calibration of (rt_cpu_relax + acquire load) so ALIEN_ML_POOL_SPIN_US maps
 * accurately to wall-clock microseconds across Zen, Skylake, ARM64, and sanitizer builds
 * without calling clock_gettime inside the hot spin loop. */
static int rt_pool_calibrate_spin_iters(uint64_t spin_us) {
    if (spin_us == 0u) return 0;
    if (spin_us > RT_POOL_MAX_SPIN_US) spin_us = RT_POOL_MAX_SPIN_US;

    _Atomic uint64_t probe = 0;
    int64_t best_ns = INT64_MAX;
    for (int trial = 0; trial < 3; ++trial) {
        struct timespec t0, t1;
        if (clock_gettime(CLOCK_MONOTONIC, &t0) != 0) {
            best_ns = 0;
            break;
        }
        uint64_t sink = 0;
        for (int i = 0; i < 128; ++i) {
            rt_cpu_relax();
            sink += atomic_load_explicit(&probe, memory_order_acquire);
        }
        if (sink != 0u) atomic_store_explicit(&probe, sink, memory_order_relaxed);
        if (clock_gettime(CLOCK_MONOTONIC, &t1) != 0) {
            best_ns = 0;
            break;
        }
        int64_t dt = (int64_t)(t1.tv_sec - t0.tv_sec) * 1000000000LL +
                     (int64_t)(t1.tv_nsec - t0.tv_nsec);
        if (dt > 0 && dt < best_ns) best_ns = dt;
    }

    uint64_t iter_ns = 32u;
    if (best_ns > 0 && best_ns < INT64_MAX) {
        uint64_t measured = (uint64_t)best_ns / 128u;
        if (measured < 2u) measured = 2u;
        if (measured > 10000u) measured = 10000u;
        iter_ns = measured;
    }
    uint64_t target_ns = spin_us * 1000u;
    uint64_t iters = (target_ns + iter_ns - 1u) / iter_ns;
    if (iters < 1u) iters = 1u;
    if (iters > RT_POOL_MAX_SPIN_ITERS) iters = RT_POOL_MAX_SPIN_ITERS;
    return (int)iters;
}

static void *rt_pool_worker_main(void *arg) {
    RtPoolWorkerSlot *sl = (RtPoolWorkerSlot *)arg;
    RtPoolCore *c = sl->core;
    const int tid = sl->tid;
    const uint32_t my_bit = 1u << (unsigned)tid;
    const int spin_limit = c->worker_spin_iters;
    uint64_t my_dispatch = 0;

    for (;;) {
        uint64_t w = atomic_load_explicit(&c->dispatch, memory_order_acquire);
        uint32_t tag = (uint32_t)(w & 0xFFu);
        if (w == my_dispatch || (tag != RT_POOL_TAG_SHUTDOWN && (uint32_t)tid >= tag)) {
            my_dispatch = w;
            /* Phase 1: bounded pause-spin so back-to-back dispatches wake in ~1 us.
             * Jobs that do not include tid advance my_dispatch without resetting the spin
             * budget so unused workers still park cleanly at 0% idle CPU. */
            for (int spin = 0; spin < spin_limit; ++spin) {
                rt_cpu_relax();
                w = atomic_load_explicit(&c->dispatch, memory_order_acquire);
                if (w != my_dispatch) {
                    tag = (uint32_t)(w & 0xFFu);
                    if (tag == RT_POOL_TAG_SHUTDOWN || (uint32_t)tid < tag) break;
                    my_dispatch = w;
                }
            }
        }

        /* Phase 2: Dekker-verified futex park (0.0% idle CPU, zero lost wakeups). */
        if (w == my_dispatch || (tag != RT_POOL_TAG_SHUTDOWN && (uint32_t)tid >= tag)) {
            my_dispatch = w;
            for (;;) {
                uint32_t ep = atomic_load_explicit(&c->wake_epoch, memory_order_acquire);
                atomic_fetch_or_explicit(&c->parked_mask, my_bit, memory_order_seq_cst);
                w = atomic_load_explicit(&c->dispatch, memory_order_seq_cst);
                if (w != my_dispatch) {
                    tag = (uint32_t)(w & 0xFFu);
                    if (tag == RT_POOL_TAG_SHUTDOWN || (uint32_t)tid < tag) break;
                    my_dispatch = w;
                    continue;
                }
                rt_pool_futex_wait_bitset(&c->wake_epoch, ep, my_bit);
                w = atomic_load_explicit(&c->dispatch, memory_order_acquire);
                if (w != my_dispatch) {
                    tag = (uint32_t)(w & 0xFFu);
                    if (tag == RT_POOL_TAG_SHUTDOWN || (uint32_t)tid < tag) break;
                    my_dispatch = w;
                }
            }
            atomic_fetch_and_explicit(&c->parked_mask, ~my_bit, memory_order_acq_rel);
        }

        if (tag == RT_POOL_TAG_SHUTDOWN) break;
        my_dispatch = w;

        RtPoolTaskFn fn = c->fn;
        void *ctx = c->ctx;
        if (fn) fn(ctx, tid, (int)tag);

        /* Publish private completion gen with SC Dekker check against main_waiting. */
        atomic_store_explicit(&sl->done_gen, w >> 8, memory_order_seq_cst);
        if (__builtin_expect(atomic_load_explicit(&c->main_waiting, memory_order_seq_cst) != 0u, 0)) {
            atomic_fetch_add_explicit(&c->done_epoch, 1u, memory_order_seq_cst);
            rt_pool_futex_wake(&c->done_epoch, 1);
        }
    }
    return NULL;
}

static void rt_pool_init(RtPool *p) {
    if (p->initialized) return;
    p->initialized = true;
    p->core = NULL;

    int nt = rt_pool_default_threads(p);
    if (nt <= 1) {
        p->nthreads = 1;
        p->nworkers = 0;
        return;
    }

    void *mem = NULL;
    if (posix_memalign(&mem, 64u, sizeof(RtPoolCore)) != 0 || !mem) {
        p->nthreads = 1;
        p->nworkers = 0;
        return;
    }
    RtPoolCore *c = (RtPoolCore *)mem;
    memset(c, 0, sizeof(*c));
    int spin_iters = rt_pool_calibrate_spin_iters(rt_pool_spin_us());
    c->worker_spin_iters = spin_iters;
    c->main_spin_iters = spin_iters;
    atomic_store_explicit(&c->dispatch, 0u, memory_order_relaxed);
    atomic_store_explicit(&c->parked_mask, 0u, memory_order_relaxed);
    atomic_store_explicit(&c->wake_epoch, 0u, memory_order_relaxed);
    atomic_store_explicit(&c->main_waiting, 0u, memory_order_relaxed);
    atomic_store_explicit(&c->done_epoch, 0u, memory_order_relaxed);

    int created = 0;
    for (int t = 1; t < nt; ++t) {
        RtPoolWorkerSlot *sl = &c->slots[t];
        sl->core = c;
        sl->tid = t;
        atomic_store_explicit(&sl->done_gen, 0u, memory_order_relaxed);
        if (pthread_create(&c->threads[t], NULL, rt_pool_worker_main, sl) != 0) {
            break;
        }
        created++;
    }
    if (created == 0) {
        free(c);
        p->nworkers = 0;
        p->nthreads = 1;
        return;
    }
    p->core = c;
    p->nworkers = created;
    p->nthreads = created + 1;
}

/* Read an advisory snapshot; rt_pool_run still owns wakeup synchronization. */
static inline uint32_t rt_pool_parked_snapshot(const RtPool *p) {
    return p->core ? atomic_load_explicit(&p->core->parked_mask, memory_order_relaxed) : UINT32_MAX;
}

/* Keep full fanout for a spinning pool. A partially warm pool can expand on
 * the next request, but avoid a second futex wake in the middle of a cold plan. */
static inline int rt_pool_gemv_workers(const RtPool *p, int cap, double work,
                                      double parked_macs_per_thread) {
    if (p->initialized && p->nthreads < cap) cap = p->nthreads;
    if (cap <= 1 || work >= parked_macs_per_thread * cap) return cap;
    uint32_t candidates = ((1u << (unsigned)cap) - 1u) & ~1u;
    uint32_t parked = rt_pool_parked_snapshot(p) & candidates;
    if (parked == 0u || ((parked | p->plan_entry_parked) & candidates) != candidates) return cap;
    if (work < 2.0 * parked_macs_per_thread) return 1;
    return (int)(work / parked_macs_per_thread);
}

RT_MAYBE_UNUSED static void rt_pool_run(RtPool *p, int max_threads, RtPoolTaskFn fn, void *ctx) {
    if (!fn) return;
    if (!p || max_threads <= 1) {
        fn(ctx, 0, 1);
        return;
    }
    /* The dispatch word has only 56 generation bits. Recreate workers before reusing a
     * generation: an inactive worker's last dispatch or completion can be arbitrarily old. */
    if (p->core && __builtin_expect(p->core->cur_gen == RT_POOL_GEN_MAX, 0)) {
        rt_pool_destroy(p);
    }
    if (!p->initialized) {
        rt_pool_init(p);
    }
    if (p->nworkers <= 0 || !p->core) {
        fn(ctx, 0, 1);
        return;
    }
    int nt = max_threads < p->nthreads ? max_threads : p->nthreads;
    if (nt > RT_POOL_MAX_THREADS) nt = RT_POOL_MAX_THREADS;
    if (nt <= 1) {
        fn(ctx, 0, 1);
        return;
    }

    RtPoolCore *c = p->core;
    c->fn = fn;
    c->ctx = ctx;
    c->cur_gen++;
    const uint64_t gen = c->cur_gen;
    const uint64_t next_dispatch = (gen << 8) | (uint64_t)(unsigned)nt;
    const uint32_t active_mask = ((1u << (unsigned)nt) - 1u) & ~1u;

    /* Publish job to all workers in one cache-line write; Dekker-check parked_mask. */
    atomic_store_explicit(&c->dispatch, next_dispatch, memory_order_seq_cst);
    if (__builtin_expect((atomic_load_explicit(&c->parked_mask, memory_order_seq_cst) & active_mask) != 0u, 0)) {
        atomic_fetch_add_explicit(&c->wake_epoch, 1u, memory_order_seq_cst);
        rt_pool_futex_wake_bitset(&c->wake_epoch, INT_MAX, active_mask);
    }

    fn(ctx, 0, nt);

    /* MLP bitmask sweep over private done_gen lines: issues all worker completion loads
     * concurrently instead of stalling serially on one worker cache line at a time. */
    uint32_t pending = active_mask;
    int spin_left = c->main_spin_iters;
    int yield_left = spin_left > 0 ? RT_POOL_MAIN_YIELD_ITERS : 0;
    while (pending != 0u) {
        uint32_t m = pending;
        while (m != 0u) {
            int t = __builtin_ctz(m);
            m &= m - 1u;
            if (atomic_load_explicit(&c->slots[t].done_gen, memory_order_acquire) == gen) {
                pending &= ~(1u << (unsigned)t);
            }
        }
        if (pending == 0u) return;
        if (spin_left > 0) {
            --spin_left;
            rt_cpu_relax();
            continue;
        }
        if (yield_left > 0) {
            --yield_left;
            sched_yield();
            continue;
        }
        /* Slow path: Dekker-verified park on done_epoch until remaining workers finish. */
        uint32_t ep = atomic_load_explicit(&c->done_epoch, memory_order_acquire);
        atomic_store_explicit(&c->main_waiting, 1u, memory_order_seq_cst);
        m = pending;
        while (m != 0u) {
            int t = __builtin_ctz(m);
            m &= m - 1u;
            if (atomic_load_explicit(&c->slots[t].done_gen, memory_order_seq_cst) == gen) {
                pending &= ~(1u << (unsigned)t);
            }
        }
        if (pending != 0u) {
            rt_pool_futex_wait(&c->done_epoch, ep);
        }
        atomic_store_explicit(&c->main_waiting, 0u, memory_order_relaxed);
    }
}

static void rt_pool_destroy(RtPool *p) {
    if (!p || !p->initialized) return;
    RtPoolCore *c = p->core;
    if (c && p->nworkers > 0) {
        c->cur_gen++;
        uint64_t stop_word = (c->cur_gen << 8) | (uint64_t)RT_POOL_TAG_SHUTDOWN;
        atomic_store_explicit(&c->dispatch, stop_word, memory_order_seq_cst);
        atomic_fetch_add_explicit(&c->wake_epoch, 1u, memory_order_seq_cst);
        rt_pool_futex_wake_bitset(&c->wake_epoch, INT_MAX, FUTEX_BITSET_MATCH_ANY);
        for (int t = 1; t <= p->nworkers; ++t) {
            pthread_join(c->threads[t], NULL);
        }
    }
    free(c);
    p->core = NULL;
    p->initialized = false;
    p->nworkers = 0;
    p->nthreads = 0;
}

/* Fixed C11 prologue prepended before every compiled Alien-S-GPU CPU kernel */
static const char ALIEN_KERNEL_PROLOGUE[] =
"#define _GNU_SOURCE\n"
"#include <stdint.h>\n"
"#include <stddef.h>\n"
"#include <stdbool.h>\n"
"#include <math.h>\n"
"#include <string.h>\n"
"#include <stdatomic.h>\n"
"typedef struct {\n"
"    int32_t kind;\n"
"    int32_t dtype;\n"
"    void *ptr;\n"
"    int64_t len;\n"
"    union {\n"
"        float f32;\n"
"        double f64;\n"
"        int32_t i32;\n"
"        uint32_t u32;\n"
"        int64_t i64;\n"
"        uint64_t u64;\n"
"        uint16_t u16;\n"
"        uint8_t b;\n"
"    } val;\n"
"} AlienArg;\n"
"static inline uint32_t alien_f32_to_u32(float x) { uint32_t u; memcpy(&u, &x, 4); return u; }\n"
"static inline float alien_u32_to_f32(uint32_t u) { float x; memcpy(&x, &u, 4); return x; }\n"
"static inline float alien_exp2f(float x) {\n"
"    /* Branch-free so fused loops stay vectorized. The clamp keeps x only when the compare\n"
"     * holds, so NaN becomes a safe -150 before the int conversion and is restored at the end;\n"
"     * [-150, 129] covers 2^-150 (rounds to 0) through 2^129 (overflows); 2^k is applied as two\n"
"     * normal-range factors, exact while the result is normal, so subnormal and overflowing\n"
"     * results round once instead of flushing to 0 or saturating finite values to +inf. */\n"
"    float xl = (x > -150.0f) ? x : -150.0f;\n"
"    float xc = (xl < 129.0f) ? xl : 129.0f;\n"
"    int32_t kb = (int32_t)(xc + 150.5f);\n"
"    float f = xc - (float)(kb - 150);\n"
"    float f2 = f * f;\n"
"    float p = (1.0f + 0.69314718f * f) + f2 * (0.24022651f + 0.05550411f * f) + (f2 * f2) * (0.00961813f + 0.00133336f * f);\n"
"    int32_t h = kb >> 1;\n"
"    float r = (p * alien_u32_to_f32((uint32_t)(h + 52) << 23)) * alien_u32_to_f32((uint32_t)(kb - h + 52) << 23);\n"
"    return (x == x) ? r : x;\n"
"}\n"
"static inline uint64_t alien_f64_to_u64(double x) { uint64_t u; memcpy(&u, &x, 8); return u; }\n"
"static inline double alien_u64_to_f64(uint64_t u) { double x; memcpy(&x, &u, 8); return x; }\n"
"static inline float alien_max_nan_f32(float a, float b) { uint32_t ua = alien_f32_to_u32(a), ub = alien_f32_to_u32(b); float r = (a > b) ? a : ((b > a) ? b : alien_u32_to_f32(ua & ub)); return (a != a || b != b) ? (float)NAN : r; }\n"
"static inline float alien_min_nan_f32(float a, float b) { uint32_t ua = alien_f32_to_u32(a), ub = alien_f32_to_u32(b); float r = (a < b) ? a : ((b < a) ? b : alien_u32_to_f32(ua | ub)); return (a != a || b != b) ? (float)NAN : r; }\n"
"static inline double alien_max_nan_f64(double a, double b) { uint64_t ua = alien_f64_to_u64(a), ub = alien_f64_to_u64(b); double r = (a > b) ? a : ((b > a) ? b : alien_u64_to_f64(ua & ub)); return (a != a || b != b) ? (double)NAN : r; }\n"
"static inline double alien_min_nan_f64(double a, double b) { uint64_t ua = alien_f64_to_u64(a), ub = alien_f64_to_u64(b); double r = (a < b) ? a : ((b < a) ? b : alien_u64_to_f64(ua | ub)); return (a != a || b != b) ? (double)NAN : r; }\n"
"static inline float alien_atomic_add_f32(float *addr, float val) {\n"
"    _Atomic uint32_t *ap = (_Atomic uint32_t *)(void *)addr;\n"
"    uint32_t old_u = atomic_load_explicit(ap, memory_order_relaxed);\n"
"    for (;;) {\n"
"        float nv = alien_u32_to_f32(old_u) + val;\n"
"        uint32_t new_u = alien_f32_to_u32(nv);\n"
"        if (atomic_compare_exchange_weak_explicit(ap, &old_u, new_u, memory_order_acq_rel, memory_order_relaxed))\n"
"            return alien_u32_to_f32(old_u);\n"
"    }\n"
"}\n"
"static inline int32_t alien_atomic_add_i32(int32_t *addr, int32_t val) {\n"
"    _Atomic uint32_t *ap = (_Atomic uint32_t *)(void *)addr;\n"
"    return (int32_t)atomic_fetch_add_explicit(ap, (uint32_t)val, memory_order_acq_rel);\n"
"}\n"
"static inline uint32_t alien_atomic_add_u32(uint32_t *addr, uint32_t val) {\n"
"    _Atomic uint32_t *ap = (_Atomic uint32_t *)(void *)addr;\n"
"    return atomic_fetch_add_explicit(ap, val, memory_order_acq_rel);\n"
"}\n"
"static inline int64_t alien_atomic_add_i64(int64_t *addr, int64_t val) {\n"
"    _Atomic uint64_t *ap = (_Atomic uint64_t *)(void *)addr;\n"
"    return (int64_t)atomic_fetch_add_explicit(ap, (uint64_t)val, memory_order_acq_rel);\n"
"}\n"
"static inline uint64_t alien_atomic_add_u64(uint64_t *addr, uint64_t val) {\n"
"    _Atomic uint64_t *ap = (_Atomic uint64_t *)(void *)addr;\n"
"    return atomic_fetch_add_explicit(ap, val, memory_order_acq_rel);\n"
"}\n"
"static inline int32_t alien_sar_i32(int32_t x, uint32_t sh) {\n"
"    uint32_t s = sh & 31u;\n"
"    if (s == 0u) return x;\n"
"    uint32_t ux = (uint32_t)x;\n"
"    uint32_t res = (ux >> s) | ((x < 0) ? (~0u << (32u - s)) : 0u);\n"
"    return (int32_t)res;\n"
"}\n"
"static inline int64_t alien_sar_i64(int64_t x, uint32_t sh) {\n"
"    uint32_t s = sh & 63u;\n"
"    if (s == 0u) return x;\n"
"    uint64_t ux = (uint64_t)x;\n"
"    uint64_t res = (ux >> s) | ((x < 0) ? (~0ull << (64u - s)) : 0ull);\n"
"    return (int64_t)res;\n"
"}\n\n";

#endif /* ALIEN_ML_RT_COMMON_H */

/* Forward declarations shared between modules, defined in alien_ml_rt.c and rt_cuda_streams.h.
 * GCC reports "declared static but never defined" at end of TU regardless of attributes or
 * pragmas, so a harness that includes only this header (directly from its main file, include
 * level 1) skips them. Any nested include (alien_ml_rt.c, rt_interact_ops.h, ...) emits them exactly
 * once, even when this header was already included directly. A harness that includes this header
 * directly and then a header that calls these without including rt_common.h itself (rt_gemm.h,
 * rt_ops.h, ...) must either define its own stubs first or define RT_COMMON_WANT_FWD_DECLS. */
#if !defined(ALIEN_ML_RT_COMMON_FWD_H) && \
    (defined(RT_COMMON_WANT_FWD_DECLS) || !defined(__INCLUDE_LEVEL__) || __INCLUDE_LEVEL__ > 1)
#define ALIEN_ML_RT_COMMON_FWD_H
static int rt_alloc_slot_ex(RtState *st, RtDtype dt, int64_t numel, bool zero_init,
                            uint64_t *out_h, char *errbuf, size_t errsz);
static int rt_alloc_slot(RtState *st, RtDtype dt, int64_t numel, uint64_t *out_h, char *errbuf, size_t errsz);
static void rt_free_slot_idx(RtState *st, int slot);
static bool rt_read_file_all(int dirfd, const char *name, uint8_t **out_buf, size_t *out_len);
static bool rt_write_file_all(int fd, const void *buf, size_t len);
static void rt_cuda_streams_sync_comm(RtState *st);
static void rt_cuda_streams_shutdown(RtState *st);
#endif /* ALIEN_ML_RT_COMMON_FWD_H */
