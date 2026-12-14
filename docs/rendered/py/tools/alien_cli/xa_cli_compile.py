# [Alien pure view (python) | 148 fns, 0 structs | 60 effectful]
# effects: sys-exec=13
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg.
def xac_input_flags(opts: XacOpts) -> XacStrlist:
    man = opts.get("manifest")
    if (not (man is None)):
        return ["--aln-manifest", man]
    else:
        return ["--aln-file-arg", opts.get("file")]

# Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output.
# local
# !caps: (!io !fs-ro !try)
def xac_build_summary_sized(opts: XacOpts, bin_path: str, backend: str, t0: int, known_sz: int):
    t1 = sys_time_ns()
    sz = (known_sz if (known_sz >= 0) else xac_file_size(bin_path))
    ms = xac_format_ms((t1 - t0))
    desc = (
        ("target=" + opts.get("target"))
        if al_truthy(xac_non_x64_target_p(opts))
        else ("backend=" + backend)
    )
    return print(("Built " + bin_path + " (" + str(sz) + " B, " + desc + ") in " + ms + " ms"))

# Print the human-readable build summary line with output size, backend/target, and elapsed ms.
# !caps: (!io !fs-ro !try)
def xac_build_summary(opts: XacOpts, bin_path: str, backend: str, t0: int):
    return xac_build_summary_sized(opts, bin_path, backend, t0, -1)

# Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0.
# local
# !caps: (!io !fs !try)
def xac_emit_build_ok_sized(opts: XacOpts, bin_path: str, backend: str, err: str, t0: int, known_sz: int):
    if al_truthy(opts.get("json")):
        t1 = sys_time_ns()
        sz = (known_sz if (known_sz >= 0) else xac_file_size(bin_path))
        ms = xac_format_ms((t1 - t0))
        tgt_json = (
            (",\"target\":" + xac_json_str(opts.get("target")))
            if al_truthy(xac_non_x64_target_p(opts))
            else ""
        )
        wjson = opts.get("warn-json")
        warn_fld = ((",\"warnings\":" + wjson) if stringp(wjson) else "")
        return print(
            bytes_concat(
                [
                    "{\"ok\":true,\"stage\":\"compile\",\"bin\":",
                    xac_json_str(bin_path),
                    ",\"bytes\":",
                    str(sz),
                    ",\"backend\":",
                    xac_json_str(backend),
                    tgt_json,
                    warn_fld,
                    ",\"ms\":",
                    ms,
                    "}"
                ]
            )
        )
    else:
        xac_write_stderr(err)
        return xac_build_summary_sized(opts, bin_path, backend, t0, known_sz)

# Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary.
# !caps: (!io !fs !try)
def xac_emit_build_ok(opts: XacOpts, bin_path: str, backend: str, err: str, t0: int):
    return xac_emit_build_ok_sized(opts, bin_path, backend, err, t0, -1)

# Build next to the destination so publication is a same-filesystem rename.
# !caps: (!fs-ro !exec !try)
def xac_build_staging_dir(destination: Any) -> XacResult[str]:
    if (destination is None):
        return xac_mktemp_dir("xa_cli_bin")
    else:
        template = xac_path_join(xac_dirname(destination), ".alien-build.XXXXXX")
        ex = sys_exec(["mktemp", "-d", "--", template], "")
        out = head(tail(ex))
        if (al_num_eq(head(ex), 0) and (al_len(out) > 1)):
            return cons(True, al_sub(out, 0, al_wrap((al_len(out) - 1))))
        else:
            return cons(None, "failed to create private staging directory next to output")

# Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size.
# local
# !caps: (!io !fs !try)
def xac_finish_build_sized(opts: XacOpts, staged: str, backend: str, err: str, t0: int, emit_ok: bool, known_sz: int) -> int:
    destination = opts.get("bin")
    if (al_truthy(destination) and (not al_truthy(sys_rename(staged, destination)))):
        return xac_err_opts(opts, "compile", ("could not publish output: " + destination), 1, t0)
    else:
        if al_truthy(emit_ok):
            xac_emit_build_ok_sized(opts, (destination if al_truthy(destination) else staged), backend, err, t0, known_sz)
        return 0

# Atomically rename a staged binary into the requested --bin destination and emit build success output.
# !caps: (!io !fs !try)
def xac_finish_build(opts: XacOpts, staged: str, backend: str, err: str, t0: int, emit_ok: bool) -> int:
    return xac_finish_build_sized(opts, staged, backend, err, t0, emit_ok, -1)

# True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`.
# local
# !caps: (!fs-ro !exec !try)
def xac_diag_plain_p(opts: XacOpts) -> bool:
    return (al_equal(opts.get("diag-format"), "plain") or al_equal(xac_getenv("ALIEN_DIAG_PLAIN"), "1"))

# Tail-recursive helper repeating single-char string `ch` `n` times.
# local
def xac_diag_rep_loop(ch: str, n: int, acc: XacStrlist) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    else:
        return xac_diag_rep_loop(ch, al_wrap((n - 1)), cons(ch, acc))

# Repeat a single-char string `ch` `n` times (clamped to `0..256`).
# local
def xac_diag_rep(ch: str, n: int) -> str:
    c = (0 if (n < 0) else (256 if (n > 256) else n))
    return xac_diag_rep_loop(ch, c, None)

# True for ASCII bytes that belong to a Lisp symbol token.
# local
def xac_diag_sym_ch_p(c: int) -> bool:
    return (
        al_bool((c > 32)) and
        (
            al_bool((c < 127)) and
            (
                al_bool((not al_num_eq(c, 40))) and
                (
                    al_bool((not al_num_eq(c, 41))) and
                    (
                        al_bool((not al_num_eq(c, 91))) and
                        (
                            al_bool((not al_num_eq(c, 93))) and
                            (
                                al_bool((not al_num_eq(c, 34))) and
                                (
                                    al_bool((not al_num_eq(c, 39))) and
                                    (
                                        al_bool((not al_num_eq(c, 59))) and
                                        (al_bool((not al_num_eq(c, 44))) and al_bool((not al_num_eq(c, 96))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range.
# local
def xac_diag_line_loop(text: str, i: int, n: int, cur: int, target: int) -> Any:
    if (i > n):
        return None
    else:
        nl = string_find(text, "\n", i)
        end = (n if (nl < 0) else nl)
        if al_num_eq(cur, target):
            e2 = (al_wrap((end - 1)) if ((end > i) and al_num_eq(al_at(text, al_wrap((end - 1))), 13)) else end)
            return al_sub(text, i, e2)
        elif (nl < 0):
            return None
        else:
            return xac_diag_line_loop(text, al_wrap((nl + 1)), n, al_wrap((cur + 1)), target)

# First non-space/tab byte offset in `s` (or `len(s)` if blank).
# local
def xac_diag_first_nonws(s: str, i: int, n: int) -> int:
    if ((i >= n) or ((not al_num_eq(al_at(s, i), 32)) and (not al_num_eq(al_at(s, i), 9)))):
        return i
    else:
        return xac_diag_first_nonws(s, al_wrap((i + 1)), n)

# Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`.
# local
def xac_diag_render_span(file: str, lineno: int, col: int, tlen: int, line_text: str) -> str:
    lnum = str(lineno)
    pad = xac_diag_rep(" ", al_len(lnum))
    ln = al_len(line_text)
    c0 = (al_wrap((col - 1)) if (col > 0) else xac_diag_first_nonws(line_text, 0, ln))
    c1 = (ln if (c0 > ln) else c0)
    w0 = (tlen if (tlen > 0) else al_wrap((ln - c1)))
    w = (1 if (w0 < 1) else (64 if (w0 > 64) else w0))
    loc = ((file + ":" + lnum + ":" + str(col)) if (col > 0) else (file + ":" + lnum))
    return ("  --> " + loc + "\n" + "  " + lnum + " | " + line_text + "\n" + "  " + pad + " | " + xac_diag_rep(" ", c1) + xac_diag_rep("^", w) + "\n")

# Walk backwards from `i` to find the start of a file path token in an error message.
# local
def xac_diag_path_start(s: str, i: int) -> int:
    if (i <= 0):
        return 0
    else:
        c = al_at(s, al_wrap((i - 1)))
        if ((c <= 32) or
            al_num_eq(c, 34) or
            al_num_eq(c, 39) or
            al_num_eq(c, 40) or
            al_num_eq(c, 41) or
            al_num_eq(c, 91)):
            return i
        else:
            return xac_diag_path_start(s, al_wrap((i - 1)))

# Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`.
# local
def xac_diag_scan_digits(s: str, i: int, n: int, acc: int, cnt: int) -> Any:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57) and (cnt < 9)):
        return xac_diag_scan_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))), al_wrap((cnt + 1)))
    elif (cnt > 0):
        return cons(acc, i)
    else:
        return None

# Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`.
# local
def xac_diag_parse_span(err: str, from_: int) -> Any:
    hit = string_find(err, ".aln:", from_)
    if (hit < 0):
        return None
    else:
        n = al_len(err)
        d1 = xac_diag_scan_digits(err, al_wrap((hit + 5)), n, 0, 0)
        if (d1 is None):
            return xac_diag_parse_span(err, al_wrap((hit + 5)))
        else:
            ps = xac_diag_path_start(err, hit)
            path = al_sub(err, ps, al_wrap((hit + 4)))
            line = head(d1)
            p2 = tail(d1)
            d2 = (
                xac_diag_scan_digits(err, al_wrap((p2 + 1)), n, 0, 0)
                if ((p2 < n) and al_num_eq(al_at(err, p2), 58))
                else None
            )
            col = (0 if (d2 is None) else head(d2))
            if (line > 0):
                return [path, line, col]
            else:
                return xac_diag_parse_span(err, al_wrap((hit + 5)))

# Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`.
# local
def xac_diag_skip_str(s: str, i: int, n: int, ln: int) -> Any:
    if (i >= n):
        return cons(i, ln)
    elif al_num_eq(al_at(s, i), 92):
        nl = (
            al_wrap((ln + 1))
            if ((al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 10))
            else ln
        )
        return xac_diag_skip_str(s, al_wrap((i + 2)), n, nl)
    elif al_num_eq(al_at(s, i), 34):
        return cons(al_wrap((i + 1)), ln)
    elif al_num_eq(al_at(s, i), 10):
        return xac_diag_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)))
    else:
        return xac_diag_skip_str(s, al_wrap((i + 1)), n, ln)

# Find the end of a symbol token starting at `i` in `s`.
# local
def xac_diag_sym_end(s: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xac_diag_sym_ch_p(al_at(s, i)))):
        return xac_diag_sym_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`).
# local
def xac_diag_find_tok(text: str, i: int, n: int, ln: int, lstart: int, sym_2: str, call_only: bool, prev_lp: bool) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(text, i)
        if al_num_eq(c, 10):
            return xac_diag_find_tok(text, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), sym_2, call_only, None)
        elif al_num_eq(c, 59):
            nl = string_find(text, "\n", i)
            if (nl < 0):
                return None
            else:
                return xac_diag_find_tok(text, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), sym_2, call_only, None)
        elif al_num_eq(c, 34):
            sr = xac_diag_skip_str(text, al_wrap((i + 1)), n, ln)
            return xac_diag_find_tok(text, head(sr), n, tail(sr), (lstart if al_num_eq(tail(sr), ln) else head(sr)), sym_2, call_only, None)
        elif al_num_eq(c, 40):
            return xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, True)
        elif al_truthy(xac_diag_sym_ch_p(c)):
            e = xac_diag_sym_end(text, i, n)
            tok = al_sub(text, i, e)
            if (al_equal(tok, sym_2) and ((not al_truthy(call_only)) or al_truthy(prev_lp))):
                return [ln, al_wrap((al_wrap((i - lstart)) + 1)), al_len(sym_2)]
            else:
                return xac_diag_find_tok(text, e, n, ln, lstart, sym_2, call_only, None)
        elif (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, prev_lp)
        else:
            return xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, None)

# Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance.
# local
def xac_diag_skip_eq(a: str, i: int, na: int, b: str, j: int, nb: int) -> Any:
    if ((i < na) and (j < nb) and al_num_eq(al_at(a, i), al_at(b, j))):
        return xac_diag_skip_eq(a, al_wrap((i + 1)), na, b, al_wrap((j + 1)), nb)
    else:
        return cons(i, j)

# Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints.
# local
def xac_diag_ed2_loop(stk, a: str, na: int, b: str, nb: int, lim: int, best: int) -> int:
    if ((stk is None) or al_num_eq(best, 0)):
        return best
    else:
        it = head(stk)
        rest = tail(stk)
        used = al_at(it, 2)
        if (used >= best):
            return xac_diag_ed2_loop(rest, a, na, b, nb, lim, best)
        else:
            ij = xac_diag_skip_eq(a, al_at(it, 0), na, b, al_at(it, 1), nb)
            i = head(ij)
            j = tail(ij)
            if (al_num_eq(i, na) and al_num_eq(j, nb)):
                return xac_diag_ed2_loop(rest, a, na, b, nb, lim, (used if (used < best) else best))
            elif (al_wrap((used + 1)) >= best):
                return xac_diag_ed2_loop(rest, a, na, b, nb, lim, best)
            else:
                u1 = al_wrap((used + 1))
                s1 = (cons([al_wrap((i + 1)), al_wrap((j + 1)), u1], rest) if ((i < na) and (j < nb)) else rest)
                s2 = (cons([al_wrap((i + 1)), j, u1], s1) if (i < na) else s1)
                s3 = (cons([i, al_wrap((j + 1)), u1], s2) if (j < nb) else s2)
                s4 = (
                    cons([al_wrap((i + 2)), al_wrap((j + 2)), u1], s3)
                    if ((al_wrap((i + 1)) < na) and
                        (al_wrap((j + 1)) < nb) and
                        al_num_eq(al_at(a, i), al_at(b, al_wrap((j + 1)))) and
                        al_num_eq(al_at(a, al_wrap((i + 1))), al_at(b, j)))
                    else s3
                )
                return xac_diag_ed2_loop(s4, a, na, b, nb, lim, best)

# Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking.
# local
def xac_diag_str_lt(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if ((i >= na) and (i >= nb)):
        return None
    elif (i >= na):
        return True
    elif (i >= nb):
        return None
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xac_diag_str_lt(a, b, al_wrap((i + 1)), na, nb)

# True when `s` is an internal compiler-generated symbol that should never be suggested.
# local
def xac_diag_internal_sym_p(s: str) -> bool:
    return (
        True
        if al_num_eq(al_len(s), 0)
        else al_or(
            (string_eq_at(s, 0, "__xa_") if (al_len(s) >= 5) else None),
            lambda: al_or(
                (string_eq_at(s, 0, "__xam_") if (al_len(s) >= 6) else None),
                lambda: (string_eq_at(s, 0, "__mg_") if (al_len(s) >= 5) else None)
            )
        )
    )

# Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`.
# local
def xac_diag_suggest_in_src(text: str, i: int, n: int, sym_2: str, lim: int, best_d: int, best_s: Any) -> Any:
    if (i >= n):
        return cons(best_d, best_s)
    else:
        c = al_at(text, i)
        if al_num_eq(c, 59):
            nl = string_find(text, "\n", i)
            if (nl < 0):
                return cons(best_d, best_s)
            else:
                return xac_diag_suggest_in_src(text, al_wrap((nl + 1)), n, sym_2, lim, best_d, best_s)
        elif al_num_eq(c, 34):
            sr = xac_diag_skip_str(text, al_wrap((i + 1)), n, 1)
            return xac_diag_suggest_in_src(text, head(sr), n, sym_2, lim, best_d, best_s)
        elif al_truthy(xac_diag_sym_ch_p(c)):
            e = xac_diag_sym_end(text, i, n)
            tok = al_sub(text, i, e)
            na = al_len(sym_2)
            nb = al_len(tok)
            df = (al_wrap((na - nb)) if (na >= nb) else al_wrap((nb - na)))
            if (al_equal(tok, sym_2) or
                (df > lim) or
                al_truthy(xac_diag_internal_sym_p(tok)) or
                ((nb >= 1) and (al_at(tok, 0) >= 48) and (al_at(tok, 0) <= 57))):
                return xac_diag_suggest_in_src(text, e, n, sym_2, lim, best_d, best_s)
            else:
                d = xac_diag_ed2_loop([[0, 0, 0]], sym_2, na, tok, nb, lim, al_wrap((lim + 1)))
                if ((d <= lim) and
                    ((d < best_d) or
                        (al_num_eq(d, best_d) and
                            ((best_s is None) or al_truthy(xac_diag_str_lt(tok, best_s, 0, nb, al_len(best_s))))))):
                    return xac_diag_suggest_in_src(text, e, n, sym_2, lim, d, tok)
                else:
                    return xac_diag_suggest_in_src(text, e, n, sym_2, lim, best_d, best_s)
        else:
            return xac_diag_suggest_in_src(text, al_wrap((i + 1)), n, sym_2, lim, best_d, best_s)

# Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`.
# local
def xac_diag_best_in_list(sym_2: str, cands: XacStrlist, lim: int, best_d: int, best_s: Any) -> Any:
    if (cands is None):
        return cons(best_d, best_s)
    else:
        c = head(cands)
        na = al_len(sym_2)
        nb = al_len(c)
        df = (al_wrap((na - nb)) if (na >= nb) else al_wrap((nb - na)))
        if (al_equal(c, sym_2) or (df > lim) or al_truthy(xac_diag_internal_sym_p(c))):
            return xac_diag_best_in_list(sym_2, tail(cands), lim, best_d, best_s)
        else:
            d = xac_diag_ed2_loop([[0, 0, 0]], sym_2, na, c, nb, lim, al_wrap((lim + 1)))
            if ((d <= lim) and
                ((d < best_d) or
                    (al_num_eq(d, best_d) and
                        ((best_s is None) or al_truthy(xac_diag_str_lt(c, best_s, 0, nb, al_len(best_s))))))):
                return xac_diag_best_in_list(sym_2, tail(cands), lim, d, c)
            else:
                return xac_diag_best_in_list(sym_2, tail(cands), lim, best_d, best_s)

# Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list.
# local
def xac_diag_struct_fields(sname: str, fields: Any, acc: XacStrlist) -> XacStrlist:
    if (not pairp(fields)):
        return acc
    else:
        f = head(fields)
        fn = (string_downcase(str(f)) if (symbolp(f) and (not (f is None))) else (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))) else None))
        return xac_diag_struct_fields(sname, tail(fields), (cons((sname + "-" + fn), acc) if al_truthy(fn) else acc))

# Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms.
# local
def xac_diag_struct_cands_loop(forms: Any, acc: XacStrlist) -> XacStrlist:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        h = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))
            else ""
        )
        if ((al_equal(h, "struct") or al_equal(h, "defstruct")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None))):
            sn = string_downcase(str(head(tail(f))))
            __th_1 = cons(("make-" + sn), cons((sn + "?"), acc))
            __th_2 = xac_diag_struct_fields(sn, tail(tail(f)), __th_1)
            return xac_diag_struct_cands_loop(tail(forms), __th_2)
        else:
            return xac_diag_struct_cands_loop(tail(forms), acc)

# Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors).
# local
# !caps: !try
def xac_diag_struct_cands(src: str) -> XacStrlist:
    tr = xa_try((lambda : parse_lisp(src)))
    if al_eq(al_at(tr, 0), sym("ok")):
        return xac_diag_struct_cands_loop(al_at(tr, 1), None)
    else:
        return None

# Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
# accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
# local
# !caps: !try
def xac_diag_suggest(src: str, sym_2: str) -> Any:
    n = al_len(sym_2)
    lim = (1 if (n <= 3) else 2)
    r1 = xac_diag_suggest_in_src(src, 0, al_len(src), sym_2, lim, 3, None)
    r2 = xac_diag_best_in_list(sym_2, xac_diag_struct_cands(src), lim, head(r1), tail(r1))
    if (not (tail(r2) is None)):
        return tail(r2)
    elif (n < 3):
        return None
    else:
        return tail(xac_diag_best_in_list(sym_2, [
            "let",
            "let*",
            "cond",
            "case",
            "progn",
            "lambda",
            "list",
            "vec",
            "map",
            "cat",
            "str",
            "len",
            "put",
            "get",
            "has",
            "del",
            "sub",
            "car",
            "cdr",
            "cons",
            "null",
            "not",
            "and",
            "equal",
            "print",
            "println",
            "error",
            "append",
            "reverse",
            "nth",
            "vec-len",
            "vec-ref",
            "map-get",
            "map-put",
            "string-append",
            "string-find"
        ], lim, 3, None))

# Extract the symbol token immediately following `needle` in `err`, or nil when absent.
# local
def xac_diag_ident_after(err: str, needle: str) -> Any:
    p = string_find(err, needle, 0)
    if (p < 0):
        return None
    else:
        s0 = al_wrap((p + al_len(needle)))
        e = xac_diag_sym_end(err, s0, al_len(err))
        if (e > s0):
            return al_sub(err, s0, e)
        else:
            return None

# Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil.
# local
# !caps: (!fs-ro !try)
def xac_diag_read_src(path: Any) -> Any:
    if ((path is None) or (not stringp(path))):
        return None
    else:
        st = xac_try_stat(path)
        if ((st is None) or
            al_truthy(nth(3, st)) or
            (not al_num_eq((nth(2, st) & 61440), 32768)) or
            (head(st) < 0) or
            (head(st) > 2097152)):
            return None
        else:
            tr = xa_try((lambda : read_file(path)))
            if (al_eq(al_at(tr, 0), sym("ok")) and stringp(al_at(tr, 1)) and (al_len(al_at(tr, 1)) <= 2097152)):
                return al_at(tr, 1)
            else:
                return None

# True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file.
# local
def xac_diag_temp_path_p(p: str) -> bool:
    return (
        al_bool((string_find(p, "/.alien-build.", 0) >= 0)) or
        (
            al_bool((string_find(p, "/xa_mac_", 0) >= 0)) or
            (
                al_bool((string_find(p, "/xa_bundle_", 0) >= 0)) or
                al_bool((string_find(p, "/xa_src_", 0) >= 0))
            )
        )
    )

# True when span path `sp-path` refers to the user's original source file (never a synthetic temp file).
# local
# !caps: (!fs-ro !exec !try)
def xac_diag_span_user_p(sp_path: str, user_fp: Any) -> bool:
    if al_truthy(xac_diag_temp_path_p(sp_path)):
        return None
    elif ((user_fp is None) or (not stringp(user_fp))):
        return True
    elif al_equal(sp_path, user_fp):
        return True
    else:
        r1 = xac_realpath(sp_path)
        r2 = xac_realpath(user_fp)
        return (stringp(r1) and (stringp(r2) and al_equal(r1, r2)))

# Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`.
# local
# !caps: (!fs-ro !try)
def xac_enrich_diag_from_user(fp: Any, base: str, err: str) -> str:
    src = xac_diag_read_src(fp)
    if ((src is None) or (not stringp(fp)) or al_truthy(xac_diag_temp_path_p(fp))):
        return err
    else:
        ub = xac_diag_ident_after(err, "Unbound variable: ")
        ar = (None if al_truthy(ub) else xac_diag_ident_after(err, "Arity mismatch: "))
        te = (None if (al_truthy(ub) or al_truthy(ar)) else xac_diag_ident_after(err, "Type error in "))
        te2 = (
            al_sub(te, 0, al_wrap((al_len(te) - 1)))
            if (al_truthy(te) and (al_len(te) > 0) and al_num_eq(al_at(te, al_wrap((al_len(te) - 1))), 58))
            else te
        )
        tok = (ub if al_truthy(ub) else (ar if al_truthy(ar) else te2))
        loc = (
            xac_diag_find_tok(src, 0, al_len(src), 1, 0, tok, al_bool((not (ar is None))), None)
            if al_truthy(tok)
            else None
        )
        ltxt = (xac_diag_line_loop(src, 0, al_len(src), 1, al_at(loc, 0)) if al_truthy(loc) else None)
        snip = (
            xac_diag_render_span(fp, al_at(loc, 0), al_at(loc, 1), al_at(loc, 2), ltxt)
            if al_truthy(ltxt)
            else ""
        )
        cand = (
            xac_diag_suggest(src, ub)
            if (al_truthy(ub) and (string_find(err, "did you mean", 0) < 0))
            else None
        )
        hint = (("  hint: did you mean '" + cand + "'?\n") if al_truthy(cand) else "")
        if (al_num_eq(al_len(snip), 0) and al_num_eq(al_len(hint), 0)):
            return err
        else:
            return (base + snip + hint)

# Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
# Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
# local
# !caps: (!fs-ro !exec !try)
def xac_enrich_diag(opts: XacOpts, err: str) -> str:
    if (al_truthy(xac_diag_plain_p(opts)) or al_num_eq(al_len(err), 0)):
        return err
    else:
        base = (err if al_num_eq(al_at(err, al_wrap((al_len(err) - 1))), 10) else (err + "\n"))
        user_fp = xac_orig_label(opts, "file")
        sp = xac_diag_parse_span(err, 0)
        if ((not (sp is None)) and al_truthy(xac_diag_span_user_p(al_at(sp, 0), user_fp))):
            disp = (
                user_fp
                if (stringp(user_fp) and (not al_truthy(xac_diag_temp_path_p(user_fp))))
                else al_at(sp, 0)
            )
            src = xac_diag_read_src(disp)
            ltxt = (xac_diag_line_loop(src, 0, al_len(src), 1, al_at(sp, 1)) if al_truthy(src) else None)
            if al_truthy(ltxt):
                return (base + xac_diag_render_span(disp, al_at(sp, 1), al_at(sp, 2), 0, ltxt))
            else:
                return err
        else:
            return xac_enrich_diag_from_user(user_fp, base, err)

# Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints).
# !caps: (!io !fs !exec !try)
def xac_emit_build_fail(opts: XacOpts, out: str, err: str, rc: int, fallback: str, t0: int) -> int:
    nrc = xac_norm_rc(rc)
    if al_truthy(opts.get("json")):
        return xac_emit_json_err("compile", xac_pick_err_msg(out, err, fallback), nrc, t0)
    else:
        xac_forward_io(out, xac_enrich_diag(opts, err))
        return nrc

# Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list.
# local
def xac_push_debug_prefix_maps(maps: XacStrlist, rev: XacStrlist) -> XacStrlist:
    if (maps is None):
        return rev
    else:
        return xac_push_debug_prefix_maps(tail(maps), cons(head(maps), cons("--debug-prefix-map", rev)))

# Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files.
# !caps: (!io !fs !exec !try)
def xac_build_xao(opts: XacOpts, compiler: str, self_dir: str, bin_path: str, t0: int, emit_ok: bool) -> int:
    sec_err = xac_unsupported_xao_flags_err(opts, "--xao-cache")
    xao_dir = opts.get("xao-cache")
    bad_xao = (
        (True if al_num_eq(al_len(xao_dir), 0) else xac_has_bad_path_ctrl_p(xao_dir))
        if (not (xao_dir is None))
        else None
    )
    xao_hit = (
        None
        if ((not (sec_err is None)) or (xao_dir is None) or al_truthy(bad_xao))
        else xac_path_symlink_hit(xao_dir)
    )
    if (not (sec_err is None)):
        return xac_err_opts(opts, "compile", sec_err, 1, t0)
    elif al_truthy(bad_xao):
        return xac_err_opts(opts, "compile", "invalid --xao-cache path", 1, t0)
    elif (not (xao_hit is None)):
        return xac_err_opts(
            opts,
            "compile",
            ("Security error: refusing symlinked --xao-cache path: " + xao_hit),
            1,
            t0
        )
    else:
        return xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            (linker(xac_resolve_xao_linker(opts, self_dir)))(),
            (
                xac_err_opts(opts, "compile", "output aliases the XAO linker", 1, t0)
                if al_truthy(xac_output_alias_p(bin_path, linker))
                else (
                    lambda man_opt:
                        (
                            lambda mtxt:
                                xac_let_ok_with(
                                    e(xac_err_opts(opts, "compile", e, 1, t0)),
                                    (man_stage((xac_stage_source(mtxt) if (man_opt is None) else cons(True, None))))(),
                                    (
                                        lambda man_path:
                                            (
                                                lambda workers_s:
                                                    (
                                                        lambda r0:
                                                            (
                                                                lambda r1:
                                                                    (
                                                                        lambda xtgt:
                                                                            (
                                                                                lambda r2:
                                                                                    (
                                                                                        lambda r3:
                                                                                            (
                                                                                                lambda r4:
                                                                                                    (
                                                                                                        lambda r5:
                                                                                                            (
                                                                                                                lambda r6:
                                                                                                                    (
                                                                                                                        lambda r7:
                                                                                                                            (
                                                                                                                                lambda fpc:
                                                                                                                                    (
                                                                                                                                        lambda r8:
                                                                                                                                            (
                                                                                                                                                lambda lse_f:
                                                                                                                                                    (
                                                                                                                                                        lambda dp_f:
                                                                                                                                                            (
                                                                                                                                                                lambda r9:
                                                                                                                                                                    (
                                                                                                                                                                        lambda r9b:
                                                                                                                                                                            (
                                                                                                                                                                                lambda r10:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda r11:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda cmd:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda ex:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda rc:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda out:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda err:
                                                                                                                                                                                                                                    (xac_cleanup_source_stage(man_stage), (-2 if ((not al_num_eq(rc, 0)) and
                                                                                                                                                                                                                                        al_truthy(xac_elf_exe_target_p(opts)) and
                                                                                                                                                                                                                                        al_truthy(opts.get("xao-nan-fallback")) and
                                                                                                                                                                                                                                        (man_opt is None) and
                                                                                                                                                                                                                                        al_truthy((
                                                                                                                                                                                                                                            lambda comb:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_bool((string_find(comb, "Cannot serialize f64 NaN as Alien source", 0) >= 0)) or
                                                                                                                                                                                                                                                    al_bool((string_find(comb, "defined in a separately compiled unit", 0) >= 0))
                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                        )((out + err)))) else (xac_emit_build_fail(opts, out, err, rc, "xao linker failed", t0) if (not al_num_eq(rc, 0)) else ((
                                                                                                                                                                                                                                        xac_emit_json_err(
                                                                                                                                                                                                                                            "compile",
                                                                                                                                                                                                                                            xac_pick_err_msg(out, err, ("xao linker produced no output: " + bin_path)),
                                                                                                                                                                                                                                            1,
                                                                                                                                                                                                                                            t0
                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                        if al_truthy(opts.get("json"))
                                                                                                                                                                                                                                        else (xac_forward_io(out, err), xac_err(("xao linker produced no output: " + bin_path)))[-1]
                                                                                                                                                                                                                                    ) if (not al_truthy(xac_regular_file_p(bin_path))) else (
                                                                                                                                                                                                                                        lambda gcsz_s:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda gcmh_s:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda pr0:
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                lambda pr:
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        xac_err_opts(opts, "compile", tail(pr), 1, t0)
                                                                                                                                                                                                                                                                        if (head(pr) is None)
                                                                                                                                                                                                                                                                        else ((xac_emit_build_ok(opts, bin_path, "xao", err, t0) if al_truthy(emit_ok) else None), 0)[-1]
                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                            )((
                                                                                                                                                                                                                                                                    xac_patch_elf_max_heap(bin_path, gcmh_s)
                                                                                                                                                                                                                                                                    if (al_truthy(head(pr0)) and
                                                                                                                                                                                                                                                                        al_truthy(xac_elf_exe_target_p(opts)) and
                                                                                                                                                                                                                                                                        al_truthy(xac_pos_uint_str(gcmh_s)))
                                                                                                                                                                                                                                                                    else pr0
                                                                                                                                                                                                                                                                ))
                                                                                                                                                                                                                                                    )((
                                                                                                                                                                                                                                                            xac_patch_elf_gc_size(bin_path, gcsz_s)
                                                                                                                                                                                                                                                            if (al_truthy(xac_elf_exe_target_p(opts)) and al_truthy(xac_pos_uint_str(gcsz_s)))
                                                                                                                                                                                                                                                            else cons(True, "")
                                                                                                                                                                                                                                                        ))
                                                                                                                                                                                                                                            )(opts.get("gc-max-heap"))
                                                                                                                                                                                                                                    )(opts.get("gc-size"))))))[-1]
                                                                                                                                                                                                                            )(nth(2, ex))
                                                                                                                                                                                                                    )(nth(1, ex))
                                                                                                                                                                                                            )(nth(0, ex))
                                                                                                                                                                                                    )(sys_exec(cmd, ""))
                                                                                                                                                                                            )(reverse(r11))
                                                                                                                                                                                    )(xac_push_debug_prefix_maps(reverse(opts.get("debug-prefix-map-rev")), r10))
                                                                                                                                                                            )(xac_push_opt_flag(r9b, "-g", opts.get("debug-info")))
                                                                                                                                                                    )((r9 if (dp_f is None) else cons(dp_f, r9)))
                                                                                                                                                            )((r8 if (lse_f is None) else cons(lse_f, r8)))
                                                                                                                                                    )((xac_a64_dotprod_flag(opts) if al_truthy(xac_any_a64_target_p(opts)) else None))
                                                                                                                                            )((xac_a64_lse_flag(opts) if al_truthy(xac_any_a64_target_p(opts)) else None))
                                                                                                                                    )((r7 if (fpc is None) else cons(("--fp-contract=" + fpc), r7)))
                                                                                                                            )(opts.get("fp-contract"))
                                                                                                                    )((cons("--acr-coop", r6) if al_truthy(opts.get("acr-coop")) else (cons("--acr", r6) if al_truthy(opts.get("acr")) else r6)))
                                                                                                            )(xac_push_opt_flag(r5, "-O2", opts.get("o2")))
                                                                                                    )(xac_push_opt_flag(r4, "--no-typecheck", opts.get("no-typecheck")))
                                                                                            )(xac_push_opt_flag(r3, "--strict-types", opts.get("strict-types")))
                                                                                    )(xac_push_opt_flag(r2, "--verify-ir", opts.get("verify-ir")))
                                                                            )((
                                                                                    xac_push_opt_kv(r1, "--target", xtgt)
                                                                                    if (stringp(xtgt) and (not al_equal(xtgt, "x86_64-linux")))
                                                                                    else r1
                                                                                ))
                                                                    )(xac_xao_link_target(opts))
                                                            )((xac_push_opt_kv(r0, "--workers", workers_s) if al_truthy(xac_pos_uint_str(workers_s)) else r0))
                                                    )(reverse(
                                                            [
                                                                linker,
                                                                "--manifest",
                                                                man_path,
                                                                "--out-elf",
                                                                bin_path,
                                                                "--compiler",
                                                                compiler,
                                                                "--cache-dir",
                                                                xao_dir
                                                            ]
                                                        ))
                                            )(opts.get("workers"))
                                    )((tail(man_stage) if (man_opt is None) else man_opt))
                                )
                        )((
                                (
                                    lambda xfiles:
                                        ((opts.get("file") + "\n") if (xfiles is None) else (string_join(xfiles, "\n") + "\n"))
                                )(opts.get("xao-files"))
                                if (man_opt is None)
                                else None
                            ))
                )(opts.get("manifest"))
            )
        )

# Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`.
# local
def xac_opt_flag(opts: XacOpts) -> str:
    if al_truthy(opts.get("o0")):
        return "-O0"
    elif al_truthy(opts.get("opt-size")):
        return "-Os"
    elif al_truthy(opts.get("o2")):
        return "-O2"
    else:
        return "-O1"

# Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`.
# local
def xac_o2_sexp(opts: XacOpts) -> str:
    if al_truthy(opts.get("opt-size")):
        return "size"
    elif al_truthy(opts.get("o2")):
        return "t"
    else:
        return "nil"

# Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
# `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
def xac_air_full_prof_args(opts: XacOpts) -> str:
    trace_raw = opts.get("trace")
    trace_enc = ("nil" if (trace_raw is None) else xac_lisp_str(trace_raw))
    return ("(" + xac_lisp_str(al_map_get_or(opts, "caps", "all")) + " " + ("nil " if al_truthy(opts.get("no-shake")) else "t ") + ("t " if al_truthy(opts.get("profile")) else "nil ") + "t " + xac_o2_sexp(opts) + " " + ("t " if al_truthy(opts.get("check-contracts")) else "nil ") + trace_enc + ")")

# Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`.
# local
def xac_a64_lse_flag(opts: XacOpts) -> Any:
    v = opts.get("a64-lse")
    if al_equal(v, "on"):
        return "--a64-lse"
    elif al_equal(v, "off"):
        return "--no-a64-lse"
    else:
        return None

# Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`.
# local
def xac_a64_dotprod_flag(opts: XacOpts) -> Any:
    v = opts.get("a64-dotprod")
    if al_equal(v, "on"):
        return "--a64-dotprod"
    elif al_equal(v, "off"):
        return "--no-a64-dotprod"
    else:
        return None

# Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
# `xac-debug-spec` source description.
def xac_air_dbg_args(opts: XacOpts, spec: str) -> str:
    full = xac_air_full_prof_args(opts)
    return (al_sub(full, 0, al_wrap((al_len(full) - 1))) + " " + spec + ")")

# True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal).
# local
def xac_apple_debug_link_p(opts: XacOpts) -> bool:
    return (
        (
            (
                al_bool((not (opts.get("link-exe") is None))) or
                (
                    al_bool((not (opts.get("link-shared") is None))) or
                    al_bool((not (opts.get("darwin-tmp-link") is None)))
                )
            )
            if al_truthy(xac_apple_target_p(opts))
            else None
        )
        if (not (opts.get("debug-info") is None))
        else None
    )

# True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
# test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
# local
# !caps: (!fs-ro !exec !try)
def xac_apple_link_host_ok_p() -> bool:
    return al_or(
        xac_host_darwin_p(),
        lambda: (
            (
                lambda cc, ds:
                    (stringp(cc) and (al_bool((al_len(cc) > 0)) and (stringp(ds) and al_bool((al_len(ds) > 0)))))
            )(xac_getenv("CC"), xac_getenv("DSYMUTIL"))
            if al_equal(xac_getenv("ALIEN_APPLE_DSYM_TEST"), "1")
            else None
        )
    )

# Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
# objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
# can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
# !caps: (!fs-ro !exec !try)
def xac_debug_info_err(opts: XacOpts) -> Any:
    bad_map = xac_debug_bad_map(opts.get("debug-prefix-map-rev"))
    if ((not (opts.get("debug-prefix-map-rev") is None)) and (opts.get("debug-info") is None)):
        return "--debug-prefix-map requires -g"
    elif (not (bad_map is None)):
        return ("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: " + bad_map)
    elif (opts.get("debug-info") is None):
        return None
    elif (al_truthy(xac_non_x64_target_p(opts)) and
        (not al_truthy(xac_a64_target_p(opts))) and
        (not al_truthy(xac_apple_target_p(opts))) and
        (not al_truthy(xac_android_target_p(opts))) and
        (not al_truthy(xac_windows_target_p(opts))) and
        (not al_truthy(xac_wasm_target_p(opts)))):
        return ("-g is not supported for --target " + opts.get("target") + " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)")
    elif (al_truthy(xac_apple_debug_link_p(opts)) and (not al_truthy(xac_apple_link_host_ok_p()))):
        return ("-g with " + ("--link-shared" if (not (opts.get("link-shared") is None)) else ("--link-exe" if (not (opts.get("link-exe") is None)) else "temporary linking")) + " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)")
    elif (al_truthy(xac_windows_target_p(opts)) and
        ((not (opts.get("link-exe") is None)) or (not (opts.get("link-shared") is None)))):
        return ("-g is not supported with " + ("--link-shared" if (not (opts.get("link-shared") is None)) else "--link-exe") + " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)")
    elif ((al_truthy(opts.get("xao-cache")) or al_truthy(opts.get("auto-xao"))) and
        (not al_truthy(xac_xao_target_p(opts)))):
        return "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets"
    else:
        return None

# The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil.
def xac_debug_bad_map(vals: Any) -> Any:
    if (vals is None):
        return None
    elif (string_find(head(vals), "=", 0) <= 0):
        return head(vals)
    else:
        return xac_debug_bad_map(tail(vals))

# Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`.
def xac_o0_conflict_err(opts: XacOpts) -> Any:
    if (opts.get("o0") is None):
        return None
    else:
        bad = ("--acr" if al_truthy(opts.get("acr")) else ("--verify-ir" if al_truthy(opts.get("verify-ir")) else ("-g" if al_truthy(opts.get("debug-info")) else ("--debug-prefix-map" if (not (opts.get("debug-prefix-map-rev") is None)) else ("--xao-cache" if al_truthy(opts.get("xao-cache")) else ("--auto-xao" if al_truthy(opts.get("auto-xao")) else ("--fast" if al_truthy(opts.get("fast")) else ("--profile" if al_truthy(opts.get("profile")) else ("--trace" if (not (opts.get("trace") is None)) else ("--check-contracts" if (not (opts.get("check-contracts") is None)) else ("--caps" if (not (opts.get("caps") is None)) else ("--no-shake" if al_truthy(opts.get("no-shake")) else ("--freestanding" if al_truthy(opts.get("freestanding")) else ("--target freestanding" if al_truthy(xac_freestanding_target_p(opts)) else None))))))))))))))
        if (bad is None):
            return None
        else:
            return ("-O0 cannot be combined with " + bad + " (use -O1 or -O2)")

# Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
# or any unsupported `-O0` build flag.
def xac_o0_mode_err(opts: XacOpts) -> Any:
    if (opts.get("o0") is None):
        return None
    else:
        nc = xac_active_non_compile_flag(opts)
        ce = xac_o0_conflict_err(opts)
        if (not (nc is None)):
            return cons("cli", ("-O0 cannot be combined with " + nc + " (-O0 applies only to AOT builds)"))
        elif (not (ce is None)):
            return cons("cli", ce)
        else:
            return None

# `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
# verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
def xac_debug_info_mode_err(opts: XacOpts) -> Any:
    nc = xac_active_non_compile_flag(opts)
    if ((not (nc is None)) and
        (al_truthy(opts.get("debug-info")) or (not (opts.get("debug-prefix-map-rev") is None)))):
        return cons(
            "cli",
            (("-g" if al_truthy(opts.get("debug-info")) else "--debug-prefix-map") + " cannot be combined with " + nc + " (debug info is only produced by builds)")
        )
    else:
        return None

# `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
# compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
# that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
def xac_debug_maps(rev: Any, acc: Any) -> Any:
    if (rev is None):
        return acc
    else:
        v = head(rev)
        e = string_find(v, "=", 0)
        return xac_debug_maps(tail(rev), cons(cons(al_sub(v, 0, e), al_sub(v, al_wrap((e + 1)), al_len(v))), acc))

# Absolute forms of `paths` against `cwd`.
def xac_abs_paths(cwd: str, paths: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (paths is None):
        return reverse(acc)
    else:
        return xac_abs_paths(cwd, tail(paths), cons(xac_caller_path(cwd, head(paths)), acc))

# Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none.
# !caps: (!fs !exec !try)
def xac_debug_import_paths(opts: XacOpts, cwd: str, entry: str) -> XacStrlist:
    r = xa_try((lambda : xac_resolve_entry_deps_ex(opts, entry, True)))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)) and al_eq(head(al_at(r, 1)), sym("mods"))):
        return xac_debug_pair_paths(cwd, tail(al_at(r, 1)), entry, None)
    else:
        return None

# Absolute paths of `(path . source)` pairs, skipping `entry`.
def xac_debug_pair_paths(cwd: str, pairs: Any, entry: str, acc: XacStrlist) -> XacStrlist:
    if (pairs is None):
        return reverse(acc)
    else:
        p = xac_caller_path(cwd, head(head(pairs)))
        return xac_debug_pair_paths(cwd, tail(pairs), entry, (acc if al_equal(p, entry) else cons(p, acc)))

# Insert string `s` into the ascending list `xs`.
def xac_str_insert(s: str, xs: XacStrlist) -> XacStrlist:
    if (xs is None):
        return [s]
    elif al_truthy(xac_str_lt_p(s, head(xs), 0)):
        return cons(s, xs)
    else:
        return cons(head(xs), xac_str_insert(s, tail(xs)))

# Byte-wise lexicographic `a < b` from index `i`.
def xac_str_lt_p(a: str, b: str, i: int) -> bool:
    if (i >= al_len(b)):
        return None
    elif (i >= al_len(a)):
        return True
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xac_str_lt_p(a, b, al_wrap((i + 1)))

# Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
# shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
# and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
# sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
def xac_debug_rt_names(names: Any, acr_p: bool, acc: XacStrlist) -> XacStrlist:
    if (names is None):
        return acc
    else:
        n = head(names)
        return xac_debug_rt_names(tail(names), acr_p, (
            xac_str_insert(n, acc)
            if (stringp(n) and
                al_truthy(xac_str_ends_with_p(n, ".aln")) and
                (al_equal(n, "xa_comp_mod.aln") or
                    al_truthy(xac_starts_with_p(n, "xa_comp_mod_")) or
                    al_equal(n, "xa_stdlib_embed.aln") or
                    (al_truthy(acr_p) and
                        al_truthy(xac_starts_with_p(n, "xa_acr_")) and
                        (not al_equal(n, "xa_acr_pass.aln"))) or
                    (al_truthy(xac_starts_with_p(n, "xa_air_rt")) and (string_find(n, "_tmpl", 0) < 0))))
            else acc
        ))

# Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
# `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
# !caps: (!fs-ro !try)
def xac_debug_rt_sources(cwd: str, compiler: str, acr_p: bool) -> Any:
    root = xac_dirname(xac_dirname(xac_caller_path(cwd, compiler)))
    src = xac_path_join(root, "src")
    r = xa_try((lambda : sys_readdir(src)))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        return cons(root, xac_abs_paths(src, xac_debug_rt_names(al_at(r, 1), acr_p, None), None))
    else:
        return [None]

# Alien list literal of strings.
def xac_lisp_str_list(xs: XacStrlist, acc: XacStrlist) -> str:
    if (xs is None):
        return ("(" + bytes_concat(reverse(acc)) + ")")
    else:
        return xac_lisp_str_list(tail(xs), cons((("" if (acc is None) else " ") + xac_lisp_str(head(xs))), acc))

# `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
# file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
# the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
# !caps: (!fs !exec !try)
def xac_debug_parts(opts: XacOpts, compiler: str) -> list[Any]:
    cwd = al_or(xac_current_dir(), lambda: "/")
    man = opts.get("manifest")
    entry = xac_caller_path(cwd, al_or(xac_orig_label(opts, "file"), lambda: (man if al_truthy(man) else "")))
    prog = (
        (
            lambda mr:
                (
                    xac_abs_paths(cwd, xac_manifest_dup_paths(tail(mr), 0, xac_dirname(man), None), None)
                    if al_truthy(head(mr))
                    else None
                )
        )(xac_try_read_file(man))
        if al_truthy(man)
        else cons(entry, xac_debug_import_paths(opts, cwd, entry))
    )
    rt = xac_debug_rt_sources(cwd, compiler, al_bool((not (opts.get("acr") is None))))
    return [cwd, prog, tail(rt), xac_debug_maps(opts.get("debug-prefix-map-rev"), None), head(rt)]

# Alien list literal of `(old . new)` string pairs.
def xac_lisp_pair_list(ps: Any, acc: XacStrlist) -> str:
    if (ps is None):
        return ("(" + bytes_concat(reverse(acc)) + ")")
    else:
        return xac_lisp_pair_list(tail(ps), cons(
            (("" if (acc is None) else " ") + "(" + xac_lisp_str(head(head(ps))) + " . " + xac_lisp_str(tail(head(ps))) + ")"),
            acc
        ))

# The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes.
# !caps: (!fs !exec !try)
def xac_debug_spec(opts: XacOpts, compiler: str) -> str:
    p = xac_debug_parts(opts, compiler)
    return ("(" + xac_lisp_str(nth(0, p)) + " " + xac_lisp_str_list(nth(1, p), None) + " " + xac_lisp_str_list(nth(2, p), None) + " " + xac_lisp_pair_list(nth(3, p), None) + " " + ("nil" if (nth(4, p) is None) else xac_lisp_str(nth(4, p))) + ")")

# Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
# nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
def xac_debug_obj_flags(parts: Any, acc: XacStrlist) -> XacStrlist:
    if (parts is None):
        return acc
    else:
        a1 = xac_debug_push_each("--debug-rt", nth(2, parts), xac_debug_push_each("--debug-src", nth(1, parts), cons(nth(0, parts), cons("--debug-comp-dir", acc))))
        return xac_push_opt_kv(
            xac_debug_push_each("--debug-map", xac_debug_map_strs(nth(3, parts), None), a1),
            "--debug-rt-root",
            nth(4, parts)
        )

# `OLD=NEW` strings of `(old . new)` pairs, in order.
def xac_debug_map_strs(ps: Any, acc: XacStrlist) -> XacStrlist:
    if (ps is None):
        return reverse(acc)
    else:
        return xac_debug_map_strs(tail(ps), cons((head(head(ps)) + "=" + tail(head(ps))), acc))

# Push `flag path` for every path onto the reversed argv `acc`.
def xac_debug_push_each(flag: str, paths: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (paths is None):
        return acc
    else:
        return xac_debug_push_each(flag, tail(paths), cons(head(paths), cons(flag, acc)))

# True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
# other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
def xac_acr_opts_entry_p(opts: XacOpts) -> bool:
    caps = opts.get("caps")
    return (
        (al_bool((not (caps is None))) and al_bool((not al_equal(caps, "all")))) or
        (
            al_bool((not (opts.get("check-contracts") is None))) or
            (
                al_bool((not (opts.get("debug-spec") is None))) or
                al_bool((not (opts.get("opt-size") is None)))
            )
        )
    )

# Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
# `xac-debug-spec` source description or nil.
def xac_acr_opts_args(opts: XacOpts) -> str:
    spec = opts.get("debug-spec")
    return ("(" + xac_o2_sexp(opts) + " " + ("nil " if al_truthy(opts.get("acr-coop")) else "t ") + ("t " if al_truthy(opts.get("acr-rt-qos")) else "nil ") + xac_lisp_str(al_map_get_or(opts, "caps", "all")) + " " + ("t " if al_truthy(opts.get("check-contracts")) else "nil ") + ("nil" if (spec is None) else spec) + ")")

# Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry.
# local
def xac_air_verified_args(opts: XacOpts, is_a64: bool) -> str:
    full = xac_air_full_prof_args(opts)
    return (al_sub(full, 0, al_wrap((al_len(full) - 1))) + (" t " if al_truthy(is_a64) else " nil ") + al_or(opts.get("debug-spec"), lambda: "nil") + ")")

# Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir.
# !caps: !exec
def xac_run_elf_compile(opts: XacOpts, compiler: str, bin_path: str) -> list[Any]:
    if (al_truthy(xac_has_bad_ctrl_p(opts.get("caps"))) or
        al_truthy(xac_has_bad_ctrl_p(opts.get("trace")))):
        return [1, "", "unsafe control character in compiler option"]
    else:
        is_a64 = xac_a64_target_p(opts)
        use_full = al_or(
            opts.get("profile"),
            lambda: (
                True
                if (not (opts.get("caps") is None))
                else (
                    True
                    if (not (opts.get("check-contracts") is None))
                    else (
                        True
                        if (not (opts.get("trace") is None))
                        else (True if (not (opts.get("opt-size") is None)) else opts.get("no-shake"))
                    )
                )
            )
        )
        in_flags = xac_input_flags(opts)
        tail0 = ["--out-elf", bin_path]
        tail1 = (append(tail0, ["--no-typecheck"]) if al_truthy(opts.get("no-typecheck")) else (append(tail0, ["--strict-types"]) if al_truthy(opts.get("strict-types")) else tail0))
        lse_f = (xac_a64_lse_flag(opts) if al_truthy(is_a64) else None)
        dp_f = (xac_a64_dotprod_flag(opts) if al_truthy(is_a64) else None)
        verify_ir = opts.get("verify-ir")
        fpc = opts.get("fp-contract")
        extra = append(
            (["--verify-ir"] if al_truthy(verify_ir) else None),
            ([lse_f] if al_truthy(lse_f) else None),
            ([dp_f] if al_truthy(dp_f) else None),
            (None if (fpc is None) else [("--fp-contract=" + fpc)])
        )
        tail_2 = (append(tail1, cons("--", extra)) if al_truthy(extra) else tail1)
        cmd = ((
            lambda coop:
                (
                    lambda o2:
                        (
                            lambda base:
                                (
                                    lambda entry:
                                        (
                                            append(
                                                [
                                                    compiler,
                                                    "--call",
                                                    ("xa-acr-compile-a64-elf-opts" if al_truthy(is_a64) else "xa-acr-compile-elf-opts")
                                                ],
                                                in_flags,
                                                ["--args", xac_acr_opts_args(opts)],
                                                tail_2
                                            )
                                            if al_truthy(xac_acr_opts_entry_p(opts))
                                            else append([compiler, "--call", entry], in_flags, tail_2)
                                        )
                                )((xac_acr_rt_qos_entry(base) if al_truthy(opts.get("acr-rt-qos")) else base))
                        )(("xa-acr-compile-a64-elf-coop-packed" if (al_truthy(is_a64) and al_truthy(coop)) else ("xa-acr-compile-a64-elf-o2-packed" if (al_truthy(is_a64) and al_truthy(o2)) else ("xa-acr-compile-a64-elf-packed" if al_truthy(is_a64) else ("xa-acr-compile-elf-coop-packed" if al_truthy(coop) else ("xa-acr-compile-elf-o2-packed" if al_truthy(o2) else "xa-acr-compile-elf-packed"))))))
                )(opts.get("o2"))
        )(opts.get("acr-coop")) if (al_truthy(opts.get("acr")) and (opts.get("acr-fastpath") is None)) else (append(
            [compiler, "--call", "xa-compile-air-elf-verified"],
            in_flags,
            ["--args", xac_air_verified_args(opts, is_a64)],
            tail_2
        ) if al_truthy(verify_ir) else (append(
            [
                compiler,
                "--call",
                ("xa-compile-air-a64-elf-dbg" if al_truthy(is_a64) else "xa-compile-air-m4b-elf-dbg")
            ],
            in_flags,
            ["--args", xac_air_dbg_args(opts, opts.get("debug-spec"))],
            tail_2
        ) if al_truthy(opts.get("debug-spec")) else (append(
            [
                compiler,
                "--call",
                (
                    "xa-compile-air-a64-to-elf-full-prof"
                    if al_truthy(is_a64)
                    else "xa-compile-air-m4b-elf-full-prof"
                )
            ],
            in_flags,
            ["--args", xac_air_full_prof_args(opts)],
            tail_2
        ) if al_truthy(use_full) else (append(
            [
                compiler,
                "--call",
                ("xa-compile-air-a64-to-elf-o0" if al_truthy(is_a64) else "xa-compile-air-m4b-elf-o0")
            ],
            in_flags,
            tail_2
        ) if al_truthy(opts.get("o0")) else (append(
            [
                compiler,
                "--call",
                ("xa-compile-air-a64-to-elf-o2" if al_truthy(is_a64) else "xa-compile-air-m4b-elf-o2")
            ],
            in_flags,
            tail_2
        ) if al_truthy(opts.get("o2")) else append(
            [
                compiler,
                "--call",
                ("xa-compile-air-a64-to-elf-packed" if al_truthy(is_a64) else "xa-compile-air-m4b-elf-packed")
            ],
            in_flags,
            tail_2
        )))))))
        return sys_exec(cmd, "")

# Read a little-endian unsigned 16-bit integer from byte string `s` at `off`.
# local
def xac_elf_u16(s: str, off: int) -> int:
    return (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8)))

# Read a little-endian unsigned 32-bit integer from byte string `s` at `off`.
# local
def xac_elf_u32(s: str, off: int) -> int:
    return ((al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8))) | (al_wrap((al_at(s, al_wrap((off + 2))) << 16)) | al_wrap((al_at(s, al_wrap((off + 3))) << 24))))

# Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs).
# local
def xac_elf_u64_lo(s: str, off: int) -> int:
    return (xac_elf_u32(s, off) + (xac_elf_u32(s, al_wrap((off + 4))) * 4294967296))

# Return true when `rem` consecutive bytes of `s` starting at `off` are all zero.
# local
def xac_elf_zeros_p(s: str, off: int, rem: int) -> bool:
    if (rem <= 0):
        return True
    elif (not al_num_eq(al_at(s, off), 0)):
        return None
    else:
        return xac_elf_zeros_p(s, al_wrap((off + 1)), al_wrap((rem - 1)))

# Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
# slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
# split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
# local
def xac_elf_semi_match_p(seg: str, pos: int) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xac_elf_zeros_p(seg, al_wrap((pos + 40)), 296)
                                    if al_truthy(xac_elf_zeros_p(seg, al_wrap((pos + 8)), 24))
                                    else None
                                )
                                if al_truthy(xac_elf_zeros_p(seg, al_wrap((pos - 80)), 80))
                                else None
                            )
                            if al_num_eq(xac_elf_u32(seg, al_wrap((pos + 36))), 0)
                            else None
                        )
                        if al_num_eq(xac_elf_u32(seg, al_wrap((pos + 32))), 2)
                        else None
                    )
                    if al_num_eq(xac_elf_u32(seg, al_wrap((pos + 4))), 0)
                    else None
                )
                if al_num_eq(xac_elf_u32(seg, pos), 33554432)
                else None
            )
            if (al_wrap((pos + 336)) <= al_len(seg))
            else None
        )
        if (pos >= 80)
        else None
    )

# Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1.
# local
def xac_elf_find_semi_loop(seg: str, pos: int, lim: int, found: int) -> int:
    if (pos > lim):
        return found
    elif al_truthy(xac_elf_semi_match_p(seg, pos)):
        if (found >= 0):
            return -1
        else:
            return xac_elf_find_semi_loop(seg, al_wrap((pos + 8)), lim, pos)
    else:
        return xac_elf_find_semi_loop(seg, al_wrap((pos + 8)), lim, found)

# Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan).
# local
def xac_elf_find_semi(seg: str, is_a64: bool) -> int:
    fast = (1040 if al_truthy(is_a64) else 456)
    if al_truthy(xac_elf_semi_match_p(seg, fast)):
        return fast
    else:
        return xac_elf_find_semi_loop(seg, 80, al_wrap((al_len(seg) - 336)), -1)

# Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
# file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
# local
# !caps: !fs
def xac_elf_semi_seg(fd: int, rw_off: int, rw_sz: int, is_a64: bool) -> str:
    head_2 = fd_pread(fd, (4096 if (rw_sz > 4096) else rw_sz), rw_off)
    if ((rw_sz <= 4096) or
        al_truthy(xac_elf_semi_match_p(head_2, (1040 if al_truthy(is_a64) else 456)))):
        return head_2
    else:
        return fd_pread(fd, (268435456 if (rw_sz > 268435456) else rw_sz), rw_off)

# Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19.
# local
def xac_elf_find_a64_movz(chunk: str, pos: int) -> int:
    if (al_wrap((pos + 16)) > al_len(chunk)):
        return -1
    elif (al_num_eq(xac_elf_u32(chunk, pos), 3533703189) and
        al_num_eq(xac_elf_u32(chunk, al_wrap((pos + 4))), 3531603991) and
        al_num_eq(xac_elf_u32(chunk, al_wrap((pos + 8))), 3531604022) and
        al_num_eq(xac_elf_u32(chunk, al_wrap((pos + 12))), 3943891679)):
        return pos
    else:
        return xac_elf_find_a64_movz(chunk, al_wrap((pos + 4)))

# Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`.
# local
def xac_elf_scan_phdrs(ph: str, idx: int, phnum: int, phent: int, rx: Any, rw: Any) -> tuple[Any, Any]:
    if (idx >= phnum):
        return cons(rx, rw)
    else:
        off = al_wrap((idx * phent))
        ptype = xac_elf_u32(ph, off)
        pflags = xac_elf_u32(ph, al_wrap((off + 4)))
        poff = xac_elf_u64_lo(ph, al_wrap((off + 8)))
        pvaddr = xac_elf_u64_lo(ph, al_wrap((off + 16)))
        pfsz = xac_elf_u64_lo(ph, al_wrap((off + 32)))
        rx1 = (
            cons(poff, pvaddr)
            if ((rx is None) and al_num_eq(ptype, 1) and (not al_num_eq((pflags & 1), 0)))
            else rx
        )
        rw1 = (
            cons(poff, pfsz)
            if ((rw is None) and al_num_eq(ptype, 1) and (not al_num_eq((pflags & 2), 0)))
            else rw
        )
        return xac_elf_scan_phdrs(ph, al_wrap((idx + 1)), phnum, phent, rx1, rw1)

# Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64).
# local
def xac_clamp_elf_gc_size(raw: str, is_a64: bool) -> int:
    v0 = xac_parse_uint(raw)
    v1 = (65536 if (v0 is None) else (65536 if (v0 < 65536) else (1073741824 if (v0 > 1073741824) else v0)))
    v2 = ((al_wrap((v1 + 65535)) & -65536) if al_truthy(is_a64) else (al_wrap((v1 + 4095)) & -4096))
    if (v2 > 1073741824):
        return 1073741824
    else:
        return v2

# Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21).
# local
# !caps: !fs
def xac_patch_elf_gc_size_fd(fd: int, gcsz_s: str) -> XacResult[str]:
    hdr = fd_pread(fd, 64, 0)
    if ((al_len(hdr) < 64) or
        (not al_num_eq(al_at(hdr, 0), 127)) or
        (not al_num_eq(al_at(hdr, 1), 69)) or
        (not al_num_eq(al_at(hdr, 2), 76)) or
        (not al_num_eq(al_at(hdr, 3), 70)) or
        (not al_num_eq(al_at(hdr, 4), 2))):
        return cons(None, "cannot apply --gc-size: output is not an ELF64 executable")
    else:
        mach = xac_elf_u16(hdr, 18)
        is_a64 = al_bool(al_num_eq(mach, 183))
        e_entry = xac_elf_u64_lo(hdr, 24)
        phoff = xac_elf_u64_lo(hdr, 32)
        phent = xac_elf_u16(hdr, 54)
        phnum = xac_elf_u16(hdr, 56)
        if (((not al_num_eq(mach, 62)) and (not al_truthy(is_a64))) or
            (phent < 56) or
            (phnum <= 0) or
            (phnum > 64)):
            return cons(None, "cannot apply --gc-size: unsupported ELF64 header layout")
        else:
            ph = fd_pread(fd, al_wrap((phent * phnum)), phoff)
            segs = (
                cons(None, None)
                if (al_len(ph) < al_wrap((phent * phnum)))
                else xac_elf_scan_phdrs(ph, 0, phnum, phent, None, None)
            )
            rx = head(segs)
            rw = tail(segs)
            if ((rx is None) or (rw is None)):
                return cons(None, "cannot apply --gc-size: missing ELF64 PT_LOAD segments")
            else:
                rw_off = head(rw)
                rw_sz = tail(rw)
                semi_rel = xac_elf_find_semi(xac_elf_semi_seg(fd, rw_off, rw_sz, is_a64), is_a64)
                if (semi_rel < 0):
                    return cons(None, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image")
                else:
                    sz = xac_clamp_elf_gc_size(gcsz_s, is_a64)
                    sz_bytes = bytes_concat([bytes_u32((sz & 4294967295)), bytes_u32(0)])
                    w1 = fd_pwrite(fd, sz_bytes, al_wrap((rw_off + semi_rel)))
                    if (not al_num_eq(w1, 8)):
                        return cons(None, "cannot apply --gc-size: failed writing rt_semi_size")
                    elif (not al_truthy(is_a64)):
                        return cons(True, "")
                    else:
                        entry_off = al_wrap((head(rx) + al_wrap((e_entry - tail(rx)))))
                        chunk = fd_pread(fd, 256, entry_off)
                        mrel = (56 if al_num_eq(xac_elf_find_a64_movz(chunk, 56), 56) else xac_elf_find_a64_movz(chunk, 0))
                        if (mrel < 0):
                            return cons(None, "cannot apply --gc-size: AArch64 _start nursery immediate not found")
                        else:
                            k = (sz >> 16)
                            insn = (3533701141 | al_wrap(((k & 65535) << 5)))
                            w2 = fd_pwrite(fd, bytes_u32(insn), al_wrap((entry_off + mrel)))
                            if al_num_eq(w2, 4):
                                return cons(True, "")
                            else:
                                return cons(None, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate")

# Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
# Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
# !caps: (!fs !try)
def xac_patch_elf_gc_size(bin_path: str, gcsz_s: str) -> XacResult[str]:
    fd = fd_open(bin_path, 66, 0)
    if (fd < 0):
        return cons(None, ("cannot open staged ELF for --gc-size propagation: " + bin_path))
    else:
        tr = xa_try((lambda : xac_patch_elf_gc_size_fd(fd, gcsz_s)))
        _cl = fd_close(fd)
        if al_eq(al_at(tr, 0), sym("ok")):
            return al_at(tr, 1)
        else:
            return cons(None, ("failed applying --gc-size to ELF64 output: " + str(al_at(tr, 1))))

# Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`.
# local
def xac_clamp_elf_max_heap_4k(raw: str, is_a64: bool) -> int:
    v0 = xac_parse_uint(raw)
    v1 = (65536 if (v0 is None) else (65536 if (v0 < 65536) else (4294967296 if (v0 > 4294967296) else v0)))
    v2 = ((al_wrap((v1 + 16383)) & -16384) if al_truthy(is_a64) else (al_wrap((v1 + 4095)) & -4096))
    v3 = (4294967296 if (v2 > 4294967296) else v2)
    return (v3 >> 12)

# Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil.
# local
def xac_elf_find_rx_span(ph: str, idx: int, phnum: int, phent: int) -> Any:
    if (idx >= phnum):
        return None
    else:
        off = al_wrap((idx * phent))
        ptype = xac_elf_u32(ph, off)
        pflags = xac_elf_u32(ph, al_wrap((off + 4)))
        if (al_num_eq(ptype, 1) and (not al_num_eq((pflags & 1), 0))):
            return cons(xac_elf_u64_lo(ph, al_wrap((off + 8))), xac_elf_u64_lo(ph, al_wrap((off + 32))))
        else:
            return xac_elf_find_rx_span(ph, al_wrap((idx + 1)), phnum, phent)

# Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
# Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
# local
def xac_elf_find_mh_loop(seg: str, n1: str, n2: str, min_gap: int, max_gap: int, align4: bool, pos: int, found: int) -> int:
    p = string_find(seg, n1, pos)
    if (p < 0):
        return found
    else:
        hi = al_wrap((p + max_gap))
        hi_c = (al_len(seg) if (hi > al_len(seg)) else hi)
        lo = al_wrap((p + min_gap))
        ok = (
            (al_bool((not al_truthy(align4))) or al_bool(al_num_eq((p & 3), 0))) and
            (
                al_bool((lo < hi_c)) and
                (
                    al_bool((string_find(seg, n2, lo) >= lo)) and
                    al_bool((string_find(seg, n2, lo) <= al_wrap((hi_c - al_len(n2)))))
                )
            )
        )
        if (al_truthy(ok) and (found >= 0)):
            return -2
        elif al_truthy(ok):
            return xac_elf_find_mh_loop(seg, n1, n2, min_gap, max_gap, align4, al_wrap((p + 1)), p)
        else:
            return xac_elf_find_mh_loop(seg, n1, n2, min_gap, max_gap, align4, al_wrap((p + 1)), found)

# Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`.
# local
# !caps: !fs
def xac_patch_elf_max_heap_fd(fd: int, gcmh_s: str) -> XacResult[str]:
    hdr = fd_pread(fd, 64, 0)
    if ((al_len(hdr) < 64) or
        (not al_num_eq(al_at(hdr, 0), 127)) or
        (not al_num_eq(al_at(hdr, 1), 69)) or
        (not al_num_eq(al_at(hdr, 2), 76)) or
        (not al_num_eq(al_at(hdr, 3), 70)) or
        (not al_num_eq(al_at(hdr, 4), 2))):
        return cons(None, "cannot apply --gc-max-heap: output is not an ELF64 executable")
    else:
        mach = xac_elf_u16(hdr, 18)
        is_a64 = al_bool(al_num_eq(mach, 183))
        phoff = xac_elf_u64_lo(hdr, 32)
        phent = xac_elf_u16(hdr, 54)
        phnum = xac_elf_u16(hdr, 56)
        if (((not al_num_eq(mach, 62)) and (not al_truthy(is_a64))) or
            (phent < 56) or
            (phnum <= 0) or
            (phnum > 64)):
            return cons(None, "cannot apply --gc-max-heap: unsupported ELF64 header layout")
        else:
            ph = fd_pread(fd, al_wrap((phent * phnum)), phoff)
            rx = (None if (al_len(ph) < al_wrap((phent * phnum))) else xac_elf_find_rx_span(ph, 0, phnum, phent))
            if (rx is None):
                return cons(None, "cannot apply --gc-max-heap: missing executable PT_LOAD segment")
            else:
                rx_off = head(rx)
                rx_sz = (134217728 if (tail(rx) > 134217728) else tail(rx))
                seg = fd_pread(fd, rx_sz, rx_off)
                raw4k = xac_clamp_elf_max_heap_4k(gcmh_s, is_a64)
                n1 = (
                    bytes_concat([bytes_u32(3531604000), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)])
                    if al_truthy(is_a64)
                    else bytes_concat([bytes_byte(72), bytes_byte(184), bytes_u32(1431633921), bytes_u32(173231432)])
                )
                n2 = (
                    bytes_concat([bytes_u32(3531604032), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)])
                    if al_truthy(is_a64)
                    else bytes_concat([bytes_byte(72), bytes_byte(184), bytes_u32(1431633922), bytes_u32(173231432)])
                )
                pos = xac_elf_find_mh_loop(seg, n1, n2, (16 if al_truthy(is_a64) else 10), (44 if al_truthy(is_a64) else 36), is_a64, 0, -1)
                if al_num_eq(pos, -1):
                    return cons(True, "")
                elif (pos < 0):
                    return cons(None, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site")
                elif al_truthy(is_a64):
                    i0 = (3531603968 | al_wrap(((raw4k & 65535) << 5)))
                    i1 = (4070572032 | al_wrap((((raw4k >> 16) & 65535) << 5)))
                    w = fd_pwrite(fd, bytes_concat([bytes_u32(i0), bytes_u32(i1)]), al_wrap((rx_off + pos)))
                    if al_num_eq(w, 8):
                        return cons(True, "")
                    else:
                        return cons(None, "cannot apply --gc-max-heap: failed patching AArch64 cap")
                else:
                    w = fd_pwrite(fd, bytes_u32(raw4k), al_wrap((rx_off + al_wrap((pos + 2)))))
                    if al_num_eq(w, 4):
                        return cons(True, "")
                    else:
                        return cons(None, "cannot apply --gc-max-heap: failed patching x86-64 cap")

# Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions.
# !caps: (!fs !try)
def xac_patch_elf_max_heap(bin_path: str, gcmh_s: str) -> XacResult[str]:
    fd = fd_open(bin_path, 66, 0)
    if (fd < 0):
        return cons(None, ("cannot open staged ELF for --gc-max-heap propagation: " + bin_path))
    else:
        tr = xa_try((lambda : xac_patch_elf_max_heap_fd(fd, gcmh_s)))
        _cl = fd_close(fd)
        if al_eq(al_at(tr, 0), sym("ok")):
            return al_at(tr, 1)
        else:
            return cons(None, ("failed applying --gc-max-heap to ELF64 output: " + str(al_at(tr, 1))))

# Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size.
# !caps: (!io !fs !exec !try)
def xac_build_elf_as(opts: XacOpts, compiler: str, bin_path: str, bname: str, t0: int, emit_ok: bool) -> int:
    ex = xac_run_elf_compile((
        map_put(opts, "debug-spec", xac_debug_spec(opts, compiler))
        if al_truthy(opts.get("debug-info"))
        else opts
    ), compiler, bin_path)
    rc = nth(0, ex)
    out = nth(1, ex)
    err = nth(2, ex)
    if (not al_num_eq(rc, 0)):
        return xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0)
    else:
        st = xac_try_lstat(bin_path)
        if ((st is None) or
            al_truthy(nth(3, st)) or
            (not al_num_eq((nth(2, st) & 61440), 32768)) or
            (nth(0, st) <= 0)):
            if al_truthy(opts.get("json")):
                return xac_emit_json_err("compile", xac_pick_err_msg(out, err, "compiler produced no output"), 1, t0)
            else:
                xac_forward_io(out, err)
                return xac_err("compiler produced no output")
        else:
            gcsz_s = opts.get("gc-size")
            gcmh_s = opts.get("gc-max-heap")
            pr0 = (
                xac_patch_elf_gc_size(bin_path, gcsz_s)
                if al_truthy(xac_pos_uint_str(gcsz_s))
                else cons(True, "")
            )
            pr = (
                xac_patch_elf_max_heap(bin_path, gcmh_s)
                if (al_truthy(head(pr0)) and al_truthy(xac_pos_uint_str(gcmh_s)))
                else pr0
            )
            if (head(pr) is None):
                return xac_err_opts(opts, "compile", tail(pr), 1, t0)
            else:
                return xac_finish_build_sized(opts, bin_path, bname, err, t0, emit_ok, nth(0, st))

# Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label.
# !caps: (!io !fs !exec !try)
def xac_build_elf(opts: XacOpts, compiler: str, bin_path: str, t0: int, emit_ok: bool) -> int:
    return xac_build_elf_as(opts, compiler, bin_path, "x86-64", t0, emit_ok)

# Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
# (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
def xac_fast_eligible_p(opts: XacOpts) -> bool:
    return (
        al_bool((not (opts.get("fast") is None))) and
        (
            al_bool((not al_truthy(xac_non_x64_target_p(opts)))) and
            (
                al_bool((not al_truthy(xac_obj_mode_p(opts)))) and
                (
                    al_bool((opts.get("emit-air") is None)) and
                    (
                        al_bool((opts.get("emit-air-l") is None)) and
                        (
                            al_bool((opts.get("xao-cache") is None)) and
                            (
                                al_bool((opts.get("gc-size") is None)) and
                                (
                                    al_bool((opts.get("gc-max-heap") is None)) and
                                    (
                                        al_bool((opts.get("verify-ir") is None)) and
                                        (
                                            al_bool((opts.get("opt-size") is None)) and
                                            (
                                                al_bool((not al_equal(opts.get("fp-contract"), "fast"))) and
                                                (al_bool((opts.get("profile") is None)) and al_bool((opts.get("debug-info") is None)))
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

# Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure.
# !caps: (!fs-ro !try)
def xac_current_dir() -> Any:
    r = xa_try((lambda : sys_getcwd()))
    if (al_eq(al_at(r, 0), sym("ok")) and al_truthy(xac_abs_path_p(al_at(r, 1)))):
        return al_at(r, 1)
    else:
        return None

# Absolutize a relative path against the caller's working directory for daemon IPC requests.
def xac_caller_path(cwd: Any, path: str) -> str:
    if al_truthy(xac_abs_path_p(path)):
        return path
    else:
        return xac_path_join(cwd, path)

# Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
# Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
# `xa-compile-air-m4b-*` entries.
# !caps: (!fs !exec !try)
def xac_try_build_fast(opts: XacOpts, compiler: str, bin_path: str) -> bool:
    man = opts.get("manifest")
    src = (man if al_truthy(man) else opts.get("file"))
    cwd = xac_current_dir()
    caps = al_map_get_or(opts, "caps", "all")
    trace = opts.get("trace")
    if ((cwd is None) or
        al_truthy(xac_has_bad_ctrl_p(src)) or
        al_truthy(xac_has_bad_ctrl_p(cwd)) or
        al_truthy(xac_has_bad_ctrl_p(bin_path)) or
        al_truthy(xac_has_bad_ctrl_p(caps)) or
        al_truthy(xac_has_bad_ctrl_p(trace))):
        return None
    else:
        endpoint = xac_daemon_client_endpoint(opts, compiler)
        if (head(endpoint) is None):
            return None
        else:
            sock = head(tail(endpoint))
            fingerprint = tail(tail(endpoint))
            if (not al_truthy(xac_daemon_matches_p(sock, fingerprint))):
                return None
            else:
                no_tc_part = (" t" if al_truthy(opts.get("no-typecheck")) else (" strict" if al_truthy(opts.get("strict-types")) else " nil"))
                shk = al_bool((opts.get("no-shake") is None))
                req = bytes_concat(
                    [
                        "(compile-v2 ",
                        xac_lisp_str(xac_caller_path(cwd, src)),
                        " ",
                        xac_lisp_str(xac_caller_path(cwd, bin_path)),
                        " ",
                        xac_lisp_str(caps),
                        " ",
                        ("t" if al_truthy(shk) else "nil"),
                        " t ",
                        ("t" if al_truthy(opts.get("o2")) else "nil"),
                        " ",
                        ("t" if al_truthy(opts.get("check-contracts")) else "nil"),
                        " ",
                        (xac_lisp_str(trace) if al_truthy(trace) else "nil"),
                        " ",
                        ("t" if al_truthy(man) else "nil"),
                        " nil ",
                        xac_lisp_str(fingerprint),
                        " ",
                        xac_lisp_str(cwd),
                        no_tc_part,
                        ")"
                    ]
                )
                res = xac_ux_rpc(sock, req, "30s", "30000")
                return (
                    (xac_regular_file_p(bin_path) if al_truthy(xac_starts_with_p(tail(res), "OK ")) else None)
                    if al_truthy(head(res))
                    else None
                )

# Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
# ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
# !caps: !exec
def xac_resolve_ext_bin(name: str) -> str:
    sh_cmd = (xac_sh_trust_fns() + "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac")
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
    p = (head(tail(ex)) if al_num_eq(head(ex), 0) else "")
    if (al_len(p) > 0):
        return p
    else:
        return name

# Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
# applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
# !caps: (!io !fs !exec !try)
def xac_run_built(opts: XacOpts, bin_path: str, tmp_bin: bool, used_backend: str, t0: int) -> int:
    run_fn = opts.get("run")
    acr_auto_run = (
        (al_bool((run_fn is None)) if al_truthy(tmp_bin) else None)
        if al_truthy(opts.get("acr"))
        else None
    )
    if ((run_fn is None) and (not al_truthy(acr_auto_run))):
        if al_truthy(tmp_bin):
            xac_safe_unlink(bin_path)
        return 0
    else:
        need_qemu = (
            (al_bool((not al_truthy(xac_jit_host_a64_p()))) if al_truthy(xac_a64_target_p(opts)) else None)
            if al_truthy(opts.get("acr"))
            else None
        )
        qbin = (xac_jit_find_qemu() if al_truthy(need_qemu) else None)
        if (al_truthy(need_qemu) and (qbin is None)):
            if al_truthy(tmp_bin):
                xac_safe_unlink(bin_path)
            return xac_err_opts(
                opts,
                "run",
                "--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
                1,
                t0
            )
        else:
            exe_path = (xac_jit_abs_comp(bin_path) if al_truthy(need_qemu) else xac_explicit_path(bin_path))
            base_cmd = ([exe_path] if (run_fn is None) else [exe_path, "--call", run_fn])
            cmd0 = xac_append_run_flags(base_cmd, opts)
            cmd1 = (cons(qbin, cmd0) if al_truthy(need_qemu) else cmd0)
            acr_w = opts.get("acr-workers")
            cmd = (
                cons(
                    "/bin/sh",
                    cons(
                        "-c",
                        cons(
                            "ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"",
                            cons("alien-acr", cons(acr_w, cmd1))
                        )
                    )
                )
                if (not (acr_w is None))
                else cmd1
            )
            ex = sys_exec(cmd, "")
            rc = nth(0, ex)
            out = nth(1, ex)
            err = nth(2, ex)
            nrc = xac_norm_rc(rc)
            if al_truthy(opts.get("json")):
                if al_num_eq(rc, 0):
                    print(
                        bytes_concat(
                            [
                                "{\"ok\":true,\"stage\":\"run\",\"bin\":",
                                xac_json_str(("" if al_truthy(tmp_bin) else bin_path)),
                                ",\"backend\":",
                                xac_json_str(used_backend),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    )
                else:
                    xac_emit_json_err("run", xac_pick_err_msg(out, err, "program exited with non-zero status"), nrc, t0)
            else:
                xac_forward_io(out, err)
            if al_truthy(tmp_bin):
                xac_safe_unlink(bin_path)
            return nrc

# Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object.
def xac_acr_obj_target_p(opts: XacOpts) -> bool:
    return al_or(
        xac_apple_target_p(opts),
        lambda: al_or(
            xac_android_target_p(opts),
            lambda: (
                (True if al_equal(xac_target_name(opts), "x86-64-linux") else xac_a64_target_p(opts))
                if al_truthy(al_or(xac_effective_lib_p(opts), lambda: xac_obj_mode_p(opts)))
                else None
            )
        )
    )

# Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android).
def xac_acr_obj_kind(opts: XacOpts) -> str:
    if al_truthy(xac_apple_target_p(opts)):
        return "a Mach-O"
    else:
        return "an ELF64"

# Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
# Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
# object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
def xac_apple_acr_obj_argv(opts: XacOpts, compiler: str, obj_path: str) -> XacStrlist:
    entry = (
        "xa-acr-compile-x64-obj-cli"
        if (al_equal(xac_target_name(opts), "x86-64-linux-android") or
            al_equal(xac_target_name(opts), "x86-64-linux"))
        else "xa-acr-compile-a64-obj-cli"
    )
    r_base = reverse([compiler, "--call", entry])
    r_tc = xac_push_opt_flag(r_base, "--strict-types", opts.get("strict-types"))
    r0 = append([obj_path, "--out-obj", xac_target_name(opts), "--target", "--"], r_tc)
    r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts))
    r1f = xac_push_opt_flag(r1, "--freestanding", opts.get("freestanding"))
    r2 = xac_push_opt_kv(r1f, "--lib-prefix", opts.get("lib-prefix"))
    r2a = xac_push_opt_kv(r2, "--gc-size", opts.get("gc-size"))
    r2b = xac_push_opt_kv(r2a, "--emit-header", opts.get("emit-header"))
    r2c = xac_push_opt_kv(r2b, "--emit-modulemap", opts.get("emit-modulemap"))
    r2s = xac_push_opt_flag(r2c, "--strict-c-abi", opts.get("strict-c-abi"))
    lse_f = (xac_a64_lse_flag(opts) if al_truthy(xac_any_a64_target_p(opts)) else None)
    dp_f = (xac_a64_dotprod_flag(opts) if al_truthy(xac_any_a64_target_p(opts)) else None)
    r2d0 = (cons(lse_f, r2s) if (not (lse_f is None)) else r2s)
    r2d = (cons(dp_f, r2d0) if (not (dp_f is None)) else r2d0)
    fpc = opts.get("fp-contract")
    r2e = (r2d if (fpc is None) else cons(("--fp-contract=" + fpc), r2d))
    r3 = cons(xac_opt_flag(opts), r2e)
    r4 = xac_push_opt_kv(r3, "--file", opts.get("file"))
    return reverse(r4)

# Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission).
def xac_obj_compile_argv(opts: XacOpts, compiler: str, obj_path: str) -> XacStrlist:
    if (al_truthy(opts.get("acr")) and al_truthy(xac_acr_obj_target_p(opts))):
        return xac_apple_acr_obj_argv(opts, compiler, obj_path)
    else:
        return xac_stock_obj_compile_argv(opts, compiler, obj_path)

# Build the stock-runtime compiler argv for --out-obj compilation.
def xac_stock_obj_compile_argv(opts: XacOpts, compiler: str, obj_path: str) -> XacStrlist:
    r0 = reverse(
        [
            compiler,
            "--call",
            "xa-compile-air-obj-cli",
            "--",
            "--target",
            xac_target_name(opts),
            "--out-obj",
            obj_path
        ]
    )
    r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts))
    r1f = xac_push_opt_flag(r1, "--freestanding", opts.get("freestanding"))
    r1t = xac_push_opt_kv(r1f, "--lib-tc", opts.get("lib-tc"))
    r2 = xac_push_opt_kv(r1t, "--lib-prefix", opts.get("lib-prefix"))
    r3a = xac_push_opt_kv(r2, "--emit-header", opts.get("emit-header"))
    r3 = xac_push_opt_kv(r3a, "--emit-modulemap", opts.get("emit-modulemap"))
    r4 = xac_push_opt_kv(r3, "--minos", opts.get("minos"))
    r5 = xac_push_opt_kv(r4, "--sdk-version", opts.get("sdk-version"))
    r5a = xac_push_opt_kv(r5, "--gc-size", opts.get("gc-size"))
    r6 = cons(xac_opt_flag(opts), r5a)
    r7 = xac_push_opt_kv(r6, "--caps", opts.get("caps"))
    r8 = (cons("--no-typecheck", r7) if al_truthy(opts.get("no-typecheck")) else (cons("--strict-types", r7) if al_truthy(opts.get("strict-types")) else r7))
    r9 = cons(("--no-shake" if al_truthy(opts.get("no-shake")) else "--shake"), r8)
    r10 = xac_push_opt_flag(
        xac_push_opt_flag(
            xac_push_opt_flag(
                xac_push_opt_flag(r9, "--strict-c-abi", opts.get("strict-c-abi")),
                "--win64-leaf-tier2",
                opts.get("win64-leaf-tier2")
            ),
            "--check-contracts",
            opts.get("check-contracts")
        ),
        "--verify-ir",
        opts.get("verify-ir")
    )
    lse_f = xac_a64_lse_flag(opts)
    dp_f = xac_a64_dotprod_flag(opts)
    r10l = (cons(lse_f, r10) if (not (lse_f is None)) else r10)
    r10a = xac_push_wasm_flags(opts, (cons(dp_f, r10l) if (not (dp_f is None)) else r10l))
    fpc = opts.get("fp-contract")
    r10b = (r10a if (fpc is None) else cons(("--fp-contract=" + fpc), r10a))
    man = opts.get("manifest")
    r10c = xac_push_opt_kv(
        xac_push_opt_kv(r10b, "--mod-cache", opts.get("_mc-dir")),
        "--mod-cache-comp-fp",
        opts.get("_mc-comp-fp")
    )
    r11 = (
        xac_push_opt_kv(r10c, "--aln-manifest", man)
        if (not (man is None))
        else xac_push_opt_kv(r10c, "--file", opts.get("file"))
    )
    return reverse(xac_debug_obj_flags(opts.get("debug-parts"), r11))

# Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l").
def xac_prefix_link_args_loop(items: XacStrlist, pfx: str, acc: XacStrlist) -> XacStrlist:
    if (items is None):
        return acc
    else:
        return xac_prefix_link_args_loop(tail(items), pfx, cons((pfx + head(items)), acc))

# Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil.
# !caps: (!fs-ro !exec !try)
def xac_find_host_bin(name: str) -> Any:
    return xac_jit_find_qemu_one(name)

# Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang).
def xac_android_clang_name(opts: XacOpts) -> str:
    arch = ("x86_64" if al_equal(opts.get("target"), "x86-64-linux-android") else "aarch64")
    return (arch + "-linux-android" + xac_android_api(opts) + "-clang")

# Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil.
# !caps: (!fs-ro !exec !try)
def xac_ndk_env_probe(var: str, name: str) -> Any:
    root = xac_getenv(var)
    if ((root is None) or al_num_eq(al_len(root), 0) or (not al_truthy(xac_abs_path_p(root)))):
        return None
    else:
        p = xac_path_join(root, ("toolchains/llvm/prebuilt/linux-x86_64/bin/" + name))
        if (al_truthy(xac_regular_file_p(p)) and al_truthy(xac_executable_p(p))):
            return p
        else:
            return None

# Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs.
# !caps: (!fs-ro !exec !try)
def xac_find_android_clang(opts: XacOpts) -> Any:
    name = xac_android_clang_name(opts)
    p1 = xac_ndk_env_probe("ANDROID_NDK_HOME", name)
    p2 = (xac_ndk_env_probe("ANDROID_NDK_ROOT", name) if (p1 is None) else p1)
    p3 = (xac_ndk_env_probe("ANDROID_NDK", name) if (p2 is None) else p2)
    if (p3 is None):
        return xac_find_host_bin(name)
    else:
        return p3

# Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil.
# !caps: (!fs-ro !exec !try)
def xac_find_win_linker() -> Any:
    l1 = xac_find_host_bin("lld-link")
    if (l1 is None):
        return xac_find_host_bin("link.exe")
    else:
        return l1

# Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table).
def xac_llvm_ar_path_p(p: str) -> bool:
    return al_bool((string_find(p, "llvm-ar", 0) >= 0))

# Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
# llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
# !caps: (!fs-ro !exec !try)
def xac_find_apple_ar() -> Any:
    ev = xac_getenv("LLVM_AR")
    p1 = (
        ev
        if (stringp(ev) and
            al_truthy(xac_abs_path_p(ev)) and
            al_truthy(xac_llvm_ar_path_p(ev)) and
            al_truthy(xac_regular_file_p(ev)) and
            al_truthy(xac_executable_p(ev)))
        else None
    )
    p2 = (xac_find_host_bin("llvm-ar") if (p1 is None) else p1)
    if ((p2 is None) and al_truthy(xac_host_darwin_p())):
        return xac_find_host_bin("ar")
    else:
        return p2

# Return the active link mode label (link-staticlib, link-shared, link-exe) or nil.
def xac_link_mode(opts: XacOpts) -> Any:
    if (not (opts.get("link-staticlib") is None)):
        return "link-staticlib"
    elif (not (opts.get("link-shared") is None)):
        return "link-shared"
    elif (not (opts.get("link-exe") is None)):
        return "link-exe"
    else:
        return None

# Shell-quote each argv entry in order for a copy-pasteable diagnostic command line.
def xac_argv_quote_loop(argv: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (argv is None):
        return reverse(acc)
    else:
        return xac_argv_quote_loop(tail(argv), cons(xac_sh_quote(head(argv)), acc))

# Render an argv list as a single shell-quoted command line for diagnostics.
def xac_argv_to_cmdline(argv: XacStrlist) -> str:
    return string_join(xac_argv_quote_loop(argv, None), " ")

# Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
# Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
# !caps: (!fs-ro !exec !try)
def xac_preflight_link_tool(opts: XacOpts) -> XacResult[Any]:
    mode = xac_link_mode(opts)
    tgt = xac_target_name(opts)
    dest = al_or(
        opts.get("link-exe"),
        lambda: al_or(opts.get("link-shared"), lambda: opts.get("link-staticlib"))
    )
    if (mode is None):
        return cons(True, None)
    elif (al_equal(mode, "link-staticlib") and al_truthy(xac_apple_target_p(opts))):
        ar = xac_find_apple_ar()
        if (ar is None):
            return cons(
                None,
                ("--link-staticlib for " + tgt + " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):" + " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: " + xac_argv_to_cmdline(xac_build_host_link_argv(opts, "llvm-ar", "<staged>/out.o", dest)))
            )
        else:
            return cons(True, ar)
    elif al_equal(mode, "link-staticlib"):
        ar = xac_find_host_bin("ar")
        if (ar is None):
            return cons(None, "--link-staticlib requires host archiver 'ar' (not found on PATH)")
        else:
            return cons(True, ar)
    elif al_truthy(xac_android_target_p(opts)):
        name = xac_android_clang_name(opts)
        cl = xac_find_android_clang(opts)
        if (cl is None):
            return cons(
                None,
                ("--" + mode + " for " + tgt + " requires Android NDK clang '" + name + "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);" + " exact command: " + xac_argv_to_cmdline(xac_build_host_link_argv(opts, name, "<staged>/out.o", dest)))
            )
        else:
            return cons(True, cl)
    elif al_truthy(xac_windows_target_p(opts)):
        ln = xac_find_win_linker()
        if (ln is None):
            return cons(
                None,
                ("--" + mode + " for " + tgt + " requires lld-link or link.exe (not found on PATH);" + " exact command: " + xac_argv_to_cmdline(xac_build_host_link_argv(opts, "lld-link", "<staged>/out.obj", dest)))
            )
        else:
            return cons(True, ln)
    else:
        cc = (xac_find_apple_cc() if al_truthy(xac_apple_target_p(opts)) else xac_find_host_bin("cc"))
        if (cc is None):
            return cons(None, ("--" + mode + " requires host C compiler 'cc' (not found on PATH)"))
        else:
            return cons(True, cc)

# Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
# `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
# local
# !caps: (!fs-ro !exec !try)
def xac_find_apple_cc() -> Any:
    ev = xac_getenv("CC")
    hit = (None if ((ev is None) or al_num_eq(al_len(ev), 0) or al_truthy(xac_has_bad_path_ctrl_p(ev))) else ((ev if al_truthy(xac_jit_safe_exec_p(ev)) else None) if al_truthy(xac_abs_path_p(ev)) else (None if (string_find(ev, "/", 0) >= 0) else xac_find_host_bin(ev))))
    if (hit is None):
        return xac_find_host_bin("cc")
    else:
        return hit

# Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib).
def xac_wrap_link_args_loop(items: XacStrlist, pfx: str, sfx: str, acc: XacStrlist) -> XacStrlist:
    if (items is None):
        return acc
    else:
        return xac_wrap_link_args_loop(tail(items), pfx, sfx, cons((pfx + head(items) + sfx), acc))

# Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object.
def xac_build_win_link_argv(opts: XacOpts, tool: str, obj_path: str, out_path: str) -> XacStrlist:
    dir_args = xac_wrap_link_args_loop(al_map_get_or(opts, "link-dirs-rev", None), "/libpath:", "", None)
    lib_args = xac_wrap_link_args_loop(al_map_get_or(opts, "link-libs-rev", None), "", ".lib", None)
    sys_libs = ["kernel32.lib", "ws2_32.lib", "bcrypt.lib"]
    head_2 = (
        [tool, "/nologo", "/dll", "/noentry", ("/out:" + out_path), obj_path]
        if (not (opts.get("link-shared") is None))
        else [tool, "/nologo", "/subsystem:console", ("/out:" + out_path), obj_path]
    )
    return append(
        head_2,
        dir_args,
        lib_args,
        sys_libs,
        (None if (not (opts.get("link-shared") is None)) else ["libcmt.lib"])
    )

# Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
# (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
def xac_build_host_link_argv(opts: XacOpts, tool: str, obj_path: str, out_path: str) -> XacStrlist:
    dir_args = xac_prefix_link_args_loop(al_map_get_or(opts, "link-dirs-rev", None), "-L", None)
    lib_args = xac_prefix_link_args_loop(al_map_get_or(opts, "link-libs-rev", None), "-l", None)
    apple = xac_apple_target_p(opts)
    android = xac_android_target_p(opts)
    if ((not (opts.get("link-staticlib") is None)) and
        al_truthy(apple) and
        al_truthy(xac_llvm_ar_path_p(tool))):
        return [tool, "rcsD", "--format=darwin", out_path, obj_path]
    elif (not (opts.get("link-staticlib") is None)):
        return [tool, "rcs", out_path, obj_path]
    elif al_truthy(xac_windows_target_p(opts)):
        return xac_build_win_link_argv(opts, tool, obj_path, out_path)
    elif (not (opts.get("link-shared") is None)):
        head_2 = (append([tool, "-dynamiclib"], xac_darwin_link_arch_args(opts), [obj_path]) if al_truthy(apple) else (append([tool, "-shared", obj_path], xac_android_shared_args(opts)) if al_truthy(android) else append([tool, "-shared", obj_path, "-pthread"], xac_soname_args(opts))))
        return append(
            head_2,
            dir_args,
            lib_args,
            (["-llog", "-o", out_path] if al_truthy(android) else ["-o", out_path])
        )
    else:
        head_2 = (append([tool], xac_darwin_link_arch_args(opts), [obj_path]) if al_truthy(apple) else ([tool, obj_path] if al_truthy(android) else [tool, obj_path, "-pthread"]))
        return append(
            head_2,
            dir_args,
            lib_args,
            ["-o", out_path],
            (["-lpthread", "-lm"] if al_truthy(xac_darwin_target_p(opts)) else None)
        )

# Return the final path component of a POSIX path (the whole path when it has no slash).
# local
def xac_path_basename(path: str) -> str:
    return al_sub(path, al_wrap((xac_last_slash(path, al_wrap((al_len(path) - 1))) + 1)), al_len(path))

# Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls).
# local
def xac_soname_chars_ok_p(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 48) and (c <= 57)) or
            ((c >= 65) and (c <= 90)) or
            ((c >= 97) and (c <= 122)) or
            al_num_eq(c, 46) or
            al_num_eq(c, 95) or
            al_num_eq(c, 43) or
            al_num_eq(c, 45)):
            return xac_soname_chars_ok_p(s, al_wrap((i + 1)))
        else:
            return None

# DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
# (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
def xac_link_soname(opts: XacOpts) -> Any:
    explicit = opts.get("soname")
    dest = opts.get("link-shared")
    if (not (explicit is None)):
        return explicit
    elif ((not (dest is None)) and al_truthy(xac_android_target_p(opts))):
        return xac_path_basename(dest)
    else:
        return None

# Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
# and 1..255 portable bytes other than "." and "..".
def xac_soname_err(opts: XacOpts) -> Any:
    so = xac_link_soname(opts)
    explicit = al_bool((not (opts.get("soname") is None)))
    if (al_truthy(explicit) and (opts.get("link-shared") is None)):
        return "--soname requires --link-shared"
    elif (al_truthy(explicit) and
        (al_truthy(xac_apple_target_p(opts)) or
            al_truthy(xac_windows_target_p(opts)) or
            al_truthy(xac_wasm_target_p(opts)))):
        return "--soname applies only to ELF (Linux / Android) --link-shared outputs"
    elif (so is None):
        return None
    elif (al_num_eq(al_len(so), 0) or
        (al_len(so) > 255) or
        al_equal(so, ".") or
        al_equal(so, "..") or
        (not al_truthy(xac_soname_chars_ok_p(so, 0)))):
        return ("invalid " + (
            "--soname"
            if al_truthy(explicit)
            else "Android soname derived from the --link-shared file name"
        ) + " value: '" + so + "' (expected 1..255 bytes of [A-Za-z0-9._+-]" + (")" if al_truthy(explicit) else "; pass --soname <name>)"))
    else:
        return None

# `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname.
# local
def xac_soname_args(opts: XacOpts) -> XacStrlist:
    so = xac_link_soname(opts)
    if (so is None):
        return None
    else:
        return ["-Xlinker", "-soname", "-Xlinker", so]

# Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
# relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
# local
def xac_android_shared_args(opts: XacOpts) -> XacStrlist:
    return append(xac_soname_args(opts), ["-Wl,-z,noexecstack", "-Wl,-z,text"])

# clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
# ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
# local
def xac_darwin_link_arch_args(opts: XacOpts) -> XacStrlist:
    if al_truthy(xac_darwin_target_p(opts)):
        return ["-arch", "arm64", ("-mmacosx-version-min=" + al_map_get_or(opts, "minos", "14.0"))]
    else:
        return None

# Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm).
def xac_staged_obj_name(opts: XacOpts) -> str:
    if al_truthy(xac_windows_target_p(opts)):
        return "out.obj"
    elif al_truthy(xac_wasm_target_p(opts)):
        return "out.wasm"
    else:
        return "out.o"

# Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json).
# !caps: (!io !fs)
def xac_echo_cross_link_cmd(opts: XacOpts, argv: XacStrlist) -> Any:
    if ((opts.get("json") is None) and
        (opts.get("link-staticlib") is None) and
        (al_truthy(xac_android_target_p(opts)) or al_truthy(xac_windows_target_p(opts)))):
        return xac_write_stderr(("xa_cli: link: " + xac_argv_to_cmdline(argv) + "\n"))
    else:
        return None

# Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
# A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
# !caps: (!io !fs !exec !try)
def xac_do_compile_obj(opts: XacOpts, compiler: str, t0: int) -> int:
    if al_truthy(opts.get("darwin-tmp-link")):
        return xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            dir(xac_mktemp_dir("xa_cli_bin"))(),
            (
                lambda rc:
                    (xac_rm_temp_dir(dir), rc)[-1]
            )(xac_do_compile_obj_at(map_put(opts, "link-exe", xac_path_join(dir, "a.out")), compiler, t0))
        )
    else:
        return xac_do_compile_obj_at(opts, compiler, t0)

# Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH.
# local
# !caps: (!fs-ro !exec !try)
def xac_find_apple_dsymutil() -> Any:
    ev = xac_getenv("DSYMUTIL")
    hit = (None if ((ev is None) or al_num_eq(al_len(ev), 0) or al_truthy(xac_has_bad_path_ctrl_p(ev))) else ((ev if al_truthy(xac_jit_safe_exec_p(ev)) else None) if al_truthy(xac_abs_path_p(ev)) else (None if (string_find(ev, "/", 0) >= 0) else xac_find_host_bin(ev))))
    if (hit is None):
        return xac_find_host_bin("dsymutil")
    else:
        return hit

# Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`.
# local
# !caps: (!fs-ro !exec !try)
def xac_preflight_apple_dsymutil(opts: XacOpts) -> XacResult[Any]:
    if (not al_truthy(xac_apple_debug_link_p(opts))):
        return cons(True, None)
    else:
        ds = xac_find_apple_dsymutil()
        if (ds is None):
            return cons(
                None,
                ("-g with --" + al_or(xac_link_mode(opts), lambda: "link-exe") + " on Apple targets requires 'dsymutil' to generate <out>.dSYM" + " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)")
            )
        else:
            return cons(True, ds)

# True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960).
# local
# !caps: (!fs-ro !try)
def xac_apple_symlink_p(path: str) -> bool:
    lst = xac_try_lstat(path)
    return (al_bool((not (lst is None))) and al_bool(al_num_eq((nth(2, lst) & 61440), 40960)))

# Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically.
# local
# !caps: (!io !fs !exec !try)
def xac_finish_apple_dsym(opts: XacOpts, dsymutil: str, dest: str, staged_obj: str, tmp_dir: str, emit_ok: bool, will_run: bool, tmp_link: bool, bname: str, lerr: str, t0: int) -> int:
    dsym_out = (dest + ".dSYM")
    staged_dsym = xac_path_join(tmp_dir, "out.dSYM")
    dest_arg = (("./" + dest) if ((al_len(dest) > 0) and al_num_eq(al_at(dest, 0), 45)) else dest)
    if al_truthy(xac_apple_symlink_p(dsym_out)):
        xac_safe_unlink(staged_obj)
        xac_rm_temp_dir(tmp_dir)
        xac_safe_unlink(dest)
        return xac_err_opts(opts, "compile", ("refusing symlinked dSYM output: " + dsym_out), 1, t0)
    else:
        dex = sys_exec([dsymutil, dest_arg, "-o", staged_dsym], "")
        drc = nth(0, dex)
        dout = nth(1, dex)
        derr = nth(2, dex)
        xac_safe_unlink(staged_obj)
        if (not al_num_eq(drc, 0)):
            xac_rm_temp_dir(tmp_dir)
            xac_safe_unlink(dest)
            return xac_emit_build_fail(opts, dout, derr, drc, "dsymutil failed", t0)
        elif (xac_try_stat(staged_dsym) is None):
            xac_rm_temp_dir(tmp_dir)
            xac_safe_unlink(dest)
            return xac_err_opts(opts, "compile", ("dsymutil did not produce expected bundle: " + dsym_out), 1, t0)
        elif al_truthy(xac_apple_symlink_p(dsym_out)):
            xac_rm_temp_dir(tmp_dir)
            xac_safe_unlink(dest)
            return xac_err_opts(opts, "compile", ("refusing symlinked dSYM output: " + dsym_out), 1, t0)
        else:
            if (not (xac_try_lstat(dsym_out) is None)):
                xac_rm_temp_dir(dsym_out)
            pub_ok = sys_rename(staged_dsym, dsym_out)
            xac_rm_temp_dir(tmp_dir)
            if (not al_truthy(pub_ok)):
                xac_safe_unlink(dest)
                return xac_err_opts(opts, "compile", ("could not publish dSYM bundle: " + dsym_out), 1, t0)
            else:
                if al_truthy(emit_ok):
                    xac_emit_build_ok(opts, dest, bname, lerr, t0)
                if al_truthy(will_run):
                    return xac_run_built(opts, dest, tmp_link, bname, t0)
                else:
                    return 0

# `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
# Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
# local
# !caps: (!io !fs !exec !try)
def xac_do_compile_obj_at(opts: XacOpts, compiler: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "compile", e, 1, t0)),
        link_tool(xac_preflight_link_tool(opts))(dsymutil_tool(xac_preflight_apple_dsymutil(opts))),
        (
            lambda out_obj:
                (
                    lambda link_exe:
                        (
                            lambda link_shared:
                                (
                                    lambda link_static:
                                        (
                                            lambda dest:
                                                (
                                                    lambda tmp_link:
                                                        (
                                                            lambda will_run:
                                                                (
                                                                    lambda emit_ok:
                                                                        xac_let_ok_with(
                                                                            e(xac_err_opts(opts, "compile", e, 1, t0)),
                                                                            tmp_dir(xac_build_staging_dir(dest))(),
                                                                            (
                                                                                lambda staged_obj:
                                                                                    (
                                                                                        lambda cmd:
                                                                                            (
                                                                                                lambda ex:
                                                                                                    (
                                                                                                        lambda rc:
                                                                                                            (
                                                                                                                lambda out:
                                                                                                                    (
                                                                                                                        lambda err:
                                                                                                                            ((xac_rm_temp_dir(tmp_dir), xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0))[-1] if (not al_num_eq(rc, 0)) else ((xac_rm_temp_dir(tmp_dir), (
                                                                                                                                xac_emit_json_err(
                                                                                                                                    "compile",
                                                                                                                                    xac_pick_err_msg(out, err, "compiler produced no object output"),
                                                                                                                                    1,
                                                                                                                                    t0
                                                                                                                                )
                                                                                                                                if al_truthy(opts.get("json"))
                                                                                                                                else (xac_forward_io(out, err), xac_err("compiler produced no object output"))[-1]
                                                                                                                            ))[-1] if (not al_truthy(xac_regular_file_p(staged_obj))) else ((
                                                                                                                                lambda pub_ok:
                                                                                                                                    (xac_rm_temp_dir(tmp_dir), (
                                                                                                                                        xac_err_opts(opts, "compile", ("could not publish output: " + out_obj), 1, t0)
                                                                                                                                        if (not al_truthy(pub_ok))
                                                                                                                                        else ((xac_emit_build_ok(opts, out_obj, "obj", err, t0) if al_truthy(emit_ok) else None), 0)[-1]
                                                                                                                                    ))[-1]
                                                                                                                            )(sys_rename(staged_obj, out_obj)) if (not (out_obj is None)) else (
                                                                                                                                lambda staged_link:
                                                                                                                                    (
                                                                                                                                        lambda lcmd:
                                                                                                                                            (
                                                                                                                                                lambda _echo:
                                                                                                                                                    (
                                                                                                                                                        lambda lex:
                                                                                                                                                            (
                                                                                                                                                                lambda lrc:
                                                                                                                                                                    (
                                                                                                                                                                        lambda lout:
                                                                                                                                                                            (
                                                                                                                                                                                lambda lerr:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda bname:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda need_dsym:
                                                                                                                                                                                                    ((xac_safe_unlink(staged_obj) if (not al_truthy(need_dsym)) else None), (((xac_safe_unlink(staged_obj) if al_truthy(need_dsym) else None), xac_rm_temp_dir(tmp_dir), xac_emit_build_fail(opts, lout, lerr, lrc, (bname + " failed"), t0))[-1] if (not al_num_eq(lrc, 0)) else (((xac_safe_unlink(staged_obj) if al_truthy(need_dsym) else None), xac_rm_temp_dir(tmp_dir), (
                                                                                                                                                                                                        xac_emit_json_err("compile", xac_pick_err_msg(lout, lerr, (bname + " produced no output")), 1, t0)
                                                                                                                                                                                                        if al_truthy(opts.get("json"))
                                                                                                                                                                                                        else (xac_forward_io(lout, lerr), xac_err((bname + " produced no output")))[-1]
                                                                                                                                                                                                    ))[-1] if (not al_truthy(xac_regular_file_p(staged_link))) else (((xac_safe_unlink(staged_obj) if al_truthy(need_dsym) else None), xac_rm_temp_dir(tmp_dir), xac_err_opts(opts, "compile", ("could not publish output: " + dest), 1, t0))[-1] if (not al_truthy(sys_rename(staged_link, dest))) else (xac_finish_apple_dsym(opts, dsymutil_tool, dest, staged_obj, tmp_dir, emit_ok, will_run, tmp_link, bname, lerr, t0) if al_truthy(need_dsym) else (xac_rm_temp_dir(tmp_dir), (xac_emit_build_ok(opts, dest, bname, lerr, t0) if al_truthy(emit_ok) else None), (xac_run_built(opts, dest, tmp_link, bname, t0) if al_truthy(will_run) else 0))[-1])))))[-1]
                                                                                                                                                                                            )(al_bool((not (dsymutil_tool is None))))
                                                                                                                                                                                    )(("link-staticlib" if (not (link_static is None)) else ("link-shared" if (not (link_shared is None)) else "link-exe")))
                                                                                                                                                                            )(nth(2, lex))
                                                                                                                                                                    )(nth(1, lex))
                                                                                                                                                            )(nth(0, lex))
                                                                                                                                                    )(sys_exec(lcmd, ""))
                                                                                                                                            )(xac_echo_cross_link_cmd(opts, lcmd))
                                                                                                                                    )(xac_build_host_link_argv(opts, link_tool, staged_obj, staged_link))
                                                                                                                            )(xac_path_join(tmp_dir, "out_linked")))))
                                                                                                                    )(nth(2, ex))
                                                                                                            )(nth(1, ex))
                                                                                                    )(nth(0, ex))
                                                                                            )(sys_exec(cmd, ""))
                                                                                    )(xac_obj_compile_argv((
                                                                                            map_put(opts, "debug-parts", xac_debug_parts(opts, compiler))
                                                                                            if al_truthy(opts.get("debug-info"))
                                                                                            else opts
                                                                                        ), compiler, staged_obj))
                                                                            )(xac_path_join(tmp_dir, xac_staged_obj_name(opts)))
                                                                        )
                                                                )((al_bool((not al_truthy(will_run))) if al_truthy(opts.get("json")) else (None if al_truthy(tmp_link) else True)))
                                                        )((
                                                                (
                                                                    True
                                                                    if (not (opts.get("run") is None))
                                                                    else (al_bool((not (opts.get("acr") is None))) if al_truthy(tmp_link) else None)
                                                                )
                                                                if (not (link_exe is None))
                                                                else None
                                                            ))
                                                )(al_bool((not (opts.get("darwin-tmp-link") is None))))
                                        )((
                                                out_obj
                                                if al_truthy(out_obj)
                                                else (link_exe if al_truthy(link_exe) else (link_shared if al_truthy(link_shared) else link_static))
                                            ))
                                )(opts.get("link-staticlib"))
                        )(opts.get("link-shared"))
                )(opts.get("link-exe"))
        )(opts.get("out-obj"))
    )

# Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err).
# local
# !caps: (!fs !exec !try)
def xac_alloc_build_stage(opts: XacOpts, destination: Any, xao_destination: Any) -> XacResult[Any]:
    if al_truthy(xao_destination):
        return cons(True, [None, None])
    elif ((not (destination is None)) and
        (opts.get("xao-cache") is None) and
        (not al_truthy(xac_fast_eligible_p(opts)))):
        stage_dir = xac_dirname(destination)
        sf = xac_alloc_staging_file(stage_dir, "")
        if (pairp(sf) and al_eq(head(sf), sym("file"))):
            return cons(True, [None, tail(sf)])
        else:
            dr = xac_build_staging_dir(destination)
            if al_truthy(head(dr)):
                return cons(True, [tail(dr), None])
            else:
                return dr
    else:
        dr = xac_build_staging_dir(destination)
        if al_truthy(head(dr)):
            return cons(True, [tail(dr), None])
        else:
            return dr

# Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it.
# !caps: (!io !fs !net !exec !try)
def xac_do_compile_with(opts: XacOpts, compiler: str, self_dir: str, t0: int) -> int:
    if al_truthy(xac_freestanding_target_p(opts)):
        return xac_dispatch_freestanding(opts, self_dir, t0)
    elif al_truthy(xac_obj_mode_p(opts)):
        return xac_do_compile_obj(opts, compiler, t0)
    else:
        destination = opts.get("bin")
        xao_destination = (destination if al_truthy(opts.get("xao-cache")) else None)
        return xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            (stage(xac_alloc_build_stage(opts, destination, xao_destination)))(),
            (
                lambda tmp_dir:
                    (
                        lambda staged_file:
                            (
                                lambda staged:
                                    (
                                        lambda fast_staged:
                                            (
                                                lambda will_run:
                                                    (
                                                        lambda emit_ok:
                                                            (
                                                                lambda res:
                                                                    (
                                                                        lambda brc:
                                                                            (
                                                                                lambda used_backend:
                                                                                    (
                                                                                        (
                                                                                            lambda xfiles:
                                                                                                (
                                                                                                    lambda multi_x:
                                                                                                        (
                                                                                                            lambda fb_file:
                                                                                                                (
                                                                                                                    lambda fb_opts:
                                                                                                                        ((xac_rm_temp_dir(tmp_dir) if (not (tmp_dir is None)) else ((lambda _: None)(xa_try((lambda : sys_unlink(staged_file)))) if (not (staged_file is None)) else None)), (
                                                                                                                            xac_do_compile_file(fb_opts, fb_file, compiler, self_dir, t0)
                                                                                                                            if al_truthy(multi_x)
                                                                                                                            else xac_do_compile_with(fb_opts, compiler, self_dir, t0)
                                                                                                                        ))[-1]
                                                                                                                )(map_put(map_del(map_del(map_del(map_del(opts, "xao-cache"), "auto-xao"), "xao-files"), "xao-nan-fallback"), "file", fb_file))
                                                                                                        )((head(xfiles) if (pairp(xfiles) and (not al_truthy(multi_x))) else opts.get("file")))
                                                                                                )((pairp(xfiles) and pairp(tail(xfiles))))
                                                                                        )(opts.get("xao-files"))
                                                                                        if al_num_eq(brc, -2)
                                                                                        else (
                                                                                            lambda run_path:
                                                                                                (
                                                                                                    lambda rc:
                                                                                                        ((xac_rm_temp_dir(tmp_dir) if (not (tmp_dir is None)) else ((lambda _: None)(xa_try((lambda : sys_unlink(staged_file)))) if ((not (staged_file is None)) and (not al_num_eq(brc, 0))) else None)), (
                                                                                                            xac_emit_check_ok(opts, t0)
                                                                                                            if (al_num_eq(rc, 0) and al_truthy(opts.get("check-only")))
                                                                                                            else rc
                                                                                                        ))[-1]
                                                                                                )((
                                                                                                        xac_run_built(opts, run_path, al_bool((destination is None)), used_backend, t0)
                                                                                                        if al_num_eq(brc, 0)
                                                                                                        else brc
                                                                                                    ))
                                                                                        )((
                                                                                                destination
                                                                                                if al_truthy(destination)
                                                                                                else (fast_staged if al_equal(used_backend, "daemon") else staged)
                                                                                            ))
                                                                                    )
                                                                            )(tail(res))
                                                                    )(head(res))
                                                            )((cons(xac_build_xao(opts, compiler, self_dir, staged, t0, emit_ok), "xao") if al_truthy(opts.get("xao-cache")) else ((
                                                                    lambda bname:
                                                                        cons(xac_build_elf_as(opts, compiler, staged, bname, t0, emit_ok), bname)
                                                                )(("acr-a64" if al_truthy(xac_a64_target_p(opts)) else "acr")) if (al_truthy(opts.get("acr")) and (opts.get("acr-fastpath") is None)) else (cons(xac_build_elf_as(opts, compiler, staged, "aarch64", t0, emit_ok), "aarch64") if al_truthy(xac_a64_target_p(opts)) else (cons(xac_finish_build(opts, fast_staged, "daemon", "", t0, emit_ok), "daemon") if (al_truthy(xac_fast_eligible_p(opts)) and
                                                                    al_truthy(xac_try_build_fast(opts, compiler, fast_staged))) else cons(xac_build_elf(opts, compiler, staged, t0, emit_ok), "x86-64"))))))
                                                    )((None if al_truthy(opts.get("check-only")) else (al_bool((not al_truthy(will_run))) if al_truthy(opts.get("json")) else (None if (al_truthy(opts.get("acr")) and (destination is None)) else True))))
                                            )((
                                                    True
                                                    if (not (opts.get("run") is None))
                                                    else (al_bool((destination is None)) if al_truthy(opts.get("acr")) else None)
                                                ))
                                    )((xac_path_join(tmp_dir, "out_fast") if al_truthy(tmp_dir) else None))
                            )((
                                    xao_destination
                                    if al_truthy(xao_destination)
                                    else (staged_file if al_truthy(staged_file) else xac_path_join(tmp_dir, "out_bin"))
                                ))
                    )(al_at(stage, 1))
            )(al_at(stage, 0))
        )

# Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept).
# local
# !caps: !io
def xac_emit_check_ok(opts: XacOpts, t0: int) -> int:
    src = al_or(
        opts.get("orig-file"),
        lambda: al_or(opts.get("file"), lambda: al_or(opts.get("manifest"), lambda: ""))
    )
    ms = xac_format_ms((sys_time_ns() - t0))
    if al_truthy(opts.get("json")):
        print(("{\"ok\":true,\"stage\":\"check\",\"file\":" + xac_json_str(src) + ",\"ms\":" + ms + "}"))
    else:
        print(("Checked " + src + " (no errors, no artifact) in " + ms + " ms"))
    return 0

# Remove the temporary optimized source file and temp directory produced by alien-opt.
# !caps: (!fs !exec !try)
def xac_cleanup_opt_pair(opt_pair: Any):
    if (not (opt_pair is None)):
        xac_safe_unlink(tail(opt_pair))
        return xac_rm_temp_dir(head(opt_pair))
    else:
        return None

# Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction.
# !caps: (!io !fs !exec !try)
def xac_run_egraph_opt(opts: XacOpts, self_dir: str, src_path: str) -> XacResult[Any]:
    return xac_let_ok(
        (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
        (
            lambda tmp_opt:
                (
                    lambda laws_p:
                        (
                            lambda want_stats:
                                (
                                    lambda r0:
                                        (
                                            lambda r1:
                                                (
                                                    lambda r2:
                                                        (
                                                            lambda cmd:
                                                                (
                                                                    lambda ex:
                                                                        (
                                                                            lambda rc:
                                                                                (
                                                                                    lambda out:
                                                                                        (
                                                                                            lambda err:
                                                                                                (
                                                                                                    (xac_rm_temp_dir(tmp_dir), (xac_forward_io(out, err) if (opts.get("json") is None) else None), cons(
                                                                                                        None,
                                                                                                        (
                                                                                                            xac_pick_err_msg(out, err, "alien-opt failed")
                                                                                                            if al_truthy(opts.get("json"))
                                                                                                            else "alien-opt failed"
                                                                                                        )
                                                                                                    ))[-1]
                                                                                                    if (not al_num_eq(rc, 0))
                                                                                                    else ((
                                                                                                        ((xac_write_stdout(out) if al_truthy(want_stats) else None), xac_write_stderr(err))[-1]
                                                                                                        if (opts.get("json") is None)
                                                                                                        else None
                                                                                                    ), cons(True, cons(tmp_dir, tmp_opt)))[-1]
                                                                                                )
                                                                                        )(nth(2, ex))
                                                                                )(nth(1, ex))
                                                                        )(nth(0, ex))
                                                                )(sys_exec(cmd, ""))
                                                        )(reverse(r2))
                                                )((r1 if (laws_p is None) else xac_push_opt_kv(r1, "--laws", laws_p)))
                                        )((r0 if (want_stats is None) else xac_push_opt_flag(r0, "--stats", True)))
                                )(reverse([opt_bin, "--file", src_path, "--out", tmp_opt]))
                        )(opts.get("opt-stats"))
                )(opts.get("opt-laws"))
        )(xac_path_join(tmp_dir, "opt.aln"))
    )

# Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags.
# !caps: (!io !fs !exec !try)
def xac_run_lean_on(opts: XacOpts, self_dir: str, src_path: str, orig_path: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "lean", e, 1, t0)),
        (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
        (
            lambda out_p:
                (
                    lambda mod_p:
                        (
                            lambda stats_p:
                                (
                                    lambda r0:
                                        (
                                            lambda r1:
                                                (
                                                    lambda r2:
                                                        (
                                                            lambda r3:
                                                                (
                                                                    lambda cmd:
                                                                        (
                                                                            lambda ex:
                                                                                (
                                                                                    lambda rc:
                                                                                        (
                                                                                            lambda out:
                                                                                                (
                                                                                                    lambda err:
                                                                                                        (
                                                                                                            lambda nrc:
                                                                                                                (
                                                                                                                    (
                                                                                                                        (print(
                                                                                                                            bytes_concat(
                                                                                                                                [
                                                                                                                                    "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                                                                                                                    xac_json_str(orig_path),
                                                                                                                                    ",\"stdout\":",
                                                                                                                                    xac_json_str(out),
                                                                                                                                    ",\"stderr\":",
                                                                                                                                    xac_json_str(err),
                                                                                                                                    ",\"rc\":0,\"ms\":",
                                                                                                                                    xac_format_ms((sys_time_ns() - t0)),
                                                                                                                                    "}"
                                                                                                                                ]
                                                                                                                            )
                                                                                                                        ), 0)[-1]
                                                                                                                        if al_num_eq(rc, 0)
                                                                                                                        else xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0)
                                                                                                                    )
                                                                                                                    if al_truthy(opts.get("json"))
                                                                                                                    else (xac_forward_io(out, err), nrc)[-1]
                                                                                                                )
                                                                                                        )(xac_norm_rc(rc))
                                                                                                )(nth(2, ex))
                                                                                        )(nth(1, ex))
                                                                                )(nth(0, ex))
                                                                        )(sys_exec(cmd, ""))
                                                                )(reverse(r3))
                                                        )((r2 if (stats_p is None) else xac_push_opt_flag(r2, "--stats", True)))
                                                )((r1 if (mod_p is None) else xac_push_opt_kv(r1, "--module", mod_p)))
                                        )((r0 if (out_p is None) else xac_push_opt_kv(r0, "--out", out_p)))
                                )(reverse([lean_bin, "--file", src_path]))
                        )(opts.get("stats"))
                )(opts.get("lean-module"))
        )(opts.get("lean-out"))
    )

# Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4.
# !caps: (!io !fs !exec !try)
def xac_do_lean(opts: XacOpts, self_dir: str, t0: int) -> int:
    file_p = opts.get("file")
    if al_truthy(opts.get("alien-s")):
        return xac_do_lean_alien_s(opts, self_dir, t0)
    elif al_truthy(opts.get("no-typecheck")):
        return xac_err_opts(
            opts,
            "lean",
            "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
            1,
            t0
        )
    elif al_truthy(xac_non_x64_target_p(opts)):
        return xac_err_opts(opts, "lean", ("--lean does not support --target " + opts.get("target")), 1, t0)
    elif (file_p is None):
        return xac_err_opts(opts, "lean", "--lean requires --file <path>", 1, t0)
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, "lean", ("input file not found: " + file_p), 1, t0)
    elif (not (xac_validate_expand_out(opts, opts.get("lean-out"), "") is None)):
        return xac_err_opts(opts, "lean", xac_validate_expand_out(opts, opts.get("lean-out"), ""), 1, t0)
    else:
        return xac_let_tagged(
            e(xac_err_opts(opts, "lean", e, 1, t0)),
            sym("bundled"),
            work_path0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "lean", e, 1, t0))[-1]),
                sym("expanded"),
                work_path,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
                (
                    xac_let_ok_with(
                        e((xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(opts, "opt", e, 1, t0))[-1]),
                        (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
                        (
                            lambda rc:
                                (xac_cleanup_opt_pair(opt_pair), xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                        )(xac_run_lean_on(opts, self_dir, tail(opt_pair), file_p, t0))
                    )
                    if al_truthy(opts.get("opt"))
                    else (
                        lambda rc:
                            (xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                    )(xac_run_lean_on(opts, self_dir, work_path, file_p, t0))
                )
            )
        )

# Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax.
# !caps: (!io !fs !exec !try)
def xac_run_render_on(opts: XacOpts, self_dir: str, src_path: str, orig_path: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "render", e, 1, t0)),
        (render_bin(xac_resolve_render_bin(opts, self_dir)))(),
        (
            lambda lang_p:
                (
                    lambda out_p:
                        (
                            lambda ann_p:
                                (
                                    lambda stats_p:
                                        (
                                            lambda r0:
                                                (
                                                    lambda r1:
                                                        (
                                                            lambda r2:
                                                                (
                                                                    lambda r3:
                                                                        (
                                                                            lambda cmd:
                                                                                (
                                                                                    lambda ex:
                                                                                        (
                                                                                            lambda rc:
                                                                                                (
                                                                                                    lambda out:
                                                                                                        (
                                                                                                            lambda err:
                                                                                                                (
                                                                                                                    lambda nrc:
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (print(
                                                                                                                                    bytes_concat(
                                                                                                                                        [
                                                                                                                                            "{\"ok\":true,\"stage\":\"render\",\"file\":",
                                                                                                                                            xac_json_str(orig_path),
                                                                                                                                            ",\"lang\":",
                                                                                                                                            xac_json_str(lang_p),
                                                                                                                                            ",\"stdout\":",
                                                                                                                                            xac_json_str(out),
                                                                                                                                            ",\"stderr\":",
                                                                                                                                            xac_json_str(err),
                                                                                                                                            ",\"rc\":0,\"ms\":",
                                                                                                                                            xac_format_ms((sys_time_ns() - t0)),
                                                                                                                                            "}"
                                                                                                                                        ]
                                                                                                                                    )
                                                                                                                                ), 0)[-1]
                                                                                                                                if al_num_eq(rc, 0)
                                                                                                                                else xac_emit_json_err("render", xac_pick_err_msg(out, err, "alien-render failed"), nrc, t0)
                                                                                                                            )
                                                                                                                            if al_truthy(opts.get("json"))
                                                                                                                            else (xac_forward_io(out, err), nrc)[-1]
                                                                                                                        )
                                                                                                                )(xac_norm_rc(rc))
                                                                                                        )(nth(2, ex))
                                                                                                )(nth(1, ex))
                                                                                        )(nth(0, ex))
                                                                                )(sys_exec(cmd, ""))
                                                                        )(reverse(r3))
                                                                )((r2 if (stats_p is None) else xac_push_opt_flag(r2, "--stats", True)))
                                                        )((r1 if (ann_p is None) else xac_push_opt_flag(r1, "--annotate", True)))
                                                )((r0 if (out_p is None) else xac_push_opt_kv(r0, "--out", out_p)))
                                        )(reverse([render_bin, "--file", src_path, "--lang", lang_p]))
                                )(opts.get("stats"))
                        )(opts.get("annotate"))
                )(opts.get("lean-out"))
        )(opts.get("render"))
    )

# Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax.
# !caps: (!io !fs !exec !try)
def xac_do_render(opts: XacOpts, self_dir: str, t0: int) -> int:
    file_p = opts.get("file")
    if al_truthy(xac_non_x64_target_p(opts)):
        return xac_err_opts(opts, "render", ("--render does not support --target " + opts.get("target")), 1, t0)
    elif (file_p is None):
        return xac_err_opts(opts, "render", "--render requires --file <path>", 1, t0)
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, "render", ("input file not found: " + file_p), 1, t0)
    elif (not (xac_validate_expand_out(opts, opts.get("lean-out"), "") is None)):
        return xac_err_opts(opts, "render", xac_validate_expand_out(opts, opts.get("lean-out"), ""), 1, t0)
    else:
        return xac_let_tagged(
            e(xac_err_opts(opts, "render", e, 1, t0)),
            sym("bundled"),
            work_path0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "render", e, 1, t0))[-1]),
                sym("expanded"),
                work_path,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
                (
                    xac_let_ok_with(
                        e((xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), xac_err_opts(opts, "opt", e, 1, t0))[-1]),
                        (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
                        (
                            lambda rc:
                                (xac_cleanup_opt_pair(opt_pair), xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                        )(xac_run_render_on(opts, self_dir, tail(opt_pair), file_p, t0))
                    )
                    if al_truthy(opts.get("opt"))
                    else (
                        lambda rc:
                            (xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), rc)[-1]
                    )(xac_run_render_on(opts, self_dir, work_path, file_p, t0))
                )
            )
        )

# Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking).
# !caps: (!fs-ro !try)
def xac_path_not_regular_p(path: Any) -> bool:
    return (
        True
        if (path is None)
        else (
            True
            if al_num_eq(al_len(path), 0)
            else al_or(xac_has_bad_ctrl_p(path), lambda: al_bool((not al_truthy(xac_lstat_regular_p(path)))))
        )
    )

# Tail-recursively replace every occurrence of needle in text with repl.
def xac_replace_all_loop(text: str, needle: str, repl: str, pos: int, acc: XacStrlist) -> str:
    hit = string_find(text, needle, pos)
    if (hit < 0):
        return bytes_concat(reverse(cons(al_sub(text, pos, al_len(text)), acc)))
    else:
        return xac_replace_all_loop(text, needle, repl, al_wrap((hit + al_len(needle))), cons(repl, cons(al_sub(text, pos, hit), acc)))

# Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics.
def xac_replace_all(text: str, needle: str, repl: str) -> str:
    if (al_num_eq(al_len(needle), 0) or al_equal(needle, repl)):
        return text
    else:
        return xac_replace_all_loop(text, needle, repl, 0, None)

# Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles.
# !caps: (!io !fs !exec !try)
def xac_do_fmt(opts: XacOpts, self_dir: str, t0: int) -> int:
    file_p = opts.get("file")
    orig_p = xac_orig_label(opts, "file")
    in_place = opts.get("fmt-in-place")
    check_only = opts.get("fmt-check")
    if (file_p is None):
        return xac_err_opts(opts, "fmt", "--fmt requires --file <path>", 1, t0)
    elif (al_truthy(in_place) and al_truthy(check_only)):
        return xac_err_opts(opts, "fmt", "--fmt-in-place and --fmt-check are mutually exclusive", 1, t0)
    elif (al_truthy(in_place) and (not (opts.get("orig-file") is None))):
        return xac_err_opts(
            opts,
            "fmt",
            "--fmt-in-place requires a regular file path (not a pipe/fd stream)",
            1,
            t0
        )
    elif (al_truthy(in_place) and al_truthy(xac_path_not_regular_p(file_p))):
        return xac_err_opts(
            opts,
            "fmt",
            ("--fmt-in-place refuses to overwrite symlink or non-regular file: " + orig_p),
            1,
            t0
        )
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, "fmt", ("input file not found: " + orig_p), 1, t0)
    else:
        fres = xac_resolve_fmt_bin(opts, self_dir)
        if (head(fres) is None):
            return xac_err_opts(opts, "fmt", tail(fres), 1, t0)
        else:
            fmt_bin = tail(fres)
            r0 = [fmt_bin]
            r1 = (cons("-i", r0) if al_truthy(in_place) else r0)
            r2 = (cons("--check", r1) if al_truthy(check_only) else r1)
            r3 = (cons("--no-letstar", r2) if al_truthy(opts.get("no-letstar")) else r2)
            r4 = (cons("--no-thread", r3) if al_truthy(opts.get("no-thread")) else r3)
            r5 = (cons("--no-cond", r4) if al_truthy(opts.get("no-cond")) else r4)
            r6 = (cons("--no-and", r5) if al_truthy(opts.get("no-and")) else r5)
            cmd = reverse(cons(file_p, cons("--", r6)))
            ex = sys_exec(cmd, "")
            rc = nth(0, ex)
            out = xac_replace_all(nth(1, ex), file_p, orig_p)
            err = xac_replace_all(nth(2, ex), file_p, orig_p)
            nrc = xac_norm_rc(rc)
            if al_truthy(opts.get("json")):
                if al_num_eq(rc, 0):
                    print(
                        bytes_concat(
                            [
                                "{\"ok\":true,\"stage\":\"fmt\",\"file\":",
                                xac_json_str(orig_p),
                                ",\"in_place\":",
                                ("true" if al_truthy(in_place) else "false"),
                                ",\"check\":",
                                ("true" if al_truthy(check_only) else "false"),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    )
                    return 0
                else:
                    return xac_emit_json_err("fmt", xac_pick_err_msg(out, err, "alien-fmt failed"), nrc, t0)
            else:
                xac_forward_io(out, err)
                return nrc

# Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects).
# !caps: (!fs-ro !exec !try)
def xac_ensure_bundle_cached(xao_dir: Any, bundle_src: str) -> XacResult[str]:
    if ((xao_dir is None) or
        al_num_eq(al_len(xao_dir), 0) or
        al_truthy(xac_has_bad_path_ctrl_p(xao_dir))):
        return cons(None, "invalid --xao-cache path")
    else:
        shit = xac_path_symlink_hit(xao_dir)
        if (not (shit is None)):
            return cons(None, ("Security error: refusing symlinked --xao-cache path: " + shit))
        else:
            script = ("set -eu; PATH=/usr/bin:/bin; umask 077; " + xac_sh_portable_fns() + "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " + "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " + "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " + "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " + "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " + "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " + "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); " + "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " + "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " + "parent=$directory; while :; do " + "if [ -e \"$parent\" ]; then " + "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; " + "mode=$(st %a -- \"$parent\"); " + "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; " + "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " + "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; " + "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; " + "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; " + "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; " + "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\"")
            phys = xac_realpath_missing(xao_dir)
            ex = (
                sys_exec(["/bin/sh", "-c", script, "_", xao_dir, phys], bundle_src)
                if stringp(phys)
                else [1, "", ""]
            )
            if al_num_eq(head(ex), 0):
                return cons(True, head(tail(ex)))
            else:
                return cons(None, ("Cannot prepare source bundle in private XAO cache: " + xao_dir))

