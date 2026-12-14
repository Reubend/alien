# [Alien pure view (python) | 139 fns, 0 structs | 34 effectful]
# effects: sys-exec=10, spawn=1
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input.
# local
def xal_parse_octal_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 55)):
            return xal_parse_octal_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc << 3)) + al_wrap((c - 48)))))
        else:
            return -1

# Parse a non-empty octal permission string to an integer, returning -1 if malformed.
# local
def xal_parse_octal(s: str) -> int:
    if (al_num_eq(al_len(s), 0) or (al_len(s) > 6)):
        return -1
    else:
        return xal_parse_octal_loop(s, 0, al_len(s), 0)

# Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts.
# local
# !caps: (!fs-ro !try)
def xal_read_proc_euid() -> Any:
    r = xa_try((lambda : read_file("/proc/self/status")))
    if (not (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))):
        return None
    else:
        txt = al_at(r, 1)
        n = al_len(txt)
        pos = string_find(txt, "\nUid:\t", 0)
        if (pos < 0):
            return None
        else:
            p0 = al_wrap((pos + 6))
            t1 = bytes_find_byte(txt, p0, 9)
            if ((t1 < 0) or (al_wrap((t1 + 1)) >= n)):
                return None
            else:
                p1 = al_wrap((t1 + 1))
                t2 = bytes_find_byte(txt, p1, 9)
                euid = (al_sub(txt, p1, t2) if (t2 > p1) else "")
                if ((al_len(euid) > 0) and al_truthy(xal_all_digits_slice(euid, 0, al_len(euid)))):
                    return euid
                else:
                    return None

# Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`.
# local
def xal_ancestors_list(p: str, acc: XalStrlist) -> XalStrlist:
    if al_equal(p, "/"):
        return reverse(cons("/", acc))
    else:
        sl = xal_rfind_byte(p, 47, al_wrap((al_len(p) - 1)))
        par = ("/" if (sl <= 0) else al_sub(p, 0, sl))
        return xal_ancestors_list(par, cons(p, acc))

# Join directory `dir` with each child entry name in `names`, returning reversed full paths.
# local
def xal_join_dir_entries(dir: str, names: XalStrlist, acc: XalStrlist) -> XalStrlist:
    if (names is None):
        return reverse(acc)
    else:
        return xal_join_dir_entries(dir, tail(names), cons(xal_path_join(dir, head(names)), acc))

# Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings.
# local
def xal_split_stat_lines(s: str, i: int, n: int, acc: XalStrlist) -> XalStrlist:
    if (i >= n):
        return reverse(acc)
    else:
        nl = bytes_find_byte(s, i, 10)
        end = (n if (nl < 0) else nl)
        return xal_split_stat_lines(s, (n if (nl < 0) else al_wrap((nl + 1))), n, cons(al_sub(s, i, end), acc))

# Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`.
# local
def xal_take_batch(xs: XalStrlist, k: int, acc: XalStrlist) -> tuple[XalStrlist, XalStrlist]:
    if ((xs is None) or (k <= 0)):
        return cons(reverse(acc), xs)
    else:
        return xal_take_batch(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks.
# local
# !caps: (!fs-ro !exec !try)
def xal_stat_linux_batched(paths: XalStrlist, acc_rev: XalStrlist) -> Any:
    if (paths is None):
        return reverse(acc_rev)
    else:
        sp = xal_take_batch(paths, 1000, None)
        batch = head(sp)
        ex = sys_exec(
            cons("/usr/bin/stat", cons("-c", cons("%u|%a|%h|%d:%i:%s:%y:%z:%f|%F", cons("--", batch)))),
            ""
        )
        if (not al_num_eq(head(ex), 0)):
            return None
        else:
            out = head(tail(ex))
            lines = xal_split_stat_lines(out, 0, al_len(out), None)
            if (not al_num_eq(xal_list_len(lines), xal_list_len(batch))):
                return None
            else:
                return xal_stat_linux_batched(tail(sp), xal_rev_append(lines, acc_rev))

# Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil.
# local
def xal_parse_pf_stat(ln: str) -> Any:
    n = al_len(ln)
    p1 = bytes_find_byte(ln, 0, 124)
    p2 = (bytes_find_byte(ln, al_wrap((p1 + 1)), 124) if (p1 > 0) else -1)
    p3 = (bytes_find_byte(ln, al_wrap((p2 + 1)), 124) if (p2 > p1) else -1)
    p4 = (bytes_find_byte(ln, al_wrap((p3 + 1)), 124) if (p3 > p2) else -1)
    if ((p4 < 0) or (al_wrap((p4 + 1)) >= n)):
        return None
    else:
        ms = al_sub(ln, al_wrap((p1 + 1)), p2)
        mo = xal_parse_octal(ms)
        if (mo < 0):
            return None
        else:
            return [
                al_sub(ln, 0, p1),
                ms,
                mo,
                al_sub(ln, al_wrap((p2 + 1)), p3),
                al_sub(ln, al_wrap((p3 + 1)), p4),
                al_sub(ln, al_wrap((p4 + 1)), n)
            ]

# True when stat `%F` describes a regular file (empty or non-empty).
# local
def xal_pf_reg_ftype_p(ft: str) -> bool:
    return (al_equal(ft, "regular file") or al_equal(ft, "regular empty file"))

# Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe).
# local
def xal_pf_check_ancs(lines: XalStrlist, cnt: int, me: str, bad_sym: str) -> tuple[str, XalStrlist]:
    if (cnt <= 0):
        return cons(sym("ok"), lines)
    elif (lines is None):
        return cons(sym("fallback"), None)
    else:
        rec = xal_parse_pf_stat(head(lines))
        if (rec is None):
            return cons(sym("fallback"), None)
        elif ((not al_equal(al_at(rec, 5), "directory")) or
            ((not al_equal(al_at(rec, 0), me)) and (not al_equal(al_at(rec, 0), "0")))):
            return cons(bad_sym, None)
        elif (al_num_eq((al_at(rec, 2) & 18), 0) or (not al_num_eq((al_at(rec, 2) & 512), 0))):
            return xal_pf_check_ancs(tail(lines), al_wrap((cnt - 1)), me, bad_sym)
        else:
            return cons(sym("fallback"), None)

# Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1).
# local
def xal_pf_check_entries(lines: XalStrlist, me: str) -> str:
    if (lines is None):
        return sym("ok")
    else:
        rec = xal_parse_pf_stat(head(lines))
        if (rec is None):
            return sym("fallback")
        elif (al_equal(al_at(rec, 0), me) and
            al_num_eq((al_at(rec, 2) & 18), 0) and
            al_equal(al_at(rec, 3), "1") and
            al_truthy(xal_pf_reg_ftype_p(al_at(rec, 5)))):
            return xal_pf_check_entries(tail(lines), me)
        else:
            return sym("bad-cache")

# Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`.
# local
# !caps: (!fs-ro !exec !try)
def xal_preflight_linux_verify(cdir_r: str, kf_r: str, od_r: str, me: str, has_c: bool, nc: int, nk: int, no: int, lines: XalStrlist):
    r_cd = xal_parse_pf_stat(nth(0, lines))
    r_kd = xal_parse_pf_stat(nth(1, lines))
    r_kf = xal_parse_pf_stat(nth(2, lines))
    r_od = xal_parse_pf_stat(nth(3, lines))
    rem0 = tail(tail(tail(tail(lines))))
    r_cp = (xal_parse_pf_stat(head(rem0)) if al_truthy(has_c) else None)
    rem1 = (tail(rem0) if al_truthy(has_c) else rem0)
    if ((r_cd is None) or (r_kd is None) or (r_kf is None) or (r_od is None)):
        return (sym("fallback"), None, None, None, None, None)
    elif (not (al_equal(al_at(r_cd, 5), "directory") and
        al_equal(al_at(r_cd, 0), me) and
        (al_equal(al_at(r_cd, 1), "700") or al_equal(al_at(r_cd, 1), "2700")))):
        return (sym("bad-cache"), None, None, None, None, None)
    elif (not (al_equal(al_at(r_kd, 5), "directory") and
        al_equal(al_at(r_kd, 0), me) and
        al_num_eq((al_at(r_kd, 2) & 18), 0))):
        return (sym("bad-key"), None, None, None, None, None)
    elif (not (al_equal(al_at(r_kf, 0), me) and
        al_num_eq((al_at(r_kf, 2) & 63), 0) and
        al_equal(al_at(r_kf, 3), "1") and
        al_truthy(xal_pf_reg_ftype_p(al_at(r_kf, 5))))):
        return (sym("bad-key"), None, None, None, None, None)
    elif (not al_equal(al_at(r_od, 5), "directory")):
        return (sym("bad-out"), None, None, None, None, None)
    else:
        ac = xal_pf_check_ancs(rem1, nc, me, sym("bad-cache"))
        ak = (xal_pf_check_ancs(tail(ac), nk, me, sym("bad-key")) if al_eq(head(ac), sym("ok")) else ac)
        ao = (xal_pf_check_ancs(tail(ak), no, me, sym("bad-out")) if al_eq(head(ak), sym("ok")) else ak)
        ae = (xal_pf_check_entries(tail(ao), me) if al_eq(head(ao), sym("ok")) else head(ao))
        if (not al_eq(ae, sym("ok"))):
            return (ae, None, None, None, None, None)
        else:
            raw_sec = xal_read_input(kf_r)
            sec = (xal_trim_trail_lf(raw_sec, al_len(raw_sec)) if al_truthy(raw_sec) else None)
            comp_sfp = (
                al_at(r_cp, 4)
                if (al_truthy(r_cp) and al_truthy(xal_pf_reg_ftype_p(al_at(r_cp, 5))))
                else None
            )
            if ((sec is None) or (al_len(sec) < 32)):
                return (sym("bad-key"), None, None, None, None, None)
            elif (al_equal(al_at(r_od, 0), me) and al_num_eq((al_at(r_od, 2) & 18), 0)):
                return (sym("ok"), cdir_r, kf_r, sec, [sym("priv"), od_r, ""], comp_sfp)
            else:
                mk = sys_exec(["/usr/bin/mktemp", "-d", "--", (od_r + "/.alien-xao.XXXXXXXX")], "")
                if (al_num_eq(head(mk), 0) and (al_len(head(tail(mk))) > 1)):
                    return (sym("ok"), cdir_r, kf_r, sec, [sym("stage"), xal_trim_trail_lf(head(tail(mk)), al_len(head(tail(mk))))], comp_sfp)
                else:
                    return (sym("bad-out"), None, None, None, None, None)

# Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid.
# local
def xal_hex_popcnt(c: int) -> int:
    v = (al_wrap((c - 48)) if ((c >= 48) and (c <= 57)) else (al_wrap((c - 87)) if ((c >= 97) and (c <= 102)) else (al_wrap((c - 55)) if ((c >= 65) and (c <= 70)) else -1)))
    if (v < 0):
        return -1
    else:
        return al_wrap((al_wrap(((v & 1) + ((v >> 1) & 1))) + al_wrap((((v >> 2) & 1) + ((v >> 3) & 1)))))

# Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters.
# local
def xal_count_cpus_mask(txt: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        c = al_at(txt, i)
        if (al_num_eq(c, 10) or al_num_eq(c, 13)):
            return acc
        elif (al_num_eq(c, 44) or al_num_eq(c, 9) or al_num_eq(c, 32)):
            return xal_count_cpus_mask(txt, al_wrap((i + 1)), n, acc)
        else:
            pc = xal_hex_popcnt(c)
            if (pc < 0):
                return 0
            else:
                return xal_count_cpus_mask(txt, al_wrap((i + 1)), n, al_wrap((acc + pc)))

# True when ASCII byte `c` is space, tab, LF, or CR.
# local
def xal_cg_ws_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 32)) or
        (al_bool(al_num_eq(c, 9)) or (al_bool(al_num_eq(c, 10)) or al_bool(al_num_eq(c, 13))))
    )

# Advance `i` past ASCII spaces and tabs in `txt[i..n)`.
# local
def xal_cg_skip_hws(txt: str, i: int, n: int) -> int:
    if ((i < n) and (al_num_eq(al_at(txt, i), 32) or al_num_eq(al_at(txt, i), 9))):
        return xal_cg_skip_hws(txt, al_wrap((i + 1)), n)
    else:
        return i

# Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`.
# local
def xal_cg_skip_ws(txt: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xal_cg_ws_p(al_at(txt, i)))):
        return xal_cg_skip_ws(txt, al_wrap((i + 1)), n)
    else:
        return i

# True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens).
# local
def xal_cg_trailing_ws_p(txt: str, i: int, n: int) -> bool:
    return al_bool((xal_cg_skip_ws(txt, i, n) >= n))

# Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
# Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
def xal_parse_u60_tok(txt: str, i: int, n: int, acc: int, seen: bool, ov: bool) -> tuple[int, int]:
    if (i >= n):
        return cons(((-2 if al_truthy(ov) else acc) if al_truthy(seen) else -1), i)
    else:
        c = al_at(txt, i)
        if ((c >= 48) and (c <= 57)):
            if (al_truthy(ov) or (acc > 10000000000000000)):
                return xal_parse_u60_tok(txt, al_wrap((i + 1)), n, acc, True, True)
            else:
                return xal_parse_u60_tok(txt, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), True, None)
        elif al_truthy(xal_cg_ws_p(c)):
            return cons(((-2 if al_truthy(ov) else acc) if al_truthy(seen) else -1), i)
        else:
            return cons(-1, i)

# Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
# `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
def xal_parse_cg_mem_bytes(txt: str) -> int:
    n = al_len(txt)
    i0 = xal_cg_skip_ws(txt, 0, n)
    if (i0 >= n):
        return -1
    else:
        pr = xal_parse_u60_tok(txt, i0, n, 0, None, None)
        v = head(pr)
        if ((not al_num_eq(v, -1)) and al_truthy(xal_cg_trailing_ws_p(txt, tail(pr), n))):
            return v
        else:
            return -1

# Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
# Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
def xal_parse_cg2_cpu_max(txt: str) -> int:
    n = al_len(txt)
    i0 = xal_cg_skip_ws(txt, 0, n)
    if (i0 >= n):
        return -1
    elif ((al_wrap((i0 + 3)) <= n) and
        al_truthy(string_eq_at(txt, i0, "max")) and
        (al_num_eq(al_wrap((i0 + 3)), n) or al_truthy(xal_cg_ws_p(al_at(txt, al_wrap((i0 + 3))))))):
        return -1
    else:
        qr = xal_parse_u60_tok(txt, i0, n, 0, None, None)
        qv = head(qr)
        i1 = tail(qr)
        i2 = xal_cg_skip_hws(txt, i1, n)
        if (al_num_eq(qv, -1) or al_num_eq(i2, i1) or (i2 >= n)):
            return -1
        else:
            pr = xal_parse_u60_tok(txt, i2, n, 0, None, None)
            pv = head(pr)
            if ((pv <= 0) or (not al_truthy(xal_cg_trailing_ws_p(txt, tail(pr), n)))):
                return -1
            elif al_num_eq(qv, -2):
                return -1
            else:
                cpus = al_wrap((qv // pv))
                if (cpus < 1):
                    return 1
                else:
                    return cpus

# Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
# Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
def xal_parse_cg1_cpu_quota(qtxt: str, ptxt: str) -> int:
    qn = al_len(qtxt)
    qi = xal_cg_skip_ws(qtxt, 0, qn)
    pn = al_len(ptxt)
    pi = xal_cg_skip_ws(ptxt, 0, pn)
    if ((qi >= qn) or (pi >= pn)):
        return -1
    elif al_num_eq(al_at(qtxt, qi), 45):
        return -1
    else:
        qr = xal_parse_u60_tok(qtxt, qi, qn, 0, None, None)
        qv = head(qr)
        pr = xal_parse_u60_tok(ptxt, pi, pn, 0, None, None)
        pv = head(pr)
        if (al_num_eq(qv, -1) or
            al_num_eq(qv, -2) or
            (not al_truthy(xal_cg_trailing_ws_p(qtxt, tail(qr), qn)))):
            return -1
        elif ((pv <= 0) or (not al_truthy(xal_cg_trailing_ws_p(ptxt, tail(pr), pn)))):
            return -1
        else:
            cpus = al_wrap((qv // pv))
            if (cpus < 1):
                return 1
            else:
                return cpus

# Trim trailing CR and `/` bytes from a cgroup relative path slice.
# local
def xal_cg_trim_end(s: str, e: int) -> int:
    if ((e > 0) and
        (al_num_eq(al_at(s, al_wrap((e - 1))), 13) or al_num_eq(al_at(s, al_wrap((e - 1))), 47))):
        return xal_cg_trim_end(s, al_wrap((e - 1)))
    else:
        return e

# Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL.
def xal_cg_sanitize_path(raw: str) -> str | None:
    e = xal_cg_trim_end(raw, al_len(raw))
    p = al_sub(raw, 0, e)
    if al_num_eq(e, 0):
        return ""
    elif (not al_num_eq(al_at(p, 0), 47)):
        return None
    elif (bytes_find_byte(p, 0, 0) >= 0):
        return None
    elif (al_equal(p, "/..") or
        (string_find(p, "/../", 0) >= 0) or
        ((e >= 3) and al_truthy(string_eq_at(p, al_wrap((e - 3)), "/..")))):
        return None
    else:
        return p

# True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`.
# local
def xal_cg_ctrl_has_p(ctrls: str, i: int, n: int, want: str) -> bool:
    if (i >= n):
        return None
    else:
        cm = bytes_find_byte(ctrls, i, 44)
        end = (n if (cm < 0) else cm)
        if (al_num_eq(al_wrap((end - i)), al_len(want)) and al_truthy(string_eq_at(ctrls, i, want))):
            return True
        elif (cm < 0):
            return None
        else:
            return xal_cg_ctrl_has_p(ctrls, al_wrap((cm + 1)), n, want)

# Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid.
def xal_cg_find_v2_path(txt: str) -> str | None:
    pos = (
        0
        if al_truthy(string_eq_at(txt, 0, "0::"))
        else (lambda p: (-1 if (p < 0) else al_wrap((p + 1))))(string_find(txt, "\n0::", 0))
    )
    if (pos < 0):
        return None
    else:
        st = al_wrap((pos + 3))
        nl = bytes_find_byte(txt, st, 10)
        return xal_cg_sanitize_path(al_sub(txt, st, (al_len(txt) if (nl < 0) else nl)))

# Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil.
def xal_cg_find_v1_path_loop(txt: str, i: int, n: int, ctrl: str) -> str | None:
    if (i >= n):
        return None
    else:
        nl = bytes_find_byte(txt, i, 10)
        le = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else al_wrap((nl + 1)))
        c1 = bytes_find_byte(txt, i, 58)
        c2 = (bytes_find_byte(txt, al_wrap((c1 + 1)), 58) if ((c1 > i) and (c1 < le)) else -1)
        if ((c2 > c1) and
            (c2 < le) and
            (not (al_num_eq(al_wrap((c1 - i)), 1) and al_num_eq(al_at(txt, i), 48))) and
            al_truthy(xal_cg_ctrl_has_p(txt, al_wrap((c1 + 1)), c2, ctrl))):
            return xal_cg_sanitize_path(al_sub(txt, al_wrap((c2 + 1)), le))
        else:
            return xal_cg_find_v1_path_loop(txt, nxt, n, ctrl)

# Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent.
def xal_cg_find_v1_path(txt: str, ctrl: str) -> str | None:
    return xal_cg_find_v1_path_loop(txt, 0, al_len(txt), ctrl)

# Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text.
# local
# !caps: (!fs-ro !try)
def xal_cg_read_mem_limit(path: str) -> int:
    r = xa_try((lambda : read_file(path)))
    if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))):
        v = xal_parse_cg_mem_bytes(al_at(r, 1))
        if (v >= 0):
            return v
        else:
            return -1
    else:
        return -1

# Drop the last `/` component of cgroup path `cg`, reaching "" at the root.
# local
def xal_cg_parent(cg: str) -> str:
    sl = xal_xif_last_slash(cg, 0, al_len(cg), -1)
    if (sl <= 0):
        return ""
    else:
        return al_sub(cg, 0, sl)

# Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`.
# local
# !caps: (!fs-ro !try)
def xal_cg_mem_walk(base: str, cg: str, fname: str, best: int) -> int:
    v = xal_cg_read_mem_limit((base + cg + "/" + fname))
    nb = (v if ((v >= 0) and ((best < 0) or (v < best))) else best)
    if al_equal(cg, ""):
        return nb
    else:
        return xal_cg_mem_walk(base, xal_cg_parent(cg), fname, nb)

# Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`.
# local
# !caps: (!fs-ro !try)
def xal_cg2_cpu_walk(cg: str, best: int) -> int:
    r = xa_try((lambda : read_file(("/sys/fs/cgroup" + cg + "/cpu.max"))))
    v = (
        xal_parse_cg2_cpu_max(al_at(r, 1))
        if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))
        else -1
    )
    nb = (v if ((v >= 1) and ((best < 1) or (v < best))) else best)
    if al_equal(cg, ""):
        return nb
    else:
        return xal_cg2_cpu_walk(xal_cg_parent(cg), nb)

# Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`.
# local
# !caps: (!fs-ro !try)
def xal_cg1_cpu_walk(base: str, cg: str, best: int) -> int:
    rq = xa_try((lambda : read_file((base + cg + "/cpu.cfs_quota_us"))))
    rp = (
        xa_try((lambda : read_file((base + cg + "/cpu.cfs_period_us"))))
        if (al_eq(al_at(rq, 0), sym("ok")) and stringp(al_at(rq, 1)))
        else [sym("err"), ""]
    )
    v = (
        xal_parse_cg1_cpu_quota(al_at(rq, 1), al_at(rp, 1))
        if (al_eq(al_at(rq, 0), sym("ok")) and
            stringp(al_at(rq, 1)) and
            al_eq(al_at(rp, 0), sym("ok")) and
            stringp(al_at(rp, 1)))
        else -1
    )
    nb = (v if ((v >= 1) and ((best < 1) or (v < best))) else best)
    if al_equal(cg, ""):
        return nb
    else:
        return xal_cg1_cpu_walk(base, xal_cg_parent(cg), nb)

# Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`.
# local
# !caps: (!fs-ro !try)
def xal_cg_limits() -> tuple[int, int]:
    r = xa_try((lambda : read_file("/proc/self/cgroup")))
    if (not (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))):
        return cons(-1, -1)
    else:
        txt = al_at(r, 1)
        v2 = xal_cg_find_v2_path(txt)
        m2 = (-1 if (v2 is None) else xal_cg_mem_walk("/sys/fs/cgroup", v2, "memory.max", -1))
        c2 = (-1 if (v2 is None) else xal_cg2_cpu_walk(v2, -1))
        m1 = (
            m2
            if (m2 >= 0)
            else (
                lambda mp:
                    (
                        -1
                        if (mp is None)
                        else xal_cg_mem_walk("/sys/fs/cgroup/memory", mp, "memory.limit_in_bytes", -1)
                    )
            )(xal_cg_find_v1_path(txt, "memory"))
        )
        c1 = (
            c2
            if (c2 >= 1)
            else (
                lambda cp:
                    (
                        -1
                        if (cp is None)
                        else (
                            lambda q0:
                                (q0 if (q0 >= 1) else xal_cg1_cpu_walk("/sys/fs/cgroup/cpu,cpuacct", cp, -1))
                        )(xal_cg1_cpu_walk("/sys/fs/cgroup/cpu", cp, -1))
                    )
            )(xal_cg_find_v1_path(txt, "cpu"))
        )
        return cons((-1 if (m1 < 0) else al_wrap((m1 // 1024))), c1)

# Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`.
# local
def xal_find_line_val_pos(txt: str, key: str) -> int:
    if al_truthy(string_eq_at(txt, 0, key)):
        return al_len(key)
    else:
        p = string_find(txt, ("\n" + key), 0)
        if (p < 0):
            return -1
        else:
            return al_wrap((al_wrap((p + 1)) + al_len(key)))

# Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
# cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
def xal_compute_default_workers(ncpu: int, avail_kb: int, cg_mem_kb: int, cg_cpu: int) -> int:
    eff_mem = ((
        cg_mem_kb
        if (al_num_eq(avail_kb, -1) or al_num_eq(avail_kb, -2) or (cg_mem_kb < avail_kb))
        else avail_kb
    ) if (cg_mem_kb >= 0) else avail_kb)
    cap = (12 if (al_num_eq(eff_mem, -2) or (eff_mem >= 16777216)) else 4)
    base_cpu = (4 if (ncpu <= 0) else ncpu)
    eff_cpu = (cg_cpu if ((cg_cpu >= 1) and (cg_cpu < base_cpu)) else base_cpu)
    res = (cap if (eff_cpu > cap) else eff_cpu)
    if (res < 1):
        return 1
    else:
        return res

# Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
# and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
# !caps: (!fs-ro !try)
def xal_default_workers() -> int:
    rs = xa_try((lambda : read_file("/proc/self/status")))
    ncpu = (
        (
            lambda txt:
                (
                    lambda pos:
                        (0 if (pos < 0) else xal_count_cpus_mask(txt, pos, al_len(txt), 0))
                )(xal_find_line_val_pos(txt, "Cpus_allowed:"))
        )(al_at(rs, 1))
        if (al_eq(al_at(rs, 0), sym("ok")) and stringp(al_at(rs, 1)))
        else 0
    )
    rm = xa_try((lambda : read_file("/proc/meminfo")))
    avail = (
        (
            lambda txt:
                (
                    lambda pos:
                        (
                            -1
                            if (pos < 0)
                            else (
                                lambda st:
                                    head(xal_parse_u60_tok(txt, st, al_len(txt), 0, None, None))
                            )(xal_cg_skip_hws(txt, pos, al_len(txt)))
                        )
                )(xal_find_line_val_pos(txt, "MemAvailable:"))
        )(al_at(rm, 1))
        if (al_eq(al_at(rm, 0), sym("ok")) and stringp(al_at(rm, 1)))
        else -1
    )
    cg = xal_cg_limits()
    return xal_compute_default_workers(ncpu, avail, head(cg), tail(cg))

# Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly.
# local
def xal_dedup_paths(xs: XalStrlist, seen: XalStrset, acc: XalStrlist) -> XalStrlist:
    if (xs is None):
        return reverse(acc)
    else:
        p = head(xs)
        if (p in seen):
            return xal_dedup_paths(tail(xs), seen, acc)
        else:
            return xal_dedup_paths(tail(xs), map_put(seen, p, True), cons(p, acc))

# Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map.
# local
def xal_zip_stat_map(ps: XalStrlist, ls: XalStrlist, acc: dict[str, str]) -> dict[str, str]:
    if ((ps is None) or (ls is None)):
        return acc
    else:
        return xal_zip_stat_map(tail(ps), tail(ls), map_put(acc, head(ps), head(ls)))

# Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails).
# local
def xal_expand_stat_lines(ps: XalStrlist, smap: dict[str, str], acc: XalStrlist) -> Any:
    if (ps is None):
        return reverse(acc)
    else:
        ln = smap.get(head(ps))
        if (ln is None):
            return None
        else:
            return xal_expand_stat_lines(tail(ps), smap, cons(ln, acc))

# Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
# Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
# local
# !caps: (!fs-ro !exec !try)
def xal_preflight_linux_fast(cdir_clean: str, cdir_r: str, raw_kd: str, kdir_r: str, kf_r: str, od_r: str, comp_r: Any, me: str):
    rd = xa_try((lambda : sys_readdir(cdir_r)))
    bad_pfx = (
        (
            al_bool((not al_equal(cdir_r, cdir_clean))) and
            al_bool((not (xal_path_symlink_hit(cdir_r) is None)))
        ) or
        (
            al_bool((not (xal_path_symlink_hit(raw_kd) is None))) or
            (
                al_bool((not al_equal(kdir_r, raw_kd))) and
                al_bool((not (xal_path_symlink_hit(kdir_r) is None)))
            )
        )
    )
    if (al_truthy(bad_pfx) or (not al_eq(al_at(rd, 0), sym("ok")))):
        return (sym("fallback"), None, None, None, None, None)
    else:
        ents = al_at(rd, 1)
        need_tmp, need_old = xal_scan_reap_needs_loop(ents, None, None)
        if (al_truthy(need_tmp) or al_truthy(need_old)):
            return (sym("fallback"), None, None, None, None, None)
        else:
            anc_c = xal_ancestors_list(cdir_r, None)
            anc_k = xal_ancestors_list(kdir_r, None)
            anc_o = xal_ancestors_list(od_r, None)
            epaths = xal_join_dir_entries(cdir_r, ents, None)
            has_c = (stringp(comp_r) and al_bool((al_len(comp_r) > 0)))
            core = ([cdir_r, kdir_r, kf_r, od_r, comp_r] if al_truthy(has_c) else [cdir_r, kdir_r, kf_r, od_r])
            all_p = append(core, append(anc_c, append(anc_k, append(anc_o, epaths))))
            uniq_p = xal_dedup_paths(all_p, {}, None)
            ulines = xal_stat_linux_batched(uniq_p, None)
            lines = (
                None
                if (ulines is None)
                else xal_expand_stat_lines(all_p, xal_zip_stat_map(uniq_p, ulines, {}), None)
            )
            if (lines is None):
                return (sym("fallback"), None, None, None, None, None)
            else:
                return xal_preflight_linux_verify(cdir_r, kf_r, od_r, me, has_c, xal_list_len(anc_c), xal_list_len(anc_k), xal_list_len(anc_o), lines)

# Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
# Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
# local
# !caps: (!fs-ro !exec !try)
def xal_preflight_build_ex(cache_dir, out_elf, comp_r):
    if ((cache_dir is None) or
        al_num_eq(al_len(cache_dir), 0) or
        al_truthy(xal_has_bad_ctrl_p(cache_dir)) or
        (not (xal_path_symlink_hit(cache_dir) is None))):
        return (sym("bad-cache"), None, None, None, None, None)
    else:
        env_buf = xal_read_proc_env()
        cdir_clean = xal_strip_trail_slashes(cache_dir)
        cdir_lst = xal_lstat_or_err(cdir_clean)
        if (env_buf is None):
            return (sym("fallback"), None, None, None, None, None)
        elif (al_eq(cdir_lst, sym("err")) or
            (al_truthy(cdir_lst) and al_num_eq((nth(2, cdir_lst) & 61440), 40960))):
            return (sym("bad-cache"), None, None, None, None, None)
        else:
            raw_kf, _exp_kf = xal_default_key_from_env(env_buf)
            raw_kd = (
                xal_strip_trail_slashes(xal_path_dirname(raw_kf))
                if (al_truthy(raw_kf) and (al_len(raw_kf) > 1) and al_num_eq(al_at(raw_kf, 0), 47))
                else None
            )
            raw_od = xal_path_dirname(out_elf)
            cdir_r = (
                xal_realpath_missing(cdir_clean)
                if (al_truthy(cdir_lst) and al_truthy(nth(3, cdir_lst)))
                else None
            )
            kd_lst = (xal_lstat_quiet(raw_kd) if al_truthy(raw_kd) else None)
            kd_sym = (al_bool(al_num_eq((nth(2, kd_lst) & 61440), 40960)) if al_truthy(kd_lst) else None)
            kdir_r = (
                xal_realpath_missing(raw_kd)
                if (al_truthy(kd_lst) and al_truthy(nth(3, kd_lst)) and (not al_truthy(kd_sym)))
                else None
            )
            kf_r = (xal_path_join(kdir_r, xal_path_basename(raw_kf)) if al_truthy(kdir_r) else None)
            kf_lst = (xal_lstat_quiet(kf_r) if al_truthy(kf_r) else None)
            od_r = xal_realpath_missing(raw_od)
            od_st = (xal_stat_quiet(od_r) if al_truthy(od_r) else None)
            if al_truthy(kd_sym):
                return (sym("bad-key"), None, None, None, None, None)
            elif ((cdir_r is None) or
                (kdir_r is None) or
                (kf_r is None) or
                (kf_lst is None) or
                (not al_num_eq((nth(2, kf_lst) & 61440), 32768)) or
                (od_r is None) or
                (od_st is None) or
                (not al_truthy(nth(3, od_st)))):
                return (sym("fallback"), None, None, None, None, None)
            else:
                me = xal_read_proc_euid()
                if stringp(me):
                    lst, ldir, lkp, lsec, lsinfo, lcfp = xal_preflight_linux_fast(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r, comp_r, me)
                    if (not al_eq(lst, sym("fallback"))):
                        return (lst, ldir, lkp, lsec, lsinfo, lcfp)
                    else:
                        return xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r)
                else:
                    return xal_preflight_build_sh(cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r)

# Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races).
# local
# !caps: (!fs-ro !exec !try)
def xal_preflight_build_sh(cdir_clean: str, cdir_r: str, raw_kd: str, kdir_r: str, kf_r: str, od_r: str):
    need_tmp, need_old = xal_cache_reap_needs(cdir_r)
    script = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " + "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; " + xal_bsd_host_script() + xal_chk_pfx_script() + xal_sh_me_script() + xal_pgsafe_defs_script() + "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; " + "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; " + "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; " + "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; " + "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; " + "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " + "_n_e=0; _over=0; " + "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do " + "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; " + "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; " + "set -- \"$@\" \"$_e\"; done; " + "if [ \"$_over\" -eq 1 ]; then exit 10; fi; " + "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; " + "_nl=$(printf '\\n_'); _nl=${_nl%_}; " + "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; " + "chk_anc() { [ \"$_f\" = directory ] || exit $2; " + "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; " + "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; " + "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; " + "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; " + "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; " + "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; " + "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && " + "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; " + "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; " + "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; " + "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; " + "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; " + "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && " + "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; " + "shift; done; unset IFS; set +f; " + "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; " + "directory=$cdir; " + (xal_reap_stale_tmps_script() if al_truthy(need_tmp) else "") + (xal_reap_old_format_script() if al_truthy(need_old) else "") + "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then " + "printf 'P%s' \"$odir\"; " + "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi")
    res = sys_exec(["/bin/sh", "-c", script, "_", cdir_clean, cdir_r, raw_kd, kdir_r, kf_r, od_r], "")
    rc = head(res)
    out = head(tail(res))
    if al_num_eq(rc, 11):
        return (sym("bad-cache"), None, None, None, None, None)
    elif al_num_eq(rc, 12):
        return (sym("bad-key"), None, None, None, None, None)
    elif al_num_eq(rc, 13):
        return (sym("bad-out"), None, None, None, None, None)
    elif ((not al_num_eq(rc, 0)) or (al_len(out) < 2)):
        return (sym("fallback"), None, None, None, None, None)
    else:
        raw_sec = xal_read_input(kf_r)
        sec = (xal_trim_trail_lf(raw_sec, al_len(raw_sec)) if al_truthy(raw_sec) else None)
        tag = al_at(out, 0)
        spath = al_sub(out, 1, al_len(out))
        sinfo = ([sym("priv"), spath, ""] if al_num_eq(tag, 80) else [sym("stage"), spath])
        if ((sec is None) or (al_len(sec) < 32)):
            xal_cleanup_stage_info(sinfo)
            return (sym("bad-key"), None, None, None, None, None)
        else:
            return (sym("ok"), cdir_r, kf_r, sec, sinfo, None)

# Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
# Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
# !caps: (!fs-ro !exec !try)
def xal_preflight_build(cache_dir, out_elf):
    st, dir, kp, sec, sinfo, _cfp = xal_preflight_build_ex(cache_dir, out_elf, None)
    return (st, dir, kp, sec, sinfo)

# Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
# returning a clear error string (nil when the directory is accessible or does not exist yet).
# !caps: (!fs-ro !try)
def xal_cache_dir_access_err(cache_dir: str):
    c = xal_strip_trail_slashes(cache_dir)
    st = xal_lstat_or_err(c)
    if al_eq(st, sym("err")):
        return ("Cannot access XAO cache directory (permission denied or not a directory): " + cache_dir)
    elif (al_truthy(st) and
        al_truthy(nth(3, st)) and
        al_eq(xal_lstat_or_err(xal_path_join(c, ".")), sym("err"))):
        return ("Cannot access XAO cache directory (permission denied): " + cache_dir)
    else:
        return None

# Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key.
def xal_compiler_build_mode_ex(tc_mode: str, verify_ir: bool, fpc: str, o2: bool, acr_mode: str, a64_lse: str) -> str:
    m0 = xal_compiler_build_mode(tc_mode, verify_ir, fpc)
    m1 = ((m0 + "+O2") if al_truthy(o2) else m0)
    m2 = ((m1 + "+acr") if al_equal(acr_mode, "acr") else ((m1 + "+acr-coop") if al_equal(acr_mode, "acr-coop") else m1))
    return xal_compiler_build_mode_lse(m2, a64_lse)

# Detect the `+O2` optimization suffix in a compiler build mode.
def xal_o2_mode_p(mode: str) -> bool:
    return al_bool((string_find(mode, "+O2", 0) >= 0))

# Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode.
def xal_acr_mode_of(mode: str) -> str:
    if (string_find(mode, "+acr-coop", 0) >= 0):
        return "acr-coop"
    elif (string_find(mode, "+acr", 0) >= 0):
        return "acr"
    else:
        return ""

# Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode.
# local
def xal_a64_lse_dd_flag(mode: str) -> Any:
    if (string_find(mode, "+no-a64-lse", 0) >= 0):
        return "--no-a64-lse"
    elif (string_find(mode, "+a64-lse", 0) >= 0):
        return "--a64-lse"
    else:
        return None

# Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode.
# local
def xal_a64_dp_dd_flag(mode: str) -> Any:
    if (string_find(mode, "+no-a64-dotprod", 0) >= 0):
        return "--no-a64-dotprod"
    elif (string_find(mode, "+a64-dotprod", 0) >= 0):
        return "--a64-dotprod"
    else:
        return None

# Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`).
def xal_build_dd_flags_ext(mode: str) -> XalStrlist:
    acr = xal_acr_mode_of(mode)
    lse = xal_a64_lse_dd_flag(mode)
    dp = xal_a64_dp_dd_flag(mode)
    return append(
        (["--verify-ir"] if al_truthy(xal_verify_ir_mode_p(mode)) else None),
        append(
            (["--fp-contract=fast"] if (string_find(mode, "+fp-contract=fast", 0) >= 0) else None),
            append(
                (["-O2"] if al_truthy(xal_o2_mode_p(mode)) else None),
                append(
                    (["--acr"] if al_equal(acr, "acr") else (["--acr-coop"] if al_equal(acr, "acr-coop") else None)),
                    append(([lse] if al_truthy(lse) else None), ([dp] if al_truthy(dp) else None))
                )
            )
        )
    )

# Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`).
# local
def xal_compiler_cache_key_sha(target: str, tc_mode: str, raw_sha: str) -> str:
    if ((tc_mode is None) or al_equal(tc_mode, "")):
        return xal_hash16_multi([xal_cache_format_ver(), target, raw_sha])
    else:
        return xal_hash16_multi([xal_cache_format_ver(), target, ("tc:" + tc_mode), raw_sha])

# Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil.
# local
# !caps: (!fs-ro !exec !try)
def xal_stat_fp_one(path: str) -> Any:
    ex = sys_exec(["/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", path], "")
    if al_num_eq(head(ex), 0):
        out = head(tail(ex))
        s = xal_trim_trail_lf(out, al_len(out))
        if (al_len(s) > 0):
            return s
        else:
            return None
    else:
        return None

# Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
# to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
# local
# !caps: (!io !fs !try)
def xal_resolve_comp_sha(cache_dir: str, secret: str, compiler_bin: str, comp_r: Any, comp_sfp: Any):
    comp_st0 = (xal_stat_quiet(comp_r) if stringp(comp_r) else None)
    can_fp = (stringp(comp_r) and (stringp(comp_sfp) and al_bool((not (comp_st0 is None)))))
    fp_path = (
        xal_path_join(cache_dir, ("_compfp_" + xal_hash16_multi(["comp-fp-v1", comp_r, comp_sfp]) + ".fp"))
        if al_truthy(can_fp)
        else None
    )
    hit = (xal_read_authentic(secret, fp_path) if al_truthy(fp_path) else None)
    if (stringp(hit) and al_num_eq(al_len(hit), 32) and al_equal(comp_st0, xal_stat_quiet(comp_r))):
        return (hit, None, None)
    else:
        bytes = xal_read_input(compiler_bin)
        if (bytes is None):
            return (None, None, ("Cannot read native compiler: " + compiler_bin))
        else:
            raw_sha = sha256(bytes)
            if (al_truthy(fp_path) and al_equal(comp_st0, xal_stat_quiet(comp_r))):
                _w = xa_try((lambda : xal_atomic_write_auth(secret, raw_sha, fp_path, 384, "cfp")))
                None
            return (raw_sha, bytes, None)

# Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes.
def xal_rt_acr_key(target: str, comp_key: str, comp_bytes_or_sha) -> str:
    if (stringp(comp_bytes_or_sha) and al_num_eq(al_len(comp_bytes_or_sha), 32)):
        return xal_hash16_multi([xal_cache_format_ver(), target, "acr-rt1", comp_bytes_or_sha])
    elif stringp(comp_bytes_or_sha):
        return xal_hash16_multi([xal_cache_format_ver(), target, "acr-rt1", sha256(comp_bytes_or_sha)])
    else:
        return comp_key

# Probe before using the post-delimiter flag that older compilers would silently ignore.
# local
# !caps: !exec
def xal_compiler_verify_ir_p(compiler: str) -> bool:
    r = sys_exec([compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"], "")
    return (al_bool(al_num_eq(head(r), 0)) and al_equal(nth(1, r), "t\n"))

# Build with a compiler mode that encodes typechecking and optional IR verification for the cache.
# !caps: (!io !fs !exec !actors !try)
def xal_build_manifest_target_tc(manifest_path, out_elf, compiler_bin, cache_dir, wb_pair, target, tc_mode):
    ntgt = xal_norm_target(("x86_64-linux" if ((target is None) or al_equal(target, "")) else target))
    tcm = ("" if ((tc_mode is None) or al_equal(tc_mode, "")) else tc_mode)
    cacc = (
        None
        if ((cache_dir is None) or al_equal(cache_dir, ""))
        else xal_cache_dir_access_err(cache_dir)
    )
    if (ntgt is None):
        return (None, ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + target))
    elif al_truthy(cacc):
        return (None, cacc)
    else:
        comp_st = xal_stat_quiet(compiler_bin)
        comp_reg = (
            (
                al_bool((not al_truthy(nth(3, comp_st)))) and
                al_bool(al_num_eq((nth(2, comp_st) & 61440), 32768))
            )
            if al_truthy(comp_st)
            else None
        )
        comp_r = (xal_realpath_missing(compiler_bin) if al_truthy(comp_reg) else None)
        if (not al_truthy(comp_reg)):
            return (None, ("Cannot read native compiler: " + compiler_bin))
        else:
            pre_plan = xal_path_join(cache_dir, xal_plan_file_name_for(ntgt))
            calias, cerr = xal_output_cache_alias(out_elf, cache_dir, None, pre_plan, None)
            if al_truthy(cerr):
                return (None, cerr)
            elif al_truthy(calias):
                return (None, calias)
            else:
                upaths, merr = xal_read_manifest(manifest_path)
                ialias, ierr = (
    xal_output_input_alias(out_elf, cons(compiler_bin, cons(manifest_path, upaths)))
    if (not al_truthy(merr))
    else (None, None)
)
                if al_truthy(merr):
                    return (None, merr)
                elif al_truthy(ierr):
                    return (None, ierr)
                elif al_truthy(ialias):
                    return (None, ("XAO output aliases a build input: " + ialias))
                else:
                    pstat, pdir, kp, sec, sinfo, comp_sfp = xal_preflight_build_ex(cache_dir, out_elf, comp_r)
                    if al_eq(pstat, sym("bad-cache")):
                        return (None, "XAO cache must be a private, user-owned directory containing regular cache files")
                    elif al_eq(pstat, sym("bad-key")):
                        return (None, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)")
                    elif al_eq(pstat, sym("bad-out")):
                        return (None, "Cannot stage XAO output under an untrusted or inaccessible directory")
                    elif al_eq(pstat, sym("ok")):
                        raw_sha, bytes, rerr = xal_resolve_comp_sha(pdir, sec, compiler_bin, comp_r, comp_sfp)
                        if al_truthy(rerr):
                            return xal_fail_staged(sinfo, rerr)
                        else:
                            key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha)
                            sdir = (al_at(sinfo, 1) if (al_truthy(sinfo) and al_eq(al_at(sinfo, 0), sym("stage"))) else None)
                            need_bytes = (
                                True
                                if (not (al_equal(ntgt, "x86_64-linux") or al_equal(ntgt, "aarch64-linux")))
                                else xal_dbg_mode_p(tcm)
                            )
                            eff_bytes = (xal_read_input(compiler_bin) if (al_truthy(need_bytes) and (bytes is None)) else bytes)
                            if (al_truthy(need_bytes) and (eff_bytes is None)):
                                return xal_fail_staged(sinfo, ("Cannot read native compiler: " + compiler_bin))
                            else:
                                return xal_build_manifest_private(manifest_path, out_elf, [None, key, compiler_bin, sec, ntgt, kp, sdir, eff_bytes, sinfo, upaths, tcm, raw_sha], pdir, wb_pair)
                    else:
                        bytes = xal_read_input(compiler_bin)
                        if (bytes is None):
                            return (None, ("Cannot read native compiler: " + compiler_bin))
                        else:
                            private_dir = xal_prepare_cache_dir(cache_dir)
                            if (private_dir is None):
                                return (None, "XAO cache must be a private, user-owned directory containing regular cache files")
                            else:
                                secret, key_path, serr = xal_resolve_cache_secret_with_path()
                                if al_truthy(serr):
                                    return (None, serr)
                                else:
                                    raw_sha = sha256(bytes)
                                    key = xal_compiler_cache_key_sha(ntgt, tcm, raw_sha)
                                    return xal_build_manifest_private(manifest_path, out_elf, [None, key, compiler_bin, secret, ntgt, key_path, None, bytes, None, upaths, tcm, raw_sha], private_dir, wb_pair)

# Top-level incremental manifest builder defaulting to normal typechecking.
# !caps: (!io !fs !exec !actors !try)
def xal_build_manifest_target(manifest_path, out_elf, compiler_bin, cache_dir, wb_pair, target):
    return xal_build_manifest_target_tc(manifest_path, out_elf, compiler_bin, cache_dir, wb_pair, target, "")

# Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib.
# !caps: (!io !fs !exec !actors !try)
def xal_rt_compile_worker(parent: Pid, job: list[Any]):
    err = xal_exec_compile_job(job)
    return send(parent, [sym("rt-done"), self(), err])

# Wait for the background _runtime compilation actor (if spawned) and return its error status.
# !caps: !actors
def xal_join_rt_actor(rt_pid):
    if (rt_pid is None):
        return None
    else:
        __xar_msg = recv()  # recv-match
        match __xar_msg:
            case [_xa_m0, pid, err] if (_xa_m0 == sym("rt-done") and al_equal(pid, rt_pid)):
                return err

# Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds.
# !caps: (!io !fs !exec !actors !try)
def xal_incr_pipeline(user_paths, fstats, src_map, rt_x2, rt_hit, rt_raw, rt_seq_job, manifest_path, out_elf, compiler_bin, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_scan0, tc_mode):
    return xal_let_chain(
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
            (
                lambda hashes, sizes, hit_map, misses:
                    None
            )(*(xal_prep_all_sources(user_paths, eff_fstats, sig_cache0))),
            miss_map(xal_run_scan_misses_with(misses, nw, eff_src_map)),
            changed(xal_first_missing_scan(misses, miss_map)),
            fail_when(changed, ("Source changed during XAO build: " + changed)),
            (
                lambda sums, sig_cache1, has_std_parse:
                    None
            )(*(xal_merge_all_summaries(user_paths, hit_map, miss_map, sig_cache0))),
            _sv((xal_save_sig_cache(secret, sig_cache_path, sig_cache1) if (not (misses is None)) else None)),
            include_stdlib(al_bool((not al_truthy(has_std_parse)))),
            scan_ns(al_wrap((sys_time_ns() - t_scan0))),
            t_comp0(sys_time_ns()),
            std_x2(xal_path_join(cache_dir, ("_stdlib_" + comp_key + ".xao2"))),
            std_raw0((xal_read_authentic(secret, std_x2) if al_truthy(include_stdlib) else None)),
            std_hit((al_bool((not (std_raw0 is None))) if al_truthy(include_stdlib) else True)),
            std_entry(("xa-compile-stdlib-xao-a64" if al_equal(target, "aarch64-linux") else "xa-compile-stdlib-xao-air-x64")),
            bj0(
                (
                    [[sym("base"), compiler_bin, std_entry, "_stdlib", cache_dir, std_x2, 500000, secret, tc_mode]]
                    if (al_truthy(include_stdlib) and (not al_truthy(std_hit)))
                    else None
                )
            ),
            base_jobs((cons(rt_seq_job, bj0) if al_truthy(rt_seq_job) else bj0)),
            (
                lambda xif_jobs, xif_xps:
                    None
            )(*(xal_xif_collect_loop_with(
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
                ))),
            fail_if(xal_run_compile_jobs(append(base_jobs, xif_jobs), nw)),
            std_raw(
                (
                    xal_read_authentic(secret, std_x2)
                    if (al_truthy(include_stdlib) and (std_raw0 is None))
                    else std_raw0
                )
            ),
            bind_ok(
                std_obj(serr),
                (
                    (
                        (None, ("Missing or unauthenticated XAO2 cache file: " + std_x2))
                        if (std_raw is None)
                        else xal_decode_xao2_safe(std_raw)
                    )
                    if al_truthy(include_stdlib)
                    else (None, None)
                )
            ),
            gmap0(
                (
                    (lambda eb: xal_seed_stdlib_sigs(eb, 0, al_len(eb), {}))(al_at(std_obj, 14))
                    if al_truthy(include_stdlib)
                    else {}
                )
            ),
            umap0((xal_unpack_u64_map(al_at(std_obj, 16)) if al_truthy(include_stdlib) else {})),
            cmap0((xal_unpack_u64_map(al_at(std_obj, 18)) if al_truthy(include_stdlib) else {})),
            (lambda gmap1, umap, cmap: None)(*(xal_merge_all_sigs(sums, gmap0, umap0, cmap0))),
            bind_ok(imap0(lerr), xal_xif_load_all(xif_xps, secret, 0, {})),
            fail_if(
                al_or(
                    xal_xif_dup_check(0, al_len(xif_xps), imap0, user_paths, {}),
                    lambda: (
                        (
                            lambda n_u:
                                (
                                    lambda mod_exps:
                                        (
                                            lambda mowners:
                                                (
                                                    lambda iowners:
                                                        (
                                                            lambda sowners:
                                                                xal_xif_trait_collide_check_with(imap0, sums, n_u, user_paths, mowners, iowners, sowners)
                                                        )(xal_scope_owner_map(user_paths, mod_exps, 0, {}))
                                                )(xal_merge_owner_map(xme_iowners, xal_import_owner_map(user_paths, mod_exps, 0, {})))
                                        )(xal_merge_owner_map(
                                                xme_mowners,
                                                xal_prelude_macro_owners(pre_txt, n_user, xal_macro_owner_map(user_paths, 0, {}))
                                            ))
                                )(xal_prelude_mod_exports(pre_txt, xal_imap_mod_exports(0, n_u, imap0, {})))
                        )(al_len(xif_xps))
                        if al_truthy(xal_xif_any_trait_p(0, al_len(xif_xps), imap0))
                        else None
                    )
                )
            ),
            bind_ok(
                imap(rerr),
                xal_xif_refine(
                    imap0,
                    xal_xif_context(imap0, n_user, {}),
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
            sovr(xal_stdlib_overrides(sums, gmap0, {})),
            ictx(
                xal_xif_with_pins(
                    xal_xif_context(imap, n_user, xal_sig_stdlib_overrides(0, n_user, imap, gmap0, sovr)),
                    xal_dbase_pins(imap0, n_user)
                )
            ),
            (
                lambda gmap, umap2, cmap1:
                    None
            )(*(xal_sig_override_sigs(map_keys(al_at(ictx, 2)), al_at(ictx, 2), al_at(ictx, 4), sovr, xal_xif_seed_gmap(map_keys(al_at(ictx, 2)), al_at(ictx, 2), gmap1), umap, cmap))),
            cmap2(xal_xif_seed_impl_caps(map_keys(al_at(ictx, 2)), al_at(ictx, 2), cmap1)),
            raws0(
                (
                    lambda m0:
                        (map_put(m0, std_x2, std_raw) if al_truthy(std_raw) else m0)
                )((map_put({}, rt_x2, rt_raw) if al_truthy(rt_raw) else {}))
            ),
            (
                lambda user_x2s, comp_jobs, uhits, umisses, raws_map:
                    None
            )(*(xal_plan_all_objs(
                    user_paths,
                    eff_paths,
                    hashes,
                    sizes,
                    sums,
                    [compiler_bin, comp_key, cache_dir, gmap, umap2, cmap2, secret, ictx, cons(target, tc_mode)],
                    raws0
                ))),
            fail_if(xal_run_compile_jobs(comp_jobs, nw)),
            all_x2s(cons(rt_x2, (cons(std_x2, user_x2s) if al_truthy(include_stdlib) else user_x2s))),
            btot(al_wrap((1 + (1 if al_truthy(include_stdlib) else 0)))),
            bhits(al_wrap(((1 if al_truthy(rt_hit) else 0) + (1 if (al_truthy(include_stdlib) and al_truthy(std_hit)) else 0)))),
            hits(al_wrap((bhits + uhits))),
            misses_tot(al_wrap((al_wrap((btot - bhits)) + umisses))),
            meta(
                [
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
        [all_x2s, meta, scan_ns, t_comp0, None, raws_map]
    )

# Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`.
# local
def xal_pipe_fail(err) -> list[Any]:
    return [None, None, 0, 0, err, None]

# Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
# and probe the exact compiler snapshot before enabling verified jobs.
# !caps: (!io !fs !exec !actors !try)
def xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode):
    if (al_truthy(is_a64) and (not al_equal(xal_acr_mode_of(tc_mode), ""))):
        return xal_fail_staged(
            stage_info,
            "--acr / --acr-coop in alien-link is currently supported for x86_64-linux only"
        )
    elif (al_truthy(xal_verify_ir_mode_p(tc_mode)) and
        (not al_truthy(xal_compiler_verify_ir_p(compiler_bin)))):
        return xal_fail_staged(stage_info, "Compiler does not support --verify-ir")
    else:
        return xal_run_miss_build_checked(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)

# Execute the object pipeline with the accepted compiler and save the authenticated plan.
# local
# !caps: (!io !fs !exec !actors !try)
def xal_run_miss_build_checked(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode):
    acr_p = al_bool((not al_equal(xal_acr_mode_of(tc_mode), "")))
    rt_x2 = (
        xal_path_join(cache_dir, ("_runtime_acr_" + xal_rt_acr_key(target, comp_key, comp_bytes) + ".xao2"))
        if al_truthy(acr_p)
        else xal_path_join(cache_dir, ("_runtime_" + comp_key + ".xao2"))
    )
    rt_raw = xal_read_authentic(secret, rt_x2)
    rt_hit = al_bool((not (rt_raw is None)))
    rt_entry = ("xa-compile-rt-xao-a64" if al_equal(target, "aarch64-linux") else ("xa-compile-rt-acr-xao-air-x64" if al_truthy(acr_p) else "xa-compile-rt-xao-air-x64"))
    rt_bmode = (
        (
            lambda m0:
                (
                    lambda m1:
                        (None if al_equal(m1, "") else m1)
                )(((m0 + "+no-a64-dotprod") if (string_find(tc_mode, "+no-a64-dotprod", 0) >= 0) else ((m0 + "+a64-dotprod") if (string_find(tc_mode, "+a64-dotprod", 0) >= 0) else m0)))
        )(("+no-a64-lse" if (string_find(tc_mode, "+no-a64-lse", 0) >= 0) else ("+a64-lse" if (string_find(tc_mode, "+a64-lse", 0) >= 0) else "")))
        if al_truthy(is_a64)
        else None
    )
    rt_job = (
        (
            [
                sym("base"),
                compiler_bin,
                rt_entry,
                ("_runtime_acr" if al_truthy(acr_p) else "_runtime"),
                cache_dir,
                rt_x2,
                200000,
                secret,
                rt_bmode
            ]
            if al_truthy(rt_bmode)
            else [
                sym("base"),
                compiler_bin,
                rt_entry,
                ("_runtime_acr" if al_truthy(acr_p) else "_runtime"),
                cache_dir,
                rt_x2,
                200000,
                secret
            ]
        )
        if (not al_truthy(rt_hit))
        else None
    )
    rt_pid = (spawn(xal_rt_compile_worker, [self(), rt_job]) if (al_truthy(rt_job) and (nw > 1)) else None)
    rt_seq_job = (rt_job if (al_truthy(rt_job) and (nw <= 1)) else None)
    pres = xal_t21a_run_pipe((lambda : xal_incr_pipeline(user_paths, fstats, src_map, rt_x2, rt_hit, rt_raw, rt_seq_job, manifest_path, out_elf, compiler_bin, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_scan0, tc_mode)))
    rt_err = xal_join_rt_actor(rt_pid)
    pipe_err = al_at(pres, 4)
    if al_truthy(pipe_err):
        return xal_fail_staged(stage_info, pipe_err)
    elif al_truthy(rt_err):
        return xal_fail_staged(stage_info, rt_err)
    else:
        all_x2s = al_at(pres, 0)
        meta = al_at(pres, 1)
        scan_ns = al_at(pres, 2)
        comp_ns = al_wrap((sys_time_ns() - al_at(pres, 3)))
        raws_map = al_at(pres, 5)
        _sp = xal_save_plan(secret, plan_path, mkey, al_at(meta, 5), all_x2s)
        return xal_finish_build_staged(all_x2s, None, raws_map, meta, t_tot0, scan_ns, comp_ns, stage_info)

# Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700).
# !caps: (!io !fs !try)
def xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes):
    snap = xal_path_join(cache_dir, ("_compiler_" + comp_key + ".bin"))
    st = xal_lstat_quiet(snap)
    if (al_truthy(st) and
        al_num_eq((nth(2, st) & 61440), 32768) and
        al_num_eq(head(st), al_len(comp_bytes)) and
        (not al_num_eq((nth(2, st) & 64), 0)) and
        al_truthy((
            lambda existing:
                (al_equal(existing, comp_bytes) if al_truthy(existing) else None)
        )(xal_read_input(snap)))):
        return snap
    else:
        wr = xa_try((lambda : xal_atomic_write(comp_bytes, snap, 448, "comp")))
        if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1))):
            return snap
        else:
            return None

# Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
# skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
# local
# !caps: (!io !fs !exec !try)
def xal_ensure_cached_compiler_snap_fast(cache_dir, secret, comp_key, compiler_label, comp_bytes, comp_raw_sha):
    snap = xal_path_join(cache_dir, ("_compiler_" + comp_key + ".bin"))
    sfp_path = xal_path_join(cache_dir, ("_compfp_snap_" + comp_key + ".fp"))
    st = xal_lstat_quiet(snap)
    snap_ok = (
        (
            al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
            al_bool((not al_num_eq((nth(2, st) & 64), 0)))
        )
        if al_truthy(st)
        else None
    )
    auth = (
        xal_read_authentic(secret, sfp_path)
        if (al_truthy(snap_ok) and stringp(comp_raw_sha) and al_num_eq(al_len(comp_raw_sha), 32))
        else None
    )
    live_sfp = (xal_stat_fp_one(snap) if stringp(auth) else None)
    if (stringp(live_sfp) and
        al_equal(auth, (live_sfp + "\n" + comp_raw_sha)) and
        al_equal(st, xal_lstat_quiet(snap))):
        return (snap, comp_bytes)
    else:
        bytes = (comp_bytes if al_truthy(comp_bytes) else xal_read_input(compiler_label))
        if ((bytes is None) or
            (stringp(comp_raw_sha) and
                al_num_eq(al_len(comp_raw_sha), 32) and
                (not al_equal(sha256(bytes), comp_raw_sha)))):
            return (None, None)
        else:
            s = xal_ensure_cached_compiler_snap(cache_dir, comp_key, bytes)
            if (stringp(s) and stringp(comp_raw_sha) and al_num_eq(al_len(comp_raw_sha), 32)):
                st2 = xal_lstat_quiet(s)
                sfp2 = xal_stat_fp_one(s)
                if (stringp(sfp2) and al_truthy(st2) and al_equal(st2, xal_lstat_quiet(s))):
                    _w = xa_try((lambda : xal_atomic_write_auth(secret, (sfp2 + "\n" + comp_raw_sha), sfp_path, 384, "sfp")))
                    None
            return (s, bytes)

# Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build.
# !caps: (!io !fs !exec !actors !try)
def xal_run_miss_with_compiler(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode, comp_raw_sha):
    if (not (compiler_bin is None)):
        return xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, (comp_raw_sha if al_truthy(comp_raw_sha) else comp_bytes), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
    elif ((comp_bytes is None) and (comp_raw_sha is None)):
        return xal_fail_staged(stage_info, "Cannot write the native compiler snapshot")
    else:
        cached_snap, eff_bytes = xal_ensure_cached_compiler_snap_fast(cache_dir, secret, comp_key, compiler_label, comp_bytes, comp_raw_sha)
        if al_truthy(cached_snap):
            return xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, cached_snap, (comp_raw_sha if al_truthy(comp_raw_sha) else eff_bytes), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
        else:
            bytes0 = (eff_bytes if al_truthy(eff_bytes) else xal_read_input(compiler_label))
            bytes = (
                None
                if (stringp(bytes0) and
                    stringp(comp_raw_sha) and
                    al_num_eq(al_len(comp_raw_sha), 32) and
                    (not al_equal(sha256(bytes0), comp_raw_sha)))
                else bytes0
            )
            if (bytes is None):
                return xal_fail_staged(stage_info, "Native compiler changed during the XAO build; rerun alien-link")
            else:
                dir, err = xal_output_staging(out_elf)
                if al_truthy(err):
                    return xal_fail_staged(stage_info, err)
                else:
                    snapshot = xal_path_join(dir, "compiler")
                    written = xa_try((lambda : bytes_write_file(bytes, snapshot, 448)))
                    if al_eq(al_at(written, 0), sym("ok")):
                        stats, build_err = xal_run_miss_build(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, snapshot, (comp_raw_sha if al_truthy(comp_raw_sha) else bytes), comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode)
                        xal_rm_temp_dir(dir)
                        return (stats, build_err)
                    else:
                        xal_rm_temp_dir(dir)
                        xal_cleanup_stage_info(stage_info)
                        return (None, "Cannot write the native compiler snapshot")

# Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking.
# !caps: (!io !fs !exec !actors !try)
def xal_build_manifest_private(manifest_path: str, out_elf: str, compiler: list[Any], cache_dir: str, wb_pair: XalIntpair):
    workers = head(wb_pair)
    bss_size = tail(wb_pair)
    t_tot0 = sys_time_ns()
    compiler_bin = al_at(compiler, 0)
    comp_key = al_at(compiler, 1)
    compiler_label = al_at(compiler, 2)
    secret = al_at(compiler, 3)
    raw_target = al_vec_get_or(compiler, 4, "x86_64-linux")
    key_path = al_vec_get_or(compiler, 5, None)
    staging_dir = al_vec_get_or(compiler, 6, None)
    comp_bytes = al_vec_get_or(compiler, 7, None)
    stage_info = al_vec_get_or(compiler, 8, None)
    pre_upaths = al_vec_get_or(compiler, 9, None)
    tc_mode = al_vec_get_or(compiler, 10, "")
    comp_raw_sha = al_vec_get_or(compiler, 11, None)
    target = xal_norm_target(("x86_64-linux" if ((raw_target is None) or al_equal(raw_target, "")) else raw_target))
    is_a64 = al_equal(target, "aarch64-linux")
    if (target is None):
        return xal_fail_staged(
            stage_info,
            ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " + raw_target)
        )
    elif ((workers < 0) or (workers > 64)):
        return xal_fail_staged(stage_info, "Invalid workers (must be 0..64)")
    elif ((bss_size < 0) or (bss_size > 268435456)):
        return xal_fail_staged(stage_info, "Invalid bss-size (must be 0..268435456)")
    elif al_equal(target, "aarch64-apple-darwin"):
        return xal_build_macho_manifest(manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    elif (al_equal(target, "aarch64-apple-ios") or
        al_equal(target, "aarch64-apple-ios-sim") or
        al_equal(target, "x86_64-pc-windows-msvc")):
        return xal_build_ext_target_manifest(target, manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    elif al_truthy(xal_dbg_mode_p(tc_mode)):
        return xal_build_linux_dbg_manifest(target, manifest_path, out_elf, compiler, cache_dir, wb_pair, t_tot0)
    else:
        return xal_let_chain(
            xal_fail_staged(stage_info),
            (nw((xal_default_workers() if (workers <= 0) else workers)))(
                t_scan0(sys_time_ns()),
                plan_path(xal_path_join(cache_dir, xal_plan_file_name_for(target))),
                bind_ok(calias(cerr), xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)),
                fail_if(calias),
                (
                    lambda user_paths, merr:
                        None
                )(*(((pre_upaths, None) if al_truthy(pre_upaths) else xal_read_manifest(manifest_path)))),
                (
                    lambda alias, alias_err:
                        None
                )(*((
                        xal_output_input_alias(out_elf, cons(compiler_label, cons(manifest_path, user_paths)))
                        if ((not al_truthy(merr)) and (pre_upaths is None))
                        else (None, None)
                    ))),
                fail_if(merr),
                fail_if(alias_err),
                fail_when(alias, ("XAO output aliases a build input: " + alias)),
                bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw)),
                n_user(xal_list_len(user_paths)),
                mkey(xal_manifest_key(comp_key, fstats)),
                (
                    lambda plan_ok, p_inc_std, p_x2s, p_raws:
                        None
                )(*(xal_try_load_plan_par(secret, plan_path, mkey, cache_dir, nw)))
            ),
            (
                (
                    lambda scan_ns:
                        (
                            lambda n_all:
                                (
                                    lambda meta:
                                        xal_finish_build_staged(p_x2s, p_raws, None, meta, t_tot0, scan_ns, 0, stage_info)
                                )([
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
                                        True,
                                        True,
                                        nw,
                                        bss_size,
                                        secret
                                    ])
                        )(xal_list_len(p_x2s))
                )(al_wrap((sys_time_ns() - t_scan0)))
                if al_truthy(plan_ok)
                else (
                    lambda dup_err:
                        (
                            xal_fail_staged(stage_info, dup_err)
                            if stringp(dup_err)
                            else xal_run_miss_with_compiler(user_paths, fstats, src_map, mkey, plan_path, manifest_path, out_elf, compiler_bin, comp_bytes, comp_key, compiler_label, secret, target, is_a64, cache_dir, nw, bss_size, t_tot0, t_scan0, stage_info, tc_mode, comp_raw_sha)
                        )
                )(xal_manifest_dup_err_with_srcs(user_paths, nw, src_map))
            )
        )

# Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it.
def xal_tgen_mod_of(nm: str) -> str:
    sl = xal_xif_last_slash(nm, 0, al_len(nm), -1)
    if (sl <= 0):
        return ""
    else:
        return al_sub(nm, 0, sl)

# A published name: non-empty, lowercase, outside the reserved `__xat_` namespace.
def xal_tgen_name_p(nm) -> bool:
    return (
        stringp(nm) and
        (
            al_bool((al_len(nm) > 0)) and
            (al_equal(nm, string_downcase(nm)) and al_bool((string_find(nm, "__xat_", 0) < 0)))
        )
    )

# An integer in `[lo, hi)`.
def xal_tgen_int_in_p(x, lo: int, hi: int) -> bool:
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x >= lo)) and al_bool((x < hi)))))

# One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols.
def xal_tgen_tp_p(x) -> bool:
    return (
        True
        if (symbolp(x) and (not (x is None)))
        else (
            (
                (xal_xif_sym_list_p(x) if pairp(tail(x)) else None)
                if al_truthy(xal_xif_proper_list_p(x))
                else None
            )
            if pairp(x)
            else None
        )
    )

# Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint.
def xal_tgen_tps_p(xs, seen: bool) -> bool:
    if (xs is None):
        return seen
    elif (pairp(xs) and symbolp(head(xs)) and al_equal(string_downcase(str(head(xs))), ":where")):
        return xal_t15_where_p(tail(xs))
    elif (pairp(xs) and al_truthy(xal_tgen_tp_p(head(xs)))):
        return xal_tgen_tps_p(tail(xs), (seen if al_truthy(seen) else pairp(head(xs))))
    else:
        return None

# The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
# constrained generic header, with a proper parameter list and a body.
def xal_tgen_def_p(f, nm: str) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xal_tgen_has_body_p(tail(tail(tail(f))))
                                    if al_truthy(xal_xif_proper_list_p(nth(2, f)))
                                    else None
                                )
                                if al_truthy((
                                    lambda hdr:
                                        (
                                            (
                                                (
                                                    (
                                                        (xal_tgen_tps_p(tail(hdr), None) if al_equal(string_downcase(str(head(hdr))), nm) else None)
                                                        if (not (head(hdr) is None))
                                                        else None
                                                    )
                                                    if symbolp(head(hdr))
                                                    else None
                                                )
                                                if al_truthy(xal_xif_proper_list_p(hdr))
                                                else None
                                            )
                                            if pairp(hdr)
                                            else None
                                        )
                                )(nth(1, f)))
                                else None
                            )
                            if al_truthy((
                                lambda h:
                                    (
                                        al_equal(h, "def") or
                                        (al_equal(h, "def-") or (al_equal(h, "defun") or al_equal(h, "defun-local")))
                                    )
                            )(string_downcase(str(head(f)))))
                            else None
                        )
                        if (not (head(f) is None))
                        else None
                    )
                    if symbolp(head(f))
                    else None
                )
                if (xal_list_len(f) >= 4)
                else None
            )
            if al_truthy(xal_xif_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
# (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
# mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
def xal_tgen_links_p(ls, mod: str) -> bool:
    if (ls is None):
        return True
    elif (not pairp(ls)):
        return None
    else:
        e = head(ls)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                xal_tgen_links_p(tail(ls), mod)
                                                                if al_truthy(xal_tgen_stub_p(nth(5, e), nth(0, e), nth(1, e)))
                                                                else None
                                                            )
                                                            if ((not al_equal(mod, "")) or al_eq(nth(4, e), True))
                                                            else None
                                                        )
                                                        if ((nth(4, e) is None) or al_eq(nth(4, e), True))
                                                        else None
                                                    )
                                                    if al_truthy(xal_tgen_int_in_p(nth(3, e), 0, 1024))
                                                    else None
                                                )
                                                if (nth(2, e) <= 1152921504606846975)
                                                else None
                                            )
                                            if (nth(2, e) >= 0)
                                            else None
                                        )
                                        if (not f64p(nth(2, e)))
                                        else None
                                    )
                                    if numberp(nth(2, e))
                                    else None
                                )
                                if al_truthy(xal_tgen_int_in_p(nth(1, e), 0, 4096))
                                else None
                            )
                            if al_equal(xal_tgen_mod_of(nth(0, e)), mod)
                            else None
                        )
                        if al_truthy(xal_tgen_name_p(nth(0, e)))
                        else None
                    )
                    if al_num_eq(xal_list_len(e), 6)
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(e))
                else None
            )
            if pairp(e)
            else None
        )

# The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body.
def xal_tgen_stub_tail_p(xs) -> bool:
    r1 = (tail(tail(xs)) if (pairp(xs) and al_eq(head(xs), sym("->")) and pairp(tail(xs))) else xs)
    r2 = (
        tail(r1)
        if (pairp(r1) and pairp(tail(r1)) and al_truthy(xal_tgen_cap_spec_p(head(r1))))
        else r1
    )
    return (pairp(r2) and (al_bool((head(r2) is None)) and al_bool((tail(r2) is None))))

# A capability spec: a `!cap` symbol or a non-empty proper list of them.
def xal_tgen_cap_spec_p(x) -> bool:
    return al_or(
        xal_tgen_bang_p(x),
        lambda: (
            (xal_tgen_all_bang_p(x) if al_truthy(xal_xif_proper_list_p(x)) else None)
            if pairp(x)
            else None
        )
    )

# A non-nil symbol spelled with a leading `!`.
def xal_tgen_bang_p(x) -> bool:
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (al_bool((al_len(str(x)) > 1)) and al_bool(al_num_eq(al_at(str(x), 0), 33)))
        )
    )

# Every element of a proper list is a `!` symbol.
def xal_tgen_all_bang_p(xs) -> bool:
    if (xs is None):
        return True
    elif al_truthy(xal_tgen_bang_p(head(xs))):
        return xal_tgen_all_bang_p(tail(xs))
    else:
        return None

# A template body follows the parameters, an optional `-> <ret>` and an optional capability spec.
def xal_tgen_has_body_p(xs) -> bool:
    r1 = (tail(tail(xs)) if (pairp(xs) and al_eq(head(xs), sym("->")) and pairp(tail(xs))) else xs)
    r2 = (
        tail(r1)
        if (pairp(r1) and pairp(tail(r1)) and al_truthy(xal_tgen_cap_spec_p(head(r1))))
        else r1
    )
    return pairp(r2)

# A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
# or unconstrained generic header, with `ar` parameters and no `&rest` tail.
def xal_tgen_stub_p(st, nm: str, ar: int) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    al_bool((not al_truthy(xal_tgen_has_rest_p(nth(2, st))))) and
                                    al_bool(al_num_eq(xal_xif_param_count(nth(2, st), 0), ar))
                                )
                                if al_truthy(xal_xif_proper_list_p(nth(2, st)))
                                else None
                            )
                            if al_truthy((
                                lambda hdr:
                                    (
                                        True
                                        if (symbolp(hdr) and (not (hdr is None)) and al_equal(string_downcase(str(hdr)), nm))
                                        else (
                                            (
                                                (
                                                    (
                                                        (xal_xif_sym_list_p(tail(hdr)) if al_equal(string_downcase(str(head(hdr))), nm) else None)
                                                        if (not (head(hdr) is None))
                                                        else None
                                                    )
                                                    if symbolp(head(hdr))
                                                    else None
                                                )
                                                if al_truthy(xal_xif_proper_list_p(hdr))
                                                else None
                                            )
                                            if pairp(hdr)
                                            else None
                                        )
                                    )
                            )(nth(1, st)))
                            else None
                        )
                        if al_truthy(xal_tgen_stub_tail_p(tail(tail(tail(st)))))
                        else None
                    )
                    if (xal_list_len(st) >= 4)
                    else None
                )
                if al_eq(head(st), sym("defun"))
                else None
            )
            if al_truthy(xal_xif_proper_list_p(st))
            else None
        )
        if pairp(st)
        else None
    )

# Whether a parameter list carries an `&rest` marker.
def xal_tgen_has_rest_p(ps) -> bool:
    if (not pairp(ps)):
        return None
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), "&rest")):
        return True
    else:
        return xal_tgen_has_rest_p(tail(ps))

# Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln.
def xal_tgen_valid_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                xal_tgen_frees_p(nth(5, f))
                                if al_truthy(xal_tgen_links_p(nth(4, f), xal_tgen_mod_of(nth(1, f))))
                                else None
                            )
                            if al_truthy(xal_tgen_def_p(nth(3, f), nth(1, f)))
                            else None
                        )
                        if ((nth(2, f) is None) or al_eq(nth(2, f), True))
                        else None
                    )
                    if al_truthy(xal_tgen_name_p(nth(1, f)))
                    else None
                )
                if al_num_eq(xal_list_len(f), 6)
                else None
            )
            if al_truthy(xal_xif_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# The free-reference list: a proper list of published names.
def xal_tgen_frees_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xal_tgen_name_p(head(xs)))):
        return xal_tgen_frees_p(tail(xs))
    else:
        return None

# Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
# parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
def xal_tgen_forms(metas: XalStrlist, acc: list[Any]) -> list[Any]:
    if (metas is None):
        return acc
    else:
        return xal_tgen_forms(tail(metas), (
            (
                lambda r:
                    (
                        cons(head(al_at(r, 1)), acc)
                        if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)))
                        else acc
                    )
            )(try_parse_lisp(head(metas)))
            if al_truthy(string_eq_at(head(metas), 0, "(__xa_tgen_meta"))
            else xal_xu_tgen_forms(head(metas), acc)
        ))

# Adds every string of a list to a set unless `self` (the caller's own definitions) holds it.
def xal_tgen_add_names(xs, self: XalStrset, acc: XalStrset) -> XalStrset:
    if (not pairp(xs)):
        return acc
    elif (head(xs) in self):
        return xal_tgen_add_names(tail(xs), self, acc)
    else:
        return xal_tgen_add_names(tail(xs), self, map_put(acc, head(xs), True))

# Adds the link-list names of one record to a set unless `self` holds them.
def xal_tgen_add_links(ls, self: XalStrset, acc: XalStrset) -> XalStrset:
    if (not pairp(ls)):
        return acc
    elif (nth(0, head(ls)) in self):
        return xal_tgen_add_links(tail(ls), self, acc)
    else:
        return xal_tgen_add_links(tail(ls), self, map_put(acc, nth(0, head(ls)), True))

# The candidate references the imported templates of a record list add to a caller: each record's free
# references and linked functions, never a name the caller defines itself (a caller definition must not be
# overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
def xal_tgen_tokens(fs: list[Any], self: XalStrset, acc: XalStrset) -> XalStrset:
    if (fs is None):
        return acc
    else:
        return xal_tgen_tokens(tail(fs), self, xal_tgen_add_links(nth(4, head(fs)), self, xal_tgen_add_names(nth(5, head(fs)), self, acc)))

# Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape.
def xal_tgen_ext_val(e) -> Any:
    ar = nth(1, e)
    um = nth(2, e)
    cm = nth(3, e)
    if (cm > 0):
        return cons(ar, cons(um, cm))
    elif (um > 0):
        return cons(ar, um)
    else:
        return ar

# Map of the externs the link lists of a record list declare, `name -> extern value`.
def xal_tgen_link_map(fs: list[Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (fs is None):
        return acc
    else:
        return xal_tgen_link_map(tail(fs), xal_tgen_link_map_one(nth(4, head(fs)), acc))

# Adds one record's link-list entries to an extern map.
def xal_tgen_link_map_one(ls, acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(ls)):
        return acc
    else:
        return xal_tgen_link_map_one(tail(ls), map_put(acc, nth(0, head(ls)), xal_tgen_ext_val(head(ls))))

# Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
# pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
# grows `toks`). Returns (vec mods sigs toks forms).
def xal_tgen_extend(self: int, ictx: list[Any], mods, sigs, toks: XalStrset, rounds: int, own: XalStrset) -> list[Any]:
    fs = xal_tgen_forms(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), None)
    ntoks = xal_tgen_tokens(fs, own, toks)
    if ((fs is None) or al_num_eq(al_len(ntoks), al_len(toks)) or (rounds > 64)):
        return [mods, sigs, ntoks, fs]
    else:
        bin = xal_xif_names_bin(xal_sort_str_list(map_keys(ntoks)), None)
        r = xal_xif_scan_cands(bin, 0, al_len(bin), self, ictx, mods, sigs)
        seed = xal_xif_closure_seed(
            map_keys(al_at(r, 1)),
            al_at(ictx, 2),
            map_keys(al_at(r, 0)),
            al_at(ictx, 0),
            None
        )
        m2 = xal_xif_meta_closure(seed, self, ictx, al_at(r, 0))
        return xal_tgen_extend(self, ictx, m2, al_at(r, 1), ntoks, al_wrap((rounds + 1)), own)

# Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
# names it both references and defines itself (public, `def-` and module members alike).
def xal_tgen_bin_names(bin: str, pos: int, n: int, acc) -> XalStrset:
    if (pos >= n):
        return acc
    else:
        nm, np = xal_read_str_at(bin, pos)
        return xal_tgen_bin_names(bin, np, n, map_put(acc, nm, True))

# Adds the extern entries of a template link map that a unit's externs alist does not already carry.
def xal_tgen_add_externs(exts: list[XalStranypair], lm: dict[str, Any]) -> list[XalStranypair]:
    if al_num_eq(al_len(lm), 0):
        return exts
    else:
        have = xal_tgen_ext_names(exts, {})
        return xal_tgen_add_externs_loop(map_keys(lm), lm, have, exts)

# The names of an externs alist.
def xal_tgen_ext_names(exts: list[XalStranypair], acc: XalStrset) -> XalStrset:
    if (exts is None):
        return acc
    else:
        return xal_tgen_ext_names(tail(exts), map_put(acc, head(head(exts)), True))

# Appends every link-map entry whose name `have` lacks.
def xal_tgen_add_externs_loop(ks: XalStrlist, lm: dict[str, Any], have: XalStrset, acc: list[XalStranypair]) -> list[XalStranypair]:
    if (ks is None):
        return acc
    else:
        return xal_tgen_add_externs_loop(tail(ks), lm, have, (acc if (head(ks) in have) else cons(cons(head(ks), lm.get(head(ks))), acc)))

# A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
# or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
# it identically from one published template and the manifest's single impl per `(trait, type)`.
def xal_comdat_sym_p(sym_2: str) -> bool:
    return (
        al_bool((string_find(sym_2, "__xat_", 0) >= 0))
        if al_truthy(al_or(string_eq_at(sym_2, 0, "xfn:"), lambda: string_eq_at(sym_2, 0, "xclo:")))
        else None
    )

# Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key).
def xal_dup_sym_fn(sym_2: str) -> str:
    return string_downcase(al_sub(sym_2, (4 if al_truthy(string_eq_at(sym_2, 0, "xfn:")) else 5), al_len(sym_2)))

# Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it.
def xal_comdat_agree_p(sym_2: str, a: list[Any], b: list[Any]) -> bool:
    fn = xal_dup_sym_fn(sym_2)
    return (
        (
            al_equal((xal_unpack_u64_map(al_at(a, 18))).get(fn), (xal_unpack_u64_map(al_at(b, 18))).get(fn)) and
            al_equal((xal_unpack_u64_map(al_at(a, 16))).get(fn), (xal_unpack_u64_map(al_at(b, 16))).get(fn))
        )
        if al_truthy(xal_t18c_comdat_bor_agree_p(fn, a, b))
        else None
    )

# Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
# for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
# records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
# a name no function can take, so every object format and cache path carries it unchanged.
def xal_comdat_ident_p(sym_2: str, a: list[Any], b: list[Any]) -> bool:
    k = ("__xat_gid:" + xal_dup_sym_fn(sym_2))
    ia = (xal_unpack_u64_map(al_at(a, 18))).get(k)
    ib = (xal_unpack_u64_map(al_at(b, 18))).get(k)
    return (al_bool((not (ia is None))) and (al_bool((not (ib is None))) and al_equal(ia, ib)))

# Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far.
def xal_dup_syms_bin(bin: str, pos: int, n: int, idx: int, obj: list[Any], owners: XalIntmap, objs: XalIdxvecmap) -> list[Any]:
    if (pos >= n):
        return [owners, None]
    else:
        slen = xal_read_u32_at(bin, al_wrap((pos + 4)))
        s0 = al_wrap((pos + 8))
        sym_2 = xal_read_slice_at(bin, s0, slen, "def sym")
        prev = (
            owners.get(sym_2)
            if (al_truthy(string_eq_at(sym_2, 0, "xfn:")) or al_truthy(string_eq_at(sym_2, 0, "xclo:")))
            else None
        )
        if ((prev is None) or al_num_eq(prev, idx)):
            return xal_dup_syms_bin(bin, al_wrap((s0 + slen)), n, idx, obj, (
                map_put(owners, sym_2, idx)
                if (al_truthy(string_eq_at(sym_2, 0, "xfn:")) or al_truthy(string_eq_at(sym_2, 0, "xclo:")))
                else owners
            ), objs)
        elif (not al_truthy(xal_comdat_sym_p(sym_2))):
            return [
                owners,
                ("Link error: symbol " + sym_2 + " is defined by both units " + al_at(objs.get(prev), 0) + " and " + al_at(obj, 0))
            ]
        elif (not al_truthy(xal_comdat_agree_p(sym_2, objs.get(prev), obj))):
            return [
                owners,
                ("Link error: template instance " + sym_2 + " has different capability or uniqueness exports in units " + al_at(objs.get(prev), 0) + " and " + al_at(obj, 0))
            ]
        elif (not al_truthy(xal_comdat_ident_p(sym_2, objs.get(prev), obj))):
            return [
                owners,
                ("Link error: generated symbol " + sym_2 + " differs between " + al_at(objs.get(prev), 0) + " and " + al_at(obj, 0))
            ]
        else:
            return xal_dup_syms_bin(bin, al_wrap((s0 + slen)), n, idx, obj, owners, objs)

# Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`).
def xal_dup_syms_loop(iobjs: list[XalIdxobjpair], owners: XalIntmap, objs: XalIdxvecmap) -> Any:
    if (iobjs is None):
        return None
    else:
        idx = head(head(iobjs))
        obj = tail(head(iobjs))
        if (al_truthy(al_at(obj, 2)) or (not al_truthy(xal_obj_has_local_pfx(al_at(obj, 0))))):
            return xal_dup_syms_loop(tail(iobjs), owners, objs)
        else:
            objs1 = map_put(objs, idx, obj)
            r1 = xal_dup_syms_bin(al_at(obj, 7), 0, al_len(al_at(obj, 7)), idx, obj, owners, objs1)
            r2 = (
                r1
                if al_truthy(al_at(r1, 1))
                else xal_dup_syms_bin(al_at(obj, 15), 0, al_len(al_at(obj, 15)), idx, obj, al_at(r1, 0), objs1)
            )
            if al_truthy(al_at(r2, 1)):
                return al_at(r2, 1)
            else:
                return xal_dup_syms_loop(tail(iobjs), al_at(r2, 0), objs1)

# Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
# exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
# Returns an error string or nil.
def xal_check_dup_syms(iobjs: list[XalIdxobjpair]) -> Any:
    return xal_dup_syms_loop(iobjs, {}, {})

# Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0.
def xal_stub_cap_mask(stub) -> int:
    n = (xal_list_len(stub) if al_truthy(xal_xif_proper_list_p(stub)) else 0)
    c = (nth(al_wrap((n - 2)), stub) if (n >= 5) else None)
    if al_truthy(xal_tgen_bang_p(c)):
        return xal_cap_tok_mask(string_downcase(str(c)))
    elif (pairp(c) and al_truthy(xal_tgen_cap_spec_p(c))):
        return xal_stub_cap_list_mask(c, 0)
    else:
        return 0

# Sum of the masks of a list of `!cap` symbols.
def xal_stub_cap_list_mask(cs, acc: int) -> int:
    if (cs is None):
        return acc
    else:
        return xal_stub_cap_list_mask(tail(cs), (acc | xal_cap_tok_mask(string_downcase(str(head(cs))))))

# Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
# lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
# the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
def xal_xif_seed_impl_caps(names: XalStrlist, smap: XalVecmap, cmap: XalIntmap) -> XalIntmap:
    if (names is None):
        return cmap
    else:
        nm = head(names)
        return xal_xif_seed_impl_caps(tail(names), smap, (
            (
                lambda r:
                    (
                        lambda st:
                            (
                                lambda cm:
                                    (map_put(cmap, nm, cm) if (cm > 0) else cmap)
                            )((0 if (st is None) else xal_stub_cap_mask(st)))
                    )((head(al_at(r, 1)) if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))) else None))
            )(try_parse_lisp(al_at(smap.get(nm), 2)))
            if (al_truthy(string_eq_at(nm, 0, "__xat_impl_")) and (not (nm in cmap)))
            else cmap
        ))

# Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
# generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
# time like a top-level `def`, but only the `def` reaches the source scan's override set.
def xal_sig_stdlib_overrides(i: int, n: int, imap: XalIdxvecmap, std: XalIntmap, acc: XalStrset) -> XalStrset:
    if (i >= n):
        return acc
    else:
        return xal_sig_stdlib_overrides(al_wrap((i + 1)), n, imap, std, xal_sig_overrides_of(al_at(imap.get(i), 2), std, acc))

# One unit's signature loop of `xal-sig-stdlib-overrides`.
def xal_sig_overrides_of(sigs: XalVeclist, std: XalIntmap, acc: XalStrset) -> XalStrset:
    if (sigs is None):
        return acc
    else:
        low = string_downcase(al_at(head(sigs), 0))
        return xal_sig_overrides_of(tail(sigs), std, (map_put(acc, low, True) if (low in std) else acc))

# Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
# own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
# so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
def xal_sig_override_sigs(names: XalStrlist, smap: XalVecmap, ovr: XalStrset, sovr: XalStrset, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap):
    if (names is None):
        return (gmap, umap, cmap)
    else:
        nm = head(names)
        low = string_downcase(nm)
        if ((low in ovr) and (not (low in sovr))):
            return xal_sig_override_sigs(tail(names), smap, ovr, sovr, map_put(gmap, nm, al_at(smap.get(nm), 1)), (map_del(umap, nm) if (nm in umap) else umap), xal_t18c_del_bor((map_del(cmap, nm) if (nm in cmap) else cmap), nm))
        else:
            return xal_sig_override_sigs(tail(names), smap, ovr, sovr, gmap, umap, cmap)

# Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`.
# local
def xal_coff_u32be(v: int) -> str:
    return xal_bytes_of([((v >> 24) & 255), ((v >> 16) & 255), ((v >> 8) & 255), (v & 255)])

# Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table).
# local
def xal_coff_x64_valid_p(bs: str) -> bool:
    n = al_len(bs)
    if (n < 20):
        return None
    else:
        mach = xal_elf_u16le(bs, 0)
        sym_off = xal_u32_le(bs, 8)
        nsyms = xal_u32_le(bs, 12)
        return (
            al_bool(al_num_eq(mach, 34404)) and
            (
                al_bool(al_num_eq(sym_off, 0)) or
                (al_bool((sym_off >= 20)) and al_bool((al_wrap((sym_off + al_wrap((nsyms * 18)))) <= n)))
            )
        )

# Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`).
# local
def xal_coff_sym_name(bs: str, pos: int, strtab_off: int, strtab_end: int) -> str:
    if al_num_eq(xal_u32_le(bs, pos), 0):
        rel = xal_u32_le(bs, al_wrap((pos + 4)))
        soff = al_wrap((strtab_off + rel))
        if ((rel < 4) or (soff >= strtab_end)):
            return ""
        else:
            nul = bytes_find_byte_in(bs, soff, strtab_end, 0)
            return al_sub(bs, soff, (nul if (nul >= soff) else strtab_end))
    else:
        lim = al_wrap((pos + 8))
        nul = bytes_find_byte_in(bs, pos, lim, 0)
        return al_sub(bs, pos, (nul if (nul >= pos) else lim))

# Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
# and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
# local
def xal_coff_ext_syms_go(bs: str, sym_off: int, nsyms: int, strtab_off: int, strtab_end: int, idx: int, seen_rel: dict[int, bool], seen_nm: XalStrset, rem: int, acc: XalStrlist) -> XalStrlist:
    if ((idx >= nsyms) or (rem <= 0)):
        return reverse(acc)
    else:
        pos = al_wrap((sym_off + al_wrap((idx * 18))))
        sec = xal_elf_u16le(bs, al_wrap((pos + 12)))
        sclass = al_at(bs, al_wrap((pos + 16)))
        naux = al_at(bs, al_wrap((pos + 17)))
        next_idx = al_wrap((idx + al_wrap((1 + naux))))
        if ((sec > 0) and (sec < 32768) and al_num_eq(sclass, 2)):
            if al_num_eq(xal_u32_le(bs, pos), 0):
                rel = xal_u32_le(bs, al_wrap((pos + 4)))
                soff = al_wrap((strtab_off + rel))
                if ((rel < 4) or (soff >= strtab_end) or (rel in seen_rel)):
                    return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, rem, acc)
                else:
                    nul = bytes_find_byte_in(bs, soff, strtab_end, 0)
                    s1 = (nul if (nul >= soff) else strtab_end)
                    slen = al_wrap((s1 - soff))
                    seen_rel1 = map_put(seen_rel, rel, True)
                    if ((slen <= 0) or (slen > rem)):
                        return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, seen_nm, (0 if (slen > rem) else rem), acc)
                    else:
                        nm = al_sub(bs, soff, s1)
                        if (nm in seen_nm):
                            return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, seen_nm, rem, acc)
                        else:
                            return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel1, map_put(seen_nm, nm, True), al_wrap((rem - slen)), cons(nm, acc))
            else:
                nm = xal_coff_sym_name(bs, pos, strtab_off, strtab_end)
                if ((al_len(nm) <= 0) or (nm in seen_nm) or (al_len(nm) > rem)):
                    return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, (0 if (al_len(nm) > rem) else rem), acc)
                else:
                    return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, map_put(seen_nm, nm, True), al_wrap((rem - al_len(nm))), cons(nm, acc))
        else:
            return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, next_idx, seen_rel, seen_nm, rem, acc)

# Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`.
# local
def xal_coff_ext_syms_loop(bs: str, sym_off: int, nsyms: int, strtab_off: int, strtab_end: int, idx: int, acc: XalStrlist) -> XalStrlist:
    return xal_coff_ext_syms_go(bs, sym_off, nsyms, strtab_off, strtab_end, idx, {}, {}, al_wrap((al_wrap((al_len(bs) * 2)) + 65536)), acc)

# Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers.
# local
def xal_coff_sp_pad(s: str, w: int, acc: XalStrlist) -> str:
    n = al_len(s)
    if (n >= w):
        return al_sub(s, 0, w)
    elif al_num_eq(al_wrap((n + xal_list_len(acc))), w):
        return (s + bytes_concat(acc))
    else:
        return xal_coff_sp_pad(s, w, cons(" ", acc))

# Format a 60-byte standard `ar` member header for COFF `.lib` archives.
# local
def xal_coff_ar_hdr(name: str, sz: int, mode: str) -> str:
    return (xal_coff_sp_pad(name, 16, None) + "0           " + "0     " + "0     " + xal_coff_sp_pad(mode, 8, None) + xal_coff_sp_pad(str(sz), 10, None) + "`\n")

# Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table.
# local
def xal_coff_rep_off(off_b: str, cnt: int, acc: XalStrlist) -> str:
    if (cnt <= 0):
        return bytes_concat(acc)
    else:
        return xal_coff_rep_off(off_b, al_wrap((cnt - 1)), cons(off_b, acc))

# Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table.
# local
def xal_coff_nul_join(syms: XalStrlist, acc: XalStrlist) -> str:
    if (syms is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_coff_nul_join(tail(syms), cons(bytes_byte(0), cons(head(syms), acc)))

# Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`).
# local
def xal_coff_lib_pack(member_name: str, obj_bytes: str) -> str:
    n = al_len(obj_bytes)
    sym_off = xal_u32_le(obj_bytes, 8)
    nsyms = xal_u32_le(obj_bytes, 12)
    strtab_off = al_wrap((sym_off + al_wrap((nsyms * 18))))
    strtab_sz = (xal_u32_le(obj_bytes, strtab_off) if (al_wrap((strtab_off + 4)) <= n) else 0)
    strtab_end = (
        strtab_off
        if (strtab_sz < 4)
        else (lambda e: (e if (e < n) else n))(al_wrap((strtab_off + strtab_sz)))
    )
    syms = (
        xal_coff_ext_syms_loop(obj_bytes, sym_off, nsyms, strtab_off, strtab_end, 0, None)
        if ((sym_off > 0) and (nsyms > 0))
        else None
    )
    cnt = xal_list_len(syms)
    str_tbl = xal_coff_nul_join(syms, None)
    toc_len = al_wrap((4 + al_wrap((al_wrap((cnt * 4)) + al_len(str_tbl)))))
    toc_pad = ("\n" if al_num_eq((toc_len & 1), 1) else "")
    mem_off = al_wrap((68 + al_wrap((toc_len + al_len(toc_pad)))))
    toc_body = (xal_coff_u32be(cnt) + xal_coff_rep_off(xal_coff_u32be(mem_off), cnt, None) + str_tbl)
    obj_pad = ("\n" if al_num_eq((n & 1), 1) else "")
    return bytes_concat(
        [
            "!<arch>\n",
            xal_coff_ar_hdr("/", toc_len, "0"),
            toc_body,
            toc_pad,
            xal_coff_ar_hdr((member_name + "/"), n, "100644"),
            obj_bytes,
            obj_pad
        ]
    )

# Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets.
# local
def xal_ext_obj_argv(comp_bin: str, target: str, tc_mode: str, in_flag: str, in_val: str, out_obj: str, cwd: str, dbg_srcs: XalStrlist) -> XalStrlist:
    is_ios = (al_equal(target, "aarch64-apple-ios") or al_equal(target, "aarch64-apple-ios-sim"))
    b0 = append(
        [comp_bin, "--call", "xa-compile-air-obj-cli", "--", "--target", target],
        (["--lib", "--out-obj", out_obj] if al_truthy(is_ios) else ["--out-obj", out_obj])
    )
    b1 = (append(b0, ["-O2"]) if al_truthy(xal_o2_mode_p(tc_mode)) else append(b0, ["-O1"]))
    b2 = (append(b1, ["--strict-types"]) if (string_find(tc_mode, "strict", 0) >= 0) else (append(b1, ["--no-typecheck"]) if (string_find(tc_mode, "notc", 0) >= 0) else b1))
    b3 = (append(b2, ["--verify-ir"]) if (string_find(tc_mode, "verify-ir", 0) >= 0) else b2)
    b4 = (
        append(b3, ["--fp-contract=fast"])
        if (string_find(tc_mode, "+fp-contract=fast", 0) >= 0)
        else b3
    )
    lse = (xal_a64_lse_dd_flag(tc_mode) if al_truthy(is_ios) else None)
    dp = (xal_a64_dp_dd_flag(tc_mode) if al_truthy(is_ios) else None)
    b5 = (append(b4, [lse]) if al_truthy(lse) else b4)
    b6 = (append(b5, [dp]) if al_truthy(dp) else b5)
    dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs)
    b7 = (append(b6, dflags) if al_truthy(dflags) else b6)
    return append(b7, [in_flag, in_val])

# Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
# TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
# local
# !caps: (!io !fs !exec !try)
def xal_ext_ensure_obj(target: str, topo_idxs: list[int], fvec: list[Any], ord_hashes: XalStrlist, src_map: Any, compiler: list[Any], tc_mode: str, cache_dir: str):
    is_win = al_equal(target, "x86_64-pc-windows-msvc")
    comp_key = al_at(compiler, 1)
    dbg_p = xal_dbg_mode_p(tc_mode)
    cwd = (xal_dbg_cwd() if al_truthy(dbg_p) else "")
    abs_paths = (
        xal_dbg_abs_paths(cwd, xal_macho_idx_field(topo_idxs, fvec, 1, None), None)
        if al_truthy(dbg_p)
        else None
    )
    dbg_srcs = (reverse(abs_paths) if al_truthy(dbg_p) else None)
    okey = (
        xal_hash16_multi(
            cons(
                "ext-obj-dbg-v1",
                cons(comp_key, cons(target, cons(tc_mode, cons(cwd, append(abs_paths, ord_hashes)))))
            )
        )
        if al_truthy(dbg_p)
        else xal_hash16_multi(cons("ext-obj-v1", cons(comp_key, cons(target, cons(tc_mode, ord_hashes)))))
    )
    pfx = ("coff_" if al_truthy(is_win) else "ios_")
    ext = (".obj" if al_truthy(is_win) else ".o")
    dom = ("COFF-OBJ-V1\n" if al_truthy(is_win) else "IOS-OBJ-V1\n")
    obj_path = xal_path_join(cache_dir, (pfx + okey + ext))
    sha_path = xal_path_join(cache_dir, (pfx + okey + ".sha256"))
    c_obj = xal_read_input(obj_path)
    c_sha = xal_read_input(sha_path)
    valid_c = (
        (xal_coff_x64_valid_p(c_obj) if al_truthy(is_win) else xal_macho_arm64_valid_p(c_obj))
        if stringp(c_obj)
        else None
    )
    hit_p = (
        (stringp(c_sha) and al_equal(xal_sha256_hex((dom + okey + "\n" + c_obj)), c_sha))
        if al_truthy(valid_c)
        else None
    )
    if al_truthy(hit_p):
        return (obj_path, c_obj, True, None)
    else:
        snap0 = al_at(compiler, 0)
        comp_bytes = al_vec_get_or(compiler, 7, None)
        comp_bin = (snap0 if (stringp(snap0) and (al_len(snap0) > 0)) else (xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) if stringp(comp_bytes) else None))
        if (comp_bin is None):
            return (None, None, None, ("Cannot materialize private compiler snapshot for " + target + " build"))
        else:
            tmp_tag = str(sys_time_ns())
            stage_dir = (obj_path + ".src." + tmp_tag)
            if (not al_truthy(sys_mkdir(stage_dir))):
                return (None, None, None, ("Cannot create private source staging directory: " + stage_dir))
            else:
                staged_paths, serr = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, 0, None)
                if al_truthy(serr):
                    xal_macho_unlink_list(staged_paths)
                    xal_rm_empty_stage(stage_dir)
                    return (None, None, None, serr)
                else:
                    tmp_obj = (obj_path + ".tmp." + tmp_tag)
                    single_p = (pairp(staged_paths) and al_bool((tail(staged_paths) is None)))
                    tmp_man = (None if al_truthy(single_p) else (obj_path + ".man." + tmp_tag))
                    _wm = (
                        bytes_write_file(bytes_concat(xal_macho_man_lines(staged_paths, None)), tmp_man, 384)
                        if al_truthy(tmp_man)
                        else None
                    )
                    argv = xal_ext_obj_argv(comp_bin, target, tc_mode, ("--aln-manifest" if al_truthy(tmp_man) else "--file"), (tmp_man if al_truthy(tmp_man) else head(staged_paths)), tmp_obj, cwd, dbg_srcs)
                    ex = sys_exec(argv, "")
                    if al_truthy(tmp_man):
                        sys_unlink(tmp_man)
                    xal_macho_unlink_list(staged_paths)
                    xal_rm_empty_stage(stage_dir)
                    if (not al_num_eq(head(ex), 0)):
                        sys_unlink(tmp_obj)
                        return (None, None, None, (target + " object compile failed: " + nth(2, ex) + head(tail(ex))))
                    else:
                        bs = xal_read_input(tmp_obj)
                        if (not (stringp(bs) and
                            al_truthy((xal_coff_x64_valid_p(bs) if al_truthy(is_win) else xal_macho_arm64_valid_p(bs))))):
                            sys_unlink(tmp_obj)
                            return (None, None, None, ("Invalid object emitted for " + target))
                        else:
                            dig = xal_sha256_hex((dom + okey + "\n" + bs))
                            tmp_sha = (sha_path + ".tmp." + tmp_tag)
                            ch_ok = al_bool(al_num_eq(head(sys_exec(["/bin/chmod", "0600", tmp_obj], "")), 0))
                            pub_ok = (
                                (
                                    (sys_rename(tmp_sha, sha_path) if al_truthy(sys_rename(tmp_obj, obj_path)) else None)
                                    if al_truthy(bytes_write_file(dig, tmp_sha, 384))
                                    else None
                                )
                                if al_truthy(ch_ok)
                                else None
                            )
                            if al_truthy(pub_ok):
                                return (obj_path, bs, None, None)
                            else:
                                xa_try((lambda : sys_unlink(tmp_obj)))
                                xa_try((lambda : sys_unlink(tmp_sha)))
                                return (None, None, None, ("Cannot publish cached object: " + obj_path))

# Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries.
# local
def xal_ext_link_plan_json(target: str, out_path: str, obj_path: str, parse_hits: int, parse_misses: int, obj_hit: bool, dbg_p: bool) -> str:
    cmd = (["clang", "-arch", "arm64", "-mios-version-min=17.0", "-Wl,-dead_strip", out_path] if al_equal(target, "aarch64-apple-ios") else (["clang", "-arch", "arm64", "-mios-simulator-version-min=17.0", "-Wl,-dead_strip", out_path] if al_equal(target, "aarch64-apple-ios-sim") else ([
        "lld-link",
        "/nologo",
        "/debug:dwarf",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
    ] if al_truthy(dbg_p) else [
        "lld-link",
        "/nologo",
        "/subsystem:console",
        out_path,
        "kernel32.lib",
        "ws2_32.lib",
        "bcrypt.lib",
        "libcmt.lib"
    ])))
    return bytes_concat(
        [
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
            str(parse_hits),
            ",\n",
            "  \"mod_parse_misses\": ",
            str(parse_misses),
            ",\n",
            "  \"obj_hit\": ",
            ("true" if al_truthy(obj_hit) else "false"),
            ",\n",
            "  \"debug\": ",
            ("true" if al_truthy(dbg_p) else "false"),
            "\n",
            "}\n"
        ]
    )

# Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
# Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
# !caps: (!io !fs !exec !actors !try)
def xal_build_ext_target_manifest(target: str, manifest_path: str, out_path: str, compiler: list[Any], cache_dir: str, wb_pair: XalIntpair, t_tot0: int):
    nw = (xal_default_workers() if (head(wb_pair) <= 0) else head(wb_pair))
    comp_key = al_at(compiler, 1)
    compiler_label = al_at(compiler, 2)
    key_path = al_vec_get_or(compiler, 5, None)
    staging_dir = al_vec_get_or(compiler, 6, None)
    stage_info = al_vec_get_or(compiler, 8, None)
    pre_upaths = al_vec_get_or(compiler, 9, None)
    tc_mode = al_vec_get_or(compiler, 10, "")
    acr_m = xal_acr_mode_of(tc_mode)
    is_win = al_equal(target, "x86_64-pc-windows-msvc")
    t_scan0 = sys_time_ns()
    if (not al_equal(acr_m, "")):
        return xal_fail_staged(
            stage_info,
            ("--acr / --acr-coop is not supported on --target " + target + " in alien-link")
        )
    else:
        user_paths, merr = ((pre_upaths, None) if al_truthy(pre_upaths) else xal_read_manifest(manifest_path))
        if al_truthy(merr):
            return xal_fail_staged(stage_info, merr)
        else:
            plan_p = (out_path + (".win64-link.json" if al_truthy(is_win) else ".ios-link.json"))
            plan_err = xal_macho_plan_safe_err(
                plan_p,
                cache_dir,
                key_path,
                staging_dir,
                compiler_label,
                manifest_path,
                user_paths
            )
            if al_truthy(plan_err):
                return xal_fail_staged(stage_info, plan_err)
            else:
                fstats, src_map, ferr = xal_hash_all_sources_with_srcs(user_paths, nw)
                if al_truthy(ferr):
                    return xal_fail_staged(stage_info, ferr)
                else:
                    fvec = vec(*fstats)
                    n_user = al_len(fvec)
                    metas, mod_owner, parse_hits, parse_misses = xal_macho_load_metas_loop(0, n_user, fvec, src_map, comp_key, cache_dir, None, {}, 0, 0)
                    scan_ns = al_wrap((sys_time_ns() - t_scan0))
                    t_comp0 = sys_time_ns()
                    topo_idxs = xal_macho_topo_all(0, n_user, metas, mod_owner, {}, None)
                    ord_hashes = xal_macho_idx_field(topo_idxs, fvec, 4, None)
                    obj_path, obj_bytes, obj_hit, oerr = xal_ext_ensure_obj(target, topo_idxs, fvec, ord_hashes, src_map, compiler, tc_mode, cache_dir)
                    if al_truthy(oerr):
                        return xal_fail_staged(stage_info, oerr)
                    else:
                        comp_ns = al_wrap((sys_time_ns() - t_comp0))
                        t_lnk0 = sys_time_ns()
                        ar_bytes = (
                            xal_coff_lib_pack("app.obj", obj_bytes)
                            if al_truthy(is_win)
                            else xal_bsd_ar_pack("app.o", obj_bytes)
                        )
                        plan_json = xal_ext_link_plan_json(target, out_path, obj_path, parse_hits, parse_misses, obj_hit, xal_dbg_mode_p(tc_mode))
                        link_err = xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info)
                        if al_truthy(link_err):
                            return xal_fail_staged(stage_info, link_err)
                        else:
                            lnk_ns = al_wrap((sys_time_ns() - t_lnk0))
                            tot_ns = al_wrap((sys_time_ns() - t_tot0))
                            out_bs = al_or(xal_read_input(out_path), lambda: "")
                            out_sz = al_len(out_bs)
                            xal_cleanup_stage_info(stage_info)
                            return ([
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
                                al_wrap((al_wrap((scan_ns + 50000)) // 100000)),
                                al_wrap((al_wrap((comp_ns + 50000)) // 100000)),
                                0,
                                al_wrap((al_wrap((lnk_ns + 50000)) // 100000)),
                                al_wrap((al_wrap((tot_ns + 50000)) // 100000)),
                                out_sz,
                                al_len(obj_bytes),
                                0,
                                0,
                                0,
                                0,
                                0,
                                target,
                                plan_p
                            ], None)

# True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag.
def xal_dbg_mode_p(tc_mode: str) -> bool:
    return al_bool((string_find(tc_mode, "+dbg", 0) >= 0))

# Decode a hex-encoded byte string `s` from `i` to `n`.
# local
def xal_dbg_hex_decode(s: str, i: int, n: int, acc: XalStrlist) -> str:
    if (al_wrap((i + 1)) >= n):
        return bytes_concat(reverse(acc))
    else:
        hi = xal_hex_nib(al_at(s, i))
        lo = xal_hex_nib(al_at(s, al_wrap((i + 1))))
        if ((hi < 0) or (lo < 0)):
            return bytes_concat(reverse(acc))
        else:
            return xal_dbg_hex_decode(s, al_wrap((i + 2)), n, cons(bytes_byte((al_wrap((hi << 4)) | lo)), acc))

# Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order.
# local
def xal_dbg_extract_maps(tc_mode: str, pos: int, acc: list[XalStrpair]) -> list[XalStrpair]:
    hit = string_find(tc_mode, "+dmap:", pos)
    if (hit < 0):
        return reverse(acc)
    else:
        hs = al_wrap((hit + 6))
        nxt = string_find(tc_mode, "+", hs)
        he = (al_len(tc_mode) if (nxt < 0) else nxt)
        raw = xal_dbg_hex_decode(al_sub(tc_mode, hs, he), 0, al_wrap((he - hs)), None)
        eqp = string_find(raw, "=", 0)
        acc2 = (
            cons(cons(al_sub(raw, 0, eqp), al_sub(raw, al_wrap((eqp + 1)), al_len(raw))), acc)
            if (eqp > 0)
            else acc
        )
        return xal_dbg_extract_maps(tc_mode, he, acc2)

# Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls.
# local
def xal_dbg_lisp_str_loop(s: str, i: int, n: int, acc: XalStrlist) -> str:
    if (i >= n):
        return ("\"" + bytes_concat(reverse(acc)) + "\"")
    else:
        c = al_at(s, i)
        return xal_dbg_lisp_str_loop(s, al_wrap((i + 1)), n, (cons("\\\\", acc) if al_num_eq(c, 92) else (cons("\\\"", acc) if al_num_eq(c, 34) else (cons("\\n", acc) if al_num_eq(c, 10) else (cons("\\r", acc) if al_num_eq(c, 13) else (cons("\\t", acc) if al_num_eq(c, 9) else (acc if ((c < 32) or al_num_eq(c, 127)) else cons(bytes_byte(c), acc))))))))

# Format a list of strings as an Alien string list literal `("a" "b" ...)`.
# local
def xal_dbg_lisp_slist(xs: XalStrlist, acc: XalStrlist) -> str:
    if (xs is None):
        return ("(" + bytes_concat(reverse(acc)) + ")")
    else:
        return xal_dbg_lisp_slist(tail(xs), cons(
            (("" if (acc is None) else " ") + xal_dbg_lisp_str_loop(head(xs), 0, al_len(head(xs)), None)),
            acc
        ))

# Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`.
# local
def xal_dbg_lisp_plist(ps: list[XalStrpair], acc: XalStrlist) -> str:
    if (ps is None):
        return ("(" + bytes_concat(reverse(acc)) + ")")
    else:
        p = head(ps)
        return xal_dbg_lisp_plist(tail(ps), cons(
            (("" if (acc is None) else " ") + "(" + xal_dbg_lisp_str_loop(head(p), 0, al_len(head(p)), None) + " . " + xal_dbg_lisp_str_loop(tail(p), 0, al_len(tail(p)), None) + ")"),
            acc
        ))

# Resolve the current working directory via `pwd`, falling back to `"/"`.
# local
# !caps: (!exec !try)
def xal_dbg_cwd() -> str:
    r = sys_exec(["pwd"], "")
    o = head(tail(r))
    if (al_num_eq(head(r), 0) and (al_len(o) > 1)):
        return al_sub(o, 0, al_wrap((al_len(o) - 1)))
    else:
        return "/"

# Make relative paths absolute against `cwd` while preserving manifest order.
# local
def xal_dbg_abs_paths(cwd: str, ps: XalStrlist, acc: XalStrlist) -> XalStrlist:
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        ap = (p if ((al_len(p) > 0) and al_num_eq(al_at(p, 0), 47)) else xal_path_join(cwd, p))
        return xal_dbg_abs_paths(cwd, tail(ps), cons(ap, acc))

# Collect source hashes from `fvec` in manifest order `0..n-1`.
# local
def xal_dbg_ordered_hashes(fvec: list[Any], i: int, n: int, acc: XalStrlist) -> XalStrlist:
    if (i >= n):
        return reverse(acc)
    else:
        return xal_dbg_ordered_hashes(fvec, al_wrap((i + 1)), n, cons(al_at(al_at(fvec, i), 4), acc))

# True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`).
# local
def xal_dbg_elf_valid_p(bs: Any) -> bool:
    return (
        stringp(bs) and
        (
            al_bool((al_len(bs) >= 64)) and
            (
                al_bool(al_num_eq(al_at(bs, 0), 127)) and
                (
                    al_bool(al_num_eq(al_at(bs, 1), 69)) and
                    (al_bool(al_num_eq(al_at(bs, 2), 76)) and al_bool(al_num_eq(al_at(bs, 3), 70)))
                )
            )
        )
    )

# Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`.
# local
def xal_dbg_compile_argv(comp_bin: str, target: str, tc_mode: str, man_path: str, out_elf: str, dbg_spec: str) -> XalStrlist:
    is_a64 = al_equal(target, "aarch64-linux")
    o2 = xal_o2_mode_p(tc_mode)
    acr = xal_acr_mode_of(tc_mode)
    vir = xal_verify_ir_mode_p(tc_mode)
    plus = string_find(tc_mode, "+", 0)
    tcm = (tc_mode if (plus < 0) else al_sub(tc_mode, 0, plus))
    entry = (("xa-acr-compile-a64-elf-opts" if al_truthy(is_a64) else "xa-acr-compile-elf-opts") if (not al_equal(acr, "")) else ("xa-compile-air-elf-verified" if al_truthy(vir) else ("xa-compile-air-a64-elf-dbg" if al_truthy(is_a64) else "xa-compile-air-m4b-elf-dbg")))
    args_s = (("(" + ("t " if al_truthy(o2) else "nil ") + ("nil " if al_equal(acr, "acr-coop") else "t ") + "nil \"all\" nil " + dbg_spec + ")") if (not al_equal(acr, "")) else (("(\"all\" t nil t " + ("t " if al_truthy(o2) else "nil ") + "nil nil " + ("t " if al_truthy(is_a64) else "nil ") + dbg_spec + ")") if al_truthy(vir) else ("(\"all\" t nil t " + ("t " if al_truthy(o2) else "nil ") + "nil nil " + dbg_spec + ")")))
    b0 = [comp_bin, "--call", entry, "--aln-manifest", man_path, "--args", args_s, "--out-elf", out_elf]
    b1 = (append(b0, ["--strict-types"]) if al_equal(tcm, "strict") else (append(b0, ["--no-typecheck"]) if al_equal(tcm, "notc") else b0))
    lse = (xal_a64_lse_dd_flag(tc_mode) if al_truthy(is_a64) else None)
    dp = (xal_a64_dp_dd_flag(tc_mode) if al_truthy(is_a64) else None)
    fpc = al_bool((string_find(tc_mode, "+fp-contract=fast", 0) >= 0))
    extra = append(
        (["--verify-ir"] if al_truthy(vir) else None),
        append(
            (["--fp-contract=fast"] if al_truthy(fpc) else None),
            append(([lse] if al_truthy(lse) else None), ([dp] if al_truthy(dp) else None))
        )
    )
    if al_truthy(extra):
        return append(b1, cons("--", extra))
    else:
        return b1

# Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache.
# local
# !caps: (!fs-ro !try)
def xal_dbg_hashes_match_p(ps: XalStrlist, hs: XalStrlist) -> bool:
    if (ps is None):
        return al_bool((hs is None))
    elif (hs is None):
        return None
    elif (xal_read_matching_source(head(ps), head(hs)) is None):
        return None
    else:
        return xal_dbg_hashes_match_p(tail(ps), tail(hs))

# Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`.
# local
def xal_dbg_patch_bss_size(bs: str, bss_size: int) -> str | None:
    return xal_dbg_patch_elf_bss_size(bs, bss_size)

# Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification.
# local
# !caps: (!io !fs !exec !try)
def xal_dbg_ensure_elf(target: str, abs_paths: XalStrlist, ord_hashes: XalStrlist, compiler: list[Any], tc_mode: str, bss_size: int, cache_dir: str, cwd: str):
    comp_key = al_at(compiler, 1)
    dkey = xal_hash16_multi(
        cons(
            "elf-dbg-v2",
            cons(
                comp_key,
                cons(target, cons(tc_mode, cons(str(bss_size), cons(cwd, append(abs_paths, ord_hashes)))))
            )
        )
    )
    elf_path = xal_path_join(cache_dir, ("elfdbg_" + dkey + ".elf"))
    sha_path = xal_path_join(cache_dir, ("elfdbg_" + dkey + ".sha256"))
    c_elf = xal_read_input(elf_path)
    c_sha = xal_read_input(sha_path)
    hit_p = (
        (stringp(c_sha) and al_equal(xal_sha256_hex(("ELF-DBG-V2\n" + dkey + "\n" + c_elf)), c_sha))
        if al_truthy(xal_dbg_elf_valid_p(c_elf))
        else None
    )
    if al_truthy(hit_p):
        return (c_elf, True, None)
    else:
        snap0 = al_at(compiler, 0)
        comp_bytes = al_vec_get_or(compiler, 7, None)
        comp_bin = (snap0 if (stringp(snap0) and (al_len(snap0) > 0)) else (xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) if stringp(comp_bytes) else None))
        if (comp_bin is None):
            return (None, None, "Cannot materialize private compiler snapshot for -g ELF64 build")
        else:
            tag = str(sys_time_ns())
            tmp_man = (elf_path + ".man." + tag)
            tmp_elf = (elf_path + ".tmp." + tag)
            tmp_sha = (sha_path + ".tmp." + tag)
            pmaps = xal_dbg_extract_maps(tc_mode, 0, None)
            dspec = ("(" + xal_dbg_lisp_str_loop(cwd, 0, al_len(cwd), None) + " " + xal_dbg_lisp_slist(reverse(abs_paths), None) + " () " + xal_dbg_lisp_plist(pmaps, None) + " nil)")
            wm_ok = bytes_write_file(bytes_concat(xal_macho_man_lines(abs_paths, None)), tmp_man, 384)
            if (not al_truthy(wm_ok)):
                xa_try((lambda : sys_unlink(tmp_man)))
                return (None, None, "Cannot write temporary manifest for -g ELF64 build")
            else:
                ex = sys_exec(xal_dbg_compile_argv(comp_bin, target, tc_mode, tmp_man, tmp_elf, dspec), "")
                xa_try((lambda : sys_unlink(tmp_man)))
                if (not al_num_eq(head(ex), 0)):
                    xa_try((lambda : sys_unlink(tmp_elf)))
                    return (None, None, ("-g ELF64 compile failed: " + nth(2, ex) + head(tail(ex))))
                elif (not al_truthy(xal_dbg_hashes_match_p(abs_paths, ord_hashes))):
                    xa_try((lambda : sys_unlink(tmp_elf)))
                    return (None, None, "Source changed during -g ELF64 build")
                else:
                    bs0 = xal_read_input(tmp_elf)
                    if (not al_truthy(xal_dbg_elf_valid_p(bs0))):
                        xa_try((lambda : sys_unlink(tmp_elf)))
                        return (None, None, "Invalid ELF64 binary emitted for -g build")
                    else:
                        bs = xal_dbg_patch_bss_size(bs0, bss_size)
                        if (bs is None):
                            xa_try((lambda : sys_unlink(tmp_elf)))
                            return (None, None, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64")
                        else:
                            wrote_p = (True if al_num_eq(bss_size, 180224) else bytes_write_file(bs, tmp_elf, 384))
                            dig = xal_sha256_hex(("ELF-DBG-V2\n" + dkey + "\n" + bs))
                            ch_ok = (
                                al_bool(al_num_eq(head(sys_exec(["/bin/chmod", "0600", tmp_elf], "")), 0))
                                if al_truthy(wrote_p)
                                else None
                            )
                            pub_ok = (
                                (
                                    (sys_rename(tmp_sha, sha_path) if al_truthy(sys_rename(tmp_elf, elf_path)) else None)
                                    if al_truthy(bytes_write_file(dig, tmp_sha, 384))
                                    else None
                                )
                                if al_truthy(ch_ok)
                                else None
                            )
                            if al_truthy(pub_ok):
                                return (bs, None, None)
                            else:
                                xa_try((lambda : sys_unlink(tmp_elf)))
                                xa_try((lambda : sys_unlink(tmp_sha)))
                                return (None, None, ("Cannot publish cached -g ELF64 binary: " + elf_path))

# Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules.
# !caps: (!io !fs !exec !actors !try)
def xal_build_linux_dbg_manifest(target: str, manifest_path: str, out_elf: str, compiler: list[Any], cache_dir: str, wb_pair: XalIntpair, t_tot0: int):
    nw = (xal_default_workers() if (head(wb_pair) <= 0) else head(wb_pair))
    bss_size = tail(wb_pair)
    compiler_label = al_at(compiler, 2)
    key_path = al_vec_get_or(compiler, 5, None)
    staging_dir = al_vec_get_or(compiler, 6, None)
    stage_info = al_vec_get_or(compiler, 8, None)
    pre_upaths = al_vec_get_or(compiler, 9, None)
    tc_mode = al_vec_get_or(compiler, 10, "")
    t_scan0 = sys_time_ns()
    plan_path = xal_path_join(cache_dir, xal_plan_file_name_for(target))
    if (bss_size < 180224):
        return xal_fail_staged(
            stage_info,
            "--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)"
        )
    else:
        return xal_let_chain(
            xal_fail_staged(stage_info),
            (bind_ok(calias(cerr), xal_output_cache_alias(out_elf, cache_dir, key_path, plan_path, staging_dir)))(
                fail_if(calias),
                (
                    lambda user_paths, merr:
                        None
                )(*(((pre_upaths, None) if al_truthy(pre_upaths) else xal_read_manifest(manifest_path)))),
                (
                    lambda alias, alias_err:
                        None
                )(*((
                        xal_output_input_alias(out_elf, cons(compiler_label, cons(manifest_path, user_paths)))
                        if ((not al_truthy(merr)) and (pre_upaths is None))
                        else (None, None)
                    ))),
                fail_if(merr),
                fail_if(alias_err),
                fail_when(alias, ("XAO output aliases a build input: " + alias)),
                bind_ok(fstats(src_map, ferr), xal_hash_all_sources_with_srcs(user_paths, nw))
            ),
            (
                lambda dup_err:
                    (
                        xal_fail_staged(stage_info, dup_err)
                        if stringp(dup_err)
                        else (
                            lambda fvec:
                                (
                                    lambda n_user:
                                        (
                                            lambda cwd:
                                                (
                                                    lambda abs_paths:
                                                        (
                                                            lambda ord_hashes:
                                                                (
                                                                    lambda scan_ns:
                                                                        (
                                                                            lambda t_comp0:
                                                                                (
                                                                                    lambda elf_bytes, hit_p, cerr2:
                                                                                        (
                                                                                            xal_fail_staged(stage_info, cerr2)
                                                                                            if al_truthy(cerr2)
                                                                                            else (
                                                                                                lambda comp_ns:
                                                                                                    (
                                                                                                        lambda t_lnk0:
                                                                                                            (
                                                                                                                xal_fail_staged(stage_info, ("Failed to publish -g ELF64 atomically to " + out_elf))
                                                                                                                if (not al_truthy(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info)))
                                                                                                                else (
                                                                                                                    lambda lnk_ns:
                                                                                                                        (
                                                                                                                            lambda tot_ns:
                                                                                                                                (
                                                                                                                                    lambda hits:
                                                                                                                                        (
                                                                                                                                            lambda misses:
                                                                                                                                                (xal_cleanup_stage_info(stage_info), ([
                                                                                                                                                    out_elf,
                                                                                                                                                    manifest_path,
                                                                                                                                                    compiler_label,
                                                                                                                                                    cache_dir,
                                                                                                                                                    n_user,
                                                                                                                                                    n_user,
                                                                                                                                                    True,
                                                                                                                                                    hits,
                                                                                                                                                    misses,
                                                                                                                                                    hits,
                                                                                                                                                    misses,
                                                                                                                                                    hit_p,
                                                                                                                                                    True,
                                                                                                                                                    al_wrap((al_wrap((scan_ns + 50000)) // 100000)),
                                                                                                                                                    al_wrap((al_wrap((comp_ns + 50000)) // 100000)),
                                                                                                                                                    0,
                                                                                                                                                    al_wrap((al_wrap((lnk_ns + 50000)) // 100000)),
                                                                                                                                                    al_wrap((al_wrap((tot_ns + 50000)) // 100000)),
                                                                                                                                                    al_len(elf_bytes),
                                                                                                                                                    0,
                                                                                                                                                    0,
                                                                                                                                                    0,
                                                                                                                                                    0,
                                                                                                                                                    0,
                                                                                                                                                    0,
                                                                                                                                                    "linux-dbg-elf",
                                                                                                                                                    target
                                                                                                                                                ], None))[-1]
                                                                                                                                        )((0 if al_truthy(hit_p) else 1))
                                                                                                                                )((1 if al_truthy(hit_p) else 0))
                                                                                                                        )(al_wrap((sys_time_ns() - t_tot0)))
                                                                                                                )(al_wrap((sys_time_ns() - t_lnk0)))
                                                                                                            )
                                                                                                    )(sys_time_ns())
                                                                                            )(al_wrap((sys_time_ns() - t_comp0)))
                                                                                        )
                                                                                )(*(xal_dbg_ensure_elf(target, abs_paths, ord_hashes, compiler, tc_mode, bss_size, cache_dir, cwd)))
                                                                        )(sys_time_ns())
                                                                )(al_wrap((sys_time_ns() - t_scan0)))
                                                        )(xal_dbg_ordered_hashes(fvec, 0, n_user, None))
                                                )(xal_dbg_abs_paths(cwd, user_paths, None))
                                        )(xal_dbg_cwd())
                                )(al_len(fvec))
                        )(vec(*fstats))
                    )
            )(xal_manifest_dup_err_with_srcs(user_paths, nw, src_map))
        )

