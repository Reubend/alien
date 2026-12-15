#ifndef ALIEN_ML_RT_PATH_GUARD_H
#define ALIEN_ML_RT_PATH_GUARD_H

/*
 * Confinement for the Wave 3 verbs that read or write files at client-chosen paths
 * (SAFETENSORS_OPEN, SAFETENSORS_SAVE_BEGIN/COMMIT, PROF_EXPORT_CHROME).
 *
 * Unless the daemon runs with ALIEN_ML_ALLOW_UNSAFE_PATHS=1:
 *   - A relative path resolves beneath the session directory (st->dir_fd).
 *   - An absolute path must lie lexically beneath an allowed root: the session directory, /tmp, $TMPDIR (ignored
 *     when it names "/"), or an absolute entry of the colon-separated $ALIEN_ML_PATH_ROOTS (only these may name
 *     "/"). This is decided before any filesystem access,
 *     and every rejection uses the same message, so the reply says nothing about what exists outside the roots.
 *   - Empty names, ".." components and trailing slashes are refused.
 *   - The root is opened as configured. Every directory below it is opened with openat(..., O_NOFOLLOW), and the
 *     leaf is opened with O_NOFOLLOW relative to the final directory fd, so a symlink anywhere below the root is
 *     refused and nothing can change between the check and the use.
 *   - Writers create a hidden temp file in the destination directory with O_CREAT|O_EXCL|O_NOFOLLOW at mode 0600.
 *     They renameat() it over the leaf only when the leaf is absent, or is a regular file owned by the daemon's
 *     euid.
 *   - Reads and writes are refused inside other daemons' session directories ("alien-ml-<uid>-*",
 *     ".alien-ml-init-*"), whose upload blobs are private to that session.
 *   - Writes are also refused into any alien-ml kernel cache directory (ours by inode, any "alien-ml-cache-*" by name:
 *     cached kernels are dlopen'ed by later daemons), into our own session directory's reserved names (rt.sock, b_<n>.bin), and to leaves that begin
 *     with '.' (this covers every session's ".lock").
 *   - Files written into the session directory itself are session scoped and removed at daemon teardown.
 *   - Inside the roots, failures to reach or open a file (missing directory or leaf, permission denied, symlink, not a
 *     directory) all collapse into one message, so the reply is not an existence or permission oracle for files the
 *     daemon cannot open. A file the daemon can open is then judged by its content (type, size, format), as before.
 * With ALIEN_ML_ALLOW_UNSAFE_PATHS=1 the pre-confinement behaviour returns: any path, symlinks followed, and
 * existing files replaced regardless of type or owner. Writes still go through an exclusive 0600 temp file plus
 * rename.
 */

#include "rt_common.h"

#include <dirent.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define RT_PG_MAX_ROOTS 16

#define RT_PG_MSG_POLICY "path must be relative to the session dir or under an allowed root (session dir, /tmp, " \
                         "$TMPDIR, $ALIEN_ML_PATH_ROOTS), without '..'"
#define RT_PG_MSG_WALK "path is not reachable under its root (missing, inaccessible, or crosses a symlink)"
/* Use RT_PG_MSG_OPEN for a failed leaf open too, so a missing directory and a missing leaf look the same. */
#define RT_PG_MSG_OPEN RT_PG_MSG_WALK
#define RT_PG_MSG_DENY "refusing a daemon-owned location (another session, the kernel cache) or a reserved/dot-file name"
#define RT_PG_MSG_REPLACE "refusing to replace an existing non-regular, symlinked or foreign-owned file"

typedef struct {
    int dirfd;               /* parent directory of the leaf (owned; -1 when unset) */
    char leaf[NAME_MAX + 1]; /* final path component */
    bool unsafe;             /* ALIEN_ML_ALLOW_UNSAFE_PATHS: legacy semantics */
    bool in_session;         /* the parent directory is the session's own directory */
    const RtState *owner;    /* owning runtime state for session-scoped file tracking */
} RtPathRef;

#if defined(__GNUC__) || defined(__clang__)
#define RT_PG_UNUSED __attribute__((unused))
#else
#define RT_PG_UNUSED
#endif

/* Files written into the session directory itself are session-scoped: they are removed at teardown
 * (rt_pg_cleanup_session, called from rt_safetensors_teardown before the session dir is rmdir'ed), so a client
 * cannot leak them or keep the session directory from being removed. */
#define RT_PG_MAX_SESSION_FILES 64
typedef struct {
    const RtState *owner;
    char leaf[NAME_MAX + 1];
} RtPgSessFile;
static pthread_mutex_t g_rt_pg_sess_mu = PTHREAD_MUTEX_INITIALIZER;
static RtPgSessFile g_rt_pg_sess_files[RT_PG_MAX_SESSION_FILES];
static int g_rt_pg_nsess;

static int rt_pg_session_find_locked(const RtState *owner, const char *leaf) {
    for (int i = 0; i < g_rt_pg_nsess; ++i) {
        if (g_rt_pg_sess_files[i].owner == owner && strcmp(g_rt_pg_sess_files[i].leaf, leaf) == 0) return i;
    }
    return -1;
}

RT_PG_UNUSED static void rt_pg_cleanup_session(RtState *st) {
    pthread_mutex_lock(&g_rt_pg_sess_mu);
    int kept = 0;
    for (int i = 0; i < g_rt_pg_nsess; ++i) {
        if (g_rt_pg_sess_files[i].owner == st) {
            struct stat sb;
            if (st->dir_fd >= 0 && fstatat(st->dir_fd, g_rt_pg_sess_files[i].leaf, &sb, AT_SYMLINK_NOFOLLOW) == 0 &&
                S_ISREG(sb.st_mode)) {
                (void)unlinkat(st->dir_fd, g_rt_pg_sess_files[i].leaf, 0);
            }
        } else {
            if (kept != i) g_rt_pg_sess_files[kept] = g_rt_pg_sess_files[i];
            kept++;
        }
    }
    g_rt_pg_nsess = kept;
    pthread_mutex_unlock(&g_rt_pg_sess_mu);
}

static bool rt_pg_unsafe(void) {
    const char *v = getenv("ALIEN_ML_ALLOW_UNSAFE_PATHS");
    return v && strcmp(v, "1") == 0;
}

RT_PG_UNUSED static void rt_pg_release(RtPathRef *ref) {
    if (ref->dirfd >= 0) close(ref->dirfd);
    ref->dirfd = -1;
}

/* Lexically normalizes an absolute path into out: collapses repeated '/', drops "." components, and strips a
 * trailing '/'. Fails on a relative path, on any ".." component, or on overflow. "/" stays "/". */
static bool rt_pg_normalize(const char *in, size_t in_len, char *out, size_t outsz) {
    if (in_len == 0 || in[0] != '/' || outsz < 2) return false;
    size_t o = 0, i = 0;
    while (i < in_len) {
        while (i < in_len && in[i] == '/') ++i;
        size_t start = i;
        while (i < in_len && in[i] != '/') ++i;
        size_t n = i - start;
        if (n == 0 || (n == 1 && in[start] == '.')) continue;
        if (n == 2 && in[start] == '.' && in[start + 1] == '.') return false;
        if (o + 1 + n + 1 > outsz) return false;
        out[o++] = '/';
        memcpy(out + o, in + start, n);
        o += n;
    }
    if (o == 0) out[o++] = '/';
    out[o] = '\0';
    return true;
}

static bool rt_pg_same_file(const struct stat *a, const struct stat *b) {
    return a->st_dev == b->st_dev && a->st_ino == b->st_ino;
}

/* Returns the length of the longest allowed root that is a component-wise prefix of the normalized absolute path
 * p (0 when none matches), and copies that root into root. Root "/" matches every absolute path. */
static size_t rt_pg_match_root(const RtState *st, const char *p, char *root, size_t rootsz) {
    const char *cands[RT_PG_MAX_ROOTS];
    size_t ncand = 0, implicit = 0;
    if (st->session_dir[0]) cands[ncand++] = st->session_dir;
    cands[ncand++] = "/tmp";
    const char *tmpdir = getenv("TMPDIR");
    if (tmpdir && tmpdir[0] == '/') cands[ncand++] = tmpdir;
    /* Candidates before this index are implicit roots. Only an explicit $ALIEN_ML_PATH_ROOTS entry may grant the
     * whole filesystem: a TMPDIR of "/", "//" or "/." used to normalize to root "/" and silently void the
     * confinement (persist-asan C4 L-R2). */
    implicit = ncand;
    char extra[4096];
    const char *roots = getenv("ALIEN_ML_PATH_ROOTS");
    if (roots && strlen(roots) < sizeof(extra)) {
        memcpy(extra, roots, strlen(roots) + 1);
        char *save = NULL;
        for (char *tok = strtok_r(extra, ":", &save); tok && ncand < RT_PG_MAX_ROOTS; tok = strtok_r(NULL, ":", &save)) {
            if (tok[0] == '/') cands[ncand++] = tok;
        }
    }
    size_t best = 0;
    char norm[PATH_MAX];
    for (size_t i = 0; i < ncand; ++i) {
        if (!rt_pg_normalize(cands[i], strlen(cands[i]), norm, sizeof(norm))) continue;
        size_t rl = strlen(norm);
        if (rl == 1 && i < implicit) continue;
        bool match = rl == 1 ? true : (strncmp(p, norm, rl) == 0 && p[rl] == '/');
        size_t score = rl == 1 ? 1 : rl + 1;
        if (match && score > best && rl < rootsz) {
            best = score;
            memcpy(root, norm, rl + 1);
        }
    }
    return best;
}

/* Leaf names a writer may not create or replace. In our own session directory these are the daemon's socket,
 * shared-memory RPC ring, bulk-IO transfer/arena files, and upload blobs. Everywhere, any dot-file is refused,
 * which covers every session's ".lock" and our temp files. */
static bool rt_pg_reserved_leaf(const char *leaf, bool in_session_dir) {
    if (leaf[0] == '.') return true;
    if (!in_session_dir) return false;
    if (strcmp(leaf, "rt.sock") == 0 || strcmp(leaf, "rpc.shm") == 0 ||
        strcmp(leaf, "bulk-in.bin") == 0 || strcmp(leaf, "bulk-out.bin") == 0 ||
        strcmp(leaf, "bulk-arena-in.bin") == 0 || strcmp(leaf, "bulk-arena-out.bin") == 0) {
        return true;
    }
    size_t n = strlen(leaf);
    if (n > 6 && strncmp(leaf, "b_", 2) == 0 && strcmp(leaf + n - 4, ".bin") == 0) return true;
    return n > 15 && strncmp(leaf, "bulk-ulbuf-", 11) == 0 && strcmp(leaf + n - 4, ".bin") == 0;
}

/* Resolves path for reading (for_write=false) or for atomic replacement (for_write=true). On success ref->dirfd is
 * the leaf's parent directory and ref->leaf its name. On failure fills code/msg with a fixed message that does not
 * depend on what exists on disk, and returns false. */
RT_PG_UNUSED static bool rt_pg_resolve(const RtState *st, const char *path, bool for_write, RtPathRef *ref,
                                       const char **code, const char **msg) {
    ref->dirfd = -1;
    ref->leaf[0] = '\0';
    ref->unsafe = rt_pg_unsafe();
    ref->in_session = false;
    ref->owner = st;
    *code = "ERR_INVALID_ARG";
    *msg = RT_PG_MSG_POLICY;
    size_t plen = strlen(path);
    if (plen == 0 || plen >= PATH_MAX || path[plen - 1] == '/') return false;

    /* The leaf is the last component. Its parent text is everything before the last '/'. */
    const char *slash = strrchr(path, '/');
    const char *leaf = slash ? slash + 1 : path;
    size_t leaf_len = strlen(leaf);
    if (leaf_len == 0 || leaf_len > NAME_MAX || strcmp(leaf, ".") == 0 || strcmp(leaf, "..") == 0) return false;

    if (ref->unsafe) {
        char dir[PATH_MAX];
        if (!slash) {
            snprintf(dir, sizeof(dir), ".");
        } else if (slash == path) {
            snprintf(dir, sizeof(dir), "/");
        } else {
            memcpy(dir, path, (size_t)(slash - path));
            dir[slash - path] = '\0';
        }
        int fd = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        if (fd < 0) {
            *code = "ERR_IO";
            *msg = RT_PG_MSG_WALK;
            return false;
        }
        ref->dirfd = fd;
        memcpy(ref->leaf, leaf, leaf_len + 1);
        *code = *msg = NULL;
        return true;
    }

    /* Choose the root and the relative remainder. */
    char norm[PATH_MAX];
    const char *rest;
    int fd;
    if (path[0] != '/') {
        if (st->dir_fd < 0) return false;
        for (const char *c = path; *c;) { /* reject ".." anywhere in a relative path */
            const char *e = strchr(c, '/');
            size_t n = e ? (size_t)(e - c) : strlen(c);
            if (n == 2 && c[0] == '.' && c[1] == '.') return false;
            c += n + (e ? 1 : 0);
        }
        fd = fcntl(st->dir_fd, F_DUPFD_CLOEXEC, 0);
        if (fd < 0) {
            *code = "ERR_IO";
            *msg = RT_PG_MSG_WALK;
            return false;
        }
        rest = path;
    } else {
        if (!rt_pg_normalize(path, plen, norm, sizeof(norm)) || strcmp(norm, "/") == 0) return false;
        char root[PATH_MAX];
        size_t skip = rt_pg_match_root(st, norm, root, sizeof(root));
        if (skip == 0) return false;
        /* The root itself is trusted configuration: it is opened by name, so a symlinked /tmp still works. */
        fd = open(root, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        if (fd < 0) {
            *code = "ERR_IO";
            *msg = RT_PG_MSG_WALK;
            return false;
        }
        rest = norm + skip;
    }

    struct stat sess_sb, cache_sb, cur_sb;
    bool have_sess = st->dir_fd >= 0 && fstat(st->dir_fd, &sess_sb) == 0;
    bool have_cache = st->cache_dir[0] && stat(st->cache_dir, &cache_sb) == 0 && S_ISDIR(cache_sb.st_mode);
    bool denied = false;
    char sess_prefix[48];
    snprintf(sess_prefix, sizeof(sess_prefix), "alien-ml-%u-", (unsigned)getuid());
    if (for_write && have_cache && fstat(fd, &cur_sb) == 0 && rt_pg_same_file(&cur_sb, &cache_sb)) denied = true;

    /* Walk every directory component below the root without following symlinks. */
    const char *c = rest;
    for (;;) {
        while (*c == '/') ++c;
        const char *e = strchr(c, '/');
        if (!e) break; /* c is the leaf */
        size_t n = (size_t)(e - c);
        if (n == 0 || (n == 1 && c[0] == '.')) {
            c = e + 1;
            continue;
        }
        char comp[NAME_MAX + 1];
        if (n > NAME_MAX || (n == 2 && c[0] == '.' && c[1] == '.')) {
            close(fd);
            return false;
        }
        memcpy(comp, c, n);
        comp[n] = '\0';
        int nfd = openat(fd, comp, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        close(fd);
        if (nfd < 0) {
            *code = "ERR_IO";
            *msg = RT_PG_MSG_WALK;
            return false;
        }
        fd = nfd;
        if (fstat(fd, &cur_sb) == 0) {
            bool is_sess = have_sess && rt_pg_same_file(&cur_sb, &sess_sb);
            bool is_cache = have_cache && rt_pg_same_file(&cur_sb, &cache_sb);
            /* Another daemon's session dir (alien-ml-<uid>-<pid>-<nonce>, or its .alien-ml-init- template). */
            bool foreign = !is_sess && (strncmp(comp, sess_prefix, strlen(sess_prefix)) == 0 ||
                                        strncmp(comp, ".alien-ml-init-", 15) == 0);
            if (foreign) {
                close(fd);
                *code = "ERR_INVALID_ARG";
                *msg = RT_PG_MSG_DENY;
                return false;
            }
            if (for_write && (is_cache || strncmp(comp, "alien-ml-cache-", 15) == 0)) denied = true;
        }
        c = e + 1;
    }
    bool in_sess = have_sess && fstat(fd, &cur_sb) == 0 && rt_pg_same_file(&cur_sb, &sess_sb);
    ref->in_session = in_sess;
    if (for_write) {
        if (denied || rt_pg_reserved_leaf(leaf, in_sess)) {
            close(fd);
            *code = "ERR_INVALID_ARG";
            *msg = RT_PG_MSG_DENY;
            return false;
        }
    }
    ref->dirfd = fd;
    memcpy(ref->leaf, leaf, leaf_len + 1);
    *code = *msg = NULL;
    return true;
}

/* Length-bounded variant of rt_pg_resolve that explicitly rejects embedded NUL bytes. */
RT_PG_UNUSED static bool rt_pg_resolve_n(const RtState *st, const char *path, size_t plen, bool for_write,
                                         RtPathRef *ref, const char **code, const char **msg) {
    if (!path || plen == 0 || plen >= PATH_MAX || memchr(path, '\0', plen) != NULL) {
        ref->dirfd = -1;
        ref->leaf[0] = '\0';
        ref->unsafe = rt_pg_unsafe();
        ref->in_session = false;
        ref->owner = st;
        *code = "ERR_INVALID_ARG";
        *msg = RT_PG_MSG_POLICY;
        return false;
    }
    char copy[PATH_MAX];
    memcpy(copy, path, plen);
    copy[plen] = '\0';
    return rt_pg_resolve(st, copy, for_write, ref, code, msg);
}

/* Opens a resolved leaf read-only (O_NONBLOCK so a FIFO cannot wedge the daemon). Returns the fd or -1. */
RT_PG_UNUSED static int rt_pg_open_read(const RtPathRef *ref) {
    int flags = O_RDONLY | O_CLOEXEC | O_NONBLOCK | (ref->unsafe ? 0 : O_NOFOLLOW);
    return openat(ref->dirfd, ref->leaf, flags);
}

/* Creates the hidden temp file ".<leaf-prefix>.alien-tmp.<pid>.<tag>" next to the leaf (exclusive, 0600). Writes
 * its name to tmp and returns the fd, or -1. */
RT_PG_UNUSED static int rt_pg_create_tmp(const RtPathRef *ref, unsigned long long tag, char *tmp, size_t tmpsz) {
    int n = snprintf(tmp, tmpsz, ".%.32s.alien-tmp.%ld.%llu", ref->leaf, (long)getpid(), tag);
    if (n < 0 || (size_t)n >= tmpsz || (size_t)n > NAME_MAX) return -1;
    return openat(ref->dirfd, tmp, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
}

/* Atomically replaces the leaf with tmp. In confined mode the leaf must be absent or a regular file owned by our
 * euid. On failure the temp file is removed and msg says why (without errno detail). */
RT_PG_UNUSED static bool rt_pg_commit_tmp(const RtPathRef *ref, const char *tmp, const char **msg) {
    pthread_mutex_lock(&g_rt_pg_sess_mu);
    if (ref->in_session && rt_pg_session_find_locked(ref->owner, ref->leaf) < 0 && g_rt_pg_nsess >= RT_PG_MAX_SESSION_FILES) {
        pthread_mutex_unlock(&g_rt_pg_sess_mu);
        unlinkat(ref->dirfd, tmp, 0);
        *msg = "too many files in the session directory (64); use a path under an allowed root";
        return false;
    }
    if (!ref->unsafe) {
        struct stat sb;
        if (fstatat(ref->dirfd, ref->leaf, &sb, AT_SYMLINK_NOFOLLOW) == 0) {
            if (!S_ISREG(sb.st_mode) || sb.st_uid != geteuid()) {
                pthread_mutex_unlock(&g_rt_pg_sess_mu);
                unlinkat(ref->dirfd, tmp, 0);
                *msg = RT_PG_MSG_REPLACE;
                return false;
            }
        } else if (errno != ENOENT) {
            pthread_mutex_unlock(&g_rt_pg_sess_mu);
            unlinkat(ref->dirfd, tmp, 0);
            *msg = RT_PG_MSG_WALK;
            return false;
        }
    }
    if (renameat(ref->dirfd, tmp, ref->dirfd, ref->leaf) != 0) {
        pthread_mutex_unlock(&g_rt_pg_sess_mu);
        unlinkat(ref->dirfd, tmp, 0);
        *msg = RT_PG_MSG_REPLACE;
        return false;
    }
    if (ref->in_session && rt_pg_session_find_locked(ref->owner, ref->leaf) < 0) {
        g_rt_pg_sess_files[g_rt_pg_nsess].owner = ref->owner;
        memcpy(g_rt_pg_sess_files[g_rt_pg_nsess].leaf, ref->leaf, strlen(ref->leaf) + 1);
        g_rt_pg_nsess++;
    }
    pthread_mutex_unlock(&g_rt_pg_sess_mu);
    return true;
}

#endif /* ALIEN_ML_RT_PATH_GUARD_H */
