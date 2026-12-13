# [Alien pure view (python) | 179 fns, 0 structs | 12 effectful]
# effects: spawn=1
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits
def al_round_f32(x):
    import math, struct
    try:
        return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError:
        return math.copysign(math.inf, x)
def al_f64_fma(a, b, c):
    from math import fma  # Python 3.13+; no unfused fallback.
    return fma(a, b, c)
def al_f32_fma(a, b, c):
    import math, struct
    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)
    p = a * b  # The binary32 product is exact in binary64.
    if abs(p) < abs(c): p, c = c, p
    s = p + c
    if not math.isfinite(s): return s
    err = c - (s - p)  # FastTwoSum residual.
    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:
        s = math.nextafter(s, math.copysign(math.inf, err))
    return al_round_f32(s)

# Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard.
def xae_bmac_wrap_arg(expr, kind, bname):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("any")):
        return expr
    elif al_equal(__xar_case_k, sym("str")):
        return [sym("xae-expect-str"), expr, bname]
    elif al_equal(__xar_case_k, sym("int")):
        return [sym("xae-expect-int"), expr, bname]
    elif al_equal(__xar_case_k, sym("idx")):
        return [sym("xae-expect-idx"), expr, bname]
    elif al_equal(__xar_case_k, sym("cidx")):
        return [sym("xae-expect-cidx"), expr, bname]
    elif al_equal(__xar_case_k, sym("vec")):
        return [sym("xae-expect-vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("map")):
        return [sym("xae-expect-map"), expr, bname]
    elif al_equal(__xar_case_k, sym("pid")):
        return [sym("xae-expect-pid"), expr, bname]
    elif al_equal(__xar_case_k, sym("slice")):
        return [sym("xae-expect-slice"), expr, bname]
    elif al_equal(__xar_case_k, sym("f64")):
        return [sym("xae-expect-f64"), expr, bname]
    elif al_equal(__xar_case_k, sym("f64num")):
        return [sym("xae-expect-f64num"), expr, bname]
    elif al_equal(__xar_case_k, sym("f64num-f64")):
        return [sym("f64"), [sym("xae-expect-f64num"), expr, bname]]
    elif al_equal(__xar_case_k, sym("f64vec")):
        return [sym("xae-expect-f64vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("i64vec")):
        return [sym("xae-expect-i64vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("f32vec")):
        return [sym("xae-expect-f32vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("i32vec")):
        return [sym("xae-expect-i32vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("u8vec")):
        return [sym("xae-expect-u8vec"), expr, bname]
    elif al_equal(__xar_case_k, sym("i32")):
        return [sym("xae-expect-i32"), expr, bname]
    elif al_equal(__xar_case_k, sym("u8")):
        return [sym("xae-expect-u8"), expr, bname]
    elif al_equal(__xar_case_k, sym("pvec")):
        return [sym("xae-expect-pvec"), expr, bname]
    else:
        raise RuntimeError(("Unknown xae-def-b arg kind: " + str(kind)))

# Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation.
def xae_bmac_build(fname, bname, caps, op, kinds, asym, gsym):
    body = ([[sym("xae-arity0"), asym, bname], [op]] if (kinds is None) else ([[op, xae_bmac_wrap_arg([sym("xae-arity1"), asym, bname], head(kinds), bname)]] if (tail(kinds) is None) else ([
        [sym("xae-arity2"), asym, bname],
        [
            op,
            xae_bmac_wrap_arg([sym("car"), asym], head(kinds), bname),
            xae_bmac_wrap_arg([sym("cadr"), asym], head(tail(kinds)), bname)
        ]
    ] if (tail(tail(kinds)) is None) else ([
        [sym("xae-arity3"), asym, bname],
        [
            op,
            xae_bmac_wrap_arg([sym("car"), asym], head(kinds), bname),
            xae_bmac_wrap_arg([sym("cadr"), asym], head(tail(kinds)), bname),
            xae_bmac_wrap_arg([sym("nth"), 2, asym], nth(2, kinds), bname)
        ]
    ] if (tail(tail(tail(kinds))) is None) else raise_err(("Unsupported xae-def-b arity for " + bname))))))
    if (caps is None):
        return cons(sym("def"), cons(fname, cons([asym, gsym], body)))
    else:
        return cons(sym("def"), cons(fname, cons([asym, gsym], cons(caps, body))))

# Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks.
# macro
def xae_def_b(fname, bname, op, *kinds):
    return xae_bmac_build(fname, bname, None, op, kinds, sym("a#"), sym("g#"))

# Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result.
# local
def xae_fma_result(x: float) -> float:
    if al_num_eq(x, x):
        return x
    else:
        return bits_to_f64(9221120237041090560)

# Delegate to the native exact fallback or fused instruction, not a multiply and add.
# local
def xae_fma64(a: float, b: float, c: float) -> float:
    return xae_fma_result(al_f64_fma(a, b, c))

# Round inputs and result at binary32 precision through the public builtin.
# local
def xae_fma32(a: float, b: float, c: float) -> float:
    return xae_fma_result(al_f32_fma(a, b, c))

xae_def_b(xae_b_f64_fma, "f64-fma", xae_fma64, f64num_f64, f64num_f64, f64num_f64)

xae_def_b(xae_b_f32_fma, "f32-fma", xae_fma32, f64num_f64, f64num_f64, f64num_f64)

xae_def_b(xae_b_f64_floor, "f64-floor", f64_floor, f64num)

xae_def_b(xae_b_f64_ceil, "f64-ceil", f64_ceil, f64num)

xae_def_b(xae_b_f64_trunc, "f64-trunc", f64_trunc, f64num)

xae_def_b(xae_b_f16_widen, "f16-bits->f32", f16_bits_to_f32, int)

xae_def_b(xae_b_f16_narrow, "f32->f16-bits", f32_to_f16_bits, f64num_f64)

# Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive.
# macro
def xae_def_b_cap(fname, bname, caps, op, *kinds):
    return xae_bmac_build(fname, bname, caps, op, kinds, sym("a#"), sym("g#"))

# Resolves a signed index after the caller has checked the container and index types.
# local
def xae_checked_relative_index(idx: int, n: int, nonl_msg) -> int:
    resolved = ((idx + n) if (idx < 0) else idx)
    if ((resolved >= 0) and (resolved < n)):
        return resolved
    elif al_truthy(nonl_msg):
        return xae_raise_nonl(nonl_msg)
    else:
        return xae_raise("Index out of bounds")

# Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors.
# macro
def xae_def_b_ref(fname, bname, ckind, ikind, len_fn, ref_fn):
    asym = sym("a#")
    gsym = sym("g#")
    c_expr = xae_bmac_wrap_arg([sym("car"), asym], ckind, bname)
    i_expr = xae_bmac_wrap_arg([sym("cadr"), asym], ikind, bname)
    is_pvec = al_equal(bname, "pvec-ref")
    oob = ("pvec-ref: index out of bounds" if al_truthy(is_pvec) else None)
    return [sym("def"), fname, [asym, gsym], [sym("xae-arity2"), asym, bname], [sym("let*"), [[sym("v#"), c_expr], [sym("idx#"), i_expr], [sym("ridx#"), [sym("xae-checked-relative-index"), sym("idx#"), [len_fn, sym("v#")], oob]]], [ref_fn, sym("v#"), sym("ridx#")]]]

# Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
# compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
# macro
def xae_def_b_set(fname, bname, ckind, vkind, len_fn, set_fn):
    asym = sym("a#")
    gsym = sym("g#")
    is_pvec = al_equal(bname, "pvec-set")
    c_expr = xae_bmac_wrap_arg([sym("car"), asym], ckind, bname)
    i_expr = xae_bmac_wrap_arg([sym("cadr"), asym], (sym("idx") if al_truthy(is_pvec) else sym("cidx")), bname)
    v_expr = xae_bmac_wrap_arg([sym("nth"), 2, asym], vkind, bname)
    oob = ("pvec-set: index out of bounds" if al_truthy(is_pvec) else None)
    return [sym("def"), fname, [asym, gsym], [sym("xae-arity3"), asym, bname], [sym("let*"), [[sym("v#"), c_expr], [sym("idx#"), i_expr], [sym("ridx#"), [sym("xae-checked-relative-index"), sym("idx#"), [len_fn, sym("v#")], oob]]], [set_fn, sym("v#"), sym("ridx#"), v_expr]]]

# Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op.
# macro
def xae_def_b_veclen2(fname, bname, vkind, len_fn, op):
    asym = sym("a#")
    gsym = sym("g#")
    a_expr = xae_bmac_wrap_arg([sym("car"), asym], vkind, bname)
    b_expr = xae_bmac_wrap_arg([sym("cadr"), asym], vkind, bname)
    mm = (
        (bname + " length mismatch")
        if (al_equal(bname, "f32-vec-add") or al_equal(bname, "i32-vec-add"))
        else "Index out of bounds"
    )
    return [sym("def"), fname, [asym, gsym], [sym("xae-arity2"), asym, bname], [sym("let"), [[sym("x#"), a_expr], [sym("y#"), b_expr]], [sym("if"), [sym("not"), [sym("fx="), [len_fn, sym("x#")], [len_fn, sym("y#")]]], [sym("xae-raise"), mm], [op, sym("x#"), sym("y#")]]]]

# Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length.
# macro
def xae_def_b_bytes_at(fname, bname, width, op):
    return [sym("def"), fname, [sym("a#"), sym("g#")], [sym("xae-arity2"), sym("a#"), bname], [sym("let*"), [[sym("s#"), [sym("xae-expect-str"), [sym("car"), sym("a#")], bname]], [sym("off#"), [sym("cadr"), sym("a#")]], [sym("n#"), [sym("len"), sym("s#")]]], [sym("if"), [sym("or"), [sym("not"), [sym("and"), [sym("numberp"), sym("off#")], [sym("xae-fix61p"), sym("off#")]]], [sym("<"), sym("off#"), 0], [sym(">"), [sym("+"), sym("off#"), width], sym("n#")]], [sym("xae-raise"), "Index out of bounds"], [op, sym("s#"), sym("off#")]]]]

xae_def_b(xae_b_cons, "cons", cons, any, any)

# Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error).
def xae_safe_car(x, who):
    if (x is None):
        return None
    elif pairp(x):
        return head(x)
    else:
        return xae_raise("Expected pair")

# Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error).
def xae_safe_cdr(x, who):
    if (x is None):
        return None
    elif pairp(x):
        return tail(x)
    else:
        return xae_raise("Expected pair")

# Builtin handler for car with nil-tolerance and non-pair error parity.
def xae_b_car(args, genv):
    return xae_safe_car(xae_arity1(args, "car"), "car")

# Builtin handler for cdr with nil-tolerance and non-pair error parity.
def xae_b_cdr(args, genv):
    return xae_safe_cdr(xae_arity1(args, "cdr"), "cdr")

# Builtin handler for cadr composing nil-tolerant cdr then car.
def xae_b_cadr(args, genv):
    return xae_safe_car(xae_safe_cdr(xae_arity1(args, "cadr"), "cadr"), "cadr")

# Builtin handler for cddr composing two nil-tolerant cdr steps.
def xae_b_cddr(args, genv):
    return xae_safe_cdr(xae_safe_cdr(xae_arity1(args, "cddr"), "cddr"), "cddr")

# Builtin handler for caar composing two nil-tolerant car steps.
def xae_b_caar(args, genv):
    return xae_safe_car(xae_safe_car(xae_arity1(args, "caar"), "caar"), "caar")

# Builtin handler for cdar composing nil-tolerant car then cdr.
def xae_b_cdar(args, genv):
    return xae_safe_cdr(xae_safe_car(xae_arity1(args, "cdar"), "cdar"), "cdar")

# Builtin handler for list returning its evaluated argument list directly.
def xae_b_list(args, genv):
    return args

xae_def_b(xae_b_null, "null", null, any)

xae_def_b(xae_b_not, "not", not_, any)

xae_def_b(xae_b_pairp, "pairp", pairp, any)

xae_def_b(xae_b_symbolp, "symbolp", symbolp, any)

xae_def_b(xae_b_stringp, "stringp", stringp, any)

xae_def_b(xae_b_numberp, "numberp", numberp, any)

# Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
# range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
def xae_b_fixnump(args, genv):
    v = xae_arity1(args, "fixnump")
    return (
        ((True if al_truthy(xae_fix61p(v)) else None) if (not f64p(v)) else None)
        if numberp(v)
        else None
    )

# Builtin handler for functionp that excludes interpreted futures from matching as functions.
def xae_b_functionp(args, genv):
    v = xae_arity1(args, "functionp")
    return (al_bool((not al_truthy(xae_futurep(v)))) if al_truthy(functionp(v)) else None)

xae_def_b(xae_b_eq, "eq", eq, any, any)

# Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack.
def xae_push_eq_vec(a: list[Any], b: list[Any], i: int, nd: int, stk: list[Any]) -> list[Any]:
    if (i < 0):
        return stk
    else:
        return xae_push_eq_vec(a, b, al_wrap((i - 1)), nd, cons(cons(nd, cons(al_at(a, i), al_at(b, i))), stk))

# Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
# contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
def xae_map_find_eq_key_loop(m: dict[Any, Any], k, k_has_raw: bool, ks: list[Any]):
    if (ks is None):
        return None
    elif ((al_truthy(k_has_raw) or al_truthy(xae_val_has_raw_loop([head(ks)], xae_eqt_new()))) and
        al_truthy(xae_equal(head(ks), k))):
        return cons(True, head(ks))
    else:
        return xae_map_find_eq_key_loop(m, k, k_has_raw, tail(ks))

# Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct.
def xae_map_find_eq_key(m: dict[Any, Any], k, ks: list[Any]):
    if (ks is None):
        return None
    else:
        k_raw = xae_val_has_raw_loop([k], xae_eqt_new())
        if (al_truthy(k_raw) or al_truthy(xae_val_has_raw_loop(ks, xae_eqt_new()))):
            return xae_map_find_eq_key_loop(m, k, k_raw, ks)
        else:
            return None

# Tests whether any element of an f64-vec is IEEE NaN.
def xae_f64_vec_has_nan_p(v: list[float], i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((lambda x: al_bool((not al_num_eq(x, x))))(al_vec_ref(v, i))):
        return True
    else:
        return xae_f64_vec_has_nan_p(v, al_wrap((i + 1)), n)

# Tests whether any element of an f32-vec is IEEE NaN.
def xae_f32_vec_has_nan_p(v: list[float], i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((lambda x: al_bool((not al_num_eq(x, x))))(al_vec_ref(v, i))):
        return True
    else:
        return xae_f32_vec_has_nan_p(v, al_wrap((i + 1)), n)

# Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table).
# local
def xae_has_nan_loop(stk: list[Any], seen: dict[Any, Any]) -> bool:
    if (stk is None):
        return None
    else:
        item = head(stk)
        rem = tail(stk)
        if f64p(item):
            if (not al_num_eq(item, item)):
                return True
            else:
                return xae_has_nan_loop(rem, seen)
        elif al_truthy(xae_nan_map_p(item)):
            return True
        elif isinstance(item, list):
            if al_truthy(xae_f64_vec_has_nan_p(item, 0, al_len(item))):
                return True
            else:
                return xae_has_nan_loop(rem, seen)
        elif isinstance(item, list):
            if al_truthy(xae_f32_vec_has_nan_p(item, 0, al_len(item))):
                return True
            else:
                return xae_has_nan_loop(rem, seen)
        elif al_truthy(xae_raw_struct_p(item)):
            if al_truthy(xae_eqt_has(seen, item)):
                return xae_has_nan_loop(rem, seen)
            else:
                return xae_has_nan_loop(cons(xae_raw_struct_inner(item), rem), xae_eqt_add(seen, item))
        elif (pairp(item) or vecp(item)):
            if al_truthy(xae_eqt_has(seen, item)):
                return xae_has_nan_loop(rem, seen)
            else:
                ns = xae_eqt_add(seen, item)
                if pairp(item):
                    return xae_has_nan_loop(cons(head(item), cons(tail(item), rem)), ns)
                else:
                    return xae_has_nan_loop(xae_push_vec_work(item, al_wrap((al_len(item) - 1)), rem), ns)
        else:
            return xae_has_nan_loop(rem, seen)

# The root of the walk has no pending siblings. Peel unary spines without building an identity table;
# a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
# local
def xae_has_nan_p(v) -> bool:
    if ((v is None) or
        numberp(v) or
        symbolp(v) or
        stringp(v) or
        al_truthy(pidp(v)) or
        al_truthy(slicep(v)) or
        mapp(v) or
        isinstance(v, list) or
        isinstance(v, list) or
        isinstance(v, list) or
        al_truthy(functionp(v))):
        return None
    elif f64p(v):
        return al_bool((not al_num_eq(v, v)))
    elif (pairp(v) and (tail(v) is None)):
        return xae_has_nan_p(head(v))
    elif (vecp(v) and al_num_eq(al_len(v), 1)):
        return xae_has_nan_p(al_at(v, 0))
    elif (vecp(v) and al_num_eq(al_len(v), 2) and numberp(al_at(v, 1))):
        return xae_has_nan_p(al_at(v, 0))
    elif al_truthy(xae_nan_map_p(v)):
        return True
    else:
        return xae_has_nan_loop([v], xae_eqt_new())

# Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free).
def xae_host_map_vals_have_nan_p(m: dict[Any, Any], ks: list[Any]) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xae_has_nan_p(m.get(head(ks)))):
        return True
    else:
        return xae_host_map_vals_have_nan_p(m, tail(ks))

# Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss.
def xae_host_map_get_eq(m: dict[Any, Any], k, default, plain: bool):
    hit = al_map_get_or(m, k, xae_unbound_sentinel)
    if (not al_eq(hit, xae_unbound_sentinel)):
        return hit
    elif al_truthy(plain):
        return default
    elif al_truthy(xae_raw_struct_p(k)):
        h2 = al_map_get_or(m, xae_raw_struct_inner(k), xae_unbound_sentinel)
        if (not al_eq(h2, xae_unbound_sentinel)):
            return h2
        else:
            return default
    elif (vecp(k) or pairp(k) or mapp(k)):
        found = xae_map_find_eq_key(m, k, map_keys(m))
        if al_truthy(found):
            return m.get(tail(found))
        else:
            return default
    else:
        return default

# Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity.
def xae_map_get_eq(m, k, default, plain: bool):
    if al_truthy(xae_has_nan_p(k)):
        return default
    else:
        return xae_host_map_get_eq((xae_nan_map_base(m) if al_truthy(xae_nan_map_p(m)) else m), k, default, plain)

# Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs).
def xae_map_has_eq(m, k, plain: bool) -> bool:
    return al_bool((not al_eq(xae_map_get_eq(m, k, xae_unbound_sentinel, plain), xae_unbound_sentinel)))

# Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k.
def xae_host_map_put_eq(m: dict[Any, Any], k, v, plain: bool) -> dict[Any, Any]:
    if (al_truthy(plain) or (not (pairp(k) or vecp(k) or mapp(k)))):
        return map_put(m, k, v)
    elif (k in m):
        return map_put(m, k, v)
    elif al_truthy(xae_raw_struct_p(k)):
        iv = xae_raw_struct_inner(k)
        if (iv in m):
            return map_put(map_del(m, iv), k, v)
        else:
            return map_put(m, k, v)
    elif (vecp(k) or pairp(k) or mapp(k)):
        found = xae_map_find_eq_key(m, k, map_keys(m))
        if al_truthy(found):
            return map_put(map_del(m, tail(found)), k, v)
        else:
            return map_put(m, k, v)
    else:
        return map_put(m, k, v)

# Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value.
def xae_map_put_eq(m, k, v, plain: bool):
    if al_truthy(xae_has_nan_p(k)):
        if al_truthy(xae_nan_map_p(m)):
            return xae_make_nan_map(xae_nan_map_base(m), cons(cons(k, v), xae_nan_map_entries(m)))
        else:
            return xae_make_nan_map(m, [cons(k, v)])
    elif al_truthy(xae_nan_map_p(m)):
        nbase = xae_host_map_put_eq(xae_nan_map_base(m), k, v, plain)
        entries = xae_nan_map_entries(m)
        if ((not (entries is None)) or
            al_truthy(xae_has_nan_p(v)) or
            al_truthy(xae_host_map_vals_have_nan_p(nbase, map_keys(nbase)))):
            return xae_make_nan_map(nbase, entries)
        else:
            return nbase
    elif al_truthy(xae_has_nan_p(v)):
        return xae_make_nan_map(xae_host_map_put_eq(m, k, v, plain), None)
    else:
        return xae_host_map_put_eq(m, k, v, plain)

# Removes any key structurally equal to non-NaN key k from host map m.
def xae_host_map_del_eq(m: dict[Any, Any], k, plain: bool) -> dict[Any, Any]:
    if (al_truthy(plain) or (not (pairp(k) or vecp(k) or mapp(k)))):
        return map_del(m, k)
    elif (k in m):
        return map_del(m, k)
    elif al_truthy(xae_raw_struct_p(k)):
        iv = xae_raw_struct_inner(k)
        if (iv in m):
            return map_del(m, iv)
        else:
            return m
    elif (vecp(k) or pairp(k) or mapp(k)):
        found = xae_map_find_eq_key(m, k, map_keys(m))
        if al_truthy(found):
            return map_del(m, tail(found))
        else:
            return m
    else:
        return m

# Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain.
def xae_map_del_eq(m, k, plain: bool):
    if al_truthy(xae_has_nan_p(k)):
        return m
    elif al_truthy(xae_nan_map_p(m)):
        base = xae_nan_map_base(m)
        entries = xae_nan_map_entries(m)
        nbase = xae_host_map_del_eq(base, k, plain)
        if al_eq(nbase, base):
            return m
        elif ((not (entries is None)) or al_truthy(xae_host_map_vals_have_nan_p(nbase, map_keys(nbase)))):
            return xae_make_nan_map(nbase, entries)
        else:
            return nbase
    else:
        return xae_host_map_del_eq(m, k, plain)

# Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
# (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
def xae_equal_map_get(mb: dict[Any, Any], k, plain: bool):
    v = (
        al_map_get_or(mb, k, xae_unbound_sentinel)
        if al_truthy(plain)
        else xae_map_get_eq(mb, k, xae_unbound_sentinel, None)
    )
    if al_eq(v, xae_unbound_sentinel):
        return None
    else:
        return [v]

# Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
# settles every scalar-keyed entry before a compound key lookup that might raise.
def xae_equal_map_key_order(ks: list[Any], sc: list[Any], cp: list[Any]) -> list[Any]:
    if (ks is None):
        return append(reverse(sc), reverse(cp))
    elif (pairp(head(ks)) or vecp(head(ks)) or mapp(head(ks))):
        return xae_equal_map_key_order(tail(ks), sc, cons(head(ks), cp))
    else:
        return xae_equal_map_key_order(tail(ks), cons(head(ks), sc), cp)

# Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
# nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
# nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
def xae_equal_map_entries(ma: dict[Any, Any], mb: dict[Any, Any], ks: list[Any], nd: int, undec: bool, ok_self: list[Any], ok_cnt: int, plain: bool):
    if (ks is None):
        return ((sym("undec") if al_truthy(undec) else True), ok_self, ok_cnt)
    else:
        k = head(ks)
        hit = xae_equal_map_get(mb, k, plain)
        if (hit is None):
            return (None, ok_self, ok_cnt)
        else:
            r, ok2, cnt2 = xae_equal_loop([cons(nd, cons(ma.get(k), head(hit)))], ok_self, ok_cnt, True, plain)
            if (r is None):
                return (None, ok2, cnt2)
            elif al_eq(r, True):
                return xae_equal_map_entries(ma, mb, tail(ks), nd, undec, ok2, cnt2, plain)
            else:
                return xae_equal_map_entries(ma, mb, tail(ks), nd, True, ok2, cnt2, plain)

# Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error.
def xae_equal_depth_hit(probe: bool):
    if al_truthy(probe):
        return sym("undec")
    else:
        return xae_raise("Maximum recursion depth exceeded")

# Checks pointer identity membership (eq) in a list without triggering structural hashing or equality.
def xae_memq(x, xs: list[Any]) -> bool:
    if (xs is None):
        return None
    elif al_eq(x, head(xs)):
        return True
    else:
        return xae_memq(x, tail(xs))

# Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
# equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
# 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
# depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
def xae_equal_loop(stk: list[Any], ok_self: list[Any], ok_cnt: int, probe: bool, plain: bool):
    if (stk is None):
        return (True, ok_self, ok_cnt)
    else:
        ent = head(stk)
        rem = tail(stk)
        d = head(ent)
        p = tail(ent)
        a = head(p)
        b = tail(p)
        if (al_eq(a, b) and ((a is None) or symbolp(a) or stringp(a) or (numberp(a) and (not f64p(a))))):
            return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
        elif al_eq(a, b):
            if al_truthy(xae_memq(a, ok_self)):
                return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
            elif al_truthy(xae_has_nan_p(a)):
                return (None, ok_self, ok_cnt)
            elif (ok_cnt < 1024):
                return xae_equal_loop(rem, cons(a, ok_self), al_wrap((ok_cnt + 1)), probe, plain)
            else:
                return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
        elif (al_truthy(xae_nan_map_p(a)) or al_truthy(xae_nan_map_p(b))):
            if ((d >= 512) and
                al_truthy(xae_mapp(a)) and
                al_truthy(xae_mapp(b)) and
                al_num_eq(xae_map_len_val(a), xae_map_len_val(b))):
                return (xae_equal_depth_hit(probe), ok_self, ok_cnt)
            else:
                return (None, ok_self, ok_cnt)
        else:
            aa = (xae_raw_struct_inner(a) if al_truthy(xae_raw_struct_p(a)) else a)
            bb = (xae_raw_struct_inner(b) if al_truthy(xae_raw_struct_p(b)) else b)
            if (al_truthy(xae_raw_struct_p(a)) and
                al_truthy(xae_raw_struct_p(b)) and
                (not al_eq(xae_raw_struct_rkind(a), xae_raw_struct_rkind(b)))):
                return (None, ok_self, ok_cnt)
            elif (pairp(aa) and pairp(bb)):
                if (d >= 512):
                    return (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                else:
                    return xae_equal_loop(cons(cons(al_wrap((d + 1)), cons(head(aa), head(bb))), cons(cons(d, cons(tail(aa), tail(bb))), rem)), ok_self, ok_cnt, probe, plain)
            elif (vecp(aa) and vecp(bb)):
                if (not al_num_eq(al_len(aa), al_len(bb))):
                    return (None, ok_self, ok_cnt)
                elif al_num_eq(al_len(aa), 0):
                    return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
                elif (d >= 512):
                    return (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                else:
                    return xae_equal_loop(xae_push_eq_vec(aa, bb, al_wrap((al_len(aa) - 1)), al_wrap((d + 1)), rem), ok_self, ok_cnt, probe, plain)
            elif (mapp(aa) and mapp(bb)):
                if (not al_num_eq(al_len(aa), al_len(bb))):
                    return (None, ok_self, ok_cnt)
                elif al_num_eq(al_len(aa), 0):
                    return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
                elif (d >= 512):
                    return (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                else:
                    r, ok2, cnt2 = xae_equal_map_entries(aa, bb, xae_equal_map_key_order(map_keys(aa), None, None), al_wrap((d + 1)), None, ok_self, ok_cnt, plain)
                    if (r is None):
                        return (None, ok2, cnt2)
                    elif al_eq(r, True):
                        return xae_equal_loop(rem, ok2, cnt2, probe, plain)
                    else:
                        return (xae_equal_depth_hit(probe), ok2, cnt2)
            elif al_equal(aa, bb):
                return xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
            else:
                return (None, ok_self, ok_cnt)

# Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values.
# local
def xae_equal_mode(a, b, plain: bool) -> bool:
    if (pairp(a) or vecp(a) or mapp(a) or pairp(b) or vecp(b) or mapp(b)):
        r, _ok, _cnt = xae_equal_loop([cons(0, cons(a, b))], None, 0, None, plain)
        return al_eq(r, True)
    else:
        return al_equal(a, b)

# Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
# order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
# program provenance is available.
def xae_equal(a, b) -> bool:
    return xae_equal_mode(a, b, None)

# Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality.
def xae_b_equal(args, genv):
    xae_arity2(args, "equal")
    return xae_equal_mode(head(args), head(tail(args)), xae_genv_plain_maps_p(genv))

# Validates that all non-final arguments to append are proper lists.
def xae_append_check_prefix(xs):
    if (tail(xs) is None):
        return True
    else:
        xae_check_proper_list(head(xs), "append")
        return xae_append_check_prefix(tail(xs))

# Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity.
def xae_append_chk_long_rev(rxs):
    if (rxs is None):
        return True
    else:
        a = head(rxs)
        if ((a is None) or pairp(a)):
            return xae_append_chk_long_rev(tail(rxs))
        else:
            return xae_raise(("append expects lists, got " + xae_type_name(a)))

# Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above.
def xae_b_append(args, genv):
    if (args is None):
        return None
    elif al_truthy(xae_len_gt_p(args, 1030)):
        xae_append_chk_long_rev(tail(reverse(args)))
        return append(*args)
    else:
        return append(*args)

xae_def_b(xae_b_reverse, "reverse", reverse, any)

# Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
# nan-map isolation for AOT length parity.
def xae_length_val(v) -> int:
    if al_truthy(xae_nan_map_p(v)):
        return 0
    elif al_truthy(xae_raw_struct_p(v)):
        return al_len(xae_raw_struct_inner(v))
    else:
        return al_len(v)

xae_def_b(xae_b_length, "length", xae_length_val, any)

# Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions.
def xae_nth_walk(idx, cur):
    if ((idx <= 0) or (not pairp(cur))):
        if (al_num_eq(idx, 0) and pairp(cur)):
            return head(cur)
        else:
            return None
    else:
        return xae_nth_walk((idx - 1), tail(cur))

# Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices.
def xae_b_nth(args, genv):
    xae_arity2(args, "nth")
    idx = xae_expect_idx(head(args), "nth")
    lst = head(tail(args))
    if (idx < 0):
        return None
    else:
        return xae_nth_walk(idx, lst)

# Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
# Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
def xae_b_elt(args, genv):
    xae_arity2(args, "elt")
    seq = head(args)
    idx = xae_expect_idx(head(tail(args)), "elt")
    if al_truthy(xae_plain_vec_p(seq)):
        return xae_b_vec_ref(args, genv)
    elif stringp(seq):
        n = al_len(seq)
        ridx = ((idx + n) if (idx < 0) else idx)
        if ((ridx < 0) or (ridx >= n)):
            return xae_raise("Index out of bounds")
        else:
            return string_ref(seq, ridx)
    else:
        if (idx < 0):
            return None
        else:
            return xae_nth_walk(idx, seq)

# Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity.
def xae_assoc_loop(k, xs):
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and al_truthy(xae_equal(caar(xs), k))):
        return head(xs)
    else:
        return xae_assoc_loop(k, tail(xs))

# Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails.
def xae_member_loop(k, xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_equal(head(xs), k)):
        return xs
    else:
        return xae_member_loop(k, tail(xs))

xae_def_b(xae_b_assoc, "assoc", xae_assoc_loop, any, any)

xae_def_b(xae_b_member, "member", xae_member_loop, any, any)

# Validates that a value is an f64 float, raising a descriptive type error otherwise.
def xae_expect_f64(v, name):
    if f64p(v):
        return v
    else:
        return xae_raise(("expected an f64 value, got " + xae_type_name(v)))

# Accumulates variadic integer addition while type-checking each operand.
def xae_add_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_add_loop(tail(xs), (acc + xae_expect_int(head(xs), "+")))

# Accumulates variadic f64 addition after binary float dispatch.
def xae_f64_add_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_f64_add_loop(tail(xs), (acc + xae_expect_f64(head(xs), "+")))

# Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition.
def xae_b_add(args, genv):
    if (args is None):
        return 0
    elif (tail(args) is None):
        return xae_expect_int(head(args), "+")
    elif (f64p(head(args)) and f64p(head(tail(args)))):
        return xae_f64_add_loop(tail(tail(args)), (head(args) + head(tail(args))))
    else:
        return xae_add_loop(args, 0)

# Accumulates variadic integer subtraction while type-checking each operand.
def xae_sub_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_sub_loop(tail(xs), (acc - xae_expect_int(head(xs), "-")))

# Accumulates variadic f64 subtraction after binary float dispatch.
def xae_f64_sub_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_f64_sub_loop(tail(xs), (acc - xae_expect_f64(head(xs), "-")))

# Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction.
def xae_b_sub(args, genv):
    if (args is None):
        return xae_raise("Arity mismatch")
    else:
        a0 = head(args)
        if (tail(args) is None):
            return (0 - xae_expect_int(a0, "-"))
        elif (f64p(a0) and f64p(head(tail(args)))):
            return xae_f64_sub_loop(tail(tail(args)), (a0 - head(tail(args))))
        else:
            return xae_sub_loop(tail(args), xae_expect_int(a0, "-"))

# Accumulates variadic integer multiplication while type-checking each operand.
def xae_mul_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_mul_loop(tail(xs), (acc * xae_expect_int(head(xs), "*")))

# Accumulates variadic f64 multiplication after binary float dispatch.
def xae_f64_mul_loop(xs, acc):
    if (xs is None):
        return acc
    else:
        return xae_f64_mul_loop(tail(xs), (acc * xae_expect_f64(head(xs), "*")))

# Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products.
def xae_b_mul(args, genv):
    if (args is None):
        return 1
    elif (tail(args) is None):
        return xae_expect_int(head(args), "*")
    elif (f64p(head(args)) and f64p(head(tail(args)))):
        return xae_f64_mul_loop(tail(tail(args)), (head(args) * head(tail(args))))
    else:
        return xae_mul_loop(args, 1)

# Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error.
def xae_b_div(args, genv):
    xae_arity2(args, "/")
    if (f64p(head(args)) and f64p(head(tail(args)))):
        return al_div(float(head(args)), float(head(tail(args))))
    else:
        a = xae_expect_int(head(args), "/")
        b = xae_expect_int(head(tail(args)), "/")
        if al_num_eq(b, 0):
            return xae_raise("Division by zero")
        else:
            return al_div(a, b)

# Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor.
def xae_b_mod(args, genv):
    xae_arity2(args, "mod")
    a = xae_expect_int(head(args), "mod")
    b = xae_expect_int(head(tail(args)), "mod")
    if al_num_eq(b, 0):
        return xae_raise("Division by zero")
    else:
        return (a % b)

# Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise.
# macro
def xae_def_b_num_cmp(fname, bname, int_op, f64_op):
    return [sym("def"), fname, [sym("args#"), sym("genv#")], [sym("xae-arity2"), sym("args#"), bname], [sym("let"), [[sym("a#"), [sym("car"), sym("args#")]], [sym("b#"), [sym("cadr"), sym("args#")]]], [sym("if"), [sym("and"), [sym("f64p"), sym("a#")], [sym("f64p"), sym("b#")]], [f64_op, sym("a#"), sym("b#")], [int_op, [sym("xae-expect-int"), sym("a#"), bname], [sym("xae-expect-int"), sym("b#"), bname]]]]]

xae_def_b_num_cmp(xae_b_lt, "<", _lt_, f64_lt_)

xae_def_b_num_cmp(xae_b_gt, ">", _gt_, f64_gt_)

xae_def_b(xae_b_le, "<=", _lt__eq_, int, int)

xae_def_b(xae_b_ge, ">=", _gt__eq_, int, int)

xae_def_b_num_cmp(xae_b_num_eq, "=", _eq_, f64_eq_)

xae_def_b(xae_b_string_length, "string-length", len, str)

xae_def_b_ref(xae_b_string_ref, "string-ref", str, idx, len, string_ref)

xae_def_b(xae_b_substring, "substring", sub, str, idx, idx)

# Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat.
def xae_b_string_append(args, genv):
    if al_truthy(xae_len_gt_p(args, 1030)):
        xae_check_str_list_long(args)
    else:
        xae_check_str_list(args, "string-append")
    return bytes_concat(args)

xae_def_b(xae_b_sha256, "sha256", sha256, str)

xae_def_b(xae_b_hmac_sha256, "hmac-sha256", hmac_sha256, str, str)

# Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks.
def xae_b_bytes_sha256_slice(args, genv):
    if (not al_num_eq(al_len(args), 4)):
        xae_raise("bytes-sha256-slice expects 4 arguments")
    hdr = nth(0, args)
    data = nth(1, args)
    off = nth(2, args)
    slen = nth(3, args)
    if (not (stringp(hdr) and stringp(data))):
        xae_raise("Runtime type error: bytes-sha256-slice expects str")
    if (not (al_truthy(fixnump(off)) and al_truthy(fixnump(slen)))):
        xae_raise("Runtime type error: bytes-sha256-slice expects i64")
    return bytes_sha256_slice(hdr, data, off, slen)

xae_def_b(xae_b_string_downcase, "string-downcase", string_downcase, str)

xae_def_b(xae_b_char_code, "char-code", char_code, str)

xae_def_b(xae_b_string_to_symbol, "string-to-symbol", sym, str)

# Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error.
def xae_b_symbol_to_string(args, genv):
    x = xae_arity1(args, "symbol-to-string")
    if (x is None):
        return "nil"
    elif symbolp(x):
        return str(x)
    else:
        return xae_raise("Runtime type error")

xae_def_b(xae_b_string_to_number, "string-to-number", int, str)

xae_def_b(xae_b_number_to_string, "number-to-string", str, int)

xae_def_b_ref(xae_b_char_code_at, "char-code-at", str, idx, len, at)

# Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping.
def xae_b_string_eq_at(args, genv):
    xae_arity3(args, "string-eq-at")
    s = xae_expect_str(head(args), "string-eq-at")
    pat = xae_expect_str(nth(2, args), "string-eq-at")
    off = xae_expect_int(head(tail(args)), "string-eq-at")
    if ((off < 0) or (not al_truthy(xae_fix61p(off)))):
        return None
    else:
        return string_eq_at(s, off, pat)

# Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0.
def xae_b_string_find(args, genv):
    xae_arity3(args, "string-find")
    s = xae_expect_str(head(args), "string-find")
    pat = xae_expect_str(head(tail(args)), "string-find")
    st = xae_expect_idx(nth(2, args), "string-find")
    rst = (0 if (st < 0) else st)
    return string_find(s, pat, rst)

# Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors.
def xae_check_join_list(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        if stringp(head(xs)):
            return xae_check_join_list(tail(xs))
        else:
            return xae_raise("Expected string")
    else:
        return xae_raise("Expected pair")

# Builtin handler for string-join checking separator and string-list types before delegating natively.
def xae_b_string_join(args, genv):
    xae_arity2(args, "string-join")
    xs = head(args)
    sep = head(tail(args))
    if (not stringp(sep)):
        return xae_raise("Expected string")
    else:
        xae_check_join_list(xs)
        return string_join(xs, sep)

xae_def_b(xae_b_strbuf_new, "strbuf-new", strbuf_new, any)

xae_def_b(xae_b_strbufp, "strbufp", strbufp, any)

xae_def_b(xae_b_strbuf_len, "strbuf-len", strbuf_len, any)

xae_def_b(xae_b_strbuf_push_byte, "strbuf-push-byte!", strbuf_push_byte_bang, any, any)

xae_def_b(xae_b_strbuf_push_str, "strbuf-push-str!", strbuf_push_str_bang, any, any)

xae_def_b(xae_b_strbuf_push_i64, "strbuf-push-i64!", strbuf_push_i64_bang, any, any)

xae_def_b(xae_b_strbuf_to_str, "strbuf-to-str", strbuf_to_str, any)

xae_def_b(xae_b_strbuf_clear, "strbuf-clear!", strbuf_clear_bang, any)

xae_def_b(xae_b_strbuf_push_backref, "strbuf-push-backref!", strbuf_push_backref_bang, any, any, any)

# Delegate span validation and copy-on-write to the native shared append.
# local
def xae_b_strbuf_push_slice(args: list[Any], genv: Any) -> Strbuf:
    xae_arity4(args, "strbuf-push-slice!")
    return strbuf_push_slice_bang(head(args), head(tail(args)), nth(2, args), nth(3, args))

# Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_funcall(args, genv):
    if (args is None):
        return xae_raise_arity_min("funcall", 1, 0)
    else:
        return xae_apply_tail(head(args), tail(args), genv)

# Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_apply(args, genv):
    if ((args is None) or (tail(args) is None)):
        return xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(args, 0))
    else:
        return xae_apply_tail(head(args), xae_flatten_apply_args(head(args), tail(args), None, 0), genv)

# Builtin handler for read-file verifying file existence via sys-stat before reading bytes.
# !caps: !fs-ro
def xae_b_read_file(args, genv):
    p = xae_expect_str(xae_arity1(args, "read-file"), "read-file")
    if (sys_stat(p) is None):
        return xae_raise(("read-file failed: " + p))
    else:
        return read_file(p)

xae_def_b_cap(xae_b_write_file, "write-file", _bangfs, write_file, str, str)

xae_def_b_cap(xae_b_write_stdout, "write-stdout", _bangio, write_stdout, str)

xae_def_b_cap(xae_b_append_file, "append-file", _bangfs, append_file, str, str)

xae_def_b_cap(xae_b_read_line, "read-line", _bangio, read_line)

xae_def_b_cap(xae_b_cli_args, "cli-args", _bangio, cli_args)

xae_def_b(xae_b_format_sexp, "format-sexp", xae_format_sexp, any)

xae_def_b(xae_b_format_program, "format-program", xae_format_program, any)

# Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity.
def xae_b_parse_lisp(args, genv):
    src = xae_expect_str(xae_arity1(args, "parse-lisp"), "parse-lisp")
    res = catch_return(lambda: cons(xae_ok_sentinel, xae_parse_lisp(src)))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return tail(res)
    else:
        return xae_raise_nonl(xae_err_text(tail(res)))

# Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try.
def xae_b_try_parse_lisp(args, genv):
    src = xae_expect_str(xae_arity1(args, "try-parse-lisp"), "try-parse-lisp")
    res = catch_return(lambda: cons(xae_ok_sentinel, xae_parse_lisp(src)))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return [sym("ok"), tail(res)]
    else:
        return [sym("err"), xae_err_text(tail(res))]

# Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it).
def xae_b_xa_std_parse_lisp_try(args, genv):
    return xae_b_try_parse_lisp(args, genv)

# Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value.
def xae_fmt_print_items(args, acc, last):
    if (args is None):
        return cons(string_join(reverse(acc), " "), last)
    else:
        x = head(args)
        s = (x if stringp(x) else xae_format_sexp(x))
        return xae_fmt_print_items(tail(args), cons(s, acc), x)

# Builtin handler for print writing space-separated formatted args to stdout and returning the last value.
# !caps: !io
def xae_b_print(args, genv):
    res = xae_fmt_print_items(args, None, None)
    print(head(res))
    return tail(res)

# Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value.
# !caps: !io
def xae_b_print_err(args, genv):
    res = xae_fmt_print_items(args, None, None)
    print_err(head(res))
    return tail(res)

# Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
# argument joined by spaces (strings verbatim), or "error" when called with no arguments.
def xae_b_error(args, genv):
    if (args is None):
        return xae_raise_nonl("error")
    else:
        res = xae_fmt_print_items(args, None, None)
        return xae_raise_nonl(head(res))

# Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments.
def xae_b_vec(args, genv):
    return vec(*args)

# Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper.
def xae_vec_len_val(v: list[Any]) -> int:
    return al_len(xae_vec_unwrap(v))

# Reads slot idx from a plain boxed vec or genuine raw-struct wrapper.
def xae_vec_ref_val(v: list[Any], idx: int):
    return al_at(xae_vec_unwrap(v), idx)

xae_def_b_ref(xae_b_vec_ref, "vec-ref", vec, cidx, xae_vec_len_val, xae_vec_ref_val)

# Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise.
def xae_b_vec_set(args, genv):
    xae_arity3(args, "vec-set")
    v = xae_expect_vec(head(args), "vec-set")
    idx = xae_expect_cidx(head(tail(args)), "vec-set")
    val = nth(2, args)
    is_raw = xae_raw_struct_p(v)
    iv = (xae_raw_struct_inner(v) if al_truthy(is_raw) else v)
    ridx = xae_checked_relative_index(idx, al_len(iv), None)
    nv = map_put(iv, ridx, val)
    if al_truthy(is_raw):
        rk = xae_raw_struct_rkind(v)
        if ((ridx > 0) and
            ((al_eq(rk, sym("raw-i64")) and al_truthy(xae_fix64p(val))) or
                (al_eq(rk, sym("raw-f64")) and f64p(val)))):
            return xae_make_raw_struct(rk, nv)
        else:
            return nv
    else:
        return nv

xae_def_b(xae_b_vec_len, "vec-len", xae_vec_len_val, vec)

xae_def_b(xae_b_vecp, "vecp", xae_vecp, any)

xae_def_b(xae_b_make_map, "make-map", map)

# Shares the certified HAMT lookup between direct and first-class calls.
# Uncertified programs can receive opaque raw keys even without a local raw type declaration.
# local
def xae_map_get_mode(m, k, genv: list[Any]):
    checked = xae_expect_map(m, "map-get")
    plain = xae_genv_plain_maps_p(genv)
    if (al_truthy(plain) and (not al_truthy(xae_nan_map_p(checked)))):
        return al_map_get_or(checked, k, None)
    else:
        return xae_map_get_eq(checked, k, None, plain)

# Validates map-get arity before routing to the shared mode-aware key lookup.
def xae_b_map_get(args, genv):
    xae_arity2(args, "map-get")
    return xae_map_get_mode(head(args), head(tail(args)), genv)

# Preserves special key representation while allowing certified plain maps to use native HAMT updates.
# local
def xae_b_map_put(args, genv: list[Any]):
    xae_arity3(args, "map-put")
    return xae_map_put_eq(xae_expect_map(head(args), "map-put"), head(tail(args)), nth(2, args), xae_genv_plain_maps_p(genv))

# Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable.
# local
def xae_b_map_del(args, genv: list[Any]):
    xae_arity2(args, "map-del")
    return xae_map_del_eq(xae_expect_map(head(args), "map-del"), head(tail(args)), xae_genv_plain_maps_p(genv))

# Distinguishes a stored nil from a missing key in either map representation.
# local
def xae_b_map_has(args, genv: list[Any]) -> bool:
    xae_arity2(args, "map-has")
    return xae_map_has_eq(xae_expect_map(head(args), "map-has"), head(tail(args)), xae_genv_plain_maps_p(genv))

xae_def_b(xae_b_map_len, "map-len", xae_map_len_val, map)

# Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table).
def xae_val_has_raw_loop(stk: list[Any], seen: dict[Any, Any]) -> bool:
    if (stk is None):
        return None
    else:
        item = head(stk)
        rem = tail(stk)
        if al_truthy(xae_raw_struct_p(item)):
            return True
        elif (pairp(item) or vecp(item) or mapp(item)):
            if al_truthy(xae_eqt_has(seen, item)):
                return xae_val_has_raw_loop(rem, seen)
            else:
                ns = xae_eqt_add(seen, item)
                if al_truthy(xae_nan_map_p(item)):
                    base = xae_nan_map_base(item)
                    s1 = xae_push_entries_work(xae_nan_map_entries(item), rem)
                    s2 = xae_push_map_work(base, map_keys(base), s1)
                    return xae_val_has_raw_loop(s2, ns)
                elif pairp(item):
                    return xae_val_has_raw_loop(cons(head(item), cons(tail(item), rem)), ns)
                elif vecp(item):
                    return xae_val_has_raw_loop(xae_push_vec_work(item, al_wrap((al_len(item) - 1)), rem), ns)
                else:
                    return xae_val_has_raw_loop(xae_push_map_work(item, map_keys(item), rem), ns)
        else:
            return xae_val_has_raw_loop(rem, seen)

# Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe).
def xae_unwrap_raw_vec(v: list[Any], i: int, n: int, acc: list[Any], memo: dict[Any, Any]):
    if (i >= n):
        return (vec(*reverse(acc)), memo)
    else:
        ue, m1 = xae_unwrap_raw_go(al_at(v, i), memo)
        return xae_unwrap_raw_vec(v, al_wrap((i + 1)), n, cons(ue, acc), m1)

# Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe).
def xae_unwrap_raw_map(m: dict[Any, Any], ks: list[Any], acc: dict[Any, Any], memo: dict[Any, Any]):
    if (ks is None):
        return (acc, memo)
    else:
        k = head(ks)
        uk, m1 = xae_unwrap_raw_go(k, memo)
        uv, m2 = xae_unwrap_raw_go(m.get(k), m1)
        return xae_unwrap_raw_map(m, tail(ks), map_put(acc, uk, uv), m2)

# Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting.
def xae_unwrap_raw_entries(entries: list[Any], acc: dict[Any, Any], memo: dict[Any, Any]):
    if (entries is None):
        return (acc, memo)
    else:
        e = head(entries)
        uk, m1 = xae_unwrap_raw_go(head(e), memo)
        uv, m2 = xae_unwrap_raw_go(tail(e), m1)
        return xae_unwrap_raw_entries(tail(entries), map_put(acc, uk, uv), m2)

# Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
# memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
def xae_unwrap_raw_go(v, memo: dict[Any, Any]):
    if (not (pairp(v) or vecp(v) or mapp(v))):
        return (v, memo)
    else:
        hit = xae_eqt_get(memo, v)
        if (not (hit is None)):
            return (tail(hit), memo)
        else:
            res, m1 = (xae_unwrap_raw_go(xae_raw_struct_inner(v), memo) if al_truthy(xae_raw_struct_p(v)) else ((
    lambda base:
        (
            lambda ub, m0:
                xae_unwrap_raw_entries(xae_nan_map_entries(v), ub, m0)
        )(*(xae_unwrap_raw_map(base, map_keys(base), {}, memo)))
)(xae_nan_map_base(v)) if al_truthy(xae_nan_map_p(v)) else ((
    lambda ua, m0:
        (
            lambda ud, ma:
                ((v if (al_eq(ua, head(v)) and al_eq(ud, tail(v))) else cons(ua, ud)), ma)
        )(*(xae_unwrap_raw_go(tail(v), m0)))
)(*(xae_unwrap_raw_go(head(v), memo))) if pairp(v) else (xae_unwrap_raw_vec(v, 0, al_len(v), None, memo) if vecp(v) else xae_unwrap_raw_map(v, map_keys(v), {}, memo)))))
            return (res, xae_eqt_put(m1, v, res))

# Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only.
def xae_unwrap_raw_deep(v):
    res, _m = xae_unwrap_raw_go(v, xae_eqt_new())
    return res

# Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity.
def xae_deco_keys_loop(ks: list[Any], acc: list[Any]) -> list[Any]:
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xae_deco_keys_loop(tail(ks), cons(cons(xa_std_deco(xae_unwrap_raw_deep(k)), k), acc))

# Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations.
def xae_raw_ms_merge(a: list[Any], b: list[Any], acc: list[Any]) -> list[Any]:
    if (a is None):
        return append(reverse(acc), b)
    elif (b is None):
        return append(reverse(acc), a)
    elif (xa_std_dcmp(head(head(a)), head(head(b))) <= 0):
        return xae_raw_ms_merge(tail(a), b, cons(head(a), acc))
    else:
        return xae_raw_ms_merge(a, tail(b), cons(head(b), acc))

# Performs one bottom-up merge pass over decorated-key runs.
def xae_raw_ms_pass(runs: list[Any], acc: list[Any]) -> list[Any]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xae_raw_ms_pass(tail(tail(runs)), cons(xae_raw_ms_merge(head(runs), head(tail(runs)), None), acc))

# Iterates bottom-up merge passes until one sorted run remains, returning the original keys.
def xae_raw_ms_loop(runs: list[Any]) -> list[Any]:
    if (tail(runs) is None):
        return xae_raw_undeco(head(runs), None)
    else:
        return xae_raw_ms_loop(xae_raw_ms_pass(runs, None))

# Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order.
def xae_raw_undeco(xs: list[Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    else:
        return xae_raw_undeco(tail(xs), cons(tail(head(xs)), acc))

# Wraps each decorated entry as a singleton run for bottom-up merge sort.
def xae_raw_singles(xs: list[Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    else:
        return xae_raw_singles(tail(xs), cons([head(xs)], acc))

# Prepends entry keys from a nan-map entry list onto an existing key list.
def xae_prepend_entry_keys(entries: list[Any], acc: list[Any]) -> list[Any]:
    if (entries is None):
        return acc
    else:
        return xae_prepend_entry_keys(tail(entries), cons(head(head(entries)), acc))

# Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form.
def xae_map_keys(m, plain: bool) -> list[Any]:
    if al_truthy(xae_nan_map_p(m)):
        ks = xae_prepend_entry_keys(xae_nan_map_entries(m), map_keys(xae_nan_map_base(m)))
        if ((ks is None) or (tail(ks) is None)):
            return ks
        else:
            return xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, None), None))
    else:
        ks = map_keys(m)
        if (al_truthy(plain) or
            (ks is None) or
            (tail(ks) is None) or
            (not al_truthy(xae_val_has_raw_loop(ks, xae_eqt_new())))):
            return ks
        else:
            return xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, None), None))

# Returns native canonical keys directly if no raw wrapper can change their order.
# local
def xae_b_map_keys(args, genv: list[Any]) -> list[Any]:
    return xae_map_keys(xae_expect_map(xae_arity1(args, "map-keys"), "map-keys"), xae_genv_plain_maps_p(genv))

xae_def_b(xae_b_mapp, "mapp", xae_mapp, any)

xae_def_b(xae_b_bytes_byte, "bytes-byte", bytes_byte, int)

xae_def_b(xae_b_bytes_u32, "bytes-u32", bytes_u32, int)

xae_def_b(xae_b_bytes_u64, "bytes-u64", bytes_u64, int)

# Builtin handler for bytes-concat validating a proper list of byte strings before concatenating.
def xae_b_bytes_concat(args, genv):
    xs = xae_arity1(args, "bytes-concat")
    xae_check_join_list(xs)
    return bytes_concat(xs)

# Check byte offsets before inspecting the patch value, matching native type and bounds errors.
def xae_b_bytes_patch_u32(args, genv):
    xae_arity3(args, "bytes-patch-u32")
    s = xae_expect_str(head(args), "bytes-patch-u32")
    off = head(tail(args))
    if ((not (numberp(off) and al_truthy(xae_fix61p(off)))) or (off < 0) or ((off + 4) > al_len(s))):
        return xae_raise("Index out of bounds")
    else:
        return bytes_patch_u32(s, off, (xae_expect_int(nth(2, args), "bytes-patch-u32") % 4294967296))

xae_def_b_cap(xae_b_bytes_write_file, "bytes-write-file", _bangfs, bytes_write_file, str, str, idx)

xae_def_b_bytes_at(xae_b_bytes_u32_at, "bytes-u32-at", 4, bytes_u32_at)

xae_def_b_bytes_at(xae_b_bytes_u64_at, "bytes-u64-at", 8, bytes_u64_at)

xae_def_b(xae_b_fx_add, "fx+", fx_plus_, idx, idx)

# Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction.
def xae_b_fx_sub(args, genv):
    if (pairp(args) and (tail(args) is None)):
        return al_wrap((-(xae_expect_idx(head(args), "fx-"))))
    elif (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        return al_wrap((xae_expect_idx(head(args), "fx-") - xae_expect_idx(head(tail(args)), "fx-")))
    else:
        return xae_raise("Arity mismatch")

xae_def_b(xae_b_fx_mul, "fx*", fx_star_, idx, idx)

# Defines a fixnum division operation that validates both types before testing for zero.
# macro
def xae_def_b_fx_divisor(fname, bname, op):
    return [sym("def"), fname, [sym("args#"), sym("genv#")], [sym("xae-arity2"), sym("args#"), bname], [sym("let"), [[sym("a#"), [sym("xae-expect-idx"), [sym("car"), sym("args#")], bname]], [sym("b#"), [sym("xae-expect-idx"), [sym("cadr"), sym("args#")], bname]]], [sym("if"), [sym("fx="), sym("b#"), 0], [sym("xae-raise"), "Division by zero"], [op, sym("a#"), sym("b#")]]]]

xae_def_b_fx_divisor(xae_b_fx_div, "fx/", fx_div_)

xae_def_b_fx_divisor(xae_b_fx_mod, "fxmod", fxmod)

xae_def_b(xae_b_fx_lt, "fx<", fx_lt_, idx, idx)

xae_def_b(xae_b_fx_gt, "fx>", fx_gt_, idx, idx)

xae_def_b(xae_b_fx_le, "fx<=", fx_lt__eq_, idx, idx)

xae_def_b(xae_b_fx_ge, "fx>=", fx_gt__eq_, idx, idx)

xae_def_b(xae_b_fx_eq, "fx=", fx_eq_, idx, idx)

xae_def_b(xae_b_fxand, "fxand", fxand, idx, idx)

xae_def_b(xae_b_fxor, "fxor", fxor, idx, idx)

xae_def_b(xae_b_fxxor, "fxxor", fxxor, idx, idx)

xae_def_b(xae_b_fxshl, "fxshl", fxshl, idx, idx)

xae_def_b(xae_b_fxshr, "fxshr", fxshr, idx, idx)

# Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply).
def xae_check_spawn_args(xs):
    if (xs is None):
        return None
    elif pairp(xs):
        return xae_check_spawn_args(tail(xs))
    else:
        return xae_raise(("spawn: expected proper list, got " + xae_type_name(xs)))

# Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_b_spawn(args, genv):
    xae_arity2(args, "spawn")
    fn = head(args)
    a_list = head(tail(args))
    if ((not al_truthy(functionp(fn))) or al_truthy(xae_futurep(fn))):
        return xae_raise("Not callable")
    else:
        xae_check_spawn_args(a_list)
        xae_check_pure(a_list, "spawn")
        fn_snap = xae_snap_fn(fn)
        genv_snap = xae_snap_genv(genv)
        return spawn(xae_actor_entry, [fn_snap, xae_wire_pack(a_list), genv_snap, self()])

xae_def_b_cap(xae_b_self, "self", _bangactors, self)

xae_def_b(xae_b_pidp, "pidp", pidp, any)

# Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid.
# !caps: !net
def xae_b_make_pid(args, genv):
    xae_arity2(args, "make-pid")
    nid = head(args)
    lid = head(tail(args))
    if ((not numberp(nid)) or
        (not numberp(lid)) or
        (nid < 0) or
        (lid < 0) or
        (nid > 4294967295) or
        (lid > 4294967295)):
        return xae_raise("make-pid expects node and local ids in 0..4294967295")
    else:
        return make_pid(nid, lid)

# Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
# the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
# !caps: !actors
def xae_b_send(args, genv):
    xae_arity2(args, "send")
    pid = xae_expect_pid(head(args), "send")
    msg = head(tail(args))
    xae_check_pure(msg, "send")
    if (not al_truthy(xae_genv_is_child(genv))):
        tnid = xae_pid_node_id(pid)
        lnid = xae_pid_node_id(self())
        if ((not al_num_eq(tnid, lnid)) and
            (not al_num_eq(tnid, 0)) and
            (not (tnid in xae_genv_peers(genv)))):
            xae_raise(("send: remote node " + str(tnid) + " is not connected"))
    return send(pid, xae_wire_pack(msg))

# Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox.
# !caps: !actors
def xae_b_recv(args, genv):
    xae_arity0(args, "recv")
    return xae_recv_loop(genv)

# Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting.
# !caps: !actors
def xae_b_recv_timeout(args, genv):
    ms = xae_expect_int(xae_arity1(args, "recv-timeout"), "recv-timeout")
    if al_truthy(xae_fix61p(ms)):
        return xae_recv_timeout_loop(ms, genv)
    else:
        return xae_raise("Expected integer")

xae_def_b_cap(xae_b_monitor, "monitor", _bangactors, monitor, pid)

# Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
# authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
# and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
# (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
# !caps: !net
def xae_b_node_listen(args, genv):
    xae_arity2(args, "node-listen")
    nid = xae_expect_int(head(args), "node-listen")
    port = xae_expect_int(head(tail(args)), "node-listen")
    if ((nid < 0) or (port < 0) or (port > 65535)):
        return xae_raise("node-listen expects valid node-id and port 0..65535")
    else:
        r = node_listen(nid, port)
        return (r, xae_genv_with_node(genv, nid))

# Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv.
# !caps: !net
def xae_b_node_connect(args, genv):
    xae_arity3(args, "node-connect")
    peer = xae_expect_int(head(args), "node-connect")
    host = xae_expect_str(head(tail(args)), "node-connect")
    port = xae_expect_int(nth(2, args), "node-connect")
    if ((peer < 0) or (port <= 0) or (port > 65535)):
        return xae_raise("node-connect expects valid peer-node-id and port 1..65535")
    else:
        r = node_connect(peer, host, port)
        return (r, xae_genv_with_peers(genv, map_put(xae_genv_peers(genv), peer, True)))

# Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _).
def xae_mod_alpha_p(c):
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_bool(al_num_eq(c, 95)))
    )

# Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -).
def xae_mod_rest_p(c):
    return al_or(
        xae_mod_alpha_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p.
def xae_mod_valid_seg_loop(s, i, n):
    if (i >= n):
        return True
    elif al_truthy(xae_mod_rest_p(al_at(s, i))):
        return xae_mod_valid_seg_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore.
def xae_mod_valid_seg_p(s):
    return (
        (
            (
                (xae_mod_valid_seg_loop(s, 1, al_len(s)) if al_truthy(xae_mod_alpha_p(al_at(s, 0))) else None)
                if (al_len(s) <= 64)
                else None
            )
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_).
def xae_mod_valid_name_loop(s, i, n, dotstart, seg_cnt):
    if (i >= n):
        return (al_bool((i > dotstart)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            if (al_num_eq(i, dotstart) or (seg_cnt >= 8)):
                return None
            else:
                return xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), al_wrap((seg_cnt + 1)))
        elif al_num_eq(i, dotstart):
            if al_truthy(xae_mod_alpha_p(c)):
                return xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, dotstart, seg_cnt)
            else:
                return None
        elif al_truthy(xae_mod_rest_p(c)):
            return xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, dotstart, seg_cnt)
        else:
            return None

# Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity.
def xae_mod_valid_name_p(s):
    return (
        (
            (xae_mod_valid_name_loop(s, 0, al_len(s), 0, 1) if (al_len(s) <= 64) else None)
            if (al_len(s) >= 1)
            else None
        )
        if stringp(s)
        else None
    )

# Finds the byte index of the rightmost '/' in a string, or -1 if unqualified.
def xae_mod_last_slash(s: str, i: int, last: int) -> int:
    if (i >= al_len(s)):
        return last
    else:
        return xae_mod_last_slash(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
# inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
# every generated helper name derived from it, keeps the base name `cmp`.
def xae_base_name(nm: str) -> str:
    sl = xae_mod_last_slash(nm, 0, -1)
    if (sl < 0):
        return nm
    else:
        return al_sub(nm, al_wrap((sl + 1)), al_len(nm))

# Module a qualified lowercase name belongs to, or nil for an unqualified one.
def xae_name_mod(nm: str):
    sl = xae_mod_last_slash(nm, 0, -1)
    if (sl <= 0):
        return None
    else:
        return al_sub(nm, 0, sl)

# Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
# gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
def xae_qual_name_ok_p(nm: str) -> bool:
    sl = xae_mod_last_slash(nm, 0, -1)
    if al_num_eq(al_len(nm), 0):
        return None
    elif (sl < 0):
        return True
    elif (al_num_eq(sl, 0) or al_num_eq(sl, al_wrap((al_len(nm) - 1)))):
        return None
    elif (string_find(al_sub(nm, 0, sl), "/", 0) >= 0):
        return None
    else:
        return xae_mod_valid_name_p(al_sub(nm, 0, sl))

# Fast-path check testing whether a top-level form list contains any module or import declarations.
def xae_mod_has_forms_p(forms: list[Any]) -> bool:
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") or al_equal(hn, "import")):
                return True
            else:
                return xae_mod_has_forms_p(tail(forms))
        else:
            return xae_mod_has_forms_p(tail(forms))

# Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text.
def xae_mod_check_no_slash_sym(sym_2, what: str) -> str:
    if (not symbolp(sym_2)):
        return xae_raise(("Module error: expected identifier for " + what))
    else:
        s = str(sym_2)
        if (string_find(s, "/", 0) >= 0):
            return xae_raise(("Module error: identifier cannot contain '/': " + s))
        else:
            return string_downcase(s)

# Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
# an improper tail so the expanded struct's field validator reports it (as the compiler does).
def xae_mod_add_struct_defs(nstr: str, fields: Any, defmap: XaeStrSet) -> XaeStrSet:
    if (not pairp(fields)):
        return defmap
    else:
        f0 = head(fields)
        fsym = (head(f0) if pairp(f0) else f0)
        fnm = string_downcase(str(fsym))
        d1 = map_put(defmap, (nstr + "-" + fnm), True)
        d2 = map_put(d1, (nstr + "-with-" + fnm), True)
        return xae_mod_add_struct_defs(nstr, tail(fields), d2)

# Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
# so the expanded `data` validator reports it (as the compiler does).
def xae_mod_add_data_var_defs(vname: str, fspecs: Any, defmap: XaeStrSet) -> XaeStrSet:
    if (not pairp(fspecs)):
        return defmap
    else:
        f0 = head(fspecs)
        fsym = (head(f0) if pairp(f0) else f0)
        fnm = string_downcase(str(fsym))
        return xae_mod_add_data_var_defs(vname, tail(fspecs), map_put(defmap, (vname + "-" + fnm), True))

# Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
# `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
# matching the compiler).
def xae_mod_add_data_vars(tname: str, vars: Any, defmap: XaeStrSet, adtset: dict[str, str]) -> tuple[XaeStrSet, dict[str, str]]:
    if (not pairp(vars)):
        return cons(defmap, adtset)
    else:
        v = head(vars)
        vsym = (v if symbolp(v) else (head(v) if pairp(v) else None))
        vn = xae_mod_check_no_slash_sym(vsym, ("variant of " + tname))
        fspecs = (None if symbolp(v) else tail(v))
        _fchk = xae_mod_chk_no_slash_names(fspecs)
        d1 = map_put(map_put(defmap, vn, True), (vn + "-p"), True)
        d2 = xae_mod_add_data_var_defs(vn, fspecs, d1)
        a1 = map_put(adtset, vn, (sym("nullary") if (fspecs is None) else sym("ctor")))
        return xae_mod_add_data_vars(tname, tail(vars), d2, a1)

# Collects validated lowercase symbol names from an (export ...) form inside a module body.
def xae_mod_add_exports_loop(syms: list[Any], mname: str, exps: XaeStrList) -> XaeStrList:
    if (syms is None):
        return exps
    else:
        nm = xae_mod_check_no_slash_sym(head(syms), ("export in module " + mname))
        return xae_mod_add_exports_loop(tail(syms), mname, cons(nm, exps))

# Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list.
def xae_mod_field_texpr_p(texpr, tpset: XaeStrSet, typmap: XaeStrIntMap) -> bool:
    if al_truthy(xae_known_type_sym_p(texpr)):
        return True
    elif al_truthy(xae_sym_bang_p(texpr)):
        xae_check_bang_type(texpr)
        return True
    elif symbolp(texpr):
        low = string_downcase(str(texpr))
        return (
            al_bool((string_find(low, "/", 0) >= 0)) or
            (al_bool((low in tpset)) or al_bool((low in typmap)))
        )
    elif (pairp(texpr) and (xae_proper_list_len_loop(texpr, 0) >= 0) and symbolp(head(texpr))):
        return True
    else:
        return None

# Normalizes parenthesized vs flat struct field lists during module definition scanning.
def xae_mod_raw_struct_fields(r2, tpset, typmap):
    if (r2 is None):
        return None
    elif ((tail(r2) is None) and ((head(r2) is None) or pairp(head(r2)))):
        f0 = head(r2)
        if (f0 is None):
            return None
        elif (symbolp(head(f0)) and
            pairp(tail(f0)) and
            (tail(tail(f0)) is None) and
            (al_truthy(xae_t21a_ntbase_p(head(tail(f0)))) or
                al_truthy(xae_mod_field_texpr_p(head(tail(f0)), tpset, typmap)))):
            return [f0]
        else:
            return f0
    else:
        return r2

# Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
def xae_mod_sym_list_len(xs, acc: int) -> int:
    if (xs is None):
        return acc
    elif (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None)) and (not al_eq(head(xs), True))):
        return xae_mod_sym_list_len(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
def xae_mod_try_type_hdr(hdr):
    if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))):
        return cons(string_downcase(str(hdr)), 0)
    elif (pairp(hdr) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True))):
        n = xae_mod_sym_list_len(tail(hdr), 0)
        if (n >= 0):
            return cons(string_downcase(str(head(hdr))), n)
        else:
            return None
    else:
        return None

# Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
def xae_mod_prescan_types_safe(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type")):
                hi = xae_mod_try_type_hdr(head(tail(f)))
                if (hi is None):
                    return xae_mod_prescan_types_safe(tail(body), acc)
                else:
                    return xae_mod_prescan_types_safe(tail(body), map_put(acc, head(hi), tail(hi)))
            else:
                return xae_mod_prescan_types_safe(tail(body), acc)
        else:
            return xae_mod_prescan_types_safe(tail(body), acc)

# Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
def xae_mod_prescan_exp_syms(syms, acc):
    if (syms is None):
        return acc
    elif (pairp(syms) and symbolp(head(syms))):
        return xae_mod_prescan_exp_syms(tail(syms), map_put(acc, string_downcase(str(head(syms))), True))
    elif pairp(syms):
        return xae_mod_prescan_exp_syms(tail(syms), acc)
    else:
        return acc

# Walks a module body collecting all declared export names into a map set.
def xae_mod_prescan_mod_exports(body, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            return xae_mod_prescan_mod_exports(tail(body), xae_mod_prescan_exp_syms(tail(f), acc))
        else:
            return xae_mod_prescan_mod_exports(tail(body), acc)

# Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
def xae_mod_filter_exp_types(ks, typmap, expset, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (k in expset):
            return xae_mod_filter_exp_types(tail(ks), typmap, expset, map_put(acc, k, typmap.get(k)))
        else:
            return xae_mod_filter_exp_types(tail(ks), typmap, expset, acc)

# Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
def xae_mod_prescan_mod_exptyps(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            al_truthy(xae_proper_list_p(f))):
            mname = string_downcase(str(head(tail(f))))
            if (al_truthy(xae_mod_valid_name_p(mname)) and (not (mname in acc))):
                body = tail(tail(f))
                typs = xae_mod_prescan_types_safe(body, {})
                exps = xae_mod_prescan_mod_exports(body, {})
                exptyps = xae_mod_filter_exp_types(map_keys(typs), typs, exps, {})
                return xae_mod_prescan_mod_exptyps(tail(forms), map_put(acc, mname, exptyps))
            else:
                return xae_mod_prescan_mod_exptyps(tail(forms), acc)
        else:
            return xae_mod_prescan_mod_exptyps(tail(forms), acc)

# Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints.
def xae_mod_scan_imp_opts(opts, hasas, hasonly, onlyset):
    if (not pairp(opts)):
        return [hasas, hasonly, onlyset]
    else:
        kw = head(opts)
        if (not symbolp(kw)):
            return [True, None, {}]
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if pairp(tail(opts)):
                    return xae_mod_scan_imp_opts(tail(tail(opts)), True, hasonly, onlyset)
                else:
                    return [True, None, {}]
            elif al_equal(ks, ":only"):
                if (pairp(tail(opts)) and al_truthy(xae_proper_list_p(head(tail(opts))))):
                    return xae_mod_scan_imp_opts(tail(tail(opts)), hasas, True, xae_mod_prescan_exp_syms(head(tail(opts)), onlyset))
                else:
                    return [True, None, {}]
            else:
                return [True, None, {}]

# Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`.
def xae_mod_put_imp_types(ks, exptyps, hasonly, onlyset, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (al_truthy(hasonly) and (not (k in onlyset))):
            return xae_mod_put_imp_types(tail(ks), exptyps, hasonly, onlyset, acc)
        else:
            return xae_mod_put_imp_types(tail(ks), exptyps, hasonly, onlyset, map_put(acc, k, exptyps.get(k)))

# Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope.
def xae_mod_scan_imp_types(impform, mod_exptyps, field_types):
    if (al_truthy(xae_proper_list_p(impform)) and
        pairp(tail(impform)) and
        symbolp(head(tail(impform)))):
        tname = string_downcase(str(head(tail(impform))))
        if (not (tname in mod_exptyps)):
            return field_types
        else:
            opts = xae_mod_scan_imp_opts(tail(tail(impform)), None, None, {})
            hasas = al_at(opts, 0)
            hasonly = al_at(opts, 1)
            onlyset = al_at(opts, 2)
            exptyps = mod_exptyps.get(tname)
            if al_truthy(hasas):
                return field_types
            else:
                return xae_mod_put_imp_types(map_keys(exptyps), exptyps, hasonly, onlyset, field_types)
    else:
        return field_types

# Prescans type headers so forward declarations and outer types disambiguate one-field structs.
def xae_mod_prescan_types(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else "")
        if al_equal(hn, "type"):
            hinfo = xae_parse_type_alias_hdr(head(tail(f)))
            return xae_mod_prescan_types(tail(forms), map_put(acc, al_at(hinfo, 0), al_at(hinfo, 1)))
        elif (al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")):
            hinfo = xae_parse_type_hdr(head(tail(f)), "Type error")
            return xae_mod_prescan_types(tail(forms), map_put(acc, al_at(hinfo, 0), al_at(hinfo, 1)))
        else:
            return xae_mod_prescan_types(tail(forms), acc)

# Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
# modules/defvar and a `/` in a definition, type, variant or field name.
def xae_mod_scan_body(field_types, mod_exptyps, body, mname, exps, defmap, typmap, adtset):
    if (body is None):
        return [reverse(exps), defmap, typmap, adtset]
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                return xae_raise("Module error: nested modules are not allowed")
            elif al_equal(hn, "import"):
                return xae_mod_scan_body(xae_mod_scan_imp_types(f, mod_exptyps, field_types), mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
            elif al_equal(hn, "export"):
                if (xae_proper_list_len_loop(f, 0) < 0):
                    return xae_raise(("Module error: invalid export form in module " + mname))
                else:
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, xae_mod_add_exports_loop(tail(f), mname, exps), defmap, typmap, adtset)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if (not pairp(tail(f))):
                    return xae_raise(("Module error: malformed definition in module " + mname))
                else:
                    hinfo = xae_parse_fn_hdr(head(tail(f)))
                    nm = xae_mod_check_no_slash_sym(al_at(hinfo, 0), (hn + " in module " + mname))
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, nm, True), typmap, adtset)
            elif al_equal(hn, "defmacro"):
                if (not pairp(tail(f))):
                    return xae_raise(("Module error: malformed definition in module " + mname))
                else:
                    nm = xae_mod_check_no_slash_sym(head(tail(f)), (hn + " in module " + mname))
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, nm, True), typmap, adtset)
            elif al_equal(hn, "type"):
                if (not al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                    return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                else:
                    hinfo = xae_parse_type_alias_hdr(head(tail(f)))
                    aname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: type alias name cannot contain '/': " + aname))
                        if (string_find(aname, "/", 0) >= 0)
                        else True
                    )
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, aname, True), map_put(typmap, aname, ntparams), adtset)
            elif al_equal(hn, "defvar"):
                return xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            elif al_equal(hn, "trait"):
                return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, xae_mod_add_trait_defs(cons(xae_mod_trait_decl_name(f, mname), xae_mod_trait_method_names(tail(tail(f)), mname, None)), defmap), xae_t15_mod_add_trait_assocs(f, typmap), adtset)
            elif al_equal(hn, "impl"):
                return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                if (not pairp(tail(f))):
                    return xae_raise(("Module error: invalid struct in module " + mname))
                else:
                    hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error")
                    sname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: struct name cannot contain '/': " + sname))
                        if (string_find(sname, "/", 0) >= 0)
                        else True
                    )
                    _pchk = (True if al_truthy(xae_proper_list_p(f)) else xae_raise("Struct error: malformed struct form"))
                    tpset = xae_tparam_set(al_at(hinfo, 2), {})
                    fields = xae_mod_raw_struct_fields(tail(tail(f)), tpset, map_merge(field_types, typmap))
                    _fchk = xae_mod_chk_no_slash_names(fields)
                    d0 = map_put(map_put(map_put(defmap, sname, True), ("make-" + sname), True), (sname + "-p"), True)
                    d1 = xae_mod_add_struct_defs(sname, fields, d0)
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, d1, map_put(typmap, sname, ntparams), adtset)
            elif al_equal(hn, "data"):
                if (not pairp(tail(f))):
                    return xae_raise(("Module error: invalid data type in module " + mname))
                else:
                    hinfo = xae_parse_type_hdr(head(tail(f)), "Data error")
                    tname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: data name cannot contain '/': " + tname))
                        if (string_find(tname, "/", 0) >= 0)
                        else True
                    )
                    d0 = map_put(map_put(defmap, tname, True), (tname + "-p"), True)
                    res = xae_mod_add_data_vars(tname, tail(tail(f)), d0, adtset)
                    return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, head(res), map_put(typmap, tname, ntparams), tail(res))
            else:
                return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
        else:
            return xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)

# Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
def xae_mod_trait_decl_name(f, mname: str) -> str:
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        return xae_mod_check_no_slash_sym(head(hdr), ("trait in module " + mname))
    else:
        return xae_raise(("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module " + mname))

# Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
# each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
def xae_mod_trait_method_names(ms0, mname: str, acc: XaeStrList) -> XaeStrList:
    return xae_mod_trait_method_names_l(xae_trait_body_items(ms0), mname, acc)

# Spine walk of xae-mod-trait-method-names over the method items.
def xae_mod_trait_method_names_l(ms, mname: str, acc: XaeStrList) -> XaeStrList:
    if (not pairp(ms)):
        return reverse(acc)
    else:
        m = head(ms)
        mh = xae_trait_item_head(m)
        return xae_mod_trait_method_names_l(tail(ms), mname, (
            cons(xae_mod_check_no_slash_sym(mh, ("trait method in module " + mname)), acc)
            if (symbolp(mh) and (not (mh is None)))
            else acc
        ))

# Registers a module trait and its methods in the module definition table, so they are qualified, exported,
# kept private and imported exactly as the module's functions and types are.
def xae_mod_add_trait_defs(names: XaeStrList, defmap: XaeStrSet) -> XaeStrSet:
    if (names is None):
        return defmap
    else:
        return xae_mod_add_trait_defs(tail(names), map_put(defmap, head(names), True))

# Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
def xae_mod_trait_exp_map(body: list[Any], mname: str, acc):
    if (body is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "trait") and
            pairp(tail(f))):
            return xae_mod_trait_exp_map(tail(body), mname, map_put(acc, xae_mod_trait_decl_name(f, mname), xae_mod_trait_method_names(tail(tail(f)), mname, None)))
        else:
            return xae_mod_trait_exp_map(tail(body), mname, acc)

# Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
# declares, while an unexported trait and its methods stay private to the module.
def xae_mod_add_trait_exports(exps: XaeStrList, tmap, acc: XaeStrList) -> XaeStrList:
    if (exps is None):
        return reverse(acc)
    else:
        e = head(exps)
        ms = tmap.get(e)
        return xae_mod_add_trait_exports(tail(exps), tmap, (cons(e, acc) if (ms is None) else xae_rev_onto(reverse(ms), cons(e, acc))))

# Verifies every symbol named in (export ...) is actually defined in the module and builds the export map.
def xae_mod_verify_exports(exps: XaeStrList, defmap: XaeStrSet, mname: str, acc: XaeStrSet) -> XaeStrSet:
    if (exps is None):
        return acc
    else:
        e = head(exps)
        if (not (e in defmap)):
            return xae_raise(("Module error: exported symbol " + e + " is not defined in module " + mname))
        else:
            return xae_mod_verify_exports(tail(exps), defmap, mname, map_put(acc, e, True))

# Collects lowercase names of all defmacro definitions inside a module body for import conflict checks.
def xae_mod_macro_names(body, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "defmacro") and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xae_mod_macro_names(tail(body), map_put(acc, string_downcase(str(head(tail(f)))), True))
        else:
            return xae_mod_macro_names(tail(body), acc)

# First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting.
def xae_mod_collect_loop(outer_types, mod_exptyps, forms, modmap, topdefs, toptypes, topadt):
    if (forms is None):
        return [modmap, topdefs, toptypes, topadt]
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                if ((xae_proper_list_len_loop(f, 0) < 0) or (not pairp(tail(f))) or (not symbolp(head(tail(f))))):
                    return xae_raise("Module error: expected (module name ...)")
                else:
                    mname = string_downcase(str(head(tail(f))))
                    if (not al_truthy(xae_mod_valid_name_p(mname))):
                        return xae_raise(("Module error: invalid module name " + str(head(tail(f)))))
                    elif (mname in modmap):
                        return xae_raise(("Module error: duplicate module " + mname))
                    else:
                        local_types = xae_mod_prescan_types(tail(tail(f)), {})
                        sc = xae_mod_scan_body(outer_types, mod_exptyps, tail(tail(f)), mname, None, {}, local_types, {})
                        exps = xae_mod_add_trait_exports(al_at(sc, 0), xae_mod_trait_exp_map(tail(tail(f)), mname, {}), None)
                        expmap = xae_mod_verify_exports(exps, al_at(sc, 1), mname, {})
                        mrec = [expmap, al_at(sc, 1), al_at(sc, 2), al_at(sc, 3), xae_mod_macro_names(tail(tail(f)), {})]
                        return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), map_put(modmap, mname, mrec), topdefs, toptypes, topadt)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                if pairp(tail(f)):
                    hinfo = xae_parse_fn_hdr(head(tail(f)))
                    nm = xae_mod_check_no_slash_sym(al_at(hinfo, 0), hn)
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, map_put(topdefs, nm, True), toptypes, topadt)
                else:
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
            elif al_equal(hn, "defmacro"):
                if pairp(tail(f)):
                    nm = xae_mod_check_no_slash_sym(head(tail(f)), hn)
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, map_put(topdefs, nm, True), toptypes, topadt)
                else:
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
            elif al_equal(hn, "type"):
                if (not al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                    return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                else:
                    hinfo = xae_parse_type_alias_hdr(head(tail(f)))
                    aname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: identifier cannot contain '/': " + aname))
                        if (string_find(aname, "/", 0) >= 0)
                        else True
                    )
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, map_put(toptypes, aname, ntparams), topadt)
            elif al_equal(hn, "defvar"):
                return xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                if (not pairp(tail(f))):
                    return xae_raise("Struct error: invalid struct form")
                else:
                    hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error")
                    sname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: identifier cannot contain '/': " + sname))
                        if (string_find(sname, "/", 0) >= 0)
                        else True
                    )
                    _pchk = (True if al_truthy(xae_proper_list_p(f)) else xae_raise("Struct error: malformed struct form"))
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, map_put(toptypes, sname, ntparams), topadt)
            elif al_equal(hn, "data"):
                if (not pairp(tail(f))):
                    return xae_raise("Data error: invalid data form")
                else:
                    hinfo = xae_parse_type_hdr(head(tail(f)), "Data error")
                    tname = al_at(hinfo, 0)
                    ntparams = al_at(hinfo, 1)
                    _chk = (
                        xae_raise(("Module error: identifier cannot contain '/': " + tname))
                        if (string_find(tname, "/", 0) >= 0)
                        else True
                    )
                    res = xae_mod_add_data_vars(tname, tail(tail(f)), topdefs, topadt)
                    return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, head(res), map_put(toptypes, tname, ntparams), tail(res))
            else:
                return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
        else:
            return xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)

# Validates every symbol in an import's :only (...) list against the target module's exports.
def xae_mod_parse_only_list(syms: list[Any], tname: str, expmap: XaeStrSet, onlyset: XaeStrSet) -> XaeStrSet:
    if (syms is None):
        return onlyset
    else:
        s = xae_mod_check_no_slash_sym(head(syms), (":only import of " + tname))
        if (not (s in expmap)):
            return xae_raise(("Module error: symbol " + s + " is not exported by module " + tname))
        else:
            return xae_mod_parse_only_list(tail(syms), tname, expmap, map_put(onlyset, s, True))

# Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys.
def xae_mod_parse_imp_opts(opts, tname, expmap, alias, onlyset, hasonly):
    if (opts is None):
        return [alias, onlyset, hasonly]
    else:
        kw = head(opts)
        if (not symbolp(kw)):
            return xae_raise(("Module error: invalid import option in import of " + tname))
        else:
            ks = string_downcase(str(kw))
            if al_equal(ks, ":as"):
                if (not (alias is None)):
                    return xae_raise(("Module error: duplicate :as option in import of " + tname))
                elif ((not pairp(tail(opts))) or (not symbolp(head(tail(opts))))):
                    return xae_raise(("Module error: invalid :as option in import of " + tname))
                else:
                    al = string_downcase(str(head(tail(opts))))
                    if (not al_truthy(xae_mod_valid_seg_p(al))):
                        return xae_raise(("Module error: invalid import alias " + str(head(tail(opts)))))
                    else:
                        return xae_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
            elif al_equal(ks, ":only"):
                if (al_truthy(hasonly) or
                    (not pairp(tail(opts))) or
                    (xae_proper_list_len_loop(head(tail(opts)), 0) < 0)):
                    return xae_raise(("Module error: invalid :only option in import of " + tname))
                else:
                    os = xae_mod_parse_only_list(head(tail(opts)), tname, expmap, {})
                    return xae_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, os, True)
            else:
                return xae_raise(("Module error: unknown import option " + ks))

# Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports.
def xae_mod_bind_unqual_keys(keys: XaeStrList, tname: str, curmod, localdefs: XaeStrSet, unqual: dict[str, XaeStrPair], macset: XaeStrSet) -> dict[str, XaeStrPair]:
    if (keys is None):
        return unqual
    else:
        k = head(keys)
        if ((not (curmod is None)) and (k in localdefs)):
            return xae_raise(("Module error: ambiguous import of " + k + " conflicts with local definition in " + curmod))
        else:
            prev = unqual.get(k)
            nq = (tname + "/" + k)
            if ((curmod is None) and (k in localdefs)):
                if (k in macset):
                    xae_raise(("Module error: local definition of " + k + " conflicts with imported macro " + nq))
                else:
                    xae_raise(("Module error: top-level definition of " + k + " conflicts with imported " + nq))
            if ((not (prev is None)) and (not al_equal(tail(prev), nq))):
                return xae_raise(("Module error: ambiguous unqualified import of " + k + " from " + head(prev) + " and " + tname))
            else:
                return xae_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, map_put(unqual, k, cons(tname, nq)), macset)

# Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables.
def xae_mod_process_import(impform, curmod, localdefs, unqual, aliases, modmap):
    if ((xae_proper_list_len_loop(impform, 0) < 0) or
        (not pairp(tail(impform))) or
        (not symbolp(head(tail(impform))))):
        return xae_raise("Module error: invalid import declaration")
    else:
        tname = string_downcase(str(head(tail(impform))))
        if (not al_truthy(xae_mod_valid_name_p(tname))):
            return xae_raise(("Module error: invalid module name " + str(head(tail(impform)))))
        elif ((not (curmod is None)) and al_equal(tname, curmod)):
            return xae_raise(("Module error: module cannot import itself: " + curmod))
        else:
            mrec = modmap.get(tname)
            if (mrec is None):
                return xae_raise(("Module error: unknown module " + tname))
            else:
                expmap = al_at(mrec, 0)
                opts = xae_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, {}, None)
                alias = al_at(opts, 0)
                onlyset = al_at(opts, 1)
                hasonly = al_at(opts, 2)
                allowed = (onlyset if al_truthy(hasonly) else expmap)
                qallowed = (expmap if (alias is None) else allowed)
                apfx = (tname if (alias is None) else alias)
                aprev = aliases.get(apfx)
                if ((not (aprev is None)) and (not al_equal(al_at(aprev, 0), tname))):
                    return xae_raise(("Module error: duplicate import alias " + apfx))
                else:
                    naliases = map_put(aliases, apfx, [tname, qallowed, expmap])
                    if (alias is None):
                        nunqual = xae_mod_bind_unqual_keys(map_keys(allowed), tname, curmod, localdefs, unqual, al_at(mrec, 4))
                        return cons(nunqual, naliases)
                    else:
                        return cons(unqual, naliases)

# Checks whether a symbol is both exported and declared as a struct/data type by a given module.
def xae_mod_is_exported_type_p(tmod: str, nm: str, modmap: dict[str, list[Any]]) -> bool:
    mrec = modmap.get(tmod)
    if (mrec is None):
        return None
    else:
        return (al_bool((nm in al_at(mrec, 0))) and al_bool((nm in al_at(mrec, 2))))

# Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor.
def xae_mod_is_adt_ctor_p(nm, unqual, env):
    curmod = al_at(env, 0)
    adtset = al_at(env, 3)
    modmap = al_at(env, 6)
    if ((not (curmod is None)) and al_eq(adtset.get(nm), sym("nullary"))):
        return True
    else:
        uhit = unqual.get(nm)
        if (uhit is None):
            return None
        else:
            mrec = modmap.get(head(uhit))
            if (mrec is None):
                return None
            else:
                return (al_bool((nm in al_at(mrec, 0))) and al_eq((al_at(mrec, 3)).get(nm), sym("nullary")))

# Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules.
def xae_mod_rw_sym(s, lex, istype, env):
    if (not symbolp(s)):
        return s
    else:
        nm = string_downcase(str(s))
        if (al_equal(nm, "/") or al_equal(nm, "fx/") or al_equal(nm, "f64/") or (nm in lex)):
            return s
        else:
            curmod = al_at(env, 0)
            defmap = al_at(env, 1)
            typmap = al_at(env, 2)
            unqual = al_at(env, 4)
            aliases = al_at(env, 5)
            modmap = al_at(env, 6)
            sl = xae_mod_last_slash(nm, 0, -1)
            if (sl >= 0):
                pfx = al_sub(nm, 0, sl)
                mem = al_sub(nm, al_wrap((sl + 1)), al_len(nm))
                if (al_num_eq(al_len(pfx), 0) or al_num_eq(al_len(mem), 0)):
                    return xae_raise(("Module error: invalid qualified symbol " + nm))
                else:
                    ahit = aliases.get(pfx)
                    if (ahit is None):
                        mrec = modmap.get(pfx)
                        if (mrec is None):
                            return xae_raise(("Module error: undefined alias " + pfx + " in " + nm))
                        elif (not (mem in al_at(mrec, 0))):
                            return xae_raise(("Module error: symbol " + mem + " is not exported by module " + pfx))
                        else:
                            return xae_raise(("Module error: module " + pfx + " is not imported for " + nm))
                    else:
                        tm = al_at(ahit, 0)
                        if (not (mem in al_at(ahit, 2))):
                            return xae_raise(("Module error: symbol " + mem + " is not exported by module " + tm))
                        elif (not (mem in al_at(ahit, 1))):
                            return xae_raise(("Module error: symbol " + mem + " is not imported from module " + tm))
                        else:
                            return string_to_symbol((tm + "/" + mem))
            elif al_truthy(istype):
                if ((not (curmod is None)) and (nm in typmap)):
                    return string_to_symbol((curmod + "/" + nm))
                else:
                    uhit = unqual.get(nm)
                    if ((not (uhit is None)) and al_truthy(xae_mod_is_exported_type_p(head(uhit), nm, modmap))):
                        return string_to_symbol(tail(uhit))
                    else:
                        return s
            elif ((not (curmod is None)) and (nm in defmap)):
                return string_to_symbol((curmod + "/" + nm))
            else:
                uhit = unqual.get(nm)
                if (not (uhit is None)):
                    return string_to_symbol(tail(uhit))
                else:
                    return s

# Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map.
def xae_mod_env_tpset(env: list[Any]) -> XaeStrSet:
    return al_vec_get_or(env, 11, {})

# Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11.
def xae_mod_env_with_tpset(env: list[Any], tpset: XaeStrSet) -> list[Any]:
    return [
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        al_at(env, 7),
        al_at(env, 8),
        al_at(env, 9),
        al_at(env, 10),
        tpset,
        al_vec_get_or(env, 12, {})
    ]

# Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
# A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
def xae_mod_rw_type(texpr, tpset, env):
    if (texpr is None):
        return None
    elif symbolp(texpr):
        s = str(texpr)
        if ((al_len(s) > 0) and (al_num_eq(al_at(s, 0), 33) or al_num_eq(al_at(s, 0), 38))):
            return xae_t21a_mod_rw_qual_sym(texpr, tpset, env)
        else:
            return xae_mod_rw_sym(texpr, tpset, True, env)
    elif al_truthy(xae_t21a_ntbase_p(texpr)):
        return [xae_t21a_ntbase_tag, xae_mod_rw_type(head(tail(texpr)), tpset, env)]
    elif al_truthy(xae_t12_quote_type_p(texpr)):
        return texpr
    elif al_truthy(xae_t18b_dyn_form_p(texpr)):
        return xae_t18b_mod_rw_dyn_type(texpr, tpset, env)
    elif al_truthy(xae_t15_record_form_p(texpr)):
        return xae_t15_mod_rw_record(texpr, tpset, env, {})
    elif (al_truthy(xae_t12_refine_shape_p(texpr)) and
        al_truthy(xae_t12_mod_refine_base_p(head(texpr), tpset, env))):
        return xae_t12_mod_rw_rtype(texpr, tpset, env, {})
    elif (pairp(texpr) and (xae_proper_list_len_loop(texpr, 0) >= 0)):
        hd = head(texpr)
        args = tail(texpr)
        if (symbolp(hd) and
            (not (hd is None)) and
            al_truthy((lambda hs: (al_equal(hs, "fn") or al_equal(hs, "function")))(string_downcase(str(hd)))) and
            pairp(args) and
            pairp(tail(args)) and
            ((tail(tail(args)) is None) or (tail(tail(tail(args))) is None))):
            ps = head(args)
            rps = (
                xae_mod_rw_type_list(ps, tpset, env, None)
                if (pairp(ps) and (xae_proper_list_len_loop(ps, 0) >= 0))
                else xae_mod_rw_type(ps, tpset, env)
            )
            rret = xae_mod_rw_type(head(tail(args)), tpset, env)
            if (tail(tail(args)) is None):
                return [hd, rps, rret]
            else:
                return [hd, rps, rret, nth(2, args)]
        else:
            return xae_mod_rw_type_list(texpr, tpset, env, None)
    else:
        return texpr

# Maps xae-mod-rw-type across argument type expressions inside a compound type form.
def xae_mod_rw_type_list(xs, tpset, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xae_mod_rw_type_list(tail(xs), tpset, env, cons(xae_mod_rw_type(head(xs), tpset, env), acc))

# Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
# (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
def xae_mod_pat_eval(pat, headp, env, pvars):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return cons(pat, pvars)
    else:
        return xae_mod_subpat_eval(pat, headp, env, pvars, pvars)

# Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults.
def xae_mod_subpat_eval(pat, headp, env, pvars, base_lex):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return cons(pat, pvars)
    elif symbolp(pat):
        sn = string_downcase(str(pat))
        if (al_equal(sn, "_") or al_equal(sn, "nil") or al_equal(sn, "t")):
            return cons(pat, pvars)
        elif al_truthy(headp):
            return cons(xae_mod_rw_sym(pat, {}, None, env), pvars)
        elif ((xae_mod_last_slash(sn, 0, -1) >= 0) or
            al_truthy(xae_mod_is_adt_ctor_p(sn, al_at(env, 4), env))):
            return cons(xae_mod_rw_sym(pat, {}, None, env), pvars)
        else:
            return cons(pat, map_put(pvars, sn, True))
    elif (not pairp(pat)):
        return cons(pat, pvars)
    else:
        hd = head(pat)
        if (not symbolp(hd)):
            return cons(pat, pvars)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return cons(pat, pvars)
            elif (not al_truthy(xae_proper_list_p(tail(pat)))):
                return xae_raise(("match: invalid or pattern" if al_equal(hn, "or") else "match: invalid pattern list"))
            elif (al_equal(hn, ":") and pairp(tail(pat)) and pairp(tail(tail(pat)))):
                r1 = xae_mod_subpat_eval(head(tail(pat)), None, env, pvars, base_lex)
                nt = xae_mod_rw_type(nth(2, pat), xae_mod_env_tpset(env), env)
                return cons(cons(hd, cons(head(r1), cons(nt, tail(tail(tail(pat)))))), tail(r1))
            elif al_equal(hn, "record"):
                res = xae_t18_mod_rw_rec_pat(tail(pat), base_lex, env, pvars, None)
                return cons(cons(hd, head(res)), tail(res))
            else:
                nhd = (
                    hd
                    if (al_equal(hn, "cons") or al_equal(hn, "vec") or al_equal(hn, "list") or al_equal(hn, "or"))
                    else xae_mod_rw_sym(hd, {}, None, env)
                )
                res = xae_mod_pat_list(tail(pat), env, pvars, base_lex, None)
                return cons(cons(nhd, head(res)), tail(res))

# Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings.
def xae_mod_pat_list(xs, env, pvars, base_lex, acc):
    if (xs is None):
        return cons(reverse(acc), pvars)
    else:
        r1 = xae_mod_subpat_eval(head(xs), None, env, pvars, base_lex)
        return xae_mod_pat_list(tail(xs), env, tail(r1), base_lex, cons(head(r1), acc))

# Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map.
def xae_mod_add_syms_lex(xs: list[Any], lex: XaeStrSet) -> XaeStrSet:
    if (xs is None):
        return lex
    else:
        x = head(xs)
        s = (head(x) if pairp(x) else x)
        nlex = (map_put(lex, string_downcase(str(s)), True) if symbolp(s) else lex)
        return xae_mod_add_syms_lex(tail(xs), nlex)

# Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
# binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
# binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
# (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
def xae_mod_rw_bnd_pair(b, lex, env):
    if pairp(b):
        lhs = head(b)
        if (pairp(lhs) and pairp(tail(lhs))):
            slex = (
                map_put(lex, string_downcase(str(head(lhs))), True)
                if (symbolp(head(lhs)) and (not (head(lhs) is None)))
                else lex
            )
            return cons(
                head(lhs),
                cons(xae_mod_rw_type_lex(head(tail(lhs)), xae_mod_env_tpset(env), env, slex), tail(tail(lhs)))
            )
        else:
            return lhs
    else:
        return b

# Extracts the variable symbols from a reversed list of rewritten let binding pairs.
def xae_mod_rw_bnd_names(rbnds, acc):
    if (rbnds is None):
        return reverse(acc)
    else:
        lhs = head(head(rbnds))
        s = (head(lhs) if pairp(lhs) else lhs)
        return xae_mod_rw_bnd_names(tail(rbnds), cons(s, acc))

# Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map.
def xae_mod_rw_let_bnds(bnds, lex, baselex, isstar, env, acc):
    if (bnds is None):
        rbnds = reverse(acc)
        return cons(
            rbnds,
            (lex if al_truthy(isstar) else xae_mod_add_syms_lex(xae_mod_rw_bnd_names(rbnds, None), baselex))
        )
    else:
        b = head(bnds)
        nlhs = xae_mod_rw_bnd_pair(b, lex, env)
        nrhs = xae_mod_rw_expr(head(tail(b)), lex, env)
        vname = string_downcase(str((head(nlhs) if pairp(nlhs) else nlhs)))
        nlex = (map_put(lex, vname, True) if al_truthy(isstar) else lex)
        return xae_mod_rw_let_bnds(tail(bnds), nlex, baselex, isstar, env, cons([nlhs, nrhs], acc))

# Rewrites test and body expressions across every clause of a cond form.
def xae_mod_rw_cond_cls(cls, lex, env, acc):
    if (cls is None):
        return reverse(acc)
    else:
        return xae_mod_rw_cond_cls(tail(cls), lex, env, cons(xae_mod_rw_exprs(head(cls), lex, env), acc))

# Rewrites case clause bodies while leaving literal datum keys untouched.
def xae_mod_rw_case_cls(cls, lex, env, acc):
    if (cls is None):
        return reverse(acc)
    else:
        cl = head(cls)
        return xae_mod_rw_case_cls(tail(cls), lex, env, cons(cons(head(cl), xae_mod_rw_exprs(tail(cl), lex, env)), acc))

# Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes.
def xae_mod_rw_match_cls(cls, isrecv, lex, env, acc):
    if (cls is None):
        return reverse(acc)
    else:
        cl = head(cls)
        if (al_truthy(isrecv) and
            pairp(head(cl)) and
            symbolp(head(head(cl))) and
            al_equal(string_downcase(str(head(head(cl)))), ":after")):
            a0 = head(cl)
            nt = xae_mod_rw_expr(head(tail(a0)), lex, env)
            nb = xae_mod_rw_exprs(tail(cl), lex, env)
            return xae_mod_rw_match_cls(tail(cls), isrecv, lex, env, cons(cons([sym(":after"), nt], nb), acc))
        else:
            pr = xae_mod_pat_eval(head(cl), None, env, lex)
            npat = head(pr)
            clex = tail(pr)
            nb = xae_mod_rw_exprs(tail(cl), clex, env)
            return xae_mod_rw_match_cls(tail(cls), isrecv, lex, env, cons(cons(npat, nb), acc))

# Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
# or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
def xae_mod_rw_params(ps, lex, env):
    nlex = (
        xae_mod_add_syms_lex(xae_mod_params_binders(ps, None), lex)
        if al_truthy(xae_proper_list_p(ps))
        else lex
    )
    return cons(xae_mod_rw_params_loop(ps, nlex, env, None), nlex)

# Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names.
def xae_mod_params_binders(ps: list[Any], acc: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return reverse(acc)
    elif al_truthy(xae_rest_marker_p(head(ps))):
        return xae_mod_params_binders(tail(ps), acc)
    else:
        return xae_mod_params_binders(tail(ps), cons(head(ps), acc))

# Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
# bare-symbol or dotted tail verbatim.
def xae_mod_rw_params_loop(ps, lex, env, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return xae_rev_onto(acc, ps)
    else:
        return xae_mod_rw_params_loop(tail(ps), lex, env, cons(xae_mod_rw_param_spec(head(ps), lex, env), acc))

# Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
# `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
def xae_mod_rw_param_spec(p, lex, env):
    if (pairp(p) and pairp(tail(p))):
        nt = xae_mod_rw_type_lex(head(tail(p)), xae_mod_env_tpset(env), env, lex)
        tl = tail(tail(p))
        if pairp(tl):
            return cons(head(p), cons(nt, cons(xae_mod_rw_expr(head(tl), lex, env), tail(tl))))
        else:
            return cons(head(p), cons(nt, tl))
    else:
        return p

