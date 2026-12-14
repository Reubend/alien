# [Alien pure view (python) | 150 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch.
def xal_vt_add_cmp_bounds(hd, a, b, is_fx, vt):
    al = xal_vec_len_expr_sym(a, vt)
    bl = xal_vec_len_expr_sym(b, vt)
    ba = xal_expr_ibound(a, vt)
    bb = xal_expr_ibound(b, vt)
    blo = (head(bb) if al_truthy(xal_safe_bound_for_cmp(head(bb), is_fx)) else None)
    bhi = (tail(bb) if al_truthy(xal_safe_bound_for_cmp(tail(bb), is_fx)) else None)
    alo = (head(ba) if al_truthy(xal_safe_bound_for_cmp(head(ba), is_fx)) else None)
    ahi = (tail(ba) if al_truthy(xal_safe_bound_for_cmp(tail(ba), is_fx)) else None)
    if (al_eq(hd, sym(">=")) or al_eq(hd, sym("fx>="))):
        vt1 = (xal_vt_refine_ibound(vt, a, blo, None) if (symbolp(a) and (not (blo is None))) else vt)
        vt2 = (xal_vt_refine_ibound(vt1, b, None, ahi) if (symbolp(b) and (not (ahi is None))) else vt1)
        vt3 = (
            xal_vt_mark_vlen_min(vt2, al, blo)
            if ((not (al is None)) and (not (blo is None)) and (blo >= 1))
            else vt2
        )
        vt4 = (xal_vt_mark_le_vlen(vt3, b, al) if ((not (al is None)) and symbolp(b)) else vt3)
        if (symbolp(a) and symbolp(b)):
            return xal_vt_mark_le_vlen(vt4, b, a)
        else:
            return vt4
    elif (al_eq(hd, sym(">")) or al_eq(hd, sym("fx>"))):
        vt1 = (xal_vt_refine_ibound(vt, a, (blo + 1), None) if (symbolp(a) and (not (blo is None))) else vt)
        vt2 = (xal_vt_refine_ibound(vt1, b, None, (ahi - 1)) if (symbolp(b) and (not (ahi is None))) else vt1)
        vt3 = (
            xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt2, b, al), b, al)
            if ((not (al is None)) and symbolp(b))
            else vt2
        )
        vt4 = (
            xal_vt_mark_le_vlen(xal_vt_mark_lt_vlen(vt3, b, a), b, a)
            if (symbolp(a) and symbolp(b))
            else vt3
        )
        if ((not (al is None)) and (not (blo is None)) and (blo >= 0)):
            return xal_vt_mark_vlen_min(vt4, al, (blo + 1))
        else:
            return vt4
    elif (al_eq(hd, sym("<=")) or al_eq(hd, sym("fx<="))):
        return xal_vt_add_cmp_bounds((sym("fx>=") if al_truthy(is_fx) else sym(">=")), b, a, is_fx, vt)
    elif (al_eq(hd, sym("<")) or al_eq(hd, sym("fx<"))):
        return xal_vt_add_cmp_bounds((sym("fx>") if al_truthy(is_fx) else sym(">")), b, a, is_fx, vt)
    elif (al_eq(hd, sym("=")) or al_eq(hd, sym("fx="))):
        vt1 = xal_vt_add_cmp_bounds((sym("fx>=") if al_truthy(is_fx) else sym(">=")), a, b, is_fx, vt)
        vt2 = xal_vt_add_cmp_bounds((sym("fx>=") if al_truthy(is_fx) else sym(">=")), b, a, is_fx, vt1)
        vt3 = (xal_vt_mark_eq_vlen(vt2, al, bl) if ((not (al is None)) and (not (bl is None))) else vt2)
        vt4 = (xal_vt_mark_vlen_sym(vt3, al, b) if ((not (al is None)) and symbolp(b)) else vt3)
        vt5 = (xal_vt_mark_vlen_sym(vt4, bl, a) if ((not (bl is None)) and symbolp(a)) else vt4)
        vt6 = (
            xal_vt_mark_vlen_exact(vt5, al, blo)
            if ((not (al is None)) and
                (not (blo is None)) and
                (not (bhi is None)) and
                al_num_eq(blo, bhi) and
                (blo >= 0))
            else vt5
        )
        if ((not (bl is None)) and
            (not (alo is None)) and
            (not (ahi is None)) and
            al_num_eq(alo, ahi) and
            (alo >= 0)):
            return xal_vt_mark_vlen_exact(vt6, bl, alo)
        else:
            return vt6
    else:
        return vt

# Retrieves the set of typed functions whose declared return type is `i64`, from `vt`.
def xal_vt_get_fix61_fns(vt: dict[Any, Any]) -> dict[Any, Any]:
    return al_map_get_or(vt, 15, {})

# A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
# runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
# "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
def xal_vt_is_fix61_call_p(vt: dict[Any, Any], hd: Any) -> bool:
    return (symbolp(hd) and al_bool((hd in xal_vt_get_fix61_fns(vt))))

# Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range.
def xal_fix61_expr_list_p(args, vt):
    if (args is None):
        return True
    elif al_truthy(xal_fix61_expr_p(head(args), vt)):
        return xal_fix61_expr_list_p(tail(args), vt)
    else:
        return None

# Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch).
def xal_fix61_expr_p(expr, vt):
    if numberp(expr):
        return xal_safe_const_for_cmp(expr, True)
    elif symbolp(expr):
        return xal_vt_is_fix_p(vt, expr)
    elif (pairp(expr) and al_truthy(xal_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        if (not (xal_fx_bin_int_fn(hd) is None)):
            return xal_fix61_expr_list_p(args, vt)
        elif (al_eq(hd, sym("if")) and al_num_eq(xal_proper_list_len(args), 3)):
            return (xal_fix61_expr_p(nth(2, args), vt) if al_truthy(xal_fix61_expr_p(nth(1, args), vt)) else None)
        elif al_truthy(xal_vt_is_fix61_call_p(vt, hd)):
            return True
        else:
            return None
    else:
        return None

# Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct.
def xal_vt_add_nz_from_not_or(args, vt):
    if (args is None):
        return vt
    else:
        return xal_vt_add_nz_from_not_or(tail(args), xal_vt_add_nz_from_pred([sym("not"), head(args)], vt))

# Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts.
def xal_vt_add_nz_from_preds(preds, vt):
    if (preds is None):
        return vt
    else:
        return xal_vt_add_nz_from_preds(tail(preds), xal_vt_add_nz_from_pred(head(preds), vt))

# Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate.
def xal_vt_add_nz_from_pred(pred, vt):
    if (not (pairp(pred) and al_truthy(xal_proper_list_p(pred)) and symbolp(head(pred)))):
        return vt
    else:
        hd = head(pred)
        args = tail(pred)
        len_2 = xal_proper_list_len(args)
        if al_eq(hd, sym("and")):
            return xal_vt_add_nz_from_preds(args, vt)
        elif (al_eq(hd, sym("not")) and al_num_eq(len_2, 1)):
            inner = head(args)
            if (not (pairp(inner) and al_truthy(xal_proper_list_p(inner)) and symbolp(head(inner)))):
                return vt
            else:
                ihd = head(inner)
                iargs = tail(inner)
                ilen = xal_proper_list_len(tail(inner))
                if (al_eq(ihd, sym("not")) and al_num_eq(ilen, 1)):
                    return xal_vt_add_nz_from_pred(head(iargs), vt)
                elif (al_eq(ihd, sym("null")) and al_num_eq(ilen, 1) and symbolp(head(iargs))):
                    return xal_t18_vt_mark_nonnull(vt, head(iargs))
                elif al_eq(ihd, sym("or")):
                    return xal_vt_add_nz_from_not_or(iargs, vt)
                elif ((al_eq(ihd, sym("eq")) or al_eq(ihd, sym("equal"))) and al_num_eq(ilen, 2)):
                    return xal_t12_vt_narrow_sym_eq(nth(0, iargs), nth(1, iargs), None, vt)
                elif ((al_eq(ihd, sym("=")) or al_eq(ihd, sym("fx="))) and al_num_eq(ilen, 2)):
                    a = nth(0, iargs)
                    b = nth(1, iargs)
                    is_fx = al_eq(ihd, sym("fx="))
                    if (symbolp(a) and al_truthy(xal_zero_lit_p(b, is_fx))):
                        return xal_vt_mark_nz(vt, a, is_fx)
                    elif (symbolp(b) and al_truthy(xal_zero_lit_p(a, is_fx))):
                        return xal_vt_mark_nz(vt, b, is_fx)
                    else:
                        return vt
                elif (al_eq(ihd, sym("<=")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym(">"), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym("fx<=")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("fx>"), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym(">=")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("<"), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym("fx>=")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("fx<"), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym("<")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym(">="), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym("fx<")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("fx>="), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym(">")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("<="), nth(0, iargs), nth(1, iargs)], vt)
                elif (al_eq(ihd, sym("fx>")) and al_num_eq(ilen, 2)):
                    return xal_vt_add_nz_from_pred([sym("fx<="), nth(0, iargs), nth(1, iargs)], vt)
                else:
                    return vt
        elif al_num_eq(len_2, 2):
            a = nth(0, args)
            b = nth(1, args)
            is_fx = xal_fx_cmp_op_p(hd)
            vt1 = ((xal_vt_mark_nz(vt, a, is_fx) if (symbolp(a) and al_truthy(xal_safe_const_for_cmp(b, is_fx)) and (b >= 0)) else (xal_vt_mark_nz(vt, b, is_fx) if (symbolp(b) and al_truthy(xal_safe_const_for_cmp(a, is_fx)) and (a <= 0)) else vt)) if (al_eq(hd, sym(">")) or al_eq(hd, sym("fx>"))) else ((xal_vt_mark_nz(vt, a, is_fx) if (symbolp(a) and al_truthy(xal_safe_const_for_cmp(b, is_fx)) and (b <= 0)) else (xal_vt_mark_nz(vt, b, is_fx) if (symbolp(b) and al_truthy(xal_safe_const_for_cmp(a, is_fx)) and (a >= 0)) else vt)) if (al_eq(hd, sym("<")) or al_eq(hd, sym("fx<"))) else ((xal_vt_mark_nz(vt, a, is_fx) if (symbolp(a) and al_truthy(xal_safe_const_for_cmp(b, is_fx)) and (b >= 1)) else (xal_vt_mark_nz(vt, b, is_fx) if (symbolp(b) and al_truthy(xal_safe_const_for_cmp(a, is_fx)) and (a <= -1)) else vt)) if (al_eq(hd, sym(">=")) or al_eq(hd, sym("fx>="))) else ((xal_vt_mark_nz(vt, a, is_fx) if (symbolp(a) and al_truthy(xal_safe_const_for_cmp(b, is_fx)) and (b <= -1)) else (xal_vt_mark_nz(vt, b, is_fx) if (symbolp(b) and al_truthy(xal_safe_const_for_cmp(a, is_fx)) and (a >= 1)) else vt)) if (al_eq(hd, sym("<=")) or al_eq(hd, sym("fx<="))) else ((xal_vt_mark_nz(vt, a, is_fx) if (symbolp(a) and al_truthy(xal_nonzero_lit_p(b, is_fx))) else (xal_vt_mark_nz(vt, b, is_fx) if (symbolp(b) and al_truthy(xal_nonzero_lit_p(a, is_fx))) else vt)) if (al_eq(hd, sym("=")) or al_eq(hd, sym("fx="))) else (xal_t12_vt_narrow_sym_eq(a, b, True, vt) if (al_eq(hd, sym("eq")) or al_eq(hd, sym("equal"))) else (xal_t18_vt_mark_has(vt, a, b) if (al_eq(hd, sym("has")) or al_eq(hd, sym("map-has"))) else vt)))))))
            return xal_vt_add_cmp_bounds(hd, a, b, is_fx, vt1)
        else:
            return vt

# Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops).
def xal_div_divisor_safe_p(dexpr, vt, is_fx):
    if numberp(dexpr):
        return xal_nonzero_lit_p(dexpr, is_fx)
    elif symbolp(dexpr):
        return xal_vt_is_nz_p(vt, dexpr, is_fx)
    else:
        return None

# Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`.
def xal_vec_len_arg_safe_p(nexpr, maxcap, vt):
    b = xal_expr_ibound(nexpr, vt)
    return (
        al_bool((not (head(b) is None))) and
        (
            al_bool((head(b) >= 0)) and
            (al_bool((not (tail(b) is None))) and al_bool((tail(b) <= maxcap)))
        )
    )

# Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range.
def xal_i64_val_safe_p(vexpr, vt):
    return al_or(
        xal_fix61_expr_p(vexpr, vt),
        lambda: (
            lambda b:
                (
                    al_bool((not (head(b) is None))) and
                    (
                        al_bool((head(b) >= xal_i64_min_val())) and
                        (al_bool((not (tail(b) is None))) and al_bool((tail(b) <= xal_i64_max_val())))
                    )
                )
        )(xal_expr_ibound(vexpr, vt))
    )

# Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch.
def xal_i32_val_safe_p(vexpr, vt):
    b = xal_expr_ibound(vexpr, vt)
    return (
        al_bool((not (head(b) is None))) and
        (
            al_bool((head(b) >= xal_i32_min_val())) and
            (al_bool((not (tail(b) is None))) and al_bool((tail(b) <= xal_i32_max_val())))
        )
    )

# Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`.
def xal_u8_val_safe_p(vexpr, vt):
    b = xal_expr_ibound(vexpr, vt)
    return (
        al_bool((not (head(b) is None))) and
        (al_bool((head(b) >= 0)) and (al_bool((not (tail(b) is None))) and al_bool((tail(b) <= 255))))
    )

# Verifies that every operand of an arithmetic expression can safely convert to a runtime float value.
def xal_f32_args_safe_p(args, vt):
    if (args is None):
        return True
    elif al_truthy(xal_f32_val_safe_p(head(args), vt)):
        return xal_f32_args_safe_p(tail(args), vt)
    else:
        return None

# Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model.
def xal_f32_val_safe_p(vexpr, vt):
    if numberp(vexpr):
        return True
    elif symbolp(vexpr):
        k = vt.get(vexpr)
        return (
            True
            if al_eq(k, sym("float"))
            else (
                True
                if (al_eq(k, sym("int")) and (not al_truthy(xal_vt_is_exact_int_p(vt, vexpr))))
                else al_or(
                    xal_vt_is_fix_p(vt, vexpr),
                    lambda: (
                        al_bool((not (head(xal_vt_get_ibound(vt, vexpr)) is None))) or
                        al_bool((not (tail(xal_vt_get_ibound(vt, vexpr)) is None)))
                    )
                )
            )
        )
    elif (pairp(vexpr) and al_truthy(xal_proper_list_p(vexpr)) and symbolp(head(vexpr))):
        hd = head(vexpr)
        args = tail(vexpr)
        alen = xal_proper_list_len(args)
        if (al_eq(hd, sym("+")) or al_eq(hd, sym("*"))):
            return xal_f32_args_safe_p(args, vt)
        elif al_eq(hd, sym("-")):
            return (xal_f32_args_safe_p(args, vt) if (alen >= 1) else None)
        elif (al_eq(hd, sym("/")) or al_eq(hd, sym("mod"))):
            return (
                (
                    (
                        xal_div_divisor_safe_p(nth(1, args), vt, None)
                        if al_truthy(xal_f32_val_safe_p(nth(1, args), vt))
                        else None
                    )
                    if al_truthy(xal_f32_val_safe_p(nth(0, args), vt))
                    else None
                )
                if al_num_eq(alen, 2)
                else None
            )
        elif (al_eq(hd, sym("f32-vec-ref")) or
            al_eq(hd, sym("i32-vec-ref")) or
            al_eq(hd, sym("u8-vec-ref")) or
            al_eq(hd, sym("i64-vec-ref")) or
            al_eq(hd, sym("i32-vec-dot"))):
            return xal_vec_safe_p(hd, args, vt)
        elif ((al_eq(hd, sym("i32-vec-sum")) or al_eq(hd, sym("i32-vec-len"))) and al_num_eq(alen, 1)):
            return (symbolp(head(args)) and al_eq(vt.get(head(args)), sym("i32vec")))
        elif ((al_eq(hd, sym("u8-vec-sum")) or al_eq(hd, sym("u8-vec-len"))) and al_num_eq(alen, 1)):
            return (symbolp(head(args)) and al_eq(vt.get(head(args)), sym("u8vec")))
        elif ((al_eq(hd, sym("i64-vec-sum")) or al_eq(hd, sym("i64-vec-len"))) and al_num_eq(alen, 1)):
            return (symbolp(head(args)) and al_eq(vt.get(head(args)), sym("i64vec")))
        elif (al_eq(hd, sym("f32-vec-len")) and al_num_eq(alen, 1)):
            return (symbolp(head(args)) and al_eq(vt.get(head(args)), sym("f32vec")))
        elif ((al_eq(hd, sym("len")) or al_eq(hd, sym("length"))) and al_num_eq(alen, 1)):
            return True
        else:
            return None
    else:
        return None

# Validates that every element in a literal list fits the target typed vector's element domain.
# A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
def xal_vec_elems_safe_p(kind, xs, vt, quoted):
    if (xs is None):
        return True
    else:
        x = head(xs)
        lit_ok = (al_bool((quoted is None)) or (numberp(x) or (al_eq(kind, sym("f32")) and f64p(x))))
        ok = (
            (xal_i64_val_safe_p(x, vt) if al_eq(kind, sym("i64")) else (xal_i32_val_safe_p(x, vt) if al_eq(kind, sym("i32")) else (xal_u8_val_safe_p(x, vt) if al_eq(kind, sym("u8")) else xal_f32_val_safe_p(x, vt))))
            if al_truthy(lit_ok)
            else None
        )
        if al_truthy(ok):
            return xal_vec_elems_safe_p(kind, tail(xs), vt, quoted)
        else:
            return None

# Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap.
def xal_vec_from_list_safe_p(kind, lexpr, maxcap, vt):
    return xal_let_ok_nil(
        elems(xal_literal_list_elems(lexpr))(),
        (
            lambda k:
                (
                    (
                        xal_vec_elems_safe_p(kind, elems, vt, xaln_tag_p(lexpr, sym("quote")))
                        if (k <= maxcap)
                        else None
                    )
                    if (k >= 0)
                    else None
                )
        )(xal_proper_list_len(elems))
    )

# Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
# what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
# and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
# local
def xal_vt_lt_vlen_via_eq_p(vt, isym, vexpr):
    return xal_t12_lt_vlen_peer_p(xal_vt_get_list_k(vt, 5), vt, isym, vexpr)

# Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`.
def xal_t12_lt_vlen_peer_p(pairs, vt, isym, vexpr):
    if (pairs is None):
        return None
    elif (al_eq(head(head(pairs)), isym) and al_truthy(xal_vec_same_len_p(tail(head(pairs)), vexpr, vt))):
        return True
    else:
        return xal_t12_lt_vlen_peer_p(tail(pairs), vt, isym, vexpr)

# Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts.
def xal_vec_idx_safe_p(vexpr, iexpr, vt):
    ib = xal_expr_ibound(iexpr, vt)
    rg = xal_vec_known_len_range(vexpr, vt)
    ml = head(rg)
    if ((not (head(ib) is None)) and (head(ib) >= 0) and (not (tail(ib) is None)) and (tail(ib) < ml)):
        return True
    elif symbolp(iexpr):
        vsym = xal_vec_base_sym(vexpr, vt)
        lsym = xal_vec_expr_len_sym(vexpr, vt)
        return (
            (
                al_or(
                    (xal_vt_is_lt_vlen_p(vt, iexpr, vsym) if (not (vsym is None)) else None),
                    lambda: al_or(
                        (xal_vt_is_lt_vlen_p(vt, iexpr, lsym) if (not (lsym is None)) else None),
                        lambda: (xal_vt_lt_vlen_via_eq_p(vt, iexpr, vsym) if (not (vsym is None)) else None)
                    )
                )
                if (head(ib) >= 0)
                else None
            )
            if (not (head(ib) is None))
            else None
        )
    else:
        return None

# Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap.
def xal_vec_start_safe_p(vexpr, sexpr, vt):
    sb = xal_expr_ibound(sexpr, vt)
    rg = xal_vec_known_len_range(vexpr, vt)
    ml = head(rg)
    if ((not (head(sb) is None)) and (head(sb) >= 0) and (not (tail(sb) is None)) and (tail(sb) <= ml)):
        return True
    elif symbolp(sexpr):
        vsym = xal_vec_base_sym(vexpr, vt)
        lsym = xal_vec_expr_len_sym(vexpr, vt)
        return (
            (
                al_or(
                    (xal_vt_is_le_vlen_p(vt, sexpr, vsym) if (not (vsym is None)) else None),
                    lambda: (xal_vt_is_le_vlen_p(vt, sexpr, lsym) if (not (lsym is None)) else None)
                )
                if (head(sb) >= 0)
                else None
            )
            if (not (head(sb) is None))
            else None
        )
    else:
        return None

# Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering.
def xal_vec_safe_op_p(hd):
    return (
        al_eq(hd, sym("i64-vec-make")) or
        (
            al_eq(hd, sym("i64-vec-from-list")) or
            (
                al_eq(hd, sym("i64-vec-ref")) or
                (
                    al_eq(hd, sym("i64-vec-set")) or
                    (
                        al_eq(hd, sym("i32-vec-make")) or
                        (
                            al_eq(hd, sym("i32-vec-from-list")) or
                            (
                                al_eq(hd, sym("i32-vec-ref")) or
                                (
                                    al_eq(hd, sym("i32-vec-set")) or
                                    (
                                        al_eq(hd, sym("i32-vec-add")) or
                                        (
                                            al_eq(hd, sym("i32-vec-dot")) or
                                            (
                                                al_eq(hd, sym("u8-vec-make")) or
                                                (
                                                    al_eq(hd, sym("u8-vec-from-list")) or
                                                    (
                                                        al_eq(hd, sym("u8-vec-ref")) or
                                                        (
                                                            al_eq(hd, sym("u8-vec-set")) or
                                                            (
                                                                al_eq(hd, sym("u8-vec-find")) or
                                                                (
                                                                    al_eq(hd, sym("f32-vec-make")) or
                                                                    (
                                                                        al_eq(hd, sym("f32-vec-from-list")) or
                                                                        (
                                                                            al_eq(hd, sym("f32-vec-ref")) or
                                                                            (
                                                                                al_eq(hd, sym("f32-vec-set")) or
                                                                                (
                                                                                    al_eq(hd, sym("f32-vec-add")) or
                                                                                    (al_eq(hd, sym("f32-vec-dot")) or al_eq(hd, sym("f32-vec-scale")))
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops.
def xal_vec_safe_p(op, args, vt):
    alen = xal_proper_list_len(args)
    if (al_eq(op, sym("i64-vec-make")) and al_num_eq(alen, 2)):
        return (
            xal_i64_val_safe_p(nth(1, args), vt)
            if al_truthy(xal_vec_len_arg_safe_p(nth(0, args), xal_i64vec_max_len(), vt))
            else None
        )
    elif (al_eq(op, sym("i64-vec-from-list")) and al_num_eq(alen, 1)):
        return xal_vec_from_list_safe_p(sym("i64"), nth(0, args), xal_i64vec_max_len(), vt)
    elif (al_eq(op, sym("i64-vec-ref")) and al_num_eq(alen, 2)):
        return xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("i64-vec-set")) and al_num_eq(alen, 3)):
        return (
            xal_i64_val_safe_p(nth(2, args), vt)
            if al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))
            else None
        )
    elif (al_eq(op, sym("i32-vec-make")) and al_num_eq(alen, 2)):
        return (
            xal_i32_val_safe_p(nth(1, args), vt)
            if al_truthy(xal_vec_len_arg_safe_p(nth(0, args), xal_i32vec_max_len(), vt))
            else None
        )
    elif (al_eq(op, sym("i32-vec-from-list")) and al_num_eq(alen, 1)):
        return xal_vec_from_list_safe_p(sym("i32"), nth(0, args), xal_i32vec_max_len(), vt)
    elif (al_eq(op, sym("i32-vec-ref")) and al_num_eq(alen, 2)):
        return xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("i32-vec-set")) and al_num_eq(alen, 3)):
        return (
            xal_i32_val_safe_p(nth(2, args), vt)
            if al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))
            else None
        )
    elif ((al_eq(op, sym("i32-vec-add")) or al_eq(op, sym("i32-vec-dot"))) and al_num_eq(alen, 2)):
        return xal_vec_same_len_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("u8-vec-make")) and al_num_eq(alen, 2)):
        return (
            xal_u8_val_safe_p(nth(1, args), vt)
            if al_truthy(xal_vec_len_arg_safe_p(nth(0, args), xal_u8vec_max_len(), vt))
            else None
        )
    elif (al_eq(op, sym("u8-vec-from-list")) and al_num_eq(alen, 1)):
        return xal_vec_from_list_safe_p(sym("u8"), nth(0, args), xal_u8vec_max_len(), vt)
    elif (al_eq(op, sym("u8-vec-ref")) and al_num_eq(alen, 2)):
        return xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("u8-vec-set")) and al_num_eq(alen, 3)):
        return (
            xal_u8_val_safe_p(nth(2, args), vt)
            if al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))
            else None
        )
    elif (al_eq(op, sym("u8-vec-find")) and al_num_eq(alen, 3)):
        return (
            xal_vec_start_safe_p(nth(0, args), nth(2, args), vt)
            if al_truthy(xal_u8_val_safe_p(nth(1, args), vt))
            else None
        )
    elif (al_eq(op, sym("f32-vec-make")) and al_num_eq(alen, 2)):
        return (
            xal_f32_val_safe_p(nth(1, args), vt)
            if al_truthy(xal_vec_len_arg_safe_p(nth(0, args), xal_f32vec_max_len(), vt))
            else None
        )
    elif (al_eq(op, sym("f32-vec-from-list")) and al_num_eq(alen, 1)):
        return xal_vec_from_list_safe_p(sym("f32"), nth(0, args), xal_f32vec_max_len(), vt)
    elif (al_eq(op, sym("f32-vec-ref")) and al_num_eq(alen, 2)):
        return xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("f32-vec-set")) and al_num_eq(alen, 3)):
        return (
            xal_f32_val_safe_p(nth(2, args), vt)
            if al_truthy(xal_vec_idx_safe_p(nth(0, args), nth(1, args), vt))
            else None
        )
    elif ((al_eq(op, sym("f32-vec-add")) or al_eq(op, sym("f32-vec-dot"))) and al_num_eq(alen, 2)):
        return xal_vec_same_len_p(nth(0, args), nth(1, args), vt)
    elif (al_eq(op, sym("f32-vec-scale")) and al_num_eq(alen, 2)):
        return xal_f32_val_safe_p(nth(1, args), vt)
    else:
        return None

# Alias delegating typed-vector safety checks to `xal-vec-safe-p`.
def xal_i64vec_safe_p(op, args, vt):
    return xal_vec_safe_p(op, args, vt)

# Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
# Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
def xal_typed_param_kinds(ptypes, smap, dmap, acc):
    if (ptypes is None):
        return cons(True, reverse(acc))
    else:
        k = xal_type_kind(head(ptypes), smap, dmap)
        if (k is None):
            return cons(None, None)
        else:
            return xal_typed_param_kinds(tail(ptypes), smap, dmap, cons(k, acc))

# Zips generic type parameter names with instantiated kind arguments into a substitution map.
def xal_make_tp_env(tps, ks, acc):
    if ((tps is None) or (ks is None)):
        return acc
    else:
        return xal_make_tp_env(tail(tps), tail(ks), map_put(acc, head(tps), head(ks)))

# Resolves a list of field types under a generic type-parameter map into concrete internal kinds.
def xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, acc):
    if (ftypes is None):
        return reverse(acc)
    else:
        return xal_field_kinds_list_in(tail(ftypes), tp_env, smap, dmap, cons(xal_field_type_kind_in(head(ftypes), tp_env, smap, dmap), acc))

# Monomorphic wrapper resolving a struct or variant's field types into internal kinds.
def xal_field_kinds_list(ftypes, smap, dmap, acc):
    return xal_field_kinds_list_in(ftypes, None, smap, dmap, acc)

# Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters.
def xal_unify_typelist(fts, aks, tps, tp_env, smap, dmap):
    if ((fts is None) and (aks is None)):
        return cons(True, tp_env)
    elif ((fts is None) or (aks is None)):
        return cons(None, None)
    else:
        return xal_let_ok(
            (r(xal_unify_type_term(head(fts), head(aks), tps, tp_env, smap, dmap)))(),
            xal_unify_typelist(tail(fts), tail(aks), tps, r, smap, dmap)
        )

# Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`.
def xal_unify_type_term(ft, arg_k, tps, tp_env, smap, dmap):
    if al_truthy(xal_t14_ref_type_p(ft)):
        rk = xal_t14_ref_kind(ft, tp_env, smap, dmap)
        if (rk is None):
            return xal_unify_type_term(head(tail(ft)), arg_k, tps, tp_env, smap, dmap)
        elif al_truthy(xal_kind_boundary_ok_p(arg_k, xal_t14_value_kind(rk), True)):
            return cons(True, tp_env)
        else:
            return cons(None, None)
    elif (symbolp(ft) and (not (member(ft, tps) is None))):
        if (ft in tp_env):
            if al_equal(tp_env.get(ft), arg_k):
                return cons(True, tp_env)
            else:
                return cons(None, None)
        else:
            return cons(True, map_put(tp_env, ft, arg_k))
    elif (pairp(ft) and al_truthy(xal_proper_list_p(ft)) and symbolp(head(ft))):
        hs = string_downcase(str(head(ft)))
        fargs = tail(ft)
        if (al_equal(hs, "list") and
            al_num_eq(xal_proper_list_len(fargs), 1) and
            al_truthy(xal_list_kind_p(arg_k))):
            return xal_unify_type_term(head(fargs), head(tail(arg_k)), tps, tp_env, smap, dmap)
        elif (pairp(arg_k) and
            (al_truthy(xaln_tag_p(arg_k, sym("data"))) or al_truthy(xaln_tag_p(arg_k, sym("struct")))) and
            al_truthy(xaln_tag_p(ft, head(tail(arg_k))))):
            nm = head(tail(arg_k))
            all_ps = (xal_darec_all_params(dmap.get(nm)) if (al_truthy(xaln_tag_p(arg_k, sym("data"))) and (not (dmap is None)) and (nm in dmap)) else (xal_srec_all_params(smap.get(nm)) if (al_truthy(xaln_tag_p(arg_k, sym("struct"))) and (not (smap is None)) and (nm in smap)) else None))
            vfargs = (
                xal_filter_type_args(fargs, all_ps, None)
                if ((not (all_ps is None)) and al_num_eq(xal_proper_list_len(fargs), xal_proper_list_len(all_ps)))
                else fargs
            )
            if al_num_eq(xal_proper_list_len(vfargs), xal_proper_list_len(xal_kind_targs(arg_k))):
                return xal_unify_typelist(vfargs, xal_kind_targs(arg_k), tps, tp_env, smap, dmap)
            else:
                return cons(None, None)
        else:
            return cons(None, None)
    else:
        fk = xal_field_type_kind_in(ft, None, smap, dmap)
        if al_equal(fk, arg_k):
            return cons(True, tp_env)
        else:
            return cons(None, None)

# Materializes the ordered list of inferred type arguments once unification has bound every type parameter.
def xal_resolve_targs_from_map(tps, tp_env, acc):
    if (tps is None):
        return cons(True, reverse(acc))
    elif (not (head(tps) in tp_env)):
        return cons(None, None)
    else:
        return xal_resolve_targs_from_map(tail(tps), tp_env, cons(tp_env.get(head(tps)), acc))

# Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
# (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
def xal_typed_infer_ctor_args(args, ftypes, tps, tp_env, vt, tsigs, tenv, astrs):
    if ((args is None) and (ftypes is None)):
        return cons(True, cons(tp_env, reverse(astrs)))
    elif ((args is None) or (ftypes is None)):
        return cons(None, None)
    else:
        ft = head(ftypes)
        ref = (
            xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            if al_truthy(xal_t14_ref_type_p(ft))
            else None
        )
        ek = (tp_env.get(ft) if (symbolp(ft) and al_truthy(member(ft, tps)) and (ft in tp_env)) else None)
        ar = xal_typed_expr(head(args), vt, tsigs, tenv, None, ek)
        if (ar is None):
            return cons(None, None)
        else:
            return xal_let_ok_or(
                xal_fail_cons,
                (ur(xal_unify_type_term(ft, xal_strip_utd(head(ar)), tps, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))))(),
                xal_typed_infer_ctor_args(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xal_t14_pack(ref, tail(ar)), astrs))
            )

# Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape).
def xal_contract_infer_ctor_args(args, ftypes, tps, tp_env, vt, tsigs, tenv, astrs):
    if ((args is None) and (ftypes is None)):
        return cons(True, cons(tp_env, reverse(astrs)))
    elif ((args is None) or (ftypes is None)):
        return cons(None, None)
    else:
        ft = head(ftypes)
        ref = (
            xal_t14_ref_kind(ft, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
            if al_truthy(xal_t14_ref_type_p(ft))
            else None
        )
        ek = (tp_env.get(ft) if (symbolp(ft) and al_truthy(member(ft, tps)) and (ft in tp_env)) else None)
        ar = xal_contract_term(head(args), vt, tsigs, tenv, ek)
        if (ar is None):
            return cons(None, None)
        else:
            return xal_let_ok_or(
                xal_fail_cons,
                (ur(xal_unify_type_term(ft, xal_strip_utd(head(ar)), tps, tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))))(),
                xal_contract_infer_ctor_args(tail(args), tail(ftypes), tps, ur, vt, tsigs, tenv, cons(xal_t14_pack(ref, tail(ar)), astrs))
            )

# PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
# data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
# get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
# test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
# (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
# Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
def xal_taint_kind(k):
    if al_eq(k, sym("bool")):
        return sym("tbool")
    else:
        return k

# True for an unvalidated (utd . K) kind.
def xal_utd_p(k):
    return (xaln_tag_p(k, sym("utd")) if pairp(k) else None)

# Strip a top-level unvalidated wrapper.
def xal_strip_utd(k):
    if al_truthy(xal_utd_p(k)):
        return tail(k)
    else:
        return k

# Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint).
def xal_utd_kind(k):
    if (al_eq(k, sym("bool")) or al_eq(k, sym("tbool"))):
        return sym("tbool")
    elif ((k is None) or al_eq(k, sym("aval")) or al_truthy(xal_utd_p(k))):
        return k
    else:
        return cons(sym("utd"), k)

# True for an unvalidated int.
def xal_utd_int_p(k):
    return (al_eq(tail(k), sym("int")) if al_truthy(xal_utd_p(k)) else None)

# May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
# unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
# closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
def xal_kind_boundary_ok_p(actual, expected, allow_tbool):
    return (
        True
        if al_equal(actual, expected)
        else al_or(
            (
                (al_equal(tail(actual), expected) and al_bool((not al_eq(expected, sym("bool")))))
                if al_truthy(xal_utd_p(actual))
                else None
            ),
            lambda: al_or(
                (
                    (al_eq(actual, sym("tbool")) and al_eq(expected, sym("bool")))
                    if al_truthy(allow_tbool)
                    else None
                ),
                lambda: al_or(
                    xal_t12_symset_flow_ok_p(xal_strip_utd(actual), expected),
                    lambda: xal_t18_kind_flow_ok_p(xal_strip_utd(actual), expected)
                )
            )
        )
    )

# Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
# closed symbol unions; nil otherwise.
def xal_kind_join(a, b):
    if al_equal(a, b):
        return a
    elif (al_truthy(xal_utd_p(a)) and al_equal(tail(a), b)):
        return a
    elif (al_truthy(xal_utd_p(b)) and al_equal(tail(b), a)):
        return b
    elif (al_truthy(xal_t12_symset_kind_p(a)) and al_truthy(xal_t12_symset_kind_p(b))):
        return xal_t12_symset_join(a, b)
    elif al_truthy(xal_t18_kind_flow_ok_p(a, b)):
        return a
    else:
        return None

# Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
# unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
def xal_int_operand_pair_ok_p(ka, kb, is_fx):
    return (
        True
        if (al_eq(ka, sym("int")) and al_eq(kb, sym("int")))
        else (
            al_or(
                (xal_utd_int_p(kb) if al_eq(ka, sym("int")) else None),
                lambda: (al_eq(kb, sym("int")) if al_truthy(xal_utd_int_p(ka)) else None)
            )
            if (not al_truthy(is_fx))
            else None
        )
    )

# Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
# (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
def xal_int_arith_kind(ks):
    if (member(sym("int"), ks) is None):
        return cons(sym("utd"), sym("int"))
    else:
        return sym("int")

# Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order).
def xal_utd_arith_fold(aop, items, acc):
    if (items is None):
        return acc
    else:
        return xal_utd_arith_fold(aop, tail(items), ("(aUtdInt " + xal_lean_str(aop) + " " + acc + " " + head(items) + ")"))

# Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
# operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
# does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
def xal_int_arith_term(aop, ks, rs):
    if al_truthy(xal_utd_p(xal_int_arith_kind(ks))):
        return xal_utd_arith_fold(aop, tail(rs), head(rs))
    elif (al_equal(aop, "Int.fdiv") or al_equal(aop, "Int.fmod")):
        return ("(" + aop + " " + nth(0, rs) + " " + nth(1, rs) + ")")
    else:
        return xal_fold_infix(aop, tail(rs), head(rs))

# Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind.
def xal_boolish_p(r):
    return (
        al_or(xaln_tag_p(r, sym("bool")), lambda: xaln_tag_p(r, sym("tbool")))
        if (not (r is None))
        else None
    )

# Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`).
def xal_real_bool_head_p(hd, tsigs):
    return (
        (al_bool((not (tsigs is None))) and al_bool((hd in tsigs))) or
        al_bool((not (member(
            hd,
            [
                sym("eq"),
                sym("equal"),
                sym("not"),
                sym("null"),
                sym("pairp"),
                sym("has"),
                sym("map-has"),
                sym("and"),
                sym("or"),
                sym("if"),
                sym("cond"),
                sym("case"),
                sym("match"),
                sym("progn"),
                sym("with-arena"),
                sym("let"),
                sym("par-let"),
                sym("let*"),
                sym("->>"),
                sym("<"),
                sym("<="),
                sym(">"),
                sym(">="),
                sym("="),
                sym("fx<"),
                sym("fx<="),
                sym("fx>"),
                sym("fx>="),
                sym("fx=")
            ]
        ) is None)))
    )

# A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
# calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
def xal_taint_result(expr, tsigs, r):
    if ((not (r is None)) and
        al_eq(head(r), sym("bool")) and
        pairp(expr) and
        symbolp(head(expr)) and
        (not al_truthy(xal_real_bool_head_p(head(expr), tsigs)))):
        return cons(sym("tbool"), tail(r))
    else:
        return r

# Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`.
def xal_kinds_all_real_p(ks):
    if (ks is None):
        return True
    elif al_eq(head(ks), sym("bool")):
        return xal_kinds_all_real_p(tail(ks))
    else:
        return None

# Returns the last element of a non-empty list of operand kinds (used for `and` result typing).
def xal_last_kind(ks):
    if (tail(ks) is None):
        return head(ks)
    else:
        return xal_last_kind(tail(ks))

# and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand.
def xal_andor_kind(hd, ks):
    if (ks is None):
        return sym("bool")
    elif al_eq(hd, sym("and")):
        return xal_last_kind(ks)
    elif al_truthy(xal_kinds_all_real_p(ks)):
        return sym("bool")
    else:
        return sym("tbool")

# Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`.
def xal_typed_bool_operands(args, vt, tsigs, tenv, ks, ss):
    if (args is None):
        return cons(True, [reverse(ks), reverse(ss)])
    else:
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"))
        if al_truthy(xal_boolish_p(r)):
            return xal_typed_bool_operands(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))
        else:
            return cons(None, None)

# Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`.
def xal_contract_bool_operands(args, vt, tsigs, tenv, ks):
    if (args is None):
        return cons(True, reverse(ks))
    else:
        r = xal_contract_term(head(args), vt, tsigs, tenv, sym("bool"))
        if al_truthy(xal_boolish_p(r)):
            return xal_contract_bool_operands(tail(args), vt, tsigs, tenv, cons(head(r), ks))
        else:
            return cons(None, None)

# Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
# 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
# is marked exact-int instead and never gains a wrap/trap assumption.
def xal_typed_bind_vars(params, kinds, ptypes, vt, allow_big):
    if ((params is None) or (kinds is None)):
        return vt
    else:
        p = head(params)
        pt = al_list_head_or(ptypes, None)
        k = xal_taint_kind(head(kinds))
        vt1 = map_put(vt, p, k)
        vt2 = (xal_vt_mark_exact_int(vt1, p) if (al_eq(k, sym("int")) and al_truthy(xal_int_exact_type_p(pt))) else (xal_vt_mark_fix(vt1, p) if (al_eq(k, sym("int")) and (allow_big is None) and (not al_truthy(xal_int_exact_type_p(pt)))) else vt1))
        return xal_typed_bind_vars(tail(params), tail(kinds), (tail(ptypes) if pairp(ptypes) else None), vt2, allow_big)

# Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders.
def xal_fmt_typed_params_loop(params, kinds, acc):
    if (params is None):
        return xal_join(reverse(acc), " ")
    else:
        tstr = xal_kind_lean_type(head(kinds))
        return xal_fmt_typed_params_loop(tail(params), tail(kinds), cons(("(" + xal_lean_var(head(params)) + " : " + tstr + ")"), acc))

# Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers.
def xal_typed_arith_op(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("+")):
        return "+"
    elif al_equal(__xar_case_k, sym("-")):
        return "-"
    elif al_equal(__xar_case_k, sym("*")):
        return "*"
    elif al_equal(__xar_case_k, sym("/")):
        return "Int.fdiv"
    elif al_equal(__xar_case_k, sym("mod")):
        return "Int.fmod"
    else:
        return None

# Maps numeric and fixnum comparison operators to Lean comparison operators.
def xal_typed_cmp_op(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("<")):
        return "<"
    elif al_equal(__xar_case_k, sym("fx<")):
        return "<"
    elif al_equal(__xar_case_k, sym("<=")):
        return "<="
    elif al_equal(__xar_case_k, sym("fx<=")):
        return "<="
    elif al_equal(__xar_case_k, sym(">")):
        return ">"
    elif al_equal(__xar_case_k, sym("fx>")):
        return ">"
    elif al_equal(__xar_case_k, sym(">=")):
        return ">="
    elif al_equal(__xar_case_k, sym("fx>=")):
        return ">="
    elif al_equal(__xar_case_k, sym("=")):
        return "="
    elif al_equal(__xar_case_k, sym("fx=")):
        return "="
    else:
        return None

# Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind.
def xal_typed_expr_list(args, vt, tsigs, tenv, expected_k, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, expected_k)
        if ((r is None) or ((not (expected_k is None)) and (not al_equal(head(r), expected_k)))):
            return cons(None, None)
        else:
            return xal_typed_expr_list(tail(args), vt, tsigs, tenv, expected_k, cons(tail(r), acc))

# Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
# xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
def xal_int_args_typed(args, vt, tsigs, tenv, ks, ss):
    if (args is None):
        return cons(True, cons(reverse(ks), reverse(ss)))
    else:
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("int"))
        if ((r is None) or (not (al_eq(head(r), sym("int")) or al_truthy(xal_utd_int_p(head(r)))))):
            return cons(None, None)
        else:
            return xal_int_args_typed(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss))

# Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
# callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
def xal_typed_call_args(args, param_kinds, vt, tsigs, tenv, acc):
    if ((args is None) and (param_kinds is None)):
        return cons(True, reverse(acc))
    elif ((args is None) or (param_kinds is None)):
        return cons(None, None)
    else:
        storage = head(param_kinds)
        base = xal_t14_value_kind(storage)
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, base)
        if ((r is None) or (not al_truthy(xal_kind_boundary_ok_p(head(r), base, True)))):
            return cons(None, None)
        else:
            return xal_typed_call_args(tail(args), tail(param_kinds), vt, tsigs, tenv, cons(xal_t14_pack(storage, tail(r)), acc))

# Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names.
def xal_collect_let_bound_set(binds, acc):
    if (binds is None):
        return acc
    else:
        b = head(binds)
        if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)):
            vs = (head(b) if symbolp(head(b)) else (head(head(b)) if (pairp(head(b)) and symbolp(head(head(b)))) else None))
            return xal_collect_let_bound_set(tail(binds), (acc if (vs is None) else map_put(acc, vs, True)))
        else:
            return xal_collect_let_bound_set(tail(binds), acc)

# Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list.
# local
def xal_param_vlens_list(ptypes, acc):
    if (ptypes is None):
        return reverse(acc)
    else:
        return xal_param_vlens_list(tail(ptypes), cons(xal_packed_vec_type_len(head(ptypes)), acc))

# Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors.
# local
def xal_vlen_param_facts(params, ptypes, acc):
    if ((params is None) or (ptypes is None)):
        return reverse(acc)
    else:
        vl = xal_packed_vec_type_len(head(ptypes))
        return xal_vlen_param_facts(tail(params), tail(ptypes), (acc if (vl is None) else cons(cons(head(params), vl), acc)))

# Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`.
# local
def xal_vt_mark_vlen_params(vfacts, vt):
    if (vfacts is None):
        return vt
    else:
        return xal_vt_mark_vlen_params(tail(vfacts), xal_vt_mark_vlen_exact(vt, head(head(vfacts)), tail(head(vfacts))))

# Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions.
# local
def xal_vlen_typed_binders(vfacts, idx, acc):
    if (vfacts is None):
        return reverse(acc)
    else:
        vf = head(vfacts)
        lv = xal_lean_var(head(vf))
        nstr = str(tail(vf))
        return xal_vlen_typed_binders(tail(vfacts), al_wrap((idx + 1)), cons(
            ("(_h_vlen" + str(idx) + " : " + lv + ".length = " + nstr + " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"),
            acc
        ))

# Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems.
# local
def xal_vlen_spec_binders(vfacts, idx, acc):
    if (vfacts is None):
        return reverse(acc)
    else:
        vf = head(vfacts)
        lv = xal_lean_var(head(vf))
        nstr = str(tail(vf))
        return xal_vlen_spec_binders(tail(vfacts), al_wrap((idx + 1)), cons(("(_h_vlen" + str(idx) + " : " + lv + ".length = " + nstr + ")"), acc))

# Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`.
# local
def xal_vlen_arg_names(vfacts, idx, acc):
    if (vfacts is None):
        return reverse(acc)
    else:
        return xal_vlen_arg_names(tail(vfacts), al_wrap((idx + 1)), cons(("_h_vlen" + str(idx)), acc))

# Threads `let`/`let*` exact vector-length facts across bindings for return-length verification.
# local
def xal_exact_vlen_let_binds(binds, vt, vt_cur, tsigs, seq_p, bound_set):
    if (binds is None):
        return vt_cur
    else:
        b = head(binds)
        lp = (xal_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)) else None)
        if (lp is None):
            return vt_cur
        else:
            vsym = al_at(lp, 0)
            rhs = head(tail(b))
            ev_vt = (vt_cur if al_truthy(seq_p) else vt)
            vt1 = xal_vt_clear_nz(vt_cur, vsym)
            vt2 = xal_vt_bind_i64vec_info_in(vt1, vsym, rhs, ev_vt, bound_set)
            ex = xal_expr_exact_vec_len(rhs, ev_vt, tsigs)
            vt3 = (vt2 if (ex is None) else xal_vt_mark_vlen_exact(vt2, vsym, ex))
            return xal_exact_vlen_let_binds(tail(binds), vt, vt3, tsigs, seq_p, bound_set)

# Returns the statically verified exact length of a packed-vector expression, or nil if unknown.
# local
def xal_expr_exact_vec_len(expr, vt, tsigs):
    if symbolp(expr):
        return tail(xal_vec_known_len_range(expr, vt))
    elif (pairp(expr) and al_truthy(xal_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        alen = xal_proper_list_len(args)
        if ((al_num_eq(alen, 2) and (not (xal_vec_make_max(hd) is None))) or
            (al_num_eq(alen, 1) and (not (xal_vec_from_list_max(hd) is None)))):
            return tail(xal_vec_known_len_range(expr, vt))
        elif (((al_eq(hd, sym("i64-vec-set")) or
                    al_eq(hd, sym("i32-vec-set")) or
                    al_eq(hd, sym("u8-vec-set")) or
                    al_eq(hd, sym("f32-vec-set"))) and
                al_num_eq(alen, 3)) or
            (al_eq(hd, sym("f32-vec-scale")) and al_num_eq(alen, 2))):
            return xal_expr_exact_vec_len(head(args), vt, tsigs)
        elif ((al_eq(hd, sym("i32-vec-add")) or al_eq(hd, sym("f32-vec-add"))) and al_num_eq(alen, 2)):
            la = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
            lb = xal_expr_exact_vec_len(nth(1, args), vt, tsigs)
            if ((not (la is None)) and (not (lb is None)) and al_num_eq(la, lb)):
                return la
            else:
                return None
        elif al_truthy(xal_t21c_vecx_op_p(hd)):
            return xal_t21c_exact_vec_len(hd, args, vt, tsigs)
        elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
            return xal_progn_exact_vec_len(args, vt, tsigs)
        elif (al_eq(hd, sym("if")) and al_num_eq(alen, 3)):
            cond_e = nth(0, args)
            lt = xal_expr_exact_vec_len(nth(1, args), xal_vt_add_nz_from_pred(cond_e, vt), tsigs)
            lf = xal_expr_exact_vec_len(nth(2, args), xal_vt_add_nz_from_pred([sym("not"), cond_e], vt), tsigs)
            if ((not (lt is None)) and (not (lf is None)) and al_num_eq(lt, lf)):
                return lt
            else:
                return None
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
            (alen >= 2) and
            al_truthy(xal_proper_list_p(head(args)))):
            seq_p = al_eq(hd, sym("let*"))
            bset = (None if al_truthy(seq_p) else xal_collect_let_bound_set(head(args), {}))
            vt2 = xal_exact_vlen_let_binds(head(args), vt, vt, tsigs, seq_p, bset)
            return xal_progn_exact_vec_len(tail(args), vt2, tsigs)
        elif ((not (tsigs is None)) and (hd in tsigs)):
            sig = tsigs.get(hd)
            rvl = al_at(sig, 3)
            pvlens = al_at(sig, 2)
            if ((not (rvl is None)) and al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))):
                return rvl
            else:
                return None
        elif (hd in xal_vt_get_map_k(vt, 14)):
            ent = (xal_vt_get_map_k(vt, 14)).get(hd)
            rvl = head(ent)
            pvlens = tail(ent)
            if ((not (rvl is None)) and al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))):
                return rvl
            else:
                return None
        else:
            return None
    else:
        return None

# Returns the statically verified exact length of the final expression in a `progn` body, or nil.
# local
def xal_progn_exact_vec_len(exprs, vt, tsigs):
    if (exprs is None):
        return None
    elif (tail(exprs) is None):
        return xal_expr_exact_vec_len(head(exprs), vt, tsigs)
    else:
        return xal_progn_exact_vec_len(tail(exprs), vt, tsigs)

# Verifies that every call argument for a length-indexed callee parameter has the exact required length.
# local
def xal_call_vlens_ok_p(args, pvlens, vt, tsigs):
    if ((args is None) and (pvlens is None)):
        return True
    elif ((args is None) or (pvlens is None)):
        return None
    elif (head(pvlens) is None):
        return xal_call_vlens_ok_p(tail(args), tail(pvlens), vt, tsigs)
    elif al_equal(xal_expr_exact_vec_len(head(args), vt, tsigs), head(pvlens)):
        return xal_call_vlens_ok_p(tail(args), tail(pvlens), vt, tsigs)
    else:
        return None

# Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts.
def xal_typed_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur):
    if (binds is None):
        return cons(True, [reverse(pnames), reverse(vstrs), vt_cur])
    else:
        b = head(binds)
        lp = (xal_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xal_proper_list_len(b), 2)) else None)
        if (not (lp is None)):
            vsym = al_at(lp, 0)
            has_ty = al_at(lp, 1)
            vty = al_at(lp, 2)
            req_vl = (xal_packed_vec_type_len(vty) if al_truthy(has_ty) else None)
            ek = (None if (has_ty is None) else xal_type_kind(vty, xal_tenv_smap(tenv), xal_tenv_dmap(tenv)))
            if (al_truthy(has_ty) and (ek is None)):
                return cons(None, None)
            else:
                ev_vt = (vt_cur if al_truthy(seq_p) else vt)
                r = xal_typed_expr(head(tail(b)), ev_vt, tsigs, tenv, None, ek)
                rhs_vl = xal_expr_exact_vec_len(head(tail(b)), ev_vt, tsigs)
                if ((r is None) or
                    ((not (ek is None)) and (not al_equal(head(r), ek))) or
                    ((not (req_vl is None)) and (not al_equal(rhs_vl, req_vl)))):
                    return cons(None, None)
                else:
                    vt1 = xal_vt_put_var(vt_cur, vsym, head(r))
                    vt1x = (
                        xal_vt_mark_exact_int(vt1, vsym)
                        if (al_truthy(has_ty) and al_truthy(xal_int_exact_type_p(vty)))
                        else vt1
                    )
                    vt2a = (
                        xal_vt_mark_fix(vt1x, vsym)
                        if (al_truthy(xaln_tag_p(r, sym("int"))) and al_truthy(xal_fix61_expr_p(head(tail(b)), ev_vt)))
                        else vt1x
                    )
                    vt2b = xal_vt_bind_i64vec_info_in(vt2a, vsym, head(tail(b)), ev_vt, bound_set)
                    vt2 = (vt2b if (rhs_vl is None) else xal_vt_mark_vlen_exact(vt2b, vsym, rhs_vl))
                    return xal_typed_let_binds_in(tail(binds), vt, tsigs, tenv, seq_p, bound_set, cons(xal_lean_var(vsym), pnames), cons(tail(r), vstrs), vt2)
        else:
            return cons(None, None)

# Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential.
def xal_typed_let_binds(binds, vt, tsigs, tenv, seq_p, pnames, vstrs, vt_cur):
    bound_set = (None if al_truthy(seq_p) else xal_collect_let_bound_set(binds, {}))
    return xal_typed_let_binds_in(binds, vt, tsigs, tenv, seq_p, bound_set, pnames, vstrs, vt_cur)

# Emits sequential typed `let*` bindings as nested Lean `let` expressions.
def xal_typed_let_star_emit(pnames, vstrs, bstr):
    if (pnames is None):
        return bstr
    else:
        return ("(let " + head(pnames) + " := " + head(vstrs) + "; " + xal_typed_let_star_emit(tail(pnames), tail(vstrs), bstr) + ")")

# Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`.
def xal_typed_progn(exprs, vt, tsigs, tenv, expected_k):
    if (exprs is None):
        return None
    elif (tail(exprs) is None):
        return xal_typed_expr(head(exprs), vt, tsigs, tenv, None, expected_k)
    else:
        r1 = xal_typed_expr(head(exprs), vt, tsigs, tenv, None, None)
        r2 = xal_typed_progn(tail(exprs), vt, tsigs, tenv, expected_k)
        if ((r1 is None) or (r2 is None)):
            return None
        else:
            return cons(head(r2), ("(let _ := " + tail(r1) + "; " + tail(r2) + ")"))

# Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback.
def xal_typed_cond_default_p(test, vt, tenv):
    return (al_eq(test, True) and al_bool((not (test in vt))))

# Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements.
def xal_typed_cond(clauses, vt, tsigs, tenv, expected_k):
    if (clauses is None):
        if ((not (expected_k is None)) and al_truthy(xal_list_kind_p(expected_k))):
            return cons(expected_k, ("([] : " + xal_kind_lean_type(expected_k) + ")"))
        elif al_eq(expected_k, sym("bool")):
            return cons(sym("bool"), "false")
        else:
            return None
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xal_proper_list_p(cl)))):
            return None
        else:
            test = head(cl)
            body = tail(cl)
            is_default = xal_typed_cond_default_p(test, vt, tenv)
            vt_then = (vt if al_truthy(is_default) else xal_vt_add_nz_from_pred(test, vt))
            rb0 = ((
                cons(sym("bool"), "true")
                if ((expected_k is None) or al_eq(expected_k, sym("bool")))
                else None
            ) if ((body is None) and al_truthy(is_default)) else (xal_typed_expr(test, vt, tsigs, tenv, None, expected_k) if (body is None) else xal_typed_progn(body, vt_then, tsigs, tenv, expected_k)))
            if al_truthy(is_default):
                return rb0
            else:
                rc = xal_typed_expr(test, vt, tsigs, tenv, True, sym("bool"))
                vt_else = xal_vt_add_nz_from_pred([sym("not"), test], vt)
                exp_rest = (expected_k if (not (expected_k is None)) else (None if (rb0 is None) else head(rb0)))
                rr = xal_typed_cond(tail(clauses), vt_else, tsigs, tenv, exp_rest)
                rb = (
                    (
                        xal_typed_expr(test, vt, tsigs, tenv, None, head(rr))
                        if (body is None)
                        else xal_typed_progn(body, vt_then, tsigs, tenv, head(rr))
                    )
                    if ((rb0 is None) and (not (rr is None)) and (expected_k is None))
                    else rb0
                )
                if ((not (rc is None)) and
                    al_truthy(xal_boolish_p(rc)) and
                    (not (rb is None)) and
                    (not (rr is None)) and
                    (not (xal_kind_join(head(rb), head(rr)) is None))):
                    return cons(
                        xal_kind_join(head(rb), head(rr)),
                        ("(if _h : " + tail(rc) + " then " + tail(rb) + " else " + tail(rr) + ")")
                    )
                else:
                    return None

# Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`).
def xal_typed_case_one_key(k, svar, sk):
    if (al_truthy(xal_t12_symish_p(sk)) and al_truthy(xal_t12_sym_ok_p(k))):
        return ("(" + svar + " = (AVal.sym " + xal_lean_str(str(k)) + "))")
    elif (al_eq(sk, sym("int")) and numberp(k) and al_truthy(xal_safe_const_for_cmp(k, None))):
        return ("(" + svar + " = " + (("(" + str(k) + " : Int)") if (k < 0) else ("(" + str(k) + " : Int)")) + ")")
    elif (al_eq(sk, sym("str")) and stringp(k)):
        return ("(" + svar + " = " + xal_lean_bytes(k) + ")")
    elif (al_eq(sk, sym("bool")) and ((k is None) or al_eq(k, True))):
        return ("(" + svar + " = " + ("false" if (k is None) else "true") + ")")
    else:
        return None

# Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch).
def xal_typed_case_keys_cond(ks, svar, sk, acc):
    if (ks is None):
        xs = reverse(acc)
        if (xs is None):
            return None
        else:
            return xal_fold_infix("∨", tail(xs), head(xs))
    else:
        c = xal_typed_case_one_key(head(ks), svar, sk)
        if (c is None):
            return None
        else:
            return xal_typed_case_keys_cond(tail(ks), svar, sk, cons(c, acc))

# Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements.
def xal_typed_case_clauses(clauses, svar, sref, sk, vt, tsigs, tenv, expected_k):
    if (clauses is None):
        if ((not (expected_k is None)) and al_truthy(xal_list_kind_p(expected_k))):
            return cons(expected_k, ("([] : " + xal_kind_lean_type(expected_k) + ")"))
        elif al_eq(expected_k, sym("bool")):
            return cons(sym("bool"), "false")
        else:
            return None
    else:
        cl = head(clauses)
        keys = head(cl)
        body = tail(cl)
        if (al_eq(keys, sym("else")) or al_eq(keys, True)):
            return xal_typed_progn(body, vt, tsigs, tenv, expected_k)
        elif (keys is None):
            return xal_typed_case_clauses(tail(clauses), svar, sref, sk, vt, tsigs, tenv, expected_k)
        else:
            klist = (keys if (pairp(keys) and al_truthy(xal_proper_list_p(keys))) else [keys])
            cstr = xal_typed_case_keys_cond(klist, svar, sk, None)
            if (cstr is None):
                return None
            else:
                single_int = (
                    al_eq(sk, sym("int")) and
                    (symbolp(sref) and (al_bool((tail(klist) is None)) and numberp(head(klist))))
                )
                vt_then = (xal_vt_add_nz_from_pred([sym("="), sref, head(klist)], vt) if al_truthy(single_int) else vt)
                vt_else = (
                    xal_vt_add_nz_from_pred([sym("not"), [sym("="), sref, head(klist)]], vt)
                    if al_truthy(single_int)
                    else vt
                )
                rb0 = xal_typed_progn(body, vt_then, tsigs, tenv, expected_k)
                exp_rest = (expected_k if (not (expected_k is None)) else (None if (rb0 is None) else head(rb0)))
                rr = xal_typed_case_clauses(tail(clauses), svar, sref, sk, vt_else, tsigs, tenv, exp_rest)
                rb = (
                    xal_typed_progn(body, vt_then, tsigs, tenv, head(rr))
                    if ((rb0 is None) and (not (rr is None)) and (expected_k is None))
                    else rb0
                )
                if ((not (rb is None)) and
                    (not (rr is None)) and
                    (not (xal_kind_join(head(rb), head(rr)) is None))):
                    return cons(
                        xal_kind_join(head(rb), head(rr)),
                        ("(if _h : " + cstr + " then " + tail(rb) + " else " + tail(rr) + ")")
                    )
                else:
                    return None

# Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean.
def xal_typed_case(scrut, clauses, vt, tsigs, tenv, expected_k):
    if ((clauses is None) or (not al_truthy(xal_valid_case_clauses_p(clauses, None)))):
        return None
    else:
        rs = xal_typed_expr(scrut, vt, tsigs, tenv, None, None)
        if (rs is None):
            return None
        else:
            sk = head(rs)
            if (not (al_eq(sk, sym("int")) or
                al_eq(sk, sym("str")) or
                al_eq(sk, sym("bool")) or
                al_truthy(xal_t12_symish_p(sk)))):
                return None
            else:
                use_let = al_bool((not (symbolp(scrut) and (scrut in vt))))
                svar = ("__xal_tc" if al_truthy(use_let) else tail(rs))
                sref = (None if al_truthy(use_let) else scrut)
                cls2 = (xal_t12_case_exhaustive_else(clauses, sk) if symbolp(scrut) else clauses)
                res = xal_typed_case_clauses(cls2, svar, sref, sk, vt, tsigs, tenv, expected_k)
                if (res is None):
                    return None
                elif al_truthy(use_let):
                    return cons(head(res), ("(let __xal_tc := " + tail(rs) + "; " + tail(res) + ")"))
                else:
                    return res

# Checks whether every sub-pattern in a struct/constructor argument list is irrefutable.
def xal_pat_list_irrefutable_p(pats, tenv):
    if (pats is None):
        return True
    elif al_truthy(xal_pat_irrefutable_p(head(pats), tenv)):
        return xal_pat_list_irrefutable_p(tail(pats), tenv)
    else:
        return None

# Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
# constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
def xal_pat_catch_all_like_p(pat, tenv):
    if (al_eq(pat, sym("_")) or al_eq(pat, sym("else")) or al_eq(pat, True)):
        return True
    elif (symbolp(pat) and (not (pat is None))):
        vmap = xal_tenv_vmap(tenv)
        return al_bool((not ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None))))
    else:
        return None

# Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct).
def xal_pat_irrefutable_p(pat, tenv):
    if ((pat is None) or al_eq(pat, True)):
        return None
    elif al_eq(pat, sym("_")):
        return True
    elif symbolp(pat):
        vmap = xal_tenv_vmap(tenv)
        if ((not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
            return None
        else:
            return True
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        smap = xal_tenv_smap(tenv)
        if ((not (smap is None)) and (head(pat) in smap) and al_truthy(al_at(smap.get(head(pat)), 3))):
            return xal_pat_list_irrefutable_p(tail(pat), tenv)
        else:
            return None
    else:
        return None

# Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable.
def xal_pat_top_ctor_covered(pat, tenv):
    vmap = xal_tenv_vmap(tenv)
    if (symbolp(pat) and (not (vmap is None)) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
        return al_at(vmap.get(pat), 1)
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not (vmap is None)) and
        (head(pat) in vmap) and
        al_truthy(xal_pat_list_irrefutable_p(tail(pat), tenv))):
        return al_at(vmap.get(head(pat)), 1)
    else:
        return None

# Checks whether a set of covered variant names includes every constructor of an ADT.
def xal_all_variants_covered_p(vs, seen_ctors):
    if (vs is None):
        return True
    elif (al_at(head(vs), 0) in seen_ctors):
        return xal_all_variants_covered_p(tail(vs), seen_ctors)
    else:
        return None

# Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking.
def xal_clauses_have_fallback_p(clauses, tenv):
    if (clauses is None):
        return None
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        from_or = (al_at(item, 1) if vecp(item) else None)
        sr = xal_split_match_clause(cl)
        if ((not (al_at(sr, 0) is None)) and (al_at(sr, 2) is None)):
            p = al_at(sr, 1)
            if ((not (al_truthy(from_or) and al_truthy(xal_pat_or_lit_t_p(p)))) and
                (al_truthy(xal_pat_irrefutable_p(p, tenv)) or (al_eq(p, True) and pairp(clauses)))):
                return True
            else:
                return xal_clauses_have_fallback_p(tail(clauses), tenv)
        else:
            return xal_clauses_have_fallback_p(tail(clauses), tenv)

# Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list.
def xal_clauses_collect_top_ctors(clauses, tenv, m):
    if (clauses is None):
        return m
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        sr = xal_split_match_clause(cl)
        if ((not (al_at(sr, 0) is None)) and (al_at(sr, 2) is None)):
            vn = xal_pat_top_ctor_covered(al_at(sr, 1), tenv)
            return xal_clauses_collect_top_ctors(tail(clauses), tenv, (m if (vn is None) else map_put(m, vn, True)))
        else:
            return xal_clauses_collect_top_ctors(tail(clauses), tenv, m)

# Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm.
def xal_filter_missing_unguarded(seen, rem_ctors, acc):
    if (seen is None):
        return reverse(acc)
    else:
        item = head(seen)
        vn = head(item)
        cl = tail(item)
        return xal_filter_missing_unguarded(tail(seen), rem_ctors, (acc if (vn in rem_ctors) else cons(cl, acc)))

# Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated.
def xal_typed_match_subpats(pats, ftypes, tp_env, vt, tenv, acc):
    if ((pats is None) and (ftypes is None)):
        return cons(True, [reverse(acc), vt])
    elif ((pats is None) or (ftypes is None)):
        return cons(None, None)
    else:
        smap = xal_tenv_smap(tenv)
        dmap = xal_tenv_dmap(tenv)
        fk = xal_field_type_kind_in(head(ftypes), tp_env, smap, dmap)
        return xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_t14_subpat(head(pats), fk, vt, tenv)))(),
            (
                lambda pstr:
                    (
                        lambda vt1:
                            (
                                lambda seg:
                                    xal_typed_match_subpats(tail(pats), tail(ftypes), tp_env, vt1, tenv, cons(seg, acc))
                            )((("(" + pstr + ")") if al_truthy(xal_str_contains_p(pstr, " ")) else pstr))
                    )(al_at(pinfo, 1))
            )(al_at(pinfo, 0))
        )

# Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
# unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
def xal_typed_match_pat(pat, expected_k, vt, tenv, top_p, is_last):
    return xal_typed_match_pat_core(pat, xal_strip_utd(expected_k), expected_k, vt, tenv, top_p, is_last)

# Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)?
def xal_literal_pat_p(pat):
    return (
        True
        if (pat is None)
        else (
            True
            if al_eq(pat, True)
            else (
                True
                if numberp(pat)
                else (True if stringp(pat) else (xaln_tag_p(pat, sym("quote")) if pairp(pat) else None))
            )
        )
    )

# Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
# variable pattern binds (the possibly-unvalidated scrutinee kind).
def xal_typed_match_pat_core(pat, expected_k, bind_k, vt, tenv, top_p, is_last):
    if (al_truthy(top_p) and
        (al_eq(pat, sym("_")) or
            (al_eq(pat, True) and pairp(expected_k) and al_truthy(xaln_tag_p(expected_k, sym("data")))))):
        return cons(True, ["_", vt])
    elif (al_truthy(xal_utd_p(bind_k)) and al_truthy(xal_literal_pat_p(pat))):
        return cons(None, None)
    elif (pat is None):
        if al_equal(expected_k, sym("bool")):
            return cons(True, ["false", vt])
        else:
            return cons(None, None)
    elif al_eq(pat, True):
        if al_equal(expected_k, sym("bool")):
            return cons(True, ["true", vt])
        else:
            return cons(None, None)
    elif numberp(pat):
        if al_equal(expected_k, sym("int")):
            return cons(True, [xal_lean_int(pat), vt])
        else:
            return cons(None, None)
    elif stringp(pat):
        if al_equal(expected_k, sym("str")):
            return cons(True, [xal_lean_bytes_pat(pat), vt])
        else:
            return cons(None, None)
    elif symbolp(pat):
        vmap = xal_tenv_vmap(tenv)
        if al_eq(pat, sym("_")):
            return cons(True, ["_", vt])
        elif ((not (vmap is None)) and
            (pat in vmap) and
            (al_at(vmap.get(pat), 2) is None) and
            pairp(expected_k) and
            al_truthy(xaln_tag_p(expected_k, sym("data"))) and
            al_eq(head(tail(expected_k)), al_at(vmap.get(pat), 0))):
            vi = vmap.get(pat)
            return cons(True, [("." + xal_lean_variant_ident(al_at(vi, 1))), vt])
        else:
            return cons(True, [xal_lean_var(pat), xal_vt_put_var(vt, pat, bind_k)])
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        args = tail(pat)
        vmap = xal_tenv_vmap(tenv)
        smap = xal_tenv_smap(tenv)
        if (al_eq(hd, sym("quote")) and al_num_eq(xal_proper_list_len(args), 1)):
            q = head(args)
            if ((q is None) and al_equal(expected_k, sym("bool"))):
                return cons(True, ["false", vt])
            elif (al_eq(q, True) and al_equal(expected_k, sym("bool"))):
                return cons(True, ["true", vt])
            elif (numberp(q) and al_equal(expected_k, sym("int"))):
                return cons(True, [xal_lean_int(q), vt])
            elif (stringp(q) and al_equal(expected_k, sym("str"))):
                return cons(True, [xal_lean_bytes_pat(q), vt])
            else:
                return cons(None, None)
        elif ((not (vmap is None)) and (hd in vmap)):
            vi = vmap.get(hd)
            tname = al_at(vi, 0)
            vname = al_at(vi, 1)
            fields = al_at(vi, 2)
            ftypes = al_at(vi, 3)
            tps = al_at(vi, 4)
            if (not (pairp(expected_k) and
                al_truthy(xaln_tag_p(expected_k, sym("data"))) and
                al_eq(head(tail(expected_k)), tname) and
                al_num_eq(xal_proper_list_len(args), xal_proper_list_len(fields)))):
                return cons(None, None)
            else:
                tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), {})
                return xal_let_ok_or(
                    xal_fail_cons,
                    (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, None)))(),
                    (
                        lambda pstrs:
                            (
                                lambda vt1:
                                    (
                                        lambda vn:
                                            (
                                                lambda pstr:
                                                    cons(True, [pstr, vt1])
                                            )((("." + vn) if (pstrs is None) else ("." + vn + " " + xal_join(pstrs, " "))))
                                    )(xal_lean_variant_ident(vname))
                            )(al_at(sinfo, 1))
                    )(al_at(sinfo, 0))
                )
        elif (al_truthy(xal_utd_p(bind_k)) and (not (smap is None)) and (hd in smap)):
            return cons(None, None)
        elif ((not (smap is None)) and (hd in smap) and al_truthy(al_at(smap.get(hd), 3))):
            srec = smap.get(hd)
            fields = al_at(srec, 1)
            ftypes = al_at(srec, 2)
            tps = al_at(srec, 4)
            if (not (pairp(expected_k) and
                al_truthy(xaln_tag_p(expected_k, sym("struct"))) and
                al_eq(head(tail(expected_k)), hd) and
                al_num_eq(xal_proper_list_len(args), xal_proper_list_len(fields)))):
                return cons(None, None)
            else:
                tp_env = xal_make_tp_env(tps, xal_kind_targs(expected_k), {})
                return xal_let_ok_or(
                    xal_fail_cons,
                    (sinfo(xal_typed_match_subpats(args, ftypes, tp_env, vt, tenv, None)))(),
                    (
                        lambda pstrs:
                            (lambda vt1: cons(True, [("⟨" + xal_join(pstrs, ", ") + "⟩"), vt1]))(al_at(sinfo, 1))
                    )(al_at(sinfo, 0))
                )
        else:
            return cons(None, None)
    else:
        return cons(None, None)

# Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking.
def xal_pat_bool_lit(pat):
    if (pat is None):
        return sym("bool_false")
    elif al_eq(pat, True):
        return sym("bool_true")
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        al_truthy(xaln_tag_p(pat, sym("quote"))) and
        al_num_eq(xal_proper_list_len(pat), 2)):
        q = head(tail(pat))
        if (q is None):
            return sym("bool_false")
        elif al_eq(q, True):
            return sym("bool_true")
        else:
            return None
    else:
        return None

# Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants).
def xal_match_cov_complete_p(sk, seen_ctors, cov_wild, tenv):
    if al_truthy(cov_wild):
        return True
    elif al_eq(sk, sym("bool")):
        return (al_bool((sym("bool_true") in seen_ctors)) and al_bool((sym("bool_false") in seen_ctors)))
    elif (pairp(sk) and al_truthy(xaln_tag_p(sk, sym("data")))):
        drec = xal_tenv_dmap(tenv).get(head(tail(sk)))
        return (xal_all_variants_covered_p(al_at(drec, 1), seen_ctors) if (not (drec is None)) else None)
    else:
        return None

# True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks.
def xal_pat_wild_or_p(p, tenv):
    if al_truthy(xal_pat_catch_all_like_p(p, tenv)):
        return True
    elif (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_truthy(xaln_tag_p(p, sym("or")))):
        return xal_pats_any_wild_or_p(tail(p), tenv)
    else:
        return None

# True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`.
def xal_pats_any_wild_or_p(ps, tenv):
    if (not pairp(ps)):
        return None
    elif al_truthy(xal_pat_wild_or_p(head(ps), tenv)):
        return True
    else:
        return xal_pats_any_wild_or_p(tail(ps), tenv)

# True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
def xal_pat_ctor_refut_p(p, tenv):
    vmap = xal_tenv_vmap(tenv)
    smap = xal_tenv_smap(tenv)
    if (symbolp(p) and
        (not (p is None)) and
        (not (vmap is None)) and
        (p in vmap) and
        (al_at(vmap.get(p), 2) is None)):
        return True
    elif (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_truthy(xaln_tag_p(p, sym("or")))):
        return xal_pats_any_ctor_refut_p(tail(p), tenv)
    elif (pairp(p) and
        al_truthy(xal_proper_list_p(p)) and
        symbolp(head(p)) and
        (((not (vmap is None)) and (head(p) in vmap)) or ((not (smap is None)) and (head(p) in smap)))):
        return True
    else:
        return None

# True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
def xal_pats_any_ctor_refut_p(ps, tenv):
    if (not pairp(ps)):
        return None
    elif al_truthy(xal_pat_ctor_refut_p(head(ps), tenv)):
        return True
    else:
        return xal_pats_any_ctor_refut_p(tail(ps), tenv)

# Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
def xal_prescan_nested_pat(pat, tenv, marks):
    vmap = xal_tenv_vmap(tenv)
    smap = xal_tenv_smap(tenv)
    if (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (((not (vmap is None)) and (head(pat) in vmap)) or
            ((not (smap is None)) and (head(pat) in smap)))):
        return xal_prescan_ctor_args(str(head(pat)), tail(pat), 0, tenv, marks)
    else:
        return cons(True, marks)

# Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
def xal_prescan_ctor_arg(k, a, tenv, marks):
    if (pairp(a) and al_truthy(xal_proper_list_p(a)) and al_truthy(xaln_tag_p(a, sym("or")))):
        return xal_prescan_arg_or(k, tail(a), tenv, marks)
    elif ((k in marks) and al_truthy(xal_pat_wild_or_p(a, tenv))):
        return cons(None, True)
    else:
        r = xal_prescan_nested_pat(a, tenv, marks)
        if (head(r) is None):
            return r
        else:
            return cons(True, (map_put(tail(r), k, True) if al_truthy(xal_pat_ctor_refut_p(a, tenv)) else tail(r)))

# Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
def xal_prescan_arg_or(k, alts, tenv, marks):
    if (not pairp(alts)):
        return cons(True, marks)
    else:
        r = xal_prescan_ctor_arg(k, head(alts), tenv, marks)
        if (head(r) is None):
            return r
        else:
            return xal_prescan_arg_or(k, tail(alts), tenv, tail(r))

# Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`.
def xal_prescan_ctor_args(cname, args, idx, tenv, marks):
    if (not pairp(args)):
        return cons(True, marks)
    else:
        k = (cname + (":" + str(idx)))
        r = xal_prescan_ctor_arg(k, head(args), tenv, marks)
        if (head(r) is None):
            return r
        else:
            return xal_prescan_ctor_args(cname, tail(args), al_wrap((idx + 1)), tenv, tail(r))

# Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
def xal_prescan_top_pat(pat, tenv, marks):
    if (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and al_truthy(xaln_tag_p(pat, sym("or")))):
        return xal_prescan_top_or(tail(pat), tenv, marks)
    elif ((al_len(marks) > 0) and al_truthy(xal_pat_wild_or_p(pat, tenv))):
        return cons(None, True)
    else:
        return xal_prescan_nested_pat(pat, tenv, marks)

# Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
def xal_prescan_top_or(alts, tenv, marks):
    if (not pairp(alts)):
        return cons(True, marks)
    else:
        r = xal_prescan_top_pat(head(alts), tenv, marks)
        if (head(r) is None):
            return r
        else:
            return xal_prescan_top_or(tail(alts), tenv, tail(r))

# Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
# nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
def xal_match_has_unsafe_nested_catchall_p(clauses, tenv, marks):
    if (clauses is None):
        return None
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        sr = xal_split_match_clause(cl)
        if ((al_at(sr, 0) is None) or (al_at(sr, 4) is None)):
            return None
        else:
            r = xal_prescan_top_pat(al_at(sr, 1), tenv, marks)
            if (head(r) is None):
                return True
            else:
                return xal_match_has_unsafe_nested_catchall_p(tail(clauses), tenv, tail(r))

# Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks.
def xal_eta_field_kinds(ftypes, tp_env, tenv, acc):
    if (ftypes is None):
        return cons(True, reverse(acc))
    else:
        fk = xal_field_type_kind_in(head(ftypes), tp_env, xal_tenv_smap(tenv), xal_tenv_dmap(tenv))
        if (fk is None):
            return cons(None, None)
        else:
            return xal_eta_field_kinds(tail(ftypes), tp_env, tenv, cons(fk, acc))

# Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
# Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
def xal_eta_flat_binders(args, idx, vmap, acc):
    if (args is None):
        return cons(True, reverse(acc))
    else:
        a = head(args)
        if al_eq(a, sym("_")):
            return xal_eta_flat_binders(tail(args), al_wrap((idx + 1)), vmap, cons(("__xal_rc" + str(idx)), acc))
        elif (symbolp(a) and
            (not (a is None)) and
            (not al_eq(a, True)) and
            (not ((not (vmap is None)) and (a in vmap) and (al_at(vmap.get(a), 2) is None)))):
            return xal_eta_flat_binders(tail(args), al_wrap((idx + 1)), vmap, cons(xal_lean_var(a), acc))
        else:
            return cons(None, None)

# When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
# / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
# constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
def xal_typed_match_ctor_eta(pat, body, orig_scrut, bk, ret_k, tenv):
    if (not (pairp(bk) and
        al_truthy(xaln_tag_p(bk, sym("data"))) and
        pairp(ret_k) and
        al_truthy(xaln_tag_p(ret_k, sym("data"))) and
        al_eq(head(tail(bk)), head(tail(ret_k))) and
        (not al_equal(bk, ret_k)) and
        pairp(body) and
        (tail(body) is None) and
        symbolp(head(body)) and
        symbolp(orig_scrut) and
        al_eq(head(body), orig_scrut) and
        (member(orig_scrut, xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), None)) is None))):
        return None
    else:
        vmap = xal_tenv_vmap(tenv)
        hd = (head(pat) if (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat))) else (pat if (symbolp(pat) and (not (pat is None))) else None))
        args = (tail(pat) if pairp(pat) else None)
        if ((hd is None) or (vmap is None) or (not (hd in vmap))):
            return None
        else:
            vi = vmap.get(hd)
            tname = al_at(vi, 0)
            vname = al_at(vi, 1)
            fields = al_at(vi, 2)
            ftypes = al_at(vi, 3)
            tps = al_at(vi, 4)
            if (not (al_eq(tname, head(tail(bk))) and
                al_num_eq(xal_proper_list_len(args), xal_proper_list_len(fields)))):
                return None
            else:
                tp_b = xal_make_tp_env(tps, xal_kind_targs(bk), {})
                tp_r = xal_make_tp_env(tps, xal_kind_targs(ret_k), {})
                fkb = xal_eta_field_kinds(ftypes, tp_b, tenv, None)
                fkr = xal_eta_field_kinds(ftypes, tp_r, tenv, None)
                bnds = xal_eta_flat_binders(args, 0, vmap, None)
                if (not (al_truthy(head(fkb)) and
                    al_truthy(head(fkr)) and
                    al_equal(tail(fkb), tail(fkr)) and
                    al_truthy(head(bnds)))):
                    return None
                else:
                    vn = xal_lean_variant_ident(vname)
                    tn = xal_lean_type_ident(tname)
                    cname = (tn + "." + vn)
                    bs = tail(bnds)
                    pstr = (("." + vn) if (bs is None) else ("." + vn + " " + xal_join(bs, " ")))
                    app = (cname if (bs is None) else (cname + " " + xal_join(bs, " ")))
                    bstr = ("(" + app + " : " + xal_kind_lean_type(ret_k) + ")")
                    return cons(pstr, bstr)

# Inserts every symbol in a list into a map for O(1) binder-shadowing checks.
def xal_syms_to_map(syms, acc):
    if (syms is None):
        return acc
    else:
        return xal_syms_to_map(tail(syms), map_put(acc, head(syms), True))

# Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`.
def xal_expr_mentions_any_sym_work(work, sym_set):
    if (work is None):
        return None
    else:
        cur = head(work)
        rem = tail(work)
        if symbolp(cur):
            if (cur in sym_set):
                return True
            else:
                return xal_expr_mentions_any_sym_work(rem, sym_set)
        elif pairp(cur):
            return xal_expr_mentions_any_sym_work(cons(head(cur), cons(tail(cur), rem)), sym_set)
        else:
            return xal_expr_mentions_any_sym_work(rem, sym_set)

# Tests whether any clause in a tagged `match` clause list carries a `:when` guard.
def xal_match_clauses_have_guard_p(clauses):
    if (clauses is None):
        return None
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        sr = xal_split_match_clause(cl)
        if ((not (al_at(sr, 0) is None)) and (not (al_at(sr, 2) is None))):
            return True
        else:
            return xal_match_clauses_have_guard_p(tail(clauses))

# Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee).
def xal_match_clauses_bind_sym_p(clauses, sym_2, vmap):
    if (clauses is None):
        return None
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        sr = xal_split_match_clause(cl)
        if ((not (al_at(sr, 0) is None)) and
            (not (member(sym_2, xal_collect_pat_vars(al_at(sr, 1), vmap, None)) is None))):
            return True
        else:
            return xal_match_clauses_bind_sym_p(tail(clauses), sym_2, vmap)

# Repeats pattern `x` `n` times for Maranget wildcard specialization rows.
def xal_repeat_pat(n, x, acc):
    if (n <= 0):
        return acc
    else:
        return xal_repeat_pat(al_wrap((n - 1)), x, cons(x, acc))

# Extracts the first pattern of every matrix row.
def xal_map_car_pats(rows, acc):
    if (rows is None):
        return reverse(acc)
    else:
        return xal_map_car_pats(tail(rows), cons(head(head(rows)), acc))

# Finds the first ADT type referenced in a column of patterns.
def xal_first_adt_in_pats(pats, vmap):
    if (pats is None):
        return None
    else:
        a = xal_pat_adt_type(head(pats), vmap)
        if (not (a is None)):
            return a
        else:
            return xal_first_adt_in_pats(tail(pats), vmap)

# Checks whether any row in a pattern matrix has exclusively irrefutable field patterns.
def xal_any_all_irref_row_p(rows, tenv):
    if (rows is None):
        return None
    elif al_truthy(xal_pat_list_irrefutable_p(head(rows), tenv)):
        return True
    else:
        return xal_any_all_irref_row_p(tail(rows), tenv)

# Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`.
def xal_spec_rows_ctor(vn, nf, rows, tenv, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        p0 = head(row)
        rest = tail(row)
        if (al_num_eq(nf, 0) and al_eq(p0, vn)):
            return xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(rest, acc))
        elif (pairp(p0) and al_eq(head(p0), vn) and al_num_eq(xal_proper_list_len(tail(p0)), nf)):
            return xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(xal_append_fast(tail(p0), rest), acc))
        elif al_truthy(xal_pat_irrefutable_p(p0, tenv)):
            return xal_spec_rows_ctor(vn, nf, tail(rows), tenv, cons(xal_append_fast(xal_repeat_pat(nf, sym("_"), None), rest), acc))
        else:
            return xal_spec_rows_ctor(vn, nf, tail(rows), tenv, acc)

# Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0.
def xal_filter_irref_col0(rows, tenv, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        if al_truthy(xal_pat_irrefutable_p(head(row), tenv)):
            return xal_filter_irref_col0(tail(rows), tenv, cons(tail(row), acc))
        else:
            return xal_filter_irref_col0(tail(rows), tenv, acc)

# Verifies that every variant of an ADT has an exhaustive specialized pattern matrix.
def xal_all_variants_rows_cov_p(vlist, rows, tenv, depth):
    if (vlist is None):
        return True
    else:
        v = head(vlist)
        vn = al_at(v, 0)
        nf = xal_proper_list_len(al_at(v, 1))
        srows = xal_spec_rows_ctor(vn, nf, rows, tenv, None)
        if al_truthy(xal_subpat_rows_exhaustive_p(srows, tenv, al_wrap((depth + 1)))):
            return xal_all_variants_rows_cov_p(tail(vlist), rows, tenv, depth)
        else:
            return None

# Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12).
def xal_subpat_rows_exhaustive_p(rows, tenv, depth):
    if ((depth > 12) or (rows is None)):
        return None
    elif (head(rows) is None):
        return True
    elif al_truthy(xal_any_all_irref_row_p(rows, tenv)):
        return True
    else:
        col0 = xal_map_car_pats(rows, None)
        dname = xal_first_adt_in_pats(col0, xal_tenv_vmap(tenv))
        dmap = xal_tenv_dmap(tenv)
        if ((not (dname is None)) and (not (dmap is None)) and (dname in dmap)):
            return xal_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), rows, tenv, depth)
        else:
            return xal_subpat_rows_exhaustive_p(xal_filter_irref_col0(rows, tenv, None), tenv, al_wrap((depth + 1)))

# Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`.
def xal_pats_to_rows(pats, acc):
    if (pats is None):
        return reverse(acc)
    else:
        return xal_pats_to_rows(tail(pats), cons([head(pats)], acc))

# Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization.
def xal_adt_pats_exhaustive_p(dname, pats, tenv):
    dmap = xal_tenv_dmap(tenv)
    return (
        (
            (
                xal_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), xal_pats_to_rows(pats, None), tenv, 0)
                if (dname in dmap)
                else None
            )
            if (not (dmap is None))
            else None
        )
        if (not (dname is None))
        else None
    )

# Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
# already covers every value of `bk`.
def xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, gexpr):
    if (acc is None):
        return gexpr
    elif al_truthy(xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv)):
        return ("(match " + scrut_str + " with " + xal_join(reverse(acc), " ") + ")")
    else:
        return ("(match " + scrut_str + " with " + xal_join(reverse(cons(("| _ => " + gexpr), acc)), " ") + ")")

# Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
# and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
def xal_typed_match_guard_alts(alts, from_or, guard, body, scrut_str, sk, bk, vt, tsigs, tenv, ret_k):
    if (alts is None):
        if (ret_k is None):
            return cons(None, None)
        else:
            return cons(ret_k, "__xal_fall ()")
    else:
        pat = head(alts)
        is_or_t_else = (xal_pat_or_lit_t_p(pat) if al_truthy(from_or) else None)
        if ((al_truthy(is_or_t_else) and pairp(bk) and al_truthy(xaln_tag_p(bk, sym("data")))) or
            (al_truthy(xal_utd_p(sk)) and
                pairp(bk) and
                (al_truthy(xaln_tag_p(bk, sym("data"))) or al_truthy(xaln_tag_p(bk, sym("struct")))) and
                al_truthy(xal_pat_catch_all_like_p(pat, tenv)))):
            return cons(None, None)
        else:
            return xal_let_ok_or(
                xal_fail_cons,
                (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, al_bool((not al_truthy(from_or))), None)))(),
                (
                    lambda pstr:
                        (
                            lambda vt1:
                                (
                                    lambda irref:
                                        (
                                            lambda gr:
                                                (
                                                    lambda vt_body:
                                                        (
                                                            lambda br:
                                                                (
                                                                    lambda jk:
                                                                        (
                                                                            cons(None, None)
                                                                            if ((not al_truthy(xal_boolish_p(gr))) or (jk is None))
                                                                            else (
                                                                                lambda cv:
                                                                                    (
                                                                                        lambda is_wild_syn:
                                                                                            (
                                                                                                lambda single_cov:
                                                                                                    (
                                                                                                        lambda garm:
                                                                                                            (
                                                                                                                lambda rest_r:
                                                                                                                    (cons(None, None) if (head(rest_r) is None) else (cons(head(rest_r), ("(match " + scrut_str + " with " + garm + ")")) if al_truthy(single_cov) else cons(head(rest_r), ("(match " + scrut_str + " with " + garm + " | _ => " + tail(rest_r) + ")"))))
                                                                                                            )(xal_typed_match_guard_alts(tail(alts), from_or, guard, body, scrut_str, sk, bk, vt, tsigs, tenv, jk))
                                                                                                    )(("| " + pstr + " => (if _h_wg : " + tail(gr) + " then " + tail(br) + " else __xal_fall ())"))
                                                                                            )(xal_match_cov_complete_p(bk, ({} if (cv is None) else map_put({}, cv, True)), is_wild_syn, tenv))
                                                                                    )((
                                                                                            irref
                                                                                            if al_truthy(irref)
                                                                                            else (
                                                                                                al_bool((not al_truthy(from_or))) and
                                                                                                (al_eq(pat, True) and (pairp(bk) and al_eq(head(bk), sym("data"))))
                                                                                            )
                                                                                        ))
                                                                            )((xal_pat_bool_lit(pat) if al_eq(bk, sym("bool")) else (None if (al_eq(pat, True) and pairp(bk) and al_eq(head(bk), sym("data"))) else xal_pat_top_ctor_covered(pat, tenv))))
                                                                        )
                                                                )((None if (br is None) else (head(br) if (ret_k is None) else xal_kind_join(ret_k, head(br)))))
                                                        )(xal_typed_progn(body, vt_body, tsigs, tenv, ret_k))
                                                )(xal_vt_add_nz_from_pred(guard, vt1))
                                        )(xal_typed_expr(guard, vt1, tsigs, tenv, True, sym("bool")))
                                )((None if al_truthy(is_or_t_else) else xal_pat_irrefutable_p(pat, tenv)))
                        )(al_at(pinfo, 1))
                )(al_at(pinfo, 0))
            )

# Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
# without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
def xal_typed_match_rem_expr(rem0, bk, seen_ung, scrut_str, orig_scrut, sk, vt, tsigs, tenv, rk):
    rem_cls = (
        (
            lambda rct:
                xal_append_fast(xal_filter_missing_unguarded(reverse(seen_ung), rct, None), rem0)
        )(xal_clauses_collect_top_ctors(rem0, tenv, {}))
        if (pairp(bk) and
            al_eq(head(bk), sym("data")) and
            (not al_truthy(xal_clauses_have_fallback_p(rem0, tenv))))
        else rem0
    )
    return xal_typed_match_clauses_with(rem_cls, scrut_str, orig_scrut, sk, vt, tsigs, tenv, rk, None, {}, None, None, {}, None, None)

# Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms.
# local
def xal_typed_match_unguarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats, bk, pat, body, from_or, is_last, item):
    is_or_t_else = (xal_pat_or_lit_t_p(pat) if al_truthy(from_or) else None)
    if ((al_truthy(is_or_t_else) and pairp(bk) and al_truthy(xaln_tag_p(bk, sym("data")))) or
        (al_truthy(xal_utd_p(sk)) and
            pairp(bk) and
            (al_truthy(xaln_tag_p(bk, sym("data"))) or al_truthy(xaln_tag_p(bk, sym("struct")))) and
            al_truthy(xal_pat_catch_all_like_p(pat, tenv)))):
        return cons(None, None)
    else:
        return xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, al_bool((not al_truthy(from_or))), is_last)))(),
            (
                lambda pstr:
                    (
                        lambda vt1:
                            (
                                lambda irref:
                                    (
                                        lambda eta:
                                            (
                                                lambda pstr_use:
                                                    (
                                                        lambda br:
                                                            (
                                                                lambda jk:
                                                                    (
                                                                        cons(None, None)
                                                                        if (jk is None)
                                                                        else (
                                                                            lambda rk:
                                                                                (
                                                                                    lambda arm:
                                                                                        (
                                                                                            lambda is_wild_cov:
                                                                                                (
                                                                                                    lambda cv:
                                                                                                        (
                                                                                                            lambda sc2:
                                                                                                                (
                                                                                                                    lambda syc2:
                                                                                                                        (
                                                                                                                            lambda su2:
                                                                                                                                (
                                                                                                                                    lambda prev_all_syn:
                                                                                                                                        (
                                                                                                                                            lambda dup_ctor:
                                                                                                                                                (
                                                                                                                                                    lambda acc2:
                                                                                                                                                        xal_typed_match_clauses_with(tail(clauses), scrut_str, orig_scrut, sk, vt, tsigs, tenv, rk, acc2, sc2, su2, (cov_wild if al_truthy(cov_wild) else is_wild_cov), syc2, (syn_wild if al_truthy(syn_wild) else is_wild_cov), cons(pat, ung_pats))
                                                                                                                                                )((acc if (al_truthy(prev_all_syn) or al_truthy(dup_ctor)) else cons(arm, acc)))
                                                                                                                                        )((al_bool((not (cv is None))) and al_bool((cv in syn_ctors))))
                                                                                                                                )((
                                                                                                                                        al_or(
                                                                                                                                            xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                                                                                                                                            lambda: (
                                                                                                                                                (
                                                                                                                                                    xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                                                                                                                                                    if al_truthy(xaln_tag_p(bk, sym("data")))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if pairp(bk)
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                        if (not (acc is None))
                                                                                                                                        else None
                                                                                                                                    ))
                                                                                                                        )((seen_ung if (cv is None) else cons(cons(cv, item), seen_ung)))
                                                                                                                )((syn_ctors if (cv is None) else map_put(syn_ctors, cv, True)))
                                                                                                        )((seen_ctors if (cv is None) else map_put(seen_ctors, cv, True)))
                                                                                                )((xal_pat_bool_lit(pat) if al_eq(bk, sym("bool")) else (None if (al_eq(pat, True) and pairp(bk) and al_eq(head(bk), sym("data"))) else xal_pat_top_ctor_covered(pat, tenv))))
                                                                                        )((
                                                                                                irref
                                                                                                if al_truthy(irref)
                                                                                                else (
                                                                                                    al_bool((not al_truthy(from_or))) and
                                                                                                    (al_eq(pat, True) and (pairp(bk) and al_eq(head(bk), sym("data"))))
                                                                                                )
                                                                                            ))
                                                                                )(("| " + pstr_use + " => " + tail(br)))
                                                                        )(jk)
                                                                    )
                                                            )((None if (br is None) else (head(br) if (ret_k is None) else xal_kind_join(ret_k, head(br)))))
                                                    )((xal_typed_progn(body, vt1, tsigs, tenv, ret_k) if (eta is None) else cons(ret_k, tail(eta))))
                                            )((pstr if (eta is None) else head(eta)))
                                    )(xal_typed_match_ctor_eta(pat, body, orig_scrut, bk, ret_k, tenv))
                            )((None if al_truthy(is_or_t_else) else xal_pat_irrefutable_p(pat, tenv)))
                    )(al_at(pinfo, 1))
            )(al_at(pinfo, 0))
        )

# Lower a guarded arm, refining fallthrough only when the guard has no bound variables.
# local
def xal_typed_match_guarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, ung_pats, bk, pat, guard, body, from_or):
    is_or_t_else = (xal_pat_or_lit_t_p(pat) if al_truthy(from_or) else None)
    rem0 = tail(clauses)
    if ((rem0 is None) or
        (al_truthy(is_or_t_else) and pairp(bk) and al_truthy(xaln_tag_p(bk, sym("data")))) or
        (al_truthy(xal_utd_p(sk)) and
            pairp(bk) and
            (al_truthy(xaln_tag_p(bk, sym("data"))) or al_truthy(xaln_tag_p(bk, sym("struct")))) and
            al_truthy(xal_pat_catch_all_like_p(pat, tenv)))):
        return cons(None, None)
    else:
        return xal_let_ok_or(
            xal_fail_cons,
            (pinfo(xal_typed_match_pat(pat, sk, vt, tenv, al_bool((not al_truthy(from_or))), None)))(),
            (
                lambda pstr:
                    (
                        lambda vt1:
                            (
                                lambda irref:
                                    (
                                        lambda gr:
                                            (
                                                lambda vt_body:
                                                    (
                                                        lambda br:
                                                            (
                                                                lambda jk:
                                                                    (
                                                                        cons(None, None)
                                                                        if ((not al_truthy(xal_boolish_p(gr))) or (jk is None))
                                                                        else (
                                                                            lambda pvars:
                                                                                (
                                                                                    lambda safe_vt_rem:
                                                                                        (
                                                                                            lambda vt_rem:
                                                                                                (
                                                                                                    lambda rr:
                                                                                                        (
                                                                                                            cons(None, None)
                                                                                                            if (head(rr) is None)
                                                                                                            else (
                                                                                                                lambda kres:
                                                                                                                    (
                                                                                                                        cons(None, None)
                                                                                                                        if (kres is None)
                                                                                                                        else (
                                                                                                                            lambda fall_ty:
                                                                                                                                (
                                                                                                                                    lambda garm:
                                                                                                                                        (
                                                                                                                                            lambda cv:
                                                                                                                                                (
                                                                                                                                                    lambda is_wild_syn:
                                                                                                                                                        (
                                                                                                                                                            lambda prev_all_syn:
                                                                                                                                                                (cons(kres, ("(match " + scrut_str + " with " + xal_join(reverse(acc), " ") + ")")) if al_truthy(prev_all_syn) else ((
                                                                                                                                                                    lambda inner:
                                                                                                                                                                        cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, inner))
                                                                                                                                                                )(("(let __xal_fall : Unit → " + fall_ty + " := fun (_ : Unit) => " + tail(rr) + "; (match " + scrut_str + " with " + garm + " | _ => __xal_fall ()))")) if ((not (cv is None)) and (cv in syn_ctors)) else (
                                                                                                                                                                    lambda syc2:
                                                                                                                                                                        (
                                                                                                                                                                            lambda all_syn:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda arms:
                                                                                                                                                                                        cons(
                                                                                                                                                                                            kres,
                                                                                                                                                                                            ("(let __xal_fall : Unit → " + fall_ty + " := fun (_ : Unit) => " + tail(rr) + "; (match " + scrut_str + " with " + xal_join(arms, " ") + "))")
                                                                                                                                                                                        )
                                                                                                                                                                                )((
                                                                                                                                                                                        reverse(cons(garm, acc))
                                                                                                                                                                                        if al_truthy(all_syn)
                                                                                                                                                                                        else reverse(cons("| _ => __xal_fall ()", cons(garm, acc)))
                                                                                                                                                                                    ))
                                                                                                                                                                        )(xal_match_cov_complete_p(bk, syc2, (syn_wild if al_truthy(syn_wild) else is_wild_syn), tenv))
                                                                                                                                                                )((syn_ctors if (cv is None) else map_put(syn_ctors, cv, True)))))
                                                                                                                                                        )((
                                                                                                                                                                al_or(
                                                                                                                                                                    xal_match_cov_complete_p(bk, syn_ctors, syn_wild, tenv),
                                                                                                                                                                    lambda: (
                                                                                                                                                                        (
                                                                                                                                                                            xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                                                                                                                                                                            if al_truthy(xaln_tag_p(bk, sym("data")))
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if pairp(bk)
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                                if (not (acc is None))
                                                                                                                                                                else None
                                                                                                                                                            ))
                                                                                                                                                )((
                                                                                                                                                        irref
                                                                                                                                                        if al_truthy(irref)
                                                                                                                                                        else (
                                                                                                                                                            al_bool((not al_truthy(from_or))) and
                                                                                                                                                            (al_eq(pat, True) and (pairp(bk) and al_eq(head(bk), sym("data"))))
                                                                                                                                                        )
                                                                                                                                                    ))
                                                                                                                                        )((xal_pat_bool_lit(pat) if al_eq(bk, sym("bool")) else (None if (al_eq(pat, True) and pairp(bk) and al_eq(head(bk), sym("data"))) else xal_pat_top_ctor_covered(pat, tenv))))
                                                                                                                                )(("| " + pstr + " => (if _h_wg : " + tail(gr) + " then " + tail(br) + " else __xal_fall ())"))
                                                                                                                        )(xal_kind_lean_type(xal_strip_utd(kres)))
                                                                                                                    )
                                                                                                            )(xal_kind_join(jk, head(rr)))
                                                                                                        )
                                                                                                )(xal_typed_match_rem_expr(rem0, bk, seen_ung, scrut_str, orig_scrut, sk, vt_rem, tsigs, tenv, jk))
                                                                                        )((xal_vt_add_nz_from_pred([sym("not"), guard], vt) if al_truthy(safe_vt_rem) else vt))
                                                                                )((
                                                                                        (
                                                                                            al_bool((pvars is None)) or
                                                                                            al_bool((not al_truthy(xal_expr_mentions_any_sym_work([guard], xal_syms_to_map(pvars, {})))))
                                                                                        )
                                                                                        if al_truthy(irref)
                                                                                        else None
                                                                                    ))
                                                                        )((xal_collect_pat_vars(pat, xal_tenv_vmap(tenv), None) if al_truthy(irref) else None))
                                                                    )
                                                            )((None if (br is None) else (head(br) if (ret_k is None) else xal_kind_join(ret_k, head(br)))))
                                                    )(xal_typed_progn(body, vt_body, tsigs, tenv, ret_k))
                                            )(xal_vt_add_nz_from_pred(guard, vt1))
                                    )(xal_typed_expr(guard, vt1, tsigs, tenv, True, sym("bool")))
                            )((None if al_truthy(is_or_t_else) else xal_pat_irrefutable_p(pat, tenv)))
                    )(al_at(pinfo, 1))
            )(al_at(pinfo, 0))
        )

# Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives.
# local
def xal_typed_match_guarded_or(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, bk, pat, guard, body, top_or):
    alts = (xal_or_pat_flat_alts(tail(pat), None) if al_truthy(top_or) else xal_dist_pat_or(pat, 64))
    rem0 = tail(clauses)
    if ((alts is None) or (rem0 is None)):
        return cons(None, None)
    else:
        gr_res = xal_typed_match_guard_alts(alts, True, guard, body, scrut_str, sk, bk, vt, tsigs, tenv, ret_k)
        if (head(gr_res) is None):
            return cons(None, None)
        else:
            gk = head(gr_res)
            rr = xal_typed_match_rem_expr(rem0, bk, seen_ung, scrut_str, orig_scrut, sk, vt, tsigs, tenv, gk)
            if (head(rr) is None):
                return cons(None, None)
            else:
                kres = xal_kind_join(gk, head(rr))
                if (kres is None):
                    return cons(None, None)
                else:
                    fall_ty = xal_kind_lean_type(xal_strip_utd(kres))
                    gexpr = ("(let __xal_fall : Unit → " + fall_ty + " := fun (_ : Unit) => " + tail(rr) + "; " + tail(gr_res) + ")")
                    return cons(kres, xal_typed_match_wrap_acc(acc, scrut_str, bk, syn_ctors, syn_wild, tenv, gexpr))

# Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
# hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
def xal_typed_match_clauses_with(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats):
    bk = xal_strip_utd(sk)
    if (clauses is None):
        cov_ok = al_or(
            xal_match_cov_complete_p(bk, seen_ctors, cov_wild, tenv),
            lambda: (
                (
                    xal_adt_pats_exhaustive_p(head(tail(bk)), reverse(ung_pats), tenv)
                    if al_truthy(xaln_tag_p(bk, sym("data")))
                    else None
                )
                if pairp(bk)
                else None
            )
        )
        if ((ret_k is None) or (not al_truthy(cov_ok))):
            return cons(None, None)
        else:
            return cons(ret_k, ("(match " + scrut_str + " with " + xal_join(reverse(acc), " ") + ")"))
    else:
        item = head(clauses)
        cl = (al_at(item, 0) if vecp(item) else item)
        from_or = (al_at(item, 1) if vecp(item) else None)
        is_last = al_bool((tail(clauses) is None))
        sr = xal_split_match_clause(cl)
        if ((al_at(sr, 0) is None) or (al_at(sr, 4) is None)):
            return cons(None, None)
        else:
            pat = al_at(sr, 1)
            hasg = al_at(sr, 2)
            guard = al_at(sr, 3)
            body = al_at(sr, 4)
            top_or = (
                (xaln_tag_p(pat, sym("or")) if al_truthy(xal_proper_list_p(pat)) else None)
                if pairp(pat)
                else None
            )
            nested_or = (xal_pat_has_or_p(pat) if (not al_truthy(top_or)) else None)
            is_or_pat = (top_or if al_truthy(top_or) else nested_or)
            if (al_truthy(is_or_pat) and (hasg is None)):
                alts = (tail(pat) if al_truthy(top_or) else xal_dist_pat_or(pat, 64))
                if (alts is None):
                    return cons(None, None)
                else:
                    return xal_typed_match_clauses_with(xal_match_expand_or_tagged_rev(reverse(alts), tail(cl), tail(clauses)), scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats)
            elif (al_truthy(is_or_pat) and (not (hasg is None))):
                return xal_typed_match_guarded_or(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, bk, pat, guard, body, top_or)
            elif (not (hasg is None)):
                return xal_typed_match_guarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ung, syn_ctors, syn_wild, ung_pats, bk, pat, guard, body, from_or)
            else:
                return xal_typed_match_unguarded_arm(clauses, scrut_str, orig_scrut, sk, vt, tsigs, tenv, ret_k, acc, seen_ctors, seen_ung, cov_wild, syn_ctors, syn_wild, ung_pats, bk, pat, body, from_or, is_last, item)

# Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`.
def xal_typed_match(scrut, clauses, vt, tsigs, tenv, expected_k):
    if (clauses is None):
        return None
    else:
        rs = xal_typed_expr(scrut, vt, tsigs, tenv, None, None)
        if (rs is None):
            return None
        else:
            sstr = tail(rs)
            tcls = xal_tag_match_clauses(clauses, None, None)
            use_let = (
                True
                if (not symbolp(scrut))
                else (
                    xal_match_clauses_bind_sym_p(tcls, scrut, xal_tenv_vmap(tenv))
                    if al_truthy(xal_match_clauses_have_guard_p(tcls))
                    else None
                )
            )
            sc_id = ("__xal_tm" if al_truthy(use_let) else sstr)
            cr = (
                cons(None, None)
                if al_truthy(xal_match_has_unsafe_nested_catchall_p(tcls, tenv, {}))
                else xal_typed_match_clauses_with(tcls, sc_id, scrut, head(rs), vt, tsigs, tenv, expected_k, None, {}, None, None, {}, None, None)
            )
            if (head(cr) is None):
                return None
            elif al_truthy(use_let):
                return cons(
                    head(cr),
                    ("(let __xal_tm : " + xal_kind_lean_type(head(rs)) + " := " + sstr + "; " + tail(cr) + ")")
                )
            else:
                return cr

# Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`.
def xal_typed_vec_len_kind_p(k):
    return (
        al_eq(k, sym("i64vec")) or
        (
            al_eq(k, sym("f64vec")) or
            (
                al_eq(k, sym("f32vec")) or
                (al_eq(k, sym("i32vec")) or (al_eq(k, sym("u8vec")) or al_eq(k, sym("bvec"))))
            )
        )
    )

# Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`.
def xal_opt_coerce_res(r, exp_k):
    if (r is None):
        return None
    elif (al_truthy(xal_opt_kind_p(exp_k)) and
        (not al_truthy(xal_opt_kind_p(xal_strip_utd(head(r))))) and
        al_truthy(xal_kind_boundary_ok_p(head(r), head(tail(exp_k)), None))):
        return cons(exp_k, ("(some " + tail(r) + ")"))
    else:
        return r

# Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil.
def xal_opt_if_var(cond_e, vt):
    if (symbolp(cond_e) and
        (not (cond_e is None)) and
        (cond_e in vt) and
        al_truthy(xal_opt_kind_p(vt.get(cond_e)))):
        return [cond_e, head(tail(vt.get(cond_e))), None]
    elif (pairp(cond_e) and
        al_truthy(xal_proper_list_p(cond_e)) and
        al_num_eq(xal_proper_list_len(cond_e), 2) and
        al_eq(head(cond_e), sym("null")) and
        symbolp(head(tail(cond_e))) and
        (head(tail(cond_e)) in vt) and
        al_truthy(xal_opt_kind_p(vt.get(head(tail(cond_e)))))):
        return [head(tail(cond_e)), head(tail(vt.get(head(tail(cond_e))))), True]
    elif (pairp(cond_e) and
        al_truthy(xal_proper_list_p(cond_e)) and
        al_num_eq(xal_proper_list_len(cond_e), 2) and
        al_eq(head(cond_e), sym("not"))):
        in_ = xal_opt_if_var(head(tail(cond_e)), vt)
        if (in_ is None):
            return None
        else:
            return [al_at(in_, 0), al_at(in_, 1), al_bool((not al_truthy(al_at(in_, 2))))]
    else:
        return None

# Translates an f32 operation's input, rounding integers to f32 before widening for the typed model.
def xal_typed_as_float(expr, vt, tsigs, tenv):
    r = xal_typed_expr(expr, vt, tsigs, tenv, None, sym("float"))
    if (r is None):
        return None
    elif al_truthy(xaln_tag_p(r, sym("float"))):
        return tail(r)
    elif al_truthy(xaln_tag_p(r, sym("int"))):
        return ("(aIntToF32Float " + tail(r) + ")")
    else:
        return None

# Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`.
def xal_typed_float_list(xs, vt, tsigs, tenv, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        s = xal_typed_as_float(head(xs), vt, tsigs, tenv)
        if (s is None):
            return cons(None, None)
        else:
            return xal_typed_float_list(tail(xs), vt, tsigs, tenv, cons(("(aF32Cast " + s + ")"), acc))

# Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper.
def xal_typed_int_list(xs, vt, tsigs, tenv, wrap_fn, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        r = xal_typed_expr(head(xs), vt, tsigs, tenv, None, sym("int"))
        if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
            return cons(None, None)
        else:
            return xal_typed_int_list(tail(xs), vt, tsigs, tenv, wrap_fn, cons((tail(r) if (wrap_fn is None) else ("(" + wrap_fn + " " + tail(r) + ")")), acc))

# Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`.
def xal_expr_has_tsigs_call_p(work, tsigs):
    if (work is None):
        return None
    else:
        e = head(work)
        rem = tail(work)
        if vecp(e):
            return xal_expr_has_tsigs_call_p(rem, tsigs)
        elif (not pairp(e)):
            return xal_expr_has_tsigs_call_p(rem, tsigs)
        else:
            hd = head(e)
            if (symbolp(hd) and al_eq(hd, sym("quote"))):
                return xal_expr_has_tsigs_call_p(rem, tsigs)
            elif (symbolp(hd) and (hd in tsigs)):
                return True
            else:
                next = (xal_rev_append(e, rem) if al_truthy(xal_proper_list_p(e)) else rem)
                return xal_expr_has_tsigs_call_p(next, tsigs)

# Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements.
def xal_typed_and_dep(args, vt, tsigs, tenv):
    if (args is None):
        return cons(sym("bool"), "true")
    elif (tail(args) is None):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"))
        if al_truthy(xal_boolish_p(r)):
            return r
        else:
            return None
    else:
        r1 = xal_typed_expr(head(args), vt, tsigs, tenv, True, sym("bool"))
        if (not al_truthy(xal_boolish_p(r1))):
            return None
        else:
            vt1 = xal_vt_add_nz_from_pred(head(args), vt)
            r2 = xal_typed_and_dep(tail(args), vt1, tsigs, tenv)
            if (r2 is None):
                return None
            else:
                return cons(head(r2), ("(if _h : " + tail(r1) + " then " + tail(r2) + " else false)"))

# Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests.
def xal_typed_or_dep(args, vt, tsigs, tenv):
    if (args is None):
        return cons(sym("bool"), "false")
    elif (tail(args) is None):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"))
        if al_truthy(xal_boolish_p(r)):
            return r
        else:
            return None
    else:
        r1 = xal_typed_expr(head(args), vt, tsigs, tenv, True, sym("bool"))
        if (not al_truthy(xal_boolish_p(r1))):
            return None
        else:
            vt1 = xal_vt_add_nz_from_pred([sym("not"), head(args)], vt)
            r2 = xal_typed_or_dep(tail(args), vt1, tsigs, tenv)
            if (r2 is None):
                return None
            else:
                return cons(
                    xal_andor_kind(sym("or"), [head(r1), head(r2)]),
                    ("(if _h : " + tail(r1) + " then true else " + tail(r2) + ")")
                )

# Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean.
def xal_emit_par_let_temps(pnames, vstrs, bstr, idx, tnames):
    if (vstrs is None):
        return xal_typed_let_star_emit(pnames, reverse(tnames), bstr)
    else:
        tn = ("__xal_pb_" + str(idx))
        return ("(let " + tn + " := " + head(vstrs) + "; " + xal_emit_par_let_temps(pnames, tail(vstrs), bstr, al_wrap((idx + 1)), cons(tn, tnames)) + ")")

# Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
# `<n>-p` predicate is canonical t/nil and stays `'bool`).
def xal_typed_expr(expr, vt, tsigs, tenv, prop_ctx, expected_k):
    ek = xal_strip_utd(expected_k)
    r = xal_typed_expr_core(expr, vt, tsigs, tenv, prop_ctx, ek)
    return xal_opt_coerce_res((
        r
        if (pairp(expr) and
            symbolp(head(expr)) and
            (not (head(expr) in vt)) and
            (not (xal_t21a_pred_nt(head(expr), xal_tenv_smap(tenv)) is None)))
        else xal_taint_result(expr, tsigs, r)
    ), ek)

# Verify argument kinds and emit the selected ADT constructor.
# local
def xal_typed_expr_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap):
    vi = vmap.get(hd)
    tname = al_at(vi, 0)
    vname = al_at(vi, 1)
    ftypes = al_at(vi, 3)
    tps = al_at(vi, 4)
    cname = (xal_lean_type_ident(tname) + "." + xal_lean_variant_ident(vname))
    if (not al_num_eq(len_2, xal_proper_list_len(ftypes))):
        return None
    elif (tps is None):
        if al_truthy(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap)):
            return None
        else:
            fkinds = xal_field_kinds_list(ftypes, smap, dmap, None)
            return xal_let_ok_nil(
                (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                cons(
                    [sym("data"), tname, None],
                    (cname if (astrs is None) else ("(" + cname + " " + xal_join(astrs, " ") + ")"))
                )
            )
    else:
        exp_targs = (
            xal_kind_targs(expected_k)
            if (pairp(expected_k) and
                al_truthy(xaln_tag_p(expected_k, sym("data"))) and
                al_eq(head(tail(expected_k)), tname))
            else None
        )
        if (not (exp_targs is None)):
            tp_env = xal_make_tp_env(tps, exp_targs, {})
            if al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap)):
                return None
            else:
                fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None)
                return xal_let_ok_nil(
                    (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    (
                        lambda app:
                            cons(expected_k, ("(" + app + " : " + xal_kind_lean_type(expected_k) + ")"))
                    )((cname if (astrs is None) else (cname + " " + xal_join(astrs, " "))))
                )
        else:
            ir = xal_typed_infer_ctor_args(args, ftypes, tps, {}, vt, tsigs, tenv, None)
            if (head(ir) is None):
                return None
            else:
                tp_env = head(tail(ir))
                astrs = tail(tail(ir))
                if al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap)):
                    return None
                else:
                    return xal_let_ok_nil(
                        (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                        (
                            lambda rk:
                                (
                                    lambda app:
                                        cons(rk, ("(" + app + " : " + xal_kind_lean_type(rk) + ")"))
                                )((cname if (astrs is None) else (cname + " " + xal_join(astrs, " "))))
                        )([sym("data"), tname, tr])
                    )

# Check and emit structure construction, field reads, and functional updates.
# local
def xal_typed_expr_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap):
    opinfo = sop.get(hd)
    okind = al_at(opinfo, 0)
    sn = al_at(opinfo, 1)
    tps = al_at(opinfo, 4)
    if al_eq(okind, sym("make")):
        ftypes = al_at(opinfo, 3)
        mkname = (xal_lean_type_ident(sn) + ".mk")
        if (not al_num_eq(len_2, xal_proper_list_len(ftypes))):
            return None
        elif (tps is None):
            if al_truthy(xal_any_aval_field_guarded_p(ftypes, None, None, smap, dmap)):
                return None
            else:
                fkinds = xal_field_kinds_list(ftypes, smap, dmap, None)
                return xal_let_ok_nil(
                    (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                    cons(
                        [sym("struct"), sn, None],
                        (mkname if (astrs is None) else ("(" + mkname + " " + xal_join(astrs, " ") + ")"))
                    )
                )
        else:
            exp_targs = (
                xal_kind_targs(expected_k)
                if (pairp(expected_k) and
                    al_truthy(xaln_tag_p(expected_k, sym("struct"))) and
                    al_eq(head(tail(expected_k)), sn))
                else None
            )
            if (not (exp_targs is None)):
                tp_env = xal_make_tp_env(tps, exp_targs, {})
                if al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap)):
                    return None
                else:
                    fkinds = xal_field_kinds_list_in(ftypes, tp_env, smap, dmap, None)
                    return xal_let_ok_nil(
                        (astrs(xal_typed_call_args(args, fkinds, vt, tsigs, tenv, None)))(),
                        (
                            lambda app:
                                cons(expected_k, ("(" + app + " : " + xal_kind_lean_type(expected_k) + ")"))
                        )((mkname if (astrs is None) else (mkname + " " + xal_join(astrs, " "))))
                    )
            else:
                ir = xal_typed_infer_ctor_args(args, ftypes, tps, {}, vt, tsigs, tenv, None)
                if (head(ir) is None):
                    return None
                else:
                    tp_env = head(tail(ir))
                    astrs = tail(tail(ir))
                    if al_truthy(xal_any_aval_field_guarded_p(ftypes, tps, tp_env, smap, dmap)):
                        return None
                    else:
                        return xal_let_ok_nil(
                            (tr(xal_resolve_targs_from_map(tps, tp_env, None)))(),
                            (
                                lambda rk:
                                    (
                                        lambda app:
                                            cons(rk, ("(" + app + " : " + xal_kind_lean_type(rk) + ")"))
                                    )((mkname if (astrs is None) else (mkname + " " + xal_join(astrs, " "))))
                            )([sym("struct"), sn, tr])
                        )
    elif (al_eq(okind, sym("get")) and al_num_eq(len_2, 1)):
        r0 = xal_typed_expr(head(args), vt, tsigs, tenv, None, None)
        if ((r0 is None) or
            (not pairp(xal_strip_utd(head(r0)))) or
            (not al_truthy(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))) or
            (not al_eq(head(tail(xal_strip_utd(head(r0)))), sn))):
            return None
        else:
            tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), {})
            if al_truthy(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap)):
                return None
            else:
                fk0 = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap)
                fk = (fk0 if (tps is None) else xal_utd_kind(fk0))
                return cons(fk, (tail(r0) + "." + xal_lean_ident(al_at(opinfo, 2))))
    elif (al_eq(okind, sym("set")) and al_num_eq(len_2, 2)):
        r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, None)
        if ((r0 is None) or
            (not pairp(xal_strip_utd(head(r0)))) or
            (not al_truthy(xaln_tag_p(xal_strip_utd(head(r0)), sym("struct")))) or
            (not al_eq(head(tail(xal_strip_utd(head(r0)))), sn))):
            return None
        else:
            tp_env = xal_make_tp_env(tps, xal_kind_targs(xal_strip_utd(head(r0))), {})
            if al_truthy(xal_aval_field_guarded_p(al_at(opinfo, 3), tps, tp_env, smap, dmap)):
                return None
            else:
                fk = xal_field_type_kind_in(al_at(opinfo, 3), tp_env, smap, dmap)
                r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, fk)
                if ((not (r1 is None)) and al_truthy(xal_kind_boundary_ok_p(head(r1), fk, True))):
                    return cons(
                        xal_strip_utd(head(r0)),
                        ("{ " + tail(r0) + " with " + xal_lean_ident(al_at(opinfo, 2)) + " := " + tail(r1) + " }")
                    )
                else:
                    return None
    else:
        return None

# Check i64-vector operations against index, length, and element facts.
# local
def xal_typed_expr_i64_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if al_truthy(xal_t21c_vecx_op_p(hd)):
        return xal_t21c_typed_expr(hd, args, len_2, vt, tsigs, tenv, None)
    elif (al_eq(hd, sym("i64-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i64vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i64vec")))):
            return cons(sym("int"), ("(aI64VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("i64-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_i64vec_safe_p(sym("i64-vec-make"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                al_truthy(xaln_tag_p(r0, sym("int"))) and
                al_truthy(xaln_tag_p(r1, sym("int")))):
                return cons(sym("i64vec"), ("(aI64VecMakeTyped " + tail(r0) + " " + tail(r1) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("i64-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_i64vec_safe_p(sym("i64-vec-ref"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i64vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                al_truthy(xaln_tag_p(r0, sym("i64vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int")))):
                return cons(sym("int"), ("(aI64VecRefTyped " + tail(r0) + " " + tail(r1) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("i64-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_i64vec_safe_p(sym("i64-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i64vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                (not (r2 is None)) and
                al_truthy(xaln_tag_p(r0, sym("i64vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int"))) and
                al_truthy(xaln_tag_p(r2, sym("int")))):
                return cons(sym("i64vec"), ("(aI64VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("i64-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i64vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i64vec")))):
            return cons(sym("int"), ("(aSumInts " + tail(r) + ")"))
        else:
            return None
    else:
        return xal_typed_expr_f32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

# Lower f32-vector construction and lane operations after typed bounds checks.
# local
def xal_typed_expr_f32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("f32-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("f32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("f32vec")))):
            return cons(sym("int"), ("(aF32VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("f32-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-make"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int"))
            s1 = xal_typed_as_float(nth(1, args), vt, tsigs, tenv)
            if ((not (r0 is None)) and al_truthy(xaln_tag_p(r0, sym("int"))) and (not (s1 is None))):
                return cons(sym("f32vec"), ("(aF32VecMakeTyped " + tail(r0) + " " + s1 + ")"))
            else:
                return None
    elif (al_eq(hd, sym("f32-vec-from-list")) and al_num_eq(len_2, 1)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-from-list"), args, vt))):
            return None
        else:
            return xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(fr(xal_typed_float_list(lr, vt, tsigs, tenv, None))),
                cons(sym("f32vec"), ("[" + xal_join(fr, ", ") + "]"))
            )
    elif (al_eq(hd, sym("f32-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("f32vec"),
                sym("int"),
                sym("float"),
                "(aF32VecRefTyped "
            )
    elif (al_eq(hd, sym("f32-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            s2 = xal_typed_as_float(nth(2, args), vt, tsigs, tenv)
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                (not (s2 is None)) and
                al_truthy(xaln_tag_p(r0, sym("f32vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int")))):
                return cons(sym("f32vec"), ("(aF32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + s2 + ")"))
            else:
                return None
    elif (al_eq(hd, sym("f32-vec-add")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-add"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("f32vec"),
                "(aF32VecAddTyped "
            )
    elif (al_eq(hd, sym("f32-vec-scale")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-scale"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec"))
            s1 = xal_typed_as_float(nth(1, args), vt, tsigs, tenv)
            if ((not (r0 is None)) and al_truthy(xaln_tag_p(r0, sym("f32vec"))) and (not (s1 is None))):
                return cons(sym("f32vec"), ("(aF32VecScaleTyped " + tail(r0) + " " + s1 + ")"))
            else:
                return None
    elif (al_eq(hd, sym("f32-vec-dot")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("f32-vec-dot"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("f32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("f32vec")),
                sym("f32vec"),
                sym("f32vec"),
                sym("float"),
                "(aF32VecDotTyped "
            )
    elif (al_eq(hd, sym("f32-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("f32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("f32vec")))):
            return cons(sym("float"), ("(aF32VecSumTyped " + tail(r) + ")"))
        else:
            return None
    else:
        return xal_typed_expr_i32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

# Lower signed narrow-vector operations in the unboxed model.
# local
def xal_typed_expr_i32_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("i32-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i32vec")))):
            return cons(sym("int"), ("(aI32VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("i32-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-make"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("int"),
                sym("int"),
                sym("i32vec"),
                "(aI32VecMakeTyped "
            )
    elif (al_eq(hd, sym("i32-vec-from-list")) and al_num_eq(len_2, 1)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-from-list"), args, vt))):
            return None
        else:
            return xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aI32Wrap", None))),
                cons(sym("i32vec"), ("[" + xal_join(ir, ", ") + "]"))
            )
    elif (al_eq(hd, sym("i32-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("i32vec"),
                sym("int"),
                sym("int"),
                "(aI32VecRefTyped "
            )
    elif (al_eq(hd, sym("i32-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                (not (r2 is None)) and
                al_truthy(xaln_tag_p(r0, sym("i32vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int"))) and
                al_truthy(xaln_tag_p(r2, sym("int")))):
                return cons(sym("i32vec"), ("(aI32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("i32-vec-add")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-add"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("i32vec"),
                "(aI32VecAddTyped "
            )
    elif (al_eq(hd, sym("i32-vec-dot")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("i32-vec-dot"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("i32vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("i32vec")),
                sym("i32vec"),
                sym("i32vec"),
                sym("int"),
                "(aI32VecDotTyped "
            )
    elif (al_eq(hd, sym("i32-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("i32vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("i32vec")))):
            return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aI32Wrap))"))
        else:
            return None
    else:
        return xal_typed_expr_u8_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

# Check byte-vector operations and the bounded start index of a search.
# local
def xal_typed_expr_u8_vectors(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("u8-vec-len")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("u8vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("u8vec")))):
            return cons(sym("int"), ("(aU8VecLenTyped " + tail(r) + ")"))
        else:
            return None
    elif (al_eq(hd, sym("u8-vec-make")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-make"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("int")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("int"),
                sym("int"),
                sym("u8vec"),
                "(aU8VecMakeTyped "
            )
    elif (al_eq(hd, sym("u8-vec-from-list")) and al_num_eq(len_2, 1)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-from-list"), args, vt))):
            return None
        else:
            return xal_let_ok_nil(
                lr(xal_literal_list_elems(head(args)))(ir(xal_typed_int_list(lr, vt, tsigs, tenv, "aU8Wrap", None))),
                cons(sym("u8vec"), ("[" + xal_join(ir, ", ") + "]"))
            )
    elif (al_eq(hd, sym("u8-vec-ref")) and al_num_eq(len_2, 2)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-ref"), args, vt))):
            return None
        else:
            return xaln_emit_binop(
                xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec")),
                xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int")),
                sym("u8vec"),
                sym("int"),
                sym("int"),
                "(aU8VecRefTyped "
            )
    elif (al_eq(hd, sym("u8-vec-set")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-set"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                (not (r2 is None)) and
                al_truthy(xaln_tag_p(r0, sym("u8vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int"))) and
                al_truthy(xaln_tag_p(r2, sym("int")))):
                return cons(sym("u8vec"), ("(aU8VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("u8-vec-find")) and al_num_eq(len_2, 3)):
        if (not al_truthy(xal_vec_safe_p(sym("u8-vec-find"), args, vt))):
            return None
        else:
            r0 = xal_typed_expr(nth(0, args), vt, tsigs, tenv, None, sym("u8vec"))
            r1 = xal_typed_expr(nth(1, args), vt, tsigs, tenv, None, sym("int"))
            r2 = xal_typed_expr(nth(2, args), vt, tsigs, tenv, None, sym("int"))
            if ((not (r0 is None)) and
                (not (r1 is None)) and
                (not (r2 is None)) and
                al_truthy(xaln_tag_p(r0, sym("u8vec"))) and
                al_truthy(xaln_tag_p(r1, sym("int"))) and
                al_truthy(xaln_tag_p(r2, sym("int")))):
                return cons(sym("int"), ("(aU8VecFindTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"))
            else:
                return None
    elif (al_eq(hd, sym("u8-vec-sum")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("u8vec"))
        if ((not (r is None)) and al_truthy(xaln_tag_p(r, sym("u8vec")))):
            return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aU8Wrap))"))
        else:
            return None
    else:
        return xal_typed_expr_control(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

# Translate length tests and control flow with typed facts and proposition context.
# local
def xal_typed_expr_control(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if (al_eq(hd, sym("null")) and al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, None)
        if (r is None):
            return None
        elif al_truthy(xal_list_kind_p(head(r))):
            em = ("(" + tail(r) + ").isEmpty")
            return cons(sym("bool"), ((em + " = true") if al_truthy(prop_ctx) else em))
        elif al_truthy(xal_opt_kind_p(head(r))):
            em = ("(" + tail(r) + ").isNone")
            return cons(sym("bool"), ((em + " = true") if al_truthy(prop_ctx) else em))
        elif (pairp(head(r)) and al_eq(head(head(r)), sym("rlist"))):
            em = ("(" + tail(r) + " = AVal.nil)")
            return cons(sym("bool"), (em if al_truthy(prop_ctx) else ("(decide " + em + ")")))
        else:
            return None
    elif ((al_eq(hd, sym("length")) or
            al_eq(hd, sym("len")) or
            al_eq(hd, sym("string-length")) or
            al_eq(hd, sym("vec-len"))) and
        al_num_eq(len_2, 1)):
        r = xal_typed_expr(head(args), vt, tsigs, tenv, None, None)
        if (r is None):
            return None
        elif (al_truthy(xaln_tag_p(r, sym("str"))) and
            (al_eq(hd, sym("len")) or al_eq(hd, sym("string-length")))):
            return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"))
        elif (al_eq(hd, sym("vec-len")) and al_eq(head(r), sym("bvec"))):
            return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"))
        elif (((al_eq(hd, sym("length")) or al_eq(hd, sym("len"))) and al_truthy(xal_list_kind_p(head(r)))) or
            (al_eq(hd, sym("len")) and al_truthy(xal_typed_vec_len_kind_p(head(r))))):
            return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"))
        elif al_truthy(xal_t18_aval_kind_p(head(r))):
            return xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, None)
        else:
            return None
    elif al_eq(hd, sym("and")):
        if al_num_eq(len_2, 0):
            return cons(sym("bool"), "true")
        elif al_num_eq(len_2, 1):
            r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"))
            if al_truthy(xal_boolish_p(r)):
                return r
            else:
                return None
        elif al_truthy(xal_expr_has_tsigs_call_p(tail(args), tsigs)):
            return xal_typed_and_dep(args, vt, tsigs, tenv)
        else:
            ro = xal_typed_bool_operands(args, vt, tsigs, tenv, None, None)
            if (head(ro) is None):
                return None
            else:
                return cons(
                    xal_andor_kind(sym("and"), al_at(tail(ro), 0)),
                    xal_fold_infix("&&", tail(al_at(tail(ro), 1)), head(al_at(tail(ro), 1)))
                )
    elif al_eq(hd, sym("or")):
        if al_num_eq(len_2, 0):
            return cons(sym("bool"), "false")
        elif al_num_eq(len_2, 1):
            r = xal_typed_expr(head(args), vt, tsigs, tenv, None, sym("bool"))
            if al_truthy(xal_boolish_p(r)):
                return r
            else:
                return None
        elif al_truthy(xal_expr_has_tsigs_call_p(tail(args), tsigs)):
            return xal_typed_or_dep(args, vt, tsigs, tenv)
        else:
            ro = xal_typed_bool_operands(args, vt, tsigs, tenv, None, None)
            if (head(ro) is None):
                return None
            else:
                return cons(
                    xal_andor_kind(sym("or"), al_at(tail(ro), 0)),
                    xal_fold_infix("||", tail(al_at(tail(ro), 1)), head(al_at(tail(ro), 1)))
                )
    elif (al_eq(hd, sym("if")) and al_num_eq(len_2, 3)):
        cond_e = nth(0, args)
        ov = xal_opt_if_var(cond_e, vt)
        if (not (ov is None)):
            v = al_at(ov, 0)
            ik = al_at(ov, 1)
            null_then = al_at(ov, 2)
            lv = xal_lean_var(v)
            e_none = (nth(1, args) if al_truthy(null_then) else nth(2, args))
            e_some = (nth(2, args) if al_truthy(null_then) else nth(1, args))
            vt_some = map_put(vt, v, ik)
            rn0 = xal_typed_expr(e_none, vt, tsigs, tenv, None, expected_k)
            exp_s = (expected_k if (not (expected_k is None)) else (None if (rn0 is None) else head(rn0)))
            rs = xal_typed_expr(e_some, vt_some, tsigs, tenv, None, exp_s)
            rn = (
                xal_typed_expr(e_none, vt, tsigs, tenv, None, head(rs))
                if ((rn0 is None) and (not (rs is None)) and (expected_k is None))
                else rn0
            )
            if ((not (rn is None)) and
                (not (rs is None)) and
                (not (xal_kind_join(head(rn), head(rs)) is None))):
                return cons(
                    xal_kind_join(head(rn), head(rs)),
                    ("(match " + lv + " with | none => " + tail(rn) + " | some " + lv + " => " + tail(rs) + ")")
                )
            else:
                return None
        else:
            rc = xal_typed_expr(cond_e, vt, tsigs, tenv, True, sym("bool"))
            vt_t = xal_vt_add_nz_from_pred(cond_e, vt)
            vt_f = xal_vt_add_nz_from_pred([sym("not"), cond_e], vt)
            rt0 = xal_typed_expr(nth(1, args), vt_t, tsigs, tenv, None, expected_k)
            exp_b = (expected_k if (not (expected_k is None)) else (None if (rt0 is None) else head(rt0)))
            rf = xal_typed_expr(nth(2, args), vt_f, tsigs, tenv, None, exp_b)
            rt = (
                xal_typed_expr(nth(1, args), vt_t, tsigs, tenv, None, head(rf))
                if ((rt0 is None) and (not (rf is None)) and (expected_k is None))
                else rt0
            )
            if ((not (rc is None)) and
                (not (rt is None)) and
                (not (rf is None)) and
                al_truthy(xal_boolish_p(rc)) and
                (not (xal_kind_join(head(rt), head(rf)) is None))):
                return cons(
                    xal_kind_join(head(rt), head(rf)),
                    ("(if _h : " + tail(rc) + " then " + tail(rt) + " else " + tail(rf) + ")")
                )
            else:
                return None
    elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
        return xal_typed_progn(args, vt, tsigs, tenv, expected_k)
    elif al_eq(hd, sym("cond")):
        return xal_typed_cond(args, vt, tsigs, tenv, expected_k)
    elif (al_eq(hd, sym("case")) and (len_2 >= 2)):
        return xal_typed_case(head(args), tail(args), vt, tsigs, tenv, expected_k)
    elif (al_eq(hd, sym("match")) and (len_2 >= 2)):
        return xal_typed_match(head(args), tail(args), vt, tsigs, tenv, expected_k)
    elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
        (len_2 >= 2) and
        al_truthy(xal_proper_list_p(head(args)))):
        seq_p = al_eq(hd, sym("let*"))
        return xal_let_ok_nil(
            (info(xal_typed_let_binds(head(args), vt, tsigs, tenv, seq_p, None, None, vt)))(),
            (
                lambda pnames:
                    (
                        lambda vstrs:
                            (
                                lambda vt2:
                                    (
                                        lambda rbody:
                                            (None if (rbody is None) else (cons(head(rbody), xal_typed_let_star_emit(pnames, vstrs, tail(rbody))) if (al_truthy(seq_p) or (pnames is None) or (tail(pnames) is None)) else cons(head(rbody), xal_emit_par_let_temps(pnames, vstrs, tail(rbody), 0, None))))
                                    )(xal_typed_progn(tail(args), vt2, tsigs, tenv, expected_k))
                            )(al_at(info, 2))
                    )(al_at(info, 1))
            )(al_at(info, 0))
        )
    else:
        return xal_typed_expr_call(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

# Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op.
# local
def xal_typed_expr_call(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap):
    if ((not (vmap is None)) and (hd in vmap)):
        return xal_typed_expr_adt(hd, args, len_2, vt, tsigs, tenv, expected_k, vmap, smap, dmap)
    elif ((not (sop is None)) and (hd in sop)):
        return xal_typed_expr_struct(hd, args, len_2, vt, tsigs, tenv, expected_k, sop, smap, dmap)
    elif ((not (hd in vt)) and (not (xal_t21a_pred_nt(hd, smap) is None))):
        return xal_t21a_typed_pred(xal_t21a_pred_nt(hd, smap), args, vt, tsigs, tenv)
    elif (hd in tsigs):
        sig = tsigs.get(hd)
        rk = al_at(sig, 0)
        pks = al_at(sig, 1)
        pvlens = al_at(sig, 2)
        if (not al_truthy(xal_call_vlens_ok_p(args, pvlens, vt, tsigs))):
            return None
        else:
            return xal_let_ok_nil(
                (ra(xal_typed_call_args(args, pks, vt, tsigs, tenv, None)))(),
                (
                    lambda cname, astrs:
                        cons(rk, (cname if (astrs is None) else ("(" + cname + " " + xal_join(astrs, " ") + ")")))
                )((xal_lean_ident(hd) + "_typed"), ra)
            )
    else:
        return xal_t18_expr_dispatch(hd, args, len_2, vt, tsigs, tenv, prop_ctx, expected_k, None)

# Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms.
def xal_typed_expr_core(expr, vt, tsigs, tenv, prop_ctx, expected_k):
    if numberp(expr):
        return cons(sym("int"), xal_lean_int(expr))
    elif al_eq(expr, True):
        return cons(sym("bool"), "true")
    elif (expr is None):
        if al_truthy(xal_opt_kind_p(expected_k)):
            return cons(expected_k, ("(none : " + xal_kind_lean_type(expected_k) + ")"))
        elif (pairp(expected_k) and al_eq(head(expected_k), sym("rlist"))):
            return cons(expected_k, "AVal.nil")
        else:
            return cons(sym("bool"), "false")
    elif stringp(expr):
        return cons(sym("str"), xal_lean_bytes(expr))
    elif (not (xal_t12_symlit_name(expr) is None)):
        return cons(xal_t12_symset_kind(expr), ("(AVal.sym " + xal_lean_str(xal_t12_symlit_name(expr)) + ")"))
    elif symbolp(expr):
        k = vt.get(expr)
        if (not (k is None)):
            return cons(k, xal_lean_var(expr))
        else:
            vmap = xal_tenv_vmap(tenv)
            if ((not (vmap is None)) and (expr in vmap) and (al_at(vmap.get(expr), 2) is None)):
                vi = vmap.get(expr)
                tname = al_at(vi, 0)
                vname = al_at(vi, 1)
                tps = al_at(vi, 4)
                cname = (xal_lean_type_ident(tname) + "." + xal_lean_variant_ident(vname))
                if (tps is None):
                    return cons([sym("data"), tname, None], cname)
                elif (pairp(expected_k) and
                    al_truthy(xaln_tag_p(expected_k, sym("data"))) and
                    al_eq(head(tail(expected_k)), tname)):
                    return cons(expected_k, ("(" + cname + " : " + xal_kind_lean_type(expected_k) + ")"))
                else:
                    return None
            else:
                return None
    elif (not pairp(expr)):
        return None
    elif (not symbolp(head(expr))):
        return None
    elif (not al_truthy(xal_proper_list_p(expr))):
        return None
    else:
        hd = head(expr)
        args = tail(expr)
        len_2 = xal_proper_list_len(args)
        aop = xal_typed_arith_op(hd)
        fxop = xal_fx_bin_int_fn(hd)
        cop = xal_typed_cmp_op(hd)
        fx_ok = al_bool((not (vt.get(19) is None)))
        vt_2 = (map_del(vt, 19) if al_truthy(fx_ok) else vt)
        vmap = xal_tenv_vmap(tenv)
        sop = xal_tenv_sop(tenv)
        smap = xal_tenv_smap(tenv)
        dmap = xal_tenv_dmap(tenv)
        if (not (aop is None)):
            if (al_equal(aop, "Int.fdiv") or al_equal(aop, "Int.fmod")):
                if ((not al_num_eq(len_2, 2)) or (not al_truthy(xal_div_divisor_safe_p(nth(1, args), vt_2, None)))):
                    return None
                else:
                    return xal_let_ok_nil(
                        (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, None, None)))(),
                        cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                    )
            elif al_num_eq(len_2, 0):
                if al_equal(aop, "+"):
                    return cons(sym("int"), "0")
                elif al_equal(aop, "*"):
                    return cons(sym("int"), "1")
                else:
                    return None
            elif al_num_eq(len_2, 1):
                r = xal_typed_expr(head(args), vt_2, tsigs, tenv, None, sym("int"))
                if ((r is None) or
                    (not (al_truthy(xaln_tag_p(r, sym("int"))) or al_truthy(xal_utd_int_p(head(r)))))):
                    return None
                elif al_equal(aop, "-"):
                    return cons(sym("int"), ("(0 - " + tail(r) + ")"))
                else:
                    return r
            else:
                return xal_let_ok_nil(
                    (ir(xal_int_args_typed(args, vt_2, tsigs, tenv, None, None)))(),
                    cons(xal_int_arith_kind(head(ir)), xal_int_arith_term(aop, head(ir), tail(ir)))
                )
        elif (not (fxop is None)):
            if ((not al_truthy(fx_ok)) and (not al_truthy(xal_fix61_expr_list_p(args, vt_2)))):
                return None
            else:
                vt_fx = map_put(vt_2, 19, True)
                if (al_eq(hd, sym("fx-")) and al_num_eq(len_2, 1)):
                    r = xal_typed_expr(head(args), vt_fx, tsigs, tenv, None, sym("int"))
                    if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
                        return None
                    else:
                        return cons(sym("int"), ("(aFxSubInt 0 " + tail(r) + ")"))
                elif ((al_eq(hd, sym("fx+")) or al_eq(hd, sym("fx*"))) and al_num_eq(len_2, 1)):
                    r = xal_typed_expr(head(args), vt_fx, tsigs, tenv, None, sym("int"))
                    if ((r is None) or (not al_truthy(xaln_tag_p(r, sym("int"))))):
                        return None
                    else:
                        return cons(sym("int"), ("(aFxWrap " + tail(r) + ")"))
                elif al_truthy(xal_fx_div_op_p(hd)):
                    if ((not al_num_eq(len_2, 2)) or (not al_truthy(xal_div_divisor_safe_p(nth(1, args), vt_2, True)))):
                        return None
                    else:
                        return xal_let_ok_nil(
                            (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, sym("int"), None)))(),
                            cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                        )
                elif al_truthy((
                    al_bool(al_num_eq(len_2, 2))
                    if al_truthy(xal_int_bin_only_op_p(hd))
                    else al_bool((len_2 >= 2))
                )):
                    return xal_let_ok_nil(
                        (rs(xal_typed_expr_list(args, vt_fx, tsigs, tenv, sym("int"), None)))(),
                        cons(sym("int"), xal_fold_left(fxop, tail(rs), head(rs)))
                    )
                else:
                    return None
        elif (not (cop is None)):
            if ((not al_num_eq(len_2, 2)) or
                (al_truthy(xal_fx_cmp_op_p(hd)) and (not al_truthy(xal_fix61_expr_list_p(args, vt_2))))):
                return None
            else:
                r0 = xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, None)
                r1 = xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, None)
                if ((not (r0 is None)) and
                    (not (r1 is None)) and
                    (al_truthy(xal_int_operand_pair_ok_p(head(r0), head(r1), xal_fx_cmp_op_p(hd))) or
                        (al_equal(head(r0), head(r1)) and al_truthy(xal_t21a_nt_cmp_kind_p(hd, head(r0), tenv))))):
                    is_fx = xal_fx_cmp_op_p(hd)
                    s0 = (
                        ("(aFxWrap " + tail(r0) + ")")
                        if al_truthy(is_fx)
                        else xal_t21a_nt_cmp_term(head(r0), tail(r0), tenv)
                    )
                    s1 = (
                        ("(aFxWrap " + tail(r1) + ")")
                        if al_truthy(is_fx)
                        else xal_t21a_nt_cmp_term(head(r1), tail(r1), tenv)
                    )
                    cmp = (s0 + " " + cop + " " + s1)
                    return cons(sym("bool"), (cmp if al_truthy(prop_ctx) else ("(decide (" + cmp + "))")))
                else:
                    return None
        elif (al_eq(hd, sym("eq")) or al_eq(hd, sym("equal"))):
            if (not al_num_eq(len_2, 2)):
                return None
            else:
                r0a = xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, None)
                r1 = (
                    xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, head(r0a))
                    if (not (r0a is None))
                    else xal_typed_expr(nth(1, args), vt_2, tsigs, tenv, None, None)
                )
                r0 = (
                    xal_typed_expr(nth(0, args), vt_2, tsigs, tenv, None, head(r1))
                    if ((r0a is None) and (not (r1 is None)))
                    else r0a
                )
                if ((not (r0 is None)) and
                    (not (r1 is None)) and
                    (al_truthy(xal_t12_sym_cmp_ok_p(head(r0), head(r1))) or
                        (al_equal(head(r0), head(r1)) and al_truthy(xal_comparison_kind_p(hd, head(r0), tenv))))):
                    cmp = (xal_t21a_nt_cmp_term(head(r0), tail(r0), tenv) + " = " + xal_t21a_nt_cmp_term(head(r1), tail(r1), tenv))
                    return cons(sym("bool"), (cmp if al_truthy(prop_ctx) else ("(decide (" + cmp + "))")))
                else:
                    return None
        elif al_eq(hd, sym("not")):
            if (not al_num_eq(len_2, 1)):
                return None
            else:
                r = xal_typed_expr(head(args), vt_2, tsigs, tenv, None, sym("bool"))
                if al_truthy(xal_boolish_p(r)):
                    return cons(sym("bool"), ("(!" + tail(r) + ")"))
                else:
                    return None
        else:
            return xal_typed_expr_i64_vectors(hd, args, len_2, vt_2, tsigs, tenv, prop_ctx, expected_k, vmap, sop, smap, dmap)

