# [Alien pure view (python) | 196 fns, 0 structs | 0 effectful]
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil.
def xav_t2_find_ev_sec(ev, tag: str):
    if (not (pairp(ev) and (xav_list_len(ev) >= 2) and al_equal(xav_air_id(head(ev)), "ev"))):
        return None
    else:
        return xav_t2_find_sec_loop(tail(tail(ev)), tag)

# Tail loop finding a section tagged `tag` in evidence sections `xs`.
# local
def xav_t2_find_sec_loop(xs, tag: str):
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and al_equal(xav_air_id(head(head(xs))), tag)):
        return head(xs)
    else:
        return xav_t2_find_sec_loop(tail(xs), tag)

# Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil.
def xav_t2_find_section(ev):
    return xav_t2_find_ev_sec(ev, "tier2-v1")

# Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil.
def xav_t2_find_air_fn_tag(ev):
    s = xav_t2_find_ev_sec(ev, "air-fn")
    if (pairp(s) and al_num_eq(xav_list_len(s), 2)):
        return xav_air_id(nth(1, s))
    else:
        return None

# True when convention descriptor `conv` contains `tag`.
def xav_t2_conv_has_p(conv, tag: str) -> bool:
    if (conv is None):
        return None
    elif pairp(conv):
        return al_or(xav_t2_conv_has_p(head(conv), tag), lambda: xav_t2_conv_has_p(tail(conv), tag))
    else:
        return al_equal(xav_air_id(conv), tag)

# True when representation `r` is SIMD (list `(vec ...)` or `"simd"`).
# local
def xav_t2_rep_simd_p(r) -> bool:
    return ((pairp(r) and al_equal(xav_air_id(head(r)), "vec")) or al_equal(xav_air_id(r), "simd"))

# True when representation `r` is scalar FP (`f64` or `f32`).
# local
def xav_t2_rep_fp_p(r) -> bool:
    id = xav_air_id(r)
    return (al_equal(id, "f64") or al_equal(id, "f32"))

# True when any representation in `reps` is SIMD.
# local
def xav_t2_any_simd_p(reps) -> bool:
    if (not pairp(reps)):
        return None
    elif al_truthy(xav_t2_rep_simd_p(head(reps))):
        return True
    else:
        return xav_t2_any_simd_p(tail(reps))

# FP register name at index `fidx` for `arch` ("x64" or "a64").
# local
def xav_t2_fp_reg_name(arch: str, fidx: int) -> str:
    if al_equal(arch, "a64"):
        return ("d" + str((fidx if (fidx < 8) else al_wrap((fidx + 8)))))
    else:
        return ("xmm" + str(fidx))

# Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`.
def xav_t2_recompute_layout(arch: str, conv, preps):
    v2_p = (
        al_bool((not al_truthy(xav_t2_any_simd_p(preps))))
        if al_truthy(xav_t2_conv_has_p(conv, "raw-f64-v2"))
        else None
    )
    a64_p = al_equal(arch, "a64")
    gcap = (8 if al_truthy(a64_p) else 6)
    fcap = (8 if (not al_truthy(v2_p)) else (16 if al_truthy(a64_p) else 15))
    return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, preps, 0, 0, 0, 0, 0, None)

# Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries.
# local
def xav_t2_recompute_loop(arch: str, v2_p: bool, gcap: int, fcap: int, reps, pos: int, gi: int, fi: int, t2: int, ei: int, acc):
    if (not pairp(reps)):
        return cons(reverse(acc), t2)
    else:
        r = head(reps)
        simd_p = xav_t2_rep_simd_p(r)
        fp_p = xav_t2_rep_fp_p(r)
        if (al_truthy(v2_p) and al_truthy(fp_p) and (fi < fcap)):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons([pos, r, "fp", xav_t2_fp_reg_name(arch, fi)], acc))
        elif (al_truthy(v2_p) and al_truthy(fp_p) and (fi < 32)):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), al_wrap((t2 + 1)), ei, cons([pos, r, "tier2", t2], acc))
        elif (al_truthy(v2_p) and al_truthy(fp_p)):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons([pos, r, "boxed", None], acc))
        elif ((not al_truthy(v2_p)) and (al_truthy(fp_p) or al_truthy(simd_p)) and (fi < fcap)):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons([pos, r, "fp", xav_t2_fp_reg_name(arch, fi)], acc))
        elif ((not al_truthy(v2_p)) and (al_truthy(fp_p) or al_truthy(simd_p))):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, al_wrap((ei + (2 if al_truthy(simd_p) else 1))), cons([pos, r, "extra", [ei, ("simd" if al_truthy(simd_p) else "fp")]], acc))
        elif (gi < gcap):
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, t2, ei, cons([pos, r, "gpr", gi], acc))
        else:
            return xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, t2, al_wrap((ei + 1)), cons([pos, r, "extra", [ei, "gpr"]], acc))

# Compare two representation S-expressions (handles atoms and `(vec ...)` lists).
# local
def xav_t2_rep_eq_p(a, b) -> bool:
    if (pairp(a) and pairp(b)):
        return (xav_t2_rep_eq_p(tail(a), tail(b)) if al_truthy(xav_t2_rep_eq_p(head(a), head(b))) else None)
    elif (pairp(a) or pairp(b)):
        return None
    else:
        return al_equal(xav_air_id(a), xav_air_id(b))

# Compare two representation lists element-by-element.
# local
def xav_t2_reps_eq_p(xs, ys) -> bool:
    if ((xs is None) and (ys is None)):
        return True
    elif ((not pairp(xs)) or (not pairp(ys))):
        return None
    elif al_truthy(xav_t2_rep_eq_p(head(xs), head(ys))):
        return xav_t2_reps_eq_p(tail(xs), tail(ys))
    else:
        return None

# Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row.
# local
def xav_t2_row_eq_p(got, exp) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            lambda gl, el:
                                (True if (stringp(el) and al_equal(xav_air_id(gl), el)) else (True if (al_truthy(fixnump(el)) and al_equal(gl, el)) else (True if ((el is None) and (gl is None)) else (True if (pairp(el) and
                                    pairp(gl) and
                                    al_num_eq(xav_list_len(gl), 2) and
                                    al_equal(nth(0, gl), nth(0, el)) and
                                    al_equal(xav_air_id(nth(1, gl)), nth(1, el))) else None))))
                        )(nth(3, got), nth(3, exp))
                        if al_equal(xav_air_id(nth(2, got)), nth(2, exp))
                        else None
                    )
                    if al_truthy(xav_t2_rep_eq_p(nth(1, got), nth(1, exp)))
                    else None
                )
                if al_equal(nth(0, got), nth(0, exp))
                else None
            )
            if al_num_eq(xav_list_len(got), 4)
            else None
        )
        if pairp(got)
        else None
    )

# True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry.
# local
def xav_t2_layout_eq_p(gots, exps) -> bool:
    if ((gots is None) and (exps is None)):
        return True
    elif ((not pairp(gots)) or (not pairp(exps))):
        return None
    elif al_truthy(xav_t2_row_eq_p(head(gots), head(exps))):
        return xav_t2_layout_eq_p(tail(gots), tail(exps))
    else:
        return None

# 16-byte aligned Tier-2 stack reservation in bytes for `m` slots.
def xav_t2_bytes(m: int) -> int:
    if (m <= 0):
        return 0
    else:
        return al_wrap((al_wrap((al_wrap((al_wrap((m * 8)) + 15)) // 16)) * 16))

# Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil.
# local
def xav_t2_clauses_abi(xs):
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and
        (xav_list_len(head(xs)) >= 3) and
        al_equal(xav_air_id(head(head(xs))), "attr") and
        al_equal(xav_air_id(nth(1, head(xs))), "abi")):
        return nth(2, head(xs))
    else:
        return xav_t2_clauses_abi(tail(xs))

# Collect all `(func ...)` forms from AIR-L module `lmod` in order.
def xav_t2_lmod_funcs(lmod):
    if (not (pairp(lmod) and al_equal(xav_air_id(head(lmod)), "air-module"))):
        return None
    else:
        return xav_t2_lmod_funcs_loop(tail(tail(lmod)), None)

# Tail loop collecting `(func ...)` items from `items`.
# local
def xav_t2_lmod_funcs_loop(items, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        it = head(items)
        return xav_t2_lmod_funcs_loop(tail(items), (
            cons(it, acc)
            if (pairp(it) and al_equal(xav_air_id(head(it)), "func") and pairp(tail(it)))
            else acc
        ))

# Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`.
# local
def xav_t2_air_fn_map(afns, acc):
    if (not pairp(afns)):
        return acc
    else:
        it = head(afns)
        return xav_t2_air_fn_map(tail(afns), map_put(acc, xav_air_id(nth(1, it)), it))

# Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed).
def xav_t2_find_air_fn(lmod, fn_name: str):
    afns = xav_t2_lmod_funcs(lmod)
    return xav_t2_find_fn_loop(afns, fn_name)

# Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`.
# local
def xav_t2_find_fn_loop(afns, fn_name: str):
    if (not pairp(afns)):
        return None
    else:
        it = head(afns)
        nm = xav_air_id(nth(1, it))
        if (al_equal(nm, fn_name) or al_equal(("fn_" + nm), fn_name)):
            return it
        else:
            return xav_t2_find_fn_loop(tail(afns), fn_name)

# Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
# Returns `(values ok msg afn)`.
# local
def xav_t2_bind_one_air_fn(fe: list[Any], fn_name: str, afn_map, pos_afn, has_lmod: bool):
    if (not al_truthy(has_lmod)):
        return (True, "OK", None)
    else:
        ev = (nth(6, fe) if al_num_eq(xav_list_len(fe), 7) else None)
        tag = (None if (ev is None) else xav_t2_find_air_fn_tag(ev))
        by_tag = (afn_map.get(tag) if (stringp(tag) and (tag in afn_map)) else None)
        by_nm = (afn_map.get(fn_name) if (fn_name in afn_map) else (afn_map.get(al_sub(fn_name, 3, al_len(fn_name))) if ((al_len(fn_name) > 3) and
            al_truthy(string_eq_at(fn_name, 0, "fn_")) and
            (al_sub(fn_name, 3, al_len(fn_name)) in afn_map)) else None))
        if (stringp(tag) and (by_tag is None)):
            return (None, (fn_name + ": (air-fn " + tag + ") names unknown AIR-L function"), None)
        elif ((not (by_tag is None)) and
            (not (pos_afn is None)) and
            (not al_equal(xav_air_id(nth(1, by_tag)), xav_air_id(nth(1, pos_afn))))):
            return (None, (fn_name + ": (air-fn " + tag + ") disagrees with positional AIR-L binding " + xav_air_id(nth(1, pos_afn))), None)
        elif (not (by_tag is None)):
            return (True, "OK", by_tag)
        elif (not (by_nm is None)):
            return (True, "OK", by_nm)
        elif (not (pos_afn is None)):
            return (True, "OK", pos_afn)
        else:
            return (None, (fn_name + ": no AIR-L function binding for MIR entry"), None)

# Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`.
def xav_t2_air_fn_parts(afn):
    if (not (pairp(afn) and (xav_list_len(afn) >= 5))):
        return None
    else:
        params = nth(2, afn)
        preps = xav_t2_param_reps(params, None)
        rreps = nth(4, afn)
        rest = tail(tail(tail(tail(tail(afn)))))
        has_a = (pairp(rest) and (pairp(head(rest)) and al_equal(xav_air_id(head(head(rest))), "attrs")))
        attrs = (tail(head(rest)) if al_truthy(has_a) else None)
        blks = (tail(rest) if al_truthy(has_a) else rest)
        return [preps, rreps, attrs, blks]

# Extract parameter rep types from AIR-L parameter list `((name type) ...)`.
# local
def xav_t2_param_reps(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xav_t2_param_reps(tail(ps), cons((nth(1, p) if (pairp(p) and pairp(tail(p))) else "val"), acc))

# Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs.
# local
def xav_t2_air_conv(attrs):
    c0 = (["raw-mv"] if al_truthy(xav_t2_conv_has_p(attrs, "raw-mv")) else None)
    c1 = (cons("raw-f64-v2", c0) if al_truthy(xav_t2_conv_has_p(attrs, "raw-f64-v2")) else c0)
    if (c1 is None):
        return "legacy"
    else:
        return c1

# True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`.
# local
def xav_t2_conv_eq_p(a, b) -> bool:
    return (
        al_eq(xav_t2_conv_has_p(a, "raw-f64-v2"), xav_t2_conv_has_p(b, "raw-f64-v2")) and
        al_eq(xav_t2_conv_has_p(a, "raw-mv"), xav_t2_conv_has_p(b, "raw-mv"))
    )

# Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`.
# local
def xav_t2_lhs_reps(lhs):
    if (not pairp(lhs)):
        return None
    elif pairp(head(lhs)):
        return xav_t2_param_reps(lhs, None)
    elif pairp(tail(lhs)):
        return [nth(1, lhs)]
    else:
        return None

# Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil.
# local
def xav_t2_call_callee(rhs):
    if (pairp(rhs) and
        pairp(tail(rhs)) and
        pairp(nth(1, rhs)) and
        al_equal(xav_air_id(head(nth(1, rhs))), "sym") and
        pairp(tail(nth(1, rhs)))):
        return xav_air_id(nth(1, nth(1, rhs)))
    else:
        return None

# Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2).
def xav_t2_check_air_abi_mod(lmod) -> tuple[bool, str]:
    afns = xav_t2_lmod_funcs(lmod)
    if (afns is None):
        return (True, "OK")
    else:
        fmap = xav_t2_air_fn_map(afns, {})
        return xav_t2_check_air_abi_fns(afns, fmap)

# Check all AIR-L functions in `afns` against callee map `fmap`.
# local
def xav_t2_check_air_abi_fns(afns, fmap) -> tuple[bool, str]:
    if (not pairp(afns)):
        return (True, "OK")
    else:
        afn = head(afns)
        fnm = xav_air_id(nth(1, afn))
        parts = xav_t2_air_fn_parts(afn)
        if (parts is None):
            return xav_t2_check_air_abi_fns(tail(afns), fmap)
        else:
            ok, msg = xav_t2_check_air_abi_blks(fnm, nth(3, parts), fmap)
            if (not al_truthy(ok)):
                return (None, msg)
            else:
                return xav_t2_check_air_abi_fns(tail(afns), fmap)

# Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement.
# local
def xav_t2_check_air_abi_blks(fnm: str, blks, fmap) -> tuple[bool, str]:
    if (not pairp(blks)):
        return (True, "OK")
    else:
        blk = head(blks)
        if (not (pairp(blk) and al_equal(xav_air_id(head(blk)), "block"))):
            return xav_t2_check_air_abi_blks(fnm, tail(blks), fmap)
        else:
            b0 = tail(tail(tail(blk)))
            body = (
                tail(b0)
                if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
                else b0
            )
            ok, msg = xav_t2_check_air_abi_body(fnm, body, fmap)
            if (not al_truthy(ok)):
                return (None, msg)
            else:
                return xav_t2_check_air_abi_blks(fnm, tail(blks), fmap)

# Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc).
# local
def xav_t2_check_air_abi_body(fnm: str, forms, fmap) -> tuple[bool, str]:
    if (not pairp(forms)):
        return (True, "OK")
    else:
        f = head(forms)
        fh = (head(f) if pairp(f) else None)
        is_eq = (
            pairp(f) and
            (
                (al_eq(fh, sym("=")) or (stringp(fh) and al_equal(fh, "="))) and
                (pairp(tail(f)) and pairp(tail(tail(f))))
            )
        )
        rhs = (nth(2, f) if al_truthy(is_eq) else f)
        rh = (head(rhs) if pairp(rhs) else None)
        is_dir = (
            True
            if al_eq(rh, sym("call"))
            else (
                True
                if al_eq(rh, sym("call.u"))
                else (
                    True
                    if al_eq(rh, sym("tailcall"))
                    else (
                        True
                        if al_eq(rh, sym("tailcall.u"))
                        else al_or(
                            (
                                (
                                    lambda op:
                                        (
                                            al_equal(op, "call") or
                                            (al_equal(op, "call.u") or (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")))
                                        )
                                )(string_downcase(rh))
                                if stringp(rh)
                                else None
                            ),
                            lambda: (
                                (
                                    (
                                        lambda s:
                                            (
                                                (
                                                    (
                                                        lambda op:
                                                            (
                                                                al_equal(op, "call") or
                                                                (al_equal(op, "call.u") or (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")))
                                                            )
                                                    )(string_downcase(s))
                                                    if (al_at(s, 0) <= 90)
                                                    else None
                                                )
                                                if (al_len(s) > 0)
                                                else None
                                            )
                                    )(str(rh))
                                    if (not (rh is None))
                                    else None
                                )
                                if symbolp(rh)
                                else None
                            )
                        )
                    )
                )
            )
        )
        cname = (xav_t2_call_callee(rhs) if al_truthy(is_dir) else None)
        if ((cname is None) or (not (cname in fmap))):
            return xav_t2_check_air_abi_body(fnm, tail(forms), fmap)
        else:
            lhs = (nth(1, f) if al_truthy(is_eq) else None)
            cls = (tail(tail(tail(f))) if al_truthy(is_eq) else (tail(f) if pairp(f) else None))
            callee = fmap.get(cname)
            cp = xav_t2_air_fn_parts(callee)
            fconv = xav_t2_air_conv(nth(2, cp))
            need_p = al_bool((not al_equal(fconv, "legacy")))
            abi = xav_t2_clauses_abi(cls)
            if (al_truthy(need_p) and (abi is None)):
                return (None, (fnm + ": call to " + cname + " missing required (abi ...) clause"))
            elif ((not al_truthy(need_p)) and (not (abi is None))):
                return (None, (fnm + ": unexpected (abi ...) clause on call to legacy callee " + cname))
            elif (abi is None):
                return xav_t2_check_air_abi_body(fnm, tail(forms), fmap)
            elif (not (pairp(abi) and
                al_num_eq(xav_list_len(abi), 3) and
                pairp(nth(1, abi)) and
                al_equal(xav_air_id(head(nth(1, abi))), "params") and
                pairp(nth(2, abi)) and
                al_equal(xav_air_id(head(nth(2, abi))), "rets"))):
                return (None, (fnm + ": malformed (abi ...) clause on call to " + cname))
            elif (not al_truthy(xav_t2_conv_eq_p(nth(0, abi), fconv))):
                return (None, (fnm + ": (abi ...) CONVS disagrees with callee " + cname + " header"))
            elif (not al_truthy(xav_t2_reps_eq_p(tail(nth(1, abi)), nth(0, cp)))):
                return (None, (fnm + ": (abi ...) param reps disagree with callee " + cname + " header"))
            elif (not al_truthy(xav_t2_reps_eq_p(tail(nth(2, abi)), nth(1, cp)))):
                return (None, (fnm + ": (abi ...) ret reps disagree with callee " + cname + " header"))
            elif (al_truthy(is_eq) and
                al_truthy(xav_t2_conv_has_p(fconv, "raw-mv")) and
                (not al_truthy(xav_t2_reps_eq_p(xav_t2_lhs_reps(lhs), nth(1, cp))))):
                return (None, (fnm + ": raw-mv call destination reps disagree with callee " + cname + " return reps"))
            else:
                return xav_t2_check_air_abi_body(fnm, tail(forms), fmap)

# Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms).
# local
def xav_t2_sexp_op_vid(op) -> str:
    if pairp(op):
        return "_imm"
    else:
        return xav_air_id(op)

# Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`.
# local
def xav_t2_call_slot_vids(cargs, rows, acc):
    if ((not pairp(cargs)) or (not pairp(rows))):
        return acc
    elif al_equal(nth(2, head(rows)), "tier2"):
        return xav_t2_call_slot_vids(tail(cargs), tail(rows), map_put(acc, nth(3, head(rows)), xav_t2_sexp_op_vid(head(cargs))))
    else:
        return xav_t2_call_slot_vids(tail(cargs), tail(rows), acc)

# Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
# call-spec is `(callee-name m-call slot-vid-map)`.
def xav_t2_scan_air_calls(arch: str, blks, acc, maxm: int, bad_tc: bool):
    if (not pairp(blks)):
        return [reverse(acc), maxm, bad_tc]
    else:
        blk = head(blks)
        if (not (pairp(blk) and al_equal(xav_air_id(head(blk)), "block"))):
            return xav_t2_scan_air_calls(arch, tail(blks), acc, maxm, bad_tc)
        else:
            b0 = tail(tail(tail(blk)))
            body = (
                tail(b0)
                if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
                else b0
            )
            r = xav_t2_scan_air_body(arch, body, acc, maxm, bad_tc)
            return xav_t2_scan_air_calls(arch, tail(blks), nth(0, r), nth(1, r), nth(2, r))

# Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls.
# local
def xav_t2_scan_air_body(arch: str, forms, acc, maxm: int, bad_tc: bool):
    if (not pairp(forms)):
        return [acc, maxm, bad_tc]
    else:
        f = head(forms)
        is_eq = (pairp(f) and (al_equal(xav_air_id(head(f)), "=") and al_bool((xav_list_len(f) >= 3))))
        rhs = (nth(2, f) if al_truthy(is_eq) else f)
        cls = (tail(tail(tail(f))) if al_truthy(is_eq) else (tail(f) if pairp(f) else None))
        op = (xav_air_id(head(rhs)) if pairp(rhs) else "")
        abi = xav_t2_clauses_abi(cls)
        if (abi is None):
            return xav_t2_scan_air_body(arch, tail(forms), acc, maxm, bad_tc)
        else:
            convs = (nth(0, abi) if pairp(abi) else None)
            preps = (
                tail(nth(1, abi))
                if (pairp(abi) and
                    pairp(tail(abi)) and
                    pairp(nth(1, abi)) and
                    al_equal(xav_air_id(head(nth(1, abi))), "params"))
                else None
            )
            rc = xav_t2_recompute_layout(arch, convs, preps)
            rows = head(rc)
            m = tail(rc)
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and (m > 0)):
                cname = xav_t2_call_callee(rhs)
                cargs = (tail(tail(rhs)) if (pairp(rhs) and pairp(tail(rhs))) else None)
                svmap = xav_t2_call_slot_vids(cargs, rows, {})
                return xav_t2_scan_air_body(arch, tail(forms), cons([("" if (cname is None) else cname), m, svmap], acc), (m if (m > maxm) else maxm), bad_tc)
            elif ((al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) and (m > 0)):
                return xav_t2_scan_air_body(arch, tail(forms), acc, maxm, True)
            else:
                return xav_t2_scan_air_body(arch, tail(forms), acc, maxm, bad_tc)

# True when AIR-L instruction stream contains any use of parameter name `pnm`.
# local
def xav_t2_sexp_has_id_p(x, pnm: str) -> bool:
    if pairp(x):
        return al_or(xav_t2_sexp_has_id_p(head(x), pnm), lambda: xav_t2_sexp_has_id_p(tail(x), pnm))
    else:
        return al_equal(xav_air_id(x), pnm)

# Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`.
# local
def xav_t2_in_param_info(params, rows, blks, slot_m, pset, live: int):
    if ((not pairp(params)) or (not pairp(rows))):
        return [slot_m, pset, live]
    else:
        pnm = (xav_air_id(head(head(params))) if pairp(head(params)) else "")
        row = head(rows)
        pset1 = (map_put(pset, pnm, True) if (al_len(pnm) > 0) else pset)
        if al_equal(nth(2, row), "tier2"):
            return xav_t2_in_param_info(tail(params), tail(rows), blks, map_put(slot_m, nth(3, row), pnm), pset1, (al_wrap((live + 1)) if al_truthy(xav_t2_blks_use_p(blks, pnm)) else live))
        else:
            return xav_t2_in_param_info(tail(params), tail(rows), blks, slot_m, pset1, live)

# True when any block body in `blks` references `pnm`.
# local
def xav_t2_blks_use_p(blks, pnm: str) -> bool:
    if (not pairp(blks)):
        return None
    else:
        blk = head(blks)
        b0 = (tail(tail(tail(blk))) if (pairp(blk) and (xav_list_len(blk) >= 4)) else None)
        body = (
            tail(b0)
            if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
            else b0
        )
        if al_truthy(xav_t2_sexp_has_id_p(body, pnm)):
            return True
        else:
            return xav_t2_blks_use_p(tail(blks), pnm)

# Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`.
# local
def xav_t2_first_call_idx(arch: str, imap, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        ins = al_vec_ref(imap, i)
        if al_truthy((
            (pairp(ins) and (al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr"))))
            if al_equal(arch, "a64")
            else (pairp(ins) and (al_equal(head(ins), 9) or al_equal(head(ins), 59)))
        )):
            return i
        else:
            return xav_t2_first_call_idx(arch, imap, al_wrap((i + 1)), n)

# Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
# load from `[fp + 16 + 8*j]`.
# local
def xav_t2_in_load_dst(arch: str, ins, j: int) -> int:
    want = al_wrap((16 + al_wrap((8 * j))))
    if al_equal(arch, "a64"):
        if (pairp(ins) and
            (al_eq(head(ins), sym("ldr-d")) or al_eq(head(ins), sym("ldr-x"))) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(2, ins), 29) and
            al_equal(nth(3, ins), want) and
            al_truthy(fixnump(nth(1, ins)))):
            return nth(1, ins)
        elif (pairp(ins) and
            (al_eq(head(ins), sym("ldp-d-off")) or al_eq(head(ins), sym("ldp-off"))) and
            (xav_list_len(ins) >= 5) and
            al_equal(nth(3, ins), 29) and
            al_truthy(fixnump(nth(4, ins)))):
            if (al_num_eq(nth(4, ins), al_wrap((j + 2))) and al_truthy(fixnump(nth(1, ins)))):
                return nth(1, ins)
            elif (al_num_eq(al_wrap((nth(4, ins) + 1)), al_wrap((j + 2))) and al_truthy(fixnump(nth(2, ins)))):
                return nth(2, ins)
            else:
                return -1
        else:
            return -1
    elif (pairp(ins) and
        (al_equal(head(ins), 2) or al_equal(head(ins), 95)) and
        (xav_list_len(ins) >= 4) and
        al_equal(nth(2, ins), 5) and
        al_equal(nth(3, ins), want) and
        al_truthy(fixnump(nth(1, ins)))):
        return nth(1, ins)
    else:
        return -1

# Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail).
# local
def xav_t2_at_least_p(xs, n: int) -> bool:
    if (n <= 0):
        return True
    elif (not pairp(xs)):
        return None
    else:
        return xav_t2_at_least_p(tail(xs), al_wrap((n - 1)))

# Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
# Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
# local
def xav_t2_check_entry(arch: str, fn_name: str, ec, m_in: int, live_in: int, slot_m, imap):
    if (not (pairp(ec) and
        (xav_list_len(ec) >= 3) and
        al_equal(xav_air_id(head(ec)), "entry-copy") and
        al_truthy(fixnump(nth(1, ec))) and
        al_truthy(fixnump(nth(2, ec))))):
        return (None, (fn_name + ": malformed tier2-v1 entry-copy clause"), {})
    else:
        s0 = nth(1, ec)
        e0 = nth(2, ec)
        rows = tail(tail(tail(ec)))
        if (al_num_eq(m_in, 0) and (not (rows is None))):
            return (None, (fn_name + ": non-empty entry-copy for M-IN=0"), {})
        elif ((live_in > 0) and (xav_list_len(rows) < live_in)):
            return (None, (fn_name + ": missing Tier-2 entry-copy row for live incoming parameter"), {})
        elif (al_num_eq(m_in, 0) and (rows is None)):
            return (True, "OK", {})
        else:
            n = al_len(imap)
            first_call = (n if (rows is None) else xav_t2_first_call_idx(arch, imap, 0, n))
            if ((not (rows is None)) and ((s0 < 0) or (e0 > n) or (s0 > e0) or (e0 > first_call))):
                return (None, (fn_name + ": Tier-2 entry-copy range lies after first call or out of bounds"), {})
            else:
                ok, msg, seen, cdefs = xav_t2_check_entry_rows(arch, fn_name, rows, s0, e0, m_in, slot_m, imap, {}, {})
                if (not al_truthy(ok)):
                    return (None, msg, cdefs)
                else:
                    ok2, msg2 = xav_t2_check_no_stray_in_loads(arch, fn_name, imap, 0, n, s0, e0, m_in)
                    return (ok2, msg2, cdefs)

# Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match.
# local
def xav_t2_check_entry_rows(arch: str, fn_name: str, rows, s0: int, e0: int, m_in: int, slot_m, imap, seen, cdefs):
    if (not pairp(rows)):
        return (True, "OK", seen, cdefs)
    else:
        r = head(rows)
        if (not (pairp(r) and
            al_num_eq(xav_list_len(r), 4) and
            al_truthy(fixnump(nth(0, r))) and
            al_truthy(fixnump(nth(2, r))) and
            al_truthy(fixnump(nth(3, r))))):
            return (None, (fn_name + ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), seen, cdefs)
        else:
            j = nth(0, r)
            vid = xav_air_id(nth(1, r))
            idx = nth(2, r)
            loc = nth(3, r)
            dst = (
                xav_t2_in_load_dst(arch, al_vec_ref(imap, idx), j)
                if ((idx >= 0) and (idx < al_len(imap)))
                else -1
            )
            exp_vid = (slot_m.get(j) if (j in slot_m) else None)
            if ((j < 0) or (j >= m_in)):
                return (None, (fn_name + ": entry-copy slot out of range: " + str(j)), seen, cdefs)
            elif (j in seen):
                return (None, (fn_name + ": duplicate entry-copy row for slot " + str(j)), seen, cdefs)
            elif (stringp(exp_vid) and (not al_equal(vid, exp_vid))):
                return (None, (fn_name + ": entry-copy AIR-VID '" + vid + "' disagrees with layout param '" + exp_vid + "'"), seen, cdefs)
            elif ((idx < s0) or (idx >= e0)):
                return (None, (fn_name + ": entry-copy load outside [START, END)"), seen, cdefs)
            elif (dst < 0):
                return (None, (fn_name + ": entry-copy instruction does not load [fp + 16 + 8*J] for slot " + str(j)), seen, cdefs)
            elif (not al_num_eq(dst, loc)):
                return (None, (fn_name + ": entry-copy LOC (" + str(loc) + ") disagrees with load destination (" + str(dst) + ")"), seen, cdefs)
            else:
                __th_1 = (cdefs.get(idx) if (idx in cdefs) else None)
                __th_2 = cons(cons(dst, vid), __th_1)
                __th_3 = map_put(cdefs, idx, __th_2)
                return xav_t2_check_entry_rows(arch, fn_name, tail(rows), s0, e0, m_in, slot_m, imap, map_put(seen, j, True), __th_3)

# Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`.
# local
def xav_t2_check_no_stray_in_loads(arch: str, fn_name: str, imap, i: int, n: int, s0: int, e0: int, m_in: int):
    if ((m_in <= 0) or (i >= n)):
        return (True, "OK")
    elif ((i >= s0) and (i < e0)):
        return xav_t2_check_no_stray_in_loads(arch, fn_name, imap, al_wrap((i + 1)), n, s0, e0, m_in)
    else:
        ins = al_vec_ref(imap, i)
        hi = al_wrap((16 + al_wrap((8 * m_in))))
        hit = (None if (not pairp(ins)) else ((
            lambda op:
                (
                    lambda w:
                        (
                            lambda di:
                                (
                                    (
                                        lambda b, lo:
                                            (al_equal(b, 29) and (al_bool((lo < hi)) and al_bool((al_wrap((lo + w)) > 16))))
                                    )((
                                            xav_i3(ins)
                                            if (al_eq(op, sym("ldp-off")) or
                                                al_eq(op, sym("ldp-post")) or
                                                al_eq(op, sym("ldp-d-off")) or
                                                al_eq(op, sym("ldp-q-off")))
                                            else xav_i2(ins)
                                        ), xav_a64_load_off(ins))
                                    if ((w > 0) and (di < 0))
                                    else None
                                )
                        )(xav_a64_dyn_index(ins))
                )(xav_a64_load_width(op))
        )(head(ins)) if al_equal(arch, "a64") else (
            lambda mk, base, disp, w:
                (
                    (al_bool(al_num_eq(mk, 1)) or al_bool(al_num_eq(mk, 2))) and
                    (al_bool(al_num_eq(base, 5)) and (al_bool((disp < hi)) and al_bool((al_wrap((disp + w)) > 16))))
                )
        )(*(xav_amir_mem_info(ins)))))
        if al_truthy(hit):
            return (None, (fn_name + "@" + str(i) + ": Tier-2 incoming slot read outside entry-copy window"))
        else:
            return xav_t2_check_no_stray_in_loads(arch, fn_name, imap, al_wrap((i + 1)), n, s0, e0, m_in)

# Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
# store `[sp + 8*j]`.
# local
def xav_t2_out_store_src(arch: str, ins, j: int):
    want = al_wrap((8 * j))
    if al_equal(arch, "a64"):
        if (pairp(ins) and
            al_eq(head(ins), sym("str-d")) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(2, ins), 31) and
            al_equal(nth(3, ins), want) and
            al_truthy(fixnump(nth(1, ins)))):
            return cons("fp", nth(1, ins))
        elif (pairp(ins) and
            al_eq(head(ins), sym("str-x")) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(2, ins), 31) and
            al_equal(nth(3, ins), want) and
            al_truthy(fixnump(nth(1, ins)))):
            return cons("gpr", nth(1, ins))
        elif (pairp(ins) and
            (al_eq(head(ins), sym("stp-d-off")) or al_eq(head(ins), sym("stp-off"))) and
            (xav_list_len(ins) >= 5) and
            al_equal(nth(3, ins), 31) and
            al_truthy(fixnump(nth(4, ins)))):
            cls = ("fp" if al_eq(head(ins), sym("stp-d-off")) else "gpr")
            if (al_num_eq(nth(4, ins), j) and al_truthy(fixnump(nth(1, ins)))):
                return cons(cls, nth(1, ins))
            elif (al_num_eq(al_wrap((nth(4, ins) + 1)), j) and al_truthy(fixnump(nth(2, ins)))):
                return cons(cls, nth(2, ins))
            else:
                return None
        else:
            return None
    elif (pairp(ins) and
        al_equal(head(ins), 96) and
        (xav_list_len(ins) >= 4) and
        al_equal(nth(1, ins), 4) and
        al_equal(nth(2, ins), want) and
        al_truthy(fixnump(nth(3, ins)))):
        return cons("fp", nth(3, ins))
    elif (pairp(ins) and
        al_equal(head(ins), 3) and
        (xav_list_len(ins) >= 4) and
        al_equal(nth(1, ins), 4) and
        al_equal(nth(2, ins), want) and
        al_truthy(fixnump(nth(3, ins)))):
        return cons("gpr", nth(3, ins))
    else:
        return None

# True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call.
# local
def xav_t2_bar_inst_p(arch: str, ins) -> bool:
    if (not pairp(ins)):
        return None
    elif al_equal(arch, "a64"):
        op = head(ins)
        return (
            al_eq(op, sym("lbl")) or
            (
                al_eq(op, sym("b")) or
                (
                    al_eq(op, sym("bcond")) or
                    (
                        al_eq(op, sym("cbz")) or
                        (
                            al_eq(op, sym("cbnz")) or
                            (
                                al_eq(op, sym("tbz")) or
                                (
                                    al_eq(op, sym("tbnz")) or
                                    (
                                        al_eq(op, sym("bl")) or
                                        (
                                            al_eq(op, sym("blr")) or
                                            (
                                                al_eq(op, sym("br")) or
                                                (
                                                    al_eq(op, sym("ret")) or
                                                    (
                                                        al_eq(op, sym("brk")) or
                                                        (
                                                            al_eq(op, sym("stp-pre")) or
                                                            (
                                                                al_eq(op, sym("ldp-post")) or
                                                                (
                                                                    (
                                                                        al_eq(op, sym("sub-i")) or
                                                                        (
                                                                            al_eq(op, sym("add-i")) or
                                                                            (
                                                                                al_eq(op, sym("sub-i12")) or
                                                                                (
                                                                                    al_eq(op, sym("add-i12")) or
                                                                                    (
                                                                                        al_eq(op, sym("sub-r")) or
                                                                                        (
                                                                                            al_eq(op, sym("add-r")) or
                                                                                            (al_eq(op, sym("sub-ext")) or (al_eq(op, sym("add-ext")) or al_eq(op, sym("mov-rr"))))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    ) and
                                                                    (pairp(tail(ins)) and al_equal(nth(1, ins), 31))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        op = head(ins)
        return (
            True
            if al_equal(op, 0)
            else (
                True
                if al_equal(op, 5)
                else (
                    True
                    if al_equal(op, 6)
                    else (
                        True
                        if al_equal(op, 7)
                        else (
                            True
                            if al_equal(op, 8)
                            else (
                                True
                                if al_equal(op, 9)
                                else (
                                    True
                                    if al_equal(op, 18)
                                    else (
                                        True
                                        if al_equal(op, 19)
                                        else (
                                            True
                                            if al_equal(op, 20)
                                            else (
                                                True
                                                if al_equal(op, 21)
                                                else (
                                                    True
                                                    if al_equal(op, 59)
                                                    else (
                                                        True
                                                        if al_equal(op, 60)
                                                        else (lambda _rm, wm, _xr, _xw: al_bool((not al_num_eq((wm & 16), 0))))(*(xav_amir_rw_masks(ins)))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )

# Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`.
# local
def xav_t2_no_bar_p(arch: str, imap, lo: int, hi: int) -> bool:
    if (lo >= hi):
        return True
    elif al_truthy(xav_t2_bar_inst_p(arch, al_vec_ref(imap, lo))):
        return None
    else:
        return xav_t2_no_bar_p(arch, imap, al_wrap((lo + 1)), hi)

# Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
# local
def xav_t2_x64_gpr_arg(i: int) -> int:
    if al_num_eq(i, 0):
        return 7
    elif al_num_eq(i, 1):
        return 6
    elif al_num_eq(i, 2):
        return 2
    elif al_num_eq(i, 3):
        return 1
    elif al_num_eq(i, 4):
        return 8
    else:
        return 9

# Parse FP register number from `"xmmN"` or `"dN"`.
# local
def xav_t2_fp_reg_num(nm: str) -> int:
    n = al_len(nm)
    if ((n > 3) and al_truthy(string_eq_at(nm, 0, "xmm"))):
        return al_int(al_sub(nm, 3, n))
    elif ((n > 1) and al_truthy(string_eq_at(nm, 0, "d"))):
        return al_int(al_sub(nm, 1, n))
    else:
        return -1

# Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self.
# local
def xav_t2_seed_entry_tokens(arch: str, params, rows, acc):
    if ((not pairp(params)) or (not pairp(rows))):
        ck = ("g:9" if al_equal(arch, "a64") else "g:10")
        if (ck in acc):
            return acc
        else:
            return map_put(acc, ck, "clo:self")
    else:
        pnm = (xav_air_id(head(head(params))) if pairp(head(params)) else "")
        row = head(rows)
        cls = nth(2, row)
        loc = nth(3, row)
        tok = ("param:" + pnm)
        if (al_equal(cls, "gpr") and al_truthy(fixnump(loc))):
            r = (loc if al_equal(arch, "a64") else xav_t2_x64_gpr_arg(loc))
            return xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), map_put(acc, ("g:" + str(r)), tok))
        elif (al_equal(cls, "fp") and stringp(loc)):
            r = xav_t2_fp_reg_num(loc)
            return xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), (map_put(acc, ("f:" + str(r)), tok) if (r >= 0) else acc))
        elif (al_equal(cls, "extra") and pairp(loc) and al_truthy(fixnump(head(loc)))):
            off = al_wrap((512 + al_wrap((8 * head(loc)))))
            return xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), map_put(acc, ("tc:" + str(off)), tok))
        else:
            return xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), acc)

# Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`.
# local
def xav_t2_apply_cdefs(arch: str, ins, binds, tmap):
    if (not pairp(binds)):
        return tmap
    else:
        b = head(binds)
        r = head(b)
        vid = tail(b)
        fp_p = (
            (pairp(ins) and (al_eq(head(ins), sym("ldr-d")) or al_eq(head(ins), sym("ldp-d-off"))))
            if al_equal(arch, "a64")
            else (pairp(ins) and al_equal(head(ins), 95))
        )
        k = (("f:" if al_truthy(fp_p) else "g:") + str(r))
        return xav_t2_apply_cdefs(arch, ins, tail(binds), map_put(tmap, k, ("param:" + vid)))

# True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15).
# local
def xav_t2_callee_saved_key_p(arch: str, k: str) -> bool:
    if al_equal(arch, "a64"):
        if ((al_len(k) > 2) and al_truthy(string_eq_at(k, 0, "g:"))):
            r = al_int(al_sub(k, 2, al_len(k)))
            return (al_bool((r >= 19)) and al_bool((r <= 29)))
        elif ((al_len(k) > 2) and al_truthy(string_eq_at(k, 0, "f:"))):
            r = al_int(al_sub(k, 2, al_len(k)))
            return (al_bool((r >= 8)) and al_bool((r <= 15)))
        else:
            return None
    elif ((al_len(k) > 2) and al_truthy(string_eq_at(k, 0, "g:"))):
        r = al_int(al_sub(k, 2, al_len(k)))
        return (
            al_bool(al_num_eq(r, 3)) or
            (al_bool(al_num_eq(r, 5)) or (al_bool((r >= 12)) and al_bool((r <= 15))))
        )
    else:
        return None

# Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
# call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
# local
def xav_t2_keep_call_tokens(arch: str, ks, tmap, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_keep_call_tokens(arch, tail(ks), tmap, (
            map_put(acc, k, tmap.get(k))
            if (stringp(k) and
                (((al_len(k) >= 2) and al_truthy(string_eq_at(k, 0, "m:"))) or
                    al_truthy(xav_t2_cc_key_p(k)) or
                    al_truthy(xav_t2_us_key_p(k)) or
                    al_equal(k, "sp") or
                    al_equal(k, "f64clean") or
                    al_truthy(xav_t2_callee_saved_key_p(arch, k))))
            else acc
        ))

# Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
# local
def xav_t2_drop_pfx_overlap(ks, pfx: str, plen: int, lo: int, hi: int, tmap):
    if (not pairp(ks)):
        return tmap
    else:
        k = head(ks)
        if (stringp(k) and (al_len(k) > plen) and al_truthy(string_eq_at(k, 0, pfx))):
            d = al_int(al_sub(k, plen, al_len(k)))
            if ((d < hi) and (lo < al_wrap((d + 8)))):
                return xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, map_del(tmap, k))
            else:
                return xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, tmap)
        else:
            return xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, tmap)

# Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
# local
def xav_t2_drop_mem_overlap(ks, lo: int, hi: int, tmap):
    return xav_t2_drop_pfx_overlap(ks, "m:", 2, lo, hi, tmap)

# Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`.
# local
def xav_t2_drop_tc_overlap(ks, lo: int, hi: int, tmap):
    return xav_t2_drop_pfx_overlap(ks, "tc:", 3, lo, hi, tmap)

# Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots.
# local
def xav_t2_drop_all_mem(ks, tmap):
    if (not pairp(ks)):
        return tmap
    else:
        k = head(ks)
        if (stringp(k) and (al_len(k) > 2) and al_truthy(string_eq_at(k, 0, "m:"))):
            return xav_t2_drop_all_mem(tail(ks), map_del(tmap, k))
        else:
            return xav_t2_drop_all_mem(tail(ks), tmap)

# Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots.
# local
def xav_t2_drop_all_tc(ks, tmap):
    if (not pairp(ks)):
        return tmap
    else:
        k = head(ks)
        if (stringp(k) and (al_len(k) > 3) and al_truthy(string_eq_at(k, 0, "tc:"))):
            return xav_t2_drop_all_tc(tail(ks), map_del(tmap, k))
        else:
            return xav_t2_drop_all_tc(tail(ks), tmap)

# Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
# (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
# local
def xav_t2_catch_keep_tokens(ks, tmap, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_catch_keep_tokens(tail(ks), tmap, (
            map_put(acc, k, tmap.get(k))
            if (stringp(k) and
                (((al_len(k) >= 2) and al_truthy(string_eq_at(k, 0, "m:"))) or
                    al_truthy(xav_t2_cc_key_p(k)) or
                    al_truthy(xav_t2_us_key_p(k)) or
                    al_equal(k, "sp") or
                    al_equal(k, "f64clean")))
            else acc
        ))

# Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`).
# local
def xav_t2_lbl_str(x) -> str:
    id = xav_air_id(x)
    if stringp(id):
        return id
    else:
        return str(x)

# Parse `"fp:DISP"` token into integer `DISP`, or return `nil`.
# local
def xav_t2_parse_fp_off(tok):
    if (stringp(tok) and (al_len(tok) > 3) and al_truthy(string_eq_at(tok, 0, "fp:"))):
        return al_int(al_sub(tok, 3, al_len(tok)))
    else:
        return None

# True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`.
# local
def xav_t2_x64_epi_p(imap, i: int, n: int) -> bool:
    return (
        (
            (
                (
                    lambda t2:
                        (pairp(t2) and (al_equal(head(t2), 21) or (al_equal(head(t2), 7) or al_equal(head(t2), 60))))
                )(al_vec_ref(imap, al_wrap((i + 2))))
                if al_equal(al_vec_ref(imap, al_wrap((i + 1))), [19, 5])
                else None
            )
            if al_equal(al_vec_ref(imap, i), [1, 4, 5])
            else None
        )
        if (al_wrap((i + 2)) < n)
        else None
    )

# Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
# AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
# local
def xav_t2_prove_frame_sp(arch: str, imap, i: int, n: int, pro_sp, cur_sp, in_pro: bool, seen_bp: bool):
    if (i >= n):
        if (al_truthy(seen_bp) and al_truthy(fixnump(pro_sp)) and al_num_eq(cur_sp, pro_sp)):
            return pro_sp
        else:
            return None
    else:
        ins = al_vec_ref(imap, i)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(arch, "a64"):
            if al_equal(ins, [sym("mov-rr"), 29, 31]):
                if (al_truthy(in_pro) and (not al_truthy(seen_bp))):
                    return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, 0, 0, True, True)
                else:
                    return None
            elif (al_eq(op, sym("sub-i")) and
                (xav_list_len(ins) >= 4) and
                al_equal(nth(1, ins), 31) and
                al_equal(nth(2, ins), 31) and
                al_truthy(fixnump(nth(3, ins)))):
                if (not (al_truthy(seen_bp) and al_truthy(fixnump(pro_sp)))):
                    return None
                elif al_truthy(in_pro):
                    ns = al_wrap((pro_sp - nth(3, ins)))
                    return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, True, True)
                else:
                    return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, al_wrap((cur_sp - nth(3, ins))), None, True)
            elif (al_eq(op, sym("add-i")) and
                (xav_list_len(ins) >= 4) and
                al_equal(nth(1, ins), 31) and
                al_equal(nth(2, ins), 31) and
                al_truthy(fixnump(nth(3, ins)))):
                if (al_truthy(seen_bp) and al_truthy(fixnump(pro_sp)) and (not al_truthy(in_pro))):
                    return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, al_wrap((cur_sp + nth(3, ins))), None, True)
                else:
                    return None
            elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
                (al_wrap((i + 1)) < n) and
                al_equal(al_vec_ref(imap, al_wrap((i + 1))), [sym("ldp-post"), 29, 30, 31, 2])):
                return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 2)), n, pro_sp, pro_sp, None, seen_bp)
            elif (al_truthy(seen_bp) and
                (((al_eq(op, sym("sub-i")) or
                            al_eq(op, sym("add-i")) or
                            al_eq(op, sym("sub-r")) or
                            al_eq(op, sym("add-r")) or
                            al_eq(op, sym("mov-rr"))) and
                        pairp(tail(ins)) and
                        (al_equal(nth(1, ins), 31) or al_equal(nth(1, ins), 29))) or
                    al_eq(op, sym("stp-pre")) or
                    al_eq(op, sym("ldp-post")))):
                return None
            else:
                cf = (
                    al_bool((i > 0)) and
                    (
                        al_eq(op, sym("lbl")) or
                        (
                            al_eq(op, sym("b")) or
                            (
                                al_eq(op, sym("bcond")) or
                                (
                                    al_eq(op, sym("cbz")) or
                                    (
                                        al_eq(op, sym("cbnz")) or
                                        (
                                            al_eq(op, sym("tbz")) or
                                            (al_eq(op, sym("tbnz")) or (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
                if (al_truthy(seen_bp) and
                    al_truthy(cf) and
                    al_truthy(fixnump(pro_sp)) and
                    (not al_num_eq(cur_sp, pro_sp))):
                    return None
                else:
                    return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, cur_sp, (
                        (al_bool((not al_truthy(seen_bp))) or al_bool((not al_truthy(cf))))
                        if al_truthy(in_pro)
                        else None
                    ), seen_bp)
        elif al_equal(ins, [1, 5, 4]):
            if (al_truthy(in_pro) and (not al_truthy(seen_bp))):
                return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, 0, 0, True, True)
            else:
                return None
        elif ((al_equal(op, 20) or al_equal(op, 18)) and
            al_truthy(in_pro) and
            al_truthy(seen_bp) and
            al_truthy(fixnump(pro_sp))):
            ns = al_wrap((pro_sp - 8))
            return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, True, True)
        elif (al_equal(op, 12) and
            (xav_list_len(ins) >= 3) and
            al_equal(nth(1, ins), 4) and
            al_truthy(fixnump(nth(2, ins)))):
            if (al_truthy(in_pro) and al_truthy(seen_bp) and al_truthy(fixnump(pro_sp))):
                ns = al_wrap((pro_sp - nth(2, ins)))
                return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, True, True)
            else:
                return None
        elif al_truthy(xav_t2_x64_epi_p(imap, i, n)):
            return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 2)), n, pro_sp, pro_sp, None, seen_bp)
        elif (al_truthy(seen_bp) and
            (al_equal(op, 18) or
                al_equal(op, 19) or
                al_equal(op, 20) or
                al_truthy((lambda _rm, wm, _xr, _xw: al_bool((not al_num_eq((wm & 48), 0))))(*(xav_amir_rw_masks(ins)))))):
            return None
        else:
            pro1 = (
                (
                    al_bool((not al_truthy(seen_bp))) or
                    al_bool((not ((i > 0) and
                        (al_equal(op, 0) or al_equal(op, 5) or al_equal(op, 7) or al_equal(op, 9) or al_equal(op, 59)))))
                )
                if al_truthy(in_pro)
                else None
            )
            return xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, cur_sp, pro1, seen_bp)

# Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag.
# local
def xav_t2_lbl_to_air_map(fents, acc):
    if (not pairp(fents)):
        return acc
    else:
        fe = head(fents)
        lbl = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else None)
        anm = (xav_t2_find_air_fn_tag(nth(6, fe)) if (pairp(fe) and (xav_list_len(fe) >= 7)) else None)
        return xav_t2_lbl_to_air_map(tail(fents), (map_put(acc, lbl, anm) if (stringp(lbl) and stringp(anm)) else acc))

# Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
# runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
# `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
# isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
# local
def xav_t2_step_call_tok(arch: str, tgt, lbl_to_air, idx: int, tmap):
    if (al_equal(arch, "x64") and
        stringp(tgt) and
        (not (tgt in lbl_to_air)) and
        al_equal(tgt, "rt_x64_wr_slow")):
        return map_put(map_del(tmap, "g:11"), "g:10", ("inst:" + str(idx)))
    else:
        t1 = xav_t2_keep_call_tokens(arch, map_keys(tmap), tmap, {})
        if (not stringp(tgt)):
            return t1
        elif ((not (tgt in lbl_to_air)) and al_equal(tgt, "rt_f64_unbox")):
            t1c = (map_put(t1, "hclean", "1") if ("hclean" in tmap) else t1)
            a0k = ("g:0" if al_equal(arch, "a64") else "g:7")
            a0t = (tmap.get(a0k) if (a0k in tmap) else None)
            if stringp(a0t):
                return map_put(t1c, "f:0", ("(load " + a0t + " 3)"))
            else:
                ck = "rcc:rt_f64_unbox"
                k = (t1c.get(ck) if (ck in t1c) else 0)
                if al_truthy(fixnump(k)):
                    ctok = ("rtcall:rt_f64_unbox#" + str(k))
                    return map_put(map_put(map_put(t1c, ck, al_wrap((k + 1))), "f:0", ctok), "g:0", ctok)
                else:
                    itok = ("inst:" + str(idx))
                    return map_put(map_put(map_put(t1c, ck, "?"), "f:0", itok), "g:0", itok)
        else:
            is_air = al_bool((tgt in lbl_to_air))
            t1a = (
                map_put(t1, "hclean", "1")
                if ((not al_truthy(is_air)) and al_equal(tgt, "rt_w1d_vec_writable") and ("hclean" in tmap))
                else t1
            )
            cname = (lbl_to_air.get(tgt) if al_truthy(is_air) else tgt)
            ck = (("cc:" if al_truthy(is_air) else "rcc:") + cname)
            pfx = ("call:" if al_truthy(is_air) else "rtcall:")
            k = (t1a.get(ck) if (ck in t1a) else 0)
            uk = ("us:" + cname)
            me = str(idx)
            pv_u = al_map_get_or(t1a, uk, None)
            nu = (me if (pv_u is None) else (me if al_equal(pv_u, me) else "!"))
            t1u = (map_put(t1a, uk, nu) if al_truthy(is_air) else t1a)
            if al_truthy(fixnump(k)):
                ctok = (pfx + cname + "#" + str(k))
                return map_put(map_put(map_put(t1u, ck, al_wrap((k + 1))), "f:0", ctok), "g:0", ctok)
            elif (al_truthy(is_air) and al_equal(nu, me)):
                ctok = ("call:" + cname + "#0")
                t1b = xav_t2_drop_tok_sub(map_keys(t1u), ctok, t1u)
                return map_put(map_put(map_put(t1b, ck, "?"), "f:0", ctok), "g:0", ctok)
            else:
                itok = ("inst:" + str(idx))
                return map_put(map_put(map_put(t1u, ck, "?"), "f:0", itok), "g:0", itok)

# Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string.
# local
def xav_t2_a64_fmov_imm8_str(imm8: int) -> str:
    sgn = ((imm8 >> 7) & 1)
    b6 = ((imm8 >> 6) & 1)
    nb6 = al_wrap((1 - b6))
    e10 = ((imm8 >> 4) & 3)
    exp11 = (al_wrap((nb6 << 10)) | (al_wrap(((255 if al_num_eq(b6, 1) else 0) << 2)) | e10))
    mant = (imm8 & 15)
    p48 = 281474976710656
    p52 = 4503599627370496
    mag = ((exp11 * p52) + (mant * p48))
    return str((mag if al_num_eq(sgn, 0) else (mag - 18446744073709551616)))

# Lexicographical `<` on two strings (for canonical commutative expression tokens).
# local
def xav_t2_str_lt_p(a: str, b: str) -> bool:
    return xav_t2_str_lt_loop(a, b, 0, al_len(a), al_len(b))

# Tail loop for xav-t2-str-lt-p.
# local
def xav_t2_str_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return al_bool((na < nb))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return True
        elif (ca > cb):
            return None
        else:
            return xav_t2_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`).
# local
def xav_t2_bin_tok(op: str, ta: str, tb: str) -> str:
    if ((al_equal(op, "fadd") or al_equal(op, "fmul")) and al_truthy(xav_t2_str_lt_p(tb, ta))):
        return ("(" + op + " " + tb + " " + ta + ")")
    else:
        return ("(" + op + " " + ta + " " + tb + ")")

# Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil.
# local
def xav_t2_air_op_tok(op, air_toks):
    if (pairp(op) and
        al_num_eq(xav_list_len(op), 2) and
        al_equal(xav_air_id(head(op)), "i") and
        numberp(nth(1, op))):
        return ("imm:" + str(nth(1, op)))
    elif (not pairp(op)):
        id = xav_air_id(op)
        if (id in air_toks):
            return air_toks.get(id)
        else:
            return None
    else:
        return None

# Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`.
# local
def xav_t2_air_blk_pnames(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xav_t2_air_blk_pnames(tail(ps), cons((xav_air_id(head(p)) if pairp(p) else ""), acc))

# Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`.
# local
def xav_t2_air_arm_tgt(arm) -> str:
    return xav_air_id((head(arm) if pairp(arm) else arm))

# Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`.
# local
def xav_t2_air_add_arm(arm, jmap):
    tgt = xav_t2_air_arm_tgt(arm)
    if (al_len(tgt) > 0):
        return map_put(jmap, tgt, cons((tail(arm) if pairp(arm) else None), al_map_get_or(jmap, tgt, None)))
    else:
        return jmap

# Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`.
# local
def xav_t2_air_add_sw_arms(cases, jmap):
    if (not pairp(cases)):
        return jmap
    else:
        c = head(cases)
        return xav_t2_air_add_sw_arms(tail(cases), (xav_t2_air_add_arm(nth(1, c), jmap) if (pairp(c) and (xav_list_len(c) >= 2)) else jmap))

# Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`.
# local
def xav_t2_air_add_term_jumps(term, jmap):
    if (not pairp(term)):
        return jmap
    else:
        op = xav_air_id(head(term))
        n = xav_list_len(term)
        if (al_equal(op, "jump") and (n >= 2)):
            if pairp(nth(1, term)):
                return xav_t2_air_add_arm(nth(1, term), jmap)
            else:
                tgt = xav_air_id(nth(1, term))
                if (al_len(tgt) > 0):
                    return map_put(jmap, tgt, cons(tail(tail(term)), al_map_get_or(jmap, tgt, None)))
                else:
                    return jmap
        elif (al_equal(op, "br") and (n >= 4)):
            return xav_t2_air_add_arm(nth(3, term), xav_t2_air_add_arm(nth(2, term), jmap))
        elif (al_equal(op, "switch") and (n >= 3)):
            return xav_t2_air_add_sw_arms(tail(tail(tail(term))), xav_t2_air_add_arm(nth(2, term), jmap))
        else:
            return jmap

# Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`.
# local
def xav_t2_air_collect_jumps(blks, bparams, jmap):
    if (not pairp(blks)):
        return (bparams, jmap)
    else:
        blk = head(blks)
        if (not (pairp(blk) and al_equal(xav_air_id(head(blk)), "block") and (xav_list_len(blk) >= 4))):
            return xav_t2_air_collect_jumps(tail(blks), bparams, jmap)
        else:
            bnm = xav_air_id(nth(1, blk))
            bps = xav_t2_air_blk_pnames(nth(2, blk), None)
            bp1 = (map_put(bparams, bnm, bps) if pairp(bps) else bparams)
            b0 = tail(tail(tail(blk)))
            body = (
                tail(b0)
                if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
                else b0
            )
            term = (head(reverse(body)) if pairp(body) else None)
            jm1 = xav_t2_air_add_term_jumps(term, jmap)
            return xav_t2_air_collect_jumps(tail(blks), bp1, jm1)

# Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil.
# local
def xav_t2_air_jump_param_tok(jlists, k: int, air_toks, cur):
    if (not pairp(jlists)):
        return cur
    else:
        args = head(jlists)
        tok = (xav_t2_air_op_tok(nth(k, args), air_toks) if (k < xav_list_len(args)) else None)
        if (not stringp(tok)):
            return None
        elif (cur is None):
            return xav_t2_air_jump_param_tok(tail(jlists), k, air_toks, tok)
        else:
            m = xav_t2_phi_meet(cur, tok)
            if stringp(m):
                return xav_t2_air_jump_param_tok(tail(jlists), k, air_toks, m)
            else:
                return None

# Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token.
# local
def xav_t2_air_bind_bparams(pnames, k: int, jlists, air_toks):
    if (not pairp(pnames)):
        return air_toks
    else:
        pn = head(pnames)
        tok = (
            xav_t2_air_jump_param_tok(jlists, k, air_toks, None)
            if ((al_len(pn) > 0) and (not (pn in air_toks)))
            else None
        )
        return xav_t2_air_bind_bparams(tail(pnames), al_wrap((k + 1)), jlists, (map_put(air_toks, pn, tok) if stringp(tok) else air_toks))

# Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters.
# local
def xav_t2_air_prop_bparams(bks, bparams, jmap, air_toks):
    if (not pairp(bks)):
        return air_toks
    else:
        b = head(bks)
        jlists = al_map_get_or(jmap, b, None)
        return xav_t2_air_prop_bparams(tail(bks), bparams, jmap, (xav_t2_air_bind_bparams(bparams.get(b), 0, jlists, air_toks) if pairp(jlists) else air_toks))

# Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`).
# local
def xav_t2_air_term_succs(term):
    if (not pairp(term)):
        return None
    else:
        op = xav_air_id(head(term))
        n = xav_list_len(term)
        if (al_equal(op, "jump") and (n >= 2)):
            return [xav_t2_air_arm_tgt(nth(1, term))]
        elif (al_equal(op, "br") and (n >= 4)):
            return [xav_t2_air_arm_tgt(nth(2, term)), xav_t2_air_arm_tgt(nth(3, term))]
        elif (al_equal(op, "switch") and (n >= 3)):
            return xav_t2_air_switch_succs(tail(tail(tail(term))), [xav_t2_air_arm_tgt(nth(2, term))])
        else:
            return None

# Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`.
# local
def xav_t2_air_switch_succs(cases, acc):
    if (not pairp(cases)):
        return acc
    else:
        c = head(cases)
        return xav_t2_air_switch_succs(tail(cases), (cons(xav_t2_air_arm_tgt(nth(1, c)), acc) if (pairp(c) and (xav_list_len(c) >= 2)) else acc))

# True when any statement in AIR-L block body `forms` may write mutable heap memory.
# local
def xav_t2_air_blk_writes_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    else:
        f = head(forms)
        is_eq = (pairp(f) and (al_equal(xav_air_id(head(f)), "=") and al_bool((xav_list_len(f) >= 3))))
        rhs = (nth(2, f) if al_truthy(is_eq) else f)
        op = (xav_air_id(head(rhs)) if pairp(rhs) else "")
        if (stringp(op) and al_truthy(xav_t2_air_heap_write_p(op, rhs))):
            return True
        else:
            return xav_t2_air_blk_writes_p(tail(forms))

# Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`.
# local
def xav_t2_air_mark_dirty(succs, hdirty, chg: bool):
    if (not pairp(succs)):
        return (hdirty, chg)
    else:
        s = head(succs)
        if (stringp(s) and (not (s in hdirty))):
            return xav_t2_air_mark_dirty(tail(succs), map_put(hdirty, s, True), True)
        else:
            return xav_t2_air_mark_dirty(tail(succs), hdirty, chg)

# One pass propagating AIR-L heap-dirty status across block terminators.
# local
def xav_t2_air_dirty_pass(blks, hdirty, chg: bool):
    if (not pairp(blks)):
        return (hdirty, chg)
    else:
        blk = head(blks)
        if (not (pairp(blk) and al_equal(xav_air_id(head(blk)), "block") and (xav_list_len(blk) >= 4))):
            return xav_t2_air_dirty_pass(tail(blks), hdirty, chg)
        else:
            bnm = xav_air_id(nth(1, blk))
            b0 = tail(tail(tail(blk)))
            body = (
                tail(b0)
                if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
                else b0
            )
            if ((bnm in hdirty) or al_truthy(xav_t2_air_blk_writes_p(body))):
                term = (head(reverse(body)) if pairp(body) else None)
                hd1, chg1 = xav_t2_air_mark_dirty(xav_t2_air_term_succs(term), hdirty, chg)
                return xav_t2_air_dirty_pass(tail(blks), hd1, chg1)
            else:
                return xav_t2_air_dirty_pass(tail(blks), hdirty, chg)

# Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call.
# local
def xav_t2_air_dirty_fix(blks, hdirty, steps: int):
    if (steps <= 0):
        return hdirty
    else:
        hd1, chg = xav_t2_air_dirty_pass(blks, hdirty, None)
        if al_truthy(chg):
            return xav_t2_air_dirty_fix(blks, hd1, al_wrap((steps - 1)))
        else:
            return hd1

# True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement).
# local
def xav_t2_has_f64_kind_p(x) -> bool:
    if (not pairp(x)):
        return None
    elif (al_num_eq(xav_list_len(x), 2) and
        al_equal(xav_air_id(head(x)), "kind") and
        al_equal(xav_air_id(nth(1, x)), "f64")):
        return True
    else:
        return al_or(xav_t2_has_f64_kind_p(head(x)), lambda: xav_t2_has_f64_kind_p(tail(x)))

# Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`.
# local
def xav_t2_air_f64_params(ps, f64v):
    if (not pairp(ps)):
        return f64v
    else:
        p = head(ps)
        pnm = (xav_air_id(head(p)) if pairp(p) else "")
        return xav_t2_air_f64_params(tail(ps), (
            map_put(f64v, pnm, True)
            if ((al_len(pnm) > 0) and al_truthy(xav_t2_has_f64_kind_p(p)))
            else f64v
        ))

# Poison any callee key in `m2` that is absent from `m1`.
# local
def xav_t2_air_ccnt_meet2(ks, m1, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_air_ccnt_meet2(tail(ks), m1, (acc if (k in m1) else map_put(acc, k, "?")))

# Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`.
# local
def xav_t2_air_ccnt_meet(ks, m1, m2, acc):
    if (not pairp(ks)):
        return xav_t2_air_ccnt_meet2(map_keys(m2), m1, acc)
    else:
        k = head(ks)
        return xav_t2_air_ccnt_meet(tail(ks), m1, m2, (
            map_put(acc, k, m1.get(k))
            if ((k in m2) and al_equal(m1.get(k), m2.get(k)))
            else map_put(acc, k, "?")
        ))

# Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form.
# local
def xav_t2_air_blk_body(blk):
    b0 = tail(tail(tail(blk)))
    if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs")):
        return tail(b0)
    else:
        return b0

# Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists.
# local
def xav_t2_air_bmap(blks, acc, entry):
    if (not pairp(blks)):
        return (entry, acc)
    else:
        blk = head(blks)
        if (pairp(blk) and al_equal(xav_air_id(head(blk)), "block") and (xav_list_len(blk) >= 4)):
            bnm = xav_air_id(nth(1, blk))
            return xav_t2_air_bmap(tail(blks), map_put(acc, bnm, xav_t2_air_blk_body(blk)), (bnm if (entry is None) else entry))
        else:
            return xav_t2_air_bmap(tail(blks), acc, entry)

# Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
# recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
# local
def xav_t2_air_ccnt_step_body(forms, cc, act, cedges):
    if (not pairp(forms)):
        return (cc, act, cedges)
    else:
        f = head(forms)
        is_eq = (pairp(f) and (al_equal(xav_air_id(head(f)), "=") and al_bool((xav_list_len(f) >= 3))))
        rhs = (nth(2, f) if al_truthy(is_eq) else f)
        op = (xav_air_id(head(rhs)) if pairp(rhs) else "")
        n = (xav_list_len(rhs) if pairp(rhs) else 0)
        if (al_equal(op, "h.catch.enter") and
            (n >= 2) and
            pairp(nth(1, rhs)) and
            al_equal(xav_air_id(head(nth(1, rhs))), "blk") and
            (xav_list_len(nth(1, rhs)) >= 2)):
            hb = xav_air_id(nth(1, nth(1, rhs)))
            act1 = map_put(act, hb, True)
            return xav_t2_air_ccnt_step_body(tail(forms), cc, act1, cons([hb, cc, map_del(act1, hb)], cedges))
        elif (al_equal(op, "call") or
            al_equal(op, "call.dir") or
            al_equal(op, "l.call.dir") or
            al_equal(op, "call.clo") or
            al_equal(op, "call.ind") or
            al_equal(op, "call.rt")):
            ce1 = (xav_t2_push_catch_edges(map_keys(act), cc, act, cedges) if (al_len(act) > 0) else cedges)
            cname = (
                xav_t2_air_call_name(nth(1, rhs))
                if ((al_equal(op, "call") or al_equal(op, "call.dir") or al_equal(op, "l.call.dir")) and (n >= 2))
                else None
            )
            cc1 = (
                (
                    lambda k:
                        map_put(cc, cname, (al_wrap((k + 1)) if al_truthy(fixnump(k)) else "?"))
                )((cc.get(cname) if (cname in cc) else 0))
                if (stringp(cname) and (al_len(cname) > 0))
                else cc
            )
            return xav_t2_air_ccnt_step_body(tail(forms), cc1, act, ce1)
        else:
            return xav_t2_air_ccnt_step_body(tail(forms), cc, act, cedges)

# Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks.
# local
def xav_t2_air_ccnt_meet_succs(succs, out_cc, out_act, in_m, act_m, wl):
    if (not pairp(succs)):
        return (in_m, act_m, wl)
    else:
        s = head(succs)
        old_a = al_map_get_or(act_m, s, {})
        new_a = (
            old_a
            if al_num_eq(al_len(out_act), 0)
            else xav_t2_set_union(map_keys(out_act), out_act, old_a)
        )
        a_chg = al_bool((not al_num_eq(al_len(new_a), al_len(old_a))))
        act_m1 = (map_put(act_m, s, new_a) if al_truthy(a_chg) else act_m)
        if (not (s in in_m)):
            return xav_t2_air_ccnt_meet_succs(tail(succs), out_cc, out_act, map_put(in_m, s, out_cc), act_m1, cons(s, wl))
        else:
            old = in_m.get(s)
            m = xav_t2_air_ccnt_meet(map_keys(old), old, out_cc, {})
            chg = (
                a_chg
                if al_truthy(a_chg)
                else (
                    al_bool((not al_num_eq(al_len(m), al_len(old)))) or
                    al_bool((not al_truthy(xav_t2_tmap_eq_p(map_keys(m), m, old))))
                )
            )
            return xav_t2_air_ccnt_meet_succs(tail(succs), out_cc, out_act, (map_put(in_m, s, m) if al_truthy(chg) else in_m), act_m1, (cons(s, wl) if al_truthy(chg) else wl))

# Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps.
# local
def xav_t2_air_ccnt_meet_cedges(cedges, in_m, act_m, wl):
    if (not pairp(cedges)):
        return (in_m, act_m, wl)
    else:
        e = head(cedges)
        in1, am1, wl1 = xav_t2_air_ccnt_meet_succs([nth(0, e)], nth(1, e), nth(2, e), in_m, act_m, wl)
        return xav_t2_air_ccnt_meet_cedges(tail(cedges), in1, am1, wl1)

# CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout.
# local
def xav_t2_air_ccnt_wl(bmap, in_m, act_m, wl, steps: int):
    if (not pairp(wl)):
        return in_m
    elif (steps <= 0):
        return {}
    else:
        b = head(wl)
        body = al_map_get_or(bmap, b, None)
        cc0 = al_map_get_or(in_m, b, {})
        act0 = al_map_get_or(act_m, b, {})
        if (not pairp(body)):
            return xav_t2_air_ccnt_wl(bmap, in_m, act_m, tail(wl), al_wrap((steps - 1)))
        else:
            out_cc, out_act, cedges = xav_t2_air_ccnt_step_body(body, cc0, act0, None)
            succs = xav_t2_air_term_succs(head(reverse(body)))
            in1, am1, wl1 = xav_t2_air_ccnt_meet_succs(succs, out_cc, out_act, in_m, act_m, tail(wl))
            in2, am2, wl2 = xav_t2_air_ccnt_meet_cedges(cedges, in1, am1, wl1)
            return xav_t2_air_ccnt_wl(bmap, in2, am2, wl2, al_wrap((steps - 1)))

# Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`.
# local
def xav_t2_air_ccnt_fix(blks):
    entry, bmap = xav_t2_air_bmap(blks, {}, None)
    if (entry is None):
        return {}
    else:
        return xav_t2_air_ccnt_wl(bmap, map_put({}, entry, {}), {}, [entry], al_wrap((32 * al_wrap((2 + xav_list_len(blks))))))

# Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params.
# local
def xav_t2_air_tok_fix(blks, entry, bmap, bparams, jmap, hdirty, in_ccnt, in_us, acc, f64v, steps: int):
    in_pc = xav_t2_air_pc_fix(entry, bmap, bparams, acc, xav_t2_air_blk_writes_p, xav_t2_air_term_succs)
    r = xav_t2_air_tok_blks(blks, hdirty, in_ccnt, in_pc, in_us, acc, f64v)
    acc1 = nth(0, r)
    f64v1 = nth(1, r)
    acc2 = xav_t2_air_prop_bparams(map_keys(bparams), bparams, jmap, acc1)
    if ((steps <= 1) or
        (al_num_eq(al_len(acc2), al_len(acc)) and al_num_eq(al_len(f64v1), al_len(f64v)))):
        return acc2
    else:
        return xav_t2_air_tok_fix(blks, entry, bmap, bparams, jmap, hdirty, in_ccnt, in_us, acc2, f64v1, al_wrap((steps - 1)))

# Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`.
# local
def xav_t2_build_air_tokens(params, blks):
    bparams, jmap = xav_t2_air_collect_jumps(blks, {}, {})
    entry, bmap = xav_t2_air_bmap(blks, {}, None)
    hdirty = xav_t2_air_dirty_fix(blks, {}, al_wrap((2 + xav_list_len(blks))))
    in_ccnt = xav_t2_air_ccnt_fix(blks)
    in_us = xav_t2_air_us_fix(entry, bmap, xav_t2_air_term_succs)
    f64v0 = xav_t2_air_f64_params(params, {})
    return xav_t2_air_tok_fix(blks, entry, bmap, bparams, jmap, hdirty, in_ccnt, in_us, xav_t2_air_tok_params(params, {}), f64v0, 6)

# Seed expected token map with `"param:<pnm>"` for every function parameter.
# local
def xav_t2_air_tok_params(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        pnm = (xav_air_id(head(p)) if pairp(p) else "")
        return xav_t2_air_tok_params(tail(ps), (map_put(acc, pnm, ("param:" + pnm)) if (al_len(pnm) > 0) else acc))

# True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens).
# local
def xav_t2_air_heap_write_p(op: str, rhs) -> bool:
    if (al_truthy(xav_str_starts_with_p(op, "l.store")) or
        al_truthy(xav_str_starts_with_p(op, "l.atomic")) or
        al_equal(op, "call") or
        al_equal(op, "call.dir") or
        al_equal(op, "l.call.dir") or
        al_equal(op, "call.clo") or
        al_equal(op, "call.ind")):
        return True
    elif (al_equal(op, "call.rt") and pairp(rhs) and (xav_list_len(rhs) >= 2)):
        cn = xav_t2_air_call_name(nth(1, rhs))
        return al_bool((not (al_equal(cn, "rt_f64_unbox") or al_equal(cn, "rt_w1d_vec_writable"))))
    else:
        return None

# Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
# using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
# local
def xav_t2_air_tok_blks(blks, hdirty, in_ccnt, in_pc, in_us, acc, f64v):
    if (not pairp(blks)):
        return [acc, f64v]
    else:
        blk = head(blks)
        if (not (pairp(blk) and al_equal(xav_air_id(head(blk)), "block") and (xav_list_len(blk) >= 4))):
            return xav_t2_air_tok_blks(tail(blks), hdirty, in_ccnt, in_pc, in_us, acc, f64v)
        else:
            bnm = xav_air_id(nth(1, blk))
            f64v0 = xav_t2_air_f64_params(nth(2, blk), f64v)
            body = xav_t2_air_blk_body(blk)
            cc0 = al_map_get_or(in_ccnt, bnm, None)
            pc0 = al_map_get_or(in_pc, bnm, {})
            us0 = al_map_get_or(in_us, bnm, {})
            r = xav_t2_air_tok_body(body, bnm, 0, acc, cc0, f64v0, al_bool((not (bnm in hdirty))), pc0, us0)
            return xav_t2_air_tok_blks(tail(blks), hdirty, in_ccnt, in_pc, in_us, nth(0, r), nth(2, r))

# Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil.
# local
def xav_t2_air_call_name(op):
    if (pairp(op) and (xav_list_len(op) >= 2) and al_equal(xav_air_id(head(op)), "sym")):
        return xav_air_id(nth(1, op))
    elif (not pairp(op)):
        return xav_air_id(op)
    else:
        return None

# True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`.
# local
def xav_t2_air_f64_unbox_load_p(rhs, f64v) -> bool:
    return (
        al_bool((xav_list_len(rhs) >= 4)) and
        (
            pairp(nth(3, rhs)) and
            (
                al_equal(xav_air_id(head(nth(3, rhs))), "i") and
                (
                    al_equal(nth(1, nth(3, rhs)), 3) and
                    (
                        pairp(nth(1, rhs)) and
                        (
                            al_bool((xav_list_len(nth(1, rhs)) >= 2)) and
                            (
                                al_equal(xav_air_id(head(nth(1, rhs))), "type") and
                                (
                                    al_equal(xav_air_id(nth(1, nth(1, rhs))), "f64") and
                                    (al_bool((not pairp(nth(2, rhs)))) and al_bool((xav_air_id(nth(2, rhs)) in f64v)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
# (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
# local
def xav_t2_air_tok_body(forms, bnm: str, si: int, acc, ccnt, f64v, hclean: bool, pc, us):
    if (not pairp(forms)):
        return [acc, ccnt, f64v, hclean]
    else:
        f = head(forms)
        is_eq = (
            pairp(f) and
            (
                al_equal(xav_air_id(head(f)), "=") and
                (
                    al_bool((xav_list_len(f) >= 3)) and
                    (pairp(nth(1, f)) and al_bool((not pairp(head(nth(1, f))))))
                )
            )
        )
        if (not al_truthy(is_eq)):
            fop = (xav_air_id(head(f)) if pairp(f) else "")
            hw = (xav_t2_air_heap_write_p(fop, f) if stringp(fop) else None)
            hc1 = (None if al_truthy(hw) else hclean)
            pc1 = ({} if al_truthy(hw) else pc)
            cn0 = (
                xav_t2_air_call_name(nth(1, f))
                if ((al_equal(fop, "call") or al_equal(fop, "call.dir") or al_equal(fop, "l.call.dir")) and
                    (xav_list_len(f) >= 2))
                else None
            )
            cc1 = (
                (
                    lambda k:
                        map_put(ccnt, cn0, (al_wrap((k + 1)) if al_truthy(fixnump(k)) else "?"))
                )((ccnt.get(cn0) if (cn0 in ccnt) else 0))
                if ((not (ccnt is None)) and stringp(cn0) and (al_len(cn0) > 0))
                else ccnt
            )
            us1 = (
                (
                    lambda sid, pv:
                        map_put(us, cn0, (sid if (pv is None) else (sid if al_equal(pv, sid) else "!")))
                )((bnm + ":" + str(si)), al_map_get_or(us, cn0, None))
                if (stringp(cn0) and (al_len(cn0) > 0))
                else us
            )
            return xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc, cc1, f64v, hc1, pc1, us1)
        else:
            vid = xav_air_id(head(nth(1, f)))
            rhs = nth(2, f)
            op = (xav_air_id(head(rhs)) if pairp(rhs) else "")
            n = (xav_list_len(rhs) if pairp(rhs) else 0)
            hw = (xav_t2_air_heap_write_p(op, rhs) if stringp(op) else None)
            hc1 = (None if al_truthy(hw) else hclean)
            pc1 = ({} if al_truthy(hw) else pc)
            is_f64b = (
                True
                if al_equal(op, "h.f64.box")
                else al_or(
                    xav_t2_has_f64_kind_p(tail(tail(f))),
                    lambda: (
                        (al_equal(op, "l.copy") or al_equal(op, "h.refine")) and
                        (
                            al_bool((n >= 2)) and
                            (al_bool((not pairp(nth(1, rhs)))) and al_bool((xav_air_id(nth(1, rhs)) in f64v)))
                        )
                    )
                )
            )
            f64v1 = (map_put(f64v, vid, True) if al_truthy(is_f64b) else f64v)
            if ((al_equal(op, "call") or al_equal(op, "call.dir") or al_equal(op, "l.call.dir")) and (n >= 2)):
                cname = xav_t2_air_call_name(nth(1, rhs))
                sid = (bnm + ":" + str(si))
                pv = (al_map_get_or(us, cname, None) if (stringp(cname) and (al_len(cname) > 0)) else None)
                nu = (sid if (pv is None) else (sid if al_equal(pv, sid) else "!"))
                us1 = (map_put(us, cname, nu) if (stringp(cname) and (al_len(cname) > 0)) else us)
                if (stringp(cname) and (al_len(cname) > 0) and (not (ccnt is None))):
                    k = (ccnt.get(cname) if (cname in ccnt) else 0)
                    if al_truthy(fixnump(k)):
                        tok = ("call:" + cname + "#" + str(k))
                        return xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), map_put(acc, vid, tok), map_put(ccnt, cname, al_wrap((k + 1))), f64v1, None, {}, us1)
                    else:
                        acc1 = (map_put(acc, vid, ("call:" + cname + "#0")) if al_equal(nu, sid) else acc)
                        return xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc1, map_put(ccnt, cname, "?"), f64v1, None, {}, us1)
                else:
                    return xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc, ccnt, f64v1, None, {}, us1)
            else:
                tok = (xav_t2_air_op_tok(nth(2, rhs), acc) if (al_equal(op, "l.bitcast") and (n >= 3)) else (("imm:" + str(nth(1, nth(1, rhs)))) if ((al_equal(op, "l.const.i64") or al_equal(op, "l.const") or al_equal(op, "l.const.f64")) and
                    (n >= 2) and
                    pairp(nth(1, rhs)) and
                    al_equal(xav_air_id(head(nth(1, rhs))), "i") and
                    numberp(nth(1, nth(1, rhs)))) else (("imm:" + str(al_wrap((nth(1, nth(1, rhs)) << 3)))) if (al_equal(op, "h.const") and
                    (n >= 2) and
                    pairp(nth(1, rhs)) and
                    al_equal(xav_air_id(head(nth(1, rhs))), "i") and
                    al_truthy(fixnump(nth(1, nth(1, rhs))))) else (xav_t2_air_op_tok(nth(1, rhs), acc) if ((al_equal(op, "l.copy") or
                        al_equal(op, "h.refine") or
                        al_equal(op, "l.bits.f64") or
                        al_equal(op, "l.f64.bits")) and
                    (n >= 2)) else ((
                    lambda ta, tb:
                        (xav_t2_bin_tok(al_sub(op, 2, al_len(op)), ta, tb) if (stringp(ta) and stringp(tb)) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc), xav_t2_air_op_tok(nth(2, rhs), acc)) if ((al_equal(op, "l.fadd") or
                        al_equal(op, "l.fsub") or
                        al_equal(op, "l.fmul") or
                        al_equal(op, "l.fdiv") or
                        al_equal(op, "l.fmin") or
                        al_equal(op, "l.fmax")) and
                    (n >= 3)) else ((
                    lambda ta:
                        (("(fneg " + ta + ")") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc)) if (al_equal(op, "l.fneg") and (n >= 2)) else ((
                    lambda ta, tag:
                        ((tag + ta + ")") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc), ("(fsqrt " if al_equal(op, "l.fsqrt") else ("(ffloor " if al_equal(op, "l.ffloor") else ("(fceil " if al_equal(op, "l.fceil") else "(ftrunc ")))) if ((al_equal(op, "l.fsqrt") or
                        al_equal(op, "l.ffloor") or
                        al_equal(op, "l.fceil") or
                        al_equal(op, "l.ftrunc")) and
                    (n >= 2)) else ((
                    lambda ta:
                        (("(i2f " + ta + ")") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc)) if ((al_equal(op, "l.cvt.f64.i64") or al_equal(op, "l.i64.to.f64")) and (n >= 2)) else ("clo:self" if al_equal(op, "l.clo.self") else ((
                    lambda ta:
                        (("(load " + ta + " 3)") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc)) if (al_equal(op, "h.f64.unbox") and (n >= 2)) else ((
                    lambda ta:
                        (("(load " + ta + " 3)") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(2, rhs), acc)) if (al_equal(op, "call.rt") and
                    (n >= 3) and
                    al_equal(xav_t2_air_call_name(nth(1, rhs)), "rt_f64_unbox")) else ((
                    lambda ta:
                        (
                            ("(load " + ta + " " + str(nth(1, nth(3, rhs))) + ")")
                            if (stringp(ta) and
                                (al_truthy(hclean) or al_truthy(xav_t2_air_f64_unbox_load_p(rhs, f64v1)) or (ta in pc)))
                            else None
                        )
                )(xav_t2_air_op_tok(nth(2, rhs), acc)) if (al_equal(op, "l.load") and
                    (n >= 4) and
                    pairp(nth(3, rhs)) and
                    al_equal(xav_air_id(head(nth(3, rhs))), "i") and
                    al_truthy(fixnump(nth(1, nth(3, rhs))))) else ((
                    lambda ta:
                        (("(f32tof64 " + ta + ")") if stringp(ta) else None)
                )(xav_t2_air_op_tok(nth(1, rhs), acc)) if ((al_equal(op, "l.cvt.f64.f32") or al_equal(op, "l.f32.to.f64")) and (n >= 2)) else None)))))))))))))
                return xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), (map_put(acc, vid, tok) if stringp(tok) else acc), ccnt, f64v1, hc1, pc1, us)

# Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map.
# local
def xav_t2_parse_rodata_rows(rows, acc):
    if (not pairp(rows)):
        return acc
    else:
        r = head(rows)
        return xav_t2_parse_rodata_rows(tail(rows), (
            map_put(acc, nth(0, r), str(nth(1, r)))
            if (pairp(r) and al_num_eq(xav_list_len(r), 2) and stringp(nth(0, r)) and numberp(nth(1, r)))
            else acc
        ))

# Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`.
# local
def xav_t2_rodata_map(ev):
    ro = xav_t2_find_ev_sec(ev, "rodata")
    if pairp(ro):
        return xav_t2_parse_rodata_rows(tail(ro), {})
    else:
        return {}

# True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards).
# local
def xav_t2_tok_match_p(tok, exp_tok: str) -> bool:
    return (stringp(tok) and al_equal(tok, exp_tok))

# Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`.
# local
def xav_t2_inval_mask(mask: int, r: int, nreg: int, pfx: str, tok: str, tmap):
    if (al_num_eq(mask, 0) or (r >= nreg)):
        return tmap
    elif (not al_num_eq((mask & 1), 0)):
        return xav_t2_inval_mask((mask >> 1), al_wrap((r + 1)), nreg, pfx, tok, map_put(tmap, (pfx + str(r)), tok))
    else:
        return xav_t2_inval_mask((mask >> 1), al_wrap((r + 1)), nreg, pfx, tok, tmap)

# True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops).
# local
def xav_t2_x64_nowrite_op_p(op) -> bool:
    return (
        (lambda __xar_k: (True if al_equal(__xar_k, 0) or al_equal(__xar_k, 3) or al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 9) or al_equal(__xar_k, 10) or al_equal(__xar_k, 13) or al_equal(__xar_k, 17) or al_equal(__xar_k, 18) or al_equal(__xar_k, 20) or al_equal(__xar_k, 21) or al_equal(__xar_k, 22) or al_equal(__xar_k, 28) or al_equal(__xar_k, 39) or al_equal(__xar_k, 41) or al_equal(__xar_k, 43) or al_equal(__xar_k, 45) or al_equal(__xar_k, 46) or al_equal(__xar_k, 47) or al_equal(__xar_k, 48) or al_equal(__xar_k, 49) or al_equal(__xar_k, 50) or al_equal(__xar_k, 51) or al_equal(__xar_k, 59) or al_equal(__xar_k, 60) or al_equal(__xar_k, 71) or al_equal(__xar_k, 75) or al_equal(__xar_k, 91) or al_equal(__xar_k, 96) or al_equal(__xar_k, 98) or al_equal(__xar_k, 105) or al_equal(__xar_k, 107) or al_equal(__xar_k, 115) or al_equal(__xar_k, 122) or al_equal(__xar_k, 128) or al_equal(__xar_k, 136) or al_equal(__xar_k, 142) or al_equal(__xar_k, 144) or al_equal(__xar_k, 150) or al_equal(__xar_k, 151) or al_equal(__xar_k, 178) or al_equal(__xar_k, 186) or al_equal(__xar_k, 188) or al_equal(__xar_k, 190) or al_equal(__xar_k, 191) or al_equal(__xar_k, 211) or al_equal(__xar_k, 248) or al_equal(__xar_k, 267) else None))(op)
        if al_truthy(fixnump(op))
        else None
    )

# Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
# both `g:dst` and `f:dst`).
# local
def xav_t2_step_tok_x64_default(ins, idx: int, tmap):
    _rm, wm, _xr, xw = xav_amir_rw_masks(ins)
    tok = ("inst:" + str(idx))
    if ((not al_num_eq(wm, 0)) or (not al_num_eq(xw, 0))):
        return xav_t2_inval_mask(xw, 0, 16, "f:", tok, xav_t2_inval_mask(wm, 0, 16, "g:", tok, tmap))
    elif ((not al_truthy(xav_t2_x64_nowrite_op_p(head(ins)))) and
        (xav_list_len(ins) >= 2) and
        al_truthy(fixnump(nth(1, ins)))):
        d = str(nth(1, ins))
        return map_put(map_put(tmap, ("g:" + d), tok), ("f:" + d), tok)
    else:
        return tmap

# Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
# or `nil` when unknown.
# local
def xav_t2_x64_base_fp_off(base: int, tmap):
    if al_num_eq(base, 5):
        return 0
    elif al_num_eq(base, 4):
        if ("sp" in tmap):
            return xav_t2_parse_fp_off(tmap.get("sp"))
        else:
            return None
    else:
        bk = ("g:" + str(base))
        if (bk in tmap):
            return xav_t2_parse_fp_off(tmap.get(bk))
        else:
            return None

# True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
# `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
# local
def xav_t2_heap_base_tok_p(tok) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(tok, "param:"),
            lambda: al_or(
                xav_str_starts_with_p(tok, "call:"),
                lambda: al_or(
                    xav_str_starts_with_p(tok, "rtcall:"),
                    lambda: al_or(
                        xav_str_starts_with_p(tok, "(load "),
                        lambda: al_or(
                            xav_str_starts_with_p(tok, "(phi "),
                            lambda: al_or(xav_str_starts_with_p(tok, "rodata:"), lambda: al_equal(tok, "clo:self"))
                        )
                    )
                )
            )
        )
        if stringp(tok)
        else None
    )

# True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token.
# local
def xav_t2_fresh_alloc_tok_p(tok) -> bool:
    return (xav_str_starts_with_p(tok, "rtcall:rt_alloc") if stringp(tok) else None)

# Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`.
# local
def xav_t2_parse_tc_off(tok):
    if (stringp(tok) and (al_len(tok) > 7) and al_truthy(string_eq_at(tok, 0, "tc:off:"))):
        return al_int(al_sub(tok, 7, al_len(tok)))
    else:
        return None

# Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`.
# local
def xav_t2_parse_imm_fx(tok):
    if (stringp(tok) and (al_len(tok) > 4) and al_truthy(string_eq_at(tok, 0, "imm:"))):
        v = string_to_number(al_sub(tok, 4, al_len(tok)))
        if (al_truthy(fixnump(v)) and (v >= -1073741824) and (v <= 1073741824)):
            return v
        else:
            return None
    else:
        return None

# Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
# into `"tc:catch"`, or return `nil`.
# local
def xav_t2_tc_add(tok, delta: int):
    if (al_equal(tok, "tc:catch") and (delta >= 0)):
        return "tc:catch"
    else:
        d = xav_t2_parse_tc_off(tok)
        if (not al_truthy(fixnump(d))):
            return None
        else:
            no = al_wrap((d + delta))
            if (no >= 8704):
                return "tc:catch"
            elif (no >= 0):
                return ("tc:off:" + str(no))
            else:
                return None

# Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
# advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
# local
def xav_t2_x64_step_addsub(op: int, dst: int, imm: int, idx: int, tmap):
    delta = (al_wrap((0 - imm)) if al_num_eq(op, 12) else imm)
    if al_num_eq(dst, 4):
        so = (xav_t2_parse_fp_off(tmap.get("sp")) if ("sp" in tmap) else None)
        if al_truthy(fixnump(so)):
            return map_put(tmap, "sp", ("fp:" + str(al_wrap((so + delta)))))
        else:
            return tmap
    elif al_num_eq(dst, 5):
        return xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:5", ("inst:" + str(idx))), "sp"))
    else:
        dk = ("g:" + str(dst))
        cur = al_map_get_or(tmap, dk, None)
        boff = xav_t2_parse_fp_off(cur)
        tc1 = xav_t2_tc_add(cur, delta)
        if al_truthy(fixnump(boff)):
            return map_put(tmap, dk, ("fp:" + str(al_wrap((boff + delta)))))
        elif stringp(tc1):
            return map_put(tmap, dk, tc1)
        else:
            return map_put(tmap, dk, ("inst:" + str(idx)))

# Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
# (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
# heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
# local
def xav_t2_step_store_x64(ins, idx: int, mkind: int, base: int, disp: int, width: int, tmap):
    op = head(ins)
    boff = (None if al_num_eq(mkind, 7) else xav_t2_x64_base_fp_off(base, tmap))
    bt = (None if al_num_eq(mkind, 7) else al_map_get_or(tmap, ("g:" + str(base)), None))
    t1 = (xav_t2_drop_all_tc(map_keys(tmap), tmap) if al_equal(bt, "tc:catch") else ((
        lambda lo:
            (
                lambda hi:
                    (
                        lambda td:
                            ((
                                lambda sk:
                                    map_put(td, ("m:" + str(lo)), (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
                            )(("g:" + str(nth(3, ins)))) if (al_equal(op, 3) and
                                al_num_eq(width, 8) and
                                (xav_list_len(ins) >= 4) and
                                al_truthy(fixnump(nth(3, ins)))) else ((
                                lambda sk:
                                    map_put(td, ("m:" + str(lo)), (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
                            )(("f:" + str(nth(3, ins)))) if (al_equal(op, 96) and
                                al_num_eq(width, 8) and
                                (xav_list_len(ins) >= 4) and
                                al_truthy(fixnump(nth(3, ins)))) else (map_put(td, ("m:" + str(lo)), ("imm:" + str(nth(3, ins)))) if (al_equal(op, 142) and
                                al_num_eq(width, 8) and
                                (xav_list_len(ins) >= 4) and
                                al_truthy(fixnump(nth(3, ins))) and
                                (nth(3, ins) >= -2147483648) and
                                (nth(3, ins) <= 2147483647)) else td)))
                    )(xav_t2_drop_mem_overlap(map_keys(tmap), lo, hi, tmap))
            )(al_wrap((lo + (width if (width > 0) else 8))))
    )(al_wrap((boff + disp))) if al_truthy(fixnump(boff)) else (xav_t2_drop_all_mem(map_keys(tmap), tmap) if ((not al_num_eq(mkind, 7)) and (al_num_eq(base, 4) or al_num_eq(base, 5))) else ((
        lambda t0:
            (
                lambda ov:
                    (
                        map_del(t0, "f64clean")
                        if (al_truthy(ov) and (not al_truthy(xav_t2_fresh_alloc_tok_p(bt))))
                        else t0
                    )
            )((al_bool((width <= 0)) or (al_bool((disp < 11)) and al_bool((3 < al_wrap((disp + width)))))))
    )(xav_t2_drop_hclean(tmap)) if ((not al_num_eq(mkind, 7)) and al_truthy(xav_t2_heap_base_tok_p(bt))) else xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean"))))))
    if al_num_eq(mkind, 4):
        return xav_t2_step_tok_x64_default(ins, idx, t1)
    else:
        return t1

# Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
# `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
# local
def xav_t2_step_tok_x64(ins, idx: int, rmap, pro_sp, lbl_to_air, tmap):
    if (not pairp(ins)):
        return tmap
    else:
        op = head(ins)
        if al_equal(op, 0):
            return tmap
        elif (al_equal(op, 9) or al_equal(op, 59)):
            tgt = (nth(1, ins) if (al_equal(op, 9) and pairp(tail(ins)) and stringp(nth(1, ins))) else None)
            return xav_t2_step_call_tok("x64", tgt, lbl_to_air, idx, tmap)
        elif ((al_equal(op, 71) or al_equal(op, 150)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins)))):
            return xav_t2_drop_tc_overlap(map_keys(tmap), nth(1, ins), al_wrap((nth(1, ins) + 8)), tmap)
        elif al_equal(ins, [1, 5, 4]):
            return map_put(map_put(tmap, "sp", "fp:0"), "g:5", "fp:0")
        elif (al_equal(op, 1) and
            (xav_list_len(ins) >= 3) and
            al_equal(nth(1, ins), 4) and
            al_truthy(fixnump(nth(2, ins)))):
            boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap)
            if al_truthy(fixnump(boff)):
                return map_put(tmap, "sp", ("fp:" + str(boff)))
            else:
                return map_del(tmap, "sp")
        elif (al_equal(op, 1) and (xav_list_len(ins) >= 3) and al_equal(nth(1, ins), 5)):
            return xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:5", ("inst:" + str(idx))), "sp"))
        elif ((al_equal(op, 12) or al_equal(op, 11)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            return xav_t2_x64_step_addsub(op, nth(1, ins), nth(2, ins), idx, tmap)
        elif (al_equal(op, 18) or al_equal(op, 20)):
            so = (xav_t2_parse_fp_off(tmap.get("sp")) if ("sp" in tmap) else None)
            if al_truthy(fixnump(so)):
                ns = al_wrap((so - 8))
                return map_put(xav_t2_drop_mem_overlap(map_keys(tmap), ns, so, tmap), "sp", ("fp:" + str(ns)))
            else:
                return xav_t2_drop_all_mem(map_keys(tmap), tmap)
        elif (al_equal(op, 19) and (xav_list_len(ins) >= 2) and al_truthy(fixnump(nth(1, ins)))):
            dst = nth(1, ins)
            so = (xav_t2_parse_fp_off(tmap.get("sp")) if ("sp" in tmap) else None)
            t1 = (xav_t2_drop_all_mem(map_keys(tmap), map_del(tmap, "sp")) if al_num_eq(dst, 5) else (map_put(tmap, "sp", ("fp:" + str(al_wrap((so + 8))))) if al_truthy(fixnump(so)) else tmap))
            return map_put(t1, ("g:" + str(dst)), ("inst:" + str(idx)))
        elif (al_equal(op, 54) or al_equal(op, 55) or al_equal(op, 243) or al_equal(op, 244)):
            return xav_t2_step_tok_x64_default(ins, idx, xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean")))
        elif (al_equal(op, 4) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            numberp(nth(2, ins))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), ("imm:" + str(nth(2, ins))))
        elif ((al_equal(op, 24) or al_equal(op, 27) or al_equal(op, 163)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_equal(nth(1, ins), nth(2, ins))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), "imm:0")
        elif (al_equal(op, 168) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_equal(nth(1, ins), nth(2, ins))):
            return map_put(tmap, ("f:" + str(nth(1, ins))), "imm:0")
        elif (al_equal(op, 113) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_equal(nth(2, ins), nth(3, ins))):
            return map_put(tmap, ("f:" + str(nth(1, ins))), "imm:0")
        elif (al_equal(op, 180) and (xav_list_len(ins) >= 3) and al_truthy(fixnump(nth(1, ins)))):
            lbl = xav_t2_lbl_str(nth(2, ins))
            return map_put(tmap, ("f:" + str(nth(1, ins))), (("imm:" + rmap.get(lbl)) if (lbl in rmap) else ("rodata:" + lbl)))
        elif (al_equal(op, 14) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap)
            tc1 = xav_t2_tc_add(al_map_get_or(tmap, ("g:" + str(nth(2, ins))), None), nth(3, ins))
            return map_put(tmap, ("g:" + str(nth(1, ins))), (("fp:" + str(al_wrap((boff + nth(3, ins))))) if al_truthy(fixnump(boff)) else (tc1 if stringp(tc1) else ("inst:" + str(idx)))))
        elif (al_equal(op, 1) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sr = nth(2, ins)
            dk = ("g:" + str(nth(1, ins)))
            if al_num_eq(sr, 5):
                return map_put(tmap, dk, "fp:0")
            elif al_num_eq(sr, 4):
                return map_put(tmap, dk, (tmap.get("sp") if ("sp" in tmap) else ("inst:" + str(idx))))
            else:
                sk = ("g:" + str(sr))
                return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif ((al_equal(op, 94) or al_equal(op, 152)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sk = ("f:" + str(nth(2, ins)))
            dk = ("f:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif (al_truthy(fixnump(op)) and
            (((op >= 86) and (op <= 89)) or al_num_eq(op, 184) or al_num_eq(op, 185)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            sk = ("f:" + str(nth(2, ins)))
            ta = (tmap.get(dk) if (dk in tmap) else None)
            tb = (tmap.get(sk) if (sk in tmap) else None)
            bop = ("fadd" if al_num_eq(op, 86) else ("fsub" if al_num_eq(op, 87) else ("fmul" if al_num_eq(op, 88) else ("fdiv" if al_num_eq(op, 89) else ("fmin" if al_num_eq(op, 184) else "fmax")))))
            return map_put(tmap, dk, (xav_t2_bin_tok(bop, ta, tb) if (stringp(ta) and stringp(tb)) else ("inst:" + str(idx))))
        elif ((al_equal(op, 90) or
                (al_equal(op, 262) and
                    (xav_list_len(ins) >= 4) and
                    al_truthy(fixnump(nth(3, ins))) and
                    (nth(3, ins) >= 9) and
                    (nth(3, ins) <= 11))) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            sk = ("f:" + str(nth(2, ins)))
            ta = (tmap.get(sk) if (sk in tmap) else None)
            tag = ("(fsqrt " if al_equal(op, 90) else ("(ffloor " if al_num_eq(nth(3, ins), 9) else ("(fceil " if al_num_eq(nth(3, ins), 10) else "(ftrunc ")))
            return map_put(tmap, dk, ((tag + ta + ")") if stringp(ta) else ("inst:" + str(idx))))
        elif ((al_equal(op, 92) or al_equal(op, 116)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            sk = (("g:" if al_equal(op, 92) else "f:") + str(nth(2, ins)))
            ta = (tmap.get(sk) if (sk in tmap) else None)
            tag = ("(i2f " if al_equal(op, 92) else "(f32tof64 ")
            return map_put(tmap, dk, ((tag + ta + ")") if stringp(ta) else ("inst:" + str(idx))))
        elif ((al_equal(op, 79) or al_equal(op, 259)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sk = ("g:" + str(nth(2, ins)))
            dk = ("f:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif ((al_equal(op, 80) or al_equal(op, 260)) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sk = ("f:" + str(nth(2, ins)))
            dk = ("g:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif (al_equal(op, 70) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            off = nth(2, ins)
            tk = ("tc:" + str(nth(2, ins)))
            dk = ("g:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(tk) if (tk in tmap) else ("tc:catch" if al_num_eq(off, 208) else ("tc:off:0" if al_num_eq(off, 0) else ("inst:" + str(idx))))))
        elif ((al_equal(op, 2) or al_equal(op, 95)) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap)
            bk = ("g:" + str(nth(2, ins)))
            bt = (tmap.get(bk) if (bk in tmap) else None)
            dk = (("f:" if al_equal(op, 95) else "g:") + str(nth(1, ins)))
            if al_truthy(fixnump(boff)):
                mk = ("m:" + str(al_wrap((boff + nth(3, ins)))))
                return map_put(tmap, dk, (tmap.get(mk) if (mk in tmap) else ("inst:" + str(idx))))
            elif (al_truthy(xav_t2_heap_base_tok_p(bt)) and
                (("hclean" in tmap) or
                    (al_num_eq(nth(3, ins), 3) and ("f64clean" in tmap)) or
                    (("pc:" + bt) in tmap))):
                return map_put(tmap, dk, ("(load " + bt + " " + str(nth(3, ins)) + ")"))
            else:
                return map_put(tmap, dk, ("inst:" + str(idx)))
        else:
            mkind, base, disp, width = xav_amir_mem_info(ins)
            if (al_num_eq(mkind, 3) or al_num_eq(mkind, 4) or al_num_eq(mkind, 5) or al_num_eq(mkind, 7)):
                return xav_t2_step_store_x64(ins, idx, mkind, base, disp, width, tmap)
            else:
                return xav_t2_step_tok_x64_default(ins, idx, tmap)

# Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid.
# local
def xav_t2_u16_mult(sh: int):
    if al_num_eq(sh, 0):
        return 1
    elif (al_num_eq(sh, 1) or al_num_eq(sh, 16)):
        return 65536
    elif (al_num_eq(sh, 2) or al_num_eq(sh, 32)):
        return 4294967296
    elif (al_num_eq(sh, 3) or al_num_eq(sh, 48)):
        return 281474976710656
    else:
        return 0

# Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer.
# local
def xav_t2_u16_shift(imm: int, sh: int):
    return ((imm & 65535) * xav_t2_u16_mult(sh))

# Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`).
# local
def xav_t2_u16_insert(ov, imm: int, sh: int):
    m = xav_t2_u16_mult(sh)
    if al_equal(m, 0):
        return None
    else:
        old_lane = (al_div(ov, m) % 65536)
        return ((ov - (old_lane * m)) + ((imm & 65535) * m))

# Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`.
# local
def xav_t2_u64_sstr(u) -> str:
    return str(((u - 18446744073709551616) if (u >= 9223372036854775808) else u))

# True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers).
# local
def xav_t2_a64_nowrite_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("tst-i")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("dmb")) or al_equal(__xar_case_k, sym("dsb")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("svc")):
        return True
    else:
        return None

# Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
# and invalidates `g:dst` for GPR-writing ops.
# local
def xav_t2_step_tok_a64_default(ins, idx: int, tmap):
    fm = xav_a64_fp_dest_mask(ins)
    tok = ("inst:" + str(idx))
    if (not al_num_eq(fm, 0)):
        return xav_t2_inval_mask(fm, 0, 32, "f:", tok, tmap)
    elif ((not al_truthy(xav_t2_a64_nowrite_op_p(head(ins)))) and
        (xav_list_len(ins) >= 2) and
        al_truthy(fixnump(nth(1, ins)))):
        return map_put(tmap, ("g:" + str(nth(1, ins))), tok)
    else:
        return tmap

# Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`.
# local
def xav_t2_a64_store_span(ins: list[Any]) -> tuple[bool, int, int, int]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 8)))
    elif al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 4)))
    elif al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 2)))
    elif al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 1)))
    elif al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        o = xav_i3(ins)
        return (True, xav_i2(ins), o, al_wrap((o + 16)))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-pre")):
        o = al_wrap((8 * xav_i4(ins)))
        return (True, xav_i3(ins), o, al_wrap((o + 16)))
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        o = al_wrap((16 * xav_i4(ins)))
        return (True, xav_i3(ins), o, al_wrap((o + 32)))
    else:
        return (None, -1, 0, 0)

# True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`).
# local
def xav_t2_a64_dyn_store_p(ins: list[Any]) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return True
    else:
        return None

# Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`).
# local
def xav_t2_a64_base_fp_off(base: int, tmap):
    if al_num_eq(base, 29):
        return 0
    elif al_num_eq(base, 28):
        return sym("tc")
    elif al_num_eq(base, 31):
        if ("sp" in tmap):
            return xav_t2_parse_fp_off(tmap.get("sp"))
        else:
            return None
    else:
        bk = ("g:" + str(base))
        if (bk in tmap):
            return xav_t2_parse_fp_off(tmap.get(bk))
        else:
            return None

# Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`).
# local
def xav_t2_a64_src_tok(r: int, fp_p: bool, idx: int, tmap) -> str:
    if ((not al_truthy(fp_p)) and al_num_eq(r, 31)):
        return "imm:0"
    else:
        sk = (("f:" if al_truthy(fp_p) else "g:") + str(r))
        if (sk in tmap):
            return tmap.get(sk)
        else:
            return ("inst:" + str(idx))

# Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
# stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
# `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
# base drops ALL `m:*` & `hclean`.
# local
def xav_t2_step_store_a64(ins, idx: int, base: int, lo: int, hi: int, tmap):
    op = head(ins)
    boff = xav_t2_a64_base_fp_off(base, tmap)
    bt = al_map_get_or(tmap, ("g:" + str(base)), None)
    if al_eq(boff, sym("tc")):
        return xav_t2_drop_tc_overlap(map_keys(tmap), lo, hi, tmap)
    elif al_equal(bt, "tc:catch"):
        return xav_t2_drop_all_tc(map_keys(tmap), tmap)
    elif al_truthy(fixnump(boff)):
        elo = al_wrap((boff + lo))
        ehi = al_wrap((boff + hi))
        td = xav_t2_drop_mem_overlap(map_keys(tmap), elo, ehi, tmap)
        if ((al_eq(op, sym("str-x")) or
                al_eq(op, sym("str-d")) or
                al_eq(op, sym("stur-x")) or
                al_eq(op, sym("stur-d"))) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins)))):
            return map_put(td, ("m:" + str(elo)), xav_t2_a64_src_tok(nth(1, ins), (al_eq(op, sym("str-d")) or al_eq(op, sym("stur-d"))), idx, tmap))
        elif ((al_eq(op, sym("stp-off")) or al_eq(op, sym("stp-d-off"))) and
            (xav_list_len(ins) >= 5) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            fp_p = al_eq(op, sym("stp-d-off"))
            t1 = map_put(td, ("m:" + str(elo)), xav_t2_a64_src_tok(nth(1, ins), fp_p, idx, tmap))
            return map_put(t1, ("m:" + str(al_wrap((elo + 8)))), xav_t2_a64_src_tok(nth(2, ins), fp_p, idx, tmap))
        elif (al_eq(op, sym("stp-pre")) and al_num_eq(base, 31)):
            return map_put(td, "sp", ("fp:" + str(elo)))
        else:
            return td
    elif (al_num_eq(base, 29) or al_num_eq(base, 31)):
        return xav_t2_drop_all_mem(map_keys(tmap), tmap)
    elif ((not al_num_eq(base, 28)) and al_truthy(xav_t2_heap_base_tok_p(bt))):
        t0 = xav_t2_drop_hclean(tmap)
        if ((lo < 11) and (3 < hi) and (not al_truthy(xav_t2_fresh_alloc_tok_p(bt)))):
            return map_del(t0, "f64clean")
        else:
            return t0
    else:
        return xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean"))

# Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
# offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
# local
def xav_t2_a64_step_addsub_i(op, dst: int, src: int, imm: int, idx: int, tmap):
    delta = (al_wrap((0 - imm)) if al_eq(op, sym("sub-i")) else imm)
    boff = xav_t2_a64_base_fp_off(src, tmap)
    if al_num_eq(dst, 29):
        return xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:29", ("inst:" + str(idx))), "sp"))
    elif al_truthy(fixnump(boff)):
        tok = ("fp:" + str(al_wrap((boff + delta))))
        if al_num_eq(dst, 31):
            return map_put(tmap, "sp", tok)
        else:
            return map_put(tmap, ("g:" + str(dst)), tok)
    elif al_eq(boff, sym("tc")):
        tc1 = xav_t2_tc_add("tc:off:0", delta)
        return map_put(tmap, ("g:" + str(dst)), (tc1 if stringp(tc1) else ("inst:" + str(idx))))
    else:
        tc1 = xav_t2_tc_add(al_map_get_or(tmap, ("g:" + str(src)), None), delta)
        return map_put(tmap, ("g:" + str(dst)), (tc1 if stringp(tc1) else ("inst:" + str(idx))))

# Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`.
# local
def xav_t2_a64_step_addsub_r(op, dst: int, s1: int, s2: int, idx: int, tmap):
    if al_num_eq(dst, 29):
        return xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:29", ("inst:" + str(idx))), "sp"))
    elif al_num_eq(dst, 31):
        return tmap
    else:
        b1 = (None if al_num_eq(s1, 31) else xav_t2_a64_base_fp_off(s1, tmap))
        k2 = xav_t2_parse_imm_fx(("imm:0" if al_num_eq(s2, 31) else al_map_get_or(tmap, ("g:" + str(s2)), None)))
        b2 = (
            xav_t2_a64_base_fp_off(s2, tmap)
            if (al_eq(op, sym("add-r")) and (not al_num_eq(s2, 31)))
            else None
        )
        k1 = (
            xav_t2_parse_imm_fx(("imm:0" if al_num_eq(s1, 31) else al_map_get_or(tmap, ("g:" + str(s1)), None)))
            if al_eq(op, sym("add-r"))
            else None
        )
        dk = ("g:" + str(dst))
        if (al_truthy(fixnump(b1)) and al_truthy(fixnump(k2))):
            return map_put(tmap, dk, ("fp:" + str((al_wrap((b1 - k2)) if al_eq(op, sym("sub-r")) else al_wrap((b1 + k2))))))
        elif (al_truthy(fixnump(b2)) and al_truthy(fixnump(k1))):
            return map_put(tmap, dk, ("fp:" + str(al_wrap((b2 + k1)))))
        else:
            return map_put(tmap, dk, ("inst:" + str(idx)))

# Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
# frame `pro-sp`, and `lbl-to-air`.
# local
def xav_t2_step_tok_a64(ins, idx: int, rmap, pro_sp, lbl_to_air, tmap):
    if (not pairp(ins)):
        return tmap
    else:
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return tmap
        elif (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
            tgt = (nth(1, ins) if (al_eq(op, sym("bl")) and pairp(tail(ins)) and stringp(nth(1, ins))) else None)
            return xav_t2_step_call_tok("a64", tgt, lbl_to_air, idx, tmap)
        elif al_equal(ins, [sym("mov-rr"), 29, 31]):
            return map_put(map_put(tmap, "sp", "fp:0"), "g:29", "fp:0")
        elif al_equal(ins, [sym("mov-rr"), 31, 29]):
            return map_put(tmap, "sp", "fp:0")
        elif (al_eq(op, sym("fmov-di")) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            return map_put(tmap, ("f:" + str(nth(1, ins))), ("imm:" + xav_t2_a64_fmov_imm8_str(nth(2, ins))))
        elif (al_eq(op, sym("v-movi0")) and (xav_list_len(ins) >= 2) and al_truthy(fixnump(nth(1, ins)))):
            return map_put(tmap, ("f:" + str(nth(1, ins))), "imm:0")
        elif (al_eq(op, sym("movz")) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), ("imm:" + xav_t2_u64_sstr(xav_t2_u16_shift(nth(2, ins), nth(3, ins)))))
        elif (al_eq(op, sym("movn")) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), ("imm:" + xav_t2_u64_sstr((18446744073709551615 - xav_t2_u16_shift(nth(2, ins), nth(3, ins))))))
        elif (al_eq(op, sym("movk")) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            dk = ("g:" + str(nth(1, ins)))
            old = (tmap.get(dk) if (dk in tmap) else None)
            if (stringp(old) and (al_len(old) > 4) and al_truthy(string_eq_at(old, 0, "imm:"))):
                ov0 = string_to_number(al_sub(old, 4, al_len(old)))
                ov = ((ov0 + 18446744073709551616) if (ov0 < 0) else ov0)
                nv = xav_t2_u16_insert(ov, nth(2, ins), nth(3, ins))
                return map_put(tmap, dk, (("inst:" + str(idx)) if (nv is None) else ("imm:" + xav_t2_u64_sstr(nv))))
            else:
                return map_put(tmap, dk, ("inst:" + str(idx)))
        elif ((al_eq(op, sym("adrp")) or al_eq(op, sym("adr-lbl"))) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins)))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), ("rodata:" + xav_t2_lbl_str(nth(2, ins))))
        elif (al_eq(op, sym("add-lo12")) and (xav_list_len(ins) >= 4) and al_truthy(fixnump(nth(1, ins)))):
            return map_put(tmap, ("g:" + str(nth(1, ins))), ("rodata:" + xav_t2_lbl_str(nth(3, ins))))
        elif (al_eq(op, sym("mov-rr")) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sr = nth(2, ins)
            dk = ("g:" + str(nth(1, ins)))
            if al_num_eq(sr, 29):
                return map_put(tmap, dk, "fp:0")
            elif al_num_eq(sr, 31):
                return map_put(tmap, dk, al_map_get_or(tmap, "sp", ("inst:" + str(idx))))
            else:
                sk = ("g:" + str(sr))
                return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif ((al_eq(op, sym("fmov-dd")) or al_eq(op, sym("v-mov"))) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sk = ("f:" + str(nth(2, ins)))
            dk = ("f:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif (al_eq(op, sym("fmov-dx")) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            sk = ("g:" + str(nth(2, ins)))
            return map_put(tmap, dk, ("imm:0" if al_num_eq(nth(2, ins), 31) else (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx)))))
        elif (al_eq(op, sym("fmov-xd")) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            sk = ("f:" + str(nth(2, ins)))
            dk = ("g:" + str(nth(1, ins)))
            return map_put(tmap, dk, (tmap.get(sk) if (sk in tmap) else ("inst:" + str(idx))))
        elif ((al_eq(op, sym("fadd-d")) or
                al_eq(op, sym("fsub-d")) or
                al_eq(op, sym("fmul-d")) or
                al_eq(op, sym("fdiv-d")) or
                al_eq(op, sym("fmin-d")) or
                al_eq(op, sym("fmax-d"))) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            ta = (tmap.get(("f:" + str(nth(2, ins)))) if (("f:" + str(nth(2, ins))) in tmap) else None)
            tb = (tmap.get(("f:" + str(nth(3, ins)))) if (("f:" + str(nth(3, ins))) in tmap) else None)
            bop = ("fadd" if al_eq(op, sym("fadd-d")) else ("fsub" if al_eq(op, sym("fsub-d")) else ("fmul" if al_eq(op, sym("fmul-d")) else ("fdiv" if al_eq(op, sym("fdiv-d")) else ("fmin" if al_eq(op, sym("fmin-d")) else "fmax")))))
            return map_put(tmap, dk, (xav_t2_bin_tok(bop, ta, tb) if (stringp(ta) and stringp(tb)) else ("inst:" + str(idx))))
        elif ((al_eq(op, sym("fneg-d")) or
                al_eq(op, sym("fsqrt-d")) or
                al_eq(op, sym("frintm-d")) or
                al_eq(op, sym("frintp-d")) or
                al_eq(op, sym("frintz-d")) or
                al_eq(op, sym("fcvt-ds")) or
                al_eq(op, sym("scvtf-dx"))) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins)))):
            dk = ("f:" + str(nth(1, ins)))
            sk = (("g:" if al_eq(op, sym("scvtf-dx")) else "f:") + str(nth(2, ins)))
            ta = ("imm:0" if (al_eq(op, sym("scvtf-dx")) and al_num_eq(nth(2, ins), 31)) else (tmap.get(sk) if (sk in tmap) else None))
            tag = ("(fneg " if al_eq(op, sym("fneg-d")) else ("(fsqrt " if al_eq(op, sym("fsqrt-d")) else ("(ffloor " if al_eq(op, sym("frintm-d")) else ("(fceil " if al_eq(op, sym("frintp-d")) else ("(ftrunc " if al_eq(op, sym("frintz-d")) else ("(i2f " if al_eq(op, sym("scvtf-dx")) else "(f32tof64 "))))))
            return map_put(tmap, dk, ((tag + ta + ")") if stringp(ta) else ("inst:" + str(idx))))
        elif ((al_eq(op, sym("sub-i")) or al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            imm = (al_wrap((nth(3, ins) << 12)) if al_eq(op, sym("add-i12")) else nth(3, ins))
            return xav_t2_a64_step_addsub_i(op, nth(1, ins), nth(2, ins), imm, idx, tmap)
        elif ((al_eq(op, sym("add-r")) or al_eq(op, sym("sub-r"))) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            return xav_t2_a64_step_addsub_r(op, nth(1, ins), nth(2, ins), nth(3, ins), idx, tmap)
        elif ((al_eq(op, sym("ldr-x")) or
                al_eq(op, sym("ldr-d")) or
                al_eq(op, sym("ldur-x")) or
                al_eq(op, sym("ldur-d"))) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            boff = xav_t2_a64_base_fp_off(nth(2, ins), tmap)
            bk = ("g:" + str(nth(2, ins)))
            bt = (tmap.get(bk) if (bk in tmap) else None)
            dk = (("f:" if (al_eq(op, sym("ldr-d")) or al_eq(op, sym("ldur-d"))) else "g:") + str(nth(1, ins)))
            if al_truthy(fixnump(boff)):
                mk = ("m:" + str(al_wrap((boff + nth(3, ins)))))
                return map_put(tmap, dk, (tmap.get(mk) if (mk in tmap) else ("inst:" + str(idx))))
            elif (al_eq(boff, sym("tc")) and (al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x")))):
                off = nth(3, ins)
                tk = ("tc:" + str(nth(3, ins)))
                return map_put(tmap, dk, (tmap.get(tk) if (tk in tmap) else ("tc:catch" if al_num_eq(off, 208) else ("inst:" + str(idx)))))
            elif (al_num_eq(nth(3, ins), 0) and
                stringp(bt) and
                (al_len(bt) > 7) and
                al_truthy(string_eq_at(bt, 0, "rodata:"))):
                lbl = al_sub(bt, 7, al_len(bt))
                return map_put(tmap, dk, (("imm:" + rmap.get(lbl)) if (lbl in rmap) else bt))
            elif (al_truthy(xav_t2_heap_base_tok_p(bt)) and
                (("hclean" in tmap) or
                    (al_num_eq(nth(3, ins), 3) and ("f64clean" in tmap)) or
                    (("pc:" + bt) in tmap))):
                return map_put(tmap, dk, ("(load " + bt + " " + str(nth(3, ins)) + ")"))
            else:
                return map_put(tmap, dk, ("inst:" + str(idx)))
        elif ((al_eq(op, sym("ldp-off")) or al_eq(op, sym("ldp-d-off"))) and
            (xav_list_len(ins) >= 5) and
            al_truthy(fixnump(nth(3, ins))) and
            al_truthy(fixnump(nth(1, ins))) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(4, ins)))):
            boff = xav_t2_a64_base_fp_off(nth(3, ins), tmap)
            pfx = ("f:" if al_eq(op, sym("ldp-d-off")) else "g:")
            if al_truthy(fixnump(boff)):
                d0 = al_wrap((boff + al_wrap((nth(4, ins) * 8))))
                m1 = ("m:" + str(d0))
                m2 = ("m:" + str(al_wrap((d0 + 8))))
                t1 = map_put(tmap, (pfx + str(nth(1, ins))), (tmap.get(m1) if (m1 in tmap) else ("inst:" + str(idx))))
                return map_put(t1, (pfx + str(nth(2, ins))), (tmap.get(m2) if (m2 in tmap) else ("inst:" + str(idx))))
            else:
                return map_put(map_put(tmap, (pfx + str(nth(1, ins))), ("inst:" + str(idx))), (pfx + str(nth(2, ins))), ("inst:" + str(idx)))
        elif al_truthy(xav_t2_a64_dyn_store_p(ins)):
            b = (nth(2, ins) if (xav_list_len(ins) >= 3) else -1)
            bt = (al_map_get_or(tmap, ("g:" + str(b)), None) if al_truthy(fixnump(b)) else None)
            t1 = (
                map_del(xav_t2_drop_hclean(tmap), "f64clean")
                if (al_truthy(fixnump(b)) and
                    (not al_num_eq(b, 29)) and
                    (not al_num_eq(b, 31)) and
                    (not al_num_eq(b, 28)) and
                    al_truthy(xav_t2_heap_base_tok_p(bt)))
                else xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean"))
            )
            return xav_t2_step_tok_a64_default(ins, idx, t1)
        else:
            is_st, base, lo, hi = xav_t2_a64_store_span(ins)
            if al_truthy(is_st):
                return xav_t2_step_store_a64(ins, idx, base, lo, hi, tmap)
            else:
                return xav_t2_step_tok_a64_default(ins, idx, tmap)

# True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`).
# local
def xav_t2_cc_key_p(k) -> bool:
    return (
        al_or(
            (string_eq_at(k, 0, "cc:") if (al_len(k) >= 3) else None),
            lambda: (string_eq_at(k, 0, "rcc:") if (al_len(k) >= 4) else None)
        )
        if stringp(k)
        else None
    )

# Poison any `"cc:C"` key present in `m2` that is absent from `m1`.
# local
def xav_t2_tmap_meet_cc2(ks, m1, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_tmap_meet_cc2(tail(ks), m1, (map_put(acc, k, "?") if (al_truthy(xav_t2_cc_key_p(k)) and (not (k in m1))) else acc))

# Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
# `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
# local
def xav_t2_tmap_meet(ks, m1, m2, acc):
    if (not pairp(ks)):
        return xav_t2_tmap_meet_us2(map_keys(m2), m1, m2, xav_t2_tmap_meet_cc2(map_keys(m2), m1, acc))
    else:
        k = head(ks)
        return xav_t2_tmap_meet(tail(ks), m1, m2, (map_put(acc, k, m1.get(k)) if ((k in m2) and al_equal(m1.get(k), m2.get(k))) else (map_put(acc, k, ("!" if (k in m2) else m1.get(k))) if al_truthy(xav_t2_us_key_p(k)) else ((
            lambda j:
                (
                    (
                        lambda a1:
                            (
                                map_put(a1, ("pc:" + j), "1")
                                if (al_truthy(xav_str_starts_with_p(j, "(phi ")) and al_truthy(xav_t2_phi_can_mint_p(m1, m2, j)))
                                else a1
                            )
                    )(map_put(acc, k, j))
                    if stringp(j)
                    else acc
                )
        )(xav_t2_phi_meet(m1.get(k), m2.get(k))) if ((k in m2) and al_truthy(xav_t2_val_key_p(k))) else (map_put(acc, k, "?") if al_truthy(xav_t2_cc_key_p(k)) else acc)))))

# True when token maps `m1` and `m2` have identical keys and equal values.
# local
def xav_t2_tmap_eq_p(ks, m1, m2) -> bool:
    if (not pairp(ks)):
        return True
    elif ((head(ks) in m2) and al_equal(m1.get(head(ks)), m2.get(head(ks)))):
        return xav_t2_tmap_eq_p(tail(ks), m1, m2)
    else:
        return None

# True when AArch64 opcode `op` terminates a basic block.
# local
def xav_t2_a64_term_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`.
# local
def xav_t2_a64_index_loop(imap, idx: int, n: int, cur_s: int, nb: int, prev_term: bool, blks_rev, l2b):
    if (idx >= n):
        b2 = (cons(cons(cur_s, idx), blks_rev) if (idx > cur_s) else blks_rev)
        return (xav_t2_list_to_vec(reverse(b2)), l2b)
    else:
        ins = al_vec_ref(imap, idx)
        op = (head(ins) if pairp(ins) else None)
        is_lbl = al_eq(op, sym("lbl"))
        split = ((is_lbl if al_truthy(is_lbl) else prev_term) if (idx > cur_s) else None)
        blks1 = (cons(cons(cur_s, idx), blks_rev) if al_truthy(split) else blks_rev)
        ns = (idx if al_truthy(split) else cur_s)
        nb1 = (al_wrap((nb + 1)) if al_truthy(split) else nb)
        l2b1 = (
            map_put(l2b, xav_lbl_key(nth(1, ins)), nb1)
            if (al_truthy(is_lbl) and pairp(tail(ins)))
            else l2b
        )
        return xav_t2_a64_index_loop(imap, al_wrap((idx + 1)), n, ns, nb1, xav_t2_a64_term_p(op), blks1, l2b1)

# Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`.
# local
def xav_t2_a64_jtbl_map(jtbls, acc):
    if (not pairp(jtbls)):
        return acc
    else:
        jt = head(jtbls)
        return xav_t2_a64_jtbl_map(tail(jtbls), (map_put(acc, head(jt), tail(jt)) if (pairp(jt) and stringp(head(jt))) else acc))

# Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil.
# local
def xav_t2_a64_find_jtbl(imap, s: int, i: int, jtbl_m):
    if (i < s):
        return None
    else:
        ins = al_vec_ref(imap, i)
        op = (head(ins) if pairp(ins) else None)
        lbl = (xav_air_id(nth(2, ins)) if ((al_eq(op, sym("adrp")) or al_eq(op, sym("adr-lbl"))) and (xav_list_len(ins) >= 3)) else (xav_air_id(nth(3, ins)) if (al_eq(op, sym("add-lo12")) and (xav_list_len(ins) >= 4)) else None))
        if (stringp(lbl) and (lbl in jtbl_m)):
            return jtbl_m.get(lbl)
        else:
            return xav_t2_a64_find_jtbl(imap, s, al_wrap((i - 1)), jtbl_m)

# Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`.
# local
def xav_t2_a64_jtbl_succs(slots, l2b, acc):
    if (not pairp(slots)):
        return acc
    else:
        tk = xav_lbl_key(head(slots))
        return xav_t2_a64_jtbl_succs(tail(slots), l2b, (cons(l2b.get(tk), acc) if (tk in l2b) else acc))

# Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`.
# local
def xav_t2_a64_blk_succs(b: int, nb: int, bmap, imap, l2b, jtbl_m):
    rng = al_at(bmap, b)
    s = head(rng)
    e = tail(rng)
    ins0 = al_vec_ref(imap, al_wrap((e - 1)))
    op0 = (head(ins0) if pairp(ins0) else None)
    fall = ([al_wrap((b + 1))] if (al_wrap((b + 1)) < nb) else None)
    __xar_case_k = op0
    if al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
        return None
    elif al_equal(__xar_case_k, sym("b")):
        tk = (xav_lbl_key(nth(1, ins0)) if pairp(tail(ins0)) else None)
        if ((not (tk is None)) and (tk in l2b)):
            return [l2b.get(tk)]
        else:
            return None
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        tgt = (nth(3, ins0) if ((al_eq(op0, sym("tbz")) or al_eq(op0, sym("tbnz"))) and (xav_list_len(ins0) >= 4)) else (nth(2, ins0) if (xav_list_len(ins0) >= 3) else None))
        tk = (None if (tgt is None) else xav_lbl_key(tgt))
        if ((not (tk is None)) and (tk in l2b)):
            return cons(l2b.get(tk), fall)
        else:
            return fall
    elif al_equal(__xar_case_k, sym("br")):
        if (al_len(jtbl_m) > 0):
            slots = xav_t2_a64_find_jtbl(imap, s, al_wrap((e - 2)), jtbl_m)
            if pairp(slots):
                return xav_t2_a64_jtbl_succs(slots, l2b, None)
            else:
                return None
        else:
            return None
    else:
        return fall

# Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
# `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
# local
def xav_t2_inst_addr_blk(arch: str, ins, l2b) -> int:
    if (not (pairp(ins) and (xav_list_len(ins) >= 3))):
        return -1
    elif al_equal(arch, "a64"):
        if (al_eq(head(ins), sym("adr-lbl")) or al_eq(head(ins), sym("adr-lbl-add"))):
            k = xav_lbl_key(nth(2, ins))
            if (k in l2b):
                return l2b.get(k)
            else:
                return -1
        else:
            return -1
    elif al_equal(head(ins), 15):
        k = xav_lbl_key(nth(2, ins))
        if (k in l2b):
            return l2b.get(k)
        else:
            return -1
    else:
        return -1

# True when `ins` is a direct or indirect call instruction on `arch`.
# local
def xav_t2_inst_call_p(arch: str, ins) -> bool:
    return (
        (
            (al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr")))
            if al_equal(arch, "a64")
            else (al_equal(head(ins), 9) or al_equal(head(ins), 59))
        )
        if pairp(ins)
        else None
    )

# Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`.
# local
def xav_t2_push_catch_edges(hks, ct, act1, acc):
    if (not pairp(hks)):
        return acc
    else:
        hb = head(hks)
        return xav_t2_push_catch_edges(tail(hks), ct, act1, cons([hb, ct, map_del(act1, hb)], acc))

# Union keys of `m1` into `m2`.
# local
def xav_t2_set_union(ks, m1, m2):
    if (not pairp(ks)):
        return m2
    else:
        k = head(ks)
        return xav_t2_set_union(tail(ks), m1, (m2 if (k in m2) else map_put(m2, k, True)))

# Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
# edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
# local
def xav_t2_step_blk(arch: str, imap, i: int, end: int, l2b, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snap_p: bool, tmap, snaps, act, cedges):
    if (i >= end):
        return (tmap, snaps, act, cedges)
    else:
        snaps1 = (map_put(snaps, i, tmap) if (al_truthy(snap_p) and (i in want_idxs)) else snaps)
        ins = al_vec_ref(imap, i)
        hb = (-1 if al_truthy(snap_p) else xav_t2_inst_addr_blk(arch, ins, l2b))
        act1 = (map_put(act, hb, True) if (hb >= 0) else act)
        cedges1 = (cedges if al_truthy(snap_p) else (cons([hb, xav_t2_catch_keep_tokens(map_keys(tmap), tmap, {}), map_del(act1, hb)], cedges) if (hb >= 0) else (xav_t2_push_catch_edges(map_keys(act1), xav_t2_catch_keep_tokens(map_keys(tmap), tmap, {}), act1, cedges) if ((al_len(act1) > 0) and al_truthy(xav_t2_inst_call_p(arch, ins))) else cedges)))
        t1 = (xav_t2_apply_cdefs(arch, ins, cdefs.get(i), tmap) if (i in cdefs) else (xav_t2_step_tok_a64(ins, i, rmap, pro_sp, lbl_to_air, tmap) if al_equal(arch, "a64") else xav_t2_step_tok_x64(ins, i, rmap, pro_sp, lbl_to_air, tmap)))
        return xav_t2_step_blk(arch, imap, al_wrap((i + 1)), end, l2b, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snap_p, t1, snaps1, act1, cedges1)

# Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
# `(values in-m act-m wl)`.
# local
def xav_t2_tok_meet_succs(succs, out_t, out_act, in_m, act_m, wl):
    if (not pairp(succs)):
        return (in_m, act_m, wl)
    else:
        s = head(succs)
        old_a = al_map_get_or(act_m, s, {})
        new_a = (
            old_a
            if al_num_eq(al_len(out_act), 0)
            else xav_t2_set_union(map_keys(out_act), out_act, old_a)
        )
        a_chg = al_bool((not al_num_eq(al_len(new_a), al_len(old_a))))
        act_m1 = (map_put(act_m, s, new_a) if al_truthy(a_chg) else act_m)
        if (not (s in in_m)):
            return xav_t2_tok_meet_succs(tail(succs), out_t, out_act, map_put(in_m, s, out_t), act_m1, cons(s, wl))
        else:
            old = in_m.get(s)
            j = xav_t2_tmap_meet(map_keys(old), old, out_t, {})
            t_chg = al_bool((not (al_num_eq(al_len(j), al_len(old)) and al_truthy(xav_t2_tmap_eq_p(map_keys(j), j, old)))))
            if (al_truthy(t_chg) or al_truthy(a_chg)):
                return xav_t2_tok_meet_succs(tail(succs), out_t, out_act, (map_put(in_m, s, j) if al_truthy(t_chg) else in_m), act_m1, cons(s, wl))
            else:
                return xav_t2_tok_meet_succs(tail(succs), out_t, out_act, in_m, act_m1, wl)

# Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`.
# local
def xav_t2_tok_meet_cedges(cedges, in_m, act_m, wl):
    if (not pairp(cedges)):
        return (in_m, act_m, wl)
    else:
        ce = head(cedges)
        in_m1, act_m1, wl1 = xav_t2_tok_meet_succs([nth(0, ce)], nth(1, ce), nth(2, ce), in_m, act_m, wl)
        return xav_t2_tok_meet_cedges(tail(cedges), in_m1, act_m1, wl1)

# CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges).
# local
def xav_t2_tok_wl(arch: str, wl, in_m, act_m, nb: int, bmap, imap, llist, l2b, fn_name: str, has_jtbl: bool, jmap, cdefs, rmap, pro_sp, lbl_to_air, fuel: int) -> tuple[bool, str, dict[Any, Any]]:
    if (wl is None):
        return (True, "OK", in_m)
    elif (fuel <= 0):
        return (None, (fn_name + ": Tier-2 token CFG dataflow exceeded step budget"), in_m)
    else:
        b = head(wl)
        br = al_at(bmap, b)
        t0 = in_m.get(b)
        a0 = al_map_get_or(act_m, b, {})
        out_t, _sn, out_a, cedges = xav_t2_step_blk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, pro_sp, lbl_to_air, None, None, t0, None, a0, None)
        in_mc, act_mc, wlc = xav_t2_tok_meet_cedges(cedges, in_m, act_m, tail(wl))
        if al_equal(arch, "a64"):
            succs = xav_t2_a64_blk_succs(b, nb, bmap, imap, l2b, jmap)
            in_m1, act_m1, wl1 = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc)
            return xav_t2_tok_wl(arch, wl1, in_m1, act_m1, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((fuel - 1)))
        else:
            succs, _ij, err, _dt = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap)
            if (not (err is None)):
                return (None, (fn_name + ": Tier-2 token CFG error: " + err), in_m)
            else:
                in_m1, act_m1, wl1 = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc)
                return xav_t2_tok_wl(arch, wl1, in_m1, act_m1, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((fuel - 1)))

# Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`.
# local
def xav_t2_snap_blocks(arch: str, b: int, nb: int, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snaps):
    if (b >= nb):
        return snaps
    elif (not (b in in_m)):
        return xav_t2_snap_blocks(arch, al_wrap((b + 1)), nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snaps)
    else:
        br = al_at(bmap, b)
        _out, snaps1, _oa, _ce = xav_t2_step_blk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, True, in_m.get(b), snaps, {}, None)
        return xav_t2_snap_blocks(arch, al_wrap((b + 1)), nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snaps1)

# Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`.
# local
def xav_t2_run_tokens_cfg(arch: str, fn_name: str, fent, imap, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, tmap0) -> tuple[bool, str, dict[Any, Any]]:
    n = al_len(imap)
    if (n <= 0):
        return (True, "OK", {})
    elif al_equal(arch, "a64"):
        bmap, l2b = xav_t2_a64_index_loop(imap, 0, n, 0, 0, None, None, {})
        nb = al_len(bmap)
        jtbls = (nth(5, fent) if (xav_list_len(fent) >= 6) else None)
        jmap = xav_t2_a64_jtbl_map(jtbls, {})
        ok, msg, in_m = xav_t2_tok_wl("a64", [0], map_put({}, 0, tmap0), {}, nb, bmap, imap, None, l2b, fn_name, None, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((128 + al_wrap((nb * 32)))))
        if (not al_truthy(ok)):
            return (None, msg, {})
        else:
            return (True, "OK", xav_t2_snap_blocks("a64", 0, nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, {}))
    else:
        ix = xav_index_fn(nth(4, fent))
        bmap = nth(2, ix)
        nb = nth(3, ix)
        l2b = nth(4, ix)
        llist = nth(5, ix)
        has_jtbl = (al_bool((xav_list_len(fent) >= 6)) and pairp(nth(5, fent)))
        jmap = (
            (
                lambda jok, _je, jm, _cl:
                    (jm if al_truthy(jok) else {})
            )(*(xav_amir_build_jtbl_map(nth(5, fent), l2b, fn_name, {}, {})))
            if al_truthy(has_jtbl)
            else {}
        )
        ok, msg, in_m = xav_t2_tok_wl("x64", [0], map_put({}, 0, tmap0), {}, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((128 + al_wrap((nb * 32)))))
        if (not al_truthy(ok)):
            return (None, msg, {})
        else:
            return (True, "OK", xav_t2_snap_blocks("x64", 0, nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, {}))

# Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting.
# local
def xav_t2_collect_store_idxs(recs, acc):
    if (not pairp(recs)):
        return acc
    else:
        rec = head(recs)
        return xav_t2_collect_store_idxs(tail(recs), (
            xav_t2_collect_slot_idxs(tail(tail(tail(rec))), acc)
            if (pairp(rec) and (xav_list_len(rec) >= 3))
            else acc
        ))

# Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`.
# local
def xav_t2_collect_slot_idxs(slots, acc):
    if (not pairp(slots)):
        return acc
    else:
        s = head(slots)
        return xav_t2_collect_slot_idxs(tail(slots), (
            map_put(acc, nth(2, s), True)
            if (pairp(s) and al_num_eq(xav_list_len(s), 3) and al_truthy(fixnump(nth(2, s))))
            else acc
        ))

# Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
# value-token snapshots `snaps`.
# local
def xav_t2_check_one_call(arch: str, fn_name: str, rec, ac, imap, n: int, out_bytes: int, pset, snaps, used_c, used_s):
    if (not (pairp(rec) and
        (xav_list_len(rec) >= 3) and
        al_truthy(fixnump(nth(0, rec))) and
        al_truthy(fixnump(nth(2, rec))))):
        return (None, (fn_name + ": malformed tier2-v1 call record"), used_c, used_s)
    else:
        cidx = nth(0, rec)
        clbl = xav_air_id(nth(1, rec))
        mc = nth(2, rec)
        slots = tail(tail(tail(rec)))
        cins = (al_vec_ref(imap, cidx) if ((cidx >= 0) and (cidx < n)) else None)
        mir_tgt = (xav_air_id(nth(1, cins)) if (al_equal(arch, "a64") and pairp(cins) and al_eq(head(cins), sym("bl")) and pairp(tail(cins))) else (xav_air_id(nth(1, cins)) if ((not al_equal(arch, "a64")) and pairp(cins) and al_equal(head(cins), 9) and pairp(tail(cins))) else None))
        if ((cidx < 0) or (cidx >= n)):
            return (None, (fn_name + ": tier2-v1 call index out of bounds"), used_c, used_s)
        elif (cidx in used_c):
            return (None, (fn_name + "@" + str(cidx) + ": duplicate tier2-v1 call record"), used_c, used_s)
        elif (mir_tgt is None):
            return (None, (fn_name + "@" + str(cidx) + ": tier2-v1 call index is not a direct call"), used_c, used_s)
        elif (not al_equal(clbl, mir_tgt)):
            return (None, (fn_name + "@" + str(cidx) + ": tier2-v1 callee '" + clbl + "' disagrees with MIR target '" + mir_tgt + "'"), used_c, used_s)
        elif ((not (ac is None)) and (not al_num_eq(mc, nth(1, ac)))):
            return (None, (fn_name + "@" + str(cidx) + ": tier2-v1 M-CALL (" + str(mc) + ") disagrees with AIR-L layout (" + str(nth(1, ac)) + ")"), used_c, used_s)
        elif ((mc <= 0) or (al_wrap((mc * 8)) > out_bytes) or (not al_num_eq(xav_list_len(slots), mc))):
            return (None, (fn_name + "@" + str(cidx) + ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), used_c, used_s)
        else:
            ok, msg, used_s1 = xav_t2_check_call_slots(arch, fn_name, slots, cidx, mc, (None if (ac is None) else nth(2, ac)), imap, pset, snaps, {}, {}, used_s)
            return (ok, msg, map_put(used_c, cidx, True), used_s1)

# Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks.
# local
def xav_t2_check_call_slots(arch: str, fn_name: str, slots, cidx: int, mc: int, svmap, imap, air_toks, snaps, seen, tok_vids, used):
    if (not pairp(slots)):
        return (True, "OK", used)
    else:
        s = head(slots)
        if (not (pairp(s) and
            al_num_eq(xav_list_len(s), 3) and
            al_truthy(fixnump(nth(0, s))) and
            al_truthy(fixnump(nth(2, s))))):
            return (None, (fn_name + ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), used)
        else:
            j = nth(0, s)
            vid = xav_air_id(nth(1, s))
            sidx = nth(2, s)
            exp_vid = (svmap.get(j) if ((not (svmap is None)) and (j in svmap)) else None)
            src_p = (
                xav_t2_out_store_src(arch, al_vec_ref(imap, sidx), j)
                if ((sidx >= 0) and (sidx < cidx))
                else None
            )
            tmap = (snaps.get(sidx) if (sidx in snaps) else {})
            sk = (
                ""
                if (src_p is None)
                else (("f:" if al_equal(head(src_p), "fp") else "g:") + str(tail(src_p)))
            )
            tok = (tmap.get(sk) if ((al_len(sk) > 0) and (sk in tmap)) else None)
            exp_tok = (air_toks.get(vid) if (vid in air_toks) else None)
            if ((j < 0) or (j >= mc)):
                return (None, (fn_name + ": tier2-v1 call slot index out of range: " + str(j)), used)
            elif (j in seen):
                return (None, (fn_name + ": duplicate Tier-2 store to out slot " + str(j)), used)
            elif (stringp(exp_vid) and (not al_equal(vid, exp_vid))):
                return (None, (fn_name + "@" + str(cidx) + ": slot " + str(j) + " AIR-VID '" + vid + "' disagrees with AIR-L arg '" + exp_vid + "'"), used)
            elif ((sidx < 0) or (sidx >= cidx)):
                return (None, (fn_name + ": Tier-2 store not before its call"), used)
            elif (src_p is None):
                return (None, (fn_name + "@" + str(sidx) + ": instruction is not a Tier-2 store to [sp + 8*J]"), used)
            elif (not al_truthy(xav_t2_no_bar_p(arch, imap, al_wrap((sidx + 1)), cidx))):
                return (None, (fn_name + "@" + str(sidx) + ": sp change or control transfer between Tier-2 store and call"), used)
            elif (not stringp(exp_tok)):
                return (None, (fn_name + "@" + str(sidx) + ": Tier-2 out slot " + str(j) + " has unmodeled AIR value '" + vid + "'"), used)
            elif (not al_truthy(xav_t2_tok_match_p(tok, exp_tok))):
                return (None, (fn_name + "@" + str(sidx) + ": Tier-2 out slot " + str(j) + " stores token '" + (tok if stringp(tok) else "<undef>") + "', expected '" + exp_tok + "' for '" + vid + "'"), used)
            else:
                return xav_t2_check_call_slots(arch, fn_name, tail(slots), cidx, mc, svmap, imap, air_toks, snaps, map_put(seen, j, True), tok_vids, map_put(used, sidx, True))

# Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store.
# local
def xav_t2_check_calls(arch: str, fn_name: str, cs, air_calls, out_bytes: int, tot_bytes: int, imap, pset, snaps):
    if (not (pairp(cs) and al_equal(xav_air_id(head(cs)), "calls"))):
        return (None, (fn_name + ": malformed tier2-v1 calls clause"))
    else:
        recs = tail(cs)
        n = al_len(imap)
        exp_cnt = xav_list_len(air_calls)
        if ((out_bytes > 0) and (tot_bytes < out_bytes)):
            return (None, (fn_name + ": frame tot-bytes smaller than Tier-2 OUT-BYTES"))
        elif (not al_num_eq(xav_list_len(recs), exp_cnt)):
            return (None, (fn_name + ": tier2-v1 calls count (" + str(xav_list_len(recs)) + ") disagrees with derived AIR-L Tier-2 call count (" + str(exp_cnt) + ")"))
        else:
            ok, msg, _uc, used = xav_t2_check_calls_loop(arch, fn_name, recs, air_calls, imap, n, out_bytes, pset, snaps, {}, {})
            if (not al_truthy(ok)):
                return (None, msg)
            else:
                return xav_t2_check_no_stray_out_stores(arch, fn_name, imap, 0, n, out_bytes, used)

# Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`.
# local
def xav_t2_check_calls_loop(arch: str, fn_name: str, recs, acs, imap, n: int, out_bytes: int, pset, snaps, uc, us):
    if (not pairp(recs)):
        return (True, "OK", uc, us)
    else:
        ac = (head(acs) if pairp(acs) else None)
        ok, msg, uc1, us1 = xav_t2_check_one_call(arch, fn_name, head(recs), ac, imap, n, out_bytes, pset, snaps, uc, us)
        if (not al_truthy(ok)):
            return (None, msg, uc1, us1)
        else:
            return xav_t2_check_calls_loop(arch, fn_name, tail(recs), (tail(acs) if pairp(acs) else None), imap, n, out_bytes, pset, snaps, uc1, us1)

# Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
# AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
# local
def xav_t2_check_no_stray_out_stores(arch: str, fn_name: str, imap, i: int, n: int, out_bytes: int, used):
    if ((out_bytes <= 0) or (i >= n)):
        return (True, "OK")
    elif (i in used):
        return xav_t2_check_no_stray_out_stores(arch, fn_name, imap, al_wrap((i + 1)), n, out_bytes, used)
    else:
        ins = al_vec_ref(imap, i)
        prev = (al_vec_ref(imap, al_wrap((i - 1))) if (i > 0) else None)
        a64_tmp_spill = (
            al_equal(arch, "a64") and
            (al_equal(ins, [sym("str-x"), 16, 31, 0]) and al_equal(prev, [sym("sub-i"), 31, 31, 16]))
        )
        hit = (None if (al_truthy(a64_tmp_spill) or (not pairp(ins))) else ((
            lambda is_st, base, lo, hi:
                (
                    (al_bool(al_num_eq(base, 31)) and (al_bool((lo < out_bytes)) and al_bool((hi > 0))))
                    if al_truthy(is_st)
                    else None
                )
        )(*(xav_t2_a64_store_span(ins))) if al_equal(arch, "a64") else (
            lambda mk, base, disp, w:
                (
                    (al_bool(al_num_eq(mk, 3)) or (al_bool(al_num_eq(mk, 4)) or al_bool(al_num_eq(mk, 5)))) and
                    (
                        al_bool(al_num_eq(base, 4)) and
                        (al_bool((disp < out_bytes)) and al_bool((al_wrap((disp + w)) > 0)))
                    )
                )
        )(*(xav_amir_mem_info(ins)))))
        if al_truthy(hit):
            return (None, (fn_name + "@" + str(i) + ": stray store into Tier-2 outgoing stack area"))
        else:
            return xav_t2_check_no_stray_out_stores(arch, fn_name, imap, al_wrap((i + 1)), n, out_bytes, used)

# True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64).
# local
def xav_t2_has_any_call_p(arch: str, imap, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(imap, i)
        if al_truthy((
            (pairp(ins) and (al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr"))))
            if al_equal(arch, "a64")
            else (pairp(ins) and (al_equal(head(ins), 9) or al_equal(head(ins), 59)))
        )):
            return True
        else:
            return xav_t2_has_any_call_p(arch, imap, al_wrap((i + 1)), n)

# Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
# call-free `raw-mv` function (where no dynamic MV call exists).
# local
def xav_t2_check_raw_mv_no_tc(arch: str, fn_name: str, imap, i: int, n: int):
    has_call = xav_t2_has_any_call_p(arch, imap, 0, n)
    return xav_t2_check_raw_mv_no_tc_loop(arch, fn_name, imap, i, n, has_call)

# Tail loop of xav-t2-check-raw-mv-no-tc.
# local
def xav_t2_check_raw_mv_no_tc_loop(arch: str, fn_name: str, imap, i: int, n: int, has_call: bool):
    if (i >= n):
        return (True, "OK")
    else:
        ins = al_vec_ref(imap, i)
        hit = (None if (not pairp(ins)) else ((
            lambda is_st, base, lo, hi:
                (
                    al_bool((not (al_truthy(has_call) and
                        (al_eq(head(ins), sym("str-x")) or al_eq(head(ins), sym("stur-x"))) and
                        al_equal(nth(1, ins), 31) and
                        al_num_eq(lo, 224))))
                    if (al_truthy(is_st) and al_num_eq(base, 28) and (lo < 264) and (hi > 216))
                    else None
                )
        )(*(xav_t2_a64_store_span(ins))) if al_equal(arch, "a64") else ((
            lambda off:
                (
                    lambda reg:
                        (
                            lambda prev:
                                (
                                    lambda zero_clr:
                                        al_bool((not al_truthy(zero_clr)))
                                )((
                                        (al_bool(al_num_eq(off, 224)) and al_equal(prev, [163, reg, reg]))
                                        if al_truthy(has_call)
                                        else None
                                    ))
                        )((al_vec_ref(imap, al_wrap((i - 1))) if (i > 0) else None))
                )(nth(2, ins))
        )(nth(1, ins)) if (al_equal(head(ins), 71) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            (nth(1, ins) < 264) and
            (al_wrap((nth(1, ins) + 8)) > 216)) else (al_bool((not (al_truthy(has_call) and al_num_eq(nth(1, ins), 224) and al_equal(nth(2, ins), 0)))) if (al_equal(head(ins), 150) and
            (xav_list_len(ins) >= 3) and
            al_truthy(fixnump(nth(1, ins))) and
            (nth(1, ins) < 264) and
            (al_wrap((nth(1, ins) + 8)) > 216)) else None))))
        if al_truthy(hit):
            return (None, (fn_name + "@" + str(i) + ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"))
        else:
            return xav_t2_check_raw_mv_no_tc_loop(arch, fn_name, imap, al_wrap((i + 1)), n, has_call)

# True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence.
# local
def xav_t2_air_fn_needs_ev_p(arch: str, afn) -> bool:
    if (afn is None):
        return None
    else:
        parts = xav_t2_air_fn_parts(afn)
        if (parts is None):
            return None
        else:
            attrs = nth(2, parts)
            acalls = xav_t2_scan_air_calls(arch, nth(3, parts), None, 0, None)
            return al_or(
                xav_t2_conv_has_p(attrs, "raw-f64-v2"),
                lambda: al_or(
                    xav_t2_conv_has_p(attrs, "raw-mv"),
                    lambda: (True if pairp(nth(0, acalls)) else nth(2, acalls))
                )
            )

# Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`.
# local
def xav_tier2_verify_bound(arch: str, fent: list[Any], imap, afn, v2_p: bool, has_lmod: bool, lbl_to_air) -> tuple[bool, str]:
    flen = xav_list_len(fent)
    fn_name = (nth(0, fent) if (pairp(fent) and stringp(nth(0, fent))) else "?")
    tot_bytes = (nth(2, fent) if (pairp(fent) and (flen >= 3) and al_truthy(fixnump(nth(2, fent)))) else 0)
    need_t2 = al_or((has_lmod if al_truthy(v2_p) else None), lambda: xav_t2_air_fn_needs_ev_p(arch, afn))
    if ((flen < 7) and al_truthy(need_t2)):
        return (None, (fn_name + ": missing required (ev 1 (tier2-v1 ...)) evidence"))
    elif (flen < 7):
        return (True, "OK")
    else:
        t2 = xav_t2_find_section(nth(6, fent))
        if ((t2 is None) and (not al_truthy(need_t2))):
            return (True, "OK")
        elif (t2 is None):
            return (None, (fn_name + ": (ev 1 ...) evidence missing required (tier2-v1 ...) section"))
        elif (not al_num_eq(xav_list_len(t2), 7)):
            return (None, (fn_name + ": malformed (tier2-v1 ...) section (expected 7 elements)"))
        else:
            sig = nth(1, t2)
            lay_cl = nth(2, t2)
            m_in = nth(3, t2)
            out_b = nth(4, t2)
            ec = nth(5, t2)
            cs = nth(6, t2)
            sig_ok = (
                pairp(sig) and
                (
                    al_bool(al_num_eq(xav_list_len(sig), 4)) and
                    (
                        al_equal(xav_air_id(head(sig)), "sig") and
                        (
                            pairp(nth(1, sig)) and
                            (
                                al_equal(xav_air_id(head(nth(1, sig))), "params") and
                                (pairp(nth(2, sig)) and al_equal(xav_air_id(head(nth(2, sig))), "rets"))
                            )
                        )
                    )
                )
            )
            lay_ok = (
                (
                    (fixnump(out_b) if al_truthy(fixnump(m_in)) else None)
                    if al_equal(xav_air_id(head(lay_cl)), "layout")
                    else None
                )
                if pairp(lay_cl)
                else None
            )
            if (not (al_truthy(sig_ok) and al_truthy(lay_ok))):
                return (None, (fn_name + ": malformed tier2-v1 sig/layout header"))
            elif (afn is None):
                sig_conv = nth(3, sig)
                if ((not al_truthy(has_lmod)) and
                    al_equal(xav_air_id(sig_conv), "legacy") and
                    al_num_eq(m_in, 0) and
                    al_num_eq(out_b, 0)):
                    recomp = xav_t2_recompute_layout(arch, sig_conv, tail(nth(1, sig)))
                    if al_truthy(xav_t2_layout_eq_p(tail(lay_cl), head(recomp))):
                        return (True, "OK")
                    else:
                        return (None, (fn_name + ": tier2-v1 layout disagrees with recomputed signature layout"))
                else:
                    return (None, (fn_name + ": tier2-v1 evidence requires a bound AIR-L function"))
            else:
                parts = xav_t2_air_fn_parts(afn)
                air_preps = nth(0, parts)
                air_rreps = nth(1, parts)
                air_conv = xav_t2_air_conv(nth(2, parts))
                air_blks = nth(3, parts)
                sig_preps = tail(nth(1, sig))
                sig_rreps = tail(nth(2, sig))
                sig_conv = nth(3, sig)
                recomp = xav_t2_recompute_layout(arch, air_conv, air_preps)
                exp_rows = head(recomp)
                exp_min = tail(recomp)
                acalls = xav_t2_scan_air_calls(arch, air_blks, None, 0, None)
                air_call_list = nth(0, acalls)
                exp_ob = xav_t2_bytes(nth(1, acalls))
                pinfo = (
                    None
                    if al_num_eq(exp_min, 0)
                    else xav_t2_in_param_info(nth(2, afn), exp_rows, air_blks, {}, {}, 0)
                )
                slot_m = ({} if (pinfo is None) else nth(0, pinfo))
                live_in = (0 if (pinfo is None) else nth(2, pinfo))
                if (not (al_truthy(xav_t2_reps_eq_p(sig_preps, air_preps)) and
                    al_truthy(xav_t2_reps_eq_p(sig_rreps, air_rreps)) and
                    al_truthy(xav_t2_conv_eq_p(sig_conv, air_conv)))):
                    return (None, (fn_name + ": tier2-v1 sig disagrees with bound AIR-L function header"))
                elif (not al_truthy(xav_t2_layout_eq_p(tail(lay_cl), exp_rows))):
                    return (None, (fn_name + ": tier2-v1 layout disagrees with recomputed signature layout"))
                elif (not al_num_eq(m_in, exp_min)):
                    return (None, (fn_name + ": tier2-v1 M-IN disagrees with recomputed layout"))
                elif al_truthy(nth(2, acalls)):
                    return (None, (fn_name + ": forbidden Tier-2 tailcall in AIR-L"))
                elif (not al_num_eq(out_b, exp_ob)):
                    return (None, (fn_name + ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls"))
                else:
                    raw_mv_p = xav_t2_conv_has_p(air_conv, "raw-mv")
                    need_imap = (
                        True
                        if (m_in > 0)
                        else (
                            True
                            if (out_b > 0)
                            else (
                                True
                                if pairp(air_call_list)
                                else (
                                    raw_mv_p
                                    if al_truthy(raw_mv_p)
                                    else (True if (pairp(cs) and pairp(tail(cs))) else (xav_t2_at_least_p(ec, 4) if pairp(ec) else None))
                                )
                            )
                        )
                    )
                    imap1 = ([] if (not al_truthy(need_imap)) else (imap if vecp(imap) else (
                        lambda ins:
                            (xav_t2_list_to_vec(ins) if pairp(ins) else [])
                    )((nth(4, fent) if (pairp(fent) and (flen >= 5)) else None))))
                    ok1, msg1, cdefs = xav_t2_check_entry(arch, fn_name, ec, m_in, live_in, slot_m, imap1)
                    if (not al_truthy(ok1)):
                        return (None, msg1)
                    else:
                        want_s = (
                            xav_t2_collect_store_idxs(tail(cs), {})
                            if (pairp(cs) and pairp(tail(cs)) and al_equal(xav_air_id(head(cs)), "calls"))
                            else {}
                        )
                        has_ws = al_bool((al_len(want_s) > 0))
                        rmap = (xav_t2_rodata_map(nth(6, fent)) if al_truthy(has_ws) else {})
                        pro_sp = (
                            None
                            if (not al_truthy(has_ws))
                            else xav_t2_prove_frame_sp(arch, imap1, 0, al_len(imap1), None, None, True, None)
                        )
                        tmap0 = (
                            {}
                            if (not al_truthy(has_ws))
                            else xav_t2_seed_entry_tokens(arch, nth(2, afn), exp_rows, map_put(map_put({}, "hclean", "1"), "f64clean", "1"))
                        )
                        ok_s, msg_s, snaps = (
    (True, "OK", {})
    if (not al_truthy(has_ws))
    else xav_t2_run_tokens_cfg(arch, fn_name, fent, imap1, cdefs, rmap, pro_sp, lbl_to_air, want_s, tmap0)
)
                        if (not al_truthy(ok_s)):
                            return (None, msg_s)
                        else:
                            air_toks = (xav_t2_build_air_tokens(nth(2, afn), air_blks) if pairp(air_call_list) else {})
                            ok2, msg2 = xav_t2_check_calls(arch, fn_name, cs, air_call_list, out_b, tot_bytes, imap1, air_toks, snaps)
                            if (not al_truthy(ok2)):
                                return (None, msg2)
                            elif al_truthy(raw_mv_p):
                                return xav_t2_check_raw_mv_no_tc(arch, fn_name, imap1, 0, al_len(imap1))
                            else:
                                return (True, "OK")

# Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place.
# local
# !unique: v: (!vec any)
def xav_t2_fill_vec(xs, v: list[Any], i: int) -> list[Any]:
    if (not pairp(xs)):
        return v
    else:
        return xav_t2_fill_vec(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))

# Convert proper list `xs` into a vector of the same elements in O(N).
# local
def xav_t2_list_to_vec(xs) -> list[Any]:
    n = xav_list_len(xs)
    if (n <= 0):
        return []
    else:
        return xav_t2_fill_vec(xs, ([None] * n), 0)

# Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`).
# local
def xav_t2_raw_mv_val_prefix(rreps, acc: int) -> int:
    if (not pairp(rreps)):
        return acc
    else:
        id = xav_air_id(head(rreps))
        if (al_equal(id, "f64") or al_equal(id, "f32")):
            return xav_t2_raw_mv_val_prefix(tail(rreps), acc)
        elif al_equal(id, "val"):
            return xav_t2_raw_mv_val_prefix(tail(rreps), al_wrap((acc + 1)))
        else:
            return acc

# Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`).
# local
def xav_t2_x64_ret_mask(nv: int) -> int:
    if (nv <= 0):
        return 0
    elif al_num_eq(nv, 1):
        return 1
    elif al_num_eq(nv, 2):
        return 5
    elif al_num_eq(nv, 3):
        return 7
    else:
        return 263

# Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
# local
def xav_t2_x64_entry_gpr_mask(preps, gi: int, acc: int) -> int:
    if ((not pairp(preps)) or (gi >= 6)):
        return acc
    elif (al_truthy(xav_t2_rep_fp_p(head(preps))) or al_truthy(xav_t2_rep_simd_p(head(preps)))):
        return xav_t2_x64_entry_gpr_mask(tail(preps), gi, acc)
    else:
        return xav_t2_x64_entry_gpr_mask(tail(preps), al_wrap((gi + 1)), (acc | al_wrap((1 << (xav_t2_x64_gpr_arg(gi) & 63)))))

# Intersect two frame-slot sets (`disp -> t`).
# local
def xav_t2_set_inter(ks, a, b, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_set_inter(tail(ks), a, b, (map_put(acc, k, True) if (k in b) else acc))

# Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`.
# local
def xav_t2_x64_call_defs(tgt, defs: int, cand, mvmin, rt_p) -> int:
    if al_equal(tgt, "rt_x64_wr_slow"):
        return (defs & 63487)
    elif (stringp(tgt) and (tgt in head(rt_p))):
        return (defs | 1)
    elif (stringp(tgt) and (tgt in tail(rt_p))):
        return ((defs & 65465) | 1)
    elif (stringp(tgt) and al_truthy(xav_str_ends_with_p(tgt, "$f64"))):
        return (defs & 61480)
    else:
        ntgt = (xav_norm_callee_fn(tgt) if stringp(tgt) else None)
        c1 = (cand.get(ntgt) if (stringp(ntgt) and (ntgt in cand)) else 1)
        c2 = (mvmin.get(ntgt) if (stringp(ntgt) and (ntgt in mvmin)) else 1)
        cnv = (c1 if (c1 > c2) else c2)
        return ((defs & 61480) | xav_t2_x64_ret_mask(cnv))

# Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
# block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
# local
def xav_t2_cfg_blk_step(imap, i: int, end: int, need: int, defs: int, slots, cand, mvmin, rt_p) -> tuple[bool, int, dict[Any, Any]]:
    if (i >= end):
        return (True, defs, slots)
    else:
        ins = al_vec_ref(imap, i)
        op = (head(ins) if pairp(ins) else -1)
        if al_equal(op, 21):
            if al_num_eq((defs & need), need):
                return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, slots, cand, mvmin, rt_p)
            else:
                return (None, defs, slots)
        elif al_equal(op, 9):
            tgt = (nth(1, ins) if (pairp(tail(ins)) and stringp(nth(1, ins))) else None)
            d1 = xav_t2_x64_call_defs(tgt, defs, cand, mvmin, rt_p)
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, slots, cand, mvmin, rt_p)
        elif al_equal(op, 59):
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, ((defs & 61480) | 1), slots, cand, mvmin, rt_p)
        elif (al_equal(op, 141) and
            (xav_list_len(ins) >= 2) and
            al_truthy(fixnump(nth(1, ins))) and
            (i > 0) and
            al_truthy((
                lambda prev:
                    (
                        pairp(prev) and
                        (
                            al_equal(head(prev), 140) and
                            (al_bool((xav_list_len(prev) >= 3)) and al_equal(nth(2, prev), nth(1, ins)))
                        )
                    )
            )(al_vec_ref(imap, al_wrap((i - 1)))))):
            dst = nth(1, ins)
            d1 = (defs | al_wrap((1 << (dst & 63))))
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, ({} if al_num_eq(dst, 5) else slots), cand, mvmin, rt_p)
        elif (al_equal(op, 76) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(1, ins), "le") and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins))) and
            (i > 0)):
            dst = nth(2, ins)
            src = nth(3, ins)
            prev = al_vec_ref(imap, al_wrap((i - 1)))
            mv_k = (1 if al_num_eq(dst, 2) else (2 if al_num_eq(dst, 1) else (3 if al_num_eq(dst, 8) else -1)))
            mv_cmov = (
                al_bool((mv_k > 0)) and
                (
                    al_equal(prev, [10, 11, mv_k]) and
                    al_bool((not al_num_eq((defs & al_wrap((1 << (src & 63)))), 0)))
                )
            )
            d1 = ((defs | al_wrap((1 << (dst & 63)))) if al_truthy(mv_cmov) else defs)
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, slots, cand, mvmin, rt_p)
        elif (al_equal(op, 3) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(1, ins), 5) and
            al_truthy(fixnump(nth(2, ins))) and
            al_truthy(fixnump(nth(3, ins)))):
            disp = nth(2, ins)
            src = nth(3, ins)
            known = ((defs | 12304) & 65535)
            src_ok = al_bool((not al_num_eq((known & al_wrap((1 << (src & 63)))), 0)))
            s1 = (map_put(slots, disp, True) if al_truthy(src_ok) else map_del(slots, disp))
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, s1, cand, mvmin, rt_p)
        elif (al_equal(op, 142) and
            (xav_list_len(ins) >= 4) and
            al_equal(nth(1, ins), 5) and
            al_truthy(fixnump(nth(2, ins)))):
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, map_put(slots, nth(2, ins), True), cand, mvmin, rt_p)
        elif (al_equal(op, 2) and
            (xav_list_len(ins) >= 4) and
            al_truthy(fixnump(nth(1, ins))) and
            al_equal(nth(2, ins), 5) and
            al_truthy(fixnump(nth(3, ins)))):
            dst = nth(1, ins)
            disp = nth(3, ins)
            bit = al_wrap((1 << (dst & 63)))
            d1 = ((defs | bit) if (disp in slots) else (defs & (bit ^ 65535)))
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, ({} if al_num_eq(dst, 5) else slots), cand, mvmin, rt_p)
        else:
            rm, wm, _xr, _xw = xav_amir_rw_masks(ins)
            full_w = al_bool((not (al_equal(op, 76) or
                al_equal(op, 140) or
                al_equal(op, 78) or
                al_equal(op, 139) or
                al_equal(op, 53))))
            rm16 = (rm & 65535)
            wm16 = (wm & 65535)
            known = ((defs | 12304) & 65535)
            undef_r = (rm16 & (known ^ 65535))
            d1 = ((defs | wm16) if (al_truthy(full_w) and al_num_eq(undef_r, 0)) else ((defs & (wm16 ^ 65535)) if (not al_num_eq(undef_r, 0)) else defs))
            s1 = ({} if (not al_num_eq((wm & 32), 0)) else slots)
            return xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, s1, cand, mvmin, rt_p)

# Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`.
# local
def xav_t2_cfg_meet_succs(succs, out_defs: int, out_slots, in_m, wl):
    if (not pairp(succs)):
        return (in_m, wl)
    else:
        s = head(succs)
        if (not (s in in_m)):
            return xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, map_put(in_m, s, cons(out_defs, out_slots)), cons(s, wl))
        else:
            old = in_m.get(s)
            od = head(old)
            os = tail(old)
            nd = (od & out_defs)
            ns = xav_t2_set_inter(map_keys(os), os, out_slots, {})
            if (al_num_eq(nd, od) and al_num_eq(al_len(ns), al_len(os))):
                return xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, in_m, wl)
            else:
                return xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, map_put(in_m, s, cons(nd, ns)), cons(s, wl))

# Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`.
# local
def xav_t2_cfg_wl(wl, in_m, need: int, nb: int, bmap, imap, llist, l2b, fn_name: str, has_jtbl: bool, jmap, cand, mvmin, rt_p, fuel: int) -> bool:
    if (wl is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        b = head(wl)
        br = al_at(bmap, b)
        st0 = in_m.get(b)
        ok, out_d, out_s = xav_t2_cfg_blk_step(imap, head(br), tail(br), need, head(st0), tail(st0), cand, mvmin, rt_p)
        if (not al_truthy(ok)):
            return None
        else:
            succs, _ij, err, _dt = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap)
            if (not (err is None)):
                return None
            else:
                in_m1, wl1 = xav_t2_cfg_meet_succs(succs, out_d, out_s, in_m, tail(wl))
                return xav_t2_cfg_wl(wl1, in_m1, need, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cand, mvmin, rt_p, al_wrap((fuel - 1)))

# Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
# into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
# local
def xav_t2_seed_x64_addr_blks(imap, i: int, n: int, l2b, in_m, wl):
    if (i >= n):
        return (in_m, wl)
    else:
        ins = al_vec_ref(imap, i)
        hb = xav_t2_inst_addr_blk("x64", ins, l2b)
        if ((hb >= 0) and (not (hb in in_m))):
            return xav_t2_seed_x64_addr_blks(imap, al_wrap((i + 1)), n, l2b, map_put(in_m, hb, cons(0, {})), cons(hb, wl))
        else:
            return xav_t2_seed_x64_addr_blks(imap, al_wrap((i + 1)), n, l2b, in_m, wl)

# Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
# return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
# local
def xav_t2_x64_ret_paths_ok_p(fn_name: str, fe, nv: int, entry_m: int, icache, cand, mvmin, rt_p) -> bool:
    idx_res = (icache.get(fn_name) if ((not (icache is None)) and (fn_name in icache)) else None)
    if (idx_res is None):
        return None
    else:
        imap = nth(1, idx_res)
        bmap = nth(2, idx_res)
        nb = nth(3, idx_res)
        l2b = nth(4, idx_res)
        llist = nth(5, idx_res)
        has_jtbl = (al_bool((xav_list_len(fe) >= 6)) and pairp(nth(5, fe)))
        jmap = (
            (
                lambda jok, _je, jm, _cl:
                    (jm if al_truthy(jok) else {})
            )(*(xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, {}, {})))
            if al_truthy(has_jtbl)
            else {}
        )
        need = xav_t2_x64_ret_mask(nv)
        if (nb <= 0):
            return None
        else:
            in_m0, wl0 = xav_t2_seed_x64_addr_blks(imap, 0, al_len(imap), l2b, map_put({}, 0, cons(entry_m, {})), [0])
            return xav_t2_cfg_wl(wl0, in_m0, need, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cand, mvmin, rt_p, al_wrap((64 + al_wrap((nb * 16)))))

# Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`.
# local
def xav_t2_seed_mvmin_cands(fents, pos_afns, fmap, cand, meta):
    if (not pairp(fents)):
        return (cand, meta)
    else:
        fe = head(fents)
        pos_afn = (head(pos_afns) if pairp(pos_afns) else None)
        fn_name = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else None)
        if (not stringp(fn_name)):
            return xav_t2_seed_mvmin_cands(tail(fents), (tail(pos_afns) if pairp(pos_afns) else None), fmap, cand, meta)
        else:
            ok, _msg, afn = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, True)
            parts = (xav_t2_air_fn_parts(afn) if (al_truthy(ok) and (not (afn is None))) else None)
            air_conv = ("legacy" if (parts is None) else xav_t2_air_conv(nth(2, parts)))
            nv = (
                xav_t2_raw_mv_val_prefix(nth(1, parts), 0)
                if ((not (parts is None)) and al_truthy(xav_t2_conv_has_p(air_conv, "raw-mv")))
                else 0
            )
            entry_m = (12304 if (parts is None) else (12304 | xav_t2_x64_entry_gpr_mask(nth(0, parts), 0, 0)))
            return xav_t2_seed_mvmin_cands(tail(fents), (tail(pos_afns) if pairp(pos_afns) else None), fmap, (map_put(cand, fn_name, nv) if (nv >= 2) else cand), (cons([fn_name, nv, entry_m, fe], meta) if (nv >= 2) else meta))

# One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks.
# local
def xav_t2_mvmin_cfg_pass(meta, cand, mvmin, icache, rt_p, chg: bool):
    if (not pairp(meta)):
        return (cand, chg)
    else:
        m = head(meta)
        fn_name = nth(0, m)
        if (not (fn_name in cand)):
            return xav_t2_mvmin_cfg_pass(tail(meta), cand, mvmin, icache, rt_p, chg)
        elif al_truthy(xav_t2_x64_ret_paths_ok_p(fn_name, nth(3, m), nth(1, m), nth(2, m), icache, cand, mvmin, rt_p)):
            return xav_t2_mvmin_cfg_pass(tail(meta), cand, mvmin, icache, rt_p, chg)
        else:
            return xav_t2_mvmin_cfg_pass(tail(meta), map_del(cand, fn_name), mvmin, icache, rt_p, True)

# Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion).
# local
def xav_t2_mvmin_cfg_fix(meta, cand, mvmin, icache, rt_p, steps: int):
    if (steps <= 0):
        return {}
    else:
        c2, chg = xav_t2_mvmin_cfg_pass(meta, cand, mvmin, icache, rt_p, None)
        if al_truthy(chg):
            return xav_t2_mvmin_cfg_fix(meta, c2, mvmin, icache, rt_p, al_wrap((steps - 1)))
        else:
            return c2

# Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function).
# local
def xav_t2_merge_mvmin(ks, cand, mvmin):
    if (not pairp(ks)):
        return mvmin
    else:
        k = head(ks)
        nv = cand.get(k)
        cur = al_map_get_or(mvmin, k, 0)
        return xav_t2_merge_mvmin(tail(ks), cand, (map_put(mvmin, k, nv) if (nv > cur) else mvmin))

# Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
# target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
# local
def xav_t2_x64_tail_edges(imap, i: int, n: int, l2b, fset, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(imap, i)
        op = (head(ins) if pairp(ins) else -1)
        if (al_equal(op, 5) or al_equal(op, 6) or al_equal(op, 7) or al_equal(op, 8)):
            tgt = ((nth(2, ins) if (xav_list_len(ins) >= 3) else None) if (al_equal(op, 5) or al_equal(op, 6)) else (nth(1, ins) if pairp(tail(ins)) else None))
            if ((tgt is None) or (xav_lbl_key(tgt) in l2b) or al_truthy(xav_trap_label_p(tgt))):
                return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)
            elif (stringp(tgt) and (tgt in fset)):
                return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(tgt, acc))
            else:
                return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(sym("indirect"), acc))
        elif al_equal(op, 60):
            _jl, tlbl = xav_amir_jtbl_load_site(imap, 0, al_wrap((i - 1)), xav_i1(ins), 3)
            if (tlbl is None):
                return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(sym("indirect"), acc))
            else:
                return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)
        else:
            return xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)

# Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`.
# local
def xav_t2_collect_tail_edges(fents, fset, icache, acc):
    if (not pairp(fents)):
        return acc
    else:
        fe = head(fents)
        fn_name = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else None)
        idx_res = (
            icache.get(fn_name)
            if (stringp(fn_name) and (not (icache is None)) and (fn_name in icache))
            else None
        )
        ts = (
            ([sym("indirect")] if stringp(fn_name) else None)
            if (idx_res is None)
            else xav_t2_x64_tail_edges(nth(1, idx_res), 0, nth(0, idx_res), nth(4, idx_res), fset, None)
        )
        return xav_t2_collect_tail_edges(tail(fents), fset, icache, (acc if (ts is None) else cons(cons(fn_name, ts), acc)))

# Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1).
# local
def xav_t2_mvmin_tcs(ts, mvmin, acc: int) -> int:
    if (not pairp(ts)):
        return acc
    else:
        t0 = head(ts)
        ck = (al_map_get_or(mvmin, t0, 1) if stringp(t0) else 1)
        return xav_t2_mvmin_tcs(tail(ts), mvmin, (ck if (ck < acc) else acc))

# One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`.
# local
def xav_t2_mvmin_pass(edges, mvmin, chg: bool):
    if (not pairp(edges)):
        return (mvmin, chg)
    else:
        e = head(edges)
        fn = head(e)
        ov = al_map_get_or(mvmin, fn, 1)
        nv = xav_t2_mvmin_tcs(tail(e), mvmin, ov)
        if al_num_eq(nv, ov):
            return xav_t2_mvmin_pass(tail(edges), mvmin, chg)
        else:
            return xav_t2_mvmin_pass(tail(edges), (map_del(mvmin, fn) if (nv <= 1) else map_put(mvmin, fn, nv)), True)

# Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion).
# local
def xav_t2_mvmin_fix(edges, mvmin, steps: int):
    if (steps <= 0):
        return {}
    else:
        m2, chg = xav_t2_mvmin_pass(edges, mvmin, None)
        if al_truthy(chg):
            return xav_t2_mvmin_fix(edges, m2, al_wrap((steps - 1)))
        else:
            return m2

# Build set of all MIR function names in `fents`.
# local
def xav_t2_fn_name_set(fents, acc):
    if (not pairp(fents)):
        return acc
    else:
        fe = head(fents)
        return xav_t2_fn_name_set(tail(fents), (map_put(acc, nth(0, fe), True) if (pairp(fe) and stringp(nth(0, fe))) else acc))

# Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
# every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
def xav_t2_seed_raw_mv_mvmin(fents, lmod, mvmin, icache):
    afns = xav_t2_lmod_funcs(lmod)
    if ((afns is None) or (not pairp(fents))):
        return mvmin
    else:
        fmap = xav_t2_air_fn_map(afns, {})
        pos_ok = al_bool(al_num_eq(xav_list_len(fents), xav_list_len(afns)))
        cand0, meta = xav_t2_seed_mvmin_cands(fents, (afns if al_truthy(pos_ok) else None), fmap, {}, None)
        if al_num_eq(al_len(cand0), 0):
            return mvmin
        else:
            rt_p = cons(xav_rt_rax_only_set(), xav_rt_cca_preserve_set())
            cand1 = xav_t2_mvmin_cfg_fix(meta, cand0, mvmin, icache, rt_p, al_wrap((2 + al_len(cand0))))
            m1 = xav_t2_merge_mvmin(map_keys(cand1), cand1, mvmin)
            fset = xav_t2_fn_name_set(fents, {})
            edges = xav_t2_collect_tail_edges(fents, fset, icache, None)
            if (edges is None):
                return m1
            else:
                return xav_t2_mvmin_fix(edges, m1, al_wrap((2 + al_wrap((3 * xav_list_len(fents))))))

# Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`.
def xav_tier2_verify_mod(arch: str, fents, lmod, v2_p: bool) -> tuple[bool, str]:
    afns = xav_t2_lmod_funcs(lmod)
    has_lmod = pairp(afns)
    lbl_to_air = xav_t2_lbl_to_air_map(fents, {})
    if (not al_truthy(has_lmod)):
        return xav_tier2_verify_loop(arch, fents, None, {}, {}, v2_p, None, lbl_to_air)
    else:
        ok_a, msg_a = xav_t2_check_air_abi_mod(lmod)
        if (not al_truthy(ok_a)):
            return (None, msg_a)
        else:
            fmap = xav_t2_air_fn_map(afns, {})
            nf = xav_list_len(fents)
            na = xav_list_len(afns)
            if ((nf > 0) and (not al_num_eq(nf, na))):
                return (None, ("MIR entry count (" + str(nf) + ") disagrees with AIR-L function count (" + str(na) + ")"))
            else:
                return xav_tier2_verify_loop(arch, fents, afns, fmap, {}, v2_p, True, lbl_to_air)

# Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates).
# local
def xav_tier2_verify_loop(arch: str, fents, pos_afns, fmap, seen_afns, v2_p: bool, has_lmod: bool, lbl_to_air) -> tuple[bool, str]:
    if (not pairp(fents)):
        return (True, "OK")
    else:
        fe = head(fents)
        pos_afn = (head(pos_afns) if pairp(pos_afns) else None)
        fn_name = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else "?")
        ok_b, msg_b, afn = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, has_lmod)
        if (not al_truthy(ok_b)):
            return (None, msg_b)
        else:
            anm = (xav_air_id(nth(1, afn)) if (al_truthy(has_lmod) and (not (afn is None))) else None)
            if (stringp(anm) and (anm in seen_afns)):
                return (None, (fn_name + ": AIR-L function '" + anm + "' already bound to MIR entry '" + seen_afns.get(anm) + "'"))
            else:
                ok, msg = xav_tier2_verify_bound(arch, fe, None, afn, v2_p, has_lmod, lbl_to_air)
                if (not al_truthy(ok)):
                    return (None, msg)
                else:
                    return xav_tier2_verify_loop(arch, tail(fents), (tail(pos_afns) if pairp(pos_afns) else None), fmap, (map_put(seen_afns, anm, fn_name) if stringp(anm) else seen_afns), v2_p, has_lmod, lbl_to_air)

# Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent).
# local
def xav_t2_raw_mv_set_loop(fents, pos_afns, fmap, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(fents)):
        return acc
    else:
        fe = head(fents)
        pafn = (head(pos_afns) if pairp(pos_afns) else None)
        next_p = (tail(pos_afns) if pairp(pos_afns) else None)
        fn_name = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else None)
        if (not stringp(fn_name)):
            return xav_t2_raw_mv_set_loop(tail(fents), next_p, fmap, acc)
        else:
            ok, _msg, afn = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pafn, True)
            parts = (xav_t2_air_fn_parts(afn) if (al_truthy(ok) and (not (afn is None))) else None)
            conv = ("legacy" if (parts is None) else xav_t2_air_conv(nth(2, parts)))
            return xav_t2_raw_mv_set_loop(tail(fents), next_p, fmap, (map_put(acc, fn_name, True) if al_truthy(xav_t2_conv_has_p(conv, "raw-mv")) else acc))

# Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent).
def xav_t2_raw_mv_set(fents, lmod) -> XaiStrSet:
    afns = (None if (lmod is None) else xav_t2_lmod_funcs(lmod))
    if ((afns is None) or (not pairp(fents))):
        return {}
    else:
        return xav_t2_raw_mv_set_loop(fents, (afns if al_num_eq(xav_list_len(fents), xav_list_len(afns)) else None), xav_t2_air_fn_map(afns, {}), {})

# Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries.
def xav_x64_tier2_verify_mod(fents, lmod, v2_p: bool) -> tuple[bool, str]:
    return xav_tier2_verify_mod("x64", fents, lmod, v2_p)

# Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries.
def xav_a64_tier2_verify_mod(fents, lmod, v2_p: bool) -> tuple[bool, str]:
    return xav_tier2_verify_mod("a64", fents, lmod, v2_p)

