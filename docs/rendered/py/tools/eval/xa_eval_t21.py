# [Alien pure view (python) | 91 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil.
# local
def xae_t21_vecx_fam(v) -> str | None:
    if al_truthy(xae_plain_vec_p(v)):
        return sym("vec")
    elif isinstance(v, list):
        return sym("i64")
    elif isinstance(v, list):
        return sym("f64")
    elif isinstance(v, list):
        return sym("f32")
    elif isinstance(v, list):
        return sym("i32")
    elif isinstance(v, list):
        return sym("u8")
    else:
        return None

# Returns the element count of a classified vector value.
# local
def xae_t21_vecx_len(fam: str, v) -> int:
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")):
        return al_len(v)
    elif al_equal(__xar_case_k, sym("i64")):
        return al_len(v)
    elif al_equal(__xar_case_k, sym("f64")):
        return al_len(v)
    elif al_equal(__xar_case_k, sym("f32")):
        return al_len(v)
    elif al_equal(__xar_case_k, sym("i32")):
        return al_len(v)
    else:
        return al_len(v)

# Returns the runtime maximum element count enforced for a vector family.
# local
def xae_t21_vecx_max(fam: str) -> int:
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")) or al_equal(__xar_case_k, sym("i64")) or al_equal(__xar_case_k, sym("f64")):
        return 33554432
    elif al_equal(__xar_case_k, sym("f32")) or al_equal(__xar_case_k, sym("i32")):
        return 134217724
    else:
        return 268435456

# Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !vec, -> !vec
def xae_t21_copy_vec(dst: list[Any], src: list[Any], s_off: int, d_off: int, cnt: int) -> list[Any]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_vec(vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def xae_t21_copy_i64(dst: list[int], src: list[int], s_off: int, d_off: int, cnt: int) -> list[int]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_i64(i64_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !f64-vec, -> !f64-vec
def xae_t21_copy_f64(dst: list[float], src: list[float], s_off: int, d_off: int, cnt: int) -> list[float]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_f64(f64_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !f32-vec, -> !f32-vec
def xae_t21_copy_f32(dst: list[float], src: list[float], s_off: int, d_off: int, cnt: int) -> list[float]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_f32(f32_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !i32-vec, -> !i32-vec
def xae_t21_copy_i32(dst: list[int], src: list[int], s_off: int, d_off: int, cnt: int) -> list[int]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_i32(i32_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
# local
# !unique: dst: !u8-vec, -> !u8-vec
def xae_t21_copy_u8(dst: list[int], src: list[int], s_off: int, d_off: int, cnt: int) -> list[int]:
    if (cnt <= 0):
        return dst
    else:
        return xae_t21_copy_u8(u8_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))

# Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`.
# local
def xae_t21_append_fam(fam: str, a, b, na: int, nb: int):
    tot = al_wrap((na + nb))
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")):
        return xae_t21_copy_vec(xae_t21_copy_vec(([None] * tot), a, 0, 0, na), b, 0, na, nb)
    elif al_equal(__xar_case_k, sym("i64")):
        return xae_t21_copy_i64(xae_t21_copy_i64(([0] * tot), a, 0, 0, na), b, 0, na, nb)
    elif al_equal(__xar_case_k, sym("f64")):
        return xae_t21_copy_f64(xae_t21_copy_f64(([float(0.0)] * tot), a, 0, 0, na), b, 0, na, nb)
    elif al_equal(__xar_case_k, sym("f32")):
        return xae_t21_copy_f32(xae_t21_copy_f32(([0.0] * tot), a, 0, 0, na), b, 0, na, nb)
    elif al_equal(__xar_case_k, sym("i32")):
        return xae_t21_copy_i32(xae_t21_copy_i32(([0] * tot), a, 0, 0, na), b, 0, na, nb)
    else:
        return xae_t21_copy_u8(xae_t21_copy_u8(([0] * tot), a, 0, 0, na), b, 0, na, nb)

# Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`.
# local
def xae_t21_push_fam(fam: str, v, n: int, x):
    tot = al_wrap((n + 1))
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")):
        return vec_set(xae_t21_copy_vec(([None] * tot), v, 0, 0, n), n, x)
    elif al_equal(__xar_case_k, sym("i64")):
        return i64_vec_set(xae_t21_copy_i64(([0] * tot), v, 0, 0, n), n, x)
    elif al_equal(__xar_case_k, sym("f64")):
        return f64_vec_set(xae_t21_copy_f64(([float(0.0)] * tot), v, 0, 0, n), n, x)
    elif al_equal(__xar_case_k, sym("f32")):
        return f32_vec_set(xae_t21_copy_f32(([0.0] * tot), v, 0, 0, n), n, x)
    elif al_equal(__xar_case_k, sym("i32")):
        return i32_vec_set(xae_t21_copy_i32(([0] * tot), v, 0, 0, n), n, x)
    else:
        return u8_vec_set(xae_t21_copy_u8(([0] * tot), v, 0, 0, n), n, x)

# Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`.
# local
def xae_t21_sub_fam(fam: str, v, lo: int, cnt: int):
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")):
        return xae_t21_copy_vec(([None] * cnt), v, lo, 0, cnt)
    elif al_equal(__xar_case_k, sym("i64")):
        return xae_t21_copy_i64(([0] * cnt), v, lo, 0, cnt)
    elif al_equal(__xar_case_k, sym("f64")):
        return xae_t21_copy_f64(([float(0.0)] * cnt), v, lo, 0, cnt)
    elif al_equal(__xar_case_k, sym("f32")):
        return xae_t21_copy_f32(([0.0] * cnt), v, lo, 0, cnt)
    elif al_equal(__xar_case_k, sym("i32")):
        return xae_t21_copy_i32(([0] * cnt), v, lo, 0, cnt)
    else:
        return xae_t21_copy_u8(([0] * cnt), v, lo, 0, cnt)

# Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes.
# local
def xae_t21_chk_elem(fam: str, x):
    __xar_case_k = fam
    if al_equal(__xar_case_k, sym("vec")):
        return x
    elif al_equal(__xar_case_k, sym("i64")):
        if al_truthy(xae_fix64p(x)):
            return x
        else:
            return xae_raise("Expected integer")
    elif al_equal(__xar_case_k, sym("f64")):
        if (f64p(x) or numberp(x)):
            return x
        else:
            return xae_raise(("expected an f64 value, got " + xae_type_name(x)))
    elif al_equal(__xar_case_k, sym("f32")):
        if (f64p(x) or numberp(x)):
            return x
        else:
            return xae_raise("Expected integer")
    elif al_equal(__xar_case_k, sym("i32")):
        if ((not numberp(x)) or f64p(x)):
            return xae_raise("Expected integer")
        elif ((x < -2147483648) or (x > 2147483647)):
            return xae_raise("i32 element out of range (expected -2147483648..2147483647)")
        else:
            return x
    else:
        if ((not numberp(x)) or f64p(x)):
            return xae_raise("Expected integer")
        elif ((x < 0) or (x > 255)):
            return xae_raise("u8 element out of range (expected 0..255)")
        else:
            return x

# Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise.
# local
def xae_t21_req_fx(v) -> int:
    if (numberp(v) and (not f64p(v)) and al_truthy(xae_fix61p(v))):
        return v
    else:
        return xae_raise("Runtime type error")

# Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying.
# local
def xae_b_vec_append(args):
    xae_arity2(args, "vec-append")
    a = head(args)
    b = head(tail(args))
    fa = xae_t21_vecx_fam(a)
    if (fa is None):
        return xae_raise("Runtime type error")
    else:
        fb = xae_t21_vecx_fam(b)
        if (not al_eq(fa, fb)):
            return xae_raise("Runtime type error")
        else:
            na = xae_t21_vecx_len(fa, a)
            nb = xae_t21_vecx_len(fa, b)
            if ((na + nb) > xae_t21_vecx_max(fa)):
                return xae_raise("Index out of bounds")
            else:
                return xae_t21_append_fam(fa, a, b, na, nb)

# Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying.
# local
def xae_b_vec_push(args):
    xae_arity2(args, "vec-push")
    v = head(args)
    fam = xae_t21_vecx_fam(v)
    if (fam is None):
        return xae_raise("Runtime type error")
    else:
        x = xae_t21_chk_elem(fam, head(tail(args)))
        n = xae_t21_vecx_len(fam, v)
        if ((n + 1) > xae_t21_vecx_max(fam)):
            return xae_raise("Index out of bounds")
        else:
            return xae_t21_push_fam(fam, v, n, x)

# Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying.
# local
def xae_b_vec_sub(args):
    xae_arity3(args, "vec-sub")
    v = head(args)
    fam = xae_t21_vecx_fam(v)
    if (fam is None):
        return xae_raise("Runtime type error")
    else:
        lo = xae_t21_req_fx(head(tail(args)))
        hi = xae_t21_req_fx(nth(2, args))
        n = xae_t21_vecx_len(fam, v)
        if ((lo < 0) or (hi < lo) or (hi > n)):
            return xae_raise("Index out of bounds")
        else:
            return xae_t21_sub_fam(fam, v, lo, al_wrap((hi - lo)))

# Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing.
# local
def xae_b_vec_take_drop(is_take: bool, bname: str, args):
    xae_arity2(args, bname)
    v = head(args)
    fam = xae_t21_vecx_fam(v)
    if (fam is None):
        return xae_raise("Runtime type error")
    else:
        k = xae_t21_req_fx(head(tail(args)))
        n = xae_t21_vecx_len(fam, v)
        if ((k < 0) or (k > n)):
            return xae_raise("Index out of bounds")
        else:
            return xae_t21_sub_fam(fam, v, (0 if al_truthy(is_take) else k), (k if al_truthy(is_take) else al_wrap((n - k))))

# Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len).
# local
def xae_b_vec_tail(args):
    v = xae_arity1(args, "vec-tail")
    fam = xae_t21_vecx_fam(v)
    if (fam is None):
        return xae_raise("Runtime type error")
    else:
        n = xae_t21_vecx_len(fam, v)
        if (n < 1):
            return xae_raise("Index out of bounds")
        else:
            return xae_t21_sub_fam(fam, v, 1, al_wrap((n - 1)))

# Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map.
def xae_t21_reg_builtins(m: XaeSymMap) -> XaeSymMap:
    return xae_reg_builtins(
        m,
        [
            sym("vec-append"),
            sym("vec-push"),
            sym("vec-sub"),
            sym("vec-take"),
            sym("vec-drop"),
            sym("vec-tail")
        ]
    )

# Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`.
def xae_t21_dispatch(bname, arg_vals, genv):
    __xar_case_k = bname
    if al_equal(__xar_case_k, sym("vec-append")):
        return xae_b_vec_append(arg_vals)
    elif al_equal(__xar_case_k, sym("vec-push")):
        return xae_b_vec_push(arg_vals)
    elif al_equal(__xar_case_k, sym("vec-sub")):
        return xae_b_vec_sub(arg_vals)
    elif al_equal(__xar_case_k, sym("vec-take")):
        return xae_b_vec_take_drop(True, "vec-take", arg_vals)
    elif al_equal(__xar_case_k, sym("vec-drop")):
        return xae_b_vec_take_drop(None, "vec-drop", arg_vals)
    else:
        return xae_b_vec_tail(arg_vals)

# Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`.
def xae_t21_vlin_p(x) -> bool:
    return (pairp(x) and al_equal(head(x), "lin"))

# Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`).
def xae_t21_f64_lit_p(x) -> bool:
    return (
        f64p(x) or
        (
            pairp(x) and
            (
                al_eq(head(x), sym("quote")) and
                (pairp(tail(x)) and (al_bool((tail(tail(x)) is None)) and f64p(head(tail(x)))))
            )
        )
    )

# Tests whether `x` is an integer literal (fixnum or BigInt, not float).
# local
def xae_t21_int_lit_p(x) -> bool:
    return (numberp(x) and al_bool((not f64p(x))))

# Checks whether integer `x` lies within the signed bound `[-lim, lim]`.
# local
def xae_t21_in_bound_p(x, lim: int) -> bool:
    return (
        (al_bool((x >= (0 - lim))) and al_bool((x <= lim)))
        if al_truthy(xae_t21_int_lit_p(x))
        else None
    )

# Compares two strings lexicographically by byte value, returning -1, 0, or 1.
# local
def xae_t21_str_cmp_loop(a: str, b: str, i: int, na: int, nb: int) -> int:
    if ((i >= na) and (i >= nb)):
        return 0
    elif (i >= na):
        return -1
    elif (i >= nb):
        return 1
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return -1
        elif (ca > cb):
            return 1
        else:
            return xae_t21_str_cmp_loop(a, b, al_wrap((i + 1)), na, nb)

# Lexicographic string comparator for sorting canonical linear length variables by lowercase name.
# local
def xae_t21_str_cmp(a: str, b: str) -> int:
    return xae_t21_str_cmp_loop(a, b, 0, al_len(a), al_len(b))

# Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`.
# local
def xae_t21_parts(x):
    if al_truthy(xae_t21_vlin_p(x)):
        return tail(x)
    elif al_truthy(xae_t21_int_lit_p(x)):
        return [x, None]
    elif stringp(x):
        return [0, [cons(x, 1)]]
    else:
        return None

# Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms.
# local
def xae_t21_insert(v: str, c: int, ts, acc):
    if al_num_eq(c, 0):
        return cons(True, append(reverse(acc), ts))
    elif (ts is None):
        return cons(True, reverse(cons(cons(v, c), acc)))
    else:
        e = head(ts)
        cmp = xae_t21_str_cmp(v, head(e))
        if (cmp < 0):
            return cons(True, append(reverse(cons(cons(v, c), acc)), ts))
        elif (cmp > 0):
            return xae_t21_insert(v, c, tail(ts), cons(e, acc))
        else:
            n = (c + tail(e))
            if (not al_truthy(xae_t21_in_bound_p(n, 1073741824))):
                return None
            elif al_num_eq(n, 0):
                return cons(True, append(reverse(acc), tail(ts)))
            else:
                return cons(True, append(reverse(cons(cons(v, n), acc)), tail(ts)))

# Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow.
# local
def xae_t21_insert_all(xs, ts):
    if (xs is None):
        return cons(True, ts)
    else:
        it = head(xs)
        c = tail(it)
        r = (
            xae_t21_insert(head(it), c, ts, None)
            if al_truthy(xae_t21_in_bound_p(c, 1073741824))
            else None
        )
        if (r is None):
            return None
        else:
            return xae_t21_insert_all(tail(xs), tail(r))

# Checks that every term coefficient in `ts` stays within `[-lim, lim]`.
# local
def xae_t21_coeffs_in_bound_p(ts, lim: int) -> bool:
    if (ts is None):
        return True
    elif al_truthy(xae_t21_in_bound_p(tail(head(ts)), lim)):
        return xae_t21_coeffs_in_bound_p(tail(ts), lim)
    else:
        return None

# Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible.
# local
def xae_t21_collapse(c, ts):
    if (ts is None):
        return c
    elif (al_num_eq(c, 0) and (tail(ts) is None) and al_num_eq(tail(head(ts)), 1)):
        return head(head(ts))
    else:
        return ["lin", c, ts]

# Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit.
# local
def xae_t21_scale_terms(ts, k, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        n = (k * tail(head(ts)))
        if al_truthy(xae_t21_in_bound_p(n, 1073741824)):
            return xae_t21_scale_terms(tail(ts), k, (acc if al_num_eq(n, 0) else cons(cons(head(head(ts)), n), acc)))
        else:
            return None

# Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap.
# local
def xae_t21_work_add(a, b):
    if (al_truthy(a) and al_truthy(b)):
        c = (head(a) + head(b))
        r = xae_t21_insert_all(head(tail(b)), head(tail(a)))
        if (al_truthy(r) and
            al_truthy(xae_t21_in_bound_p(c, 1073741824)) and
            (xae_proper_list_len_loop(tail(r), 0) <= 16)):
            return [c, tail(r)]
        else:
            return None
    else:
        return None

# Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit.
# local
def xae_t21_work_scale(a, k):
    if (al_truthy(a) and al_truthy(xae_t21_in_bound_p(k, 1073741824))):
        c = (head(a) * k)
        r = xae_t21_scale_terms(head(tail(a)), k, None)
        if (al_truthy(r) and al_truthy(xae_t21_in_bound_p(c, 1073741824))):
            return [c, tail(r)]
        else:
            return None
    else:
        return None

# Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576].
# local
def xae_t21_work_slot(w):
    if (al_truthy(w) and
        al_truthy(xae_t21_in_bound_p(head(w), 1048576)) and
        al_truthy(xae_t21_coeffs_in_bound_p(head(tail(w)), 1048576))):
        return xae_t21_collapse(head(w), head(tail(w)))
    else:
        return None

# Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets.
# local
def xae_t21_budget_error(expr):
    return xae_raise(("Type error: length " + xae_format_sexp(expr) + " exceeds the length budget"))

# Raises C1 when a declared length literal or folded constant is negative.
# local
def xae_t21_negative_error(n):
    return xae_raise(("Type error: length " + str(n) + " is negative"))

# Pushes operand nodes onto the bounded parser scan worklist with incremented depth.
# local
def xae_t21_push_nodes(xs, depth: int, acc):
    if (xs is None):
        return acc
    else:
        return xae_t21_push_nodes(tail(xs), depth, cons(cons(head(xs), depth), acc))

# Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names.
# local
def xae_t21_scan(pending, count: int, names, expr, signed: bool):
    if (pending is None):
        ks = map_keys(names)
        if (xae_proper_list_len_loop(ks, 0) > 8):
            return xae_t21_budget_error(expr)
        else:
            return ks
    elif ((count >= 32) or (tail(head(pending)) > 8)):
        return xae_t21_budget_error(expr)
    else:
        node = head(head(pending))
        depth = tail(head(pending))
        rem = tail(pending)
        nm = (string_downcase(str(node)) if al_truthy(xae_t12_len_sym_p(node)) else None)
        if al_truthy(xae_t21_f64_lit_p(node)):
            return xae_t21_budget_error(expr)
        elif (pairp(node) and al_truthy(xae_case_proper_p(node))):
            return xae_t21_scan(xae_t21_push_nodes(tail(node), al_wrap((depth + 1)), rem), al_wrap((count + 1)), names, expr, signed)
        elif (al_truthy(xae_t21_int_lit_p(node)) and (not al_truthy(signed)) and (node < 0)):
            return xae_t21_negative_error(node)
        else:
            return xae_t21_scan(rem, al_wrap((count + 1)), (names if (nm is None) else map_put(names, nm, True)), expr, signed)

# Reduces a variadic `+` sum of length subexpressions into a bounded work form.
# local
def xae_t21_parse_sum(xs, w, expr, signed: bool):
    if ((xs is None) or (w is None)):
        return w
    else:
        return xae_t21_parse_sum(tail(xs), xae_t21_work_add(w, xae_t21_parse_work(head(xs), expr, signed)), expr, signed)

# Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms.
# local
def xae_t21_parse_op(x, expr, signed: bool):
    op = (
        string_downcase(str(head(x)))
        if (symbolp(head(x)) and (not (head(x) is None)))
        else xae_format_sexp(head(x))
    )
    xs = tail(x)
    n = xae_proper_list_len_loop(xs, 0)
    if al_equal(op, "+"):
        if ((n >= 2) and (n <= 8)):
            return xae_t21_parse_sum(xs, [0, None], expr, signed)
        else:
            return xae_t21_budget_error(expr)
    elif al_equal(op, "-"):
        if al_num_eq(n, 2):
            return xae_t21_work_add(xae_t21_parse_work(head(xs), expr, signed), xae_t21_work_scale(xae_t21_parse_work(head(tail(xs)), expr, signed), -1))
        else:
            return xae_t21_budget_error(expr)
    elif al_equal(op, "*"):
        if (not al_num_eq(n, 2)):
            return xae_t21_budget_error(expr)
        elif al_truthy(xae_t21_in_bound_p(head(xs), 1048576)):
            return xae_t21_work_scale(xae_t21_parse_work(head(tail(xs)), expr, signed), head(xs))
        elif al_truthy(xae_t21_in_bound_p(head(tail(xs)), 1048576)):
            return xae_t21_work_scale(xae_t21_parse_work(head(xs), expr, signed), head(tail(xs)))
        elif (al_truthy(xae_t21_int_lit_p(head(xs))) or al_truthy(xae_t21_int_lit_p(head(tail(xs))))):
            return xae_t21_budget_error(expr)
        else:
            return xae_raise(("Type error: nonlinear length " + xae_format_sexp(x) + ": a length may multiply a variable only by a non-negative integer literal"))
    else:
        return xae_raise(("Type error: " + op + " is not a length operator; lengths use +, - and * by an integer literal"))

# Parses a length subexpression into a bounded work form `(c ts)`.
# local
def xae_t21_parse_work(x, expr, signed: bool):
    nm = (string_downcase(str(x)) if al_truthy(xae_t12_len_sym_p(x)) else None)
    if al_truthy(xae_t21_f64_lit_p(x)):
        return xae_t21_budget_error(expr)
    elif al_truthy(xae_t21_in_bound_p(x, 1048576)):
        return [x, None]
    elif al_truthy(xae_t21_int_lit_p(x)):
        return xae_t21_budget_error(expr)
    elif (not (nm is None)):
        return [0, [cons(nm, 1)]]
    elif (pairp(x) and al_truthy(xae_case_proper_p(x))):
        return xae_t21_parse_op(x, expr, signed)
    else:
        return xae_raise(("Type error: " + xae_format_sexp(x) + " is not a length operator; lengths use +, - and * by an integer literal"))

# Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8.
def xae_t21_parse_data(expr, signed: bool):
    names = xae_t21_scan([cons(expr, 1)], 0, {}, expr, signed)
    slot = xae_t21_work_slot(xae_t21_parse_work(expr, expr, signed))
    if (slot is None):
        return xae_t21_budget_error(expr)
    elif ((not al_truthy(signed)) and al_truthy(xae_t21_int_lit_p(slot)) and (slot < 0)):
        return xae_t21_negative_error(slot)
    else:
        return [slot, names]

# Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation.
def xae_t21_len_shape_p(x) -> bool:
    return (
        (
            (
                (
                    (
                        lambda op:
                            (al_equal(op, "+") or (al_equal(op, "-") or al_equal(op, "*")))
                    )(string_downcase(str(head(x))))
                    if (not (head(x) is None))
                    else None
                )
                if symbolp(head(x))
                else None
            )
            if al_truthy(xae_case_proper_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Chunks sums with more than eight terms into deterministic right-associated seven-term groups.
# local
def xae_t21_sum_tail(xs, n: int):
    if (xs is None):
        return None
    elif (al_num_eq(n, 0) and pairp(tail(xs))):
        return [cons(sym("+"), xae_t21_sum_tail(xs, 7))]
    else:
        return cons(head(xs), xae_t21_sum_tail(tail(xs), al_wrap((n - 1))))

# Formats a list of summands into an atomic expression or a bounded `+` S-expression.
# local
def xae_t21_sum_tree(xs):
    if (xs is None):
        return 0
    elif (tail(xs) is None):
        return head(xs)
    elif (xae_proper_list_len_loop(xs, 0) <= 8):
        return cons(sym("+"), xs)
    else:
        return cons(sym("+"), xae_t21_sum_tail(xs, 7))

# Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative).
# local
def xae_t21_print_terms(ts, sign: int, acc):
    if (ts is None):
        return reverse(acc)
    else:
        it = head(ts)
        c = tail(it)
        v = string_to_symbol(head(it))
        k = ((0 - c) if al_num_eq(sign, -1) else c)
        return xae_t21_print_terms(tail(ts), sign, (
            cons((v if al_num_eq(k, 1) else [sym("*"), k, v]), acc)
            if (al_num_eq(sign, 0) or (k > 0))
            else acc
        ))

# Formats a canonical length slot into grammar-valid user-facing text without negative literals.
def xae_t21_fmt_user(x) -> str:
    w = xae_t21_parts(x)
    c = head(w)
    ts = head(tail(w))
    ps = xae_t21_print_terms(ts, 1, ([c] if (c > 0) else None))
    ns = xae_t21_print_terms(ts, -1, ([(0 - c)] if (c < 0) else None))
    return xae_format_sexp(
        (
            xae_t21_sum_tree(ps)
            if (ns is None)
            else [sym("-"), xae_t21_sum_tree(ps), xae_t21_sum_tree(ns)]
        )
    )

# Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names.
def xae_t21_desc_suffix(lin) -> str:
    c = head(tail(lin))
    ts = nth(2, lin)
    xs = xae_t21_print_terms(ts, 0, (None if al_num_eq(c, 0) else [c]))
    return ("#L:" + xae_format_sexp(xae_t21_sum_tree(xs)))

# Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil.
def xae_t21_desc_parse(suf: str):
    if ((al_len(suf) >= 3) and al_truthy(string_eq_at(suf, 0, "#L:"))):
        return head(xae_t21_parse_data(head(parse_lisp(al_sub(suf, 3, al_len(suf)))), True))
    else:
        return None

# Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor.
def xae_t21_norm_vec_len(kind: str, expr) -> str:
    slot = head(xae_t21_parse_data(expr, None))
    if al_truthy(xae_t21_vlin_p(slot)):
        return (xae_t12_len_pfx(kind) + xae_t21_desc_suffix(slot))
    elif stringp(slot):
        return xae_t12_lenvar_pt(kind, string_to_symbol(slot))
    else:
        return (xae_t12_len_pfx(kind) + str(slot))

# Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`.
# local
def xae_t21_chk_names(ns, tpset, texpr):
    if (ns is None):
        return True
    elif al_truthy(xae_lr_tp_p(tpset, head(ns))):
        return xae_t21_chk_names(tail(ns), tpset, texpr)
    else:
        return xae_raise(("Type error: undeclared length variable " + head(ns) + " in " + xae_format_sexp(texpr)))

# Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`.
def xae_t21_chk_len_scope(x, tpset, texpr):
    if pairp(x):
        return xae_t21_chk_names(head(tail(xae_t21_parse_data(x, None))), tpset, texpr)
    else:
        return xae_t12_chk_lenvar_scope(x, tpset, texpr)

# Extracts the base vector family head from a length-indexed descriptor prefix, or nil.
# local
def xae_t21_pfx_kind(pt: str) -> str | None:
    if al_truthy(xae_str_pfx_p(pt, "vecn:")):
        return "vec"
    elif al_truthy(xae_str_pfx_p(pt, "f64vn:")):
        return "f64-vec"
    elif al_truthy(xae_str_pfx_p(pt, "i64vn:")):
        return "i64-vec"
    elif al_truthy(xae_str_pfx_p(pt, "f32vn:")):
        return "f32-vec"
    elif al_truthy(xae_str_pfx_p(pt, "i32vn:")):
        return "i32-vec"
    elif al_truthy(xae_str_pfx_p(pt, "u8vn:")):
        return "u8-vec"
    else:
        return None

# Extracts the suffix after the first colon in a length-indexed vector descriptor.
# local
def xae_t21_pt_suffix(pt: str) -> str:
    ci = string_find(pt, ":", 0)
    if (ci >= 0):
        return al_sub(pt, al_wrap((ci + 1)), al_len(pt))
    else:
        return ""

# Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.).
def xae_t21_vlin_pt_p(pt) -> bool:
    return (
        (
            (
                lambda suf:
                    (string_eq_at(suf, 0, "#L:") if (al_len(suf) >= 3) else None)
            )(xae_t21_pt_suffix(pt))
            if (not (xae_t21_pfx_kind(pt) is None))
            else None
        )
        if stringp(pt)
        else None
    )

# Returns the vector family head of a plain or optional compound-length descriptor, or nil.
def xae_t21_vlin_pt_kind(pt) -> str | None:
    if (not stringp(pt)):
        return None
    else:
        inner = (al_sub(pt, 4, al_len(pt)) if al_truthy(xae_str_pfx_p(pt, "opt:")) else pt)
        if al_truthy(xae_t21_vlin_pt_p(inner)):
            return xae_t21_pfx_kind(inner)
        else:
            return None

# Recovers the canonical compound length slot from a plain or optional descriptor, or nil.
def xae_t21_vlin_pt_lin(pt):
    if (not stringp(pt)):
        return None
    else:
        inner = (al_sub(pt, 4, al_len(pt)) if al_truthy(xae_str_pfx_p(pt, "opt:")) else pt)
        if al_truthy(xae_t21_vlin_pt_p(inner)):
            return xae_t21_desc_parse(xae_t21_pt_suffix(inner))
        else:
            return None

# Checks the runtime vector family kind for a compound-length descriptor.
def xae_t21_vlin_kind_ok_p(pt: str, v) -> bool:
    k = xae_t21_pfx_kind(pt)
    if al_equal(k, "vec"):
        return xae_plain_vec_p(v)
    elif al_equal(k, "f64-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(k, "i64-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(k, "f32-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(k, "i32-vec"):
        return al_bool(isinstance(v, list))
    elif al_equal(k, "u8-vec"):
        return al_bool(isinstance(v, list))
    else:
        return None

# Formats a compound-length descriptor into readable user-facing type text for diagnostics.
def xae_t21_vlin_pt_name(pt: str) -> str:
    k = xae_t21_pfx_kind(pt)
    lin = xae_t21_desc_parse(xae_t21_pt_suffix(pt))
    ls = xae_t21_fmt_user(lin)
    if (k is None):
        return pt
    elif al_equal(k, "vec"):
        return ("(vec _ " + ls + ")")
    else:
        return ("(" + k + " " + ls + ")")

# Rejects any compound length expression nested inside a record field type with exact C9 wording.
def xae_t21_chk_rec_field_no_lin(ft) -> bool:
    return xae_t21_chk_rec_field_loop([ft])

# Iterative worklist enforcing atomic-only vector lengths inside record fields.
# local
def xae_t21_chk_rec_field_loop(stk) -> bool:
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if ((not pairp(x)) or al_truthy(xae_t12_quote_type_p(x))):
            return xae_t21_chk_rec_field_loop(rem)
        elif (symbolp(head(x)) and (not (head(x) is None)) and al_truthy(xae_case_proper_p(x))):
            hs = xae_unbang_type_str(head(x))
            args = tail(x)
            n = xae_proper_list_len_loop(args, 0)
            if (al_equal(hs, "vec") and al_num_eq(n, 2) and pairp(head(tail(args)))):
                return xae_raise(("Type error: record field length " + xae_format_sexp(head(tail(args))) + " must be a length variable or a literal"))
            elif (al_truthy(xae_typed_vec_head_p(hs)) and al_num_eq(n, 1) and pairp(head(args))):
                return xae_raise(("Type error: record field length " + xae_format_sexp(head(args)) + " must be a length variable or a literal"))
            else:
                return xae_t21_chk_rec_field_loop(append(args, rem))
        else:
            return xae_t21_chk_rec_field_loop(cons(head(x), cons(tail(x), rem)))

# Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding.
def xae_t21_lenvar_to_sexp(pt: str):
    hd = xae_t12_lenvar_head(pt)
    vs = string_to_symbol(xae_t12_lenvar_var(pt))
    if al_equal(hd, "vec"):
        return [sym("vec"), sym("any"), vs]
    else:
        return [string_to_symbol(hd), vs]

# Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist.
def xae_t21_roles_push_len(l, rem):
    return xae_t21_roles_len_loop([l], rem)

# Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`.
# local
def xae_t21_roles_len_loop(stk, rem):
    if (stk is None):
        return rem
    else:
        x = head(stk)
        r = tail(stk)
        if (pairp(x) and al_truthy(xae_case_proper_p(x))):
            return xae_t21_roles_len_loop(append(tail(x), r), rem)
        elif al_truthy(xae_t12_len_sym_p(x)):
            return xae_t21_roles_len_loop(r, cons(cons(x, True), rem))
        else:
            return xae_t21_roles_len_loop(r, rem)

# Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`.
def xae_t21_maybe_len_expr_p(x) -> bool:
    if (symbolp(x) and (not (x is None))):
        return True
    elif (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        h = string_downcase(str(head(x)))
        return (
            al_equal(h, "+") or
            (
                al_equal(h, "-") or
                (
                    al_equal(h, "*") or
                    (
                        al_equal(h, "len") or
                        (
                            al_equal(h, "vec-len") or
                            (
                                al_equal(h, "f64-vec-len") or
                                (
                                    al_equal(h, "i64-vec-len") or
                                    (al_equal(h, "f32-vec-len") or (al_equal(h, "i32-vec-len") or al_equal(h, "u8-vec-len")))
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        return None

# True when every coefficient and the constant of a canonical linear slot are non-negative.
# local
def xae_t21_terms_nonneg_p(ts) -> bool:
    if (ts is None):
        return True
    elif (tail(head(ts)) > 0):
        return xae_t21_terms_nonneg_p(tail(ts))
    else:
        return None

# Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot.
def xae_t21_nonneg_syn_p(lin) -> bool:
    w = xae_t21_parts(lin)
    return (
        (xae_t21_terms_nonneg_p(head(tail(w))) if (head(w) >= 0) else None)
        if (not (w is None))
        else None
    )

# True when any parameter descriptor or the return descriptor carries a compound linear length.
def xae_t21_sig_has_lin_p(pts, rt) -> bool:
    return (True if (not (xae_t21_vlin_pt_lin(rt) is None)) else xae_t21_pts_has_lin_p(pts))

# Checks whether any descriptor in parameter list `pts` carries a compound linear length.
# local
def xae_t21_pts_has_lin_p(pts) -> bool:
    return (
        (True if (not (xae_t21_vlin_pt_lin(head(pts)) is None)) else xae_t21_pts_has_lin_p(tail(pts)))
        if pairp(pts)
        else None
    )

# Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor.
# local
def xae_t21_rec_field_occs(idx: int, fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        ksym = string_to_symbol(al_at(f, 0))
        optp = al_at(f, 1)
        ft = al_at(f, 2)
        vn = (None if al_truthy(optp) else ((
            lambda hs:
                (
                    lambda as_:
                        (
                            lambda n:
                                (string_downcase(str(head(tail(as_)))) if (al_equal(hs, "vec") and al_num_eq(n, 2) and al_truthy(xae_t12_len_sym_p(head(tail(as_))))) else (string_downcase(str(head(as_))) if (al_truthy(xae_typed_vec_head_p(hs)) and
                                    al_num_eq(n, 1) and
                                    al_truthy(xae_t12_len_sym_p(head(as_)))) else None))
                        )(xae_proper_list_len_loop(as_, 0))
                )(tail(ft))
        )(string_downcase(str(head(ft)))) if (pairp(ft) and
            symbolp(head(ft)) and
            (not (head(ft) is None)) and
            al_truthy(xae_case_proper_p(ft))) else None))
        return xae_t21_rec_field_occs(idx, tail(fields), (acc if (vn is None) else cons([idx, ksym, vn, None], acc)))

# Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor.
# local
def xae_t21_pt_occs(idx: int, pt):
    if (not stringp(pt)):
        return None
    else:
        optp = xae_str_pfx_p(pt, "opt:")
        inn = (al_sub(pt, 4, al_len(pt)) if al_truthy(optp) else pt)
        lin = xae_t21_vlin_pt_lin(pt)
        if (not (lin is None)):
            return [[idx, None, lin, optp]]
        elif al_truthy(xae_t12_lenvar_pt_p(inn)):
            return [[idx, None, xae_t12_lenvar_var(inn), optp]]
        elif ((not al_truthy(optp)) and al_truthy(xae_str_pfx_p(pt, "rec:"))):
            parsed = parse_lisp(al_sub(pt, 4, al_len(pt)))
            if (pairp(parsed) and al_truthy(xae_t15_record_form_p(head(parsed)))):
                return xae_t21_rec_field_occs(idx, al_at(xae_t15_parse_record(head(parsed)), 1), None)
            else:
                return None
        else:
            return None

# Collects all parameter length occurrences in source order across `pts`.
# local
def xae_t21_collect_occs(pts, idx: int, acc):
    if (pts is None):
        return acc
    else:
        return xae_t21_collect_occs(tail(pts), al_wrap((idx + 1)), append(acc, xae_t21_pt_occs(idx, head(pts))))

# True when variable name `v` appears in any occurrence in `occs` (atomic or compound).
# local
def xae_t21_mentioned_p(v: str, occs) -> bool:
    if (occs is None):
        return None
    else:
        slot = al_at(head(occs), 2)
        return (
            True
            if (stringp(slot) and al_equal(v, slot))
            else al_or(
                (al_bool((not (assoc(v, nth(2, slot)) is None))) if al_truthy(xae_t21_vlin_p(slot)) else None),
                lambda: xae_t21_mentioned_p(v, tail(occs))
            )
        )

# Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable.
# local
def xae_t21_anchor_atoms(occs, amap):
    if (occs is None):
        return amap
    else:
        o = head(occs)
        slot = al_at(o, 2)
        optp = al_at(o, 3)
        return xae_t21_anchor_atoms(tail(occs), (
            map_put(amap, slot, [sym("atom"), al_at(o, 0), al_at(o, 1)])
            if (stringp(slot) and (not al_truthy(optp)) and (not (slot in amap)))
            else amap
        ))

# Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable).
# local
def xae_t21_anchor_selves(occs, before, amap):
    if (occs is None):
        return amap
    else:
        o = head(occs)
        slot = al_at(o, 2)
        optp = al_at(o, 3)
        ts = (nth(2, slot) if al_truthy(xae_t21_vlin_p(slot)) else None)
        others = append(before, tail(occs))
        amap1 = (
            map_put(amap, head(head(ts)), [sym("self"), al_at(o, 0), head(tail(slot)), tail(head(ts))])
            if ((not al_truthy(optp)) and
                pairp(ts) and
                (tail(ts) is None) and
                (tail(head(ts)) > 0) and
                (not (head(head(ts)) in amap)) and
                (not al_truthy(xae_t21_mentioned_p(head(head(ts)), others))))
            else amap
        )
        return xae_t21_anchor_selves(tail(occs), cons(o, before), amap1)

# Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences.
# local
def xae_t21_anchor_map(occs):
    return xae_t21_anchor_selves(occs, None, xae_t21_anchor_atoms(occs, {}))

# Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise.
# local
def xae_t21_chk_terms_anchored(ts, lin, amap) -> bool:
    if (ts is None):
        return True
    else:
        v = head(head(ts))
        if (v in amap):
            return xae_t21_chk_terms_anchored(tail(ts), lin, amap)
        else:
            return xae_raise(("Type error: length parameter " + v + " in " + xae_t21_fmt_user(lin) + " has no guaranteed-present anchor; give some non-nullable parameter the length " + v))

# Verifies anchoring for every compound parameter occurrence in `occs`.
# local
def xae_t21_chk_occs_anchored(occs, amap) -> bool:
    if (occs is None):
        return True
    else:
        slot = al_at(head(occs), 2)
        if al_truthy(xae_t21_vlin_p(slot)):
            xae_t21_chk_terms_anchored(nth(2, slot), slot, amap)
        else:
            True
        return xae_t21_chk_occs_anchored(tail(occs), amap)

# Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3).
def xae_t21_chk_sig_anchors(pts, rt) -> bool:
    if (not al_truthy(xae_t21_sig_has_lin_p(pts, rt))):
        return True
    else:
        occs = xae_t21_collect_occs(pts, 0, None)
        amap = xae_t21_anchor_map(occs)
        rlin = xae_t21_vlin_pt_lin(rt)
        xae_t21_chk_occs_anchored(occs, amap)
        if (not (rlin is None)):
            return xae_t21_chk_terms_anchored(nth(2, rlin), rlin, amap)
        else:
            return True

# Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings.
# local
def xae_t21_eval_anchors_loop(ks, amap, vals, vmap):
    if (ks is None):
        return vmap
    else:
        v = head(ks)
        ent = amap.get(v)
        tag = al_at(ent, 0)
        idx = al_at(ent, 1)
        if al_eq(tag, sym("atom")):
            ksym = al_at(ent, 2)
            raw = nth(idx, vals)
            tgt = (raw if (ksym is None) else raw.get(ksym))
            l = xae_t12_val_len(tgt)
            if (l < 0):
                return xae_raise("Runtime type error")
            else:
                return xae_t21_eval_anchors_loop(tail(ks), amap, vals, map_put(vmap, v, l))
        else:
            c0 = al_at(ent, 2)
            k = al_at(ent, 3)
            l = xae_t12_val_len(nth(idx, vals))
            if ((l < 0) or (l < c0) or ((k > 1) and (not al_num_eq(((l - c0) % k), 0)))):
                return xae_raise("Runtime type error")
            else:
                return xae_t21_eval_anchors_loop(tail(ks), amap, vals, map_put(vmap, v, al_div((l - c0), k)))

# Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping.
# local
def xae_t21_eval_lin_terms(ts, vmap, acc):
    if (ts is None):
        return acc
    else:
        it = head(ts)
        av = vmap.get(head(it))
        return xae_t21_eval_lin_terms(tail(ts), vmap, (acc + (tail(it) * av)))

# Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic.
# local
def xae_t21_eval_lin(lin, vmap):
    return xae_t21_eval_lin_terms(nth(2, lin), vmap, head(tail(lin)))

# True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`.
# local
def xae_t21_is_self_occ_p(idx: int, lin, amap) -> bool:
    ts = nth(2, lin)
    if (pairp(ts) and (tail(ts) is None)):
        ent = amap.get(head(head(ts)))
        return (
            al_bool((not (ent is None))) and
            (al_eq(al_at(ent, 0), sym("self")) and al_bool(al_num_eq(al_at(ent, 1), idx)))
        )
    else:
        return None

# Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer.
# local
def xae_t21_chk_atomic_occs(occs, vals, vmap, seen):
    if (occs is None):
        return True
    else:
        o = head(occs)
        slot = al_at(o, 2)
        if (not stringp(slot)):
            return xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
        else:
            idx = al_at(o, 0)
            ksym = al_at(o, 1)
            optp = al_at(o, 3)
            raw = nth(idx, vals)
            if (al_truthy(optp) and (raw is None)):
                return xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
            else:
                tgt = (raw if (ksym is None) else raw.get(ksym))
                l = xae_t12_val_len(tgt)
                if (slot in vmap):
                    if al_num_eq(l, vmap.get(slot)):
                        return xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
                    else:
                        return xae_raise("Runtime type error")
                elif (slot in seen):
                    if al_num_eq(l, seen.get(slot)):
                        return xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
                    else:
                        return xae_raise("Runtime type error")
                else:
                    return xae_t21_chk_atomic_occs(tail(occs), vals, vmap, map_put(seen, slot, l))

# Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present.
# local
def xae_t21_chk_lin_occs(occs, vals, amap, vmap):
    if (occs is None):
        return True
    else:
        o = head(occs)
        slot = al_at(o, 2)
        if ((not al_truthy(xae_t21_vlin_p(slot))) or
            al_truthy(xae_t21_is_self_occ_p(al_at(o, 0), slot, amap))):
            return xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)
        else:
            raw = nth(al_at(o, 0), vals)
            optp = al_at(o, 3)
            exp = xae_t21_eval_lin(slot, vmap)
            if ((not al_truthy(xae_t21_nonneg_syn_p(slot))) and (exp < 0)):
                return xae_raise("Runtime type error")
            elif (al_truthy(optp) and (raw is None)):
                return xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)
            elif (not al_num_eq(xae_t12_val_len(raw), exp)):
                return xae_raise("Runtime type error")
            else:
                return xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)

# Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body.
def xae_t21_check_entry_guards(pts, rt, vals, cname: str):
    if (not al_truthy(xae_t21_sig_has_lin_p(pts, rt))):
        return xae_t12_check_lenvars(pts, vals, cname)
    else:
        occs = xae_t21_collect_occs(pts, 0, None)
        amap = xae_t21_anchor_map(occs)
        vmap = xae_t21_eval_anchors_loop(map_keys(amap), amap, vals, {})
        rlin = xae_t21_vlin_pt_lin(rt)
        xae_t21_chk_atomic_occs(occs, vals, vmap, {})
        xae_t21_chk_lin_occs(occs, vals, amap, vmap)
        if ((not (rlin is None)) and
            (not al_truthy(xae_t21_nonneg_syn_p(rlin))) and
            (xae_t21_eval_lin(rlin, vmap) < 0)):
            return xae_raise("Runtime type error")
        else:
            return True

# Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`.
def xae_t21_ret_pt_p(pt) -> bool:
    return (vecp(pt) and (al_bool(al_num_eq(al_len(pt), 4)) and al_eq(al_at(pt, 0), sym("xae-vlin-ret"))))

# Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor.
def xae_t21_ret_ok_p(pt: list[Any], v) -> bool:
    kind = al_at(pt, 1)
    exp = al_at(pt, 2)
    optp = al_at(pt, 3)
    if (al_truthy(optp) and (v is None)):
        return True
    else:
        k_ok = (xae_plain_vec_p(v) if al_equal(kind, "vec") else (al_bool(isinstance(v, list)) if al_equal(kind, "f64-vec") else (al_bool(isinstance(v, list)) if al_equal(kind, "i64-vec") else (al_bool(isinstance(v, list)) if al_equal(kind, "f32-vec") else (al_bool(isinstance(v, list)) if al_equal(kind, "i32-vec") else (al_bool(isinstance(v, list)) if al_equal(kind, "u8-vec") else None))))))
        return (al_bool(al_num_eq(xae_t12_val_len(v), exp)) if al_truthy(k_ok) else None)

# Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs.
def xae_t21_rt_lenvar(rt, pts, vals):
    if (not al_truthy(xae_t21_sig_has_lin_p(pts, rt))):
        return xae_t12_rt_lenvar(rt, pts, vals)
    else:
        occs = xae_t21_collect_occs(pts, 0, None)
        amap = xae_t21_anchor_map(occs)
        vmap = xae_t21_eval_anchors_loop(map_keys(amap), amap, vals, {})
        rlin = xae_t21_vlin_pt_lin(rt)
        if (not (rlin is None)):
            return [
                sym("xae-vlin-ret"),
                xae_t21_vlin_pt_kind(rt),
                xae_t21_eval_lin(rlin, vmap),
                xae_str_pfx_p(rt, "opt:")
            ]
        elif (stringp(rt) and
            al_truthy((
                lambda inn:
                    xae_t12_lenvar_pt_p(inn)
            )((al_sub(rt, 4, al_len(rt)) if al_truthy(xae_str_pfx_p(rt, "opt:")) else rt)))):
            optp = xae_str_pfx_p(rt, "opt:")
            inn = (al_sub(rt, 4, al_len(rt)) if al_truthy(optp) else rt)
            hd = xae_t12_lenvar_head(inn)
            v = xae_t12_lenvar_var(inn)
            if (v in vmap):
                return [sym("xae-vlin-ret"), hd, vmap.get(v), optp]
            else:
                return xae_t12_rt_lenvar(rt, pts, vals)
        else:
            return rt

