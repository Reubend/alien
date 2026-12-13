// [Alien pure view (rust) | 223 fns, 0 structs | 96 effectful]
// effects: sys-exec=5, io=2
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Fold an ASCII uppercase byte (A-Z) to lowercase (a-z).
pub fn xac_ascii_tolower(c: i64) -> i64 {
    if ((c >= 65) && (c <= 90)) {
        al_wrap((c + 32))
    } else {
        c
    }
}

/// Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token.
pub fn xac_match_defmacro_at_p(s: String, i: i64, n: i64) -> bool {
    if (al_wrap((i + 8)) <= n) {
        if (xac_ascii_tolower(al_at(s, i)) == 100) {
            if (xac_ascii_tolower(al_at(s, al_wrap((i + 1)))) == 101) {
                if (xac_ascii_tolower(al_at(s, al_wrap((i + 2)))) == 102) {
                    if (xac_ascii_tolower(al_at(s, al_wrap((i + 3)))) == 109) {
                        if (xac_ascii_tolower(al_at(s, al_wrap((i + 4)))) == 97) {
                            if (xac_ascii_tolower(al_at(s, al_wrap((i + 5)))) == 99) {
                                if (xac_ascii_tolower(al_at(s, al_wrap((i + 6)))) == 114) {
                                    if (xac_ascii_tolower(al_at(s, al_wrap((i + 7)))) == 111) {
                                        (if (al_wrap((i + 8)) == n) { true } else { xac_is_delim(al_at(s, al_wrap((i + 8)))) })
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Decode a backslash escape character inside a '|...|' escaped Alien symbol.
pub fn xac_bar_unesc_char(c: i64) -> i64 {
    if (c == 110) {
        10
    } else if (c == 116) {
        9
    } else if (c == 114) {
        13
    } else if (c == 34) {
        34
    } else if (c == 92) {
        92
    } else {
        c
    }
}

/// Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'.
pub fn xac_defmacro_byte(pos: i64) -> i64 {
    if (pos == 0) {
        100
    } else if (pos == 1) {
        101
    } else if (pos == 2) {
        102
    } else if (pos == 3) {
        109
    } else if (pos == 4) {
        97
    } else if (pos == 5) {
        99
    } else if (pos == 6) {
        114
    } else if (pos == 7) {
        111
    } else {
        -1
    }
}

/// Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'.
pub fn xac_scan_bar_defmacro(s: String, idx: i64, n: i64, pos: i64, ok: bool) -> (bool, i64) {
    if (idx >= n) {
        cons(None, n)
    } else {
        let cc = al_at(s, idx);
        if (cc == 124) {
            cons((if al_truthy(&(ok)) { (pos == 8) } else { None }), al_wrap((idx + 1)))
        } else if (cc == 92) {
            if (al_wrap((idx + 1)) >= n) {
                cons(None, n)
            } else {
                let uc = xac_bar_unesc_char(al_at(s, al_wrap((idx + 1))));
                let nok = if al_truthy(&(ok)) {
                    ((pos < 8) && (xac_ascii_tolower(uc) == xac_defmacro_byte(pos)))
                } else {
                    None
                };
                xac_scan_bar_defmacro(s, al_wrap((idx + 2)), n, al_wrap((pos + 1)), nok)
            }
        } else {
            let nok = if al_truthy(&(ok)) {
                ((pos < 8) && (xac_ascii_tolower(cc) == xac_defmacro_byte(pos)))
            } else {
                None
            };
            xac_scan_bar_defmacro(s, al_wrap((idx + 1)), n, al_wrap((pos + 1)), nok)
        }
    }
}

/// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token.
pub fn xac_may_have_defmacro_loop(s: String, i: i64, n: i64, prev_delim: bool) -> bool {
    if (i >= n) {
        None
    } else {
        let cc = al_at(s, i);
        if (cc == 59) {
            xac_may_have_defmacro_loop(s, xac_skip_comment(s, al_wrap((i + 1)), n), n, true)
        } else if (cc == 34) {
            xac_may_have_defmacro_loop(s, xac_skip_str_bytes(s, al_wrap((i + 1)), n), n, true)
        } else if (al_truthy(&(prev_delim)) && (cc == 124)) {
            let res = xac_scan_bar_defmacro(s, al_wrap((i + 1)), n, 0, true);
            if al_truthy(&(head(res))) {
                true
            } else {
                xac_may_have_defmacro_loop(s, tail(res), n, true)
            }
        } else if al_truthy(&(xac_is_delim(cc))) {
            xac_may_have_defmacro_loop(s, al_wrap((i + 1)), n, true)
        } else if (al_truthy(&(prev_delim)) && al_truthy(&(xac_match_defmacro_at_p(s, i, n)))) {
            true
        } else {
            xac_may_have_defmacro_loop(s, al_wrap((i + 1)), n, None)
        }
    }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
pub fn xac_skip_shebang(s: String, n: i64) -> i64 {
    if ((n >= 2) && (al_at(s, 0) == 35) && (al_at(s, 1) == 33)) {
        let nl = bytes_find_byte(s, 2, 10);
        if (nl < 0) {
            n
        } else {
            al_wrap((nl + 1))
        }
    } else {
        0
    }
}

/// Conservative fast check determining whether a source file may contain a defmacro form needing expansion.
pub fn xac_may_have_defmacro_p(s: Val) -> bool {
    if s.is_none() {
        None
    } else if ((bytes_find_byte(s, 0, 124) < 0) && (string_find(string_downcase(s), "defmacro", 0) < 0)) {
        None
    } else {
        let n = s.len();
        xac_may_have_defmacro_loop(s, xac_skip_shebang(s, n), n, true)
    }
}

/// Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_cache_enabled_p(opts: XacOpts) -> bool {
    if al_truthy(&(opts.get("no-macro-cache"))) {
        None
    } else {
        let eb = xac_read_proc_env();
        (
            (!(xac_env_in_buf(eb, "NO_CACHE") == "1")) &&
            (
                (!(xac_env_in_buf(eb, "ALIEN_NO_MACRO_CACHE") == "1")) &&
                (
                    (!(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE") == "1")) &&
                    (!(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE") == "1"))
                )
            )
        )
    }
}

/// Treat an empty override as unset so cache directory precedence is unambiguous.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_cache_env(name: String) -> Val {
    let value = xac_getenv(name);
    if (al_truthy(&(value)) && (value.len() > 0)) {
        value
    } else {
        None
    }
}

/// Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
/// Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
/// Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
/// `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_cache_roots() -> Vec<Val> {
    let direct = xac_macro_cache_env("ALIEN_MACRO_CACHE");
    if al_truthy(&(direct)) {
        if al_truthy(&(xac_abs_path_p(direct))) {
            vec![cons(direct, None)]
        } else {
            None
        }
    } else {
        let derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE");
        if al_truthy(&(derived)) {
            if al_truthy(&(xac_abs_path_p(derived))) {
                vec![cons(xac_path_join(derived, "macros"), true)]
            } else {
                None
            }
        } else {
            let xdg = xac_macro_cache_env("XDG_CACHE_HOME");
            if al_truthy(&(xac_abs_path_p(xdg))) {
                vec![cons(xac_path_join(xdg, "alien-macros"), None)]
            } else {
                let home = xac_macro_cache_env("HOME");
                let rt = xac_macro_cache_env("XDG_RUNTIME_DIR");
                let c2 = if al_truthy(&(xac_abs_path_p(rt))) {
                    vec![cons(xac_path_join(rt, "alien-macros"), None)]
                } else {
                    None
                };
                let c1 = if al_truthy(&(xac_abs_path_p(home))) {
                    cons(
                        cons(xac_path_join(home, ".cache/alien-macros"), true),
                        cons(cons(xac_path_join(home, ".alien-macros"), None), c2)
                    )
                } else {
                    c2
                };
                c1
            }
        }
    }
}

/// Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
/// a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
// local
// !caps: (!fs-ro !try)
fn xac_macro_cache_dac_p() -> bool {
    let r = xa_try(
        (|| {
            read_file("/proc/self/status")
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        let s = al_at(r, 1);
        let i = string_find(s, "\nCapEff:\t", 0);
        let end = (if (i < 0) { -1 } else { bytes_find_byte(s, al_wrap((i + 9)), 10) });
        if (end == al_wrap((i + 25))) {
            if (i >= 0) {
                {
                    let c = al_at(s, al_wrap((end - 1)));
                    ((c == 48) || ((c == 49) || ((c == 56) || (c == 57))))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify every directory component, returning the first missing path if safe to create.
/// A standard sticky temp directory must be followed by a private, searchable directory.
// local
// !caps: (!fs-ro !try)
fn xac_macro_dir_state(parent: String, segs: XacStrlist, sticky: bool) -> Val {
    let dir = xac_path_join(parent, head(segs));
    let st = xac_try_lstat(dir);
    if st.is_none() {
        dir
    } else {
        let mode = nth(2, st);
        if (!(al_truthy(&(nth(3, st))))) {
            sym("unsafe")
        } else if ((al_truthy(&(sticky)) || tail(segs).is_none()) &&
            (!(((mode & 4095) == 448) && al_truthy(&(xac_try_lstat(concat(dir, "/."))))))) {
            sym("unsafe")
        } else if tail(segs).is_none() {
            sym("ready")
        } else if ((mode & 18) == 0) {
            xac_macro_dir_state(dir, tail(segs), None)
        } else if (((dir == "/tmp") || (dir == "/var/tmp") || (dir == "/dev/shm")) &&
            (!((mode & 512) == 0)) &&
            al_truthy(&(xac_protected_symlinks_p()))) {
            xac_macro_dir_state(dir, tail(segs), true)
        } else {
            sym("unsafe")
        }
    }
}

/// Create one component at a time; never chmod or mark an existing user directory.
// local
// !caps: !exec
fn xac_macro_create_dir(dir: String, leaf: bool) -> Val {
    sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
            "_",
            dir,
            (if al_truthy(&(leaf)) { "yes" } else { "no" })
        ],
        ""
    )
}

/// Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_ensure_dir(dir: String, segs: XacStrlist, make_parent: bool) -> Val {
    let state = xac_macro_dir_state("/", segs, None);
    if al_eq(state, sym("ready")) {
        dir
    } else if (state == dir) {
        xa_try(
            (|| {
                xac_macro_create_dir(dir, true)
            })
        );
        if al_eq(xac_macro_dir_state("/", segs, None), sym("ready")) {
            dir
        } else {
            None
        }
    } else if (al_truthy(&(make_parent)) && (state == xac_path_parent(dir))) {
        xa_try(
            (|| {
                xac_macro_create_dir(state, None)
            })
        );
        xac_macro_ensure_dir(dir, segs, None)
    } else {
        None
    }
}

/// Try each `(abs-path . make-parent)` candidate in order until one passes every safety check.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_try_roots(roots: Vec<Val>) -> Val {
    if roots.is_none() {
        None
    } else {
        let root = head(roots);
        let abs_2 = head(root);
        let segs = xac_split_path_segs(abs_2);
        let ready = if (al_truthy(&(segs)) &&
                (!al_truthy(&(xac_has_bad_path_ctrl_p(abs_2)))) &&
                (!al_truthy(&(xac_has_dot_seg_p(segs))))) {
            xac_macro_ensure_dir(concat("/", string_join(segs, "/")), segs, tail(root))
        } else {
            None
        };
        if al_truthy(&(ready)) {
            ready
        } else {
            xac_macro_try_roots(tail(roots))
        }
    }
}

/// Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_cache_dir(opts: XacOpts) -> Val {
    if (al_truthy(&(xac_macro_cache_enabled_p(opts))) && al_truthy(&(xac_macro_cache_dac_p()))) {
        xac_macro_try_roots(xac_macro_cache_roots())
    } else {
        None
    }
}

/// Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars.
// local
fn xac_macro_hex_loop(raw: String, i: i64, acc: XacStrlist) -> String {
    if (i == 32) {
        bytes_concat(reverse(acc))
    } else {
        let b = al_at(raw, i);
        xac_macro_hex_loop(raw, al_wrap((i + 1)), cons(xac_hex_nibble((b & 15)), cons(xac_hex_nibble((b >> 4)), acc)))
    }
}

/// Format the SHA-256 of source bytes without delegating to a subprocess.
pub fn xac_macro_digest(src: String) -> String {
    xac_macro_hex_loop(sha256(src), 0, None)
}

/// Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`).
// local
fn xac_macro_hex64_loop(s: String, i: i64) -> bool {
    if (i == 64) {
        true
    } else {
        let c = al_at(s, i);
        if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102))) {
            xac_macro_hex64_loop(s, al_wrap((i + 1)))
        } else {
            None
        }
    }
}

/// Split stdout lines from a batched stat invocation, ignoring a single trailing newline.
// local
fn xac_stat_split_lines(s: String, i: i64, n: i64, acc: XacStrlist) -> XacStrlist {
    if (i >= n) {
        reverse(acc)
    } else {
        let nl = bytes_find_byte(s, i, 10);
        let end = (if (nl < 0) { n } else { nl });
        let ln = xac_trim((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        xac_stat_split_lines(s, (if (nl < 0) { n } else { al_wrap((nl + 1)) }), n, cons(ln, acc))
    }
}

/// Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_stat_fps(paths: XacStrlist) -> Val {
    if paths.is_none() {
        None
    } else {
        let cmd = if al_truthy(&(xac_host_is_macos_p())) {
            append(vec!["/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"], paths)
        } else {
            append(vec!["/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"], paths)
        };
        let ex = sys_exec(cmd, "");
        if (!(head(ex) == 0)) {
            None
        } else {
            let raw = nth(1, ex);
            let lines = xac_stat_split_lines(raw, 0, raw.len(), None);
            if (lines.len() == paths.len()) {
                lines
            } else {
                None
            }
        }
    }
}

/// Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode.
// local
// !caps: (!fs-ro !exec !try)
fn xac_macro_compiler_stat_fp(path: String) -> Val {
    let lines = xac_macro_stat_fps(vec![path]);
    if (pairp(lines) && (head(lines).len() > 0)) {
        head(lines)
    } else {
        None
    }
}

/// Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption.
// local
// !caps: (!fs-ro !try)
fn xac_macro_read_comp_sha(cf: String) -> Val {
    let st = xac_try_lstat(cf);
    if (al_truthy(&(st)) && (nth(2, st) == 33152) && (head(st) == 64)) {
        let r = xa_try(
            (|| {
                read_file(cf)
            })
        );
        if (al_eq(al_at(r, 0), sym("ok")) &&
            stringp(al_at(r, 1)) &&
            ((al_at(r, 1)).len() == 64) &&
            al_truthy(&(xac_macro_hex64_loop(al_at(r, 1), 0)))) {
            al_at(r, 1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning.
// local
fn xac_macro_comp_files(names: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let ok = if (name.len() == 76) {
            if al_truthy(&(xac_starts_with_p(name, "comp_"))) {
                if al_truthy(&(xac_str_ends_with_p(name, ".sha256"))) {
                    xac_macro_hex64_loop((&name[5..69] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xac_macro_comp_files(tail(names), (if al_truthy(&(ok)) { cons(name, acc) } else { acc }))
    }
}

/// Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`.
// local
// !caps: !fs
fn xac_macro_prune_comp_loop(dir: String, files: XacStrlist, keep: String, excess: i64) -> Val {
    if (files.is_none() || (excess <= 0)) {
        None
    } else {
        let p = xac_path_join(dir, head(files));
        let rm = (if (p == keep) { 0 } else { (if al_truthy(&(sys_unlink(p))) { 1 } else { 0 }) });
        xac_macro_prune_comp_loop(dir, tail(files), keep, al_wrap((excess - rm)))
    }
}

/// Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16.
// local
// !caps: (!fs !try)
fn xac_macro_publish_comp_sha(dir: String, cf: String, digest: String) -> Val {
    let id = xac_read_proc_uuid();
    if al_truthy(&(id)) {
        let tmp = xac_path_join(dir, concat(".tmp.", id, ".sha256"));
        let _ = xa_try(
            (|| {
                if (al_truthy(&(bytes_write_file(digest, tmp, 384))) && al_truthy(&(sys_rename(tmp, cf)))) {
                    let cfs = xac_macro_comp_files(sys_readdir(dir), None);
                    let n = cfs.len();
                    if (n > 16) {
                        xac_macro_prune_comp_loop(dir, cfs, cf, al_wrap((n - 16)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            })
        );
        sys_unlink(tmp);
        None
    } else {
        None
    }
}

/// Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
/// binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
/// reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
// local
// !caps: (!fs !exec !try)
fn xac_macro_compiler_digest_fp(dir: String, path: String, size: i64, pre_sfp: Val) -> Val {
    let r = xa_try(
        (|| {
            if (size <= 262144) {
                let body = read_file(path);
                if (body.len() == size) {
                    xac_macro_digest(body)
                } else {
                    None
                }
            } else {
                let sfp = if (stringp(pre_sfp) && (pre_sfp.len() > 0)) {
                    pre_sfp
                } else {
                    xac_macro_compiler_stat_fp(path)
                };
                if sfp.is_none() {
                    None
                } else if (size > 67108864) {
                    concat("stat:", sfp)
                } else {
                    let cf = xac_path_join(
                        dir,
                        concat("comp_", xac_macro_digest(concat("comp-sha-v1\n", path, "\n", sfp)), ".sha256")
                    );
                    let hit = xac_macro_read_comp_sha(cf);
                    if stringp(hit) {
                        hit
                    } else {
                        let body = read_file(path);
                        if ((body.len() == size) && (sfp == xac_macro_compiler_stat_fp(path))) {
                            let h = xac_macro_digest(body);
                            xac_macro_publish_comp_sha(dir, cf, h);
                            h
                        } else {
                            None
                        }
                    }
                }
            }
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint.
// local
// !caps: (!fs !exec !try)
fn xac_macro_compiler_digest(dir: String, path: String, size: i64) -> Val {
    xac_macro_compiler_digest_fp(dir, path, size, None)
}

/// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
/// optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
// local
// !caps: (!fs !exec !try)
fn xac_macro_context_with(opts: XacOpts, compiler: String, pre_comp: Val) -> Val {
    let dir = xac_macro_cache_dir(opts);
    let reuse = if al_truthy(&(dir)) {
        if al_truthy(&(pre_comp)) {
            (
                stringp(al_at(pre_comp, 0)) &&
                (stringp(al_at(pre_comp, 2)) && (al_at(pre_comp, 1) == xac_try_stat(al_at(pre_comp, 0))))
            )
        } else {
            None
        }
    } else {
        None
    };
    let path = (if dir.is_none() { None } else { (if al_truthy(&(reuse)) { al_at(pre_comp, 0) } else { xac_realpath(compiler) }) });
    let st = (if path.is_none() { None } else { (if al_truthy(&(reuse)) { al_at(pre_comp, 1) } else { xac_try_stat(path) }) });
    let digest = (if st.is_none() { None } else { (if al_truthy(&(reuse)) { al_at(pre_comp, 2) } else { (if al_truthy(&(xac_stat_regular_p(st))) { xac_macro_compiler_digest(dir, path, head(st)) } else { None }) }) });
    let mode = (if al_truthy(&(opts.get("acr"))) { "acr" } else { "stock" });
    if (al_truthy(&(digest)) && (st == xac_try_stat(path))) {
        cons(dir, format_sexp(vec![path, st, digest, mode]))
    } else {
        None
    }
}

/// Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
/// Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
// local
// !caps: (!fs !exec !try)
fn xac_macro_context(opts: XacOpts, compiler: String) -> Val {
    xac_macro_context_with(opts, compiler, None)
}

/// Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct.
// local
fn xac_macro_key(ctx: Val, kind: String, src: String) -> String {
    xac_macro_digest(concat((if (kind == "prog") { "alien-macro-cache-v7\n" } else { "alien-macro-cache-v5\n" }), kind, "\n", tail(ctx), "\n", src))
}

/// Give an entry's payload and sidecar the same basename.
// local
fn xac_macro_entry(ctx: Val, kind: String, key: String) -> String {
    xac_path_join(head(ctx), concat(kind, "_", key))
}

/// Verify a private regular payload and its exact digest; return bytes, never an unchecked path.
// local
// !caps: (!fs-ro !try)
fn xac_macro_read(entry: String) -> Val {
    let src = concat(entry, ".aln");
    let sum_2 = concat(entry, ".sha256");
    let ss = xac_try_lstat(sum_2);
    let ps = if (al_truthy(&(ss)) && (nth(2, ss) == 33152) && (head(ss) == 64)) {
        xac_try_lstat(src)
    } else {
        None
    };
    if (al_truthy(&(ps)) && (nth(2, ps) == 33152) && (head(ps) <= 33554432)) {
        let r = xa_try(
            (|| {
                let body = read_file(src);
                if (read_file(sum_2) == xac_macro_digest(body)) {
                    body
                } else {
                    None
                }
            })
        );
        if al_eq(al_at(r, 0), sym("ok")) {
            al_at(r, 1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Identify only entries in this cache's namespace for best-effort bounded pruning.
// local
fn xac_macro_prune_stems(names: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let n = name.len();
        let suffix = (if al_truthy(&(xac_str_ends_with_p(name, ".aln"))) { 4 } else { (if al_truthy(&(xac_str_ends_with_p(name, ".sha256"))) { 7 } else { 0 }) });
        let stem = (&name[0..al_wrap((n - suffix))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let valid = if (suffix > 0) {
            if al_truthy(&(al_or(
                    (if (stem.len() == 68) { xac_starts_with_p(stem, "mod_") } else { None }),
                    || if (stem.len() == 69) {
                        al_or(xac_starts_with_p(stem, "skip_"), || xac_starts_with_p(stem, "prog_"))
                    } else {
                        None
                    }
                ))) {
                xac_uuid_chars_p(stem, al_wrap((stem.len() - 64)), stem.len())
            } else {
                None
            }
        } else {
            None
        };
        xac_macro_prune_stems(tail(names), (if al_truthy(&(valid)) { cons(stem, acc) } else { acc }))
    }
}

/// Remove cache pairs when the number of artifact files exceeds twice the entry budget.
// local
// !caps: !fs
fn xac_macro_prune_loop(dir: String, stems: XacStrlist, keep: String, excess: i64) -> Val {
    if (stems.is_none() || (excess <= 0)) {
        None
    } else {
        let entry = xac_path_join(dir, head(stems));
        let removed = if (entry == keep) {
            0
        } else {
            al_wrap(((if al_truthy(&(sys_unlink(concat(entry, ".aln")))) { 1 } else { 0 }) + (if al_truthy(&(sys_unlink(concat(entry, ".sha256")))) { 1 } else { 0 })))
        };
        xac_macro_prune_loop(dir, tail(stems), keep, al_wrap((excess - removed)))
    }
}

/// Reap only regular staging files in our namespace that predate this publication by at least a day.
// local
// !caps: (!fs !try)
fn xac_macro_prune_temps(dir: String, names: XacStrlist, cutoff: i64) -> Val {
    if names.is_none() {
        None
    } else {
        let name = head(names);
        let n = name.len();
        let end = (if al_truthy(&(xac_str_ends_with_p(name, ".aln"))) { al_wrap((n - 4)) } else { (if al_truthy(&(xac_str_ends_with_p(name, ".sha256"))) { al_wrap((n - 7)) } else { 0 }) });
        if ((end >= 41) &&
            (end <= 69) &&
            al_truthy(&(xac_starts_with_p(name, ".tmp."))) &&
            al_truthy(&(xac_uuid_chars_p(name, 5, end)))) {
            let path = xac_path_join(dir, name);
            let st = xac_try_lstat(path);
            if (al_truthy(&(xac_stat_regular_p(st))) && (nth(1, st) < cutoff)) {
                sys_unlink(path);
            }
        }
        xac_macro_prune_temps(dir, tail(names), cutoff)
    }
}

/// Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers.
// local
// !caps: (!fs !try)
fn xac_macro_publish(ctx: Val, entry: String, body: String) -> Val {
    let id = (if (body.len() <= 33554432) { xac_read_proc_uuid() } else { None });
    if al_truthy(&(id)) {
        let dir = head(ctx);
        let tmp = xac_path_join(dir, concat(".tmp.", id));
        let s = concat(tmp, ".sha256");
        let p = concat(tmp, ".aln");
        let _ = xa_try(
            (|| {
                if (al_truthy(&(bytes_write_file(xac_macro_digest(body), s, 384))) &&
                    al_truthy(&(bytes_write_file(body, p, 384))) &&
                    al_truthy(&(sys_rename(s, concat(entry, ".sha256")))) &&
                    al_truthy(&(sys_rename(p, concat(entry, ".aln"))))) {
                    let names = sys_readdir(dir);
                    let published = xac_try_lstat(concat(entry, ".aln"));
                    let stems = xac_macro_prune_stems(names, None);
                    let n = stems.len();
                    if al_truthy(&(published)) {
                        xac_macro_prune_temps(dir, names, (nth(1, published) - 86400));
                    }
                    if (n > 1024) {
                        xac_macro_prune_loop(dir, stems, entry, al_wrap((n - 1024)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            })
        );
        sys_unlink(s);
        sys_unlink(p);
        None
    } else {
        None
    }
}

/// Delete only private staging files or directories. Cache entries are never passed to cleanup.
// !caps: (!fs !exec !try)
pub fn xac_cleanup_source_stage(pair: Val) -> Val {
    if al_truthy(&(pair)) {
        let tok = head(pair);
        if al_eq(tok, sym("file")) {
            let _ = xa_try(
                (|| {
                    sys_unlink(tail(pair))
                })
            );
            None
        } else {
            xac_rm_temp_dir(tok)
        }
    } else {
        None
    }
}

/// Snapshot source in private staging so a later cache replacement or prune cannot change compiler input.
// !caps: (!fs !exec !try)
pub fn xac_stage_source(src: String) -> XacResult<Val> {
    let sf = xac_alloc_staging_file(xac_tmp_base(), src);
    if al_truthy(&(sf)) {
        cons(true, sf)
    } else {
        xac_let_ok_with(
            e(cons(None, e)),
            dir(xac_mktemp_dir("xa_cli_src"))(),
            {
                let path = xac_path_join(dir, "source.aln");
                let r = xa_try(
                    (|| {
                        bytes_write_file(src, path, 384)
                    })
                );
                if al_eq(al_at(r, 0), sym("ok")) {
                    cons(true, cons(dir, path))
                } else {
                    xac_rm_temp_dir(dir);
                    cons(None, "cannot write temporary source")
                }
            }
        )
    }
}

/// Run the native pure macro expander, preserving the subprocess's status and diagnostics.
// local
// !caps: !exec
fn xac_macro_run(runner: Val, entry: String, path: String) -> Val {
    sys_exec(
        append(head(runner), vec![tail(runner), "--call", entry, "--aln-file-arg", path, "--raw"]),
        ""
    )
}

/// Expand the exact bytes used as the cache key, not an input path that may have changed.
// local
// !caps: (!fs !exec !try)
fn xac_macro_run_snapshot(runner: Val, entry: String, src: String) -> Val {
    let st = xac_stage_source(src);
    if al_truthy(&(head(st))) {
        let pair = tail(st);
        let r = xa_try(
            (|| {
                xac_macro_run(runner, entry, tail(pair))
            })
        );
        xac_cleanup_source_stage(pair);
        if al_eq(al_at(r, 0), sym("ok")) {
            al_at(r, 1)
        } else {
            vec![1, "", format_sexp(al_at(r, 1))]
        }
    } else {
        vec![1, "", tail(st)]
    }
}

/// Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`.
// local
fn xac_t2_exported_macs(hdrs: Vec<Val>, mset: XacStrset, acc: XacStrlist) -> XacStrlist {
    if (hdrs.is_none() || (mset.len() == 0)) {
        acc
    } else {
        let h = head(hdrs);
        if (pairp(h) && symbolp(head(h)) && (string_downcase(head(h).to_string()) == "export")) {
            let syms = tail(h);
            if (pairp(syms) && symbolp(head(syms)) && (head(syms).to_string() == "*")) {
                map_keys(mset)
            } else {
                xac_t2_exported_macs(tail(hdrs), mset, xac_t2_filter_macs(syms, mset, acc))
            }
        } else {
            xac_t2_exported_macs(tail(hdrs), mset, acc)
        }
    }
}

/// Keep symbols in `syms` that belong to `mset`.
// local
fn xac_t2_filter_macs(syms: Val, mset: XacStrset, acc: XacStrlist) -> XacStrlist {
    if (!pairp(syms)) {
        acc
    } else {
        let s = head(syms);
        xac_t2_filter_macs(tail(syms), mset, if (symbolp(s) && (!s.is_none()) && mset.contains_key(string_downcase(s.to_string()))) {
            cons(string_downcase(s.to_string()), acc)
        } else {
            acc
        })
    }
}

/// Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`.
// local
fn xac_t2_put_mac_targets(ms: XacStrlist, pfx: String, only_set: Val, acc: XacStrset) -> XacStrset {
    if ms.is_none() {
        acc
    } else {
        let m = head(ms);
        let keep = (only_set.is_none() || only_set.contains_key(m));
        let k = (if (pfx.len() == 0) { m } else { concat(pfx, "/", m) });
        xac_t2_put_mac_targets(tail(ms), pfx, only_set, (if al_truthy(&(keep)) { map_put(acc, k, true) } else { acc }))
    }
}

/// Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis.
// local
fn xac_t2_imp_opts(opts: Val, alias: Val, only_set: Val) -> (Val, Val) {
    if (!(pairp(opts) && symbolp(head(opts)) && pairp(tail(opts)))) {
        cons(alias, only_set)
    } else {
        let k = string_downcase(head(opts).to_string());
        if ((k == ":as") && symbolp(head(tail(opts))) && (!head(tail(opts)).is_none())) {
            xac_t2_imp_opts(tail(tail(opts)), string_downcase(head(tail(opts)).to_string()), only_set)
        } else if (k == ":only") {
            xac_t2_imp_opts(tail(tail(opts)), alias, xac_mac_add_sym_list(head(tail(opts)), HashMap::new()))
        } else {
            xac_t2_imp_opts(tail(tail(opts)), alias, only_set)
        }
    }
}

/// Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`.
// local
fn xac_t2_imp_targets(hdrs: Vec<Val>, exp_macs: HashMap<String, XacStrlist>, acc: XacStrset) -> XacStrset {
    if hdrs.is_none() {
        acc
    } else {
        let h = head(hdrs);
        if (pairp(h) &&
            symbolp(head(h)) &&
            (string_downcase(head(h).to_string()) == "import") &&
            pairp(tail(h)) &&
            symbolp(head(tail(h))) &&
            (!head(tail(h)).is_none())) {
            let dname = string_downcase(head(tail(h)).to_string());
            if (!exp_macs.contains_key(dname)) {
                xac_t2_imp_targets(tail(hdrs), exp_macs, acc)
            } else {
                let ms = exp_macs.get(dname);
                let io = xac_t2_imp_opts(tail(tail(h)), None, None);
                let alias = head(io);
                let oset = tail(io);
                let a1 = xac_t2_put_mac_targets(ms, dname, None, acc);
                let a2 = (if stringp(alias) { xac_t2_put_mac_targets(ms, alias, None, a1) } else { (if (!oset.is_none()) { xac_t2_put_mac_targets(ms, "", oset, a1) } else { xac_t2_put_mac_targets(ms, "", None, a1) }) });
                xac_t2_imp_targets(tail(hdrs), exp_macs, a2)
            }
        } else {
            xac_t2_imp_targets(tail(hdrs), exp_macs, acc)
        }
    }
}

/// Return true when any symbol token in AST worklist `stk` matches a key in `targets`.
// local
fn xac_t2_any_sym_hit_p(stk: Vec<Val>, targets: XacStrset) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if ((!x.is_none()) && targets.contains_key(string_downcase(x.to_string()))) {
                true
            } else {
                xac_t2_any_sym_hit_p(rem, targets)
            }
        } else if pairp(x) {
            xac_t2_any_sym_hit_p(cons(head(x), cons(tail(x), rem)), targets)
        } else if vecp(x) {
            xac_t2_any_sym_hit_p(xac_macro_push_vec(x, 0, x.len(), rem), targets)
        } else {
            xac_t2_any_sym_hit_p(rem, targets)
        }
    }
}

/// Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
/// (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
// local
fn xac_t2_mod_priv_decl_p(body: Val, has_priv: bool, has_decl: bool) -> bool {
    if (al_truthy(&(has_priv)) && al_truthy(&(has_decl))) {
        true
    } else if (!pairp(body)) {
        None
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            xac_t2_mod_priv_decl_p(tail(body), (if al_truthy(&(has_priv)) { has_priv } else { ((hn == "def-") || (hn == "defun-local")) }), if al_truthy(&(has_decl)) {
                has_decl
            } else {
                (
                    (hn == "struct") ||
                    ((hn == "defstruct") || ((hn == "data") || ((hn == "trait") || (hn == "impl"))))
                )
            })
        } else {
            xac_t2_mod_priv_decl_p(tail(body), has_priv, has_decl)
        }
    }
}

/// Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`.
// local
fn xac_t2_flat_priv_scan(forms: Val, seen_non_mod: bool, mpp_fails: bool, has_priv_decl: bool, exp_macs: HashMap<String, XacStrlist>) -> bool {
    if (al_truthy(&(mpp_fails)) && al_truthy(&(has_priv_decl))) {
        true
    } else if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none())) {
            let mname = string_downcase(head(tail(f)).to_string());
            let sp = xac_mpm_split_hdrs(tail(tail(f)), None);
            let hdrs = head(sp);
            let body = tail(sp);
            let pd = if al_truthy(&(has_priv_decl)) {
                has_priv_decl
            } else {
                xac_t2_mod_priv_decl_p(body, None, None)
            };
            let mf0 = (if al_truthy(&(mpp_fails)) { mpp_fails } else { seen_non_mod });
            let mf = if (al_truthy(&(mf0)) || (exp_macs.len() == 0)) {
                mf0
            } else {
                {
                    let tgts = xac_t2_imp_targets(hdrs, exp_macs, HashMap::new());
                    (if (tgts.len() > 0) { xac_t2_any_sym_hit_p(vec![body], tgts) } else { None })
                }
            };
            let mset = if al_truthy(&(seen_non_mod)) {
                HashMap::new()
            } else {
                xac_mpm_collect_macs(body, HashMap::new())
            };
            let ems = (if (mset.len() == 0) { None } else { xac_t2_exported_macs(hdrs, mset, None) });
            let em2 = (if ems.is_none() { exp_macs } else { map_put(exp_macs, mname, ems) });
            xac_t2_flat_priv_scan(tail(forms), seen_non_mod, mf, pd, em2)
        } else {
            xac_t2_flat_priv_scan(tail(forms), true, mpp_fails, has_priv_decl, exp_macs)
        }
    }
}

/// Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
/// avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
// local
fn xac_macro_prog_flat_priv_nocache_p(src: String) -> bool {
    if ((string_find(src, "(module", 0) < 0) && (string_find(string_downcase(src), "(module", 0) < 0)) {
        None
    } else {
        let r = xac_parse_lisp(src);
        if al_truthy(&(head(r))) {
            xac_t2_flat_priv_scan(tail(r), None, None, None, HashMap::new())
        } else {
            None
        }
    }
}

/// Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either.
// local
// !caps: (!fs !exec !try)
fn xac_macro_program(runner: Val, ctx: Val, path: String, src: String, required: bool) -> Val {
    if ctx.is_none() {
        xac_macro_run(runner, "xa-expand-program-source", path)
    } else {
        let entry = xac_macro_entry(ctx, "prog", xac_macro_key(ctx, "prog", src));
        let hit = xac_macro_read(entry);
        if stringp(hit) {
            vec![0, hit, ""]
        } else {
            let skip = xac_macro_entry(ctx, "skip", xac_macro_key(ctx, "prog-skip", src));
            let r = (if (xac_macro_read(skip) == "skip") { vec![1, "", ""] } else { (if ((!al_truthy(&(required))) && al_truthy(&(xac_macro_prog_flat_priv_nocache_p(src)))) { vec![1, "", ""] } else { xac_macro_run_snapshot(runner, "xa-expand-program-source-cacheable", src) }) });
            if ((nth(0, r) == 0) && (!(al_truthy(&(string_eq_at(nth(1, r), 0, ";; xa-nocache:")))))) {
                xac_macro_publish(ctx, entry, nth(1, r));
                r
            } else {
                if (nth(0, r) == 0) {
                    xac_macro_publish(ctx, skip, "skip");
                }
                if al_truthy(&(required)) {
                    xac_macro_run_snapshot(runner, "xa-expand-program-source", src)
                } else {
                    vec![1, "", ""]
                }
            }
        }
    }
}

/// Release the staging snapshot of an expansion. It never points at a cache entry.
// !caps: (!fs !exec !try)
pub fn xac_cleanup_mac(mpair: Val) -> Val {
    xac_cleanup_source_stage(mpair)
}

/// Check whether any top-level form in `forms` is a surviving `(defmacro ...)`.
// local
fn xac_forms_have_defmacro_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "defmacro")) {
            true
        } else {
            xac_forms_have_defmacro_p(tail(forms))
        }
    }
}

/// Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass.
// local
fn xac_expanded_has_defmacro_p(txt: String) -> bool {
    if al_truthy(&(xac_may_have_defmacro_p(txt))) {
        {
            let r = xac_parse_lisp(txt);
            if al_truthy(&(head(r))) {
                xac_forms_have_defmacro_p(tail(r))
            } else {
                true
            }
        }
    } else {
        None
    }
}

/// For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it.
// local
// !caps: (!fs !exec !try)
fn xac_expand_macro_input(opts: XacOpts, runner: Val, src_path: String, src: String, bundle: Val, required: bool) -> XacTagged<Val> {
    let ctx = if al_truthy(&(bundle)) {
        al_at(head(bundle), 1)
    } else {
        xac_macro_context(opts, tail(runner))
    };
    if (al_truthy(&(ctx)) || al_truthy(&(required))) {
        let r = xac_macro_program(runner, ctx, src_path, src, required);
        if (nth(0, r) == 0) {
            if ((!al_truthy(&(required))) && al_truthy(&(xac_expanded_has_defmacro_p(nth(1, r))))) {
                cons(sym("direct"), src_path)
            } else {
                xac_let_ok_with(
                    e((if al_truthy(&(required)) { cons(sym("err"), e) } else { cons(sym("direct"), src_path) })),
                    (stage(xac_stage_source(nth(1, r))))(),
                    cons(sym("expanded"), stage)
                )
            }
        } else if al_truthy(&(required)) {
            cons(sym("err"), xac_pick_err_msg(nth(1, r), nth(2, r), "macro expansion failed"))
        } else {
            cons(sym("direct"), src_path)
        }
    } else {
        cons(sym("direct"), src_path)
    }
}

/// Reuse the validated compiler when the bundler already resolved it for Tier 1.
// local
// !caps: (!fs-ro !exec !try)
fn xac_bundle_compiler(opts: XacOpts, self_dir: String, bundle: Val) -> XacResult<String> {
    let runner = (if al_truthy(&(bundle)) { al_at(head(bundle), 2) } else { None });
    if al_truthy(&(runner)) {
        cons(true, tail(runner))
    } else {
        xac_resolve_compiler(opts, self_dir)
    }
}

/// Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup.
// !caps: (!fs !exec !try)
pub fn xac_maybe_expand_macros(opts: XacOpts, self_dir: String, src_path: String, bundle: Val) -> XacTagged<Val> {
    let r = xa_try(
        (|| {
            read_file(src_path)
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        cons(sym("err"), format_sexp(al_at(r, 1)))
    } else if (!(al_truthy(&(xac_may_have_defmacro_p(al_at(r, 1)))))) {
        cons(sym("direct"), src_path)
    } else {
        xac_let_ok_with(
            e(cons(sym("err"), e)),
            (compiler(xac_bundle_compiler(opts, self_dir, bundle)))(),
            xac_expand_macro_input(opts, cons(None, compiler), src_path, al_at(r, 1), bundle, true)
        )
    }
}

/// Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil.
// local
// !caps: (!fs !exec !try)
fn xac_macro_source_input_src(opts: XacOpts, runner: Val, src_path: String, bundle: Val, required: bool, pre_src: Val) -> XacTagged<Val> {
    let src = (if stringp(pre_src) { pre_src } else { None });
    if stringp(src) {
        if al_truthy(&(xac_may_have_defmacro_p(src))) {
            xac_expand_macro_input(opts, runner, src_path, src, bundle, required)
        } else {
            cons(sym("direct"), src_path)
        }
    } else {
        let r = xa_try(
            (|| {
                read_file(src_path)
            })
        );
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            if al_truthy(&(required)) {
                cons(sym("err"), format_sexp(al_at(r, 1)))
            } else {
                cons(sym("direct"), src_path)
            }
        } else if al_truthy(&(xac_may_have_defmacro_p(al_at(r, 1)))) {
            xac_expand_macro_input(opts, runner, src_path, al_at(r, 1), bundle, required)
        } else {
            cons(sym("direct"), src_path)
        }
    }
}

/// Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up.
// local
// !caps: (!fs !exec !try)
fn xac_macro_source_input(opts: XacOpts, runner: Val, src_path: String, bundle: Val, required: bool) -> XacTagged<Val> {
    xac_macro_source_input_src(opts, runner, src_path, bundle, required, None)
}

/// Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files.
// local
// !caps: (!fs !exec !try)
fn xac_macro_compile_input_src(opts: XacOpts, runner: Val, src_path: String, bundle: Val, pre_src: Val) -> XacTagged<Val> {
    if (stringp(pre_src) && (!al_truthy(&(xac_may_have_defmacro_p(pre_src))))) {
        cons(sym("direct"), src_path)
    } else if al_truthy(&(xac_macro_cache_enabled_p(opts))) {
        let r = xa_try(
            (|| {
                xac_macro_source_input_src(opts, runner, src_path, bundle, None, pre_src)
            })
        );
        if al_eq(al_at(r, 0), sym("ok")) {
            al_at(r, 1)
        } else {
            cons(sym("direct"), src_path)
        }
    } else {
        cons(sym("direct"), src_path)
    }
}

/// Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe.
// local
// !caps: (!fs !exec !try)
fn xac_macro_compile_input(opts: XacOpts, runner: Val, src_path: String, bundle: Val) -> XacTagged<Val> {
    xac_macro_compile_input_src(opts, runner, src_path, bundle, None)
}

/// Find the first active CLI option key in ks rejected by a mode's allowed-key predicate.
pub fn xac_find_bad_opt_key(ks: XacStrlist, opts: XacOpts, allowed_p: impl Fn(String) -> bool) -> Val {
    if ks.is_none() {
        None
    } else {
        let k = head(ks);
        if ((!opts.get(k).is_none()) && (!al_truthy(&(allowed_p(k))))) {
            k
        } else {
            xac_find_bad_opt_key(tail(ks), opts, allowed_p)
        }
    }
}

/// Whitelist option keys permitted alongside --expand-macros.
pub fn xac_expand_macros_allowed_key_p(k: String) -> bool {
    (
        (k == "lean-out-flag") ||
        (
            (k == "expand-macros") ||
            (
                (k == "file") ||
                (
                    (k == "orig-file") ||
                    (
                        (k == "lean-out") ||
                        (
                            (k == "compiler") ||
                            (
                                (k == "lib-dir") ||
                                ((k == "mod-cache") || ((k == "no-macro-cache") || ((k == "json") || (k == "assemble"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Find the first active CLI option key incompatible with --expand-macros.
pub fn xac_expand_macros_bad_key(ks: XacStrlist, opts: XacOpts) -> Val {
    xac_find_bad_opt_key(ks, opts, xac_expand_macros_allowed_key_p)
}

/// Validate that --expand-macros is not combined with conflicting flags.
pub fn xac_expand_macros_conflict_err(opts: XacOpts) -> Val {
    let badk = xac_expand_macros_bad_key(map_keys(opts), opts);
    if badk.is_none() {
        None
    } else {
        concat("--expand-macros cannot be combined with ", xac_flag_for_key(opts, badk))
    }
}

/// Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets.
// !caps: (!fs-ro !exec !try)
pub fn xac_validate_expand_out(opts: XacOpts, out_p: Val, compiler: String) -> Val {
    if out_p.is_none() {
        None
    } else if ((out_p.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(out_p)))) {
        concat("invalid --out path: ", out_p)
    } else {
        let shit = xac_path_symlink_hit(out_p);
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked --out path: ", shit)
        } else if al_truthy(&(xac_build_output_alias_p(opts, out_p, compiler))) {
            "output aliases a compiler input"
        } else if al_truthy(&({
            let st = xac_try_stat(out_p);
            (if al_truthy(&(st)) { nth(3, st) } else { None })
        })) {
            concat("--out path is a directory: ", out_p)
        } else if ((!(out_p == "/dev/null")) &&
            al_truthy(&({
                let lst = xac_try_lstat(out_p);
                (if al_truthy(&(lst)) { (!((nth(2, lst) & 61440) == 32768)) } else { None })
            }))) {
            concat("Security error: refusing non-regular --out path: ", out_p)
        } else {
            None
        }
    }
}

/// Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out.
// !caps: (!io !fs !exec !try)
pub fn xac_do_expand_macros(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let file_p = opts.get("file");
    let conf_err = xac_expand_macros_conflict_err(opts);
    if (!conf_err.is_none()) {
        xac_err_opts(opts, "expand-macros", conf_err, 1, t0)
    } else if file_p.is_none() {
        xac_err_opts(opts, "expand-macros", "--expand-macros requires --file <path>", 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, "expand-macros", concat("input file not found: ", file_p), 1, t0)
    } else {
        xac_let_tagged(
            e(xac_err_opts(opts, "expand-macros", e, 1, t0)),
            sym("bundled"),
            work_path,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_ok_with(
                e(
                    {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, "expand-macros", e, 1, t0)
                    }
                ),
                (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
                {
                    let out_p = opts.get("lean-out");
                    let oerr = xac_validate_expand_out(opts, out_p, compiler);
                    if (!oerr.is_none()) {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, "expand-macros", oerr, 1, t0)
                    } else {
                        let probe = xa_try(
                            (|| {
                                let src = read_file(work_path);
                                let ctx = (if al_truthy(&(bpair)) { al_at(head(bpair), 1) } else { (if al_truthy(&(xac_may_have_defmacro_p(src))) { xac_macro_context(opts, compiler) } else { None }) });
                                xac_macro_program(cons(None, compiler), ctx, work_path, src, true)
                            })
                        );
                        let ex = if al_eq(al_at(probe, 0), sym("ok")) {
                            al_at(probe, 1)
                        } else {
                            vec![1, "", format_sexp(al_at(probe, 1))]
                        };
                        let rc = nth(0, ex);
                        let out = nth(1, ex);
                        let err = nth(2, ex);
                        let nrc = xac_norm_rc(rc);
                        xac_cleanup_bundle(bpair);
                        if (!(rc == 0)) {
                            if al_truthy(&(opts.get("json"))) {
                                xac_emit_json_err("expand-macros", xac_pick_err_msg(out, err, "macro expansion failed"), nrc, t0)
                            } else {
                                xac_forward_io(out, err);
                                nrc
                            }
                        } else {
                            let out_txt = (if ((out.len() > 0) && (!(al_at(out, -1) == 10))) { concat(out, "\n") } else { out });
                            let wres = if out_p.is_none() {
                                vec![sym("ok"), None]
                            } else {
                                xa_try(
                                    (|| {
                                        write_file(out_p, out_txt)
                                    })
                                )
                            };
                            if (!(al_eq(al_at(wres, 0), sym("ok")))) {
                                xac_err_opts(
                                    opts,
                                    "expand-macros",
                                    concat("cannot write --out file ", out_p, ": ", (if stringp(al_at(wres, 1)) { al_at(wres, 1) } else { format_sexp(al_at(wres, 1)) })),
                                    1,
                                    t0
                                )
                            } else if al_truthy(&(opts.get("json"))) {
                                print(
                                    bytes_concat(
                                        vec![
                                            "{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
                                            xac_json_str(xac_orig_label(opts, "file")),
                                            if out_p.is_none() {
                                                concat(",\"stdout\":", xac_json_str(out))
                                            } else {
                                                concat(",\"out\":", xac_json_str(out_p))
                                            },
                                            ",\"rc\":0,\"ms\":",
                                            xac_format_ms((sys_time_ns() - t0)),
                                            "}"
                                        ]
                                    )
                                );
                                0
                            } else {
                                if out_p.is_none() {
                                    xac_forward_io(out, err);
                                }
                                0
                            }
                        }
                    }
                }
            )
        )
    }
}

/// Whitelist option keys permitted alongside --emit-air / --emit-air-l.
pub fn xac_emit_air_allowed_key_p(k: String) -> bool {
    (
        (k == "lean-out-flag") ||
        (
            (k == "lean-out") ||
            (
                (k == "emit-air") ||
                (
                    (k == "emit-air-l") ||
                    (
                        (k == "no-macro-cache") ||
                        (
                            (k == "mod-cache") ||
                            (
                                (k == "file") ||
                                (
                                    (k == "orig-file") ||
                                    (
                                        (k == "compiler") ||
                                        (
                                            (k == "lib-dir") ||
                                            (
                                                (k == "caps") ||
                                                (
                                                    (k == "shake") ||
                                                    (
                                                        (k == "no-shake") ||
                                                        (
                                                            (k == "o2") ||
                                                            (
                                                                (k == "o1-set") ||
                                                                ((k == "strict-types") || ((k == "fp-contract") || ((k == "json") || (k == "assemble"))))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Find the first active CLI option key incompatible with --emit-air / --emit-air-l.
pub fn xac_emit_air_bad_key(ks: XacStrlist, opts: XacOpts) -> Val {
    xac_find_bad_opt_key(ks, opts, xac_emit_air_allowed_key_p)
}

/// Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l.
pub fn xac_emit_air_conflict_err(opts: XacOpts) -> Val {
    if (al_truthy(&(opts.get("emit-air"))) && al_truthy(&(opts.get("emit-air-l")))) {
        "--emit-air and --emit-air-l are mutually exclusive"
    } else if (!opts.get("manifest").is_none()) {
        "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)"
    } else if al_truthy(&(xac_has_bad_ctrl_p(opts.get("caps")))) {
        "unsafe control character in --caps"
    } else {
        let badk = xac_emit_air_bad_key(map_keys(opts), opts);
        if badk.is_none() {
            None
        } else {
            concat((if al_truthy(&(opts.get("emit-air-l"))) { "--emit-air-l" } else { "--emit-air" }), " cannot be combined with ", xac_flag_for_key(opts, badk))
        }
    }
}

/// Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission.
pub fn xac_emit_air_args_str(opts: XacOpts) -> String {
    let caps_str = al_map_get_or(opts, "caps", "all");
    concat("(", xac_lisp_str(caps_str), " ", (if al_truthy(&(opts.get("shake"))) { "t " } else { "nil " }), (if al_truthy(&(opts.get("o2"))) { "t)" } else { "nil)" }))
}

/// Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out.
// !caps: (!io !fs !exec !try)
pub fn xac_do_emit_air(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let is_l = opts.get("emit-air-l");
    let stage = (if al_truthy(&(is_l)) { "emit-air-l" } else { "emit-air" });
    let file_p = opts.get("file");
    let conf_err = xac_emit_air_conflict_err(opts);
    if (!conf_err.is_none()) {
        xac_err_opts(opts, stage, conf_err, 1, t0)
    } else if file_p.is_none() {
        xac_err_opts(opts, stage, concat("--", stage, " requires --file <path>"), 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, stage, concat("input file not found: ", file_p), 1, t0)
    } else {
        xac_let_tagged(
            e(xac_err_opts(opts, stage, e, 1, t0)),
            sym("bundled"),
            work_path,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_ok_with(
                e(
                    {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, stage, e, 1, t0)
                    }
                ),
                (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
                {
                    let out_p = opts.get("lean-out");
                    let oerr = xac_validate_expand_out(opts, out_p, compiler);
                    if (!oerr.is_none()) {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, stage, oerr, 1, t0)
                    } else {
                        let entry = (if al_truthy(&(is_l)) { "xa-emit-air-l-text" } else { "xa-emit-air-text" });
                        let cmd0 = vec![
                            compiler,
                            "--call",
                            entry,
                            "--aln-file-arg",
                            work_path,
                            "--args",
                            xac_emit_air_args_str(opts),
                            "--raw"
                        ];
                        let cmd1 = if al_truthy(&(opts.get("strict-types"))) {
                            append(cmd0, vec!["--strict-types"])
                        } else {
                            cmd0
                        };
                        let fpc = opts.get("fp-contract");
                        let cmd = (if fpc.is_none() { cmd1 } else { append(cmd1, vec!["--", concat("--fp-contract=", fpc)]) });
                        let ex = sys_exec(cmd, "");
                        let rc = nth(0, ex);
                        let out = nth(1, ex);
                        let err = nth(2, ex);
                        let nrc = xac_norm_rc(rc);
                        xac_cleanup_bundle(bpair);
                        if (!(rc == 0)) {
                            if al_truthy(&(opts.get("json"))) {
                                xac_emit_json_err(stage, xac_pick_err_msg(out, err, "AIR emission failed"), nrc, t0)
                            } else {
                                xac_forward_io(out, err);
                                nrc
                            }
                        } else {
                            let out_txt = (if ((out.len() > 0) && (!(al_at(out, -1) == 10))) { concat(out, "\n") } else { out });
                            let wres = if out_p.is_none() {
                                vec![sym("ok"), None]
                            } else {
                                xa_try(
                                    (|| {
                                        write_file(out_p, out_txt)
                                    })
                                )
                            };
                            if (!(al_eq(al_at(wres, 0), sym("ok")))) {
                                xac_err_opts(
                                    opts,
                                    stage,
                                    concat("cannot write --out file ", out_p, ": ", (if stringp(al_at(wres, 1)) { al_at(wres, 1) } else { format_sexp(al_at(wres, 1)) })),
                                    1,
                                    t0
                                )
                            } else if al_truthy(&(opts.get("json"))) {
                                print(
                                    bytes_concat(
                                        vec![
                                            "{\"ok\":true,\"stage\":",
                                            xac_json_str(stage),
                                            ",\"file\":",
                                            xac_json_str(xac_orig_label(opts, "file")),
                                            if out_p.is_none() {
                                                concat(",\"stdout\":", xac_json_str(out_txt))
                                            } else {
                                                concat(",\"out\":", xac_json_str(out_p))
                                            },
                                            ",\"rc\":0,\"ms\":",
                                            xac_format_ms((sys_time_ns() - t0)),
                                            "}"
                                        ]
                                    )
                                );
                                0
                            } else {
                                if out_p.is_none() {
                                    xac_forward_io(out_txt, err);
                                }
                                0
                            }
                        }
                    }
                }
            )
        )
    }
}

/// Return the smaller non-negative position of a and b, or -1 when both are negative.
// local
fn xac_min_pos(a: i64, b: i64) -> i64 {
    if ((a >= 0) && (b >= 0)) {
        if (a < b) {
            a
        } else {
            b
        }
    } else if (a >= 0) {
        a
    } else {
        b
    }
}

/// Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
/// scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
// local
fn xac_find_import_ci_from(s: String, i: i64, last: i64, p_lo: i64, p_hi: i64) -> i64 {
    let p1 = (if ((p_lo == -2) || ((p_lo >= 0) && (p_lo < i))) { bytes_find_byte(s, i, 112) } else { p_lo });
    let p2 = (if ((p_hi == -2) || ((p_hi >= 0) && (p_hi < i))) { bytes_find_byte(s, i, 80) } else { p_hi });
    let hit = xac_min_pos(p1, p2);
    if ((hit < 0) || (hit > last)) {
        -1
    } else {
        let st = al_wrap((hit - 2));
        if (((bytes_u32_at(s, st) & 3755991007) == 1330662729) &&
            ((bytes_u32_at(s, hit) & 3755991007) == 1414680400)) {
            st
        } else {
            xac_find_import_ci_from(s, al_wrap((hit + 1)), last, p1, p2)
        }
    }
}

/// Return earliest index >= start where case-insensitive "import" occurs in s, or -1.
// local
fn xac_find_import_pos(s: String, start: i64, n: i64) -> i64 {
    if (al_wrap((start + 6)) > n) {
        -1
    } else {
        xac_find_import_ci_from(s, al_wrap((start + 2)), al_wrap((n - 4)), -2, -2)
    }
}

/// Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source.
pub fn xac_find_import_case(s: String, i: i64, last: i64, lead: i64) -> bool {
    let p = bytes_find_byte(s, i, lead);
    if (p >= 0) {
        if (p <= last) {
            if (((bytes_u32_at(s, p) & 3755991007) == 1330662729) &&
                    ((bytes_u32_at(s, al_wrap((p + 2))) & 3755991007) == 1414680400)) {
                true
            } else {
                xac_find_import_case(s, al_wrap((p + 1)), last, lead)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.).
// local
fn xac_skip_str_body_q(s: String, i: i64, n: i64, q: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let q1 = (if ((q == -2) || ((q >= 0) && (q < i))) { bytes_find_byte(s, i, 34) } else { q });
        if (q1 < 0) {
            -1
        } else {
            let bs = bytes_find_byte(s, i, 92);
            if ((bs < 0) || (bs > q1)) {
                al_wrap((q1 + 1))
            } else if (al_wrap((bs + 1)) >= n) {
                -1
            } else {
                xac_skip_str_body_q(s, al_wrap((bs + 2)), n, q1)
            }
        }
    }
}

/// Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF.
pub fn xac_skip_str_body(s: String, i: i64, n: i64) -> i64 {
    xac_skip_str_body_q(s, i, n, -2)
}

/// Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors.
// local
fn xac_scan_code_import_fast(s: String, i: i64, n: i64, nq: i64, ns: i64, nb: i64, ni: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let b1 = (if ((nb == -2) || ((nb >= 0) && (nb < i))) { bytes_find_byte(s, i, 124) } else { nb });
        let i1 = (if ((ni == -2) || ((ni >= 0) && (ni < i))) { xac_find_import_pos(s, i, n) } else { ni });
        let hit = xac_min_pos(b1, i1);
        if (hit < 0) {
            None
        } else {
            let q1 = (if ((nq == -2) || ((nq >= 0) && (nq < i))) { bytes_find_byte(s, i, 34) } else { nq });
            let s1 = (if ((ns == -2) || ((ns >= 0) && (ns < i))) { bytes_find_byte(s, i, 59) } else { ns });
            let delim = xac_min_pos(q1, s1);
            if ((delim < 0) || (hit < delim)) {
                true
            } else if (delim == q1) {
                let nxt = xac_skip_str_body(s, al_wrap((delim + 1)), n);
                if (nxt < 0) {
                    true
                } else {
                    xac_scan_code_import_fast(s, nxt, n, -2, s1, b1, i1)
                }
            } else {
                let nl = bytes_find_byte(s, al_wrap((delim + 1)), 10);
                if (nl < 0) {
                    None
                } else {
                    xac_scan_code_import_fast(s, al_wrap((nl + 1)), n, q1, -2, b1, i1)
                }
            }
        }
    }
}

/// Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse.
pub fn xac_src_may_have_import_code_p(s: String) -> bool {
    let n = s.len();
    let st = xac_skip_shebang(s, n);
    xac_scan_code_import_fast(s, st, n, -2, -2, -2, -2)
}

/// Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse.
pub fn xac_may_have_import_p(s: Val) -> bool {
    (
        (!s.is_none()) &&
        (
            (bytes_find_byte(s, 0, 124) >= 0) ||
            ((bytes_find_byte(s, 0, 92) >= 0) || (xac_find_import_pos(s, 0, s.len()) >= 0))
        )
    )
}

/// Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore).
pub fn xac_mod_seg_start_p(c: i64) -> bool {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen).
pub fn xac_mod_seg_char_p(c: i64) -> bool {
    al_or(xac_mod_seg_start_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset).
pub fn xac_valid_mod_name_loop(s: String, i: i64, n: i64, seg_len: i64, seg_cnt: i64) -> bool {
    if (i >= n) {
        ((seg_len > 0) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((seg_len == 0) || (seg_cnt >= 8)) {
                None
            } else {
                xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
            }
        } else if (seg_len == 0) {
            if al_truthy(&(xac_mod_seg_start_p(c))) {
                xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xac_mod_seg_char_p(c))) {
            xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        } else {
            None
        }
    }
}

/// Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...).
pub fn xac_valid_mod_name_p(name: Val) -> bool {
    if (name.is_none() || (!stringp(name))) {
        None
    } else {
        let n = name.len();
        if ((n == 0) || (n > 64)) {
            None
        } else {
            xac_valid_mod_name_loop(name, 0, n, 0, 1)
        }
    }
}

/// Tail-recursively split a validated dotted module name on '.' into path segments.
pub fn xac_split_mod_segs_loop(s: String, i: i64, n: i64, start: i64, acc: XacStrlist) -> XacStrlist {
    if (i >= n) {
        reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 46) {
        xac_split_mod_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xac_split_mod_segs_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Split a module name like 'a.b.c' into relative directory/file segments.
pub fn xac_split_mod_segs(name: String) -> XacStrlist {
    xac_split_mod_segs_loop(name, 0, name.len(), 0, None)
}

/// Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link.
// !caps: (!fs-ro !try)
pub fn xac_symlink_p(path: Val) -> bool {
    if (path.is_none() || (path.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(path)))) {
        None
    } else {
        xac_lstat_symlink_p(xac_strip_trailing_slashes(path))
    }
}

/// Check via sys-stat that a path exists and is a directory.
// !caps: (!fs-ro !try)
pub fn xac_dir_p(p: String) -> bool {
    let st = xac_try_stat(p);
    ((!st.is_none()) && (!((nth(3, st)).is_none())))
}

/// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
pub fn xac_proc_env_find_loop(buf: String, pos: i64, n: i64, name: String, nlen: i64) -> Val {
    if (pos >= n) {
        None
    } else {
        let nul = bytes_find_byte(buf, pos, 0);
        let end = (if (nul < 0) { n } else { nul });
        let elen = al_wrap((end - pos));
        if ((elen > nlen) &&
            (al_at(buf, al_wrap((pos + nlen))) == 61) &&
            al_truthy(&(xac_match_at_loop(buf, pos, name, 0, nlen)))) {
            cons(
                true,
                (&buf[al_wrap((pos + al_wrap((nlen + 1))))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else {
            xac_proc_env_find_loop(buf, al_wrap((end + 1)), n, name, nlen)
        }
    }
}

/// Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent).
// local
// !caps: (!fs-ro !try)
fn xac_read_proc_env() -> Val {
    let pr = xa_try(
        (|| {
            read_file("/proc/self/environ")
        })
    );
    if al_eq(al_at(pr, 0), sym("ok")) {
        al_at(pr, 1)
    } else {
        None
    }
}

/// Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil.
// local
// !caps: (!fs-ro !exec !try)
fn xac_env_in_buf(buf: Val, name: String) -> Val {
    if stringp(buf) {
        let hit = xac_proc_env_find_loop(buf, 0, buf.len(), name, name.len());
        if hit.is_none() {
            None
        } else {
            tail(hit)
        }
    } else {
        xac_getenv(name)
    }
}

/// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// !caps: (!fs-ro !exec !try)
pub fn xac_getenv(name: String) -> Val {
    let pr = xa_try(
        (|| {
            read_file("/proc/self/environ")
        })
    );
    if al_eq(al_at(pr, 0), sym("ok")) {
        let buf = al_at(pr, 1);
        let hit = xac_proc_env_find_loop(buf, 0, buf.len(), name, name.len());
        if hit.is_none() {
            None
        } else {
            tail(hit)
        }
    } else {
        let sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
        if (nth(0, ex) == 0) {
            nth(1, ex)
        } else {
            None
        }
    }
}

/// Check whether a segment list contains "." or ".." traversal components.
pub fn xac_has_dot_seg_p(segs: XacStrlist) -> bool {
    if segs.is_none() {
        None
    } else if ((head(segs) == ".") || (head(segs) == "..")) {
        true
    } else {
        xac_has_dot_seg_p(tail(segs))
    }
}

/// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error.
// !caps: (!fs-ro !exec !try)
pub fn xac_logical_cwd() -> Val {
    let phys = xac_current_dir();
    if phys.is_none() {
        None
    } else {
        let pwd_raw = xac_getenv("PWD");
        if ((!pwd_raw.is_none()) &&
            al_truthy(&(xac_abs_path_p(pwd_raw))) &&
            (!al_truthy(&(xac_has_bad_ctrl_p(pwd_raw))))) {
            let pwd_clean = xac_strip_trailing_slashes(pwd_raw);
            if ((!al_truthy(&(xac_has_dot_seg_p(xac_split_path_segs(pwd_clean))))) &&
                al_truthy(&(xac_dir_p(pwd_clean))) &&
                (xac_realpath(pwd_clean) == phys)) {
                pwd_clean
            } else {
                phys
            }
        } else {
            phys
        }
    }
}

/// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// !caps: (!fs-ro !try)
pub fn xac_walk_abs_symlink_stack(segs: XacStrlist, stk: XacStrlist) -> Val {
    if segs.is_none() {
        None
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xac_walk_abs_symlink_stack(rem, stk)
        } else if (seg == "..") {
            xac_walk_abs_symlink_stack(rem, (if stk.is_none() { None } else { tail(stk) }))
        } else {
            let next_p = (if stk.is_none() { concat("/", seg) } else { concat(head(stk), "/", seg) });
            if al_truthy(&(xac_lstat_symlink_p(next_p))) {
                let os = (if stk.is_none() { xac_apple_os_symlink_target(next_p) } else { None });
                if os.is_none() {
                    next_p
                } else {
                    xac_walk_abs_symlink_stack(rem, vec![os, "/private"])
                }
            } else {
                xac_walk_abs_symlink_stack(rem, cons(next_p, stk))
            }
        }
    }
}

/// Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it.
// !caps: (!fs-ro !try)
pub fn xac_walk_rel_symlink_stack(segs: XacStrlist, stk: Val) -> Val {
    if segs.is_none() {
        None
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xac_walk_rel_symlink_stack(rem, stk)
        } else if (seg == "..") {
            if ((!stk.is_none()) && (!(head(head(stk)) == ".."))) {
                xac_walk_rel_symlink_stack(rem, tail(stk))
            } else {
                let next_p = (if stk.is_none() { ".." } else { concat(tail(head(stk)), "/..") });
                xac_walk_rel_symlink_stack(rem, cons(cons("..", next_p), stk))
            }
        } else {
            let next_p = (if stk.is_none() { seg } else { concat(tail(head(stk)), "/", seg) });
            if al_truthy(&(xac_lstat_symlink_p(next_p))) {
                next_p
            } else {
                xac_walk_rel_symlink_stack(rem, cons(cons(seg, next_p), stk))
            }
        }
    }
}

/// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards.
// !caps: (!fs-ro !try)
pub fn xac_check_abs_symlink_hit(abs_path: String) -> Val {
    xac_walk_abs_symlink_stack(xac_split_path_segs(abs_path), None)
}

/// Check every incrementally-pushed prefix of a relative path without prepending $PWD.
// !caps: (!fs-ro !try)
pub fn xac_check_rel_symlink_hit(rel_path: String) -> Val {
    xac_walk_rel_symlink_stack(xac_split_path_segs(rel_path), None)
}

/// Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths.
// !caps: (!fs-ro !try)
pub fn xac_mod_path_symlink_hit(path: Val) -> Val {
    if (path.is_none() || (path.len() == 0)) {
        None
    } else if al_truthy(&(xac_has_bad_path_ctrl_p(path))) {
        path
    } else {
        let p = xac_strip_trailing_slashes(path);
        if al_truthy(&(xac_abs_path_p(p))) {
            xac_check_abs_symlink_hit(p)
        } else {
            xac_check_rel_symlink_hit(p)
        }
    }
}

/// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes.
// !caps: (!fs-ro !exec !try)
pub fn xac_path_symlink_hit_ex(path: Val, allow_ws_ctrl: bool) -> Val {
    if (path.is_none() || (path.len() == 0)) {
        None
    } else if al_truthy(&(if al_truthy(&(allow_ws_ctrl)) {
        xac_has_bad_ctrl_p(path)
    } else {
        xac_has_bad_path_ctrl_p(path)
    })) {
        path
    } else {
        let p = xac_strip_trailing_slashes(path);
        if al_truthy(&(xac_abs_path_p(p))) {
            xac_check_abs_symlink_hit(p)
        } else {
            let lcwd = xac_logical_cwd();
            if lcwd.is_none() {
                path
            } else {
                xac_check_abs_symlink_hit(xac_path_join(lcwd, p))
            }
        }
    }
}

/// Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat.
// !caps: (!fs-ro !exec !try)
pub fn xac_path_symlink_hit(path: Val) -> Val {
    xac_path_symlink_hit_ex(path, None)
}

/// Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory.
// !caps: (!fs-ro !try)
pub fn xac_validate_lib_dir(opts: XacOpts) -> Val {
    let ld = opts.get("lib-dir");
    if ld.is_none() {
        None
    } else if ((ld.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(ld)))) {
        concat("--lib-dir is invalid: ", ld)
    } else {
        let shit = xac_mod_path_symlink_hit(ld);
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked --lib-dir path: ", shit)
        } else {
            let st = xac_try_stat(ld);
            if (st.is_none() || (nth(3, st)).is_none()) {
                concat("--lib-dir is not an existing directory: ", ld)
            } else {
                None
            }
        }
    }
}

/// Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files.
// !caps: (!fs-ro !try)
pub fn xac_probe_mod_segs_loop(cur: String, segs: XacStrlist) -> XacTagged<Val> {
    if segs.is_none() {
        cons(sym("missing"), None)
    } else {
        let last_p = tail(segs).is_none();
        let seg = (if al_truthy(&(last_p)) { concat(head(segs), ".aln") } else { head(segs) });
        let next_p = (if (al_at(cur, -1) == 47) { concat(cur, seg) } else { concat(cur, "/", seg) });
        let st = xac_try_lstat(next_p);
        if st.is_none() {
            cons(sym("missing"), None)
        } else if ((nth(2, st) & 61440) == 40960) {
            cons(sym("sec"), concat("Security error: refusing symlinked module path: ", next_p))
        } else if al_truthy(&(last_p)) {
            if ((nth(2, st) & 61440) == 32768) {
                cons(sym("ok"), next_p)
            } else {
                cons(sym("sec"), concat("Security error: module path is not a regular file: ", next_p))
            }
        } else if (nth(3, st)).is_none() {
            cons(sym("missing"), None)
        } else {
            xac_probe_mod_segs_loop(next_p, tail(segs))
        }
    }
}

/// Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups.
// local
// !caps: (!fs-ro !try)
fn xac_prep_mod_root(root: Val) -> XacTagged<Val> {
    if (root.is_none() || (root.len() == 0)) {
        cons(sym("missing"), None)
    } else if al_truthy(&(xac_has_bad_path_ctrl_p(root))) {
        cons(sym("sec"), concat("Security error: invalid search root: ", root))
    } else {
        let r = xac_strip_trailing_slashes(root);
        if (r.len() == 0) {
            cons(sym("missing"), None)
        } else {
            let shit = xac_mod_path_symlink_hit(r);
            if (!shit.is_none()) {
                cons(sym("sec"), concat("Security error: refusing symlinked module path: ", shit))
            } else {
                let rst = xac_try_lstat(r);
                if (rst.is_none() || (nth(3, rst)).is_none()) {
                    cons(sym("missing"), None)
                } else {
                    cons(sym("ok"), r)
                }
            }
        }
    }
}

/// Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks.
// local
// !caps: (!fs-ro !try)
fn xac_probe_prepped_root(prep: XacTagged<Val>, segs: XacStrlist) -> XacTagged<Val> {
    if al_eq(head(prep), sym("ok")) {
        xac_probe_mod_segs_loop(tail(prep), segs)
    } else {
        prep
    }
}

/// Locate an imported module file using pre-validated entry-dir and lib-dir descriptors.
// local
// !caps: (!fs-ro !try)
fn xac_find_mod_file_prepped(mod_name: String, entry_r: XacTagged<Val>, lib_r: XacTagged<Val>, entry_dir: String, lib_dir: Val) -> XacTagged<String> {
    if (!al_truthy(&(xac_valid_mod_name_p(mod_name)))) {
        cons(sym("err"), concat("Security error: invalid module name: ", mod_name))
    } else {
        let segs = xac_split_mod_segs(mod_name);
        let r1 = xac_probe_prepped_root(entry_r, segs);
        if al_eq(head(r1), sym("ok")) {
            r1
        } else if al_eq(head(r1), sym("sec")) {
            cons(sym("err"), tail(r1))
        } else if (!lib_dir.is_none()) {
            let r2 = xac_probe_prepped_root(lib_r, segs);
            if al_eq(head(r2), sym("ok")) {
                r2
            } else if al_eq(head(r2), sym("sec")) {
                cons(sym("err"), tail(r2))
            } else {
                cons(
                    sym("err"),
                    concat("Module error: module '", mod_name, "' not found in ", entry_dir, " or ", lib_dir)
                )
            }
        } else {
            cons(sym("err"), concat("Module error: module '", mod_name, "' not found in ", entry_dir))
        }
    }
}

/// Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file.
// !caps: (!fs-ro !try)
pub fn xac_probe_mod_in_root(root: String, segs: XacStrlist) -> XacTagged<Val> {
    xac_probe_prepped_root(xac_prep_mod_root(root), segs)
}

/// Locate an imported module file by probing the entry directory first and optional --lib-dir second.
// !caps: (!fs-ro !try)
pub fn xac_find_mod_file(mod_name: String, entry_dir: String, lib_dir: Val) -> XacTagged<String> {
    xac_find_mod_file_prepped(mod_name, xac_prep_mod_root(entry_dir), xac_prep_mod_root(lib_dir), entry_dir, lib_dir)
}

/// Format a non-symbol (import ...) argument for security error reporting.
pub fn xac_format_bad_mod_arg(arg: Val) -> String {
    if stringp(arg) {
        arg
    } else if arg.is_none() {
        "nil"
    } else if al_eq(arg, true) {
        "t"
    } else if symbolp(arg) {
        arg.to_string()
    } else {
        format_sexp(arg)
    }
}

/// Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports.
pub fn xac_check_import_form(form: (Val, Val), cur_mod: Val, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult<Val> {
    if (!pairp(form.1)) {
        cons(None, "Security error: invalid module name: ")
    } else {
        let arg = head(tail(form));
        if (!symbolp(arg)) {
            cons(None, concat("Security error: invalid module name: ", xac_format_bad_mod_arg(arg)))
        } else {
            let nm = arg.to_string();
            if (!al_truthy(&(xac_valid_mod_name_p(nm)))) {
                cons(None, concat("Security error: invalid module name: ", nm))
            } else if ((!cur_mod.is_none()) && (nm == cur_mod)) {
                cons(None, concat("Module error: circular import detected: ", cur_mod, " -> ", cur_mod))
            } else if seen_imps.contains_key(nm) {
                cons(true, cons(seen_imps, imps_rev))
            } else {
                cons(true, cons(map_put(seen_imps, nm, true), cons(nm, imps_rev)))
            }
        }
    }
}

/// Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations.
pub fn xac_scan_mod_children(forms: Val, cur_mod: Val, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult<Val> {
    if (!pairp(forms)) {
        cons(true, cons(seen_imps, imps_rev))
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("import"))) {
            xac_let_ok(
                (ir(xac_check_import_form(f, cur_mod, seen_imps, imps_rev)))(),
                xac_scan_mod_children(tail(forms), cur_mod, head(ir), tail(ir))
            )
        } else {
            xac_scan_mod_children(tail(forms), cur_mod, seen_imps, imps_rev)
        }
    }
}

/// Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies.
pub fn xac_scan_ast_mods_loop(forms: Val, inlines: XacStrset, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult<Val> {
    if (!pairp(forms)) {
        cons(true, vec![inlines, reverse(imps_rev)])
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("module"))) {
            let mname = (if (pairp(tail(f)) && symbolp(head(tail(f)))) { head(tail(f)).to_string() } else { None });
            let in2 = (if (!mname.is_none()) { map_put(inlines, mname, true) } else { inlines });
            xac_let_ok(
                (cr(
                    if pairp(tail(f)) {
                        xac_scan_mod_children(tail(tail(f)), mname, seen_imps, imps_rev)
                    } else {
                        cons(true, cons(seen_imps, imps_rev))
                    }
                ))(),
                xac_scan_ast_mods_loop(tail(forms), in2, head(cr), tail(cr))
            )
        } else if (pairp(f) && al_eq(head(f), sym("import"))) {
            xac_let_ok(
                (ir(xac_check_import_form(f, None, seen_imps, imps_rev)))(),
                xac_scan_ast_mods_loop(tail(forms), inlines, head(ir), tail(ir))
            )
        } else {
            xac_scan_ast_mods_loop(tail(forms), inlines, seen_imps, imps_rev)
        }
    }
}

/// Scan a parsed file's top-level forms for inline module declarations and imported module names.
pub fn xac_scan_ast_mods_imports(forms: Val) -> XacResult<Val> {
    xac_scan_ast_mods_loop(forms, HashMap::new(), HashMap::new(), None)
}

/// Filter out inline-defined modules from an import list, retaining only external file dependencies.
pub fn xac_filter_ext_imports_loop(imps: XacStrlist, inlines: XacStrset, acc: XacStrlist) -> XacStrlist {
    if imps.is_none() {
        reverse(acc)
    } else {
        let m = head(imps);
        if inlines.contains_key(m) {
            xac_filter_ext_imports_loop(tail(imps), inlines, acc)
        } else {
            xac_filter_ext_imports_loop(tail(imps), inlines, cons(m, acc))
        }
    }
}

/// Format a circular (import ...) chain from the active DFS stack for module error diagnostics.
pub fn xac_format_cycle_loop(active: XacStrlist, target: String, acc: XacStrlist) -> String {
    if active.is_none() {
        string_join(cons(target, acc), " -> ")
    } else {
        let m = head(active);
        if (m == target) {
            string_join(cons(m, acc), " -> ")
        } else {
            xac_format_cycle_loop(tail(active), target, cons(m, acc))
        }
    }
}

/// Push pending ('visit mod depth) frames onto the explicit iterative DFS stack.
pub fn xac_push_visit_frames(imps: XacStrlist, depth: i64, stack: Vec<Val>) -> Vec<Val> {
    if imps.is_none() {
        stack
    } else {
        xac_push_visit_frames(tail(imps), depth, cons(vec![sym("visit"), head(imps), depth], stack))
    }
}

/// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`.
// local
// !caps: (!fs-ro !exec !try)
fn xac_mc_enabled_buf_p(eb: Val) -> bool {
    (
        (!(xac_env_in_buf(eb, "NO_CACHE") == "1")) &&
        (
            (!(xac_env_in_buf(eb, "ALIEN_NO_MOD_CACHE") == "1")) &&
            (
                (!(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE") == "1")) &&
                (!(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE") == "1"))
            )
        )
    )
}

/// Return true when `--mod-cache` is not disabled by global or script cache bypass env vars.
// local
// !caps: (!fs-ro !exec !try)
fn xac_mc_enabled_p() -> bool {
    xac_mc_enabled_buf_p(xac_read_proc_env())
}

/// Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`).
// local
// !caps: (!fs-ro !exec !try)
fn xac_mc_default_roots() -> Vec<Val> {
    let direct = xac_macro_cache_env("ALIEN_MOD_CACHE");
    if al_truthy(&(direct)) {
        if al_truthy(&(xac_abs_path_p(direct))) {
            vec![cons(direct, None)]
        } else {
            None
        }
    } else {
        let derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE");
        if al_truthy(&(derived)) {
            if al_truthy(&(xac_abs_path_p(derived))) {
                vec![cons(xac_path_join(derived, "modcache"), true)]
            } else {
                None
            }
        } else {
            let xdg = xac_macro_cache_env("XDG_CACHE_HOME");
            if al_truthy(&(xac_abs_path_p(xdg))) {
                vec![cons(xac_path_join(xdg, "alien-modcache"), None)]
            } else {
                let home = xac_macro_cache_env("HOME");
                let rt = xac_macro_cache_env("XDG_RUNTIME_DIR");
                let c2 = if al_truthy(&(xac_abs_path_p(rt))) {
                    vec![cons(xac_path_join(rt, "alien-modcache"), None)]
                } else {
                    None
                };
                if al_truthy(&(xac_abs_path_p(home))) {
                    cons(
                        cons(xac_path_join(home, ".cache/alien-modcache"), true),
                        cons(cons(xac_path_join(home, ".alien-modcache"), None), c2)
                    )
                } else {
                    c2
                }
            }
        }
    }
}

/// Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`.
// local
fn xac_mc_clean_segs(segs: XacStrlist, acc: XacStrlist) -> (bool, Val) {
    if segs.is_none() {
        cons(true, reverse(acc))
    } else if (head(segs) == ".") {
        xac_mc_clean_segs(tail(segs), acc)
    } else if (head(segs) == "..") {
        cons(None, None)
    } else {
        xac_mc_clean_segs(tail(segs), cons(head(segs), acc))
    }
}

/// Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD).
// local
// !caps: (!fs-ro !try)
fn xac_mc_norm_abs(raw: String) -> Val {
    if ((raw.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(raw)))) {
        None
    } else {
        let abs_2 = if al_truthy(&(xac_abs_path_p(raw))) {
            raw
        } else {
            {
                let cr = xa_try(
                    (|| {
                        sys_getcwd()
                    })
                );
                if (al_eq(al_at(cr, 0), sym("ok")) &&
                    stringp(al_at(cr, 1)) &&
                    al_truthy(&(xac_abs_path_p(al_at(cr, 1))))) {
                    xac_path_join(al_at(cr, 1), raw)
                } else {
                    None
                }
            }
        };
        let segs = (if stringp(abs_2) { xac_split_path_segs(abs_2) } else { None });
        let cln = (if pairp(segs) { xac_mc_clean_segs(segs, None) } else { cons(None, None) });
        if (al_truthy(&(head(cln))) && pairp(tail(cln))) {
            cons(concat("/", string_join(tail(cln), "/")), tail(cln))
        } else {
            None
        }
    }
}

/// Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
/// Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
// !caps: (!fs !exec !try)
pub fn xac_mc_resolve_dir_checked(opts: XacOpts) -> XacTagged<Val> {
    let opt_v = opts.get("mod-cache");
    let eb = xac_read_proc_env();
    if (!stringp(opt_v)) {
        let env_v = xac_env_in_buf(eb, "ALIEN_MOD_CACHE");
        if (env_v.is_none() ||
            (env_v.len() == 0) ||
            (!al_truthy(&(xac_abs_path_p(env_v)))) ||
            (!al_truthy(&(xac_mc_enabled_buf_p(eb))))) {
            cons(sym("off"), None)
        } else {
            let ready = if al_truthy(&(xac_macro_cache_dac_p())) {
                xac_macro_try_roots(vec![cons(env_v, None)])
            } else {
                None
            };
            if stringp(ready) {
                cons(sym("ok"), ready)
            } else {
                cons(sym("off"), None)
            }
        }
    } else if (!al_truthy(&(xac_mc_enabled_buf_p(eb)))) {
        cons(sym("off"), None)
    } else if (opt_v.len() > 0) {
        if (!(al_truthy(&(head(xac_mc_clean_segs(xac_split_path_segs(opt_v), None)))))) {
            cons(
                sym("err"),
                concat("unsafe --mod-cache directory: ", opt_v, " (--mod-cache path must not contain '..')")
            )
        } else {
            let norm = (if al_truthy(&(xac_macro_cache_dac_p())) { xac_mc_norm_abs(opt_v) } else { None });
            if norm.is_none() {
                cons(
                    sym("err"),
                    concat("unsafe --mod-cache directory: ", opt_v, " (must be a private mode-0700 non-symlink directory)")
                )
            } else {
                let ready = xac_macro_ensure_dir(head(norm), tail(norm), None);
                if stringp(ready) {
                    cons(sym("ok"), ready)
                } else {
                    cons(
                        sym("err"),
                        concat("unsafe --mod-cache directory: ", opt_v, " (must be a private mode-0700 non-symlink directory)")
                    )
                }
            }
        }
    } else {
        let ready = if al_truthy(&(xac_macro_cache_dac_p())) {
            xac_macro_try_roots(xac_mc_default_roots())
        } else {
            None
        };
        if stringp(ready) {
            cons(sym("ok"), ready)
        } else {
            cons(sym("off"), None)
        }
    }
}

/// Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
/// Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
// !caps: (!fs !exec !try)
pub fn xac_mc_dual_fps(mc_dir: String, compiler: Val) -> Vec<Val> {
    let cpath = (if (stringp(compiler) && (compiler.len() > 0)) { xac_realpath(compiler) } else { None });
    let spath = xac_mc_self_exe_path(None);
    let cst = (if stringp(cpath) { xac_try_stat(cpath) } else { None });
    let sst = (if stringp(spath) { xac_try_stat(spath) } else { None });
    let c_big = (if al_truthy(&(xac_stat_regular_p(cst))) { (head(cst) > 262144) } else { None });
    let s_big = (if al_truthy(&(xac_stat_regular_p(sst))) { (head(sst) > 262144) } else { None });
    let fps = (if (al_truthy(&(c_big)) && al_truthy(&(s_big))) { xac_macro_stat_fps(vec![cpath, spath]) } else { (if al_truthy(&(c_big)) { xac_macro_stat_fps(vec![cpath]) } else { (if al_truthy(&(s_big)) { xac_macro_stat_fps(vec![spath]) } else { None }) }) });
    let csfp = (if (al_truthy(&(c_big)) && pairp(fps)) { head(fps) } else { None });
    let ssfp = (if (al_truthy(&(c_big)) && al_truthy(&(s_big)) && pairp(fps) && pairp(tail(fps))) { head(tail(fps)) } else { (if ((!al_truthy(&(c_big))) && al_truthy(&(s_big)) && pairp(fps)) { head(fps) } else { None }) });
    let cdig = if al_truthy(&(xac_stat_regular_p(cst))) {
        xac_macro_compiler_digest_fp(mc_dir, cpath, head(cst), csfp)
    } else {
        None
    };
    let sdig = if al_truthy(&(xac_stat_regular_p(sst))) {
        xac_macro_compiler_digest_fp(mc_dir, spath, head(sst), ssfp)
    } else {
        None
    };
    let crec = if (stringp(cdig) && (cdig.len() == 64) && (cst == xac_try_stat(cpath))) {
        vec![cpath, cst, cdig]
    } else {
        None
    };
    let sfp = if (stringp(sdig) && (sdig.len() == 64) && (sst == xac_try_stat(spath))) {
        sdig
    } else {
        None
    };
    vec![crec, sfp]
}

/// Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error.
// !caps: (!fs !exec !try)
pub fn xac_mc_comp_fp(mc_dir: String, compiler: Val) -> Val {
    if (!(stringp(compiler) && (compiler.len() > 0))) {
        None
    } else {
        let path = xac_realpath(compiler);
        let st = (if stringp(path) { xac_try_stat(path) } else { None });
        let dig = if al_truthy(&(xac_stat_regular_p(st))) {
            xac_macro_compiler_digest(mc_dir, path, head(st))
        } else {
            None
        };
        if (stringp(dig) && (dig.len() == 64) && (st == xac_try_stat(path))) {
            dig
        } else {
            None
        }
    }
}

/// Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS).
// local
// !caps: (!fs-ro !try)
fn xac_mc_self_exe_path(argv0: Val) -> Val {
    let out = sys_readlink("/proc/self/exe");
    if (stringp(out) && (out.len() > 1) && al_truthy(&(xac_abs_path_p(out)))) {
        out
    } else if (stringp(argv0) && (argv0.len() > 0)) {
        xac_realpath(argv0)
    } else {
        None
    }
}

/// Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error.
// !caps: (!fs !exec !try)
pub fn xac_mc_self_fp(mc_dir: String) -> Val {
    xac_mc_comp_fp(mc_dir, xac_mc_self_exe_path(None))
}

/// Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors.
// local
// !caps: (!fs !exec !try)
fn xac_mc_meta_context(opts: XacOpts) -> XacTagged<Val> {
    let dr = xac_mc_resolve_dir_checked(opts);
    if al_eq(head(dr), sym("err")) {
        dr
    } else if (!(al_eq(head(dr), sym("ok")))) {
        cons(sym("off"), None)
    } else {
        let dir = tail(dr);
        let sfp = xac_mc_self_fp(dir);
        if stringp(sfp) {
            cons(sym("ok"), cons(dir, sfp))
        } else {
            cons(sym("off"), None)
        }
    }
}

/// Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning.
// local
fn xac_mc_prune_files(names: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let n = nm.len();
        let ok = al_or(
            if (n == 72) {
                if al_truthy(&(xac_starts_with_p(nm, "mod_"))) {
                    if al_truthy(&(xac_str_ends_with_p(nm, ".mc1"))) {
                        xac_macro_hex64_loop((&nm[4..68] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(
                if (n == 71) {
                    if al_truthy(&(xac_starts_with_p(nm, "pf_"))) {
                        if al_truthy(&(xac_str_ends_with_p(nm, ".mc2"))) {
                            xac_macro_hex64_loop((&nm[3..67] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if (n == 72) {
                    if al_truthy(&(xac_starts_with_p(nm, "art_"))) {
                        if al_truthy(&(xac_str_ends_with_p(nm, ".mc3"))) {
                            xac_macro_hex64_loop((&nm[4..68] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        );
        xac_mc_prune_files(tail(names), (if al_truthy(&(ok)) { cons(nm, acc) } else { acc }))
    }
}

/// Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`.
// local
// !caps: !fs
fn xac_mc_prune_loop(dir: String, files: XacStrlist, keep: String, excess: i64) -> Val {
    if (files.is_none() || (excess <= 0)) {
        None
    } else {
        let p = xac_path_join(dir, head(files));
        let rm = (if (p == keep) { 0 } else { (if al_truthy(&(sys_unlink(p))) { 1 } else { 0 }) });
        xac_mc_prune_loop(dir, tail(files), keep, al_wrap((excess - rm)))
    }
}

/// Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication.
// !caps: (!fs !try)
pub fn xac_mc_prune_dir(dir: String, keep: String) -> Val {
    xa_try(
        (|| {
            let names = sys_readdir(dir);
            let files = xac_mc_prune_files(names, None);
            let n = files.len();
            if (n > 1024) {
                xac_mc_prune_loop(dir, files, keep, al_wrap((n - 1024)))
            } else {
                None
            }
        })
    );
    None
}

/// Verify that every element of `xs` is a string.
// local
fn xac_mc_str_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && stringp(head(xs))) {
        xac_mc_str_list_p(tail(xs))
    } else {
        None
    }
}

/// Convert a list of strings into a `xac-StrSet` map.
// local
fn xac_mc_strs_to_set(xs: XacStrlist, acc: XacStrset) -> XacStrset {
    if xs.is_none() {
        acc
    } else {
        xac_mc_strs_to_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil.
// local
// !caps: (!fs-ro !try)
fn xac_mc_read_meta(path: String, key: String) -> Val {
    let st = xac_try_lstat(path);
    if (!(al_truthy(&(st)) && (nth(2, st) == 33152) && (head(st) <= 4194304))) {
        None
    } else {
        let r = xa_try(
            (|| {
                read_file(path)
            })
        );
        if (!(al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)))) {
            None
        } else {
            let raw = al_at(r, 1);
            let n = raw.len();
            if ((n < 74) ||
                (!((&raw[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ALNMC1\n")) ||
                (!(al_at(raw, 71) == 10))) {
                None
            } else {
                let csum = (&raw[7..71] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let payload = (&raw[72..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let want = xac_macro_digest(concat("ALNMC1-SUM\n", key, "\n", payload));
                if (!(want == csum)) {
                    None
                } else {
                    let pr = try_parse_lisp(payload);
                    if (!(al_eq(al_at(pr, 0), sym("ok")) && pairp(al_at(pr, 1)) && (tail(al_at(pr, 1))).is_none())) {
                        None
                    } else {
                        let rec = head(al_at(pr, 1));
                        if (pairp(rec) &&
                            pairp(tail(rec)) &&
                            pairp(tail(tail(rec))) &&
                            tail(tail(tail(rec))).is_none() &&
                            al_truthy(&(xac_mc_str_list_p(head(rec)))) &&
                            al_truthy(&(xac_mc_str_list_p(head(tail(rec)))))) {
                            vec![xac_mc_strs_to_set(head(rec), HashMap::new()), head(tail(rec)), (!((nth(2, rec)).is_none()))]
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }
}

/// Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning.
// local
// !caps: (!fs !try)
fn xac_mc_write_meta(dir: String, path: String, key: String, inlines: XacStrset, imps: XacStrlist, single_p: bool) -> Val {
    let id = xac_read_proc_uuid();
    if id.is_none() {
        None
    } else {
        let payload = format_sexp(vec![map_keys(inlines), imps, (if al_truthy(&(single_p)) { true } else { None })]);
        let csum = xac_macro_digest(concat("ALNMC1-SUM\n", key, "\n", payload));
        let body = concat("ALNMC1\n", csum, "\n", payload);
        let tmp = xac_path_join(dir, concat(".tmp.", id, ".mc1"));
        let wr = xa_try(
            (|| {
                (if al_truthy(&(bytes_write_file(body, tmp, 384))) { sys_rename(tmp, path) } else { None })
            })
        );
        if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
            xac_mc_prune_dir(dir, path)
        } else {
            xa_try(
                (|| {
                    sys_unlink(tmp)
                })
            );
            None
        }
    }
}

/// Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid.
// local
// !caps: (!fs !try)
fn xac_mc_scan_file_imports(mc_ctx: Val, path: String, txt: String) -> XacResult<Val> {
    if mc_ctx.is_none() {
        xac_scan_file_imports(path, txt)
    } else {
        let key = xac_macro_digest(concat("ALNMC1-META\n", tail(mc_ctx), "\n", txt.len().to_string(), "\n", txt));
        let cpath = xac_path_join(head(mc_ctx), concat("mod_", key, ".mc1"));
        let hit = xac_mc_read_meta(cpath, key);
        if (!hit.is_none()) {
            cons(true, hit)
        } else {
            let res = xac_scan_file_imports(path, txt);
            if al_truthy(&(head(res))) {
                let info = tail(res);
                xac_mc_write_meta(head(mc_ctx), cpath, key, al_at(info, 0), al_at(info, 1), al_at(info, 2));
                res
            } else {
                res
            }
        }
    }
}

/// Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
/// falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
pub fn xac_scan_file_imports(path: String, txt: String) -> XacResult<Val> {
    let fr = xac_fast_scan_imports(txt);
    if al_eq(al_at(fr, 0), sym("ok")) {
        cons(true, vec![al_at(fr, 1), al_at(fr, 2), al_at(fr, 3), None])
    } else if al_eq(al_at(fr, 0), sym("err")) {
        cons(None, al_at(fr, 1))
    } else {
        xac_let_ok_with(
            e(cons(None, concat("parse error in ", path, ": ", e))),
            forms(xac_parse_lisp(txt))(),
            xac_let_ok(
                info(xac_scan_ast_mods_imports(forms))(),
                cons(
                    true,
                    vec![
                        al_at(info, 0),
                        al_at(info, 1),
                        (
                            pairp(forms) &&
                            (tail(forms).is_none() && (pairp(head(forms)) && al_eq(head(head(forms)), sym("module"))))
                        ),
                        forms
                    ]
                )
            )
        )
    }
}

/// Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1.
// local
// !caps: (!fs !exec !try)
fn xac_resolve_dfs_prepped(stack: Vec<Val>, visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: i64, ordered_rev: Vec<Val>, entry_dir: String, lib_dir: Val, entry_r: XacTagged<Val>, lib_r: XacTagged<Val>, mc_ctx: Val) -> XacResult<Val> {
    if stack.is_none() {
        cons(true, reverse(ordered_rev))
    } else {
        let fr = head(stack);
        let rem = tail(stack);
        let tag = head(fr);
        let mname = nth(1, fr);
        if al_eq(tag, sym("finish")) {
            xac_resolve_dfs_prepped(rem, map_del(visiting, mname), tail(active), map_put(visited, mname, true), cnt, cons(nth(2, fr), ordered_rev), entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
        } else {
            let depth = nth(2, fr);
            if visited.contains_key(mname) {
                xac_resolve_dfs_prepped(rem, visiting, active, visited, cnt, ordered_rev, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
            } else if visiting.contains_key(mname) {
                cons(
                    None,
                    concat("Module error: circular import detected: ", xac_format_cycle_loop(active, mname, vec![mname]))
                )
            } else if (depth > 64) {
                cons(None, "Module error: import recursion depth exceeds limit (64)")
            } else if (cnt >= 256) {
                cons(None, "Module error: resolved module count exceeds limit (256)")
            } else {
                xac_let_err_with(
                    e(cons(None, e)),
                    (mpath(xac_find_mod_file_prepped(mname, entry_r, lib_r, entry_dir, lib_dir)))(),
                    xac_let_ok_with(
                        e(cons(None, concat("Module error: ", e))),
                        mtxt(xac_try_read_file(mpath))(),
                        xac_let_ok(
                            (info(xac_mc_scan_file_imports(mc_ctx, mpath, mtxt)))(),
                            {
                                let inlines = al_at(info, 0);
                                let imps = al_at(info, 1);
                                if (!inlines.contains_key(mname)) {
                                    cons(None, concat("Module error: file ", mpath, " must declare (module ", mname, " ...)"))
                                } else if al_truthy(&(xac_str_list_contains_p(imps, mname))) {
                                    cons(None, concat("Module error: circular import detected: ", mname, " -> ", mname))
                                } else {
                                    let ext_imps = xac_filter_ext_imports_loop(imps, inlines, None);
                                    let part = vec![cons(mpath, mtxt), mname, ext_imps, al_at(info, 2), al_vec_get_or(info, 3, None)];
                                    let st1 = cons(vec![sym("finish"), mname, part], rem);
                                    let st2 = xac_push_visit_frames(reverse(ext_imps), al_wrap((depth + 1)), st1);
                                    xac_resolve_dfs_prepped(st2, map_put(visiting, mname, true), cons(mname, active), visited, al_wrap((cnt + 1)), ordered_rev, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
                                }
                            }
                        )
                    )
                )
            }
        }
    }
}

/// Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1.
// !caps: (!fs !exec !try)
pub fn xac_resolve_dfs_loop(stack: Vec<Val>, visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: i64, ordered_rev: Vec<Val>, entry_dir: String, lib_dir: Val, mc_ctx: Val) -> XacResult<Val> {
    xac_resolve_dfs_prepped(stack, visiting, active, visited, cnt, ordered_rev, entry_dir, lib_dir, xac_prep_mod_root(entry_dir), xac_prep_mod_root(lib_dir), mc_ctx)
}

/// Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path.
// !caps: (!fs-ro !exec !try)
pub fn xac_module_output_alias_loop(output: Val, out_st: Val, modules: Val) -> Val {
    if modules.is_none() {
        None
    } else {
        al_or(
            xac_output_alias_st_p(output, out_st, head(head(modules))),
            || xac_module_output_alias_loop(output, out_st, tail(modules))
        )
    }
}

/// Check whether a build output path aliases any resolved imported module file.
// !caps: (!fs-ro !exec !try)
pub fn xac_module_output_alias_p(output: Val, modules: Vec<XacStrpair>) -> bool {
    if (output.is_none() || modules.is_none()) {
        None
    } else {
        let out_st = xac_try_stat(output);
        if out_st.is_none() {
            None
        } else {
            xac_module_output_alias_loop(output, out_st, modules)
        }
    }
}

/// Project resolved records back to source pairs for bundling and output-alias checks.
// local
fn xac_dep_source_pairs(parts: Vec<Val>, acc: Vec<XacStrpair>) -> Vec<XacStrpair> {
    if parts.is_none() {
        reverse(acc)
    } else {
        xac_dep_source_pairs(tail(parts), cons(al_at(head(parts), 0), acc))
    }
}

/// Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe).
// local
// !caps: (!fs !exec !try)
fn xac_resolve_entry_deps_info_mc(opts: XacOpts, entry_path: String, lib_ok: bool, pre_mc: Val) -> XacTagged<Val> {
    let lib_err = (if al_truthy(&(lib_ok)) { None } else { xac_validate_lib_dir(opts) });
    if (!lib_err.is_none()) {
        cons(sym("err"), lib_err)
    } else {
        let mc_res = (if al_eq(pre_mc, sym("probe")) { xac_mc_meta_context(opts) } else { pre_mc });
        if al_eq(head(mc_res), sym("err")) {
            mc_res
        } else {
            xac_let_ok_with(
                e(cons(sym("err"), e)),
                src(xac_try_read_file(entry_path))(),
                {
                    let mc_ctx = (if al_eq(head(mc_res), sym("ok")) { tail(mc_res) } else { None });
                    if (!al_truthy(&(xac_src_may_have_import_code_p(src)))) {
                        cons(sym("direct"), cons(entry_path, src))
                    } else {
                        xac_let_ok_with(
                            e(cons(sym("err"), e)),
                            (info(xac_mc_scan_file_imports(mc_ctx, entry_path, src)))(),
                            {
                                let inlines = al_at(info, 0);
                                let imps = al_at(info, 1);
                                let ext_imps = xac_filter_ext_imports_loop(imps, inlines, None);
                                if ext_imps.is_none() {
                                    cons(sym("direct"), cons(entry_path, src))
                                } else {
                                    let entry_dir = xac_dirname(entry_path);
                                    let lib_dir = opts.get("lib-dir");
                                    let entry_r = xac_prep_mod_root(entry_dir);
                                    let lib_r = xac_prep_mod_root(lib_dir);
                                    let init_st = xac_push_visit_frames(reverse(ext_imps), 1, None);
                                    xac_let_ok_with(
                                        e(cons(sym("err"), e)),
                                        (mods(xac_resolve_dfs_prepped(init_st, HashMap::new(), None, HashMap::new(), 0, None, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)))(),
                                        {
                                            let pairs = xac_dep_source_pairs(mods, None);
                                            if (al_truthy(&(xac_module_output_alias_p(opts.get("bin"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("out-obj"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("link-exe"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("link-shared"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("link-staticlib"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("emit-header"), pairs))) ||
                                                al_truthy(&(xac_module_output_alias_p(opts.get("emit-modulemap"), pairs))) ||
                                                ((al_truthy(&(opts.get("expand-macros"))) ||
                                                        al_truthy(&(opts.get("emit-air"))) ||
                                                        al_truthy(&(opts.get("emit-air-l")))) &&
                                                    al_truthy(&(xac_module_output_alias_p(opts.get("lean-out"), pairs))))) {
                                                cons(sym("err"), "output aliases an imported source")
                                            } else {
                                                cons(
                                                    sym("mods"),
                                                    append(mods, vec![vec![cons(entry_path, src), None, None, None, al_vec_get_or(info, 3, None)]])
                                                )
                                            }
                                        }
                                    )
                                }
                            }
                        )
                    }
                }
            )
        }
    }
}

/// Resolve transitive imports and retain their metadata for macro expansion, with the entry record last.
// local
// !caps: (!fs !exec !try)
fn xac_resolve_entry_deps_info(opts: XacOpts, entry_path: String, lib_ok: bool) -> XacTagged<Val> {
    xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, sym("probe"))
}

/// Return the original source pairs to callers that do not need Tier 1 dependency metadata.
// local
// !caps: (!fs !exec !try)
fn xac_resolve_entry_deps_ex(opts: XacOpts, entry_path: String, lib_ok: bool) -> XacTagged<Val> {
    let r = xac_resolve_entry_deps_info(opts, entry_path, lib_ok);
    if al_eq(head(r), sym("mods")) {
        cons(sym("mods"), xac_dep_source_pairs(tail(r), None))
    } else {
        r
    }
}

/// Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing.
// !caps: (!fs !exec !try)
pub fn xac_resolve_entry_deps(opts: XacOpts, entry_path: String) -> XacTagged<Val> {
    xac_resolve_entry_deps_ex(opts, entry_path, None)
}

/// Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
/// stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
pub fn xac_concat_pair_contents_loop(pairs: Vec<XacStrpair>, acc: XacStrlist) -> String {
    if pairs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let raw = tail(head(pairs));
        let n = raw.len();
        let sb = xac_skip_shebang(raw, n);
        let txt = if (sb > 0) {
            concat("\n", (&raw[sb..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            raw
        };
        let tn = txt.len();
        let acc1 = cons(txt, acc);
        let acc2 = (if ((tn > 0) && (al_at(txt, -1) == 10)) { acc1 } else { cons("\n", acc1) });
        xac_concat_pair_contents_loop(tail(pairs), acc2)
    }
}

/// Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache.
// local
fn xac_macro_pairs_p(pairs: Vec<XacStrpair>) -> bool {
    if al_truthy(&(pairs)) {
        al_or(xac_may_have_defmacro_p(tail(head(pairs))), || xac_macro_pairs_p(tail(pairs)))
    } else {
        None
    }
}

/// Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid.
// local
fn xac_macro_hdr_name(hdr: Val) -> Val {
    let s = (if pairp(hdr) { head(hdr) } else { hdr });
    if (symbolp(s) && (!s.is_none())) {
        string_downcase(s.to_string())
    } else {
        None
    }
}

/// Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms.
// local
fn xac_macro_add_name(nm: Val, names: XacStrset) -> Val {
    if (stringp(nm) && (nm.len() > 0) && (!(al_truthy(&(xac_starts_with_p(nm, "__mg_")))))) {
        map_put(names, nm, true)
    } else {
        None
    }
}

/// Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs.
// local
fn xac_macro_add_struct_fields(sname: String, stk: Vec<Val>, names: XacStrset) -> Val {
    if stk.is_none() {
        names
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xac_macro_add_struct_fields(sname, rem, names)
        } else if symbolp(x) {
            let fn_ = string_downcase(x.to_string());
            let a = xac_macro_add_name(concat(sname, "-", fn_), names);
            let b = (if al_truthy(&(a)) { xac_macro_add_name(concat(sname, "-with-", fn_), a) } else { None });
            if al_truthy(&(b)) {
                xac_macro_add_struct_fields(sname, rem, b)
            } else {
                None
            }
        } else if pairp(x) {
            xac_macro_add_struct_fields(sname, cons(head(x), cons(tail(x), rem)), names)
        } else {
            xac_macro_add_struct_fields(sname, rem, names)
        }
    }
}

/// Record `<variant>-<field>` accessor names for a top-level `data` variant's field list.
// local
fn xac_macro_add_data_fields(vname: String, fields: Val, names: XacStrset) -> Val {
    if fields.is_none() {
        names
    } else if (!pairp(fields)) {
        None
    } else {
        let fl = head(fields);
        let fs = (if pairp(fl) { head(fl) } else { fl });
        let n1 = if (symbolp(fs) && (!fs.is_none())) {
            xac_macro_add_name(concat(vname, "-", string_downcase(fs.to_string())), names)
        } else {
            names
        };
        if al_truthy(&(n1)) {
            xac_macro_add_data_fields(vname, tail(fields), n1)
        } else {
            None
        }
    }
}

/// Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form.
// local
fn xac_macro_add_data_vars_ex(vars: Val, names: XacStrset, nulls: XacStrset) -> Val {
    if vars.is_none() {
        cons(names, nulls)
    } else if (!pairp(vars)) {
        None
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let vn = (if (symbolp(vs) && (!vs.is_none())) { string_downcase(vs.to_string()) } else { None });
        let n1 = (if al_truthy(&(vn)) { xac_macro_add_name(vn, names) } else { None });
        let n2 = (if al_truthy(&(n1)) { xac_macro_add_name(concat(vn, "-p"), n1) } else { None });
        let n3 = (if (al_truthy(&(n2)) && pairp(v)) { xac_macro_add_data_fields(vn, tail(v), n2) } else { n2 });
        let is_nullary = (symbolp(v) || (pairp(v) && tail(v).is_none()));
        let nu1 = if (al_truthy(&(n3)) && al_truthy(&(is_nullary)) && al_truthy(&(vn))) {
            map_put(nulls, vn, true)
        } else {
            nulls
        };
        if al_truthy(&(n3)) {
            xac_macro_add_data_vars_ex(tail(vars), n3, nu1)
        } else {
            None
        }
    }
}

/// Record method names declared by a top-level `trait` form.
// local
fn xac_macro_add_trait_methods(ms: Val, names: XacStrset) -> Val {
    if ms.is_none() {
        names
    } else if (!pairp(ms)) {
        None
    } else {
        let m = head(ms);
        let mn = if (pairp(m) && symbolp(head(m)) && (!head(m).is_none())) {
            string_downcase(head(m).to_string())
        } else {
            None
        };
        let n1 = (if al_truthy(&(mn)) { xac_macro_add_name(mn, names) } else { None });
        if al_truthy(&(n1)) {
            xac_macro_add_trait_methods(tail(ms), n1)
        } else {
            None
        }
    }
}

/// Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
/// top-level `defmacro`, `progn`, bare expressions, or malformed forms.
// local
fn xac_macro_ambient_forms(forms: Val, names: XacStrset, typs: XacStrset, nulls: XacStrset) -> Val {
    if forms.is_none() {
        vec![names, typs, nulls]
    } else if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        if ((!pairp(f)) ||
            (!symbolp(head(f))) ||
            head(f).is_none() ||
            (xac_proper_list_len_loop(f, 0) < 2)) {
            None
        } else {
            let hn = string_downcase(head(f).to_string());
            let st = (if ((hn == "module") ||
                (hn == "import") ||
                (hn == "export") ||
                (hn == "impl") ||
                (hn == "export-c")) { vec![names, typs, nulls] } else { (if ((hn == "def") ||
                (hn == "def-") ||
                (hn == "defun") ||
                (hn == "defun-local") ||
                (hn == "defvar") ||
                (hn == "extern-c")) { {
                let n1 = xac_macro_add_name(xac_macro_hdr_name(head(tail(f))), names);
                if al_truthy(&(n1)) {
                    vec![n1, typs, nulls]
                } else {
                    None
                }
            } } else { (if (hn == "type") { {
                let tn = xac_macro_hdr_name(head(tail(f)));
                let n1 = (if al_truthy(&(tn)) { xac_macro_add_name(tn, names) } else { None });
                if al_truthy(&(n1)) {
                    vec![n1, map_put(typs, tn, true), nulls]
                } else {
                    None
                }
            } } else { (if ((hn == "struct") || (hn == "defstruct")) { {
                let sn = xac_macro_hdr_name(head(tail(f)));
                let a = (if al_truthy(&(sn)) { xac_macro_add_name(sn, names) } else { None });
                let b = (if al_truthy(&(a)) { xac_macro_add_name(concat("make-", sn), a) } else { None });
                let c = (if al_truthy(&(b)) { xac_macro_add_name(concat(sn, "-p"), b) } else { None });
                let d = (if al_truthy(&(c)) { xac_macro_add_struct_fields(sn, tail(tail(f)), c) } else { None });
                if al_truthy(&(d)) {
                    vec![d, map_put(typs, sn, true), nulls]
                } else {
                    None
                }
            } } else { (if (hn == "data") { {
                let dn = xac_macro_hdr_name(head(tail(f)));
                let a = (if al_truthy(&(dn)) { xac_macro_add_name(dn, names) } else { None });
                let b = (if al_truthy(&(a)) { xac_macro_add_name(concat(dn, "-p"), a) } else { None });
                let pr = (if al_truthy(&(b)) { xac_macro_add_data_vars_ex(tail(tail(f)), b, nulls) } else { None });
                if al_truthy(&(pr)) {
                    vec![head(pr), map_put(typs, dn, true), tail(pr)]
                } else {
                    None
                }
            } } else { (if (hn == "trait") { {
                let tn = xac_macro_hdr_name(head(tail(f)));
                let a = (if al_truthy(&(tn)) { xac_macro_add_name(tn, names) } else { None });
                let b = (if al_truthy(&(a)) { xac_macro_add_trait_methods(tail(tail(f)), a) } else { None });
                if al_truthy(&(b)) {
                    vec![b, typs, nulls]
                } else {
                    None
                }
            } } else { None }) }) }) }) }) });
            if al_truthy(&(st)) {
                xac_macro_ambient_forms(tail(forms), al_at(st, 0), al_at(st, 1), al_at(st, 2))
            } else {
                None
            }
        }
    }
}

/// Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
/// return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
// local
fn xac_macro_ambient_scope(parts: Vec<Val>, names: XacStrset, typs: XacStrset, nulls: XacStrset) -> Val {
    if parts.is_none() {
        vec![names, typs, nulls]
    } else {
        let part = head(parts);
        if al_truthy(&(al_at(part, 3))) {
            xac_macro_ambient_scope(tail(parts), names, typs, nulls)
        } else {
            let cached = al_vec_get_or(part, 4, None);
            let r = (if (!cached.is_none()) { cons(true, cached) } else { xac_parse_lisp(tail(al_at(part, 0))) });
            if al_truthy(&(head(r))) {
                let st = xac_macro_ambient_forms(tail(r), names, typs, nulls);
                if al_truthy(&(st)) {
                    xac_macro_ambient_scope(tail(parts), al_at(st, 0), al_at(st, 1), al_at(st, 2))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Push vector elements onto an iterative AST worklist.
// local
fn xac_macro_push_vec(v: Val, i: i64, n: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        stk
    } else {
        xac_macro_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))
    }
}

/// Collect all lowercased symbol names appearing anywhere in an AST worklist.
// local
fn xac_mac_all_syms(stk: Vec<Val>, out: XacStrlist) -> XacStrlist {
    if stk.is_none() {
        out
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xac_mac_all_syms(rem, cons(string_downcase(x.to_string()), out))
        } else if pairp(x) {
            xac_mac_all_syms(cons(head(x), cons(tail(x), rem)), out)
        } else if vecp(x) {
            xac_mac_all_syms(xac_macro_push_vec(x, 0, x.len(), rem), out)
        } else {
            xac_mac_all_syms(rem, out)
        }
    }
}

/// Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set.
// local
fn xac_mac_bind_one(p: Val, lex: XacStrset) -> XacStrset {
    let s = (if pairp(p) { head(p) } else { p });
    if (symbolp(s) && (!s.is_none())) {
        let sn = string_downcase(s.to_string());
        if (sn == "&rest") {
            lex
        } else {
            map_put(lex, sn, true)
        }
    } else {
        lex
    }
}

/// Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set.
// local
fn xac_mac_bind_ps(ps: Val, lex: XacStrset) -> XacStrset {
    if ps.is_none() {
        lex
    } else if pairp(ps) {
        xac_mac_bind_ps(tail(ps), xac_mac_bind_one(head(ps), lex))
    } else {
        xac_mac_bind_one(ps, lex)
    }
}

/// Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist.
// local
fn xac_mac_push_lex(xs: Val, lex: XacStrset, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xac_mac_push_lex(tail(xs), lex, cons(cons(head(xs), lex), stk))
    } else {
        cons(cons(xs, lex), stk)
    }
}

/// Push all elements (including dotted tail) onto a plain AST worklist.
// local
fn xac_mac_push_any(xs: Val, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xac_mac_push_any(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
fn xac_mac_push_qq_vec(v: Val, i: i64, n: i64, d: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        stk
    } else {
        xac_mac_push_qq_vec(v, al_wrap((i + 1)), n, d, cons(cons(al_vec_ref(v, i), d), stk))
    }
}

/// Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
// local
fn xac_mac_push_qq_list(xs: Val, d: i64, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xac_mac_push_qq_list(tail(xs), d, cons(cons(head(xs), d), stk))
    } else {
        cons(cons(xs, d), stk)
    }
}

/// Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions.
// local
fn xac_mac_push_qq_unq(stk: Vec<Val>, lex: XacStrset, out: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let d = tail(it);
        if vecp(e) {
            xac_mac_push_qq_unq(xac_mac_push_qq_vec(e, 0, e.len(), d, rem), lex, out)
        } else if (!pairp(e)) {
            xac_mac_push_qq_unq(rem, lex, out)
        } else {
            let hd = head(e);
            let tl = tail(e);
            if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
                xac_mac_push_qq_unq(xac_mac_push_qq_list(tl, d, rem), lex, out)
            } else if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "unquote") ||
                    (string_downcase(hd.to_string()) == "unquote-splicing")) &&
                pairp(tl) &&
                tail(tl).is_none()) {
                if (d == 0) {
                    xac_mac_push_qq_unq(rem, lex, cons(cons(head(tl), lex), out))
                } else {
                    xac_mac_push_qq_unq(cons(cons(head(tl), al_wrap((d - 1))), rem), lex, out)
                }
            } else if (symbolp(hd) &&
                (string_downcase(hd.to_string()) == "quasiquote") &&
                pairp(tl) &&
                tail(tl).is_none()) {
                xac_mac_push_qq_unq(cons(cons(head(tl), al_wrap((d + 1))), rem), lex, out)
            } else {
                xac_mac_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out)
            }
        }
    }
}

/// Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern.
// local
fn xac_mac_pat_lex(stk: Vec<Val>, lex: XacStrset) -> XacStrset {
    if stk.is_none() {
        lex
    } else {
        let p = head(stk);
        let rem = tail(stk);
        if (p.is_none() || al_eq(p, true) || numberp(p) || f64p(p) || stringp(p)) {
            xac_mac_pat_lex(rem, lex)
        } else if symbolp(p) {
            let sn = string_downcase(p.to_string());
            if (sn == "_") {
                xac_mac_pat_lex(rem, lex)
            } else {
                xac_mac_pat_lex(rem, map_put(lex, sn, true))
            }
        } else if pairp(p) {
            if (symbolp(head(p)) &&
                ((string_downcase(head(p).to_string()) == "quote") ||
                    (string_downcase(head(p).to_string()) == "__xa_vec_lit"))) {
                xac_mac_pat_lex(rem, lex)
            } else {
                xac_mac_pat_lex(xac_mac_push_any(tail(p), rem), lex)
            }
        } else {
            xac_mac_pat_lex(rem, lex)
        }
    }
}

/// Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing).
// local
fn xac_mac_clause_pat_lex(pat: Val, lex: XacStrset) -> XacStrset {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        lex
    } else {
        xac_mac_pat_lex(vec![pat], lex)
    }
}

/// Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked.
// local
fn xac_mac_push_pat_ctors(pstk: Vec<Val>, lex: XacStrset, stk: Vec<Val>) -> Vec<Val> {
    if pstk.is_none() {
        stk
    } else {
        let p = head(pstk);
        let rem = tail(pstk);
        if (!pairp(p)) {
            xac_mac_push_pat_ctors(rem, lex, stk)
        } else {
            let hd = head(p);
            if (!symbolp(hd)) {
                xac_mac_push_pat_ctors(rem, lex, stk)
            } else {
                let hn = string_downcase(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xac_mac_push_pat_ctors(rem, lex, stk)
                } else if ((hn == "or") ||
                    (hn == "cons") ||
                    (hn == "list") ||
                    (hn == "vec") ||
                    (hn == "and") ||
                    (hn == "as")) {
                    xac_mac_push_pat_ctors(xac_mac_push_any(tail(p), rem), lex, stk)
                } else {
                    xac_mac_push_pat_ctors(xac_mac_push_any(tail(p), rem), lex, cons(cons(hd, lex), stk))
                }
            }
        }
    }
}

/// Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`.
// local
fn xac_mac_scan_let_bnds(bnds: Val, lex: XacStrset, blex: XacStrset, is_st: bool, stk: Vec<Val>, out: XacStrlist) -> Val {
    if (!pairp(bnds)) {
        vec![stk, blex, out]
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            let lhs = head(b);
            let s1 = cons(cons(head(tail(b)), (if al_truthy(&(is_st)) { blex } else { lex })), stk);
            let nb = xac_mac_bind_one(lhs, blex);
            let out1 = (if (pairp(lhs) && pairp(tail(lhs))) { xac_mac_all_syms(vec![tail(lhs)], out) } else { out });
            xac_mac_scan_let_bnds(tail(bnds), lex, nb, is_st, s1, out1)
        } else {
            let nb = xac_mac_bind_one((if pairp(b) { head(b) } else { b }), blex);
            xac_mac_scan_let_bnds(tail(bnds), lex, nb, is_st, stk, out)
        }
    }
}

/// Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list.
// local
fn xac_mac_scan_param_meta(ps: Val, lex: XacStrset, stk: Vec<Val>, out: XacStrlist) -> (Vec<Val>, XacStrlist) {
    if (!pairp(ps)) {
        cons(stk, out)
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))) {
            let out1 = xac_mac_all_syms(vec![head(tail(p))], out);
            let stk1 = (if pairp(tail(tail(p))) { cons(cons(nth(2, p), lex), stk) } else { stk });
            xac_mac_scan_param_meta(tail(ps), lex, stk1, out1)
        } else {
            xac_mac_scan_param_meta(tail(ps), lex, stk, out)
        }
    }
}

/// Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning.
// local
fn xac_mac_scan_case_cls(cls: Val, lex: XacStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xac_mac_scan_case_cls(tail(cls), lex, xac_mac_push_lex(tail(cl), lex, stk))
        } else {
            xac_mac_scan_case_cls(tail(cls), lex, stk)
        }
    }
}

/// Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed.
// local
fn xac_mac_scan_match_cls(cls: Val, isrecv: bool, lex: XacStrset, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        if (!pairp(cl)) {
            xac_mac_scan_match_cls(tail(cls), isrecv, lex, stk)
        } else {
            let pat = head(cl);
            let crem = tail(cl);
            if (al_truthy(&(isrecv)) &&
                pairp(pat) &&
                symbolp(head(pat)) &&
                (string_downcase(head(pat).to_string()) == ":after") &&
                pairp(tail(pat))) {
                xac_mac_scan_match_cls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xac_mac_push_lex(crem, lex, stk)))
            } else {
                let nlex = xac_mac_clause_pat_lex(pat, lex);
                let stk1 = xac_mac_push_pat_ctors(vec![pat], lex, xac_mac_push_lex(crem, nlex, stk));
                xac_mac_scan_match_cls(tail(cls), isrecv, lex, stk1)
            }
        }
    }
}

/// Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`).
// local
fn xac_mac_scan_eval_syms(stk: Vec<Val>, out: XacStrlist) -> XacStrlist {
    if stk.is_none() {
        out
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let lex = tail(it);
        if symbolp(e) {
            let sn = string_downcase(e.to_string());
            if lex.contains_key(sn) {
                xac_mac_scan_eval_syms(rem, out)
            } else {
                xac_mac_scan_eval_syms(rem, cons(sn, out))
            }
        } else if (!pairp(e)) {
            xac_mac_scan_eval_syms(rem, out)
        } else if (!symbolp(head(e))) {
            xac_mac_scan_eval_syms(xac_mac_push_lex(e, lex, rem), out)
        } else {
            let hd = head(e);
            let args = tail(e);
            let hn = string_downcase(head(e).to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xac_mac_scan_eval_syms(rem, out)
            } else if ((hn == "quasiquote") && pairp(args) && tail(args).is_none()) {
                xac_mac_scan_eval_syms(xac_mac_push_qq_unq(vec![cons(head(args), 0)], lex, rem), out)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args)) {
                let pr = xac_mac_scan_let_bnds(head(args), lex, lex, (hn == "let*"), rem, out);
                xac_mac_scan_eval_syms(xac_mac_push_lex(tail(args), al_at(pr, 1), al_at(pr, 0)), al_at(pr, 2))
            } else if (((hn == "mv-let") || (hn == "bind")) && pairp(args) && pairp(tail(args))) {
                let nlex = xac_mac_bind_ps(head(args), lex);
                xac_mac_scan_eval_syms(cons(cons(head(tail(args)), lex), xac_mac_push_lex(tail(tail(args)), nlex, rem)), out)
            } else if ((hn == "lambda") && pairp(args)) {
                let nlex = xac_mac_bind_ps(head(args), lex);
                let pm = xac_mac_scan_param_meta(head(args), nlex, rem, out);
                let aft0 = tail(args);
                let has_ret = if pairp(aft0) {
                    (if al_truthy(&(xac_arrow_sym_p(head(aft0)))) { pairp(tail(aft0)) } else { None })
                } else {
                    None
                };
                let out1 = if al_truthy(&(has_ret)) {
                    xac_mac_all_syms(vec![head(tail(aft0))], tail(pm))
                } else {
                    tail(pm)
                };
                let stk1 = if (al_truthy(&(has_ret)) && pairp(head(tail(aft0))) && pairp(tail(head(tail(aft0))))) {
                    cons(cons(head(tail(head(tail(aft0)))), map_put(nlex, "result", true)), head(pm))
                } else {
                    head(pm)
                };
                let aft1 = (if al_truthy(&(has_ret)) { tail(tail(aft0)) } else { aft0 });
                let body = xac_skip_cap_spec(aft1);
                xac_mac_scan_eval_syms(xac_mac_push_lex(body, nlex, stk1), out1)
            } else if ((hn == "case") && pairp(args)) {
                xac_mac_scan_eval_syms(cons(cons(head(args), lex), xac_mac_scan_case_cls(tail(args), lex, rem)), out)
            } else if ((hn == "match") && pairp(args)) {
                xac_mac_scan_eval_syms(cons(cons(head(args), lex), xac_mac_scan_match_cls(tail(args), None, lex, rem)), out)
            } else if (hn == "recv-match") {
                xac_mac_scan_eval_syms(xac_mac_scan_match_cls(args, true, lex, rem), out)
            } else {
                xac_mac_scan_eval_syms(cons(cons(hd, lex), xac_mac_push_lex(args, lex, rem)), out)
            }
        }
    }
}

/// Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`.
// local
fn xac_mac_add_sym_list(xs: Val, acc: XacStrset) -> XacStrset {
    if (!pairp(xs)) {
        acc
    } else {
        let s = head(xs);
        xac_mac_add_sym_list(tail(xs), if (symbolp(s) && (!s.is_none())) {
            map_put(acc, string_downcase(s.to_string()), true)
        } else {
            acc
        })
    }
}

/// Collect all names defined inside one module body (used for local def sets and `(export *)` resolution).
// local
fn xac_mac_mod_def_set(body: Val, defs: XacStrset, typs: XacStrset) -> (XacStrset, XacStrset) {
    if (!pairp(body)) {
        cons(defs, typs)
    } else {
        let f = head(body);
        if ((!pairp(f)) || (!symbolp(head(f))) || (!pairp(tail(f)))) {
            xac_mac_mod_def_set(tail(body), defs, typs)
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "def") ||
                (hn == "def-") ||
                (hn == "defun") ||
                (hn == "defun-local") ||
                (hn == "defmacro")) {
                let nm = xac_macro_hdr_name(head(tail(f)));
                xac_mac_mod_def_set(tail(body), (if al_truthy(&(nm)) { map_put(defs, nm, true) } else { defs }), typs)
            } else if (hn == "type") {
                let tn = xac_macro_hdr_name(head(tail(f)));
                xac_mac_mod_def_set(tail(body), (if al_truthy(&(tn)) { map_put(defs, tn, true) } else { defs }), (if al_truthy(&(tn)) { map_put(typs, tn, true) } else { typs }))
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let sn = xac_macro_hdr_name(head(tail(f)));
                let d1 = if al_truthy(&(sn)) {
                    map_put(map_put(map_put(defs, sn, true), concat("make-", sn), true), concat(sn, "-p"), true)
                } else {
                    defs
                };
                let d2 = if al_truthy(&(sn)) {
                    al_or(xac_macro_add_struct_fields(sn, tail(tail(f)), d1), || d1)
                } else {
                    d1
                };
                xac_mac_mod_def_set(tail(body), d2, (if al_truthy(&(sn)) { map_put(typs, sn, true) } else { typs }))
            } else if (hn == "data") {
                let dn = xac_macro_hdr_name(head(tail(f)));
                let d1 = (if al_truthy(&(dn)) { map_put(map_put(defs, dn, true), concat(dn, "-p"), true) } else { defs });
                let pr = if al_truthy(&(dn)) {
                    xac_macro_add_data_vars_ex(tail(tail(f)), d1, HashMap::new())
                } else {
                    None
                };
                let d2 = (if al_truthy(&(pr)) { head(pr) } else { d1 });
                xac_mac_mod_def_set(tail(body), d2, (if al_truthy(&(dn)) { map_put(typs, dn, true) } else { typs }))
            } else if (hn == "trait") {
                let tn = xac_macro_hdr_name(head(tail(f)));
                let d1 = (if al_truthy(&(tn)) { map_put(defs, tn, true) } else { defs });
                let d2 = if al_truthy(&(tn)) {
                    al_or(xac_macro_add_trait_methods(tail(tail(f)), d1), || d1)
                } else {
                    d1
                };
                xac_mac_mod_def_set(tail(body), d2, typs)
            } else {
                xac_mac_mod_def_set(tail(body), defs, typs)
            }
        }
    }
}

/// Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`.
// local
fn xac_mac_mod_exports(body: Val, all_defs: XacStrset, exps: XacStrset) -> XacStrset {
    if (!pairp(body)) {
        exps
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            let syms = tail(f);
            if (pairp(syms) && symbolp(head(syms)) && (head(syms).to_string() == "*")) {
                all_defs
            } else {
                xac_mac_mod_exports(tail(body), all_defs, xac_mac_add_sym_list(syms, exps))
            }
        } else {
            xac_mac_mod_exports(tail(body), all_defs, exps)
        }
    }
}

/// Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`.
// local
fn xac_mac_unqual_imp_opts(opts: Val, only: Val) -> Val {
    if opts.is_none() {
        cons(true, only)
    } else if (!pairp(opts)) {
        None
    } else if (!symbolp(head(opts))) {
        None
    } else {
        let k = string_downcase(head(opts).to_string());
        if (k == ":as") {
            None
        } else if ((k == ":only") && pairp(tail(opts))) {
            xac_mac_unqual_imp_opts(tail(tail(opts)), head(tail(opts)))
        } else {
            None
        }
    }
}

/// Put every key from `src` into `dst`.
// local
fn xac_mac_union_set(ks: XacStrlist, dst: XacStrset) -> XacStrset {
    if ks.is_none() {
        dst
    } else {
        xac_mac_union_set(tail(ks), map_put(dst, head(ks), true))
    }
}

/// Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form.
// local
fn xac_mac_put_struct_vmap(sname: String, stk: Vec<Val>, f: Val, vmap: HashMap<String, Val>) -> HashMap<String, Val> {
    if stk.is_none() {
        vmap
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xac_mac_put_struct_vmap(sname, rem, f, vmap)
        } else if symbolp(x) {
            let fn_ = string_downcase(x.to_string());
            xac_mac_put_struct_vmap(sname, rem, f, map_put(map_put(vmap, concat(sname, "-", fn_), f), concat(sname, "-with-", fn_), f))
        } else if pairp(x) {
            xac_mac_put_struct_vmap(sname, cons(head(x), cons(tail(x), rem)), f, vmap)
        } else {
            xac_mac_put_struct_vmap(sname, rem, f, vmap)
        }
    }
}

/// Index data variant constructors/predicates into `vmap` pointing to the defining `data` form.
// local
fn xac_mac_put_data_vmap(vars: Val, f: Val, vmap: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(vars)) {
        vmap
    } else {
        let v = head(vars);
        let vs = (if pairp(v) { head(v) } else { v });
        let v1 = if (symbolp(vs) && (!vs.is_none())) {
            {
                let vn = string_downcase(vs.to_string());
                map_put(map_put(vmap, vn, f), concat(vn, "-p"), f)
            }
        } else {
            vmap
        };
        xac_mac_put_data_vmap(tail(vars), f, v1)
    }
}

/// Index target module macros, local+imported defs, pure helper value map, and type map in one body pass.
// local
fn xac_mac_index_target(body: Val, dep_exps: HashMap<String, XacStrset>, macs: Vec<Val>, mset: XacStrset, defs: XacStrset, vmap: HashMap<String, Val>, tmap: HashMap<String, Val>) -> Val {
    if (!pairp(body)) {
        vec![reverse(macs), mset, defs, vmap, tmap]
    } else {
        let f = head(body);
        if ((!pairp(f)) || (!symbolp(head(f))) || (!pairp(tail(f)))) {
            xac_mac_index_target(tail(body), dep_exps, macs, mset, defs, vmap, tmap)
        } else {
            let hn = string_downcase(head(f).to_string());
            if (hn == "defmacro") {
                let mn = xac_macro_hdr_name(head(tail(f)));
                xac_mac_index_target(tail(body), dep_exps, cons(f, macs), (if al_truthy(&(mn)) { map_put(mset, mn, true) } else { mset }), (if al_truthy(&(mn)) { map_put(defs, mn, true) } else { defs }), vmap, tmap)
            } else if (hn == "import") {
                let dn = (if symbolp(head(tail(f))) { string_downcase(head(tail(f)).to_string()) } else { None });
                let uo = (if al_truthy(&(dn)) { xac_mac_unqual_imp_opts(tail(tail(f)), None) } else { None });
                let defs1 = (if uo.is_none() { defs } else { (if (!tail(uo).is_none()) { xac_mac_add_sym_list(tail(uo), defs) } else { (if (al_truthy(&(dn)) && dep_exps.contains_key(dn)) { xac_mac_union_set(map_keys(dep_exps.get(dn)), defs) } else { defs }) }) });
                xac_mac_index_target(tail(body), dep_exps, macs, mset, defs1, vmap, tmap)
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                let nm = xac_macro_hdr_name(head(tail(f)));
                xac_mac_index_target(tail(body), dep_exps, macs, mset, (if al_truthy(&(nm)) { map_put(defs, nm, true) } else { defs }), if (al_truthy(&(nm)) && (xac_proper_list_len_loop(f, 0) >= 4)) {
                    map_put(vmap, nm, f)
                } else {
                    vmap
                }, tmap)
            } else if (hn == "type") {
                let tn = xac_macro_hdr_name(head(tail(f)));
                xac_mac_index_target(tail(body), dep_exps, macs, mset, (if al_truthy(&(tn)) { map_put(defs, tn, true) } else { defs }), vmap, (if al_truthy(&(tn)) { map_put(tmap, tn, f) } else { tmap }))
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let sn = xac_macro_hdr_name(head(tail(f)));
                let d1 = if al_truthy(&(sn)) {
                    map_put(map_put(map_put(defs, sn, true), concat("make-", sn), true), concat(sn, "-p"), true)
                } else {
                    defs
                };
                let d2 = if al_truthy(&(sn)) {
                    al_or(xac_macro_add_struct_fields(sn, tail(tail(f)), d1), || d1)
                } else {
                    d1
                };
                let v1 = if al_truthy(&(sn)) {
                    xac_mac_put_struct_vmap(sn, tail(tail(f)), f, map_put(map_put(vmap, concat("make-", sn), f), concat(sn, "-p"), f))
                } else {
                    vmap
                };
                xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, v1, (if al_truthy(&(sn)) { map_put(tmap, sn, f) } else { tmap }))
            } else if (hn == "data") {
                let dn = xac_macro_hdr_name(head(tail(f)));
                let d1 = (if al_truthy(&(dn)) { map_put(map_put(defs, dn, true), concat(dn, "-p"), true) } else { defs });
                let pr = if al_truthy(&(dn)) {
                    xac_macro_add_data_vars_ex(tail(tail(f)), d1, HashMap::new())
                } else {
                    None
                };
                let d2 = (if al_truthy(&(pr)) { head(pr) } else { d1 });
                let v1 = if al_truthy(&(dn)) {
                    xac_mac_put_data_vmap(tail(tail(f)), f, map_put(vmap, concat(dn, "-p"), f))
                } else {
                    vmap
                };
                xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, v1, (if al_truthy(&(dn)) { map_put(tmap, dn, f) } else { tmap }))
            } else if (hn == "trait") {
                let tn = xac_macro_hdr_name(head(tail(f)));
                let d1 = (if al_truthy(&(tn)) { map_put(defs, tn, true) } else { defs });
                let d2 = if al_truthy(&(tn)) {
                    al_or(xac_macro_add_trait_methods(tail(tail(f)), d1), || d1)
                } else {
                    d1
                };
                xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, vmap, tmap)
            } else {
                xac_mac_index_target(tail(body), dep_exps, macs, mset, defs, vmap, tmap)
            }
        }
    }
}

/// Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types).
// local
fn xac_mac_filter_local_refs(all_s: XacStrlist, vmap: HashMap<String, Val>, tmap: HashMap<String, Val>, acc: XacStrlist) -> XacStrlist {
    if all_s.is_none() {
        acc
    } else {
        let nm = head(all_s);
        if (tmap.contains_key(nm) ||
            (vmap.contains_key(nm) &&
                al_truthy(&({
                    let hf = vmap.get(nm);
                    (pairp(hf) && (symbolp(head(hf)) && (string_downcase(head(hf).to_string()) == "data")))
                })))) {
            xac_mac_filter_local_refs(tail(all_s), vmap, tmap, cons(nm, acc))
        } else {
            xac_mac_filter_local_refs(tail(all_s), vmap, tmap, acc)
        }
    }
}

/// Test whether any symbol in `xs` is present in `sset`.
// local
fn xac_mac_any_in_set_p(xs: XacStrlist, sset: XacStrset) -> bool {
    if xs.is_none() {
        None
    } else if sset.contains_key(head(xs)) {
        true
    } else {
        xac_mac_any_in_set_p(tail(xs), sset)
    }
}

/// Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`).
// local
fn xac_mac_any_multi_wave_p(macs: Vec<Val>, mset: XacStrset) -> bool {
    if macs.is_none() {
        None
    } else {
        let mf = head(macs);
        if (xac_proper_list_len_loop(mf, 0) < 4) {
            true
        } else {
            let ps = nth(2, mf);
            let body = tail(tail(tail(mf)));
            let mlex = xac_mac_bind_ps(ps, HashMap::new());
            let esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, None), None);
            let all_s = xac_mac_all_syms(vec![body], None);
            if (al_truthy(&(xac_mac_any_in_set_p(esyms, mset))) ||
                al_truthy(&(xac_str_list_contains_p(all_s, "defmacro")))) {
                true
            } else {
                xac_mac_any_multi_wave_p(tail(macs), mset)
            }
        }
    }
}

/// Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
/// When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
// local
fn xac_mac_helper_syms(hf: Val, vmap: HashMap<String, Val>, tmap: HashMap<String, Val>, multi_wave: bool) -> XacStrlist {
    let hhd = string_downcase(head(hf).to_string());
    if ((hhd == "struct") || (hhd == "defstruct") || (hhd == "data") || (hhd == "type")) {
        xac_mac_all_syms(vec![tail(tail(hf))], None)
    } else if (((hhd == "def") || (hhd == "defun") || (hhd == "def-") || (hhd == "defun-local")) &&
        (xac_proper_list_len_loop(hf, 0) >= 4)) {
        let ps = nth(2, hf);
        let hlex = xac_mac_bind_ps(ps, HashMap::new());
        let pm = xac_mac_scan_param_meta(ps, hlex, None, None);
        let rest0 = tail(tail(tail(hf)));
        let has_ret = if pairp(rest0) {
            (if al_truthy(&(xac_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
        } else {
            None
        };
        let out1 = if al_truthy(&(has_ret)) {
            xac_mac_all_syms(vec![head(tail(rest0))], tail(pm))
        } else {
            tail(pm)
        };
        let stk1 = if (al_truthy(&(has_ret)) && pairp(head(tail(rest0))) && pairp(tail(head(tail(rest0))))) {
            cons(cons(head(tail(head(tail(rest0)))), map_put(hlex, "result", true)), head(pm))
        } else {
            head(pm)
        };
        let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
        let hbody = xac_skip_cap_spec(rest1);
        let es = xac_mac_scan_eval_syms(xac_mac_push_lex(hbody, hlex, stk1), out1);
        let all_b = xac_mac_all_syms(vec![hbody], None);
        if al_truthy(&(multi_wave)) {
            append(all_b, es)
        } else {
            xac_mac_filter_local_refs(all_b, vmap, tmap, es)
        }
    } else {
        None
    }
}

/// Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`.
// local
fn xac_mac_macro_roots(macs: Vec<Val>, vmap: HashMap<String, Val>, tmap: HashMap<String, Val>, multi_wave: bool, acc: XacStrlist) -> XacStrlist {
    if macs.is_none() {
        acc
    } else {
        let mf = head(macs);
        if (xac_proper_list_len_loop(mf, 0) < 4) {
            xac_mac_macro_roots(tail(macs), vmap, tmap, multi_wave, xac_mac_all_syms(vec![mf], acc))
        } else {
            let ps = nth(2, mf);
            let body = tail(tail(tail(mf)));
            let mlex = xac_mac_bind_ps(ps, HashMap::new());
            let esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, None), None);
            let all_s = xac_mac_all_syms(vec![body], None);
            let acc1 = if al_truthy(&(multi_wave)) {
                append(all_s, acc)
            } else {
                xac_mac_filter_local_refs(all_s, vmap, tmap, append(esyms, acc))
            };
            xac_mac_macro_roots(tail(macs), vmap, tmap, multi_wave, acc1)
        }
    }
}

/// Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
/// `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
// local
fn xac_mac_reach_conflict_loop(todo: XacStrlist, macs: Vec<Val>, mset: XacStrset, m_defs: XacStrset, vmap: HashMap<String, Val>, tmap: HashMap<String, Val>, amb_all: XacStrset, multi_wave: bool, seen: XacStrset) -> bool {
    if todo.is_none() {
        None
    } else {
        let nm = head(todo);
        let rem = tail(todo);
        if ((string_find(nm, "/", 0) >= 0) || seen.contains_key(nm)) {
            xac_mac_reach_conflict_loop(rem, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, seen)
        } else if ((!al_truthy(&(multi_wave))) && mset.contains_key(nm)) {
            xac_mac_reach_conflict_loop(xac_mac_macro_roots(macs, vmap, tmap, true, None), macs, mset, m_defs, vmap, tmap, amb_all, true, HashMap::new())
        } else if (!m_defs.contains_key(nm)) {
            if amb_all.contains_key(nm) {
                true
            } else {
                xac_mac_reach_conflict_loop(rem, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, map_put(seen, nm, true))
            }
        } else {
            let s1 = map_put(seen, nm, true);
            let t1 = if vmap.contains_key(nm) {
                append(xac_mac_helper_syms(vmap.get(nm), vmap, tmap, multi_wave), rem)
            } else {
                rem
            };
            let t2 = if tmap.contains_key(nm) {
                append(xac_mac_helper_syms(tmap.get(nm), vmap, tmap, multi_wave), t1)
            } else {
                t1
            };
            xac_mac_reach_conflict_loop(t2, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, s1)
        }
    }
}

/// Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally.
// local
fn xac_mac_struct_type_conflict_p(body: Val, local_typs: XacStrset, amb_typs: XacStrset) -> bool {
    if (!pairp(body)) {
        None
    } else {
        let f = head(body);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_truthy(&({
                let hn = string_downcase(head(f).to_string());
                ((hn == "struct") || (hn == "defstruct"))
            })) &&
            pairp(tail(f))) {
            let syms = xac_mac_all_syms(vec![tail(tail(f))], None);
            if al_truthy(&(xac_mac_any_outside_p(syms, local_typs, amb_typs))) {
                true
            } else {
                xac_mac_struct_type_conflict_p(tail(body), local_typs, amb_typs)
            }
        } else {
            xac_mac_struct_type_conflict_p(tail(body), local_typs, amb_typs)
        }
    }
}

/// Return true iff any symbol in `syms` is in `target` and NOT in `local`.
// local
fn xac_mac_any_outside_p(syms: XacStrlist, local: XacStrset, target: XacStrset) -> bool {
    if syms.is_none() {
        None
    } else {
        let s = head(syms);
        if (target.contains_key(s) && (!local.contains_key(s))) {
            true
        } else {
            xac_mac_any_outside_p(tail(syms), local, target)
        }
    }
}

/// Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`.
// local
fn xac_mac_match_nullary_conflict_p(stk: Vec<Val>, m_defs: XacStrset, amb_nulls: XacStrset) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xac_mac_match_nullary_conflict_p(rem, m_defs, amb_nulls)
        } else {
            let hd = head(x);
            if (symbolp(hd) &&
                al_truthy(&({
                    let hn = string_downcase(hd.to_string());
                    ((hn == "match") || (hn == "recv-match"))
                }))) {
                let cls = if (string_downcase(hd.to_string()) == "match") {
                    (if pairp(tail(x)) { tail(tail(x)) } else { None })
                } else {
                    tail(x)
                };
                if al_truthy(&(xac_mac_match_cls_nullary_p(cls, m_defs, amb_nulls))) {
                    true
                } else {
                    xac_mac_match_nullary_conflict_p(xac_mac_push_any(tail(x), rem), m_defs, amb_nulls)
                }
            } else {
                xac_mac_match_nullary_conflict_p(cons(hd, cons(tail(x), rem)), m_defs, amb_nulls)
            }
        }
    }
}

/// Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs).
// local
fn xac_mac_match_cls_nullary_p(cls: Val, m_defs: XacStrset, amb_nulls: XacStrset) -> bool {
    if (!pairp(cls)) {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl) &&
            al_truthy(&(xac_mac_any_outside_p(xac_mac_all_syms(vec![head(cl)], None), m_defs, amb_nulls)))) {
            true
        } else {
            xac_mac_match_cls_nullary_p(tail(cls), m_defs, amb_nulls)
        }
    }
}

/// Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil.
// local
fn xac_mac_part_meta(src: String, cached_forms: Val, amb_typs: XacStrset) -> Val {
    let r = (if (!cached_forms.is_none()) { cons(true, cached_forms) } else { xac_parse_lisp(src) });
    let forms = (if al_truthy(&(head(r))) { tail(r) } else { None });
    let m = (if (pairp(forms) && tail(forms).is_none()) { head(forms) } else { None });
    if ((!pairp(m)) ||
        (!symbolp(head(m))) ||
        (!(string_downcase(head(m).to_string()) == "module")) ||
        (!pairp(tail(m))) ||
        (!symbolp(head(tail(m))))) {
        None
    } else {
        let body = tail(tail(m));
        let dt = xac_mac_mod_def_set(body, HashMap::new(), HashMap::new());
        let tconf = if (amb_typs.len() > 0) {
            xac_mac_struct_type_conflict_p(body, tail(dt), amb_typs)
        } else {
            None
        };
        let dname = string_downcase(head(tail(m)).to_string());
        let exps = xac_mac_mod_exports(body, head(dt), HashMap::new());
        vec![m, tconf, dname, exps]
    }
}

/// Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
/// reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
// local
fn xac_macro_part_conflicts_p(part: Val, dep_exps: HashMap<String, XacStrset>, amb: Val) -> bool {
    let amb_all = al_at(amb, 0);
    let amb_typs = al_at(amb, 1);
    let amb_nulls = al_at(amb, 2);
    if (amb_all.len() == 0) {
        None
    } else {
        let pm = xac_mac_part_meta(tail(al_at(part, 0)), al_vec_get_or(part, 4, None), amb_typs);
        if (pm.is_none() || al_truthy(&(al_at(pm, 1)))) {
            true
        } else {
            let body = tail(tail(al_at(pm, 0)));
            let idx = xac_mac_index_target(body, dep_exps, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let macs = al_at(idx, 0);
            let mset = al_at(idx, 1);
            let m_defs = al_at(idx, 2);
            let vmap = al_at(idx, 3);
            let tmap = al_at(idx, 4);
            al_or(
                if (amb_nulls.len() > 0) {
                    xac_mac_match_nullary_conflict_p(body, m_defs, amb_nulls)
                } else {
                    None
                },
                || {
                    let mw = xac_mac_any_multi_wave_p(macs, mset);
                    let roots = xac_mac_macro_roots(macs, vmap, tmap, mw, None);
                    xac_mac_reach_conflict_loop(roots, macs, mset, m_defs, vmap, tmap, amb_all, mw, HashMap::new())
                }
            )
        }
    }
}

/// Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep).
// local
fn xac_macro_deps_loop(pending: Vec<Val>, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, seen: XacStrset, acc: Vec<XacStrpair>, dep_exps: HashMap<String, XacStrset>, amb_typs: XacStrset, need_exps: bool) -> XacTagged<Val> {
    if pending.is_none() {
        cons(sym("ok"), cons(reverse(acc), dep_exps))
    } else {
        let item = head(pending);
        let rest = tail(pending);
        if pairp(item) {
            xac_macro_deps_loop(rest, clean_deps, conflict_deps, seen, cons(item, acc), dep_exps, amb_typs, need_exps)
        } else if seen.contains_key(item) {
            xac_macro_deps_loop(rest, clean_deps, conflict_deps, seen, acc, dep_exps, amb_typs, need_exps)
        } else if conflict_deps.contains_key(item) {
            cons(sym("conflict"), None)
        } else if clean_deps.contains_key(item) {
            let dep = clean_deps.get(item);
            let dm = if al_truthy(&(need_exps)) {
                al_or(al_at(dep, 2), || xac_mac_part_meta(tail(al_at(dep, 0)), al_at(dep, 3), amb_typs))
            } else {
                None
            };
            if (al_truthy(&(need_exps)) && (dm.is_none() || al_truthy(&(al_at(dm, 1))))) {
                cons(sym("conflict"), None)
            } else {
                xac_macro_deps_loop(append(al_at(dep, 1), cons(al_at(dep, 0), rest)), clean_deps, conflict_deps, map_put(seen, item, true), acc, (if al_truthy(&(need_exps)) { map_put(dep_exps, al_at(dm, 2), al_at(dm, 3)) } else { dep_exps }), amb_typs, need_exps)
            }
        } else {
            cons(sym("miss"), None)
        }
    }
}

/// Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete.
// local
fn xac_macro_module_input_ex(part: Val, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, amb: Val) -> Val {
    if al_truthy(&(al_at(part, 3))) {
        let imports = al_at(part, 2);
        let pair = al_at(part, 0);
        let need_exps = ((al_at(amb, 0)).len() > 0);
        if imports.is_none() {
            cons(tail(pair), HashMap::new())
        } else {
            let deps = xac_macro_deps_loop(imports, clean_deps, conflict_deps, HashMap::new(), None, HashMap::new(), al_at(amb, 1), need_exps);
            if al_eq(head(deps), sym("ok")) {
                cons(xac_concat_pair_contents_loop(append(head(tail(deps)), vec![pair]), None), tail(tail(deps)))
            } else if al_eq(head(deps), sym("conflict")) {
                sym("conflict")
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Only a single macro-free module with the target name can replace one source pair in the bundle.
// local
fn xac_macro_module_output_p(out: String, name: String) -> bool {
    if (!al_truthy(&(xac_may_have_defmacro_p(out)))) {
        {
            let r = xac_parse_lisp(out);
            let forms = tail(r);
            let form = (if pairp(forms) { head(forms) } else { None });
            if al_truthy(&(head(r))) {
                (
                    pairp(form) &&
                    (
                        tail(forms).is_none() &&
                        (
                            al_eq(head(form), sym("module")) &&
                            (
                                pairp(tail(form)) &&
                                (
                                    symbolp(head(tail(form))) &&
                                    ((head(tail(form)).to_string() == name) && (xac_proper_list_len_loop(form, 0) >= 2))
                                )
                            )
                        )
                    )
                )
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form.
// local
fn xac_mpm_split_hdrs(xs: Val, hdrs: Vec<Val>) -> (Vec<Val>, Val) {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        symbolp(head(head(xs))) &&
        al_truthy(&({
            let h = string_downcase(head(head(xs)).to_string());
            ((h == "import") || (h == "export"))
        }))) {
        xac_mpm_split_hdrs(tail(xs), cons(head(xs), hdrs))
    } else {
        cons(reverse(hdrs), xs)
    }
}

/// Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body.
// local
fn xac_mpm_collect_macs(body: Val, acc: XacStrset) -> XacStrset {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        xac_mpm_collect_macs(tail(body), if (pairp(f) &&
                symbolp(head(f)) &&
                (string_downcase(head(f).to_string()) == "defmacro") &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none())) {
            map_put(acc, string_downcase(head(tail(f)).to_string()), true)
        } else {
            acc
        })
    }
}

/// True when an `(export ...)` symbol list contains `*` or any macro name in `mset`.
// local
fn xac_mpm_exports_mac_syms_p(syms: Val, mset: XacStrset) -> bool {
    if (!pairp(syms)) {
        None
    } else if (symbolp(head(syms)) &&
        (!head(syms).is_none()) &&
        al_truthy(&({
            let s = string_downcase(head(syms).to_string());
            ((s == "*") || mset.contains_key(s))
        }))) {
        true
    } else {
        xac_mpm_exports_mac_syms_p(tail(syms), mset)
    }
}

/// True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`.
// local
fn xac_mpm_hdrs_export_mac_p(hdrs: Vec<Val>, mset: XacStrset) -> bool {
    if hdrs.is_none() {
        None
    } else if (pairp(head(hdrs)) &&
        symbolp(head(head(hdrs))) &&
        (string_downcase(head(head(hdrs)).to_string()) == "export") &&
        al_truthy(&(xac_mpm_exports_mac_syms_p(tail(head(hdrs)), mset)))) {
        true
    } else {
        xac_mpm_hdrs_export_mac_p(tail(hdrs), mset)
    }
}

/// Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms.
// local
fn xac_macro_not_private_forms_p(src: String, cached_forms: Val) -> bool {
    let r = (if (!cached_forms.is_none()) { cons(true, cached_forms) } else { xac_parse_lisp(src) });
    let forms = tail(r);
    let mf = if (al_truthy(&(head(r))) && pairp(forms) && tail(forms).is_none()) {
        head(forms)
    } else {
        None
    };
    if (pairp(mf) &&
        symbolp(head(mf)) &&
        (string_downcase(head(mf).to_string()) == "module") &&
        pairp(tail(mf)) &&
        symbolp(head(tail(mf)))) {
        let sp = xac_mpm_split_hdrs(tail(tail(mf)), None);
        let mset = xac_mpm_collect_macs(tail(sp), HashMap::new());
        (if (mset.len() == 0) { true } else { xac_mpm_hdrs_export_mac_p(head(sp), mset) })
    } else {
        None
    }
}

/// Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker.
// local
// !caps: (!fs !try)
fn xac_macro_finish_mod_run(ctx: Val, src: String, name: String, entry: String, skip: String, r: Val) -> String {
    let rc = nth(0, r);
    let out = nth(1, r);
    if ((rc == 0) && al_truthy(&(xac_macro_module_output_p(out, name)))) {
        xac_macro_publish(ctx, entry, out);
        out
    } else {
        let msg = concat(out, nth(2, r));
        if ((rc == 0) ||
            (string_find(msg, "NOT_PRIVATE_MODULE:", 0) >= 0) ||
            (string_find(msg, "Unknown exported function", 0) >= 0)) {
            xac_macro_publish(ctx, skip, "skip");
        }
        src
    }
}

/// Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially.
// local
// !caps: (!fs !exec !try)
fn xac_macro_spawn_par_job(compiler: String, job: Vec<Val>) -> Val {
    let base = xac_tmp_base();
    let in_sf = xac_alloc_staging_file(base, al_at(job, 2));
    let out_sf = (if al_truthy(&(in_sf)) { xac_alloc_staging_file(base, "") } else { None });
    let err_sf = (if al_truthy(&(out_sf)) { xac_alloc_staging_file(base, "") } else { None });
    if err_sf.is_none() {
        xac_cleanup_source_stage(out_sf);
        xac_cleanup_source_stage(in_sf);
        None
    } else {
        let sr = xa_try(
            (|| {
                proc_spawn(
                    vec![
                        "/bin/sh",
                        "-c",
                        "exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
                        "_",
                        compiler,
                        tail(in_sf),
                        tail(out_sf),
                        tail(err_sf)
                    ]
                )
            })
        );
        if al_eq(al_at(sr, 0), sym("ok")) {
            vec![al_at(sr, 1), in_sf, out_sf, err_sf, job]
        } else {
            xac_cleanup_source_stage(err_sf);
            xac_cleanup_source_stage(out_sf);
            xac_cleanup_source_stage(in_sf);
            None
        }
    }
}

/// Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`.
// local
// !caps: (!fs !exec !try)
fn xac_macro_spawn_batch(compiler: String, jobs: Vec<Vec<Val>>, lim: i64, acc: Vec<Val>) -> (Vec<Val>, Vec<Vec<Val>>) {
    if (jobs.is_none() || (lim <= 0)) {
        cons(acc, jobs)
    } else {
        let sp = xac_macro_spawn_par_job(compiler, head(jobs));
        xac_macro_spawn_batch(compiler, tail(jobs), al_wrap((lim - 1)), cons((if al_truthy(&(sp)) { cons(sym("par"), sp) } else { cons(sym("seq"), head(jobs)) }), acc))
    }
}

/// Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`.
// local
// !caps: (!fs !exec !try)
fn xac_macro_wait_one(runner: Val, ctx: Val, item: Val) -> (i64, String) {
    if al_eq(head(item), sym("seq")) {
        let job = tail(item);
        let part = al_at(job, 1);
        let src = tail(al_at(part, 0));
        let r = xac_macro_run_snapshot(runner, "xa-expand-module-private-macros-source", al_at(job, 2));
        cons(
            al_at(job, 0),
            xac_macro_finish_mod_run(ctx, src, al_at(part, 1), al_at(job, 3), al_at(job, 4), r)
        )
    } else {
        let sp = tail(item);
        let h = al_at(sp, 0);
        let in_sf = al_at(sp, 1);
        let out_sf = al_at(sp, 2);
        let err_sf = al_at(sp, 3);
        let job = al_at(sp, 4);
        let part = al_at(job, 1);
        let src = tail(al_at(part, 0));
        let wr = xa_try(
            (|| {
                proc_wait(h)
            })
        );
        let rc = (if al_eq(al_at(wr, 0), sym("ok")) { al_at(wr, 1) } else { 1 });
        let ro = xa_try(
            (|| {
                read_file(tail(out_sf))
            })
        );
        let re = xa_try(
            (|| {
                read_file(tail(err_sf))
            })
        );
        let out = (if (al_eq(al_at(ro, 0), sym("ok")) && stringp(al_at(ro, 1))) { al_at(ro, 1) } else { "" });
        let err = (if (al_eq(al_at(re, 0), sym("ok")) && stringp(al_at(re, 1))) { al_at(re, 1) } else { "" });
        xac_cleanup_source_stage(err_sf);
        xac_cleanup_source_stage(out_sf);
        xac_cleanup_source_stage(in_sf);
        cons(
            al_at(job, 0),
            xac_macro_finish_mod_run(ctx, src, al_at(part, 1), al_at(job, 3), al_at(job, 4), vec![rc, out, err])
        )
    }
}

/// Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map.
// local
// !caps: (!fs !exec !try)
fn xac_macro_run_wave(runner: Val, ctx: Val, jobs: Vec<Vec<Val>>, res_m: HashMap<i64, String>) -> HashMap<i64, String> {
    if jobs.is_none() {
        res_m
    } else if (tail(jobs).is_none() || (!head(runner).is_none())) {
        let one = xac_macro_wait_one(runner, ctx, cons(sym("seq"), head(jobs)));
        xac_macro_run_wave(runner, ctx, tail(jobs), map_put(res_m, head(one), tail(one)))
    } else {
        let sp = xac_macro_spawn_batch(tail(runner), jobs, 8, None);
        let res2 = xac_macro_wait_batch(runner, ctx, reverse(head(sp)), res_m);
        xac_macro_run_wave(runner, ctx, tail(sp), res2)
    }
}

/// Drain a spawned batch of Tier-1 jobs into `res-m`.
// local
// !caps: (!fs !exec !try)
fn xac_macro_wait_batch(runner: Val, ctx: Val, items: Vec<Val>, res_m: HashMap<i64, String>) -> HashMap<i64, String> {
    if items.is_none() {
        res_m
    } else {
        let one = xac_macro_wait_one(runner, ctx, head(items));
        xac_macro_wait_batch(runner, ctx, tail(items), map_put(res_m, head(one), tail(one)))
    }
}

/// True when every import name in `imps` is present in `done-set`.
// local
fn xac_mac_all_in_set_p(imps: XacStrlist, done_set: XacStrset) -> bool {
    if imps.is_none() {
        true
    } else if done_set.contains_key(head(imps)) {
        xac_mac_all_in_set_p(tail(imps), done_set)
    } else {
        None
    }
}

/// Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`.
// local
fn xac_mac_record_done(idx: i64, part: Val, txt: String, conflict: bool, amb_typs: XacStrset, out_m: HashMap<i64, XacStrpair>, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, done_set: XacStrset) -> Vec<Val> {
    let item = al_at(part, 0);
    let next = (if al_eq(txt, tail(item)) { item } else { cons(head(item), txt) });
    let mname = al_at(part, 1);
    let cdeps = if (al_truthy(&(conflict)) && stringp(mname)) {
        map_put(conflict_deps, mname, true)
    } else {
        conflict_deps
    };
    let dset = (if stringp(mname) { map_put(done_set, mname, true) } else { done_set });
    let clean = if (al_truthy(&(al_at(part, 3))) &&
            stringp(mname) &&
            xac_may_have_defmacro_p(tail(next)).is_none()) {
        {
            let dm = if (amb_typs.len() > 0) {
                xac_mac_part_meta(tail(next), (if al_eq(txt, tail(item)) { al_vec_get_or(part, 4, None) } else { None }), amb_typs)
            } else {
                None
            };
            map_put(clean_deps, mname, vec![
                next,
                al_at(part, 2),
                dm,
                (if al_eq(txt, tail(item)) { al_vec_get_or(part, 4, None) } else { None })
            ])
        }
    } else {
        clean_deps
    };
    vec![map_put(out_m, idx, next), clean, cdeps, dset]
}

/// Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`.
// local
// !caps: (!fs !try)
fn xac_mac_wave_step(ctx: Val, rem: Vec<(i64, Val)>, amb: Val, out_m: HashMap<i64, XacStrpair>, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, done_set: XacStrset, jobs: Vec<Vec<Val>>, later: Vec<(i64, Val)>) -> Vec<Val> {
    if rem.is_none() {
        vec![out_m, clean_deps, conflict_deps, done_set, reverse(jobs), reverse(later)]
    } else {
        let ip = head(rem);
        let idx = head(ip);
        let part = tail(ip);
        let item = al_at(part, 0);
        let src = tail(item);
        let imps = al_at(part, 2);
        if (!(al_truthy(&(xac_mac_all_in_set_p(imps, done_set))))) {
            xac_mac_wave_step(ctx, tail(rem), amb, out_m, clean_deps, conflict_deps, done_set, jobs, cons(ip, later))
        } else {
            let has_mac = xac_may_have_defmacro_p(src);
            if (!al_truthy(&(has_mac))) {
                let st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set);
                xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
            } else {
                let ires = xac_macro_module_input_ex(part, clean_deps, conflict_deps, amb);
                let input = (if pairp(ires) { head(ires) } else { None });
                let conflict = if al_eq(ires, sym("conflict")) {
                    true
                } else {
                    (if pairp(ires) { xac_macro_part_conflicts_p(part, tail(ires), amb) } else { None })
                };
                if al_truthy(&(conflict)) {
                    let st = xac_mac_record_done(idx, part, src, true, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set);
                    xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                } else {
                    let entry = if al_truthy(&(input)) {
                        xac_macro_entry(ctx, "mod", xac_macro_key(ctx, "mod", input))
                    } else {
                        None
                    };
                    let hit = (if al_truthy(&(entry)) { xac_macro_read(entry) } else { None });
                    if stringp(hit) {
                        let st = xac_mac_record_done(idx, part, hit, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set);
                        xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                    } else {
                        let skip = xac_macro_entry(ctx, "skip", xac_macro_key(ctx, "skip", (if al_truthy(&(input)) { input } else { src })));
                        if (xac_macro_read(skip) == "skip") {
                            let st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set);
                            xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                        } else if (input.is_none() ||
                            al_truthy(&(xac_macro_not_private_forms_p(src, al_vec_get_or(part, 4, None))))) {
                            xac_macro_publish(ctx, skip, "skip");
                            let st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set);
                            xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                        } else {
                            xac_mac_wave_step(ctx, tail(rem), amb, out_m, clean_deps, conflict_deps, done_set, cons(vec![idx, part, input, entry, skip], jobs), later)
                        }
                    }
                }
            }
        }
    }
}

/// Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`.
// local
fn xac_mac_commit_wave(jobs: Vec<Vec<Val>>, res_m: HashMap<i64, String>, amb_typs: XacStrset, out_m: HashMap<i64, XacStrpair>, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, done_set: XacStrset) -> Vec<Val> {
    if jobs.is_none() {
        vec![out_m, clean_deps, conflict_deps, done_set]
    } else {
        let job = head(jobs);
        let idx = al_at(job, 0);
        let part = al_at(job, 1);
        let txt = al_map_get_or(res_m, idx, tail(al_at(part, 0)));
        let st = xac_mac_record_done(idx, part, txt, None, amb_typs, out_m, clean_deps, conflict_deps, done_set);
        xac_mac_commit_wave(tail(jobs), res_m, amb_typs, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))
    }
}

/// Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices.
// local
fn xac_mac_fill_raw(rem: Vec<(i64, Val)>, out_m: HashMap<i64, XacStrpair>) -> HashMap<i64, XacStrpair> {
    if rem.is_none() {
        out_m
    } else {
        let ip = head(rem);
        xac_mac_fill_raw(tail(rem), map_put(out_m, head(ip), al_at(tail(ip), 0)))
    }
}

/// Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order.
// local
// !caps: (!fs !exec !try)
fn xac_macro_modules_waves(runner: Val, ctx: Val, rem: Vec<(i64, Val)>, amb: Val, out_m: HashMap<i64, XacStrpair>, clean_deps: HashMap<String, Val>, conflict_deps: XacStrset, done_set: XacStrset) -> HashMap<i64, XacStrpair> {
    if rem.is_none() {
        out_m
    } else {
        let ws = xac_mac_wave_step(ctx, rem, amb, out_m, clean_deps, conflict_deps, done_set, None, None);
        let jobs = al_at(ws, 4);
        let later = al_at(ws, 5);
        if jobs.is_none() {
            if (later.is_none() || (later.len() == rem.len())) {
                xac_mac_fill_raw(later, al_at(ws, 0))
            } else {
                xac_macro_modules_waves(runner, ctx, later, amb, al_at(ws, 0), al_at(ws, 1), al_at(ws, 2), al_at(ws, 3))
            }
        } else {
            let res_m = xac_macro_run_wave(runner, ctx, jobs, HashMap::new());
            let st = xac_mac_commit_wave(jobs, res_m, al_at(amb, 1), al_at(ws, 0), al_at(ws, 1), al_at(ws, 2), al_at(ws, 3));
            xac_macro_modules_waves(runner, ctx, later, amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))
        }
    }
}

/// Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`.
// local
fn xac_mac_index_non_entry(parts: Vec<Val>, idx: i64, acc: Vec<(i64, Val)>) -> (Vec<(i64, Val)>, XacStrpair) {
    if tail(parts).is_none() {
        cons(reverse(acc), al_at(head(parts), 0))
    } else {
        xac_mac_index_non_entry(tail(parts), al_wrap((idx + 1)), cons(cons(idx, head(parts)), acc))
    }
}

/// Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`.
// local
fn xac_mac_collect_ordered(idx: i64, n: i64, out_m: HashMap<i64, XacStrpair>, entry_item: XacStrpair, acc: Vec<XacStrpair>) -> Vec<XacStrpair> {
    if (idx >= n) {
        reverse(cons(entry_item, acc))
    } else {
        xac_mac_collect_ordered(al_wrap((idx + 1)), n, out_m, entry_item, cons(out_m.get(idx), acc))
    }
}

/// Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
/// caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
// local
// !caps: (!fs !exec !try)
fn xac_macro_modules_loop(runner: Val, ctx: Val, parts: Vec<Val>, amb: Val) -> Vec<XacStrpair> {
    let ix = xac_mac_index_non_entry(parts, 0, None);
    let non_entry = head(ix);
    let entry_item = tail(ix);
    let out_m = xac_macro_modules_waves(runner, ctx, non_entry, amb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    xac_mac_collect_ordered(0, non_entry.len(), out_m, entry_item, None)
}

/// Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`.
// local
// !caps: (!fs !exec !try)
fn xac_finish_bundle_macros(opts: XacOpts, self_dir: String, runner: Val, pre_comp: Val, resolved: Vec<Val>, pairs: Vec<XacStrpair>) -> Vec<Val> {
    let mac_runner = if (al_truthy(&(xac_macro_cache_enabled_p(opts))) && al_truthy(&(xac_macro_pairs_p(pairs)))) {
        if al_truthy(&(runner)) {
            runner
        } else {
            {
                let r = xac_resolve_compiler(opts, self_dir);
                if al_truthy(&(head(r))) {
                    cons(None, tail(r))
                } else {
                    None
                }
            }
        }
    } else {
        None
    };
    let ctx = if al_truthy(&(mac_runner)) {
        xac_macro_context_with(opts, tail(mac_runner), pre_comp)
    } else {
        None
    };
    let amb = if al_truthy(&(ctx)) {
        xac_macro_ambient_scope(resolved, HashMap::new(), HashMap::new(), HashMap::new())
    } else {
        None
    };
    let parts = (if al_truthy(&(amb)) { xac_macro_modules_loop(mac_runner, ctx, resolved, amb) } else { pairs });
    let src = xac_concat_pair_contents_loop(parts, None);
    let entry_txt = tail(head(reverse(pairs)));
    vec![ctx, mac_runner, entry_txt, src]
}

/// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
/// `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
/// (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
// local
// !caps: (!fs !exec !try)
fn xac_prepare_bundle_src_opt(opts: XacOpts, entry_path: String, lib_ok: bool, self_dir: String, runner: Val, pre_mc: Val, pre_comp: Val, stage_p: bool, keep_direct_src: bool) -> XacTagged<Val> {
    let dres = xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, pre_mc);
    if al_eq(head(dres), sym("err")) {
        dres
    } else if al_eq(head(dres), sym("direct")) {
        if (!al_truthy(&(stage_p))) {
            cons(sym("direct-src"), tail(dres))
        } else if al_truthy(&(keep_direct_src)) {
            cons(sym("direct-fast"), tail(dres))
        } else {
            cons(sym("direct"), entry_path)
        }
    } else {
        let resolved = tail(dres);
        let pairs = xac_dep_source_pairs(resolved, None);
        if (!al_truthy(&(stage_p))) {
            cons(sym("raw"), vec![resolved, pairs, xac_concat_pair_contents_loop(pairs, None)])
        } else {
            let mv = xac_finish_bundle_macros(opts, self_dir, runner, pre_comp, resolved, pairs);
            xac_let_ok_with(
                e(cons(sym("err"), e)),
                (stage(xac_stage_source(al_at(mv, 3))))(),
                cons(sym("bundled"), cons(vec![stage, al_at(mv, 0), al_at(mv, 1), al_at(mv, 2)], tail(stage)))
            )
        }
    }
}

/// Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
/// and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
// local
// !caps: (!fs !exec !try)
fn xac_prepare_bundle_src_ex(opts: XacOpts, entry_path: String, lib_ok: bool, self_dir: String, runner: Val, pre_mc: Val, pre_comp: Val, stage_p: bool) -> XacTagged<Val> {
    xac_prepare_bundle_src_opt(opts, entry_path, lib_ok, self_dir, runner, pre_mc, pre_comp, stage_p, None)
}

/// Materialize imports and carry one cache context through both expansion tiers. The bundle record is
/// (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
/// `--verify` can tell entry modules from library modules without re-reading the entry file.
// local
// !caps: (!fs !exec !try)
fn xac_prepare_bundled_file_ex(opts: XacOpts, entry_path: String, lib_ok: bool, self_dir: String, runner: Val) -> XacTagged<Val> {
    xac_prepare_bundle_src_ex(opts, entry_path, lib_ok, self_dir, runner, sym("probe"), None, true)
}

/// Return a self-contained entry directly or snapshot resolved imports for source tooling.
// !caps: (!fs !exec !try)
pub fn xac_prepare_bundled_file(opts: XacOpts, entry_path: String, self_dir: String) -> XacTagged<Val> {
    xac_prepare_bundled_file_ex(opts, entry_path, None, self_dir, None)
}

/// Release only the staging snapshot, not the cache context or any of its entries.
// !caps: (!fs !exec !try)
pub fn xac_cleanup_bundle(bpair: Val) -> Val {
    if al_truthy(&(bpair)) {
        xac_cleanup_source_stage(al_at(head(bpair), 0))
    } else {
        None
    }
}

