# [Alien pure view (python) | 198 fns, 0 structs | 4 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early.
# macro
def xan_let_ok(bnds, *body):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xan-let-ok"), tail(bnds), *body]]]]

# Discovered pure macro (via alien-fmt --discover-macros)
# Construct a (cons nil msg) error Result by concatenating two string fragments.
# macro
def xan_err_cat(a, b):
    return [sym("cons"), None, [sym("cat"), a, b]]

# Type aliases for common native verifier container, result, and predicate shapes.
type XanStrList = list[str]

type XanSymList = list[str]

type XanIntList = list[int]

type XanStrMap = dict[str, str]

type XanStrSet = dict[str, bool]

type XanSymSet = dict[str, bool]

type XanIntSet = dict[int, bool]

type XanIntUSet = dict[int, bool]

type XanIntAnyUMap = dict[int, Any]

type XanIntCntUMap = dict[int, int]

type XanAnyUMap = dict[Any, Any]

type XanStrPair = tuple[str, str]

type XanResPair = tuple[bool, Any]

type XanRes[A] = tuple[bool, A]

type XanPred[A] = Callable[[A], bool]

# Write text to stdout without duplicating a trailing newline.
# !caps: !io
def xan_write_stdout(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, -1), 10):
        return print(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print(s)

# Write text to stderr, falling back to stdout if /dev/stderr is absent.
# !caps: (!io !fs-ro)
def xan_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (not (sys_stat("/dev/stderr") is None)):
        if al_num_eq(al_at(s, -1), 10):
            return print_err(al_sub(s, 0, al_wrap((n - 1))))
        else:
            return print_err(s)
    else:
        return xan_write_stdout(s)

# Print a formatted alien-verify CLI error to stderr and return exit code 1.
# !caps: (!io !fs-ro)
def xan_err(msg: str) -> int:
    xan_write_stderr(("alien-verify: error: " + msg + "\n"))
    return 1

# Tail-recursively prepend reversed list elements onto a tail without stack growth.
def xan_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xan_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Concatenate two lists in O(n) via tail-recursive reverse-append.
def xan_append_fast[A](xs: list[A], ys: list[A]) -> list[A]:
    return xan_rev_append(reverse(xs), ys)

# Tail-recursively verify that every element of a list satisfies a predicate function.
def xan_list_all_p[A](pred: XanPred[A], xs: list[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xan_list_all_p(pred, tail(xs))
    else:
        return None

# Tail-recursively check whether some element of a list satisfies a predicate function.
def xan_list_any_p[A](pred: XanPred[A], xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xan_list_any_p(pred, tail(xs))

# Tail-recursively transform each list element through a pure function into a reversed accumulator.
def xan_list_map_rev[A, B](f: Callable[[A], B], xs: list[A], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xan_list_map_rev(f, tail(xs), cons(f(head(xs)), acc))

# Map a pure function over a list in linear time preserving element order.
def xan_list_map[A, B](f: Callable[[A], B], xs: list[A]) -> list[B]:
    return xan_list_map_rev(f, xs, None)

# Tail-recursive proper-list length counter returning -1 on improper/dotted lists.
def xan_proper_list_len_loop(xs: Any, acc: int) -> int:
    if (xs is None):
        return acc
    elif pairp(xs):
        return xan_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Return the length of a proper list, or -1 if improper/dotted.
def xan_proper_list_len(xs: Any) -> int:
    return xan_proper_list_len_loop(xs, 0)

# Return true if a value is a proper nil-terminated list.
def xan_proper_list_p(xs: Any) -> bool:
    return al_bool((xan_proper_list_len(xs) >= 0))

# Verify that every element of a proper list is a symbol.
def xan_all_symbols_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and symbolp(head(xs))):
        return xan_all_symbols_p(tail(xs))
    else:
        return None

# Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form.
def xan_law_form_valid_p(f):
    return (
        (xan_all_symbols_p(nth(2, f)) if al_truthy(xan_name_sym_p(head(tail(f)))) else None)
        if al_num_eq(xan_proper_list_len(f), 5)
        else None
    )

# Compute exact BigInt absolute value for GCD and linear-combination weights.
def xan_abs(n):
    if (n < 0):
        return (0 - n)
    else:
        return n

# Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts.
def xan_gcd_loop(a, b):
    if al_num_eq(b, 0):
        return a
    else:
        return xan_gcd_loop(b, (a % b))

# Exact ceiling division for d > 0 using Alien's exact floor division / and mod
def xan_ceil_div(a, d):
    q = al_div(a, d)
    r = (a % d)
    if al_num_eq(r, 0):
        return q
    else:
        return (q + 1)

# Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
# !caps: (!fs-ro !try)
def xan_regular_file_p(path: str) -> bool:
    r = xa_try((lambda : sys_stat(path)))
    if (not (vecp(r) and al_eq(al_at(r, 0), sym("ok")))):
        return None
    else:
        st = al_at(r, 1)
        return (
            al_bool((not (st is None))) and
            (al_bool((not al_truthy(nth(3, st)))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))
        )

# Format a nanosecond duration as milliseconds with one decimal place.
def xan_format_ms(dt_ns) -> str:
    safe_dt = (0 if (dt_ns < 0) else dt_ns)
    tenths = al_div((safe_dt + 50000), 100000)
    whole = al_div(tenths, 10)
    frac = (tenths % 10)
    return (str(whole) + "." + str(frac))

# Recognize a literal byte prefix without an interpreted per-byte loop.
def xan_str_starts_with_p(s: str, pfx: str) -> bool:
    return string_eq_at(s, 0, pfx)

# Return true if a literal byte substring is present.
def xan_str_contains_p(hay: str, needle: str) -> bool:
    return al_bool((string_find(hay, needle, 0) >= 0))

# Escape quotes, backslashes, and control characters for --json diagnostic output.
def xan_json_esc_loop(s: str, i: int, n: int, acc: XanStrList) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return xan_json_esc_loop(s, al_wrap((i + 1)), n, cons(
            ("\\\"" if al_num_eq(c, 34) else ("\\\\" if al_num_eq(c, 92) else ("\\n" if al_num_eq(c, 10) else ("\\r" if al_num_eq(c, 13) else ("\\t" if al_num_eq(c, 9) else (" " if (c < 32) else string_ref(s, i))))))),
            acc
        ))

# Format a string as a JSON-escaped double-quoted string literal.
def xan_json_str(s: str) -> str:
    return ("\"" + xan_json_esc_loop(s, 0, al_len(s), None) + "\"")

# Convert vector elements from high to low index into a list.
def xan_vec_to_list_loop[A](v: list[A], i: int, acc: list[A]) -> list[A]:
    if (i < 0):
        return acc
    else:
        return xan_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))

# Convert a vector literal into a list for AST scanning.
def xan_vec_to_list[A](v: list[A]) -> list[A]:
    return xan_vec_to_list_loop(v, al_wrap((al_len(v) - 1)), None)

# Runtime exact domain bounds (matching compiled Alien runtime & xa_lean)
def xan_fx_min():
    return (0 - 1152921504606846976)

# Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1).
def xan_fx_max():
    return 1152921504606846975

# Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes.
def xan_i64_raw_min():
    return (0 - 9223372036854775808)

# Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes.
def xan_i64_raw_max():
    return 9223372036854775807

# Return the maximum sound runtime container length bound (2^47).
def xan_vlen_max():
    return 140737488355328

# True for an exact integer literal outside the signed 64-bit range, whose only source type is the
# arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
def xan_bigint_lit_p(v) -> bool:
    return (numberp(v) and (al_bool((v > xan_i64_raw_max())) or al_bool((v < xan_i64_raw_min()))))

# Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds.
def xan_i32_min():
    return (0 - 2147483648)

# Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds.
def xan_i32_max():
    return 2147483647

# Return the runtime maximum element count cap for i64-vec and f64-vec allocations.
def xan_i64vec_cap():
    return 33554432

# Return the runtime maximum element count cap for i32-vec allocations.
def xan_i32vec_cap():
    return 134217724

# Return the runtime maximum element count cap for f32-vec allocations.
def xan_f32vec_cap():
    return 134217724

# Return the runtime maximum element count cap for u8-vec allocations.
def xan_u8vec_cap():
    return 268435456

# Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N).
def xan_tylen_max():
    return 1048576

# Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
# compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
# ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
# (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
# AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
# float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
# float literal, and is accepted).
def xan_has_f64_p(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rest = tail(stk)
        if f64p(x):
            return True
        elif pairp(x):
            return xan_has_f64_p(cons(head(x), cons(tail(x), rest)))
        elif vecp(x):
            return xan_has_f64_p(xan_rev_append(reverse(xan_vec_to_list(x)), rest))
        else:
            return xan_has_f64_p(rest)

# Parses Alien source with pure `try-parse-lisp` without `!try`, reporting syntax and f64-literal errors as `(nil . msg)`.
def xan_parse_lisp(src: str) -> XanResPair:
    r = try_parse_lisp(src)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return cons(None, ("parse error: " + str(al_at(r, 1))))
    elif al_truthy(xan_has_f64_p([al_at(r, 1)])):
        return cons(
            None,
            "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)"
        )
    else:
        return cons(True, al_at(r, 1))

# Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil.
def xan_bang_base_p(s):
    return (
        al_equal(s, "strbuf") or
        (
            al_equal(s, "vec") or
            (
                al_equal(s, "map") or
                (
                    al_equal(s, "i64-vec") or
                    (
                        al_equal(s, "f64-vec") or
                        (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
                    )
                )
            )
        )
    )

# Recognize a packed vector base name that may carry a length index, as in (i64-vec N).
def xan_packed_vec_base_p(s):
    return (
        al_equal(s, "i64-vec") or
        (
            al_equal(s, "i32-vec") or
            (al_equal(s, "u8-vec") or (al_equal(s, "f32-vec") or al_equal(s, "f64-vec")))
        )
    )

# Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap.
def xan_tylen_lit_p(x):
    return (
        numberp(x) and
        (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= xan_tylen_max()))))
    )

# Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
# (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
def xan_tylen_len_op(s):
    if al_equal(s, "i64-vec"):
        return sym("i64-vec-len")
    elif al_equal(s, "i32-vec"):
        return sym("i32-vec-len")
    elif al_equal(s, "u8-vec"):
        return sym("u8-vec-len")
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return sym("vec-len")
    else:
        return None

# Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it.
def xan_unbang_type_str(sym_2):
    s = string_downcase((str(sym_2) if symbolp(sym_2) else sym_2))
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        base = al_sub(s, 1, al_len(s))
        if al_truthy(xan_bang_base_p(base)):
            return base
        else:
            return s
    else:
        return s

# Recognize reserved built-in type and keyword names forbidden as type parameter or alias names.
def xan_builtin_type_name_p(s):
    return (
        al_equal(s, "any") or
        (
            al_equal(s, "val") or
            (
                al_equal(s, "t") or
                (
                    al_equal(s, "nil") or
                    (
                        al_equal(s, "_") or
                        (
                            al_equal(s, "i64") or
                            (
                                al_equal(s, "int") or
                                (
                                    al_equal(s, "integer") or
                                    (
                                        al_equal(s, "fixnum") or
                                        (
                                            al_equal(s, "num") or
                                            (
                                                al_equal(s, "number") or
                                                (
                                                    al_equal(s, "f64") or
                                                    (
                                                        al_equal(s, "float") or
                                                        (
                                                            al_equal(s, "bool") or
                                                            (
                                                                al_equal(s, "boolean") or
                                                                (
                                                                    al_equal(s, "str") or
                                                                    (
                                                                        al_equal(s, "string") or
                                                                        (
                                                                            al_equal(s, "sym") or
                                                                            (
                                                                                al_equal(s, "symbol") or
                                                                                (
                                                                                    al_equal(s, "slice") or
                                                                                    (
                                                                                        al_equal(s, "strbuf") or
                                                                                        (
                                                                                            al_equal(s, "ext-bytes") or
                                                                                            (
                                                                                                al_equal(s, "mut-bytes") or
                                                                                                (
                                                                                                    al_equal(s, "f64-vec") or
                                                                                                    (
                                                                                                        al_equal(s, "i64-vec") or
                                                                                                        (
                                                                                                            al_equal(s, "f32-vec") or
                                                                                                            (
                                                                                                                al_equal(s, "i32-vec") or
                                                                                                                (
                                                                                                                    al_equal(s, "u8-vec") or
                                                                                                                    (
                                                                                                                        al_equal(s, "vec") or
                                                                                                                        (
                                                                                                                            al_equal(s, "vector") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pvec") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "map") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "pid") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "pair") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "list") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "fn") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "function") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "?") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "or") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "&rest") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "tuple") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "future") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(s, "values") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(s, "struct") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(s, "defstruct") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(s, "data") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(s, "type") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(s, "module") or
                                                                                                                                                                                                    (al_equal(s, "import") or (al_equal(s, "export") or al_equal(s, "__xan_nom")))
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

# Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
# among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
# shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
# PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
def xan_decl_reserved_type_name_p(s) -> bool:
    return (
        (al_bool((not al_equal(s, "num"))) and al_bool((not al_equal(s, "number"))))
        if al_truthy(xan_builtin_type_name_p(s))
        else None
    )

# Check whether a symbol names a built-in Alien primitive or container type.
def xan_known_prim_type_p(sym_2):
    if (not symbolp(sym_2)):
        return None
    else:
        s = xan_unbang_type_str(sym_2)
        return (
            al_equal(s, "i64") or
            (
                al_equal(s, "int") or
                (
                    al_equal(s, "integer") or
                    (
                        al_equal(s, "fixnum") or
                        (
                            al_equal(s, "num") or
                            (
                                al_equal(s, "number") or
                                (
                                    al_equal(s, "f64") or
                                    (
                                        al_equal(s, "float") or
                                        (
                                            al_equal(s, "bool") or
                                            (
                                                al_equal(s, "boolean") or
                                                (
                                                    al_equal(s, "str") or
                                                    (
                                                        al_equal(s, "string") or
                                                        (
                                                            al_equal(s, "sym") or
                                                            (
                                                                al_equal(s, "symbol") or
                                                                (
                                                                    al_equal(s, "slice") or
                                                                    (
                                                                        al_equal(s, "strbuf") or
                                                                        (
                                                                            al_equal(s, "ext-bytes") or
                                                                            (
                                                                                al_equal(s, "mut-bytes") or
                                                                                (
                                                                                    al_equal(s, "f64-vec") or
                                                                                    (
                                                                                        al_equal(s, "i64-vec") or
                                                                                        (
                                                                                            al_equal(s, "f32-vec") or
                                                                                            (
                                                                                                al_equal(s, "i32-vec") or
                                                                                                (
                                                                                                    al_equal(s, "u8-vec") or
                                                                                                    (
                                                                                                        al_equal(s, "vec") or
                                                                                                        (
                                                                                                            al_equal(s, "vector") or
                                                                                                            (
                                                                                                                al_equal(s, "pvec") or
                                                                                                                (
                                                                                                                    al_equal(s, "map") or
                                                                                                                    (
                                                                                                                        al_equal(s, "pid") or
                                                                                                                        (
                                                                                                                            al_equal(s, "any") or
                                                                                                                            (
                                                                                                                                al_equal(s, "val") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "list") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "pair") or
                                                                                                                                        (al_equal(s, "fn") or (al_equal(s, "function") or al_equal(s, "future")))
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

# Return true if x is a bindable name: a symbol other than nil and t.
def xan_name_sym_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# Return true if a token is the '->' return-type separator symbol.
def xan_arrow_sym_p(x):
    return (symbolp(x) and al_equal(str(x), "->"))

# Return true if a symbol begins with '!' (capability annotation or uniqueness sigil).
def xan_sym_bang_p(x):
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33))))(str(x))
        if symbolp(x)
        else None
    )

# Validate a lowercased capability name against Alien's static capability set.
def xan_cap_name_valid_p(low):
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

# Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name.
def xan_eff_var_p(x):
    return (
        (
            lambda raw:
                (
                    (
                        (
                            (
                                lambda low:
                                    (
                                        al_bool((not al_equal(low, "pure"))) and
                                        (
                                            al_bool((not al_truthy(xan_cap_name_valid_p(low)))) and
                                            al_bool((not al_truthy(xan_bang_base_p(low))))
                                        )
                                    )
                            )(string_downcase(al_sub(raw, 1, al_len(raw))))
                            if (not al_truthy(xan_has_slash_p(raw)))
                            else None
                        )
                        if al_num_eq(al_at(raw, 0), 33)
                        else None
                    )
                    if (al_len(raw) > 1)
                    else None
                )
        )(str(x))
        if al_truthy(xan_name_sym_p(x))
        else None
    )

# Detect whether a header token is a capability annotation (!cap or (!cap ...)).
def xan_cap_form_p(c0):
    return al_or(xan_sym_bang_p(c0), lambda: (xan_sym_bang_p(head(c0)) if pairp(c0) else None))

# Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects.
def xan_parse_one_cap(sym_2, ep_set):
    if (not symbolp(sym_2)):
        return xan_err_cat("Unknown capability annotation: ", str(sym_2))
    else:
        raw = str(sym_2)
        if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
            return xan_err_cat("Unknown capability annotation: ", raw)
        else:
            low = string_downcase(al_sub(raw, 1, al_len(raw)))
            if al_equal(low, "pure"):
                return cons(None, "Capability error: functions are pure by default; !pure is removed")
            elif al_truthy(xan_cap_name_valid_p(low)):
                return cons(True, low)
            elif (al_truthy(xan_eff_var_p(sym_2)) and (not (ep_set is None)) and (sym_2 in ep_set)):
                return cons(True, string_downcase(raw))
            else:
                return xan_err_cat("Unknown capability annotation: ", raw)

# Validate and format a parenthesized list of capability annotations and in-scope effect variables.
def xan_parse_cap_list_loop(xs, hasother, acc, ep_set):
    if (xs is None):
        if (hasother is None):
            return cons(None, "Unknown capability annotation: empty capability list")
        else:
            return cons(True, [sym("effect"), None, bytes_concat(reverse(cons(")", acc)))])
    elif (not pairp(xs)):
        return cons(None, "Unknown capability annotation: invalid capability list")
    else:
        return xan_let_ok((pr(xan_parse_one_cap(head(xs), ep_set)))(), (
            lambda sep:
                (
                    lambda nacc:
                        xan_parse_cap_list_loop(tail(xs), True, nacc, ep_set)
                )(cons(str(head(xs)), cons(sep, acc)))
        )(("" if (tail(acc) is None) else " ")))

# Parse a function header capability clause into (vec cap-mode cap-err cap-spec).
def xan_parse_fn_cap_spec(c0, ep_set):
    if symbolp(c0):
        pr = xan_parse_one_cap(c0, ep_set)
        if (head(pr) is None):
            return [sym("effect"), tail(pr), str(c0)]
        else:
            return [sym("effect"), None, str(c0)]
    elif (pairp(c0) and al_truthy(xan_proper_list_p(c0))):
        res = xan_parse_cap_list_loop(c0, None, ["("], ep_set)
        if (head(res) is None):
            return [sym("effect"), tail(res), ""]
        else:
            return tail(res)
    else:
        return [sym("effect"), "Unknown capability annotation: invalid capability spec", ""]

# Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e).
def xan_valid_fn_eff_list_p(xs, ep_set):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        c = head(xs)
        if (not symbolp(c)):
            return None
        else:
            raw = str(c)
            if ((al_len(raw) < 2) or (not al_num_eq(al_at(raw, 0), 33))):
                return None
            else:
                low = string_downcase(al_sub(raw, 1, al_len(raw)))
                if (al_truthy(xan_cap_name_valid_p(low)) or
                    (al_truthy(xan_eff_var_p(c)) and (not (ep_set is None)) and (c in ep_set))):
                    return xan_valid_fn_eff_list_p(tail(xs), ep_set)
                else:
                    return None

# Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...).
def xan_valid_fn_eff_p(eff, ep_set):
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
                    xan_cap_name_valid_p(low),
                    lambda: (
                        (al_bool((not (ep_set is None))) and al_bool((eff in ep_set)))
                        if al_truthy(xan_eff_var_p(eff))
                        else None
                    )
                )
            )
    elif (pairp(eff) and al_truthy(xan_proper_list_p(eff))):
        return xan_valid_fn_eff_list_p(eff, ep_set)
    else:
        return None

# Compare two strings lexicographically by byte value for deterministic effect-set canonicalization.
def xan_str_lt_loop(a, b, i, na, nb):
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
        return xan_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# Insert a lowercased effect name into a strictly sorted deduplicated list.
def xan_insert_str_sorted(s, xs):
    if (xs is None):
        return [s]
    elif al_equal(s, head(xs)):
        return xs
    elif al_truthy(xan_str_lt_loop(s, head(xs), 0, al_len(s), al_len(head(xs)))):
        return cons(s, xs)
    else:
        return cons(head(xs), xan_insert_str_sorted(s, tail(xs)))

# Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names.
def xan_norm_fn_eff_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xan_norm_fn_eff_list(tail(xs), xan_insert_str_sorted(string_downcase(str(head(xs))), acc))

# Recognize the ':when' guard keyword inside match clauses.
def xan_when_kw_p(x):
    return (symbolp(x) and al_equal(string_downcase(str(x)), ":when"))

# Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions.
def xan_split_match_clause(cl):
    if ((not pairp(cl)) or (not al_truthy(xan_proper_list_p(cl)))):
        return [None, None, None, None, None]
    else:
        pat = head(cl)
        rest = tail(cl)
        if (pairp(rest) and al_truthy(xan_when_kw_p(head(rest)))):
            if (pairp(tail(rest)) and pairp(tail(tail(rest)))):
                return [True, pat, True, nth(1, rest), tail(tail(rest))]
            else:
                return [None, None, None, None, None]
        elif (rest is None):
            return [None, None, None, None, None]
        else:
            return [True, pat, None, True, rest]

# Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values.
def xan_special_head_p(op):
    return al_or(xan_pure_special_p(op), lambda: xan_special_decl_head_p(op))

# Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords.
# local
def xan_special_decl_head_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("->>")):
        return True
    elif al_equal(__xar_case_k, sym("def")):
        return True
    elif al_equal(__xar_case_k, sym("defun")):
        return True
    elif al_equal(__xar_case_k, sym("def-")):
        return True
    elif al_equal(__xar_case_k, sym("defun-local")):
        return True
    elif al_equal(__xar_case_k, sym("struct")):
        return True
    elif al_equal(__xar_case_k, sym("defstruct")):
        return True
    elif al_equal(__xar_case_k, sym("data")):
        return True
    elif al_equal(__xar_case_k, sym("law")):
        return True
    elif al_equal(__xar_case_k, sym("bidi-law")):
        return True
    elif al_equal(__xar_case_k, sym("verify-theorem")):
        return True
    elif al_equal(__xar_case_k, sym("module")):
        return True
    elif al_equal(__xar_case_k, sym("import")):
        return True
    elif al_equal(__xar_case_k, sym("export")):
        return True
    elif al_equal(__xar_case_k, sym("extern-c")):
        return True
    elif al_equal(__xar_case_k, sym("export-c")):
        return True
    elif al_equal(__xar_case_k, sym("requires")):
        return True
    elif al_equal(__xar_case_k, sym("ensures")):
        return True
    elif al_equal(__xar_case_k, sym("decreases")):
        return True
    else:
        return None

# Recognize all top-level and module-level function definition heads.
def xan_def_head_p(hd):
    return (
        al_eq(hd, sym("def")) or
        (al_eq(hd, sym("defun")) or (al_eq(hd, sym("def-")) or al_eq(hd, sym("defun-local"))))
    )

# Recognize pure special forms permitted inside verified pure expressions.
def xan_pure_special_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("quote")):
        return True
    elif al_equal(__xar_case_k, sym("__xa_vec_lit")):
        return True
    elif al_equal(__xar_case_k, sym("__xan_float")):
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
    elif al_equal(__xar_case_k, sym("lambda")):
        return True
    else:
        return None

# Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code.
def xan_impure_op_p(sym_2):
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
                                                                                    al_equal(s, "par-run") or
                                                                                    (
                                                                                        al_equal(s, "future") or
                                                                                        (
                                                                                            al_equal(s, "force") or
                                                                                            (
                                                                                                al_equal(s, "futurep") or
                                                                                                (
                                                                                                    al_equal(s, "spawn-future") or
                                                                                                    (
                                                                                                        al_equal(s, "await") or
                                                                                                        (
                                                                                                            al_equal(s, "self") or
                                                                                                            (
                                                                                                                al_equal(s, "send") or
                                                                                                                (
                                                                                                                    al_equal(s, "recv") or
                                                                                                                    (
                                                                                                                        al_equal(s, "recv-timeout") or
                                                                                                                        (
                                                                                                                            al_equal(s, "recv-match") or
                                                                                                                            (
                                                                                                                                al_equal(s, "monitor") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "demonitor") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "make-pid") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "spawn-link") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "spawn-monitor") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "trap-exit") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "__xa_recv_stash_take") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "__xa_recv_stash_put") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "__xa_recv_deadline") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "__xa_recv_mbox_raw") or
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
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-f64-dot-ptr") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "ffi-f64-dot-norm-ptr") or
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
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "ffi-ext-bytes-wrap") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "mut-bytes-set-u8!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "mut-bytes-set-u16!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "mut-bytes-set-u32!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "mut-bytes-set-i64!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "mut-bytes-fill!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "mut-bytes-copy-from!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                al_equal(s, "mut-bytes-swizzle4!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    al_equal(s, "mut-bytes-color-conv!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        al_equal(s, "mut-bytes-png-unfilter-row!") or
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            al_equal(s, "mut-bytes-yuv420-to-rgba!") or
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

# Allowlist of pure built-in functions permitted during the static purity audit.
def xan_pure_builtin_p(op):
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
    elif al_equal(__xar_case_k, sym("null")):
        return True
    elif al_equal(__xar_case_k, sym("not")):
        return True
    elif al_equal(__xar_case_k, sym("pairp")):
        return True
    elif al_equal(__xar_case_k, sym("numberp")):
        return True
    elif al_equal(__xar_case_k, sym("symbolp")):
        return True
    elif al_equal(__xar_case_k, sym("stringp")):
        return True
    elif al_equal(__xar_case_k, sym("fixnump")):
        return True
    elif al_equal(__xar_case_k, sym("vecp")):
        return True
    elif al_equal(__xar_case_k, sym("pvecp")):
        return True
    elif al_equal(__xar_case_k, sym("mapp")):
        return True
    elif al_equal(__xar_case_k, sym("pidp")):
        return True
    elif al_equal(__xar_case_k, sym("f64p")):
        return True
    elif al_equal(__xar_case_k, sym("slicep")):
        return True
    elif al_equal(__xar_case_k, sym("strbufp")):
        return True
    elif al_equal(__xar_case_k, sym("ext-bytes-p")):
        return True
    elif al_equal(__xar_case_k, sym("mut-bytes-p")):
        return True
    elif al_equal(__xar_case_k, sym("functionp")):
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
    elif al_equal(__xar_case_k, sym("vec-make")):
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
    elif al_equal(__xar_case_k, sym("pvec-empty")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-len")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-ref")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-set")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-push")):
        return True
    elif al_equal(__xar_case_k, sym("pvec-get-or")):
        return True
    elif al_equal(__xar_case_k, sym("list-head-or")):
        return True
    elif al_equal(__xar_case_k, sym("try-parse-lisp")):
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
    elif al_equal(__xar_case_k, sym("f64")):
        return True
    elif al_equal(__xar_case_k, sym("len")):
        return True
    elif al_equal(__xar_case_k, sym("at")):
        return True
    else:
        return None

# Reserve the native byte and word primitives without treating them as proved or exempting their range checks.
def xan_reserved_op_p(sym_2):
    return al_or(
        xan_special_head_p(sym_2),
        lambda: al_or(
            xan_pure_builtin_p(sym_2),
            lambda: al_or(
                xan_impure_op_p(sym_2),
                lambda: (
                    True
                    if al_eq(sym_2, sym("bytes-find-non-ascii"))
                    else (
                        True
                        if al_eq(sym_2, sym("u8-vec-copy-str"))
                        else (lambda __xar_k: (True if al_equal(__xar_k, sym("u8-vec-copy-str-2d")) or al_equal(__xar_k, sym("u8-vec-blit-2d")) or al_equal(__xar_k, sym("bytes-find-html-special")) or al_equal(__xar_k, sym("bytes-u16-at")) or al_equal(__xar_k, sym("bytes-u56-at")) or al_equal(__xar_k, sym("bytes-u16be-at")) or al_equal(__xar_k, sym("bytes-u32be-at")) or al_equal(__xar_k, sym("fxmulhi")) or al_equal(__xar_k, sym("strbuf-push-u16!")) or al_equal(__xar_k, sym("strbuf-push-u32!")) or al_equal(__xar_k, sym("strbuf-push-u56!")) or al_equal(__xar_k, sym("strbuf-push-u64!")) or al_equal(__xar_k, sym("bytes-f64-at")) or al_equal(__xar_k, sym("bytes-f32-at")) or al_equal(__xar_k, sym("bytes-f64be-at")) or al_equal(__xar_k, sym("bytes-ascii-upcase")) or al_equal(__xar_k, sym("bytes-ascii-downcase")) or al_equal(__xar_k, sym("bytes-xxh32")) or al_equal(__xar_k, sym("bytes-xxh64")) or al_equal(__xar_k, sym("bytes-xxh64-low")) or al_equal(__xar_k, sym("strbuf-push-f64!")) or al_equal(__xar_k, sym("strbuf-push-f32!")) or al_equal(__xar_k, sym("vec-make")) or al_equal(__xar_k, sym("f64->bits")) or al_equal(__xar_k, sym("bits->f64")) or al_equal(__xar_k, sym("f64-fma")) or al_equal(__xar_k, sym("f32-fma")) or al_equal(__xar_k, sym("f64-floor")) or al_equal(__xar_k, sym("f64-ceil")) or al_equal(__xar_k, sym("f64-trunc")) or al_equal(__xar_k, sym("f16-bits->f32")) or al_equal(__xar_k, sym("f32->f16-bits")) or al_equal(__xar_k, sym("i64-popcnt")) or al_equal(__xar_k, sym("i64-ctz")) or al_equal(__xar_k, sym("i64-clz")) or al_equal(__xar_k, sym("crc32-ieee-str")) or al_equal(__xar_k, sym("crc32-ieee-u8-vec")) or al_equal(__xar_k, sym("adler32-update")) or al_equal(__xar_k, sym("adler32-combine")) or al_equal(__xar_k, sym("u8-vec-u16-at")) or al_equal(__xar_k, sym("u8-vec-u32-at")) or al_equal(__xar_k, sym("u8-vec-u56-at")) or al_equal(__xar_k, sym("u8-vec-set-u16")) or al_equal(__xar_k, sym("u8-vec-set-u32")) or al_equal(__xar_k, sym("u8-vec-set-u56")) or al_equal(__xar_k, sym("u8-vec-copy")) or al_equal(__xar_k, sym("u8-vec-fill")) or al_equal(__xar_k, sym("u8-vec-eq-range")) else None))(sym_2)
                    )
                )
            )
        )
    )

# Module name validation & flattening
# Validate the leading ASCII letter or underscore of a module-name path segment.
def xan_mod_seg_start_p(c):
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_bool(al_num_eq(c, 95)))
    )

# Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment.
def xan_mod_seg_char_p(c):
    return al_or(
        xan_mod_seg_start_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Validate dot-separated module name segments (up to 8 segments, no empty segments).
def xan_mod_valid_name_loop(s, i, n, seg_len, seg_cnt):
    if (i >= n):
        return (al_bool((seg_len > 0)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            if (al_num_eq(seg_len, 0) or (seg_cnt >= 8)):
                return None
            else:
                return xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
        elif al_num_eq(seg_len, 0):
            if al_truthy(xan_mod_seg_start_p(c)):
                return xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            else:
                return None
        elif al_truthy(xan_mod_seg_char_p(c)):
            return xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        else:
            return None

# Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal).
def xan_mod_valid_name_p(s):
    return (
        (
            (xan_mod_valid_name_loop(s, 0, al_len(s), 0, 1) if (al_len(s) <= 64) else None)
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Find the index of the final '/' byte in a symbol/module string, or -1 if none.
def xan_last_slash_loop(s, i, last):
    if (i >= al_len(s)):
        return last
    else:
        return xan_last_slash_loop(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Return true if a string contains a '/' qualified-reference separator.
def xan_has_slash_p(s):
    return al_bool((xan_last_slash_loop(s, 0, -1) >= 0))

# Construct the flattened module-qualified symbol <module>__<name>.
def xan_mod_qual_sym(mname, name):
    return string_to_symbol((mname + "__" + name))

# Fast-path check for whether a program contains any top-level module or import forms.
def xan_mod_has_forms_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (al_eq(head(f), sym("module")) or al_eq(head(f), sym("import")))):
            return True
        else:
            return xan_mod_has_forms_p(tail(forms))

# Parse a plain or parameterized struct/data/type header into (name . type-params).
def xan_parse_type_header(hdr):
    if al_truthy(xan_name_sym_p(hdr)):
        return cons(hdr, None)
    elif (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        (xan_proper_list_len(hdr) >= 2) and
        al_truthy(xan_name_sym_p(head(hdr))) and
        al_truthy(xan_all_symbols_p(tail(hdr)))):
        return hdr
    else:
        return None

# Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
# `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
def xan_hdr_params_ok_p(ps):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif (xan_hdr_param_tv(head(ps)) is None):
        return None
    else:
        return xan_hdr_params_ok_p(tail(ps))

# Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
# header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
def xan_parse_def_header(hdr):
    if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))):
        return cons(hdr, None)
    elif (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        (xan_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)) and
        al_truthy(xan_hdr_params_ok_p(tail(hdr)))):
        return hdr
    else:
        return None

# Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
# without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
def xan_mod_where_split(ps, acc):
    if (not pairp(ps)):
        return cons(reverse(acc), None)
    elif al_eq(head(ps), sym(":where")):
        return cons(reverse(acc), ps)
    else:
        return xan_mod_where_split(tail(ps), cons(head(ps), acc))

# Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
# xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
def xan_mod_parse_where_hdr(h):
    if (pairp(h) and al_truthy(xan_proper_list_p(h))):
        sp = xan_mod_where_split(tail(h), None)
        return cons(xan_parse_def_header((head(h) if (head(sp) is None) else cons(head(h), head(sp)))), tail(sp))
    else:
        return cons(xan_parse_def_header(h), None)

# Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
# admitting Wave-T9B effect binders (!e) alongside value type parameters.
def xan_validate_tparams_loop(tps, seen, ctx):
    if (tps is None):
        return cons(True, None)
    else:
        tp = head(tps)
        if ((not symbolp(tp)) or (tp is None) or al_eq(tp, True)):
            return cons(None, ("Invalid type parameter in " + ctx + ": " + str(tp)))
        else:
            raw = str(tp)
            low = string_downcase(raw)
            if ((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 33)):
                if (not al_truthy(xan_eff_var_p(tp))):
                    return cons(None, ("Invalid effect parameter '" + raw + "' in " + ctx))
                elif (low in seen):
                    return cons(None, ("Duplicate effect parameter '" + low + "' in " + ctx))
                else:
                    return xan_validate_tparams_loop(tail(tps), map_put(seen, low, True), ctx)
            elif (al_num_eq(al_len(raw), 0) or
                al_truthy(xan_has_slash_p(raw)) or
                al_truthy(xan_builtin_type_name_p(low))):
                return cons(None, ("Invalid type parameter '" + raw + "' in " + ctx))
            elif (low in seen):
                return cons(None, ("Duplicate type parameter '" + low + "' in " + ctx))
            else:
                return xan_validate_tparams_loop(tail(tps), map_put(seen, low, True), ctx)

# Validate a list of type parameter symbols for struct, data, or type alias declarations.
def xan_validate_tparams(tps, ctx):
    return xan_validate_tparams_loop(tps, {}, ctx)

# Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects.
def xan_tparam_epflags_loop(tps, any, acc):
    if (tps is None):
        if al_truthy(any):
            return reverse(acc)
        else:
            return None
    else:
        e = xan_sym_bang_p(head(tps))
        return xan_tparam_epflags_loop(tail(tps), (any if al_truthy(any) else e), cons(e, acc))

# Return the positional effect-binder flags of a type header so use sites can check each argument's position.
def xan_tparam_epflags(tps):
    return xan_tparam_epflags_loop(tps, None, None)

# Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters.
def xan_tmap_entry(tps):
    fl = xan_tparam_epflags(tps)
    if (fl is None):
        return xan_proper_list_len(tps)
    else:
        return cons(xan_proper_list_len(tps), fl)

# Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
# generic ADTs from structs, containers and type aliases before `dmap` is built.
def xan_tmap_entry_data(tps):
    return [sym("data"), xan_proper_list_len(tps), xan_tparam_epflags(tps)]

# Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector.
def xan_tmap_arity(tmap, tn):
    v = tmap.get(tn)
    if vecp(v):
        return al_at(v, 1)
    elif pairp(v):
        return head(v)
    else:
        return v

# Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters.
def xan_tmap_epflags(tmap, tn):
    v = tmap.get(tn)
    if vecp(v):
        return al_at(v, 2)
    elif pairp(v):
        return tail(v)
    else:
        return None

# True when `tn` is registered in `tmap` as a declared `data` (ADT) type.
def xan_tmap_data_p(tmap, tn):
    return (
        al_bool((not (tmap is None))) and
        (al_bool((tn in tmap)) and (vecp(tmap.get(tn)) and al_eq(al_at(tmap.get(tn), 0), sym("data"))))
    )

# Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
# entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
def xan_hdr_param_tv(p):
    if symbolp(p):
        return p
    elif (pairp(p) and
        al_truthy(xan_proper_list_p(p)) and
        (xan_proper_list_len(p) >= 2) and
        symbolp(head(p)) and
        al_truthy(xan_all_symbols_p(tail(p)))):
        return head(p)
    else:
        return None

# Tail-recursively split and validate polymorphic function header params into value type params and !e effect params.
def xan_split_def_params_loop(ps, seen_tp, seen_ep, tps, eps, ctx):
    if (ps is None):
        return cons(True, cons(reverse(tps), reverse(eps)))
    else:
        p = xan_hdr_param_tv(head(ps))
        if ((not symbolp(p)) or (p is None) or al_eq(p, True)):
            return cons(None, ("Invalid parameter in " + ctx + ": " + str(head(ps))))
        else:
            raw = str(p)
            low = string_downcase(raw)
            if ((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 33)):
                if (not al_truthy(xan_eff_var_p(p))):
                    return cons(None, ("Invalid effect parameter '" + raw + "' in " + ctx))
                elif (low in seen_ep):
                    return cons(None, ("Duplicate effect parameter '" + low + "' in " + ctx))
                else:
                    return xan_split_def_params_loop(tail(ps), seen_tp, map_put(seen_ep, low, True), tps, cons(p, eps), ctx)
            elif (al_num_eq(al_len(raw), 0) or
                al_truthy(xan_has_slash_p(raw)) or
                al_truthy(xan_builtin_type_name_p(low))):
                return cons(None, ("Invalid type parameter '" + raw + "' in " + ctx))
            elif (low in seen_tp):
                return cons(None, ("Duplicate type parameter '" + low + "' in " + ctx))
            else:
                return xan_split_def_params_loop(tail(ps), map_put(seen_tp, low, True), seen_ep, cons(p, tps), eps, ctx)

# Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams).
def xan_split_def_params(ps, ctx):
    return xan_split_def_params_loop(ps, {}, {}, None, None, ctx)

# Return true if a token is the '&rest' variadic parameter keyword.
def xan_rest_kw_p(x):
    return (symbolp(x) and al_equal(string_downcase(str(x)), "&rest"))

# Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T).
def xan_rest_type_valid_p(ty):
    if symbolp(ty):
        return al_equal(string_downcase(str(ty)), "list")
    elif (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        al_num_eq(xan_proper_list_len(ty), 2) and
        symbolp(head(ty))):
        return al_equal(string_downcase(str(head(ty))), "list")
    else:
        return None

# Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries.
def xan_parse_bind_specs_loop(specs, seen, names, has_t, acc, ctx):
    if (specs is None):
        return cons(True, [reverse(names), reverse(acc), has_t])
    else:
        s = head(specs)
        if (al_truthy(xan_name_sym_p(s)) and (not al_truthy(xan_rest_kw_p(s)))):
            if (s in seen):
                return cons(None, ("Duplicate binder '" + str(s) + "' in " + ctx))
            else:
                return xan_parse_bind_specs_loop(tail(specs), map_put(seen, s, True), cons(s, names), has_t, cons([s, None, None], acc), ctx)
        elif (pairp(s) and
            al_truthy(xan_proper_list_p(s)) and
            al_num_eq(xan_proper_list_len(s), 2) and
            al_truthy(xan_name_sym_p(head(s))) and
            (not al_truthy(xan_rest_kw_p(head(s))))):
            nm = head(s)
            ty = head(tail(s))
            if (nm in seen):
                return cons(None, ("Duplicate binder '" + str(nm) + "' in " + ctx))
            else:
                return xan_parse_bind_specs_loop(tail(specs), map_put(seen, nm, True), cons(nm, names), True, cons([nm, True, ty], acc), ctx)
        else:
            return cons(None, ("Malformed binder in " + ctx + ": " + str(s)))

# Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed).
def xan_parse_bind_specs(specs, ctx):
    if ((not al_truthy(xan_proper_list_p(specs))) or (specs is None)):
        return cons(None, ("Malformed binder list in " + ctx))
    else:
        return xan_parse_bind_specs_loop(specs, {}, None, None, None, ctx)

# Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items.
def xan_parse_lambda_rest(tail_2, seen, names, has_t, acc, ctx):
    if ((tail_2 is None) or (not pairp(tail_2)) or (not (tail(tail_2) is None))):
        return cons(None, ("Malformed &rest parameter in " + ctx + ": expected exactly one trailing parameter"))
    else:
        p = head(tail_2)
        if (al_truthy(xan_name_sym_p(p)) and (not al_truthy(xan_rest_kw_p(p)))):
            if (p in seen):
                return cons(None, ("Duplicate lambda parameter '" + str(p) + "' in " + ctx))
            else:
                return cons(True, [reverse(cons(p, names)), reverse(acc), has_t, True, [p, None, None]])
        elif (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 2) and
            al_truthy(xan_name_sym_p(head(p))) and
            (not al_truthy(xan_rest_kw_p(head(p))))):
            nm = head(p)
            ty = head(tail(p))
            if (nm in seen):
                return cons(None, ("Duplicate lambda parameter '" + str(nm) + "' in " + ctx))
            else:
                return cons(True, [reverse(cons(nm, names)), reverse(acc), True, True, [nm, True, ty]])
        else:
            return cons(None, ("Malformed &rest lambda parameter in " + ctx + ": " + str(p)))

# Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec).
def xan_parse_lambda_params_loop(ps, seen, names, has_t, acc, ctx):
    if (ps is None):
        return cons(True, [reverse(names), reverse(acc), has_t, None, None])
    else:
        p = head(ps)
        if al_truthy(xan_rest_kw_p(p)):
            return xan_parse_lambda_rest(tail(ps), seen, names, has_t, acc, ctx)
        elif al_truthy(xan_name_sym_p(p)):
            if (p in seen):
                return cons(None, ("Duplicate lambda parameter '" + str(p) + "' in " + ctx))
            else:
                return xan_parse_lambda_params_loop(tail(ps), map_put(seen, p, True), cons(p, names), has_t, cons([p, None, None], acc), ctx)
        elif (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 2) and
            al_truthy(xan_name_sym_p(head(p))) and
            (not al_truthy(xan_rest_kw_p(head(p))))):
            nm = head(p)
            ty = head(tail(p))
            if (nm in seen):
                return cons(None, ("Duplicate lambda parameter '" + str(nm) + "' in " + ctx))
            else:
                return xan_parse_lambda_params_loop(tail(ps), map_put(seen, nm, True), cons(nm, names), True, cons([nm, True, ty], acc), ctx)
        else:
            return cons(None, ("Malformed lambda parameter in " + ctx + ": " + str(p)))

# Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec).
def xan_split_lambda(expr, ctx):
    if ((not pairp(expr)) or
        (not al_truthy(xan_proper_list_p(expr))) or
        (xan_proper_list_len(expr) < 3) or
        (not al_truthy(xan_proper_list_p(head(tail(expr)))))):
        return cons(None, ("Malformed lambda in " + ctx))
    else:
        return xan_let_ok((pv(xan_parse_lambda_params_loop(head(tail(expr)), {}, None, None, None, ctx)))(), (
            lambda rest:
                (
                    (
                        cons(None, ("Malformed lambda return annotation or empty body in " + ctx))
                        if ((not pairp(tail(rest))) or (not pairp(tail(tail(rest)))))
                        else cons(
                            True,
                            [
                                al_at(pv, 0),
                                al_at(pv, 1),
                                al_at(pv, 2),
                                True,
                                head(tail(rest)),
                                tail(tail(rest)),
                                al_at(pv, 3),
                                al_at(pv, 4)
                            ]
                        )
                    )
                    if (pairp(rest) and al_truthy(xan_arrow_sym_p(head(rest))))
                    else (
                        cons(None, ("Empty lambda body in " + ctx))
                        if (rest is None)
                        else cons(True, [al_at(pv, 0), al_at(pv, 1), al_at(pv, 2), None, None, rest, al_at(pv, 3), al_at(pv, 4)])
                    )
                )
        )(tail(tail(expr))))

# Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists.
def xan_extract_binder_names(specs, acc):
    if (not pairp(specs)):
        return reverse(acc)
    elif al_truthy(xan_rest_kw_p(head(specs))):
        return xan_extract_binder_names(tail(specs), acc)
    elif symbolp(head(specs)):
        return xan_extract_binder_names(tail(specs), cons(head(specs), acc))
    elif (pairp(head(specs)) and symbolp(head(head(specs)))):
        return xan_extract_binder_names(tail(specs), cons(head(head(specs)), acc))
    else:
        return xan_extract_binder_names(tail(specs), acc)

# Register module-local struct field accessors and updaters while forbidding builtin shadowing.
def xan_mod_add_struct_names(nstr, fields, defmap):
    if (fields is None):
        return cons(True, defmap)
    else:
        f0 = head(fields)
        fsym = (head(f0) if pairp(f0) else f0)
        if ((not symbolp(fsym)) or
            (fsym is None) or
            al_eq(fsym, True) or
            al_truthy(xan_has_slash_p(str(fsym)))):
            return xan_err_cat("Module error: invalid struct field in ", nstr)
        else:
            fnm = string_downcase(str(fsym))
            get_nm = (nstr + "-" + fnm)
            with_nm = (nstr + "-with-" + fnm)
            if (al_truthy(xan_reserved_op_p(string_to_symbol(get_nm))) or
                al_truthy(xan_reserved_op_p(string_to_symbol(with_nm)))):
                return xan_err_cat("Module error: struct accessor/updater shadows builtin in ", nstr)
            else:
                d1 = map_put(defmap, get_nm, True)
                d2 = map_put(d1, with_nm, True)
                return xan_mod_add_struct_names(nstr, tail(fields), d2)

# Register module-local ADT variant field accessors while forbidding builtin shadowing.
def xan_mod_add_data_var_fields(vn, fspecs, defmap):
    if (fspecs is None):
        return cons(True, defmap)
    else:
        f0 = head(fspecs)
        fsym = (head(f0) if pairp(f0) else f0)
        if ((not symbolp(fsym)) or
            (fsym is None) or
            al_eq(fsym, True) or
            al_truthy(xan_has_slash_p(str(fsym)))):
            return xan_err_cat("Module error: invalid field in variant ", vn)
        else:
            acc_nm = (vn + "-" + string_downcase(str(fsym)))
            if al_truthy(xan_reserved_op_p(string_to_symbol(acc_nm))):
                return cons(None, ("Module error: variant accessor '" + acc_nm + "' shadows builtin"))
            else:
                return xan_mod_add_data_var_fields(vn, tail(fspecs), map_put(defmap, acc_nm, True))

# Register module-local ADT variant constructors, predicates, and nullary/ctor tags.
def xan_mod_add_data_vars(tname, vars, defmap, adtset):
    if (vars is None):
        return cons(True, cons(defmap, adtset))
    else:
        v = head(vars)
        vsym = (v if symbolp(v) else (head(v) if pairp(v) else None))
        if ((not symbolp(vsym)) or
            (vsym is None) or
            al_eq(vsym, True) or
            al_truthy(xan_has_slash_p(str(vsym)))):
            return xan_err_cat("Module error: invalid variant in ", tname)
        else:
            vn = string_downcase(str(vsym))
            fspecs = (None if symbolp(v) else (tail(v) if al_truthy(xan_proper_list_p(tail(v))) else None))
            if (al_truthy(xan_reserved_op_p(vsym)) or
                al_truthy(xan_reserved_op_p(string_to_symbol((vn + "-p"))))):
                return cons(None, ("Module error: variant '" + vn + "' shadows builtin/special op"))
            else:
                d1 = map_put(map_put(defmap, (vn + "-p"), True), vn, True)
                return xan_let_ok((fr(xan_mod_add_data_var_fields(vn, fspecs, d1)))(), (
                    lambda a1:
                        xan_mod_add_data_vars(tname, tail(vars), fr, a1)
                )(map_put(adtset, vn, (sym("nullary") if (fspecs is None) else sym("ctor")))))

# Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once.
def xan_mod_collect_exps(syms, mname, exps, seen):
    if (syms is None):
        return cons(True, cons(exps, seen))
    else:
        s = head(syms)
        if ((not symbolp(s)) or (s is None) or al_eq(s, True) or al_truthy(xan_has_slash_p(str(s)))):
            return xan_err_cat("Module error: invalid export in module ", mname)
        else:
            nm = string_downcase(str(s))
            if (nm in seen):
                return xan_mod_collect_exps(tail(syms), mname, exps, seen)
            else:
                return xan_mod_collect_exps(tail(syms), mname, cons(nm, exps), map_put(seen, nm, True))

# A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
def xan_mod_assoc_entry_p(e):
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (al_bool((not (head(e) is None))) and al_equal(string_downcase(str(head(e))), ":type"))
        )
    )

# Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
# scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
def xan_mod_assoc_name(e, mname):
    nm = (head(tail(e)) if pairp(tail(e)) else None)
    if ((not symbolp(nm)) or (nm is None) or al_eq(nm, True) or al_truthy(xan_has_slash_p(str(nm)))):
        return xan_err_cat("Module error: malformed associated type in module ", mname)
    elif al_truthy(xan_decl_reserved_type_name_p(string_downcase(str(nm)))):
        return cons(
            None,
            ("Module error: associated type '" + string_downcase(str(nm)) + "' shadows a builtin type name in module " + mname)
        )
    else:
        return cons(True, string_downcase(str(nm)))

# Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
# bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
def xan_mod_scan_trait_items(items, mname, defmap, typmap):
    if (items is None):
        return cons(True, cons(defmap, typmap))
    elif (symbolp(head(items)) and
        al_equal(string_downcase(str(head(items))), ":super") and
        pairp(tail(items))):
        return xan_mod_scan_trait_items(tail(tail(items)), mname, defmap, typmap)
    elif (not (pairp(head(items)) and
        al_truthy(xan_proper_list_p(head(items))) and
        symbolp(head(head(items))))):
        return xan_err_cat("Module error: malformed trait member in module ", mname)
    elif al_truthy(xan_mod_assoc_entry_p(head(items))):
        return xan_let_ok((an(xan_mod_assoc_name(head(items), mname)))(), xan_mod_scan_trait_items(tail(items), mname, defmap, map_put(typmap, an, True)))
    else:
        it = head(items)
        msym = (
            (head(tail(it)) if pairp(tail(it)) else None)
            if al_truthy(xan_def_head_p(head(it)))
            else head(it)
        )
        if ((not symbolp(msym)) or
            (msym is None) or
            al_eq(msym, True) or
            al_truthy(xan_has_slash_p(str(msym))) or
            al_truthy(xan_reserved_op_p(msym))):
            return xan_err_cat("Module error: invalid trait method name in module ", mname)
        else:
            return xan_mod_scan_trait_items(tail(items), mname, map_put(defmap, string_downcase(str(msym)), True), typmap)

# True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
# checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
def xan_mod_tyvar_list_p(xs):
    if (xs is None):
        return True
    elif (not (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None)) and (not al_eq(head(xs), True)))):
        return None
    else:
        return xan_mod_tyvar_list_p(tail(xs))

# Validate a module-scoped trait header and index the names it contributes to its module's scope.
def xan_mod_scan_trait(f, mname, defmap, typmap):
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        (xan_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)) and
        (not al_truthy(xan_has_slash_p(str(head(hdr))))) and
        al_truthy(xan_mod_tyvar_list_p(tail(hdr))))):
        return xan_err_cat("Module error: malformed trait header in module ", mname)
    else:
        tn = string_downcase(str(head(hdr)))
        if al_truthy(xan_decl_reserved_type_name_p(tn)):
            return cons(None, ("Module error: trait '" + tn + "' shadows a builtin type name in module " + mname))
        else:
            return xan_mod_scan_trait_items(tail(tail(f)), mname, defmap, map_put(typmap, tn, True))

# Scan module body -> (cons t (vec exps defmap typmap adtset imps))
def xan_mod_scan_body(body, mname, exps, expseen, defmap, typmap, adtset, imps):
    if (body is None):
        return cons(True, [reverse(exps), defmap, typmap, adtset, reverse(imps)])
    else:
        f = head(body)
        if ((not pairp(f)) or (not al_truthy(xan_proper_list_p(f))) or (not symbolp(head(f)))):
            return xan_err_cat("Module error: malformed form inside module ", mname)
        else:
            hd = head(f)
            if al_eq(hd, sym("module")):
                return cons(None, "Module error: nested modules are not allowed")
            elif al_eq(hd, sym("import")):
                if ((tail(f) is None) or
                    (not symbolp(head(tail(f)))) or
                    (not al_truthy(xan_mod_valid_name_p(string_downcase(str(head(tail(f)))))))):
                    return xan_err_cat("Module error: invalid import inside module ", mname)
                else:
                    return xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, cons(f, imps))
            elif al_eq(hd, sym("export")):
                return xan_let_ok((er(xan_mod_collect_exps(tail(f), mname, exps, expseen)))(), xan_mod_scan_body(tail(body), mname, head(er), tail(er), defmap, typmap, adtset, imps))
            elif al_truthy(xan_def_head_p(hd)):
                hdr = (head(xan_mod_parse_where_hdr(head(tail(f)))) if pairp(tail(f)) else None)
                if ((xan_proper_list_len(f) < 4) or
                    (hdr is None) or
                    al_truthy(xan_has_slash_p(str(head(hdr)))) or
                    (not al_truthy(xan_proper_list_p(nth(2, f))))):
                    return xan_err_cat("Module error: invalid def in module ", mname)
                elif al_truthy(xan_reserved_op_p(head(hdr))):
                    return cons(
                        None,
                        ("Module error: cannot redefine builtin/special op '" + str(head(hdr)) + "' in module " + mname)
                    )
                else:
                    return xan_let_ok((_tchk(xan_split_def_params(tail(hdr), ("def " + str(head(hdr)) + " in module " + mname))))(), xan_mod_scan_body(tail(body), mname, exps, expseen, map_put(defmap, string_downcase(str(head(hdr))), True), typmap, adtset, imps))
            elif al_eq(hd, sym("type")):
                hdr = (xan_parse_type_header(head(tail(f))) if al_num_eq(xan_proper_list_len(f), 3) else None)
                if ((hdr is None) or
                    al_truthy(xan_has_slash_p(str(head(hdr)))) or
                    al_truthy(xan_sym_bang_p(head(hdr)))):
                    return xan_err_cat("Module error: invalid type alias in module ", mname)
                else:
                    tn = string_downcase(str(head(hdr)))
                    if (al_truthy(xan_reserved_op_p(head(hdr))) or al_truthy(xan_decl_reserved_type_name_p(tn))):
                        return cons(
                            None,
                            ("Module error: type alias '" + tn + "' shadows reserved/builtin name in module " + mname)
                        )
                    else:
                        return xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), ("type " + tn + " in module " + mname))))(), xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, map_put(typmap, tn, True), adtset, imps))
            elif (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
                hdr = (xan_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if ((hdr is None) or al_truthy(xan_has_slash_p(str(head(hdr))))):
                    return xan_err_cat("Module error: invalid struct in module ", mname)
                else:
                    tn = string_downcase(str(head(hdr)))
                    if (al_truthy(xan_reserved_op_p(head(hdr))) or
                        al_truthy(xan_reserved_op_p(string_to_symbol(("make-" + tn)))) or
                        al_truthy(xan_reserved_op_p(string_to_symbol((tn + "-p"))))):
                        return cons(None, ("Module error: struct '" + tn + "' shadows builtin/special op in module " + mname))
                    else:
                        return xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), ("struct " + tn + " in module " + mname))))(), (
                            lambda d0:
                                xan_let_ok((sr(xan_mod_add_struct_names(tn, tail(tail(f)), d0)))(), xan_mod_scan_body(tail(body), mname, exps, expseen, sr, map_put(typmap, tn, True), adtset, imps))
                        )(map_put(map_put(map_put(defmap, ("make-" + tn), True), (tn + "-p"), True), tn, True)))
            elif al_eq(hd, sym("data")):
                hdr = (xan_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
                if ((hdr is None) or al_truthy(xan_has_slash_p(str(head(hdr))))):
                    return xan_err_cat("Module error: invalid data in module ", mname)
                else:
                    tn = string_downcase(str(head(hdr)))
                    if (al_truthy(xan_reserved_op_p(head(hdr))) or
                        al_truthy(xan_reserved_op_p(string_to_symbol((tn + "-p"))))):
                        return cons(None, ("Module error: data '" + tn + "' shadows builtin/special op in module " + mname))
                    else:
                        return xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), ("data " + tn + " in module " + mname))))(vr(xan_mod_add_data_vars(tn, tail(tail(f)), map_put(defmap, (tn + "-p"), True), adtset))), xan_mod_scan_body(tail(body), mname, exps, expseen, head(vr), map_put(typmap, tn, True), tail(vr), imps))
            elif (al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")) or al_eq(hd, sym("verify-theorem"))):
                return xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
            elif al_eq(hd, sym("trait")):
                return xan_let_ok((tr(xan_mod_scan_trait(f, mname, defmap, typmap)))(), xan_mod_scan_body(tail(body), mname, exps, expseen, head(tr), tail(tr), adtset, imps))
            elif al_eq(hd, sym("impl")):
                return xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
            else:
                return cons(None, ("Module error: unsupported form (" + str(hd) + ") inside module " + mname))

# Verify that every symbol listed in a module's export set is actually defined in that module.
def xan_mod_verify_exports(exps, defmap, typmap, mname):
    if (exps is None):
        return cons(True, None)
    else:
        nm = head(exps)
        if ((nm in defmap) or (nm in typmap)):
            return xan_mod_verify_exports(tail(exps), defmap, typmap, mname)
        else:
            return cons(None, ("Module error: exported name '" + nm + "' not defined in module " + mname))

# Parse :as alias and :only symbol-list options on an (import ...) form.
def xan_mod_parse_import_opts(opts, alias, onlys, has_only):
    if (opts is None):
        return cons(True, [alias, onlys, has_only])
    else:
        kw = head(opts)
        if (symbolp(kw) and
            al_equal(string_downcase(str(kw)), ":as") and
            pairp(tail(opts)) and
            symbolp(head(tail(opts))) and
            (not al_truthy(xan_has_slash_p(str(head(tail(opts))))))):
            return xan_mod_parse_import_opts(tail(tail(opts)), string_downcase(str(head(tail(opts)))), onlys, has_only)
        elif (symbolp(kw) and
            al_equal(string_downcase(str(kw)), ":only") and
            pairp(tail(opts)) and
            al_truthy(xan_proper_list_p(head(tail(opts)))) and
            al_truthy(xan_all_symbols_p(head(tail(opts))))):
            return xan_mod_parse_import_opts(tail(tail(opts)), alias, head(tail(opts)), True)
        else:
            return cons(None, "Module error: invalid import option")

# Convert a list of symbols or strings into a lowercased string membership map.
def xan_mod_list_to_str_set[A](syms: list[A], m: XanStrSet) -> XanStrSet:
    if (syms is None):
        return m
    else:
        return xan_mod_list_to_str_set(tail(syms), map_put(m, string_downcase(str(head(syms))), True))

# Verify that every symbol requested in an import's :only list is exported by the target module.
def xan_mod_check_only_exported(onlys: XanSymList, exp_set: XanStrSet, target: str) -> XanResPair:
    if (onlys is None):
        return cons(True, None)
    else:
        nm = string_downcase(str(head(onlys)))
        if (nm in exp_set):
            return xan_mod_check_only_exported(tail(onlys), exp_set, target)
        else:
            return cons(None, ("Module error: '" + nm + "' is not exported by module " + target))

# Check whether an imported symbol's (module . name) origin is a nullary ADT constructor.
def xan_mod_is_nullary_orig_p(orig, mods):
    return (
        pairp(orig) and
        (
            al_bool((head(orig) in mods)) and
            al_eq((al_at(mods.get(head(orig)), 3)).get(tail(orig)), sym("nullary"))
        )
    )

# Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins.
def xan_mod_add_unqual_exps(exps, target, only_set, has_only, mods, umap, amb, uorig):
    if (exps is None):
        return [umap, amb, uorig]
    else:
        nm = head(exps)
        if (al_truthy(has_only) and (not (nm in only_set))):
            return xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, umap, amb, uorig)
        else:
            q = xan_mod_qual_sym(target, nm)
            if ((nm in umap) and (not al_eq(umap.get(nm), q))):
                old_o = al_map_get_or(uorig, nm, None)
                any_null = (
                    True
                    if al_eq(old_o, sym("amb-null"))
                    else al_or(
                        xan_mod_is_nullary_orig_p(old_o, mods),
                        lambda: xan_mod_is_nullary_orig_p(cons(target, nm), mods)
                    )
                )
                uorig1 = (map_put(uorig, nm, sym("amb-null")) if al_truthy(any_null) else map_del(uorig, nm))
                return xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, umap, map_put(amb, nm, True), uorig1)
            else:
                return xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, map_put(umap, nm, q), amb, map_put(uorig, nm, cons(target, nm)))

# Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin)
def xan_mod_build_impenv(imps, cur_mod, mods, umap, amb, amap, iset, uorig):
    if (imps is None):
        return cons(True, [umap, amb, amap, iset, uorig])
    else:
        f = head(imps)
        target = string_downcase(str(head(tail(f))))
        if ((not (cur_mod is None)) and al_equal(target, cur_mod)):
            return cons(None, ("Module error: circular import " + cur_mod + " -> " + cur_mod))
        elif (not (target in mods)):
            return cons(None, ("Module error: unknown imported module '" + target + "'"))
        else:
            return xan_let_ok((ov(xan_mod_parse_import_opts(tail(tail(f)), None, None, None)))(), (
                lambda alias:
                    (
                        lambda onlys:
                            (
                                lambda has_only:
                                    (
                                        lambda minfo:
                                            (
                                                lambda exps:
                                                    (
                                                        lambda expset:
                                                            xan_let_ok((cr(
                                                                (
                                                                    xan_mod_check_only_exported(onlys, expset, target)
                                                                    if al_truthy(has_only)
                                                                    else cons(True, None)
                                                                )
                                                            ))(), (
                                                                lambda only_set:
                                                                    (
                                                                        lambda amap1:
                                                                            (
                                                                                lambda iset1:
                                                                                    (
                                                                                        xan_mod_build_impenv(tail(imps), cur_mod, mods, umap, amb, amap1, iset1, uorig)
                                                                                        if (not (alias is None))
                                                                                        else (
                                                                                            lambda ur:
                                                                                                xan_mod_build_impenv(tail(imps), cur_mod, mods, al_at(ur, 0), al_at(ur, 1), amap1, iset1, al_at(ur, 2))
                                                                                        )(xan_mod_add_unqual_exps(exps, target, only_set, has_only, mods, umap, amb, uorig))
                                                                                    )
                                                                            )(map_put(iset, target, True))
                                                                    )((map_put(amap, alias, target) if (not (alias is None)) else amap))
                                                            )((xan_mod_list_to_str_set(onlys, {}) if al_truthy(has_only) else {})))
                                                    )(al_at(minfo, 5))
                                            )(al_at(minfo, 0))
                                    )(mods.get(target))
                            )(al_at(ov, 2))
                    )(al_at(ov, 1))
            )(al_at(ov, 0)))

# DFS cycle detection across modules
def xan_mod_cycle_dfs(mname, mods, visiting, visited):
    if (mname in visiting):
        return xan_err_cat("Module error: circular import involving ", mname)
    elif (mname in visited):
        return cons(True, visited)
    else:
        minfo = mods.get(mname)
        imps = al_at(minfo, 4)
        vis1 = map_put(visiting, mname, True)
        return xan_mod_cycle_imps(imps, mods, vis1, visited, mname)

# Traverse a module's import edges during DFS import-cycle detection.
def xan_mod_cycle_imps(imps, mods, visiting, visited, cur):
    if (imps is None):
        return cons(True, map_put(visited, cur, True))
    else:
        target = string_downcase(str(head(tail(head(imps)))))
        if (not (target in mods)):
            return xan_err_cat("Module error: unknown module ", target)
        else:
            return xan_let_ok((r(xan_mod_cycle_dfs(target, mods, visiting, visited)))(), xan_mod_cycle_imps(tail(imps), mods, visiting, r, cur))

# Rewrite identifier in module/top-level scope
def xan_mod_rewrite_sym(sym_2, cur_mod, local_defs, local_typs, impenv, mods, bnd):
    if ((not symbolp(sym_2)) or (sym_2 is None) or al_eq(sym_2, True) or (sym_2 in bnd)):
        return cons(True, sym_2)
    else:
        s = string_downcase(str(sym_2))
        sl = xan_last_slash_loop(s, 0, -1)
        if (sl >= 0):
            pfx = al_sub(s, 0, sl)
            nm = al_sub(s, al_wrap((sl + 1)), al_len(s))
            amap = al_at(impenv, 2)
            iset = al_at(impenv, 3)
            target = (amap.get(pfx) if (pfx in amap) else (pfx if (pfx in iset) else None))
            if (target is None):
                return cons(None, ("Module error: unimported qualified reference '" + s + "'"))
            else:
                minfo = mods.get(target)
                expset = al_at(minfo, 5)
                if (nm in expset):
                    return cons(True, xan_mod_qual_sym(target, nm))
                else:
                    return cons(None, ("Module error: '" + nm + "' is not exported by module " + target))
        elif ((not (cur_mod is None)) and ((s in local_defs) or (s in local_typs))):
            return cons(True, xan_mod_qual_sym(cur_mod, s))
        elif ((cur_mod is None) and ((s in local_defs) or (s in local_typs))):
            return cons(True, sym_2)
        elif (s in al_at(impenv, 1)):
            return cons(None, ("Module error: ambiguous unqualified import '" + s + "'"))
        elif (s in al_at(impenv, 0)):
            return cons(True, (al_at(impenv, 0)).get(s))
        else:
            return cons(True, sym_2)

# Qualify user-defined type references inside a type expression during module flattening.
def xan_mod_rw_type(ty, cur_mod, local_typs, impenv, mods, tparams):
    if symbolp(ty):
        if ((ty in tparams) or
            al_truthy(xan_sym_bang_p(ty)) or
            al_truthy(xan_known_prim_type_p(ty)) or
            al_truthy((
                lambda s:
                    (
                        al_equal(s, "fn") or
                        (
                            al_equal(s, "function") or
                            (
                                al_equal(s, "values") or
                                (
                                    al_equal(s, "struct") or
                                    (
                                        al_equal(s, "?") or
                                        (
                                            al_equal(s, "or") or
                                            (
                                                al_equal(s, "nil") or
                                                (al_equal(s, "tuple") or (al_equal(s, "future") or (al_equal(s, "dyn") or al_equal(s, "="))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(string_downcase(str(ty))))):
            return cons(True, ty)
        else:
            return xan_mod_rewrite_sym(ty, cur_mod, {}, local_typs, impenv, mods, tparams)
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        if (symbolp(head(ty)) and
            al_equal(string_downcase(str(head(ty))), "fn") and
            (al_num_eq(xan_proper_list_len(ty), 3) or al_num_eq(xan_proper_list_len(ty), 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            return xan_let_ok((pr(xan_mod_rw_type_list(head(tail(ty)), cur_mod, local_typs, impenv, mods, tparams, None)))(rr(xan_mod_rw_type(nth(2, ty), cur_mod, local_typs, impenv, mods, tparams))), (
                cons(True, [head(ty), pr, rr, nth(3, ty)])
                if al_num_eq(xan_proper_list_len(ty), 4)
                else cons(True, [head(ty), pr, rr])
            ))
        else:
            return xan_mod_rw_type_list(ty, cur_mod, local_typs, impenv, mods, tparams, None)
    else:
        return cons(True, ty)

# Qualify a list of type argument expressions during module flattening.
def xan_mod_rw_type_list(xs, cur_mod, local_typs, impenv, mods, tparams, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok((r(xan_mod_rw_type(head(xs), cur_mod, local_typs, impenv, mods, tparams)))(), xan_mod_rw_type_list(tail(xs), cur_mod, local_typs, impenv, mods, tparams, cons(r, acc)))

# Rewrite symbol references across a list of expressions in module scope.
def xan_mod_rw_expr_list(xs, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok((r(xan_mod_rw_expr(head(xs), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(), xan_mod_rw_expr_list(tail(xs), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(r, acc)))

# Parse a let/let*/par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`.
def xan_let_lhs_parts(lhs):
    if (al_truthy(xan_name_sym_p(lhs)) and (not al_truthy(xan_rest_kw_p(lhs)))):
        return cons(lhs, None)
    elif (pairp(lhs) and
        al_num_eq(xan_proper_list_len(lhs), 2) and
        (not (head(tail(lhs)) is None)) and
        symbolp(head(lhs)) and
        (not (head(lhs) is None)) and
        (not al_eq(head(lhs), True)) and
        (not al_truthy(xan_rest_kw_p(head(lhs))))):
        return cons(head(lhs), head(tail(lhs)))
    else:
        return None

# Rewrite let/let*/par-let binding RHSes and optional type annotations, extending the local binder mask.
def xan_mod_rw_let_binds(binds, cur_mod, ldefs, ltyps, impenv, mods, tparams, eval_bnd, body_bnd, seq_p, acc):
    if (binds is None):
        return cons(True, cons(reverse(acc), body_bnd))
    else:
        b = head(binds)
        lp = (xan_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xan_proper_list_len(b), 2)) else None)
        if (lp is None):
            return cons(None, "Module error: malformed let binding")
        else:
            return xan_let_ok((nlhs(
                (
                    cons(True, head(lp))
                    if (tail(lp) is None)
                    else xan_let_ok((nty(xan_mod_rw_type(tail(lp), cur_mod, ltyps, impenv, mods, tparams)))(), cons(True, [head(lp), nty]))
                )
            ))(vr(xan_mod_rw_expr(head(tail(b)), cur_mod, ldefs, ltyps, impenv, mods, tparams, eval_bnd))), (
                lambda nbnd:
                    (
                        lambda neval:
                            xan_mod_rw_let_binds(tail(binds), cur_mod, ldefs, ltyps, impenv, mods, tparams, neval, nbnd, seq_p, cons([nlhs, vr], acc))
                    )((nbnd if al_truthy(seq_p) else eval_bnd))
            )(map_put(body_bnd, head(lp), True)))

# Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope.
def xan_mod_rw_typed_specs(pspecs, cur_mod, ltyps, impenv, mods, tparams, acc):
    if (pspecs is None):
        return cons(True, reverse(acc))
    else:
        sp = head(pspecs)
        if al_truthy(al_at(sp, 1)):
            return xan_let_ok((tr(xan_mod_rw_type(al_at(sp, 2), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_typed_specs(tail(pspecs), cur_mod, ltyps, impenv, mods, tparams, cons([al_at(sp, 0), tr], acc)))
        else:
            return xan_mod_rw_typed_specs(tail(pspecs), cur_mod, ltyps, impenv, mods, tparams, cons(al_at(sp, 0), acc))

# Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
# pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
def xan_mod_rw_pat(pat, cur_mod, ldefs, ltyps, impenv, mods, bnd):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return cons(True, cons(pat, bnd))
    elif symbolp(pat):
        if al_eq(pat, sym("_")):
            return cons(True, cons(pat, bnd))
        else:
            s = string_downcase(str(pat))
            is_loc_null = (
                (
                    (lambda minfo: al_eq((al_at(minfo, 3)).get(s), sym("nullary")))(mods.get(cur_mod))
                    if (s in ldefs)
                    else None
                )
                if (not (cur_mod is None))
                else None
            )
            imp_orig = al_map_get_or(al_at(impenv, 4), s, None)
            if ((not al_truthy(is_loc_null)) and
                (not ((not (cur_mod is None)) and (s in ldefs))) and
                al_eq(imp_orig, sym("amb-null"))):
                return cons(
                    None,
                    ("Module error: ambiguous imported nullary ADT constructor '" + s + "' in match pattern")
                )
            elif (al_truthy(is_loc_null) or
                al_truthy(xan_mod_is_nullary_orig_p(imp_orig, mods)) or
                al_truthy(xan_has_slash_p(s))):
                return xan_let_ok((rr(xan_mod_rewrite_sym(pat, cur_mod, ldefs, ltyps, impenv, mods, {})))(), cons(True, cons(rr, bnd)))
            else:
                return cons(True, cons(pat, map_put(bnd, pat, True)))
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return cons(True, cons(pat, bnd))
        elif (al_eq(hd, sym("cons")) or al_eq(hd, sym("or"))):
            return xan_let_ok((ar(xan_mod_rw_pat_list(tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, None)))(), cons(True, cons(cons(hd, head(ar)), tail(ar))))
        else:
            return xan_let_ok((hr(xan_mod_rewrite_sym(hd, cur_mod, ldefs, ltyps, impenv, mods, {})))(ar(xan_mod_rw_pat_list(tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, None))), cons(True, cons(cons(hr, head(ar)), tail(ar))))
    else:
        return cons(True, cons(pat, bnd))

# Rewrite a list of nested match sub-patterns while threading newly bound pattern variables.
def xan_mod_rw_pat_list(ps, cur_mod, ldefs, ltyps, impenv, mods, bnd, acc):
    if (ps is None):
        return cons(True, cons(reverse(acc), bnd))
    else:
        return xan_let_ok((r(xan_mod_rw_pat(head(ps), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(), xan_mod_rw_pat_list(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tail(r), cons(head(r), acc)))

# Rewrite match clause patterns, :when guards, and bodies in module scope.
def xan_mod_rw_match_clauses(cls, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return cons(None, "Module error: malformed match clause")
        else:
            return xan_let_ok((pr(xan_mod_rw_pat(al_at(sr, 1), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(
                g1(
                    (
                        xan_mod_rw_expr(al_at(sr, 3), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(pr))
                        if al_truthy(al_at(sr, 2))
                        else cons(True, None)
                    )
                ),
                b1(xan_mod_rw_expr_list(al_at(sr, 4), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(pr), None))
            ), (
                lambda cl1:
                    xan_mod_rw_match_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cl1, acc))
            )((
                    cons(head(pr), cons(sym(":when"), cons(g1, b1)))
                    if al_truthy(al_at(sr, 2))
                    else cons(head(pr), b1)
                )))

# Rewrite all test and body expressions in cond clauses within module scope.
def xan_mod_rw_cond_clauses(cls, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)))):
            return cons(None, "Module error: malformed cond clause")
        else:
            return xan_let_ok((e1(xan_mod_rw_expr_list(cl, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), xan_mod_rw_cond_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(e1, acc)))

# Rewrite case branch bodies while keeping literal dispatch keys untouched.
def xan_mod_rw_case_clauses(cls, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and pairp(tail(cl)))):
            return cons(None, "Module error: malformed case clause")
        else:
            return xan_let_ok((e1(xan_mod_rw_expr_list(tail(cl), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), xan_mod_rw_case_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(cl), e1), acc)))

# Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing.
def xan_mod_rw_expr(expr, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd):
    if symbolp(expr):
        return xan_mod_rewrite_sym(expr, cur_mod, ldefs, ({} if (cur_mod is None) else ltyps), impenv, mods, bnd)
    elif (not pairp(expr)):
        return cons(True, expr)
    elif (not al_truthy(xan_proper_list_p(expr))):
        return cons(True, expr)
    else:
        hd = head(expr)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return cons(True, expr)
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
            if ((xan_proper_list_len(expr) < 3) or (not al_truthy(xan_proper_list_p(head(tail(expr)))))):
                return xan_err_cat("Module error: malformed ", str(hd))
            else:
                return xan_let_ok((br(xan_mod_rw_let_binds(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, bnd, al_eq(hd, sym("let*")), None)))(bd(xan_mod_rw_expr_list(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(br), None))), cons(True, cons(hd, cons(head(br), bd))))
        elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and (not (hd in bnd))):
            if (xan_proper_list_len(expr) < 4):
                return xan_err_cat("Module error: malformed ", str(hd))
            else:
                return xan_let_ok((bv(xan_parse_bind_specs(head(tail(expr)), ("module " + str(hd)))))(
                    bs1(xan_mod_rw_typed_specs(al_at(bv, 1), cur_mod, ltyps, impenv, mods, tparams, None)),
                    p1(xan_mod_rw_expr(nth(2, expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)),
                    bd(xan_mod_rw_expr_list(tail(tail(tail(expr))), cur_mod, ldefs, ltyps, impenv, mods, tparams, xan_mod_bind_syms(al_at(bv, 0), bnd), None))
                ), cons(True, cons(hd, cons(bs1, cons(p1, bd)))))
        elif (al_eq(hd, sym("lambda")) and (not (hd in bnd))):
            return xan_let_ok((lv(xan_split_lambda(expr, "module lambda")))(
                ps1(xan_mod_rw_typed_specs(al_at(lv, 1), cur_mod, ltyps, impenv, mods, tparams, None)),
                rps(
                    (
                        (
                            lambda rsp:
                                (
                                    xan_let_ok((rtr(xan_mod_rw_type(al_at(rsp, 2), cur_mod, ltyps, impenv, mods, tparams)))(), cons(True, append(ps1, [sym("&rest"), [al_at(rsp, 0), rtr]])))
                                    if al_truthy(al_at(rsp, 1))
                                    else cons(True, append(ps1, [sym("&rest"), al_at(rsp, 0)]))
                                )
                        )(al_at(lv, 7))
                        if al_truthy(al_at(lv, 6))
                        else cons(True, ps1)
                    )
                ),
                rr(
                    (
                        xan_mod_rw_type(al_at(lv, 4), cur_mod, ltyps, impenv, mods, tparams)
                        if al_truthy(al_at(lv, 3))
                        else cons(True, None)
                    )
                ),
                bd(xan_mod_rw_expr_list(al_at(lv, 5), cur_mod, ldefs, ltyps, impenv, mods, tparams, xan_mod_bind_syms(al_at(lv, 0), bnd), None))
            ), (
                lambda tail_2:
                    cons(True, cons(sym("lambda"), cons(rps, tail_2)))
            )((cons(sym("->"), cons(rr, bd)) if al_truthy(al_at(lv, 3)) else bd)))
        elif al_eq(hd, sym("cond")):
            return xan_let_ok((c1(xan_mod_rw_cond_clauses(tail(expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), cons(True, cons(sym("cond"), c1)))
        elif al_eq(hd, sym("case")):
            if (xan_proper_list_len(expr) < 2):
                return cons(None, "Module error: malformed case")
            else:
                return xan_let_ok((s1(xan_mod_rw_expr(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xan_mod_rw_case_clauses(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(True, cons(sym("case"), cons(s1, c1))))
        elif al_eq(hd, sym("match")):
            if (xan_proper_list_len(expr) < 2):
                return cons(None, "Module error: malformed match")
            else:
                return xan_let_ok((s1(xan_mod_rw_expr(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xan_mod_rw_match_clauses(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(True, cons(sym("match"), cons(s1, c1))))
        elif (al_eq(hd, sym("pack-dyn")) and (not (hd in bnd)) and al_num_eq(xan_proper_list_len(expr), 3)):
            return xan_let_ok((sp(xan_mod_rw_type(head(tail(expr)), cur_mod, ltyps, impenv, mods, tparams)))(v1(xan_mod_rw_expr(nth(2, expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd))), cons(True, [sym("pack-dyn"), sp, v1]))
        else:
            hs = string_downcase(str(hd))
            shadow_res = (
                (
                    (al_bool((not (cur_mod is None))) and al_bool((hs in ldefs))) or
                    al_bool((hs in al_at(impenv, 0)))
                )
                if al_truthy(xan_reserved_op_p(hd))
                else None
            )
            if al_truthy(shadow_res):
                return cons(None, ("Module error: cannot shadow builtin/special op '" + hs + "'"))
            else:
                return xan_let_ok((h1(
                    (
                        cons(True, hd)
                        if al_truthy(xan_reserved_op_p(hd))
                        else xan_mod_rewrite_sym(hd, cur_mod, ldefs, ({} if (cur_mod is None) else ltyps), impenv, mods, bnd)
                    )
                ))(a1(xan_mod_rw_expr_list(tail(expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(True, cons(h1, a1)))

# Insert a list of bound local variable symbols into a lexical binder set.
def xan_mod_bind_syms(syms, bnd):
    if (syms is None):
        return bnd
    else:
        return xan_mod_bind_syms(tail(syms), map_put(bnd, head(syms), True))

# Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax.
def xan_mod_rw_params(ps, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (ps is None):
        return cons(True, cons(reverse(acc), bnd))
    elif (not pairp(ps)):
        return cons(None, "Module error: malformed parameter list")
    else:
        p = head(ps)
        if al_truthy(xan_rest_kw_p(p)):
            if ((tail(ps) is None) or (not pairp(tail(ps))) or (not (tail(tail(ps)) is None))):
                return cons(None, "Module error: malformed &rest parameter")
            else:
                rp = head(tail(ps))
                if (al_truthy(xan_name_sym_p(rp)) and (not al_truthy(xan_rest_kw_p(rp)))):
                    return cons(True, cons(reverse(cons(rp, cons(p, acc))), map_put(bnd, rp, True)))
                elif (pairp(rp) and
                    al_num_eq(xan_proper_list_len(rp), 2) and
                    symbolp(head(rp)) and
                    (not (head(rp) is None)) and
                    (not al_eq(head(rp), True)) and
                    (not al_truthy(xan_rest_kw_p(head(rp))))):
                    return xan_let_ok((tr(xan_mod_rw_type(head(tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(), cons(True, cons(reverse(cons([head(rp), tr], cons(p, acc))), map_put(bnd, head(rp), True))))
                elif (pairp(rp) and
                    al_num_eq(xan_proper_list_len(rp), 3) and
                    symbolp(head(rp)) and
                    (not (head(rp) is None)) and
                    (not al_eq(head(rp), True)) and
                    (not al_truthy(xan_rest_kw_p(head(rp))))):
                    return xan_let_ok((tr(xan_mod_rw_type(head(tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(), (
                        lambda nbnd:
                            xan_let_ok((pr(xan_mod_rw_expr(nth(2, rp), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), cons(True, cons(reverse(cons([head(rp), tr, pr], cons(p, acc))), nbnd)))
                    )(map_put(bnd, head(rp), True)))
                else:
                    return cons(None, "Module error: malformed &rest parameter")
        elif symbolp(p):
            return xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, p, True), cons(p, acc))
        elif (pairp(p) and al_num_eq(xan_proper_list_len(p), 2) and symbolp(head(p))):
            return xan_let_ok((tr(xan_mod_rw_type(head(tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, head(p), True), cons([head(p), tr], acc)))
        elif (pairp(p) and al_num_eq(xan_proper_list_len(p), 3) and symbolp(head(p))):
            return xan_let_ok((tr(xan_mod_rw_type(head(tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(), (
                lambda nbnd:
                    xan_let_ok((pr(xan_mod_rw_expr(nth(2, p), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd, cons([head(p), tr, pr], acc)))
            )(map_put(bnd, head(p), True)))
        else:
            return cons(None, "Module error: malformed parameter")

# Rewrite field type expressions in a struct declaration during module flattening.
def xan_mod_rw_struct_fields(fs, cur_mod, ltyps, impenv, mods, tparams, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    else:
        f = head(fs)
        if (pairp(f) and al_num_eq(xan_proper_list_len(f), 2) and symbolp(head(f))):
            return xan_let_ok((tr(xan_mod_rw_type(head(tail(f)), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_struct_fields(tail(fs), cur_mod, ltyps, impenv, mods, tparams, cons([head(f), tr], acc)))
        else:
            return xan_mod_rw_struct_fields(tail(fs), cur_mod, ltyps, impenv, mods, tparams, cons(f, acc))

# Qualify ADT variant names and rewrite variant field types during module flattening.
def xan_mod_rw_data_vars(vs, cur_mod, ltyps, impenv, mods, tparams, acc):
    if (vs is None):
        return cons(True, reverse(acc))
    else:
        v = head(vs)
        if symbolp(v):
            nv = (v if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(v))))
            return xan_mod_rw_data_vars(tail(vs), cur_mod, ltyps, impenv, mods, tparams, cons(nv, acc))
        elif (pairp(v) and al_truthy(xan_proper_list_p(v)) and symbolp(head(v))):
            nv = (head(v) if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(head(v)))))
            return xan_let_ok((fr(xan_mod_rw_struct_fields(tail(v), cur_mod, ltyps, impenv, mods, tparams, None)))(), xan_mod_rw_data_vars(tail(vs), cur_mod, ltyps, impenv, mods, tparams, cons(cons(nv, fr), acc)))
        else:
            return cons(None, "Module error: malformed data variant")

# Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types.
def xan_mod_is_type_head_p(sym_2, cur_mod, ltyps, impenv, mods):
    if (not symbolp(sym_2)):
        return None
    else:
        s = string_downcase(str(sym_2))
        return al_or(
            xan_known_prim_type_p(sym_2),
            lambda: (
                True
                if al_equal(s, "fn")
                else (
                    True
                    if al_equal(s, "function")
                    else (
                        True
                        if al_equal(s, "values")
                        else (
                            True
                            if al_equal(s, "struct")
                            else (
                                True
                                if al_equal(s, "?")
                                else (
                                    True
                                    if al_equal(s, "tuple")
                                    else (
                                        True
                                        if al_equal(s, "future")
                                        else (
                                            True
                                            if (s in ltyps)
                                            else al_or(
                                                (
                                                    (
                                                        lambda orig:
                                                            (pairp(orig) and al_bool((tail(orig) in al_at(mods.get(head(orig)), 2))))
                                                    )((al_at(impenv, 4)).get(s))
                                                    if (s in al_at(impenv, 4))
                                                    else None
                                                ),
                                                lambda: (
                                                    lambda sl:
                                                        (
                                                            (
                                                                lambda pfx:
                                                                    (
                                                                        lambda nm:
                                                                            (
                                                                                lambda amap:
                                                                                    (
                                                                                        lambda iset:
                                                                                            (
                                                                                                lambda tgt:
                                                                                                    (al_bool((not (tgt is None))) and al_bool((nm in al_at(mods.get(tgt), 2))))
                                                                                            )((amap.get(pfx) if (pfx in amap) else (pfx if (pfx in iset) else None)))
                                                                                    )(al_at(impenv, 3))
                                                                            )(al_at(impenv, 2))
                                                                    )(al_sub(s, al_wrap((sl + 1)), al_len(s)))
                                                            )(al_sub(s, 0, sl))
                                                            if (sl >= 0)
                                                            else None
                                                        )
                                                )(xan_last_slash_loop(s, 0, -1))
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

# Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
# skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
def xan_ret_mentions_result_loop(stk, cur_mod, ltyps, impenv, mods):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            if al_equal(string_downcase(str(e)), "result"):
                return True
            else:
                return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)
        elif pairp(e):
            hd = head(e)
            if (symbolp(hd) and
                (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float")))):
                return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)
            elif (symbolp(hd) and al_truthy(xan_mod_is_type_head_p(hd, cur_mod, ltyps, impenv, mods))):
                return xan_ret_mentions_result_loop(cons(tail(e), rem), cur_mod, ltyps, impenv, mods)
            else:
                return xan_ret_mentions_result_loop(cons(hd, cons(tail(e), rem)), cur_mod, ltyps, impenv, mods)
        else:
            return xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)

# Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args.
def xan_ret_mentions_result_p(expr, cur_mod, ltyps, impenv, mods):
    return xan_ret_mentions_result_loop([expr], cur_mod, ltyps, impenv, mods)

# Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope.
def xan_mod_or_members_type_p(xs, cur_mod, ltyps, impenv, mods, tparams):
    if (xs is None):
        return True
    elif pairp(xs):
        m = head(xs)
        return (
            xan_mod_or_members_type_p(tail(xs), cur_mod, ltyps, impenv, mods, tparams)
            if al_truthy((True if (m is None) else ((True if (m in tparams) else xan_mod_is_type_head_p(m, cur_mod, ltyps, impenv, mods)) if symbolp(m) else ((
                xan_mod_or_type_p(m, cur_mod, ltyps, impenv, mods, tparams)
                if al_equal(string_downcase(str(head(m))), "or")
                else xan_mod_is_type_head_p(head(m), cur_mod, ltyps, impenv, mods)
            ) if (pairp(m) and al_truthy(xan_proper_list_p(m)) and symbolp(head(m))) else None))))
            else None
        )
    else:
        return None

# Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression.
def xan_mod_or_type_p(expr, cur_mod, ltyps, impenv, mods, tparams):
    return (
        (
            (
                (
                    (
                        xan_mod_or_members_type_p(tail(expr), cur_mod, ltyps, impenv, mods, tparams)
                        if al_equal(string_downcase(str(head(expr))), "or")
                        else None
                    )
                    if symbolp(head(expr))
                    else None
                )
                if (xan_proper_list_len(expr) >= 3)
                else None
            )
            if al_truthy(xan_proper_list_p(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Rewrite a return type or inline refined return spec (with 'result bound) during module flattening.
def xan_mod_rw_ret_spec(spec, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd):
    if (pairp(spec) and
        al_num_eq(xan_proper_list_len(spec), 2) and
        pairp(head(tail(spec))) and
        (not (symbolp(head(spec)) and
            al_truthy((
                lambda s0:
                    (
                        al_equal(s0, "?") or
                        (
                            al_equal(s0, "or") or
                            (
                                al_equal(s0, "tuple") or
                                (al_equal(s0, "values") or (al_equal(s0, "fn") or al_equal(s0, "struct")))
                            )
                        )
                    )
            )(string_downcase(str(head(spec))))))) and
        (not (symbolp(head(spec)) and
            al_truthy((
                lambda s0:
                    (
                        True
                        if al_equal(s0, "list")
                        else (
                            True
                            if al_equal(s0, "vec")
                            else (
                                True
                                if al_equal(s0, "pvec")
                                else (
                                    True
                                    if al_equal(s0, "!vec")
                                    else (
                                        True
                                        if al_equal(s0, "future")
                                        else (
                                            True
                                            if al_equal(s0, "pid")
                                            else (
                                                xan_mod_is_type_head_p(head(spec), cur_mod, ltyps, impenv, mods)
                                                if (not al_truthy(xan_known_prim_type_p(head(spec))))
                                                else None
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(string_downcase(str(head(spec))))) and
            al_truthy(xan_mod_or_type_p(head(tail(spec)), cur_mod, ltyps, impenv, mods, tparams)) and
            (not al_truthy(xan_ret_mentions_result_p(head(tail(spec)), cur_mod, ltyps, impenv, mods))))) and
        (al_truthy(xan_ret_mentions_result_p(head(tail(spec)), cur_mod, ltyps, impenv, mods)) or
            (not al_truthy(xan_mod_is_type_head_p(head(head(tail(spec))), cur_mod, ltyps, impenv, mods))))):
        return xan_let_ok((tr(xan_mod_rw_type(head(spec), cur_mod, ltyps, impenv, mods, tparams)))(er(xan_mod_rw_expr(head(tail(spec)), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, sym("result"), True)))), cons(True, [tr, er]))
    else:
        return xan_mod_rw_type(spec, cur_mod, ltyps, impenv, mods, tparams)

# Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope.
def xan_mod_rw_clauses_and_body(rest, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, acc):
    if (rest is None):
        return cons(True, reverse(acc))
    else:
        f = head(rest)
        if (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            symbolp(head(f)) and
            (al_eq(head(f), sym("requires")) or
                al_eq(head(f), sym("ensures")) or
                al_eq(head(f), sym("decreases")))):
            ebnd = (map_put(bnd, sym("result"), True) if al_eq(head(f), sym("ensures")) else bnd)
            return xan_let_ok((er(xan_mod_rw_expr_list(tail(f), cur_mod, ldefs, ltyps, impenv, mods, tparams, ebnd, None)))(), xan_mod_rw_clauses_and_body(tail(rest), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(f), er), acc)))
        else:
            return xan_let_ok((br(xan_mod_rw_expr_list(rest, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), cons(True, xan_rev_append(acc, br)))

# Base name of a possibly `mod/name` qualified source reference: everything after the last `/`.
def xan_mod_base_name(s):
    sl = xan_last_slash_loop(s, 0, -1)
    if (sl < 0):
        return s
    else:
        return al_sub(s, al_wrap((sl + 1)), al_len(s))

# Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
# flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
# the methods of the trait another module declares, exactly as the shared naming contract requires.
def xan_mod_trait_prefix(resolved, raw):
    r = string_downcase(str(resolved))
    b = xan_mod_base_name(string_downcase(str(raw)))
    n = al_len(r)
    m = al_len(b)
    if ((n > m) and al_equal(al_sub(r, al_wrap((n - m)), n), b)):
        return al_sub(r, 0, al_wrap((n - m)))
    else:
        return ""

# Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
# imported scopes, so a bound written inside a module names that module's own flattened trait.
def xan_mod_rw_trait_names(ts, cur_mod, ltyps, impenv, mods, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok((r(xan_mod_rewrite_sym(head(ts), cur_mod, {}, ltyps, impenv, mods, {})))(), xan_mod_rw_trait_names(tail(ts), cur_mod, ltyps, impenv, mods, cons(r, acc)))

# Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone.
def xan_mod_rw_hdr_params(ps, cur_mod, ltyps, impenv, mods, acc):
    if (ps is None):
        return cons(True, reverse(acc))
    else:
        p = head(ps)
        if (not (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            (xan_proper_list_len(p) >= 2) and
            symbolp(head(p)))):
            return xan_mod_rw_hdr_params(tail(ps), cur_mod, ltyps, impenv, mods, cons(p, acc))
        else:
            return xan_let_ok((trs(xan_mod_rw_trait_names(tail(p), cur_mod, ltyps, impenv, mods, None)))(), xan_mod_rw_hdr_params(tail(ps), cur_mod, ltyps, impenv, mods, cons(cons(head(p), trs), acc)))

# Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
# `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
def xan_mod_rw_supers(sv, cur_mod, ltyps, impenv, mods):
    if (not (pairp(sv) and al_truthy(xan_proper_list_p(sv)))):
        return cons(None, "Module error: malformed :super list in trait")
    elif symbolp(head(sv)):
        return xan_let_ok((hr(xan_mod_rewrite_sym(head(sv), cur_mod, {}, ltyps, impenv, mods, {})))(), cons(True, cons(hr, tail(sv))))
    else:
        return xan_mod_rw_supers_list(sv, cur_mod, ltyps, impenv, mods, None)

# Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list.
def xan_mod_rw_supers_list(svs, cur_mod, ltyps, impenv, mods, acc):
    if (svs is None):
        return cons(True, reverse(acc))
    else:
        e = head(svs)
        if (not (pairp(e) and al_truthy(xan_proper_list_p(e)) and symbolp(head(e)))):
            return cons(None, "Module error: malformed :super entry in trait")
        else:
            return xan_let_ok((hr(xan_mod_rewrite_sym(head(e), cur_mod, {}, ltyps, impenv, mods, {})))(), xan_mod_rw_supers_list(tail(svs), cur_mod, ltyps, impenv, mods, cons(cons(hr, tail(e)), acc)))

# Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
# types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
def xan_mod_rw_method_spec(m, cur_mod, ldefs, ltyps, impenv, mods, tps):
    if (not ((xan_proper_list_len(m) >= 4) and
        symbolp(head(m)) and
        al_truthy(xan_proper_list_p(head(tail(m)))) and
        al_truthy(xan_arrow_sym_p(nth(2, m))))):
        return cons(None, "Module error: malformed trait method spec")
    else:
        return xan_let_ok((nm(xan_mod_rewrite_sym(head(m), cur_mod, ldefs, {}, impenv, mods, {})))(pr(xan_mod_rw_params(head(tail(m)), cur_mod, ldefs, ltyps, impenv, mods, tps, {}, None))), (
            lambda bnd:
                (
                    lambda tail0:
                        (
                            lambda has_cap:
                                (
                                    lambda tail1:
                                        xan_let_ok((rr(xan_mod_rw_ret_spec(nth(3, m), cur_mod, ldefs, ltyps, impenv, mods, tps, bnd)))(cr(xan_mod_rw_clauses_and_body(tail1, cur_mod, ldefs, ltyps, impenv, mods, tps, bnd, None))), (
                                            lambda tail2:
                                                cons(True, cons(nm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))))
                                        )((cons(head(tail0), cr) if al_truthy(has_cap) else cr)))
                                )((tail(tail0) if al_truthy(has_cap) else tail0))
                        )((xan_cap_form_p(head(tail0)) if pairp(tail0) else None))
                )(tail(tail(tail(tail(m)))))
        )(tail(pr)))

# Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
# It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
def xan_mod_rw_trait_def(d, cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx):
    if (not ((xan_proper_list_len(d) >= 4) and
        symbolp(head(tail(d))) and
        al_truthy(xan_proper_list_p(nth(2, d))))):
        return cons(None, "Module error: malformed default trait method")
    else:
        return xan_let_ok((nm(
            (cons(
                None,
                ("Module error: an impl or trait method name may not be qualified: " + str(head(tail(d))))
            ) if al_truthy(xan_has_slash_p(str(head(tail(d))))) else (cons(True, string_to_symbol((nmfx + string_downcase(str(head(tail(d))))))) if (not (nmfx is None)) else xan_mod_rewrite_sym(head(tail(d)), cur_mod, ldefs, {}, impenv, mods, {})))
        ))(pr(xan_mod_rw_params(nth(2, d), cur_mod, ldefs, ltyps, impenv, mods, tps, {}, None))), (
            lambda bnd:
                (
                    lambda rest0:
                        (
                            lambda has_ret:
                                (
                                    lambda rest1:
                                        (
                                            lambda has_cap:
                                                (
                                                    lambda rest2:
                                                        xan_let_ok((rr(
                                                            (
                                                                xan_mod_rw_ret_spec(head(tail(rest0)), cur_mod, ldefs, ltyps, impenv, mods, tps, bnd)
                                                                if al_truthy(has_ret)
                                                                else cons(True, None)
                                                            )
                                                        ))(br(xan_mod_rw_clauses_and_body(rest2, cur_mod, ldefs, ltyps, impenv, mods, tps, bnd, None))), (
                                                            lambda br2:
                                                                cons(
                                                                    True,
                                                                    cons(
                                                                        head(d),
                                                                        cons(nm, cons(head(pr), (cons(sym("->"), cons(rr, br2)) if al_truthy(has_ret) else br2)))
                                                                    )
                                                                )
                                                        )((cons(head(rest1), br) if al_truthy(has_cap) else br)))
                                                )((tail(rest1) if al_truthy(has_cap) else rest1))
                                        )((
                                                (pairp(tail(rest1)) if al_truthy(xan_cap_form_p(head(rest1))) else None)
                                                if pairp(rest1)
                                                else None
                                            ))
                                )((tail(tail(rest0)) if al_truthy(has_ret) else rest0))
                        )((
                                (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
                                if pairp(rest0)
                                else None
                            ))
                )(tail(tail(tail(d))))
        )(tail(pr)))

# Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
# Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
def xan_mod_rw_trait_items(items, cur_mod, ldefs, ltyps, impenv, mods, tps, acc):
    if (items is None):
        return cons(True, reverse(acc))
    elif (symbolp(head(items)) and
        al_equal(string_downcase(str(head(items))), ":super") and
        pairp(tail(items))):
        return xan_let_ok((sr(xan_mod_rw_supers(head(tail(items)), cur_mod, ltyps, impenv, mods)))(), xan_mod_rw_trait_items(tail(tail(items)), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(sr, cons(head(items), acc))))
    elif (not (pairp(head(items)) and
        al_truthy(xan_proper_list_p(head(items))) and
        symbolp(head(head(items))))):
        return cons(None, "Module error: malformed trait member")
    elif al_truthy(xan_mod_assoc_entry_p(head(items))):
        return xan_let_ok((ar(xan_mod_rw_assoc_decl(head(items), cur_mod, ltyps, impenv, mods)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(ar, acc)))
    elif al_truthy(xan_def_head_p(head(head(items)))):
        return xan_let_ok((dr(xan_mod_rw_trait_def(head(items), cur_mod, ldefs, ltyps, impenv, mods, tps, None)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(dr, acc)))
    else:
        return xan_let_ok((sr(xan_mod_rw_method_spec(head(items), cur_mod, ldefs, ltyps, impenv, mods, tps)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(sr, acc)))

# Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
# spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
def xan_mod_rw_assoc_decl(e, cur_mod, ltyps, impenv, mods):
    return xan_let_ok((an(xan_mod_assoc_name(e, ("<top>" if (cur_mod is None) else cur_mod))))(bs(xan_mod_rw_trait_names(tail(tail(e)), cur_mod, ltyps, impenv, mods, None))), cons(
        True,
        cons(head(e), cons((head(tail(e)) if (cur_mod is None) else xan_mod_qual_sym(cur_mod, an)), bs))
    ))

# Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
# the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
# rewritten as a type with the impl's own type parameters kept.
def xan_mod_rw_assoc_bind(e, cur_mod, ltyps, impenv, mods, tps):
    if (not (al_truthy(xan_proper_list_p(e)) and
        al_num_eq(xan_proper_list_len(e), 3) and
        symbolp(head(tail(e))) and
        (not (head(tail(e)) is None)))):
        return cons(None, "Module error: malformed associated type binding, expected (:type Name T)")
    else:
        return xan_let_ok((nr(xan_mod_rewrite_sym(head(tail(e)), cur_mod, {}, ltyps, impenv, mods, tps)))(tr(xan_mod_rw_type(nth(2, e), cur_mod, ltyps, impenv, mods, tps))), cons(True, [head(e), nr, tr]))

# Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
# module m becomes m's own trait with m's own method and associated type names and no two modules collide.
# A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
def xan_mod_rw_trait(f, cur_mod, ldefs, ltyps, impenv, mods):
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        (xan_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        al_truthy(xan_mod_tyvar_list_p(tail(hdr))))):
        return cons(None, "Module error: malformed trait header, expected (trait (Name a ...) method ...)")
    else:
        tn = head(hdr)
        tvs = tail(hdr)
        ntn = (tn if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(tn))))
        tps = xan_mod_bind_syms(tvs, {})
        return xan_let_ok((mr(xan_mod_rw_trait_items(tail(tail(f)), cur_mod, ldefs, ltyps, impenv, mods, tps, None)))(), cons(True, [cons(sym("trait"), cons(cons(ntn, tvs), mr))]))

# Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
# declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
# binding resolves its name in the type scope instead.
def xan_mod_rw_impl_defs(ds, cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx, acc):
    if (ds is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok((dr(
            (
                xan_mod_rw_assoc_bind(head(ds), cur_mod, ltyps, impenv, mods, tps)
                if al_truthy(xan_mod_assoc_entry_p(head(ds)))
                else xan_mod_rw_trait_def(head(ds), cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx)
            )
        ))(), xan_mod_rw_impl_defs(tail(ds), cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx, cons(dr, acc)))

# Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
# `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
# top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
# so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
def xan_mod_rw_impl(f, cur_mod, ldefs, ltyps, impenv, mods):
    parm = xan_t15_pimpl_p(f)
    a1 = (head(tail(f)) if pairp(tail(f)) else None)
    hdr = (nth(2, f) if al_truthy(parm) else a1)
    cons_ps = (a1 if al_truthy(parm) else None)
    ds = (tail(tail(tail(f))) if al_truthy(parm) else (tail(tail(f)) if pairp(tail(f)) else None))
    if (not (pairp(hdr) and
        al_truthy(xan_proper_list_p(hdr)) and
        (xan_proper_list_len(hdr) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        al_truthy(xan_proper_list_p(ds)) and
        ((not al_truthy(parm)) or al_truthy(xan_proper_list_p(cons_ps))))):
        return cons(None, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)")
    else:
        sw = xan_mod_where_split(cons_ps, None)
        pre_ps = head(sw)
        wtail = tail(sw)
        tps = xan_mod_bind_syms(xan_mod_impl_tyvars(pre_ps, None), {})
        return xan_let_ok((trn(xan_mod_rewrite_sym(head(hdr), cur_mod, {}, ltyps, impenv, mods, {})))(
            cps0(xan_mod_rw_hdr_params(pre_ps, cur_mod, ltyps, impenv, mods, None)),
            wcs(
                (
                    cons(True, None)
                    if (wtail is None)
                    else xan_mod_rw_where_cons(tail(wtail), cur_mod, ltyps, impenv, mods, tps, None)
                )
            ),
            tyr(xan_mod_rw_type_list(tail(hdr), cur_mod, ltyps, impenv, mods, tps, None)),
            dr(xan_mod_rw_impl_defs(ds, cur_mod, ldefs, ltyps, impenv, mods, tps, xan_mod_trait_prefix(trn, head(hdr)), None))
        ), (
            lambda cps:
                cons(
                    True,
                    [
                        cons(
                            sym("impl"),
                            (cons(cps, cons(cons(trn, tyr), dr)) if al_truthy(parm) else cons(cons(trn, tyr), dr))
                        )
                    ]
                )
        )((cps0 if (wtail is None) else xan_append_fast(cps0, cons(head(wtail), wcs)))))

# Type variables a parameterized impl's constraint list binds, which its implemented type may mention.
def xan_mod_impl_tyvars(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        tv = xan_hdr_param_tv(head(ps))
        return xan_mod_impl_tyvars(tail(ps), (acc if (tv is None) else cons(tv, acc)))

# Qualify a type/struct/data header name into the current module, keeping its type parameters.
# local
def xan_mod_qual_type_hdr(tn, tps, cur_mod):
    ntn = (tn if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(tn))))
    if (tps is None):
        return ntn
    else:
        return cons(ntn, tps)

# Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
# does: each trait name resolves through the module's own declarations and imports, and every type argument
# and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
def xan_mod_rw_where_cons(cs, cur_mod, ltyps, impenv, mods, tps, acc):
    if (cs is None):
        return cons(True, reverse(acc))
    elif (not pairp(cs)):
        return cons(None, "Module error: malformed :where constraint list")
    else:
        c = head(cs)
        if (pairp(c) and al_truthy(xan_proper_list_p(c)) and al_eq(head(c), sym("="))):
            return xan_let_ok((r(xan_mod_rw_type_list(tail(c), cur_mod, ltyps, impenv, mods, tps, None)))(), xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(cons(head(c), r), acc)))
        elif (pairp(c) and al_truthy(xan_proper_list_p(c)) and symbolp(head(c)) and (not (head(c) is None))):
            return xan_let_ok((tn(xan_mod_rewrite_sym(head(c), cur_mod, {}, ltyps, impenv, mods, {})))(r(xan_mod_rw_type_list(tail(c), cur_mod, ltyps, impenv, mods, tps, None))), xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(cons(tn, r), acc)))
        else:
            return xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(c, acc))

# Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
# Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
def xan_mod_rw_def_form(f, cur_mod, ldefs, ltyps, impenv, mods):
    hd = head(f)
    hw = (xan_mod_parse_where_hdr(head(tail(f))) if pairp(tail(f)) else cons(None, None))
    hdr = head(hw)
    wtail = tail(hw)
    if ((xan_proper_list_len(f) < 4) or (hdr is None) or (not al_truthy(xan_proper_list_p(nth(2, f))))):
        return cons(None, "Module error: malformed def/defun form")
    else:
        nm = head(hdr)
        raw_ps = tail(hdr)
        nnm = (nm if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(nm))))
        ps = nth(2, f)
        return xan_let_ok((sp(xan_split_def_params(raw_ps, ("def " + str(nm)))))(rps(xan_mod_rw_hdr_params(raw_ps, cur_mod, ltyps, impenv, mods, None))), (
            lambda tp_set:
                xan_let_ok((wr(xan_mod_rw_where_cons(tail(wtail), cur_mod, ltyps, impenv, mods, tp_set, None)))(), (
                    lambda nhdr:
                        xan_let_ok((pr(xan_mod_rw_params(ps, cur_mod, ldefs, ltyps, impenv, mods, tp_set, {}, None)))(), xan_mod_rw_def_tail(f, hd, nhdr, head(pr), tail(pr), cur_mod, ldefs, ltyps, impenv, mods, tp_set))
                )((cons(nnm, xan_append_fast(rps, cons(head(wtail), wr))) if (not (wtail is None)) else (nnm if (raw_ps is None) else cons(nnm, rps)))))
        )(xan_mod_bind_syms(head(sp), {})))

# Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form.
def xan_mod_rw_def_tail(f, hd, nhdr, ps1, bnd, cur_mod, ldefs, ltyps, impenv, mods, tp_set):
    rest0 = tail(tail(tail(f)))
    has_ret = (
        (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
        if pairp(rest0)
        else None
    )
    return xan_let_ok((rr(
        (
            xan_mod_rw_ret_spec(head(tail(rest0)), cur_mod, ldefs, ltyps, impenv, mods, tp_set, bnd)
            if al_truthy(has_ret)
            else cons(True, None)
        )
    ))(), (
        lambda rest1:
            (
                lambda has_cap:
                    (
                        lambda cap_tok:
                            (
                                lambda rest2:
                                    xan_let_ok((br(xan_mod_rw_clauses_and_body(rest2, cur_mod, ldefs, ltyps, impenv, mods, tp_set, bnd, None)))(), (
                                        lambda tail1:
                                            (
                                                lambda tail2:
                                                    cons(True, [cons(hd, cons(nhdr, cons(ps1, tail2)))])
                                            )((cons(sym("->"), cons(rr, tail1)) if al_truthy(has_ret) else tail1))
                                    )((cons(cap_tok, br) if al_truthy(has_cap) else br)))
                            )((tail(rest1) if al_truthy(has_cap) else rest1))
                    )((head(rest1) if al_truthy(has_cap) else None))
            )((
                    (pairp(tail(rest1)) if al_truthy(xan_cap_form_p(head(rest1))) else None)
                    if pairp(rest1)
                    else None
                ))
    )((tail(tail(rest0)) if al_truthy(has_ret) else rest0)))

# Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form.
def xan_mod_rw_form(f, cur_mod, ldefs, ltyps, impenv, mods):
    if ((not pairp(f)) or (not al_truthy(xan_proper_list_p(f))) or (not symbolp(head(f)))):
        return cons(True, [f])
    else:
        hd = head(f)
        if (al_eq(hd, sym("import")) or al_eq(hd, sym("export"))):
            return cons(True, None)
        elif al_eq(hd, sym("trait")):
            return xan_mod_rw_trait(f, cur_mod, ldefs, ltyps, impenv, mods)
        elif al_eq(hd, sym("impl")):
            return xan_mod_rw_impl(f, cur_mod, ldefs, ltyps, impenv, mods)
        elif al_truthy(xan_def_head_p(hd)):
            return xan_mod_rw_def_form(f, cur_mod, ldefs, ltyps, impenv, mods)
        elif al_eq(hd, sym("type")):
            hdr = (xan_parse_type_header(head(tail(f))) if al_num_eq(xan_proper_list_len(f), 3) else None)
            if (hdr is None):
                return cons(None, "Module error: malformed type alias")
            else:
                tn = head(hdr)
                tps = tail(hdr)
                nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod)
                tp_set = xan_mod_bind_syms(tps, {})
                return xan_let_ok((_tchk(xan_validate_tparams(tps, ("type " + str(tn)))))(tr(xan_mod_rw_type(nth(2, f), cur_mod, ltyps, impenv, mods, tp_set))), cons(True, [[sym("type"), nhdr, tr]]))
        elif (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
            hdr = (xan_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
            if (hdr is None):
                return cons(None, "Module error: malformed struct")
            else:
                tn = head(hdr)
                tps = tail(hdr)
                nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod)
                tp_set = xan_mod_bind_syms(tps, {})
                return xan_let_ok((_tchk(xan_validate_tparams(tps, ("struct " + str(tn)))))(fr(xan_mod_rw_struct_fields(tail(tail(f)), cur_mod, ltyps, impenv, mods, tp_set, None))), cons(True, [cons(hd, cons(nhdr, fr))]))
        elif al_eq(hd, sym("data")):
            hdr = (xan_parse_type_header(head(tail(f))) if pairp(tail(f)) else None)
            if (hdr is None):
                return cons(None, "Module error: malformed data")
            else:
                tn = head(hdr)
                tps = tail(hdr)
                nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod)
                tp_set = xan_mod_bind_syms(tps, {})
                return xan_let_ok((_tchk(xan_validate_tparams(tps, ("data " + str(tn)))))(vr(xan_mod_rw_data_vars(tail(tail(f)), cur_mod, ltyps, impenv, mods, tp_set, None))), cons(True, [cons(sym("data"), cons(nhdr, vr))]))
        elif (al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")) or al_eq(hd, sym("verify-theorem"))):
            if (not al_truthy(xan_law_form_valid_p(f))):
                return cons(None, "Module error: malformed law form")
            else:
                lnm = head(tail(f))
                nlnm = (lnm if (cur_mod is None) else xan_mod_qual_sym(cur_mod, string_downcase(str(lnm))))
                lvars = nth(2, f)
                return xan_let_ok((_vchk(xan_check_unique_syms(lvars, {}, ("law " + str(nlnm)))))(), (
                    lambda lbnd:
                        xan_let_ok((lr(xan_mod_rw_expr(nth(3, f), cur_mod, ldefs, ltyps, impenv, mods, {}, lbnd)))(rr(xan_mod_rw_expr(nth(4, f), cur_mod, ldefs, ltyps, impenv, mods, {}, lbnd))), cons(True, [[hd, nlnm, lvars, lr, rr]]))
                )(xan_mod_bind_syms(lvars, {})))
        else:
            return xan_let_ok((er(xan_mod_rw_expr(f, cur_mod, ldefs, ltyps, impenv, mods, {}, {})))(), cons(True, [er]))

# Flatten a list of module or top-level forms into a single flat form stream.
def xan_mod_rw_form_list(fs, cur_mod, ldefs, ltyps, impenv, mods, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok((r(xan_mod_rw_form(head(fs), cur_mod, ldefs, ltyps, impenv, mods)))(), xan_mod_rw_form_list(tail(fs), cur_mod, ldefs, ltyps, impenv, mods, xan_rev_append(r, acc)))

# Collect and scan all module declarations, top-level imports, and top-level forms before flattening.
def xan_mod_collect_all(forms, mods, mod_order, top_imps, top_forms):
    if (forms is None):
        return cons(True, [mods, reverse(mod_order), reverse(top_imps), reverse(top_forms)])
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_proper_list_p(f)) and al_eq(head(f), sym("module"))):
            if ((xan_proper_list_len(f) < 2) or (not symbolp(head(tail(f))))):
                return cons(None, "Module error: malformed module declaration")
            else:
                mname = string_downcase(str(head(tail(f))))
                if (not al_truthy(xan_mod_valid_name_p(mname))):
                    return cons(None, ("Module error: invalid module name '" + mname + "'"))
                elif (mname in mods):
                    return cons(None, ("Module error: duplicate module '" + mname + "'"))
                else:
                    return xan_let_ok((mv(xan_mod_scan_body(tail(tail(f)), mname, None, {}, {}, {}, {}, None)))(vr(xan_mod_verify_exports(al_at(mv, 0), al_at(mv, 1), al_at(mv, 2), mname))), (
                        lambda exps1:
                            (
                                lambda expset:
                                    (
                                        lambda rec:
                                            xan_mod_collect_all(tail(forms), map_put(mods, mname, rec), cons(mname, mod_order), top_imps, top_forms)
                                    )([exps1, al_at(mv, 1), al_at(mv, 2), al_at(mv, 3), al_at(mv, 4), expset, tail(tail(f))])
                            )(xan_mod_list_to_str_set(exps1, {}))
                    )(xan_mod_expand_trait_exports(tail(tail(f)), al_at(mv, 0), xan_mod_list_to_str_set(al_at(mv, 0), {}), None)))
        elif (pairp(f) and al_truthy(xan_proper_list_p(f)) and al_eq(head(f), sym("import"))):
            if ((tail(f) is None) or
                (not symbolp(head(tail(f)))) or
                (not al_truthy(xan_mod_valid_name_p(string_downcase(str(head(tail(f)))))))):
                return cons(None, "Module error: invalid top-level import")
            else:
                return xan_mod_collect_all(tail(forms), mods, mod_order, cons(f, top_imps), top_forms)
        else:
            return xan_mod_collect_all(tail(forms), mods, mod_order, top_imps, cons(f, top_forms))

# Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
# module pass, its associated types, so exporting a trait exports `m/Elem` with it.
def xan_mod_trait_method_names(items, acc):
    if (items is None):
        return reverse(acc)
    elif (symbolp(head(items)) and
        al_equal(string_downcase(str(head(items))), ":super") and
        pairp(tail(items))):
        return xan_mod_trait_method_names(tail(tail(items)), acc)
    elif (not (pairp(head(items)) and
        al_truthy(xan_proper_list_p(head(items))) and
        symbolp(head(head(items))))):
        return reverse(acc)
    else:
        it = head(items)
        msym = (
            (head(tail(it)) if pairp(tail(it)) else None)
            if (al_truthy(xan_def_head_p(head(it))) or al_truthy(xan_mod_assoc_entry_p(it)))
            else head(it)
        )
        return xan_mod_trait_method_names(tail(items), (cons(string_downcase(str(msym)), acc) if symbolp(msym) else acc))

# Append the method names of every exported trait to a module's export list: exporting a trait exports the
# methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
def xan_mod_expand_trait_exports(body, exps, seen, acc):
    if (body is None):
        return xan_append_fast(exps, reverse(acc))
    else:
        f = head(body)
        if (not (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            symbolp(head(f)) and
            al_eq(head(f), sym("trait")) and
            pairp(tail(f)) and
            pairp(head(tail(f))) and
            symbolp(head(head(tail(f)))) and
            (string_downcase(str(head(head(tail(f))))) in seen))):
            return xan_mod_expand_trait_exports(tail(body), exps, seen, acc)
        else:
            return xan_mod_expand_trait_exports(tail(body), exps, seen, xan_mod_add_new_exports(xan_mod_trait_method_names(tail(tail(f)), None), exps, acc))

# Add the method names a trait contributes, skipping any the module already exports by name.
def xan_mod_add_new_exports(ms, exps, acc):
    if (ms is None):
        return acc
    else:
        return xan_mod_add_new_exports(tail(ms), exps, (
            acc
            if (al_truthy(xan_type_member_p(head(ms), exps)) or al_truthy(xan_type_member_p(head(ms), acc)))
            else cons(head(ms), acc)
        ))

# Run DFS cycle detection across all declared modules to reject circular imports.
def xan_mod_check_cycles(morder, mods, visited):
    if (morder is None):
        return cons(True, None)
    else:
        return xan_let_ok((r(xan_mod_cycle_dfs(head(morder), mods, {}, visited)))(), xan_mod_check_cycles(tail(morder), mods, r))

# Flatten every module's body in declaration order using its resolved import environment.
def xan_mod_flatten_mods(morder, mods, acc):
    if (morder is None):
        return cons(True, reverse(acc))
    else:
        mn = head(morder)
        minfo = mods.get(mn)
        return xan_let_ok((ier(xan_mod_build_impenv(al_at(minfo, 4), mn, mods, {}, {}, {}, {}, {})))(fr(xan_mod_rw_form_list(al_at(minfo, 6), mn, al_at(minfo, 1), al_at(minfo, 2), ier, mods, None))), xan_mod_flatten_mods(tail(morder), mods, xan_rev_append(fr, acc)))

# Add the associated type names a top-level trait body declares to the top-level type scope.
def xan_mod_top_assoc_typs(items, acc):
    if (not pairp(items)):
        return acc
    elif (al_truthy(xan_mod_assoc_entry_p(head(items))) and
        pairp(tail(head(items))) and
        symbolp(head(tail(head(items)))) and
        (not (head(tail(head(items))) is None))):
        return xan_mod_top_assoc_typs(tail(items), map_put(acc, string_downcase(str(head(tail(head(items))))), True))
    else:
        return xan_mod_top_assoc_typs(tail(items), acc)

# Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
# type heads, and an unqualified import never captures a name the program itself declares.
def xan_mod_collect_top_typs(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_proper_list_p(f)) and al_eq(head(f), sym("trait"))):
            return xan_mod_collect_top_typs(tail(forms), xan_mod_top_assoc_typs(tail(tail(f)), acc))
        elif (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            pairp(tail(f)) and
            symbolp(head(f)) and
            (al_eq(head(f), sym("struct")) or
                al_eq(head(f), sym("defstruct")) or
                al_eq(head(f), sym("data")) or
                al_eq(head(f), sym("type")))):
            hdr = xan_parse_type_header(head(tail(f)))
            if (hdr is None):
                return xan_mod_collect_top_typs(tail(forms), acc)
            else:
                return xan_mod_collect_top_typs(tail(forms), map_put(acc, string_downcase(str(head(hdr))), True))
        else:
            return xan_mod_collect_top_typs(tail(forms), acc)

# Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports.
def xan_mod_collect_top_defs(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            al_truthy(xan_proper_list_p(f)) and
            pairp(tail(f)) and
            symbolp(head(f)) and
            al_truthy(xan_def_head_p(head(f)))):
            hdr = head(xan_mod_parse_where_hdr(head(tail(f))))
            if (hdr is None):
                return xan_mod_collect_top_defs(tail(forms), acc)
            else:
                return xan_mod_collect_top_defs(tail(forms), map_put(acc, string_downcase(str(head(hdr))), True))
        else:
            return xan_mod_collect_top_defs(tail(forms), acc)

# True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
# exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
# module's private definitions, traits and trait methods from outside, straight past its export list.
def xan_mod_forged_name_p(s, mnames):
    if (mnames is None):
        return None
    elif ((al_len(s) > al_wrap((al_len(head(mnames)) + 2))) and
        al_truthy(string_eq_at(s, 0, (head(mnames) + "__")))):
        return True
    else:
        return xan_mod_forged_name_p(s, tail(mnames))

# Scan every symbol of a program for a forged flattened module member name.
def xan_mod_scan_forged(stk, mnames):
    if (stk is None):
        return None
    else:
        e = head(stk)
        if pairp(e):
            return xan_mod_scan_forged(cons(head(e), cons(tail(e), tail(stk))), mnames)
        elif vecp(e):
            return xan_mod_scan_forged(xan_t9c_push_vec(e, al_wrap((al_len(e) - 1)), tail(stk)), mnames)
        elif (symbolp(e) and
            (not (e is None)) and
            al_truthy(xan_mod_forged_name_p(string_downcase(str(e)), mnames))):
            return str(e)
        else:
            return xan_mod_scan_forged(tail(stk), mnames)

# Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms.
def xan_flatten_modules(forms):
    if (not al_truthy(xan_mod_has_forms_p(forms))):
        return cons(True, forms)
    else:
        return xan_let_ok((cv(xan_mod_collect_all(forms, {}, None, None, None)))(), (
            lambda mods:
                (
                    lambda morder:
                        (
                            lambda top_imps:
                                (
                                    lambda top_forms:
                                        (
                                            lambda top_defs:
                                                (
                                                    lambda top_typs:
                                                        xan_let_ok((cycr(xan_mod_check_cycles(morder, mods, {})))(
                                                            _fg(
                                                                (
                                                                    lambda bad:
                                                                        (
                                                                            cons(True, None)
                                                                            if (bad is None)
                                                                            else cons(None, ("Module error: reserved flattened module name is not allowed in source: " + bad))
                                                                        )
                                                                )(xan_mod_scan_forged([forms], morder))
                                                            )
                                                        ), xan_let_ok((mr(xan_mod_flatten_mods(morder, mods, None)))(
                                                            tier(xan_mod_build_impenv(top_imps, None, mods, {}, {}, {}, {}, {})),
                                                            tfr(xan_mod_rw_form_list(top_forms, None, top_defs, top_typs, tier, mods, None))
                                                        ), cons(True, xan_append_fast(mr, tfr))))
                                                )(xan_mod_collect_top_typs(top_forms, {}))
                                        )(xan_mod_collect_top_defs(top_forms, {}))
                                )(al_at(cv, 3))
                        )(al_at(cv, 2))
                )(al_at(cv, 1))
        )(al_at(cv, 0)))

# Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
# Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
def xan_thread_bad_head_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "__xa_vec_lit") or
            (
                al_equal(hn, "__xan_float") or
                (
                    al_equal(hn, "if") or
                    (
                        al_equal(hn, "cond") or
                        (
                            al_equal(hn, "case") or
                            (
                                al_equal(hn, "match") or
                                (
                                    al_equal(hn, "recv-match") or
                                    (
                                        al_equal(hn, "if-some") or
                                        (
                                            al_equal(hn, "when-some") or
                                            (
                                                al_equal(hn, "if-match") or
                                                (
                                                    al_equal(hn, "when-match") or
                                                    (
                                                        al_equal(hn, "pack-dyn") or
                                                        (
                                                            al_equal(hn, "let") or
                                                            (
                                                                al_equal(hn, "let*") or
                                                                (
                                                                    al_equal(hn, "par-let") or
                                                                    (
                                                                        al_equal(hn, "mv-let") or
                                                                        (
                                                                            al_equal(hn, "bind") or
                                                                            (
                                                                                al_equal(hn, "lambda") or
                                                                                (
                                                                                    al_equal(hn, "progn") or
                                                                                    (
                                                                                        al_equal(hn, "and") or
                                                                                        (
                                                                                            al_equal(hn, "or") or
                                                                                            (
                                                                                                al_equal(hn, "def") or
                                                                                                (
                                                                                                    al_equal(hn, "defun") or
                                                                                                    (
                                                                                                        al_equal(hn, "def-") or
                                                                                                        (
                                                                                                            al_equal(hn, "defun-local") or
                                                                                                            (
                                                                                                                al_equal(hn, "struct") or
                                                                                                                (
                                                                                                                    al_equal(hn, "defstruct") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "newtype") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "data") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "module") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "import") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "export") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "setq") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "defvar") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "while") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "with-arena") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "catch-return") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "return-val") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "values") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "future") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "map") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "->>") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "quasiquote") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "unquote") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "unquote-splicing") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(hn, "defmacro") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(hn, "requires") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(hn, "ensures") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(hn, "decreases") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(hn, "law") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(hn, "bidi-law") or
                                                                                                                                                                                                                    (al_equal(hn, "verify-theorem") or (al_equal(hn, "nil") or al_equal(hn, "t")))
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

# Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro.
def xan_has_thread_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, sym("->>")):
            return True
        elif pairp(e):
            return xan_has_thread_loop(cons(head(e), cons(tail(e), rem)))
        elif vecp(e):
            return xan_has_thread_loop(cons(xan_vec_to_list(e), rem))
        else:
            return xan_has_thread_loop(rem)

# Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders.
def xan_thread_used_loop(stk, used):
    if (stk is None):
        return used
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            return xan_thread_used_loop(rem, map_put(used, string_downcase(str(e)), True))
        elif pairp(e):
            return xan_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        elif vecp(e):
            return xan_thread_used_loop(cons(xan_vec_to_list(e), rem), used)
        else:
            return xan_thread_used_loop(rem, used)

# Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST.
def xan_thread_fresh(n, used):
    nm = ("__th_" + str(n))
    if (nm in used):
        return xan_thread_fresh(al_wrap((n + 1)), used)
    else:
        return (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, True))

# Thread a temporary variable into the final argument position of one ->> pipeline step.
def xan_thread_apply_step(st, tsym):
    if symbolp(st):
        if ((st is None) or al_eq(st, True) or al_truthy(xan_thread_bad_head_p(string_downcase(str(st))))):
            return xan_err_cat("Invalid ->> step: ", format_sexp(st))
        else:
            return cons(True, [st, tsym])
    elif (pairp(st) and al_truthy(xan_proper_list_p(st))):
        shd = head(st)
        if (al_truthy(xan_name_sym_p(shd)) and
            (not al_truthy(xan_thread_bad_head_p(string_downcase(str(shd)))))):
            return cons(True, xan_append_fast(st, [tsym]))
        else:
            return xan_err_cat("Invalid ->> step: ", format_sexp(st))
    else:
        return xan_err_cat("Invalid ->> step: ", format_sexp(st))

# Lower a multi-step ->> pipeline into a sequential let* binding chain.
def xan_thread_build_letstar(steps, prev_sym, n, used, acc):
    ar = xan_thread_apply_step(head(steps), prev_sym)
    if (head(ar) is None):
        return (None, tail(ar), n, used)
    elif (tail(steps) is None):
        return (True, [sym("let*"), reverse(acc), tail(ar)], n, used)
    else:
        nsym, n1, u1 = xan_thread_fresh(n, used)
        return xan_thread_build_letstar(tail(steps), nsym, n1, u1, cons([nsym, tail(ar)], acc))

# Extend the lexical binder map across a list of match sub-patterns during ->> expansion.
def xan_thread_pat_bind_list(ps, bnd):
    if (ps is None):
        return bnd
    else:
        return xan_thread_pat_bind_list(tail(ps), xan_thread_pat_bind(head(ps), bnd))

# Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors.
def xan_thread_pat_bind(pat, bnd):
    if symbolp(pat):
        if ((pat is None) or al_eq(pat, True) or al_eq(pat, sym("_"))):
            return bnd
        else:
            return map_put(bnd, pat, True)
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat))):
        hd = head(pat)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return bnd
        else:
            return xan_thread_pat_bind_list(tail(pat), bnd)
    else:
        return bnd

# Hygienically expand ->> pipelines across a list of expressions.
def xan_thread_expand_list(xs, n, used, bnd, acc):
    if (xs is None):
        return (True, reverse(acc), n, used)
    else:
        ok, v, n1, u1 = xan_thread_expand_expr(head(xs), n, used, bnd)
        if (ok is None):
            return (None, v, n1, u1)
        else:
            return xan_thread_expand_list(tail(xs), n1, u1, bnd, cons(v, acc))

# Expand ->> in let/let*/par-let binding RHSes while tracking shadowed local binders.
def xan_thread_expand_bnds(bnds, n, used, eval_bnd, body_bnd, seq_p, acc):
    if (bnds is None):
        return (True, reverse(acc), n, used, body_bnd)
    else:
        b = head(bnds)
        lp = (
            xan_let_lhs_parts(head(b))
            if (pairp(b) and al_truthy(xan_proper_list_p(b)) and al_num_eq(xan_proper_list_len(b), 2))
            else None
        )
        if (not (lp is None)):
            ok, rv, n1, u1 = xan_thread_expand_expr(head(tail(b)), n, used, eval_bnd)
            if (ok is None):
                return (None, rv, n1, u1, body_bnd)
            else:
                nbnd = map_put(body_bnd, head(lp), True)
                neval = (nbnd if al_truthy(seq_p) else eval_bnd)
                return xan_thread_expand_bnds(tail(bnds), n1, u1, neval, nbnd, seq_p, cons([head(b), rv], acc))
        else:
            return xan_thread_expand_bnds(tail(bnds), n, used, eval_bnd, body_bnd, seq_p, cons(b, acc))

# Expand ->> pipelines inside cond clause tests and bodies.
def xan_thread_expand_cond(cls, n, used, bnd, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl))):
            ok, cl2, n1, u1 = xan_thread_expand_list(cl, n, used, bnd, None)
            if (ok is None):
                return (None, cl2, n1, u1)
            else:
                return xan_thread_expand_cond(tail(cls), n1, u1, bnd, cons(cl2, acc))
        else:
            return xan_thread_expand_cond(tail(cls), n, used, bnd, cons(cl, acc))

# Expand ->> pipelines inside case branch bodies while keeping literal keys intact.
def xan_thread_expand_case(cls, n, used, bnd, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl))):
            ok, b2, n1, u1 = xan_thread_expand_list(tail(cl), n, used, bnd, None)
            if (ok is None):
                return (None, b2, n1, u1)
            else:
                return xan_thread_expand_case(tail(cls), n1, u1, bnd, cons(cons(head(cl), b2), acc))
        else:
            return xan_thread_expand_case(tail(cls), n, used, bnd, cons(cl, acc))

# Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed.
def xan_thread_expand_match(cls, n, used, bnd, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and pairp(tail(cl))):
            pat = head(cl)
            rest = tail(cl)
            abnd = xan_thread_pat_bind(pat, bnd)
            if (al_truthy(xan_when_kw_p(head(rest))) and pairp(tail(rest)) and pairp(tail(tail(rest)))):
                ok, g2, n1, u1 = xan_thread_expand_expr(head(tail(rest)), n, used, abnd)
                if (ok is None):
                    return (None, g2, n1, u1)
                else:
                    ok2, b2, n2, u2 = xan_thread_expand_list(tail(tail(rest)), n1, u1, abnd, None)
                    if (ok2 is None):
                        return (None, b2, n2, u2)
                    else:
                        return xan_thread_expand_match(tail(cls), n2, u2, bnd, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc))
            else:
                ok, b2, n1, u1 = xan_thread_expand_list(rest, n, used, abnd, None)
                if (ok is None):
                    return (None, b2, n1, u1)
                else:
                    return xan_thread_expand_match(tail(cls), n1, u1, bnd, cons(cons(pat, b2), acc))
        else:
            return xan_thread_expand_match(tail(cls), n, used, bnd, cons(cl, acc))

# Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules.
def xan_thread_expand_expr(expr, n, used, bnd):
    if (not pairp(expr)):
        return (True, expr, n, used)
    elif (not al_truthy(xan_proper_list_p(expr))):
        if (symbolp(head(expr)) and al_eq(head(expr), sym("->>"))):
            return (None, "Malformed ->>: improper argument list", n, used)
        else:
            return (True, expr, n, used)
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xan_thread_expand_list(expr, n, used, bnd, None)
        elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return (True, expr, n, used)
        elif al_eq(hd, sym("->>")):
            if (sym("->>") in bnd):
                return (None, "Hygiene violation: cannot call local variable '->>' in call-head position", n, used)
            elif (args is None):
                return (None, "Syntax error: ->> requires at least 1 argument", n, used)
            elif (tail(args) is None):
                return xan_thread_expand_expr(head(args), n, used, bnd)
            else:
                tsym, n1, u1 = xan_thread_fresh(n, used)
                ok, built, n2, u2 = xan_thread_build_letstar(tail(args), tsym, n1, u1, [[tsym, head(args)]])
                if (ok is None):
                    return (None, built, n2, u2)
                else:
                    return xan_thread_expand_expr(built, n2, u2, bnd)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*")) or al_eq(hd, sym("par-let"))) and
            pairp(args) and
            al_truthy(xan_proper_list_p(head(args)))):
            ok, b2, n1, u1, nbnd = xan_thread_expand_bnds(head(args), n, used, bnd, bnd, al_eq(hd, sym("let*")), None)
            if (ok is None):
                return (None, b2, n1, u1)
            else:
                ok2, bd2, n2, u2 = xan_thread_expand_list(tail(args), n1, u1, nbnd, None)
                if (ok2 is None):
                    return (None, bd2, n2, u2)
                else:
                    return (True, cons(hd, cons(b2, bd2)), n2, u2)
        elif ((al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))) and
            (not (hd in bnd)) and
            pairp(args) and
            pairp(tail(args))):
            ok, p2, n1, u1 = xan_thread_expand_expr(head(tail(args)), n, used, bnd)
            if (ok is None):
                return (None, p2, n1, u1)
            else:
                nbnd = (
                    xan_mod_bind_syms(xan_extract_binder_names(head(args), None), bnd)
                    if al_truthy(xan_proper_list_p(head(args)))
                    else bnd
                )
                ok2, bd2, n2, u2 = xan_thread_expand_list(tail(tail(args)), n1, u1, nbnd, None)
                if (ok2 is None):
                    return (None, bd2, n2, u2)
                else:
                    return (True, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2)
        elif (al_eq(hd, sym("lambda")) and (not (hd in bnd)) and pairp(args)):
            nbnd = (
                xan_mod_bind_syms(xan_extract_binder_names(head(args), None), bnd)
                if al_truthy(xan_proper_list_p(head(args)))
                else bnd
            )
            lrest = tail(args)
            if (pairp(lrest) and
                al_truthy(xan_arrow_sym_p(head(lrest))) and
                pairp(tail(lrest)) and
                pairp(tail(tail(lrest)))):
                ok, bd2, n1, u1 = xan_thread_expand_list(tail(tail(lrest)), n, used, nbnd, None)
                if (ok is None):
                    return (None, bd2, n1, u1)
                else:
                    return (True, cons(hd, cons(head(args), cons(head(lrest), cons(head(tail(lrest)), bd2)))), n1, u1)
            else:
                ok, bd2, n1, u1 = xan_thread_expand_list(lrest, n, used, nbnd, None)
                if (ok is None):
                    return (None, bd2, n1, u1)
                else:
                    return (True, cons(hd, cons(head(args), bd2)), n1, u1)
        elif al_eq(hd, sym("cond")):
            ok, c2, n1, u1 = xan_thread_expand_cond(args, n, used, bnd, None)
            if (ok is None):
                return (None, c2, n1, u1)
            else:
                return (True, cons(hd, c2), n1, u1)
        elif (al_eq(hd, sym("case")) and pairp(args)):
            ok, k2, n1, u1 = xan_thread_expand_expr(head(args), n, used, bnd)
            if (ok is None):
                return (None, k2, n1, u1)
            else:
                ok2, c2, n2, u2 = xan_thread_expand_case(tail(args), n1, u1, bnd, None)
                if (ok2 is None):
                    return (None, c2, n2, u2)
                else:
                    return (True, cons(hd, cons(k2, c2)), n2, u2)
        elif (al_eq(hd, sym("match")) and pairp(args)):
            ok, s2, n1, u1 = xan_thread_expand_expr(head(args), n, used, bnd)
            if (ok is None):
                return (None, s2, n1, u1)
            else:
                ok2, c2, n2, u2 = xan_thread_expand_match(tail(args), n1, u1, bnd, None)
                if (ok2 is None):
                    return (None, c2, n2, u2)
                else:
                    return (True, cons(hd, cons(s2, c2)), n2, u2)
        else:
            ok, a2, n1, u1 = xan_thread_expand_list(args, n, used, bnd, None)
            if (ok is None):
                return (None, a2, n1, u1)
            else:
                return (True, cons(hd, a2), n1, u1)

# Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names.
def xan_thread_expand_params(ps, n, used, bnd, acc):
    if (ps is None):
        return (True, reverse(acc), n, used, bnd)
    else:
        p = head(ps)
        if al_truthy(xan_rest_kw_p(p)):
            return xan_thread_expand_params(tail(ps), n, used, bnd, cons(p, acc))
        elif symbolp(p):
            return xan_thread_expand_params(tail(ps), n, used, map_put(bnd, p, True), cons(p, acc))
        elif (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 2) and
            symbolp(head(p))):
            return xan_thread_expand_params(tail(ps), n, used, map_put(bnd, head(p), True), cons(p, acc))
        elif (pairp(p) and
            al_truthy(xan_proper_list_p(p)) and
            al_num_eq(xan_proper_list_len(p), 3) and
            symbolp(head(p))):
            nbnd = map_put(bnd, head(p), True)
            ok, pr2, n1, u1 = xan_thread_expand_expr(nth(2, p), n, used, nbnd)
            if (ok is None):
                return (None, pr2, n1, u1, nbnd)
            else:
                return xan_thread_expand_params(tail(ps), n1, u1, nbnd, cons([head(p), head(tail(p)), pr2], acc))
        else:
            return xan_thread_expand_params(tail(ps), n, used, bnd, cons(p, acc))

# Expand ->> pipelines in return refinements, contract clauses, and function body expressions.
def xan_thread_expand_rest(rest, n, used, bnd):
    if (pairp(rest) and
        al_truthy(xan_arrow_sym_p(head(rest))) and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        rt = head(tail(rest))
        after = tail(tail(rest))
        ok, rt2, n1, u1 = (
    (
        lambda okp, pr2, np, up:
            ((None, pr2, np, up) if (okp is None) else (True, [head(rt), pr2], np, up))
    )(*(xan_thread_expand_expr(head(tail(rt)), n, used, map_put(bnd, sym("result"), True))))
    if (pairp(rt) and
        al_truthy(xan_proper_list_p(rt)) and
        al_num_eq(xan_proper_list_len(rt), 2) and
        pairp(head(tail(rt))) and
        (not (symbolp(head(rt)) and
            al_truthy((
                lambda s0:
                    (
                        al_equal(s0, "?") or
                        (
                            al_equal(s0, "or") or
                            (
                                al_equal(s0, "tuple") or
                                (al_equal(s0, "values") or (al_equal(s0, "fn") or al_equal(s0, "struct")))
                            )
                        )
                    )
            )(string_downcase(str(head(rt))))))))
    else (True, rt, n, used)
)
        if (ok is None):
            return (None, rt2, n1, u1)
        elif (pairp(after) and al_truthy(xan_cap_form_p(head(after))) and pairp(tail(after))):
            ok2, b2, n2, u2 = xan_thread_expand_list(tail(after), n1, u1, bnd, None)
            if (ok2 is None):
                return (None, b2, n2, u2)
            else:
                return (True, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2)
        else:
            ok2, b2, n2, u2 = xan_thread_expand_list(after, n1, u1, bnd, None)
            if (ok2 is None):
                return (None, b2, n2, u2)
            else:
                return (True, cons(head(rest), cons(rt2, b2)), n2, u2)
    elif (pairp(rest) and al_truthy(xan_cap_form_p(head(rest))) and pairp(tail(rest))):
        ok, b2, n1, u1 = xan_thread_expand_list(tail(rest), n, used, bnd, None)
        if (ok is None):
            return (None, b2, n1, u1)
        else:
            return (True, cons(head(rest), b2), n1, u1)
    else:
        return xan_thread_expand_list(rest, n, used, bnd, None)

# Expand ->> pipelines across all top-level definitions, laws, and expressions.
def xan_thread_expand_top_loop(forms, n, used, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f))):
            hd = head(f)
            if (al_eq(hd, sym("struct")) or
                al_eq(hd, sym("defstruct")) or
                al_eq(hd, sym("data")) or
                al_eq(hd, sym("type")) or
                al_eq(hd, sym("export")) or
                al_eq(hd, sym("extern-c")) or
                al_eq(hd, sym("export-c"))):
                return xan_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
            elif (al_truthy(xan_def_head_p(hd)) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                al_truthy(xan_proper_list_p(nth(2, f)))):
                ok, ps2, n1, u1, bnd = xan_thread_expand_params(nth(2, f), n, used, {}, None)
                if (ok is None):
                    return cons(None, ps2)
                else:
                    ok2, r2, n2, u2 = xan_thread_expand_rest(tail(tail(tail(f))), n1, u1, bnd)
                    if (ok2 is None):
                        return cons(None, r2)
                    else:
                        return xan_thread_expand_top_loop(tail(forms), n2, u2, cons(cons(hd, cons(head(tail(f)), cons(ps2, r2))), acc))
            elif ((al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")) or al_eq(hd, sym("verify-theorem"))) and
                (xan_proper_list_len(f) >= 5) and
                symbolp(head(tail(f))) and
                al_truthy(xan_proper_list_p(nth(2, f)))):
                lbnd = (xan_mod_bind_syms(nth(2, f), {}) if al_truthy(xan_all_symbols_p(nth(2, f))) else {})
                ok1, l2, n1, u1 = xan_thread_expand_expr(nth(3, f), n, used, lbnd)
                if (ok1 is None):
                    return cons(None, l2)
                else:
                    ok2, r2, n2, u2 = xan_thread_expand_expr(nth(4, f), n1, u1, lbnd)
                    if (ok2 is None):
                        return cons(None, r2)
                    else:
                        return xan_thread_expand_top_loop(tail(forms), n2, u2, cons(
                            cons(hd, cons(head(tail(f)), cons(nth(2, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))),
                            acc
                        ))
            else:
                ok, f2, n1, u1 = xan_thread_expand_expr(f, n, used, {})
                if (ok is None):
                    return cons(None, f2)
                else:
                    return xan_thread_expand_top_loop(tail(forms), n1, u1, cons(f2, acc))
        elif (pairp(f) and symbolp(head(f)) and al_eq(head(f), sym("->>"))):
            return cons(None, "Malformed ->>: improper argument list")
        else:
            return xan_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))

# Hygienically desugar all ->> thread-last forms across a flattened program.
def xan_expand_thread_forms(forms):
    if (not al_truthy(xan_has_thread_loop([forms]))):
        return cons(True, forms)
    else:
        used = xan_thread_used_loop([forms], {})
        return xan_thread_expand_top_loop(forms, 1, used, None)

