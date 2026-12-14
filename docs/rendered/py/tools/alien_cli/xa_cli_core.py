# [Alien pure view (python) | 251 fns, 0 structs | 55 effectful]
# effects: sys-exec=7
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early.
# macro
def xac_let_ok(bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-ok"), tail(bnds), *body]]]]

# Result binder with custom error handler (err-var err-expr) on (cons nil err).
# macro
def xac_let_ok_with(err_spec, bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        evar = head(err_spec)
        ebody = head(tail(err_spec))
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-ok-with"), err_spec, tail(bnds), *body]]]]

# Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg).
# macro
def xac_let_err_with(err_spec, bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        evar = head(err_spec)
        ebody = head(tail(err_spec))
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("eq"), [sym("car"), sym("res#")], [sym("quote"), sym("err")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xac-let-err-with"), err_spec, tail(bnds), *body]]]]

# Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val).
# macro
def xac_let_tagged(err_spec, pair_tag, val_var, pair_var, expr, *body):
    evar = head(err_spec)
    ebody = head(tail(err_spec))
    bforms = ([None] if (body is None) else body)
    return [sym("let"), [[sym("res#"), expr]], [sym("if"), [sym("eq"), [sym("car"), sym("res#")], [sym("quote"), sym("err")]], [sym("let"), [[evar, [sym("cdr"), sym("res#")]]], ebody], [sym("let*"), [[sym("ptag#"), pair_tag], [sym("hit#"), [sym("eq"), [sym("car"), sym("res#")], sym("ptag#")]], [val_var, [sym("if"), sym("hit#"), [sym("cdr"), [sym("cdr"), sym("res#")]], [sym("cdr"), sym("res#")]]], [pair_var, [sym("if"), sym("hit#"), [sym("cdr"), sym("res#")], None]]], *bforms]]]

# List of string tokens, paths, or lines.
type XacStrList = list[str]

# CLI options map keyed by option name.
type XacOpts = dict[str, Any]

# String set represented as a map from key to boolean presence.
type XacStrSet = dict[str, bool]

# Symbol set represented as a map from symbol to boolean presence.
type XacSymSet = dict[str, bool]

# String-to-integer map (e.g., declared type arity table).
type XacStrIntMap = dict[str, int]

# String-to-string map.
type XacStrMap = dict[str, str]

# Per-module exported type sets indexed by lowercased module name.
type XacModTypeMap = dict[str, XacStrSet]

# Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil).
type XacDupSeenMap = dict[str, tuple[str, Any]]

# Pair of strings (e.g., (tmpdir . filepath) or (path . source)).
type XacStrPair = tuple[str, str]

# Standard (ok-flag . value-or-error) result pair.
type XacResult[A] = tuple[bool, A]

# Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded).
type XacTagged[A] = tuple[str, A]

# Write non-empty text to stdout without duplicating a trailing newline.
# !caps: !io
def xac_write_stdout(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, -1), 10):
        return print(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print(s)

# print-err writes to fd 2 without truncating/seeking (unlike write-file on
# /dev/stderr) and appends one newline; drop a trailing newline so the text
# is emitted exactly once.
# !caps: !io
def xac_print_err_raw(s: str, n: int):
    if al_num_eq(al_at(s, -1), 10):
        return print_err(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print_err(s)

# Write text to stderr when /dev/stderr is present, falling back to stdout otherwise.
# !caps: (!io !fs)
def xac_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (not (sys_stat("/dev/stderr") is None)):
        return xac_print_err_raw(s, n)
    else:
        return xac_write_stdout(s)

# Print a formatted xa_cli error line to stderr and return exit code 1.
# !caps: (!io !fs)
def xac_err(msg: str) -> int:
    xac_write_stderr(("xa_cli: error: " + msg + "\n"))
    return 1

# Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes.
def xac_norm_rc(rc: int) -> int:
    if (rc < 0):
        return al_wrap((128 + al_wrap((0 - rc))))
    else:
        return rc

# Relay captured child stdout and stderr verbatim to the CLI's own streams.
# !caps: (!io !fs)
def xac_forward_io(out: str, err: str):
    xac_write_stdout(out)
    xac_write_stderr(err)
    return None

# Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte.
def xac_hex_nibble(v: int) -> str:
    if (v < 10):
        return bytes_byte(al_wrap((48 + v)))
    else:
        return bytes_byte(al_wrap((87 + v)))

# Escape a single special or invalid byte into its JSON string escape sequence.
def xac_json_esc_char(cc: int) -> str:
    if al_num_eq(cc, 92):
        return "\\\\"
    elif al_num_eq(cc, 34):
        return "\\\""
    elif al_num_eq(cc, 10):
        return "\\n"
    elif al_num_eq(cc, 13):
        return "\\r"
    elif al_num_eq(cc, 9):
        return "\\t"
    else:
        return ("\\u00" + xac_hex_nibble(((cc >> 4) & 15)) + xac_hex_nibble((cc & 15)))

# Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi].
def xac_cont_at_p(s: str, i: int, n: int, lo: int, hi: int) -> bool:
    return (al_bool((i < n)) and (al_bool((al_at(s, i) >= lo)) and al_bool((al_at(s, i) <= hi))))

# Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
# byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
# surrogate, > U+10FFFF, truncated, lone continuation).
def xac_utf8_len(s: str, i: int, n: int) -> int:
    c = al_at(s, i)
    if ((c >= 194) and (c <= 223)):
        if al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)):
            return 2
        else:
            return 0
    elif al_num_eq(c, 224):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 160, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 237):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 159)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif ((c >= 225) and (c <= 239)):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))):
            return 3
        else:
            return 0
    elif al_num_eq(c, 240):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 144, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif al_num_eq(c, 244):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 143)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    elif ((c >= 241) and (c <= 243)):
        if (al_truthy(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)) and
            al_truthy(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191))):
            return 4
        else:
            return 0
    else:
        return 0

# Valid UTF-8 passes through unchanged; every byte of an invalid sequence
# becomes \u00XX; quote, backslash and controls are escaped.
def xac_json_esc_loop(s: str, i: int, n: int, seg: int, acc: XacStrList) -> str:
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return bytes_concat(reverse(acc2))
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32)):
                acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
                return xac_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xac_json_esc_char(cc), acc2))
            else:
                return xac_json_esc_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            ul = xac_utf8_len(s, i, n)
            if (ul > 0):
                return xac_json_esc_loop(s, al_wrap((i + ul)), n, seg, acc)
            else:
                acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
                return xac_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xac_json_esc_char(cc), acc2))

# Escape an arbitrary byte string for safe inclusion inside a JSON string literal.
def xac_json_esc(s: Any) -> str:
    if (s is None):
        return ""
    else:
        n = al_len(s)
        if al_num_eq(n, 0):
            return ""
        else:
            return xac_json_esc_loop(s, 0, n, 0, None)

# Wrap a JSON-escaped string in double quotes.
def xac_json_str(s: Any) -> str:
    return ("\"" + xac_json_esc(s) + "\"")

# Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs.
def xac_bad_ctrl_byte_p(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 127)) or
        (
            al_bool((cc < 32)) and
            al_bool((not (al_num_eq(cc, 9) or al_num_eq(cc, 10) or al_num_eq(cc, 13))))
        )
    )

# Tail-recursively scan a string for disallowed ASCII control bytes.
def xac_has_bad_ctrl_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xac_bad_ctrl_byte_p(al_at(s, i))):
        return True
    else:
        return xac_has_bad_ctrl_loop(s, al_wrap((i + 1)), n)

# Return true if a string contains any unsafe control byte that could corrupt IPC or generated code.
def xac_has_bad_ctrl_p(s: Any) -> bool:
    if (s is None):
        return None
    else:
        return xac_has_bad_ctrl_loop(s, 0, al_len(s))

# Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths.
def xac_bad_path_ctrl_byte_p(cc: int) -> bool:
    return (al_bool((cc < 32)) or al_bool(al_num_eq(cc, 127)))

# Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR).
def xac_has_bad_path_ctrl_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xac_bad_path_ctrl_byte_p(al_at(s, i))):
        return True
    else:
        return xac_has_bad_path_ctrl_loop(s, al_wrap((i + 1)), n)

# Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL).
def xac_has_bad_path_ctrl_p(s: Any) -> bool:
    if (s is None):
        return None
    else:
        return xac_has_bad_path_ctrl_loop(s, 0, al_len(s))

# Map a special byte to its Alien string literal escape sequence, dropping raw control bytes.
def xac_lisp_esc_char(cc: int) -> str:
    if al_num_eq(cc, 92):
        return "\\\\"
    elif al_num_eq(cc, 34):
        return "\\\""
    elif al_num_eq(cc, 10):
        return "\\n"
    elif al_num_eq(cc, 13):
        return "\\r"
    elif al_num_eq(cc, 9):
        return "\\t"
    else:
        return ""

# Tail-recursively accumulate escaped chunks for an Alien string literal.
def xac_lisp_esc_loop(s: str, i: int, n: int, seg: int, acc: XacStrList) -> str:
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return bytes_concat(reverse(acc2))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
            acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            rep = xac_lisp_esc_char(cc)
            acc3 = (cons(rep, acc2) if (al_len(rep) > 0) else acc2)
            return xac_lisp_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc3)
        else:
            return xac_lisp_esc_loop(s, al_wrap((i + 1)), n, seg, acc)

# Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source.
def xac_lisp_esc(s: Any) -> str:
    if (s is None):
        return ""
    else:
        n = al_len(s)
        if al_num_eq(n, 0):
            return ""
        else:
            return xac_lisp_esc_loop(s, 0, n, 0, None)

# Format a string as a double-quoted Alien string literal.
def xac_lisp_str(s: Any) -> str:
    return ("\"" + xac_lisp_esc(s) + "\"")

# Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings.
def xac_sh_quote_loop(s: str, i: int, n: int, seg: int, acc: XacStrList) -> str:
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return bytes_concat(reverse(acc2))
    elif al_num_eq(al_at(s, i), 39):
        acc2 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
        return xac_sh_quote_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("'\\''", acc2))
    else:
        return xac_sh_quote_loop(s, al_wrap((i + 1)), n, seg, acc)

# Safely wrap a string in POSIX single quotes for shell commands and git textconv config.
def xac_sh_quote(s: Any) -> str:
    if (s is None):
        return "''"
    else:
        return ("'" + xac_sh_quote_loop(s, 0, al_len(s), 0, None) + "'")

# Test list membership by structural equality.
def xac_list_contains_p[A](xs: list[A], target: A) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), target):
        return True
    else:
        return xac_list_contains_p(tail(xs), target)

# Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
def xac_ws_byte_p(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Advance past leading ASCII whitespace to find the first non-blank index.
def xac_trim_left(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    elif al_truthy(xac_ws_byte_p(al_at(s, i))):
        return xac_trim_left(s, al_wrap((i + 1)), n)
    else:
        return i

# Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
def xac_trim_right(s: str, lo: int, hi: int) -> int:
    if (hi <= lo):
        return lo
    elif al_truthy(xac_ws_byte_p(al_at(s, al_wrap((hi - 1))))):
        return xac_trim_right(s, lo, al_wrap((hi - 1)))
    else:
        return hi

# Strip leading and trailing ASCII whitespace, returning empty string for nil.
def xac_trim(s: Any) -> str:
    if (s is None):
        return ""
    else:
        n = al_len(s)
        lo = xac_trim_left(s, 0, n)
        hi = xac_trim_right(s, lo, n)
        return al_sub(s, lo, hi)

# Check whether a string begins with the given prefix.
def xac_starts_with_p(s: Any, pfx: Any) -> bool:
    if ((s is None) or (pfx is None)):
        return None
    else:
        sn = al_len(s)
        pn = al_len(pfx)
        return (al_bool((sn >= pn)) and al_equal(al_sub(s, 0, pn), pfx))

# Compare needle bytes against haystack starting at pos.
def xac_match_at_loop(hay: str, pos: int, needle: str, j: int, nlen: int) -> bool:
    if (j >= nlen):
        return True
    elif al_num_eq(al_at(hay, al_wrap((pos + j))), al_at(needle, j)):
        return xac_match_at_loop(hay, pos, needle, al_wrap((j + 1)), nlen)
    else:
        return None

# Linearly scan haystack positions for the first occurrence of needle.
def xac_str_find_loop(hay: str, pos: int, maxpos: int, needle: str, nlen: int) -> int:
    if (pos > maxpos):
        return -1
    elif al_truthy(xac_match_at_loop(hay, pos, needle, 0, nlen)):
        return pos
    else:
        return xac_str_find_loop(hay, al_wrap((pos + 1)), maxpos, needle, nlen)

# Find the first index of needle in hay at or after start, returning -1 if absent.
def xac_str_find_from(hay: Any, needle: Any, start: int) -> int:
    if ((hay is None) or (needle is None)):
        return -1
    else:
        hlen = al_len(hay)
        nlen = al_len(needle)
        if al_num_eq(nlen, 0):
            return start
        elif ((start < 0) or (al_wrap((start + nlen)) > hlen)):
            return -1
        else:
            return xac_str_find_loop(hay, start, al_wrap((hlen - nlen)), needle, nlen)

# Return true if needle occurs anywhere in hay.
def xac_str_contains_p(hay: Any, needle: Any) -> bool:
    return al_bool((xac_str_find_from(hay, needle, 0) >= 0))

# Scan forward to the next LF or CR line break, or end of string.
def xac_find_nl(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            return i
        else:
            return xac_find_nl(s, al_wrap((i + 1)), n)

# Advance past leading whitespace and blank lines before extracting an error summary.
def xac_skip_ws_nl(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    elif al_truthy(xac_ws_byte_p(al_at(s, i))):
        return xac_skip_ws_nl(s, al_wrap((i + 1)), n)
    else:
        return i

# Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix.
def xac_first_err_line(s: Any) -> str:
    if (s is None):
        return ""
    else:
        n = al_len(s)
        st = xac_skip_ws_nl(s, 0, n)
        s1 = al_sub(s, st, n)
        bt = xac_str_find_from(s1, "\nBacktrace:", 0)
        s2 = (al_sub(s1, 0, bt) if (bt >= 0) else s1)
        nl = xac_find_nl(s2, 0, al_len(s2))
        line = al_sub(s2, 0, nl)
        ln = al_len(line)
        if ((ln >= 11) and al_equal(al_sub(line, 0, 11), "LispError: ")):
            return al_sub(line, 11, ln)
        else:
            return line

# Map a compiler or runtime error message to a structured JSON diagnostic error kind.
def xac_classify_err(msg: str) -> str:
    if al_truthy(xac_str_contains_p(msg, "Security error")):
        return "security_error"
    elif al_truthy(xac_str_contains_p(msg, "Module error")):
        return "module_error"
    elif (al_truthy(xac_str_contains_p(msg, "Type error")) or
        al_truthy(xac_str_contains_p(msg, "Strict type error")) or
        al_truthy(xac_str_contains_p(msg, "type error"))):
        return "type_error"
    elif al_truthy(xac_str_contains_p(msg, "Capability error")):
        return "capability_error"
    elif (al_truthy(xac_str_contains_p(msg, "Pure error")) or
        al_truthy(xac_str_contains_p(msg, "Pure mode forbids"))):
        return "pure_error"
    elif al_truthy(xac_str_contains_p(msg, "Contract violation")):
        return "contract_violation"
    elif (al_truthy(xac_str_contains_p(msg, "Non-exhaustive match")) or
        al_truthy(xac_str_contains_p(msg, "Match error"))):
        return "match_error"
    elif (al_truthy(xac_str_contains_p(msg, "parse error")) or
        al_truthy(xac_str_contains_p(msg, "Parse error"))):
        return "parse_error"
    elif (al_truthy(xac_str_contains_p(msg, "Unbound variable")) or
        al_truthy(xac_str_contains_p(msg, "Unbound function")) or
        al_truthy(xac_str_contains_p(msg, "Undefined function"))):
        return "name_error"
    else:
        return "runtime_error"

# Scan forward to the delimiter ending a function name inside an error diagnostic.
def xac_fn_end_loop(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 58) or
            al_num_eq(cc, 32) or
            al_num_eq(cc, 9) or
            al_num_eq(cc, 10) or
            al_num_eq(cc, 13) or
            al_num_eq(cc, 41) or
            al_num_eq(cc, 44)):
            return i
        else:
            return xac_fn_end_loop(s, al_wrap((i + 1)), n)

# Parse the failing function name following 'in ' in a compiler or runtime error headline.
def xac_extract_err_fn(msg: Any) -> str:
    if (msg is None):
        return ""
    else:
        p0 = xac_str_find_from(msg, " in ", 0)
        start = (al_wrap((p0 + 4)) if (p0 >= 0) else (3 if al_truthy(xac_starts_with_p(msg, "in ")) else -1))
        if (start < 0):
            return ""
        else:
            end = xac_fn_end_loop(msg, start, al_len(msg))
            if (end > start):
                return al_sub(msg, start, end)
            else:
                return ""

# Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms.
# !caps: !io
def xac_emit_json_err_fn(stage: str, msg: str, default_fn: str, rc: int, t0: int) -> int:
    core = xac_first_err_line(msg)
    kind = ("cli_error" if al_equal(stage, "cli") else xac_classify_err(core))
    efn = xac_extract_err_fn(core)
    fn = (efn if (al_len(efn) > 0) else default_fn)
    ms = xac_format_ms((sys_time_ns() - t0))
    print(
        bytes_concat(
            [
                "{\"ok\":false,\"stage\":",
                xac_json_str(stage),
                ",\"kind\":",
                xac_json_str(kind),
                ",\"fn\":",
                xac_json_str(fn),
                ",\"error\":",
                xac_json_str(core),
                ",\"rc\":",
                str(rc),
                ",\"ms\":",
                ms,
                "}"
            ]
        )
    )
    return rc

# Emit a JSON error envelope without a default function name.
# !caps: !io
def xac_emit_json_err(stage: str, msg: str, rc: int, t0: int) -> int:
    return xac_emit_json_err_fn(stage, msg, "", rc, t0)

# Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise.
# !caps: (!io !fs)
def xac_err_opts(opts: XacOpts, stage: str, msg: str, rc: int, t0: int) -> int:
    if al_truthy(opts.get("json")):
        return xac_emit_json_err(stage, msg, rc, t0)
    else:
        xac_write_stderr(("xa_cli: error: " + msg + "\n"))
        return rc

# Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback.
def xac_pick_err_msg(out: str, err: str, fallback: str) -> str:
    te = xac_trim(err)
    if (al_len(te) > 0):
        return err
    else:
        to = xac_trim(out)
        if (al_len(to) > 0):
            return out
        else:
            return fallback

# Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`).
def xac_find_line_with(s: str, pos: int, n: int, needle: str) -> Any:
    if (pos >= n):
        return None
    else:
        nl = xac_find_nl(s, pos, n)
        line = xac_trim(al_sub(s, pos, nl))
        nxt = (al_wrap((nl + 1)) if (nl < n) else n)
        if ((al_len(line) > 0) and al_truthy(xac_str_contains_p(line, needle))):
            return line
        else:
            return xac_find_line_with(s, nxt, n, needle)

# Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines.
def xac_pick_lean_err_msg(out: str, err: str, fallback: str) -> str:
    full = (err + "\n" + out)
    return al_or(
        xac_find_line_with(full, 0, al_len(full), ": error:"),
        lambda: al_or(
            xac_find_line_with(full, 0, al_len(full), "error:"),
            lambda: al_or(
                xac_find_line_with(full, 0, al_len(full), "sorryAx"),
                lambda: al_or(
                    xac_find_line_with(full, 0, al_len(full), ": warning:"),
                    lambda: xac_pick_err_msg(out, err, fallback)
                )
            )
        )
    )

# Format a nanosecond duration as milliseconds rounded to one decimal place.
def xac_format_ms(dt_ns: int) -> str:
    safe_dt = (0 if (dt_ns < 0) else dt_ns)
    tenths = al_div((safe_dt + 50000), 100000)
    whole = al_div(tenths, 10)
    frac = (tenths % 10)
    return (str(whole) + "." + str(frac))

# Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow.
def xac_parse_uint_loop(s: str, i: int, n: int, acc: int) -> Any:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return None
            else:
                return xac_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return None

# Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs.
def xac_parse_uint(s: Any) -> Any:
    if ((s is None) or (not stringp(s))):
        return None
    else:
        n = al_len(s)
        if al_num_eq(n, 0):
            return None
        else:
            return xac_parse_uint_loop(s, 0, n, 0)

# Scan backward to find the last '/' separator in a path, or -1 if none.
def xac_last_slash(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xac_last_slash(s, al_wrap((i - 1)))

# Return the parent directory portion of a POSIX path.
def xac_dirname(path: str) -> str:
    n = al_len(path)
    idx = xac_last_slash(path, al_wrap((n - 1)))
    if (idx < 0):
        return "."
    elif al_num_eq(idx, 0):
        return "/"
    else:
        return al_sub(path, 0, idx)

# Join a directory and filename with a single slash separator.
def xac_path_join(dir: str, name: str) -> str:
    n = al_len(dir)
    if al_num_eq(n, 0):
        return name
    elif al_num_eq(al_at(dir, -1), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Test whether a CLI token starts with '-', indicating an option flag.
def xac_starts_with_dash(s: str) -> bool:
    return (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 45)))

# Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics.
# !caps: (!fs-ro !try)
def xac_try_stat(path: str) -> Any:
    r = xa_try((lambda : sys_stat(path)))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed.
# !caps: (!fs-ro !try)
def xac_try_lstat(path: str) -> Any:
    r = xa_try((lambda : sys_lstat(path)))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES.
# !caps: (!fs-ro !try)
def xac_try_read_file(path: str) -> XacResult[Any]:
    r = xa_try((lambda : read_file(path)))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
        return cons(True, al_at(r, 1))
    else:
        return cons(None, ("cannot read file: " + path))

# Check via sys-stat that a path exists and is a regular file (S_IFREG).
# !caps: (!fs-ro !try)
def xac_regular_file_p(path: str) -> bool:
    st = xac_try_stat(path)
    return (
        al_bool((not (st is None))) and
        (al_bool((not al_truthy(nth(3, st)))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))
    )

# Check via sys-stat that a non-directory path has at least one execute permission bit.
# !caps: (!fs-ro !try)
def xac_executable_p(path: str) -> bool:
    st = xac_try_stat(path)
    return (
        al_bool((not (st is None))) and
        (al_bool((not al_truthy(nth(3, st)))) and al_bool((not al_num_eq((nth(2, st) & 73), 0))))
    )

# Return a file's byte length from sys-stat, or 0 if stat fails.
# !caps: (!fs-ro !try)
def xac_file_size(path: str) -> int:
    return al_list_head_or(xac_try_stat(path), 0)

# Check whether a path is non-empty and starts with '/'.
def xac_abs_path_p(p: Any) -> bool:
    return (
        al_bool((not (p is None))) and
        (al_bool((al_len(p) > 0)) and al_bool(al_num_eq(al_at(p, 0), 47)))
    )

# Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG).
# local
def xac_stat_regular_p(st: Any) -> bool:
    return (
        al_bool((not (st is None))) and
        (al_bool((not al_truthy(nth(3, st)))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))
    )

# Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit).
# local
def xac_stat_regular_exec_p(st: Any) -> bool:
    return (
        (
            (
                lambda mode:
                    (al_bool(al_num_eq((mode & 61440), 32768)) and al_bool((not al_num_eq((mode & 73), 0))))
            )(nth(2, st))
            if (not al_truthy(nth(3, st)))
            else None
        )
        if (not (st is None))
        else None
    )

# Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit.
# !caps: (!fs-ro !try)
def xac_regular_exec_p(path: str) -> bool:
    return xac_stat_regular_exec_p(xac_try_stat(path))

# Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil.
# local
# !caps: (!fs-ro !try)
def xac_probe_exec_st(paths: XacStrList) -> Any:
    if (paths is None):
        return None
    else:
        p = head(paths)
        if al_truthy(xac_abs_path_p(p)):
            st = xac_try_stat(p)
            if al_truthy(xac_stat_regular_exec_p(st)):
                return cons(p, st)
            else:
                return xac_probe_exec_st(tail(paths))
        else:
            return xac_probe_exec_st(tail(paths))

# Return the first absolute, regular, executable path from a candidate list.
# !caps: (!fs-ro !try)
def xac_probe_exec(paths: XacStrList) -> Any:
    hit = xac_probe_exec_st(paths)
    if (hit is None):
        return None
    else:
        return head(hit)

# Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
# POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
# !caps: (!fs-ro !exec !try)
def xac_which(name: str) -> Any:
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
            "_",
            name
        ],
        ""
    )
    rc = nth(0, ex)
    out = xac_trim(nth(1, ex))
    if (al_num_eq(rc, 0) and al_truthy(xac_abs_path_p(out)) and al_truthy(xac_executable_p(out))):
        return out
    else:
        return None

# POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
# and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
# chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
def xac_sh_trust_fns() -> str:
    return "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ????????w[tT]*) ;; ????????w*) return 1;; ?????w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )"

# Strip trailing '/' characters from a non-root path so lstat inspects the link itself.
def xac_strip_trailing_slashes_loop(p: str, hi: int) -> str:
    if ((hi > 1) and al_num_eq(al_at(p, al_wrap((hi - 1))), 47)):
        return xac_strip_trailing_slashes_loop(p, al_wrap((hi - 1)))
    else:
        return al_sub(p, 0, hi)

# Return path with any redundant trailing slashes removed while preserving root "/".
def xac_strip_trailing_slashes(p: str) -> str:
    n = al_len(p)
    if (n <= 1):
        return p
    else:
        return xac_strip_trailing_slashes_loop(p, n)

# Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000).
# !caps: (!fs-ro !try)
def xac_lstat_symlink_p(p: str) -> bool:
    st = xac_try_lstat(p)
    return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 40960)))

# Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000).
# !caps: (!fs-ro !try)
def xac_lstat_regular_p(p: str) -> bool:
    st = xac_try_lstat(p)
    return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Tail-recursively split a path string on '/' into non-empty path segments.
def xac_split_path_segs_loop(s: str, i: int, n: int, start: int, acc: XacStrList) -> XacStrList:
    if (i >= n):
        return reverse((cons(al_sub(s, start, i), acc) if (i > start) else acc))
    elif al_num_eq(al_at(s, i), 47):
        acc2 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
        return xac_split_path_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc2)
    else:
        return xac_split_path_segs_loop(s, al_wrap((i + 1)), n, start, acc)

# Split a POSIX path into its non-empty '/' delimited segments.
def xac_split_path_segs(s: str) -> XacStrList:
    return xac_split_path_segs_loop(s, 0, al_len(s), 0, None)

# Pop the last component of a canonical absolute path, clamping at root "/".
def xac_path_parent(cur: str) -> str:
    n = al_len(cur)
    if (n <= 1):
        return "/"
    else:
        idx = xac_last_slash(cur, al_wrap((n - 1)))
        if (idx <= 0):
            return "/"
        else:
            return al_sub(cur, 0, idx)

# Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m.
# !caps: (!fs-ro !try)
def xac_realpath_loop(cur: str, segs: XacStrList, hops: int, allow_missing: bool, trail: bool) -> Any:
    if (hops > 40):
        return None
    elif (segs is None):
        if ((not al_truthy(allow_missing)) and al_truthy(trail) and (not al_equal(cur, "/"))):
            st = xac_try_lstat(cur)
            if ((not (st is None)) and (nth(3, st) is None)):
                return None
            else:
                return cur
        else:
            return cur
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xac_realpath_loop(cur, rem, hops, allow_missing, trail)
        elif al_equal(seg, ".."):
            return xac_realpath_loop(xac_path_parent(cur), rem, hops, allow_missing, trail)
        else:
            next_p = (("/" + seg) if al_equal(cur, "/") else (cur + "/" + seg))
            st = xac_try_lstat(next_p)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                target = sys_readlink(next_p)
                if ((target is None) or al_num_eq(al_len(target), 0) or al_truthy(xac_has_bad_ctrl_p(target))):
                    return None
                else:
                    ttrail = (al_bool((al_len(target) > 1)) and al_bool(al_num_eq(al_at(target, -1), 47)))
                    tsegs = xac_split_path_segs(target)
                    ntrail = ((trail if al_truthy(trail) else ttrail) if (rem is None) else trail)
                    base = ("/" if al_truthy(xac_abs_path_p(target)) else cur)
                    return xac_realpath_loop(base, append(tsegs, rem), al_wrap((hops + 1)), allow_missing, ntrail)
            elif al_truthy(allow_missing):
                return xac_realpath_loop(next_p, rem, hops, True, trail)
            elif (rem is None):
                return xac_realpath_loop(next_p, None, hops, None, trail)
            elif ((not (st is None)) and (not (nth(3, st) is None))):
                return xac_realpath_loop(next_p, rem, hops, None, trail)
            else:
                return None

# Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules.
# !caps: (!fs-ro !try)
def xac_realpath_core(path: Any, allow_missing: bool) -> Any:
    if ((path is None) or al_num_eq(al_len(path), 0) or al_truthy(xac_has_bad_ctrl_p(path))):
        return None
    else:
        trail = (al_bool((al_len(path) > 1)) and al_bool(al_num_eq(al_at(path, -1), 47)))
        abs_p = (
            path
            if al_truthy(xac_abs_path_p(path))
            else (lambda cwd: (None if (cwd is None) else xac_path_join(cwd, path)))(xac_current_dir())
        )
        if (abs_p is None):
            return None
        else:
            return xac_realpath_loop("/", xac_split_path_segs(abs_p), 0, allow_missing, trail)

# Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil.
# !caps: (!fs-ro !try)
def xac_realpath(path: Any) -> Any:
    return xac_realpath_core(path, None)

# Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil.
# !caps: (!fs-ro !try)
def xac_realpath_missing(path: Any) -> Any:
    return xac_realpath_core(path, True)

# Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
# /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
# !caps: (!fs-ro !try)
def xac_real_self_dir(argv0: str) -> str:
    out = sys_readlink("/proc/self/exe")
    if ((not (out is None)) and (al_len(out) > 1) and al_truthy(xac_abs_path_p(out))):
        return xac_dirname(out)
    elif al_truthy(xac_abs_path_p(argv0)):
        return xac_dirname(argv0)
    elif ((al_len(argv0) > 0) and (string_find(argv0, "/", 0) >= 0)):
        rp = xac_realpath(argv0)
        if (stringp(rp) and al_truthy(xac_abs_path_p(rp))):
            return xac_dirname(rp)
        else:
            return ""
    else:
        return ""

# Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
# every macOS install ships is a regular file, so every Linux code path stays unchanged.
# !caps: (!fs-ro !try)
def xac_host_is_macos_p() -> bool:
    return (
        xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist")
        if (xac_try_lstat("/proc/self") is None)
        else None
    )

# Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
# on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
# !caps: (!fs-ro !try)
def xac_apple_os_symlink_target(p: str) -> Any:
    if ((al_equal(p, "/tmp") or al_equal(p, "/var")) and al_truthy(xac_host_is_macos_p())):
        r = xa_try((lambda : sys_readlink(p)))
        tg = (al_at(r, 1) if al_eq(al_at(r, 0), sym("ok")) else None)
        phys = ("/private" + p)
        if (stringp(tg) and
            (al_equal(tg, ("private" + p)) or al_equal(tg, phys)) and
            (not al_truthy(xac_lstat_symlink_p("/private"))) and
            (not al_truthy(xac_lstat_symlink_p(phys))) and
            al_truthy(xac_dir_p(phys))):
            return phys
        else:
            return None
    else:
        return None

# POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
# runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
# clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
# mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
def xac_sh_portable_fns() -> str:
    return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "

# Join a candidate binary name onto dir only when dir is an absolute path.
def xac_abs_join(dir: str, name: str) -> str:
    if al_truthy(xac_abs_path_p(dir)):
        return xac_path_join(dir, name)
    else:
        return ""

# Tail-recursively join candidate tool binary names onto an absolute directory path.
def xac_join_all_loop(dir: str, names: XacStrList, acc: XacStrList) -> XacStrList:
    if (names is None):
        return reverse(acc)
    else:
        return xac_join_all_loop(dir, tail(names), cons(xac_abs_join(dir, head(names)), acc))

# NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
# real directory of the running binary is computed lazily via /proc/$PPID/exe.
# Map candidate tool binary names onto an absolute directory path for sibling probing.
def xac_join_all(dir: str, names: XacStrList) -> XacStrList:
    return xac_join_all_loop(dir, names, None)

# The real executable (kernel view, symlinks resolved) is always consulted first;
# argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
# Returns (path . stat-tuple-or-nil), or nil if no tool is found.
# local
# !caps: (!fs-ro !exec !try)
def xac_find_tool_st(argv0: str, names: XacStrList) -> Any:
    d = xac_real_self_dir(argv0)
    hit = xac_probe_exec_st(xac_join_all(d, names))
    if (not (hit is None)):
        return hit
    else:
        w = xac_which_first(names)
        if (w is None):
            return None
        else:
            return cons(w, None)

# Resolve a sibling tool next to the running binary or via trusted PATH lookup.
# !caps: (!fs-ro !exec !try)
def xac_find_tool(argv0: str, names: XacStrList) -> Any:
    hit = xac_find_tool_st(argv0, names)
    if (hit is None):
        return None
    else:
        return head(hit)

# Resolve the first candidate tool name available via trusted absolute PATH lookup.
# !caps: (!fs-ro !exec !try)
def xac_which_first(names: XacStrList) -> Any:
    if (names is None):
        return None
    else:
        hit = xac_which(head(names))
        if (not (hit is None)):
            return hit
        else:
            return xac_which_first(tail(names))

# Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty.
# local
# !caps: (!fs-ro !exec !try)
def xac_tmp_base() -> str:
    td = xac_getenv("TMPDIR")
    if (stringp(td) and (al_len(td) > 0)):
        return td
    else:
        return "/tmp"

# Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible.
# !caps: (!fs-ro !exec !try)
def xac_mktemp_dir(pfx: str) -> XacResult[str]:
    template = xac_path_join(xac_tmp_base(), (pfx + ".XXXXXX"))
    ex = sys_exec(["mktemp", "-d", "--", template], "")
    rc = nth(0, ex)
    out = xac_trim(nth(1, ex))
    if (al_num_eq(rc, 0) and (al_len(out) > 0)):
        st = xac_try_lstat(out)
        if ((not (st is None)) and al_num_eq((nth(2, st) & 4095), 448)):
            return cons(True, out)
        else:
            ch0 = sys_exec(["chmod", "--", "00700", out], "")
            ch = (ch0 if al_num_eq(nth(0, ch0), 0) else sys_exec(["chmod", "--", "0700", out], ""))
            if al_num_eq(nth(0, ch), 0):
                return cons(True, out)
            else:
                xac_rm_temp_dir(out)
                return cons(None, "failed to create private temporary directory")
    else:
        return cons(None, "failed to create private temporary directory")

# Recursively delete a temporary directory created by the CLI.
# !caps: !exec
def xac_rm_temp_dir(dir: Any):
    if ((not (dir is None)) and (al_len(dir) > 0)):
        _ = sys_exec(["/bin/rm", "-rf", "--", dir], "")
        return None
    else:
        return None

# Return true when every byte of s is an ASCII hex digit or '-'.
# local
def xac_uuid_chars_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 48) and (c <= 57)) or
            ((c >= 97) and (c <= 102)) or
            ((c >= 65) and (c <= 70)) or
            al_num_eq(c, 45)):
            return xac_uuid_chars_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable.
# local
# !caps: (!fs-ro !try)
def xac_read_proc_uuid() -> Any:
    r = xa_try((lambda : read_file("/proc/sys/kernel/random/uuid")))
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    else:
        s = xac_trim(al_at(r, 1))
        n = al_len(s)
        if ((n >= 36) and (n <= 64) and al_truthy(xac_uuid_chars_p(s, 0, n))):
            return s
        else:
            return None

# Read the effective UID from procfs, or return nil if it cannot be established without a fork.
# local
# !caps: (!fs-ro !try)
def xac_proc_euid() -> Any:
    r = xa_try((lambda : read_file("/proc/self/status")))
    if (not al_eq(al_at(r, 0), sym("ok"))):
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
                if ((al_len(euid) > 0) and al_truthy(xac_all_digits_p(euid))):
                    return euid
                else:
                    return None

# Restrict the pre-created staging-file path to callers proven not to be root.
# local
# !caps: (!fs-ro !try)
def xac_proc_euid_nonzero_p() -> bool:
    euid = xac_proc_euid()
    return (al_bool((not al_equal(euid, "0"))) if al_truthy(euid) else None)

# Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking.
# local
# !caps: (!fs-ro !try)
def xac_protected_symlinks_p() -> bool:
    r = xa_try((lambda : read_file("/proc/sys/fs/protected_symlinks")))
    return (al_eq(al_at(r, 0), sym("ok")) and al_equal(xac_trim(al_at(r, 1)), "1"))

# Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
# standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
# under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
# local
# !caps: (!fs-ro !try)
def xac_staging_dir_safe_for_file_p(dir: str) -> bool:
    if (al_equal(dir, "/tmp") or al_equal(dir, "/var/tmp") or al_equal(dir, "/dev/shm")):
        st = xac_try_lstat(dir)
        return (
            (
                (
                    lambda mode:
                        (
                            (
                                (xac_protected_symlinks_p() if al_truthy(xac_proc_euid_nonzero_p()) else None)
                                if (not al_num_eq((mode & 512), 0))
                                else None
                            )
                            if al_num_eq((mode & 61440), 16384)
                            else None
                        )
                )(nth(2, st))
                if (not (nth(3, st) is None))
                else None
            )
            if (not (st is None))
            else None
        )
    else:
        st = xac_try_stat(dir)
        return (
            (
                (
                    lambda mode:
                        (
                            (xac_proc_euid_nonzero_p() if al_num_eq((mode & 18), 0) else None)
                            if al_num_eq((mode & 61440), 16384)
                            else None
                        )
                )(nth(2, st))
                if (not (nth(3, st) is None))
                else None
            )
            if (not (st is None))
            else None
        )

# Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging.
# local
# !caps: (!fs !try)
def xac_alloc_staging_file(dir: str, body: str) -> Any:
    if (al_num_eq(al_len(dir), 0) or (not al_truthy(xac_staging_dir_safe_for_file_p(dir)))):
        return None
    else:
        uuid = xac_read_proc_uuid()
        if (uuid is None):
            return None
        else:
            path = xac_path_join(dir, (".alien-build." + uuid))
            if (not (xac_try_lstat(path) is None)):
                return None
            else:
                w = xa_try((lambda : bytes_write_file(body, path, 384)))
                if (not al_eq(al_at(w, 0), sym("ok"))):
                    st_fail = xac_try_lstat(path)
                    if ((not (st_fail is None)) and
                        (nth(3, st_fail) is None) and
                        al_num_eq((nth(2, st_fail) & 61440), 32768)):
                        _ = xa_try((lambda : sys_unlink(path)))
                        return None
                    else:
                        return None
                else:
                    st = xac_try_lstat(path)
                    if ((not (st is None)) and
                        (nth(3, st) is None) and
                        al_num_eq((nth(2, st) & 61440), 32768) and
                        al_num_eq(nth(0, st), al_len(body)) and
                        al_num_eq((nth(2, st) & 511), 384)):
                        return cons(sym("file"), path)
                    else:
                        if ((not (st is None)) and (nth(3, st) is None) and al_num_eq((nth(2, st) & 61440), 32768)):
                            _ = xa_try((lambda : sys_unlink(path)))
                            None
                        return None

# An explicit tool path without a slash is taken relative to the CWD ("./name"): the
# runtime never execs a bare name from the CWD, so make the intent explicit.
def xac_explicit_path(p: Any) -> Any:
    if ((p is None) or al_num_eq(al_len(p), 0) or (xac_last_slash(p, al_wrap((al_len(p) - 1))) >= 0)):
        return p
    else:
        return ("./" + p)

# Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs.
# !caps: (!fs-ro !exec !try)
def xac_exec_ok_p(path: str) -> bool:
    st = xac_try_stat(path)
    if ((st is None) or
        al_truthy(nth(3, st)) or
        (not al_num_eq((nth(2, st) & 61440), 32768)) or
        al_num_eq((nth(2, st) & 73), 0)):
        return None
    else:
        rc = nth(0, sys_exec(["test", "-x", path], ""))
        if al_num_eq(rc, 127):
            return al_bool(al_num_eq(nth(0, sys_exec(["/bin/sh", "-c", "[ -x \"$1\" ]", "_", path], "")), 0))
        else:
            return al_bool(al_num_eq(rc, 0))

# Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH.
# !caps: (!fs-ro !exec !try)
def xac_resolve_tool(opts: XacOpts, key: str, self_dir: str, names: XacStrList, label: str, flag: str) -> XacResult[str]:
    explicit = xac_explicit_path(opts.get(key))
    if (not (explicit is None)):
        if al_num_eq(al_len(explicit), 0):
            return cons(None, (label + " binary path cannot be empty"))
        else:
            st = xac_try_stat(explicit)
            if (not al_truthy(xac_stat_regular_p(st))):
                return cons(None, (label + " binary not found: " + explicit))
            elif (not (al_truthy(xac_stat_regular_exec_p(st)) and al_truthy(xac_exec_ok_p(explicit)))):
                return cons(None, (label + " binary is not executable: " + explicit))
            else:
                return cons(True, explicit)
    else:
        hit = xac_find_tool(self_dir, names)
        if (not (hit is None)):
            return cons(True, hit)
        else:
            return cons(None, ("no native " + head(names) + " found (pass " + flag + " <path> or run 'make all')"))

# Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats.
# local
# !caps: (!fs-ro !exec !try)
def xac_resolve_compiler_st(opts: XacOpts, self_dir: str) -> XacResult[Any]:
    explicit = xac_explicit_path(opts.get("compiler"))
    if (not (explicit is None)):
        if al_num_eq(al_len(explicit), 0):
            return cons(None, "compiler binary path cannot be empty")
        else:
            st = xac_try_stat(explicit)
            if (not al_truthy(xac_stat_regular_p(st))):
                return cons(None, ("compiler binary not found: " + explicit))
            elif (not (al_truthy(xac_stat_regular_exec_p(st)) and al_truthy(xac_exec_ok_p(explicit)))):
                return cons(None, ("compiler binary is not executable: " + explicit))
            else:
                return cons(True, cons(explicit, st))
    else:
        hit = xac_find_tool_st(self_dir, ["alien-compiler", "xa_stage2"])
        if (not (hit is None)):
            return cons(True, hit)
        else:
            return cons(None, "no native compiler found (pass --compiler <path> or run 'make all')")

# Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH.
# !caps: (!fs-ro !exec !try)
def xac_resolve_compiler(opts: XacOpts, self_dir: str) -> XacResult[str]:
    r = xac_resolve_compiler_st(opts, self_dir)
    if al_truthy(head(r)):
        return cons(True, head(tail(r)))
    else:
        return r

# Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker).
# !caps: (!fs-ro !exec !try)
def xac_resolve_xao_linker(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "xao-linker", self_dir, ["alien-link", "xa_xao_linker"], "xao linker", "--xao-linker")

# Resolve the native E-Graph optimizer binary (alien-opt).
# !caps: (!fs-ro !exec !try)
def xac_resolve_opt_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "opt-bin", self_dir, ["alien-opt"], "optimizer", "--opt-bin")

# Resolve the native Lean 4 extractor binary (alien-lean).
# !caps: (!fs-ro !exec !try)
def xac_resolve_lean_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "lean-bin", self_dir, ["alien-lean"], "lean extractor", "--lean-bin")

# Resolve the native zero-dependency certifying verifier binary (alien-verify).
# !caps: (!fs-ro !exec !try)
def xac_resolve_verify_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "verify-bin", self_dir, ["alien-verify"], "native verifier", "--verify-bin")

# Resolve the native Alien source renderer binary (alien-render).
# !caps: (!fs-ro !exec !try)
def xac_resolve_render_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "render-bin", self_dir, ["alien-render"], "render", "--render-bin")

# Resolve the native Alien formatter binary (alien-fmt).
# !caps: (!fs-ro !exec !try)
def xac_resolve_fmt_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "fmt-bin", self_dir, ["alien-fmt"], "formatter", "--fmt-bin")

# Resolve the native AIR/MIR verifier binary (alien-ir-verify).
# !caps: (!fs-ro !exec !try)
def xac_resolve_ir_verify_bin(opts: XacOpts, self_dir: str) -> XacResult[str]:
    return xac_resolve_tool(opts, "ir-verify-bin", self_dir, ["alien-ir-verify"], "ir verifier", "--ir-verify-bin")

# Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps.
def xac_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xac_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Unlink a path only if it exists as a regular file.
# !caps: (!fs !try)
def xac_safe_unlink(path: Any):
    if ((not (path is None)) and al_truthy(xac_regular_file_p(path))):
        return sys_unlink(path)
    else:
        return None

# Print complete CLI usage, mode flags, backend options, and execution flags.
# !caps: !io
def xac_print_help() -> int:
    print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native")
    print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI")
    print(" \\     /")
    print("  `- -'")
    print("")
    print("Usage: alien [options]")
    print("")
    print("Modes:")
    print(("  --assemble [dir]          Assemble " + str(al_len(xac_compiler_modules())) + " compiler .aln modules -> <dir>/xa_compiler_all.aln"))
    print("  --file <path>             Input .aln source file to compile or extract")
    print("  --aln-manifest <path>     Manifest file listing .aln sources to compile")
    print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run")
    print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler")
    print("  --no-macro-cache          Bypass the private macro expansion cache")
    print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox")
    print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)")
    print("  --compile-daemon          Invoke native compiler --compile-daemon")
    print("  --daemon-input <file>     Batch stdin file for --compile-daemon")
    print("  --daemon-start            Start persistent background compile daemon in --daemon-dir")
    print("  --daemon-stop             Stop persistent background compile daemon")
    print("  --daemon-status           Report persistent compile daemon status")
    print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)")
    print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)")
    print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)")
    print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel")
    print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)")
    print("  --native                  Use native verifier backend with --verify (alias for --verify-native)")
    print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean")
    print("  --render <py|js|ts|rust|go|erl|cpp|compact>")
    print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render")
    print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt")
    print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)")
    print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)")
    print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)")
    print("  --macroexpand             Alias for --expand-macros")
    print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)")
    print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)")
    print("  --setup-git-diff <py|js|ts|rust|go|erl>")
    print("                            Configure git diff.alien.textconv + .gitattributes for Alien files")
    print("")
    print("Target & Output:")
    print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)")
    print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)")
    print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)")
    print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)")
    print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)")
    print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr")
    print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)")
    print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),")
    print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),")
    print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),")
    print("                            aarch64-linux-android (arm64-android, android-arm64),")
    print("                            x86-64-linux-android (x86_64-linux-android, android-x64),")
    print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),")
    print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),")
    print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),")
    print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)")
    print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)")
    print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)")
    print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)")
    print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)")
    print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;")
    print("                            default: temp file cleaned up after run)")
    print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),")
    print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools")
    print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)")
    print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports")
    print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)")
    print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o")
    print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries")
    print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)")
    xac_print_help_wasm()
    print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols")
    print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header")
    print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)")
    print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)")
    print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)")
    print("  --link-exe <path>         Emit temp .o and link native executable via host cc")
    print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc")
    print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe")
    print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)")
    print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar")
    print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)")
    print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)")
    print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared")
    print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared")
    print("  --check-contracts         Enable runtime requires/ensures contract checks")
    print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds")
    print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration")
    print("                            (preserves runtime type/memory safety guards and capability checks)")
    print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any")
    print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi")
    print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)")
    print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)")
    print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)")
    print("  --json                    Emit machine-readable single-line JSON output and diagnostics")
    print("  --dry-run                 Preview --setup-git-diff changes without writing config or files")
    print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile")
    print("  --opt-laws <path>         Custom agent rewrite laws file for --opt")
    print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile")
    print("  --opt-bin <path>          Path to native alien-opt binary")
    print("  --out, --lean-out, --render-out <path>")
    print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)")
    print("  --module, --lean-module <Name>")
    print("                            Lean 4 namespace name for --lean (default: AlienExtracted)")
    print("  --stats                   Print stats summary in --lean or --render mode")
    print("  --lean-bin <path>         Path to native alien-lean binary")
    print("  --verify-bin <path>       Path to native alien-verify binary")
    print("  --annotate                Include original Alien signature comments in --render output")
    print("  --render-bin <path>       Path to native alien-render binary")
    print("  --fmt-bin <path>          Path to native alien-fmt binary")
    print("  --no-letstar              Disable nested let -> let* in --fmt mode")
    print("  --no-thread               Disable linear let* -> ->> in --fmt mode")
    print("  --no-cond                 Disable else-if -> cond in --fmt mode")
    print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode")
    print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)")
    print("  --no-shake                Disable dead-code elimination")
    print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)")
    print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)")
    print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md")
    print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)")
    print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)")
    print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)")
    print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error")
    print("  --profile                 Compile instrumented ELF64 and pass --profile on run")
    print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run")
    print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution")
    print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)")
    print("  --max-steps <N>           Sandbox step limit (default: 1000000)")
    print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)")
    print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)")
    print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache")
    print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)")
    print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules")
    print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary")
    print("  --workers <N>             Parallel compile workers for --xao-cache")
    print("  --compiler, --native-compiler <path>")
    print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)")
    xac_print_help_freestanding()
    xac_print_help_run()
    print("  --help, -h                Show this help message")
    return 0

# Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default).
# !caps: !io
def xac_print_help_wasm() -> int:
    print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)")
    print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()")
    print("                            from top level before the instance is reused")
    print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)")
    print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect")
    print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)")
    print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery")
    print("  --wasm-strip              wasm32: omit the custom name section")
    print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))")
    print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)")
    print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)")
    print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5")
    print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip")
    print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)")
    return 0

# Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln).
# !caps: !io
def xac_print_help_run() -> int:
    print("")
    print("Execution (--run / --call / --jit-aln):")
    print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT")
    print("  --args <sexp>             S-expression argument list for --run/--call")
    print("  --file-arg <path>         Pass file contents as string arg to --run/--call")
    print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call")
    print("  --raw                     Print raw string return value")
    print("  --format-program          Format returned Lisp forms as program")
    print("  --bench <N>               Run benchmark loop N iterations")
    print("  --gc-stats                Print GC statistics")
    print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)")
    print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)")
    return 0

# Construct the initial (empty) CLI options map.
def xac_default_opts() -> XacOpts:
    return {}

# Consume a required string flag argument and continue parsing CLI options.
def xac_take_str(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        return xac_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))

# Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments.
def xac_validate_args(raw: Any) -> XacResult[Any]:
    if (raw is None):
        return cons(True, None)
    else:
        parsed = xac_parse_lisp(raw)
        forms = tail(parsed)
        if (head(parsed) is None):
            return cons(None, ("invalid --args: " + forms))
        elif (forms is None):
            return cons(True, None)
        elif (pairp(forms) and (tail(forms) is None) and (xac_proper_list_len_loop(head(forms), 0) >= 0)):
            return cons(True, raw)
        else:
            return cons(None, "invalid --args: expected exactly one proper list")

# Consume and validate a non-negative decimal integer flag argument and continue parsing.
def xac_take_uint(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing integer value for " + flag))
    else:
        raw = head(rest)
        val = xac_parse_uint(raw)
        if (val is None):
            if (al_equal(key, "max-bytes") or al_equal(key, "max-steps") or al_equal(key, "timeout-ms")):
                return cons(None, (flag + " must be a positive decimal integer (in 61-bit range): " + raw))
            else:
                return cons(None, ("invalid non-negative integer for " + flag + ": " + raw))
        else:
            return xac_parse_args_loop(tail(rest), map_put(opts, key, raw))

# Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`).
def xac_take_gc_bytes(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing integer value for " + flag))
    else:
        raw = head(rest)
        val = xac_parse_uint(raw)
        if ((val is None) or (val < 1) or (val > 4294967296)):
            return cons(None, ("invalid " + flag + " (expected a byte count from 1 to 4294967296): " + raw))
        else:
            return xac_parse_args_loop(tail(rest), map_put(opts, key, raw))

# Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
# of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
# --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
def xac_take_gc_size(flag: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    return xac_take_gc_bytes(flag, rest, opts, "gc-size")

# Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D).
def xac_set_fp_contract(val: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (al_equal(val, "fast") or al_equal(val, "off")):
        return xac_parse_args_loop(rest, map_put(opts, "fp-contract", val))
    else:
        return cons(None, ("invalid --fp-contract value: " + val + " (expected fast or off)"))

# Validate and store `--diag-format=rich|plain` into opts.
def xac_set_diag_format(val: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (al_equal(val, "rich") or al_equal(val, "plain")):
        return xac_parse_args_loop(rest, map_put(opts, "diag-format", val))
    else:
        return cons(None, ("invalid --diag-format value: " + val + " (expected rich or plain)"))

# Consume and validate `--diag-format <rich|plain>`.
def xac_take_diag_format(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --diag-format")
    else:
        return xac_set_diag_format(head(rest), tail(rest), opts)

# Validate and store a --runtime value ("stock" or "acr") into opts.
def xac_set_runtime(val: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if al_equal(val, "acr"):
        return xac_parse_args_loop(rest, map_put(map_put(opts, "acr", True), "runtime-set", True))
    elif al_equal(val, "stock"):
        return xac_parse_args_loop(rest, map_put(map_put(opts, "acr", None), "runtime-set", True))
    else:
        return cons(None, ("invalid --runtime value: " + val + " (expected stock or acr)"))

# Consume and validate the --runtime <stock|acr> flag.
def xac_take_runtime(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --runtime (expected stock or acr)")
    else:
        return xac_set_runtime(head(rest), tail(rest), opts)

# Validate and store an --acr-workers integer in 1..256 into opts.
def xac_set_acr_workers(raw: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    val = xac_parse_uint(raw)
    if ((val is None) or (val < 1) or (val > 256)):
        return cons(None, ("invalid --acr-workers value: " + raw + " (expected integer 1..256)"))
    else:
        return xac_parse_args_loop(rest, map_put(opts, "acr-workers", str(val)))

# Consume and validate the --acr-workers <1..256> flag.
def xac_take_acr_workers(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing integer value for --acr-workers (expected 1..256)")
    else:
        return xac_set_acr_workers(head(rest), tail(rest), opts)

# Return the canonical target triple selected in opts (defaulting to x86-64-linux).
def xac_target_name(opts: XacOpts) -> str:
    return al_map_get_or(opts, "target", "x86-64-linux")

# Check whether the parsed CLI options target aarch64-linux.
def xac_a64_target_p(opts: XacOpts) -> bool:
    return al_equal(opts.get("target"), "aarch64-linux")

# Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator).
def xac_any_a64_target_p(opts: XacOpts) -> bool:
    return xac_starts_with_p(xac_target_name(opts), "aarch64-")

# Check whether the parsed CLI options target aarch64-apple-darwin.
def xac_darwin_target_p(opts: XacOpts) -> bool:
    return al_equal(opts.get("target"), "aarch64-apple-darwin")

# Check whether the parsed CLI options target iOS or iOS Simulator.
def xac_ios_target_p(opts: XacOpts) -> bool:
    return (
        al_equal(opts.get("target"), "aarch64-apple-ios") or
        al_equal(opts.get("target"), "aarch64-apple-ios-sim")
    )

# Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator).
def xac_apple_target_p(opts: XacOpts) -> bool:
    return al_or(xac_darwin_target_p(opts), lambda: xac_ios_target_p(opts))

# Check whether the parsed CLI options explicitly select a non-x86-64-linux target.
def xac_non_x64_target_p(opts: XacOpts) -> bool:
    tgt = opts.get("target")
    return (al_bool((not (tgt is None))) and al_bool((not al_equal(tgt, "x86-64-linux"))))

# Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
# link `darwin-tmp-link`).
def xac_obj_mode_p(opts: XacOpts) -> bool:
    return (
        True
        if (not (opts.get("out-obj") is None))
        else al_or(
            opts.get("darwin-tmp-link"),
            lambda: (
                al_bool((not (opts.get("link-exe") is None))) or
                (
                    al_bool((not (opts.get("link-shared") is None))) or
                    al_bool((not (opts.get("link-staticlib") is None)))
                )
            )
        )
    )

# Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib).
def xac_effective_lib_p(opts: XacOpts) -> bool:
    return (
        True
        if (not (opts.get("lib") is None))
        else al_or(
            xac_ios_target_p(opts),
            lambda: (
                al_bool((not (opts.get("link-shared") is None))) or
                al_bool((not (opts.get("link-staticlib") is None)))
            )
        )
    )

# Normalize target aliases to canonical triples before invoking the compiler.
def xac_target_table() -> Any:
    return [
        ["x86-64-linux", "x86_64-linux", "x86-64"],
        ["aarch64-linux", "arm64-linux", "aarch64"],
        ["aarch64-apple-darwin", "arm64-apple-darwin", "arm64-macos", "arm64-apple-macos", "aarch64-darwin"],
        ["aarch64-apple-ios", "arm64-ios"],
        ["aarch64-apple-ios-sim", "arm64-ios-sim"],
        ["aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"],
        ["x86-64-linux-android", "x86_64-linux-android", "android-x64"],
        ["x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"],
        ["wasm32-unknown-unknown", "wasm32", "wasm32-web"],
        ["wasm32-wasi", "wasm32-wasip1"],
        ["x86-64-none", "x86_64-none", "x86_64-unknown-none", "x86-64-unknown-none", "x86_64-none-elf"],
        ["aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf"]
    ]

# Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil.
def xac_normalize_target_loop(rows: Any, tgt: str) -> Any:
    if (rows is None):
        return None
    elif al_truthy(xac_list_contains_p(head(rows), tgt)):
        return head(head(rows))
    else:
        return xac_normalize_target_loop(tail(rows), tgt)

# Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported.
def xac_normalize_target(tgt: str) -> Any:
    return xac_normalize_target_loop(xac_target_table(), tgt)

# Human-readable list of the 12 canonical --target triples for diagnostics.
def xac_target_expected_msg() -> str:
    return "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none"

# Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates.
def xac_take_target(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if al_truthy(opts.get("target-set")):
        return cons(None, "duplicate --target flag")
    elif (rest is None):
        return cons(None, ("missing value for --target (" + xac_target_expected_msg() + ")"))
    else:
        tgt = head(rest)
        canon = xac_normalize_target(tgt)
        if (canon is None):
            return cons(None, ("invalid --target value: " + tgt + " (" + xac_target_expected_msg() + ")"))
        else:
            return xac_parse_args_loop(tail(rest), map_put(map_put(opts, "target", canon), "target-set", True))

# Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21).
def xac_take_android_api(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --android-api (expected an integer API level 21..99)")
    else:
        n = xac_parse_uint(head(rest))
        if ((not (n is None)) and (n >= 21) and (n <= 99) and (al_len(head(rest)) <= 2)):
            return xac_parse_args_loop(tail(rest), map_put(opts, "android-api", head(rest)))
        else:
            return cons(
                None,
                ("invalid --android-api value: " + head(rest) + " (expected an integer API level 21..99)")
            )

# Return the selected Android API level string (default 26, Android 8.0).
def xac_android_api(opts: XacOpts) -> str:
    return al_map_get_or(opts, "android-api", "26")

# Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android).
def xac_android_target_p(opts: XacOpts) -> bool:
    return (
        al_equal(opts.get("target"), "aarch64-linux-android") or
        al_equal(opts.get("target"), "x86-64-linux-android")
    )

# Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc).
def xac_windows_target_p(opts: XacOpts) -> bool:
    return al_equal(opts.get("target"), "x86-64-pc-windows-msvc")

# Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi).
def xac_wasm_target_p(opts: XacOpts) -> bool:
    return (
        al_equal(opts.get("target"), "wasm32-unknown-unknown") or
        al_equal(opts.get("target"), "wasm32-wasi")
    )

# Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none).
def xac_freestanding_target_p(opts: XacOpts) -> bool:
    return (al_equal(opts.get("target"), "x86-64-none") or al_equal(opts.get("target"), "aarch64-none"))

# Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
# -import-memory/-min-pages/-max-pages/-stack-size) is set.
def xac_wasm_flags_p(opts: XacOpts) -> bool:
    return al_or(
        opts.get("wasm-no-eh"),
        lambda: al_or(
            opts.get("wasm-no-simd"),
            lambda: al_or(
                opts.get("wasm-no-tail-call"),
                lambda: al_or(
                    opts.get("wasm-compact"),
                    lambda: al_or(
                        opts.get("wasm-strip"),
                        lambda: al_or(
                            opts.get("wasm-embedded"),
                            lambda: al_or(
                                opts.get("wasm-import-memory"),
                                lambda: (
                                    al_bool((not (opts.get("wasm-min-pages") is None))) or
                                    (
                                        al_bool((not (opts.get("wasm-max-pages") is None))) or
                                        al_bool((not (opts.get("wasm-stack-size") is None)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil.
def xac_xao_link_target(opts: XacOpts) -> Any:
    tgt = xac_target_name(opts)
    if al_equal(tgt, "x86-64-linux"):
        return "x86_64-linux"
    elif al_equal(tgt, "aarch64-linux"):
        return "aarch64-linux"
    elif al_equal(tgt, "aarch64-apple-darwin"):
        return "aarch64-apple-darwin"
    elif al_equal(tgt, "aarch64-apple-ios"):
        return "aarch64-apple-ios"
    elif al_equal(tgt, "aarch64-apple-ios-sim"):
        return "aarch64-apple-ios-sim"
    elif al_equal(tgt, "x86-64-pc-windows-msvc"):
        return "x86_64-pc-windows-msvc"
    else:
        return None

# True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`).
def xac_xao_target_p(opts: XacOpts) -> bool:
    return al_bool((not (xac_xao_link_target(opts) is None)))

# Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only).
def xac_elf_exe_target_p(opts: XacOpts) -> bool:
    tgt = xac_target_name(opts)
    return (al_equal(tgt, "x86-64-linux") or al_equal(tgt, "aarch64-linux"))

# Return the object-only artifact hint used when a target cannot emit --out-elf executables.
def xac_obj_only_hint(opts: XacOpts) -> str:
    if al_truthy(xac_wasm_target_p(opts)):
        return "use --out-obj <path.wasm>"
    elif al_truthy(xac_windows_target_p(opts)):
        return "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib"
    elif al_truthy(xac_android_target_p(opts)):
        return "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib"
    else:
        return "use --out-obj <path.o>"

# Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]).
def xac_c_ident_head_p(cc: int) -> bool:
    return (
        (al_bool((cc >= 65)) and al_bool((cc <= 90))) or
        ((al_bool((cc >= 97)) and al_bool((cc <= 122))) or al_bool(al_num_eq(cc, 95)))
    )

# Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]).
def xac_c_ident_body_p(cc: int) -> bool:
    return al_or(xac_c_ident_head_p(cc), lambda: (al_bool((cc >= 48)) and al_bool((cc <= 57))))

# Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_].
def xac_c_ident_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xac_c_ident_body_p(al_at(s, i))):
        return xac_c_ident_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$.
def xac_c_ident_p(s: str) -> bool:
    n = al_len(s)
    return (
        (xac_c_ident_loop(s, 1, n) if al_truthy(xac_c_ident_head_p(al_at(s, 0))) else None)
        if (n > 0)
        else None
    )

# Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$.
def xac_take_lib_prefix(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --lib-prefix")
    else:
        pfx = head(rest)
        if al_truthy(xac_c_ident_p(pfx)):
            return xac_parse_args_loop(tail(rest), map_put(opts, "lib-prefix", pfx))
        else:
            return cons(None, ("invalid --lib-prefix value: " + pfx + " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"))

# Validate and record --lib-tc value (`gs` or `r15`).
def xac_set_lib_tc(v: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (al_equal(v, "gs") or al_equal(v, "r15")):
        return xac_parse_args_loop(rest, map_put(opts, "lib-tc", v))
    else:
        return cons(None, ("invalid --lib-tc value: " + v + " (expected gs or r15)"))

# Consume and validate space-separated --lib-tc gs|r15.
def xac_take_lib_tc(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --lib-tc (expected gs or r15)")
    else:
        return xac_set_lib_tc(head(rest), tail(rest), opts)

# Split a dot-separated Apple version string into raw component strings without empty-segment loss.
def xac_split_dots_loop(s: str, i: int, n: int, start: int, acc: XacStrList) -> XacStrList:
    if (i >= n):
        return reverse(cons(al_sub(s, start, n), acc))
    elif al_num_eq(al_at(s, i), 46):
        return xac_split_dots_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(al_sub(s, start, i), acc))
    else:
        return xac_split_dots_loop(s, al_wrap((i + 1)), n, start, acc)

# Parse a numeric Apple version component and check that it lies within [0, maxv].
def xac_apple_ver_part_ok_p(part: str, maxv: int) -> bool:
    v = xac_parse_uint(part)
    return (al_bool((not (v is None))) and (al_bool((v >= 0)) and al_bool((v <= maxv))))

# Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges.
def xac_valid_apple_ver_p(s: str) -> bool:
    if (al_num_eq(al_len(s), 0) or al_truthy(xac_has_bad_path_ctrl_p(s))):
        return None
    else:
        parts = xac_split_dots_loop(s, 0, al_len(s), 0, None)
        cnt = al_len(parts)
        if al_num_eq(cnt, 2):
            return (
                xac_apple_ver_part_ok_p(nth(1, parts), 255)
                if al_truthy(xac_apple_ver_part_ok_p(nth(0, parts), 65535))
                else None
            )
        elif al_num_eq(cnt, 3):
            return (
                (
                    xac_apple_ver_part_ok_p(nth(2, parts), 255)
                    if al_truthy(xac_apple_ver_part_ok_p(nth(1, parts), 255))
                    else None
                )
                if al_truthy(xac_apple_ver_part_ok_p(nth(0, parts), 65535))
                else None
            )
        else:
            return None

# Consume and validate --minos or --sdk-version as major.minor[.patch].
def xac_take_apple_ver(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag + " (expected major.minor[.patch])"))
    else:
        ver = head(rest)
        if al_truthy(xac_valid_apple_ver_p(ver)):
            return xac_parse_args_loop(tail(rest), map_put(opts, key, ver))
        else:
            return cons(None, ("invalid " + flag + " value: " + ver + " (expected numeric major.minor[.patch])"))

# Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes.
def xac_take_link_arg(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        val = head(rest)
        c0 = (al_at(val, 0) if (al_len(val) > 0) else -1)
        if (al_num_eq(al_len(val), 0) or al_truthy(xac_has_bad_path_ctrl_p(val))):
            return cons(None, ("invalid " + flag + " value (empty or contains control characters)"))
        elif al_num_eq(c0, 45):
            return cons(None, ("invalid " + flag + " value: " + val + " (leading '-' is forbidden)"))
        elif (al_equal(flag, "--link-lib") and (al_num_eq(c0, 47) or al_num_eq(c0, 92) or al_num_eq(c0, 64))):
            return cons(None, ("invalid --link-lib value: " + val + " (leading '/', '\\', or '@' is forbidden)"))
        else:
            prev = al_map_get_or(opts, key, None)
            return xac_parse_args_loop(tail(rest), map_put(opts, key, cons(val, prev)))

# Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien).
def xac_valid_render_lang_p(raw: str) -> bool:
    low = string_downcase(raw)
    return (
        al_equal(low, "py") or
        (
            al_equal(low, "python") or
            (
                al_equal(low, "js") or
                (
                    al_equal(low, "javascript") or
                    (
                        al_equal(low, "ts") or
                        (
                            al_equal(low, "typescript") or
                            (
                                al_equal(low, "rust") or
                                (
                                    al_equal(low, "rs") or
                                    (
                                        al_equal(low, "go") or
                                        (
                                            al_equal(low, "golang") or
                                            (
                                                al_equal(low, "erl") or
                                                (
                                                    al_equal(low, "erlang") or
                                                    (
                                                        al_equal(low, "cpp") or
                                                        (
                                                            al_equal(low, "c++") or
                                                            (al_equal(low, "cxx") or (al_equal(low, "compact") or al_equal(low, "alien")))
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

# Consume and validate the --render language option.
def xac_take_render(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)")
    else:
        lang = head(rest)
        if al_truthy(xac_valid_render_lang_p(lang)):
            return xac_parse_args_loop(tail(rest), map_put(opts, "render", lang))
        else:
            return cons(
                None,
                ("invalid --render value: " + lang + " (expected py, js, ts, rust, go, erl, cpp, or compact)")
            )

# Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl).
def xac_normalize_git_diff_lang(raw: str) -> Any:
    low = string_downcase(raw)
    if (al_equal(low, "py") or al_equal(low, "python")):
        return "py"
    elif (al_equal(low, "js") or al_equal(low, "javascript")):
        return "js"
    elif (al_equal(low, "ts") or al_equal(low, "typescript")):
        return "ts"
    elif (al_equal(low, "rust") or al_equal(low, "rs")):
        return "rust"
    elif (al_equal(low, "go") or al_equal(low, "golang")):
        return "go"
    elif (al_equal(low, "erl") or al_equal(low, "erlang")):
        return "erl"
    else:
        return None

# Consume and validate the --setup-git-diff language option.
def xac_take_git_diff(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)")
    else:
        raw = head(rest)
        norm = xac_normalize_git_diff_lang(raw)
        if (norm is None):
            return cons(None, ("invalid --setup-git-diff value: " + raw + " (expected py, js, ts, rust, go, or erl)"))
        else:
            return xac_parse_args_loop(tail(rest), map_put(opts, "setup-git-diff", norm))

# Check whether a single capability token is one of the 10 supported static capability names.
def xac_caps_flag_name_ok_p(s: str) -> bool:
    return (
        al_equal(s, "io") or
        (
            al_equal(s, "fs-ro") or
            (
                al_equal(s, "fs-rw") or
                (
                    al_equal(s, "fs") or
                    (
                        al_equal(s, "net") or
                        (
                            al_equal(s, "exec") or
                            (al_equal(s, "actors") or (al_equal(s, "jit") or (al_equal(s, "try") or al_equal(s, "ffi"))))
                        )
                    )
                )
            )
        )
    )

# Validate each comma-separated capability name in a --caps list.
def xac_caps_parts_valid_loop(s: str, n: int, start: int, i: int) -> bool:
    if (i >= n):
        return xac_caps_flag_name_ok_p(al_sub(s, start, n))
    elif al_num_eq(al_at(s, i), 44):
        return (
            xac_caps_parts_valid_loop(s, n, al_wrap((i + 1)), al_wrap((i + 1)))
            if al_truthy(xac_caps_flag_name_ok_p(al_sub(s, start, i)))
            else None
        )
    else:
        return xac_caps_parts_valid_loop(s, n, start, al_wrap((i + 1)))

# "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability.
def xac_caps_valid_p(s: str) -> bool:
    return (
        True
        if al_equal(s, "")
        else (
            True
            if al_equal(s, "none")
            else (
                True
                if al_equal(s, "all")
                else (True if al_equal(s, "*") else xac_caps_parts_valid_loop(s, al_len(s), 0, 0))
            )
        )
    )

# Consume, lowercase, and validate the --caps static capability specification.
def xac_take_caps(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, "missing value for --caps")
    else:
        v = string_downcase(head(rest))
        if al_truthy(xac_caps_valid_p(v)):
            return xac_parse_args_loop(tail(rest), map_put(opts, "caps", v))
        else:
            return cons(
                None,
                ("invalid --caps value: " + head(rest) + " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)")
            )

# Consume the --assemble flag and its optional directory argument (defaulting to '.').
def xac_take_assemble(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if ((not (rest is None)) and (not al_truthy(xac_starts_with_dash(head(rest))))):
        return xac_parse_args_loop(tail(rest), map_put(opts, "assemble", head(rest)))
    else:
        return xac_parse_args_loop(rest, map_put(opts, "assemble", "."))

# Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir).
def xac_take_mod_cache(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if ((not (rest is None)) and (not al_truthy(xac_starts_with_dash(head(rest))))):
        return xac_parse_args_loop(tail(rest), map_put(opts, "mod-cache", head(rest)))
    else:
        return xac_parse_args_loop(rest, map_put(opts, "mod-cache", ""))

# Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag.
# local
def xac_bool_flag_key(a: str) -> Any:
    if (al_equal(a, "--help") or al_equal(a, "-h")):
        return "help"
    elif al_equal(a, "--no-macro-cache"):
        return "no-macro-cache"
    elif al_equal(a, "--reader-self-test"):
        return "reader-self-test"
    elif al_equal(a, "--sandbox"):
        return "sandbox"
    elif al_equal(a, "--safe-jit"):
        return "safe-jit"
    elif al_equal(a, "--compile-daemon"):
        return "compile-daemon"
    elif al_equal(a, "--daemon-start"):
        return "daemon-start"
    elif al_equal(a, "--daemon-stop"):
        return "daemon-stop"
    elif al_equal(a, "--daemon-status"):
        return "daemon-status"
    elif al_equal(a, "--fast"):
        return "fast"
    elif al_equal(a, "--verify"):
        return "verify"
    elif al_equal(a, "--verify-native"):
        return "verify-native"
    elif (al_equal(a, "--expand-macros") or al_equal(a, "--macroexpand")):
        return "expand-macros"
    elif al_equal(a, "--emit-air"):
        return "emit-air"
    elif al_equal(a, "--emit-air-l"):
        return "emit-air-l"
    elif al_equal(a, "--native"):
        return "native"
    elif al_equal(a, "--json"):
        return "json"
    elif al_equal(a, "--dry-run"):
        return "dry-run"
    elif al_equal(a, "--check-only"):
        return "check-only"
    elif al_equal(a, "--check-contracts"):
        return "check-contracts"
    elif al_equal(a, "--verify-ir"):
        return "verify-ir"
    elif al_equal(a, "--no-typecheck"):
        return "no-typecheck"
    elif al_equal(a, "--strict-types"):
        return "strict-types"
    elif al_equal(a, "--strict-c-abi"):
        return "strict-c-abi"
    elif al_equal(a, "--win64-leaf-tier2"):
        return "win64-leaf-tier2"
    elif al_equal(a, "--acr-coop"):
        return "acr-coop"
    elif al_equal(a, "--acr-rt-qos"):
        return "acr-rt-qos"
    elif al_equal(a, "--no-actor-fastpath"):
        return "no-actor-fastpath"
    elif al_equal(a, "--lib"):
        return "lib"
    elif al_equal(a, "--freestanding"):
        return "freestanding"
    elif al_equal(a, "--wasm-no-eh"):
        return "wasm-no-eh"
    elif al_equal(a, "--wasm-no-simd"):
        return "wasm-no-simd"
    elif al_equal(a, "--wasm-no-tail-call"):
        return "wasm-no-tail-call"
    elif al_equal(a, "--wasm-compact"):
        return "wasm-compact"
    elif al_equal(a, "--wasm-strip"):
        return "wasm-strip"
    elif al_equal(a, "--wasm-import-memory"):
        return "wasm-import-memory"
    elif al_equal(a, "--wasm-embedded"):
        return "wasm-embedded"
    elif al_equal(a, "--auto-xao"):
        return "auto-xao"
    elif al_equal(a, "--raw"):
        return "raw"
    elif al_equal(a, "--format-program"):
        return "format-program"
    elif al_equal(a, "--gc-stats"):
        return "gc-stats"
    elif al_equal(a, "--opt"):
        return "opt"
    elif al_equal(a, "--opt-stats"):
        return "opt-stats"
    elif al_equal(a, "--lean"):
        return "lean"
    elif al_equal(a, "--annotate"):
        return "annotate"
    elif al_equal(a, "--fmt"):
        return "fmt"
    elif al_equal(a, "--no-letstar"):
        return "no-letstar"
    elif al_equal(a, "--no-thread"):
        return "no-thread"
    elif al_equal(a, "--no-cond"):
        return "no-cond"
    elif al_equal(a, "--no-and"):
        return "no-and"
    elif al_equal(a, "--stats"):
        return "stats"
    elif al_equal(a, "--profile"):
        return "profile"
    elif (al_equal(a, "-g") or al_equal(a, "--debug-info")):
        return "debug-info"
    elif (al_equal(a, "-Werror") or al_equal(a, "--warn-error")):
        return "warn-error"
    elif al_equal(a, "--alien-s"):
        return "alien-s"
    elif al_equal(a, "--allow-priv-isa"):
        return "allow-priv-isa"
    elif al_equal(a, "--allow-fp-simd"):
        return "allow-fp-simd"
    elif al_equal(a, "--standalone-leaves"):
        return "standalone-leaves"
    elif al_equal(a, "--emit-prelude"):
        return "emit-prelude"
    elif al_equal(a, "--import-prelude"):
        return "import-prelude"
    elif al_equal(a, "--model-unchecked-as-checked"):
        return "model-unchecked-as-checked"
    elif al_equal(a, "--check"):
        return "check"
    elif al_equal(a, "--verify-lean"):
        return "verify-lean"
    else:
        return None

# Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag.
# local
def xac_str_flag_key(a: str) -> Any:
    if al_equal(a, "--file"):
        return "file"
    elif al_equal(a, "--aln-manifest"):
        return "manifest"
    elif al_equal(a, "--jit-aln"):
        return "jit-aln"
    elif al_equal(a, "--daemon-input"):
        return "daemon-input"
    elif al_equal(a, "--daemon-dir"):
        return "daemon-dir"
    elif al_equal(a, "--eval-fast"):
        return "eval-fast"
    elif al_equal(a, "--verify-bin"):
        return "verify-bin"
    elif al_equal(a, "--trace"):
        return "trace"
    elif (al_equal(a, "--bin") or al_equal(a, "--out-elf")):
        return "bin"
    elif al_equal(a, "--out-obj"):
        return "out-obj"
    elif al_equal(a, "--emit-header"):
        return "emit-header"
    elif al_equal(a, "--emit-modulemap"):
        return "emit-modulemap"
    elif al_equal(a, "--link-exe"):
        return "link-exe"
    elif al_equal(a, "--link-shared"):
        return "link-shared"
    elif al_equal(a, "--link-staticlib"):
        return "link-staticlib"
    elif al_equal(a, "--soname"):
        return "soname"
    elif (al_equal(a, "--native-compiler") or al_equal(a, "--compiler")):
        return "compiler"
    elif al_equal(a, "--xao-cache"):
        return "xao-cache"
    elif al_equal(a, "--lib-dir"):
        return "lib-dir"
    elif al_equal(a, "--xao-linker"):
        return "xao-linker"
    elif (al_equal(a, "--run") or al_equal(a, "--call")):
        return "run"
    elif al_equal(a, "--args"):
        return "args"
    elif al_equal(a, "--file-arg"):
        return "file-arg"
    elif al_equal(a, "--aln-file-arg"):
        return "aln-file-arg"
    elif al_equal(a, "--opt-laws"):
        return "opt-laws"
    elif al_equal(a, "--opt-bin"):
        return "opt-bin"
    elif (al_equal(a, "--lean-module") or al_equal(a, "--module")):
        return "lean-module"
    elif al_equal(a, "--lean-bin"):
        return "lean-bin"
    elif al_equal(a, "--render-bin"):
        return "render-bin"
    elif al_equal(a, "--fmt-bin"):
        return "fmt-bin"
    elif al_equal(a, "--out-bin"):
        return "out-bin"
    elif al_equal(a, "--emit-symmap"):
        return "emit-symmap"
    elif al_equal(a, "--emit-mir"):
        return "emit-mir"
    elif al_equal(a, "--base-addr"):
        return "base-addr"
    elif al_equal(a, "--phys-addr"):
        return "phys-addr"
    elif al_equal(a, "--entry"):
        return "entry"
    elif al_equal(a, "--section"):
        return "section"
    elif al_equal(a, "--sym-prefix"):
        return "sym-prefix"
    elif al_equal(a, "--leaf-align"):
        return "leaf-align"
    elif al_equal(a, "--trap-mode"):
        return "trap-mode"
    elif al_equal(a, "--ir-verify-bin"):
        return "ir-verify-bin"
    elif al_equal(a, "--roots"):
        return "roots"
    elif al_equal(a, "--prelude-module"):
        return "prelude-module"
    elif al_equal(a, "--mmio-model"):
        return "mmio-model"
    elif al_equal(a, "--isa-oracle"):
        return "isa-oracle"
    elif al_equal(a, "--lean-exe"):
        return "lean-exe"
    else:
        return None

# Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536.
def xac_take_wasm_pages(flag: str, rest: XacStrList, opts: XacOpts, key: str) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag + " (expected integer 1..65536)"))
    else:
        raw = head(rest)
        n = xac_parse_uint(raw)
        if ((not (n is None)) and (n >= 1) and (n <= 65536)):
            return xac_parse_args_loop(tail(rest), map_put(opts, key, str(n)))
        else:
            return cons(None, (flag + " expects a page count from 1 to 65536, got: " + raw))

# Consume and validate --wasm-stack-size as a KiB integer in 128..16384.
def xac_take_wasm_stack(flag: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(None, ("missing value for " + flag + " (expected integer KiB 128..16384)"))
    else:
        raw = head(rest)
        n = xac_parse_uint(raw)
        if ((not (n is None)) and (n >= 128) and (n <= 16384)):
            return xac_parse_args_loop(tail(rest), map_put(opts, "wasm-stack-size", str(n)))
        else:
            return cons(None, (flag + " expects a KiB stack size from 128 to 16384, got: " + raw))

# Map one --warn category token to its bitmask (0 on unknown).
# local
def xac_warn_cat_bit(val: str) -> int:
    if al_equal(val, "unused"):
        return 1
    elif al_equal(val, "shadow"):
        return 2
    elif al_equal(val, "unreachable"):
        return 4
    elif al_equal(val, "non-exhaustive"):
        return 8
    elif al_equal(val, "implicit-any"):
        return 16
    elif al_equal(val, "all"):
        return 15
    else:
        return 0

# Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`.
# local
def xac_warn_parse_list(val: str, i: int, n: int, cur: int) -> XacResult[Any]:
    cm = string_find(val, ",", i)
    end = (n if (cm < 0) else cm)
    tok = al_sub(val, i, end)
    bit = xac_warn_cat_bit(tok)
    if al_num_eq(bit, 0):
        return cons(
            None,
            ("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): " + tok)
        )
    elif (cm < 0):
        return cons(True, (cur | bit))
    else:
        return xac_warn_parse_list(val, al_wrap((cm + 1)), n, (cur | bit))

# Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset.
# local
def xac_set_warn(val: str, rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    cur = al_map_get_or(opts, "warn-mask", 0)
    r = xac_warn_parse_list(val, 0, al_len(val), cur)
    if al_truthy(head(r)):
        return xac_parse_args_loop(rest, map_put(opts, "warn-mask", tail(r)))
    else:
        return r

# Consume the argument following --warn and merge it into the options warn-mask bitset.
# local
def xac_take_warn(rest: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (rest is None):
        return cons(
            None,
            "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)"
        )
    else:
        return xac_set_warn(head(rest), tail(rest), opts)

# Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag.
# local
def xac_uint_flag_key(a: str) -> Any:
    if al_equal(a, "--timeout-ms"):
        return "timeout-ms"
    elif al_equal(a, "--max-bytes"):
        return "max-bytes"
    elif al_equal(a, "--max-steps"):
        return "max-steps"
    elif al_equal(a, "--workers"):
        return "workers"
    elif al_equal(a, "--bench"):
        return "bench"
    else:
        return None

# Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args.
def xac_parse_args_loop(args: XacStrList, opts: XacOpts) -> XacResult[Any]:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        bk = xac_bool_flag_key(a)
        sk = (xac_str_flag_key(a) if (bk is None) else None)
        uk = (xac_uint_flag_key(a) if ((bk is None) and (sk is None)) else None)
        if (not (bk is None)):
            return xac_parse_args_loop(rest, map_put(opts, bk, True))
        elif (not (sk is None)):
            return xac_take_str(a, rest, opts, sk)
        elif (not (uk is None)):
            return xac_take_uint(a, rest, opts, uk)
        elif al_equal(a, "--assemble"):
            return xac_take_assemble(rest, opts)
        elif al_equal(a, "--mod-cache"):
            return xac_take_mod_cache(rest, opts)
        elif al_equal(a, "--setup-git-diff"):
            return xac_take_git_diff(rest, opts)
        elif al_equal(a, "--caps"):
            return xac_take_caps(rest, opts)
        elif al_equal(a, "--acr"):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "acr", True), "runtime-set", True))
        elif al_equal(a, "--runtime"):
            return xac_take_runtime(rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--runtime=")):
            return xac_set_runtime(al_sub(a, 10, al_len(a)), rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--fp-contract=")):
            return xac_set_fp_contract(al_sub(a, 14, al_len(a)), rest, opts)
        elif al_equal(a, "--diag-format"):
            return xac_take_diag_format(rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--diag-format=")):
            return xac_set_diag_format(al_sub(a, 14, al_len(a)), rest, opts)
        elif al_equal(a, "--warn"):
            return xac_take_warn(rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--warn=")):
            return xac_set_warn(al_sub(a, 7, al_len(a)), rest, opts)
        elif al_equal(a, "--acr-workers"):
            return xac_take_acr_workers(rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--acr-workers=")):
            return xac_set_acr_workers(al_sub(a, 14, al_len(a)), rest, opts)
        elif al_equal(a, "--target"):
            return xac_take_target(rest, opts)
        elif al_equal(a, "--wasm-min-pages"):
            return xac_take_wasm_pages(a, rest, opts, "wasm-min-pages")
        elif al_equal(a, "--wasm-max-pages"):
            return xac_take_wasm_pages(a, rest, opts, "wasm-max-pages")
        elif al_equal(a, "--wasm-stack-size"):
            return xac_take_wasm_stack(a, rest, opts)
        elif al_equal(a, "--a64-lse"):
            return xac_parse_args_loop(rest, map_put(opts, "a64-lse", "on"))
        elif al_equal(a, "--no-a64-lse"):
            return xac_parse_args_loop(rest, map_put(opts, "a64-lse", "off"))
        elif al_equal(a, "--a64-dotprod"):
            return xac_parse_args_loop(rest, map_put(opts, "a64-dotprod", "on"))
        elif al_equal(a, "--no-a64-dotprod"):
            return xac_parse_args_loop(rest, map_put(opts, "a64-dotprod", "off"))
        elif al_equal(a, "--lib-prefix"):
            return xac_take_lib_prefix(rest, opts)
        elif al_equal(a, "--lib-tc"):
            return xac_take_lib_tc(rest, opts)
        elif al_truthy(xac_starts_with_p(a, "--lib-tc=")):
            return xac_set_lib_tc(al_sub(a, 9, al_len(a)), rest, opts)
        elif al_equal(a, "--android-api"):
            return xac_take_android_api(rest, opts)
        elif al_equal(a, "--minos"):
            return xac_take_apple_ver(a, rest, opts, "minos")
        elif al_equal(a, "--sdk-version"):
            return xac_take_apple_ver(a, rest, opts, "sdk-version")
        elif al_equal(a, "--link-lib"):
            return xac_take_link_arg(a, rest, opts, "link-libs-rev")
        elif al_equal(a, "--link-dir"):
            return xac_take_link_arg(a, rest, opts, "link-dirs-rev")
        elif al_equal(a, "--debug-prefix-map"):
            return xac_take_link_arg(a, rest, opts, "debug-prefix-map-rev")
        elif al_equal(a, "--quoted-def"):
            return xac_take_rep_str(a, rest, opts, "quoted-defs-rev")
        elif al_equal(a, "--source"):
            return xac_take_rep_str(a, rest, opts, "sources-rev")
        elif al_equal(a, "--gc-size"):
            return xac_take_gc_size(a, rest, opts)
        elif al_equal(a, "--gc-max-heap"):
            return xac_take_gc_bytes(a, rest, opts, "gc-max-heap")
        elif (al_equal(a, "--lean-out") or al_equal(a, "--out") or al_equal(a, "--render-out")):
            prev = opts.get("lean-out-flag")
            flg = (prev if ((not (prev is None)) and (not al_equal(prev, "--out"))) else a)
            return xac_take_str(a, rest, map_put(opts, "lean-out-flag", flg), "lean-out")
        elif al_equal(a, "--render"):
            return xac_take_render(rest, opts)
        elif (al_equal(a, "--fmt-in-place") or al_equal(a, "-i")):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "fmt", True), "fmt-in-place", True))
        elif al_equal(a, "--fmt-check"):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "fmt", True), "fmt-check", True))
        elif al_equal(a, "--shake"):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "shake", True), "no-shake", None))
        elif al_equal(a, "--no-shake"):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "shake", None), "no-shake", True))
        elif (al_equal(a, "-O0") or al_equal(a, "--O0")):
            return xac_parse_args_loop(rest, map_put(map_put(map_put(map_put(opts, "o0", True), "o2", None), "opt-size", None), "o1-set", None))
        elif (al_equal(a, "-O1") or al_equal(a, "--O1")):
            return xac_parse_args_loop(rest, map_put(map_put(map_put(map_put(opts, "o0", None), "o2", None), "opt-size", None), "o1-set", True))
        elif (al_equal(a, "-O2") or al_equal(a, "--O2")):
            return xac_parse_args_loop(rest, map_put(map_put(map_put(opts, "o0", None), "o2", True), "opt-size", None))
        elif (al_equal(a, "-Os") or al_equal(a, "--Os")):
            return xac_parse_args_loop(rest, map_put(map_put(map_put(opts, "o0", None), "o2", True), "opt-size", True))
        elif al_equal(a, "--profile-json"):
            return xac_parse_args_loop(rest, map_put(map_put(opts, "profile", True), "profile-json", True))
        elif al_equal(a, "--"):
            if (rest is None):
                return cons(True, opts)
            else:
                return cons(
                    None,
                    ("arguments after -- are not supported (they would be silently ignored): " + head(rest) + " (use --args for function arguments)")
                )
        else:
            return cons(None, ("unknown argument: " + a))

# Return true when a numeric option string parses to a strictly positive integer.
def xac_pos_uint_str(s: Any) -> bool:
    if (s is None):
        return None
    else:
        v = xac_parse_uint(s)
        return (al_bool((not (v is None))) and al_bool((v > 0)))

# Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil.
def xac_push_opt_kv(rev: XacStrList, flag: str, val: Any) -> XacStrList:
    if (val is None):
        return rev
    else:
        return cons(val, cons(flag, rev))

# Prepend a boolean flag onto a reversed argv accumulator when enabled.
def xac_push_opt_flag(rev: XacStrList, flag: str, on: Any) -> XacStrList:
    if (on is None):
        return rev
    else:
        return cons(flag, rev)

# Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command.
def xac_append_run_flags(base_cmd: XacStrList, opts: XacOpts) -> XacStrList:
    r0 = reverse(base_cmd)
    r1 = xac_push_opt_kv(r0, "--args", opts.get("args"))
    r2 = xac_push_opt_kv(r1, "--file-arg", opts.get("file-arg"))
    r3 = xac_push_opt_kv(r2, "--aln-file-arg", opts.get("aln-file-arg"))
    r4 = xac_push_opt_flag(r3, "--raw", opts.get("raw"))
    r5 = xac_push_opt_flag(r4, "--format-program", opts.get("format-program"))
    bench_s = opts.get("bench")
    r6 = (xac_push_opt_kv(r5, "--bench", bench_s) if al_truthy(xac_pos_uint_str(bench_s)) else r5)
    r7 = xac_push_opt_flag(r6, "--gc-stats", opts.get("gc-stats"))
    gcsz_s = opts.get("gc-size")
    r8 = (xac_push_opt_kv(r7, "--gc-size", gcsz_s) if al_truthy(xac_pos_uint_str(gcsz_s)) else r7)
    r9 = (xac_push_opt_flag(r8, "--profile-json", True) if al_truthy(opts.get("profile-json")) else (xac_push_opt_flag(r8, "--profile", True) if al_truthy(opts.get("profile")) else r8))
    return reverse(r9)

# True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords).
# local
def xac_warn_ignored_p(s: str) -> bool:
    return (
        al_bool(al_num_eq(al_len(s), 0)) or
        (
            al_bool(al_num_eq(al_at(s, 0), 95)) or
            (al_equal(s, "&rest") or (al_equal(s, "->") or (al_equal(s, "t") or al_equal(s, "nil"))))
        )
    )

# Lowercased symbol string for non-nil symbols, or "" for all other values.
# local
def xac_warn_sym_str(x: Any) -> str:
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return ""

# Lowercased head symbol name of a pair form, or "".
# local
def xac_warn_head(f: Any) -> str:
    if pairp(f):
        return xac_warn_sym_str(head(f))
    else:
        return ""

# Extract lowercased definition name from `foo` or `(foo a !e)`.
# local
def xac_warn_def_name(hdr: Any) -> str:
    if (symbolp(hdr) and (not (hdr is None))):
        return string_downcase(str(hdr))
    elif pairp(hdr):
        return xac_warn_sym_str(head(hdr))
    else:
        return ""

# Extract binder symbol name from `x` or `(x T)`.
# local
def xac_warn_binder_name(b: Any) -> str:
    if (symbolp(b) and (not (b is None))):
        return string_downcase(str(b))
    elif pairp(b):
        return xac_warn_sym_str(head(b))
    else:
        return ""

# Add parameter names from a parameter list into `env`.
# local
def xac_warn_bind_params(ps: Any, env: XacStrSet) -> XacStrSet:
    if (not pairp(ps)):
        return env
    else:
        nm = xac_warn_binder_name(head(ps))
        return xac_warn_bind_params(tail(ps), (env if (al_equal(nm, "") or al_equal(nm, "&rest")) else map_put(env, nm, True)))

# True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`).
# local
def xac_warn_eff_list_loop(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        s = xac_warn_sym_str(head(xs))
        if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
            return xac_warn_eff_list_loop(tail(xs))
        else:
            return None

# True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`.
# local
def xac_warn_eff_list_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    else:
        return xac_warn_eff_list_loop(xs)

# Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression.
# local
def xac_warn_skip_ret(body: Any) -> Any:
    if (pairp(body) and al_equal(xac_warn_sym_str(head(body)), "->") and pairp(tail(body))):
        return tail(tail(body))
    else:
        return body

# Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body.
# local
def xac_warn_skip_ret_eff(body: Any) -> Any:
    b1 = (
        tail(tail(body))
        if (pairp(body) and al_equal(xac_warn_sym_str(head(body)), "->") and pairp(tail(body)))
        else body
    )
    h = (head(b1) if pairp(b1) else None)
    hs = xac_warn_sym_str(h)
    is_eff = (True if ((al_len(hs) > 1) and al_num_eq(al_at(hs, 0), 33)) else xac_warn_eff_list_p(h))
    if (al_truthy(is_eff) and pairp(tail(b1))):
        return tail(b1)
    else:
        return b1

# Push all elements of a list onto worklist `stk`.
# local
def xac_warn_push_list(xs: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xac_warn_push_list(tail(xs), cons(head(xs), stk))

# Push all elements of vector `v` from `i` to `n` onto worklist `stk`.
# local
def xac_warn_push_vec(v: list[Any], i: int, n: int, stk: list[Any]) -> list[Any]:
    if (i >= n):
        return stk
    else:
        return xac_warn_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))

# Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
# Index of the last `/` byte in `s`, or -1 when absent.
# local
def xac_warn_last_slash(s: str, i: int, n: int, last: int) -> int:
    if (i >= n):
        return last
    else:
        return xac_warn_last_slash(s, al_wrap((i + 1)), n, (i if al_num_eq(al_at(s, i), 47) else last))

# Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers.
# local
def xac_warn_collect_syms_stk(stk: list[Any], acc: XacStrSet) -> XacStrSet:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rest = tail(stk)
        if (symbolp(x) and (not (x is None))):
            s = string_downcase(str(x))
            sl = xac_warn_last_slash(s, 0, al_len(s), -1)
            a1 = map_put(acc, s, True)
            a2 = (map_put(a1, ("@pfx:" + al_sub(s, 0, al_wrap((sl + 1)))), True) if (sl > 0) else a1)
            return xac_warn_collect_syms_stk(rest, a2)
        elif pairp(x):
            return xac_warn_collect_syms_stk(cons(head(x), cons(tail(x), rest)), acc)
        elif vecp(x):
            return xac_warn_collect_syms_stk(xac_warn_push_vec(x, 0, al_len(x), rest), acc)
        else:
            return xac_warn_collect_syms_stk(rest, acc)

# Increment counts in `cnts` for every key in `ks`.
# local
def xac_warn_bump_counts(ks: XacStrList, cnts: XacStrIntMap) -> XacStrIntMap:
    if (ks is None):
        return cnts
    else:
        k = head(ks)
        return xac_warn_bump_counts(tail(ks), map_put(cnts, k, al_wrap((al_map_get_or(cnts, k, 0) + 1))))

# Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols.
# local
def xac_warn_flatten_top(forms: Any, acc: list[Any], exps: XacStrSet) -> tuple[list[Any], XacStrSet]:
    if (not pairp(forms)):
        return cons(reverse(acc), exps)
    else:
        f = head(forms)
        h = xac_warn_head(f)
        if (al_equal(h, "module") and pairp(tail(f)) and pairp(tail(tail(f)))):
            return xac_warn_flatten_top(append(tail(tail(f)), tail(forms)), acc, exps)
        elif al_equal(h, "export"):
            return xac_warn_flatten_top(tail(forms), cons(f, acc), xac_warn_collect_syms_stk(tail(f), exps))
        else:
            return xac_warn_flatten_top(tail(forms), cons(f, acc), exps)

# Build per-form symbol presence counts across all non-import top-level forms so imports never self-count.
# local
def xac_warn_count_forms(forms: list[Any], cnts: XacStrIntMap) -> XacStrIntMap:
    if (forms is None):
        return cnts
    elif al_equal(xac_warn_head(head(forms)), "import"):
        return xac_warn_count_forms(tail(forms), cnts)
    else:
        fset = xac_warn_collect_syms_stk([head(forms)], {})
        return xac_warn_count_forms(tail(forms), xac_warn_bump_counts(map_keys(fset), cnts))

# True when any symbol in `:only` list `xs` appears in at least one non-import top-level form.
# local
def xac_warn_any_only_used_p(xs: Any, cnts: XacStrIntMap) -> bool:
    if (not pairp(xs)):
        return None
    else:
        nm = xac_warn_sym_str(head(xs))
        if ((al_len(nm) > 0) and (al_map_get_or(cnts, nm, 0) > 0)):
            return True
        else:
            return xac_warn_any_only_used_p(tail(xs), cnts)

# Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil.
# local
def xac_warn_check_import(f: Any, cnts: XacStrIntMap, exps: XacStrSet) -> Any:
    if (not (pairp(tail(f)) and pairp(tail(tail(f))))):
        return None
    else:
        mod_nm = xac_warn_sym_str(nth(1, f))
        kw = xac_warn_sym_str(nth(2, f))
        arg = (nth(3, f) if pairp(tail(tail(tail(f)))) else None)
        if al_equal(kw, ":as"):
            al = xac_warn_sym_str(arg)
            if ((not al_truthy(xac_warn_ignored_p(al))) and
                al_num_eq(al_map_get_or(cnts, ("@pfx:" + al + "/"), 0), 0) and
                (not (al in exps))):
                return ["unused", mod_nm, ("unused import '" + mod_nm + "' (alias '" + al + "')"), "", sym("import")]
            else:
                return None
        elif (al_equal(kw, ":only") and pairp(arg)):
            if ((not al_truthy(xac_warn_any_only_used_p(arg, cnts))) and
                al_num_eq(al_map_get_or(cnts, ("@pfx:" + mod_nm + "/"), 0), 0)):
                return ["unused", mod_nm, ("unused import '" + mod_nm + "'"), "", sym("import")]
            else:
                return None
        else:
            return None

# Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items.
# local
def xac_warn_top_unused(forms: list[Any], cnts: XacStrIntMap, exps: XacStrSet, acc: list[list[Any]]) -> list[list[Any]]:
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        h = xac_warn_head(f)
        if ((al_equal(h, "def-") or al_equal(h, "defun-local")) and pairp(tail(f))):
            nm = xac_warn_def_name(nth(1, f))
            if ((not al_truthy(xac_warn_ignored_p(nm))) and
                (not al_equal(nm, "main")) and
                (not al_equal(nm, "xa-cli-main")) and
                (not (nm in exps)) and
                (al_map_get_or(cnts, nm, 0) <= 1)):
                return xac_warn_top_unused(tail(forms), cnts, exps, cons(["unused", nm, ("unused private function '" + nm + "'"), "", sym("def")], acc))
            else:
                return xac_warn_top_unused(tail(forms), cnts, exps, acc)
        elif al_equal(h, "import"):
            w = xac_warn_check_import(f, cnts, exps)
            return xac_warn_top_unused(tail(forms), cnts, exps, (cons(w, acc) if al_truthy(w) else acc))
        else:
            return xac_warn_top_unused(tail(forms), cnts, exps, acc)

# Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`.
# local
def xac_warn_add_data_ctors(cs: Any, acc: XacStrSet) -> XacStrSet:
    if (not pairp(cs)):
        return acc
    else:
        c = head(cs)
        return xac_warn_add_data_ctors(tail(cs), (map_put(acc, string_downcase(str(c)), True) if (symbolp(c) and (not (c is None))) else acc))

# Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set.
# local
def xac_warn_collect_ctors(forms: list[Any], acc: XacStrSet) -> XacStrSet:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        h = xac_warn_head(f)
        if (al_equal(h, "data") and pairp(tail(f)) and pairp(tail(tail(f)))):
            return xac_warn_collect_ctors(tail(forms), xac_warn_add_data_ctors(tail(tail(f)), acc))
        else:
            return xac_warn_collect_ctors(tail(forms), acc)

# True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor).
# local
def xac_warn_pat_var_p(p: Any, ctors: XacStrSet) -> bool:
    if (not (symbolp(p) and (not (p is None)))):
        return None
    else:
        raw = str(p)
        if al_num_eq(al_len(raw), 0):
            return None
        else:
            c0 = al_at(raw, 0)
            low = string_downcase(raw)
            return (
                al_bool((not al_num_eq(c0, 58))) and
                (
                    al_bool((string_find(raw, "/", 0) < 0)) and
                    (
                        al_bool((not (low in ctors))) and
                        (
                            al_bool((not al_equal(low, "_"))) and
                            (
                                al_bool((not al_equal(low, "t"))) and
                                (
                                    al_bool((not al_equal(low, "nil"))) and
                                    (al_bool((not al_equal(low, "else"))) and al_bool((not al_equal(low, "&rest"))))
                                )
                            )
                        )
                    )
                )
            )

# Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions.
# local
def xac_warn_bind_rec_fields(fs: Any, stk: list[Any], env: XacStrSet) -> tuple[list[Any], XacStrSet]:
    if (not pairp(fs)):
        return cons(stk, env)
    else:
        f = head(fs)
        if (not pairp(f)):
            return xac_warn_bind_rec_fields(tail(fs), stk, env)
        else:
            ks = xac_warn_sym_str(head(f))
            r = tail(f)
            if (r is None):
                e1 = (
                    map_put(env, al_sub(ks, 1, al_len(ks)), True)
                    if ((al_len(ks) > 1) and al_num_eq(al_at(ks, 0), 58))
                    else env
                )
                return xac_warn_bind_rec_fields(tail(fs), stk, e1)
            elif (al_equal(xac_warn_sym_str(head(r)), ":opt") and pairp(tail(r))):
                return xac_warn_bind_rec_fields(tail(fs), cons(nth(1, r), stk), env)
            else:
                return xac_warn_bind_rec_fields(tail(fs), cons(head(r), stk), env)

# Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs.
# local
def xac_warn_rec_dflts(fs: Any, stk: list[Any], acc: list[Any]) -> tuple[list[Any], list[Any]]:
    if (not pairp(fs)):
        return cons(stk, acc)
    else:
        f = head(fs)
        if (pairp(f) and pairp(tail(f))):
            r = tail(f)
            if (al_equal(xac_warn_sym_str(head(r)), ":opt") and pairp(tail(r))):
                acc1 = (cons(nth(2, r), acc) if pairp(tail(tail(r))) else acc)
                return xac_warn_rec_dflts(tail(fs), cons(nth(1, r), stk), acc1)
            else:
                return xac_warn_rec_dflts(tail(fs), cons(head(r), stk), acc)
        else:
            return xac_warn_rec_dflts(tail(fs), stk, acc)

# Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them.
# local
def xac_warn_collect_pat_dflts(stk: list[Any], acc: list[Any]) -> list[Any]:
    if (stk is None):
        return acc
    else:
        p = head(stk)
        rest = tail(stk)
        if (not pairp(p)):
            return xac_warn_collect_pat_dflts(rest, acc)
        else:
            h = xac_warn_sym_str(head(p))
            if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
                return xac_warn_collect_pat_dflts(rest, acc)
            elif al_equal(h, ":"):
                return xac_warn_collect_pat_dflts((cons(nth(1, p), rest) if pairp(tail(p)) else rest), acc)
            elif al_equal(h, "record"):
                r = xac_warn_rec_dflts(tail(p), rest, acc)
                return xac_warn_collect_pat_dflts(head(r), tail(r))
            else:
                return xac_warn_collect_pat_dflts(xac_warn_push_list(tail(p), rest), acc)

# Bind pattern variables from a `match` pattern into `env`.
# local
def xac_warn_bind_pat_stk(stk: list[Any], ctors: XacStrSet, env: XacStrSet) -> XacStrSet:
    if (stk is None):
        return env
    else:
        p = head(stk)
        rest = tail(stk)
        if al_truthy(xac_warn_pat_var_p(p, ctors)):
            return xac_warn_bind_pat_stk(rest, ctors, map_put(env, string_downcase(str(p)), True))
        elif pairp(p):
            h = xac_warn_sym_str(head(p))
            if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
                return xac_warn_bind_pat_stk(rest, ctors, env)
            elif al_equal(h, ":"):
                return xac_warn_bind_pat_stk((cons(nth(1, p), rest) if pairp(tail(p)) else rest), ctors, env)
            elif al_equal(h, "record"):
                r = xac_warn_bind_rec_fields(tail(p), rest, env)
                return xac_warn_bind_pat_stk(head(r), ctors, tail(r))
            else:
                return xac_warn_bind_pat_stk(xac_warn_push_list(tail(p), rest), ctors, env)
        else:
            return xac_warn_bind_pat_stk(rest, ctors, env)

# True when `target` is bound by any pair in `bnds` (let binding list).
# local
def xac_warn_bnds_bind_p(bnds: Any, target: str) -> bool:
    if (not pairp(bnds)):
        return None
    else:
        b = head(bnds)
        if (pairp(b) and al_equal(xac_warn_binder_name(head(b)), target)):
            return True
        else:
            return xac_warn_bnds_bind_p(tail(bnds), target)

# Push binding init expressions of `let` onto `stk` with `qq=0`.
# local
def xac_warn_push_let_inits(bnds: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(bnds)):
        return stk
    else:
        b = head(bnds)
        return xac_warn_push_let_inits(tail(bnds), (cons(cons(nth(1, b), 0), stk) if (pairp(b) and pairp(tail(b))) else stk))

# Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed.
# local
def xac_warn_push_letstar_free(bnds: Any, body: Any, target: str, stk: list[Any]) -> list[Any]:
    if (not pairp(bnds)):
        return xac_warn_push_qlist(body, 0, stk)
    else:
        b = head(bnds)
        s1 = (cons(cons(nth(1, b), 0), stk) if (pairp(b) and pairp(tail(b))) else stk)
        if (pairp(b) and al_equal(xac_warn_binder_name(head(b)), target)):
            return s1
        else:
            return xac_warn_push_letstar_free(tail(bnds), body, target, s1)

# Push list elements paired with quasiquote depth `qq` onto `stk`.
# local
def xac_warn_push_qlist(xs: Any, qq: int, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xac_warn_push_qlist(tail(xs), qq, cons(cons(head(xs), qq), stk))

# Push `case` clause body expressions onto `stk`, skipping quoted key datums.
# local
def xac_warn_push_case_free(cls: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        return xac_warn_push_case_free(tail(cls), (xac_warn_push_qlist(tail(cl), 0, stk) if (pairp(cl) and pairp(tail(cl))) else stk))

# Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`.
# local
def xac_warn_push_match_free(cls: Any, target: str, ctors: XacStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            dflts = xac_warn_collect_pat_dflts([head(cl)], None)
            s1 = xac_warn_push_qlist(dflts, 0, stk)
            s2 = (
                xac_warn_push_qlist(tail(cl), 0, s1)
                if (not (target in xac_warn_bind_pat_stk([head(cl)], ctors, {})))
                else s1
            )
            return xac_warn_push_match_free(tail(cls), target, ctors, s2)
        else:
            return xac_warn_push_match_free(tail(cls), target, ctors, stk)

# Collect all locally defined `defmacro` names in `forms` into a lowercase name set.
# local
def xac_warn_collect_local_macros(forms: list[Any], acc: XacStrSet) -> XacStrSet:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        h = xac_warn_head(f)
        if (al_equal(h, "defmacro") and pairp(tail(f))):
            nm = xac_warn_def_name(nth(1, f))
            return xac_warn_collect_local_macros(tail(forms), (acc if al_equal(nm, "") else map_put(acc, nm, True)))
        else:
            return xac_warn_collect_local_macros(tail(forms), acc)

# Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it).
# local
def xac_warn_free_stk(target: str, ctx: tuple[XacStrSet, XacStrSet], stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        it = head(stk)
        ex = head(it)
        qq = tail(it)
        rest = tail(stk)
        if (symbolp(ex) and (not (ex is None))):
            if (al_num_eq(qq, 0) and al_equal(string_downcase(str(ex)), target)):
                return True
            else:
                return xac_warn_free_stk(target, ctx, rest)
        elif (not pairp(ex)):
            return xac_warn_free_stk(target, ctx, rest)
        else:
            h = xac_warn_sym_str(head(ex))
            args = tail(ex)
            if (al_num_eq(qq, 0) and al_equal(h, "quote")):
                return xac_warn_free_stk(target, ctx, rest)
            elif al_equal(h, "quasiquote"):
                return xac_warn_free_stk(target, ctx, xac_warn_push_qlist(args, al_wrap((qq + 1)), rest))
            elif (al_equal(h, "unquote") or al_equal(h, "unquote-splicing")):
                if (qq > 0):
                    return xac_warn_free_stk(target, ctx, xac_warn_push_qlist(args, al_wrap((qq - 1)), rest))
                else:
                    return xac_warn_free_stk(target, ctx, rest)
            elif (qq > 0):
                return xac_warn_free_stk(target, ctx, cons(cons(head(ex), qq), cons(cons(tail(ex), qq), rest)))
            elif (h in ctx[0]):
                return True
            elif ((al_equal(h, "let") or al_equal(h, "par-let")) and pairp(args)):
                named = (
                    al_equal(h, "let") and
                    (symbolp(head(args)) and (al_bool((not (head(args) is None))) and pairp(tail(args))))
                )
                lname = (xac_warn_sym_str(head(args)) if al_truthy(named) else "")
                bnds = (nth(1, args) if al_truthy(named) else head(args))
                body = (tail(tail(args)) if al_truthy(named) else tail(args))
                s1 = xac_warn_push_let_inits(bnds, rest)
                s2 = (
                    s1
                    if (al_equal(lname, target) or al_truthy(xac_warn_bnds_bind_p(bnds, target)))
                    else xac_warn_push_qlist(body, 0, s1)
                )
                return xac_warn_free_stk(target, ctx, s2)
            elif (al_equal(h, "let*") and pairp(args)):
                return xac_warn_free_stk(target, ctx, xac_warn_push_letstar_free(head(args), tail(args), target, rest))
            elif (al_equal(h, "lambda") and pairp(args)):
                if (target in xac_warn_bind_params(head(args), {})):
                    return xac_warn_free_stk(target, ctx, rest)
                else:
                    return xac_warn_free_stk(target, ctx, xac_warn_push_qlist(xac_warn_skip_ret(tail(args)), 0, rest))
            elif ((al_equal(h, "bind") or al_equal(h, "mv-let")) and pairp(args) and pairp(tail(args))):
                s1 = cons(cons(nth(1, args), 0), rest)
                s2 = (
                    s1
                    if (target in xac_warn_bind_params(head(args), {}))
                    else xac_warn_push_qlist(tail(tail(args)), 0, s1)
                )
                return xac_warn_free_stk(target, ctx, s2)
            elif (al_equal(h, "case") and pairp(args)):
                return xac_warn_free_stk(target, ctx, cons(cons(head(args), 0), xac_warn_push_case_free(tail(args), rest)))
            elif ((al_equal(h, "match") or al_equal(h, "recv-match-timeout")) and pairp(args)):
                return xac_warn_free_stk(target, ctx, cons(cons(head(args), 0), xac_warn_push_match_free(tail(args), target, ctx[1], rest)))
            elif al_equal(h, "recv-match"):
                return xac_warn_free_stk(target, ctx, xac_warn_push_match_free(args, target, ctx[1], rest))
            else:
                return xac_warn_free_stk(target, ctx, xac_warn_push_qlist(ex, 0, rest))

# Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`.
# local
def xac_warn_push_frames(xs: Any, env: XacStrSet, qq: int, lenv: XacStrSet, stk: list[list[Any]]) -> list[list[Any]]:
    if (not pairp(xs)):
        return stk
    else:
        return xac_warn_push_frames(tail(xs), env, qq, lenv, cons([head(xs), env, qq, lenv], stk))

# Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`.
# local
def xac_warn_check_let(bnds: Any, body: Any, env: XacStrSet, benv: XacStrSet, lenv: XacStrSet, blenv: XacStrSet, mask: int, ctx: tuple[XacStrSet, XacStrSet], fn: str, lbl: str, stk: list[list[Any]], warns: list[list[Any]]) -> list[Any]:
    if (not pairp(bnds)):
        return [benv, xac_warn_push_frames(body, benv, 0, blenv, stk), warns]
    else:
        b = head(bnds)
        if (not (pairp(b) and pairp(tail(b)))):
            return xac_warn_check_let(tail(bnds), body, env, benv, lenv, blenv, mask, ctx, fn, lbl, stk, warns)
        else:
            nm = xac_warn_binder_name(head(b))
            ign = xac_warn_ignored_p(nm)
            stag = (sym("shadow-local") if (nm in lenv) else sym("shadow-param"))
            w1 = (
                cons(["shadow", nm, ("variable '" + nm + "' shadows outer binding"), fn, stag], warns)
                if ((not al_truthy(ign)) and (not al_num_eq((mask & 2), 0)) and (nm in env))
                else warns
            )
            w2 = (
                cons(["unused", nm, ("unused variable '" + nm + "' in " + lbl), fn, sym("unused")], w1)
                if ((not al_truthy(ign)) and
                    (not al_num_eq((mask & 1), 0)) and
                    (not al_truthy(xac_warn_free_stk(nm, ctx, xac_warn_push_qlist(body, 0, None)))))
                else w1
            )
            benv2 = (benv if al_equal(nm, "") else map_put(benv, nm, True))
            blenv2 = (blenv if al_equal(nm, "") else map_put(blenv, nm, True))
            return xac_warn_check_let(tail(bnds), body, env, benv2, lenv, blenv2, mask, ctx, fn, lbl, cons([nth(1, b), env, 0, lenv], stk), w2)

# Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`.
# local
def xac_warn_check_letstar(bnds: Any, body: Any, env: XacStrSet, lenv: XacStrSet, mask: int, ctx: tuple[XacStrSet, XacStrSet], fn: str, stk: list[list[Any]], warns: list[list[Any]]) -> list[Any]:
    if (not pairp(bnds)):
        return [xac_warn_push_frames(body, env, 0, lenv, stk), warns]
    else:
        b = head(bnds)
        if (not (pairp(b) and pairp(tail(b)))):
            return xac_warn_check_letstar(tail(bnds), body, env, lenv, mask, ctx, fn, stk, warns)
        else:
            nm = xac_warn_binder_name(head(b))
            ign = xac_warn_ignored_p(nm)
            stag = (sym("shadow-local") if (nm in lenv) else sym("shadow-param"))
            w1 = (
                cons(["shadow", nm, ("variable '" + nm + "' shadows outer binding"), fn, stag], warns)
                if ((not al_truthy(ign)) and (not al_num_eq((mask & 2), 0)) and (nm in env))
                else warns
            )
            w2 = (
                cons(["unused", nm, ("unused variable '" + nm + "' in let*"), fn, sym("unused")], w1)
                if ((not al_truthy(ign)) and
                    (not al_num_eq((mask & 1), 0)) and
                    (not al_truthy(xac_warn_free_stk(nm, ctx, xac_warn_push_letstar_free(tail(bnds), body, nm, None)))))
                else w1
            )
            env2 = (env if al_equal(nm, "") else map_put(env, nm, True))
            lenv2 = (lenv if al_equal(nm, "") else map_put(lenv, nm, True))
            return xac_warn_check_letstar(tail(bnds), body, env2, lenv2, mask, ctx, fn, cons([nth(1, b), env, 0, lenv], stk), w2)

# Push `case` clause body frames onto `stk`, skipping quoted key datums.
# local
def xac_warn_push_case_frames(cls: Any, env: XacStrSet, lenv: XacStrSet, stk: list[list[Any]]) -> list[list[Any]]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        return xac_warn_push_case_frames(tail(cls), env, lenv, (xac_warn_push_frames(tail(cl), env, 0, lenv, stk) if (pairp(cl) and pairp(tail(cl))) else stk))

# Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`.
# local
def xac_warn_push_match_frames(cls: Any, env: XacStrSet, lenv: XacStrSet, ctors: XacStrSet, stk: list[list[Any]]) -> list[list[Any]]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            dflts = xac_warn_collect_pat_dflts([head(cl)], None)
            s1 = xac_warn_push_frames(dflts, env, 0, lenv, stk)
            env2 = xac_warn_bind_pat_stk([head(cl)], ctors, env)
            lenv2 = xac_warn_bind_pat_stk([head(cl)], ctors, lenv)
            return xac_warn_push_match_frames(tail(cls), env, lenv, ctors, xac_warn_push_frames(tail(cl), env2, 0, lenv2, s1))
        else:
            return xac_warn_push_match_frames(tail(cls), env, lenv, ctors, stk)

# Explicit-stack body walker collecting unused/shadow warnings for one function.
# local
def xac_warn_walk_fn(stk: list[list[Any]], mask: int, ctx: tuple[XacStrSet, XacStrSet], fn: str, warns: list[list[Any]]) -> list[list[Any]]:
    if (stk is None):
        return warns
    else:
        fr = head(stk)
        ex = al_at(fr, 0)
        env = al_at(fr, 1)
        qq = al_at(fr, 2)
        lenv = al_at(fr, 3)
        rest = tail(stk)
        if (not pairp(ex)):
            return xac_warn_walk_fn(rest, mask, ctx, fn, warns)
        else:
            h = xac_warn_sym_str(head(ex))
            args = tail(ex)
            if (al_num_eq(qq, 0) and al_equal(h, "quote")):
                return xac_warn_walk_fn(rest, mask, ctx, fn, warns)
            elif al_equal(h, "quasiquote"):
                return xac_warn_walk_fn(xac_warn_push_frames(args, env, al_wrap((qq + 1)), lenv, rest), mask, ctx, fn, warns)
            elif (al_equal(h, "unquote") or al_equal(h, "unquote-splicing")):
                if (qq > 0):
                    return xac_warn_walk_fn(xac_warn_push_frames(args, env, al_wrap((qq - 1)), lenv, rest), mask, ctx, fn, warns)
                else:
                    return xac_warn_walk_fn(rest, mask, ctx, fn, warns)
            elif (qq > 0):
                return xac_warn_walk_fn(cons([head(ex), env, qq, lenv], cons([tail(ex), env, qq, lenv], rest)), mask, ctx, fn, warns)
            elif ((al_equal(h, "let") or al_equal(h, "par-let")) and pairp(args)):
                named = (
                    al_equal(h, "let") and
                    (symbolp(head(args)) and (al_bool((not (head(args) is None))) and pairp(tail(args))))
                )
                lname = (xac_warn_sym_str(head(args)) if al_truthy(named) else "")
                bnds = (nth(1, args) if al_truthy(named) else head(args))
                body = (tail(tail(args)) if al_truthy(named) else tail(args))
                benv0 = (env if al_equal(lname, "") else map_put(env, lname, True))
                blenv0 = (lenv if al_equal(lname, "") else map_put(lenv, lname, True))
                r = xac_warn_check_let(bnds, body, env, benv0, lenv, blenv0, mask, ctx, fn, h, rest, warns)
                return xac_warn_walk_fn(al_at(r, 1), mask, ctx, fn, al_at(r, 2))
            elif (al_equal(h, "let*") and pairp(args)):
                r = xac_warn_check_letstar(head(args), tail(args), env, lenv, mask, ctx, fn, rest, warns)
                return xac_warn_walk_fn(al_at(r, 0), mask, ctx, fn, al_at(r, 1))
            elif (al_equal(h, "lambda") and pairp(args)):
                env2 = xac_warn_bind_params(head(args), env)
                lenv2 = xac_warn_bind_params(head(args), lenv)
                return xac_warn_walk_fn(xac_warn_push_frames(xac_warn_skip_ret(tail(args)), env2, 0, lenv2, rest), mask, ctx, fn, warns)
            elif ((al_equal(h, "bind") or al_equal(h, "mv-let")) and pairp(args) and pairp(tail(args))):
                env2 = xac_warn_bind_params(head(args), env)
                lenv2 = xac_warn_bind_params(head(args), lenv)
                return xac_warn_walk_fn(cons([nth(1, args), env, 0, lenv], xac_warn_push_frames(tail(tail(args)), env2, 0, lenv2, rest)), mask, ctx, fn, warns)
            elif (al_equal(h, "case") and pairp(args)):
                return xac_warn_walk_fn(cons([head(args), env, 0, lenv], xac_warn_push_case_frames(tail(args), env, lenv, rest)), mask, ctx, fn, warns)
            elif ((al_equal(h, "match") or al_equal(h, "recv-match-timeout")) and pairp(args)):
                return xac_warn_walk_fn(cons([head(args), env, 0, lenv], xac_warn_push_match_frames(tail(args), env, lenv, ctx[1], rest)), mask, ctx, fn, warns)
            elif al_equal(h, "recv-match"):
                return xac_warn_walk_fn(xac_warn_push_match_frames(args, env, lenv, ctx[1], rest), mask, ctx, fn, warns)
            else:
                return xac_warn_walk_fn(xac_warn_push_frames(ex, env, 0, lenv, rest), mask, ctx, fn, warns)

# Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings.
# local
def xac_warn_walk_defs(forms: list[Any], mask: int, ctx: tuple[XacStrSet, XacStrSet], acc: list[list[Any]]) -> list[list[Any]]:
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        h = xac_warn_head(f)
        if ((al_equal(h, "def") or
                al_equal(h, "def-") or
                al_equal(h, "defun") or
                al_equal(h, "defun-local") or
                al_equal(h, "defmacro")) and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            fn = xac_warn_def_name(nth(1, f))
            env0 = xac_warn_bind_params(nth(2, f), {})
            body = xac_warn_skip_ret_eff(tail(tail(tail(f))))
            ws = xac_warn_walk_fn(xac_warn_push_frames(body, env0, 0, {}, None), mask, ctx, fn, acc)
            return xac_warn_walk_defs(tail(forms), mask, ctx, ws)
        elif (al_equal(h, "impl") and pairp(tail(f)) and pairp(tail(tail(f)))):
            return xac_warn_walk_defs(append(tail(tail(f)), tail(forms)), mask, ctx, acc)
        else:
            return xac_warn_walk_defs(tail(forms), mask, ctx, acc)

# True for ASCII bytes that belong to a bare Lisp symbol token.
# local
def xac_warn_sym_ch_p(c: int) -> bool:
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
                                        (
                                            al_bool((not al_num_eq(c, 44))) and
                                            (al_bool((not al_num_eq(c, 96))) and al_bool((not al_num_eq(c, 124))))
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

# Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`.
# local
def xac_warn_skip_str(s: str, i: int, n: int, ln: int, ls: int) -> list[Any]:
    if (i >= n):
        return [i, ln, ls]
    elif al_num_eq(al_at(s, i), 92):
        if ((al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 10)):
            return xac_warn_skip_str(s, al_wrap((i + 2)), n, al_wrap((ln + 1)), al_wrap((i + 2)))
        else:
            return xac_warn_skip_str(s, al_wrap((i + 2)), n, ln, ls)
    elif al_num_eq(al_at(s, i), 34):
        return [al_wrap((i + 1)), ln, ls]
    elif al_num_eq(al_at(s, i), 10):
        return xac_warn_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
    else:
        return xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)

# Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`.
# local
def xac_warn_read_pipe_sym(s: str, i: int, n: int, ln: int, ls: int, acc: XacStrList) -> list[Any]:
    if (i >= n):
        return [i, ln, ls, bytes_concat(reverse(acc))]
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 92) and (al_wrap((i + 1)) < n)):
            nc = al_at(s, al_wrap((i + 1)))
            nln = (al_wrap((ln + 1)) if al_num_eq(nc, 10) else ln)
            nls = (al_wrap((i + 2)) if al_num_eq(nc, 10) else ls)
            return xac_warn_read_pipe_sym(s, al_wrap((i + 2)), n, nln, nls, cons(bytes_byte(nc), acc))
        elif al_num_eq(c, 124):
            return [al_wrap((i + 1)), ln, ls, bytes_concat(reverse(acc))]
        elif al_num_eq(c, 10):
            return xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), cons("\n", acc))
        else:
            return xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, cons(bytes_byte(c), acc))

# Advance to the end of a bare symbol token starting at `i`.
# local
def xac_warn_sym_end(s: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xac_warn_sym_ch_p(al_at(s, i)))):
        return xac_warn_sym_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`.
# local
def xac_warn_skip_ws(s: str, i: int, n: int, ln: int, ls: int) -> list[Any]:
    if (i >= n):
        return [i, ln, ls]
    else:
        c = al_at(s, i)
        if al_num_eq(c, 10):
            return xac_warn_skip_ws(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        elif (c <= 32):
            return xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls)
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                return [n, ln, ls]
            else:
                return xac_warn_skip_ws(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
        else:
            return [i, ln, ls]

# Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil.
# local
def xac_warn_read_sym(s: str, i: int, n: int, ln: int, ls: int) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 124):
            r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
            return [
                string_downcase(al_at(r, 3)),
                i,
                ln,
                al_wrap((al_wrap((i - ls)) + 1)),
                al_at(r, 0),
                al_at(r, 1),
                al_at(r, 2)
            ]
        elif al_truthy(xac_warn_sym_ch_p(c)):
            e = xac_warn_sym_end(s, i, n)
            return [string_downcase(al_sub(s, i, e)), i, ln, al_wrap((al_wrap((i - ls)) + 1)), e, ln, ls]
        else:
            return None

# Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`.
# local
def xac_warn_skip_sexp(s: str, i: int, n: int, ln: int, ls: int, depth: int) -> list[Any]:
    if (i >= n):
        return [i, ln, ls]
    else:
        c = al_at(s, i)
        if al_num_eq(depth, 0):
            if (al_num_eq(c, 40) or al_num_eq(c, 91)):
                return xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, 1)
            elif al_num_eq(c, 34):
                return xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            elif al_num_eq(c, 124):
                r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
                return [al_at(r, 0), al_at(r, 1), al_at(r, 2)]
            elif al_truthy(xac_warn_sym_ch_p(c)):
                return [xac_warn_sym_end(s, i, n), ln, ls]
            else:
                return [al_wrap((i + 1)), ln, ls]
        elif al_num_eq(c, 10):
            return xac_warn_skip_sexp(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), depth)
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                return [n, ln, ls]
            else:
                return xac_warn_skip_sexp(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), depth)
        elif al_num_eq(c, 34):
            r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            return xac_warn_skip_sexp(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), depth)
        elif al_num_eq(c, 124):
            r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
            return xac_warn_skip_sexp(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), depth)
        elif (al_num_eq(c, 40) or al_num_eq(c, 91)):
            return xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, al_wrap((depth + 1)))
        elif (al_num_eq(c, 41) or al_num_eq(c, 93)):
            if al_num_eq(depth, 1):
                return [al_wrap((i + 1)), ln, ls]
            else:
                return xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, al_wrap((depth - 1)))
        else:
            return xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, depth)

# True when `kw` introduces a top-level or impl function/macro definition.
# local
def xac_warn_def_kw_p(kw: str) -> bool:
    return (
        al_equal(kw, "def") or
        (
            al_equal(kw, "def-") or
            (al_equal(kw, "defun") or (al_equal(kw, "defun-local") or al_equal(kw, "defmacro")))
        )
    )

# Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`.
# local
def xac_warn_match_def_at(s: str, fn: str, want_hdr: bool, i: int, n: int, ln: int, ls: int) -> Any:
    w1 = xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls)
    kw = xac_warn_read_sym(s, al_at(w1, 0), n, al_at(w1, 1), al_at(w1, 2))
    if ((kw is None) or (not al_truthy(xac_warn_def_kw_p(al_at(kw, 0))))):
        return None
    else:
        w2 = xac_warn_skip_ws(s, al_at(kw, 4), n, al_at(kw, 5), al_at(kw, 6))
        j = al_at(w2, 0)
        gen = (al_bool((j < n)) and al_bool(al_num_eq(al_at(s, j), 40)))
        w3 = (xac_warn_skip_ws(s, al_wrap((j + 1)), n, al_at(w2, 1), al_at(w2, 2)) if al_truthy(gen) else w2)
        nm = xac_warn_read_sym(s, al_at(w3, 0), n, al_at(w3, 1), al_at(w3, 2))
        if ((nm is None) or (not al_equal(al_at(nm, 0), fn))):
            return None
        elif al_truthy(want_hdr):
            return [al_at(nm, 1), al_at(nm, 2), al_at(nm, 3)]
        else:
            after_hdr = (
                xac_warn_skip_sexp(s, j, n, al_at(w2, 1), al_at(w2, 2), 0)
                if al_truthy(gen)
                else [al_at(nm, 4), al_at(nm, 5), al_at(nm, 6)]
            )
            wp = xac_warn_skip_ws(s, al_at(after_hdr, 0), n, al_at(after_hdr, 1), al_at(after_hdr, 2))
            return xac_warn_skip_sexp(s, al_at(wp, 0), n, al_at(wp, 1), al_at(wp, 2), 0)

# Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start.
# local
def xac_warn_find_def(s: str, fn: str, want_hdr: bool, i: int, n: int, ln: int, ls: int) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 10):
            return xac_warn_find_def(s, fn, want_hdr, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                return None
            else:
                return xac_warn_find_def(s, fn, want_hdr, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
        elif al_num_eq(c, 34):
            r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            return xac_warn_find_def(s, fn, want_hdr, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        elif al_num_eq(c, 124):
            r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
            return xac_warn_find_def(s, fn, want_hdr, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        elif al_num_eq(c, 40):
            hit = xac_warn_match_def_at(s, fn, want_hdr, i, n, ln, ls)
            if al_truthy(hit):
                return hit
            else:
                return xac_warn_find_def(s, fn, want_hdr, al_wrap((i + 1)), n, ln, ls)
        else:
            return xac_warn_find_def(s, fn, want_hdr, al_wrap((i + 1)), n, ln, ls)

# Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil.
# local
def xac_warn_find_import(s: str, mod_nm: str, i: int, n: int, ln: int, ls: int) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 10):
            return xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                return None
            else:
                return xac_warn_find_import(s, mod_nm, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
        elif al_num_eq(c, 34):
            r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            return xac_warn_find_import(s, mod_nm, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        elif al_num_eq(c, 124):
            r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
            return xac_warn_find_import(s, mod_nm, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        elif al_num_eq(c, 40):
            w1 = xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls)
            kw = xac_warn_read_sym(s, al_at(w1, 0), n, al_at(w1, 1), al_at(w1, 2))
            if (al_truthy(kw) and al_equal(al_at(kw, 0), "import")):
                w2 = xac_warn_skip_ws(s, al_at(kw, 4), n, al_at(kw, 5), al_at(kw, 6))
                nm = xac_warn_read_sym(s, al_at(w2, 0), n, al_at(w2, 1), al_at(w2, 2))
                if (al_truthy(nm) and al_equal(al_at(nm, 0), mod_nm)):
                    return [al_at(nm, 1), al_at(nm, 2), al_at(nm, 3)]
                else:
                    return xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)
            else:
                return xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)
        else:
            return xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)

# Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`.
# local
def xac_warn_find_tok(s: str, sym_2: str, i: int, n: int, ln: int, ls: int, need_lp: bool) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 10):
            return xac_warn_find_tok(s, sym_2, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), need_lp)
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                return None
            else:
                return xac_warn_find_tok(s, sym_2, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), need_lp)
        elif al_num_eq(c, 34):
            r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            return xac_warn_find_tok(s, sym_2, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), need_lp)
        elif al_num_eq(c, 124):
            r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None)
            tok = string_downcase(al_at(r, 3))
            if (al_equal(tok, sym_2) and
                ((not al_truthy(need_lp)) or ((i > 0) and al_num_eq(al_at(s, al_wrap((i - 1))), 40)))):
                return [i, ln, al_wrap((al_wrap((i - ls)) + 1)), al_at(r, 0), al_at(r, 1), al_at(r, 2)]
            else:
                return xac_warn_find_tok(s, sym_2, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), need_lp)
        elif al_truthy(xac_warn_sym_ch_p(c)):
            e = xac_warn_sym_end(s, i, n)
            tok = string_downcase(al_sub(s, i, e))
            if (al_equal(tok, sym_2) and
                ((not al_truthy(need_lp)) or ((i > 0) and al_num_eq(al_at(s, al_wrap((i - 1))), 40)))):
                return [i, ln, al_wrap((al_wrap((i - ls)) + 1)), e, ln, ls]
            else:
                return xac_warn_find_tok(s, sym_2, e, n, ln, ls, need_lp)
        else:
            return xac_warn_find_tok(s, sym_2, al_wrap((i + 1)), n, ln, ls, need_lp)

# Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`.
# local
def xac_warn_locate(src: str, w: list[Any]) -> list[Any]:
    n = al_len(src)
    sym_2 = al_at(w, 1)
    fn = al_at(w, 3)
    tag = al_at(w, 4)
    if al_eq(tag, sym("import")):
        hit = al_or(
            xac_warn_find_import(src, sym_2, 0, n, 1, 0),
            lambda: xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
        )
        if al_truthy(hit):
            return [al_at(hit, 1), al_at(hit, 2)]
        else:
            return [1, 1]
    elif al_eq(tag, sym("def")):
        hit = al_or(
            xac_warn_find_def(src, sym_2, True, 0, n, 1, 0),
            lambda: xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
        )
        if al_truthy(hit):
            return [al_at(hit, 1), al_at(hit, 2)]
        else:
            return [1, 1]
    else:
        bpos = (xac_warn_find_def(src, fn, None, 0, n, 1, 0) if (al_len(fn) > 0) else None)
        i0 = (al_at(bpos, 0) if al_truthy(bpos) else 0)
        ln0 = (al_at(bpos, 1) if al_truthy(bpos) else 1)
        ls0 = (al_at(bpos, 2) if al_truthy(bpos) else 0)
        h1 = xac_warn_find_tok(src, sym_2, i0, n, ln0, ls0, al_bool((al_len(fn) > 0)))
        hit = (
            al_or(
                xac_warn_find_tok(src, sym_2, al_at(h1, 3), n, al_at(h1, 4), al_at(h1, 5), True),
                lambda: h1
            )
            if (al_eq(tag, sym("shadow-local")) and al_truthy(h1))
            else (
                h1
                if al_truthy(h1)
                else al_or(
                    xac_warn_find_tok(src, sym_2, i0, n, ln0, ls0, None),
                    lambda: xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
                )
            )
        )
        if al_truthy(hit):
            return [al_at(hit, 1), al_at(hit, 2)]
        else:
            return [1, 1]

# Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries.
# local
def xac_warn_attach_locs(src: str, ws: list[list[Any]], acc: list[list[Any]]) -> list[list[Any]]:
    if (ws is None):
        return reverse(acc)
    else:
        w = head(ws)
        loc = xac_warn_locate(src, w)
        return xac_warn_attach_locs(src, tail(ws), cons([al_at(w, 0), al_at(w, 1), al_at(w, 2), al_at(loc, 0), al_at(loc, 1)], acc))

# Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors.
# !caps: !try
def xac_warn_analyze_src(src: str, mask: int) -> list[list[Any]]:
    if al_num_eq(mask, 0):
        return None
    else:
        base_ws = (
            None
            if al_num_eq((mask & 3), 0)
            else (
                lambda pr:
                    (
                        None
                        if (not al_eq(al_at(pr, 0), sym("ok")))
                        else (
                            lambda fl:
                                (
                                    lambda forms:
                                        (
                                            lambda exps:
                                                (
                                                    lambda macs:
                                                        (
                                                            lambda ctors:
                                                                (
                                                                    lambda top_ws:
                                                                        (
                                                                            lambda fn_ws:
                                                                                xac_warn_attach_locs(src, append(top_ws, fn_ws), None)
                                                                        )(xac_warn_walk_defs(forms, mask, cons(macs, ctors), None))
                                                                )((
                                                                        xac_warn_top_unused(forms, xac_warn_count_forms(forms, {}), exps, None)
                                                                        if (not al_num_eq((mask & 1), 0))
                                                                        else None
                                                                    ))
                                                        )(xac_warn_collect_ctors(forms, {}))
                                                )(xac_warn_collect_local_macros(forms, {}))
                                        )(tail(fl))
                                )(head(fl))
                        )(xac_warn_flatten_top(al_at(pr, 1), None, {}))
                    )
            )(xa_try((lambda : xa_std_parse_lisp(src))))
        )
        unreach_ws = (xac_warn_analyze_unreachable(src) if (not al_num_eq((mask & 4), 0)) else None)
        nonex_ws = (xac_warn_analyze_non_exhaustive(src) if (not al_num_eq((mask & 8), 0)) else None)
        impany_ws = (xac_warn_analyze_implicit_any(src) if (not al_num_eq((mask & 16), 0)) else None)
        return append(base_ws, append(unreach_ws, append(nonex_ws, impany_ws)))

# Extract 1-based line `target` from `text` for warning caret rendering.
# local
def xac_warn_line_at(text: str, i: int, n: int, cur: int, target: int) -> str:
    if (i > n):
        return ""
    else:
        nl = string_find(text, "\n", i)
        end = (n if (nl < 0) else nl)
        if al_num_eq(cur, target):
            e2 = (al_wrap((end - 1)) if ((end > i) and al_num_eq(al_at(text, al_wrap((end - 1))), 13)) else end)
            return al_sub(text, i, e2)
        elif (nl < 0):
            return ""
        else:
            return xac_warn_line_at(text, al_wrap((nl + 1)), n, al_wrap((cur + 1)), target)

# Repeat single-character string `ch` `n` times (clamped to 0..256).
# local
def xac_warn_rep(ch: str, n: int, acc: XacStrList) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    else:
        return xac_warn_rep(ch, al_wrap(((256 if (n > 256) else n) - 1)), cons(ch, acc))

# Format located warnings for stderr in rich caret format or plain single-line format.
def xac_warn_format_text(file: str, src: str, ws: list[list[Any]], plain: bool, acc: XacStrList) -> str:
    if (ws is None):
        return bytes_concat(reverse(acc))
    else:
        w = head(ws)
        kind = al_at(w, 0)
        sym_2 = al_at(w, 1)
        msg = al_at(w, 2)
        ln = al_at(w, 3)
        col = al_at(w, 4)
        lstr = str(ln)
        cstr = str(col)
        txt = (
            (file + ":" + lstr + ":" + cstr + ": warning[" + kind + "]: " + msg + "\n")
            if al_truthy(plain)
            else (
                lambda lt:
                    (
                        lambda c0:
                            (
                                lambda c1:
                                    (
                                        lambda nl_in_sym:
                                            (
                                                lambda w0:
                                                    (
                                                        lambda wlen:
                                                            (
                                                                lambda avail:
                                                                    (
                                                                        lambda w1:
                                                                            (
                                                                                lambda w2:
                                                                                    ("warning[" + kind + "]: " + msg + "\n" + "  --> " + file + ":" + lstr + ":" + cstr + "\n" + "  " + lstr + " | " + lt + "\n" + "  " + xac_warn_rep(" ", al_len(lstr), None) + " | " + xac_warn_rep(" ", c1, None) + xac_warn_rep("^", w2, None) + "\n")
                                                                            )((64 if (w1 > 64) else w1))
                                                                    )((avail if (wlen > avail) else wlen))
                                                            )((al_wrap((al_len(lt) - c1)) if (al_len(lt) > c1) else 1))
                                                    )((w0 if (w0 > 0) else 1))
                                            )((al_wrap((nl_in_sym + 1)) if (nl_in_sym >= 0) else al_len(sym_2)))
                                    )(string_find(sym_2, "\n", 0))
                            )((al_len(lt) if (c0 > al_len(lt)) else c0))
                    )((al_wrap((col - 1)) if (col > 0) else 0))
            )(xac_warn_line_at(src, 0, al_len(src), 1, ln))
        )
        return xac_warn_format_text(file, src, tail(ws), plain, cons(txt, acc))

# Serialize located warnings as a JSON array string `[{...},...]`.
def xac_warn_json_array(file: str, ws: list[list[Any]], acc: XacStrList) -> str:
    if (ws is None):
        return ("[" + bytes_concat(reverse(acc)) + "]")
    else:
        w = head(ws)
        item = bytes_concat(
            [
                ("" if (acc is None) else ","),
                "{\"kind\":",
                xac_json_str(al_at(w, 0)),
                ",\"message\":",
                xac_json_str(al_at(w, 2)),
                ",\"file\":",
                xac_json_str(file),
                ",\"line\":",
                str(al_at(w, 3)),
                ",\"col\":",
                str(al_at(w, 4)),
                ",\"symbol\":",
                xac_json_str(al_at(w, 1)),
                "}"
            ]
        )
        return xac_warn_json_array(file, tail(ws), cons(item, acc))

