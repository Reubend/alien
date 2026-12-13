# [Alien pure view (python) | 162 fns, 0 structs | 0 effectful]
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

# Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil.
def xar_ty_is_unique_p(ty):
    if symbolp(ty):
        s = str(ty)
        return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))
    elif (pairp(ty) and symbolp(head(ty))):
        isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        return (
            al_or(xar_str_eq2(hn, "vec", "map"), lambda: al_equal(hn, "record"))
            if al_truthy(isb)
            else None
        )
    else:
        return None

# Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
# Wave-T9C constrained group `(a Ord Show)`.
def xar_tparam_elt_name(x) -> str:
    if (pairp(x) and symbolp(head(x))):
        return string_downcase(str(head(x)))
    else:
        return string_downcase(str(x))

# Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
# names so targets can render `A: Ord` with the declaration's own spelling.
def xar_sym_raw_strs(xs, acc: XarStrlist) -> XarStrlist:
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_sym_raw_strs(tail(xs), cons(str(head(xs)), acc))
    else:
        return reverse(acc)

# Constraint names declared on one generic header element, in source order, empty for an
# unconstrained parameter.
def xar_tparam_elt_constraints(x) -> XarStrlist:
    if (pairp(x) and al_truthy(xar_proper_list_p(x)) and symbolp(head(x))):
        return xar_sym_raw_strs(tail(x), None)
    else:
        return None

# Extract lowercased generic type parameter names from a parameterized type header, accepting the
# Wave-T9C constrained form `(a Ord)` beside a bare `a`.
def xar_tparam_strs(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_tparam_strs(tail(xs), cons(xar_tparam_elt_name(head(xs)), acc))
    else:
        return reverse(acc)

# Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
# tparams)`.
def xar_split_type_hdr(hdr):
    if (pairp(hdr) and symbolp(head(hdr))):
        return (head(hdr), str(head(hdr)), xar_tparam_strs(tail(hdr), None))
    else:
        return (hdr, (str(hdr) if symbolp(hdr) else ""), None)

# Return true when every element of a proper list is a symbol (validating generic type parameter lists).
def xar_all_syms_p(xs) -> bool:
    return (xar_all_p(xs, (lambda x: symbolp(x))) if al_truthy(xar_proper_list_p(xs)) else None)

# Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
# followed by at least one trait-constraint name.
def xar_tparam_constrained_p(x) -> bool:
    return (
        (
            (
                (
                    ((xar_all_syms_p(tail(x)) if pairp(tail(x)) else None) if (not al_eq(head(x), True)) else None)
                    if (not (head(x) is None))
                    else None
                )
                if symbolp(head(x))
                else None
            )
            if al_truthy(xar_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
# list whose parameters are bare symbols or Wave-T9C constrained groups.
def xar_fn_hdr_p(hdr):
    return (
        True
        if symbolp(hdr)
        else (
            (
                (
                    (
                        (xar_t15_fn_hdr_tail_p(tail(hdr)) if (not al_eq(head(hdr), True)) else None)
                        if (not (head(hdr) is None))
                        else None
                    )
                    if symbolp(head(hdr))
                    else None
                )
                if al_truthy(xar_proper_list_p(hdr))
                else None
            )
            if pairp(hdr)
            else None
        )
    )

# Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
# source every target renderer reads Wave-T9C bounds from.
def xar_hdr_constraints_loop(xs, acc):
    if (xs is None):
        return acc
    elif pairp(xs):
        cs = xar_tparam_elt_constraints(head(xs))
        return xar_hdr_constraints_loop(tail(xs), (acc if (cs is None) else map_put(acc, xar_tparam_elt_name(head(xs)), cs)))
    else:
        return acc

# Constraint map of a `def` header (empty when the declaration constrains nothing).
def xar_hdr_constraints(hdr):
    if (pairp(hdr) and symbolp(head(hdr))):
        return xar_hdr_constraints_loop(xar_t15_header_params(hdr), {})
    else:
        return {}

# Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
# walks parameters and bounds in lockstep.
def xar_tparam_bounds(tps, cmap, acc):
    if (tps is None):
        return reverse(acc)
    else:
        return xar_tparam_bounds(tail(tps), cmap, cons(al_map_get_or(cmap, head(tps), None), acc))

# True when at least one of a declaration's type parameters carries a Wave-T9C constraint.
def xar_any_bounds_p(bounds) -> bool:
    if (bounds is None):
        return None
    elif (not (head(bounds) is None)):
        return True
    else:
        return xar_any_bounds_p(tail(bounds))

# Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`.
def xar_split_fn_hdr(hdr):
    if (pairp(hdr) and symbolp(head(hdr))):
        return (head(hdr), str(head(hdr)), xar_tparam_strs(xar_t15_header_params(hdr), None))
    else:
        return (hdr, (str(hdr) if symbolp(hdr) else ""), None)

# Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering.
def xar_stbl_with_tpset(stbl, tpset):
    if (tpset is None):
        return stbl
    else:
        return map_put(({} if (stbl is None) else stbl), "__cur_tpset", tpset)

# Check whether a string already appears in a string list.
def xar_str_in_list_p(s: str, xs: XarStrlist) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xar_str_in_list_p(s, tail(xs))

# Index one parameter's constraints by canonical trait key, preserving every parameter that carries
# the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
def xar_bounds_add_traits(cs, tvname: str, env, stbl, acc):
    if (cs is None):
        return acc
    else:
        return xar_bounds_add_traits(tail(cs), tvname, env, stbl, (
            lambda k:
                (
                    lambda prev:
                        (
                            acc
                            if al_truthy(xar_str_in_list_p(tvname, prev))
                            else map_put(acc, k, xar_append_fast(prev, [tvname]))
                        )
                )(al_map_get_or(acc, k, None))
        )(xar_resolve_trait_key_env(head(cs), env, stbl)))

# Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
# parameter list`.
def xar_stbl_bounds_map(tps, bounds, tpset, env, stbl, acc):
    if (tps is None):
        return acc
    else:
        tv = al_map_get_or(tpset, head(tps), head(tps))
        cs = (None if (bounds is None) else head(bounds))
        return xar_stbl_bounds_map(tail(tps), (None if (bounds is None) else tail(bounds)), tpset, env, stbl, (acc if (cs is None) else xar_bounds_add_traits(cs, tv, env, stbl, acc)))

# Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
# name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
def xar_stbl_with_bounds_in(stbl, env, tps, bounds, tpset):
    m = xar_stbl_bounds_map(tps, bounds, tpset, env, stbl, {})
    if al_num_eq(al_len(map_keys(m)), 0):
        return stbl
    else:
        return map_put(({} if (stbl is None) else stbl), "__cur_bounds", m)

# Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active.
def xar_stbl_with_bounds(stbl, tps, bounds, tpset):
    return xar_stbl_with_bounds_in(stbl, None, tps, bounds, tpset)

# All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order.
def xar_cur_bound_tvs_in(raw: str, env, stbl):
    if (stbl is None):
        return None
    else:
        bm = stbl.get("__cur_bounds")
        if (bm is None):
            return None
        else:
            tl, _mlow = xar_method_trait_in(raw, env, stbl)
            if (tl is None):
                return None
            else:
                return bm.get(tl)

# All rendered type parameters in scope whose bound declares a bare trait method, in declaration order.
def xar_cur_bound_tvs(mlow: str, stbl):
    return xar_cur_bound_tvs_in(mlow, None, stbl)

# Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`.
def xar_cur_bound_tv_in(raw: str, env, stbl):
    tvs = xar_cur_bound_tvs_in(raw, env, stbl)
    if (pairp(tvs) and (tail(tvs) is None)):
        return head(tvs)
    else:
        return None

# Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`.
def xar_cur_bound_tv(mlow: str, stbl):
    return xar_cur_bound_tv_in(mlow, None, stbl)

# Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
# accurate when Rust resolves trait dispatch arguments.
def xar_stbl_put_param_tys_loop(params, acc):
    if (not pairp(params)):
        return acc
    elif (symbolp(head(params)) and al_equal(string_downcase(str(head(params))), "&rest")):
        return xar_stbl_put_param_tys_loop(tail(params), acc)
    else:
        psym, has_ty, ty, _hp, _pr = xar_split_typed_param(head(params))
        k = string_downcase(str(psym))
        return xar_stbl_put_param_tys_loop(tail(params), (map_put(acc, k, ty) if al_truthy(has_ty) else map_put(acc, k, None)))

# Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
# and non-Clone function-argument handling.
def xar_stbl_with_param_tys(stbl, params):
    prev = ({} if (stbl is None) else al_map_get_or(stbl, "__cur_var_tys", {}))
    return map_put(({} if (stbl is None) else stbl), "__cur_var_tys", xar_stbl_put_param_tys_loop(params, prev))

# Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`).
def xar_ty_is_fn_p(ty) -> bool:
    return (
        (
            (
                lambda _isb, hn:
                    xar_str_eq2(hn, "fn", "function")
            )(*(xar_strip_bang(string_downcase(str(head(ty))))))
            if symbolp(head(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
# or `-1` when the type is not length-indexed.
def xar_ty_sized_len(ty) -> int:
    if (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        if al_truthy(xar_prim_vec_head_p(hn)):
            return xar_prim_vec_len(tail(ty))
        elif (al_equal(hn, "vec") or al_equal(hn, "pvec")):
            return xar_vec_tail_len(tail(ty))
        else:
            return -1
    else:
        return -1

# Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression.
def xar_list_last(xs):
    if (not pairp(xs)):
        return None
    elif (not pairp(tail(xs))):
        return head(xs)
    else:
        return xar_list_last(tail(xs))

# Best-effort inference of a call argument's raw Alien type expression from literals, tracked
# parameter/local types, container indexing, primitive ops, and simple conditionals.
def xar_infer_arg_ty(arg, stbl):
    if (stbl is None):
        return None
    elif f64p(arg):
        return sym("f64")
    elif numberp(arg):
        return sym("i64")
    elif stringp(arg):
        return sym("str")
    elif al_eq(arg, True):
        return sym("bool")
    elif (symbolp(arg) and (not (arg is None))):
        vt = stbl.get("__cur_var_tys")
        if (vt is None):
            return None
        else:
            return vt.get(string_downcase(str(arg)))
    elif (pairp(arg) and symbolp(head(arg))):
        hn = string_downcase(str(head(arg)))
        args = tail(arg)
        if al_equal(hn, "__xar_t15_call"):
            return nth(5, head(tail(arg)))
        elif al_truthy(xar_t18b_dyn_form_p(hn)):
            return xar_t18b_marker_ty(arg)
        elif (al_equal(hn, "cdr") and pairp(args)):
            return xar_t15_pair_item_type(head(args), 1, stbl)
        elif ((al_equal(hn, "at") or
                al_equal(hn, "vec-ref") or
                al_equal(hn, "pvec-ref") or
                al_equal(hn, "vec-get-or") or
                al_equal(hn, "pvec-get-or") or
                al_equal(hn, "car") or
                al_equal(hn, "list-head-or")) and
            pairp(args)):
            cty = xar_infer_arg_ty(head(args), stbl)
            if (pairp(cty) and symbolp(head(cty)) and pairp(tail(cty))):
                _isb, chn = xar_strip_bang(string_downcase(str(head(cty))))
                if ((al_equal(hn, "car") and al_equal(chn, "pair")) or
                    al_equal(chn, "vec") or
                    al_equal(chn, "pvec") or
                    al_equal(chn, "list")):
                    return head(tail(cty))
                else:
                    return None
            else:
                return None
        elif (al_equal(hn, "if") and pairp(args) and pairp(tail(args))):
            t1 = xar_infer_arg_ty(head(tail(args)), stbl)
            if (not (t1 is None)):
                return t1
            elif pairp(tail(tail(args))):
                return xar_infer_arg_ty(head(tail(tail(args))), stbl)
            else:
                return None
        elif (al_equal(hn, "progn") and pairp(args)):
            return xar_infer_arg_ty(xar_list_last(args), stbl)
        elif (al_equal(hn, "fx+") or
            al_equal(hn, "fx-") or
            al_equal(hn, "fx*") or
            al_equal(hn, "fx/") or
            al_equal(hn, "fxmod") or
            al_equal(hn, "fxand") or
            al_equal(hn, "fxor") or
            al_equal(hn, "fxxor") or
            al_equal(hn, "fxshl") or
            al_equal(hn, "fxshr") or
            al_equal(hn, "+") or
            al_equal(hn, "-") or
            al_equal(hn, "*") or
            al_equal(hn, "/") or
            al_equal(hn, "mod") or
            al_equal(hn, "len") or
            al_equal(hn, "str-len") or
            al_equal(hn, "vec-len") or
            al_equal(hn, "pvec-len") or
            al_equal(hn, "int")):
            return sym("i64")
        elif (al_equal(hn, "f64+") or
            al_equal(hn, "f64-") or
            al_equal(hn, "f64*") or
            al_equal(hn, "f64/") or
            al_equal(hn, "f64-sqrt") or
            al_equal(hn, "f64") or
            al_equal(hn, "f64-fma") or
            al_equal(hn, "f64-floor") or
            al_equal(hn, "f64-ceil") or
            al_equal(hn, "f64-trunc") or
            al_equal(hn, "f32-fma") or
            al_equal(hn, "f16-bits->f32")):
            return sym("f64")
        elif al_equal(hn, "f32->f16-bits"):
            return sym("i64")
        elif (al_equal(hn, "cat") or
            al_equal(hn, "str") or
            al_equal(hn, "sub") or
            al_equal(hn, "string-append") or
            al_equal(hn, "substring")):
            return sym("str")
        elif (al_equal(hn, "not") or
            al_equal(hn, "=") or
            al_equal(hn, "<") or
            al_equal(hn, ">") or
            al_equal(hn, "<=") or
            al_equal(hn, ">=") or
            al_equal(hn, "fx=") or
            al_equal(hn, "fx<") or
            al_equal(hn, "fx>") or
            al_equal(hn, "fx<=") or
            al_equal(hn, "fx>=") or
            al_equal(hn, "f64=") or
            al_equal(hn, "f64<") or
            al_equal(hn, "f64>") or
            al_equal(hn, "equal") or
            al_equal(hn, "eq") or
            al_equal(hn, "null")):
            return sym("bool")
        else:
            return None
    else:
        return None

# Select the exact scalar float helper in the target's naming convention, rejecting invalid arity.
def xar_fpx_helper(hn: str, n: int, lang: str) -> str:
    fma = xar_str_eq2(hn, "f64-fma", "f32-fma")
    if (not al_num_eq(n, (3 if al_truthy(fma) else 1))):
        raise RuntimeError((hn + ": expected " + ("three operands" if al_truthy(fma) else "one operand")))
    elif al_equal(lang, "go"):
        match hn:
            case "f64-fma":
                return "alF64Fma"
            case "f32-fma":
                return "alF32Fma"
            case "f64-floor":
                return "alF64Floor"
            case "f64-ceil":
                return "alF64Ceil"
            case "f64-trunc":
                return "alF64Trunc"
            case "f16-bits->f32":
                return "alF16Widen"
            case _:
                return "alF16Narrow"
    else:
        match hn:
            case "f64-fma":
                return "al_f64_fma"
            case "f32-fma":
                return "al_f32_fma"
            case "f64-floor":
                return "al_f64_floor"
            case "f64-ceil":
                return "al_f64_ceil"
            case "f64-trunc":
                return "al_f64_trunc"
            case "f16-bits->f32":
                return "al_f16_widen"
            case _:
                return "al_f16_narrow"

# Keep the exact builtin dispatch separate from ordinary target name mangling.
def xar_fpx_builtin_p(hn: str) -> bool:
    return al_or(
        xar_str_eq2(hn, "f64-fma", "f32-fma"),
        lambda: al_or(
            xar_str_eq2(hn, "f16-bits->f32", "f32->f16-bits"),
            lambda: al_or(xar_str_eq2(hn, "f64-floor", "f64-ceil"), lambda: al_equal(hn, "f64-trunc"))
        )
    )

# Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
# parameters and shadowed names never leak outer types.
def xar_stbl_let_tys_loop(bnds, outer_stbl, acc):
    if (not pairp(bnds)):
        return acc
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ity = (ty if al_truthy(has_ty) else xar_infer_arg_ty(rhs, outer_stbl))
        return xar_stbl_let_tys_loop(tail(bnds), outer_stbl, map_put(acc, string_downcase(str(sym_2)), ity))

# Update `__cur_var_tys` sequentially for `let*` bindings.
def xar_stbl_letstar_tys_loop(bnds, stbl):
    if (not pairp(bnds)):
        return stbl
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ity = (ty if al_truthy(has_ty) else xar_infer_arg_ty(rhs, stbl))
        vt = al_map_get_or(stbl, "__cur_var_tys", {})
        st2 = map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(str(sym_2)), ity))
        return xar_stbl_letstar_tys_loop(tail(bnds), st2)

# Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
# trait declarations are active, leaving `stbl` untouched otherwise.
def xar_stbl_let_tys(stbl, bnds, is_star: bool, lang: str):
    st1 = (
        (
            xar_stbl_letstar_tys_loop(bnds, stbl)
            if al_truthy(is_star)
            else (
                lambda vt:
                    map_put(stbl, "__cur_var_tys", xar_stbl_let_tys_loop(bnds, stbl, vt))
            )(al_map_get_or(stbl, "__cur_var_tys", {}))
        )
        if (al_equal(lang, "rust") and
            (not (stbl is None)) and
            (("__cur_bounds" in stbl) or ("__has_traits" in stbl) or ("__xar_t18_rust_scope" in stbl)))
        else stbl
    )
    if al_equal(lang, "rust"):
        return xar_t21_rust_bor_let_vars(st1, bnds, is_star)
    else:
        return st1

# Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active.
def xar_stbl_lambda_tys(stbl, params, lang: str):
    st1 = (
        xar_stbl_with_param_tys(stbl, params)
        if (al_equal(lang, "rust") and
            (not (stbl is None)) and
            (("__cur_bounds" in stbl) or ("__has_traits" in stbl)))
        else stbl
    )
    if al_equal(lang, "rust"):
        return xar_t21_rust_bor_shadow(st1, params)
    else:
        return st1

# Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
# inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
def xar_stbl_mvlet_tys_loop(vars, vals, outer_stbl, acc):
    if (not pairp(vars)):
        return acc
    else:
        sym_2, has_ty, ty = xar_split_let_lhs(head(vars))
        has_v = pairp(vals)
        ity = (ty if al_truthy(has_ty) else (xar_infer_arg_ty(head(vals), outer_stbl) if al_truthy(has_v) else None))
        acc2 = (
            map_put(acc, string_downcase(str(sym_2)), ity)
            if (symbolp(sym_2) and (not al_equal(str(sym_2), "_")))
            else acc
        )
        return xar_stbl_mvlet_tys_loop(tail(vars), (tail(vals) if al_truthy(has_v) else None), outer_stbl, acc2)

# Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active.
def xar_stbl_mvlet_tys(stbl, vars, prod, lang: str):
    st1 = (
        (
            lambda vals:
                (
                    lambda vt:
                        map_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt))
                )(al_map_get_or(stbl, "__cur_var_tys", {}))
        )((tail(prod) if (pairp(prod) and symbolp(head(prod)) and al_equal(string_downcase(str(head(prod))), "values")) else ([prod] if (pairp(vars) and (tail(vars) is None)) else None)))
        if (al_equal(lang, "rust") and
            (not (stbl is None)) and
            (("__cur_bounds" in stbl) or ("__has_traits" in stbl)) and
            al_truthy(xar_proper_list_p(vars)))
        else stbl
    )
    if (al_equal(lang, "rust") and al_truthy(xar_proper_list_p(vars))):
        return xar_t21_rust_bor_shadow(st1, vars)
    else:
        return st1

# Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders.
def xar_stbl_pat_tys_fields(args, ftys, env, stbl, vt):
    if (not pairp(args)):
        return vt
    else:
        ft = (head(ftys) if pairp(ftys) else None)
        frem = (tail(ftys) if pairp(ftys) else None)
        return xar_stbl_pat_tys_fields(tail(args), frem, env, stbl, xar_stbl_pat_tys_loop(head(args), ft, env, stbl, vt))

# Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern.
def xar_stbl_pat_tys_or(alts, hint, env, stbl, vt):
    if (not pairp(alts)):
        return vt
    else:
        return xar_stbl_pat_tys_or(tail(alts), hint, env, stbl, xar_stbl_pat_tys_loop(head(alts), hint, env, stbl, vt))

# Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
# names never retain an outer type-parameter binding inside match guards or bodies.
def xar_stbl_pat_tys_loop(pat, hint, env, stbl, vt):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return vt
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
            return vt
        else:
            return map_put(vt, string_downcase(nm), hint)
    elif (not pairp(pat)):
        return vt
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
        return vt
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return xar_stbl_pat_tys_or(args, hint, env, stbl, vt)
        else:
            ftys = xar_stbl_get_field_tys_in(hn, env, stbl)
            return xar_stbl_pat_tys_fields(args, ftys, env, stbl, vt)
    else:
        return vt

# Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`.
def xar_stbl_clear_match_scrut(stbl):
    if ((not (stbl is None)) and ("__cur_match_scrut_ty" in stbl)):
        return map_put(stbl, "__cur_match_scrut_ty", None)
    else:
        return stbl

# Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
# shadowed Rust borrow-variable markers from `__cur_bor_vars`.
def xar_stbl_pat_tys(stbl, pat, env, lang: str):
    st1 = (
        (
            lambda hint:
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (lambda __th_3: xar_stbl_clear_match_scrut(__th_3))(map_put(stbl, "__cur_var_tys", __th_2))
                        )(xar_stbl_pat_tys_loop(pat, hint, env, stbl, __th_1))
                )(al_map_get_or(stbl, "__cur_var_tys", {}))
        )(stbl.get("__cur_match_scrut_ty"))
        if (al_equal(lang, "rust") and
            (not (stbl is None)) and
            (("__cur_bounds" in stbl) or ("__has_traits" in stbl)))
        else stbl
    )
    if al_equal(lang, "rust"):
        return xar_t21_rust_bor_shadow(st1, xar_t21_pat_binders(pat, None))
    else:
        return st1

# Collect all parameter indices of a trait method whose declared type is the trait's type variable.
def xar_trait_dispatch_idxs_loop(params, tyvar: str, i: int, acc):
    if (not pairp(params)):
        return reverse(acc)
    else:
        _ps, has_ty, ty = xar_split_typed_item(head(params))
        return xar_trait_dispatch_idxs_loop(tail(params), tyvar, al_wrap((i + 1)), (
            cons(i, acc)
            if (al_truthy(has_ty) and symbolp(ty) and al_equal(string_downcase(str(ty)), tyvar))
            else acc
        ))

# All parameter indices of trait method `mlow` declared with the trait's implementing type variable.
def xar_trait_dispatch_idxs(mlow: str, tf):
    if (tf is None):
        return [0]
    else:
        _tr, tyvar = xar_trait_hdr(tf)
        decls = xar_filter(xar_trait_methods(tf), (lambda d: al_equal(string_downcase(str(head(d))), mlow)))
        if ((decls is None) or al_equal(tyvar, "")):
            return None
        else:
            return xar_trait_dispatch_idxs_loop(head(tail(head(decls))), tyvar, 0, None)

# Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`.
def xar_ty_match_bound_tv(aty, tpset, tvs: XarStrlist):
    if (symbolp(aty) and (not (tpset is None))):
        _isb, nm = xar_strip_bang(string_downcase(str(aty)))
        tv = tpset.get(nm)
        if (stringp(tv) and al_truthy(xar_str_in_list_p(tv, tvs))):
            return tv
        else:
            return None
    else:
        return None

# Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices.
def xar_rust_pick_tv_from_idxs(idxs, args, nargs: int, tpset, tvs: XarStrlist, stbl):
    if (idxs is None):
        return None
    else:
        idx = head(idxs)
        if ((idx >= 0) and (idx < nargs)):
            hit = xar_ty_match_bound_tv(xar_infer_arg_ty(nth(idx, args), stbl), tpset, tvs)
            if (not (hit is None)):
                return hit
            else:
                return xar_rust_pick_tv_from_idxs(tail(idxs), args, nargs, tpset, tvs, stbl)
        else:
            return xar_rust_pick_tv_from_idxs(tail(idxs), args, nargs, tpset, tvs, stbl)

# Fallback scan across all call arguments when no trait dispatch index matched.
def xar_rust_pick_tv_from_args(args, tpset, tvs: XarStrlist, stbl):
    if (not pairp(args)):
        return None
    else:
        hit = xar_ty_match_bound_tv(xar_infer_arg_ty(head(args), stbl), tpset, tvs)
        if (not (hit is None)):
            return hit
        else:
            return xar_rust_pick_tv_from_args(tail(args), tpset, tvs, stbl)

# True when a call argument is a concrete literal or carries a known non-type-parameter type.
def xar_rust_arg_is_concrete_p(arg, tpset, stbl) -> bool:
    if (numberp(arg) or f64p(arg) or stringp(arg) or (arg is None) or al_eq(arg, True)):
        return True
    else:
        aty = xar_infer_arg_ty(arg, stbl)
        if (aty is None):
            return None
        elif symbolp(aty):
            _isb, nm = xar_strip_bang(string_downcase(str(aty)))
            return (al_bool((tpset is None)) or al_bool((not (nm in tpset))))
        else:
            return True

# True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter.
def xar_rust_any_idx_concrete_p(idxs, args, nargs: int, tpset, stbl) -> bool:
    if (idxs is None):
        return None
    else:
        idx = head(idxs)
        if ((idx >= 0) and
            (idx < nargs) and
            al_truthy(xar_rust_arg_is_concrete_p(nth(idx, args), tpset, stbl))):
            return True
        else:
            return xar_rust_any_idx_concrete_p(tail(idxs), args, nargs, tpset, stbl)

# Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
# from its actual dispatch arguments, or `nil` when the call should stay unqualified.
def xar_rust_call_bound_tv_in(raw: str, args, env, stbl):
    tvs = xar_cur_bound_tvs_in(raw, env, stbl)
    if (tvs is None):
        return None
    else:
        tl, mlow = xar_method_trait_in(raw, env, stbl)
        tpset = xar_eff_tpset(None, stbl)
        tf = (None if (tl is None) else xar_trait_form_of(tl, stbl))
        idxs = xar_trait_dispatch_idxs(mlow, tf)
        nargs = xar_proper_list_len(args)
        hit = xar_rust_pick_tv_from_idxs(idxs, args, nargs, tpset, tvs, stbl)
        if (not (hit is None)):
            return hit
        elif (tail(tvs) is None):
            if al_truthy(xar_rust_any_idx_concrete_p(idxs, args, nargs, tpset, stbl)):
                return None
            else:
                return head(tvs)
        else:
            return xar_rust_pick_tv_from_args(args, tpset, tvs, stbl)

# Pick the Rust type parameter qualifying a bare trait-method call site without module context.
def xar_rust_call_bound_tv(raw: str, args, stbl):
    return xar_rust_call_bound_tv_in(raw, args, None, stbl)

# Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
# `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
def xar_rust_clone_bound_args_typed(raw_args, vals, stbl, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        v = head(vals)
        has_raw = pairp(raw_args)
        r = (head(raw_args) if al_truthy(has_raw) else None)
        rrem = (tail(raw_args) if al_truthy(has_raw) else None)
        out = (
            (
                ("&" + v)
                if (al_truthy(has_raw) and al_truthy(xar_ty_is_fn_p(xar_infer_arg_ty(r, stbl))))
                else (v + ".clone()")
            )
            if al_truthy(xar_ident_like_p(v))
            else v
        )
        return xar_rust_clone_bound_args_typed(rrem, tail(vals), stbl, cons(out, acc))

# Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
# forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
def xar_rust_coerce_trait_str_args(raw_args, vals, stbl, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        v = head(vals)
        has_raw = pairp(raw_args)
        r = (head(raw_args) if al_truthy(has_raw) else None)
        rrem = (tail(raw_args) if al_truthy(has_raw) else None)
        out = (
            (xar_wrap_recv(v) + ".to_string()")
            if (al_truthy(has_raw) and al_eq(xar_infer_arg_ty(r, stbl), sym("str")))
            else v
        )
        return xar_rust_coerce_trait_str_args(rrem, tail(vals), stbl, cons(out, acc))

# Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
# application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
# argument instead of leaking an undeclared target type parameter.
def xar_stbl_with_evset(stbl, evset):
    if (evset is None):
        return stbl
    else:
        return map_put(({} if (stbl is None) else stbl), "__cur_evset", evset)

# Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`.
def xar_stbl_with_hdr_params(stbl, tpset, tparams):
    _vtps, evars = xar_partition_tparams(tparams)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    return xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)

# Resolve the enclosing function's effect-variable set from the symbol table's scoped slot.
def xar_cur_evset(stbl):
    if (stbl is None):
        return None
    else:
        return stbl.get("__cur_evset")

# Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot.
def xar_eff_tpset(tpset, stbl):
    if (not (tpset is None)):
        return tpset
    elif (stbl is None):
        return None
    else:
        return stbl.get("__cur_tpset")

# Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`.
def xar_stbl_rust_dyn(stbl, lang):
    if al_equal(lang, "rust"):
        return map_put(({} if (stbl is None) else stbl), "__rust_dyn_fn", True)
    else:
        return stbl

# Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters.
def xar_tparam_fresh(base: str, k: int, taken: XarStrset) -> str:
    cand = (base + str(k))
    if (cand in taken):
        return xar_tparam_fresh(base, al_wrap((k + 1)), taken)
    else:
        return cand

# Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map.
def xar_disambig_tparams_loop(tps, kw, is_go, taken, acc_vs, tpmap):
    if (tps is None):
        return (reverse(acc_vs), tpmap)
    else:
        tp = head(tps)
        base = (xar_go_pascal_ident(tp, kw) if al_truthy(is_go) else xar_pascal_ident(tp, kw))
        chosen = (xar_tparam_fresh(base, 2, taken) if (base in taken) else base)
        ntaken = map_put(taken, chosen, True)
        ntpmap = (tpmap if (tp in tpmap) else map_put(tpmap, tp, chosen))
        return xar_disambig_tparams_loop(tail(tps), kw, is_go, ntaken, cons(chosen, acc_vs), ntpmap)

# Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`).
def xar_eff_var_str_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33)))

# Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables.
def xar_partition_tparams_loop(tps, acc_t, acc_e):
    if (tps is None):
        return (reverse(acc_t), reverse(acc_e))
    else:
        tp = head(tps)
        if al_truthy(xar_eff_var_str_p(tp)):
            return xar_partition_tparams_loop(tail(tps), acc_t, cons(tp, acc_e))
        else:
            return xar_partition_tparams_loop(tail(tps), cons(tp, acc_t), acc_e)

# Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order.
def xar_partition_tparams(tps):
    return xar_partition_tparams_loop(tps, None, None)

# Value (non-effect) parameters of a declared type header, the arity a target type application carries.
def xar_value_tparams(tps):
    vtps, _evs = xar_partition_tparams(tps)
    return vtps

# Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
# header names the trait and its single implementing type variable.
def xar_trait_form_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        True
                        if symbolp(head(tail(f)))
                        else (
                            (symbolp(head(head(tail(f)))) if al_truthy(xar_proper_list_p(head(tail(f)))) else None)
                            if pairp(head(tail(f)))
                            else None
                        )
                    )
                    if (xar_proper_list_len(f) >= 2)
                    else None
                )
                if al_equal(str(head(f)), "trait")
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
# bare `(trait Name ...)` spelling.
def xar_trait_hdr(f):
    h = head(tail(f))
    if symbolp(h):
        return (str(h), "")
    else:
        return (str(head(h)), (string_downcase(str(head(tail(h)))) if pairp(tail(h)) else ""))

# Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
# spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
# a header with no body after its `-> R` marker is a declaration, not a default.
def xar_trait_default_def_p(d) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda rest:
                                        (
                                            al_bool((xar_proper_list_len(rest) >= 3))
                                            if (symbolp(head(rest)) and al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")))
                                            else True
                                        )
                                )(tail(tail(tail(d))))
                                if al_truthy(xar_proper_list_p(head(tail(tail(d)))))
                                else None
                            )
                            if symbolp(head(tail(d)))
                            else None
                        )
                        if (xar_proper_list_len(d) >= 4)
                        else None
                    )
                    if al_truthy(xar_proper_list_p(d))
                    else None
                )
                if al_truthy(al_or(
                    xar_str_eq2(str(head(d)), "def", "def-"),
                    lambda: xar_str_eq2(str(head(d)), "defun", "defun-local")
                ))
                else None
            )
            if symbolp(head(d))
            else None
        )
        if pairp(d)
        else None
    )

# Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
# with a definition head, never a default.
def xar_trait_bodyless_def_p(d) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xar_trait_default_def_p(d))))
                                if al_truthy(xar_proper_list_p(head(tail(tail(d)))))
                                else None
                            )
                            if symbolp(head(tail(d)))
                            else None
                        )
                        if (xar_proper_list_len(d) >= 3)
                        else None
                    )
                    if al_truthy(xar_proper_list_p(d))
                    else None
                )
                if al_truthy(al_or(
                    xar_str_eq2(str(head(d)), "def", "def-"),
                    lambda: xar_str_eq2(str(head(d)), "defun", "defun-local")
                ))
                else None
            )
            if symbolp(head(d))
            else None
        )
        if pairp(d)
        else None
    )

# Recognize the `:super` keyword that introduces a trait's supertrait header or header list.
# local
def xar_super_kw_p(x) -> bool:
    return (symbolp(x) and al_equal(string_downcase(str(x)), ":super"))

# Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method.
def xar_t11_marker_p(d) -> bool:
    return (
        (
            (lambda s: (al_bool((al_len(s) > 7)) and al_equal(al_sub(s, 0, 7), ":alien-")))(str(head(d)))
            if symbolp(head(d))
            else None
        )
        if pairp(d)
        else None
    )

# Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
# defaulted and required methods alike.
def xar_default_as_decl(d):
    rest = tail(tail(tail(d)))
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) and
        pairp(tail(rest))):
        return [head(tail(d)), head(tail(tail(d))), head(rest), head(tail(rest))]
    else:
        return [head(tail(d)), head(tail(tail(d)))]

# Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
# turn default definitions into declaration headers, and drop malformed entries.
# local
def xar_trait_items_loop(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_truthy(xar_super_kw_p(head(xs))):
        return xar_trait_items_loop((tail(tail(xs)) if pairp(tail(xs)) else None), acc)
    elif al_truthy(xar_trait_default_def_p(head(xs))):
        return xar_trait_items_loop(tail(xs), cons(xar_default_as_decl(head(xs)), acc))
    elif (al_truthy(xar_t11_marker_p(head(xs))) or al_truthy(xar_t15_assoc_p(head(xs)))):
        return xar_trait_items_loop(tail(xs), acc)
    elif al_truthy(xar_trait_bodyless_def_p(head(xs))):
        return xar_trait_items_loop(tail(xs), cons(xar_default_as_decl(head(xs)), acc))
    else:
        d = head(xs)
        return xar_trait_items_loop(tail(xs), (
            cons(d, acc)
            if (pairp(d) and
                symbolp(head(d)) and
                al_truthy(xar_proper_list_p(d)) and
                (xar_proper_list_len(d) >= 2) and
                (not al_truthy(xar_str_eq2(str(head(d)), "def", "def-"))) and
                (not al_truthy(xar_str_eq2(str(head(d)), "defun", "defun-local"))))
            else acc
        ))

# Method declaration headers of a trait (required and defaulted alike), in source order.
def xar_trait_methods(f):
    return xar_trait_items_loop(tail(tail(f)), None)

# Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order.
def xar_trait_defaults(f):
    return xar_filter(tail(tail(f)), (lambda d: xar_trait_default_def_p(d)))

# Lowercased names of a trait's default methods.
def xar_trait_default_lows(f):
    return xar_map_list(xar_trait_defaults(f), (lambda d: string_downcase(str(head(tail(d))))))

# Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits.
# local
def xar_trait_super_arg(xs):
    if (not pairp(xs)):
        return None
    elif (al_truthy(xar_super_kw_p(head(xs))) and pairp(tail(xs))):
        return head(tail(xs))
    else:
        return xar_trait_super_arg(tail(xs))

# Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
# a list of them; anything else yields none.
def xar_trait_supers(f):
    x = xar_trait_super_arg(tail(tail(f)))
    if (pairp(x) and symbolp(head(x))):
        return [x]
    elif (pairp(x) and
        al_truthy(xar_proper_list_p(x)) and
        al_truthy(xar_all_p(x, (lambda h: (pairp(h) and symbolp(head(h))))))):
        return x
    else:
        return None

# Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use.
def xar_trait_super_raws(f):
    return xar_map_list(xar_trait_supers(f), (lambda h: str(head(h))))

# Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
# supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
def xar_trait_super_closure(f, lookup):
    return xar_super_closure_loop(xar_trait_super_raws(f), lookup, {}, None)

# Worklist step of `xar-trait-super-closure`.
# local
def xar_super_closure_loop(todo, lookup, seen, acc):
    if (todo is None):
        return reverse(acc)
    elif (string_downcase(head(todo)) in seen):
        return xar_super_closure_loop(tail(todo), lookup, seen, acc)
    else:
        r = head(todo)
        tf = lookup(string_downcase(r))
        more = (None if (tf is None) else xar_trait_super_raws(tf))
        return xar_super_closure_loop(xar_append_fast(tail(todo), more), lookup, map_put(seen, string_downcase(r), True), cons(r, acc))

# Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
# signatures and generated forwarders never declare a phantom parameter for the marker.
def xar_strip_rest_marker(params, acc):
    if (not pairp(params)):
        return reverse(acc)
    elif (symbolp(head(params)) and al_equal(string_downcase(str(head(params))), "&rest")):
        return xar_strip_rest_marker(tail(params), acc)
    else:
        return xar_strip_rest_marker(tail(params), cons(head(params), acc))

# Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
# marker the declaration shares with `def`.
def xar_trait_method_parts(d):
    raw = str(head(d))
    params = xar_strip_rest_marker(head(tail(d)), None)
    rest = tail(tail(d))
    has_ret = (
        (
            (pairp(tail(rest)) if al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) else None)
            if symbolp(head(rest))
            else None
        )
        if pairp(rest)
        else None
    )
    return (raw, params, has_ret, (head(tail(rest)) if al_truthy(has_ret) else None))

# Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
# Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
def xar_impl_form_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (pairp(tail(nth(2, f))) if al_truthy(xar_impl_cons_shape_p(head(tail(f)))) else None)
                                if al_truthy(xar_t15_param_impl_p(f))
                                else (symbolp(head(head(tail(f)))) and pairp(tail(head(tail(f)))))
                            )
                            if al_truthy(xar_proper_list_p(head(tail(f))))
                            else None
                        )
                        if pairp(head(tail(f)))
                        else None
                    )
                    if (xar_proper_list_len(f) >= 2)
                    else None
                )
                if al_equal(str(head(f)), "impl")
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl.
def xar_impl_cons_shape_p(x) -> bool:
    return xar_t18b_impl_cons_shape_p(x)

# True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`.
def xar_impl_param_p(f) -> bool:
    return xar_t15_param_impl_p(f)

# Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl.
# local
def xar_impl_hdr_form(f):
    if al_truthy(xar_impl_param_p(f)):
        return head(tail(tail(f)))
    else:
        return head(tail(f))

# Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one.
def xar_impl_cons(f):
    return xar_t18b_impl_params(f)

# Split an impl header into `(values trait-raw type-expr)`.
def xar_impl_hdr(f):
    h = xar_impl_hdr_form(f)
    return (str(head(h)), head(tail(h)))

# Member `def` forms of an impl, ignoring anything that is not a well-formed definition.
def xar_impl_members(f):
    return xar_filter(
        (tail(tail(tail(f))) if al_truthy(xar_impl_param_p(f)) else tail(tail(f))),
        (lambda d: (
            (
                (
                    (xar_fn_hdr_p(head(tail(d))) if (xar_proper_list_len(d) >= 3) else None)
                    if al_truthy(al_or(
                        xar_str_eq2(str(head(d)), "def", "def-"),
                        lambda: xar_str_eq2(str(head(d)), "defun", "defun-local")
                    ))
                    else None
                )
                if symbolp(head(d))
                else None
            )
            if pairp(d)
            else None
        ))
    )

# Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
# any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
# -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
def xar_ty_expr_label_in(ty, env, stbl) -> str:
    if symbolp(ty):
        raw = str(ty)
        if ((env is None) or (stbl is None)):
            return string_downcase(raw)
        else:
            tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
            if (tmod is None):
                return string_downcase(raw)
            else:
                return (xar_slash_to_dash(tmod) + "-" + string_downcase(mem))
    elif (ty is None):
        return "nil"
    elif pairp(ty):
        return string_join(xar_map_list(ty, (lambda x: xar_ty_expr_label_in(x, env, stbl))), "-")
    else:
        return string_downcase(str(ty))

# Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
# per-impl function and type names that stay injective across impls of one trait.
def xar_ty_expr_label(ty) -> str:
    if symbolp(ty):
        return string_downcase(str(ty))
    elif (ty is None):
        return "nil"
    elif pairp(ty):
        return string_join(xar_map_list(ty, (lambda x: xar_ty_expr_label(x))), "-")
    else:
        return string_downcase(str(ty))

# Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
# legal names in every target.
def xar_label_ident_loop(s: str, i: int, n: int, acc: XarStrlist) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return xar_label_ident_loop(s, al_wrap((i + 1)), n, cons(
            (
                al_sub(s, i, al_wrap((i + 1)))
                if (((c >= 48) and (c <= 57)) or ((c >= 65) and (c <= 90)) or ((c >= 97) and (c <= 122)))
                else "_"
            ),
            acc
        ))

# Identifier-safe spelling of a label built from a type expression.
def xar_label_ident(s: str) -> str:
    return xar_label_ident_loop(s, 0, al_len(s), None)

# Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key.
def xar_key_mod(k: str):
    n = al_len(k)
    sl = xar_last_slash_loop(k, 0, n, -1)
    if ((sl > 0) and (al_wrap((sl + 1)) < n)):
        return al_sub(k, 0, sl)
    else:
        return None

# Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`).
def xar_key_base(k: str) -> str:
    n = al_len(k)
    sl = xar_last_slash_loop(k, 0, n, -1)
    if ((sl > 0) and (al_wrap((sl + 1)) < n)):
        return al_sub(k, al_wrap((sl + 1)), n)
    else:
        return k

# Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers.
def xar_slash_to_dash_loop(s: str, i: int, n: int, acc: XarStrlist) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        return xar_slash_to_dash_loop(s, al_wrap((i + 1)), n, cons(("-" if al_num_eq(al_at(s, i), 47) else al_sub(s, i, al_wrap((i + 1)))), acc))

# Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`).
def xar_slash_to_dash(s: str) -> str:
    return xar_slash_to_dash_loop(s, 0, al_len(s), None)

# Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
# the stem every target derives its impl function names from.
def xar_impl_base_raw_in(tkey: str, impl_mod, ty) -> str:
    tmod = xar_key_mod(tkey)
    tbase = xar_key_base(tkey)
    tstem = (tbase if ((tmod is None) or al_equal(tmod, impl_mod)) else xar_slash_to_dash(tkey))
    return (tstem + "-" + xar_ty_expr_label(ty))

# Dashed base name of one impl without module context (`ord-i64`).
def xar_impl_base_raw(trait_raw, ty) -> str:
    return (string_downcase(trait_raw) + "-" + xar_ty_expr_label(ty))

# Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
# ordinary function renderers emit its body and targets without overloading keep distinct names.
# A parameterized impl's constraints become the member's constrained generic header.
def xar_impl_member_rename(base, d, cs):
    hdr = head(tail(d))
    mraw = (str(hdr) if symbolp(hdr) else str(head(hdr)))
    nsym = string_to_symbol((base + "-" + string_downcase(mraw)))
    own = (None if symbolp(hdr) else tail(hdr))
    tps = xar_append_fast(cs, own)
    nhdr = (nsym if (tps is None) else cons(nsym, tps))
    return cons(head(d), cons(nhdr, tail(tail(d))))

# Give an impl member the impl's constrained generic header while keeping its source name, the shape
# overloading targets (C++20) and Rust impl items render a parameterized impl member from.
def xar_impl_member_generic(d, cs):
    if (cs is None):
        return d
    else:
        hdr = head(tail(d))
        own = (None if symbolp(hdr) else tail(hdr))
        nm = (hdr if symbolp(hdr) else head(hdr))
        return cons(head(d), cons(cons(nm, xar_append_fast(cs, own)), tail(tail(d))))

# Method name of an impl member as written in the source.
def xar_impl_member_name(d) -> str:
    hdr = head(tail(d))
    if symbolp(hdr):
        return str(hdr)
    else:
        return str(head(hdr))

# All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`.
def xar_impl_renamed_members_in(f, tkey: str, impl_mod):
    _traw, ty = xar_impl_hdr(f)
    base = xar_impl_base_raw_in(tkey, impl_mod, ty)
    cs = xar_impl_cons(f)
    return xar_map_list(xar_impl_members(f), (lambda d: xar_impl_member_rename(base, d, cs)))

# All renamed member definitions of an impl without module context.
def xar_impl_renamed_members(f):
    traw, ty = xar_impl_hdr(f)
    base = xar_impl_base_raw(traw, ty)
    return xar_map_list(xar_impl_members(f), (lambda d: xar_impl_member_rename(base, d, xar_impl_cons(f))))

# Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
# passes straight through.
def xar_param_syms(params, acc):
    if (not pairp(params)):
        return reverse(acc)
    else:
        psym, _ht, _ty = xar_split_typed_item(head(params))
        return xar_param_syms(tail(params), cons(psym, acc))

# Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
# with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
def xar_make_forwarder_def_in(mlow: str, tkey: str, rec):
    impl = xar_impl_rec_form(rec)
    imod = xar_impl_rec_mod(rec)
    tmod = xar_key_mod(tkey)
    _traw, ty = xar_impl_hdr(impl)
    d = head(xar_filter(
        xar_impl_members(impl),
        (lambda m: al_equal(string_downcase(xar_impl_member_name(m)), mlow))
    ))
    fn_base = (xar_impl_base_raw_in(tkey, imod, ty) + "-" + mlow)
    fn = string_to_symbol(((imod + "/" + fn_base) if ((not (imod is None)) and (not al_equal(imod, tmod))) else fn_base))
    params, has_ret, ret = xar_def_sig_parts(d)
    call = cons(fn, xar_param_syms(params, None))
    if al_truthy(has_ret):
        return [sym("def"), string_to_symbol(mlow), params, string_to_symbol("->"), ret, call]
    else:
        return [sym("def"), string_to_symbol(mlow), params, call]

# Build a synthesized forwarder definition for a bare impl form without module context.
def xar_make_forwarder_def(mlow: str, impl):
    return xar_make_forwarder_def_in(mlow, (lambda traw, _ty: string_downcase(traw))(*(xar_impl_hdr(impl))), [impl, None, {}, {}])

# Collect one synthesized forwarder per trait method that exactly one impl provides and that the
# trait owns in its module.
def xar_trait_fwd_defs_loop(mlows, tkey, recs, stbl, acc):
    if (mlows is None):
        return reverse(acc)
    else:
        mlow = head(mlows)
        defs = xar_filter(recs, (lambda r: xar_impl_has_member_p(xar_impl_rec_form(r), mlow)))
        return xar_trait_fwd_defs_loop(tail(mlows), tkey, recs, stbl, (
            acc
            if ((defs is None) or
                (not (tail(defs) is None)) or
                (not al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))
            else cons(xar_make_forwarder_def_in(mlow, tkey, head(defs)), acc)
        ))

# Synthesized monomorphic forwarder definitions of a trait.
def xar_trait_forwarder_defs(tkey: str, stbl):
    tf = xar_trait_form_of(tkey, stbl)
    recs = xar_trait_impl_recs(tkey, stbl)
    return xar_trait_fwd_defs_loop(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, recs, stbl, None)

# Collect one synthesized definition per trait method that several impls provide, so the name and
# arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
def xar_trait_disp_defs_loop(mlows, tkey, recs, stbl, acc):
    if (mlows is None):
        return reverse(acc)
    else:
        mlow = head(mlows)
        defs = xar_filter(recs, (lambda r: xar_impl_has_member_p(xar_impl_rec_form(r), mlow)))
        return xar_trait_disp_defs_loop(tail(mlows), tkey, recs, stbl, (
            acc
            if ((defs is None) or
                (tail(defs) is None) or
                (not al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))
            else cons(xar_make_forwarder_def_in(mlow, tkey, head(defs)), acc)
        ))

# Synthesized definitions standing in for a trait's multi-impl dispatchers.
def xar_trait_dispatch_defs(tkey: str, stbl):
    tf = xar_trait_form_of(tkey, stbl)
    recs = xar_trait_impl_recs(tkey, stbl)
    return xar_trait_disp_defs_loop(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, recs, stbl, None)

# Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
# and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
def xar_impl_expansion_parts_in(f, tkey: str, impl_mod, stbl):
    mems = xar_impl_renamed_members_in(f, tkey, impl_mod)
    recs = xar_trait_impl_recs(tkey, stbl)
    fwds = (
        xar_append_fast(xar_trait_forwarder_defs(tkey, stbl), xar_trait_dispatch_defs(tkey, stbl))
        if ((not al_truthy(xar_t15_impl_p(f, None, stbl))) and
            al_truthy(xar_impl_is_last_rec_p(f, impl_mod, recs)))
        else None
    )
    return (mems, fwds)

# Definitions one impl contributes to a target without module context.
def xar_impl_expansion_defs(f, stbl):
    traw, _ty = xar_impl_hdr(f)
    mems, fwds = xar_impl_expansion_parts_in(f, string_downcase(traw), None, stbl)
    return xar_append_fast(mems, fwds)

# Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
# tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
def xar_expand_impl_forms_ctx(forms, mod_ctx, stbl, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "import") and (not (stbl is None))):
            return xar_expand_impl_forms_ctx(tail(forms), xar_mod_ctx_apply_import(mod_ctx, f, stbl), stbl, cons(f, acc))
        elif al_truthy(xar_impl_form_p(f)):
            traw, _ty = xar_impl_hdr(f)
            cm = (None if (mod_ctx is None) else mod_ctx.get("__curmod"))
            tkey = (string_downcase(traw) if (stbl is None) else xar_resolve_trait_key_ctx(traw, mod_ctx, stbl))
            return xar_expand_impl_forms_ctx(tail(forms), mod_ctx, stbl, xar_rev_append(xar_impl_renamed_members_in(f, tkey, cm), acc))
        else:
            return xar_expand_impl_forms_ctx(tail(forms), mod_ctx, stbl, cons(f, acc))

# Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection.
def xar_expand_impl_forms_in(forms, env, stbl, acc):
    mctx = (xar_mod_ctx_empty(None) if (env is None) else xar_env_to_mod_ctx(env))
    return xar_expand_impl_forms_ctx(forms, mctx, stbl, acc)

# Replace every `impl` block by the per-impl definitions it expands to without module context.
def xar_expand_impl_forms(forms, acc):
    return xar_expand_impl_forms_in(forms, None, None, acc)

# Replace the trait's type variable by `ty` throughout a type expression, so a default method's
# signature can be restated for one impl's concrete (or parameterized) type.
def xar_subst_tyvar(x, tv: str, ty):
    if (symbolp(x) and al_equal(string_downcase(str(x)), tv)):
        return ty
    elif pairp(x):
        return cons(xar_subst_tyvar(head(x), tv, ty), xar_subst_tyvar(tail(x), tv, ty))
    else:
        return x

# Restate a parameter list with the trait's type variable replaced by `ty` in every annotation.
# local
def xar_subst_params(params, tv: str, ty, acc):
    if (not pairp(params)):
        return reverse(acc)
    else:
        p = head(params)
        return xar_subst_params(tail(params), tv, ty, cons(
            (
                cons(head(p), xar_subst_tyvar(tail(p), tv, ty))
                if (pairp(p) and symbolp(head(p)) and pairp(tail(p)))
                else p
            ),
            acc
        ))

# Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
# removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
def xar_name_norm(s: str) -> str:
    return xar_name_norm_loop(string_downcase(s), 0, None)

# Byte loop of `xar-name-norm`.
# local
def xar_name_norm_loop(s: str, i: int, acc: XarStrlist) -> str:
    if (i >= al_len(s)):
        return bytes_concat(reverse(acc))
    else:
        c = al_at(s, i)
        return xar_name_norm_loop(s, al_wrap((i + 1)), (acc if (al_num_eq(c, 45) or al_num_eq(c, 95)) else cons(al_sub(s, i, al_wrap((i + 1))), acc)))

# Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
# trait, module members) to `acc`, the set synthesized names must never collide with.
# local
def xar_user_norms_loop(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xar_user_norms_loop(tail(forms), (
            acc
            if (not (pairp(f) and symbolp(head(f)) and pairp(tail(f))))
            else (
                lambda hn, h:
                    (xar_user_norms_loop(tail(tail(f)), acc) if al_equal(hn, "module") else (xar_user_norms_variants(tail(tail(f)), map_put(acc, xar_name_norm(str((head(h) if pairp(h) else h))), True)) if al_equal(hn, "data") else (map_put(acc, xar_name_norm(str((head(h) if pairp(h) else h))), True) if (symbolp(h) or (pairp(h) and symbolp(head(h)))) else (acc if (symbolp(head(f)) and (tail(f) is None)) else acc))))
            )(str(head(f)), head(tail(f)))
        ))

# Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`).
# local
def xar_user_norms_variants(vs, acc):
    if (not pairp(vs)):
        return acc
    elif symbolp(head(vs)):
        return xar_user_norms_variants(tail(vs), map_put(acc, xar_name_norm(str(head(vs))), True))
    elif (pairp(head(vs)) and symbolp(head(head(vs)))):
        return xar_user_norms_variants(tail(vs), map_put(acc, xar_name_norm(str(head(head(vs)))), True))
    else:
        return xar_user_norms_variants(tail(vs), acc)

# Normalized names a program declares, including bare ADT variant symbols.
def xar_user_norms(forms):
    return xar_user_norms_loop(forms, {})

# First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`.
def xar_fresh_name(base: str, taken) -> str:
    if ((taken is None) or (not (xar_name_norm(base) in taken))):
        return base
    else:
        return xar_fresh_name_loop(base, 2, taken)

# Suffix search of `xar-fresh-name`.
# local
def xar_fresh_name_loop(base: str, k: int, taken) -> str:
    cand = (base + str(k))
    if (xar_name_norm(cand) in taken):
        return xar_fresh_name_loop(base, al_wrap((k + 1)), taken)
    else:
        return cand

# Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
# marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
def xar_trait_default_fn_sym(tf, mlow: str):
    hit = head(xar_filter(
        tail(tail(tf)),
        (lambda x: (
            (
                al_equal(str(head(x)), ":alien-default-fn") and
                (pairp(tail(x)) and al_equal(string_downcase(str(head(tail(x)))), mlow))
            )
            if al_truthy(xar_t11_marker_p(x))
            else None
        ))
    ))
    if (pairp(hit) and pairp(tail(tail(hit)))):
        return head(tail(tail(hit)))
    else:
        traw, _tv = xar_trait_hdr(tf)
        return string_to_symbol((string_downcase(traw) + "-default-" + mlow))

# Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
# marker (module-qualified when the function lives beside impls in another module), else its name.
def xar_trait_default_ref(tf, mlow: str):
    hit = head(xar_filter(
        tail(tail(tf)),
        (lambda x: (
            (
                al_equal(str(head(x)), ":alien-default-ref") and
                (pairp(tail(x)) and al_equal(string_downcase(str(head(tail(x)))), mlow))
            )
            if al_truthy(xar_t11_marker_p(x))
            else None
        ))
    ))
    if (pairp(hit) and pairp(tail(tail(hit)))):
        return head(tail(tail(hit)))
    else:
        return xar_trait_default_fn_sym(tf, mlow)

# Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
# name within the same scope or towards the top level, else `module/name`.
# local
def xar_t11_scoped_ref(nm, home: str, from_: str):
    if (al_equal(home, from_) or al_equal(home, "")):
        return nm
    else:
        return string_to_symbol((al_sub(home, 1, al_len(home)) + "/" + str(nm)))

# Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`.
def xar_default_parts(d):
    params = head(tail(tail(d)))
    rest = tail(tail(tail(d)))
    has_ret = (
        (
            (pairp(tail(rest)) if al_truthy(xar_str_eq2(str(head(rest)), "->", "|->|")) else None)
            if symbolp(head(rest))
            else None
        )
        if pairp(rest)
        else None
    )
    return (params, has_ret, (head(tail(rest)) if al_truthy(has_ret) else None), (tail(tail(rest)) if al_truthy(has_ret) else rest))

# Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
# Rust default body needs so every inherited method resolves through `Self::`.
def xar_trait_self_bound(f, tvsym, lookup):
    return cons(
        tvsym,
        cons(
            head(head(tail(f))),
            xar_map_list(xar_trait_super_closure(f, lookup), (lambda r: string_to_symbol(r)))
        )
    )

# True when a default method's signature mentions the trait's type variable (a parameter or the
# return type), the case its shared function must be generic over.
# local
def xar_default_mentions_tyvar_p(params, has_ret, ret, tyvar: str) -> bool:
    return (
        (
            True
            if (not al_equal(xar_subst_params(params, tyvar, sym("xar-no-tyvar"), None), xar_strip_nonlist(params)))
            else (
                al_bool((not al_equal(xar_subst_tyvar(ret, tyvar, sym("xar-no-tyvar")), ret)))
                if al_truthy(has_ret)
                else None
            )
        )
        if (not al_equal(tyvar, ""))
        else None
    )

# Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped).
# local
def xar_strip_nonlist(xs):
    if pairp(xs):
        return cons(head(xs), xar_strip_nonlist(tail(xs)))
    else:
        return None

# Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
# (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
# dictionaries live on impl structs, never on the type itself; a default whose signature never
# mentions the type variable stays a plain function, since no call could infer it.
def xar_trait_default_fn_def(f, d, lang: str):
    _traw, tyvar = xar_trait_hdr(f)
    params, has_ret, ret, body = xar_default_parts(d)
    nm = xar_trait_default_fn_sym(f, string_downcase(str(head(tail(d)))))
    generic = xar_default_mentions_tyvar_p(params, has_ret, ret, tyvar)
    tp = (
        head(tail(head(tail(f))))
        if al_equal(lang, "go")
        else [head(tail(head(tail(f)))), head(head(tail(f)))]
    )
    hdr = ([nm, tp] if al_truthy(generic) else nm)
    if al_truthy(has_ret):
        return cons(sym("def-"), cons(hdr, cons(params, cons(string_to_symbol("->"), cons(ret, body)))))
    else:
        return cons(sym("def-"), cons(hdr, cons(params, body)))

# True for a default whose type variable appears in its return type but in no parameter: no call can
# infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
def xar_default_mono_p(f, d) -> bool:
    _traw, tyvar = xar_trait_hdr(f)
    params, has_ret, ret, _body = xar_default_parts(d)
    return (
        (
            (
                al_bool((not al_equal(xar_subst_tyvar(ret, tyvar, sym("xar-no-tyvar")), ret)))
                if al_truthy(has_ret)
                else None
            )
            if al_equal(xar_subst_params(params, tyvar, sym("xar-no-tyvar"), None), xar_strip_nonlist(params))
            else None
        )
        if (not al_equal(tyvar, ""))
        else None
    )

# Per-impl stub for an omitted default method: the default's signature restated for the impl type,
# forwarding to the shared default function (or, for a return-only type variable, carrying the
# monomorphized body itself), so every target's impl machinery sees a full method set.
def xar_trait_default_stub(f, d, ty, scope: str):
    _traw, tyvar = xar_trait_hdr(f)
    params, has_ret, ret, body = xar_default_parts(d)
    fn = xar_t11_scoped_ref(xar_trait_default_fn_sym(f, string_downcase(str(head(tail(d))))), xar_trait_default_home(f), scope)
    ps = (params if al_equal(tyvar, "") else xar_subst_params(params, tyvar, ty, None))
    tail_2 = (
        body
        if al_truthy(xar_default_mono_p(f, d))
        else [cons(fn, xar_param_syms(xar_strip_rest_marker(params, None), None))]
    )
    if al_truthy(has_ret):
        return cons(
            sym("def"),
            cons(
                head(tail(d)),
                cons(
                    ps,
                    cons(
                        string_to_symbol("->"),
                        cons((ret if al_equal(tyvar, "") else xar_subst_tyvar(ret, tyvar, ty)), tail_2)
                    )
                )
            )
        )
    else:
        return cons(sym("def"), cons(head(tail(d)), cons(ps, tail_2)))

# Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits.
def xar_impl_mono_stub_lows(f):
    hit = head(xar_filter(
        tail(tail(f)),
        (lambda x: (pairp(x) and (symbolp(head(x)) and al_equal(str(head(x)), ":alien-default-mono"))))
    ))
    if (hit is None):
        return None
    else:
        return tail(hit)

# Marker an impl carries naming the default methods it inherits, so targets with native defaults
# (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
def xar_impl_default_stub_lows(f):
    hit = head(xar_filter(
        tail(tail(f)),
        (lambda x: (pairp(x) and (symbolp(head(x)) and al_equal(str(head(x)), ":alien-default-stubs"))))
    ))
    if (hit is None):
        return None
    else:
        return tail(hit)

# True when an impl member is a synthesized default stub rather than a user override.
def xar_impl_member_stub_p(f, d) -> bool:
    return xar_str_in_list_p(string_downcase(xar_impl_member_name(d)), xar_impl_default_stub_lows(f))

# True when a top-level form is a shared default function the desugaring synthesized (its name is
# registered under `__synth_defs`), which annotations must never present as user source.
def xar_synth_def_p(f, stbl) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            lambda h:
                                al_bool((string_downcase(str((head(h) if pairp(h) else h))) in stbl.get("__synth_defs")))
                        )(head(tail(f)))
                        if ("__synth_defs" in stbl)
                        else None
                    )
                    if (not (stbl is None))
                    else None
                )
                if pairp(tail(f))
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Lowercased shared default-function names a marked trait records.
def xar_trait_synth_names(tf):
    return xar_map_list(
        xar_filter(
            tail(tail(tf)),
            (lambda x: (
                (al_equal(str(head(x)), ":alien-default-fn") and pairp(tail(tail(x))))
                if al_truthy(xar_t11_marker_p(x))
                else None
            ))
        ),
        (lambda x: string_downcase(str(head(tail(tail(x))))))
    )

# Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
# name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
# declaring same-name traits never share one table entry, home scope or default-function name.
# local
def xar_t11_decl_key(raw: str, scope: str) -> str:
    return (scope + "/" + string_downcase(raw))

# Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`).
# local
def xar_t11_scope_up(scope: str) -> str:
    sl = xar_last_slash_loop(scope, 0, al_len(scope), -1)
    if (sl > 0):
        return al_sub(scope, 0, sl)
    else:
        return ""

# Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
# scope out to the top level, `nil` when no enclosing scope declares it.
# local
def xar_t11_key_up(low: str, scope: str, keys):
    k = (scope + "/" + low)
    if (k in keys):
        return k
    elif al_equal(scope, ""):
        return None
    else:
        return xar_t11_key_up(low, xar_t11_scope_up(scope), keys)

# The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
# last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
# genuinely ambiguous same-name pair stays scope-resolved.
# local
def xar_t11_key_by_base(ks, base: str, hit):
    if (ks is None):
        return hit
    elif (not al_equal(xar_key_base(head(ks)), base)):
        return xar_t11_key_by_base(tail(ks), base, hit)
    elif (hit is None):
        return xar_t11_key_by_base(tail(ks), base, head(ks))
    else:
        return None

# Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
# absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
# local
def xar_t11_resolve_key(traw: str, scope: str, keys):
    low = string_downcase(traw)
    abs_2 = (("/" + low) if (bytes_find_byte(low, 0, 47) >= 0) else "")
    hit = (abs_2 if ((al_len(abs_2) > 0) and (abs_2 in keys)) else xar_t11_key_up(low, scope, keys))
    if (hit is None):
        return xar_t11_key_by_base(map_keys(keys), xar_key_base(low), None)
    else:
        return hit

# True when a shared default-function name is already claimed: by user source anywhere, or by
# another defaulting trait whose shared functions are homed in the same scope.
# local
def xar_t11_name_claimed_p(nm: str, home: str, taken, claims) -> bool:
    norm = xar_name_norm(nm)
    return (al_bool((norm in taken)) or al_bool(((home + "|" + norm) in claims)))

# Suffix search of `xar-t11-fresh-in-home`.
# local
def xar_t11_fresh_in_home_loop(base: str, k: int, home: str, taken, claims) -> str:
    cand = (base + str(k))
    if al_truthy(xar_t11_name_claimed_p(cand, home, taken, claims)):
        return xar_t11_fresh_in_home_loop(base, al_wrap((k + 1)), home, taken, claims)
    else:
        return cand

# `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
# has claimed.
# local
def xar_t11_fresh_in_home(base: str, home: str, taken, claims) -> str:
    if al_truthy(xar_t11_name_claimed_p(base, home, taken, claims)):
        return xar_t11_fresh_in_home_loop(base, 2, home, taken, claims)
    else:
        return base

# Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
# same-name traits whose functions land in one scope never claim the same name.
# local
def xar_t11_fresh_names(base: str, home: str, ms, taken, claims, acc):
    if (ms is None):
        return (reverse(acc), claims)
    else:
        nm = xar_t11_fresh_in_home((base + "-default-" + head(ms)), home, taken, claims)
        return xar_t11_fresh_names(base, home, tail(ms), taken, map_put(claims, (home + "|" + xar_name_norm(nm)), True), cons(string_to_symbol(nm), acc))

# Give each default of a trait a collision-free shared function name, recorded as
# `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
# per-home claim set extended with the names it minted.
# local
def xar_t11_name_defaults(f, taken, claims, scope: str, tkey: str, homes):
    traw, _tv = xar_trait_hdr(f)
    ms = xar_trait_default_lows(f)
    home = al_map_get_or(homes, tkey, scope)
    names, claims2 = xar_t11_fresh_names(string_downcase(traw), home, ms, taken, claims, None)
    return (xar_append_fast(
        f,
        xar_append_fast(
            xar_map_list(
                xar_zip_pairs(ms, names, None),
                (lambda p: [string_to_symbol(":alien-default-fn"), string_to_symbol(head(p)), tail(p)])
            ),
            cons(
                [string_to_symbol(":alien-default-home"), home],
                xar_map_list(
                    xar_zip_pairs(ms, names, None),
                    (lambda p: [
                        string_to_symbol(":alien-default-ref"),
                        string_to_symbol(head(p)),
                        xar_t11_scoped_ref(tail(p), home, scope)
                    ])
                )
            )
        )
    ), claims2)

# Pair two lists element-wise into `(a . b)` conses.
# local
def xar_zip_pairs(xs, ys, acc):
    if ((not pairp(xs)) or (not pairp(ys))):
        return reverse(acc)
    else:
        return xar_zip_pairs(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), acc))

# Home scope a marked trait recorded for its shared default functions.
# local
def xar_trait_default_home(tf) -> str:
    hit = head(xar_filter(
        tail(tail(tf)),
        (lambda x: (al_equal(str(head(x)), ":alien-default-home") if al_truthy(xar_t11_marker_p(x)) else None))
    ))
    if (pairp(hit) and pairp(tail(hit))):
        return head(tail(hit))
    else:
        return ""

# Rewrite every defaulting trait (top level and inside inline modules) with its default-name
# markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
# name set is threaded so names minted in one scope stay distinct from those minted in another.
# local
def xar_t11_mark_traits(forms, taken, scope: str, homes, tbl, claims, acc):
    if (not pairp(forms)):
        return (reverse(acc), tbl, claims)
    else:
        f = head(forms)
        if (al_truthy(xar_trait_form_p(f)) and
            (not al_truthy(xar_t15_trait_p(f))) and
            (not (xar_trait_defaults(f) is None))):
            traw, _tv = xar_trait_hdr(f)
            tkey = xar_t11_decl_key(traw, scope)
            nf, claims2 = xar_t11_name_defaults(f, taken, claims, scope, tkey, homes)
            return xar_t11_mark_traits(tail(forms), taken, scope, homes, map_put(tbl, tkey, nf), claims2, cons(nf, acc))
        elif (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "module") and pairp(tail(f))):
            body, tbl2, claims2 = xar_t11_mark_traits(tail(tail(f)), taken, (scope + "/" + string_downcase(str(head(tail(f))))), homes, tbl, claims, None)
            return xar_t11_mark_traits(tail(forms), taken, scope, homes, tbl2, claims2, cons(cons(head(f), cons(head(tail(f)), body)), acc))
        else:
            return xar_t11_mark_traits(tail(forms), taken, scope, homes, tbl, claims, cons(f, acc))

# Set of the canonical keys of every defaulting trait (top level and in modules).
# local
def xar_t11_dflt_keys(forms, scope: str, acc):
    if (not pairp(forms)):
        return acc
    elif (al_truthy(xar_trait_form_p(head(forms))) and
        (not al_truthy(xar_t15_trait_p(head(forms)))) and
        (not (xar_trait_defaults(head(forms)) is None))):
        return xar_t11_dflt_keys(tail(forms), scope, (
            lambda traw, _tv:
                map_put(acc, xar_t11_decl_key(traw, scope), True)
        )(*(xar_trait_hdr(head(forms)))))
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(str(head(head(forms))), "module") and
        pairp(tail(head(forms)))):
        return xar_t11_dflt_keys(tail(forms), scope, xar_t11_dflt_keys(tail(tail(head(forms))), (scope + "/" + string_downcase(str(head(tail(head(forms)))))), acc))
    else:
        return xar_t11_dflt_keys(tail(forms), scope, acc)

# Complete one impl with stubs for the defaults it omits plus the marker naming them.
# local
def xar_t11_fill_impl(f, tbl, scope: str):
    traw, ty = xar_impl_hdr(f)
    tkey = xar_t11_resolve_key(traw, scope, tbl)
    tf = (None if (tkey is None) else tbl.get(tkey))
    if (tf is None):
        return f
    else:
        have = xar_map_list(xar_impl_members(f), (lambda d: string_downcase(xar_impl_member_name(d))))
        miss = xar_filter(
            xar_trait_defaults(tf),
            (lambda d: al_bool((not al_truthy(xar_str_in_list_p(string_downcase(str(head(tail(d)))), have)))))
        )
        if (miss is None):
            return f
        else:
            return xar_append_fast(
                f,
                cons(
                    cons(
                        string_to_symbol(":alien-default-stubs"),
                        xar_map_list(miss, (lambda d: string_downcase(str(head(tail(d))))))
                    ),
                    cons(
                        cons(
                            string_to_symbol(":alien-default-mono"),
                            xar_map_list(
                                xar_filter(miss, (lambda d: xar_default_mono_p(tf, d))),
                                (lambda d: string_downcase(str(head(tail(d)))))
                            )
                        ),
                        xar_map_list(miss, (lambda d: xar_trait_default_stub(tf, d, ty, scope)))
                    )
                )
            )

# Shared default functions of the defaulting traits homed in one scope (a return-only type variable
# default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
# local
def xar_t11_scope_default_fns(tlows, tbl, lang: str, acc):
    if (tlows is None):
        return reverse(acc)
    else:
        tf = tbl.get(head(tlows))
        return xar_t11_scope_default_fns(tail(tlows), tbl, lang, xar_rev_append(
            xar_map_list(
                xar_filter(
                    xar_trait_defaults(tf),
                    (lambda d: al_bool((not (al_truthy(xar_str_eq2(lang, "cpp", "go")) and al_truthy(xar_default_mono_p(tf, d))))))
                ),
                (lambda d: xar_trait_default_fn_def(tf, d, lang))
            ),
            acc
        ))

# Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
# live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
# local
def xar_t11_home_scopes(forms, scope: str, tbl, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xar_t11_home_scopes(tail(forms), scope, tbl, ((
            lambda traw, _tv:
                (
                    lambda k:
                        (acc if (("i:" + k) in acc) else map_put(acc, k, scope))
                )(xar_t11_decl_key(traw, scope))
        )(*(xar_trait_hdr(f))) if (al_truthy(xar_trait_form_p(f)) and (not (xar_trait_defaults(f) is None))) else ((
            lambda traw, _ty:
                (
                    lambda k:
                        (acc if (k is None) else map_put(map_put(acc, k, scope), ("i:" + k), True))
                )(xar_t11_resolve_key(traw, scope, tbl))
        )(*(xar_impl_hdr(f))) if al_truthy(xar_impl_form_p(f)) else (xar_t11_home_scopes(tail(tail(f)), (scope + "/" + string_downcase(str(head(tail(f))))), tbl, acc) if (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "module") and pairp(tail(f))) else acc))))

# Traits whose shared default functions are homed in `scope`.
# local
def xar_t11_scope_traits(homes, scope: str, tbl):
    return xar_filter(map_keys(tbl), (lambda k: al_equal(al_map_get_or(homes, k, ""), scope)))

# Fill impls and append each scope's shared default functions at the end of that scope (the top
# level or an inline module body), keeping positional docblock indices aligned. Rust renders
# defaults inside the trait and gets stubs only.
# local
def xar_t11_fill_scope(forms, tbl, lang: str, scope: str, homes):
    filled = xar_map_list(
        forms,
        (lambda f: (xar_t11_fill_impl(f, tbl, scope) if al_truthy(xar_impl_form_p(f)) else (cons(
            head(f),
            cons(
                head(tail(f)),
                xar_t11_fill_scope(tail(tail(f)), tbl, lang, (scope + "/" + string_downcase(str(head(tail(f))))), homes)
            )
        ) if (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "module") and pairp(tail(f))) else f)))
    )
    if al_equal(lang, "rust"):
        return filled
    else:
        return xar_append_fast(
            filled,
            xar_t11_scope_default_fns(xar_t11_scope_traits(homes, scope, tbl), tbl, lang, None)
        )

# Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
# methods into every impl (descending into inline modules) and home the shared functions.
def xar_t11_desugar(forms, lang: str):
    taken = xar_user_norms(forms)
    homes = xar_t11_home_scopes(forms, "", xar_t11_dflt_keys(forms, "", {}), {})
    marked, tbl, _claims = xar_t11_mark_traits(forms, taken, "", homes, {}, {}, None)
    if al_num_eq(al_len(map_keys(tbl)), 0):
        return forms
    else:
        return xar_t11_fill_scope(marked, tbl, lang, "", homes)

# Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
# its alias), else `nil`.
def xar_num_kind_of_type(ty):
    if symbolp(ty):
        s = string_downcase(str(ty))
        if al_equal(s, "int"):
            return sym("int")
        elif al_truthy(xar_str_eq2(s, "num", "number")):
            return sym("num")
        else:
            return None
    else:
        return None

