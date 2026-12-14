# [Alien pure view (python) | 189 fns, 0 structs | 7 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Hygienic Result short-circuiting binders for (cons t val) / (cons nil err)
# macro
def xal_let_ok(bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok"), tail(bnds), *body]]]]

# Short-circuiting Result binder that maps the first error through err-fn before aborting.
# macro
def xal_let_ok_or(err_fn, bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [err_fn, [sym("cdr"), sym("res#")]], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok-or"), err_fn, tail(bnds), *body]]]]

# Short-circuiting Result binder that collapses any error pair into nil for optional parsers.
# macro
def xal_let_ok_nil(bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], None, [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xal-let-ok-nil"), tail(bnds), *body]]]]

# Discovered pure macros (via alien-fmt --discover-macros)
# Checks whether an AST/IR node pair starts with the given tag symbol.
# macro
def xaln_tag_p(node, tag):
    return [sym("eq"), [sym("car"), node], tag]

# Emits a typed Lean binary-operator application when both operands match expected scalar types.
# macro
def xaln_emit_binop(e0, e1, t0, t1, ret_ty, pfx):
    return [sym("let*"), [[sym("v0#"), e0], [sym("v1#"), e1]], [sym("if"), [sym("and"), [sym("not"), [sym("null"), sym("v0#")]], [sym("not"), [sym("null"), sym("v1#")]], [sym("xaln-tag-p"), sym("v0#"), t0], [sym("xaln-tag-p"), sym("v1#"), t1]], [sym("cons"), ret_ty, [sym("cat"), pfx, [sym("cdr"), sym("v0#")], " ", [sym("cdr"), sym("v1#")], ")"]], None]]

# Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes.
type XalStrList = list[str]

type XalSymList = list[str]

type XalStrMap = dict[str, str]

type XalStrSet = dict[str, bool]

type XalSymSet = dict[str, bool]

type XalSymUSet = dict[str, bool]

type XalSymIntUMap = dict[str, int]

type XalSymAnyUMap = dict[str, Any]

type XalSymListUMap = dict[str, list[str]]

type XalStrPair = tuple[str, str]

type XalResPair = tuple[bool, Any]

type XalRes[A] = tuple[bool, A]

type XalPred[A] = Callable[[A], bool]

# Discards an error message and returns the empty failure sentinel (nil . nil).
def xal_fail_cons(_msg) -> tuple[bool, Any]:
    return cons(None, None)

# Packs an extraction failure message into a 3-slot result vector for callers expecting a triple.
def xal_fail_vec3(msg: str) -> list[Any]:
    return [None, msg, None]

# Writes a string to stdout, stripping a trailing newline because Alien's print appends one.
# !caps: !io
def xal_write_stdout(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, -1), 10):
        return print(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print(s)

# Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise.
# !caps: (!io !fs)
def xal_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (not (sys_stat("/dev/stderr") is None)):
        if al_num_eq(al_at(s, -1), 10):
            return print_err(al_sub(s, 0, al_wrap((n - 1))))
        else:
            return print_err(s)
    else:
        return xal_write_stdout(s)

# Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status.
# !caps: (!io !fs)
def xal_err_code(msg: str, code: int) -> int:
    xal_write_stderr(("alien-lean: error: " + msg + "\n"))
    return code

# Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1.
# !caps: (!io !fs)
def xal_err(msg: str) -> int:
    return xal_err_code(msg, 1)

# Returns the smaller of two fixnums.
def xal_min2(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Tail-recursively prepends a reversed list onto a tail list without stack growth.
def xal_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xal_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Concatenates two lists in linear time using tail-recursive reversal.
def xal_append_fast[A](xs: list[A], ys: list[A]) -> list[A]:
    return xal_rev_append(reverse(xs), ys)

# Tail-recursively checks that every element of a list satisfies a predicate function.
def xal_list_all_p[A](pred: XalPred[A], xs: list[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xal_list_all_p(pred, tail(xs))
    else:
        return None

# Tail-recursively maps a function over a list into a reversed accumulator.
def xal_list_map_rev[A, B](f: Callable[[A], B], xs: list[A], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xal_list_map_rev(f, tail(xs), cons(f(head(xs)), acc))

# Maps a pure function over a list in linear time preserving element order.
def xal_list_map[A, B](f: Callable[[A], B], xs: list[A]) -> list[B]:
    return xal_list_map_rev(f, xs, None)

# Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered.
def xal_proper_list_len_loop(xs: Any, acc: int) -> int:
    if (xs is None):
        return acc
    elif pairp(xs):
        return xal_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Returns the length of a proper list, or -1 for dotted/non-list values.
def xal_proper_list_len(xs: Any) -> int:
    return xal_proper_list_len_loop(xs, 0)

# Tests whether a value is a nil-terminated proper list.
def xal_proper_list_p(xs: Any) -> bool:
    return al_bool((xal_proper_list_len(xs) >= 0))

# Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists).
def xal_all_symbols_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and symbolp(head(xs))):
        return xal_all_symbols_p(tail(xs))
    else:
        return None

# Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking.
def xal_law_form_valid_p(f):
    return (
        (
            (
                (xal_all_symbols_p(nth(2, f)) if (not al_eq(head(tail(f)), True)) else None)
                if (not (head(tail(f)) is None))
                else None
            )
            if symbolp(head(tail(f)))
            else None
        )
        if al_num_eq(xal_proper_list_len(f), 5)
        else None
    )

# Builds a uniform error result for syntactically invalid law or verify-theorem declarations.
def xal_malformed_law(f):
    return cons(None, ("Malformed " + str(head(f)) + ": expected (name (vars...) lhs rhs)"))

# Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
# !caps: !io
def xal_ms_since(t0):
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs.
def xal_format_ms(dt_ns):
    safe_dt = (0 if (dt_ns < 0) else dt_ns)
    tenths = al_div((safe_dt + 50000), 100000)
    whole = al_div(tenths, 10)
    frac = (tenths % 10)
    return (str(whole) + "." + str(frac))

# Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO.
# !caps: (!fs-ro !try)
def xal_regular_file_p(path: str) -> bool:
    sr = xa_try((lambda : sys_stat(path)))
    st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
    return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set.
# !caps: (!fs-ro !try)
def xal_executable_p(path: str) -> bool:
    sr = xa_try((lambda : sys_stat(path)))
    st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
    return (
        al_bool((not (st is None))) and
        (
            al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
            al_bool((not al_num_eq((nth(2, st) & 73), 0)))
        )
    )

# Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string.
def xal_trim_ws_right(s: str, i: int) -> str:
    if (i <= 0):
        return ""
    else:
        c = al_at(s, al_wrap((i - 1)))
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 13) or al_num_eq(c, 9)):
            return xal_trim_ws_right(s, al_wrap((i - 1)))
        else:
            return al_sub(s, 0, i)

# Trims trailing ASCII whitespace from a string.
def xal_trim_right(s: str) -> str:
    return xal_trim_ws_right(s, al_len(s))

# Tail-recursively counts newline bytes in a string using fast byte-search scans.
def xal_count_lines_loop(s: str, i: int, n: int, acc: int) -> int:
    hit = bytes_find_byte(s, i, 10)
    if (hit < 0):
        return acc
    else:
        return xal_count_lines_loop(s, al_wrap((hit + 1)), n, al_wrap((acc + 1)))

# Counts display lines in emitted Lean source, counting a non-newline-terminated final line.
def xal_count_lines(s: str) -> int:
    n = al_len(s)
    if al_num_eq(n, 0):
        return 0
    else:
        nls = xal_count_lines_loop(s, 0, n, 0)
        if al_num_eq(al_at(s, al_wrap((n - 1))), 10):
            return nls
        else:
            return al_wrap((nls + 1))

# Reports whether a string contains a literal byte substring.
def xal_str_contains_p(hay: str, needle: str) -> bool:
    return al_bool((string_find(hay, needle, 0) >= 0))

# Reports whether a string starts with a given literal byte prefix.
def xal_str_starts_with_p(s: str, pfx: str) -> bool:
    return string_eq_at(s, 0, pfx)

# Joins Lean source fragments in one allocation without building an interleaved list.
def xal_join(items: XalStrList, sep: str) -> str:
    return string_join(items, sep)

# Walks a vector backwards to construct its element list in original order.
def xal_vec_to_list_loop[A](v: list[A], i: int, acc: list[A]) -> list[A]:
    if (i < 0):
        return acc
    else:
        return xal_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))

# Converts a vector into a proper list for uniform AST traversal.
def xal_vec_to_list[A](v: list[A]) -> list[A]:
    return xal_vec_to_list_loop(v, al_wrap((al_len(v) - 1)), None)

# Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
# (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
# ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
# `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
# f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
# printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
# rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
# Checks that every byte in a string slice is an ASCII decimal digit.
def xal_all_digits(s: str, idx: int, n: int) -> bool:
    if (idx >= n):
        return True
    else:
        cc = al_at(s, idx)
        if ((cc < 48) or (cc > 57)):
            return None
        else:
            return xal_all_digits(s, al_wrap((idx + 1)), n)

# Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats.
def xal_is_int_str(s: str) -> bool:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) and (n > 1)):
            return xal_all_digits(s, 1, n)
        else:
            return xal_all_digits(s, 0, n)

# Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal.
def xal_has_f64_p(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rest = tail(stk)
        if f64p(x):
            return True
        elif pairp(x):
            return xal_has_f64_p(cons(head(x), cons(tail(x), rest)))
        elif vecp(x):
            return xal_has_f64_p(xal_rev_append(reverse(xal_vec_to_list(x)), rest))
        else:
            return xal_has_f64_p(rest)

# Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF).
def xal_utf8_cont_p(b: int) -> bool:
    return (al_bool((b >= 128)) and al_bool((b <= 191)))

# Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
# modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
def xal_utf8_valid_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        b0 = al_at(s, i)
        if (b0 < 128):
            return xal_utf8_valid_p(s, al_wrap((i + 1)), n)
        elif ((b0 >= 194) and (b0 <= 223)):
            if ((al_wrap((i + 1)) < n) and al_truthy(xal_utf8_cont_p(al_at(s, al_wrap((i + 1)))))):
                return xal_utf8_valid_p(s, al_wrap((i + 2)), n)
            else:
                return None
        elif ((b0 >= 224) and (b0 <= 239)):
            if ((al_wrap((i + 2)) < n) and
                al_truthy((
                    lambda b1:
                        ((al_bool((b1 >= 160)) and al_bool((b1 <= 191))) if al_num_eq(b0, 224) else ((al_bool((b1 >= 128)) and al_bool((b1 <= 159))) if al_num_eq(b0, 237) else xal_utf8_cont_p(b1)))
                )(al_at(s, al_wrap((i + 1))))) and
                al_truthy(xal_utf8_cont_p(al_at(s, al_wrap((i + 2)))))):
                return xal_utf8_valid_p(s, al_wrap((i + 3)), n)
            else:
                return None
        elif ((b0 >= 240) and (b0 <= 244)):
            if ((al_wrap((i + 3)) < n) and
                al_truthy((
                    lambda b1:
                        ((al_bool((b1 >= 144)) and al_bool((b1 <= 191))) if al_num_eq(b0, 240) else ((al_bool((b1 >= 128)) and al_bool((b1 <= 143))) if al_num_eq(b0, 244) else xal_utf8_cont_p(b1)))
                )(al_at(s, al_wrap((i + 1))))) and
                al_truthy(xal_utf8_cont_p(al_at(s, al_wrap((i + 2))))) and
                al_truthy(xal_utf8_cont_p(al_at(s, al_wrap((i + 3)))))):
                return xal_utf8_valid_p(s, al_wrap((i + 4)), n)
            else:
                return None
        else:
            return None

# Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
# (a runtime byte string that no Lean `String` can represent); returns t when one is found.
def xal_has_non_utf8_p(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rest = tail(stk)
        if stringp(x):
            if al_truthy(xal_utf8_valid_p(x, 0, al_len(x))):
                return xal_has_non_utf8_p(rest)
            else:
                return True
        elif symbolp(x):
            nm = symbol_to_string(x)
            if al_truthy(xal_utf8_valid_p(nm, 0, al_len(nm))):
                return xal_has_non_utf8_p(rest)
            else:
                return True
        elif pairp(x):
            return xal_has_non_utf8_p(cons(head(x), cons(tail(x), rest)))
        elif vecp(x):
            return xal_has_non_utf8_p(xal_rev_append(reverse(xal_vec_to_list(x)), rest))
        else:
            return xal_has_non_utf8_p(rest)

# Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value.
def xal_non_utf8_msg() -> str:
    return "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)"

# Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal.
def xal_parse_lisp(src: str) -> XalResPair:
    forms = parse_lisp(src)
    if al_truthy(xal_has_f64_p([forms])):
        return cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    elif al_truthy(xal_has_non_utf8_p([forms])):
        return cons(None, xal_non_utf8_msg())
    else:
        return cons(True, forms)

# Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`.
def xal_parse_lisp_guarded(src: str) -> XalResPair:
    r = try_parse_lisp(src)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return cons(None, ("parse error: " + str(al_at(r, 1))))
    elif al_truthy(xal_has_f64_p([al_at(r, 1)])):
        return cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    elif al_truthy(xal_has_non_utf8_p([al_at(r, 1)])):
        return cons(None, xal_non_utf8_msg())
    else:
        return cons(True, al_at(r, 1))

# Pushes right-hand-side expressions of let-style bindings onto a traversal worklist.
def xal_push_bind_vals(binds, stk):
    if (binds is None):
        return stk
    else:
        b = head(binds)
        if (pairp(b) and pairp(tail(b))):
            return xal_push_bind_vals(tail(binds), cons(head(tail(b)), stk))
        else:
            return xal_push_bind_vals(tail(binds), stk)

# Pushes all test and body expressions from cond clauses onto a traversal worklist.
def xal_push_cond_clauses(clauses, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        if pairp(cl):
            return xal_push_cond_clauses(tail(clauses), xal_rev_append(cl, stk))
        else:
            return xal_push_cond_clauses(tail(clauses), stk)

# Recognizes the case-insensitive :when guard keyword inside match clauses.
def xal_when_kw_p(x):
    return (symbolp(x) and al_equal(string_downcase(str(x)), ":when"))

# Returns (vec ok pat has-guard guard body-list)
def xal_split_match_clause(cl):
    if ((not pairp(cl)) or (not al_truthy(xal_proper_list_p(cl)))):
        return [None, None, None, None, None]
    else:
        pat = head(cl)
        rest = tail(cl)
        if (pairp(rest) and al_truthy(xal_when_kw_p(head(rest)))):
            if (pairp(tail(rest)) and pairp(tail(tail(rest)))):
                return [True, pat, True, nth(1, rest), tail(tail(rest))]
            else:
                return [None, None, None, None, None]
        else:
            return [True, pat, None, True, rest]

# Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist.
def xal_push_case_clauses(clauses, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        if (pairp(cl) and pairp(tail(cl))):
            return xal_push_case_clauses(tail(clauses), xal_rev_append(tail(cl), stk))
        else:
            return xal_push_case_clauses(tail(clauses), stk)

# Validates match clause structure and pushes each arm's optional :when guard and body onto the stack.
def xal_push_match_clauses(clauses, stk):
    if (clauses is None):
        return cons(True, stk)
    else:
        sr = xal_split_match_clause(head(clauses))
        if (al_at(sr, 0) is None):
            return cons(None, None)
        else:
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body = al_at(sr, 4)
            __th_1 = (cons(guard, stk) if al_truthy(hasg) else stk)
            __th_2 = xal_rev_append(body, __th_1)
            return xal_push_match_clauses(tail(clauses), __th_2)

# Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code.
def xal_impure_op_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        raw = string_downcase(str(sym_2))
        s = (
            al_sub(raw, 7, al_len(raw))
            if ((al_len(raw) > 7) and al_equal(al_sub(raw, 0, 7), "__xa_b_"))
            else raw
        )
        return (
            al_equal(s, "defvar") or
            (
                al_equal(s, "setq") or
                (
                    al_equal(s, "while") or
                    (
                        al_equal(s, "print") or
                        (
                            al_equal(s, "print-err") or
                            (
                                al_equal(s, "write-stdout") or
                                (
                                    al_equal(s, "read-file") or
                                    (
                                        al_equal(s, "write-file") or
                                        (
                                            al_equal(s, "append-file") or
                                            (
                                                al_equal(s, "bytes-write-file") or
                                                (
                                                    al_equal(s, "bytes-patch-u32") or
                                                    (
                                                        al_equal(s, "read-line") or
                                                        (
                                                            al_equal(s, "mmap-file") or
                                                            (
                                                                al_equal(s, "cli-args") or
                                                                (
                                                                    al_equal(s, "spawn") or
                                                                    (
                                                                        al_equal(s, "pmap") or
                                                                        (
                                                                            al_equal(s, "pmap-vec") or
                                                                            (
                                                                                al_equal(s, "pfold") or
                                                                                (
                                                                                    al_equal(s, "future") or
                                                                                    (
                                                                                        al_equal(s, "force") or
                                                                                        (
                                                                                            al_equal(s, "futurep") or
                                                                                            (
                                                                                                al_equal(s, "self") or
                                                                                                (
                                                                                                    al_equal(s, "send") or
                                                                                                    (
                                                                                                        al_equal(s, "recv") or
                                                                                                        (
                                                                                                            al_equal(s, "recv-timeout") or
                                                                                                            (
                                                                                                                al_equal(s, "monitor") or
                                                                                                                (
                                                                                                                    al_equal(s, "make-pid") or
                                                                                                                    (
                                                                                                                        al_equal(s, "xa-write-elf-raw") or
                                                                                                                        (
                                                                                                                            al_equal(s, "xa-try") or
                                                                                                                            (
                                                                                                                                al_equal(s, "error") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "return-val") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "catch-return") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "apply") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "funcall") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "map-fold") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "sys-argv") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "sys-stat") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "sys-lstat") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "sys-readlink") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "sys-getcwd") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "sys-mkdir") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(s, "sys-rename") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(s, "sys-unlink") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(s, "sys-time-ns") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(s, "sys-wall-seconds") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(s, "sys-readdir") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(s, "sys-exec") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(s, "proc-spawn") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(s, "proc-write") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(s, "proc-read-line") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(s, "proc-wait") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(s, "unix-listen") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(s, "unix-accept") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(s, "unix-connect") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(s, "unix-read-line") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(s, "unix-read-line-bounded") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_equal(s, "unix-write") or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(s, "unix-write-bounded") or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(s, "unix-close") or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_equal(s, "node-listen") or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(s, "node-connect") or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(s, "xa-jit-call") or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_equal(s, "xa-jit-sandbox") or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(s, "xa-jit-sandbox-stats") or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(s, "xa-jit-sandbox-isolated") or
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_equal(s, "f64-vec-make") or
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_equal(s, "f64-vec-from-list") or
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_equal(s, "f64-vec-len") or
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_equal(s, "f64-vec-ref") or
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_equal(s, "f64-vec-set") or
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_equal(s, "f64-vec-add") or
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_equal(s, "f64-vec-mul") or
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            al_equal(s, "f64-vec-scale") or
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_equal(s, "f64-vec-axpy") or
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    al_equal(s, "f64-vec-dot") or
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        al_equal(s, "f64-vec-sum") or
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            al_equal(s, "f32-vec-dot") or
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                al_equal(s, "f32-vec-sum") or
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-ptr-add") or
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-bytes") or
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-bytes") or
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-str") or
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-read-cstr") or
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-i64") or
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-read-i64-fx") or
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-write-i64") or
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-read-i32") or
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-u32") or
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-i32") or
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-f64") or
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-write-f64") or
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-f32") or
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-f32") or
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-u32-be") or
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-write-u32-be") or
                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-u64-be") or
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-u64-be") or
                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-u8") or
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-write-u8") or
                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-memcpy") or
                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-memset") or
                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-find-json-special") or
                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-skip-json-ws") or
                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-span-eq") or
                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-memeq") or
                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-copy-at") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-scan-copy-json-str") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-parse-i64-to") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-parse-f64-to") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-leb128-to") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-read-zigzag-to") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-read-zigzag-array") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-i64-dec") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-write-leb128") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-write-zigzag") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-write-zigzag-from") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-write-zigzag-array") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-read-f64-vec") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-read-f64-vec-into!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-write-f64-vec") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-read-i64-vec") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-write-i64-vec") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-alloc-buf") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-free-buf") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-state-get") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-state-set") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-secret-alloc") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-zeroize!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-aes128-gcm-seal") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-aes128-gcm-open") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-aes256-gcm-seal") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-aes256-gcm-open") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "ffi-chacha20-poly1305-seal") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "ffi-chacha20-poly1305-open") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-sha256") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-hmac-sha256") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "sys-fd-read-ptr") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "sys-fd-read-exact-ptr") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "sys-fd-write-ptr") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (al_equal(s, "sys-fd-read-bytes") or al_equal(s, "sys-fd-write-bytes"))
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
                    )
                )
            )
        )

# Recognizes pure core special forms accepted by the Lean extractor.
def xal_pure_special_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("quote")):
        return True
    elif al_equal(__xar_case_k, sym("if")):
        return True
    elif al_equal(__xar_case_k, sym("let")):
        return True
    elif al_equal(__xar_case_k, sym("par-let")):
        return True
    elif al_equal(__xar_case_k, sym("let*")):
        return True
    elif al_equal(__xar_case_k, sym("mv-let")):
        return True
    elif al_equal(__xar_case_k, sym("bind")):
        return True
    elif al_equal(__xar_case_k, sym("lambda")):
        return True
    elif al_equal(__xar_case_k, sym("values")):
        return True
    elif al_equal(__xar_case_k, sym("progn")):
        return True
    elif al_equal(__xar_case_k, sym("with-arena")):
        return True
    elif al_equal(__xar_case_k, sym("and")):
        return True
    elif al_equal(__xar_case_k, sym("or")):
        return True
    elif al_equal(__xar_case_k, sym("cond")):
        return True
    elif al_equal(__xar_case_k, sym("case")):
        return True
    elif al_equal(__xar_case_k, sym("match")):
        return True
    else:
        return None

# Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
# src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
# string-append and map accept any count).
def xal_builtin_arity_range(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("/")) or al_equal(__xar_case_k, sym("mod")) or al_equal(__xar_case_k, sym("fx+")) or al_equal(__xar_case_k, sym("fx*")) or al_equal(__xar_case_k, sym("fx/")) or al_equal(__xar_case_k, sym("fxmod")) or al_equal(__xar_case_k, sym("fxand")) or al_equal(__xar_case_k, sym("fxor")) or al_equal(__xar_case_k, sym("fxxor")) or al_equal(__xar_case_k, sym("fxshl")) or al_equal(__xar_case_k, sym("fxshr")) or al_equal(__xar_case_k, sym("fxmulhi")) or al_equal(__xar_case_k, sym("<")) or al_equal(__xar_case_k, sym(">")) or al_equal(__xar_case_k, sym("<=")) or al_equal(__xar_case_k, sym(">=")) or al_equal(__xar_case_k, sym("=")) or al_equal(__xar_case_k, sym("fx<")) or al_equal(__xar_case_k, sym("fx>")) or al_equal(__xar_case_k, sym("fx<=")) or al_equal(__xar_case_k, sym("fx>=")) or al_equal(__xar_case_k, sym("fx=")) or al_equal(__xar_case_k, sym("eq")) or al_equal(__xar_case_k, sym("equal")) or al_equal(__xar_case_k, sym("cons")) or al_equal(__xar_case_k, sym("nth")) or al_equal(__xar_case_k, sym("assoc")) or al_equal(__xar_case_k, sym("member")) or al_equal(__xar_case_k, sym("vec-ref")) or al_equal(__xar_case_k, sym("vec-append")) or al_equal(__xar_case_k, sym("vec-push")) or al_equal(__xar_case_k, sym("vec-take")) or al_equal(__xar_case_k, sym("vec-drop")) or al_equal(__xar_case_k, sym("i64-vec-make")) or al_equal(__xar_case_k, sym("i64-vec-ref")) or al_equal(__xar_case_k, sym("f32-vec-make")) or al_equal(__xar_case_k, sym("f32-vec-ref")) or al_equal(__xar_case_k, sym("f32-vec-add")) or al_equal(__xar_case_k, sym("f32-vec-scale")) or al_equal(__xar_case_k, sym("i32-vec-make")) or al_equal(__xar_case_k, sym("i32-vec-ref")) or al_equal(__xar_case_k, sym("i32-vec-add")) or al_equal(__xar_case_k, sym("i32-vec-dot")) or al_equal(__xar_case_k, sym("u8-vec-make")) or al_equal(__xar_case_k, sym("u8-vec-ref")) or al_equal(__xar_case_k, sym("map-get")) or al_equal(__xar_case_k, sym("map-has")) or al_equal(__xar_case_k, sym("map-del")) or al_equal(__xar_case_k, sym("get")) or al_equal(__xar_case_k, sym("has")) or al_equal(__xar_case_k, sym("del")) or al_equal(__xar_case_k, sym("char-code-at")) or al_equal(__xar_case_k, sym("byte")) or al_equal(__xar_case_k, sym("at")) or al_equal(__xar_case_k, sym("list-head-or")):
        return cons(2, 2)
    elif al_equal(__xar_case_k, sym("car")) or al_equal(__xar_case_k, sym("cdr")) or al_equal(__xar_case_k, sym("cadr")) or al_equal(__xar_case_k, sym("cddr")) or al_equal(__xar_case_k, sym("caar")) or al_equal(__xar_case_k, sym("cdar")) or al_equal(__xar_case_k, sym("reverse")) or al_equal(__xar_case_k, sym("length")) or al_equal(__xar_case_k, sym("null")) or al_equal(__xar_case_k, sym("not")) or al_equal(__xar_case_k, sym("pairp")) or al_equal(__xar_case_k, sym("numberp")) or al_equal(__xar_case_k, sym("fixnump")) or al_equal(__xar_case_k, sym("symbolp")) or al_equal(__xar_case_k, sym("stringp")) or al_equal(__xar_case_k, sym("vecp")) or al_equal(__xar_case_k, sym("mapp")) or al_equal(__xar_case_k, sym("pidp")) or al_equal(__xar_case_k, sym("i64-vecp")) or al_equal(__xar_case_k, sym("f64-vecp")) or al_equal(__xar_case_k, sym("f32-vecp")) or al_equal(__xar_case_k, sym("i32-vecp")) or al_equal(__xar_case_k, sym("u8-vecp")) or al_equal(__xar_case_k, sym("vec-len")) or al_equal(__xar_case_k, sym("vec-tail")) or al_equal(__xar_case_k, sym("i64-vec-from-list")) or al_equal(__xar_case_k, sym("i64-vec-len")) or al_equal(__xar_case_k, sym("i64-vec-sum")) or al_equal(__xar_case_k, sym("i64-popcnt")) or al_equal(__xar_case_k, sym("i64-ctz")) or al_equal(__xar_case_k, sym("i64-clz")) or al_equal(__xar_case_k, sym("f32-vec-from-list")) or al_equal(__xar_case_k, sym("f32-vec-len")) or al_equal(__xar_case_k, sym("i32-vec-from-list")) or al_equal(__xar_case_k, sym("i32-vec-len")) or al_equal(__xar_case_k, sym("i32-vec-sum")) or al_equal(__xar_case_k, sym("u8-vec-from-list")) or al_equal(__xar_case_k, sym("u8-vec-len")) or al_equal(__xar_case_k, sym("u8-vec-sum")) or al_equal(__xar_case_k, sym("map-len")) or al_equal(__xar_case_k, sym("string-length")) or al_equal(__xar_case_k, sym("symbol-to-string")) or al_equal(__xar_case_k, sym("string-to-symbol")) or al_equal(__xar_case_k, sym("sym")) or al_equal(__xar_case_k, sym("number-to-string")) or al_equal(__xar_case_k, sym("str")) or al_equal(__xar_case_k, sym("string-to-number")) or al_equal(__xar_case_k, sym("int")) or al_equal(__xar_case_k, sym("len")):
        return cons(1, 1)
    elif al_equal(__xar_case_k, sym("vec-set")) or al_equal(__xar_case_k, sym("vec-sub")) or al_equal(__xar_case_k, sym("i64-vec-set")) or al_equal(__xar_case_k, sym("f32-vec-set")) or al_equal(__xar_case_k, sym("i32-vec-set")) or al_equal(__xar_case_k, sym("u8-vec-set")) or al_equal(__xar_case_k, sym("u8-vec-find")) or al_equal(__xar_case_k, sym("map-put")) or al_equal(__xar_case_k, sym("put")) or al_equal(__xar_case_k, sym("substring")) or al_equal(__xar_case_k, sym("sub")) or al_equal(__xar_case_k, sym("map-get-or")) or al_equal(__xar_case_k, sym("get-or")) or al_equal(__xar_case_k, sym("vec-get-or")):
        return cons(3, 3)
    elif al_equal(__xar_case_k, sym("make-map")):
        return cons(0, 0)
    elif al_equal(__xar_case_k, sym("-")):
        return cons(1, -1)
    elif al_equal(__xar_case_k, sym("fx-")):
        return cons(1, 2)
    else:
        return xal_bytes_builtin_arity(op)

# Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range.
def xal_arity_error_text(name: str, rng: tuple[int, int], argc: int) -> str:
    return ("Arity mismatch: " + name + " expects " + ((str(rng[0]) + (" argument" if al_num_eq(rng[0], 1) else " arguments")) if al_num_eq(rng[0], rng[1]) else (("at least " + str(rng[0]) + (" argument" if al_num_eq(rng[0], 1) else " arguments")) if (rng[1] < 0) else (str(rng[0]) + " to " + str(rng[1]) + " arguments"))) + ", got " + str(argc))

# nil when the call is fine (or not a checked builtin), else the compiler's error text
def xal_builtin_arity_problem(hd, args):
    rng = xal_builtin_arity_range(hd)
    if (rng is None):
        return None
    else:
        n = xal_proper_list_len(args)
        if ((n >= head(rng)) and ((tail(rng) < 0) or (n <= tail(rng)))):
            return None
        else:
            return xal_arity_error_text(str(hd), rng, n)

# Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
# ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
# definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
# local
def xal_unmodeled_bytes_p(op: str) -> bool:
    return (
        True
        if al_eq(op, sym("bytes-find-non-ascii"))
        else (
            True
            if al_eq(op, sym("u8-vec-copy-str"))
            else (
                True
                if al_eq(op, sym("strbuf-push-backref!"))
                else (lambda __xar_k: (True if al_equal(__xar_k, sym("u8-vec-copy-str-2d")) or al_equal(__xar_k, sym("u8-vec-blit-2d")) or al_equal(__xar_k, sym("bytes-find-html-special")) or al_equal(__xar_k, sym("bytes-f64-at")) or al_equal(__xar_k, sym("bytes-f32-at")) or al_equal(__xar_k, sym("bytes-f64be-at")) or al_equal(__xar_k, sym("bytes-ascii-upcase")) or al_equal(__xar_k, sym("bytes-ascii-downcase")) or al_equal(__xar_k, sym("bytes-xxh32")) or al_equal(__xar_k, sym("bytes-xxh64")) or al_equal(__xar_k, sym("bytes-xxh64-low")) or al_equal(__xar_k, sym("strbuf-push-f64!")) or al_equal(__xar_k, sym("strbuf-push-f32!")) or al_equal(__xar_k, sym("vec-make")) or al_equal(__xar_k, sym("f64->bits")) or al_equal(__xar_k, sym("bits->f64")) or al_equal(__xar_k, sym("f64-fma")) or al_equal(__xar_k, sym("f32-fma")) or al_equal(__xar_k, sym("f64-floor")) or al_equal(__xar_k, sym("f64-ceil")) or al_equal(__xar_k, sym("f64-trunc")) or al_equal(__xar_k, sym("f16-bits->f32")) or al_equal(__xar_k, sym("f32->f16-bits")) or al_equal(__xar_k, sym("i64-popcnt")) or al_equal(__xar_k, sym("i64-ctz")) or al_equal(__xar_k, sym("i64-clz")) else None))(op)
            )
        )
    )

# Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude.
def xal_pure_builtin_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("+")):
        return True
    elif al_equal(__xar_case_k, sym("-")):
        return True
    elif al_equal(__xar_case_k, sym("*")):
        return True
    elif al_equal(__xar_case_k, sym("/")):
        return True
    elif al_equal(__xar_case_k, sym("mod")):
        return True
    elif al_equal(__xar_case_k, sym("fx+")):
        return True
    elif al_equal(__xar_case_k, sym("fx-")):
        return True
    elif al_equal(__xar_case_k, sym("fx*")):
        return True
    elif al_equal(__xar_case_k, sym("fx/")):
        return True
    elif al_equal(__xar_case_k, sym("fxmod")):
        return True
    elif al_equal(__xar_case_k, sym("fxand")):
        return True
    elif al_equal(__xar_case_k, sym("fxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxshl")):
        return True
    elif al_equal(__xar_case_k, sym("fxshr")):
        return True
    elif al_equal(__xar_case_k, sym("fxmulhi")):
        return True
    elif al_equal(__xar_case_k, sym("<")):
        return True
    elif al_equal(__xar_case_k, sym(">")):
        return True
    elif al_equal(__xar_case_k, sym("<=")):
        return True
    elif al_equal(__xar_case_k, sym(">=")):
        return True
    elif al_equal(__xar_case_k, sym("=")):
        return True
    elif al_equal(__xar_case_k, sym("fx<")):
        return True
    elif al_equal(__xar_case_k, sym("fx>")):
        return True
    elif al_equal(__xar_case_k, sym("fx<=")):
        return True
    elif al_equal(__xar_case_k, sym("fx>=")):
        return True
    elif al_equal(__xar_case_k, sym("fx=")):
        return True
    elif al_equal(__xar_case_k, sym("eq")):
        return True
    elif al_equal(__xar_case_k, sym("equal")):
        return True
    elif al_equal(__xar_case_k, sym("cons")):
        return True
    elif al_equal(__xar_case_k, sym("car")):
        return True
    elif al_equal(__xar_case_k, sym("cdr")):
        return True
    elif al_equal(__xar_case_k, sym("cadr")):
        return True
    elif al_equal(__xar_case_k, sym("cddr")):
        return True
    elif al_equal(__xar_case_k, sym("caar")):
        return True
    elif al_equal(__xar_case_k, sym("cdar")):
        return True
    elif al_equal(__xar_case_k, sym("list")):
        return True
    elif al_equal(__xar_case_k, sym("append")):
        return True
    elif al_equal(__xar_case_k, sym("reverse")):
        return True
    elif al_equal(__xar_case_k, sym("length")):
        return True
    elif al_equal(__xar_case_k, sym("nth")):
        return True
    elif al_equal(__xar_case_k, sym("assoc")):
        return True
    elif al_equal(__xar_case_k, sym("member")):
        return True
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return True
    elif al_equal(__xar_case_k, sym("null")):
        return True
    elif al_equal(__xar_case_k, sym("not")):
        return True
    elif al_equal(__xar_case_k, sym("pairp")):
        return True
    elif al_equal(__xar_case_k, sym("numberp")):
        return True
    elif al_equal(__xar_case_k, sym("fixnump")):
        return True
    elif al_equal(__xar_case_k, sym("symbolp")):
        return True
    elif al_equal(__xar_case_k, sym("stringp")):
        return True
    elif al_equal(__xar_case_k, sym("vecp")):
        return True
    elif al_equal(__xar_case_k, sym("mapp")):
        return True
    elif al_equal(__xar_case_k, sym("pidp")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("vec")):
        return True
    elif al_equal(__xar_case_k, sym("vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("vec-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("vec-append")):
        return True
    elif al_equal(__xar_case_k, sym("vec-push")):
        return True
    elif al_equal(__xar_case_k, sym("vec-sub")):
        return True
    elif al_equal(__xar_case_k, sym("vec-take")):
        return True
    elif al_equal(__xar_case_k, sym("vec-drop")):
        return True
    elif al_equal(__xar_case_k, sym("vec-tail")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("i64-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-add")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vec-scale")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-add")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-dot")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-make")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-from-list")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-set")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-find")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vec-sum")):
        return True
    elif al_equal(__xar_case_k, sym("make-map")):
        return True
    elif al_equal(__xar_case_k, sym("map")):
        return True
    elif al_equal(__xar_case_k, sym("map-get")):
        return True
    elif al_equal(__xar_case_k, sym("map-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("map-put")):
        return True
    elif al_equal(__xar_case_k, sym("map-has")):
        return True
    elif al_equal(__xar_case_k, sym("map-del")):
        return True
    elif al_equal(__xar_case_k, sym("map-len")):
        return True
    elif al_equal(__xar_case_k, sym("get")):
        return True
    elif al_equal(__xar_case_k, sym("get-or")):
        return True
    elif al_equal(__xar_case_k, sym("put")):
        return True
    elif al_equal(__xar_case_k, sym("has")):
        return True
    elif al_equal(__xar_case_k, sym("del")):
        return True
    elif al_equal(__xar_case_k, sym("string-length")):
        return True
    elif al_equal(__xar_case_k, sym("string-append")):
        return True
    elif al_equal(__xar_case_k, sym("cat")):
        return True
    elif al_equal(__xar_case_k, sym("substring")):
        return True
    elif al_equal(__xar_case_k, sym("sub")):
        return True
    elif al_equal(__xar_case_k, sym("char-code-at")):
        return True
    elif al_equal(__xar_case_k, sym("byte")):
        return True
    elif al_equal(__xar_case_k, sym("symbol-to-string")):
        return True
    elif al_equal(__xar_case_k, sym("string-to-symbol")):
        return True
    elif al_equal(__xar_case_k, sym("sym")):
        return True
    elif al_equal(__xar_case_k, sym("number-to-string")):
        return True
    elif al_equal(__xar_case_k, sym("str")):
        return True
    elif al_equal(__xar_case_k, sym("string-to-number")):
        return True
    elif al_equal(__xar_case_k, sym("int")):
        return True
    elif al_equal(__xar_case_k, sym("len")):
        return True
    elif al_equal(__xar_case_k, sym("at")):
        return True
    else:
        return xal_bytes_builtin_p(op)

# Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively).
def xal_rest_sym_p(x):
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (al_bool((not al_eq(x, True))) and al_equal(string_downcase(str(x)), "&rest"))
        )
    )

# Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape).
def xal_let_lhs_parts(lhs):
    if (symbolp(lhs) and
        (not (lhs is None)) and
        (not al_eq(lhs, True)) and
        (not al_truthy(xal_rest_sym_p(lhs)))):
        return [lhs, None, None]
    elif (pairp(lhs) and
        al_num_eq(xal_proper_list_len(lhs), 2) and
        symbolp(head(lhs)) and
        (not (head(lhs) is None)) and
        (not al_truthy(xaln_tag_p(lhs, True))) and
        (not al_truthy(xal_rest_sym_p(head(lhs))))):
        return [head(lhs), True, head(tail(lhs))]
    else:
        return None

# Extracts the bound variable symbol from a possibly type-annotated let binding target.
def xal_let_lhs_sym(lhs):
    lp = xal_let_lhs_parts(lhs)
    if (lp is None):
        return None
    else:
        return al_at(lp, 0)

# Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers.
def xal_let_binds_no_dup_p(binds, seen):
    if (binds is None):
        return True
    else:
        b = head(binds)
        vs = (xal_let_lhs_sym(head(b)) if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)) else None)
        if (vs is None):
            return None
        else:
            key = string_downcase(str(vs))
            if (key in seen):
                return None
            else:
                return xal_let_binds_no_dup_p(tail(binds), map_put(seen, key, True))

# Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types).
def xal_aval_guard_supported_p(ty):
    if (ty is None):
        return True
    elif symbolp(ty):
        s = xal_unbang_type_str(ty)
        return al_bool((not (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "slice") or al_equal(s, "future"))))
    elif (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and symbolp(head(ty))):
        s = xal_unbang_type_str(head(ty))
        args = tail(ty)
        if (al_equal(s, "fn") or al_equal(s, "function") or al_equal(s, "values") or al_equal(s, "future")):
            return None
        elif al_equal(s, "?"):
            return (xal_aval_guard_supported_p(head(args)) if pairp(args) else None)
        elif al_equal(s, "pid"):
            return (
                (xal_aval_guard_supported_p(head(args)) if (tail(args) is None) else None)
                if pairp(args)
                else None
            )
        elif al_equal(s, "or"):
            return (xal_opt_types_aval_guard_supported_p(args) if (xal_proper_list_len(args) >= 2) else None)
        elif al_equal(s, "tuple"):
            return True
        elif al_equal(s, "struct"):
            return (xal_aval_guard_supported_p(head(args)) if pairp(args) else None)
        else:
            return True
    else:
        return None

# Checks `AVal` runtime type-guard coverage across a list of optional type expressions.
def xal_opt_types_aval_guard_supported_p(tys):
    if (tys is None):
        return True
    elif ((head(tys) is None) or al_truthy(xal_aval_guard_supported_p(head(tys)))):
        return xal_opt_types_aval_guard_supported_p(tail(tys))
    else:
        return None

# Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let*/par-let form.
def xal_valid_let_binds_eff_p(binds, tmap, epset):
    if (binds is None):
        return True
    elif (not pairp(binds)):
        return None
    else:
        b = head(binds)
        if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)):
            lp = xal_let_lhs_parts(head(b))
            if ((not (lp is None)) and
                ((al_at(lp, 1) is None) or
                    (al_truthy(xal_type_expr_p_with_eff(al_at(lp, 2), tmap, epset, True, True)) and
                        al_truthy(xal_type_pure_ok_p(al_at(lp, 2))) and
                        (not al_truthy(xal_t21c_type_has_lin_p(al_at(lp, 2))))))):
                return xal_valid_let_binds_eff_p(tail(binds), tmap, epset)
            else:
                return None
        else:
            return None

# Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T).
def xal_mv_binder_syms(bnds, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        vs = xal_let_lhs_sym(head(bnds))
        return xal_mv_binder_syms(tail(bnds), (acc if (vs is None) else cons(vs, acc)))

# Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations.
def xal_valid_mv_binders_p(bnds, tmap, epset, seen):
    if (bnds is None):
        return True
    elif (not pairp(bnds)):
        return None
    else:
        lp = xal_let_lhs_parts(head(bnds))
        if (lp is None):
            return None
        else:
            key = string_downcase(str(al_at(lp, 0)))
            if ((not (key in seen)) and
                ((al_at(lp, 1) is None) or
                    (al_truthy(xal_type_expr_p_with_eff(al_at(lp, 2), tmap, epset, None, True)) and
                        al_truthy(xal_type_pure_ok_p(al_at(lp, 2))) and
                        (not al_truthy(xal_t21c_type_has_lin_p(al_at(lp, 2))))))):
                return xal_valid_mv_binders_p(tail(bnds), tmap, epset, map_put(seen, key, True))
            else:
                return None

# Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types.
def xal_parse_lambda_params_loop(ps, seen, names, types):
    if (ps is None):
        return cons(True, [reverse(names), reverse(types), None, None, None])
    elif (not pairp(ps)):
        return cons(None, None)
    elif al_truthy(xal_rest_sym_p(head(ps))):
        if (pairp(tail(ps)) and (tail(tail(ps)) is None)):
            lp = xal_let_lhs_parts(head(tail(ps)))
            if ((lp is None) or
                (al_truthy(al_at(lp, 1)) and
                    ((al_at(lp, 2) is None) or al_eq(al_at(lp, 2), True) or al_eq(al_at(lp, 2), sym("_"))))):
                return cons(None, None)
            else:
                key = string_downcase(str(al_at(lp, 0)))
                if (key in seen):
                    return cons(None, None)
                else:
                    return cons(
                        True,
                        [
                            reverse(names),
                            reverse(types),
                            True,
                            al_at(lp, 0),
                            (al_at(lp, 2) if al_truthy(al_at(lp, 1)) else None)
                        ]
                    )
        else:
            return cons(None, None)
    else:
        lp = xal_let_lhs_parts(head(ps))
        if ((lp is None) or
            (al_truthy(al_at(lp, 1)) and
                ((al_at(lp, 2) is None) or al_eq(al_at(lp, 2), True) or al_eq(al_at(lp, 2), sym("_"))))):
            return cons(None, None)
        else:
            key = string_downcase(str(al_at(lp, 0)))
            if (key in seen):
                return cons(None, None)
            else:
                return xal_parse_lambda_params_loop(tail(ps), map_put(seen, key, True), cons(al_at(lp, 0), names), cons((al_at(lp, 2) if al_truthy(al_at(lp, 1)) else None), types))

# Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax.
def xal_parse_lambda_form(expr):
    if (pairp(expr) and
        al_truthy(xal_proper_list_p(expr)) and
        al_eq(head(expr), sym("lambda")) and
        (xal_proper_list_len(expr) >= 3) and
        al_truthy(xal_proper_list_p(head(tail(expr))))):
        pr = xal_parse_lambda_params_loop(head(tail(expr)), {}, None, None)
        if (head(pr) is None):
            return None
        else:
            pi = tail(pr)
            params = al_at(pi, 0)
            ptypes = al_at(pi, 1)
            has_rest = al_at(pi, 2)
            rname = al_at(pi, 3)
            rty = al_at(pi, 4)
            rest = tail(tail(expr))
            if (pairp(rest) and al_truthy(xal_arrow_sym_p(head(rest)))):
                if (pairp(tail(rest)) and pairp(tail(tail(rest)))):
                    return [params, ptypes, True, head(tail(rest)), tail(tail(rest)), has_rest, rname, rty]
                else:
                    return None
            elif pairp(rest):
                return [params, ptypes, None, None, rest, has_rest, rname, rty]
            else:
                return None
    else:
        return None

# Ensures every clause in a cond form is a non-empty proper list.
def xal_valid_clauses_p(clauses):
    if (clauses is None):
        return True
    elif (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl))):
            return xal_valid_clauses_p(tail(clauses))
        else:
            return None

# Records a bindable symbol in the lexical-scope map while ignoring nil and t constants.
def xal_pure_add_sym(s: Any, bnd: XalSymSet) -> XalSymSet:
    if (symbolp(s) and (not (s is None)) and (not al_eq(s, True))):
        return map_put(bnd, s, True)
    else:
        return bnd

# Inserts a list of parameter or binder symbols into the purity checker's lexical environment.
def xal_pure_add_syms(syms: list[Any], bnd: XalSymSet) -> XalSymSet:
    if (syms is None):
        return bnd
    else:
        return xal_pure_add_syms(tail(syms), xal_pure_add_sym(head(syms), bnd))

# Extends the lexical environment with pattern variables from a list of match sub-patterns.
def xal_pure_add_pat_vars_list(pats, bnd, vmap):
    if (pats is None):
        return bnd
    else:
        return xal_pure_add_pat_vars_list(tail(pats), xal_pure_add_pat_vars(head(pats), bnd, vmap), vmap)

# Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
# are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
def xal_pure_add_pat_vars(pat, bnd, vmap):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return bnd
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or
            ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return bnd
        else:
            return map_put(bnd, pat, True)
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        if (al_truthy(xaln_tag_p(pat, sym("quote"))) or al_eq(head(pat), sym("__xa_vec_lit"))):
            return bnd
        else:
            return xal_pure_add_pat_vars_list(tail(pat), bnd, vmap)
    else:
        return bnd

# Pushes a list of expressions paired with a shared lexical environment onto the purity worklist.
def xal_pure_push(exprs, bnd, stk):
    if (exprs is None):
        return stk
    else:
        return xal_pure_push(tail(exprs), bnd, cons(cons(head(exprs), bnd), stk))

# The native comparator first checks object identity and raises on deep trees.
# A bounded query with only exact scalar leaves is independent of either case.
# Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
# Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
def xal_key_parts_size(args, bnd, budget):
    if (args is None):
        return 0
    elif ((budget <= 0) or (not pairp(args))):
        return None
    else:
        n = xal_key_size(head(args), bnd, budget)
        if (n is None):
            return None
        else:
            rest = xal_key_parts_size(tail(args), bnd, al_wrap((budget - n)))
            if (rest is None):
                return None
            else:
                return al_wrap((n + rest))

# Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality.
def xal_key_size(expr, bnd, budget):
    if (budget <= 0):
        return None
    elif ((expr is None) or al_eq(expr, True) or stringp(expr)):
        return 1
    elif numberp(expr):
        if al_truthy(xal_is_int_str(str(expr))):
            return 1
        else:
            return None
    elif symbolp(expr):
        n = bnd.get(expr)
        if (numberp(n) and (n <= budget)):
            return n
        else:
            return None
    elif (not pairp(expr)):
        return None
    elif (al_truthy(xaln_tag_p(expr, sym("quote"))) and
        al_num_eq(xal_proper_list_len(expr), 2) and
        (symbolp(head(tail(expr))) or stringp(head(tail(expr))) or (head(tail(expr)) is None))):
        return 1
    elif ((not (head(expr) in bnd)) and
        al_truthy(member(head(expr), [sym("map"), sym("vec"), sym("list"), sym("cons")]))):
        n = xal_key_parts_size(tail(expr), bnd, al_wrap((budget - 1)))
        if (n is None):
            return None
        else:
            return al_wrap((n + 1))
    else:
        return None

# Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check.
def xal_map_literal_keys_ok(args, bnd):
    if (args is None):
        return True
    else:
        return (
            (
                (
                    xal_map_literal_keys_ok(tail(tail(args)), bnd)
                    if al_truthy(xal_key_size(head(args), bnd, 64))
                    else None
                )
                if pairp(tail(args))
                else None
            )
            if pairp(args)
            else None
        )

# Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree.
def xal_verified_keys_p(expr, bnd):
    hd = head(expr)
    if al_eq(hd, sym("map")):
        return xal_map_literal_keys_ok(tail(expr), bnd)
    elif al_truthy(member(
        hd,
        [
            sym("get"),
            sym("map-get"),
            sym("get-or"),
            sym("map-get-or"),
            sym("put"),
            sym("map-put"),
            sym("has"),
            sym("map-has"),
            sym("del"),
            sym("map-del")
        ]
    )):
        return (xal_key_size(nth(2, expr), bnd, 64) if pairp(tail(tail(expr))) else None)
    elif al_truthy(member(hd, [sym("member"), sym("assoc")])):
        return (xal_key_size(head(tail(expr)), bnd, 64) if pairp(tail(expr)) else None)
    else:
        return True

# Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards.
def xal_key_refine_then(test, bnd):
    if (pairp(test) and
        al_num_eq(xal_proper_list_len(test), 2) and
        al_truthy(member(head(test), [sym("symbolp"), sym("stringp")])) and
        (not (head(test) in bnd)) and
        symbolp(head(tail(test))) and
        (head(tail(test)) in bnd)):
        return map_put(bnd, head(tail(test)), 1)
    else:
        return bnd

# Queues let/let* initializer expressions and propagates bounded key sizes into the body scope.
def xal_pure_push_let_loop(binds, eval_bnd, body_bnd, seq_p, rvals):
    if (binds is None):
        return cons(rvals, body_bnd)
    else:
        b = head(binds)
        vsym = xal_let_lhs_sym(head(b))
        rvals1 = cons(cons(head(tail(b)), eval_bnd), rvals)
        size = xal_key_size(head(tail(b)), eval_bnd, 64)
        body_bnd1 = (
            map_put(body_bnd, vsym, (size if al_truthy(size) else True))
            if (symbolp(vsym) and (not (vsym is None)) and (not al_eq(vsym, True)))
            else body_bnd
        )
        return xal_pure_push_let_loop(tail(binds), (body_bnd1 if al_truthy(seq_p) else eval_bnd), body_bnd1, seq_p, rvals1)

# Schedules let/let*/par-let initializers and body forms in evaluation order for the purity verifier.
def xal_pure_push_let(binds, body, bnd, seq_p, rem):
    lr = xal_pure_push_let_loop(binds, bnd, bnd, seq_p, None)
    rvals = head(lr)
    body_bnd = tail(lr)
    stk1 = xal_pure_push(reverse(body), body_bnd, rem)
    return xal_rev_append(rvals, stk1)

# Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right.
def xal_pure_push_cond_clauses_rev(rclauses, bnd, stk):
    if (rclauses is None):
        return stk
    else:
        cl = head(rclauses)
        return xal_pure_push_cond_clauses_rev(tail(rclauses), bnd, (xal_pure_push(reverse(cl), bnd, stk) if pairp(cl) else stk))

# Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions.
def xal_pure_push_case_clauses_rev(rclauses, bnd, stk):
    if (rclauses is None):
        return stk
    else:
        cl = head(rclauses)
        return xal_pure_push_case_clauses_rev(tail(rclauses), bnd, (xal_pure_push(reverse(tail(cl)), bnd, stk) if (pairp(cl) and pairp(tail(cl))) else stk))

# Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings.
def xal_pure_push_match_clauses_rev(rclauses, bnd, vmap, stk):
    if (rclauses is None):
        return cons(True, stk)
    else:
        sr = xal_split_match_clause(head(rclauses))
        if (al_at(sr, 0) is None):
            return cons(None, None)
        else:
            arm_bnd = xal_pure_add_pat_vars(al_at(sr, 1), bnd, vmap)
            stk1 = xal_pure_push(reverse(al_at(sr, 4)), arm_bnd, stk)
            stk2 = (cons(cons(al_at(sr, 3), arm_bnd), stk1) if al_truthy(al_at(sr, 2)) else stk1)
            return xal_pure_push_match_clauses_rev(tail(rclauses), bnd, vmap, stk2)

# Check lambda applications and special call heads before inspecting the argument worklist.
# local
def xal_check_pure_call_head(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset):
    if (pairp(hd) and al_eq(head(hd), sym("lambda"))):
        li = xal_parse_lambda_form(hd)
        if (li is None):
            return cons(None, ("purity violation in " + ctx + ": malformed or invalid lambda application"))
        elif al_truthy(al_at(li, 5)):
            if ((not (al_at(li, 7) is None)) and
                (not al_truthy(xal_rest_list_type_p(al_at(li, 7), tmap, epset)))):
                return cons(None, ("Type error: invalid &rest parameter type in lambda in " + ctx))
            else:
                return cons(
                    None,
                    ("Lean verify error: variadic &rest parameter in lambda in " + ctx + " is unsupported in pure Lean extraction")
                )
        elif (al_truthy(xal_proper_list_p(tail(expr))) and
            al_num_eq(xal_proper_list_len(tail(expr)), xal_proper_list_len(al_at(li, 0))) and
            al_truthy(xal_check_opt_types_valid_eff_p(al_at(li, 1), tmap, epset, None, True)) and
            al_truthy(xal_opt_types_pure_ok_p(al_at(li, 1))) and
            al_truthy(xal_opt_types_aval_guard_supported_p(al_at(li, 1))) and
            ((al_at(li, 2) is None) or
                (al_truthy(xal_type_expr_p_with_eff(al_at(li, 3), tmap, epset, None, True)) and
                    al_truthy(xal_type_pure_ok_p(al_at(li, 3))) and
                    al_truthy(xal_aval_guard_supported_p(al_at(li, 3)))))):
            body_bnd = xal_pure_add_syms(al_at(li, 0), bnd)
            stk1 = xal_pure_push(reverse(al_at(li, 4)), body_bnd, rem)
            stk2 = xal_pure_push(reverse(tail(expr)), bnd, stk1)
            return xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed or invalid lambda application"))
    elif (not symbolp(hd)):
        return cons(None, ("purity violation in " + ctx + ": non-symbol call head"))
    elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
        return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
    elif al_truthy(xal_impure_op_p(hd)):
        return cons(None, ("purity violation in " + ctx + ": forbidden impure form (" + str(hd) + " ...)"))
    elif al_eq(hd, sym("lambda")):
        li = xal_parse_lambda_form(expr)
        if (li is None):
            return cons(None, ("purity violation in " + ctx + ": malformed or invalid lambda form"))
        elif al_truthy(al_at(li, 5)):
            if ((not (al_at(li, 7) is None)) and
                (not al_truthy(xal_rest_list_type_p(al_at(li, 7), tmap, epset)))):
                return cons(None, ("Type error: invalid &rest parameter type in lambda in " + ctx))
            else:
                return cons(
                    None,
                    ("Lean verify error: variadic &rest parameter in lambda in " + ctx + " is unsupported in pure Lean extraction")
                )
        elif (al_truthy(xal_check_opt_types_valid_eff_p(al_at(li, 1), tmap, epset, None, True)) and
            al_truthy(xal_opt_types_pure_ok_p(al_at(li, 1))) and
            al_truthy(xal_opt_types_aval_guard_supported_p(al_at(li, 1))) and
            ((al_at(li, 2) is None) or
                (al_truthy(xal_type_expr_p_with_eff(al_at(li, 3), tmap, epset, None, True)) and
                    al_truthy(xal_type_pure_ok_p(al_at(li, 3))) and
                    al_truthy(xal_aval_guard_supported_p(al_at(li, 3)))))):
            body_bnd = xal_pure_add_syms(al_at(li, 0), bnd)
            stk1 = xal_pure_push(reverse(al_at(li, 4)), body_bnd, rem)
            return xal_check_expr_pure_loop(stk1, ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed or invalid lambda form"))
    else:
        return xal_check_pure_call_forms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)

# Validate structured forms and extend the worklist with their scoped subexpressions.
# local
def xal_check_pure_call_forms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset):
    if (al_eq(hd, sym("if")) and al_num_eq(xal_proper_list_len(expr), 4)):
        test = head(tail(expr))
        return xal_check_expr_pure_loop(cons(
            cons(test, bnd),
            cons(cons(nth(2, expr), xal_key_refine_then(test, bnd)), cons(cons(nth(3, expr), bnd), rem))
        ), ctx, allowed, effects, vmap, tmap, epset)
    elif (al_eq(hd, sym("map")) and
        ((sym("make-map") in bnd) or
            (sym("map-put") in bnd) or
            ((not (effects is None)) and (sym("make-map") in effects)) or
            ((not (effects is None)) and (sym("map-put") in effects)))):
        return cons(None, ("Lean verify error: shadowed map constructor in " + ctx))
    elif (not al_truthy(xal_verified_keys_p(expr, bnd))):
        return cons(
            None,
            ("Lean verify error: unbounded or identity-sensitive key in " + ctx + " (" + str(hd) + ")")
        )
    elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
        if (al_truthy(xal_proper_list_p(expr)) and
            (xal_proper_list_len(expr) >= 3) and
            al_truthy(xal_valid_let_binds_eff_p(head(tail(expr)), tmap, epset)) and
            (al_eq(hd, sym("let*")) or al_truthy(xal_let_binds_no_dup_p(head(tail(expr)), {})))):
            return xal_check_expr_pure_loop(xal_pure_push_let(head(tail(expr)), tail(tail(expr)), bnd, al_eq(hd, sym("let*")), rem), ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed or duplicate " + str(hd) + " bindings"))
    elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
        if (al_truthy(xal_proper_list_p(expr)) and
            (xal_proper_list_len(expr) >= 4) and
            al_truthy(xal_proper_list_p(head(tail(expr)))) and
            al_truthy(xal_valid_mv_binders_p(head(tail(expr)), tmap, epset, {}))):
            prod = nth(2, expr)
            body_bnd = xal_pure_add_syms(xal_mv_binder_syms(head(tail(expr)), None), bnd)
            stk1 = xal_pure_push(reverse(tail(tail(tail(expr)))), body_bnd, rem)
            stk2 = (
                xal_pure_push(reverse(tail(prod)), bnd, stk1)
                if (pairp(prod) and
                    al_truthy(xaln_tag_p(prod, sym("values"))) and
                    al_truthy(xal_proper_list_p(prod)))
                else cons(cons(prod, bnd), stk1)
            )
            return xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed " + str(hd) + " form"))
    elif (al_eq(hd, sym("values")) and (not al_num_eq(xal_proper_list_len(tail(expr)), 1))):
        return cons(
            None,
            ("unsupported in verified model in " + ctx + ": (values ...) with " + str(xal_proper_list_len(tail(expr))) + " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)")
        )
    elif al_eq(hd, sym("cond")):
        if (al_truthy(xal_proper_list_p(expr)) and al_truthy(xal_valid_clauses_p(tail(expr)))):
            return xal_check_expr_pure_loop(xal_pure_push_cond_clauses_rev(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed cond clauses"))
    elif (al_eq(hd, sym("case")) and
        al_truthy(xal_proper_list_p(expr)) and
        al_truthy(xal_case_bare_vec_key_p(tail(expr)))):
        return cons(
            None,
            ("Lean verify error: bare vector case key in " + ctx + " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element" + " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)")
        )
    elif al_eq(hd, sym("case")):
        if (al_truthy(xal_proper_list_p(expr)) and
            (xal_proper_list_len(expr) >= 2) and
            al_truthy(xal_valid_case_clauses_p(tail(tail(expr)), None))):
            scrut = head(tail(expr))
            stk1 = xal_pure_push_case_clauses_rev(reverse(tail(tail(expr))), bnd, rem)
            return xal_check_expr_pure_loop(cons(cons(scrut, bnd), stk1), ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed case form"))
    elif al_eq(hd, sym("match")):
        if (al_truthy(xal_proper_list_p(expr)) and
            (xal_proper_list_len(expr) >= 2) and
            al_truthy(xal_proper_list_p(tail(tail(expr))))):
            scrut = head(tail(expr))
            mr = xal_pure_push_match_clauses_rev(reverse(tail(tail(expr))), bnd, vmap, rem)
            if (head(mr) is None):
                return cons(None, ("purity violation in " + ctx + ": malformed match clause (check :when guard and body)"))
            else:
                return xal_check_expr_pure_loop(cons(cons(scrut, bnd), tail(mr)), ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": malformed match form"))
    else:
        return xal_check_pure_regular_call(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)

# Reject unmodelled or effectful calls and enqueue arguments of recognized calls.
# local
def xal_check_pure_regular_call(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset):
    if ((not (effects is None)) and (hd in effects)):
        return cons(
            None,
            ("purity violation in " + ctx + ": pure code cannot call effectful function " + str(hd) + " (" + effects.get(hd) + ")")
        )
    elif (al_truthy(xal_unmodeled_bytes_p(hd)) and (not (hd in bnd))):
        return cons(None, ("No Lean model for native primitive " + str(hd) + " in " + ctx))
    elif (al_eq(hd, sym("ffi-callback")) and (not (hd in bnd))):
        return cons(
            None,
            ("purity violation in " + ctx + ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi")
        )
    elif (al_truthy(xal_proper_list_p(tail(expr))) and
        al_truthy(xal_pure_builtin_p(hd)) and
        (not (hd in bnd)) and
        (not ((not (allowed is None)) and (hd in allowed))) and
        al_truthy(xal_builtin_arity_problem(hd, tail(expr)))):
        return cons(None, xal_builtin_arity_problem(hd, tail(expr)))
    elif (al_truthy(xal_pure_special_p(hd)) or
        al_truthy(xal_pure_builtin_p(hd)) or
        al_truthy(xal_t18_contract_head_p(hd)) or
        al_truthy(xal_t18a_expr_head_p(hd)) or
        ((not (allowed is None)) and (hd in allowed))):
        if al_truthy(xal_proper_list_p(tail(expr))):
            return xal_check_expr_pure_loop(xal_pure_push(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset)
        else:
            return cons(None, ("purity violation in " + ctx + ": improper call form (" + str(hd) + " ...)"))
    else:
        return cons(None, ("purity violation in " + ctx + ": disallowed or unmodeled op (" + str(hd) + " ...)"))

# Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist.
def xal_check_expr_pure_loop(stk, ctx, allowed, effects, vmap, tmap, epset):
    if (stk is None):
        return cons(True, None)
    else:
        item = head(stk)
        expr = head(item)
        bnd = tail(item)
        rem = tail(stk)
        if vecp(expr):
            return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
        elif (not pairp(expr)):
            if ((not symbolp(expr)) or (expr is None) or al_eq(expr, True) or (expr in bnd)):
                return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
            elif ((not (vmap is None)) and (expr in vmap) and (al_at(vmap.get(expr), 2) is None)):
                return cons(
                    None,
                    ("Lean verify error: bare nullary constructor " + str(expr) + " is a function value at runtime (write (" + str(expr) + ") to construct it)")
                )
            elif (al_truthy(xal_impure_op_p(expr)) or ((not (effects is None)) and (expr in effects))):
                return cons(None, ("Lean verify error: effectful op/function cannot be used as value: " + str(expr)))
            elif al_truthy(xal_pure_special_p(expr)):
                return cons(None, ("Lean verify error: special form cannot be used as value: " + str(expr)))
            elif al_truthy(xal_unmodeled_bytes_p(expr)):
                return cons(None, ("No Lean model for native primitive " + str(expr) + " in " + ctx))
            elif ((((not (allowed is None)) and (expr in allowed)) or al_truthy(xal_pure_builtin_p(expr))) and
                (not ((not (vmap is None)) and (expr in vmap) and (al_at(vmap.get(expr), 2) is None)))):
                return cons(None, ("Lean verify error: first-class function value is unsupported: " + str(expr)))
            elif al_truthy(xal_known_type_sym_p(expr)):
                return cons(
                    None,
                    ("Lean verify error: unbound variable " + str(expr) + " in " + ctx + " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)")
                )
            else:
                return xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
        else:
            hd = head(expr)
            return xal_check_pure_call_head(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)

# Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec).
def xal_bang_base_p(s):
    return (
        al_equal(s, "vec") or
        (
            al_equal(s, "map") or
            (
                al_equal(s, "i64-vec") or
                (
                    al_equal(s, "f64-vec") or
                    (
                        al_equal(s, "f32-vec") or
                        (al_equal(s, "i32-vec") or (al_equal(s, "u8-vec") or al_equal(s, "strbuf")))
                    )
                )
            )
        )
    )

# Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax.
# local
def xal_packed_vec_base_p(s: str) -> bool:
    return (
        al_equal(s, "i64-vec") or
        (
            al_equal(s, "i32-vec") or
            (al_equal(s, "u8-vec") or (al_equal(s, "f64-vec") or al_equal(s, "f32-vec")))
        )
    )

# Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576.
# local
def xal_vec_len_lit_p(n) -> bool:
    return (
        (
            ((al_bool((n >= 0)) and al_bool((n <= 1048576))) if al_truthy(xal_is_int_str(str(n))) else None)
            if (not f64p(n))
            else None
        )
        if numberp(n)
        else None
    )

# Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise.
# local
def xal_packed_vec_type_len(ty):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        al_num_eq(xal_proper_list_len(ty), 2) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        (not al_eq(head(ty), True)) and
        al_truthy(xal_packed_vec_base_p(xal_unbang_type_str(head(ty)))) and
        al_truthy(xal_vec_len_lit_p(head(tail(ty))))):
        return head(tail(ty))
    else:
        return None

# Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise.
# local
def xal_vec_type_len(ty):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        al_num_eq(xal_proper_list_len(ty), 3) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        (not al_eq(head(ty), True)) and
        al_equal(xal_unbang_type_str(head(ty)), "vec") and
        al_truthy(xal_vec_len_lit_p(nth(2, ty)))):
        return nth(2, ty)
    else:
        return xal_packed_vec_type_len(ty)

# Lowercases a type name and strips a valid leading linear-ownership '!' sigil.
def xal_unbang_type_str(sym_2):
    s = string_downcase((str(sym_2) if symbolp(sym_2) else sym_2))
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        base = al_sub(s, 1, al_len(s))
        if al_truthy(xal_bang_base_p(base)):
            return base
        else:
            return s
    else:
        return s

# Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures).
def xal_known_type_sym_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        s = xal_unbang_type_str(sym_2)
        return (
            True
            if al_equal(s, "i64")
            else (
                True
                if al_equal(s, "int")
                else (
                    True
                    if al_equal(s, "integer")
                    else (
                        True
                        if al_equal(s, "fixnum")
                        else (
                            True
                            if al_equal(s, "num")
                            else (
                                True
                                if al_equal(s, "number")
                                else (
                                    True
                                    if al_equal(s, "f64")
                                    else (
                                        True
                                        if al_equal(s, "float")
                                        else (
                                            True
                                            if al_equal(s, "bool")
                                            else (
                                                True
                                                if al_equal(s, "boolean")
                                                else (
                                                    True
                                                    if al_equal(s, "str")
                                                    else (
                                                        True
                                                        if al_equal(s, "string")
                                                        else (
                                                            True
                                                            if al_equal(s, "sym")
                                                            else (
                                                                True
                                                                if al_equal(s, "symbol")
                                                                else (
                                                                    True
                                                                    if al_equal(s, "slice")
                                                                    else (
                                                                        True
                                                                        if al_equal(s, "f64-vec")
                                                                        else (
                                                                            True
                                                                            if al_equal(s, "i64-vec")
                                                                            else (
                                                                                True
                                                                                if al_equal(s, "f32-vec")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(s, "i32-vec")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(s, "u8-vec")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(s, "vec")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(s, "vector")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(s, "pvec")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(s, "map")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(s, "pid")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(s, "any")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(s, "val")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(s, "strbuf")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(s, "list")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(s, "pair")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(s, "fn")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(s, "function")
                                                                                                                                        else (True if al_equal(s, "future") else xal_t15_rec_sym_ok_p(s))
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
            )
        )

# Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
# and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
# `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
# Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
# the exact arbitrary-precision `int`, which carries no fix61 range).
def xal_i64_type_p(ty):
    if ((ty is None) or (not symbolp(ty))):
        return None
    else:
        s = xal_unbang_type_str(ty)
        return (al_equal(s, "i64") or al_equal(s, "fixnum"))

# Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`).
def xal_int_exact_type_p(ty):
    if ((ty is None) or (not symbolp(ty))):
        return None
    else:
        s = xal_unbang_type_str(ty)
        return (al_equal(s, "int") or al_equal(s, "integer"))

# Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64.
def xal_num_type_p(ty):
    if ((ty is None) or (not symbolp(ty))):
        return None
    else:
        s = xal_unbang_type_str(ty)
        return (al_equal(s, "num") or al_equal(s, "number"))

# Tests whether a type annotation denotes an IEEE-754 float (f64 or float).
def xal_f64_type_p(ty):
    if ((ty is None) or (not symbolp(ty))):
        return None
    else:
        s = xal_unbang_type_str(ty)
        return (al_equal(s, "f64") or al_equal(s, "float"))

# Detects all-i64 field type lists used for raw-i64 struct detection.
def xal_all_i64_types_p(ftypes: list[Any]) -> bool:
    return xal_list_all_p((lambda ty: xal_i64_type_p(ty)), ftypes)

# Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields).
def xal_struct_raw_i64_p(srec):
    ftypes = al_at(srec, 2)
    has_t = al_at(srec, 3)
    tparams = al_at(srec, 4)
    eparams = (al_at(srec, 5) if (al_len(srec) >= 6) else None)
    return (
        (
            (
                (
                    (xal_all_i64_types_p(ftypes) if (xal_proper_list_len(ftypes) <= 6) else None)
                    if pairp(ftypes)
                    else None
                )
                if (eparams is None)
                else None
            )
            if (tparams is None)
            else None
        )
        if al_truthy(has_t)
        else None
    )

# Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields).
def xal_struct_raw_f64_p(srec):
    ftypes = al_at(srec, 2)
    has_t = al_at(srec, 3)
    tparams = al_at(srec, 4)
    eparams = (al_at(srec, 5) if (al_len(srec) >= 6) else None)
    return (
        (
            (
                (
                    (
                        xal_list_all_p((lambda ty: xal_f64_type_p(ty)), ftypes)
                        if (xal_proper_list_len(ftypes) <= 6)
                        else None
                    )
                    if pairp(ftypes)
                    else None
                )
                if (eparams is None)
                else None
            )
            if (tparams is None)
            else None
        )
        if al_truthy(has_t)
        else None
    )

# Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104).
def xal_struct_guard_pred(sn, srec):
    if al_truthy(xal_t21a_nt_srec_p(srec)):
        return xal_t21a_nt_guard_pred(srec)
    else:
        tag = xal_lean_str(("__struct_" + str(sn)))
        nf = str(xal_proper_list_len(al_at(srec, 1)))
        if al_truthy(xal_struct_raw_i64_p(srec)):
            return ("(aIsRawStruct 0 " + tag + " " + nf + ")")
        elif al_truthy(xal_struct_raw_f64_p(srec)):
            return ("(aIsRawStruct 1 " + tag + " " + nf + ")")
        else:
            return ("(aIsBoxedStruct " + tag + " " + nf + ")")

# Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`.
def xal_unwrap_opt_type(ty, is_opt):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(xal_unbang_type_str(head(ty)), "?") and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None)):
        return xal_unwrap_opt_type(head(tail(ty)), True)
    else:
        return cons(is_opt, ty)

# Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`.
def xal_unwrap_struct_type(ty, tenv):
    if (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_equal(xal_unbang_type_str(head(ty)), "struct") and
        pairp(tail(ty)) and
        (tail(tail(ty)) is None) and
        symbolp(head(tail(ty))) and
        al_truthy((
            lambda nm, smap, dmap:
                (
                    (al_bool((not (smap is None))) and al_bool((nm in smap))) or
                    (al_bool((not (dmap is None))) and al_bool((nm in dmap)))
                )
        )(head(tail(ty)), xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))):
        return head(tail(ty))
    else:
        return ty

# Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards.
def xal_fn_i64_guard(d, bstr, tenv):
    pnames = xal_list_map((lambda p: xal_lean_var(p)), al_at(d, 1))
    rbody = xal_aval_wrap_ret_guard_def(al_at(d, 4), bstr, tenv)
    return xal_aval_wrap_params_guards(pnames, al_at(d, 3), rbody, tenv, None)

# Wraps a constructor or struct body expression with AOT-faithful runtime field type guards.
def xal_field_conds(ftypes, names, body, tenv, allow_big):
    return xal_aval_wrap_params_guards(names, ftypes, body, tenv, allow_big)

# data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation.
def xal_data_ctor_wrap(tag: str, ftypes: list[Any], es: XalStrList, tenv) -> str:
    names = xal_data_ctor_names(xal_proper_list_len(es), 1, None)
    elems = cons(("AVal.err " + xal_lean_str(tag)), names)
    vecs = ("(AVal.vec [" + xal_join(elems, ", ") + "])")
    inner = xal_field_conds(ftypes, names, vecs, tenv, None)
    return ("(" + xal_data_ctor_lets(names, es) + inner + ")")

# Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once.
def xal_data_ctor_names(n: int, i: int, acc: XalStrList) -> XalStrList:
    if (i > n):
        return reverse(acc)
    else:
        return xal_data_ctor_names(n, al_wrap((i + 1)), cons(("__xg" + str(i)), acc))

# Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector.
def xal_data_ctor_lets(names: XalStrList, es: XalStrList) -> str:
    if (names is None):
        return ""
    else:
        return ("let " + head(names) + " := " + head(es) + "; " + xal_data_ctor_lets(tail(names), tail(es)))

# Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations.
def xal_parse_param_list_loop(ps, allow_rest, names, types, has_t, preqs):
    if (ps is None):
        return cons(True, [reverse(names), reverse(types), has_t, reverse(preqs), None, None, None])
    elif (not pairp(ps)):
        return cons(None, None)
    else:
        p = head(ps)
        if al_truthy(xal_rest_sym_p(p)):
            if (al_truthy(allow_rest) and pairp(tail(ps)) and (tail(tail(ps)) is None)):
                rp = head(tail(ps))
                if (symbolp(rp) and
                    (not (rp is None)) and
                    (not al_eq(rp, True)) and
                    (not al_truthy(xal_rest_sym_p(rp)))):
                    return cons(True, [reverse(names), reverse(types), has_t, reverse(preqs), True, rp, None])
                elif (pairp(rp) and
                    al_truthy(xal_proper_list_p(rp)) and
                    al_num_eq(xal_proper_list_len(rp), 2) and
                    symbolp(head(rp)) and
                    (not (head(rp) is None)) and
                    (not al_eq(head(rp), True)) and
                    (not al_truthy(xal_rest_sym_p(head(rp)))) and
                    (not (head(tail(rp)) is None)) and
                    (not al_eq(head(tail(rp)), True)) and
                    (not al_eq(head(tail(rp)), sym("_")))):
                    return cons(True, [reverse(names), reverse(types), True, reverse(preqs), True, head(rp), head(tail(rp))])
                else:
                    return cons(None, None)
            else:
                return cons(None, None)
        elif symbolp(p):
            return xal_parse_param_list_loop(tail(ps), allow_rest, cons(p, names), cons(None, types), has_t, preqs)
        elif (pairp(p) and
            al_num_eq(xal_proper_list_len(p), 2) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            (not al_truthy(xal_rest_sym_p(head(p))))):
            return xal_parse_param_list_loop(tail(ps), allow_rest, cons(head(p), names), cons(head(tail(p)), types), True, preqs)
        elif (pairp(p) and
            al_num_eq(xal_proper_list_len(p), 3) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            (not al_truthy(xal_rest_sym_p(head(p))))):
            return xal_parse_param_list_loop(tail(ps), allow_rest, cons(head(p), names), cons(head(tail(p)), types), True, cons(nth(2, p), preqs))
        else:
            return cons(None, None)

# Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted.
def xal_parse_param_list_with(ps, allow_rest):
    return xal_parse_param_list_loop(ps, allow_rest, None, None, None, None)

# Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions.
def xal_parse_param_list(ps):
    return xal_parse_param_list_with(ps, None)

# Recognizes the `->` return-type delimiter symbol in function headers.
def xal_arrow_sym_p(x):
    return (symbolp(x) and al_equal(str(x), "->"))

# Checks whether a form is a symbol starting with `!`, identifying capability annotations.
def xal_sym_bang_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Validates a normalized capability name against Alien's supported effect capabilities.
def xal_cap_name_valid_p(low):
    return (
        al_equal(low, "io") or
        (
            al_equal(low, "fs-ro") or
            (
                al_equal(low, "fs-rw") or
                (
                    al_equal(low, "fs") or
                    (
                        al_equal(low, "net") or
                        (
                            al_equal(low, "exec") or
                            (
                                al_equal(low, "actors") or
                                (
                                    al_equal(low, "jit") or
                                    (al_equal(low, "try") or (al_equal(low, "dyn") or al_equal(low, "ffi")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base).
def xal_eff_var_sym_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        raw = str(sym_2)
        if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
            return None
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            return (
                al_bool((xal_last_slash_loop(low, 0, -1) < 0)) and
                (
                    al_bool((not al_equal(low, "pure"))) and
                    (
                        al_bool((not al_truthy(xal_cap_name_valid_p(low)))) and
                        al_bool((not al_truthy(xal_bang_base_p(low))))
                    )
                )
            )

# Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`).
def xal_eff_has_concrete_cap_p(eff):
    if (eff is None):
        return None
    elif symbolp(eff):
        raw = str(eff)
        return (
            (
                xal_cap_name_valid_p(string_downcase(al_sub(raw, 1, al_len(raw))))
                if al_num_eq(al_at(raw, 0), 33)
                else None
            )
            if (al_len(raw) >= 2)
            else None
        )
    elif pairp(eff):
        return al_or(xal_eff_has_concrete_cap_p(head(eff)), lambda: xal_eff_has_concrete_cap_p(tail(eff)))
    else:
        return None

# Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency).
def xal_type_has_future_p(ty):
    if (ty is None):
        return None
    elif symbolp(ty):
        return al_equal(xal_unbang_type_str(ty), "future")
    elif pairp(ty):
        return al_or(xal_type_has_future_p(head(ty)), lambda: xal_type_has_future_p(tail(ty)))
    else:
        return None

# Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability.
def xal_type_has_impure_fn_p(ty):
    if ((ty is None) or (not pairp(ty))):
        return None
    elif (al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_truthy((lambda s: (al_equal(s, "fn") or al_equal(s, "function")))(xal_unbang_type_str(head(ty)))) and
        al_num_eq(xal_proper_list_len(tail(ty)), 3)):
        return al_or(
            xal_eff_has_concrete_cap_p(nth(3, ty)),
            lambda: al_or(xal_type_has_impure_fn_p(nth(1, ty)), lambda: xal_type_has_impure_fn_p(nth(2, ty)))
        )
    else:
        return al_or(xal_type_has_impure_fn_p(head(ty)), lambda: xal_type_has_impure_fn_p(tail(ty)))

# Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations).
def xal_type_pure_ok_p(ty):
    return (
        al_bool((not al_truthy(xal_type_has_future_p(ty)))) and
        (
            al_bool((not al_truthy(xal_type_has_impure_fn_p(ty)))) and
            al_bool((not al_truthy(xal_eff_has_concrete_cap_p(ty))))
        )
    )

# Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped).
def xal_opt_types_pure_ok_p(tys):
    if (tys is None):
        return True
    elif ((head(tys) is None) or al_truthy(xal_type_pure_ok_p(head(tys)))):
        return xal_opt_types_pure_ok_p(tail(tys))
    else:
        return None

# Verifies pure-type admissibility across all variant field types of a `data` declaration.
def xal_variants_types_pure_ok_p(vs):
    if (vs is None):
        return True
    elif al_truthy(xal_opt_types_pure_ok_p(al_at(head(vs), 2))):
        return xal_variants_types_pure_ok_p(tail(vs))
    else:
        return None

# Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list.
def xal_fn_eff_list_valid_p(xs, epset, allow_any_eff):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        el = head(xs)
        if (not symbolp(el)):
            return None
        else:
            raw = str(el)
            if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
                return None
            else:
                low = string_downcase(al_sub(raw, 1, al_len(raw)))
                if (al_truthy(xal_cap_name_valid_p(low)) or
                    (al_truthy(xal_eff_var_sym_p(el)) and
                        (al_truthy(allow_any_eff) or ((not (epset is None)) and (string_downcase(raw) in epset))))):
                    return xal_fn_eff_list_valid_p(tail(xs), epset, allow_any_eff)
                else:
                    return None

# Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`.
def xal_fn_eff_spec_valid_with_p(eff, epset, allow_any_eff):
    if (eff is None):
        return True
    elif symbolp(eff):
        raw = str(eff)
        if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
            return None
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            return (
                True
                if al_equal(low, "pure")
                else al_or(
                    xal_cap_name_valid_p(low),
                    lambda: (
                        (
                            allow_any_eff
                            if al_truthy(allow_any_eff)
                            else (al_bool((not (epset is None))) and al_bool((string_downcase(raw) in epset)))
                        )
                        if al_truthy(xal_eff_var_sym_p(eff))
                        else None
                    )
                )
            )
    elif (pairp(eff) and al_truthy(xal_proper_list_p(eff))):
        return xal_fn_eff_list_valid_p(eff, epset, allow_any_eff)
    else:
        return None

# Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set.
def xal_fn_eff_spec_valid_p(eff, epset):
    return xal_fn_eff_spec_valid_with_p(eff, epset, None)

# Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding.
def xal_fn_eff_spec_shape_p(eff):
    return xal_fn_eff_spec_valid_with_p(eff, None, True)

# Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list.
def xal_cap_form_p(c0):
    return al_or(xal_sym_bang_p(c0), lambda: (xal_sym_bang_p(head(c0)) if pairp(c0) else None))

# Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars.
def xal_parse_one_cap_with(sym_2, epset):
    if (not symbolp(sym_2)):
        return cons(None, ("Unknown capability annotation: " + str(sym_2)))
    else:
        raw = str(sym_2)
        if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
            return cons(None, ("Unknown capability annotation: " + raw))
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            full_low = string_downcase(raw)
            if al_equal(low, "pure"):
                return cons(None, "Capability error: functions are pure by default; !pure is removed")
            elif al_truthy(xal_cap_name_valid_p(low)):
                return cons(True, cons(sym("concrete"), low))
            elif (al_truthy(xal_eff_var_sym_p(sym_2)) and (not (epset is None)) and (full_low in epset)):
                return cons(True, cons(sym("evar"), full_low))
            elif al_truthy(xal_eff_var_sym_p(sym_2)):
                return cons(None, ("Capability error: undeclared effect variable " + raw))
            else:
                return cons(None, ("Unknown capability annotation: " + raw))

# Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears.
def xal_parse_cap_list_loop_with(xs, epset, hasother, has_concrete, acc):
    if (xs is None):
        if (hasother is None):
            return cons(None, "Unknown capability annotation: empty capability list")
        else:
            return cons(
                True,
                [
                    (sym("effect") if al_truthy(has_concrete) else sym("pure")),
                    None,
                    bytes_concat(reverse(cons(")", acc)))
                ]
            )
    elif (not pairp(xs)):
        return cons(None, "Unknown capability annotation: invalid capability list")
    else:
        return xal_let_ok((pr(xal_parse_one_cap_with(head(xs), epset)))(), (
            lambda sep:
                (
                    lambda nacc:
                        (
                            lambda nc:
                                xal_parse_cap_list_loop_with(tail(xs), epset, True, nc, nacc)
                        )((has_concrete if al_truthy(has_concrete) else al_eq(head(pr), sym("concrete"))))
                )(cons(str(head(xs)), cons(sep, acc)))
        )(("" if (tail(acc) is None) else " ")))

# Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`.
def xal_parse_fn_cap_spec_with(c0, epset):
    if symbolp(c0):
        pr = xal_parse_one_cap_with(c0, epset)
        if (head(pr) is None):
            return [sym("effect"), tail(pr), str(c0)]
        else:
            return [(sym("effect") if al_eq(head(tail(pr)), sym("concrete")) else sym("pure")), None, str(c0)]
    elif (pairp(c0) and al_truthy(xal_proper_list_p(c0))):
        res = xal_parse_cap_list_loop_with(c0, epset, None, None, ["("])
        if (head(res) is None):
            return [sym("effect"), tail(res), ""]
        else:
            return tail(res)
    else:
        return [sym("effect"), "Unknown capability annotation: invalid capability spec", ""]

# Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope.
def xal_parse_fn_cap_spec(c0):
    return xal_parse_fn_cap_spec_with(c0, None)

# Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`.
def xal_type_expr_list_eff_p(xs, tmap, epset, allow_bang):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xal_type_expr_p_with_eff(head(xs), tmap, epset, allow_bang, True))):
        return xal_type_expr_list_eff_p(tail(xs), tmap, epset, allow_bang)
    else:
        return None

# Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types.
def xal_or_member_list_eff_p(xs, tmap, epset, has_non_nil, in_arg):
    if (xs is None):
        return has_non_nil
    elif (not pairp(xs)):
        return None
    elif (head(xs) is None):
        return xal_or_member_list_eff_p(tail(xs), tmap, epset, has_non_nil, in_arg)
    elif (not (xal_t12_symlit_name(head(xs)) is None)):
        return (xal_or_member_list_eff_p(tail(xs), tmap, epset, True, in_arg) if (in_arg is None) else None)
    elif al_truthy(xal_type_expr_p_with_eff(head(xs), tmap, epset, None, True)):
        return xal_or_member_list_eff_p(tail(xs), tmap, epset, True, in_arg)
    else:
        return None

# Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list).
# local
def xal_tmap_entry_from_params_loop(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xal_tmap_entry_from_params_loop(tail(ps), cons((sym("eff") if al_truthy(xal_eff_var_sym_p(head(ps))) else sym("type")), acc))

# Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list.
# local
def xal_tmap_entry_from_params(all_params):
    if (all_params is None):
        return 0
    else:
        return xal_tmap_entry_from_params_loop(all_params, None)

# Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter.
# local
def xal_tmap_entry_is_zero_p(ent):
    return (numberp(ent) and al_bool(al_num_eq(ent, 0)))

# Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent).
# local
def xal_tmap_entry_arity(ent):
    if numberp(ent):
        return ent
    elif pairp(ent):
        return xal_proper_list_len(ent)
    else:
        return -1

# Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list.
# local
def xal_check_type_app_args_eff_p(args, kinds, tmap, epset):
    if ((args is None) and (kinds is None)):
        return True
    elif ((args is None) or (kinds is None) or (not pairp(args)) or (not pairp(kinds))):
        return None
    elif al_eq(head(kinds), sym("eff")):
        if al_truthy(xal_fn_eff_spec_valid_p(head(args), epset)):
            return xal_check_type_app_args_eff_p(tail(args), tail(kinds), tmap, epset)
        else:
            return None
    elif al_truthy(xal_type_expr_p_with_eff(head(args), tmap, epset, None, True)):
        return xal_check_type_app_args_eff_p(tail(args), tail(kinds), tmap, epset)
    else:
        return None

# Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params.
# local
def xal_filter_type_args(targs, all_params, acc):
    if ((targs is None) or (all_params is None)):
        return reverse(acc)
    elif al_truthy(xal_eff_var_sym_p(head(all_params))):
        return xal_filter_type_args(tail(targs), tail(all_params), acc)
    else:
        return xal_filter_type_args(tail(targs), tail(all_params), cons(head(targs), acc))

# Verifies that no effect-position argument in a generic type application contains a concrete impure capability.
# local
def xal_eff_args_pure_p(targs, all_params):
    if ((targs is None) or (all_params is None)):
        return True
    elif al_truthy(xal_eff_var_sym_p(head(all_params))):
        if al_truthy(xal_eff_has_concrete_cap_p(head(targs))):
            return None
        else:
            return xal_eff_args_pure_p(tail(targs), tail(all_params))
    else:
        return xal_eff_args_pure_p(tail(targs), tail(all_params))

# Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions.
def xal_type_expr_p_with_eff(expr, tmap, epset, allow_bang, in_arg):
    if al_truthy(xal_t14_ref_type_p(expr)):
        return xal_type_expr_p_with_eff(head(tail(expr)), tmap, epset, None, None)
    elif al_truthy(xal_t18_ctr_type_p(expr)):
        return True
    elif (expr is None):
        return al_bool((in_arg is None))
    elif symbolp(expr):
        if (al_eq(expr, True) or al_eq(expr, sym("_"))):
            return al_bool((in_arg is None))
        elif al_truthy(xal_sym_bang_p(expr)):
            return (xal_known_type_sym_p(expr) if al_truthy(allow_bang) else None)
        else:
            return al_or(
                xal_known_type_sym_p(expr),
                lambda: (
                    (xal_tmap_entry_is_zero_p(tmap.get(expr)) if (expr in tmap) else None)
                    if (not (tmap is None))
                    else None
                )
            )
    elif (pairp(expr) and
        al_truthy(xal_proper_list_p(expr)) and
        symbolp(head(expr)) and
        (not (head(expr) is None)) and
        (not al_truthy(xaln_tag_p(expr, True)))):
        hd = head(expr)
        args = tail(expr)
        has_bang = xal_sym_bang_p(hd)
        s = xal_unbang_type_str(hd)
        n = xal_proper_list_len(args)
        if al_eq(hd, sym("quote")):
            return (al_bool((in_arg is None)) and al_bool((not (xal_t12_symlit_name(expr) is None))))
        elif al_truthy(has_bang):
            return (
                ((xal_type_expr_p_with_eff(head(args), tmap, epset, None, True) if al_num_eq(n, 1) else ((
                    xal_t12_vlen_slot_ok_p(head(tail(args)), tmap)
                    if al_truthy(xal_type_expr_p_with_eff(head(args), tmap, epset, None, True))
                    else None
                ) if al_num_eq(n, 2) else None)) if al_equal(s, "vec") else ((xal_t12_vlen_slot_ok_p(head(args), tmap) if al_num_eq(n, 1) else None) if al_truthy(xal_packed_vec_base_p(s)) else ((xal_type_expr_list_eff_p(args, tmap, epset, None) if al_num_eq(n, 2) else None) if al_equal(s, "map") else None)))
                if al_truthy(allow_bang)
                else None
            )
        elif al_equal(s, "vec"):
            if al_num_eq(n, 1):
                return xal_type_expr_p_with_eff(head(args), tmap, epset, None, True)
            elif al_num_eq(n, 2):
                return (
                    xal_t12_vlen_slot_ok_p(head(tail(args)), tmap)
                    if al_truthy(xal_type_expr_p_with_eff(head(args), tmap, epset, None, True))
                    else None
                )
            else:
                return None
        elif al_truthy(xal_packed_vec_base_p(s)):
            return (xal_t12_vlen_slot_ok_p(head(args), tmap) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "list") or
            al_equal(s, "pvec") or
            al_equal(s, "?") or
            al_equal(s, "future") or
            al_equal(s, "pid")):
            return (xal_type_expr_p_with_eff(head(args), tmap, epset, None, True) if al_num_eq(n, 1) else None)
        elif al_equal(s, "or"):
            return (xal_or_member_list_eff_p(args, tmap, epset, None, in_arg) if (n >= 2) else None)
        elif (al_equal(s, "map") or al_equal(s, "pair")):
            return (xal_type_expr_list_eff_p(args, tmap, epset, None) if al_num_eq(n, 2) else None)
        elif al_equal(s, "tuple"):
            return (xal_type_expr_list_eff_p(args, tmap, epset, None) if (n >= 1) else None)
        elif al_equal(s, "values"):
            return (
                (xal_type_expr_list_eff_p(args, tmap, epset, None) if (n >= 1) else None)
                if (in_arg is None)
                else None
            )
        elif al_equal(s, "struct"):
            return (
                (
                    (
                        (
                            (
                                (
                                    (xal_tmap_entry_is_zero_p(tmap.get(head(args))) if (head(args) in tmap) else None)
                                    if (not (tmap is None))
                                    else None
                                )
                                if (not al_truthy(xal_known_type_sym_p(head(args))))
                                else None
                            )
                            if (not al_eq(head(args), True))
                            else None
                        )
                        if (not (head(args) is None))
                        else None
                    )
                    if symbolp(head(args))
                    else None
                )
                if al_num_eq(n, 1)
                else None
            )
        elif (al_equal(s, "fn") or al_equal(s, "function")):
            return (
                (
                    (
                        (
                            (True if al_num_eq(n, 2) else xal_fn_eff_spec_valid_p(nth(2, args), epset))
                            if al_truthy(xal_type_expr_p_with_eff(head(tail(args)), tmap, epset, None, True))
                            else None
                        )
                        if al_truthy(xal_type_expr_list_eff_p(head(args), tmap, epset, None))
                        else None
                    )
                    if al_truthy(xal_proper_list_p(head(args)))
                    else None
                )
                if (al_num_eq(n, 2) or al_num_eq(n, 3))
                else None
            )
        else:
            ent = (None if (tmap is None) else tmap.get(hd))
            return (
                (
                    xal_check_type_app_args_eff_p(args, ent, tmap, epset)
                    if al_num_eq(n, xal_proper_list_len(ent))
                    else None
                )
                if pairp(ent)
                else None
            )
    else:
        return None

# Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type.
def xal_rest_list_type_p(ty, tmap, epset):
    if (symbolp(ty) and
        (not (ty is None)) and
        (not al_eq(ty, True)) and
        (not al_truthy(xal_sym_bang_p(ty)))):
        return al_equal(string_downcase(str(ty)), "list")
    elif (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        al_num_eq(xal_proper_list_len(ty), 2) and
        symbolp(head(ty)) and
        (not (head(ty) is None)) and
        (not al_truthy(xal_sym_bang_p(head(ty)))) and
        al_equal(string_downcase(str(head(ty))), "list")):
        return xal_type_expr_p_with_eff(head(tail(ty)), tmap, epset, None, True)
    else:
        return None

# Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
# anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
def xal_ret_mentions_result_loop(stk):
    if (stk is None):
        return None
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            if al_equal(string_downcase(str(expr)), "result"):
                return True
            else:
                return xal_ret_mentions_result_loop(rem)
        elif pairp(expr):
            hd = head(expr)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xal_ret_mentions_result_loop(rem)
            else:
                return xal_ret_mentions_result_loop(cons(hd, cons(tail(expr), rem)))
        else:
            return xal_ret_mentions_result_loop(rem)

# Detects whether a candidate return refinement mentions `result` (skipping quoted datums).
def xal_ret_mentions_result_p(expr):
    return xal_ret_mentions_result_loop([expr])

# Checks whether a 2-element return spec's second item starts with a known refinement predicate head.
def xal_ret_pred_head_p(p0):
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "=") or
                        (
                            al_equal(s, "<") or
                            (
                                al_equal(s, ">") or
                                (
                                    al_equal(s, "<=") or
                                    (
                                        al_equal(s, ">=") or
                                        (
                                            al_equal(s, "fx=") or
                                            (
                                                al_equal(s, "fx<") or
                                                (
                                                    al_equal(s, "fx>") or
                                                    (
                                                        al_equal(s, "fx<=") or
                                                        (
                                                            al_equal(s, "fx>=") or
                                                            (
                                                                al_equal(s, "f64=") or
                                                                (
                                                                    al_equal(s, "f64<") or
                                                                    (
                                                                        al_equal(s, "f64>") or
                                                                        (
                                                                            al_equal(s, "f64<=") or
                                                                            (
                                                                                al_equal(s, "f64>=") or
                                                                                (
                                                                                    al_equal(s, "and") or
                                                                                    (
                                                                                        al_equal(s, "or") or
                                                                                        (
                                                                                            al_equal(s, "not") or
                                                                                            (
                                                                                                al_equal(s, "eq") or
                                                                                                (
                                                                                                    al_equal(s, "equal") or
                                                                                                    (
                                                                                                        al_equal(s, "null") or
                                                                                                        (
                                                                                                            al_equal(s, "pairp") or
                                                                                                            (
                                                                                                                al_equal(s, "vecp") or
                                                                                                                (
                                                                                                                    al_equal(s, "pvecp") or
                                                                                                                    (
                                                                                                                        al_equal(s, "mapp") or
                                                                                                                        (
                                                                                                                            al_equal(s, "pidp") or
                                                                                                                            (al_equal(s, "numberp") or (al_equal(s, "stringp") or al_equal(s, "symbolp")))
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
            )(string_downcase(str(head(p0))))
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`).
def xal_tparams_has_name_p(tps, name):
    if (tps is None):
        return None
    elif al_equal(string_downcase(str(head(tps))), name):
        return True
    else:
        return xal_tparams_has_name_p(tail(tps), name)

# Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
# (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
def xal_split_ret_refinement_in(rawret, tmap, epset, res_is_tp):
    if (pairp(rawret) and al_num_eq(xal_proper_list_len(rawret), 2)):
        t0 = head(rawret)
        p0 = nth(1, rawret)
        mres = (xal_ret_mentions_result_p(p0) if (not al_truthy(res_is_tp)) else None)
        if (not pairp(p0)):
            return cons(rawret, None)
        elif (not symbolp(t0)):
            return cons(t0, p0)
        else:
            ts = string_downcase(str(t0))
            ent = (None if ((tmap is None) or (not (t0 in tmap))) else tmap.get(t0))
            nt = xal_tmap_entry_arity(ent)
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "function") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "tuple") or
                al_equal(ts, "or")):
                return cons(rawret, None)
            elif (nt > 0):
                if (al_num_eq(nt, 1) and
                    (not al_truthy(mres)) and
                    pairp(ent) and
                    al_truthy((
                        xal_fn_eff_spec_valid_p(p0, epset)
                        if al_eq(head(ent), sym("eff"))
                        else xal_type_expr_p_with_eff(p0, tmap, epset, None, True)
                    ))):
                    return cons(rawret, None)
                elif al_truthy(mres):
                    return cons(t0, p0)
                else:
                    return cons(rawret, None)
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "future") or
                al_equal(ts, "pid")):
                if ((not al_truthy(mres)) and
                    symbolp(head(p0)) and
                    al_equal(string_downcase(str(head(p0))), "or") and
                    al_truthy(xal_type_expr_p_with_eff(p0, tmap, epset, None, True))):
                    return cons(rawret, None)
                elif (al_truthy(mres) or al_truthy(xal_ret_pred_head_p(p0))):
                    return cons(t0, p0)
                else:
                    return cons(rawret, None)
            elif al_truthy(xal_packed_vec_base_p(xal_unbang_type_str(t0))):
                if (al_truthy(mres) or al_truthy(xal_ret_pred_head_p(p0))):
                    return cons(t0, p0)
                else:
                    return cons(rawret, None)
            else:
                return cons(t0, p0)
    else:
        return cons(rawret, None)

# Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body.
def xal_split_contracts_loop(forms, reqs_rev, ens_rev, decs_rev):
    if (pairp(forms) and pairp(tail(forms)) and pairp(head(forms)) and symbolp(head(head(forms)))):
        hd = string_downcase(str(head(head(forms))))
        tail_2 = tail(head(forms))
        if (al_equal(hd, "requires") and al_truthy(xal_proper_list_p(tail_2))):
            return xal_split_contracts_loop(tail(forms), xal_rev_append(tail_2, reqs_rev), ens_rev, decs_rev)
        elif (al_equal(hd, "ensures") and al_truthy(xal_proper_list_p(tail_2))):
            return xal_split_contracts_loop(tail(forms), reqs_rev, xal_rev_append(tail_2, ens_rev), decs_rev)
        elif (al_equal(hd, "decreases") and al_truthy(xal_proper_list_p(tail_2))):
            return xal_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xal_rev_append(tail_2, decs_rev))
        else:
            return [reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
    else:
        return [reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]

# Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names.
def xal_reserved_type_name_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        s = xal_unbang_type_str(sym_2)
        return al_or(
            xal_known_type_sym_p(sym_2),
            lambda: (
                al_equal(s, "?") or
                (
                    al_equal(s, "tuple") or
                    (
                        al_equal(s, "future") or
                        (
                            al_equal(s, "or") or
                            (
                                al_equal(s, "&rest") or
                                (
                                    al_equal(s, "values") or
                                    (
                                        al_equal(s, "struct") or
                                        (
                                            al_equal(s, "data") or
                                            (al_equal(s, "type") or (al_equal(s, "module") or al_equal(s, "import")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )

# Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
# them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
# shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
# `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
# and so keep rejecting both names outright.
def xal_decl_reserved_type_name_p(sym_2):
    return (
        (
            lambda s:
                al_bool((not (al_equal(s, "num") or al_equal(s, "number"))))
        )(xal_unbang_type_str(sym_2))
        if al_truthy(xal_reserved_type_name_p(sym_2))
        else None
    )

# Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types.
def xal_tparam_sym_valid_p(tp):
    return (
        (
            (
                (
                    (
                        lambda s:
                            (
                                al_bool((al_len(s) > 0)) and
                                (
                                    al_bool((not al_num_eq(al_at(s, 0), 33))) and
                                    (
                                        al_bool((xal_last_slash_loop(s, 0, -1) < 0)) and
                                        al_bool((not al_truthy(xal_reserved_type_name_p(tp))))
                                    )
                                )
                            )
                    )(string_downcase(str(tp)))
                    if (not al_eq(tp, sym("_")))
                    else None
                )
                if (not al_eq(tp, True))
                else None
            )
            if (not (tp is None))
            else None
        )
        if symbolp(tp)
        else None
    )

# Validates a generic function header parameter list, partitioning value type params from `!e` effect params.
def xal_parse_defun_tparams_checked(tps, nstr, seen_tp, seen_ep, tacc, eacc):
    if (tps is None):
        return cons(True, cons(reverse(tacc), reverse(eacc)))
    elif (not pairp(tps)):
        return cons(None, ("Type error: malformed type parameter list in " + nstr))
    else:
        tp = head(tps)
        if al_truthy(xal_tparam_sym_valid_p(tp)):
            low = string_downcase(str(tp))
            if (low in seen_tp):
                return cons(None, ("Type error: duplicate type parameter " + low + " in " + nstr))
            else:
                return xal_parse_defun_tparams_checked(tail(tps), nstr, map_put(seen_tp, low, True), seen_ep, cons(tp, tacc), eacc)
        elif al_truthy(xal_eff_var_sym_p(tp)):
            low = string_downcase(str(tp))
            if (low in seen_ep):
                return cons(None, ("Type error: duplicate effect parameter " + low + " in " + nstr))
            else:
                return xal_parse_defun_tparams_checked(tail(tps), nstr, seen_tp, map_put(seen_ep, low, True), tacc, cons(tp, eacc))
        else:
            return cons(None, ("Type error: invalid type parameter " + str(tp) + " in " + nstr))

# Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`.
def xal_parse_defun_header_checked(hdr):
    if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))):
        return cons(True, [hdr, None, None])
    elif pairp(hdr):
        if (not al_truthy(xal_proper_list_p(hdr))):
            return cons(None, ("Type error: malformed function header " + format_sexp(hdr)))
        else:
            fn = head(hdr)
            if ((not symbolp(fn)) or (fn is None) or al_eq(fn, True)):
                return cons(None, ("Type error: invalid function name in header " + format_sexp(hdr)))
            elif (tail(hdr) is None):
                return cons(None, ("Type error: generic function " + str(fn) + " expects at least 1 type parameter"))
            else:
                return xal_let_ok((te(xal_parse_defun_tparams_checked(tail(hdr), str(fn), {}, {}, None, None)))(), cons(True, [fn, head(te), tail(te)]))
    else:
        return cons(None, ("Type error: invalid function name " + format_sexp(hdr)))

# Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`.
def xal_parse_type_alias_header_checked(hdr):
    if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True)) and (not al_eq(hdr, sym("_")))):
        s = string_downcase(str(hdr))
        if (al_num_eq(al_len(s), 0) or
            al_num_eq(al_at(s, 0), 33) or
            al_truthy(xal_decl_reserved_type_name_p(hdr))):
            return cons(None, ("Type error: invalid type alias name " + str(hdr)))
        else:
            return cons(True, [hdr, None, None, None])
    elif pairp(hdr):
        if (not al_truthy(xal_proper_list_p(hdr))):
            return cons(None, ("Type error: malformed type alias header " + format_sexp(hdr)))
        else:
            nm = head(hdr)
            if ((not symbolp(nm)) or
                (nm is None) or
                al_eq(nm, True) or
                al_eq(nm, sym("_")) or
                al_truthy((
                    lambda s:
                        (
                            True
                            if al_num_eq(al_len(s), 0)
                            else (True if al_num_eq(al_at(s, 0), 33) else xal_decl_reserved_type_name_p(nm))
                        )
                )(string_downcase(str(nm))))):
                return cons(None, ("Type error: invalid type alias name " + format_sexp(nm)))
            elif (tail(hdr) is None):
                return cons(None, ("Type error: generic type alias " + str(nm) + " expects at least 1 type parameter"))
            else:
                return xal_let_ok((te(xal_parse_defun_tparams_checked(tail(hdr), str(nm), {}, {}, None, None)))(), cons(True, [nm, tail(hdr), head(te), tail(te)]))
    else:
        return cons(None, ("Type error: invalid type alias header " + format_sexp(hdr)))

# Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty)
def xal_parse_defun_form_with(f, tmap):
    if (pairp(f) and
        (al_truthy(xaln_tag_p(f, sym("defun"))) or
            al_truthy(xaln_tag_p(f, sym("defun-local"))) or
            al_truthy(xaln_tag_p(f, sym("def"))) or
            al_truthy(xaln_tag_p(f, sym("def-")))) and
        (xal_proper_list_len(f) >= 4)):
        return xal_let_ok_nil(hdr(xal_parse_defun_header_checked(head(tail(f))))(info(xal_parse_param_list_with(nth(2, f), True))), (
            lambda fnm:
                (
                    lambda tparams:
                        (
                            lambda eparams:
                                (
                                    lambda epset:
                                        (
                                            lambda tmap2:
                                                (
                                                    lambda params:
                                                        (
                                                            lambda ptypes:
                                                                (
                                                                    lambda has_pt:
                                                                        (
                                                                            lambda preqs:
                                                                                (
                                                                                    lambda has_rest:
                                                                                        (
                                                                                            lambda rest_name:
                                                                                                (
                                                                                                    lambda rest_ty:
                                                                                                        (
                                                                                                            lambda after:
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            lambda rr:
                                                                                                                                (
                                                                                                                                    lambda ret_ty:
                                                                                                                                        (
                                                                                                                                            lambda ret_pred:
                                                                                                                                                (
                                                                                                                                                    lambda rest1:
                                                                                                                                                        (
                                                                                                                                                            lambda hascap:
                                                                                                                                                                (
                                                                                                                                                                    None
                                                                                                                                                                    if (al_truthy(hascap) and (tail(rest1) is None))
                                                                                                                                                                    else (
                                                                                                                                                                        lambda cvec:
                                                                                                                                                                            (
                                                                                                                                                                                lambda bforms:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda cinfo:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda reqs:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda ens:
                                                                                                                                                                                                            [
                                                                                                                                                                                                                fnm,
                                                                                                                                                                                                                params,
                                                                                                                                                                                                                al_at(cinfo, 3),
                                                                                                                                                                                                                ptypes,
                                                                                                                                                                                                                ret_ty,
                                                                                                                                                                                                                True,
                                                                                                                                                                                                                reqs,
                                                                                                                                                                                                                ens,
                                                                                                                                                                                                                al_at(cinfo, 2),
                                                                                                                                                                                                                al_at(cvec, 0),
                                                                                                                                                                                                                al_at(cvec, 1),
                                                                                                                                                                                                                al_at(cvec, 2),
                                                                                                                                                                                                                tparams,
                                                                                                                                                                                                                eparams,
                                                                                                                                                                                                                has_rest,
                                                                                                                                                                                                                rest_name,
                                                                                                                                                                                                                rest_ty
                                                                                                                                                                                                            ]
                                                                                                                                                                                                    )((al_at(cinfo, 1) if (ret_pred is None) else cons(ret_pred, al_at(cinfo, 1))))
                                                                                                                                                                                            )(xal_append_fast(preqs, al_at(cinfo, 0)))
                                                                                                                                                                                    )(xal_split_contracts_loop(bforms, None, None, None))
                                                                                                                                                                            )((tail(rest1) if al_truthy(hascap) else rest1))
                                                                                                                                                                    )((
                                                                                                                                                                            xal_parse_fn_cap_spec_with(head(rest1), epset)
                                                                                                                                                                            if al_truthy(hascap)
                                                                                                                                                                            else [sym("pure"), None, ""]
                                                                                                                                                                        ))
                                                                                                                                                                )
                                                                                                                                                        )((xal_cap_form_p(head(rest1)) if pairp(rest1) else None))
                                                                                                                                                )(tail(tail(after)))
                                                                                                                                        )(tail(rr))
                                                                                                                                )(head(rr))
                                                                                                                        )(xal_split_ret_refinement_in(head(tail(after)), tmap2, epset, xal_tparams_has_name_p(tparams, "result")))
                                                                                                                        if (xal_proper_list_len(after) >= 3)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if (pairp(after) and al_truthy(xal_arrow_sym_p(head(after))))
                                                                                                                    else (
                                                                                                                        lambda hascap:
                                                                                                                            (
                                                                                                                                None
                                                                                                                                if (al_truthy(hascap) and (tail(after) is None))
                                                                                                                                else (
                                                                                                                                    lambda cvec:
                                                                                                                                        (
                                                                                                                                            lambda bforms:
                                                                                                                                                (
                                                                                                                                                    lambda cinfo:
                                                                                                                                                        (
                                                                                                                                                            lambda reqs:
                                                                                                                                                                [
                                                                                                                                                                    fnm,
                                                                                                                                                                    params,
                                                                                                                                                                    al_at(cinfo, 3),
                                                                                                                                                                    ptypes,
                                                                                                                                                                    None,
                                                                                                                                                                    has_pt,
                                                                                                                                                                    reqs,
                                                                                                                                                                    al_at(cinfo, 1),
                                                                                                                                                                    al_at(cinfo, 2),
                                                                                                                                                                    al_at(cvec, 0),
                                                                                                                                                                    al_at(cvec, 1),
                                                                                                                                                                    al_at(cvec, 2),
                                                                                                                                                                    tparams,
                                                                                                                                                                    eparams,
                                                                                                                                                                    has_rest,
                                                                                                                                                                    rest_name,
                                                                                                                                                                    rest_ty
                                                                                                                                                                ]
                                                                                                                                                        )(xal_append_fast(preqs, al_at(cinfo, 0)))
                                                                                                                                                )(xal_split_contracts_loop(bforms, None, None, None))
                                                                                                                                        )((tail(after) if al_truthy(hascap) else after))
                                                                                                                                )((
                                                                                                                                        xal_parse_fn_cap_spec_with(head(after), epset)
                                                                                                                                        if al_truthy(hascap)
                                                                                                                                        else [sym("pure"), None, ""]
                                                                                                                                    ))
                                                                                                                            )
                                                                                                                    )((xal_cap_form_p(head(after)) if pairp(after) else None))
                                                                                                                )
                                                                                                        )(tail(tail(tail(f))))
                                                                                                )(al_at(info, 6))
                                                                                        )(al_at(info, 5))
                                                                                )(al_at(info, 4))
                                                                        )(al_at(info, 3))
                                                                )(al_at(info, 2))
                                                        )(al_at(info, 1))
                                                )(al_at(info, 0))
                                        )((
                                                tmap
                                                if (tparams is None)
                                                else xal_tmap_with_tparams(({} if (tmap is None) else tmap), tparams)
                                            ))
                                )((None if (eparams is None) else xal_mod_str_list_to_map(eparams, {})))
                        )(al_at(hdr, 2))
                )(al_at(hdr, 1))
        )(al_at(hdr, 0)))
    else:
        return None

# Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names.
def xal_type_decl_name_valid_p(nm):
    return (
        (
            (
                (
                    (
                        lambda s:
                            (
                                al_bool((al_len(s) > 0)) and
                                (
                                    al_bool((not al_num_eq(al_at(s, 0), 33))) and
                                    al_bool((not al_truthy(xal_decl_reserved_type_name_p(nm))))
                                )
                            )
                    )(string_downcase(str(nm)))
                    if (not al_eq(nm, sym("_")))
                    else None
                )
                if (not al_eq(nm, True))
                else None
            )
            if (not (nm is None))
            else None
        )
        if symbolp(nm)
        else None
    )

# Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil.
def xal_parse_type_header(hdr):
    if al_truthy(xal_type_decl_name_valid_p(hdr)):
        return [hdr, None, None, None]
    elif (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        (xal_proper_list_len(hdr) >= 2) and
        al_truthy(xal_type_decl_name_valid_p(head(hdr)))):
        te = xal_parse_defun_tparams_checked(tail(hdr), str(head(hdr)), {}, {}, None, None)
        if al_truthy(head(te)):
            return [head(hdr), tail(hdr), head(tail(te)), tail(tail(te))]
        else:
            return None
    else:
        return None

# Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry.
def xal_collect_type_names_loop(forms: list[Any], tmap: XalSymAnyUMap) -> XalSymAnyUMap:
    if (forms is None):
        return tmap
    else:
        f = head(forms)
        if (pairp(f) and
            (al_truthy(xaln_tag_p(f, sym("defstruct"))) or
                al_truthy(xaln_tag_p(f, sym("struct"))) or
                al_truthy(xaln_tag_p(f, sym("data")))) and
            (xal_proper_list_len(f) >= 2)):
            hdr = xal_parse_type_header(head(tail(f)))
            if (not (hdr is None)):
                return xal_collect_type_names_loop(tail(forms), map_put(tmap, al_at(hdr, 0), xal_tmap_entry_from_params(al_at(hdr, 1))))
            else:
                return xal_collect_type_names_loop(tail(forms), tmap)
        else:
            return xal_collect_type_names_loop(tail(forms), tmap)

# Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists.
def xal_defstruct_raw_fields_with(r2, tmap, tparams):
    if (r2 is None):
        return None
    elif ((tail(r2) is None) and ((head(r2) is None) or pairp(head(r2)))):
        f0 = head(r2)
        if (f0 is None):
            return None
        elif (symbolp(head(f0)) and
            pairp(tail(f0)) and
            (tail(tail(f0)) is None) and
            (al_truthy(xal_known_type_sym_p(head(tail(f0)))) or
                al_truthy(xal_sym_bang_p(head(tail(f0)))) or
                al_truthy(xal_reserved_type_name_p(head(tail(f0)))) or
                pairp(head(tail(f0))) or
                (symbolp(head(tail(f0))) and (xal_last_slash_loop(str(head(tail(f0))), 0, -1) >= 0)) or
                ((not (tparams is None)) and (not (member(head(tail(f0)), tparams) is None))) or
                ((not (tmap is None)) and (head(tail(f0)) in tmap)))):
            return [f0]
        else:
            return f0
    else:
        return r2

# Returns nil or (vec sname fields ftypes has-t tparams eparams all-params)
def xal_parse_defstruct_form_with(f, tmap):
    if (pairp(f) and
        (al_truthy(xaln_tag_p(f, sym("defstruct"))) or al_truthy(xaln_tag_p(f, sym("struct")))) and
        (xal_proper_list_len(f) >= 2)):
        hdr = xal_parse_type_header(head(tail(f)))
        if (hdr is None):
            return None
        else:
            sn = al_at(hdr, 0)
            all_params = al_at(hdr, 1)
            tparams = al_at(hdr, 2)
            eparams = al_at(hdr, 3)
            r2 = tail(tail(f))
            raw = xal_defstruct_raw_fields_with(r2, tmap, tparams)
            nt_sr = xal_t21a_parse_nt_struct(sn, raw, tparams, eparams, all_params)
            if (not (nt_sr is None)):
                return nt_sr
            else:
                pres = xal_parse_param_list(raw)
                if ((head(pres) is None) or (not (al_at(tail(pres), 3) is None))):
                    return None
                else:
                    info = tail(pres)
                    has_t = al_or(al_at(info, 2), lambda: al_bool((not (all_params is None))))
                    return [sn, al_at(info, 0), al_at(info, 1), has_t, tparams, eparams, all_params]
    else:
        return None

# Returns nil or (vec vname fields ftypes)
def xal_parse_data_variant(v):
    if (symbolp(v) and (not al_eq(v, True))):
        return [v, None, None]
    elif (pairp(v) and al_truthy(xal_proper_list_p(v)) and symbolp(head(v))):
        pres = xal_parse_param_list(tail(v))
        if ((head(pres) is None) or (not (al_at(tail(pres), 3) is None))):
            return None
        else:
            info = tail(pres)
            return [head(v), al_at(info, 0), al_at(info, 1)]
    else:
        return None

# Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors.
def xal_parse_data_variants_loop(vs, acc):
    if (vs is None):
        return cons(True, reverse(acc))
    else:
        vr = xal_parse_data_variant(head(vs))
        if (vr is None):
            return cons(None, None)
        else:
            return xal_parse_data_variants_loop(tail(vs), cons(vr, acc))

# Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes)
def xal_parse_data_form(f):
    if (pairp(f) and al_truthy(xaln_tag_p(f, sym("data"))) and (xal_proper_list_len(f) >= 2)):
        hdr = xal_parse_type_header(head(tail(f)))
        if (hdr is None):
            return None
        else:
            return xal_let_ok_nil((vres(xal_parse_data_variants_loop(tail(tail(f)), None)))(), [al_at(hdr, 0), vres, al_at(hdr, 2), al_at(hdr, 3), al_at(hdr, 1)])
    else:
        return None

# Finds the index of the final `/` byte in a module-qualified identifier string.
def xal_last_slash_loop(s: str, i: int, last: int) -> int:
    if (i >= al_len(s)):
        return last
    else:
        return xal_last_slash_loop(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name")
def xal_mod_split_prefix(sym_2: Any) -> XalStrPair:
    s = str(sym_2)
    sl = xal_last_slash_loop(s, 0, -1)
    if (sl < 0):
        return cons("", s)
    else:
        return cons(al_sub(s, 0, al_wrap((sl + 1))), al_sub(s, al_wrap((sl + 1)), al_len(s)))

# Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes.
def xal_sym_perm(s: str) -> str:
    return string_to_symbol(al_sub(s, 0, al_len(s)))

# Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct.
def xal_struct_op_sym_make(sn):
    sp = xal_mod_split_prefix(sn)
    return xal_sym_perm((head(sp) + "make-" + tail(sp)))

# Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct.
def xal_struct_op_sym_pred(sn):
    sp = xal_mod_split_prefix(sn)
    return xal_sym_perm((head(sp) + tail(sp) + "-p"))

# Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct.
def xal_struct_op_sym_get(sn, fn):
    sp = xal_mod_split_prefix(sn)
    return xal_sym_perm((head(sp) + tail(sp) + "-" + str(fn)))

# Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct.
def xal_struct_op_sym_set(sn, fn):
    sp = xal_mod_split_prefix(sn)
    return xal_sym_perm((head(sp) + tail(sp) + "-with-" + str(fn)))

# Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops.
def xal_allow_struct_fields(sn, fields, allowed):
    if (fields is None):
        return allowed
    else:
        fn = head(fields)
        m1 = map_put(allowed, xal_struct_op_sym_get(sn, fn), True)
        m2 = map_put(m1, xal_struct_op_sym_set(sn, fn), True)
        return xal_allow_struct_fields(sn, tail(fields), m2)

# Registers all constructor symbols of a `data` declaration as allowed pure ops.
def xal_allow_data_variants(vs, allowed):
    if (vs is None):
        return allowed
    else:
        return xal_allow_data_variants(tail(vs), map_put(allowed, al_at(head(vs), 0), True))

# Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns.
def xal_collect_allowed_ops_loop(forms, tmap, allowed, effects, parsed):
    if (forms is None):
        return [allowed, effects, reverse(parsed)]
    else:
        f = head(forms)
        drec = xal_parse_defun_form_with(f, tmap)
        srec = (xal_parse_defstruct_form_with(f, tmap) if (drec is None) else None)
        darec = (xal_parse_data_form(f) if ((drec is None) and (srec is None)) else None)
        if (not (drec is None)):
            pitem = [sym("defun"), f, drec]
            if al_eq(al_at(drec, 9), sym("effect")):
                return xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, map_put(effects, al_at(drec, 0), al_at(drec, 11)), cons(pitem, parsed))
            else:
                return xal_collect_allowed_ops_loop(tail(forms), tmap, map_put(allowed, al_at(drec, 0), True), effects, cons(pitem, parsed))
        elif (not (srec is None)):
            sn = al_at(srec, 0)
            m1 = map_put(allowed, xal_struct_op_sym_make(sn), True)
            m2 = map_put(m1, xal_struct_op_sym_pred(sn), True)
            m3 = xal_allow_struct_fields(sn, al_at(srec, 1), m2)
            return xal_collect_allowed_ops_loop(tail(forms), tmap, m3, effects, cons([sym("struct"), f, srec], parsed))
        elif (not (darec is None)):
            return xal_collect_allowed_ops_loop(tail(forms), tmap, xal_allow_data_variants(al_at(darec, 1), allowed), effects, cons([sym("data"), f, darec], parsed))
        elif (pairp(f) and
            al_truthy(xaln_tag_p(f, sym("extern-c"))) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, map_put(effects, head(tail(f)), "!ffi"), cons([sym("other"), f, None], parsed))
        else:
            return xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, effects, cons([sym("other"), f, None], parsed))

# Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing.
def xal_collect_vmap_from_parsed(parsed: list[Any], acc: XalSymAnyUMap) -> XalSymAnyUMap:
    if (parsed is None):
        return acc
    else:
        it = head(parsed)
        if al_eq(al_at(it, 0), sym("data")):
            darec = al_at(it, 2)
            return xal_collect_vmap_from_parsed(tail(parsed), xal_reg_variants_loop(al_at(darec, 0), al_at(darec, 1), al_at(darec, 2), acc))
        else:
            return xal_collect_vmap_from_parsed(tail(parsed), acc)

# Extends a type-arity map with generic type parameter symbols bound at arity 0.
def xal_tmap_with_tparams(tmap, tps):
    if (tps is None):
        return tmap
    else:
        return xal_tmap_with_tparams(map_put(tmap, head(tps), 0), tail(tps))

# Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control.
def xal_check_opt_types_valid_eff_p(tys, tmap, epset, allow_bang, in_arg):
    if (tys is None):
        return True
    elif ((head(tys) is None) or
        al_truthy(xal_type_expr_p_with_eff(head(tys), tmap, epset, allow_bang, in_arg))):
        return xal_check_opt_types_valid_eff_p(tail(tys), tmap, epset, allow_bang, in_arg)
    else:
        return None

# Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields).
def xal_check_variants_types_valid_eff_p(vs, tmap, epset):
    if (vs is None):
        return True
    elif al_truthy(xal_check_opt_types_valid_eff_p(al_at(head(vs), 2), tmap, epset, None, None)):
        return xal_check_variants_types_valid_eff_p(tail(vs), tmap, epset)
    else:
        return None

# Collects all type parameters declared by generic structs and data types into tmap for defun signature validation.
def xal_collect_all_tparams_tmap(parsed, tmap):
    if (parsed is None):
        return tmap
    else:
        it = head(parsed)
        tag = al_at(it, 0)
        if al_eq(tag, sym("struct")):
            return xal_collect_all_tparams_tmap(tail(parsed), xal_tmap_with_tparams(tmap, al_at(al_at(it, 2), 4)))
        elif al_eq(tag, sym("data")):
            return xal_collect_all_tparams_tmap(tail(parsed), xal_tmap_with_tparams(tmap, al_at(al_at(it, 2), 2)))
        else:
            return xal_collect_all_tparams_tmap(tail(parsed), tmap)

# Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals.
def xal_ta_id_subst(tps, acc):
    if (tps is None):
        return acc
    else:
        p = head(tps)
        if al_truthy(xal_eff_var_sym_p(p)):
            return xal_ta_id_subst(tail(tps), map_put(acc, string_downcase(str(p)), p))
        else:
            return xal_ta_id_subst(tail(tps), map_put(acc, p, p))

# Zips alias type and effect parameters with expanded argument values into a substitution map.
def xal_ta_bind_subst(tps, args, acc):
    if ((tps is None) or (args is None)):
        return acc
    else:
        p = head(tps)
        if al_truthy(xal_eff_var_sym_p(p)):
            return xal_ta_bind_subst(tail(tps), tail(args), map_put(acc, string_downcase(str(p)), head(args)))
        else:
            return xal_ta_bind_subst(tail(tps), tail(args), map_put(acc, p, head(args)))

# Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities.
# local
def xal_ta_subst_eff_list(xs, subst, acc):
    if (xs is None):
        if (acc is None):
            return None
        else:
            return reverse(acc)
    else:
        sv = xal_ta_subst_eff(head(xs), subst)
        if ((sv is None) or (symbolp(sv) and al_equal(string_downcase(str(sv)), "!pure"))):
            return xal_ta_subst_eff_list(tail(xs), subst, acc)
        elif (pairp(sv) and al_truthy(xal_proper_list_p(sv))):
            return xal_ta_subst_eff_list(tail(xs), subst, xal_rev_append(reverse(sv), acc))
        else:
            return xal_ta_subst_eff_list(tail(xs), subst, cons(sv, acc))

# Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`).
# local
def xal_ta_subst_eff(eff, subst):
    if (eff is None):
        return None
    elif symbolp(eff):
        low = string_downcase(str(eff))
        if ((not (subst is None)) and (low in subst)):
            return subst.get(low)
        else:
            return eff
    elif (pairp(eff) and al_truthy(xal_proper_list_p(eff))):
        return xal_ta_subst_eff_list(eff, subst, None)
    else:
        return eff

# Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion.
def xal_ta_charge_size(stk, budget):
    if (budget < 0):
        return -1
    elif (stk is None):
        return budget
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            return xal_ta_charge_size(cons(head(x), cons(tail(x), rem)), al_wrap((budget - 1)))
        else:
            return xal_ta_charge_size(rem, al_wrap((budget - 1)))

# Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget.
# local
def xal_ta_expand_app_args_budget(args, kinds, taenv, subst, active, depth, budget, acc):
    if ((args is None) or (kinds is None)):
        return cons(True, cons(reverse(acc), budget))
    elif al_eq(head(kinds), sym("eff")):
        raw = head(args)
        if (not al_truthy(xal_fn_eff_spec_shape_p(raw))):
            return cons(None, ("Type error: invalid effect argument " + format_sexp(raw)))
        else:
            se = xal_ta_subst_eff(raw, subst)
            b2 = xal_ta_charge_size([se], budget)
            if (b2 < 0):
                return cons(None, "Type error: type alias expansion limit exceeded")
            else:
                return xal_ta_expand_app_args_budget(tail(args), tail(kinds), taenv, subst, active, depth, b2, cons(se, acc))
    else:
        return xal_let_ok((er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, budget)))(), xal_ta_expand_app_args_budget(tail(args), tail(kinds), taenv, subst, active, depth, tail(er), cons(head(er), acc)))

# Expands type aliases across a list of type expressions while threading the remaining expansion budget.
def xal_ta_expand_type_list_budget(xs, amap, subst, active, depth, budget, acc):
    if (xs is None):
        return cons(True, cons(reverse(acc), budget))
    else:
        return xal_let_ok((er(xal_ta_expand_type_budget(head(xs), amap, subst, active, depth, budget)))(), xal_ta_expand_type_list_budget(tail(xs), amap, subst, active, depth, tail(er), cons(head(er), acc)))

# Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`.
def xal_ta_make_opt(inner):
    if (pairp(inner) and
        al_truthy(xal_proper_list_p(inner)) and
        symbolp(head(inner)) and
        al_equal(string_downcase(str(head(inner))), "?") and
        al_num_eq(xal_proper_list_len(tail(inner)), 1)):
        return inner
    else:
        return [sym("?"), inner]

# Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication.
def xal_canon_prim_sym(s):
    low = string_downcase(str(s))
    if (al_equal(low, "i64") or al_equal(low, "fixnum")):
        return sym("i64")
    elif (al_equal(low, "int") or al_equal(low, "integer")):
        return sym("int")
    elif (al_equal(low, "num") or al_equal(low, "number")):
        return sym("num")
    elif (al_equal(low, "f64") or al_equal(low, "float")):
        return sym("f64")
    elif (al_equal(low, "bool") or al_equal(low, "boolean")):
        return sym("bool")
    elif (al_equal(low, "str") or al_equal(low, "string")):
        return sym("str")
    elif (al_equal(low, "sym") or al_equal(low, "symbol")):
        return sym("sym")
    elif (al_equal(low, "vec") or al_equal(low, "vector")):
        return sym("vec")
    elif (al_equal(low, "fn") or al_equal(low, "function")):
        return sym("fn")
    elif (al_equal(low, "any") or al_equal(low, "val")):
        return sym("any")
    elif al_equal(low, "list"):
        return sym("list")
    elif al_equal(low, "pair"):
        return sym("pair")
    elif al_equal(low, "map"):
        return sym("map")
    elif al_equal(low, "pvec"):
        return sym("pvec")
    elif al_equal(low, "pid"):
        return sym("pid")
    elif al_equal(low, "tuple"):
        return sym("tuple")
    elif al_equal(low, "or"):
        return sym("or")
    elif al_equal(low, "?"):
        return sym("?")
    elif al_equal(low, "i64-vec"):
        return sym("i64-vec")
    elif al_equal(low, "f64-vec"):
        return sym("f64-vec")
    elif al_equal(low, "f32-vec"):
        return sym("f32-vec")
    elif al_equal(low, "i32-vec"):
        return sym("i32-vec")
    elif al_equal(low, "u8-vec"):
        return sym("u8-vec")
    else:
        return s

# Recursively canonicalizes built-in primitive type synonyms across a list of type expressions.
def xal_canon_prim_type_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xal_canon_prim_type_list(tail(xs), cons(xal_canon_prim_type_expr(head(xs)), acc))

# Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication.
def xal_canon_prim_type_expr(ty):
    if ((ty is None) or al_eq(ty, True)):
        return ty
    elif symbolp(ty):
        return xal_canon_prim_sym(ty)
    elif (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        hd = head(ty)
        hs = string_downcase(str(hd))
        n = xal_proper_list_len(ty)
        if al_equal(hs, "struct"):
            return ty
        elif ((al_equal(hs, "fn") or al_equal(hs, "function")) and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xal_proper_list_p(head(tail(ty))))):
            ps = xal_canon_prim_type_list(head(tail(ty)), None)
            rt = xal_canon_prim_type_expr(nth(2, ty))
            if al_num_eq(n, 4):
                return [sym("fn"), ps, rt, nth(3, ty)]
            else:
                return [sym("fn"), ps, rt]
        else:
            return cons(xal_canon_prim_sym(hd), xal_canon_prim_type_list(tail(ty), None))
    else:
        return ty

# Checks structural membership of a canonicalized type expression in a list.
def xal_type_member_p(ty, xs):
    if (xs is None):
        return None
    elif al_equal(ty, head(xs)):
        return True
    else:
        return xal_type_member_p(ty, tail(xs))

# Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions.
def xal_type_is_unique_p(ty):
    if symbolp(ty):
        return ((xal_sym_bang_p(ty) if (not al_eq(ty, True)) else None) if (not (ty is None)) else None)
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return xal_sym_bang_p(head(ty))
    else:
        return None

# Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members.
def xal_ta_flatten_or(xs, non_nil_rev, has_nil):
    if (xs is None):
        return cons(True, cons(has_nil, reverse(non_nil_rev)))
    else:
        m = head(xs)
        if (m is None):
            return xal_ta_flatten_or(tail(xs), non_nil_rev, True)
        elif (al_eq(m, True) or al_eq(m, sym("_"))):
            return cons(None, ("Type error: invalid member " + str(m) + " in union type or"))
        elif al_truthy(xal_type_is_unique_p(m)):
            return cons(None, ("Type error: unique '!' type is not allowed inside (or ...) union: " + format_sexp(m)))
        elif (pairp(m) and
            al_truthy(xal_proper_list_p(m)) and
            symbolp(head(m)) and
            (not (head(m) is None)) and
            (not al_truthy(xal_sym_bang_p(head(m)))) and
            al_equal(string_downcase(str(head(m))), "values")):
            return cons(None, "Type error: (values ...) is not allowed inside (or ...) union")
        elif (pairp(m) and
            al_truthy(xal_proper_list_p(m)) and
            symbolp(head(m)) and
            (not (head(m) is None)) and
            (not al_truthy(xal_sym_bang_p(head(m)))) and
            al_equal(string_downcase(str(head(m))), "or")):
            return xal_ta_flatten_or(xal_append_fast(tail(m), tail(xs)), non_nil_rev, has_nil)
        elif (pairp(m) and
            al_truthy(xal_proper_list_p(m)) and
            al_num_eq(xal_proper_list_len(m), 2) and
            symbolp(head(m)) and
            (not (head(m) is None)) and
            (not al_truthy(xal_sym_bang_p(head(m)))) and
            al_equal(string_downcase(str(head(m))), "?")):
            return xal_ta_flatten_or(cons(head(tail(m)), tail(xs)), non_nil_rev, True)
        else:
            cm = xal_canon_prim_type_expr(m)
            if al_truthy(xal_type_member_p(cm, non_nil_rev)):
                return xal_ta_flatten_or(tail(xs), non_nil_rev, has_nil)
            else:
                return xal_ta_flatten_or(tail(xs), cons(cm, non_nil_rev), has_nil)

