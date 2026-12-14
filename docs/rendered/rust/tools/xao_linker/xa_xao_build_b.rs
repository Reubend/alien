// [Alien pure view (rust) | 139 fns, 0 structs | 34 effectful]
// effects: sys-exec=10, spawn=1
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input.
// local
fn xal_parse_octal_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 55)) {
            xal_parse_octal_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc << 3)) + al_wrap((c - 48)))))
        } else {
            -1
        }
    }
}

/// Parse a non-empty octal permission string to an integer, returning -1 if malformed.
// local
fn xal_parse_octal(s: String) -> i64 {
    if ((s.len() == 0) || (s.len() > 6)) {
        -1
    } else {
        xal_parse_octal_loop(s, 0, s.len(), 0)
    }
}

/// Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts.
// local
// !caps: (!fs-ro !try)
fn xal_read_proc_euid() -> Val {
    let r = xa_try(
        (|| {
            read_file("/proc/self/status")
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)))) {
        None
    } else {
        let txt = al_at(r, 1);
        let n = txt.len();
        let pos = string_find(txt, "\nUid:\t", 0);
        if (pos < 0) {
            None
        } else {
            let p0 = al_wrap((pos + 6));
            let t1 = bytes_find_byte(txt, p0, 9);
            if ((t1 < 0) || (al_wrap((t1 + 1)) >= n)) {
                None
            } else {
                let p1 = al_wrap((t1 + 1));
                let t2 = bytes_find_byte(txt, p1, 9);
                let euid = if (t2 > p1) {
                    (&txt[p1..t2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((euid.len() > 0) && al_truthy(&(xal_all_digits_slice(euid, 0, euid.len())))) {
                    euid
                } else {
                    None
                }
            }
        }
    }
}

/// Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`.
// local
fn xal_ancestors_list(p: String, acc: XalStrlist) -> XalStrlist {
    if (p == "/") {
        reverse(cons("/", acc))
    } else {
        let sl = xal_rfind_byte(p, 47, al_wrap((p.len() - 1)));
        let par = if (sl <= 0) {
            "/"
        } else {
            (&p[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        xal_ancestors_list(par, cons(p, acc))
    }
}

/// Join directory `dir` with each child entry name in `names`, returning reversed full paths.
// local
fn xal_join_dir_entries(dir: String, names: XalStrlist, acc: XalStrlist) -> XalStrlist {
    if names.is_none() {
        reverse(acc)
    } else {
        xal_join_dir_entries(dir, tail(names), cons(xal_path_join(dir, head(names)), acc))
    }
}

/// Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings.
// local
fn xal_split_stat_lines(s: String, i: i64, n: i64, acc: XalStrlist) -> XalStrlist {
    if (i >= n) {
        reverse(acc)
    } else {
        let nl = bytes_find_byte(s, i, 10);
        let end = (if (nl < 0) { n } else { nl });
        xal_split_stat_lines(s, (if (nl < 0) { n } else { al_wrap((nl + 1)) }), n, cons((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

/// Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`.
// local
fn xal_take_batch(xs: XalStrlist, k: i64, acc: XalStrlist) -> (XalStrlist, XalStrlist) {
    if (xs.is_none() || (k <= 0)) {
        cons(reverse(acc), xs)
    } else {
        xal_take_batch(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks.
// local
// !caps: (!fs-ro !exec !try)
fn xal_stat_linux_batched(paths: XalStrlist, acc_rev: XalStrlist) -> Val {
    if paths.is_none() {
        reverse(acc_rev)
    } else {
        let sp = xal_take_batch(paths, 1000, None);
        let batch = head(sp);
        let ex = sys_exec(
            cons("/usr/bin/stat", cons("-c", cons("%u|%a|%h|%d:%i:%s:%y:%z:%f|%F", cons("--", batch)))),
            ""
        );
        if (!(head(ex) == 0)) {
            None
        } else {
            let out = head(tail(ex));
            let lines = xal_split_stat_lines(out, 0, out.len(), None);
            if (!(xal_list_len(lines) == xal_list_len(batch))) {
                None
            } else {
                xal_stat_linux_batched(tail(sp), xal_rev_append(lines, acc_rev))
            }
        }
    }
}

/// Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil.
// local
fn xal_parse_pf_stat(ln: String) -> Val {
    let n = ln.len();
    let p1 = bytes_find_byte(ln, 0, 124);
    let p2 = (if (p1 > 0) { bytes_find_byte(ln, al_wrap((p1 + 1)), 124) } else { -1 });
    let p3 = (if (p2 > p1) { bytes_find_byte(ln, al_wrap((p2 + 1)), 124) } else { -1 });
    let p4 = (if (p3 > p2) { bytes_find_byte(ln, al_wrap((p3 + 1)), 124) } else { -1 });
    if ((p4 < 0) || (al_wrap((p4 + 1)) >= n)) {
        None
    } else {
        let ms = (&ln[al_wrap((p1 + 1))..p2] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let mo = xal_parse_octal(ms);
        if (mo < 0) {
            None
        } else {
            vec![
                (&ln[0..p1] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                ms,
                mo,
                (&ln[al_wrap((p2 + 1))..p3] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&ln[al_wrap((p3 + 1))..p4] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&ln[al_wrap((p4 + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            ]
        }
    }
}

/// True when stat `%F` describes a regular file (empty or non-empty).
// local
fn xal_pf_reg_ftype_p(ft: String) -> bool {
    ((ft == "regular file") || (ft == "regular empty file"))
}

/// Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe).
// local
fn xal_pf_check_ancs(lines: XalStrlist, cnt: i64, me: String, bad_sym: Symbol) -> (Symbol, XalStrlist) {
    if (cnt <= 0) {
        cons(sym("ok"), lines)
    } else if lines.is_none() {
        cons(sym("fallback"), None)
    } else {
        let rec = xal_parse_pf_stat(head(lines));
        if rec.is_none() {
            cons(sym("fallback"), None)
        } else if ((!(al_at(rec, 5) == "directory")) || ((!(al_at(rec, 0) == me)) && (!(al_at(rec, 0) == "0")))) {
            cons(bad_sym, None)
        } else if (((al_at(rec, 2) & 18) == 0) || (!((al_at(rec, 2) & 512) == 0))) {
            xal_pf_check_ancs(tail(lines), al_wrap((cnt - 1)), me, bad_sym)
        } else {
            cons(sym("fallback"), None)
        }
    }
}

/// Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1).
// local
fn xal_pf_check_entries(lines: XalStrlist, me: String) -> Symbol {
    if lines.is_none() {
        sym("ok")
    } else {
        let rec = xal_parse_pf_stat(head(lines));
        if rec.is_none() {
            sym("fallback")
        } else if ((al_at(rec, 0) == me) &&
            ((al_at(rec, 2) & 18) == 0) &&
            (al_at(rec, 3) == "1") &&
            al_truthy(&(xal_pf_reg_ftype_p(al_at(rec, 5))))) {
            xal_pf_check_entries(tail(lines), me)
        } else {
            sym("bad-cache")
        }
    }
}

/// Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`.
// local
// !caps: (!fs-ro !exec !try)
fn xal_preflight_linux_verify(cdir_r: String, kf_r: String, od_r: String, me: String, has_c: bool, nc: i64, nk: i64, no: i64, lines: XalStrlist) -> Val {
    let r_cd = xal_parse_pf_stat(nth(0, lines));
    let r_kd = xal_parse_pf_stat(nth(1, lines));
    let r_kf = xal_parse_pf_stat(nth(2, lines));
    let r_od = xal_parse_pf_stat(nth(3, lines));
    let rem0 = tail(tail(tail(tail(lines))));
    let r_cp = (if al_truthy(&(has_c)) { xal_parse_pf_stat(head(rem0)) } else { None });
    let rem1 = (if al_truthy(&(has_c)) { tail(rem0) } else { rem0 });
    if (r_cd.is_none() || r_kd.is_none() || r_kf.is_none() || r_od.is_none()) {
        (sym("fallback"), None, None, None, None, None)
    } else if (!((al_at(r_cd, 5) == "directory") &&
        (al_at(r_cd, 0) == me) &&
        ((al_at(r_cd, 1) == "700") || (al_at(r_cd, 1) == "2700")))) {
        (sym("bad-cache"), None, None, None, None, None)
    } else if (!((al_at(r_kd, 5) == "directory") && (al_at(r_kd, 0) == me) && ((al_at(r_kd, 2) & 18) == 0))) {
        (sym("bad-key"), None, None, None, None, None)
    } else if (!((al_at(r_kf, 0) == me) &&
        ((al_at(r_kf, 2) & 63) == 0) &&
        (al_at(r_kf, 3) == "1") &&
        al_truthy(&(xal_pf_reg_ftype_p(al_at(r_kf, 5)))))) {
        (sym("bad-key"), None, None, None, None, None)
    } else if (!(al_at(r_od, 5) == "directory")) {
        (sym("bad-out"), None, None, None, None, None)
    } else {
        let ac = xal_pf_check_ancs(rem1, nc, me, sym("bad-cache"));
        let ak = if al_eq(head(ac), sym("ok")) {
            xal_pf_check_ancs(tail(ac), nk, me, sym("bad-key"))
        } else {
            ac
        };
        let ao = if al_eq(head(ak), sym("ok")) {
            xal_pf_check_ancs(tail(ak), no, me, sym("bad-out"))
        } else {
            ak
        };
        let ae = (if al_eq(head(ao), sym("ok")) { xal_pf_check_entries(tail(ao), me) } else { head(ao) });
        if (!(al_eq(ae, sym("ok")))) {
            (ae, None, None, None, None, None)
        } else {
            let raw_sec = xal_read_input(kf_r);
            let sec = (if al_truthy(&(raw_sec)) { xal_trim_trail_lf(raw_sec, raw_sec.len()) } else { None });
            let comp_sfp = if (al_truthy(&(r_cp)) && al_truthy(&(xal_pf_reg_ftype_p(al_at(r_cp, 5))))) {
                al_at(r_cp, 4)
            } else {
                None
            };
            if (sec.is_none() || (sec.len() < 32)) {
                (sym("bad-key"), None, None, None, None, None)
            } else if ((al_at(r_od, 0) == me) && ((al_at(r_od, 2) & 18) == 0)) {
                (sym("ok"), cdir_r, kf_r, sec, vec![sym("priv"), od_r, ""], comp_sfp)
            } else {
                let mk = sys_exec(vec!["/usr/bin/mktemp", "-d", "--", concat(od_r, "/.alien-xao.XXXXXXXX")], "");
                if ((head(mk) == 0) && (head(tail(mk)).len() > 1)) {
                    (sym("ok"), cdir_r, kf_r, sec, vec![sym("stage"), xal_trim_trail_lf(head(tail(mk)), head(tail(mk)).len())], comp_sfp)
                } else {
                    (sym("bad-out"), None, None, None, None, None)
                }
            }
        }
    }
}

/// Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid.
// local
fn xal_hex_popcnt(c: i64) -> i64 {
    let v = (if ((c >= 48) && (c <= 57)) { al_wrap((c - 48)) } else { (if ((c >= 97) && (c <= 102)) { al_wrap((c - 87)) } else { (if ((c >= 65) && (c <= 70)) { al_wrap((c - 55)) } else { -1 }) }) });
    if (v < 0) {
        -1
    } else {
        al_wrap((al_wrap(((v & 1) + ((v >> 1) & 1))) + al_wrap((((v >> 2) & 1) + ((v >> 3) & 1)))))
    }
}

/// Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters.
// local
fn xal_count_cpus_mask(txt: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let c = al_at(txt, i);
        if ((c == 10) || (c == 13)) {
            acc
        } else if ((c == 44) || (c == 9) || (c == 32)) {
            xal_count_cpus_mask(txt, al_wrap((i + 1)), n, acc)
        } else {
            let pc = xal_hex_popcnt(c);
            if (pc < 0) {
                0
            } else {
                xal_count_cpus_mask(txt, al_wrap((i + 1)), n, al_wrap((acc + pc)))
            }
        }
    }
}

/// True when ASCII byte `c` is space, tab, LF, or CR.
// local
fn xal_cg_ws_p(c: i64) -> bool {
    ((c == 32) || ((c == 9) || ((c == 10) || (c == 13))))
}

/// Advance `i` past ASCII spaces and tabs in `txt[i..n)`.
// local
fn xal_cg_skip_hws(txt: String, i: i64, n: i64) -> i64 {
    if ((i < n) && ((al_at(txt, i) == 32) || (al_at(txt, i) == 9))) {
        xal_cg_skip_hws(txt, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`.
// local
fn xal_cg_skip_ws(txt: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xal_cg_ws_p(al_at(txt, i))))) {
        xal_cg_skip_ws(txt, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens).
// local
fn xal_cg_trailing_ws_p(txt: String, i: i64, n: i64) -> bool {
    (xal_cg_skip_ws(txt, i, n) >= n)
}

/// Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
/// Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
pub fn xal_parse_u60_tok(txt: String, i: i64, n: i64, acc: i64, seen: bool, ov: bool) -> (i64, i64) {
    if (i >= n) {
        cons((if al_truthy(&(seen)) { (if al_truthy(&(ov)) { -2 } else { acc }) } else { -1 }), i)
    } else {
        let c = al_at(txt, i);
        if ((c >= 48) && (c <= 57)) {
            if (al_truthy(&(ov)) || (acc > 10000000000000000)) {
                xal_parse_u60_tok(txt, al_wrap((i + 1)), n, acc, true, true)
            } else {
                xal_parse_u60_tok(txt, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), true, None)
            }
        } else if al_truthy(&(xal_cg_ws_p(c))) {
            cons((if al_truthy(&(seen)) { (if al_truthy(&(ov)) { -2 } else { acc }) } else { -1 }), i)
        } else {
            cons(-1, i)
        }
    }
}

/// Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
/// `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
pub fn xal_parse_cg_mem_bytes(txt: String) -> i64 {
    let n = txt.len();
    let i0 = xal_cg_skip_ws(txt, 0, n);
    if (i0 >= n) {
        -1
    } else {
        let pr = xal_parse_u60_tok(txt, i0, n, 0, None, None);
        let v = head(pr);
        if ((!(v == -1)) && al_truthy(&(xal_cg_trailing_ws_p(txt, tail(pr), n)))) {
            v
        } else {
            -1
        }
    }
}

/// Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
/// Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
pub fn xal_parse_cg2_cpu_max(txt: String) -> i64 {
    let n = txt.len();
    let i0 = xal_cg_skip_ws(txt, 0, n);
    if (i0 >= n) {
        -1
    } else if ((al_wrap((i0 + 3)) <= n) &&
        al_truthy(&(string_eq_at(txt, i0, "max"))) &&
        ((al_wrap((i0 + 3)) == n) || al_truthy(&(xal_cg_ws_p(al_at(txt, al_wrap((i0 + 3)))))))) {
        -1
    } else {
        let qr = xal_parse_u60_tok(txt, i0, n, 0, None, None);
        let qv = head(qr);
        let i1 = tail(qr);
        let i2 = xal_cg_skip_hws(txt, i1, n);
        if ((qv == -1) || (i2 == i1) || (i2 >= n)) {
            -1
        } else {
            let pr = xal_parse_u60_tok(txt, i2, n, 0, None, None);
            let pv = head(pr);
            if ((pv <= 0) || (!(al_truthy(&(xal_cg_trailing_ws_p(txt, tail(pr), n)))))) {
                -1
            } else if (qv == -2) {
                -1
            } else {
                let cpus = al_wrap(al_div(qv, pv));
                if (cpus < 1) {
                    1
                } else {
                    cpus
                }
            }
        }
    }
}

/// Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
/// Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
pub fn xal_parse_cg1_cpu_quota(qtxt: String, ptxt: String) -> i64 {
    let qn = qtxt.len();
    let qi = xal_cg_skip_ws(qtxt, 0, qn);
    let pn = ptxt.len();
    let pi = xal_cg_skip_ws(ptxt, 0, pn);
    if ((qi >= qn) || (pi >= pn)) {
        -1
    } else if (al_at(qtxt, qi) == 45) {
        -1
    } else {
        let qr = xal_parse_u60_tok(qtxt, qi, qn, 0, None, None);
        let qv = head(qr);
        let pr = xal_parse_u60_tok(ptxt, pi, pn, 0, None, None);
        let pv = head(pr);
        if ((qv == -1) || (qv == -2) || (!(al_truthy(&(xal_cg_trailing_ws_p(qtxt, tail(qr), qn)))))) {
            -1
        } else if ((pv <= 0) || (!(al_truthy(&(xal_cg_trailing_ws_p(ptxt, tail(pr), pn)))))) {
            -1
        } else {
            let cpus = al_wrap(al_div(qv, pv));
            if (cpus < 1) {
                1
            } else {
                cpus
            }
        }
    }
}

/// Trim trailing CR and `/` bytes from a cgroup relative path slice.
// local
fn xal_cg_trim_end(s: String, e: i64) -> i64 {
    if ((e > 0) && ((al_at(s, al_wrap((e - 1))) == 13) || (al_at(s, al_wrap((e - 1))) == 47))) {
        xal_cg_trim_end(s, al_wrap((e - 1)))
    } else {
        e
    }
}

/// Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL.
pub fn xal_cg_sanitize_path(raw: String) -> Option<String> {
    let e = xal_cg_trim_end(raw, raw.len());
    let p = (&raw[0..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if (e == 0) {
        ""
    } else if (!(al_at(p, 0) == 47)) {
        None
    } else if (bytes_find_byte(p, 0, 0) >= 0) {
        None
    } else if ((p == "/..") ||
        (string_find(p, "/../", 0) >= 0) ||
        ((e >= 3) && al_truthy(&(string_eq_at(p, al_wrap((e - 3)), "/.."))))) {
        None
    } else {
        p
    }
}

/// True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`.
// local
fn xal_cg_ctrl_has_p(ctrls: String, i: i64, n: i64, want: String) -> bool {
    if (i >= n) {
        None
    } else {
        let cm = bytes_find_byte(ctrls, i, 44);
        let end = (if (cm < 0) { n } else { cm });
        if ((al_wrap((end - i)) == want.len()) && al_truthy(&(string_eq_at(ctrls, i, want)))) {
            true
        } else if (cm < 0) {
            None
        } else {
            xal_cg_ctrl_has_p(ctrls, al_wrap((cm + 1)), n, want)
        }
    }
}

/// Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid.
pub fn xal_cg_find_v2_path(txt: String) -> Option<String> {
    let pos = if al_truthy(&(string_eq_at(txt, 0, "0::"))) {
        0
    } else {
        {
            let p = string_find(txt, "\n0::", 0);
            if (p < 0) {
                -1
            } else {
                al_wrap((p + 1))
            }
        }
    };
    if (pos < 0) {
        None
    } else {
        let st = al_wrap((pos + 3));
        let nl = bytes_find_byte(txt, st, 10);
        xal_cg_sanitize_path((&txt[st..(if (nl < 0) { txt.len() } else { nl })] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil.
pub fn xal_cg_find_v1_path_loop(txt: String, i: i64, n: i64, ctrl: String) -> Option<String> {
    if (i >= n) {
        None
    } else {
        let nl = bytes_find_byte(txt, i, 10);
        let le = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let c1 = bytes_find_byte(txt, i, 58);
        let c2 = (if ((c1 > i) && (c1 < le)) { bytes_find_byte(txt, al_wrap((c1 + 1)), 58) } else { -1 });
        if ((c2 > c1) &&
            (c2 < le) &&
            (!((al_wrap((c1 - i)) == 1) && (al_at(txt, i) == 48))) &&
            al_truthy(&(xal_cg_ctrl_has_p(txt, al_wrap((c1 + 1)), c2, ctrl)))) {
            xal_cg_sanitize_path((&txt[al_wrap((c2 + 1))..le] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            xal_cg_find_v1_path_loop(txt, nxt, n, ctrl)
        }
    }
}

/// Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent.
pub fn xal_cg_find_v1_path(txt: String, ctrl: String) -> Option<String> {
    xal_cg_find_v1_path_loop(txt, 0, txt.len(), ctrl)
}

/// Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text.
// local
// !caps: (!fs-ro !try)
fn xal_cg_read_mem_limit(path: String) -> i64 {
    let r = xa_try(
        (|| {
            read_file(path)
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) {
        let v = xal_parse_cg_mem_bytes(al_at(r, 1));
        if (v >= 0) {
            v
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Drop the last `/` component of cgroup path `cg`, reaching "" at the root.
// local
fn xal_cg_parent(cg: String) -> String {
    let sl = xal_xif_last_slash(cg, 0, cg.len(), -1);
    if (sl <= 0) {
        ""
    } else {
        (&cg[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
fn xal_cg_mem_walk(base: String, cg: String, fname: String, best: i64) -> i64 {
    let v = xal_cg_read_mem_limit(concat(base, cg, "/", fname));
    let nb = (if ((v >= 0) && ((best < 0) || (v < best))) { v } else { best });
    if (cg == "") {
        nb
    } else {
        xal_cg_mem_walk(base, xal_cg_parent(cg), fname, nb)
    }
}

/// Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
fn xal_cg2_cpu_walk(cg: String, best: i64) -> i64 {
    let r = xa_try(
        (|| {
            read_file(concat("/sys/fs/cgroup", cg, "/cpu.max"))
        })
    );
    let v = if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) {
        xal_parse_cg2_cpu_max(al_at(r, 1))
    } else {
        -1
    };
    let nb = (if ((v >= 1) && ((best < 1) || (v < best))) { v } else { best });
    if (cg == "") {
        nb
    } else {
        xal_cg2_cpu_walk(xal_cg_parent(cg), nb)
    }
}

/// Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`.
// local
// !caps: (!fs-ro !try)
fn xal_cg1_cpu_walk(base: String, cg: String, best: i64) -> i64 {
    let rq = xa_try(
        (|| {
            read_file(concat(base, cg, "/cpu.cfs_quota_us"))
        })
    );
    let rp = if (al_eq(al_at(rq, 0), sym("ok")) && stringp(al_at(rq, 1))) {
        xa_try(
            (|| {
                read_file(concat(base, cg, "/cpu.cfs_period_us"))
            })
        )
    } else {
        vec![sym("err"), ""]
    };
    let v = if (al_eq(al_at(rq, 0), sym("ok")) &&
            stringp(al_at(rq, 1)) &&
            al_eq(al_at(rp, 0), sym("ok")) &&
            stringp(al_at(rp, 1))) {
        xal_parse_cg1_cpu_quota(al_at(rq, 1), al_at(rp, 1))
    } else {
        -1
    };
    let nb = (if ((v >= 1) && ((best < 1) || (v < best))) { v } else { best });
    if (cg == "") {
        nb
    } else {
        xal_cg1_cpu_walk(base, xal_cg_parent(cg), nb)
    }
}

/// Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`.
// local
// !caps: (!fs-ro !try)
fn xal_cg_limits() -> (i64, i64) {
    let r = xa_try(
        (|| {
            read_file("/proc/self/cgroup")
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)))) {
        cons(-1, -1)
    } else {
        let txt = al_at(r, 1);
        let v2 = xal_cg_find_v2_path(txt);
        let m2 = (if v2.is_none() { -1 } else { xal_cg_mem_walk("/sys/fs/cgroup", v2, "memory.max", -1) });
        let c2 = (if v2.is_none() { -1 } else { xal_cg2_cpu_walk(v2, -1) });
        let m1 = if (m2 >= 0) {
            m2
        } else {
            {
                let mp = xal_cg_find_v1_path(txt, "memory");
                if mp.is_none() {
                    -1
                } else {
                    xal_cg_mem_walk("/sys/fs/cgroup/memory", mp, "memory.limit_in_bytes", -1)
                }
            }
        };
        let c1 = if (c2 >= 1) {
            c2
        } else {
            {
                let cp = xal_cg_find_v1_path(txt, "cpu");
                if cp.is_none() {
                    -1
                } else {
                    let q0 = xal_cg1_cpu_walk("/sys/fs/cgroup/cpu", cp, -1);
                    if (q0 >= 1) {
                        q0
                    } else {
                        xal_cg1_cpu_walk("/sys/fs/cgroup/cpu,cpuacct", cp, -1)
                    }
                }
            }
        };
        cons((if (m1 < 0) { -1 } else { al_wrap(al_div(m1, 1024)) }), c1)
    }
}

/// Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`.
// local
fn xal_find_line_val_pos(txt: String, key: String) -> i64 {
    if al_truthy(&(string_eq_at(txt, 0, key))) {
        key.len()
    } else {
        let p = string_find(txt, concat("\n", key), 0);
        if (p < 0) {
            -1
        } else {
            al_wrap((al_wrap((p + 1)) + key.len()))
        }
    }
}

/// Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
/// cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
pub fn xal_compute_default_workers(ncpu: i64, avail_kb: i64, cg_mem_kb: i64, cg_cpu: i64) -> i64 {
    let eff_mem = (if (cg_mem_kb >= 0) { if ((avail_kb == -1) || (avail_kb == -2) || (cg_mem_kb < avail_kb)) {
        cg_mem_kb
    } else {
        avail_kb
    } } else { avail_kb });
    let cap = (if ((eff_mem == -2) || (eff_mem >= 16777216)) { 12 } else { 4 });
    let base_cpu = (if (ncpu <= 0) { 4 } else { ncpu });
    let eff_cpu = (if ((cg_cpu >= 1) && (cg_cpu < base_cpu)) { cg_cpu } else { base_cpu });
    let res = (if (eff_cpu > cap) { cap } else { eff_cpu });
    if (res < 1) {
        1
    } else {
        res
    }
}

/// Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
/// and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
// !caps: (!fs-ro !try)
pub fn xal_default_workers() -> i64 {
    let rs = xa_try(
        (|| {
            read_file("/proc/self/status")
        })
    );
    let ncpu = if (al_eq(al_at(rs, 0), sym("ok")) && stringp(al_at(rs, 1))) {
        {
            let txt = al_at(rs, 1);
            let pos = xal_find_line_val_pos(txt, "Cpus_allowed:");
            if (pos < 0) {
                0
            } else {
                xal_count_cpus_mask(txt, pos, txt.len(), 0)
            }
        }
    } else {
        0
    };
    let rm = xa_try(
        (|| {
            read_file("/proc/meminfo")
        })
    );
    let avail = if (al_eq(al_at(rm, 0), sym("ok")) && stringp(al_at(rm, 1))) {
        {
            let txt = al_at(rm, 1);
            let pos = xal_find_line_val_pos(txt, "MemAvailable:");
            if (pos < 0) {
                -1
            } else {
                let st = xal_cg_skip_hws(txt, pos, txt.len());
                head(xal_parse_u60_tok(txt, st, txt.len(), 0, None, None))
            }
        }
    } else {
        -1
    };
    let cg = xal_cg_limits();
    xal_compute_default_workers(ncpu, avail, head(cg), tail(cg))
}

/// Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly.
// local
fn xal_dedup_paths(xs: XalStrlist, seen: XalStrset, acc: XalStrlist) -> XalStrlist {
    if xs.is_none() {
        reverse(acc)
    } else {
        let p = head(xs);
        if seen.contains_key(p) {
            xal_dedup_paths(tail(xs), seen, acc)
        } else {
            xal_dedup_paths(tail(xs), map_put(seen, p, true), cons(p, acc))
        }
    }
}

/// Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map.
// local
fn xal_zip_stat_map(ps: XalStrlist, ls: XalStrlist, acc: HashMap<String, String>) -> HashMap<String, String> {
    if (ps.is_none() || ls.is_none()) {
        acc
    } else {
        xal_zip_stat_map(tail(ps), tail(ls), map_put(acc, head(ps), head(ls)))
    }
}

/// Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails).
// local
fn xal_expand_stat_lines(ps: XalStrlist, smap: HashMap<String, String>, acc: XalStrlist) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let ln = smap.get(head(ps));
        if ln.is_none() {
            None
        } else {
            xal_expand_stat_lines(tail(ps), smap, cons(ln, acc))
        }
    }
}

/// Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
/// Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
// local
// !caps: (!fs-ro !exec !try)
fn xal_preflight_linux_fast(cdir_clean: String, cdir_r: String, raw_kd: String, kdir_r: String, kf_r: String, od_r: String, comp_r: Val, me: String) -> Val {
    let rd = xa_try(
        (|| {
            sys_readdir(cdir_r)
        })
    );
    let bad_pfx = (
        ((!(cdir_r == cdir_clean)) && (!xal_path_symlink_hit(cdir_r).is_none())) ||
        (
            (!xal_path_symlink_hit(raw_kd).is_none()) ||
            ((!(kdir_r == raw_kd)) && (!xal_path_symlink_hit(kdir_r).is_none()))
        )
    );
    if (al_truthy(&(bad_pfx)) || (!(al_eq(al_at(rd, 0), sym("ok"))))) {
        (sym("fallback"), None, None, None, None, None)
    } else {
        let ents = al_at(rd, 1);
        let (need_tmp, need_old) = xal_scan_reap_needs_loop(ents, None, None);
        if (al_truthy(&(need_tmp)) || al_truthy(&(need_old))) {
            (sym("fallback"), None, None, None, None, None)
        } else {
            let anc_c = xal_ancestors_list(cdir_r, None);
            let anc_k = xal_ancestors_list(kdir_r, None);
            let anc_o = xal_ancestors_list(od_r, None);
            let epaths = xal_join_dir_entries(cdir_r, ents, None);
            let has_c = (stringp(comp_r) && (comp_r.len() > 0));
            let core = if al_truthy(&(has_c)) {
                vec![cdir_r, kdir_r, kf_r, od_r, comp_r]
            } else {
                vec![cdir_r, kdir_r, kf_r, od_r]
            };
            let all_p = append(core, append(anc_c, append(anc_k, append(anc_o, epaths))));
            let uniq_p = xal_dedup_paths(all_p, HashMap::new(), None);
            let ulines = xal_stat_linux_batched(uniq_p, None);
            let lines = if ulines.is_none() {
                None
            } else {
                xal_expand_stat_lines(all_p, xal_zip_stat_map(uniq_p, ulines, HashMap::new()), None)
            };
            if lines.is_none() {
                (sym("fallback"), None, None, None, None, None)
            } else {
                xal_preflight_linux_verify(cdir_r, kf_r, od_r, me, has_c, xal_list_len(anc_c), xal_list_len(anc_k), xal_list_len(anc_o), lines)
            }
        }
    }
}

/// Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
/// Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
// local
// !caps: (!fs-ro !exec !try)
fn xal_preflight_build_ex(cache_dir: Val, out_elf: Val, comp_r: Val) -> Val {
    if (cache_dir.is_none() ||
        (cache_dir.len() == 0) ||
        al_truthy(&(xal_has_bad_ctrl_p(cache_dir))) ||
        (!xal_path_symlink_hit(cache_dir).is_none())) {
        (sym("bad-cache"), None, None, None, None, None)
    } else {
        let env_buf = xal_read_proc_env();
        let cdir_clean = xal_strip_trail_slashes(cache_dir);
        let cdir_lst = xal_lstat_or_err(cdir_clean);
        if env_buf.is_none() {
            (sym("fallback"), None, None, None, None, None)
        } else if (al_eq(cdir_lst, sym("err")) ||
            (al_truthy(&(cdir_lst)) && ((nth(2, cdir_lst) & 61440) == 40960))) {
            (sym("bad-cache"), None, None, None, None, None)
        } else {
            let (raw_kf, _exp_kf) = xal_default_key_from_env(env_buf);
            let raw_kd = if (al_truthy(&(raw_kf)) && (raw_kf.len() > 1) && (al_at(raw_kf, 0) == 47)) {
                xal_strip_trail_slashes(xal_path_dirname(raw_kf))
            } else {
                None
            };
            let raw_od = xal_path_dirname(out_elf);
            let cdir_r = if (al_truthy(&(cdir_lst)) && al_truthy(&(nth(3, cdir_lst)))) {
                xal_realpath_missing(cdir_clean)
            } else {
                None
            };
            let kd_lst = (if al_truthy(&(raw_kd)) { xal_lstat_quiet(raw_kd) } else { None });
            let kd_sym = (if al_truthy(&(kd_lst)) { ((nth(2, kd_lst) & 61440) == 40960) } else { None });
            let kdir_r = if (al_truthy(&(kd_lst)) && al_truthy(&(nth(3, kd_lst))) && (!al_truthy(&(kd_sym)))) {
                xal_realpath_missing(raw_kd)
            } else {
                None
            };
            let kf_r = (if al_truthy(&(kdir_r)) { xal_path_join(kdir_r, xal_path_basename(raw_kf)) } else { None });
            let kf_lst = (if al_truthy(&(kf_r)) { xal_lstat_quiet(kf_r) } else { None });
            let od_r = xal_realpath_missing(raw_od);
            let od_st = (if al_truthy(&(od_r)) { xal_stat_quiet(od_r) } else { None });
            if al_truthy(&(kd_sym)) {
                (sym("bad-key"), None, None, None, None, None)
            } else if (cdir_r.is_none() ||
                kdir_r.is_none() ||
                kf_r.is_none() ||
                kf_lst.is_none() ||
                (!((nth(2, kf_lst) & 61440) == 32768)) ||
                od_r.is_none() ||
                od_st.is_none() ||
                (!(al_truthy(&(nth(3, od_st)))))) {
                (sym("fallback"), None, None, None, None, None)
            } else {
                let me = xal_read_proc_euid();
                if stringp(me) {
                    let (lst, ldir, lkp, lsec, lsinfo, lcfp) = xal_preflight_linux_fast(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r, comp_r, me);
                    if (!(al_eq(lst, sym("fallback")))) {
                        (lst, ldir, lkp, lsec, lsinfo, lcfp)
                    } else {
                        xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r)
                    }
                } else {
                    xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r)
                }
            }
        }
    }
}

/// Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races).
// local
// !caps: (!fs-ro !exec !try)
fn xal_preflight_build_sh(cdir_clean: String, cdir_r: String, raw_kd: String, kdir_r: String, kf_r: String, od_r: String) -> Val {
    let (need_tmp, need_old) = xal_cache_reap_needs(cdir_r);
    let script = concat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; ", xal_bsd_host_script(), xal_chk_pfx_script(), xal_sh_me_script(), xal_pgsafe_defs_script(), "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; ", "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; ", "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; ", "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; ", "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; ", "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; ", "_n_e=0; _over=0; ", "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do ", "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; ", "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; ", "if [ \"$_over\" -eq 1 ]; then exit 10; fi; ", "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; ", "_nl=$(printf '\\n_'); _nl=${_nl%_}; ", "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; ", "chk_anc() { [ \"$_f\" = directory ] || exit $2; ", "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; ", "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; ", "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; ", "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; ", "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; ", "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; ", "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; ", "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; ", "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; ", "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; ", "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; ", "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && ", "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; ", "shift; done; unset IFS; set +f; ", "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; ", "directory=$cdir; ", (if al_truthy(&(need_tmp)) { xal_reap_stale_tmps_script() } else { "" }), (if al_truthy(&(need_old)) { xal_reap_old_format_script() } else { "" }), "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then ", "printf 'P%s' \"$odir\"; ", "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi");
    let res = sys_exec(vec!["/bin/sh", "-c", script, "_", cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r], "");
    let rc = head(res);
    let out = head(tail(res));
    if (rc == 11) {
        (sym("bad-cache"), None, None, None, None, None)
    } else if (rc == 12) {
        (sym("bad-key"), None, None, None, None, None)
    } else if (rc == 13) {
        (sym("bad-out"), None, None, None, None, None)
    } else if ((!(rc == 0)) || (out.len() < 2)) {
        (sym("fallback"), None, None, None, None, None)
    } else {
        let raw_sec = xal_read_input(kf_r);
        let sec = (if al_truthy(&(raw_sec)) { xal_trim_trail_lf(raw_sec, raw_sec.len()) } else { None });
        let tag = al_at(out, 0);
        let spath = (&out[1..out.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let sinfo = (if (tag == 80) { vec![sym("priv"), spath, ""] } else { vec![sym("stage"), spath] });
        if (sec.is_none() || (sec.len() < 32)) {
            xal_cleanup_stage_info(sinfo);
            (sym("bad-key"), None, None, None, None, None)
        } else {
            (sym("ok"), cdir_r, kf_r, sec, sinfo, None)
        }
    }
}

/// Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
/// Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
// !caps: (!fs-ro !exec !try)
pub fn xal_preflight_build(cache_dir: Val, out_elf: Val) -> Val {
    let (st, dir, kp, sec, sinfo, _cfp) = xal_preflight_build_ex(cache_dir, out_elf, None);
    (st, dir, kp, sec, sinfo)
}

/// Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
/// returning a clear error string (nil when the directory is accessible or does not exist yet).
// !caps: (!fs-ro !try)
pub fn xal_cache_dir_access_err(cache_dir: String) -> Val {
    let c = xal_strip_trail_slashes(cache_dir);
    let st = xal_lstat_or_err(c);
    if al_eq(st, sym("err")) {
        concat("Cannot access XAO cache directory (permission denied or not a directory): ", cache_dir)
    } else if (al_truthy(&(st)) &&
        al_truthy(&(nth(3, st))) &&
        al_eq(xal_lstat_or_err(xal_path_join(c, ".")), sym("err"))) {
        concat("Cannot access XAO cache directory (permission denied): ", cache_dir)
    } else {
        None
    }
}

/// Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key.
pub fn xal_compiler_build_mode_ex(tc_mode: String, verify_ir: bool, fpc: String, o2: bool, acr_mode: String, a64_lse: String) -> String {
    let m0 = xal_compiler_build_mode(tc_mode, verify_ir, fpc);
    let m1 = (if al_truthy(&(o2)) { concat(m0, "+O2") } else { m0 });
    let m2 = (if (acr_mode == "acr") { concat(m1, "+acr") } else { (if (acr_mode == "acr-coop") { concat(m1, "+acr-coop") } else { m1 }) });
    xal_compiler_build_mode_lse(m2, a64_lse)
}

/// Detect the `+O2` optimization suffix in a compiler build mode.
pub fn xal_o2_mode_p(mode: String) -> bool {
    (string_find(mode, "+O2", 0) >= 0)
}

/// Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode.
pub fn xal_acr_mode_of(mode: String) -> String {
    if (string_find(mode, "+acr-coop", 0) >= 0) {
        "acr-coop"
    } else if (string_find(mode, "+acr", 0) >= 0) {
        "acr"
    } else {
        ""
    }
}

/// Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode.
// local
fn xal_a64_lse_dd_flag(mode: String) -> Val {
    if (string_find(mode, "+no-a64-lse", 0) >= 0) {
        "--no-a64-lse"
    } else if (string_find(mode, "+a64-lse", 0) >= 0) {
        "--a64-lse"
    } else {
        None
    }
}

/// Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode.
// local
fn xal_a64_dp_dd_flag(mode: String) -> Val {
    if (string_find(mode, "+no-a64-dotprod", 0) >= 0) {
        "--no-a64-dotprod"
    } else if (string_find(mode, "+a64-dotprod", 0) >= 0) {
        "--a64-dotprod"
    } else {
        None
    }
}

/// Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`).
pub fn xal_build_dd_flags_ext(mode: String) -> XalStrlist {
    let acr = xal_acr_mode_of(mode);
    let lse = xal_a64_lse_dd_flag(mode);
    let dp = xal_a64_dp_dd_flag(mode);
    append(
        (if al_truthy(&(xal_verify_ir_mode_p(mode))) { vec!["--verify-ir"] } else { None }),
        append(
            if (string_find(mode, "+fp-contract=fast", 0) >= 0) {
                vec!["--fp-contract=fast"]
            } else {
                None
            },
            append(
                (if al_truthy(&(xal_o2_mode_p(mode))) { vec!["-O2"] } else { None }),
                append(
                    (if (acr == "acr") { vec!["--acr"] } else { (if (acr == "acr-coop") { vec!["--acr-coop"] } else { None }) }),
                    append(
                        (if al_truthy(&(lse)) { vec![lse] } else { None }),
                        (if al_truthy(&(dp)) { vec![dp] } else { None })
                    )
                )
            )
        )
    )
}

/// Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`).
// local
fn xal_compiler_cache_key_sha(target: String, tc_mode: String, raw_sha: String) -> String {
    if (tc_mode.is_none() || (tc_mode == "")) {
        xal_hash16_multi(vec![xal_cache_format_ver(), target, raw_sha])
    } else {
        xal_hash16_multi(vec![xal_cache_format_ver(), target, concat("tc:", tc_mode), raw_sha])
    }
}

/// Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil.
// local
// !caps: (!fs-ro !exec !try)
fn xal_stat_fp_one(path: String) -> Val {
    let ex = sys_exec(vec!["/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", path], "");
    if (head(ex) == 0) {
        let out = head(tail(ex));
        let s = xal_trim_trail_lf(out, out.len());
        if (s.len() > 0) {
            s
        } else {
            None
        }
    } else {
        None
    }
}

/// Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
/// to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
// local
// !caps: (!io !fs !try)
fn xal_resolve_comp_sha(cache_dir: String, secret: String, compiler_bin: String, comp_r: Val, comp_sfp: Val) -> Val {
    let comp_st0 = (if stringp(comp_r) { xal_stat_quiet(comp_r) } else { None });
    let can_fp = (stringp(comp_r) && (stringp(comp_sfp) && (!comp_st0.is_none())));
    let fp_path = if al_truthy(&(can_fp)) {
        xal_path_join(
            cache_dir,
            concat("_compfp_", xal_hash16_multi(vec!["comp-fp-v1", comp_r, comp_sfp]), ".fp")
        )
    } else {
        None
    };
    let hit = (if al_truthy(&(fp_path)) { xal_read_authentic(secret, fp_path) } else { None });
    if (stringp(hit) && (hit.len() == 32) && (comp_st0 == xal_stat_quiet(comp_r))) {
        (hit, None, None)
    } else {
        let bytes = xal_read_input(compiler_bin);
        if bytes.is_none() {
            (None, None, concat("Cannot read native compiler: ", compiler_bin))
        } else {
            let raw_sha = sha256(bytes);
            if (al_truthy(&(fp_path)) && (comp_st0 == xal_stat_quiet(comp_r))) {
                let _w = xa_try(
                    (|| {
                        xal_atomic_write_auth(secret, raw_sha, fp_path, 384, "cfp")
                    })
                );
                None;
            }
            (raw_sha, bytes, None)
        }
    }
}

/// Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes.
pub fn xal_rt_acr_key(target: String, comp_key: String, comp_bytes_or_sha: Val) -> String {
    if (stringp(comp_bytes_or_sha) && (comp_bytes_or_sha.len() == 32)) {
        xal_hash16_multi(vec![xal_cache_format_ver(), target, "acr-rt1", comp_bytes_or_sha])
    } else if stringp(comp_bytes_or_sha) {
        xal_hash16_multi(vec![xal_cache_format_ver(), target, "acr-rt1", sha256(comp_bytes_or_sha)])
    } else {
        comp_key
    }
}

/// Probe before using the post-delimiter flag that older compilers would silently ignore.
// local
// !caps: !exec
fn xal_compiler_verify_ir_p(compiler: String) -> bool {
    let r = sys_exec(vec![compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"], "");
    ((head(r) == 0) && (nth(1, r) == "t\n"))
}

/// Build with a compiler mode that encodes typechecking and optional IR verification for the cache.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_manifest_target_tc(manifest_path: Val, out_elf: Val, compiler_bin: Val, cache_dir: Val, wb_pair: Val, target: Val, tc_mode: Val) -> Val {
    let ntgt = xal_norm_target((if (target.is_none() || (target == "")) { "x86_64-linux" } else { target }));
    let tcm = (if (tc_mode.is_none() || (tc_mode == "")) { "" } else { tc_mode });
    let cacc = if (cache_dir.is_none() || (cache_dir == "")) {
        None
    } else {
        xal_cache_dir_access_err(cache_dir)
    };
    if ntgt.is_none() {
        (None, concat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", target))
    } else if al_truthy(&(cacc)) {
        (None, cacc)
    } else {
        let comp_st = xal_stat_quiet(compiler_bin);
        let comp_reg = if al_truthy(&(comp_st)) {
            ((!(al_truthy(&(nth(3, comp_st))))) && ((nth(2, comp_st) & 61440) == 32768))
        } else {
            None
        };
        let comp_r = (if al_truthy(&(comp_reg)) { xal_realpath_missing(compiler_bin) } else { None });
        if (!al_truthy(&(comp_reg))) {
            (None, concat("Cannot read native compiler: ", compiler_bin))
        } else {
            let pre_plan = xal_path_join(cache_dir, xal_plan_file_name_for(ntgt));
            let (calias, cerr) = xal_output_cache_alias(out_elf, cache_dir, None, pre_plan, None);
            if al_truthy(&(cerr)) {
                (None, cerr)
            } else if al_truthy(&(calias)) {
                (None, calias)
            } else {
                let (upaths, merr) = xal_read_manifest(manifest_path);
                let (ialias, ierr) = if (!al_truthy(&(merr))) {
    xal_output_input_alias(out_elf, cons(compiler_bin, cons(manifest_path, upaths)))
} else {
    (None, None)
};
                if al_truthy(&(merr)) {
                    (None, merr)
                } else if al_truthy(&(ierr)) {
                    (None, ierr)
                } else if al_truthy(&(ialias)) {
                    (None, concat("XAO output aliases a build input: ", ialias))
                } else {
                    let (pstat, pdir, kp, sec, sinfo, comp_sfp) = xal_preflight_build_ex(cache_dir, out_elf, comp_r);
                    if al_eq(pstat, sym("bad-cache")) {
                        (None, "XAO cache must be a private, user-owned directory containing regular cache files")
                    } else if al_eq(pstat, sym("bad-key")) {
                        (None, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)")
                    } else if al_eq(pstat, sym("bad-out")) {
                        (None, "Cannot stage XAO output under an untrusted or inaccessible directory")
                    } else if al_eq(pstat, sym("ok")) {
                        let (raw_sha, bytes, rerr) = xal_resolve_comp_sha(pdir, sec, compiler_bin, comp_r, comp_sfp);
                        if al_truthy(&(rerr)) {
                            xal_fail_staged(sinfo, rerr)
                        } else {
                            let key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha);
                            let sdir = if (al_truthy(&(sinfo)) && al_eq(al_at(sinfo, 0), sym("stage"))) {
                                al_at(sinfo, 1)
                            } else {
                                None
                            };
                            let need_bytes = if (!((ntgt == "x86_64-linux") || (ntgt == "aarch64-linux"))) {
                                true
                            } else {
                                xal_dbg_mode_p(tcm)
                            };
                            let eff_bytes = if (al_truthy(&(need_bytes)) && bytes.is_none()) {
                                xal_read_input(compiler_bin)
                            } else {
                                bytes
                            };
                            if (al_truthy(&(need_bytes)) && eff_bytes.is_none()) {
                                xal_fail_staged(sinfo, concat("Cannot read native compiler: ", compiler_bin))
                            } else {
                                xal_build_manifest_private(manifest_path, out_elf, vec![None, key, compiler_bin, sec, ntgt, kp, sdir, eff_bytes, sinfo, upaths, tcm, raw_sha], pdir, wb_pair)
                            }
                        }
                    } else {
                        let bytes = xal_read_input(compiler_bin);
                        if bytes.is_none() {
                            (None, concat("Cannot read native compiler: ", compiler_bin))
                        } else {
                            let private_dir = xal_prepare_cache_dir(cache_dir);
                            if private_dir.is_none() {
                                (None, "XAO cache must be a private, user-owned directory containing regular cache files")
                            } else {
                                let (secret, key_path, serr) = xal_resolve_cache_secret_with_path();
                                if al_truthy(&(serr)) {
                                    (None, serr)
                                } else {
                                    let raw_sha = sha256(bytes);
                                    let key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha);
                                    xal_build_manifest_private(manifest_path, out_elf, vec![None, key, compiler_bin, secret, ntgt, key_path, None, bytes, None, upaths, tcm, raw_sha], private_dir, wb_pair)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Top-level incremental manifest builder defaulting to normal typechecking.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_manifest_target(manifest_path: Val, out_elf: Val, compiler_bin: Val, cache_dir: Val, wb_pair: Val, target: Val) -> Val {
    xal_build_manifest_target_tc(manifest_path, out_elf, compiler_bin, cache_dir, wb_pair, target, "")
}

/// Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_rt_compile_worker(parent: Pid, job: Vec<Val>) -> Val {
    let err = xal_exec_compile_job(job);
    send(parent, vec![sym("rt-done"), self_(), err])
}

/// Wait for the background _runtime compilation actor (if spawned) and return its error status.
// !caps: !actors
pub fn xal_join_rt_actor(rt_pid: Val) -> Val {
    if rt_pid.is_none() {
        None
    } else {
        let __xar_msg = recv(); // recv-match
        if ((is_vec(__xar_msg) && __xar_msg.len() == 3 && (__xar_msg[0] == sym("rt-done"))) &&
            (|pid, err| (pid == rt_pid))(__xar_msg[1], __xar_msg[2])) {
            let pid = __xar_msg[1];
            let err = __xar_msg[2];
            err
        } else {
            None
        }
    }
}

/// Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_incr_pipeline(user_paths: Val, fstats: Val, src_map: Val, rt_x2: Val, rt_hit: Val, rt_raw: Val, rt_seq_job: Val, manifest_path: Val, out_elf: Val, compiler_bin: Val, comp_key: Val, compiler_label: Val, secret: Val, target: Val, is_a64: Val, cache_dir: Val, nw: Val, bss_size: Val, t_scan0: Val, tc_mode: Val) -> Val {
    xal_let_chain(
        xal_pipe_fail(),
        n_user(xal_list_len(user_paths))(
            bind_ok(
                eff_paths(eff_fstats, eff_src_map, pre_txt, xme_mowners, xme_iowners, mac_err),
                xal_prepare_macro_fstats_with(
                    user_paths,
                    fstats,
                    src_map,
                    comp_key,
                    cache_dir,
                    compiler_bin,
                    secret,
                    nw
                )
            ),
            sig_cache_path(xal_path_join(cache_dir, xal_sig_file_name_for(target))),
            sig_cache0(xal_load_sig_cache(secret, sig_cache_path)),
            {
                let (hashes, sizes, hit_map, misses) = xal_prep_all_sources(user_paths, eff_fstats, sig_cache0);
                None
            },
            miss_map(xal_run_scan_misses_with(misses, nw, eff_src_map)),
            changed(xal_first_missing_scan(misses, miss_map)),
            fail_when(changed, concat("Source changed during XAO build: ", changed)),
            {
                let (sums, sig_cache1, has_std_parse) = xal_merge_all_summaries(user_paths, hit_map, miss_map, sig_cache0);
                None
            },
            _sv(
                if (!misses.is_none()) {
                    xal_save_sig_cache(secret, sig_cache_path, sig_cache1)
                } else {
                    None
                }
            ),
            include_stdlib((!al_truthy(&(has_std_parse)))),
            scan_ns(al_wrap((sys_time_ns() - t_scan0))),
            t_comp0(sys_time_ns()),
            std_x2(xal_path_join(cache_dir, concat("_stdlib_", comp_key, ".xao2"))),
            std_raw0((if al_truthy(&(include_stdlib)) { xal_read_authentic(secret, std_x2) } else { None })),
            std_hit((if al_truthy(&(include_stdlib)) { (!std_raw0.is_none()) } else { true })),
            std_entry((if (target == "aarch64-linux") { "xa-compile-stdlib-xao-a64" } else { "xa-compile-stdlib-xao-air-x64" })),
            bj0(
                if (al_truthy(&(include_stdlib)) && (!al_truthy(&(std_hit)))) {
                    vec![vec![sym("base"), compiler_bin, std_entry, "_stdlib", cache_dir, std_x2, 500000, secret, tc_mode]]
                } else {
                    None
                }
            ),
            base_jobs((if al_truthy(&(rt_seq_job)) { cons(rt_seq_job, bj0) } else { bj0 })),
            {
                let (xif_jobs, xif_xps) = xal_xif_collect_loop_with(
                user_paths,
                eff_paths,
                hashes,
                sizes,
                0,
                comp_key,
                cache_dir,
                compiler_bin,
                secret,
                eff_src_map,
                None,
                None
            );
                None
            },
            fail_if(xal_run_compile_jobs(append(base_jobs, xif_jobs), nw)),
            std_raw(
                if (al_truthy(&(include_stdlib)) && std_raw0.is_none()) {
                    xal_read_authentic(secret, std_x2)
                } else {
                    std_raw0
                }
            ),
            bind_ok(
                std_obj(serr),
                if al_truthy(&(include_stdlib)) {
                    if std_raw.is_none() {
                        (None, concat("Missing or unauthenticated XAO2 cache file: ", std_x2))
                    } else {
                        xal_decode_xao2_safe(std_raw)
                    }
                } else {
                    (None, None)
                }
            ),
            gmap0(
                if al_truthy(&(include_stdlib)) {
                    {
                        let eb = al_at(std_obj, 14);
                        xal_seed_stdlib_sigs(eb, 0, eb.len(), HashMap::new())
                    }
                } else {
                    HashMap::new()
                }
            ),
            umap0(
                if al_truthy(&(include_stdlib)) {
                    xal_unpack_u64_map(al_at(std_obj, 16))
                } else {
                    HashMap::new()
                }
            ),
            cmap0(
                if al_truthy(&(include_stdlib)) {
                    xal_unpack_u64_map(al_at(std_obj, 18))
                } else {
                    HashMap::new()
                }
            ),
            {
                let (gmap1, umap, cmap) = xal_merge_all_sigs(sums, gmap0, umap0, cmap0);
                None
            },
            bind_ok(imap0(lerr), xal_xif_load_all(xif_xps, secret, 0, HashMap::new())),
            fail_if(
                al_or(
                    xal_xif_dup_check(0, xif_xps.len(), imap0, user_paths, HashMap::new()),
                    || if al_truthy(&(xal_xif_any_trait_p(0, xif_xps.len(), imap0))) {
                        {
                            let n_u = xif_xps.len();
                            let mod_exps = xal_prelude_mod_exports(pre_txt, xal_imap_mod_exports(0, n_u, imap0, HashMap::new()));
                            let mowners = xal_merge_owner_map(
                                xme_mowners,
                                xal_prelude_macro_owners(pre_txt, n_user, xal_macro_owner_map(user_paths, 0, HashMap::new()))
                            );
                            let iowners = xal_merge_owner_map(xme_iowners, xal_import_owner_map(user_paths, mod_exps, 0, HashMap::new()));
                            let sowners = xal_scope_owner_map(user_paths, mod_exps, 0, HashMap::new());
                            xal_xif_trait_collide_check_with(imap0, sums, n_u, user_paths, mowners, iowners, sowners)
                        }
                    } else {
                        None
                    }
                )
            ),
            bind_ok(
                imap(rerr),
                xal_xif_refine(
                    imap0,
                    xal_xif_context(imap0, n_user, HashMap::new()),
                    sums,
                    user_paths,
                    eff_paths,
                    hashes,
                    sizes,
                    comp_key,
                    cache_dir,
                    compiler_bin,
                    secret,
                    eff_src_map,
                    nw
                )
            ),
            sovr(xal_stdlib_overrides(sums, gmap0, HashMap::new())),
            ictx(
                xal_xif_with_pins(
                    xal_xif_context(imap, n_user, xal_sig_stdlib_overrides(0, n_user, imap, gmap0, sovr)),
                    xal_dbase_pins(imap0, n_user)
                )
            ),
            {
                let (gmap, umap2, cmap1) = xal_sig_override_sigs(map_keys(al_at(ictx, 2)), al_at(ictx, 2), al_at(ictx, 4), sovr, xal_xif_seed_gmap(map_keys(al_at(ictx, 2)), al_at(ictx, 2), gmap1), umap, cmap);
                None
            },
            cmap2(xal_xif_seed_impl_caps(map_keys(al_at(ictx, 2)), al_at(ictx, 2), cmap1)),
            raws0(
                {
                    let m0 = (if al_truthy(&(rt_raw)) { map_put(HashMap::new(), rt_x2, rt_raw) } else { HashMap::new() });
                    if al_truthy(&(std_raw)) {
                        map_put(m0, std_x2, std_raw)
                    } else {
                        m0
                    }
                }
            ),
            {
                let (user_x2s, comp_jobs, uhits, umisses, raws_map) = xal_plan_all_objs(
                user_paths,
                eff_paths,
                hashes,
                sizes,
                sums,
                vec![compiler_bin, comp_key, cache_dir, gmap, umap2, cmap2, secret, ictx, cons(target, tc_mode)],
                raws0
            );
                None
            },
            fail_if(xal_run_compile_jobs(comp_jobs, nw)),
            all_x2s(cons(rt_x2, (if al_truthy(&(include_stdlib)) { cons(std_x2, user_x2s) } else { user_x2s }))),
            btot(al_wrap((1 + (if al_truthy(&(include_stdlib)) { 1 } else { 0 })))),
            bhits(al_wrap(((if al_truthy(&(rt_hit)) { 1 } else { 0 }) + (if (al_truthy(&(include_stdlib)) && al_truthy(&(std_hit))) { 1 } else { 0 })))),
            hits(al_wrap((bhits + uhits))),
            misses_tot(al_wrap((al_wrap((btot - bhits)) + umisses))),
            meta(
                vec![
                    out_elf,
                    manifest_path,
                    compiler_label,
                    cache_dir,
                    n_user,
                    include_stdlib,
                    hits,
                    misses_tot,
                    uhits,
                    umisses,
                    rt_hit,
                    std_hit,
                    nw,
                    bss_size,
                    secret
                ]
            )
        ),
        vec![all_x2s, meta, scan_ns, t_comp0, None, raws_map]
    )
}

/// Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`.
// local
fn xal_pipe_fail(err: Val) -> Vec<Val> {
    vec![None, None, 0, 0, err, None]
}

/// Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
/// and probe the exact compiler snapshot before enabling verified jobs.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_miss_build(user_paths: Val, fstats: Val, src_map: Val, mkey: Val, plan_path: Val, manifest_path: Val, out_elf: Val, compiler_bin: Val, comp_bytes: Val, comp_key: Val, compiler_label: Val, secret: Val, target: Val, is_a64: Val, cache_dir: Val, nw: Val, bss_size: Val, t_tot0: Val, t_scan0: Val, stage_info: Val, tc_mode: Val) -> Val {
    if (al_truthy(&(is_a64)) && (!(xal_acr_mode_of(tc_mode) == ""))) {
        xal_fail_staged(
            stage_info,
            "--acr / --acr-coop in alien-link is currently supported for x86_64-linux only"
        )
    } else if (al_truthy(&(xal_verify_ir_mode_p(tc_mode))) &&
        (!al_truthy(&(xal_compiler_verify_ir_p(compiler_bin))))) {
        xal_fail_staged(stage_info, "Compiler does not support --verify-ir")
    } else {
        xal_run_miss_build_checked(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
    }
}

/// Execute the object pipeline with the accepted compiler and save the authenticated plan.
// local
// !caps: (!io !fs !exec !actors !try)
fn xal_run_miss_build_checked(user_paths: Val, fstats: Val, src_map: Val, mkey: Val, plan_path: Val, manifest_path: Val, out_elf: Val, compiler_bin: Val, comp_bytes: Val, comp_key: Val, compiler_label: Val, secret: Val, target: Val, is_a64: Val, cache_dir: Val, nw: Val, bss_size: Val, t_tot0: Val, t_scan0: Val, stage_info: Val, tc_mode: Val) -> Val {
    let acr_p = (!(xal_acr_mode_of(tc_mode) == ""));
    let rt_x2 = if al_truthy(&(acr_p)) {
        xal_path_join(
            cache_dir,
            concat("_runtime_acr_", xal_rt_acr_key(target, comp_key, comp_bytes), ".xao2")
        )
    } else {
        xal_path_join(cache_dir, concat("_runtime_", comp_key, ".xao2"))
    };
    let rt_raw = xal_read_authentic(secret, rt_x2);
    let rt_hit = (!rt_raw.is_none());
    let rt_entry = (if (target == "aarch64-linux") { "xa-compile-rt-xao-a64" } else { (if al_truthy(&(acr_p)) { "xa-compile-rt-acr-xao-air-x64" } else { "xa-compile-rt-xao-air-x64" }) });
    let rt_bmode = if al_truthy(&(is_a64)) {
        {
            let m0 = (if (string_find(tc_mode, "+no-a64-lse", 0) >= 0) { "+no-a64-lse" } else { (if (string_find(tc_mode, "+a64-lse", 0) >= 0) { "+a64-lse" } else { "" }) });
            let m1 = (if (string_find(tc_mode, "+no-a64-dotprod", 0) >= 0) { concat(m0, "+no-a64-dotprod") } else { (if (string_find(tc_mode, "+a64-dotprod", 0) >= 0) { concat(m0, "+a64-dotprod") } else { m0 }) });
            if (m1 == "") {
                None
            } else {
                m1
            }
        }
    } else {
        None
    };
    let rt_job = if (!al_truthy(&(rt_hit))) {
        if al_truthy(&(rt_bmode)) {
            vec![
                sym("base"),
                compiler_bin,
                rt_entry,
                (if al_truthy(&(acr_p)) { "_runtime_acr" } else { "_runtime" }),
                cache_dir,
                rt_x2,
                200000,
                secret,
                rt_bmode
            ]
        } else {
            vec![
                sym("base"),
                compiler_bin,
                rt_entry,
                (if al_truthy(&(acr_p)) { "_runtime_acr" } else { "_runtime" }),
                cache_dir,
                rt_x2,
                200000,
                secret
            ]
        }
    } else {
        None
    };
    let rt_pid = if (al_truthy(&(rt_job)) && (nw > 1)) {
        spawn(xal_rt_compile_worker, vec![self_(), rt_job])
    } else {
        None
    };
    let rt_seq_job = (if (al_truthy(&(rt_job)) && (nw <= 1)) { rt_job } else { None });
    let pres = xal_t21a_run_pipe(
        (|| {
            xal_incr_pipeline(user_paths, fstats, src_map, rt_x2, rt_hit, rt_raw, rt_seq_job, manifest_path, out_elf, compiler_bin, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_scan0, tc_mode)
        })
    );
    let rt_err = xal_join_rt_actor(rt_pid);
    let pipe_err = al_at(pres, 4);
    if al_truthy(&(pipe_err)) {
        xal_fail_staged(stage_info, pipe_err)
    } else if al_truthy(&(rt_err)) {
        xal_fail_staged(stage_info, rt_err)
    } else {
        let all_x2s = al_at(pres, 0);
        let meta = al_at(pres, 1);
        let scan_ns = al_at(pres, 2);
        let comp_ns = al_wrap((sys_time_ns() - al_at(pres, 3)));
        let raws_map = al_at(pres, 5);
        let _sp = xal_save_plan(secret, plan_path, mkey, al_at(meta, 5), all_x2s);
        xal_finish_build_staged(all_x2s, None, raws_map, meta, t_tot0, scan_ns, comp_ns, stage_info)
    }
}

/// Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700).
// !caps: (!io !fs !try)
pub fn xal_ensure_cached_compiler_snap(cache_dir: Val, comp_key: Val, comp_bytes: Val) -> Val {
    let snap = xal_path_join(cache_dir, concat("_compiler_", comp_key, ".bin"));
    let st = xal_lstat_quiet(snap);
    if (al_truthy(&(st)) &&
        ((nth(2, st) & 61440) == 32768) &&
        (head(st) == comp_bytes.len()) &&
        (!((nth(2, st) & 64) == 0)) &&
        al_truthy(&({
            let existing = xal_read_input(snap);
            (if al_truthy(&(existing)) { (existing == comp_bytes) } else { None })
        }))) {
        snap
    } else {
        let wr = xa_try(
            (|| {
                xal_atomic_write(comp_bytes, snap, 448, "comp")
            })
        );
        if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
            snap
        } else {
            None
        }
    }
}

/// Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
/// skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
// local
// !caps: (!io !fs !exec !try)
fn xal_ensure_cached_compiler_snap_fast(cache_dir: Val, secret: Val, comp_key: Val, compiler_label: Val, comp_bytes: Val, comp_raw_sha: Val) -> Val {
    let snap = xal_path_join(cache_dir, concat("_compiler_", comp_key, ".bin"));
    let sfp_path = xal_path_join(cache_dir, concat("_compfp_snap_", comp_key, ".fp"));
    let st = xal_lstat_quiet(snap);
    let snap_ok = if al_truthy(&(st)) {
        (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 64) == 0)))
    } else {
        None
    };
    let auth = if (al_truthy(&(snap_ok)) && stringp(comp_raw_sha) && (comp_raw_sha.len() == 32)) {
        xal_read_authentic(secret, sfp_path)
    } else {
        None
    };
    let live_sfp = (if stringp(auth) { xal_stat_fp_one(snap) } else { None });
    if (stringp(live_sfp) &&
        (auth == concat(live_sfp, "\n", comp_raw_sha)) &&
        (st == xal_lstat_quiet(snap))) {
        (snap, comp_bytes)
    } else {
        let bytes = (if al_truthy(&(comp_bytes)) { comp_bytes } else { xal_read_input(compiler_label) });
        if (bytes.is_none() ||
            (stringp(comp_raw_sha) && (comp_raw_sha.len() == 32) && (!(sha256(bytes) == comp_raw_sha)))) {
            (None, None)
        } else {
            let s = xal_ensure_cached_compiler_snap(cache_dir, comp_key, bytes);
            if (stringp(s) && stringp(comp_raw_sha) && (comp_raw_sha.len() == 32)) {
                let st2 = xal_lstat_quiet(s);
                let sfp2 = xal_stat_fp_one(s);
                if (stringp(sfp2) && al_truthy(&(st2)) && (st2 == xal_lstat_quiet(s))) {
                    let _w = xa_try(
                        (|| {
                            xal_atomic_write_auth(secret, concat(sfp2, "\n", comp_raw_sha), sfp_path, 384, "sfp")
                        })
                    );
                    None;
                }
            }
            (s, bytes)
        }
    }
}

/// Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_run_miss_with_compiler(user_paths: Val, fstats: Val, src_map: Val, mkey: Val, plan_path: Val, manifest_path: Val, out_elf: Val, compiler_bin: Val, comp_bytes: Val, comp_key: Val, compiler_label: Val, secret: Val, target: Val, is_a64: Val, cache_dir: Val, nw: Val, bss_size: Val, t_tot0: Val, t_scan0: Val, stage_info: Val, tc_mode: Val, comp_raw_sha: Val) -> Val {
    if (!compiler_bin.is_none()) {
        xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, (if al_truthy(&(comp_raw_sha)) { comp_raw_sha } else { comp_bytes }), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
    } else if (comp_bytes.is_none() && comp_raw_sha.is_none()) {
        xal_fail_staged(stage_info, "Cannot write the native compiler snapshot")
    } else {
        let (cached_snap, eff_bytes) = xal_ensure_cached_compiler_snap_fast(cache_dir, secret, comp_key, compiler_label, comp_bytes, comp_raw_sha);
        if al_truthy(&(cached_snap)) {
            xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, cached_snap, (if al_truthy(&(comp_raw_sha)) { comp_raw_sha } else { eff_bytes }), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
        } else {
            let bytes0 = (if al_truthy(&(eff_bytes)) { eff_bytes } else { xal_read_input(compiler_label) });
            let bytes = if (stringp(bytes0) &&
                    stringp(comp_raw_sha) &&
                    (comp_raw_sha.len() == 32) &&
                    (!(sha256(bytes0) == comp_raw_sha))) {
                None
            } else {
                bytes0
            };
            if bytes.is_none() {
                xal_fail_staged(stage_info, "Native compiler changed during the XAO build; rerun alien-link")
            } else {
                let (dir, err) = xal_output_staging(out_elf);
                if al_truthy(&(err)) {
                    xal_fail_staged(stage_info, err)
                } else {
                    let snapshot = xal_path_join(dir, "compiler");
                    let written = xa_try(
                        (|| {
                            bytes_write_file(bytes, snapshot, 448)
                        })
                    );
                    if al_eq(al_at(written, 0), sym("ok")) {
                        let (stats, build_err) = xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, snapshot, (if al_truthy(&(comp_raw_sha)) { comp_raw_sha } else { bytes }), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode);
                        xal_rm_temp_dir(dir);
                        (stats, build_err)
                    } else {
                        xal_rm_temp_dir(dir);
                        xal_cleanup_stage_info(stage_info);
                        (None, "Cannot write the native compiler snapshot")
                    }
                }
            }
        }
    }
}

/// Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_manifest_private(manifest_path: String, out_elf: String, compiler: Vec<Val>, cache_dir: String, wb_pair: XalIntpair) -> Val {
    let workers = head(wb_pair);
    let bss_size = tail(wb_pair);
    let t_tot0 = sys_time_ns();
    let compiler_bin = al_at(compiler, 0);
    let comp_key = al_at(compiler, 1);
    let compiler_label = al_at(compiler, 2);
    let secret = al_at(compiler, 3);
    let raw_target = al_vec_get_or(compiler, 4, "x86_64-linux");
    let key_path = al_vec_get_or(compiler, 5, None);
    let staging_dir = al_vec_get_or(compiler, 6, None);
    let comp_bytes = al_vec_get_or(compiler, 7, None);
    let stage_info = al_vec_get_or(compiler, 8, None);
    let pre_upaths = al_vec_get_or(compiler, 9, None);
    let tc_mode = al_vec_get_or(compiler, 10, "");
    let comp_raw_sha = al_vec_get_or(compiler, 11, None);
    let target = xal_norm_target((if (raw_target.is_none() || (raw_target == "")) { "x86_64-linux" } else { raw_target }));
    let is_a64 = (target == "aarch64-linux");
    if target.is_none() {
        xal_fail_staged(
            stage_info,
            concat("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", raw_target)
        )
    } else if ((workers < 0) || (workers > 64)) {
        xal_fail_staged(stage_info, "Invalid workers (must be 0..64)")
    } else if ((bss_size < 0) || (bss_size > 268435456)) {
        xal_fail_staged(stage_info, "Invalid bss-size (must be 0..268435456)")
    } else if (target == "aarch64-apple-darwin") {
        xal_build_macho_manifest(manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    } else if ((target == "aarch64-apple-ios") ||
        (target == "aarch64-apple-ios-sim") ||
        (target == "x86_64-pc-windows-msvc")) {
        xal_build_ext_target_manifest(target, manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    } else if al_truthy(&(xal_dbg_mode_p(tc_mode))) {
        xal_build_linux_dbg_manifest(target, manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    } else {
        xal_let_chain(
            xal_fail_staged(stage_info),
            (nw((if (workers <= 0) { xal_default_workers() } else { workers })))(
                t_scan0(sys_time_ns()),
                plan_path(xal_path_join(cache_dir, xal_plan_file_name_for(target))),
                bind_ok(calias(cerr), xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)),
                fail_if(calias),
                {
                    let (user_paths, merr) = (if al_truthy(&(pre_upaths)) { (pre_upaths, None) } else { xal_read_manifest(manifest_path) });
                    None
                },
                {
                    let (alias, alias_err) = if ((!al_truthy(&(merr))) && pre_upaths.is_none()) {
                    xal_output_input_alias(out_elf, cons(compiler_label, cons(manifest_path, user_paths)))
                } else {
                    (None, None)
                };
                    None
                },
                fail_if(merr),
                fail_if(alias_err),
                fail_when(alias, concat("XAO output aliases a build input: ", alias)),
                bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw)),
                n_user(xal_list_len(user_paths)),
                mkey(xal_manifest_key(comp_key, fstats)),
                {
                    let (plan_ok, p_inc_std, p_x2s, p_raws) = xal_try_load_plan_par(secret, plan_path, mkey, cache_dir, nw);
                    None
                }
            ),
            if al_truthy(&(plan_ok)) {
                {
                    let scan_ns = al_wrap((sys_time_ns() - t_scan0));
                    let n_all = xal_list_len(p_x2s);
                    let meta = vec![
                        out_elf,
                        manifest_path,
                        compiler_label,
                        cache_dir,
                        n_user,
                        p_inc_std,
                        n_all,
                        0,
                        n_user,
                        0,
                        true,
                        true,
                        nw,
                        bss_size,
                        secret
                    ];
                    xal_finish_build_staged(p_x2s, p_raws, None, meta, t_tot0, scan_ns, 0, stage_info)
                }
            } else {
                {
                    let dup_err = xal_manifest_dup_err_with_srcs(user_paths, nw, src_map);
                    if stringp(dup_err) {
                        xal_fail_staged(stage_info, dup_err)
                    } else {
                        xal_run_miss_with_compiler(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode, comp_raw_sha)
                    }
                }
            }
        )
    }
}

/// Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it.
pub fn xal_tgen_mod_of(nm: String) -> String {
    let sl = xal_xif_last_slash(nm, 0, nm.len(), -1);
    if (sl <= 0) {
        ""
    } else {
        (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// A published name: non-empty, lowercase, outside the reserved `__xat_` namespace.
pub fn xal_tgen_name_p(nm: Val) -> bool {
    (
        stringp(nm) &&
        ((nm.len() > 0) && ((nm == string_downcase(nm)) && (string_find(nm, "__xat_", 0) < 0)))
    )
}

/// An integer in `[lo, hi)`.
pub fn xal_tgen_int_in_p(x: Val, lo: i64, hi: i64) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= lo) && (x < hi))))
}

/// One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols.
pub fn xal_tgen_tp_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        true
    } else {
        if pairp(x) {
            if al_truthy(&(xal_xif_proper_list_p(x))) {
                (if pairp(tail(x)) { xal_xif_sym_list_p(x) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint.
pub fn xal_tgen_tps_p(xs: Val, seen: bool) -> bool {
    if xs.is_none() {
        seen
    } else if (pairp(xs) && symbolp(head(xs)) && (string_downcase(head(xs).to_string()) == ":where")) {
        xal_t15_where_p(tail(xs))
    } else if (pairp(xs) && al_truthy(&(xal_tgen_tp_p(head(xs))))) {
        xal_tgen_tps_p(tail(xs), (if al_truthy(&(seen)) { seen } else { pairp(head(xs)) }))
    } else {
        None
    }
}

/// The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
/// constrained generic header, with a proper parameter list and a body.
pub fn xal_tgen_def_p(f: Val, nm: String) -> bool {
    if pairp(f) {
        if al_truthy(&(xal_xif_proper_list_p(f))) {
            if (xal_list_len(f) >= 4) {
                if symbolp(head(f)) {
                    if (!head(f).is_none()) {
                        if al_truthy(&({
                                let h = string_downcase(head(f).to_string());
                                ((h == "def") || ((h == "def-") || ((h == "defun") || (h == "defun-local"))))
                            })) {
                            if al_truthy(&({
                                    let hdr = nth(1, f);
                                    if pairp(hdr) {
                                        if al_truthy(&(xal_xif_proper_list_p(hdr))) {
                                            if symbolp(head(hdr)) {
                                                if (!head(hdr).is_none()) {
                                                    if (string_downcase(head(hdr).to_string()) == nm) {
                                                        xal_tgen_tps_p(tail(hdr), None)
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
                                })) {
                                if al_truthy(&(xal_xif_proper_list_p(nth(2, f)))) {
                                    xal_tgen_has_body_p(tail(tail(tail(f))))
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

/// The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
/// (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
/// mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
pub fn xal_tgen_links_p(ls: Val, mod_: String) -> bool {
    if ls.is_none() {
        true
    } else if (!pairp(ls)) {
        None
    } else {
        let e = head(ls);
        if pairp(e) {
            if al_truthy(&(xal_xif_proper_list_p(e))) {
                if (xal_list_len(e) == 6) {
                    if al_truthy(&(xal_tgen_name_p(nth(0, e)))) {
                        if (xal_tgen_mod_of(nth(0, e)) == mod_) {
                            if al_truthy(&(xal_tgen_int_in_p(nth(1, e), 0, 4096))) {
                                if numberp(nth(2, e)) {
                                    if (!(f64p(nth(2, e)))) {
                                        if (nth(2, e) >= 0) {
                                            if (nth(2, e) <= 1152921504606846975) {
                                                if al_truthy(&(xal_tgen_int_in_p(nth(3, e), 0, 1024))) {
                                                    if ((nth(4, e)).is_none() || al_eq(nth(4, e), true)) {
                                                        if ((!(mod_ == "")) || al_eq(nth(4, e), true)) {
                                                            if al_truthy(&(xal_tgen_stub_p(nth(5, e), nth(0, e), nth(1, e)))) {
                                                                xal_tgen_links_p(tail(ls), mod_)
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
}

/// The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body.
pub fn xal_tgen_stub_tail_p(xs: Val) -> bool {
    let r1 = (if (pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs))) { tail(tail(xs)) } else { xs });
    let r2 = if (pairp(r1) && pairp(tail(r1)) && al_truthy(&(xal_tgen_cap_spec_p(head(r1))))) {
        tail(r1)
    } else {
        r1
    };
    (pairp(r2) && (head(r2).is_none() && tail(r2).is_none()))
}

/// A capability spec: a `!cap` symbol or a non-empty proper list of them.
pub fn xal_tgen_cap_spec_p(x: Val) -> bool {
    al_or(
        xal_tgen_bang_p(x),
        || if pairp(x) {
            (if al_truthy(&(xal_xif_proper_list_p(x))) { xal_tgen_all_bang_p(x) } else { None })
        } else {
            None
        }
    )
}

/// A non-nil symbol spelled with a leading `!`.
pub fn xal_tgen_bang_p(x: Val) -> bool {
    (
        symbolp(x) &&
        ((!x.is_none()) && ((x.to_string().len() > 1) && (al_at(x.to_string(), 0) == 33)))
    )
}

/// Every element of a proper list is a `!` symbol.
pub fn xal_tgen_all_bang_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(xal_tgen_bang_p(head(xs)))) {
        xal_tgen_all_bang_p(tail(xs))
    } else {
        None
    }
}

/// A template body follows the parameters, an optional `-> <ret>` and an optional capability spec.
pub fn xal_tgen_has_body_p(xs: Val) -> bool {
    let r1 = (if (pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs))) { tail(tail(xs)) } else { xs });
    let r2 = if (pairp(r1) && pairp(tail(r1)) && al_truthy(&(xal_tgen_cap_spec_p(head(r1))))) {
        tail(r1)
    } else {
        r1
    };
    pairp(r2)
}

/// A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
/// or unconstrained generic header, with `ar` parameters and no `&rest` tail.
pub fn xal_tgen_stub_p(st: Val, nm: String, ar: i64) -> bool {
    if pairp(st) {
        if al_truthy(&(xal_xif_proper_list_p(st))) {
            if al_eq(head(st), sym("defun")) {
                if (xal_list_len(st) >= 4) {
                    if al_truthy(&(xal_tgen_stub_tail_p(tail(tail(tail(st)))))) {
                        if al_truthy(&({
                                let hdr = nth(1, st);
                                if (symbolp(hdr) && (!hdr.is_none()) && (string_downcase(hdr.to_string()) == nm)) {
                                    true
                                } else {
                                    if pairp(hdr) {
                                        if al_truthy(&(xal_xif_proper_list_p(hdr))) {
                                            if symbolp(head(hdr)) {
                                                if (!head(hdr).is_none()) {
                                                    if (string_downcase(head(hdr).to_string()) == nm) {
                                                        xal_xif_sym_list_p(tail(hdr))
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
                            })) {
                            if al_truthy(&(xal_xif_proper_list_p(nth(2, st)))) {
                                (
                                    (!(al_truthy(&(xal_tgen_has_rest_p(nth(2, st)))))) &&
                                    (xal_xif_param_count(nth(2, st), 0) == ar)
                                )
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

/// Whether a parameter list carries an `&rest` marker.
pub fn xal_tgen_has_rest_p(ps: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == "&rest")) {
        true
    } else {
        xal_tgen_has_rest_p(tail(ps))
    }
}

/// Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln.
pub fn xal_tgen_valid_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xal_xif_proper_list_p(f))) {
            if (xal_list_len(f) == 6) {
                if al_truthy(&(xal_tgen_name_p(nth(1, f)))) {
                    if ((nth(2, f)).is_none() || al_eq(nth(2, f), true)) {
                        if al_truthy(&(xal_tgen_def_p(nth(3, f), nth(1, f)))) {
                            if al_truthy(&(xal_tgen_links_p(nth(4, f), xal_tgen_mod_of(nth(1, f))))) {
                                xal_tgen_frees_p(nth(5, f))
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

/// The free-reference list: a proper list of published names.
pub fn xal_tgen_frees_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xal_tgen_name_p(head(xs))))) {
        xal_tgen_frees_p(tail(xs))
    } else {
        None
    }
}

/// Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
/// parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
pub fn xal_tgen_forms(metas: XalStrlist, acc: Vec<Val>) -> Vec<Val> {
    if metas.is_none() {
        acc
    } else {
        xal_tgen_forms(tail(metas), if al_truthy(&(string_eq_at(head(metas), 0, "(__xa_tgen_meta"))) {
            {
                let r = try_parse_lisp(head(metas));
                if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
                    cons(head(al_at(r, 1)), acc)
                } else {
                    acc
                }
            }
        } else {
            xal_xu_tgen_forms(head(metas), acc)
        })
    }
}

/// Adds every string of a list to a set unless `self` (the caller's own definitions) holds it.
pub fn xal_tgen_add_names(xs: Val, self_: XalStrset, acc: XalStrset) -> XalStrset {
    if (!pairp(xs)) {
        acc
    } else if self_.contains_key(head(xs)) {
        xal_tgen_add_names(tail(xs), self_, acc)
    } else {
        xal_tgen_add_names(tail(xs), self_, map_put(acc, head(xs), true))
    }
}

/// Adds the link-list names of one record to a set unless `self` holds them.
pub fn xal_tgen_add_links(ls: Val, self_: XalStrset, acc: XalStrset) -> XalStrset {
    if (!pairp(ls)) {
        acc
    } else if self_.contains_key(nth(0, head(ls))) {
        xal_tgen_add_links(tail(ls), self_, acc)
    } else {
        xal_tgen_add_links(tail(ls), self_, map_put(acc, nth(0, head(ls)), true))
    }
}

/// The candidate references the imported templates of a record list add to a caller: each record's free
/// references and linked functions, never a name the caller defines itself (a caller definition must not be
/// overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
pub fn xal_tgen_tokens(fs: Vec<Val>, self_: XalStrset, acc: XalStrset) -> XalStrset {
    if fs.is_none() {
        acc
    } else {
        xal_tgen_tokens(tail(fs), self_, xal_tgen_add_links(nth(4, head(fs)), self_, xal_tgen_add_names(nth(5, head(fs)), self_, acc)))
    }
}

/// Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape.
pub fn xal_tgen_ext_val(e: Val) -> Val {
    let ar = nth(1, e);
    let um = nth(2, e);
    let cm = nth(3, e);
    if (cm > 0) {
        cons(ar, cons(um, cm))
    } else if (um > 0) {
        cons(ar, um)
    } else {
        ar
    }
}

/// Map of the externs the link lists of a record list declare, `name -> extern value`.
pub fn xal_tgen_link_map(fs: Vec<Val>, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if fs.is_none() {
        acc
    } else {
        xal_tgen_link_map(tail(fs), xal_tgen_link_map_one(nth(4, head(fs)), acc))
    }
}

/// Adds one record's link-list entries to an extern map.
pub fn xal_tgen_link_map_one(ls: Val, acc: HashMap<String, Val>) -> HashMap<String, Val> {
    if (!pairp(ls)) {
        acc
    } else {
        xal_tgen_link_map_one(tail(ls), map_put(acc, nth(0, head(ls)), xal_tgen_ext_val(head(ls))))
    }
}

/// Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
/// pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
/// grows `toks`). Returns (vec mods sigs toks forms).
pub fn xal_tgen_extend(self_: i64, ictx: Vec<Val>, mods: Val, sigs: Val, toks: XalStrset, rounds: i64, own: XalStrset) -> Vec<Val> {
    let fs = xal_tgen_forms(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), None);
    let ntoks = xal_tgen_tokens(fs, own, toks);
    if (fs.is_none() || (ntoks.len() == toks.len()) || (rounds > 64)) {
        vec![mods, sigs, ntoks, fs]
    } else {
        let bin = xal_xif_names_bin(xal_sort_str_list(map_keys(ntoks)), None);
        let r = xal_xif_scan_cands(bin, 0, bin.len(), self_, ictx, mods, sigs);
        let seed = xal_xif_closure_seed(
            map_keys(al_at(r, 1)),
            al_at(ictx, 2),
            map_keys(al_at(r, 0)),
            al_at(ictx, 0),
            None
        );
        let m2 = xal_xif_meta_closure(seed, self_, ictx, al_at(r, 0));
        xal_tgen_extend(self_, ictx, m2, al_at(r, 1), ntoks, al_wrap((rounds + 1)), own)
    }
}

/// Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
/// names it both references and defines itself (public, `def-` and module members alike).
pub fn xal_tgen_bin_names(bin: String, pos: i64, n: i64, acc: Val) -> XalStrset {
    if (pos >= n) {
        acc
    } else {
        let (nm, np) = xal_read_str_at(bin, pos);
        xal_tgen_bin_names(bin, np, n, map_put(acc, nm, true))
    }
}

/// Adds the extern entries of a template link map that a unit's externs alist does not already carry.
pub fn xal_tgen_add_externs(exts: Vec<XalStranypair>, lm: HashMap<String, Val>) -> Vec<XalStranypair> {
    if (lm.len() == 0) {
        exts
    } else {
        let have = xal_tgen_ext_names(exts, HashMap::new());
        xal_tgen_add_externs_loop(map_keys(lm), lm, have, exts)
    }
}

/// The names of an externs alist.
pub fn xal_tgen_ext_names(exts: Vec<XalStranypair>, acc: XalStrset) -> XalStrset {
    if exts.is_none() {
        acc
    } else {
        xal_tgen_ext_names(tail(exts), map_put(acc, head(head(exts)), true))
    }
}

/// Appends every link-map entry whose name `have` lacks.
pub fn xal_tgen_add_externs_loop(ks: XalStrlist, lm: HashMap<String, Val>, have: XalStrset, acc: Vec<XalStranypair>) -> Vec<XalStranypair> {
    if ks.is_none() {
        acc
    } else {
        xal_tgen_add_externs_loop(tail(ks), lm, have, (if have.contains_key(head(ks)) { acc } else { cons(cons(head(ks), lm.get(head(ks))), acc) }))
    }
}

/// A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
/// or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
/// it identically from one published template and the manifest's single impl per `(trait, type)`.
pub fn xal_comdat_sym_p(sym_2: String) -> bool {
    if al_truthy(&(al_or(string_eq_at(sym_2, 0, "xfn:"), || string_eq_at(sym_2, 0, "xclo:")))) {
        (string_find(sym_2, "__xat_", 0) >= 0)
    } else {
        None
    }
}

/// Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key).
pub fn xal_dup_sym_fn(sym_2: String) -> String {
    string_downcase((&sym_2[(if al_truthy(&(string_eq_at(sym_2, 0, "xfn:"))) { 4 } else { 5 })..sym_2.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
}

/// Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it.
pub fn xal_comdat_agree_p(sym_2: String, a: Vec<Val>, b: Vec<Val>) -> bool {
    let fn_ = xal_dup_sym_fn(sym_2);
    if al_truthy(&(xal_t18c_comdat_bor_agree_p(fn_, a, b))) {
        (
            ((xal_unpack_u64_map(al_at(a, 18))).get(fn_) == (xal_unpack_u64_map(al_at(b, 18))).get(fn_)) &&
            ((xal_unpack_u64_map(al_at(a, 16))).get(fn_) == (xal_unpack_u64_map(al_at(b, 16))).get(fn_))
        )
    } else {
        None
    }
}

/// Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
/// for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
/// records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
/// a name no function can take, so every object format and cache path carries it unchanged.
pub fn xal_comdat_ident_p(sym_2: String, a: Vec<Val>, b: Vec<Val>) -> bool {
    let k = concat("__xat_gid:", xal_dup_sym_fn(sym_2));
    let ia = (xal_unpack_u64_map(al_at(a, 18))).get(k);
    let ib = (xal_unpack_u64_map(al_at(b, 18))).get(k);
    ((!ia.is_none()) && ((!ib.is_none()) && (ia == ib)))
}

/// Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far.
pub fn xal_dup_syms_bin(bin: String, pos: i64, n: i64, idx: i64, obj: Vec<Val>, owners: XalIntmap, objs: XalIdxvecmap) -> Vec<Val> {
    if (pos >= n) {
        vec![owners, None]
    } else {
        let slen = xal_read_u32_at(bin, al_wrap((pos + 4)));
        let s0 = al_wrap((pos + 8));
        let sym_2 = xal_read_slice_at(bin, s0, slen, "def sym");
        let prev = if (al_truthy(&(string_eq_at(sym_2, 0, "xfn:"))) || al_truthy(&(string_eq_at(sym_2, 0, "xclo:")))) {
            owners.get(sym_2)
        } else {
            None
        };
        if (prev.is_none() || (prev == idx)) {
            xal_dup_syms_bin(bin, al_wrap((s0 + slen)), n, idx, obj, if (al_truthy(&(string_eq_at(sym_2, 0, "xfn:"))) || al_truthy(&(string_eq_at(sym_2, 0, "xclo:")))) {
                map_put(owners, sym_2, idx)
            } else {
                owners
            }, objs)
        } else if (!al_truthy(&(xal_comdat_sym_p(sym_2)))) {
            vec![
                owners,
                concat("Link error: symbol ", sym_2, " is defined by both units ", al_at(objs.get(prev), 0), " and ", al_at(obj, 0))
            ]
        } else if (!(al_truthy(&(xal_comdat_agree_p(sym_2, objs.get(prev), obj))))) {
            vec![
                owners,
                concat("Link error: template instance ", sym_2, " has different capability or uniqueness exports in units ", al_at(objs.get(prev), 0), " and ", al_at(obj, 0))
            ]
        } else if (!(al_truthy(&(xal_comdat_ident_p(sym_2, objs.get(prev), obj))))) {
            vec![
                owners,
                concat("Link error: generated symbol ", sym_2, " differs between ", al_at(objs.get(prev), 0), " and ", al_at(obj, 0))
            ]
        } else {
            xal_dup_syms_bin(bin, al_wrap((s0 + slen)), n, idx, obj, owners, objs)
        }
    }
}

/// Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`).
pub fn xal_dup_syms_loop(iobjs: Vec<XalIdxobjpair>, owners: XalIntmap, objs: XalIdxvecmap) -> Val {
    if iobjs.is_none() {
        None
    } else {
        let idx = head(head(iobjs));
        let obj = tail(head(iobjs));
        if (al_truthy(&(al_at(obj, 2))) || (!(al_truthy(&(xal_obj_has_local_pfx(al_at(obj, 0))))))) {
            xal_dup_syms_loop(tail(iobjs), owners, objs)
        } else {
            let objs1 = map_put(objs, idx, obj);
            let r1 = xal_dup_syms_bin(al_at(obj, 7), 0, (al_at(obj, 7)).len(), idx, obj, owners, objs1);
            let r2 = if al_truthy(&(al_at(r1, 1))) {
                r1
            } else {
                xal_dup_syms_bin(al_at(obj, 15), 0, (al_at(obj, 15)).len(), idx, obj, al_at(r1, 0), objs1)
            };
            if al_truthy(&(al_at(r2, 1))) {
                al_at(r2, 1)
            } else {
                xal_dup_syms_loop(tail(iobjs), al_at(r2, 0), objs1)
            }
        }
    }
}

/// Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
/// exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
/// Returns an error string or nil.
pub fn xal_check_dup_syms(iobjs: Vec<XalIdxobjpair>) -> Val {
    xal_dup_syms_loop(iobjs, HashMap::new(), HashMap::new())
}

/// Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0.
pub fn xal_stub_cap_mask(stub: Val) -> i64 {
    let n = (if al_truthy(&(xal_xif_proper_list_p(stub))) { xal_list_len(stub) } else { 0 });
    let c = (if (n >= 5) { nth(al_wrap((n - 2)), stub) } else { None });
    if al_truthy(&(xal_tgen_bang_p(c))) {
        xal_cap_tok_mask(string_downcase(c.to_string()))
    } else if (pairp(c) && al_truthy(&(xal_tgen_cap_spec_p(c)))) {
        xal_stub_cap_list_mask(c, 0)
    } else {
        0
    }
}

/// Sum of the masks of a list of `!cap` symbols.
pub fn xal_stub_cap_list_mask(cs: Val, acc: i64) -> i64 {
    if cs.is_none() {
        acc
    } else {
        xal_stub_cap_list_mask(tail(cs), (acc | xal_cap_tok_mask(string_downcase(head(cs).to_string()))))
    }
}

/// Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
/// lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
/// the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
pub fn xal_xif_seed_impl_caps(names: XalStrlist, smap: XalVecmap, cmap: XalIntmap) -> XalIntmap {
    if names.is_none() {
        cmap
    } else {
        let nm = head(names);
        xal_xif_seed_impl_caps(tail(names), smap, if (al_truthy(&(string_eq_at(nm, 0, "__xat_impl_"))) && (!cmap.contains_key(nm))) {
            {
                let r = try_parse_lisp(al_at(smap.get(nm), 2));
                let st = (if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) { head(al_at(r, 1)) } else { None });
                let cm = (if st.is_none() { 0 } else { xal_stub_cap_mask(st) });
                if (cm > 0) {
                    map_put(cmap, nm, cm)
                } else {
                    cmap
                }
            }
        } else {
            cmap
        })
    }
}

/// Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
/// generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
/// time like a top-level `def`, but only the `def` reaches the source scan's override set.
pub fn xal_sig_stdlib_overrides(i: i64, n: i64, imap: XalIdxvecmap, std: XalIntmap, acc: XalStrset) -> XalStrset {
    if (i >= n) {
        acc
    } else {
        xal_sig_stdlib_overrides(al_wrap((i + 1)), n, imap, std, xal_sig_overrides_of(al_at(imap.get(i), 2), std, acc))
    }
}

/// One unit's signature loop of `xal-sig-stdlib-overrides`.
pub fn xal_sig_overrides_of(sigs: XalVeclist, std: XalIntmap, acc: XalStrset) -> XalStrset {
    if sigs.is_none() {
        acc
    } else {
        let low = string_downcase(al_at(head(sigs), 0));
        xal_sig_overrides_of(tail(sigs), std, (if std.contains_key(low) { map_put(acc, low, true) } else { acc }))
    }
}

/// Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
/// own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
/// so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
pub fn xal_sig_override_sigs(names: XalStrlist, smap: XalVecmap, ovr: XalStrset, sovr: XalStrset, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> Val {
    if names.is_none() {
        (gmap, umap, cmap)
    } else {
        let nm = head(names);
        let low = string_downcase(nm);
        if (ovr.contains_key(low) && (!sovr.contains_key(low))) {
            xal_sig_override_sigs(tail(names), smap, ovr, sovr, map_put(gmap, nm, al_at(smap.get(nm), 1)), (if umap.contains_key(nm) { map_del(umap, nm) } else { umap }), xal_t18c_del_bor((if cmap.contains_key(nm) { map_del(cmap, nm) } else { cmap }), nm))
        } else {
            xal_sig_override_sigs(tail(names), smap, ovr, sovr, gmap, umap, cmap)
        }
    }
}

/// Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`.
// local
fn xal_coff_u32be(v: i64) -> String {
    xal_bytes_of(vec![((v >> 24) & 255), ((v >> 16) & 255), ((v >> 8) & 255), (v & 255)])
}

/// Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table).
// local
fn xal_coff_x64_valid_p(bs: String) -> bool {
    let n = bs.len();
    if (n < 20) {
        None
    } else {
        let mach = xal_elf_u16le(bs, 0);
        let sym_off = xal_u32_le(bs, 8);
        let nsyms = xal_u32_le(bs, 12);
        (
            (mach == 34404) &&
            ((sym_off == 0) || ((sym_off >= 20) && (al_wrap((sym_off + al_wrap((nsyms * 18)))) <= n)))
        )
    }
}

/// Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`).
// local
fn xal_coff_sym_name(bs: String, pos: i64, strtab_off: i64, strtab_end: i64) -> String {
    if (xal_u32_le(bs, pos) == 0) {
        let rel = xal_u32_le(bs, al_wrap((pos + 4)));
        let soff = al_wrap((strtab_off + rel));
        if ((rel < 4) || (soff >= strtab_end)) {
            ""
        } else {
            let nul = bytes_find_byte_in(bs, soff, strtab_end, 0);
            (&bs[soff..(if (nul >= soff) { nul } else { strtab_end })] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    } else {
        let lim = al_wrap((pos + 8));
        let nul = bytes_find_byte_in(bs, pos, lim, 0);
        (&bs[pos..(if (nul >= pos) { nul } else { lim })] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
/// and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
// local
fn xal_coff_ext_syms_go(bs: String, sym_off: i64, nsyms: i64, strtab_off: i64, strtab_end: i64, idx: i64, seen_rel: HashMap<i64, bool>, seen_nm: XalStrset, rem: i64, acc: XalStrlist) -> XalStrlist {
    if ((idx >= nsyms) || (rem <= 0)) {
        reverse(acc)
    } else {
        let pos = al_wrap((sym_off + al_wrap((idx * 18))));
        let sec = xal_elf_u16le(bs, al_wrap((pos + 12)));
        let sclass = al_at(bs, al_wrap((pos + 16)));
        let naux = al_at(bs, al_wrap((pos + 17)));
        let next_idx = al_wrap((idx + al_wrap((1 + naux))));
        if ((sec > 0) && (sec < 32768) && (sclass == 2)) {
            if (xal_u32_le(bs, pos) == 0) {
                let rel = xal_u32_le(bs, al_wrap((pos + 4)));
                let soff = al_wrap((strtab_off + rel));
                if ((rel < 4) || (soff >= strtab_end) || seen_rel.contains_key(rel)) {
                    xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, rem, acc)
                } else {
                    let nul = bytes_find_byte_in(bs, soff, strtab_end, 0);
                    let s1 = (if (nul >= soff) { nul } else { strtab_end });
                    let slen = al_wrap((s1 - soff));
                    let seen_rel1 = map_put(seen_rel, rel, true);
                    if ((slen <= 0) || (slen > rem)) {
                        xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, seen_nm, (if (slen > rem) { 0 } else { rem }), acc)
                    } else {
                        let nm = (&bs[soff..s1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                        if seen_nm.contains_key(nm) {
                            xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, seen_nm, rem, acc)
                        } else {
                            xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, map_put(seen_nm, nm, true), al_wrap((rem - slen)), cons(nm, acc))
                        }
                    }
                }
            } else {
                let nm = xal_coff_sym_name(bs, pos, strtab_off, strtab_end);
                if ((nm.len() <= 0) || seen_nm.contains_key(nm) || (nm.len() > rem)) {
                    xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, (if (nm.len() > rem) { 0 } else { rem }), acc)
                } else {
                    xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, map_put(seen_nm, nm, true), al_wrap((rem - nm.len())), cons(nm, acc))
                }
            }
        } else {
            xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, rem, acc)
        }
    }
}

/// Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`.
// local
fn xal_coff_ext_syms_loop(bs: String, sym_off: i64, nsyms: i64, strtab_off: i64, strtab_end: i64, idx: i64, acc: XalStrlist) -> XalStrlist {
    xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, idx, HashMap::new(), HashMap::new(), al_wrap((al_wrap((bs.len() * 2)) + 65536)), acc)
}

/// Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers.
// local
fn xal_coff_sp_pad(s: String, w: i64, acc: XalStrlist) -> String {
    let n = s.len();
    if (n >= w) {
        (&s[0..w] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if (al_wrap((n + xal_list_len(acc))) == w) {
        concat(s, bytes_concat(acc))
    } else {
        xal_coff_sp_pad(s, w, cons(" ", acc))
    }
}

/// Format a 60-byte standard `ar` member header for COFF `.lib` archives.
// local
fn xal_coff_ar_hdr(name: String, sz: i64, mode: String) -> String {
    concat(xal_coff_sp_pad(name, 16, None), "0           ", "0     ", "0     ", xal_coff_sp_pad(mode, 8, None), xal_coff_sp_pad(sz.to_string(), 10, None), "`\n")
}

/// Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table.
// local
fn xal_coff_rep_off(off_b: String, cnt: i64, acc: XalStrlist) -> String {
    if (cnt <= 0) {
        bytes_concat(acc)
    } else {
        xal_coff_rep_off(off_b, al_wrap((cnt - 1)), cons(off_b, acc))
    }
}

/// Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table.
// local
fn xal_coff_nul_join(syms: XalStrlist, acc: XalStrlist) -> String {
    if syms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_coff_nul_join(tail(syms), cons(bytes_byte(0), cons(head(syms), acc)))
    }
}

/// Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`).
// local
fn xal_coff_lib_pack(member_name: String, obj_bytes: String) -> String {
    let n = obj_bytes.len();
    let sym_off = xal_u32_le(obj_bytes, 8);
    let nsyms = xal_u32_le(obj_bytes, 12);
    let strtab_off = al_wrap((sym_off + al_wrap((nsyms * 18))));
    let strtab_sz = (if (al_wrap((strtab_off + 4)) <= n) { xal_u32_le(obj_bytes, strtab_off) } else { 0 });
    let strtab_end = if (strtab_sz < 4) {
        strtab_off
    } else {
        {
            let e = al_wrap((strtab_off + strtab_sz));
            if (e < n) {
                e
            } else {
                n
            }
        }
    };
    let syms = if ((sym_off > 0) && (nsyms > 0)) {
        xal_coff_ext_syms_loop(obj_bytes, sym_off, nsyms, strtab_off, strtab_end, 0, None)
    } else {
        None
    };
    let cnt = xal_list_len(syms);
    let str_tbl = xal_coff_nul_join(syms, None);
    let toc_len = al_wrap((4 + al_wrap((al_wrap((cnt * 4)) + str_tbl.len()))));
    let toc_pad = (if ((toc_len & 1) == 1) { "\n" } else { "" });
    let mem_off = al_wrap((68 + al_wrap((toc_len + toc_pad.len()))));
    let toc_body = concat(xal_coff_u32be(cnt), xal_coff_rep_off(xal_coff_u32be(mem_off), cnt, None), str_tbl);
    let obj_pad = (if ((n & 1) == 1) { "\n" } else { "" });
    bytes_concat(
        vec![
            "!<arch>\n",
            xal_coff_ar_hdr("/", toc_len, "0"),
            toc_body,
            toc_pad,
            xal_coff_ar_hdr(concat(member_name, "/"), n, "100644"),
            obj_bytes,
            obj_pad
        ]
    )
}

/// Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets.
// local
fn xal_ext_obj_argv(comp_bin: String, target: String, tc_mode: String, in_flag: String, in_val: String, out_obj: String, cwd: String, dbg_srcs: XalStrlist) -> XalStrlist {
    let is_ios = ((target == "aarch64-apple-ios") || (target == "aarch64-apple-ios-sim"));
    let b0 = append(
        vec![comp_bin, "--call", "xa-compile-air-obj-cli", "--", "--target", target],
        if al_truthy(&(is_ios)) {
            vec!["--lib", "--out-obj", out_obj]
        } else {
            vec!["--out-obj", out_obj]
        }
    );
    let b1 = if al_truthy(&(xal_o2_mode_p(tc_mode))) {
        append(b0, vec!["-O2"])
    } else {
        append(b0, vec!["-O1"])
    };
    let b2 = (if (string_find(tc_mode, "strict", 0) >= 0) { append(b1, vec!["--strict-types"]) } else { (if (string_find(tc_mode, "notc", 0) >= 0) { append(b1, vec!["--no-typecheck"]) } else { b1 }) });
    let b3 = (if (string_find(tc_mode, "verify-ir", 0) >= 0) { append(b2, vec!["--verify-ir"]) } else { b2 });
    let b4 = if (string_find(tc_mode, "+fp-contract=fast", 0) >= 0) {
        append(b3, vec!["--fp-contract=fast"])
    } else {
        b3
    };
    let lse = (if al_truthy(&(is_ios)) { xal_a64_lse_dd_flag(tc_mode) } else { None });
    let dp = (if al_truthy(&(is_ios)) { xal_a64_dp_dd_flag(tc_mode) } else { None });
    let b5 = (if al_truthy(&(lse)) { append(b4, vec![lse]) } else { b4 });
    let b6 = (if al_truthy(&(dp)) { append(b5, vec![dp]) } else { b5 });
    let dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs);
    let b7 = (if al_truthy(&(dflags)) { append(b6, dflags) } else { b6 });
    append(b7, vec![in_flag, in_val])
}

/// Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
/// TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
// local
// !caps: (!io !fs !exec !try)
fn xal_ext_ensure_obj(target: String, topo_idxs: Vec<i64>, fvec: Vec<Val>, ord_hashes: XalStrlist, src_map: Val, compiler: Vec<Val>, tc_mode: String, cache_dir: String) -> Val {
    let is_win = (target == "x86_64-pc-windows-msvc");
    let comp_key = al_at(compiler, 1);
    let dbg_p = xal_dbg_mode_p(tc_mode);
    let cwd = (if al_truthy(&(dbg_p)) { xal_dbg_cwd() } else { "" });
    let abs_paths = if al_truthy(&(dbg_p)) {
        xal_dbg_abs_paths(cwd, xal_macho_idx_field(topo_idxs, fvec, 1, None), None)
    } else {
        None
    };
    let dbg_srcs = (if al_truthy(&(dbg_p)) { reverse(abs_paths) } else { None });
    let okey = if al_truthy(&(dbg_p)) {
        xal_hash16_multi(
            cons(
                "ext-obj-dbg-v1",
                cons(comp_key, cons(target, cons(tc_mode, cons(cwd, append(abs_paths, ord_hashes)))))
            )
        )
    } else {
        xal_hash16_multi(cons("ext-obj-v1", cons(comp_key, cons(target, cons(tc_mode, ord_hashes)))))
    };
    let pfx = (if al_truthy(&(is_win)) { "coff_" } else { "ios_" });
    let ext = (if al_truthy(&(is_win)) { ".obj" } else { ".o" });
    let dom = (if al_truthy(&(is_win)) { "COFF-OBJ-V1\n" } else { "IOS-OBJ-V1\n" });
    let obj_path = xal_path_join(cache_dir, concat(pfx, okey, ext));
    let sha_path = xal_path_join(cache_dir, concat(pfx, okey, ".sha256"));
    let c_obj = xal_read_input(obj_path);
    let c_sha = xal_read_input(sha_path);
    let valid_c = if stringp(c_obj) {
        if al_truthy(&(is_win)) {
            xal_coff_x64_valid_p(c_obj)
        } else {
            xal_macho_arm64_valid_p(c_obj)
        }
    } else {
        None
    };
    let hit_p = if al_truthy(&(valid_c)) {
        (stringp(c_sha) && (xal_sha256_hex(concat(dom, okey, "\n", c_obj)) == c_sha))
    } else {
        None
    };
    if al_truthy(&(hit_p)) {
        (obj_path, c_obj, true, None)
    } else {
        let snap0 = al_at(compiler, 0);
        let comp_bytes = al_vec_get_or(compiler, 7, None);
        let comp_bin = (if (stringp(snap0) && (snap0.len() > 0)) { snap0 } else { (if stringp(comp_bytes) { xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) } else { None }) });
        if comp_bin.is_none() {
            (None, None, None, concat("Cannot materialize private compiler snapshot for ", target, " build"))
        } else {
            let tmp_tag = sys_time_ns().to_string();
            let stage_dir = concat(obj_path, ".src.", tmp_tag);
            if (!al_truthy(&(sys_mkdir(stage_dir)))) {
                (None, None, None, concat("Cannot create private source staging directory: ", stage_dir))
            } else {
                let (staged_paths, serr) = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, 0, None);
                if al_truthy(&(serr)) {
                    xal_macho_unlink_list(staged_paths);
                    xal_rm_empty_stage(stage_dir);
                    (None, None, None, serr)
                } else {
                    let tmp_obj = concat(obj_path, ".tmp.", tmp_tag);
                    let single_p = (pairp(staged_paths) && tail(staged_paths).is_none());
                    let tmp_man = (if al_truthy(&(single_p)) { None } else { concat(obj_path, ".man.", tmp_tag) });
                    let _wm = if al_truthy(&(tmp_man)) {
                        bytes_write_file(bytes_concat(xal_macho_man_lines(staged_paths, None)), tmp_man, 384)
                    } else {
                        None
                    };
                    let argv = xal_ext_obj_argv(comp_bin, target, tc_mode, (if al_truthy(&(tmp_man)) { "--aln-manifest" } else { "--file" }), (if al_truthy(&(tmp_man)) { tmp_man } else { head(staged_paths) }), tmp_obj, cwd, dbg_srcs);
                    let ex = sys_exec(argv, "");
                    if al_truthy(&(tmp_man)) {
                        sys_unlink(tmp_man);
                    }
                    xal_macho_unlink_list(staged_paths);
                    xal_rm_empty_stage(stage_dir);
                    if (!(head(ex) == 0)) {
                        sys_unlink(tmp_obj);
                        (None, None, None, concat(target, " object compile failed: ", nth(2, ex), head(tail(ex))))
                    } else {
                        let bs = xal_read_input(tmp_obj);
                        if (!(stringp(bs) &&
                            al_truthy(&((if al_truthy(&(is_win)) { xal_coff_x64_valid_p(bs) } else { xal_macho_arm64_valid_p(bs) }))))) {
                            sys_unlink(tmp_obj);
                            (None, None, None, concat("Invalid object emitted for ", target))
                        } else {
                            let dig = xal_sha256_hex(concat(dom, okey, "\n", bs));
                            let tmp_sha = concat(sha_path, ".tmp.", tmp_tag);
                            let ch_ok = (head(sys_exec(vec!["/bin/chmod", "0600", tmp_obj], "")) == 0);
                            let pub_ok = if al_truthy(&(ch_ok)) {
                                if al_truthy(&(bytes_write_file(dig, tmp_sha, 384))) {
                                    (if al_truthy(&(sys_rename(tmp_obj, obj_path))) { sys_rename(tmp_sha, sha_path) } else { None })
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            if al_truthy(&(pub_ok)) {
                                (obj_path, bs, None, None)
                            } else {
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_obj)
                                    })
                                );
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_sha)
                                    })
                                );
                                (None, None, None, concat("Cannot publish cached object: ", obj_path))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries.
// local
fn xal_ext_link_plan_json(target: String, out_path: String, obj_path: String, parse_hits: i64, parse_misses: i64, obj_hit: bool, dbg_p: bool) -> String {
    let cmd = (if (target == "aarch64-apple-ios") { vec!["clang", "-arch", "arm64", "-mios-version-min=17.0", "-Wl,-dead_strip", out_path] } else { (if (target == "aarch64-apple-ios-sim") { vec!["clang", "-arch", "arm64", "-mios-simulator-version-min=17.0", "-Wl,-dead_strip", out_path] } else { (if al_truthy(&(dbg_p)) { vec![
        "lld-link",
        "/nologo",
        "/debug:dwarf",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
    ] } else { vec![
        "lld-link",
        "/nologo",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
    ] }) }) });
    bytes_concat(
        vec![
            "{\n",
            "  \"target\": ",
            xal_json_str(target),
            ",\n",
            "  \"archive\": ",
            xal_json_str(out_path),
            ",\n",
            "  \"object\": ",
            xal_json_str(obj_path),
            ",\n",
            "  \"link_cmd\": ",
            xal_macho_json_arr(cmd, None),
            ",\n",
            "  \"mod_parse_hits\": ",
            parse_hits.to_string(),
            ",\n",
            "  \"mod_parse_misses\": ",
            parse_misses.to_string(),
            ",\n",
            "  \"obj_hit\": ",
            (if al_truthy(&(obj_hit)) { "true" } else { "false" }),
            ",\n",
            "  \"debug\": ",
            (if al_truthy(&(dbg_p)) { "true" } else { "false" }),
            "\n",
            "}\n"
        ]
    )
}

/// Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
/// Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_ext_target_manifest(target: String, manifest_path: String, out_path: String, compiler: Vec<Val>, cache_dir: String, wb_pair: XalIntpair, t_tot0: i64) -> Val {
    let nw = (if (head(wb_pair) <= 0) { xal_default_workers() } else { head(wb_pair) });
    let comp_key = al_at(compiler, 1);
    let compiler_label = al_at(compiler, 2);
    let key_path = al_vec_get_or(compiler, 5, None);
    let staging_dir = al_vec_get_or(compiler, 6, None);
    let stage_info = al_vec_get_or(compiler, 8, None);
    let pre_upaths = al_vec_get_or(compiler, 9, None);
    let tc_mode = al_vec_get_or(compiler, 10, "");
    let acr_m = xal_acr_mode_of(tc_mode);
    let is_win = (target == "x86_64-pc-windows-msvc");
    let t_scan0 = sys_time_ns();
    if (!(acr_m == "")) {
        xal_fail_staged(
            stage_info,
            concat("--acr / --acr-coop is not supported on --target ", target, " in alien-link")
        )
    } else {
        let (user_paths, merr) = (if al_truthy(&(pre_upaths)) { (pre_upaths, None) } else { xal_read_manifest(manifest_path) });
        if al_truthy(&(merr)) {
            xal_fail_staged(stage_info, merr)
        } else {
            let plan_p = concat(out_path, (if al_truthy(&(is_win)) { ".win64-link.json" } else { ".ios-link.json" }));
            let plan_err = xal_macho_plan_safe_err(
                plan_p,
                cache_dir,
                key_path,
                staging_dir,
                compiler_label,
                manifest_path,
                user_paths
            );
            if al_truthy(&(plan_err)) {
                xal_fail_staged(stage_info, plan_err)
            } else {
                let (fstats, src_map, ferr) = xal_hash_all_sources_with_srcs(user_paths, nw);
                if al_truthy(&(ferr)) {
                    xal_fail_staged(stage_info, ferr)
                } else {
                    let fvec = apply(vec, fstats);
                    let n_user = fvec.len();
                    let (metas, mod_owner, parse_hits, parse_misses) = xal_macho_load_metas_loop(0, n_user, fvec, src_map, comp_key, cache_dir, None, HashMap::new(), 0, 0);
                    let scan_ns = al_wrap((sys_time_ns() - t_scan0));
                    let t_comp0 = sys_time_ns();
                    let topo_idxs = xal_macho_topo_all(0, n_user, metas, mod_owner, HashMap::new(), None);
                    let ord_hashes = xal_macho_idx_field(topo_idxs, fvec, 4, None);
                    let (obj_path, obj_bytes, obj_hit, oerr) = xal_ext_ensure_obj(target, topo_idxs, fvec, ord_hashes, src_map, compiler, tc_mode, cache_dir);
                    if al_truthy(&(oerr)) {
                        xal_fail_staged(stage_info, oerr)
                    } else {
                        let comp_ns = al_wrap((sys_time_ns() - t_comp0));
                        let t_lnk0 = sys_time_ns();
                        let ar_bytes = if al_truthy(&(is_win)) {
                            xal_coff_lib_pack("app.obj", obj_bytes)
                        } else {
                            xal_bsd_ar_pack("app.o", obj_bytes)
                        };
                        let plan_json = xal_ext_link_plan_json(target, out_path, obj_path, parse_hits, parse_misses, obj_hit, xal_dbg_mode_p(tc_mode));
                        let link_err = xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info);
                        if al_truthy(&(link_err)) {
                            xal_fail_staged(stage_info, link_err)
                        } else {
                            let lnk_ns = al_wrap((sys_time_ns() - t_lnk0));
                            let tot_ns = al_wrap((sys_time_ns() - t_tot0));
                            let out_bs = al_or(xal_read_input(out_path), || "");
                            let out_sz = out_bs.len();
                            xal_cleanup_stage_info(stage_info);
                            (vec![
                                out_path,
                                manifest_path,
                                compiler_label,
                                cache_dir,
                                n_user,
                                n_user,
                                None,
                                parse_hits,
                                parse_misses,
                                parse_hits,
                                parse_misses,
                                obj_hit,
                                None,
                                al_wrap(al_div(al_wrap((scan_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((comp_ns + 50000)), 100000)),
                                0,
                                al_wrap(al_div(al_wrap((lnk_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((tot_ns + 50000)), 100000)),
                                out_sz,
                                obj_bytes.len(),
                                0,
                                0,
                                0,
                                0,
                                0,
                                target,
                                plan_p
                            ], None)
                        }
                    }
                }
            }
        }
    }
}

/// True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag.
pub fn xal_dbg_mode_p(tc_mode: String) -> bool {
    (string_find(tc_mode, "+dbg", 0) >= 0)
}

/// Decode a hex-encoded byte string `s` from `i` to `n`.
// local
fn xal_dbg_hex_decode(s: String, i: i64, n: i64, acc: XalStrlist) -> String {
    if (al_wrap((i + 1)) >= n) {
        bytes_concat(reverse(acc))
    } else {
        let hi = xal_hex_nib(al_at(s, i));
        let lo = xal_hex_nib(al_at(s, al_wrap((i + 1))));
        if ((hi < 0) || (lo < 0)) {
            bytes_concat(reverse(acc))
        } else {
            xal_dbg_hex_decode(s, al_wrap((i + 2)), n, cons(bytes_byte((al_wrap((hi << 4)) | lo)), acc))
        }
    }
}

/// Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order.
// local
fn xal_dbg_extract_maps(tc_mode: String, pos: i64, acc: Vec<XalStrpair>) -> Vec<XalStrpair> {
    let hit = string_find(tc_mode, "+dmap:", pos);
    if (hit < 0) {
        reverse(acc)
    } else {
        let hs = al_wrap((hit + 6));
        let nxt = string_find(tc_mode, "+", hs);
        let he = (if (nxt < 0) { tc_mode.len() } else { nxt });
        let raw = xal_dbg_hex_decode((&tc_mode[hs..he] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, al_wrap((he - hs)), None);
        let eqp = string_find(raw, "=", 0);
        let acc2 = if (eqp > 0) {
            cons(
                cons(
                    (&raw[0..eqp] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    (&raw[al_wrap((eqp + 1))..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                ),
                acc
            )
        } else {
            acc
        };
        xal_dbg_extract_maps(tc_mode, he, acc2)
    }
}

/// Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls.
// local
fn xal_dbg_lisp_str_loop(s: String, i: i64, n: i64, acc: XalStrlist) -> String {
    if (i >= n) {
        concat("\"", bytes_concat(reverse(acc)), "\"")
    } else {
        let c = al_at(s, i);
        xal_dbg_lisp_str_loop(s, al_wrap((i + 1)), n, (if (c == 92) { cons("\\\\", acc) } else { (if (c == 34) { cons("\\\"", acc) } else { (if (c == 10) { cons("\\n", acc) } else { (if (c == 13) { cons("\\r", acc) } else { (if (c == 9) { cons("\\t", acc) } else { (if ((c < 32) || (c == 127)) { acc } else { cons(bytes_byte(c), acc) }) }) }) }) }) }))
    }
}

/// Format a list of strings as an Alien string list literal `("a" "b" ...)`.
// local
fn xal_dbg_lisp_slist(xs: XalStrlist, acc: XalStrlist) -> String {
    if xs.is_none() {
        concat("(", bytes_concat(reverse(acc)), ")")
    } else {
        xal_dbg_lisp_slist(tail(xs), cons(
            concat((if acc.is_none() { "" } else { " " }), xal_dbg_lisp_str_loop(head(xs), 0, head(xs).len(), None)),
            acc
        ))
    }
}

/// Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`.
// local
fn xal_dbg_lisp_plist(ps: Vec<XalStrpair>, acc: XalStrlist) -> String {
    if ps.is_none() {
        concat("(", bytes_concat(reverse(acc)), ")")
    } else {
        let p = head(ps);
        xal_dbg_lisp_plist(tail(ps), cons(
            concat((if acc.is_none() { "" } else { " " }), "(", xal_dbg_lisp_str_loop(head(p), 0, head(p).len(), None), " . ", xal_dbg_lisp_str_loop(tail(p), 0, tail(p).len(), None), ")"),
            acc
        ))
    }
}

/// Resolve the current working directory via `pwd`, falling back to `"/"`.
// local
// !caps: (!exec !try)
fn xal_dbg_cwd() -> String {
    let r = sys_exec(vec!["pwd"], "");
    let o = head(tail(r));
    if ((head(r) == 0) && (o.len() > 1)) {
        (&o[0..al_wrap((o.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        "/"
    }
}

/// Make relative paths absolute against `cwd` while preserving manifest order.
// local
fn xal_dbg_abs_paths(cwd: String, ps: XalStrlist, acc: XalStrlist) -> XalStrlist {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let ap = (if ((p.len() > 0) && (al_at(p, 0) == 47)) { p } else { xal_path_join(cwd, p) });
        xal_dbg_abs_paths(cwd, tail(ps), cons(ap, acc))
    }
}

/// Collect source hashes from `fvec` in manifest order `0..n-1`.
// local
fn xal_dbg_ordered_hashes(fvec: Vec<Val>, i: i64, n: i64, acc: XalStrlist) -> XalStrlist {
    if (i >= n) {
        reverse(acc)
    } else {
        xal_dbg_ordered_hashes(fvec, al_wrap((i + 1)), n, cons(al_at(al_at(fvec, i), 4), acc))
    }
}

/// True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`).
// local
fn xal_dbg_elf_valid_p(bs: Val) -> bool {
    (
        stringp(bs) &&
        (
            (bs.len() >= 64) &&
            (
                (al_at(bs, 0) == 127) &&
                ((al_at(bs, 1) == 69) && ((al_at(bs, 2) == 76) && (al_at(bs, 3) == 70)))
            )
        )
    )
}

/// Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`.
// local
fn xal_dbg_compile_argv(comp_bin: String, target: String, tc_mode: String, man_path: String, out_elf: String, dbg_spec: String) -> XalStrlist {
    let is_a64 = (target == "aarch64-linux");
    let o2 = xal_o2_mode_p(tc_mode);
    let acr = xal_acr_mode_of(tc_mode);
    let vir = xal_verify_ir_mode_p(tc_mode);
    let plus = string_find(tc_mode, "+", 0);
    let tcm = if (plus < 0) {
        tc_mode
    } else {
        (&tc_mode[0..plus] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    };
    let entry = (if (!(acr == "")) { (if al_truthy(&(is_a64)) { "xa-acr-compile-a64-elf-opts" } else { "xa-acr-compile-elf-opts" }) } else { (if al_truthy(&(vir)) { "xa-compile-air-elf-verified" } else { (if al_truthy(&(is_a64)) { "xa-compile-air-a64-elf-dbg" } else { "xa-compile-air-m4b-elf-dbg" }) }) });
    let args_s = (if (!(acr == "")) { concat("(", (if al_truthy(&(o2)) { "t " } else { "nil " }), (if (acr == "acr-coop") { "nil " } else { "t " }), "nil \"all\" nil ", dbg_spec, ")") } else { (if al_truthy(&(vir)) { concat("(\"all\" t nil t ", (if al_truthy(&(o2)) { "t " } else { "nil " }), "nil nil ", (if al_truthy(&(is_a64)) { "t " } else { "nil " }), dbg_spec, ")") } else { concat("(\"all\" t nil t ", (if al_truthy(&(o2)) { "t " } else { "nil " }), "nil nil ", dbg_spec, ")") }) });
    let b0 = vec![comp_bin, "--call", entry, "--aln-manifest", man_path, "--args", args_s, "--out-elf", out_elf];
    let b1 = (if (tcm == "strict") { append(b0, vec!["--strict-types"]) } else { (if (tcm == "notc") { append(b0, vec!["--no-typecheck"]) } else { b0 }) });
    let lse = (if al_truthy(&(is_a64)) { xal_a64_lse_dd_flag(tc_mode) } else { None });
    let dp = (if al_truthy(&(is_a64)) { xal_a64_dp_dd_flag(tc_mode) } else { None });
    let fpc = (string_find(tc_mode, "+fp-contract=fast", 0) >= 0);
    let extra = append(
        (if al_truthy(&(vir)) { vec!["--verify-ir"] } else { None }),
        append(
            (if al_truthy(&(fpc)) { vec!["--fp-contract=fast"] } else { None }),
            append(
                (if al_truthy(&(lse)) { vec![lse] } else { None }),
                (if al_truthy(&(dp)) { vec![dp] } else { None })
            )
        )
    );
    if al_truthy(&(extra)) {
        append(b1, cons("--", extra))
    } else {
        b1
    }
}

/// Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache.
// local
// !caps: (!fs-ro !try)
fn xal_dbg_hashes_match_p(ps: XalStrlist, hs: XalStrlist) -> bool {
    if ps.is_none() {
        hs.is_none()
    } else if hs.is_none() {
        None
    } else if (xal_read_matching_source(head(ps), head(hs))).is_none() {
        None
    } else {
        xal_dbg_hashes_match_p(tail(ps), tail(hs))
    }
}

/// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`.
// local
fn xal_dbg_patch_bss_size(bs: String, bss_size: i64) -> Option<String> {
    xal_dbg_patch_elf_bss_size(bs, bss_size)
}

/// Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification.
// local
// !caps: (!io !fs !exec !try)
fn xal_dbg_ensure_elf(target: String, abs_paths: XalStrlist, ord_hashes: XalStrlist, compiler: Vec<Val>, tc_mode: String, bss_size: i64, cache_dir: String, cwd: String) -> Val {
    let comp_key = al_at(compiler, 1);
    let dkey = xal_hash16_multi(
        cons(
            "elf-dbg-v2",
            cons(
                comp_key,
                cons(target, cons(tc_mode, cons(bss_size.to_string(), cons(cwd, append(abs_paths, ord_hashes)))))
            )
        )
    );
    let elf_path = xal_path_join(cache_dir, concat("elfdbg_", dkey, ".elf"));
    let sha_path = xal_path_join(cache_dir, concat("elfdbg_", dkey, ".sha256"));
    let c_elf = xal_read_input(elf_path);
    let c_sha = xal_read_input(sha_path);
    let hit_p = if al_truthy(&(xal_dbg_elf_valid_p(c_elf))) {
        (stringp(c_sha) && (xal_sha256_hex(concat("ELF-DBG-V2\n", dkey, "\n", c_elf)) == c_sha))
    } else {
        None
    };
    if al_truthy(&(hit_p)) {
        (c_elf, true, None)
    } else {
        let snap0 = al_at(compiler, 0);
        let comp_bytes = al_vec_get_or(compiler, 7, None);
        let comp_bin = (if (stringp(snap0) && (snap0.len() > 0)) { snap0 } else { (if stringp(comp_bytes) { xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) } else { None }) });
        if comp_bin.is_none() {
            (None, None, "Cannot materialize private compiler snapshot for -g ELF64 build")
        } else {
            let tag = sys_time_ns().to_string();
            let tmp_man = concat(elf_path, ".man.", tag);
            let tmp_elf = concat(elf_path, ".tmp.", tag);
            let tmp_sha = concat(sha_path, ".tmp.", tag);
            let pmaps = xal_dbg_extract_maps(tc_mode, 0, None);
            let dspec = concat("(", xal_dbg_lisp_str_loop(cwd, 0, cwd.len(), None), " ", xal_dbg_lisp_slist(reverse(abs_paths), None), " () ", xal_dbg_lisp_plist(pmaps, None), " nil)");
            let wm_ok = bytes_write_file(bytes_concat(xal_macho_man_lines(abs_paths, None)), tmp_man, 384);
            if (!al_truthy(&(wm_ok))) {
                xa_try(
                    (|| {
                        sys_unlink(tmp_man)
                    })
                );
                (None, None, "Cannot write temporary manifest for -g ELF64 build")
            } else {
                let ex = sys_exec(xal_dbg_compile_argv(comp_bin, target, tc_mode, tmp_man, tmp_elf, dspec), "");
                xa_try(
                    (|| {
                        sys_unlink(tmp_man)
                    })
                );
                if (!(head(ex) == 0)) {
                    xa_try(
                        (|| {
                            sys_unlink(tmp_elf)
                        })
                    );
                    (None, None, concat("-g ELF64 compile failed: ", nth(2, ex), head(tail(ex))))
                } else if (!(al_truthy(&(xal_dbg_hashes_match_p(abs_paths, ord_hashes))))) {
                    xa_try(
                        (|| {
                            sys_unlink(tmp_elf)
                        })
                    );
                    (None, None, "Source changed during -g ELF64 build")
                } else {
                    let bs0 = xal_read_input(tmp_elf);
                    if (!al_truthy(&(xal_dbg_elf_valid_p(bs0)))) {
                        xa_try(
                            (|| {
                                sys_unlink(tmp_elf)
                            })
                        );
                        (None, None, "Invalid ELF64 binary emitted for -g build")
                    } else {
                        let bs = xal_dbg_patch_bss_size(bs0, bss_size);
                        if bs.is_none() {
                            xa_try(
                                (|| {
                                    sys_unlink(tmp_elf)
                                })
                            );
                            (None, None, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64")
                        } else {
                            let wrote_p = (if (bss_size == 180224) { true } else { bytes_write_file(bs, tmp_elf, 384) });
                            let dig = xal_sha256_hex(concat("ELF-DBG-V2\n", dkey, "\n", bs));
                            let ch_ok = if al_truthy(&(wrote_p)) {
                                (head(sys_exec(vec!["/bin/chmod", "0600", tmp_elf], "")) == 0)
                            } else {
                                None
                            };
                            let pub_ok = if al_truthy(&(ch_ok)) {
                                if al_truthy(&(bytes_write_file(dig, tmp_sha, 384))) {
                                    (if al_truthy(&(sys_rename(tmp_elf, elf_path))) { sys_rename(tmp_sha, sha_path) } else { None })
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            if al_truthy(&(pub_ok)) {
                                (bs, None, None)
                            } else {
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_elf)
                                    })
                                );
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_sha)
                                    })
                                );
                                (None, None, concat("Cannot publish cached -g ELF64 binary: ", elf_path))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_linux_dbg_manifest(target: String, manifest_path: String, out_elf: String, compiler: Vec<Val>, cache_dir: String, wb_pair: XalIntpair, t_tot0: i64) -> Val {
    let nw = (if (head(wb_pair) <= 0) { xal_default_workers() } else { head(wb_pair) });
    let bss_size = tail(wb_pair);
    let compiler_label = al_at(compiler, 2);
    let key_path = al_vec_get_or(compiler, 5, None);
    let staging_dir = al_vec_get_or(compiler, 6, None);
    let stage_info = al_vec_get_or(compiler, 8, None);
    let pre_upaths = al_vec_get_or(compiler, 9, None);
    let tc_mode = al_vec_get_or(compiler, 10, "");
    let t_scan0 = sys_time_ns();
    let plan_path = xal_path_join(cache_dir, xal_plan_file_name_for(target));
    if (bss_size < 180224) {
        xal_fail_staged(
            stage_info,
            "--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)"
        )
    } else {
        xal_let_chain(
            xal_fail_staged(stage_info),
            (bind_ok(calias(cerr), xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)))(
                fail_if(calias),
                {
                    let (user_paths, merr) = (if al_truthy(&(pre_upaths)) { (pre_upaths, None) } else { xal_read_manifest(manifest_path) });
                    None
                },
                {
                    let (alias, alias_err) = if ((!al_truthy(&(merr))) && pre_upaths.is_none()) {
                    xal_output_input_alias(out_elf, cons(compiler_label, cons(manifest_path, user_paths)))
                } else {
                    (None, None)
                };
                    None
                },
                fail_if(merr),
                fail_if(alias_err),
                fail_when(alias, concat("XAO output aliases a build input: ", alias)),
                bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw))
            ),
            {
                let dup_err = xal_manifest_dup_err_with_srcs(user_paths, nw, src_map);
                if stringp(dup_err) {
                    xal_fail_staged(stage_info, dup_err)
                } else {
                    let fvec = apply(vec, fstats);
                    let n_user = fvec.len();
                    let cwd = xal_dbg_cwd();
                    let abs_paths = xal_dbg_abs_paths(cwd, user_paths, None);
                    let ord_hashes = xal_dbg_ordered_hashes(fvec, 0, n_user, None);
                    let scan_ns = al_wrap((sys_time_ns() - t_scan0));
                    let t_comp0 = sys_time_ns();
                    let (elf_bytes, hit_p, cerr2) = xal_dbg_ensure_elf(target, abs_paths, ord_hashes, compiler, tc_mode, bss_size, cache_dir, cwd);
                    if al_truthy(&(cerr2)) {
                        xal_fail_staged(stage_info, cerr2)
                    } else {
                        let comp_ns = al_wrap((sys_time_ns() - t_comp0));
                        let t_lnk0 = sys_time_ns();
                        if (!(al_truthy(&(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info))))) {
                            xal_fail_staged(stage_info, concat("Failed to publish -g ELF64 atomically to ", out_elf))
                        } else {
                            let lnk_ns = al_wrap((sys_time_ns() - t_lnk0));
                            let tot_ns = al_wrap((sys_time_ns() - t_tot0));
                            let hits = (if al_truthy(&(hit_p)) { 1 } else { 0 });
                            let misses = (if al_truthy(&(hit_p)) { 0 } else { 1 });
                            xal_cleanup_stage_info(stage_info);
                            (vec![
                                out_elf,
                                manifest_path,
                                compiler_label,
                                cache_dir,
                                n_user,
                                n_user,
                                true,
                                hits,
                                misses,
                                hits,
                                misses,
                                hit_p,
                                true,
                                al_wrap(al_div(al_wrap((scan_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((comp_ns + 50000)), 100000)),
                                0,
                                al_wrap(al_div(al_wrap((lnk_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((tot_ns + 50000)), 100000)),
                                elf_bytes.len(),
                                0,
                                0,
                                0,
                                0,
                                0,
                                0,
                                "linux-dbg-elf",
                                target
                            ], None)
                        }
                    }
                }
            }
        )
    }
}

