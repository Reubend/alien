# [Alien pure view (python) | 202 fns, 0 structs | 7 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust.
# macro
def xar_lang_case(lang, py_expr, js_expr, rs_expr):
    return [sym("let"), [[sym("lang#"), lang]], [sym("if"), [sym("equal"), sym("lang#"), "py"], py_expr, [sym("if"), [sym("or"), [sym("equal"), sym("lang#"), "js"], [sym("equal"), sym("lang#"), "ts"]], js_expr, rs_expr]]]

# Discovered pure macro (via alien-fmt --discover-macros)
# Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
# macro
def xar_str_eq2(x, a, b):
    return [sym("or"), [sym("equal"), x, a], [sym("equal"), x, b]]

# Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list.
# macro
def xar_core_m_flush(s, seg, i, acc):
    return [sym("if"), [sym("fx>"), i, seg], [sym("cons"), [sym("sub"), s, seg, i], acc], acc]

# Hygienic multi-substring assertion helper (evaluates hay once).
# macro
def xar_has_all_in(h, *needles):
    if (needles is None):
        return [sym("not"), None]
    elif (tail(needles) is None):
        return [sym("xar-str-contains-p"), h, head(needles)]
    else:
        return [sym("and"), [sym("xar-str-contains-p"), h, head(needles)], [sym("xar-has-all-in"), h, *tail(needles)]]

# Evaluate the haystack once and assert that every listed substring appears in it.
# macro
def xar_has_all(hay, *needles):
    if (needles is None):
        return [sym("progn"), hay, [sym("not"), None]]
    else:
        return [sym("let"), [[sym("h#"), hay]], [sym("xar-has-all-in"), sym("h#"), *needles]]

# Self-test parse-and-report wrapper (single-eval, 0-body safe).
# macro
def xar_with_parsed(label, forms_var, src_expr, *body):
    bforms = ([None] if (body is None) else body)
    return [sym("let"), [[sym("lbl#"), label], [sym("pres#"), [sym("xar-parse-lisp"), src_expr]]], [sym("if"), [sym("null"), [sym("car"), sym("pres#")]], [sym("xar-st-report"), sym("lbl#"), None, [sym("cdr"), sym("pres#")]], [sym("let"), [[forms_var, [sym("cdr"), sym("pres#")]]], *bforms]]]

# Write rendered py/js to temp dir, validate with python3/node, unlink, run body.
# macro
def xar_with_py_js_check(td, stem, py_out, js_out, py_ok, py_err, js_ok, js_err, *body):
    bforms = ([None] if (body is None) else body)
    return [sym("let*"), [[sym("td#"), td], [sym("stem#"), stem], [sym("pyo#"), py_out], [sym("jso#"), js_out], [sym("pyp#"), [sym("xar-path-join"), sym("td#"), [sym("cat"), sym("stem#"), ".py"]]], [sym("jsp#"), [sym("xar-path-join"), sym("td#"), [sym("cat"), sym("stem#"), ".js"]]]], [sym("progn"), [sym("write-file"), sym("pyp#"), sym("pyo#")], [sym("write-file"), sym("jsp#"), sym("jso#")], [sym("bind"), [py_ok, py_err], [sym("xar-validate-py"), sym("pyp#")], [sym("bind"), [js_ok, js_err], [sym("xar-validate-js"), sym("jsp#")], [sym("progn"), [sym("xar-safe-unlink"), sym("pyp#")], [sym("xar-safe-unlink"), sym("jsp#")], *bforms]]]]]

# Shared type aliases for common renderer containers and pure higher-order callbacks.
type XarStrList = list[str]

type XarStrSet = dict[str, bool]

type XarStrMap = dict[str, str]

type XarParseRes = tuple[bool, Any]

type XarMapFn[A, B] = Callable[[A], B]

type XarPred[A] = Callable[[A], bool]

# Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
# !caps: !io
def xar_write_stdout(s: str):
    if al_num_eq(al_len(s), 0):
        return None
    else:
        return write_stdout(s)

# Write a diagnostic directly to stderr (fd 2), never falling back to stdout.
# !caps: !io
def xar_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, -1), 10):
        return print_err(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print_err(s)

# Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1.
# !caps: (!io !fs)
def xar_err(msg: str) -> int:
    xar_write_stderr(("alien-render: error: " + msg + "\n"))
    return 1

# Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
# growth.
def xar_rev_append[A](rxs: list[A], tail_2):
    if (rxs is None):
        return tail_2
    else:
        return xar_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety.
def xar_append_fast[A](xs: list[A], ys: list[A]) -> list[A]:
    return xar_rev_append(reverse(xs), ys)

# Tail-recursively apply a pure transform function to every element of a list.
def xar_map_list_loop[A, B](xs: list[A], f: XarMapFn[A, B], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xar_map_list_loop(tail(xs), f, cons(f(head(xs)), acc))

# Map a pure checked function over a list preserving element order.
def xar_map_list[A, B](xs: list[A], f: XarMapFn[A, B]) -> list[B]:
    return xar_map_list_loop(xs, f, None)

# Check whether a pure predicate holds for every element of a list.
def xar_all_p[A](xs: list[A], pred: XarPred[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xar_all_p(tail(xs), pred)
    else:
        return None

# Tail-recursive accumulator keeping only the list elements a pure predicate accepts.
def xar_filter_loop[A](xs: list[A], pred: XarPred[A], acc: list[A]) -> list[A]:
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_filter_loop(tail(xs), pred, (cons(head(xs), acc) if al_truthy(pred(head(xs))) else acc))
    else:
        return reverse(acc)

# Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail.
def xar_filter[A](xs: list[A], pred: XarPred[A]) -> list[A]:
    return xar_filter_loop(xs, pred, None)

# Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
# encountered.
def xar_proper_list_len_loop(xs, acc):
    if (xs is None):
        return acc
    elif pairp(xs):
        return xar_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Return the length of a proper list, or -1 for improper/dotted lists.
def xar_proper_list_len(xs):
    return xar_proper_list_len_loop(xs, 0)

# Predicate checking that a value is nil or a nil-terminated proper list.
def xar_proper_list_p(xs):
    return al_bool((xar_proper_list_len(xs) >= 0))

# Tail-recursively collect the proper-list prefix of a possibly dotted list.
# local
def xar_proper_prefix_loop(xs, acc):
    if pairp(xs):
        return xar_proper_prefix_loop(tail(xs), cons(head(xs), acc))
    else:
        return reverse(acc)

# Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation).
def xar_proper_prefix(xs):
    if al_truthy(xar_proper_list_p(xs)):
        return xs
    else:
        return xar_proper_prefix_loop(xs, None)

# Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
# !caps: !io
def xar_ms_since(t0):
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`).
def xar_format_ms(dt_ns):
    safe_dt = (0 if (dt_ns < 0) else dt_ns)
    tenths = al_div((safe_dt + 50000), 100000)
    whole = al_div(tenths, 10)
    frac = (tenths % 10)
    return (str(whole) + "." + str(frac))

# Return true if a path exists on disk and is not a directory.
# !caps: !fs-ro
def xar_regular_file_p(path):
    st = sys_stat(path)
    return (al_bool((not (st is None))) and al_bool((not al_truthy(nth(3, st)))))

# Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
# !caps: (!fs-ro !try)
def xar_try_regular_file_p(path: str) -> bool:
    r = xa_try((lambda : sys_stat(path)))
    if (not (vecp(r) and al_eq(al_at(r, 0), sym("ok")))):
        return None
    else:
        st = al_at(r, 1)
        return (
            al_bool((not (st is None))) and
            (al_bool((not al_truthy(nth(3, st)))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))
        )

# Unlink a temporary file only if the path is non-nil and refers to an existing regular file.
# !caps: !fs
def xar_safe_unlink(path):
    if ((not (path is None)) and al_truthy(xar_regular_file_p(path))):
        return sys_unlink(path)
    else:
        return None

# Join a directory prefix and child path with `/`, avoiding duplicate slashes.
def xar_path_join(dir: str, name: str) -> str:
    if al_num_eq(al_len(dir), 0):
        return name
    elif al_num_eq(al_at(dir, al_wrap((al_len(dir) - 1))), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`.
def xar_count_lines_loop(s: str, i: int, n: int, acc: int) -> int:
    hit = bytes_find_byte(s, i, 10)
    if (hit < 0):
        return acc
    else:
        return xar_count_lines_loop(s, al_wrap((hit + 1)), n, al_wrap((acc + 1)))

# Count logical lines in a rendered source string, counting a final unterminated line as one.
def xar_count_lines(s: str) -> int:
    n = al_len(s)
    if al_num_eq(n, 0):
        return 0
    else:
        nls = xar_count_lines_loop(s, 0, n, 0)
        if al_num_eq(al_at(s, al_wrap((n - 1))), 10):
            return nls
        else:
            return al_wrap((nls + 1))

# Return true if a haystack byte string contains the given substring.
def xar_str_contains_p(hay: str, needle: str) -> bool:
    if al_num_eq(al_len(needle), 0):
        return True
    else:
        return al_bool((string_find(hay, needle, 0) >= 0))

# Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache.
def xar_spaces_loop(n: int, acc: XarStrList) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    elif (n >= 8):
        return xar_spaces_loop(al_wrap((n - 8)), cons("        ", acc))
    else:
        return xar_spaces_loop(al_wrap((n - 1)), cons(" ", acc))

# Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels.
def xar_indent(lvl: int) -> str:
    clvl = (256 if (lvl > 256) else lvl)
    __xar_case_k = clvl
    if al_equal(__xar_case_k, 0):
        return ""
    elif al_equal(__xar_case_k, 1):
        return "    "
    elif al_equal(__xar_case_k, 2):
        return "        "
    elif al_equal(__xar_case_k, 3):
        return "            "
    elif al_equal(__xar_case_k, 4):
        return "                "
    elif al_equal(__xar_case_k, 5):
        return "                    "
    elif al_equal(__xar_case_k, 6):
        return "                        "
    else:
        return xar_spaces_loop(al_wrap((clvl * 4)), None)

# Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels.
def xar_indent2(lvl: int) -> str:
    clvl = (256 if (lvl > 256) else lvl)
    __xar_case_k = clvl
    if al_equal(__xar_case_k, 0):
        return ""
    elif al_equal(__xar_case_k, 1):
        return "  "
    elif al_equal(__xar_case_k, 2):
        return "    "
    elif al_equal(__xar_case_k, 3):
        return "      "
    elif al_equal(__xar_case_k, 4):
        return "        "
    elif al_equal(__xar_case_k, 5):
        return "          "
    elif al_equal(__xar_case_k, 6):
        return "            "
    else:
        return xar_spaces_loop(al_wrap((clvl * 2)), None)

# Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust.
def xar_lang_indent(lang: str, lvl: int) -> str:
    if al_truthy(xar_str_eq2(lang, "js", "ts")):
        return xar_indent2(lvl)
    else:
        return xar_indent(lvl)

# Return one indentation step string for any supported human target language.
def xar_lang_unit(lang: str) -> str:
    if al_truthy(xar_str_eq2(lang, "js", "ts")):
        return "  "
    elif al_equal(lang, "go"):
        return "\t"
    else:
        return "    "

# Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline.
def xar_indent_cont_loop(s: str, i: int, n: int, pad: str, seg: int, acc: XarStrList) -> str:
    pos = string_find(s, "\n", i)
    if (pos < 0):
        return bytes_concat(reverse(xar_core_m_flush(s, seg, n, acc)))
    else:
        nxt = al_wrap((pos + 1))
        if ((nxt >= n) or al_num_eq(al_at(s, nxt), 10)):
            return xar_indent_cont_loop(s, nxt, n, pad, nxt, cons(al_sub(s, seg, nxt), acc))
        else:
            return xar_indent_cont_loop(s, nxt, n, pad, nxt, cons(pad, cons(al_sub(s, seg, nxt), acc)))

# Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD.
def xar_indent_cont(s: str, pad: str) -> str:
    if (al_num_eq(al_len(pad), 0) or (string_find(s, "\n", 0) < 0)):
        return s
    else:
        return xar_indent_cont_loop(s, 0, al_len(s), pad, 0, None)

# Tail-recursively prepend elements of REVS in reverse order onto TAIL.
def xar_chain_rev_append(revs: XarStrList, tail_2: XarStrList) -> XarStrList:
    if (revs is None):
        return tail_2
    else:
        return xar_chain_rev_append(tail(revs), cons(head(revs), tail_2))

# Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS.
def xar_chain_pad(lang: str, depth: int, cap: int) -> str:
    d = (cap if (depth > cap) else depth)
    if (d <= 0):
        return ""
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return xar_spaces_loop(al_wrap((d * 2)), None)
    elif al_equal(lang, "cpp"):
        return xar_spaces_loop(al_wrap((d * 2)), None)
    else:
        return xar_spaces_loop(al_wrap((d * 4)), None)

# Format one inline candidate for a chained `and`/`or`/conditional frame around ACC.
# local
def xar_andor_frame_inline(kind, a: str, b: str, acc: str, lang: str) -> str:
    if al_eq(kind, sym("bool")):
        return ("(" + a + " " + b + " " + acc + ")")
    elif al_eq(kind, sym("or-fn")):
        return ("al_or(" + a + ", " + b + acc + ")")
    elif al_eq(kind, sym("and")):
        return xar_lang_case(lang, ("(" + acc + " if " + a + " else " + b + ")"), ("(" + a + " ? " + acc + " : " + b + ")"), ("(if " + a + " { " + acc + " } else { " + b + " })"))
    else:
        return xar_lang_case(lang, ("(" + b + " if " + a + " else " + acc + ")"), ("(" + a + " ? " + b + " : " + acc + ")"), ("(if " + a + " { " + b + " } else { " + acc + " })"))

# Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame.
# local
def xar_andor_frame_ml(kind, a: str, b: str, lang: str, depth: int):
    is_js = xar_str_eq2(lang, "js", "ts")
    p0 = xar_chain_pad(lang, depth, 200)
    p1 = xar_chain_pad(lang, al_wrap((depth + 1)), 200)
    p2 = xar_chain_pad(lang, al_wrap((depth + 2)), 200)
    if al_eq(kind, sym("bool")):
        return (("(\n" + p1 + xar_indent_cont(a, p1) + " " + b + "\n" + p1), ("\n" + p0 + ")"), al_wrap((depth + 1)))
    elif al_eq(kind, sym("or-fn")):
        return (("al_or(\n" + p1 + xar_indent_cont(a, p1) + ",\n" + p1 + b), ("\n" + p0 + ")"), al_wrap((depth + 1)))
    elif al_eq(kind, sym("and")):
        return xar_lang_case(lang, (("(\n" + p1), ("\n" + p1 + "if " + xar_indent_cont(a, p1) + "\n" + p1 + "else " + xar_indent_cont(b, p1) + "\n" + p0 + ")"), al_wrap((depth + 1))), (("(\n" + p1 + xar_indent_cont(a, p1) + "\n" + p2 + "? "), ("\n" + p2 + ": " + xar_indent_cont(b, p2) + "\n" + p0 + ")"), al_wrap((depth + 2))), (("if " + xar_indent_cont(a, p1) + " {\n" + p1), ("\n" + p0 + "} else {\n" + p1 + xar_indent_cont(b, p1) + "\n" + p0 + "}"), al_wrap((depth + 1))))
    else:
        return xar_lang_case(lang, (("(\n" + p1 + xar_indent_cont(b, p1) + "\n" + p1 + "if " + xar_indent_cont(a, p1) + "\n" + p1 + "else "), ("\n" + p0 + ")"), al_wrap((depth + 1))), (("(\n" + p1 + xar_indent_cont(a, p1) + "\n" + p2 + "? " + xar_indent_cont(b, p2) + "\n" + p2 + ": "), ("\n" + p0 + ")"), al_wrap((depth + 2))), (("if " + xar_indent_cont(a, p1) + " {\n" + p1 + xar_indent_cont(b, p1) + "\n" + p0 + "} else {\n" + p1), ("\n" + p0 + "}"), (al_wrap((depth + 2)) if al_truthy(is_js) else al_wrap((depth + 1)))))

# Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`.
# local
def xar_andor_chain_ml(frames, acc: str, lang: str, depth: int, rev_pfxs: XarStrList, sfxs: XarStrList) -> str:
    if (frames is None):
        mid = xar_indent_cont(acc, xar_chain_pad(lang, depth, 200))
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    else:
        fr = head(frames)
        pfx, sfx, nxt_d = xar_andor_frame_ml(fr[0], fr[1], fr[2], lang, depth)
        return xar_andor_chain_ml(tail(frames), acc, lang, nxt_d, cons(pfx, rev_pfxs), cons(sfx, sfxs))

# Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N).
def xar_andor_chain(frames, acc: str, lang: str) -> str:
    if (frames is None):
        return acc
    else:
        fr = head(frames)
        can_in = (al_bool((al_len(acc) <= 96)) and al_bool((string_find(acc, "\n", 0) < 0)))
        inline = (xar_andor_frame_inline(fr[0], fr[1], fr[2], acc, lang) if al_truthy(can_in) else "")
        if (al_truthy(can_in) and (al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
            return xar_andor_chain(tail(frames), inline, lang)
        else:
            return xar_andor_chain_ml(reverse(frames), acc, lang, 0, None, None)

# Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units.
# local
def xar_py_iife_chain_ml(frames, acc: str, depth: int, rev_pfxs: XarStrList, sfxs: XarStrList) -> str:
    if (frames is None):
        mid = xar_indent_cont(acc, xar_chain_pad("py", depth, 512))
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    else:
        fr = head(frames)
        ps_s = fr[0]
        arg_s = fr[1]
        p0 = xar_chain_pad("py", depth, 512)
        p1 = xar_chain_pad("py", al_wrap((depth + 1)), 512)
        p2 = xar_chain_pad("py", al_wrap((depth + 2)), 512)
        pfx = ("(\n" + p1 + "lambda " + ps_s + ":\n" + p2)
        sfx = ("\n" + p0 + ")(" + xar_indent_cont(arg_s, p1) + ")")
        return xar_py_iife_chain_ml(tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))

# Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N).
def xar_py_iife_chain(frames, acc: str) -> str:
    if (frames is None):
        return acc
    else:
        fr = head(frames)
        ps_s = fr[0]
        arg_s = fr[1]
        can_in = (al_bool((al_len(acc) <= 96)) and al_bool((string_find(acc, "\n", 0) < 0)))
        inline = (("(lambda " + ps_s + ": " + acc + ")(" + arg_s + ")") if al_truthy(can_in) else "")
        if (al_truthy(can_in) and (al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
            return xar_py_iife_chain(tail(frames), inline)
        else:
            return xar_py_iife_chain_ml(reverse(frames), acc, 0, None, None)

# Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line.
def xar_list_needs_wrap_p(items: XarStrList, total: int, limit: int) -> bool:
    if (items is None):
        return al_bool((total > limit))
    else:
        it = head(items)
        if (string_find(it, "\n", 0) >= 0):
            return True
        else:
            next_tot = al_wrap((total + al_wrap((al_len(it) + (0 if (tail(items) is None) else 2)))))
            if (next_tot > limit):
                return True
            else:
                return xar_list_needs_wrap_p(tail(items), next_tot, limit)

# Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item.
def xar_fmt_delim_items_loop(items: XarStrList, unit: str, trail: bool, acc: XarStrList) -> str:
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        it = xar_indent_cont(head(items), unit)
        rem = tail(items)
        end_s = (",\n" if ((not (rem is None)) or al_truthy(trail)) else "\n")
        return xar_fmt_delim_items_loop(rem, unit, trail, cons((unit + it + end_s), acc))

# Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees).
# local
def xar_any_item_over_p(items: XarStrList, cap: int) -> bool:
    if (items is None):
        return None
    elif (al_len(head(items)) > cap):
        return True
    else:
        return xar_any_item_over_p(tail(items), cap)

# Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long.
def xar_fmt_delim(open: str, close: str, items: XarStrList, unit: str, trail: bool, limit: int) -> str:
    if (items is None):
        return (open + close)
    elif ((tail(items) is None) and (string_find(head(items), "\n", 0) < 0)):
        return (open + head(items) + close)
    elif al_truthy(xar_any_item_over_p(items, 8192)):
        return (open + string_join(items, ", ") + close)
    elif al_truthy(xar_list_needs_wrap_p(items, al_wrap((al_len(open) + al_len(close))), limit)):
        return (open + "\n" + xar_fmt_delim_items_loop(items, unit, trail, None) + close)
    else:
        return (open + string_join(items, ", ") + close)

# Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters.
# local
def xar_simple_scalar_atom_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 10) or
            al_num_eq(cc, 13) or
            al_num_eq(cc, 9) or
            al_num_eq(cc, 32) or
            al_num_eq(cc, 40) or
            al_num_eq(cc, 41) or
            al_num_eq(cc, 44) or
            al_num_eq(cc, 59) or
            al_num_eq(cc, 91) or
            al_num_eq(cc, 93) or
            al_num_eq(cc, 123) or
            al_num_eq(cc, 125)):
            return None
        else:
            return xar_simple_scalar_atom_loop(s, al_wrap((i + 1)), n)

# True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace.
def xar_simple_scalar_atom_p(s: str) -> bool:
    n = al_len(s)
    return ((xar_simple_scalar_atom_loop(s, 0, n) if (n <= 24) else None) if (n > 0) else None)

# True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`.
# local
def xar_all_simple_scalar_atoms_p(items: XarStrList) -> bool:
    if (items is None):
        return True
    elif al_truthy(xar_simple_scalar_atom_p(head(items))):
        return xar_all_simple_scalar_atoms_p(tail(items))
    else:
        return None

# Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy.
# local
def xar_fmt_delim_packed_loop(items: XarStrList, unit: str, trail: bool, plim: int, ulen: int, cur: XarStrList, cur_len: int, lines: XarStrList) -> str:
    if (items is None):
        if (cur is None):
            return bytes_concat(reverse(lines))
        else:
            last_line = (unit + string_join(reverse(cur), ", ") + (",\n" if al_truthy(trail) else "\n"))
            return bytes_concat(reverse(cons(last_line, lines)))
    else:
        it = head(items)
        rem = tail(items)
        ilen = al_len(it)
        comma_len = (1 if ((not (rem is None)) or al_truthy(trail)) else 0)
        if (cur is None):
            return xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, None), al_wrap((ulen + ilen)), lines)
        else:
            cand_len = al_wrap((cur_len + al_wrap((2 + ilen))))
            if (al_wrap((cand_len + comma_len)) <= plim):
                return xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, cur), cand_len, lines)
            else:
                line = (unit + string_join(reverse(cur), ", ") + ",\n")
                return xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, None), al_wrap((ulen + ilen)), cons(line, lines))

# Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines.
def xar_fmt_delim_packed(open: str, close: str, items: XarStrList, unit: str, trail: bool, limit: int) -> str:
    if (items is None):
        return (open + close)
    elif ((tail(items) is None) and (string_find(head(items), "\n", 0) < 0)):
        return (open + head(items) + close)
    elif al_truthy(xar_any_item_over_p(items, 8192)):
        return (open + string_join(items, ", ") + close)
    elif (not al_truthy(xar_list_needs_wrap_p(items, al_wrap((al_len(open) + al_len(close))), limit))):
        return (open + string_join(items, ", ") + close)
    elif ((xar_proper_list_len(items) >= 4) and al_truthy(xar_all_simple_scalar_atoms_p(items))):
        plim = (80 if (limit > 80) else limit)
        return (open + "\n" + xar_fmt_delim_packed_loop(items, unit, trail, plim, al_len(unit), None, 0, None) + close)
    else:
        return (open + "\n" + xar_fmt_delim_items_loop(items, unit, trail, None) + close)

# Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly.
def xar_fmt_bin_chain_loop(parts: XarStrList, op: str, unit: str, first: bool, acc: XarStrList) -> str:
    if (parts is None):
        return bytes_concat(reverse(acc))
    else:
        it = xar_indent_cont(head(parts), unit)
        rem = tail(parts)
        pfx = ("(" if al_truthy(first) else unit)
        end_s = (")" if (rem is None) else (" " + op + "\n"))
        return xar_fmt_bin_chain_loop(rem, op, unit, None, cons((pfx + it + end_s), acc))

# Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long.
def xar_fmt_bin_chain(parts: XarStrList, op: str, unit: str, limit: int) -> str:
    sep = (" " + op + " ")
    np = xar_proper_list_len(parts)
    gaps = (al_wrap((np - 1)) if (np > 1) else 0)
    if (not al_truthy(xar_list_needs_wrap_p(parts, al_wrap((2 + al_wrap((al_len(op) * gaps)))), limit))):
        return ("(" + string_join(parts, sep) + ")")
    else:
        return xar_fmt_bin_chain_loop(parts, op, unit, True, None)

# Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals.
def xar_has_depth0_nl_loop(s: str, i: int, n: int, depth: int, in_str: int, esc: bool) -> bool:
    if (i >= n):
        return None
    else:
        cc = al_at(s, i)
        if (not al_num_eq(in_str, 0)):
            if al_truthy(esc):
                return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, None)
            elif al_num_eq(cc, 92):
                return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, True)
            elif al_num_eq(cc, in_str):
                return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, 0, None)
            else:
                return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, None)
        elif (al_num_eq(cc, 34) or al_num_eq(cc, 39)):
            return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, cc, None)
        elif (al_num_eq(cc, 40) or al_num_eq(cc, 91) or al_num_eq(cc, 123)):
            return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0, None)
        elif (al_num_eq(cc, 41) or al_num_eq(cc, 93) or al_num_eq(cc, 125)):
            return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, (al_wrap((depth - 1)) if (depth > 0) else 0), 0, None)
        elif (al_num_eq(cc, 10) and al_num_eq(depth, 0)):
            return True
        else:
            return xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, 0, None)

# Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid.
def xar_wrap_py_cond(c: str) -> str:
    if (string_find(c, "\n", 0) < 0):
        return c
    elif al_truthy(xar_has_depth0_nl_loop(c, 0, al_len(c), 0, 0, None)):
        return ("(\n    " + xar_indent_cont(c, "    ") + "\n)")
    else:
        return c

# Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte.
def xar_hex_nibble(v: int) -> str:
    if (v < 10):
        return bytes_byte(al_wrap((48 + v)))
    else:
        return bytes_byte(al_wrap((87 + v)))

# Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals.
def xar_escape_ctrl(cc: int) -> str:
    __xar_case_k = cc
    if al_equal(__xar_case_k, 10):
        return "\\n"
    elif al_equal(__xar_case_k, 13):
        return "\\r"
    elif al_equal(__xar_case_k, 9):
        return "\\t"
    elif al_equal(__xar_case_k, 34):
        return "\\\""
    elif al_equal(__xar_case_k, 92):
        return "\\\\"
    else:
        return ("\\x" + xar_hex_nibble(((cc >> 4) & 15)) + xar_hex_nibble((cc & 15)))

# Tail-recursively slice and escape a byte string into a double-quoted host string literal.
def xar_escape_str_loop(s: str, i: int, n: int, seg: int, acc: XarStrList) -> str:
    if (i >= n):
        acc2 = xar_core_m_flush(s, seg, i, acc)
        return bytes_concat(cons("\"", reverse(cons("\"", acc2))))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_escape_ctrl(cc), acc2))
        else:
            return xar_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)

# Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
# and control bytes.
def xar_escape_str(s: str) -> str:
    return xar_escape_str_loop(s, 0, al_len(s), 0, None)

# ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
# Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
# is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
# the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
# uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
# Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
def xar_cont_p(s, i, n, lo, hi):
    return (al_bool((i < n)) and (al_bool((al_at(s, i) >= lo)) and al_bool((al_at(s, i) <= hi))))

# Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
# ill-formed/surrogate/overlong bytes.
def xar_utf8_seq_len(s, i, n):
    c = al_at(s, i)
    if (c < 128):
        return 1
    elif ((c >= 194) and (c <= 223)):
        if al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191)):
            return 2
        else:
            return 0
    elif al_num_eq(c, 224):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 160, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 237):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 128, 159)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif ((c >= 225) and (c <= 239)):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 240):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 144, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif ((c >= 241) and (c <= 243)):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif al_num_eq(c, 244):
        if (al_truthy(xar_cont_p(s, al_wrap((i + 1)), n, 128, 143)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    else:
        return 0

# Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust).
def xar_bad_byte_esc(c, lang):
    if al_equal(lang, "rust"):
        return "\\u{FFFD}"
    else:
        return ("\\udc" + xar_hex_nibble(((c >> 4) & 15)) + xar_hex_nibble((c & 15)))

# Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape.
# local
def xar_bidi_esc(s: str, i: int, bk: int, lang: str) -> str:
    c0 = al_at(s, i)
    c1 = al_at(s, al_wrap((i + 1)))
    cp = (
        (al_wrap(((c0 & 31) << 6)) | (c1 & 63))
        if al_num_eq(bk, 2)
        else ((al_wrap(((c0 & 15) << 12)) | al_wrap(((c1 & 63) << 6))) | (al_at(s, al_wrap((i + 2))) & 63))
    )
    h = (xar_hex_nibble(((cp >> 12) & 15)) + xar_hex_nibble(((cp >> 8) & 15)) + xar_hex_nibble(((cp >> 4) & 15)) + xar_hex_nibble((cp & 15)))
    if al_equal(lang, "rust"):
        return ("\\u{" + h + "}")
    else:
        return ("\\u" + h)

# SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals.
def xar_ascii_scan4(s, i, lim):
    if (i > lim):
        return i
    elif al_num_eq((bytes_u32_at(s, i) & 2155905152), 0):
        return xar_ascii_scan4(s, al_wrap((i + 4)), lim)
    else:
        return i

# Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan.
def xar_find_non_ascii(s, i, n):
    i0 = xar_ascii_scan4(s, i, al_wrap((n - 4)))
    return xar_find_non_ascii_tail(s, i0, n)

# Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes.
def xar_find_non_ascii_tail(s, i, n):
    if (i >= n):
        return n
    elif (al_at(s, i) >= 128):
        return i
    else:
        return xar_find_non_ascii_tail(s, al_wrap((i + 1)), n)

# Find the next NUL once per span; n is the sentinel when no more remain.
# local
def xar_find_nul(s: str, i: int, n: int) -> int:
    p = bytes_find_byte(s, i, 0)
    if (p < 0):
        return n
    else:
        return p

# Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix.
# local
def xar_fix_bytes_loop(s: str, i: int, n: int, seg: int, nul: int, lang: str, acc: XarStrList) -> str:
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse(xar_core_m_flush(s, seg, n, acc)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 0):
            next = al_wrap((i + 1))
            return xar_fix_bytes_loop(s, next, n, next, xar_find_nul(s, next, n), lang, cons("?", xar_core_m_flush(s, seg, i, acc)))
        elif (c < 128):
            return xar_fix_bytes_loop(s, xar_find_non_ascii(s, al_wrap((i + 1)), nul), n, seg, nul, lang, acc)
        else:
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                return xar_fix_bytes_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), nul, lang, cons(xar_bidi_esc(s, i, bk, lang), xar_core_m_flush(s, seg, i, acc)))
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_fix_bytes_loop(s, al_wrap((i + k)), n, seg, nul, lang, acc)
                else:
                    return xar_fix_bytes_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), nul, lang, cons(xar_bad_byte_esc(c, lang), xar_core_m_flush(s, seg, i, acc)))

# Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
# zero raw NUL bytes remain.
def xar_fix_bytes(s: str, lang: str) -> str:
    n = al_len(s)
    nul = xar_find_nul(s, 0, n)
    p = xar_find_non_ascii(s, 0, nul)
    if (p >= n):
        return s
    else:
        return xar_fix_bytes_loop(s, p, n, 0, nul, lang, None)

# Tail-recursively populate a unique map-backed membership set from a list of keys.
# !unique: m: (!map a bool), -> (!map a bool)
def xar_list_to_set_loop[A](xs: list[A], m: dict[A, bool]) -> dict[A, bool]:
    if (xs is None):
        return m
    else:
        return xar_list_to_set_loop(tail(xs), map_put(m, head(xs), True))

# Convert a list of keys into an O(1)-lookup map set.
def xar_list_to_set[A](xs: list[A]) -> dict[A, bool]:
    return xar_list_to_set_loop(xs, {})

# Tail-recursively copy vector elements from back to front into a cons list.
def xar_vec_to_list_loop[A](v: list[A], i: int, acc: list[A]) -> list[A]:
    if (i < 0):
        return acc
    else:
        return xar_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))

# Convert a vector into a proper list preserving element order.
def xar_vec_to_list[A](v: list[A]) -> list[A]:
    return xar_vec_to_list_loop(v, al_wrap((al_len(v) - 1)), None)

# Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I.
# local
def xar_core_m_ls_ps_p(s, i, n, cc) -> bool:
    return (
        al_bool(al_num_eq(cc, 226)) and
        (
            al_bool((al_wrap((i + 2)) < n)) and
            (
                al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 128)) and
                (
                    al_bool(al_num_eq(al_at(s, al_wrap((i + 2))), 168)) or
                    al_bool(al_num_eq(al_at(s, al_wrap((i + 2))), 169))
                )
            )
        )
    )

# Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
# truncate to 120 bytes for `--annotate` comments.
def xar_compact_str_loop(s, i, n, seg, acc, last_ws):
    if ((i >= n) or (i >= 120)):
        acc2 = xar_core_m_flush(s, seg, i, acc)
        out = (s if ((acc is None) and al_num_eq(seg, 0) and (i >= n)) else bytes_concat(reverse(acc2)))
        if (i < n):
            return (out + "...")
        else:
            return out
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 0):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", acc2), None)
        elif al_truthy(xar_core_m_ls_ps_p(s, i, n, cc)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_compact_str_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), (acc2 if al_truthy(last_ws) else cons(" ", acc2)), True)
        elif (al_num_eq(cc, 10) or al_num_eq(cc, 13) or al_num_eq(cc, 9) or al_num_eq(cc, 32)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), (acc2 if al_truthy(last_ws) else cons(" ", acc2)), True)
        elif (cc >= 128):
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                acc2 = xar_core_m_flush(s, seg, i, acc)
                return xar_compact_str_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", acc2), None)
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_compact_str_loop(s, al_wrap((i + k)), n, seg, acc, None)
                else:
                    acc2 = xar_core_m_flush(s, seg, i, acc)
                    return xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", acc2), None)
        else:
            return xar_compact_str_loop(s, al_wrap((i + 1)), n, seg, acc, None)

# Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `*/`
# and `/*` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
def xar_sanitize_comment_loop(s, i, n, seg, is_block, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse(xar_core_m_flush(s, seg, i, acc)))
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 0):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", acc2))
        elif (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", acc2))
        elif al_truthy(xar_core_m_ls_ps_p(s, i, n, cc)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            return xar_sanitize_comment_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), is_block, cons(" ", acc2))
        elif (al_truthy(is_block) and
            (al_wrap((i + 1)) < n) and
            al_truthy((
                lambda d:
                    (
                        (al_bool(al_num_eq(cc, 42)) and al_bool(al_num_eq(d, 47))) or
                        (al_bool(al_num_eq(cc, 47)) and al_bool(al_num_eq(d, 42)))
                    )
            )(al_at(s, al_wrap((i + 1)))))):
            acc2 = xar_core_m_flush(s, seg, al_wrap((i + 1)), acc)
            return xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", acc2))
        elif (cc >= 128):
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                acc2 = xar_core_m_flush(s, seg, i, acc)
                return xar_sanitize_comment_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), is_block, cons("?", acc2))
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_sanitize_comment_loop(s, al_wrap((i + k)), n, seg, is_block, acc)
                else:
                    acc2 = xar_core_m_flush(s, seg, i, acc)
                    return xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", acc2))
        else:
            return xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, seg, is_block, acc)

# Make arbitrary text safe to embed inside a single-line or block comment in any target language.
def xar_sanitize_comment(s, is_block):
    return xar_sanitize_comment_loop(s, 0, al_len(s), 0, is_block, None)

# Format a single-line source annotation comment showing the original Alien S-expression for
# `--annotate`.
def xar_annotate_line(form, lang):
    if al_truthy(xar_t11_synth_def_p(form)):
        return ""
    else:
        pfx = ("# Alien: " if al_equal(lang, "py") else ("% Alien: " if al_equal(lang, "erl") else ("; Alien: " if al_equal(lang, "compact") else "// Alien: ")))
        raw = format_sexp(xar_t11_src_view(form))
        cmp = xar_compact_str_loop(raw, 0, al_len(raw), 0, None, None)
        return (pfx + cmp + "\n")

# True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
# `-default-` stem), which `--annotate` must never present as user source.
def xar_t11_synth_def_p(form) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h:
                            al_bool((string_find(string_downcase(str((head(h) if pairp(h) else h))), "-default-", 0) >= 0))
                    )(head(tail(form)))
                    if pairp(tail(form))
                    else None
                )
                if al_equal(str(head(form)), "def-")
                else None
            )
            if symbolp(head(form))
            else None
        )
        if pairp(form)
        else None
    )

# Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
# stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
def xar_t11_src_view(form):
    if (not pairp(form)):
        return form
    elif (al_truthy(xar_proper_list_p(form)) and
        al_truthy(xar_impl_form_p(form)) and
        (not (xar_impl_default_stub_lows(form) is None))):
        return xar_t11_src_view_list(xar_filter(form, (lambda d: al_bool((not (al_truthy(xar_t11_marker_p(d)) or
            (pairp(d) and al_truthy(xar_np_def_p(d)) and al_truthy(xar_impl_member_stub_p(form, d)))))))), None)
    elif (symbolp(head(form)) and al_truthy(xar_t11_helper_op(str(head(form))))):
        op = xar_t11_helper_op(str(head(form)))
        args = xar_t11_src_view_list(tail(form), None)
        if (al_equal(op, "from") and pairp(args)):
            return head(args)
        elif (pairp(args) and
            pairp(head(args)) and
            symbolp(head(head(args))) and
            al_equal(str(head(head(args))), op) and
            al_truthy(xar_str_in_list_p(op, ["+", "-", "*"]))):
            return cons(head(head(args)), xar_append_fast(tail(head(args)), tail(args)))
        else:
            return cons(string_to_symbol(op), args)
    else:
        return xar_t11_src_view_list(form, None)

# Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers.
# local
def xar_t11_src_view_list(xs, acc):
    if (not pairp(xs)):
        return xar_rev_append(acc, xar_t11_src_view(xs))
    elif al_truthy(xar_t11_marker_p(head(xs))):
        return xar_t11_src_view_list(tail(xs), acc)
    else:
        return xar_t11_src_view_list(tail(xs), cons(xar_t11_src_view(head(xs)), acc))

# Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`.
# local
def xar_t11_helper_op(nm: str):
    if al_truthy(xar_str_eq2(nm, "al-int-add", "al-num-add")):
        return "+"
    elif al_truthy(xar_str_eq2(nm, "al-int-sub", "al-num-sub")):
        return "-"
    elif al_truthy(xar_str_eq2(nm, "al-int-mul", "al-num-mul")):
        return "*"
    elif al_equal(nm, "al-num-from"):
        return "from"
    elif al_equal(nm, "al-num-lt"):
        return "<"
    elif al_equal(nm, "al-num-gt"):
        return ">"
    elif al_equal(nm, "al-num-le"):
        return "<="
    elif al_equal(nm, "al-num-ge"):
        return ">="
    else:
        return None

# Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
def xar_skip_shebang(s, n):
    if ((n >= 2) and al_num_eq(al_at(s, 0), 35) and al_num_eq(al_at(s, 1), 33)):
        nl = bytes_find_byte(s, 2, 10)
        if (nl < 0):
            return n
        else:
            return al_wrap((nl + 1))
    else:
        return 0

# Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning.
def xar_skip_ws(s, idx, n):
    p = bytes_skip_ws(s, idx)
    if (p >= n):
        return n
    elif al_num_eq(al_at(s, p), 59):
        nl = bytes_find_byte(s, al_wrap((p + 1)), 10)
        if (nl < 0):
            return n
        else:
            return xar_skip_ws(s, al_wrap((nl + 1)), n)
    else:
        return p

# Locate the first backslash before a closing quote, or return -1 when the string needs no
# unescaping.
def xar_find_bs_before(s, idx, end):
    if (idx >= end):
        return -1
    elif al_num_eq(al_at(s, idx), 92):
        return idx
    else:
        return xar_find_bs_before(s, al_wrap((idx + 1)), end)

# |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
# unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
def xar_bar_end(s, i, n):
    if (i >= n):
        return n
    else:
        c = al_at(s, i)
        if al_num_eq(c, 92):
            return xar_bar_end(s, al_wrap((i + 2)), n)
        elif al_num_eq(c, 124):
            return al_wrap((i + 1))
        else:
            return xar_bar_end(s, al_wrap((i + 1)), n)

# Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
# compiler reader.
def xar_atom_end(s, i, n, from_):
    if al_num_eq(al_at(s, i), 124):
        return xar_bar_end(s, al_wrap((i + 1)), n)
    else:
        return bytes_scan_atom(s, from_)

# Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners.
# local
def xar_fast_skip_sexpr(src: str, idx: int, n: int, depth: int) -> int:
    p = bytes_skip_ws(src, idx)
    if (p >= n):
        return n
    else:
        cc = al_at(src, p)
        if al_num_eq(cc, 41):
            if (depth <= 1):
                return al_wrap((p + 1))
            else:
                return xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, al_wrap((depth - 1)))
        elif al_num_eq(cc, 40):
            return xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, al_wrap((depth + 1)))
        elif al_num_eq(cc, 59):
            nl = bytes_find_byte(src, al_wrap((p + 1)), 10)
            if (nl < 0):
                return n
            else:
                return xar_fast_skip_sexpr(src, al_wrap((nl + 1)), n, depth)
        elif al_num_eq(cc, 34):
            return xar_fast_skip_sexpr(src, xar_cs_skip_str(src, al_wrap((p + 1)), n), n, depth)
        elif al_num_eq(cc, 124):
            return xar_fast_skip_sexpr(src, xar_bar_end(src, al_wrap((p + 1)), n), n, depth)
        elif (al_num_eq(cc, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            return xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, al_wrap((depth + 1)))
        elif (al_num_eq(cc, 39) or al_num_eq(cc, 96)):
            return xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, depth)
        elif al_num_eq(cc, 44):
            step = (2 if ((al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64)) else 1)
            return xar_fast_skip_sexpr(src, al_wrap((p + step)), n, depth)
        else:
            end = bytes_scan_atom(src, al_wrap((p + 1)))
            return xar_fast_skip_sexpr(src, (al_wrap((p + 1)) if (end <= p) else end), n, depth)

# Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
# vector literals: #(a b) is carried as (__xa_vec_lit a b).
# Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
# `(__xa_vec_lit ...)` forms.
def xar_vl_list(x, acc):
    if pairp(x):
        return xar_vl_list(tail(x), cons(xar_vl(head(x)), acc))
    else:
        return xar_rev_append(acc, xar_vl(x))

# Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation.
def xar_vl_vec(v, i, acc):
    if (i < 0):
        return cons(sym("__xa_vec_lit"), acc)
    else:
        return xar_vl_vec(v, al_wrap((i - 1)), cons(xar_vl(al_at(v, i)), acc))

# Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
# nodes.
def xar_vl(x):
    if pairp(x):
        return xar_vl_list(x, None)
    elif vecp(x):
        return xar_vl_vec(x, al_wrap((al_len(x) - 1)), None)
    else:
        return x

# the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
def xar_lc_first(msg):
    if (stringp(msg) and (al_len(msg) > 0)):
        return (string_downcase(al_sub(msg, 0, 1)) + al_sub(msg, 1, al_len(msg)))
    else:
        return msg

# Zero-allocation check: does parsed AST contain any vector literal #( ... )?
def xar_has_vec_loop(x):
    if pairp(x):
        a = head(x)
        if (vecp(a) or (pairp(a) and al_truthy(xar_has_vec_loop(a)))):
            return True
        else:
            return xar_has_vec_loop(tail(x))
    elif vecp(x):
        return True
    else:
        return None

# Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack.
# local
def xar_ast_depth_push_vec(v, i: int, d: int, t1: int, stk):
    if (i < 0):
        return stk
    else:
        el = al_at(v, i)
        return xar_ast_depth_push_vec(v, al_wrap((i - 1)), d, t1, (cons([el, d, t1], stk) if (pairp(el) or vecp(el)) else stk))

# Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector.
# local
def xar_ast_depth_push(x, d: int, tot: int, stk):
    if (pairp(x) or vecp(x)):
        return cons([x, d, tot], stk)
    else:
        return stk

# Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened.
# local
def xar_ast_depth_push_cond(cs, d: int, t1: int, stk):
    if (not pairp(cs)):
        return xar_ast_depth_push(cs, al_wrap((d + 1)), t1, stk)
    else:
        cl = head(cs)
        return xar_ast_depth_push_cond(tail(cs), d, t1, (
            xar_ast_depth_push(head(cl), al_wrap((d + 1)), t1, xar_ast_depth_push(tail(cl), d, t1, stk))
            if pairp(cl)
            else xar_ast_depth_push(cl, al_wrap((d + 1)), t1, stk)
        ))

# Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
# Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
# local
def xar_ast_depth_exceeds_p(stk, cap: int, tot_cap: int) -> bool:
    if (stk is None):
        return None
    else:
        item = head(stk)
        x = al_at(item, 0)
        d = al_at(item, 1)
        tot = al_at(item, 2)
        rest = tail(stk)
        if ((d > cap) or (tot > tot_cap)):
            return True
        elif pairp(x):
            a = head(x)
            b = tail(x)
            if (al_eq(a, sym("if")) and
                pairp(b) and
                pairp(tail(b)) and
                ((tail(tail(b)) is None) or (pairp(tail(tail(b))) and (tail(tail(tail(b))) is None)))):
                s1 = (
                    xar_ast_depth_push(head(tail(tail(b))), d, al_wrap((tot + 1)), rest)
                    if pairp(tail(tail(b)))
                    else rest
                )
                s2 = xar_ast_depth_push(head(tail(b)), d, al_wrap((tot + 1)), s1)
                s3 = xar_ast_depth_push(head(b), al_wrap((d + 1)), al_wrap((tot + 1)), s2)
                return xar_ast_depth_exceeds_p(s3, cap, tot_cap)
            elif (al_eq(a, sym("cond")) and pairp(b)):
                return xar_ast_depth_exceeds_p(xar_ast_depth_push_cond(b, d, al_wrap((tot + 1)), rest), cap, tot_cap)
            elif (al_eq(a, sym("cons")) and pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
                s1 = xar_ast_depth_push(head(tail(b)), d, al_wrap((tot + 1)), rest)
                s2 = xar_ast_depth_push(head(b), al_wrap((d + 1)), al_wrap((tot + 1)), s1)
                return xar_ast_depth_exceeds_p(s2, cap, tot_cap)
            elif (al_eq(a, sym("quote")) and pairp(b) and (tail(b) is None)):
                return xar_ast_depth_exceeds_p(xar_ast_depth_push(head(b), d, al_wrap((tot + 1)), rest), cap, tot_cap)
            else:
                s1 = xar_ast_depth_push(b, d, tot, rest)
                s2 = xar_ast_depth_push(a, al_wrap((d + 1)), al_wrap((tot + 1)), s1)
                return xar_ast_depth_exceeds_p(s2, cap, tot_cap)
        elif vecp(x):
            return xar_ast_depth_exceeds_p(xar_ast_depth_push_vec(x, al_wrap((al_len(x) - 1)), d, al_wrap((tot + 1)), rest), cap, tot_cap)
        else:
            return xar_ast_depth_exceeds_p(rest, cap, tot_cap)

# Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
# lower-casing error text.
def xar_parse_lisp(src: str) -> XarParseRes:
    r = try_parse_lisp(src)
    if al_eq(al_at(r, 0), sym("ok")):
        ast = al_at(r, 1)
        if al_truthy(xar_ast_depth_exceeds_p([[ast, 0, 0]], 2048, 8192)):
            return cons(None, "AST nesting depth exceeds maximum (2048)")
        else:
            return cons(
                True,
                (
                    ast
                    if ((string_find(src, "#(", 0) < 0) or (not al_truthy(xar_has_vec_loop(ast))))
                    else xar_vl(ast)
                )
            )
    else:
        return cons(None, xar_lc_first(al_at(r, 1)))

# Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
# as bare identifiers.
def xar_kw_py() -> dict[Any, Any]:
    return xar_list_to_set([
        "False",
        "None",
        "True",
        "and",
        "as",
        "assert",
        "async",
        "await",
        "break",
        "class",
        "continue",
        "def",
        "del",
        "elif",
        "else",
        "except",
        "finally",
        "for",
        "from",
        "global",
        "if",
        "import",
        "in",
        "is",
        "lambda",
        "nonlocal",
        "not",
        "or",
        "pass",
        "raise",
        "return",
        "try",
        "while",
        "with",
        "yield",
        "match",
        "case",
        "type"
    ])

# Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers.
def xar_kw_js() -> dict[Any, Any]:
    return xar_list_to_set([
        "var",
        "let",
        "const",
        "function",
        "return",
        "class",
        "new",
        "delete",
        "in",
        "of",
        "default",
        "switch",
        "case",
        "break",
        "continue",
        "try",
        "catch",
        "finally",
        "throw",
        "typeof",
        "void",
        "this",
        "super",
        "import",
        "export",
        "null",
        "true",
        "false",
        "do",
        "while",
        "for",
        "if",
        "else",
        "with",
        "yield",
        "await",
        "async",
        "enum",
        "interface",
        "package",
        "private",
        "protected",
        "public",
        "static",
        "implements",
        "debugger",
        "arguments",
        "eval",
        "extends",
        "instanceof"
    ])

# Reserved Rust keywords (including strict and reserved-for-future keywords).
def xar_kw_rust() -> dict[Any, Any]:
    return xar_list_to_set([
        "fn",
        "let",
        "mut",
        "match",
        "if",
        "else",
        "loop",
        "while",
        "for",
        "in",
        "return",
        "struct",
        "enum",
        "impl",
        "trait",
        "pub",
        "use",
        "mod",
        "type",
        "const",
        "static",
        "ref",
        "move",
        "self",
        "Self",
        "super",
        "crate",
        "where",
        "as",
        "break",
        "continue",
        "true",
        "false",
        "async",
        "await",
        "dyn",
        "box",
        "extern",
        "unsafe",
        "abstract",
        "become",
        "do",
        "final",
        "macro",
        "override",
        "priv",
        "try",
        "typeof",
        "unsized",
        "virtual",
        "yield"
    ])

# Return the reserved-keyword map for the selected target language.
def xar_kw_map(lang: str) -> dict[Any, Any]:
    if al_equal(lang, "py"):
        return xar_kw_py()
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return xar_kw_js()
    else:
        return xar_kw_rust()

# Test whether an ASCII byte is alphanumeric or an underscore.
def xar_is_alnum_or_under(cc):
    return (
        (al_bool((cc >= 97)) and al_bool((cc <= 122))) or
        (
            (al_bool((cc >= 65)) and al_bool((cc <= 90))) or
            ((al_bool((cc >= 48)) and al_bool((cc <= 57))) or al_bool(al_num_eq(cc, 95)))
        )
    )

# Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged.
def xar_cap_cc(cc):
    if ((cc >= 97) and (cc <= 122)):
        return bytes_byte(al_wrap((cc - 32)))
    else:
        return bytes_byte(cc)

# Return true for targets that use camelCase identifier sanitization (JS and TS).
def xar_is_camel(lang):
    return xar_str_eq2(lang, "js", "ts")

# Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
# camelCase identifier tokens.
def xar_san_special(cc, camel, has_out):
    __xar_case_k = cc
    if al_equal(__xar_case_k, 63):
        if al_truthy(camel):
            return "P"
        else:
            return "_p"
    elif al_equal(__xar_case_k, 33):
        if al_truthy(camel):
            return "Bang"
        else:
            return "_bang"
    elif al_equal(__xar_case_k, 43):
        if al_truthy(camel):
            return "Plus"
        else:
            return "_plus_"
    elif al_equal(__xar_case_k, 42):
        if al_truthy(camel):
            return "Star"
        else:
            return "_star_"
    elif al_equal(__xar_case_k, 47):
        if al_truthy(camel):
            return "Div"
        else:
            return "_div_"
    elif al_equal(__xar_case_k, 60):
        if al_truthy(camel):
            return "Lt"
        else:
            return "_lt_"
    elif al_equal(__xar_case_k, 62):
        if al_truthy(camel):
            return "Gt"
        else:
            return "_gt_"
    elif al_equal(__xar_case_k, 61):
        if al_truthy(camel):
            return "Eq"
        else:
            return "_eq_"
    elif al_equal(__xar_case_k, 46):
        if al_truthy(camel):
            return "Dot"
        else:
            return "_dot_"
    elif al_equal(__xar_case_k, 58):
        return "_"
    else:
        if al_truthy(has_out):
            return "_"
        else:
            return "_"

# Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
# `->` into `to`/`_to_`.
def xar_san_loop(s, i, n, seg, camel, cap_next, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse(xar_core_m_flush(s, seg, i, acc)))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            tok = (("to" if (acc2 is None) else "To") if al_truthy(camel) else "_to_")
            return xar_san_loop(s, al_wrap((i + 2)), n, al_wrap((i + 2)), camel, camel, cons(tok, acc2))
        elif al_num_eq(cc, 45):
            acc2 = xar_core_m_flush(s, seg, i, acc)
            if al_truthy(camel):
                return xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, al_bool((not (acc2 is None))), (cons("_", acc2) if (acc2 is None) else acc2))
            else:
                return xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons("_", acc2))
        elif al_truthy(xar_is_alnum_or_under(cc)):
            if (al_truthy(cap_next) and (cc >= 97) and (cc <= 122)):
                acc2 = xar_core_m_flush(s, seg, i, acc)
                return xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons(xar_cap_cc(cc), acc2))
            else:
                return xar_san_loop(s, al_wrap((i + 1)), n, seg, camel, None, acc)
        else:
            acc2 = xar_core_m_flush(s, seg, i, acc)
            tok = xar_san_special(cc, camel, al_bool((not (acc2 is None))))
            return xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons(tok, acc2))

# Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
# a target keyword.
def xar_fix_ident_head(s, kw):
    s1 = ("_" if al_num_eq(al_len(s), 0) else s)
    c0 = al_at(s1, 0)
    s2 = (("_" + s1) if ((c0 >= 48) and (c0 <= 57)) else s1)
    if (s2 in kw):
        return (s2 + "_")
    else:
        return s2

# Find the byte index of the last `/` in a symbol name, or -1 if none exists.
def xar_last_slash_loop(s, i, n, last):
    if (i >= n):
        return last
    else:
        return xar_last_slash_loop(s, al_wrap((i + 1)), n, (i if al_num_eq(al_at(s, i), 47) else last))

# Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
# the division operators `/`, `fx/` and `f64/`.
# local
def xar_core_m_sym_slash(raw, n):
    if (al_equal(raw, "/") or
        al_equal(raw, "fx/") or
        al_equal(raw, "f64/") or
        (bytes_find_byte(raw, 0, 47) < 0)):
        return -1
    else:
        return xar_last_slash_loop(raw, 0, n, -1)

# Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified.
def xar_bare_head(hn: str):
    n = al_len(hn)
    sl = xar_core_m_sym_slash(hn, n)
    if ((sl > 0) and (al_wrap((sl + 1)) < n)):
        return (al_sub(hn, 0, sl), al_sub(hn, al_wrap((sl + 1)), n))
    else:
        return ("", hn)

# Split a dotted module path (e.g. `a.b.c`) into its component segment strings.
def xar_split_dot_loop(s: str, i: int, n: int, start: int, acc: XarStrList) -> XarStrList:
    if (i >= n):
        return reverse(cons(al_sub(s, start, n), acc))
    elif al_num_eq(al_at(s, i), 46):
        return xar_split_dot_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(al_sub(s, start, i), acc))
    else:
        return xar_split_dot_loop(s, al_wrap((i + 1)), n, start, acc)

# Sanitize each segment of a dotted module path into a target-valid identifier.
def xar_fmt_mod_segs(segs: XarStrList, lang: str, kw: dict[Any, Any], acc: XarStrList) -> XarStrList:
    if (acc is None):
        return xar_map_list(segs, (lambda seg: xar_sanitize_ident(seg, lang, kw)))
    else:
        return xar_append_fast(reverse(acc), xar_map_list(segs, (lambda seg: xar_sanitize_ident(seg, lang, kw))))

# Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS.
def xar_fmt_mod_path(modraw: str, lang: str, kw: dict[Any, Any]) -> str:
    sep = ("::" if al_equal(lang, "rust") else ".")
    segs = xar_split_dot_loop(modraw, 0, al_len(modraw), 0, None)
    fsegs = xar_fmt_mod_segs(segs, lang, kw, None)
    return string_join(fsegs, sep)

# Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map.
def xar_kw_lang_from_map(kw):
    if ("mut" in kw):
        return "rust"
    elif ("elif" in kw):
        return "py"
    else:
        return "ts"

# Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
# preserving `_`.
def xar_sanitize_ident(raw, lang, kw):
    if al_equal(raw, "_"):
        return "_"
    else:
        sc = kw.get(sym("scache"))
        hit = (None if (sc is None) else sc.get(raw))
        if (not (hit is None)):
            return hit
        else:
            mg = kw.get(("mg: " + raw))
            if (not (mg is None)):
                return mg
            else:
                return xar_sanitize_ident_base(raw, lang, kw)

# `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
# (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
# a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
# Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
# like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
def xar_qual_prefix_ok(raw, pfx, kw):
    return (
        al_bool((not al_truthy(xar_top_slash_sym_p(raw, kw)))) and
        (al_bool((not ("qm-on" in kw))) or al_bool((("qm: " + string_downcase(pfx)) in kw)))
    )

# Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
# helper of one), so splitting it at the slash would resolve it to the wrong entity.
def xar_top_slash_sym_p(raw, kw):
    return (al_bool((not (kw is None))) and al_bool((("tl: " + string_downcase(raw)) in kw)))

# Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
# Lisp names.
def xar_sanitize_ident_base(raw, lang, kw):
    if al_equal(raw, "_"):
        return "_"
    else:
        n = al_len(raw)
        sl = xar_core_m_sym_slash(raw, n)
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
            pfx = al_sub(raw, 0, sl)
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            sep = ("::" if al_equal(lang, "rust") else ".")
            return (xar_fmt_mod_path(pfx, lang, kw) + sep + xar_sanitize_ident(mem, lang, kw))
        else:
            camel = xar_is_camel(lang)
            base = xar_san_loop(raw, 0, n, 0, camel, None, None)
            fixed = xar_fix_ident_head(base, kw)
            if (al_equal(lang, "rust") and al_equal(fixed, "_")):
                return "_wild"
            else:
                return fixed

# Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`.
def xar_pascal_loop(s, i, n, cap_next, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            return xar_pascal_loop(s, al_wrap((i + 2)), n, True, cons("To", acc))
        elif (al_num_eq(cc, 45) or al_num_eq(cc, 95)):
            return xar_pascal_loop(s, al_wrap((i + 1)), n, True, acc)
        elif al_truthy(xar_is_alnum_or_under(cc)):
            ch = (xar_cap_cc(cc) if al_truthy(cap_next) else bytes_byte(cc))
            return xar_pascal_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        else:
            tok = xar_san_special(cc, True, al_bool((not (acc is None))))
            return xar_pascal_loop(s, al_wrap((i + 1)), n, True, cons(tok, acc))

# Sanitize a raw type or variant name into a keyword-safe PascalCase identifier.
def xar_pascal_ident(raw, kw):
    base = xar_pascal_loop(raw, 0, al_len(raw), True, None)
    return xar_fix_ident_head(base, kw)

# Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes.
def xar_mod_flat_segs_loop(segs: XarStrList, lang: str, kw: dict[Any, Any], acc: XarStrList) -> str:
    if (segs is None):
        return string_join(reverse(acc), "_")
    else:
        return xar_mod_flat_segs_loop(tail(segs), lang, kw, cons(xar_sanitize_ident(head(segs), lang, kw), acc))

# Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
# prefixes.
def xar_mod_pascal_segs_loop(segs: XarStrList, kw: dict[Any, Any], acc: XarStrList) -> str:
    if (segs is None):
        return bytes_concat(reverse(acc))
    else:
        p = xar_pascal_loop(head(segs), 0, al_len(head(segs)), True, None)
        return xar_mod_pascal_segs_loop(tail(segs), kw, cons(xar_fix_ident_head(p, kw), acc))

# Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
# code.
def xar_mod_flat_pfx(mlow: str, lang: str, kw: dict[Any, Any]) -> str:
    segs = xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None)
    return xar_mod_flat_segs_loop(segs, lang, kw, None)

# Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS.
def xar_mod_pascal_pfx(mlow: str, kw: dict[Any, Any]) -> str:
    segs = xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None)
    return xar_mod_pascal_segs_loop(segs, kw, None)

# Check whether a lowercased module name was declared inline in the current file's symbol table.
def xar_inline_mod_p(mlow, stbl):
    return (
        al_bool((not (stbl is None))) and
        (al_bool((not (mlow is None))) and al_bool((("__inline_mod_" + mlow) in stbl)))
    )

# Check whether a lowercased alias name collides with the root namespace segment of any inline module.
def xar_inline_mod_root_p(alow, stbl):
    return (
        al_bool((not (stbl is None))) and
        (al_bool((not (alow is None))) and al_bool((("__inline_mod_root_" + alow) in stbl)))
    )

# Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
# disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
# an inline module root).
def xar_ts_resolve_alias_pfx(raw, env, stbl):
    if ((env is None) or (stbl is None)):
        return (None, None)
    else:
        n = al_len(raw)
        sl = xar_core_m_sym_slash(raw, n)
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            (not al_truthy(xar_top_slash_sym_p(raw, xar_env_kw(env))))):
            pfx = string_downcase(al_sub(raw, 0, sl))
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            al = xar_env_aliases(env)
            ts_al = (None if (al is None) else al.get(("__ts_alias_" + pfx)))
            if (not (ts_al is None)):
                return (ts_al, mem)
            else:
                tm = (None if (al is None) else al.get(pfx))
                if ((not (tm is None)) and
                    al_truthy(xar_inline_mod_p(tm, stbl)) and
                    al_truthy(xar_inline_mod_root_p(pfx, stbl))):
                    return (xar_fmt_mod_path(tm, "ts", xar_env_kw(env)), mem)
                else:
                    return (None, None)
        else:
            return (None, None)

# Check whether an inline module defines a given value/function/accessor symbol.
def xar_mod_has_def_p(mlow, syml, stbl):
    return (
        (
            (
                lambda md:
                    (al_bool((not (md is None))) and al_bool((syml in md)))
            )(stbl.get(("__mod_defs_" + mlow)))
            if (not (mlow is None))
            else None
        )
        if (not (stbl is None))
        else None
    )

# Check whether an inline module declares a given struct, type alias, or algebraic data type/variant.
def xar_mod_has_type_p(mlow, syml, stbl):
    return (
        al_bool((not (stbl is None))) and
        (al_bool((not (mlow is None))) and al_bool((("__mod_type_" + mlow + "/" + syml) in stbl)))
    )

# Return true when a raw type/variant name was declared directly at top level (never a module member).
def xar_top_type_p(raw, stbl):
    return (al_bool((not (stbl is None))) and al_bool((("__top_type_" + string_downcase(raw)) in stbl)))

# Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
# bare member name.
def xar_resolve_mod_sym(raw, is_type, env, stbl):
    if (stbl is None):
        return (None, None)
    else:
        low = string_downcase(raw)
        cm = xar_env_curmod(env)
        if (al_truthy(is_type) and al_truthy(xar_mod_has_type_p(cm, low, stbl))):
            return (cm, raw)
        else:
            n = al_len(raw)
            sl = xar_core_m_sym_slash(raw, n)
            if ((sl > 0) and (al_wrap((sl + 1)) < n)):
                pfx = string_downcase(al_sub(raw, 0, sl))
                mem = al_sub(raw, al_wrap((sl + 1)), n)
                al = xar_env_aliases(env)
                tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
                if (al_truthy(xar_inline_mod_p(tm, stbl)) and
                    (not al_truthy(xar_top_slash_sym_p(raw, xar_env_kw(env)))) and
                    (not (al_truthy(is_type) and
                        (not al_truthy(xar_mod_has_type_p(tm, string_downcase(mem), stbl))) and
                        al_truthy(xar_top_type_p(raw, stbl))))):
                    return (tm, mem)
                else:
                    return (None, None)
            else:
                hit_cm = (xar_mod_has_type_p(cm, low, stbl) if al_truthy(is_type) else xar_mod_has_def_p(cm, low, stbl))
                if al_truthy(hit_cm):
                    return (cm, raw)
                else:
                    uq = xar_env_unqual(env)
                    tm = (None if (uq is None) else uq.get(low))
                    if al_truthy(xar_inline_mod_p(tm, stbl)):
                        return (tm, raw)
                    else:
                        return (None, None)

# Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
# PascalCase spelling when the symbol table has no entry.
# local
def xar_core_m_pascal_base(stbl, key, name):
    hit = (None if (stbl is None) else stbl.get(("__pascal_" + key)))
    if (hit is None):
        return xar_pascal_loop(name, 0, al_len(name), True, None)
    else:
        return hit

# Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
# module or when the module declares no such type.
# local
def xar_core_m_curmod_pascal(raw, env, stbl):
    cm = (None if (env is None) else xar_env_curmod(env))
    if ((not (cm is None)) and (not (stbl is None))):
        return stbl.get(("__pascal_" + cm + "/" + string_downcase(raw)))
    else:
        return None

# Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
# types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
def xar_lookup_pascal_in(raw, env, stbl, kw, lang):
    if al_truthy(xar_str_eq2(lang, "py", "js")):
        tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
        if (not (tmod is None)):
            mbase = xar_core_m_pascal_base(stbl, (tmod + "/" + string_downcase(mem)), mem)
            return xar_fix_ident_head((xar_mod_pascal_pfx(tmod, kw) + "__" + mbase), kw)
        else:
            return xar_lookup_pascal(raw, stbl, kw)
    elif al_equal(lang, "ts"):
        hit_cm = xar_core_m_curmod_pascal(raw, env, stbl)
        if (not (hit_cm is None)):
            return xar_fix_ident_head(hit_cm, kw)
        elif al_truthy(xar_top_type_p(raw, stbl)):
            return xar_lookup_pascal(raw, stbl, kw)
        else:
            tpfx, mem = xar_ts_resolve_alias_pfx(raw, env, stbl)
            if (not (tpfx is None)):
                al = xar_env_aliases(env)
                sl = xar_last_slash_loop(raw, 0, al_len(raw), -1)
                pfx_low = string_downcase(al_sub(raw, 0, sl))
                tm = (None if (al is None) else al.get(pfx_low))
                qlow = (string_downcase(mem) if (tm is None) else (tm + "/" + string_downcase(mem)))
                mbase = xar_core_m_pascal_base(stbl, qlow, mem)
                return (tpfx + "." + xar_fix_ident_head(mbase, kw))
            else:
                return xar_lookup_pascal(raw, stbl, kw)
    else:
        hit_cm = xar_core_m_curmod_pascal(raw, env, stbl)
        if (not (hit_cm is None)):
            return xar_fix_ident_head(hit_cm, kw)
        else:
            return xar_lookup_pascal(raw, stbl, kw)

# Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
# `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
def xar_lookup_pascal(raw, stbl, kw):
    n = al_len(raw)
    sl = xar_core_m_sym_slash(raw, n)
    if ((sl > 0) and
        (al_wrap((sl + 1)) < n) and
        al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw)) and
        (not al_truthy(xar_top_type_p(raw, stbl)))):
        pfx = al_sub(raw, 0, sl)
        mem = al_sub(raw, al_wrap((sl + 1)), n)
        lang = xar_kw_lang_from_map(kw)
        sep = ("::" if al_equal(lang, "rust") else ".")
        mbase = xar_core_m_pascal_base(stbl, string_downcase(raw), mem)
        return (xar_fmt_mod_path(pfx, lang, kw) + sep + xar_fix_ident_head(mbase, kw))
    else:
        return xar_fix_ident_head(xar_core_m_pascal_base(stbl, string_downcase(raw), raw), kw)

# Scope env: (vec rmap used kw curmod aliases unqual)
# Create a fresh scope environment initialized with the target language's plain keyword map.
def xar_env_empty(lang):
    return [{}, {}, xar_kw_map(lang), None, {}, {}]

# Create a fresh scope environment initialized with the program's injective-mangled keyword map from
# the symbol table.
def xar_env_empty_s(lang, stbl):
    return [{}, {}, xar_stbl_kw(stbl, lang), None, {}, {}]

# Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector.
def xar_env_rmap(env: list[Any]):
    return al_at(env, 0)

# Read the set of rendered identifiers already bound in the current lexical scope.
def xar_env_used(env: list[Any]):
    return al_at(env, 1)

# Read the keyword and injective-mangling table from a scope environment vector.
def xar_env_kw(env: list[Any]):
    return al_at(env, 2)

# Read the enclosing inline module name (or nil at top level) from a scope environment.
def xar_env_curmod(env: list[Any]):
    return al_vec_get_or(env, 3, None)

# Read the import-alias map (`alias -> module`) from a scope environment.
def xar_env_aliases(env: list[Any]):
    return al_vec_get_or(env, 4, None)

# Read the unqualified-import map (`member -> module`) from a scope environment.
def xar_env_unqual(env: list[Any]):
    return al_vec_get_or(env, 5, None)

# Return a copy of the scope environment updated with a new module context, import aliases, and
# unqualified imports.
def xar_env_with_mod(env: list[Any], curmod, aliases, unqual) -> list[Any]:
    return [xar_env_rmap(env), xar_env_used(env), xar_env_kw(env), curmod, aliases, unqual]

# Return a copy of the scope environment with an updated set of used rendered names.
def xar_env_with_used(env: list[Any], used) -> list[Any]:
    return [
        xar_env_rmap(env),
        used,
        xar_env_kw(env),
        xar_env_curmod(env),
        xar_env_aliases(env),
        xar_env_unqual(env)
    ]

# Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions.
def xar_merge_used_loop(ks: XarStrList, dst: XarStrSet) -> XarStrSet:
    if (ks is None):
        return dst
    else:
        return xar_merge_used_loop(tail(ks), map_put(dst, head(ks), True))

# Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
# mangled names.
def xar_env_fresh_loop(base, k, used, kw):
    cand = (base + "_" + str(k))
    if ((cand in used) or (("out: " + cand) in kw)):
        return xar_env_fresh_loop(base, al_wrap((k + 1)), used, kw)
    else:
        return cand

# Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
# renderer-internal names.
def xar_env_alloc(raw_sym, env, lang, dedup_always):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_v")
    kw = xar_env_kw(env)
    base = xar_sanitize_ident(raw, lang, kw)
    rmap = xar_env_rmap(env)
    used = xar_env_used(env)
    need_fresh = al_or(
        (
            al_bool((base in used))
            if al_truthy(al_or(xar_is_camel(lang), lambda: dedup_always))
            else None
        ),
        lambda: al_or(
            (al_bool((base in used)) if al_truthy(dedup_always) else None),
            lambda: al_bool((("int: " + base) in kw))
        )
    )
    chosen = (xar_env_fresh_loop(base, 2, used, kw) if al_truthy(need_fresh) else base)
    nrmap = map_put(rmap, raw, chosen)
    nused = map_put(map_put(used, chosen, True), ("__xar_loc_" + raw), True)
    return (chosen, [nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])

# Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
# which raw names a binder masks.
def xar_env_loc_marks_loop(ks, acc):
    if (ks is None):
        return acc
    elif ((al_len(head(ks)) >= 10) and al_equal(al_sub(head(ks), 0, 10), "__xar_loc_")):
        return xar_env_loc_marks_loop(tail(ks), cons(head(ks), acc))
    else:
        return xar_env_loc_marks_loop(tail(ks), acc)

# Return the `__xar_loc_*` marker keys of a `used` map.
def xar_env_loc_marks(used):
    if (used is None):
        return None
    else:
        return xar_env_loc_marks_loop(map_keys(used), None)

# Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
# forced.
def xar_env_alloc_wild(raw_sym, env, lang, dedup_always):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_")
    if (al_equal(raw, "_") and (not al_truthy(dedup_always))):
        return ("_", env)
    else:
        return xar_env_alloc(raw_sym, env, lang, dedup_always)

# Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
# bare Rust trait method with an unambiguous bound in scope.
def xar_env_lookup_in_opt(raw, env, stbl, lang, qual_bound: bool):
    hit = xar_env_rmap(env).get(raw)
    if (al_truthy(hit) and (not (al_equal(lang, "rust") and al_equal(hit, "_")))):
        return hit
    elif al_truthy(xar_str_eq2(lang, "py", "js")):
        tmod, mem = xar_resolve_mod_sym(raw, None, env, stbl)
        if (not (tmod is None)):
            kw = xar_env_kw(env)
            return xar_fix_ident_head((xar_mod_flat_pfx(tmod, lang, kw) + "__" + xar_sanitize_ident(mem, lang, kw)), kw)
        else:
            return xar_sanitize_ident(raw, lang, xar_env_kw(env))
    elif al_equal(lang, "ts"):
        tpfx, mem = xar_ts_resolve_alias_pfx(raw, env, stbl)
        if (not (tpfx is None)):
            kw = xar_env_kw(env)
            return (tpfx + "." + xar_sanitize_ident(mem, "ts", kw))
        else:
            kw = xar_env_kw(env)
            low = string_downcase(raw)
            cm = xar_env_curmod(env)
            uq = xar_env_unqual(env)
            has_tr = (al_bool((not (stbl is None))) and al_bool(("__has_traits" in stbl)))
            tm = (None if ((uq is None) or (not al_truthy(has_tr))) else uq.get(low))
            cm_tkey = (
                xar_method_trait((cm + "/" + low), stbl)
                if (al_truthy(has_tr) and (not (cm is None)))
                else None
            )
            cm_ext_fwd = (
                (
                    lambda recs:
                        (
                            al_bool((not (recs is None))) and
                            al_bool((not al_equal(xar_impl_rec_mod(xar_list_last(recs)), cm)))
                        )
                )(xar_trait_impl_recs(cm_tkey, stbl))
                if (not (cm_tkey is None))
                else None
            )
            if ((not (tm is None)) and al_truthy(xar_inline_mod_p(tm, stbl))):
                return (xar_fmt_mod_path(tm, "ts", kw) + "." + xar_sanitize_ident(raw, "ts", kw))
            elif al_truthy(cm_ext_fwd):
                return (xar_fmt_mod_path(cm, "ts", kw) + "." + xar_sanitize_ident(raw, "ts", kw))
            else:
                return xar_sanitize_ident(raw, lang, kw)
    elif al_equal(lang, "rust"):
        kw = xar_env_kw(env)
        id = xar_sanitize_ident(raw, lang, kw)
        tv = (xar_cur_bound_tv_in(raw, env, stbl) if al_truthy(qual_bound) else None)
        cm = xar_env_curmod(env)
        if (not (tv is None)):
            return (tv + "::" + xar_sanitize_ident(xar_key_base(raw), lang, kw))
        elif al_equal(id, "_"):
            return "_wild"
        elif ((not (cm is None)) and
            (not (stbl is None)) and
            ("__has_traits" in stbl) and
            (bytes_find_byte(raw, 0, 47) < 0) and
            (not al_truthy(xar_mod_has_def_p(cm, string_downcase(raw), stbl))) and
            al_truthy((
                lambda tl, mlow:
                    (
                        (xar_trait_owns_method_p(tl, mlow, stbl) if (xar_trait_key_mod(tl, stbl) is None) else None)
                        if (not (tl is None))
                        else None
                    )
            )(*(xar_method_trait_in(raw, env, stbl))))):
            return ("crate::" + id)
        else:
            return id
    else:
        return xar_sanitize_ident(raw, lang, xar_env_kw(env))

# Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
# colliding TS namespace alias expansion, then base sanitization.
def xar_env_lookup_in(raw, env, stbl, lang):
    return xar_env_lookup_in_opt(raw, env, stbl, lang, True)

# Look up a symbol's rendered identifier in the current lexical environment without inline-module
# resolution.
def xar_env_lookup(sym_2, env, lang):
    return xar_env_lookup_in(str(sym_2), env, None, lang)

# Look up a raw symbol string's rendered identifier in the current lexical environment.
def xar_env_lookup_str(raw, env, lang):
    return xar_env_lookup_in(raw, env, None, lang)

# Exclude the reader's two distinguished constants from identifier mangling.
# local
def xar_mangle_symbol_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# Walk list spines directly, saving a continuation only for a compound child with remaining siblings.
# local
# !unique: seen: (!map any bool)
def xar_collect_syms(x, stk: list[Any], seen: dict[Any, bool], acc: XarStrList) -> XarStrList:
    if pairp(x):
        head_2 = head(x)
        tail_2 = tail(x)
        if (pairp(head_2) or vecp(head_2)):
            return xar_collect_syms(head_2, (stk if (tail_2 is None) else cons(tail_2, stk)), seen, acc)
        elif (al_truthy(xar_mangle_symbol_p(head_2)) and (not (head_2 in seen))):
            return xar_collect_syms(tail_2, stk, map_put(seen, head_2, True), cons(str(head_2), acc))
        else:
            return xar_collect_syms(tail_2, stk, seen, acc)
    elif vecp(x):
        return xar_collect_syms(xar_vec_to_list(x), stk, seen, acc)
    else:
        found = (al_bool((not (x in seen))) if al_truthy(xar_mangle_symbol_p(x)) else None)
        if (stk is None):
            return reverse((cons(str(x), acc) if al_truthy(found) else acc))
        elif al_truthy(found):
            return xar_collect_syms(head(stk), tail(stk), map_put(seen, x, True), cons(str(x), acc))
        else:
            return xar_collect_syms(head(stk), tail(stk), seen, acc)

# Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
# form.
def xar_mangle_fresh(base: str, k: int, taken: dict[Any, Any], bases: XarStrSet) -> str:
    cand = (base + "_" + str(k))
    if ((cand in taken) or (cand in bases)):
        return xar_mangle_fresh(base, al_wrap((k + 1)), taken, bases)
    else:
        return cand

# Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
# emitted helpers.
def xar_mangle_reserved(lang: str) -> dict[Any, Any]:
    return xar_list_to_set(xar_helper_names())

# Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
# name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
# the builtin that legitimately owns the name (not defined by the program) keeps it.
def xar_internal_names() -> XarStrSet:
    return xar_list_to_set([
        "sym",
        "cons",
        "head",
        "tail",
        "concat",
        "apply",
        "isStruct",
        "raise_err",
        "catch_return",
        "return_val",
        "string_to_symbol",
        "map_put",
        "map_del",
        "force",
        "par_let",
        "parLet",
        "print",
        "str",
        "int",
        "list",
        "sum",
        "max",
        "min",
        "abs",
        "len",
        "isinstance",
        "float",
        "bool",
        "range",
        "dict",
        "set",
        "tuple",
        "String",
        "Number",
        "BigInt",
        "Math",
        "Array",
        "Map",
        "Error",
        "Object",
        "TextEncoder",
        "TextDecoder",
        "Float32Array",
        "Float64Array",
        "Int32Array",
        "Uint8Array",
        "Infinity",
        "NaN",
        "undefined",
        "vec",
        "Vec",
        "Some",
        "None",
        "Ok",
        "Err",
        "Box",
        "Val",
        "Option",
        "Result",
        "String",
        "f64",
        "i64",
        "AlienTruthy",
        "is_alien_truthy",
        "alien_truthy_always"
    ])

# Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
# allocation avoids them.
def xar_mangle_marks(ks: XarStrList, kw: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return kw
    else:
        return xar_mangle_marks(tail(ks), map_put(kw, ("out: " + head(ks)), True))

# Names of top-level defs (raw), anywhere in the program including module bodies.
def xar_user_defs_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        f = head(stk)
        rest = tail(stk)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_user_defs_loop(rest, acc)
        elif ((al_eq(head(f), sym("def")) or
                al_eq(head(f), sym("defun")) or
                al_eq(head(f), sym("def-")) or
                al_eq(head(f), sym("defun-local"))) and
            pairp(tail(f)) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_user_defs_loop(rest, map_put(acc, fraw, True))
        elif (al_eq(head(f), sym("defmacro")) and pairp(tail(f)) and symbolp(head(tail(f)))):
            return xar_user_defs_loop(rest, map_put(acc, str(head(tail(f))), True))
        elif (al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xar_user_defs_loop(xar_append_fast(tail(tail(f)), rest), acc)
        else:
            return xar_user_defs_loop(rest, acc)

# Declared module names and import aliases (lowercase), for the `p/m` qualification rule.
def xar_qual_mods_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        f = head(stk)
        rest = tail(stk)
        if (not (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and symbolp(head(tail(f))))):
            return xar_qual_mods_loop(rest, acc)
        elif al_eq(head(f), sym("module")):
            return xar_qual_mods_loop(xar_append_fast(tail(tail(f)), rest), map_put(acc, ("qm: " + string_downcase(str(head(tail(f))))), True))
        elif al_eq(head(f), sym("import")):
            has_al, alias, _ho, _on = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
            a1 = map_put(acc, ("qm: " + string_downcase(str(head(tail(f))))), True)
            return xar_qual_mods_loop(rest, (
                map_put(a1, ("qm: " + string_downcase(str(alias))), True)
                if (al_truthy(has_al) and symbolp(alias))
                else a1
            ))
        else:
            return xar_qual_mods_loop(rest, acc)

# Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names).
def xar_mangle_marks_pfx(ks: XarStrList, pfx: str, kw: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return kw
    else:
        return xar_mangle_marks_pfx(tail(ks), pfx, map_put(kw, (pfx + head(ks)), True))

# Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance.
def xar_mangle_bases_and_map(names: XarStrList, lang: str, kw: dict[Any, Any], bases: XarStrSet, bmap: XarStrMap):
    if (names is None):
        return (bases, bmap)
    else:
        raw = head(names)
        b = xar_sanitize_ident_base(raw, lang, kw)
        return xar_mangle_bases_and_map(tail(names), lang, kw, map_put(bases, b, True), map_put(bmap, raw, b))

# Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
# keep internal host names.
def xar_mangle_assign2(names: XarStrList, lang: str, kw: dict[Any, Any], bases: XarStrSet, bmap: XarStrMap, taken: dict[Any, Any], ov: XarStrMap, scache: XarStrMap, udefs: XarStrSet, inames: XarStrSet):
    if (names is None):
        return (taken, ov, scache)
    else:
        raw = head(names)
        b = bmap.get(raw)
        owner_ok = (al_equal(taken.get(b), sym("internal")) and al_bool((udefs.get(raw) is None)))
        cacheable = al_bool((bytes_find_byte(raw, 0, 47) < 0))
        if (al_equal(raw, "_") or (not (b in taken)) or al_truthy(owner_ok)):
            return xar_mangle_assign2(tail(names), lang, kw, bases, bmap, map_put(taken, b, raw), ov, (map_put(scache, raw, b) if al_truthy(cacheable) else scache), udefs, inames)
        else:
            cand = xar_mangle_fresh(b, 2, taken, bases)
            return xar_mangle_assign2(tail(names), lang, kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, ("mg: " + raw), cand), (map_put(scache, raw, cand) if al_truthy(cacheable) else scache), udefs, inames)

# Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
# renamed.
def xar_mark_internal(ks: XarStrList, taken: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return taken
    else:
        return xar_mark_internal(tail(ks), map_put(taken, head(ks), sym("internal")))

# Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
# defines that exact member itself, so genuine `module/member` references keep splitting.
def xar_top_slash_mark_one(nm, stbl, kw):
    low = string_downcase(nm)
    n = al_len(low)
    sl = xar_last_slash_loop(low, 0, n, -1)
    if ((sl > 0) and
        (al_wrap((sl + 1)) < n) and
        (not al_truthy(xar_mod_has_def_p(al_sub(low, 0, sl), al_sub(low, al_wrap((sl + 1)), n), stbl))) and
        (not al_truthy(xar_mod_has_type_p(al_sub(low, 0, sl), al_sub(low, al_wrap((sl + 1)), n), stbl)))):
        return map_put(kw, ("tl: " + low), True)
    else:
        return kw

# Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
# whole names when the struct's own name contains a slash.
def xar_top_slash_field_marks(base, fields, stbl, kw):
    if (fields is None):
        return kw
    else:
        f = string_downcase(str(head(fields)))
        return xar_top_slash_field_marks(base, tail(fields), stbl, xar_top_slash_mark_one((base + "-with-" + f), stbl, xar_top_slash_mark_one((base + "-" + f), stbl, kw)))

# Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
# `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
def xar_top_slash_marks_loop(ks, stbl, kw):
    if (ks is None):
        return kw
    else:
        k = head(ks)
        if ((al_len(k) > 11) and
            al_equal(al_sub(k, 0, 11), "__top_type_") and
            (xar_last_slash_loop(k, 11, al_len(k), -1) > 0)):
            base = al_sub(k, 11, al_len(k))
            kw1 = xar_top_slash_mark_one(base, stbl, kw)
            kw2 = xar_top_slash_mark_one(("make-" + base), stbl, kw1)
            kw3 = xar_top_slash_mark_one((base + "-p"), stbl, kw2)
            return xar_top_slash_marks_loop(tail(ks), stbl, xar_top_slash_field_marks(base, stbl.get(base), stbl, kw3))
        else:
            return xar_top_slash_marks_loop(tail(ks), stbl, kw)

# Seed a keyword table with the program's top-level slash-name marks before any identifier is
# sanitized, so mangling and rendering agree on which names are module-qualified.
def xar_top_slash_marks(stbl, kw):
    if (stbl is None):
        return kw
    else:
        return xar_top_slash_marks_loop(map_keys(stbl), stbl, kw)

# Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
# the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
# beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
def xar_synth_ctor_names(stk, seen, acc):
    if (stk is None):
        return reverse(acc)
    else:
        f = head(stk)
        rest = tail(stk)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_synth_ctor_names(rest, seen, acc)
        elif (al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xar_synth_ctor_names(xar_append_fast(tail(tail(f)), rest), seen, acc)
        elif ((al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct"))) and pairp(tail(f))):
            _ssym, sraw, _tps = xar_split_type_hdr(head(tail(f)))
            nm = ("make-" + sraw)
            if (al_num_eq(al_len(sraw), 0) or (nm in seen)):
                return xar_synth_ctor_names(rest, seen, acc)
            else:
                return xar_synth_ctor_names(rest, map_put(seen, nm, True), cons(nm, acc))
        else:
            return xar_synth_ctor_names(rest, seen, acc)

# Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice.
def xar_name_set(names: XarStrList, acc: XarStrSet) -> XarStrSet:
    if (names is None):
        return acc
    else:
        return xar_name_set(tail(names), map_put(acc, head(names), True))

# Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
# an entire parsed program.
def xar_build_mangle(forms, lang: str, stbl) -> dict[Any, Any]:
    kw00 = map_put(xar_kw_map(lang), "qm-on", True)
    kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    names0 = xar_collect_syms(forms, None, {}, None)
    names = (
        xar_append_fast(names0, xar_synth_ctor_names(forms, xar_name_set(names0, {}), None))
        if al_equal(lang, "rust")
        else names0
    )
    udefs = xar_user_defs_loop(forms, {})
    inames = xar_internal_names()
    taken0 = xar_mark_internal(map_keys(inames), xar_mangle_reserved(lang))
    kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0)
    bases, bmap = xar_mangle_bases_and_map(names, lang, kw0, {}, {})
    taken, ov, scache = xar_mangle_assign2(names, lang, kw0, bases, bmap, taken0, {}, {}, udefs, inames)
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)

# Return a map containing all entries of the base map overlaid with entries from an extra map.
def xar_merge_map[K, V](m: dict[K, V], extra: dict[K, V]) -> dict[K, V]:
    return xar_merge_keys(m, extra, map_keys(extra))

# Tail-recursively copy a key list from an overlay map into a target map.
def xar_merge_keys[K, V](m: dict[K, V], extra: dict[K, V], ks: list[K]) -> dict[K, V]:
    if (ks is None):
        return m
    else:
        return xar_merge_keys(map_put(m, head(ks), extra.get(head(ks))), extra, tail(ks))

# Keyword map for LANG that carries the program's mangling table (falls back to plain).
def xar_stbl_kw(stbl, lang: str) -> dict[Any, Any]:
    k = (None if (stbl is None) else stbl.get(("__kw_" + lang)))
    if (k is None):
        return xar_kw_map(lang)
    else:
        return k

# Type / variant names go through PascalCase, which is not injective either
# (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
# Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
def xar_pascal_key_p(k: str) -> bool:
    return (al_bool((al_len(k) > 9)) and al_equal(al_sub(k, 0, 9), "__pascal_"))

# Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
# preserving slashes inside top-level bare symbols while stripping inline module prefixes.
def xar_pascal_ulow(k: str, stbl: dict[Any, Any]) -> str:
    low = al_sub(k, 9, al_len(k))
    if (("__top_type_" + low) in stbl):
        return low
    else:
        sl = bytes_find_byte(low, 0, 47)
        if ((sl > 0) and
            (al_wrap((sl + 1)) < al_len(low)) and
            al_truthy(xar_inline_mod_p(al_sub(low, 0, sl), stbl))):
            return al_sub(low, al_wrap((sl + 1)), al_len(low))
        else:
            return low

# Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
# collisions.
def xar_pascal_collect(ks: XarStrList, stbl: dict[Any, Any], bases: dict[Any, Any], order: XarStrList):
    if (ks is None):
        return (bases, reverse(order))
    else:
        k = head(ks)
        if (al_truthy(xar_pascal_key_p(k)) and (not (("low: " + xar_pascal_ulow(k, stbl)) in bases))):
            ul = xar_pascal_ulow(k, stbl)
            return xar_pascal_collect(tail(ks), stbl, map_put(map_put(bases, ("low: " + ul), stbl.get(k)), ("all: " + stbl.get(k)), True), cons(ul, order))
        else:
            return xar_pascal_collect(tail(ks), stbl, bases, order)

# Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
# PascalCase names.
def xar_pascal_fresh(b: str, k: int, taken: XarStrSet, all: dict[Any, Any]) -> str:
    cand = (b + str(k))
    if ((cand in taken) or (("all: " + cand) in all)):
        return xar_pascal_fresh(b, al_wrap((k + 1)), taken, all)
    else:
        return cand

# Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
# same PascalCase spelling.
def xar_pascal_assign(lows: XarStrList, bases: dict[Any, Any], taken: XarStrSet, final: XarStrMap) -> XarStrMap:
    if (lows is None):
        return final
    else:
        low = head(lows)
        b = bases.get(("low: " + low))
        if (b in taken):
            cand = xar_pascal_fresh(b, 2, taken, bases)
            return xar_pascal_assign(tail(lows), bases, map_put(taken, cand, True), map_put(final, low, cand))
        else:
            return xar_pascal_assign(tail(lows), bases, map_put(taken, b, True), final)

# Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names.
def xar_pascal_apply(ks: XarStrList, stbl: dict[Any, Any], final: XarStrMap) -> dict[Any, Any]:
    if (ks is None):
        return stbl
    else:
        k = head(ks)
        hit = (final.get(xar_pascal_ulow(k, stbl)) if al_truthy(xar_pascal_key_p(k)) else None)
        return xar_pascal_apply(tail(ks), (stbl if (hit is None) else map_put(stbl, k, hit)), final)

# Make PascalCase type and variant rendering injective across the whole file so distinct types never
# share a class/enum name.
def xar_fix_pascal_collisions(stbl):
    ks = map_keys(stbl)
    bases, lows = xar_pascal_collect(ks, stbl, {}, None)
    final = xar_pascal_assign(lows, bases, {}, {})
    return xar_pascal_apply(ks, stbl, final)

# Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
# base-name)`.
def xar_strip_bang(s):
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        return (True, al_sub(s, 1, al_len(s)))
    elif al_truthy(xar_t18c_bor_head_p(s)):
        return (None, al_sub(s, 1, al_len(s)))
    else:
        return (None, s)

# True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`.
def xar_t18c_bor_head_p(s) -> bool:
    return (
        stringp(s) and
        (
            al_bool((al_len(s) > 1)) and
            (
                al_bool(al_num_eq(al_at(s, 0), 38)) and
                (al_bool((not al_equal(s, "&rest"))) and al_bool((not al_equal(s, "&open"))))
            )
        )
    )

# Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`.
def xar_balanced_wrap_loop(s, i: int, last: int, depth: int, open: int, close: int, in_str, esc) -> bool:
    if (i >= last):
        return al_bool(al_num_eq(depth, 1))
    else:
        c = al_at(s, i)
        if al_truthy(in_str):
            if al_truthy(esc):
                return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, True, None)
            elif al_num_eq(c, 92):
                return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, True, True)
            elif al_num_eq(c, 34):
                return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, None, None)
            else:
                return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, True, None)
        elif al_num_eq(c, 34):
            return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, True, None)
        elif al_num_eq(c, open):
            return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, al_wrap((depth + 1)), open, close, None, None)
        elif al_num_eq(c, close):
            nd = al_wrap((depth - 1))
            if (nd <= 0):
                return None
            else:
                return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, nd, open, close, None, None)
        else:
            return xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, None, None)

# True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`.
def xar_balanced_wrap_p(s, open: int, close: int) -> bool:
    n = al_len(s)
    return (
        (
            (
                xar_balanced_wrap_loop(s, 1, al_wrap((n - 1)), 1, open, close, None, None)
                if al_num_eq(al_at(s, al_wrap((n - 1))), close)
                else None
            )
            if al_num_eq(al_at(s, 0), open)
            else None
        )
        if (n >= 2)
        else None
    )

# Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`).
# local
def xar_quote_split_list(xs, acc):
    if (xs is None):
        return (reverse(acc), None, None)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_quote_split_list(tail(xs), cons(head(xs), acc))
    else:
        return (reverse(acc), True, xs)

# Push `n` copies of `item` onto `ops` in O(n) tail-recursively.
# local
def xar_push_repeat(n: int, item, ops):
    if (n <= 0):
        return ops
    else:
        return xar_push_repeat(al_wrap((n - 1)), item, cons(item, ops))

# Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`.
# local
def xar_quote_push_seq(relems, sep: str, tail_ops, first: bool):
    if (relems is None):
        return tail_ops
    else:
        op1 = cons(sym("val"), head(relems))
        ops1 = (cons(op1, tail_ops) if al_truthy(first) else cons(op1, cons(cons(sym("lit"), sep), tail_ops)))
        return xar_quote_push_seq(tail(relems), sep, ops1, None)

# Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`.
# local
def xar_quote_push_cons_ops(relems, dopen: str, dsep: str, tail_ops):
    if (relems is None):
        return tail_ops
    else:
        return xar_quote_push_cons_ops(tail(relems), dopen, dsep, cons(
            cons(sym("lit"), dopen),
            cons(cons(sym("val"), head(relems)), cons(cons(sym("lit"), dsep), tail_ops))
        ))

# Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
# cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
# local
def xar_quote_stream_loop(ops, atom_fn, cfg, rev_frags: XarStrList) -> str:
    if (ops is None):
        return bytes_concat(reverse(rev_frags))
    else:
        op = head(ops)
        rem = tail(ops)
        tag = head(op)
        val = tail(op)
        if al_eq(tag, sym("lit")):
            return xar_quote_stream_loop(rem, atom_fn, cfg, cons(val, rev_frags))
        elif vecp(val):
            return xar_quote_stream_loop(cons(cons(sym("lst"), cons(True, xar_vec_to_list(val))), rem), atom_fn, cfg, rev_frags)
        elif (al_eq(tag, sym("val")) and pairp(val)):
            is_vec = (symbolp(head(val)) and al_eq(head(val), sym("__xa_vec_lit")))
            return xar_quote_stream_loop(cons(cons(sym("lst"), cons(is_vec, (tail(val) if al_truthy(is_vec) else val))), rem), atom_fn, cfg, rev_frags)
        elif al_eq(tag, sym("val")):
            return xar_quote_stream_loop(rem, atom_fn, cfg, cons(atom_fn(val), rev_frags))
        else:
            is_vec = head(val)
            xs = tail(val)
            elems, imp, tail_2 = xar_quote_split_list(xs, None)
            if ((not al_truthy(imp)) and (elems is None)):
                s = ((al_at(cfg, 2) + al_at(cfg, 3)) if al_truthy(is_vec) else al_at(cfg, 4))
                return xar_quote_stream_loop(rem, atom_fn, cfg, cons(s, rev_frags))
            elif (not al_truthy(imp)):
                opn = (al_at(cfg, 2) if al_truthy(is_vec) else al_at(cfg, 0))
                cls = (al_at(cfg, 3) if al_truthy(is_vec) else al_at(cfg, 1))
                ops1 = xar_quote_push_seq(reverse(elems), ", ", cons(cons(sym("lit"), cls), rem), True)
                return xar_quote_stream_loop(cons(cons(sym("lit"), opn), ops1), atom_fn, cfg, rev_frags)
            elif al_eq(al_at(cfg, 5), sym("erl-bar")):
                ops0 = (cons(cons(sym("lit"), "}"), rem) if al_truthy(is_vec) else rem)
                ops1 = cons(cons(sym("lit"), al_at(cfg, 8)), ops0)
                ops2 = cons(cons(sym("lit"), al_at(cfg, 7)), cons(cons(sym("val"), tail_2), ops1))
                ops3 = xar_quote_push_seq(reverse(elems), ", ", ops2, True)
                ops4 = cons(cons(sym("lit"), al_at(cfg, 6)), ops3)
                ops5 = (cons(cons(sym("lit"), "{al_vec, "), ops4) if al_truthy(is_vec) else ops4)
                return xar_quote_stream_loop(ops5, atom_fn, cfg, rev_frags)
            else:
                n = xar_proper_list_len(elems)
                ops1 = xar_push_repeat(n, cons(sym("lit"), al_at(cfg, 8)), rem)
                ops2 = cons(cons(sym("val"), tail_2), ops1)
                ops3 = xar_quote_push_cons_ops(reverse(elems), al_at(cfg, 6), al_at(cfg, 7), ops2)
                return xar_quote_stream_loop(ops3, atom_fn, cfg, rev_frags)

# Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`.
# local
def xar_quote_fold_dot(cfg, is_vec: bool, racc: XarStrList, tail_s: str) -> str:
    if al_eq(al_at(cfg, 5), sym("erl-bar")):
        inner = (al_at(cfg, 6) + string_join(reverse(racc), ", ") + al_at(cfg, 7) + tail_s + al_at(cfg, 8))
        if al_truthy(is_vec):
            return ("{al_vec, " + inner + "}")
        else:
            return inner
    else:
        return xar_wrap_cons_chain(al_at(cfg, 6), al_at(cfg, 7), al_at(cfg, 8), reverse(racc), tail_s)

# Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16.
# local
def xar_render_quote_loop(mode: str, cur, stk, depth: int, atom_fn, fmt_list_fn, cfg) -> str:
    if al_eq(mode, sym("enter")):
        if (depth >= 16):
            return xar_render_quote_loop(sym("ret"), xar_quote_stream_loop([cons(sym("val"), cur)], atom_fn, cfg, None), stk, depth, atom_fn, fmt_list_fn, cfg)
        elif vecp(cur):
            elems = xar_vec_to_list(cur)
            if (elems is None):
                return xar_render_quote_loop(sym("ret"), fmt_list_fn(None, True), stk, depth, atom_fn, fmt_list_fn, cfg)
            else:
                return xar_render_quote_loop(sym("enter"), head(elems), cons([sym("qlist"), True, None, tail(elems), None, None], stk), al_wrap((depth + 1)), atom_fn, fmt_list_fn, cfg)
        elif pairp(cur):
            is_vec = (symbolp(head(cur)) and al_eq(head(cur), sym("__xa_vec_lit")))
            xs = (tail(cur) if al_truthy(is_vec) else cur)
            elems, imp, tail_2 = xar_quote_split_list(xs, None)
            if ((not al_truthy(imp)) and (elems is None)):
                return xar_render_quote_loop(sym("ret"), fmt_list_fn(None, is_vec), stk, depth, atom_fn, fmt_list_fn, cfg)
            elif (elems is None):
                return xar_render_quote_loop(sym("enter"), tail_2, stk, depth, atom_fn, fmt_list_fn, cfg)
            else:
                return xar_render_quote_loop(sym("enter"), head(elems), cons([sym("qlist"), is_vec, imp, tail(elems), tail_2, None], stk), al_wrap((depth + 1)), atom_fn, fmt_list_fn, cfg)
        else:
            return xar_render_quote_loop(sym("ret"), atom_fn(cur), stk, depth, atom_fn, fmt_list_fn, cfg)
    elif (stk is None):
        return cur
    else:
        fr = head(stk)
        rest = tail(stk)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("qtail")):
            return xar_render_quote_loop(sym("ret"), xar_quote_fold_dot(cfg, al_at(fr, 1), al_at(fr, 2), cur), rest, al_wrap((depth - 1)), atom_fn, fmt_list_fn, cfg)
        else:
            is_vec = al_at(fr, 1)
            imp = al_at(fr, 2)
            rem = al_at(fr, 3)
            tail_2 = al_at(fr, 4)
            nacc = cons(cur, al_at(fr, 5))
            if (not (rem is None)):
                return xar_render_quote_loop(sym("enter"), head(rem), cons([sym("qlist"), is_vec, imp, tail(rem), tail_2, nacc], rest), depth, atom_fn, fmt_list_fn, cfg)
            elif al_truthy(imp):
                return xar_render_quote_loop(sym("enter"), tail_2, cons([sym("qtail"), is_vec, nacc], rest), depth, atom_fn, fmt_list_fn, cfg)
            else:
                return xar_render_quote_loop(sym("ret"), fmt_list_fn(reverse(nacc), is_vec), rest, al_wrap((depth - 1)), atom_fn, fmt_list_fn, cfg)

# Entry point for O(N) stack-safe quoted-datum rendering across all target languages.
def xar_render_quote_iter(q, atom_fn, fmt_list_fn, cfg) -> str:
    return xar_render_quote_loop(sym("enter"), q, None, 0, atom_fn, fmt_list_fn, cfg)

# Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack.
def xar_peel_singleton_vec(expr, count: int):
    if (vecp(expr) and al_num_eq(al_len(expr), 1)):
        return xar_peel_singleton_vec(expr[0], al_wrap((count + 1)))
    elif (pairp(expr) and
        symbolp(head(expr)) and
        al_eq(head(expr), sym("__xa_vec_lit")) and
        pairp(tail(expr)) and
        (tail(tail(expr)) is None)):
        return xar_peel_singleton_vec(head(tail(expr)), al_wrap((count + 1)))
    else:
        return (count, expr)

# Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`.
def xar_repeat_wrap(open: str, close: str, count: int, inner: str) -> str:
    sfxs = xar_push_repeat(count, close, None)
    parts = xar_push_repeat(count, open, cons(inner, sfxs))
    return bytes_concat(parts)

# Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack.
def xar_peel_cons_chain(expr, env, heads_rev, count: int):
    if (pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "cons") and
        (xar_env_rmap(env).get("cons") is None) and
        al_num_eq(xar_proper_list_len(tail(expr)), 2)):
        return xar_peel_cons_chain(head(tail(tail(expr))), env, cons(head(tail(expr)), heads_rev), al_wrap((count + 1)))
    else:
        return (count, reverse(heads_rev), expr)

# Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`.
# local
def xar_wrap_cons_loop(open: str, sep: str, close: str, hs: XarStrList, rev_pfxs: XarStrList, sfxs: XarStrList, tail_s: str) -> str:
    if (hs is None):
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(tail_s, sfxs)))
    else:
        return xar_wrap_cons_loop(open, sep, close, tail(hs), cons(sep, cons(head(hs), cons(open, rev_pfxs))), cons(close, sfxs), tail_s)

# Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`.
def xar_wrap_cons_chain(open: str, sep: str, close: str, heads: XarStrList, tail_s: str) -> str:
    return xar_wrap_cons_loop(open, sep, close, heads, None, None, tail_s)

# Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep.
# local
def xar_andor_deep_loop(hn: str, xs, limit: int) -> bool:
    if (limit <= 0):
        return True
    elif (not pairp(xs)):
        return None
    else:
        last_e = xar_list_last(xs)
        first_e = head(xs)
        if (pairp(last_e) and
            symbolp(head(last_e)) and
            al_equal(str(head(last_e)), hn) and
            pairp(tail(last_e))):
            return xar_andor_deep_loop(hn, tail(last_e), al_wrap((limit - 1)))
        elif (pairp(first_e) and
            symbolp(head(first_e)) and
            al_equal(str(head(first_e)), hn) and
            pairp(tail(first_e))):
            return xar_andor_deep_loop(hn, tail(first_e), al_wrap((limit - 1)))
        else:
            return None

# Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack.
# local
def xar_flatten_andor_wl(hn: str, wl, acc):
    if (wl is None):
        return reverse(acc)
    else:
        cur = head(wl)
        rem = tail(wl)
        if (pairp(cur) and
            symbolp(head(cur)) and
            al_equal(str(head(cur)), hn) and
            pairp(tail(cur)) and
            al_truthy(xar_proper_list_p(tail(cur)))):
            return xar_flatten_andor_wl(hn, xar_append_fast(tail(cur), rem), acc)
        else:
            return xar_flatten_andor_wl(hn, rem, cons(cur, acc))

# Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS.
def xar_flatten_andor_args(hn: str, args, env):
    if ((xar_env_rmap(env).get(hn) is None) and al_truthy(xar_andor_deep_loop(hn, args, 8))):
        return xar_flatten_andor_wl(hn, args, None)
    else:
        return args

