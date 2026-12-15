/*
 * examples/touch/native_eject_fs.c -- Atomic no-replace/exchange publisher
 * and component-wise O_NOFOLLOW | O_NONBLOCK asset tree copier for AlienTouch
 * native SwiftUI / Jetpack Compose codegen & eject mode.
 *
 * Commands:
 *   copy-assets <src_root> <dst_root>
 *   publish <staged_dir> <target_dir> [--force]
 *   publish-file <staged_file> <target_file> [--force]
 */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#if defined(__linux__)
#include <sys/syscall.h>
#ifndef RENAME_NOREPLACE
#define RENAME_NOREPLACE (1U << 0)
#endif
#ifndef RENAME_EXCHANGE
#define RENAME_EXCHANGE (1U << 1)
#endif
static int atomic_rename_noreplace(int pfd, const char *src, const char *dst) {
    return (int)syscall(SYS_renameat2, pfd, src, pfd, dst, (unsigned int)RENAME_NOREPLACE);
}
static int atomic_rename_exchange(int pfd, const char *src, const char *dst) {
    return (int)syscall(SYS_renameat2, pfd, src, pfd, dst, (unsigned int)RENAME_EXCHANGE);
}
#elif defined(__APPLE__)
#include <sys/stdio.h>
static int atomic_rename_noreplace(int pfd, const char *src, const char *dst) {
    return renameatx_np(pfd, src, pfd, dst, RENAME_EXCL);
}
static int atomic_rename_exchange(int pfd, const char *src, const char *dst) {
    return renameatx_np(pfd, src, pfd, dst, RENAME_SWAP);
}
#else
static int atomic_rename_noreplace(int pfd, const char *src, const char *dst) {
    (void)pfd; (void)src; (void)dst; errno = ENOTSUP; return -1;
}
static int atomic_rename_exchange(int pfd, const char *src, const char *dst) {
    (void)pfd; (void)src; (void)dst; errno = ENOTSUP; return -1;
}
#endif

static int open_dir_nofollow(int parent_fd, const char *name) {
    int fd = openat(parent_fd, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return -1;
    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISDIR(st.st_mode)) {
        close(fd);
        errno = ENOTDIR;
        return -1;
    }
    return fd;
}

static int copy_fd_regular(int src_fd, int dst_fd) {
    uint8_t buf[65536];
    for (;;) {
        ssize_t n = read(src_fd, buf, sizeof(buf));
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return 0;
        ssize_t off = 0;
        while (off < n) {
            ssize_t w = write(dst_fd, buf + off, (size_t)(n - off));
            if (w <= 0) {
                if (w < 0 && errno == EINTR) continue;
                if (w == 0) errno = EIO;
                return -1;
            }
            off += w;
        }
    }
}

static int copy_tree_fd(int src_dir_fd, int dst_dir_fd, dev_t dst_root_dev,
                        ino_t dst_root_ino, int depth) {
    if (depth > 64) {
        fprintf(stderr, "native_eject_fs: asset directory depth exceeds 64\n");
        return -1;
    }
    int dup_fd = dup(src_dir_fd);
    if (dup_fd < 0) return -1;
    DIR *dir = fdopendir(dup_fd);
    if (dir == NULL) {
        close(dup_fd);
        return -1;
    }
    int rc = 0;
    struct dirent *de;
    while ((errno = 0, de = readdir(dir)) != NULL) {
        const char *name = de->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
        if (name[0] == '.') continue;
        struct stat lst;
        if (fstatat(src_dir_fd, name, &lst, AT_SYMLINK_NOFOLLOW) != 0) {
            rc = -1;
            break;
        }
        if (S_ISLNK(lst.st_mode)) {
            fprintf(stderr, "native_eject_fs: refusing symlink in assets: %s\n", name);
            rc = -1;
            break;
        }
        if (S_ISDIR(lst.st_mode)) {
            int sub_src = open_dir_nofollow(src_dir_fd, name);
            if (sub_src < 0) {
                rc = -1;
                break;
            }
            struct stat subst;
            if (fstat(sub_src, &subst) != 0 ||
                (subst.st_dev == dst_root_dev && subst.st_ino == dst_root_ino)) {
                fprintf(stderr, "native_eject_fs: refusing recursive copy into destination inside assets root: %s\n", name);
                close(sub_src);
                rc = -1;
                break;
            }
            if (mkdirat(dst_dir_fd, name, 0755) != 0 && errno != EEXIST) {
                close(sub_src);
                rc = -1;
                break;
            }
            int sub_dst = open_dir_nofollow(dst_dir_fd, name);
            if (sub_dst < 0) {
                close(sub_src);
                rc = -1;
                break;
            }
            rc = copy_tree_fd(sub_src, sub_dst, dst_root_dev, dst_root_ino, depth + 1);
            if (rc == 0) (void)fsync(sub_dst);
            close(sub_dst);
            close(sub_src);
            if (rc != 0) break;
        } else if (S_ISREG(lst.st_mode)) {
            int sfd = openat(src_dir_fd, name, O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);
            if (sfd < 0) {
                rc = -1;
                break;
            }
            struct stat fst;
            if (fstat(sfd, &fst) != 0 || !S_ISREG(fst.st_mode)) {
                fprintf(stderr, "native_eject_fs: refusing non-regular asset: %s\n", name);
                close(sfd);
                rc = -1;
                break;
            }
            int dfd = openat(dst_dir_fd, name,
                             O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0644);
            if (dfd < 0) {
                close(sfd);
                rc = -1;
                break;
            }
            rc = copy_fd_regular(sfd, dfd);
            if (rc == 0 && fsync(dfd) != 0) rc = -1;
            if (close(dfd) != 0) rc = -1;
            close(sfd);
            if (rc != 0) break;
        } else {
            fprintf(stderr, "native_eject_fs: refusing special file in assets: %s\n", name);
            rc = -1;
            break;
        }
    }
    if (rc == 0 && errno != 0) rc = -1;
    closedir(dir);
    return rc;
}

static int sync_tree_fd(int dir_fd, int depth) {
    if (depth > 64) return -1;
    int dup_fd = dup(dir_fd);
    if (dup_fd < 0) return -1;
    DIR *dir = fdopendir(dup_fd);
    if (dir == NULL) {
        close(dup_fd);
        return -1;
    }
    int rc = 0;
    struct dirent *de;
    while ((errno = 0, de = readdir(dir)) != NULL) {
        const char *name = de->d_name;
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;
        struct stat st;
        if (fstatat(dir_fd, name, &st, AT_SYMLINK_NOFOLLOW) != 0) {
            rc = -1;
            break;
        }
        if (S_ISDIR(st.st_mode)) {
            int sub = open_dir_nofollow(dir_fd, name);
            if (sub < 0) {
                rc = -1;
                break;
            }
            rc = sync_tree_fd(sub, depth + 1);
            close(sub);
            if (rc != 0) break;
        } else if (S_ISREG(st.st_mode)) {
            int ffd = openat(dir_fd, name, O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);
            if (ffd < 0) {
                rc = -1;
                break;
            }
            struct stat fst;
            if (fstat(ffd, &fst) != 0 || !S_ISREG(fst.st_mode)) {
                fprintf(stderr, "native_eject_fs: refusing non-regular staged file: %s\n", name);
                close(ffd);
                rc = -1;
                break;
            }
            if (fsync(ffd) != 0) rc = -1;
            close(ffd);
            if (rc != 0) break;
        } else {
            fprintf(stderr, "native_eject_fs: refusing symlink or special file in staged dir: %s\n", name);
            rc = -1;
            break;
        }
    }
    if (rc == 0 && errno != 0) rc = -1;
    closedir(dir);
    if (rc == 0) (void)fsync(dir_fd);
    return rc;
}

static int remove_tree_at(int parent_fd, const char *name, int depth) {
    if (depth > 64) return -1;
    struct stat st;
    if (fstatat(parent_fd, name, &st, AT_SYMLINK_NOFOLLOW) != 0) {
        return (errno == ENOENT) ? 0 : -1;
    }
    if (!S_ISDIR(st.st_mode)) {
        return unlinkat(parent_fd, name, 0);
    }
    int dfd = open_dir_nofollow(parent_fd, name);
    if (dfd < 0) return -1;
    int dup_fd = dup(dfd);
    if (dup_fd < 0) {
        close(dfd);
        return -1;
    }
    DIR *dir = fdopendir(dup_fd);
    if (dir == NULL) {
        close(dup_fd);
        close(dfd);
        return -1;
    }
    int rc = 0;
    struct dirent *de;
    while ((errno = 0, de = readdir(dir)) != NULL) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        if (remove_tree_at(dfd, de->d_name, depth + 1) != 0) {
            rc = -1;
            break;
        }
    }
    if (rc == 0 && errno != 0) rc = -1;
    closedir(dir);
    close(dfd);
    if (rc != 0) return -1;
    return unlinkat(parent_fd, name, AT_REMOVEDIR);
}

static int split_parent_base(const char *path, char *parent_out, size_t pcap,
                             char *base_out, size_t bcap) {
    size_t len = strlen(path);
    while (len > 1 && path[len - 1] == '/') len--;
    if (len == 0) return -1;
    const char *slash = NULL;
    for (size_t i = 0; i < len; i++) {
        if (path[i] == '/') slash = path + i;
    }
    if (slash == NULL) {
        if (pcap < 2 || len >= bcap) return -1;
        strcpy(parent_out, ".");
        memcpy(base_out, path, len);
        base_out[len] = '\0';
    } else {
        size_t plen = (slash == path) ? 1 : (size_t)(slash - path);
        size_t blen = len - (size_t)(slash - path) - 1;
        if (blen == 0 || plen >= pcap || blen >= bcap) return -1;
        memcpy(parent_out, path, plen);
        parent_out[plen] = '\0';
        memcpy(base_out, slash + 1, blen);
        base_out[blen] = '\0';
    }
    if (strcmp(base_out, ".") == 0 || strcmp(base_out, "..") == 0) return -1;
    return 0;
}

/* Open an existing parent directory safely even on platforms where /tmp is an OS symlink. */
static int open_parent_dir(const char *dir_path) {
    int fd = open(dir_path, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0) return -1;
    struct stat st;
    if (fstat(fd, &st) != 0 || !S_ISDIR(st.st_mode)) {
        close(fd);
        errno = ENOTDIR;
        return -1;
    }
    return fd;
}

static int acquire_flock(int pfd, const char *lock_name) {
    for (int tries = 0; tries < 1024; tries++) {
        int lfd = openat(pfd, lock_name, O_RDWR | O_CREAT | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC, 0600);
        if (lfd < 0) return -1;
        while (flock(lfd, LOCK_EX | LOCK_NB) != 0) {
            if (errno == EINTR) continue;
            int saved = (errno == EWOULDBLOCK || errno == EAGAIN) ? EBUSY : errno;
            close(lfd);
            errno = saved;
            return -1;
        }
        struct stat fst, pst;
        if (fstat(lfd, &fst) == 0 &&
            S_ISREG(fst.st_mode) &&
            fstatat(pfd, lock_name, &pst, AT_SYMLINK_NOFOLLOW) == 0 &&
            S_ISREG(pst.st_mode) &&
            fst.st_dev == pst.st_dev && fst.st_ino == pst.st_ino) {
            return lfd;
        }
        (void)flock(lfd, LOCK_UN);
        close(lfd);
    }
    errno = EAGAIN;
    return -1;
}

/* Atomically open a directory leaf relative to its parent without following a leaf symlink.
 * Permits OS root symlinks above the leaf (e.g., /tmp -> /private/tmp), while binding
 * leaf symlink/directory validation directly to the returned descriptor (zero TOCTOU). */
static int open_dir_leaf_nofollow(const char *path, bool create_if_missing) {
    size_t plen = strlen(path);
    while (plen > 1 && path[plen - 1] == '/') plen--;
    if ((plen == 1 && (path[0] == '.' || path[0] == '/')) ||
        (plen == 2 && path[0] == '.' && path[1] == '.')) {
        char norm[4];
        memcpy(norm, path, plen);
        norm[plen] = '\0';
        int fd = open(norm, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (fd < 0) return -1;
        struct stat st;
        if (fstat(fd, &st) != 0) {
            int saved = errno;
            close(fd);
            errno = saved;
            return -1;
        }
        if (!S_ISDIR(st.st_mode)) {
            close(fd);
            errno = ENOTDIR;
            return -1;
        }
        return fd;
    }
    char parent[PATH_MAX], base[NAME_MAX + 1];
    if (split_parent_base(path, parent, sizeof(parent), base, sizeof(base)) != 0) {
        errno = EINVAL;
        return -1;
    }
    int pfd = open_parent_dir(parent);
    if (pfd < 0) return -1;
    if (create_if_missing) {
        if (mkdirat(pfd, base, 0755) != 0 && errno != EEXIST) {
            int saved = errno;
            close(pfd);
            errno = saved;
            return -1;
        }
    }
    int fd = openat(pfd, base, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    int saved = errno;
    close(pfd);
    if (fd < 0) {
        errno = saved;
        return -1;
    }
    struct stat st;
    if (fstat(fd, &st) != 0) {
        saved = errno;
        close(fd);
        errno = saved;
        return -1;
    }
    if (!S_ISDIR(st.st_mode)) {
        close(fd);
        errno = ENOTDIR;
        return -1;
    }
    return fd;
}

static int check_dst_not_inside_src(int src_fd, int dst_fd) {
    struct stat sst, cur_st;
    if (fstat(src_fd, &sst) != 0 || fstat(dst_fd, &cur_st) != 0) return -1;
    if (sst.st_dev == cur_st.st_dev && sst.st_ino == cur_st.st_ino) {
        errno = EINVAL;
        return -1;
    }
    int cur_fd = dup(dst_fd);
    if (cur_fd < 0) return -1;
    for (int step = 0; step < 256; step++) {
        int par_fd = openat(cur_fd, "..", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
        close(cur_fd);
        if (par_fd < 0) return 0;
        struct stat par_st;
        if (fstat(par_fd, &par_st) != 0) {
            close(par_fd);
            return -1;
        }
        if (par_st.st_dev == sst.st_dev && par_st.st_ino == sst.st_ino) {
            close(par_fd);
            errno = EINVAL;
            return -1;
        }
        if (par_st.st_dev == cur_st.st_dev && par_st.st_ino == cur_st.st_ino) {
            close(par_fd);
            return 0;
        }
        cur_st = par_st;
        cur_fd = par_fd;
    }
    close(cur_fd);
    return 0;
}

static int cmd_copy_assets(const char *src_root, const char *dst_root) {
    int sfd = open_dir_leaf_nofollow(src_root, false);
    if (sfd < 0) {
        fprintf(stderr, "native_eject_fs: invalid or symlink assets root %s: %s\n",
                src_root, strerror(errno));
        return 1;
    }
    int dfd = open_dir_leaf_nofollow(dst_root, true);
    if (dfd < 0) {
        fprintf(stderr, "native_eject_fs: cannot open dst assets dir %s: %s\n",
                dst_root, strerror(errno));
        close(sfd);
        return 1;
    }
    struct stat dst;
    if (fstat(dfd, &dst) != 0 || check_dst_not_inside_src(sfd, dfd) != 0) {
        fprintf(stderr, "native_eject_fs: refusing to copy assets root onto or inside itself: %s\n", dst_root);
        close(dfd);
        close(sfd);
        return 1;
    }
    int rc = copy_tree_fd(sfd, dfd, dst.st_dev, dst.st_ino, 0);
    if (rc == 0) (void)fsync(dfd);
    close(dfd);
    close(sfd);
    return (rc == 0) ? 0 : 1;
}

static int cmd_publish(const char *staged_dir, const char *target_dir, bool force) {
    char s_parent[PATH_MAX], s_base[NAME_MAX + 1];
    char t_parent[PATH_MAX], t_base[NAME_MAX + 1];
    if (split_parent_base(staged_dir, s_parent, sizeof(s_parent), s_base, sizeof(s_base)) != 0 ||
        split_parent_base(target_dir, t_parent, sizeof(t_parent), t_base, sizeof(t_base)) != 0) {
        fprintf(stderr, "native_eject_fs: invalid path argument\n");
        return 2;
    }
    if (strcmp(s_parent, t_parent) != 0) {
        fprintf(stderr, "native_eject_fs: staged dir and target dir must share parent directory\n");
        return 2;
    }
    int pfd = open_parent_dir(t_parent);
    if (pfd < 0) {
        fprintf(stderr, "native_eject_fs: cannot open parent dir %s: %s\n",
                t_parent, strerror(errno));
        return 1;
    }
    char lock_name[NAME_MAX + 32];
    int ln = snprintf(lock_name, sizeof(lock_name), ".%s.eject.lock", t_base);
    if (ln <= 0 || (size_t)ln >= sizeof(lock_name)) {
        close(pfd);
        return 2;
    }
    int lfd = acquire_flock(pfd, lock_name);
    if (lfd < 0) {
        fprintf(stderr, "native_eject_fs: lock %s failed: %s\n", lock_name, strerror(errno));
        close(pfd);
        return 1;
    }

    int exit_rc = 0;
    struct stat tst;
    bool target_exists = (fstatat(pfd, t_base, &tst, AT_SYMLINK_NOFOLLOW) == 0);
    if (!target_exists && errno != ENOENT) {
        fprintf(stderr, "native_eject_fs: cannot stat target %s: %s\n",
                target_dir, strerror(errno));
        exit_rc = 1;
    } else if (target_exists && (S_ISLNK(tst.st_mode) || !S_ISDIR(tst.st_mode))) {
        fprintf(stderr, "native_eject_fs: refusing symlink or non-directory target: %s\n",
                target_dir);
        exit_rc = 1;
    } else {
        int sfd = open_dir_nofollow(pfd, s_base);
        if (sfd < 0 || sync_tree_fd(sfd, 0) != 0) {
            if (sfd >= 0) close(sfd);
            fprintf(stderr, "native_eject_fs: staged dir sync failed\n");
            exit_rc = 1;
        } else {
            close(sfd);
            if (atomic_rename_noreplace(pfd, s_base, t_base) == 0) {
                if (fsync(pfd) != 0) {
                    fprintf(stderr, "native_eject_fs: durability error: rename succeeded for %s but parent fsync failed: %s\n",
                            target_dir, strerror(errno));
                    exit_rc = 3;
                } else {
                    exit_rc = 0;
                }
            } else if (!force) {
                fprintf(stderr, "native_eject_fs: atomic no-replace publish failed (%s): %s\n",
                        target_dir, strerror(errno));
                exit_rc = 1;
            } else if (errno == EEXIST) {
                if (atomic_rename_exchange(pfd, s_base, t_base) == 0) {
                    if (fsync(pfd) != 0) {
                        fprintf(stderr, "native_eject_fs: durability error: exchange succeeded for %s but parent fsync failed: %s\n",
                                target_dir, strerror(errno));
                        exit_rc = 3;
                    } else {
                        exit_rc = 0;
                    }
                    if (remove_tree_at(pfd, s_base, 0) != 0) {
                        fprintf(stderr, "native_eject_fs: warning: cleanup of swapped backup failed\n");
                    }
                } else {
                    fprintf(stderr, "native_eject_fs: atomic exchange failed (%s): %s\n",
                            target_dir, strerror(errno));
                    exit_rc = 1;
                }
            } else {
                fprintf(stderr, "native_eject_fs: atomic rename unsupported or failed: %s\n",
                        strerror(errno));
                exit_rc = 1;
            }
        }
    }

    (void)unlinkat(pfd, lock_name, 0);
    (void)flock(lfd, LOCK_UN);
    close(lfd);
    close(pfd);
    return exit_rc;
}

static int publish_staged_file_locked(int pfd, const char *s_base, const char *t_base,
                                      const char *target_file, bool force) {
    struct stat tst;
    bool target_exists = (fstatat(pfd, t_base, &tst, AT_SYMLINK_NOFOLLOW) == 0);
    if (!target_exists && errno != ENOENT) {
        return 1;
    }
    if (target_exists && (S_ISLNK(tst.st_mode) || !S_ISREG(tst.st_mode))) {
        fprintf(stderr, "native_eject_fs: refusing symlink or non-regular file target: %s\n",
                target_file);
        return 1;
    }
    if (atomic_rename_noreplace(pfd, s_base, t_base) == 0) {
        if (fsync(pfd) != 0) {
            fprintf(stderr, "native_eject_fs: durability error: rename succeeded for %s but parent fsync failed: %s\n",
                    target_file, strerror(errno));
            return 3;
        }
        return 0;
    }
    if (!force) {
        fprintf(stderr, "native_eject_fs: file already exists (use --force): %s\n", target_file);
        return 1;
    }
    if (renameat(pfd, s_base, pfd, t_base) == 0) {
        if (fsync(pfd) != 0) {
            fprintf(stderr, "native_eject_fs: durability error: replace succeeded for %s but parent fsync failed: %s\n",
                    target_file, strerror(errno));
            return 3;
        }
        return 0;
    }
    fprintf(stderr, "native_eject_fs: renameat failed (%s): %s\n", target_file, strerror(errno));
    return 1;
}

static int cmd_publish_file(const char *staged_file, const char *target_file, bool force) {
    char s_parent[PATH_MAX], s_base[NAME_MAX + 1];
    char t_parent[PATH_MAX], t_base[NAME_MAX + 1];
    if (split_parent_base(staged_file, s_parent, sizeof(s_parent), s_base, sizeof(s_base)) != 0 ||
        split_parent_base(target_file, t_parent, sizeof(t_parent), t_base, sizeof(t_base)) != 0) {
        fprintf(stderr, "native_eject_fs: invalid file path argument\n");
        return 2;
    }
    if (strcmp(s_parent, t_parent) != 0) {
        fprintf(stderr, "native_eject_fs: staged file and target file must share parent\n");
        return 2;
    }
    int pfd = open_parent_dir(t_parent);
    if (pfd < 0) {
        fprintf(stderr, "native_eject_fs: cannot open parent dir %s: %s\n",
                t_parent, strerror(errno));
        return 1;
    }
    char lock_name[NAME_MAX + 32];
    int ln = snprintf(lock_name, sizeof(lock_name), ".%s.eject.lock", t_base);
    if (ln <= 0 || (size_t)ln >= sizeof(lock_name)) {
        close(pfd);
        return 2;
    }
    int lfd = acquire_flock(pfd, lock_name);
    if (lfd < 0) {
        close(pfd);
        return 1;
    }
    int exit_rc = 1;
    int sfd = openat(pfd, s_base, O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);
    if (sfd < 0) {
        fprintf(stderr, "native_eject_fs: cannot open staged file %s: %s\n",
                staged_file, strerror(errno));
    } else {
        struct stat sst;
        if (fstat(sfd, &sst) != 0 || !S_ISREG(sst.st_mode)) {
            fprintf(stderr, "native_eject_fs: refusing symlink or non-regular staged file: %s\n",
                    staged_file);
            close(sfd);
        } else {
            int src = fsync(sfd);
            close(sfd);
            if (src == 0) {
                exit_rc = publish_staged_file_locked(pfd, s_base, t_base, target_file, force);
            } else {
                fprintf(stderr, "native_eject_fs: staged file fsync failed: %s\n", strerror(errno));
            }
        }
    }
    (void)unlinkat(pfd, lock_name, 0);
    (void)flock(lfd, LOCK_UN);
    close(lfd);
    close(pfd);
    return exit_rc;
}

static int cmd_write_file_atomic(const char *target_file, bool force) {
    char t_parent[PATH_MAX], t_base[NAME_MAX + 1];
    if (split_parent_base(target_file, t_parent, sizeof(t_parent), t_base, sizeof(t_base)) != 0) {
        fprintf(stderr, "native_eject_fs: invalid target file path\n");
        return 2;
    }
    int pfd = open_parent_dir(t_parent);
    if (pfd < 0) {
        fprintf(stderr, "native_eject_fs: cannot open parent dir %s: %s\n",
                t_parent, strerror(errno));
        return 1;
    }
    char lock_name[NAME_MAX + 32];
    int ln = snprintf(lock_name, sizeof(lock_name), ".%s.eject.lock", t_base);
    if (ln <= 0 || (size_t)ln >= sizeof(lock_name)) {
        close(pfd);
        return 2;
    }
    int lfd = acquire_flock(pfd, lock_name);
    if (lfd < 0) {
        close(pfd);
        return 1;
    }
    char s_base[NAME_MAX + 32];
    int sfd = -1;
    for (unsigned seq = 0; seq < 256; seq++) {
        int sn = snprintf(s_base, sizeof(s_base), ".%s.stage.%ld.%u",
                          t_base, (long)getpid(), seq);
        if (sn <= 0 || (size_t)sn >= sizeof(s_base)) break;
        sfd = openat(pfd, s_base, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0644);
        if (sfd >= 0) break;
        if (errno != EEXIST) break;
    }
    int exit_rc = 1;
    if (sfd >= 0) {
        unsigned char buf[16384];
        int wr_err = 0;
        for (;;) {
            ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
            if (n < 0) {
                if (errno == EINTR) continue;
                wr_err = 1;
                break;
            }
            if (n == 0) break;
            size_t off = 0;
            while (off < (size_t)n) {
                ssize_t w = write(sfd, buf + off, (size_t)n - off);
                if (w <= 0) {
                    if (w < 0 && errno == EINTR) continue;
                    wr_err = 1;
                    break;
                }
                off += (size_t)w;
            }
            if (wr_err) break;
        }
        if (!wr_err && fsync(sfd) == 0 && close(sfd) == 0) {
            sfd = -1;
            exit_rc = publish_staged_file_locked(pfd, s_base, t_base, target_file, force);
        } else {
            if (sfd >= 0) close(sfd);
            exit_rc = 1;
        }
        if (exit_rc != 0 && exit_rc != 3) (void)unlinkat(pfd, s_base, 0);
    }
    (void)unlinkat(pfd, lock_name, 0);
    (void)flock(lfd, LOCK_UN);
    close(lfd);
    close(pfd);
    return exit_rc;
}

int main(int argc, char **argv) {
    if (argc == 4 && strcmp(argv[1], "copy-assets") == 0) {
        return cmd_copy_assets(argv[2], argv[3]);
    }
    if ((argc == 4 || argc == 5) && strcmp(argv[1], "publish") == 0) {
        bool force = (argc == 5 && strcmp(argv[4], "--force") == 0);
        if (argc == 5 && !force) {
            fprintf(stderr, "native_eject_fs: unknown option: %s\n", argv[4]);
            return 2;
        }
        return cmd_publish(argv[2], argv[3], force);
    }
    if ((argc == 4 || argc == 5) && strcmp(argv[1], "publish-file") == 0) {
        bool force = (argc == 5 && strcmp(argv[4], "--force") == 0);
        if (argc == 5 && !force) {
            fprintf(stderr, "native_eject_fs: unknown option: %s\n", argv[4]);
            return 2;
        }
        return cmd_publish_file(argv[2], argv[3], force);
    }
    if ((argc == 3 || argc == 4) && strcmp(argv[1], "write-file-atomic") == 0) {
        bool force = (argc == 4 && strcmp(argv[3], "--force") == 0);
        if (argc == 4 && !force) {
            fprintf(stderr, "native_eject_fs: unknown option: %s\n", argv[3]);
            return 2;
        }
        return cmd_write_file_atomic(argv[2], force);
    }
    fprintf(stderr, "usage: native_eject_fs <copy-assets|publish|publish-file|write-file-atomic> ...\n");
    return 2;
}
